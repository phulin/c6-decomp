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
