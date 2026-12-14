#include "xp2/GameCore/Diplomacy/Action/SetWarState.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x29105a0
SetWarState::SetWarState(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x29105a0: push   rbx
    0x29105a1: mov    rbx,rdi
    0x29105a4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x29105a9: mov    rax,QWORD PTR [rip+0x11fd590]        # 3b0db40 <vtable for GameCore::Diplomacy::Action::SetWarState+0x49a10>
    0x29105b0: add    rax,0x10
    0x29105b4: mov    QWORD PTR [rbx],rax
    0x29105b7: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x29105be: mov    BYTE PTR [rbx+0x2c],0x0
    0x29105c2: pop    rbx
    0x29105c3: ret
    */
    xp2::unimplemented(0x29105a0);
}

// XP2 pending 0x2910c00
SetWarState::~SetWarState() {
    /* XP2 assembly
    0x2910c00: push   rbx
    0x2910c01: mov    rbx,rdi
    0x2910c04: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910c09: mov    rdi,rbx
    0x2910c0c: pop    rbx
    0x2910c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2910c00);
}

} // namespace xp2::GameCore::Diplomacy::Action
