#include "GameCore/Stopwatch.hpp"
#include "GameCore/SharedParameters.hpp"
#include "GameCore/DatabaseLogger.hpp"
#include "GameEffects/DatabaseWriter.hpp"

#include <stdexcept>
#include <vector>

namespace {
void check(bool ok) {
    if (!ok) throw std::runtime_error("XP2 diagnostic state mismatch");
}

void timer() {
    std::vector<double> log;
    double now = 3.0;
    GameCore::Stopwatch::Timer clock{[&] { return now; },
        [&](const GameCore::Stopwatch& watch, const char* text, double interval) {
            check(watch.data0 == 12 && std::string_view(text) == "second");
            log.push_back(interval);
        }};
    GameCore::Stopwatch::SetGlobalDisabled(true);
    check(!GameCore::Stopwatch::GetGlobalEnabled());
    {
        GameCore::Stopwatch outer(clock, "first", 7, L"timer", 5, false, true);
        check(!outer.started && outer.nesting == 0 && outer.send_event && outer.flags == 5 &&
              outer.threshold == -1 && outer.GetDeltaInSeconds() == 0);
        GameCore::Stopwatch::SetGlobalEnabled(true);
        check(!GameCore::Stopwatch::GetGlobalDisabled());
        outer.End();
        outer.Start();
        outer.SetMessage("second");
        outer.SetData0(12);
        GameCore::Stopwatch inner(clock, nullptr, 0, nullptr, 0, true, false);
        check(inner.nesting == 1 && !inner.started && !inner.send_event);
        now = 4.25;
        outer.End();
        check(outer.GetDeltaInSeconds() == 1.25);
        now = 5;
    }
    check(log == std::vector<double>{1.25, 2.0});
    GameCore::Stopwatch last(clock, nullptr, 0, nullptr, 0, true, false);
    check(last.nesting == 0);
}

void database() {
    int order = 0;
    GameCore::DatabaseLogger::Logging logging{
        [&](auto hash, auto file, int flags, bool option) {
            check(order++ == 0 && hash == 219963701 && std::wstring_view(file) == L"Database.log" &&
                  flags == 5 && !option);
        },
        [&](auto hash, bool enabled) { check(order++ == 1 && hash == 219963701 && enabled); }};
    GameCore::DatabaseLogger logger(logging, "rules");
    check(order == 2 && std::string_view(logger.context) == "rules");
    using Writer = GameEffects::DatabaseWriter;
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

// XP2 test 0x2a0d780 Stopwatch::SetDisabled
// XP2 test 0x2d52180 Stopwatch::Stopwatch
// XP2 test 0x2d521d0 Stopwatch::Stopwatch
// XP2 test 0x2d52230 Stopwatch::Stopwatch
// XP2 test 0x2d522f0 Stopwatch::Log
// XP2 test 0x2d525d0 Stopwatch::SetLoggingDepth
// XP2 test 0x2d52600 Stopwatch::PeekTimer
// XP2 test 0x2d52610 Stopwatch::GetTimerDelta
