#include "xp2/GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "xp2/GameCore/Unit/Commands/Request.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d7d070
GameCore::Unit::Commands::Request ActivateGreatPerson::MakeRequest() {
    /* XP2 assembly
    0x2d7d070: push   r14
    0x2d7d072: push   rbx
    0x2d7d073: push   rax
    0x2d7d074: mov    rbx,rdi
    0x2d7d077: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d7d07c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d7d081: mov    rcx,QWORD PTR [rax]
    0x2d7d084: mov    esi,0x165502d8
    0x2d7d089: mov    rdi,rax
    0x2d7d08c: call   QWORD PTR [rcx+0x90]
    0x2d7d092: mov    DWORD PTR [rbx],eax
    0x2d7d094: mov    rax,rbx
    0x2d7d097: add    rsp,0x8
    0x2d7d09b: pop    rbx
    0x2d7d09c: pop    r14
    0x2d7d09e: ret
    0x2d7d09f: mov    r14,rax
    0x2d7d0a2: mov    rdi,rbx
    0x2d7d0a5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d7d0aa: mov    rdi,r14
    0x2d7d0ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d7d070);
}

// XP2 pending 0x2d7d1d0
ActivateGreatPerson::~ActivateGreatPerson() {
    /* XP2 assembly
    0x2d7d1d0: push   rbx
    0x2d7d1d1: mov    rbx,rdi
    0x2d7d1d4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d7d1d9: mov    rdi,rbx
    0x2d7d1dc: pop    rbx
    0x2d7d1dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d7d1d0);
}

} // namespace xp2::GameCore::Unit::Commands
