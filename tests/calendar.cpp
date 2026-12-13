#include "c6/calendar.hpp"
#include "c6/initialization.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

void expect(bool condition, std::string_view message) {
    if (!condition) {
        throw std::runtime_error(std::string(message));
    }
}

template <typename Callable>
void expect_invalid(Callable call, std::string_view message) {
    try {
        call();
    } catch (const std::invalid_argument&) {
        return;
    }
    throw std::runtime_error(std::string(message));
}

void test_calendar_types() {
    using namespace c6;
    constexpr initialization::Era eras[]{{0xa000, 0}, {0xb000, 1}};
    expect(EraHash(eras, 1) == 0xb000 && EraHash(eras, 0x7ff) == initialization::none &&
           EraHash(eras, 0x800) == 0x800, "era index, missing index and raw hash");
    const initialization::GameSpeed speeds[]{{0x7ff, {}}, {0x800, {}}};
    expect(GameSpeedIndex(speeds, 0) == 0 && GameSpeedIndex(speeds, 1) == 1 &&
           GameSpeedIndex(speeds, 0x7ff) == -1 && GameSpeedIndex(speeds, 0x800) == 1 &&
           GameSpeedIndex(speeds, 0x801) == -1, "speed index and hash lookup");
}

void test_start_year() {
    using c6::GetStartYear;
    constexpr c6::initialization::StartEra eras[]{{4, -3200}, {7, 1320}, {7, 1710}};
    expect(GetStartYear(0, 7, eras) == -4000 && GetStartYear(0x32ea8797, 7, eras) == -4000,
           "calendar bypasses start eras");
    expect(GetStartYear(1, 7, eras) == 1320 && GetStartYear(0xffffffff, 4, eras) == -3200,
           "first matching era in definition order");
    expect(GetStartYear(1, 5, eras) == -4000 && GetStartYear(1, 4, {}) == -4000,
           "missing era fallback");
}

void test_live_calendar() {
    using namespace c6;
    initialization::Configuration config;
    config.month_count = 10;
    config.season_count = 3;
    config.eras = {{0x4000, 0}};
    config.start_eras = {{0x4000, -3}};
    config.start_era = 0;
    config.game_speeds = {{0x5000, {{1, 50}}}, {0x6000, {{2, 13}, {3, 4}}}};
    config.speed = 0x6000;
    config.calendar = 0x9e758cfc;
    expect(GetTurnMonthForGame(-1, config) == -43 && GetTurnMonthForGame(0, config) == -30 &&
           GetTurnMonthForGame(3, config) == -4 && GetTurnMonthForGame(4, config) == 0 &&
           GetTurnMonthForGame(9, config) == 20, "era schedule, segment boundary and extrapolation");
    expect(GetTurnYearForGame(3, config) == 0 && GetTurnYearForGame(-1, config) == -4,
           "negative month division truncates toward zero");
    config.speed = 0xdead;
    expect(GetTurnMonthForGame(2, config) == 20, "missing speed uses first definition");
    config.speed = 1;
    for (const auto calendar : {0u, 0x32ea8797u}) {
        config.calendar = calendar;
        expect(GetTurnMonthForGame(2, config) == -39987, "fixed origin with speed index");
    }
    config.game_speeds.clear();
    config.calendar = 0xdc276bed;
    expect(GetTurnMonthForGame(3, config) == -10, "years");
    config.calendar = 0xfc6001f0;
    expect(GetTurnMonthForGame(3, config) == 10, "two years per elapsed turn");
    config.calendar = 0x0b2a46b2;
    expect(GetTurnMonthForGame(3, config) == -28 && GetTurnYearForGame(3, config) == -2, "months");
    config.calendar = 0xa4d8e9ac;
    expect(GetTurnMonthForGame(-2, config) == -36 && GetTurnMonthForGame(4, config) == -20,
           "season division after multiplication");
    config.season_count = 0;
    config.month_count = -2;
    expect(GetTurnYearForGame(3, config) == -1, "nonpositive counts use one");
    config.calendar = 0xdead;
    expect(GetTurnMonthForGame(50, config) == -3, "unknown calendar keeps start");
    config.calendar = 0;
    expect_invalid([&] { GetTurnMonthForGame(1, config); }, "missing speed dereference");
    config.game_speeds = {{0x5000, {}}};
    expect(GetTurnMonthForGame(1, config) == -4000, "no tail required at origin");
    expect_invalid([&] { GetTurnMonthForGame(2, config); }, "empty schedule extrapolation");
    config.calendar = 0xa4d8e9ac;
    config.month_count = 2;
    config.season_count = 3;
    expect(GetTurnMonthForGame(INT32_MAX, config) == -7, "product wraps before season division");
}

