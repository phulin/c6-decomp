#pragma once

#include "GameCore/Player/Processor.hpp"

#include <cstdint>
#include <iosfwd>
#include <span>

namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::Definition { struct StartEra; }

namespace Simulation {
namespace Initialization { struct Era; struct GameSpeed; }

std::uint32_t EraHash(std::span<const Initialization::Era> eras, std::uint32_t type) noexcept;
std::int32_t GameSpeedIndex(std::span<const Initialization::GameSpeed> speeds, std::uint32_t type) noexcept;

// The caller supplies the resolved era type hash and start-era rows in definition order.
std::int32_t GetStartYear(std::uint32_t calendar, std::uint32_t era_hash,
                          std::span<const GameCore::Definition::StartEra> starts) noexcept;

// Live game queries use the selected calendar, speed and era and wrap at 32 bits.
std::int32_t GetTurnMonthForGame(std::int32_t turn, const GameCore::Configuration::Game::Instance& config);
std::int32_t GetTurnYearForGame(std::int32_t turn, const GameCore::Configuration::Game::Instance& config);
std::int32_t GetTurnFromDate(const GameCore::Configuration::Game::Instance& config, std::int32_t year,
                             std::int32_t month);

// Standard calendar and speed, with an Ancient Era start. Inputs must fit a
// signed 32-bit integer. Values outside the supported arithmetic range throw
// std::invalid_argument.
std::int32_t GetTurnMonthForGame(std::int64_t turn);
std::int32_t GetTurnYearForGame(std::int64_t turn);
std::int32_t GetTurnFromDate(std::int64_t year, std::int64_t month);

void calendar_command(std::istream& input, std::ostream& output);

} // namespace Simulation
