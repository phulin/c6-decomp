#include "xp2/GameCore/Unit/Commands/Cancel.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7ef70
void Cancel::Register() {
    /* XP2 assembly
    0x2d7ef70: push   r14
    0x2d7ef72: push   rbx
    0x2d7ef73: sub    rsp,0x68
    0x2d7ef77: xorps  xmm0,xmm0
    0x2d7ef7a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d7ef7f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d7ef84: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d7ef89: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d7ef8e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d7ef93: movaps XMMWORD PTR [rsp],xmm0
    0x2d7ef97: mov    QWORD PTR [rsp+0x60],0x0
    0x2d7efa0: mov    rdi,rsp
    0x2d7efa3: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d7efa8: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d7efad: mov    rbx,rax
    0x2d7efb0: mov    rax,QWORD PTR [rbx]
    0x2d7efb3: mov    r14,QWORD PTR [rax+0xc0]
    0x2d7efba: call   1ec9210 <GameCore::Unit::Commands::Cancel::Create()@plt>
    0x2d7efbf: mov    rdi,rbx
    0x2d7efc2: mov    rsi,rax
    0x2d7efc5: call   r14
    0x2d7efc8: mov    rdi,rsp
    0x2d7efcb: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7efd0: add    rsp,0x68
    0x2d7efd4: pop    rbx
    0x2d7efd5: pop    r14
    0x2d7efd7: ret
    0x2d7efd8: mov    rbx,rax
    0x2d7efdb: mov    rdi,rsp
    0x2d7efde: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d7efe3: mov    rdi,rbx
    0x2d7efe6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d7ef70);
}

// XP2 pending 0x2d7eff0
GameCore::Unit::Commands::Cancel * Cancel::Create() {
    /* XP2 assembly
    0x2d7eff0: push   rbx
    0x2d7eff1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d7eff6: lea    rdx,[rip+0x212801]        # 2f917fe <typeinfo name for GameCore::Unit::Commands::BuildingProduction+0x2e>
    0x2d7effd: mov    edi,0x10
    0x2d7f002: mov    ecx,0x10
    0x2d7f007: mov    r8d,0x33
    0x2d7f00d: xor    r9d,r9d
    0x2d7f010: mov    esi,eax
    0x2d7f012: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d7f017: mov    rbx,rax
    0x2d7f01a: mov    rdi,rbx
    0x2d7f01d: call   1f314d0 <GameCore::Unit::Commands::Cancel::Cancel()@plt>
    0x2d7f022: mov    rax,rbx
    0x2d7f025: pop    rbx
    0x2d7f026: ret
    */
    xp2::unimplemented(0x2d7eff0);
}

// XP2 pending 0x2d7f110
Cancel::~Cancel() {
    /* XP2 assembly
    0x2d7f110: push   rbx
    0x2d7f111: mov    rbx,rdi
    0x2d7f114: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7f119: mov    rdi,rbx
    0x2d7f11c: pop    rbx
    0x2d7f11d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7f110);
}

} // namespace xp2::GameCore::Unit::Commands
