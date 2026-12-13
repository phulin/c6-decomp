
#include "c6/stopwatch.hpp"
#include "c6/shared_parameters.hpp"
#include "c6/database_logger.hpp"
#include "c6/game_effects_database_writer.hpp"

#include <stdexcept>
#include <vector>

namespace {
void check(bool ok) {
    if (!ok) throw std::runtime_error("XP2 diagnostic state mismatch");
}

void timer() {
    using c6::Stopwatch;
    std::vector<double> log;
    double now = 3.0;
    Stopwatch::Timer clock{[&] { return now; },
        [&](const Stopwatch& watch, const char* text, double interval) {
            check(watch.data0 == 12 && std::string_view(text) == "second");
            log.push_back(interval);
        }};
    Stopwatch::SetGlobalDisabled(true);
    check(!Stopwatch::GetGlobalEnabled());
    {
        Stopwatch outer(clock, "first", 7, L"timer", 5, false, true);
        check(!outer.started && outer.nesting == 0 && outer.send_event && outer.flags == 5 &&
              outer.threshold == -1 && outer.GetDeltaInSeconds() == 0);
        Stopwatch::SetGlobalEnabled(true);
        check(!Stopwatch::GetGlobalDisabled());
        outer.End();
        outer.Start();
        outer.SetMessage("second");
        outer.SetData0(12);
        Stopwatch inner(clock, nullptr, 0, nullptr, 0, true, false);
        check(inner.nesting == 1 && !inner.started && !inner.send_event);
        now = 4.25;
        outer.End();
        check(outer.GetDeltaInSeconds() == 1.25);
        now = 5;
    }
    check(log == std::vector<double>{1.25, 2.0});
    Stopwatch last(clock, nullptr, 0, nullptr, 0, true, false);
    check(last.nesting == 0);
}

void database() {
    int order = 0;
    c6::DatabaseLogger::Logging logging{
        [&](auto hash, auto file, int flags, bool option) {
            check(order++ == 0 && hash == 219963701 && std::wstring_view(file) == L"Database.log" &&
                  flags == 5 && !option);
        },
        [&](auto hash, bool enabled) { check(order++ == 1 && hash == 219963701 && enabled); }};
    c6::DatabaseLogger logger(logging, "rules");
    check(order == 2 && std::string_view(logger.context) == "rules");
    using Writer = c6::modifiers::DatabaseWriter;
    Writer empty(nullptr);
    check(!empty.db && !empty.types && !empty.effects && !empty.arguments);
    std::vector<std::string> sql;
    Writer::Connection db = [&](const char* text, int length) -> Writer::Query {
        check(length == -1);
        sql.emplace_back(text);
        if (sql.size() == 2) return {};
        return std::make_unique<Writer::Statement>();
    };
    Writer writer(&db);
    check(writer.types && !writer.effects && writer.arguments && sql.size() == 3 &&
          sql[0] == "INSERT OR IGNORE INTO Types(Type,Kind) VALUES(?,?)" &&
          sql[1].ends_with("SupportsRemove) VALUES(?,?,?,?,?,?,?,?)") &&
          sql[2].ends_with("Description) VALUES(?,?,?,?,?,?,?,?,?,?)"));
}
} // namespace

int main() {
    timer();
    database();
    GameCore::SharedParameters::Instance params;
    params.SetModifiers(0xffffffff);
    check(params.toString() == "uiModifiers: 4294967295");
}

#if 0 // XP2 scaffold
// GameCore::Stopwatch
// XP2 test 0x2d52180
void test_0x2d52180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d52180";
}
// XP2 test 0x2d521d0
void test_0x2d521d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d521d0";
}
// XP2 test 0x2d52230
void test_0x2d52230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d52230";
}
// XP2 test 0x2a0d780
void test_0x2a0d780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a0d780";
}
// XP2 test 0x2d52600
void test_0x2d52600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d52600";
}
// XP2 test 0x2d52610
void test_0x2d52610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d52610";
}
// XP2 test 0x2d525d0
void test_0x2d525d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d525d0";
}
// XP2 test 0x2d522f0
void test_0x2d522f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d522f0";
}
#endif // XP2 scaffold
