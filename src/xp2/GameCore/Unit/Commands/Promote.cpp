#include "xp2/GameCore/Unit/Commands/Promote.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8f910
void Promote::Register() {
    /* XP2 assembly
    0x2d8f910: push   r14
    0x2d8f912: push   rbx
    0x2d8f913: sub    rsp,0x68
    0x2d8f917: xorps  xmm0,xmm0
    0x2d8f91a: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x2d8f91f: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x2d8f924: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2d8f929: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d8f92e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2d8f933: movaps XMMWORD PTR [rsp],xmm0
    0x2d8f937: mov    QWORD PTR [rsp+0x60],0x0
    0x2d8f940: mov    rdi,rsp
    0x2d8f943: call   1edd700 <GameCore::Unit::Commands::Manager::Manager()@plt>
    0x2d8f948: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2d8f94d: mov    rbx,rax
    0x2d8f950: mov    rax,QWORD PTR [rbx]
    0x2d8f953: mov    r14,QWORD PTR [rax+0xc0]
    0x2d8f95a: call   1f45c90 <GameCore::Unit::Commands::Promote::Create()@plt>
    0x2d8f95f: mov    rdi,rbx
    0x2d8f962: mov    rsi,rax
    0x2d8f965: call   r14
    0x2d8f968: mov    rdi,rsp
    0x2d8f96b: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8f970: add    rsp,0x68
    0x2d8f974: pop    rbx
    0x2d8f975: pop    r14
    0x2d8f977: ret
    0x2d8f978: mov    rbx,rax
    0x2d8f97b: mov    rdi,rsp
    0x2d8f97e: call   1f432d0 <GameCore::Unit::Commands::Manager::~Manager()@plt>
    0x2d8f983: mov    rdi,rbx
    0x2d8f986: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d8f910);
}

// XP2 pending 0x2d8f990
GameCore::Unit::Commands::Promote * Promote::Create() {
    /* XP2 assembly
    0x2d8f990: push   rbx
    0x2d8f991: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d8f996: lea    rdx,[rip+0x204560]        # 2f93efd <typeinfo name for GameCore::Unit::Commands::ProjectProduction+0x2d>
    0x2d8f99d: mov    edi,0x10
    0x2d8f9a2: mov    ecx,0x18
    0x2d8f9a7: mov    r8d,0x33
    0x2d8f9ad: xor    r9d,r9d
    0x2d8f9b0: mov    esi,eax
    0x2d8f9b2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d8f9b7: mov    rbx,rax
    0x2d8f9ba: mov    rdi,rbx
    0x2d8f9bd: call   1f16b70 <GameCore::Unit::Commands::Promote::Promote()@plt>
    0x2d8f9c2: mov    rax,rbx
    0x2d8f9c5: pop    rbx
    0x2d8f9c6: ret
    */
    xp2::unimplemented(0x2d8f990);
}

// XP2 pending 0x2d90230
Promote::~Promote() {
    /* XP2 assembly
    0x2d90230: push   rbx
    0x2d90231: mov    rbx,rdi
    0x2d90234: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d90239: mov    rdi,rbx
    0x2d9023c: pop    rbx
    0x2d9023d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d90230);
}

// XP2 pending 0x2d90210
Promote::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2d90210: push   rbx
    0x2d90211: mov    rbx,rdi
    0x2d90214: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2d90219: mov    rdi,rbx
    0x2d9021c: pop    rbx
    0x2d9021d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d90210);
}

} // namespace xp2::GameCore::Unit::Commands
