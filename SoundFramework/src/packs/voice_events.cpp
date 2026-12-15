/**
 * @file packs/voice_events.cpp
 * @brief Bark event and voice file names.
 */

#include "packs/voice_events.hpp"

#include <algorithm>
#include <array>

namespace SoundFramework::packs
{
    namespace
    {
        constexpr std::string_view BARK_PREFIX = "event:/voice/dialog/bark_";
        /// The bark events' suffixes in the game's strings bank.
        constexpr std::array<std::string_view, 7> BARK_SUFFIXES = {"010", "020", "035", "050", "100", "200", "inner"};
        constexpr std::string_view OGG = ".ogg";

        [[nodiscard]] char lower(char c) noexcept
        {
            return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
        }
    } // namespace

    std::optional<std::string> bark_event(std::string_view range)
    {
        std::string wanted(range.empty() ? DEFAULT_BARK_RANGE : range);
        std::ranges::transform(wanted, wanted.begin(), lower);
        if (wanted != "inner")
        {
            if (!std::ranges::all_of(wanted, [](char c) { return c >= '0' && c <= '9'; }))
            {
                return std::nullopt;
            }
            const std::size_t digits = wanted.find_first_not_of('0');
            wanted = digits == std::string::npos ? std::string{} : wanted.substr(digits);
            if (wanted.empty() || wanted.size() > 3)
            {
                return std::nullopt;
            }
            wanted.insert(0, 3 - wanted.size(), '0');
        }
        if (std::ranges::find(BARK_SUFFIXES, wanted) == BARK_SUFFIXES.end())
        {
            return std::nullopt;
        }
        return std::string(BARK_PREFIX) + wanted;
    }

    std::optional<std::string> voice_file(std::string_view voice_path)
    {
        std::string file(voice_path);
        std::ranges::replace(file, '\\', '/');
        const std::size_t slash = file.rfind('/');
        if (slash == std::string::npos || slash == 0 || slash + 1 == file.size())
        {
            return std::nullopt;
        }
        std::string tail = file.size() >= OGG.size() ? file.substr(file.size() - OGG.size()) : std::string{};
        std::ranges::transform(tail, tail.begin(), lower);
        if (tail != OGG)
        {
            file.append(OGG);
        }
        return file;
    }
} // namespace SoundFramework::packs
