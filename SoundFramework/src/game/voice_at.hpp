/**
 * @file game/voice_at.hpp
 * @brief Game voice lines played at any entity, actor or not (sfw_say_at).
 *
 * The line plays through one of the game's own bark events with its voice file as the programmer sound, so it mixes,
 * fades with distance and follows the [Volume] settings as the game's barks do. No speak manager is involved, so the
 * game's AI does not hear the line. The voice moves the entity's mouth through the lip drive, as for a cutscene line,
 * when the entity's character has a face (FA_POSE bones): from the moment the event starts until the line ends, in
 * place of any mouth animation the character plays.
 */
#ifndef SNDFW_GAME_VOICE_AT_HPP
#define SNDFW_GAME_VOICE_AT_HPP

#include <string>
#include <string_view>

namespace SoundFramework::game::voice_at
{
    /**
     * @brief Plays the voice line @p voice_path (`Localization/dialog/...`, no extension needed) at the entity named
     *        @p entity_name, following it until the line ends, and shows @p subtitle headed by @p speaker when given.
     * @param range The bark event's hearing distance (see packs::bark_event); empty for the default.
     * @param mouth Whether the voice moves the entity's mouth.
     * @return False when the path, the range or the entity is unusable (logged).
     * @note Main thread only (console commands run there).
     */
    [[nodiscard]] bool say_at(
        const std::string &entity_name,
        std::string_view voice_path,
        std::string_view range,
        const std::string &speaker,
        const std::string &subtitle,
        bool mouth = true
    );

    /**
     * @brief Moves each playing line onto its entity's current position, starts a line's mouth once its sound starts,
     *        and ends the mouths and forgets the lines that ended.
     * @note Main thread only.
     */
    void on_frame() noexcept;
} // namespace SoundFramework::game::voice_at

#endif // SNDFW_GAME_VOICE_AT_HPP
