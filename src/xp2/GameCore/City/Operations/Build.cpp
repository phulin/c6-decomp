#include "xp2/GameCore/City/Operations/Build.hpp"

namespace xp2::GameCore::City::Operations {

// XP2 pending 0x28219d0
GameCore::City::Operations::Build * Build::Create() {
    /* XP2 assembly
    0x28219d0: push   rbx
    0x28219d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28219d6: lea    rdx,[rip+0x6f7549]        # 2f18f26 <typeinfo name for GameCore::City::Operations::Build+0xa6>
    0x28219dd: mov    edi,0x10
    0x28219e2: mov    ecx,0x67
    0x28219e7: mov    r8d,0x33
    0x28219ed: xor    r9d,r9d
    0x28219f0: mov    esi,eax
    0x28219f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28219f7: mov    rbx,rax
    0x28219fa: mov    rdi,rbx
    0x28219fd: call   1f7c3b0 <GameCore::City::Operations::Build::Build()@plt>
    0x2821a02: mov    rax,rbx
    0x2821a05: pop    rbx
    0x2821a06: ret
    */
    xp2::unimplemented(0x28219d0);
}

// XP2 pending 0x2821a10
Build::Build() {
    /* XP2 assembly
    0x2821a10: push   rbx
    0x2821a11: mov    rbx,rdi
    0x2821a14: call   1edf050 <GameCore::City::Operations::BaseHandler::BaseHandler()@plt>
    0x2821a19: mov    rax,QWORD PTR [rip+0x12ee088]        # 3b0faa8 <vtable for GameCore::City::Operations::Build+0x554b8>
    0x2821a20: add    rax,0x10
    0x2821a24: mov    QWORD PTR [rbx],rax
    0x2821a27: mov    DWORD PTR [rbx+0xc],0x2c0f4a46
    0x2821a2e: pop    rbx
    0x2821a2f: ret
    */
    xp2::unimplemented(0x2821a10);
}

// XP2 pending 0x2822a90
Build::~Build() {
    /* XP2 assembly
    0x2822a90: push   rbx
    0x2822a91: mov    rbx,rdi
    0x2822a94: call   1e00830 <GameCore::City::Operations::BaseHandler::~BaseHandler()@plt>
    0x2822a99: mov    rdi,rbx
    0x2822a9c: pop    rbx
    0x2822a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2822a90);
}

// XP2 pending 0x270c060
Build::ClassParameters::ClassParameters(Build::ClassParameters &&) {
    /* XP2 assembly
    0x270c060: push   r14
    0x270c062: push   rbx
    0x270c063: push   rax
    0x270c064: mov    rbx,rsi
    0x270c067: mov    r14,rdi
    0x270c06a: call   1f08950 <GameCore::SharedParameters::Instance::Instance(GameCore::SharedParameters::Instance const&)@plt>
    0x270c06f: mov    rax,QWORD PTR [rip+0x13f9e6a]        # 3b05ee0 <vtable for GameCore::City::Operations::Build::ClassParameters+0x4b878>
    0x270c076: add    rax,0x10
    0x270c07a: mov    QWORD PTR [r14],rax
    0x270c07d: mov    rax,QWORD PTR [rbx+0x1c]
    0x270c081: mov    QWORD PTR [r14+0x1c],rax
    0x270c085: movups xmm0,XMMWORD PTR [rbx+0xc]
    0x270c089: movups XMMWORD PTR [r14+0xc],xmm0
    0x270c08e: lea    rdi,[r14+0x24]
    0x270c092: add    rbx,0x24
    0x270c096: mov    rsi,rbx
    0x270c099: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x270c09e: add    rsp,0x8
    0x270c0a2: pop    rbx
    0x270c0a3: pop    r14
    0x270c0a5: ret
    0x270c0a6: mov    rbx,rax
    0x270c0a9: mov    rdi,r14
    0x270c0ac: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x270c0b1: mov    rdi,rbx
    0x270c0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270c060);
}

// XP2 pending 0x270c0e0
Build::ClassParameters::ClassParameters(const Build::ClassParameters &) {
    /* XP2 assembly
    0x270c0e0: push   r14
    0x270c0e2: push   rbx
    0x270c0e3: push   rax
    0x270c0e4: mov    rbx,rsi
    0x270c0e7: mov    r14,rdi
    0x270c0ea: call   1f08950 <GameCore::SharedParameters::Instance::Instance(GameCore::SharedParameters::Instance const&)@plt>
    0x270c0ef: mov    rax,QWORD PTR [rip+0x13f9dea]        # 3b05ee0 <vtable for GameCore::City::Operations::Build::ClassParameters+0x4b878>
    0x270c0f6: add    rax,0x10
    0x270c0fa: mov    QWORD PTR [r14],rax
    0x270c0fd: mov    rax,QWORD PTR [rbx+0x1c]
    0x270c101: mov    QWORD PTR [r14+0x1c],rax
    0x270c105: movups xmm0,XMMWORD PTR [rbx+0xc]
    0x270c109: movups XMMWORD PTR [r14+0xc],xmm0
    0x270c10e: lea    rdi,[r14+0x24]
    0x270c112: add    rbx,0x24
    0x270c116: mov    rsi,rbx
    0x270c119: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x270c11e: add    rsp,0x8
    0x270c122: pop    rbx
    0x270c123: pop    r14
    0x270c125: ret
    0x270c126: mov    rbx,rax
    0x270c129: mov    rdi,r14
    0x270c12c: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x270c131: mov    rdi,rbx
    0x270c134: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x270c0e0);
}

// XP2 pending 0x28218c0
bool Build::ClassParameters::Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const {
    /* XP2 assembly
    0x28218c0: xor    eax,eax
    0x28218c2: ret
    */
    xp2::unimplemented(0x28218c0);
}

// XP2 pending 0x2822a70
Build::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2822a70: push   rbx
    0x2822a71: mov    rbx,rdi
    0x2822a74: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2822a79: mov    rdi,rbx
    0x2822a7c: pop    rbx
    0x2822a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2822a70);
}

