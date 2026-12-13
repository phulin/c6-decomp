#include "c6/calendar.hpp"
#include "c6/initialization.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <charconv>
#include <istream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace c6 {
namespace {

using initialization::Configuration;
using initialization::Id;
using initialization::Hash;

constexpr Id starting_year = -4000;
constexpr Hash standard = 0x32ea8797, standard_from_start_era = 0x9e758cfc;
constexpr Hash years = 0xdc276bed, bi_yearly = 0xfc6001f0;
constexpr Hash months = 0x0b2a46b2, seasons = 0xa4d8e9ac;

const Configuration& standard_game() {
    static const Configuration game{};
    return game;
}

Id add(Id a, Id b) {
    return static_cast<Id>(static_cast<std::uint32_t>(a) + b);
}

Id subtract(Id a, Id b) {
    return static_cast<Id>(static_cast<std::uint32_t>(a) - b);
}

Id multiply(Id a, Id b) {
    return static_cast<Id>(static_cast<std::uint32_t>(a) * b);
}

std::int32_t checked_calendar_value(std::int64_t value, const char* error) {
    if (value < std::numeric_limits<std::int32_t>::min() ||
        value > std::numeric_limits<std::int32_t>::max()) {
        throw std::invalid_argument(error);
    }
    return static_cast<std::int32_t>(value);
}

// Check the Standard CLI domain before native arithmetic can wrap.
Id checked_standard_turn(std::int64_t turn) {
    static const auto bounds = [] {
        const auto& game = standard_game();
        const auto& rows = game.game_speeds.front().increments;
        Id last = 1;
        for (const auto& row : rows) last += row.turns;
        constexpr std::int64_t low = std::numeric_limits<Id>::min();
        constexpr std::int64_t high = std::numeric_limits<Id>::max();
        return std::pair{(low - GetTurnMonthForGame(0, game)) / rows.front().months,
                         last + (high - GetTurnMonthForGame(last, game)) / rows.back().months};
    }();
    if (turn < bounds.first || turn > bounds.second)
        throw std::invalid_argument("calendar turn implies an out-of-range month");
    return static_cast<Id>(turn);
}

std::int64_t read_calendar_integer(std::istream& input) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument("missing calendar integer");
    }

    const char* first = token.data();
    const char* last = first + token.size();
    if (*first == '+') {
        ++first;
        if (first == last || *first == '-') {
            throw std::invalid_argument("invalid calendar integer");
        }
    }

    std::int64_t value = 0;
    const auto result = std::from_chars(first, last, value);
    if (result.ec != std::errc{} || result.ptr != last) {
        throw std::invalid_argument("invalid calendar integer");
    }
    return value;
}

} // namespace

initialization::GameSpeed initialization::StandardSpeed() {
    return {0x138c84f1, {{75, 480}, {60, 300}, {25, 240}, {50, 120},
                         {60, 60}, {50, 24}, {120, 12}, {60, 6}}};
}

// Linux XP2 RVA 0x2955310
Hash EraHash(std::span<const initialization::Era> eras, Hash type) noexcept {
    if (type < eras.size()) return eras[type].type;
    return IsHash(type) ? type : initialization::none;
}

// Linux XP2 RVA 0x2955c30
Id GameSpeedIndex(std::span<const initialization::GameSpeed> speeds, Hash type) noexcept {
    if (type < speeds.size()) return static_cast<Id>(type);
    if (!IsHash(type)) return -1;
    const auto row = std::ranges::find(speeds, type, &initialization::GameSpeed::type);
    return row == speeds.end() ? -1 : static_cast<Id>(row - speeds.begin());
}

// Linux XP2 RVA 0x29642b0
std::int32_t GetStartYear(std::uint32_t calendar, std::uint32_t era_hash,
                          std::span<const initialization::StartEra> starts) noexcept {
    if (calendar != 0 && calendar != standard) {
        for (const auto& row : starts) {
            if (row.type == era_hash) return row.year;
        }
    }
    return starting_year;
}

// Linux XP2 RVA 0x2964bf0
Id GetTurnMonthForGame(Id turn, const Configuration& config) {
    const Id count = std::max(1, config.month_count);
    const Id elapsed = turn > 0 ? turn - 1 : turn;
    const Id index = GameSpeedIndex(config.game_speeds, config.speed);
    const Id start = GetStartYear(config.calendar, EraHash(config.eras, config.start_era), config.start_eras);
    Id date = multiply(start, count);
    switch (config.calendar) {
    case 0:
    case standard:
    case standard_from_start_era: {
        if (config.game_speeds.empty()) throw std::invalid_argument("missing calendar speed");
        const auto& rows = config.game_speeds[std::max(0, index)].increments;
        Id prior = 0;
        for (const auto& row : rows) {
            const Id end = add(prior, row.turns);
            if (elapsed <= end) return add(date, multiply(subtract(elapsed, prior), row.months));
            prior = end;
            date = add(date, multiply(row.turns, row.months));
        }
        if (elapsed <= prior) return date;
        if (rows.empty()) throw std::invalid_argument("missing final calendar increment");
        return add(date, multiply(subtract(elapsed, prior), rows.back().months));
    }
    case years: return add(date, multiply(count, elapsed));
    case bi_yearly: return add(date, multiply(multiply(count, elapsed), 2));
    case months: return add(date, elapsed);
    case seasons: return add(date, multiply(count, elapsed) / std::max(1, config.season_count));
    default: return date;
    }
}

