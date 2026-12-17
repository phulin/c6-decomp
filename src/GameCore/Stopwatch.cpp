#include "GameCore/Stopwatch.hpp"

#include <chrono>

namespace GameCore {

Stopwatch::Stopwatch(Timer& clock, double threshold_seconds, GameCore::Interfaces::ILogFile1* file_log,
                     const char* text, std::uint32_t tag, const wchar_t* file,
                     std::uint32_t options, bool disable, bool show)
    : timer(clock), message(text), id(tag), path(file), log_file(file_log),
      threshold(threshold_seconds), flags(options), nesting(depth++),
      disabled(disable), show_nesting(show), send_event(tag != 0) {
    Start();
}

Stopwatch::Timer& Stopwatch::DefaultTimer() {
    static Timer timer{&Stopwatch::PeekTimer, {}};
    return timer;
}

// Linux XP2 RVA 0x2d520f0
Stopwatch::Stopwatch(Timer& clock, const char* text, std::uint32_t tag, const wchar_t* file,
                     std::uint32_t options, bool disable, bool show)
    : Stopwatch(clock, -1.0, nullptr, text, tag, file, options, disable, show) {}

// Linux XP2 RVA 0x2d52180
Stopwatch::Stopwatch(double dtsecondsThreshold, const char* szMessage, unsigned int nID,
                     const wchar_t* szLogFile, unsigned int logFlags, bool bDisable, bool bShowNesting)
    : Stopwatch(DefaultTimer(), dtsecondsThreshold, nullptr, szMessage, nID, szLogFile, logFlags,
                bDisable, bShowNesting) {}

// Linux XP2 RVA 0x2d521d0
Stopwatch::Stopwatch(GameCore::Interfaces::ILogFile1* pkLogFile, const char* szMessage, unsigned int nID,
                     bool bDisable, bool bShowNesting)
    : Stopwatch(DefaultTimer(), -1.0, pkLogFile, szMessage, nID, nullptr, 0, bDisable, bShowNesting) {}

// Linux XP2 RVA 0x2d52230
Stopwatch::Stopwatch(double dtsecondsThreshold, GameCore::Interfaces::ILogFile1* pkLogFile,
                     const char* szMessage, unsigned int nID, bool bDisable, bool bShowNesting)
    : Stopwatch(DefaultTimer(), dtsecondsThreshold, pkLogFile, szMessage, nID, nullptr, 0,
                bDisable, bShowNesting) {}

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

// XP2 pending 0x2a0d780
void Stopwatch::SetDisabled(bool bState) {
    /* XP2 assembly
    0x2a0d780: mov    BYTE PTR [rdi+0x41],sil
    0x2a0d784: ret
    */
    ::xp2::unimplemented(0x2a0d780);
}

// XP2 pending 0x2d522f0
void Stopwatch::Log(const char * szMessage, double dtSeconds) {
    /* XP2 assembly
    0x2d522f0: push   r15
    0x2d522f2: push   r14
    0x2d522f4: push   rbx
    0x2d522f5: sub    rsp,0xe0
    0x2d522fc: movaps xmm1,xmm0
    0x2d522ff: mov    r14,rsi
    0x2d52302: mov    rbx,rdi
    0x2d52305: mov    rax,QWORD PTR [rip+0xdc37cc]        # 3b15ad8 <GameCore::Stopwatch::ms_bGlobalDisable-0xeab74>
    0x2d5230c: mov    al,BYTE PTR [rax]
    0x2d5230e: or     al,BYTE PTR [rbx+0x41]
    0x2d52311: jne    2d524d9
    0x2d52317: ucomisd xmm1,QWORD PTR [rbx+0x28]
    0x2d5231c: jb     2d524d9
    0x2d52322: mov    rax,QWORD PTR [rip+0xdcebb7]        # 3b20ee0 <GameCore::Stopwatch::ms_iLoggingDepth-0xdf770>
    0x2d52329: mov    eax,DWORD PTR [rax]
    0x2d5232b: cmp    eax,0xffffffff
    0x2d5232e: je     2d52339
    0x2d52330: cmp    DWORD PTR [rbx+0x34],eax
    0x2d52333: jg     2d524d9
    0x2d52339: mov    rax,QWORD PTR [rbx+0x10]
    0x2d5233d: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d52341: test   rax,rax
    0x2d52344: lea    r15,[rip+0x236c59]        # 2f88fa4 <typeinfo name for GameCore::SharedParameters::Unit0+0x24>
    0x2d5234b: cmovne r15,rax
    0x2d5234f: test   rdi,rdi
    0x2d52352: movsd  QWORD PTR [rsp+0x10],xmm1
    0x2d52358: jne    2d52379
    0x2d5235a: test   r15,r15
    0x2d5235d: je     2d52379
    0x2d5235f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2d52364: mov    r8,QWORD PTR [rax]
    0x2d52367: mov    edx,DWORD PTR [rbx+0x30]
    0x2d5236a: xor    ecx,ecx
    0x2d5236c: mov    rdi,rax
    0x2d5236f: mov    rsi,r15
    0x2d52372: call   QWORD PTR [r8+0x50]
    0x2d52376: mov    rdi,rax
    0x2d52379: test   rdi,rdi
    0x2d5237c: je     2d523cf
    0x2d5237e: cmp    BYTE PTR [rbx+0x42],0x0
    0x2d52382: je     2d524e6
    0x2d52388: movsxd rax,DWORD PTR [rbx+0x34]
    0x2d5238c: mov    rcx,QWORD PTR [rdi]
    0x2d5238f: mov    r8,QWORD PTR [rcx+0x10]
    0x2d52393: movsd  xmm0,QWORD PTR [rbx+0x48]
    0x2d52398: test   rax,rax
    0x2d5239b: je     2d5250f
    0x2d523a1: mov    ecx,0x14
    0x2d523a6: sub    rcx,rax
    0x2d523a9: lea    rdx,[rip+0x236c70]        # 2f89020 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset>
    0x2d523b0: add    rcx,rdx
    0x2d523b3: cmp    eax,0x14
    0x2d523b6: cmovge rcx,rdx
    0x2d523ba: lea    rsi,[rip+0x236c4c]        # 2f8900d <typeinfo name for GameCore::SharedParameters::Unit0+0x8d>
    0x2d523c1: mov    al,0x2
    0x2d523c3: mov    rdx,r14
    0x2d523c6: movsd  xmm1,QWORD PTR [rsp+0x10]
    0x2d523cc: call   r8
    0x2d523cf: cmp    BYTE PTR [rbx+0x43],0x0
    0x2d523d3: je     2d524d9
    0x2d523d9: lea    rdi,[rsp+0x18]
    0x2d523de: mov    esi,0x431bb9e4
    0x2d523e3: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d523e8: lea    rdi,[rsp+0xa0]
    0x2d523f0: mov    esi,0x7607319a
    0x2d523f5: mov    rdx,r14
    0x2d523f8: call   1f1dd50 <GameCore::Reporting::Value::Value(unsigned int, char const*)@plt>
    0x2d523fd: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x2d52403: cvtsd2ss xmm0,xmm0
    0x2d52407: lea    rdi,[rsp+0x80]
    0x2d5240f: mov    esi,0x627be355
    0x2d52414: call   1f457f0 <GameCore::Reporting::Value::Value(unsigned int, float)@plt>
    0x2d52419: mov    edx,DWORD PTR [rbx+0x34]
    0x2d5241c: lea    rdi,[rsp+0x60]
    0x2d52421: mov    esi,0xebe79863
    0x2d52426: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2d5242b: mov    edx,DWORD PTR [rbx+0x8]
    0x2d5242e: lea    rdi,[rsp+0x40]
    0x2d52433: mov    esi,0xee2c9cc5
    0x2d52438: call   1f0fc70 <GameCore::Reporting::Value::Value(unsigned int, unsigned int)@plt>
    0x2d5243d: mov    edx,DWORD PTR [rbx+0x38]
    0x2d52440: lea    rdi,[rsp+0x20]
    0x2d52445: mov    esi,0x130801b7
    0x2d5244a: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2d5244f: mov    edx,DWORD PTR [rbx+0x3c]
    0x2d52452: lea    rbx,[rsp+0xc0]
    0x2d5245a: mov    esi,0x640f3121
    0x2d5245f: mov    rdi,rbx
    0x2d52462: call   1fa60b0 <GameCore::Reporting::Value::Value(unsigned int, int)@plt>
    0x2d52467: mov    rdi,QWORD PTR [rsp+0x18]
    0x2d5246c: mov    QWORD PTR [rsp],rbx
    0x2d52470: lea    rsi,[rsp+0xa0]
    0x2d52478: lea    rdx,[rsp+0x80]
    0x2d52480: lea    rcx,[rsp+0x60]
    0x2d52485: lea    r8,[rsp+0x40]
    0x2d5248a: lea    r9,[rsp+0x20]
    0x2d5248f: call   1fb3b10 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)@plt>
    0x2d52494: lea    rdi,[rsp+0xc0]
    0x2d5249c: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524a1: lea    rdi,[rsp+0x20]
    0x2d524a6: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524ab: lea    rdi,[rsp+0x40]
    0x2d524b0: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524b5: lea    rdi,[rsp+0x60]
    0x2d524ba: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524bf: lea    rdi,[rsp+0x80]
    0x2d524c7: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524cc: lea    rdi,[rsp+0xa0]
    0x2d524d4: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d524d9: add    rsp,0xe0
    0x2d524e0: pop    rbx
    0x2d524e1: pop    r14
    0x2d524e3: pop    r15
    0x2d524e5: ret
    0x2d524e6: mov    rcx,QWORD PTR [rdi]
    0x2d524e9: movsd  xmm0,QWORD PTR [rbx+0x48]
    0x2d524ee: lea    rsi,[rip+0x236b0b]        # 2f89000 <typeinfo name for GameCore::SharedParameters::Unit0+0x80>
    0x2d524f5: mov    al,0x2
    0x2d524f7: mov    rdx,r14
    0x2d524fa: movsd  xmm1,QWORD PTR [rsp+0x10]
    0x2d52500: call   QWORD PTR [rcx+0x10]
    0x2d52503: cmp    BYTE PTR [rbx+0x43],0x0
    0x2d52507: jne    2d523d9
    0x2d5250d: jmp    2d524d9
    0x2d5250f: lea    rsi,[rip+0x236aea]        # 2f89000 <typeinfo name for GameCore::SharedParameters::Unit0+0x80>
    0x2d52516: mov    al,0x2
    0x2d52518: mov    rdx,r14
    0x2d5251b: movsd  xmm1,QWORD PTR [rsp+0x10]
    0x2d52521: call   r8
    0x2d52524: cmp    BYTE PTR [rbx+0x43],0x0
    0x2d52528: jne    2d523d9
    0x2d5252e: jmp    2d524d9
    0x2d52530: mov    rbx,rax
    0x2d52533: lea    rdi,[rsp+0xc0]
    0x2d5253b: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d52540: jmp    2d52545
    0x2d52542: mov    rbx,rax
    0x2d52545: lea    rdi,[rsp+0x20]
    0x2d5254a: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d5254f: jmp    2d52554
    0x2d52551: mov    rbx,rax
    0x2d52554: lea    rdi,[rsp+0x40]
    0x2d52559: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d5255e: jmp    2d52563
    0x2d52560: mov    rbx,rax
    0x2d52563: lea    rdi,[rsp+0x60]
    0x2d52568: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d5256d: jmp    2d52572
    0x2d5256f: mov    rbx,rax
    0x2d52572: lea    rdi,[rsp+0x80]
    0x2d5257a: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d5257f: lea    rdi,[rsp+0xa0]
    0x2d52587: call   1f3b8d0 <GameCore::Reporting::Value::~Value()@plt>
    0x2d5258c: mov    rdi,rbx
    0x2d5258f: call   1f76d40 <_Unwind_Resume@plt>
    0x2d52594: mov    rbx,rax
    0x2d52597: jmp    2d5257f
    */
    ::xp2::unimplemented(0x2d522f0);
}

// XP2 pending 0x2d525d0
void Stopwatch::SetLoggingDepth(int iDepth) {
    /* XP2 assembly
    0x2d525d0: mov    rax,QWORD PTR [rip+0xdce909]        # 3b20ee0 <GameCore::Stopwatch::ms_iLoggingDepth-0xdf770>
    0x2d525d7: mov    DWORD PTR [rax],edi
    0x2d525d9: ret
    */
    ::xp2::unimplemented(0x2d525d0);
}

// Linux XP2 RVA 0x2d52600
Stopwatch::TimerValueType Stopwatch::PeekTimer() {
    static const auto start = std::chrono::steady_clock::now();
    return std::chrono::duration<TimerValueType>(std::chrono::steady_clock::now() - start).count();
}

// Linux XP2 RVA 0x2d52610
Stopwatch::TimerValueType Stopwatch::GetTimerDelta(double dFrom) {
    return PeekTimer() - dFrom;
}

} // namespace GameCore
