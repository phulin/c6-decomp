#include "xp2/GameCore/Unit/Commands/Wake.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d92060
void Wake::Register() {
    /* XP2 assembly
    0x2d92060: push   r14
    0x2d92062: push   rbx
    0x2d92063: sub    rsp,0x68
    0x2d92067: xorps  xmm0,xmm0
    0x2d9206a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d9206f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d92074: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d92079: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d9207e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d92083: movaps XMMWORD PTR [rsp],xmm0
    0x2d92087: mov    QWORD PTR [rsp+0x60],0x0
    0x2d92090: mov    rdi,rsp
    0x2d92093: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d92098: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d9209d: mov    rbx,rax
    0x2d920a0: mov    rax,QWORD PTR [rbx]
    0x2d920a3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d920aa: call   1e2e3b0 <GameCore::Unit::Commands::Wake::Create()@plt>
    0x2d920af: mov    rdi,rbx
    0x2d920b2: mov    rsi,rax
    0x2d920b5: call   r14
    0x2d920b8: mov    rdi,rsp
    0x2d920bb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d920c0: add    rsp,0x68
    0x2d920c4: pop    rbx
    0x2d920c5: pop    r14
    0x2d920c7: ret
    0x2d920c8: mov    rbx,rax
    0x2d920cb: mov    rdi,rsp
    0x2d920ce: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d920d3: mov    rdi,rbx
    0x2d920d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d92060);
}

// XP2 pending 0x2d920e0
GameCore::Unit::Commands::Wake * Wake::Create() {
    /* XP2 assembly
    0x2d920e0: push   rbx
    0x2d920e1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d920e6: lea    rdx,[rip+0x202395]        # 2f94482 <typeinfo name for GameCore::Unit::Commands::Upgrade+0x22>
    0x2d920ed: mov    edi,0x10
    0x2d920f2: mov    ecx,0x11
    0x2d920f7: mov    r8d,0x33
    0x2d920fd: xor    r9d,r9d
    0x2d92100: mov    esi,eax
    0x2d92102: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d92107: mov    rbx,rax
    0x2d9210a: mov    rdi,rbx
    0x2d9210d: call   1e2a250 <GameCore::Unit::Commands::Wake::Wake()@plt>
    0x2d92112: mov    rax,rbx
    0x2d92115: pop    rbx
    0x2d92116: ret
    */
    xp2::unimplemented(0x2d920e0);
}

// XP2 pending 0x2d921f0
Wake::~Wake() {
    /* XP2 assembly
    0x2d921f0: push   rbx
    0x2d921f1: mov    rbx,rdi
    0x2d921f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d921f9: mov    rdi,rbx
    0x2d921fc: pop    rbx
    0x2d921fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d921f0);
}

} // namespace xp2::GameCore::Unit::Commands