// Linux XP2 RVA 0x2964670
Id GetTurnYearForGame(Id turn, const Configuration& config) {
    const Id count = std::max(1, config.month_count);
    return GetTurnMonthForGame(turn, config) / count;
}

// Linux XP2 RVA 0x2964bf0
Id GetTurnMonthForGame(std::int64_t turn) {
    return GetTurnMonthForGame(checked_standard_turn(turn), standard_game());
}

// Linux XP2 RVA 0x2964670
Id GetTurnYearForGame(std::int64_t turn) {
    return GetTurnYearForGame(checked_standard_turn(turn), standard_game());
}

// Linux XP2 RVA 0x2964df0
Id GetTurnFromDate(const Configuration& config, Id year, Id month) {
    const Id count = std::max(1, config.month_count);
    const Id season_count = std::max(1, config.season_count);
    const Id index = GameSpeedIndex(config.game_speeds, config.speed);
    const Id start = GetStartYear(config.calendar, EraHash(config.eras, config.start_era), config.start_eras);
    const Id remainder = month % count;
    const Id offset = subtract(std::max(year, start), start);
    const Id distance = multiply(offset, count);
    Id elapsed = 0;
    switch (config.calendar) {
    case 0:
    case standard:
    case standard_from_start_era: {
        if (config.game_speeds.empty()) break;
        const auto& rows = config.game_speeds[std::max(0, index)].increments;
        if (rows.empty()) {
            elapsed = offset;
            break;
        }
        Id prior = 0;
        for (const auto& row : rows) {
            const Id end = add(prior, multiply(row.turns, row.months));
            if (distance <= end) {
                elapsed = add(elapsed, subtract(distance, prior) / std::max(1, row.months));
                return add(elapsed, 1);
            }
            prior = end;
            elapsed = add(elapsed, row.turns);
        }
        elapsed = add(elapsed, subtract(distance, prior) / std::max(1, rows.back().months));
        break;
    }
    case years: elapsed = offset; break;
    case bi_yearly: elapsed = add(offset, count < 2 ? 0 : remainder / (count / 2)); break;
    case seasons: elapsed = multiply(remainder / season_count, offset); break;
    case months: elapsed = distance; break;
    }
    return add(elapsed, 1);
}

// Linux XP2 RVA 0x2964df0
Id GetTurnFromDate(std::int64_t year, std::int64_t month) {
    const auto y = checked_calendar_value(year, "calendar year is outside the signed 32-bit range");
    const auto m = checked_calendar_value(month, "calendar month is outside the signed 32-bit range");
    checked_calendar_value((std::max(y, starting_year) - std::int64_t{starting_year}) * standard_game().month_count,
                           "calendar year implies an out-of-range month offset");
    return GetTurnFromDate(standard_game(), y, m);
}

// Linux XP2 RVA 0x2a0c430
bool Processor::IsNewTurn(bool new_game, bool turn_complete, bool advance_turn) noexcept {
    return new_game || (turn_complete && advance_turn);
}

void calendar_command(std::istream& input, std::ostream& output) {
    std::string line;
    std::getline(input, line);
    std::istringstream arguments(line);
    std::string operation;
    arguments >> operation;
    if (operation != "month" && operation != "year" && operation != "turn") {
        throw std::invalid_argument("expected calendar month, year, or turn");
    }

    const auto first = read_calendar_integer(arguments);
    std::int64_t second = 0;
    if (operation == "turn") {
        second = read_calendar_integer(arguments);
    }

    std::string extra;
    if (arguments >> extra) {
        throw std::invalid_argument("unexpected trailing calendar argument");
    }

    if (operation == "month") {
        output << GetTurnMonthForGame(first) << '\n';
    } else if (operation == "year") {
        output << GetTurnYearForGame(first) << '\n';
    } else {
        output << GetTurnFromDate(first, second) << '\n';
    }
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Game::Calendar
// XP2 pending 0x2964350
void GameCore::Game::Calendar::MakeYearStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    throw "TODO: reconstruct 0x2964350";
}
// XP2 pending 0x29646c0
void GameCore::Game::Calendar::MakeDateStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    throw "TODO: reconstruct 0x29646c0";
}
#endif // XP2 scaffold
