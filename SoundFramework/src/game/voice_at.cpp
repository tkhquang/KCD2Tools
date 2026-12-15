/**
 * @file game/voice_at.cpp
 * @brief The placed voice lines and the per-frame move onto their entities.
 */

#include "game/voice_at.hpp"

#include "audio/engine.hpp"
#include "game/entity_tracker.hpp"
#include "game/speech.hpp"
#include "packs/voice_events.hpp"

#include <DetourModKit.hpp>

#include <algorithm>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace SoundFramework::game::voice_at
{
    namespace
    {
        /** @brief A playing line and the entity it sounds at. */
        struct Placed
        {
            std::uint32_t entity = 0;
            std::weak_ptr<audio::VoicePlace> place;
            /// The voice file, for the mouth; empty when the line moves no mouth (or no longer waits to).
            std::string mouth_file;
            /// The running mouth (speech::follow_cutscene_line), or 0.
            std::uint64_t mouth = 0;
        };

        /** @brief Starts @p line's mouth once its sound has started. */
        void start_mouth(Placed &line, const audio::VoicePlace &place)
        {
            if (line.mouth_file.empty() || !place.started())
            {
                return;
            }
            line.mouth = speech::follow_cutscene_line(
                line.mouth_file,
                {speech::CutsceneFace{
                    .entity = line.entity,
                }}
            );
            DMK::log().debug(
                "sfw_say_at: {} {}",
                line.mouth_file,
                line.mouth != 0 ? "moves its entity's mouth" : "moves no mouth (lip drive off)"
            );
            line.mouth_file.clear();
        }

        /// Main-thread state.
        std::vector<Placed> s_placed;

        [[nodiscard]] audio::WorldPosition world(const entities::Position &at) noexcept
        {
            return audio::WorldPosition{at.x, at.y, at.z};
        }
    } // namespace

    bool say_at(
        const std::string &entity_name,
        std::string_view voice_path,
        std::string_view range,
        const std::string &speaker,
        const std::string &subtitle,
        bool mouth
    )
    {
        const std::optional<std::string> file = packs::voice_file(voice_path);
        if (!file.has_value())
        {
            DMK::log().warning("sfw_say_at: '{}' is no voice path (Localization/dialog/...)", voice_path);
            return false;
        }
        const std::optional<std::string> event = packs::bark_event(range);
        if (!event.has_value())
        {
            DMK::log().warning("sfw_say_at: range must be 10, 20, 35, 50, 100, 200 or inner, not '{}'", range);
            return false;
        }
        const std::uint32_t id = entities::find_id(entity_name);
        const std::optional<entities::Position> at = entities::position_of(id);
        if (!at.has_value())
        {
            DMK::log().warning("sfw_say_at: no entity named '{}'", entity_name);
            return false;
        }
        s_placed.push_back(
            Placed{
                .entity = id,
                .place = audio::request_voice(*file, *event, world(*at)),
                .mouth_file = mouth ? *file : std::string{},
            }
        );
        DMK::log().info("sfw_say_at: {} at '{}' (id {:#x})", *file, entity_name, id);
        if (!subtitle.empty())
        {
            speech::show_line_subtitle(speaker, subtitle, audio::length_ms(*file));
        }
        return true;
    }

    void on_frame() noexcept
    {
        try
        {
            std::erase_if(
                s_placed,
                [](Placed &line)
                {
                    const std::shared_ptr<audio::VoicePlace> place = line.place.lock();
                    if (place == nullptr)
                    {
                        // The line ended, failed or was dropped: its mouth stops with it.
                        if (line.mouth != 0)
                        {
                            speech::end_cutscene_line(line.mouth);
                        }
                        return true;
                    }
                    start_mouth(line, *place);
                    // A vanished entity leaves the line where it was last seen.
                    if (const std::optional<entities::Position> at = entities::position_of(line.entity))
                    {
                        place->move_to(world(*at));
                    }
                    return false;
                }
            );
        }
        catch (...)
        {
            for (const Placed &line : s_placed)
            {
                if (line.mouth != 0)
                {
                    speech::end_cutscene_line(line.mouth);
                }
            }
            s_placed.clear();
            (void)DMK::log().log_noexcept(
                DMK::LogLevel::Error,
                "sfw_say_at: the line watch failed; playing lines stay where they are"
            );
        }
    }
} // namespace SoundFramework::game::voice_at
