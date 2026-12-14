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
    /* XP2 assembly
    0x2964350: push   rbp
    0x2964351: push   r15
    0x2964353: push   r14
    0x2964355: push   rbx
    0x2964356: sub    rsp,0xc8
    0x296435d: mov    ebp,r9d
    0x2964360: mov    r15d,esi
    0x2964363: mov    r14,rdi
    0x2964366: mov    edi,r15d
    0x2964369: mov    esi,edx
    0x296436b: mov    edx,ecx
    0x296436d: mov    ecx,r8d
    0x2964370: call   1efeda0 <GameCore::Game::Calendar::GetTurnYearForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    0x2964375: mov    ebx,eax
    0x2964377: test   ebx,ebx
    0x2964379: js     2964427
    0x296437f: je     29644d2
    0x2964385: test   bpl,bpl
    0x2964388: je     296455a
    0x296438e: lea    rdi,[rsp+0x8]
    0x2964393: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x2964398: lea    rdi,[rsp+0x28]
    0x296439d: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x29643a2: lea    rsi,[rip+0x5d1af7]        # 2f35ea0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x30>
    0x29643a9: lea    rdi,[rsp+0x8]
    0x29643ae: xor    eax,eax
    0x29643b0: mov    edx,ebx
    0x29643b2: call   1e08570 <String::Buffer<16u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29643b7: lea    rsi,[rip+0x5d1ae2]        # 2f35ea0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x30>
    0x29643be: lea    rdi,[rsp+0x28]
    0x29643c3: xor    eax,eax
    0x29643c5: mov    edx,r15d
    0x29643c8: call   1e08570 <String::Buffer<16u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29643cd: lea    rsi,[rip+0x5d1aee]        # 2f35ec2 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x52>
    0x29643d4: lea    rdi,[rsp+0x48]
    0x29643d9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29643de: lea    rsi,[rsp+0x48]
    0x29643e3: mov    rdi,r14
    0x29643e6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29643eb: lea    rdi,[rsp+0x48]
    0x29643f0: call   1e2f960 <Localization::String::~String()@plt>
    0x29643f5: lea    rdi,[rsp+0x8]
    0x29643fa: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29643ff: mov    rdi,r14
    0x2964402: mov    rsi,rax
    0x2964405: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x296440a: mov    rbx,rax
    0x296440d: lea    rdi,[rsp+0x28]
    0x2964412: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2964417: mov    rdi,rbx
    0x296441a: mov    rsi,rax
    0x296441d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964422: jmp    29644c6
    0x2964427: test   bpl,bpl
    0x296442a: je     2964585
    0x2964430: lea    rdi,[rsp+0x8]
    0x2964435: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x296443a: lea    rdi,[rsp+0x28]
    0x296443f: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x2964444: neg    ebx
    0x2964446: lea    rsi,[rip+0x5d1a53]        # 2f35ea0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x30>
    0x296444d: lea    rdi,[rsp+0x8]
    0x2964452: xor    eax,eax
    0x2964454: mov    edx,ebx
    0x2964456: call   1e08570 <String::Buffer<16u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x296445b: lea    rsi,[rip+0x5d1a3e]        # 2f35ea0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x30>
    0x2964462: lea    rdi,[rsp+0x28]
    0x2964467: xor    eax,eax
    0x2964469: mov    edx,r15d
    0x296446c: call   1e08570 <String::Buffer<16u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2964471: lea    rsi,[rip+0x5d1a2d]        # 2f35ea5 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x35>
    0x2964478: lea    rdi,[rsp+0x48]
    0x296447d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964482: lea    rsi,[rsp+0x48]
    0x2964487: mov    rdi,r14
    0x296448a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x296448f: lea    rdi,[rsp+0x48]
    0x2964494: call   1e2f960 <Localization::String::~String()@plt>
    0x2964499: lea    rdi,[rsp+0x8]
    0x296449e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29644a3: mov    rdi,r14
    0x29644a6: mov    rsi,rax
    0x29644a9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29644ae: mov    rbx,rax
    0x29644b1: lea    rdi,[rsp+0x28]
    0x29644b6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29644bb: mov    rdi,rbx
    0x29644be: mov    rsi,rax
    0x29644c1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29644c6: lea    rdi,[rsp+0x28]
    0x29644cb: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29644d0: jmp    296454b
    0x29644d2: test   bpl,bpl
    0x29644d5: je     29645b7
    0x29644db: lea    rbx,[rsp+0x8]
    0x29644e0: mov    rdi,rbx
    0x29644e3: call   1f21730 <String::Buffer<16u, (String::Encoding)0>::Buffer()@plt>
    0x29644e8: lea    rsi,[rip+0x5d19b1]        # 2f35ea0 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x30>
    0x29644ef: xor    eax,eax
    0x29644f1: mov    rdi,rbx
    0x29644f4: mov    edx,r15d
    0x29644f7: call   1e08570 <String::Buffer<16u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29644fc: lea    rsi,[rip+0x5d19bf]        # 2f35ec2 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x52>
    0x2964503: lea    rdi,[rsp+0x48]
    0x2964508: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x296450d: lea    rsi,[rsp+0x48]
    0x2964512: mov    rdi,r14
    0x2964515: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x296451a: lea    rdi,[rsp+0x48]
    0x296451f: call   1e2f960 <Localization::String::~String()@plt>
    0x2964524: lea    rsi,[rip+0x5d19b4]        # 2f35edf <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x6f>
    0x296452b: mov    rdi,r14
    0x296452e: call   1e795d0 <Localization::String& operator<< <5u>(Localization::String&, char const (&) [5u])@plt>
    0x2964533: mov    rbx,rax
    0x2964536: lea    rdi,[rsp+0x8]
    0x296453b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2964540: mov    rdi,rbx
    0x2964543: mov    rsi,rax
    0x2964546: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x296454b: lea    rdi,[rsp+0x8]
    0x2964550: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2964555: jmp    29645ed
    0x296455a: lea    rsi,[rip+0x5d1972]        # 2f35ed3 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x63>
    0x2964561: lea    rbp,[rsp+0x48]
    0x2964566: mov    rdi,rbp
    0x2964569: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x296456e: mov    rdi,r14
    0x2964571: mov    rsi,rbp
    0x2964574: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2964579: lea    rdi,[rsp+0x48]
    0x296457e: call   1e2f960 <Localization::String::~String()@plt>
    0x2964583: jmp    29645b0
    0x2964585: lea    rsi,[rip+0x5d192a]        # 2f35eb6 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x46>
    0x296458c: lea    rbp,[rsp+0x48]
    0x2964591: mov    rdi,rbp
    0x2964594: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964599: mov    rdi,r14
    0x296459c: mov    rsi,rbp
    0x296459f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29645a4: lea    rdi,[rsp+0x48]
    0x29645a9: call   1e2f960 <Localization::String::~String()@plt>
    0x29645ae: neg    ebx
    0x29645b0: mov    rdi,r14
    0x29645b3: mov    esi,ebx
    0x29645b5: jmp    29645e8
    0x29645b7: lea    rsi,[rip+0x5d1915]        # 2f35ed3 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x63>
    0x29645be: lea    rbx,[rsp+0x48]
    0x29645c3: mov    rdi,rbx
    0x29645c6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29645cb: mov    rdi,r14
    0x29645ce: mov    rsi,rbx
    0x29645d1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29645d6: lea    rdi,[rsp+0x48]
    0x29645db: call   1e2f960 <Localization::String::~String()@plt>
    0x29645e0: mov    esi,0x1
    0x29645e5: mov    rdi,r14
    0x29645e8: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29645ed: add    rsp,0xc8
    0x29645f4: pop    rbx
    0x29645f5: pop    r14
    0x29645f7: pop    r15
    0x29645f9: pop    rbp
    0x29645fa: ret
    0x29645fb: jmp    296461c
    0x29645fd: mov    rbx,rax
    0x2964600: lea    rdi,[rsp+0x48]
    0x2964605: call   1e2f960 <Localization::String::~String()@plt>
    0x296460a: jmp    296465b
    0x296460c: mov    rbx,rax
    0x296460f: jmp    296465b
    0x2964611: jmp    296461c
    0x2964613: jmp    2964631
    0x2964615: jmp    296464e
    0x2964617: mov    rbx,rax
    0x296461a: jmp    296465b
    0x296461c: mov    rbx,rax
    0x296461f: lea    rdi,[rsp+0x48]
    0x2964624: call   1e2f960 <Localization::String::~String()@plt>
    0x2964629: mov    rdi,rbx
    0x296462c: call   1f76d40 <_Unwind_Resume@plt>
    0x2964631: mov    rbx,rax
    0x2964634: lea    rdi,[rsp+0x48]
    0x2964639: call   1e2f960 <Localization::String::~String()@plt>
    0x296463e: jmp    2964651
    0x2964640: jmp    296464e
    0x2964642: mov    rbx,rax
    0x2964645: jmp    296465b
    0x2964647: mov    rbx,rax
    0x296464a: jmp    296465b
    0x296464c: jmp    296464e
    0x296464e: mov    rbx,rax
    0x2964651: lea    rdi,[rsp+0x28]
    0x2964656: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x296465b: lea    rdi,[rsp+0x8]
    0x2964660: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2964665: mov    rdi,rbx
    0x2964668: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2964350";
}
// XP2 pending 0x29646c0
void GameCore::Game::Calendar::MakeDateStr(Localization::String & strString, int iGameTurn, GameCore::CalendarTypes eCalendar, GameCore::GameSpeedTypes eSpeed, GameCore::EraTypes eStartEra, bool bSave) {
    /* XP2 assembly
    0x29646c0: push   rbp
    0x29646c1: push   r15
    0x29646c3: push   r14
    0x29646c5: push   r13
    0x29646c7: push   r12
    0x29646c9: push   rbx
    0x29646ca: sub    rsp,0x198
    0x29646d1: mov    r12d,r9d
    0x29646d4: mov    ebx,r8d
    0x29646d7: mov    ebp,ecx
    0x29646d9: mov    r13d,edx
    0x29646dc: mov    r15d,esi
    0x29646df: mov    r14,rdi
    0x29646e2: lea    rdi,[rsp+0x98]
    0x29646ea: call   1eeb740 <Localization::String::String()@plt>
    0x29646ef: lea    rdi,[rsp+0x118]
    0x29646f7: call   1eeb740 <Localization::String::String()@plt>
    0x29646fc: movzx  r9d,r12b
    0x2964700: lea    rdi,[rsp+0x98]
    0x2964708: mov    esi,r15d
    0x296470b: mov    edx,r13d
    0x296470e: mov    ecx,ebp
    0x2964710: mov    r8d,ebx
    0x2964713: call   1e705b0 <GameCore::Game::Calendar::MakeYearStr(Localization::String&, int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes, bool)@plt>
    0x2964718: mov    DWORD PTR [rsp+0x10],ebp
    0x296471c: mov    DWORD PTR [rsp+0x14],ebx
    0x2964720: mov    DWORD PTR [rsp+0xc],r12d
    0x2964725: mov    QWORD PTR [rsp],r14
    0x2964729: call   1ee6f80 <GameCore::Definitions::GetMonthDefinitions()@plt>
    0x296472e: mov    rdi,rax
    0x2964731: call   1e42010 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::GetCount() const@plt>
    0x2964736: mov    ebp,eax
    0x2964738: call   1e85910 <GameCore::Definitions::GetSeasonDefinitions()@plt>
    0x296473d: mov    rdi,rax
    0x2964740: call   1f0c4b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::GetCount() const@plt>
    0x2964745: mov    r12d,eax
    0x2964748: test   ebp,ebp
    0x296474a: mov    r14d,0x1
    0x2964750: cmovle ebp,r14d
    0x2964754: test   r12d,r12d
    0x2964757: cmovle r12d,r14d
    0x296475b: test   r15d,r15d
    0x296475e: cmovg  r14d,r15d
    0x2964762: cmp    r13d,0xfc6001ef
    0x2964769: jle    2964787
    0x296476b: cmp    r13d,0xb2a46b1
    0x2964772: jg     29647c0
    0x2964774: cmp    r13d,0xfc6001f0
    0x296477b: je     29647aa
    0x296477d: test   r13d,r13d
    0x2964780: je     29647da
    0x2964782: jmp    2964b57
    0x2964787: cmp    r13d,0x9e758cfc
    0x296478e: je     29647da
    0x2964790: cmp    r13d,0xa4d8e9ac
    0x2964797: je     2964898
    0x296479d: cmp    r13d,0xdc276bed
    0x29647a4: jne    2964b57
    0x29647aa: lea    rsi,[rsp+0x98]
    0x29647b2: mov    rdi,QWORD PTR [rsp]
    0x29647b6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29647bb: jmp    2964b57
    0x29647c0: cmp    r13d,0xb2a46b2
    0x29647c7: je     2964942
    0x29647cd: cmp    r13d,0x32ea8797
    0x29647d4: jne    2964b57
    0x29647da: mov    edi,r14d
    0x29647dd: mov    esi,r13d
    0x29647e0: mov    edx,DWORD PTR [rsp+0x10]
    0x29647e4: mov    ecx,DWORD PTR [rsp+0x14]
    0x29647e8: call   1f66850 <GameCore::Game::Calendar::GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    0x29647ed: mov    r15d,eax
    0x29647f0: lea    edi,[r14+0x1]
    0x29647f4: mov    esi,r13d
    0x29647f7: mov    edx,DWORD PTR [rsp+0x10]
    0x29647fb: mov    ecx,DWORD PTR [rsp+0x14]
    0x29647ff: call   1f66850 <GameCore::Game::Calendar::GetTurnMonthForGame(int, GameCore::CalendarTypes, GameCore::GameSpeedTypes, GameCore::EraTypes)@plt>
    0x2964804: sub    eax,r15d
    0x2964807: cdq
    0x2964808: idiv   ebp
    0x296480a: test   edx,edx
    0x296480c: je     2964882
    0x296480e: call   1ee6f80 <GameCore::Definitions::GetMonthDefinitions()@plt>
    0x2964813: mov    rcx,rax
    0x2964816: add    r14d,0xffffffff
    0x296481a: mov    eax,r14d
    0x296481d: cdq
    0x296481e: idiv   ebp
    0x2964820: mov    rdi,rcx
    0x2964823: mov    esi,edx
    0x2964825: call   1e28210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::At(unsigned int) const@plt>
    0x296482a: test   rax,rax
    0x296482d: je     29649eb
    0x2964833: mov    rdi,rax
    0x2964836: call   1eb9e10 <GameCore::Definition::Month::GetDescription() const@plt>
    0x296483b: mov    rbx,rax
    0x296483e: cmp    BYTE PTR [rsp+0xc],0x0
    0x2964843: je     2964a09
    0x2964849: lea    rsi,[rsp+0x98]
    0x2964851: mov    rdi,QWORD PTR [rsp]
    0x2964855: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x296485a: lea    rdi,[rsp+0x18]
    0x296485f: mov    rsi,rbx
    0x2964862: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964867: lea    rdi,[rsp+0x18]
    0x296486c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964871: mov    rdi,QWORD PTR [rsp]
    0x2964875: mov    rsi,rax
    0x2964878: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x296487d: jmp    2964b4d
    0x2964882: lea    rsi,[rsp+0x98]
    0x296488a: mov    rdi,QWORD PTR [rsp]
    0x296488e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2964893: jmp    2964b57
    0x2964898: call   1e85910 <GameCore::Definitions::GetSeasonDefinitions()@plt>
    0x296489d: mov    rcx,rax
    0x29648a0: add    r14d,0xffffffff
    0x29648a4: mov    eax,r14d
    0x29648a7: cdq
    0x29648a8: idiv   r12d
    0x29648ab: mov    rdi,rcx
    0x29648ae: mov    esi,edx
    0x29648b0: call   1f843e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::At(unsigned int) const@plt>
    0x29648b5: test   rax,rax
    0x29648b8: je     2964a45
    0x29648be: mov    rdi,rax
    0x29648c1: call   1fa90a0 <GameCore::Definition::Season::GetDescription() const@plt>
    0x29648c6: mov    rbx,rax
    0x29648c9: mov    rbp,QWORD PTR [rsp]
    0x29648cd: cmp    BYTE PTR [rsp+0xc],0x0
    0x29648d2: je     2964a81
    0x29648d8: lea    rsi,[rip+0x5d1605]        # 2f35ee4 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x74>
    0x29648df: lea    rdi,[rsp+0x18]
    0x29648e4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29648e9: lea    rsi,[rsp+0x18]
    0x29648ee: mov    rdi,rbp
    0x29648f1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29648f6: lea    rdi,[rsp+0x18]
    0x29648fb: call   1e2f960 <Localization::String::~String()@plt>
    0x2964900: lea    rdi,[rsp+0x98]
    0x2964908: call   1e68110 <Localization::String::toUTF8()@plt>
    0x296490d: mov    rdi,rbp
    0x2964910: mov    rsi,rax
    0x2964913: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964918: mov    rbp,rax
    0x296491b: lea    rdi,[rsp+0x18]
    0x2964920: mov    rsi,rbx
    0x2964923: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964928: lea    rdi,[rsp+0x18]
    0x296492d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964932: mov    rdi,rbp
    0x2964935: mov    rsi,rax
    0x2964938: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x296493d: jmp    2964b4d
    0x2964942: call   1ee6f80 <GameCore::Definitions::GetMonthDefinitions()@plt>
    0x2964947: mov    rcx,rax
    0x296494a: add    r14d,0xffffffff
    0x296494e: mov    eax,r14d
    0x2964951: cdq
    0x2964952: idiv   ebp
    0x2964954: mov    rdi,rcx
    0x2964957: mov    esi,edx
    0x2964959: call   1e28210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Month>::At(unsigned int) const@plt>
    0x296495e: test   rax,rax
    0x2964961: je     2964a63
    0x2964967: mov    rdi,rax
    0x296496a: call   1eb9e10 <GameCore::Definition::Month::GetDescription() const@plt>
    0x296496f: mov    rbx,rax
    0x2964972: mov    rbp,QWORD PTR [rsp]
    0x2964976: cmp    BYTE PTR [rsp+0xc],0x0
    0x296497b: je     2964ae8
    0x2964981: lea    rsi,[rip+0x5d155c]        # 2f35ee4 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x74>
    0x2964988: lea    rdi,[rsp+0x18]
    0x296498d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964992: lea    rsi,[rsp+0x18]
    0x2964997: mov    rdi,rbp
    0x296499a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x296499f: lea    rdi,[rsp+0x18]
    0x29649a4: call   1e2f960 <Localization::String::~String()@plt>
    0x29649a9: lea    rdi,[rsp+0x98]
    0x29649b1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29649b6: mov    rdi,rbp
    0x29649b9: mov    rsi,rax
    0x29649bc: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29649c1: mov    rbp,rax
    0x29649c4: lea    rdi,[rsp+0x18]
    0x29649c9: mov    rsi,rbx
    0x29649cc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29649d1: lea    rdi,[rsp+0x18]
    0x29649d6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29649db: mov    rdi,rbp
    0x29649de: mov    rsi,rax
    0x29649e1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29649e6: jmp    2964b4d
    0x29649eb: lea    rdi,[rsp+0x98]
    0x29649f3: call   1e68110 <Localization::String::toUTF8()@plt>
    0x29649f8: mov    rdi,QWORD PTR [rsp]
    0x29649fc: mov    rsi,rax
    0x29649ff: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2964a04: jmp    2964b57
    0x2964a09: mov    rdi,QWORD PTR [rsp]
    0x2964a0d: mov    rsi,rbx
    0x2964a10: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2964a15: lea    rsi,[rip+0x4c7d48]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2964a1c: mov    rdi,QWORD PTR [rsp]
    0x2964a20: call   1f931b0 <Localization::String& operator<< <3u>(Localization::String&, char const (&) [3u])@plt>
    0x2964a25: mov    rbx,rax
    0x2964a28: lea    rdi,[rsp+0x98]
    0x2964a30: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964a35: mov    rdi,rbx
    0x2964a38: mov    rsi,rax
    0x2964a3b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964a40: jmp    2964b57
    0x2964a45: lea    rdi,[rsp+0x98]
    0x2964a4d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964a52: mov    rdi,QWORD PTR [rsp]
    0x2964a56: mov    rsi,rax
    0x2964a59: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2964a5e: jmp    2964b57
    0x2964a63: lea    rdi,[rsp+0x98]
    0x2964a6b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964a70: mov    rdi,QWORD PTR [rsp]
    0x2964a74: mov    rsi,rax
    0x2964a77: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2964a7c: jmp    2964b57
    0x2964a81: lea    rsi,[rip+0x5d1470]        # 2f35ef8 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x88>
    0x2964a88: lea    rdi,[rsp+0x18]
    0x2964a8d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964a92: lea    rsi,[rsp+0x18]
    0x2964a97: mov    rdi,rbp
    0x2964a9a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2964a9f: lea    rdi,[rsp+0x18]
    0x2964aa4: call   1e2f960 <Localization::String::~String()@plt>
    0x2964aa9: lea    rdi,[rsp+0x98]
    0x2964ab1: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964ab6: mov    rdi,rbp
    0x2964ab9: mov    rsi,rax
    0x2964abc: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964ac1: mov    rbp,rax
    0x2964ac4: lea    rdi,[rsp+0x18]
    0x2964ac9: mov    rsi,rbx
    0x2964acc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964ad1: lea    rdi,[rsp+0x18]
    0x2964ad6: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964adb: mov    rdi,rbp
    0x2964ade: mov    rsi,rax
    0x2964ae1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964ae6: jmp    2964b4d
    0x2964ae8: lea    rsi,[rip+0x5d1409]        # 2f35ef8 <typeinfo name for FAutoVariable<bool, GameCore::Game::Archaeology>+0x88>
    0x2964aef: lea    rdi,[rsp+0x18]
    0x2964af4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964af9: lea    rsi,[rsp+0x18]
    0x2964afe: mov    rdi,rbp
    0x2964b01: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2964b06: lea    rdi,[rsp+0x18]
    0x2964b0b: call   1e2f960 <Localization::String::~String()@plt>
    0x2964b10: lea    rdi,[rsp+0x98]
    0x2964b18: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964b1d: mov    rdi,rbp
    0x2964b20: mov    rsi,rax
    0x2964b23: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964b28: mov    rbp,rax
    0x2964b2b: lea    rdi,[rsp+0x18]
    0x2964b30: mov    rsi,rbx
    0x2964b33: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2964b38: lea    rdi,[rsp+0x18]
    0x2964b3d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2964b42: mov    rdi,rbp
    0x2964b45: mov    rsi,rax
    0x2964b48: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2964b4d: lea    rdi,[rsp+0x18]
    0x2964b52: call   1e2f960 <Localization::String::~String()@plt>
    0x2964b57: lea    rdi,[rsp+0x118]
    0x2964b5f: call   1e2f960 <Localization::String::~String()@plt>
    0x2964b64: lea    rdi,[rsp+0x98]
    0x2964b6c: call   1e2f960 <Localization::String::~String()@plt>
    0x2964b71: add    rsp,0x198
    0x2964b78: pop    rbx
    0x2964b79: pop    r12
    0x2964b7b: pop    r13
    0x2964b7d: pop    r14
    0x2964b7f: pop    r15
    0x2964b81: pop    rbp
    0x2964b82: ret
    0x2964b83: jmp    2964bcb
    0x2964b85: jmp    2964ba5
    0x2964b87: jmp    2964bcb
    0x2964b89: jmp    2964bcb
    0x2964b8b: jmp    2964ba5
    0x2964b8d: jmp    2964bcb
    0x2964b8f: jmp    2964bcb
    0x2964b91: jmp    2964ba5
    0x2964b93: jmp    2964bcb
    0x2964b95: jmp    2964bcb
    0x2964b97: jmp    2964ba5
    0x2964b99: jmp    2964bcb
    0x2964b9b: jmp    2964ba5
    0x2964b9d: jmp    2964ba5
    0x2964b9f: jmp    2964ba5
    0x2964ba1: jmp    2964ba5
    0x2964ba3: jmp    2964bcb
    0x2964ba5: mov    rbx,rax
    0x2964ba8: lea    rdi,[rsp+0x18]
    0x2964bad: call   1e2f960 <Localization::String::~String()@plt>
    0x2964bb2: jmp    2964bce
    0x2964bb4: jmp    2964bcb
    0x2964bb6: jmp    2964bcb
    0x2964bb8: jmp    2964bcb
    0x2964bba: jmp    2964bcb
    0x2964bbc: jmp    2964bcb
    0x2964bbe: jmp    2964bcb
    0x2964bc0: jmp    2964bcb
    0x2964bc2: jmp    2964bcb
    0x2964bc4: mov    rbx,rax
    0x2964bc7: jmp    2964bdb
    0x2964bc9: jmp    2964bcb
    0x2964bcb: mov    rbx,rax
    0x2964bce: lea    rdi,[rsp+0x118]
    0x2964bd6: call   1e2f960 <Localization::String::~String()@plt>
    0x2964bdb: lea    rdi,[rsp+0x98]
    0x2964be3: call   1e2f960 <Localization::String::~String()@plt>
    0x2964be8: mov    rdi,rbx
    0x2964beb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29646c0";
}
#endif // XP2 scaffold
