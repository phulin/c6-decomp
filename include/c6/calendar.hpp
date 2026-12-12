#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {

// Standard calendar and speed, with an Ancient Era start. Inputs must fit a
// signed 32-bit integer. Values outside the supported arithmetic range throw
// std::invalid_argument.
std::int32_t GetTurnMonthForGame(std::int64_t turn);
std::int32_t GetTurnYearForGame(std::int64_t turn);
std::int32_t GetTurnFromDate(std::int64_t year, std::int64_t month);

class Processor {
public:
    static bool IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept;
};

void calendar_command(std::istream& input, std::ostream& output);

} // namespace c6
