
#include "c6/stopwatch.hpp"

namespace c6 {

// Linux XP2 RVA 0x2d520f0
Stopwatch::Stopwatch(Timer& clock, const char* text, std::uint32_t tag, const wchar_t* file,
                     std::uint32_t options, bool disable, bool show)
    : timer(clock), message(text), id(tag), path(file), flags(options), nesting(depth++),
      disabled(disable), show_nesting(show), send_event(tag != 0) {
    Start();
}

// Linux XP2 RVA 0x2d52290
Stopwatch::~Stopwatch() {
    End();
    --depth;
}

// Linux XP2 RVA 0x2d52150
void Stopwatch::Start() {
    if (global_disabled || disabled) return;
    start_time = timer.peek();
    started = true;
}

// Linux XP2 RVA 0x2d522b0
void Stopwatch::End() {
    if (global_disabled || disabled || !started) return;
    seconds = timer.peek() - start_time;
    if (timer.log) timer.log(*this, message, seconds);
}

// Linux XP2 RVA 0x2b5cb20
void Stopwatch::SetMessage(const char* value) { message = value; }
// Linux XP2 RVA 0x2b5cb30
void Stopwatch::SetData0(std::int32_t value) { data0 = value; }
// Linux XP2 RVA 0x2d525a0
double Stopwatch::GetDeltaInSeconds() const { return seconds; }
// Linux XP2 RVA 0x2d525b0
void Stopwatch::SetGlobalDisabled(bool value) { global_disabled = value; }
// Linux XP2 RVA 0x2d525c0
void Stopwatch::SetGlobalEnabled(bool value) { global_disabled = !value; }
// Linux XP2 RVA 0x2d525e0
bool Stopwatch::GetGlobalDisabled() { return global_disabled; }
// Linux XP2 RVA 0x2d525f0
bool Stopwatch::GetGlobalEnabled() { return !global_disabled; }

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Stopwatch
// XP2 pending 0x2d52180
GameCore::Stopwatch::Stopwatch(double dtsecondsThreshold, const char * szMessage, const uint nID, const Types::IOPath * szLogFile, uint logFlags, bool bDisable, bool bShowNesting) {
    throw "TODO: reconstruct 0x2d52180";
}
// XP2 pending 0x2d521d0
GameCore::Stopwatch::Stopwatch(GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting) {
    throw "TODO: reconstruct 0x2d521d0";
}
// XP2 pending 0x2d52230
GameCore::Stopwatch::Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1 * pkLogFile, const char * szMessage, const uint nID, bool bDisable, bool bShowNesting) {
    throw "TODO: reconstruct 0x2d52230";
}
// XP2 pending 0x2a0d780
void GameCore::Stopwatch::SetDisabled(bool bState) {
    throw "TODO: reconstruct 0x2a0d780";
}
// XP2 pending 0x2d52600
GameCore::Stopwatch::TimerValueType GameCore::Stopwatch::PeekTimer() {
    throw "TODO: reconstruct 0x2d52600";
}
// XP2 pending 0x2d52610
GameCore::Stopwatch::TimerValueType GameCore::Stopwatch::GetTimerDelta(double dFrom) {
    throw "TODO: reconstruct 0x2d52610";
}
// XP2 pending 0x2d525d0
void GameCore::Stopwatch::SetLoggingDepth(int iDepth) {
    throw "TODO: reconstruct 0x2d525d0";
}
// XP2 pending 0x2d522f0
void GameCore::Stopwatch::Log(const char * szMessage, double dtSeconds) {
    throw "TODO: reconstruct 0x2d522f0";
}
#endif // XP2 scaffold