void test_live_inverse() {
    using namespace c6;
    initialization::Configuration config;
    config.month_count = 10;
    config.season_count = 3;
    config.start_era = 0x4000;
    config.start_eras = {{0x4000, -3}};
    config.calendar = 0x9e758cfc;
    config.game_speeds = {{0x5000, {{2, 15}, {4, 5}}}, {0x6000, {{3, 10}}}};
    config.speed = 0x5000;
    expect(GetTurnFromDate(config, -10, 1) == 1 && GetTurnFromDate(config, -1, 20) == 2 &&
           GetTurnFromDate(config, 0, -2) == 3 && GetTurnFromDate(config, 1, 8) == 5 &&
           GetTurnFromDate(config, 2, 5) == 7 && GetTurnFromDate(config, 3, 3) == 9,
           "clamp, signed division, segment boundaries and tail");
    config.speed = 1;
    expect(GetTurnFromDate(config, 0, 9) == 4, "indexed speed");
    config.speed = 0x7777;
    expect(GetTurnFromDate(config, 0, 9) == 3, "missing speed uses first row");
    config.game_speeds.front().increments = {{3, 0}};
    expect(GetTurnFromDate(config, -2, 9) == 14, "nonpositive tail divisor clamps to one");
    config.game_speeds.front().increments = {{-10, -2}};
    expect(GetTurnFromDate(config, -2, 9) == 11, "clamp divisor after computing segment length");
    config.game_speeds.front().increments.clear();
    expect(GetTurnFromDate(config, -1, 9) == 3, "empty schedule counts elapsed years");
    config.game_speeds.clear();
    expect(GetTurnFromDate(config, -1, 9) == 1, "missing speed definition");
    config.calendar = 0xdc276bed;
    expect(GetTurnFromDate(config, 0, 17) == 4 && GetTurnFromDate(config, -4, 9) == 1,
           "year offset clamps before adding one");
    config.calendar = 0xfc6001f0;
    expect(GetTurnFromDate(config, 0, 14) == 4 && GetTurnFromDate(config, 0, 15) == 5 &&
           GetTurnFromDate(config, -9, -16) == 0, "signed month remainder in bi-yearly inverse");
    config.month_count = 5;
    expect(GetTurnFromDate(config, 0, 4) == 6, "odd count uses integer half");
    config.month_count = 0;
    expect(GetTurnFromDate(config, 0, 4) == 4, "skip zero half divisor");
    config.month_count = 10;
    config.calendar = 0xa4d8e9ac;
    expect(GetTurnFromDate(config, 0, 0) == 1 && GetTurnFromDate(config, 0, 18) == 7 &&
           GetTurnFromDate(config, 0, -18) == -5, "season quotient multiplies elapsed years");
    config.season_count = -1;
    expect(GetTurnFromDate(config, 0, 18) == 25, "empty season collection");
    config.calendar = 0x0b2a46b2;
    expect(GetTurnFromDate(config, 0, 17) == 31 && GetTurnFromDate(config, INT32_MAX, 0) == 21,
           "month calendar ignores remainder and wraps year offset");
    config.calendar = 0xdead;
    expect(GetTurnFromDate(config, 0, 0) == 1, "unknown calendar");
}

