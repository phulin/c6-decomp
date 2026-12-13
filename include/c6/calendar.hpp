#pragma once

#include "c6/turn.hpp"

#include <cstdint>
#include <iosfwd>
#include <span>

namespace c6 {

namespace initialization { struct Configuration; struct StartEra; struct Era; struct GameSpeed; }

std::uint32_t EraHash(std::span<const initialization::Era> eras, std::uint32_t type) noexcept;
std::int32_t GameSpeedIndex(std::span<const initialization::GameSpeed> speeds, std::uint32_t type) noexcept;

// The caller supplies the resolved era type hash and start-era rows in definition order.
std::int32_t GetStartYear(std::uint32_t calendar, std::uint32_t era_hash,
                          std::span<const initialization::StartEra> starts) noexcept;

// Live game queries use the selected calendar, speed and era and wrap at 32 bits.
std::int32_t GetTurnMonthForGame(std::int32_t turn, const initialization::Configuration& config);
std::int32_t GetTurnYearForGame(std::int32_t turn, const initialization::Configuration& config);
std::int32_t GetTurnFromDate(const initialization::Configuration& config, std::int32_t year,
                             std::int32_t month);

// Standard calendar and speed, with an Ancient Era start. Inputs must fit a
// signed 32-bit integer. Values outside the supported arithmetic range throw
// std::invalid_argument.
std::int32_t GetTurnMonthForGame(std::int64_t turn);
std::int32_t GetTurnYearForGame(std::int64_t turn);
std::int32_t GetTurnFromDate(std::int64_t year, std::int64_t month);

void calendar_command(std::istream& input, std::ostream& output);

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Calendar
namespace GameCore::Game {
class Calendar {
public:
    // XP2 declaration 0x2964350
    static void MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
    // XP2 declaration 0x29646c0
    static void MakeDateStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave);
};
}
#endif // XP2 scaffold
