#include "Platform/SimpleTimer.hpp"
#include "GameCore/Stopwatch.hpp"
#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/DatabaseLogger.hpp"

#include <memory>
#include <type_traits>
#include <stdexcept>
#include <vector>

namespace {
void check(bool ok) {
    if (!ok) throw std::runtime_error("XP2 diagnostic state mismatch");
}

void timer() {
    Platform::SimpleTimer counter;
    const auto previous = counter.start();
    const double peek = counter.Peek();
    check(peek >= 0 && previous == counter.start());
    const double marked = counter.Mark();
    check(marked >= peek && marked == std::chrono::duration<double>(counter.start() - previous).count());
    const auto before = std::chrono::steady_clock::now();
    counter.Reset();
    check(counter.start() >= before && counter.start() <= std::chrono::steady_clock::now());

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

void native_constructors_and_peek() {
    const double t0 = GameCore::Stopwatch::PeekTimer();
    check(t0 >= 0.0 && GameCore::Stopwatch::PeekTimer() >= t0 &&
          GameCore::Stopwatch::GetTimerDelta(t0 - 1.5) >= 1.5 &&
          GameCore::Stopwatch::GetTimerDelta(t0 + 1.5) <= -1.4);

    GameCore::Stopwatch::SetGlobalEnabled(true);
    {
        GameCore::Stopwatch a(0.25, "thresh-path", 9, L"perf.log", 3, false, true);
        check(a.nesting == 0 && a.threshold == 0.25 && std::string_view(a.message) == "thresh-path" &&
              a.id == 9 && std::wstring_view(a.path) == L"perf.log" && !a.log_file &&
              a.flags == 3 && !a.disabled && a.show_nesting && a.send_event && a.started &&
              a.start_time >= t0);

        auto* fake_log = reinterpret_cast<GameCore::Interfaces::ILogFile1*>(0x1234);
        GameCore::Stopwatch b(fake_log, "log-only", 0, false, false);
        check(b.nesting == 1 && b.threshold == -1.0 && std::string_view(b.message) == "log-only" &&
              b.id == 0 && !b.path && b.log_file == fake_log && b.flags == 0 &&
              !b.disabled && !b.show_nesting && !b.send_event && b.started);

        GameCore::Stopwatch c(0.5, fake_log, "thresh-log", 4, true, true);
        check(c.nesting == 2 && c.threshold == 0.5 && std::string_view(c.message) == "thresh-log" &&
              c.id == 4 && !c.path && c.log_file == fake_log && c.flags == 0 &&
              c.disabled && c.show_nesting && c.send_event && !c.started);

        b.End();
        check(b.GetDeltaInSeconds() >= 0.0);
    }
    GameCore::Stopwatch reset_check(0.0, nullptr, 0, nullptr, 0, true, false);
    check(reset_check.nesting == 0);
}

void database() {
    int order = 0;
    GameCore::DatabaseLogger::Logging logging{
        [&](auto hash, auto file, int flags, bool option) {
            check(order++ == 0 && hash == 219963701 && std::wstring_view(file) == L"Database.log" &&
                  flags == 5 && !option);
        },
        [&](auto hash, bool enabled) { check(order++ == 1 && hash == 219963701 && enabled); }};
    static_assert(sizeof(Database::IDatabaseLogger) == 8 && std::is_abstract_v<Database::IDatabaseLogger>);
    static_assert(sizeof(GameCore::DatabaseLogger) == 16);
    auto logger = std::make_unique<GameCore::DatabaseLogger>(logging, "rules");
    check(order == 2 && std::string_view(logger->context) == "rules");
    std::unique_ptr<Database::IDatabaseLogger> owner = std::move(logger);
    owner.reset();
    check(order == 2);
}
} // namespace

int main() {
    timer();
    native_constructors_and_peek();
    database();
    GameCore::Unit::Commands::NameUnit::ClassParameters params;
    params.SetModifiers(0xffffffff);
    check(params.toString() == "uiModifiers: 4294967295");
}

// XP2 test 0x2a0d780 Stopwatch::SetDisabled
// XP2 test 0x2d522f0 Stopwatch::Log
// XP2 test 0x2d525d0 Stopwatch::SetLoggingDepth