void test_calendar_schedule() {
    using namespace c6;

    expect(GetTurnMonthForGame(-1) == -48480, "negative elapsed turn");
    expect(GetTurnMonthForGame(0) == -48000, "turn zero");

    struct Date {
        std::int64_t turn;
        std::int64_t month;
        std::int64_t year;
    };
    constexpr std::array<Date, 14> dates{{
        {1, -48000, -4000},
        {2, -47520, -3960},
        {75, -12480, -1040},
        {76, -12000, -1000},
        {77, -11700, -975},
        {115, -300, -25},
        {116, 0, 0},
        {117, 300, 25},
        {441, 24240, 2020},
        {442, 24246, 2020},
        {443, 24252, 2021},
        {500, 24594, 2049},
        {501, 24600, 2050},
        {503, 24612, 2051},
    }};
    for (const auto& [turn, month, year] : dates) {
        expect(GetTurnMonthForGame(turn) == month, "month at reference turn");
        expect(GetTurnYearForGame(turn) == year, "year at reference turn");
    }

    struct Boundary {
        std::int64_t turn;
        std::int64_t month;
        std::int64_t previous_step;
        std::int64_t next_step;
    };
    constexpr std::array<Boundary, 8> boundaries{{
        {76, -12000, 480, 300},
        {136, 6000, 300, 240},
        {161, 12000, 240, 120},
        {211, 18000, 120, 60},
        {271, 21600, 60, 24},
        {321, 22800, 24, 12},
        {441, 24240, 12, 6},
        {501, 24600, 6, 6},
    }};

    for (const auto& [turn, month, previous_step, next_step] : boundaries) {
        expect(GetTurnMonthForGame(turn - 1) == month - previous_step, "month before boundary");
        expect(GetTurnMonthForGame(turn) == month, "month at boundary");
        expect(GetTurnMonthForGame(turn + 1) == month + next_step, "month after boundary");
        expect(GetTurnFromDate(month / 12, 0) == turn, "inverse at boundary");
    }

    expect(GetTurnMonthForGame(700) == 25794, "extrapolated month");
    expect(GetTurnFromDate(-4300, 2) == 1, "date before start clamps");
    expect(GetTurnFromDate(-3961, 2) == 1, "first segment floors date");
    expect(GetTurnFromDate(-3960, 2) == 2, "first inverse step");
    expect(GetTurnFromDate(-1001, 2) == 75, "floor before segment boundary");
    expect(GetTurnFromDate(-976, 2) == 76, "next segment floors date");
    expect(GetTurnFromDate(2021, -100) == 443, "inverse ignores negative month");
    expect(GetTurnFromDate(2021, 100) == 443, "inverse ignores positive month");
    expect(GetTurnFromDate(2150, 0) == 701, "extrapolated date");
}

void test_calendar_range() {
    using namespace c6;
    constexpr auto past_int32 = std::int64_t{std::numeric_limits<std::int32_t>::max()} + 1;

    expect(GetTurnMonthForGame(-4473824) == -2147483520, "earliest supported month");
    expect_invalid([] { GetTurnMonthForGame(-4473825); }, "month underflow");
    expect(GetTurnMonthForGame(357910342) == 2147483646, "latest supported month");
    expect_invalid([] { GetTurnYearForGame(357910343); }, "month overflow in year query");
    expect_invalid([] { GetTurnMonthForGame(past_int32); }, "turn argument overflow");
    expect(GetTurnFromDate(178952970, 0) == 357902341, "largest supported inverse offset");
    expect_invalid([] { GetTurnFromDate(178952971, 0); }, "month offset overflow");
    expect_invalid([] { GetTurnFromDate(past_int32, 0); }, "year argument overflow");
    expect_invalid([] { GetTurnFromDate(2020, past_int32); }, "month argument overflow");
}

void test_calendar_command() {
    std::istringstream input(" month +2\n year 442\n turn -1000 -8\n");
    std::ostringstream output;
    c6::calendar_command(input, output);
    c6::calendar_command(input, output);
    c6::calendar_command(input, output);
    expect(output.str() == "-47520\n2020\n76\n", "calendar command results");

    for (const char* line : {"", "unknown 1", "month", "month +-1", "month 1.0",
                             "year 1 2", "turn 2020", "turn 2020 1 2",
                             "year 999999999999999999999999999"}) {
        std::istringstream malformed(line);
        std::ostringstream result;
        expect_invalid([&] { c6::calendar_command(malformed, result); },
                       "malformed calendar command was accepted");
        expect(result.str().empty(), "malformed command produced output");
    }
}

void test_new_turn_predicate() {
    struct TestCase {
        bool new_game;
        bool turn_complete;
        bool advance_turn;
        bool expected;
    };
    constexpr std::array<TestCase, 8> cases{{
        {false, false, false, false},
        {false, false, true, false},
        {false, true, false, false},
        {false, true, true, true},
        {true, false, false, true},
        {true, false, true, true},
        {true, true, false, true},
        {true, true, true, true},
    }};
    for (const auto& [new_game, turn_complete, advance_turn, expected] : cases) {
        expect(c6::Processor::IsNewTurn(new_game, turn_complete, advance_turn) == expected,
               "new turn predicate");
    }
}

} // namespace

int main() {
    try {
        test_calendar_types();
        test_start_year();
        test_live_calendar();
        test_live_inverse();
        test_calendar_schedule();
        test_calendar_range();
        test_calendar_command();
        test_new_turn_predicate();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}

#if 0 // XP2 scaffold
// GameCore::Game::Calendar
// XP2 test 0x2964350
void test_0x2964350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2964350";
}
// XP2 test 0x29646c0
void test_0x29646c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29646c0";
}
#endif // XP2 scaffold
