/**
 * @file packs/voice_events.hpp
 * @brief Names for playing a game voice line through the game's own bark events at any entity (sfw_say_at).
 *
 * The game's speech events take their recording as a programmer sound: the game's callback opens the line's
 * localization path with `.ogg` appended (constants::EVENT_VOICE_FILE). Barks play through one event per hearing
 * distance, `event:/voice/dialog/bark_<metres>` (010, 020, 035, 050, 100, 200) plus `bark_inner`, as the game's
 * strings bank lists them.
 */
#ifndef SNDFW_PACKS_VOICE_EVENTS_HPP
#define SNDFW_PACKS_VOICE_EVENTS_HPP

#include <optional>
#include <string>
#include <string_view>

namespace SoundFramework::packs
{
    /// The hearing distance sfw_say_at uses when none is given.
    inline constexpr std::string_view DEFAULT_BARK_RANGE = "20";

    /**
     * @brief The bark event for hearing distance @p range: metres as the game names them ("10", "20", "35", "50",
     *        "100", "200", leading zeros allowed) or "inner"; empty means DEFAULT_BARK_RANGE. Nothing for any other
     *        value.
     */
    [[nodiscard]] std::optional<std::string> bark_event(std::string_view range);

    /**
     * @brief The game file of the voice line @p voice_path: a localization path with forward slashes and `.ogg`, as
     *        the game's callback opens it. Backslashes become slashes, and a given `.ogg` is kept once. Nothing when
     *        the path is empty or has no folder.
     */
    [[nodiscard]] std::optional<std::string> voice_file(std::string_view voice_path);
} // namespace SoundFramework::packs

#endif // SNDFW_PACKS_VOICE_EVENTS_HPP
