#include "c6/calendar.hpp"
#include "c6/initialization.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <istream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace c6 {
namespace {

constexpr std::int64_t months_per_year = 12;
constexpr std::int64_t starting_year = -4000;
constexpr std::int64_t starting_month = starting_year * months_per_year;

struct CalendarSegment {
    std::int64_t turns;
    std::int64_t months_per_turn;
};

constexpr std::array<CalendarSegment, 8> schedule{{
    {75, 480},
    {60, 300},
    {25, 240},
    {50, 120},
    {60, 60},
    {50, 24},
    {120, 12},
    {60, 6},
}};

std::int32_t checked_calendar_value(std::int64_t value, const char* error) {
    if (value < std::numeric_limits<std::int32_t>::min() ||
        value > std::numeric_limits<std::int32_t>::max()) {
        throw std::invalid_argument(error);
    }
    return static_cast<std::int32_t>(value);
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

// Linux XP2 RVA 0x29642b0
std::int32_t GetStartYear(std::uint32_t calendar, std::uint32_t era_hash,
                          std::span<const initialization::StartEra> starts) noexcept {
    if (calendar != 0 && calendar != 0x32ea8797) {
        for (const auto& row : starts) {
            if (row.type == era_hash) return row.year;
        }
    }
    return starting_year;
}

std::int32_t GetTurnMonthForGame(std::int64_t turn) {
    checked_calendar_value(turn, "calendar turn is outside the signed 32-bit range");
    std::int64_t remaining_turns = turn > 0 ? turn - 1 : turn;
    std::int64_t month = starting_month;

    for (const auto& segment : schedule) {
        const auto turns = std::min(remaining_turns, segment.turns);
        month += turns * segment.months_per_turn;
        remaining_turns -= turns;
    }
    month += remaining_turns * schedule.back().months_per_turn;
    return checked_calendar_value(month, "calendar turn implies an out-of-range month");
}

std::int32_t GetTurnYearForGame(std::int64_t turn) {
    return static_cast<std::int32_t>(GetTurnMonthForGame(turn) / months_per_year);
}

std::int32_t GetTurnFromDate(std::int64_t year, std::int64_t month) {
    checked_calendar_value(year, "calendar year is outside the signed 32-bit range");
    checked_calendar_value(month, "calendar month is outside the signed 32-bit range");

    const auto month_offset = (std::max(year, starting_year) - starting_year) * months_per_year;
    std::int64_t remaining_months =
        checked_calendar_value(month_offset, "calendar year implies an out-of-range month offset");
    std::int64_t turn = 1;
    for (const auto& segment : schedule) {
        const auto months = segment.turns * segment.months_per_turn;
        if (remaining_months < months) {
            return checked_calendar_value(turn + remaining_months / segment.months_per_turn,
                                          "calendar date implies an out-of-range turn");
        }
        remaining_months -= months;
        turn += segment.turns;
    }
    return checked_calendar_value(turn + remaining_months / schedule.back().months_per_turn,
                                  "calendar date implies an out-of-range turn");
}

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