// XP2 pending 0x2861a80
Build::ClassParameters & Build::ClassParameters::operator=(Build::ClassParameters &&) {
    /* XP2 assembly
    0x2861a80: push   r14
    0x2861a82: push   rbx
    0x2861a83: push   rax
    0x2861a84: mov    r14,rsi
    0x2861a87: mov    rbx,rdi
    0x2861a8a: call   1ea80c0 <GameCore::SharedParameters::Instance::operator=(GameCore::SharedParameters::Instance const&)@plt>
    0x2861a8f: mov    rax,QWORD PTR [r14+0x1c]
    0x2861a93: mov    QWORD PTR [rbx+0x1c],rax
    0x2861a97: movups xmm0,XMMWORD PTR [r14+0xc]
    0x2861a9c: movups XMMWORD PTR [rbx+0xc],xmm0
    0x2861aa0: mov    rax,QWORD PTR [r14+0x24]
    0x2861aa4: mov    QWORD PTR [rbx+0x24],rax
    0x2861aa8: mov    rax,rbx
    0x2861aab: add    rsp,0x8
    0x2861aaf: pop    rbx
    0x2861ab0: pop    r14
    0x2861ab2: ret
    */
    xp2::unimplemented(0x2861a80);
}

// XP2 pending 0x2861b50
Build::ClassParameters & Build::ClassParameters::operator=(const Build::ClassParameters &) {
    /* XP2 assembly
    0x2861b50: push   r14
    0x2861b52: push   rbx
    0x2861b53: push   rax
    0x2861b54: mov    r14,rsi
    0x2861b57: mov    rbx,rdi
    0x2861b5a: call   1ea80c0 <GameCore::SharedParameters::Instance::operator=(GameCore::SharedParameters::Instance const&)@plt>
    0x2861b5f: movups xmm0,XMMWORD PTR [r14+0xc]
    0x2861b64: movups xmm1,XMMWORD PTR [r14+0x1c]
    0x2861b69: movups XMMWORD PTR [rbx+0xc],xmm0
    0x2861b6d: movups XMMWORD PTR [rbx+0x1c],xmm1
    0x2861b71: mov    rax,rbx
    0x2861b74: add    rsp,0x8
    0x2861b78: pop    rbx
    0x2861b79: pop    r14
    0x2861b7b: ret
    */
    xp2::unimplemented(0x2861b50);
}

} // namespace xp2::GameCore::City::Operations
