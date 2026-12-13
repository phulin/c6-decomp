#pragma once

#include "c6/turn.hpp"

#include <cstdint>
#include <iosfwd>
#include <span>

namespace c6 {

namespace initialization { struct StartEra; }

// The caller supplies the resolved era type hash and start-era rows in definition order.
std::int32_t GetStartYear(std::uint32_t calendar, std::uint32_t era_hash,
                          std::span<const initialization::StartEra> starts) noexcept;

// Standard calendar and speed, with an Ancient Era start. Inputs must fit a
// signed 32-bit integer. Values outside the supported arithmetic range throw
// std::invalid_argument.
std::int32_t GetTurnMonthForGame(std::int64_t turn);
std::int32_t GetTurnYearForGame(std::int64_t turn);
std::int32_t GetTurnFromDate(std::int64_t year, std::int64_t month);

void calendar_command(std::istream& input, std::ostream& output);

} // namespace c6
