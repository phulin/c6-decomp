#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game::Component {

// XP2 pending 0x2976d30
IInstance::IInstance() {
    /* XP2 assembly
    0x2976d30: push   rbx
    0x2976d31: mov    rbx,rdi
    0x2976d34: call   1e2cfb0 <CoreComponent<GameCore::Game::IInstance>::CoreComponent()@plt>
    0x2976d39: mov    rax,QWORD PTR [rip+0x11928a0]        # 3b095e0 <vtable for GameCore::Game::Component::IInstance+0x40c80>
    0x2976d40: add    rax,0x10
    0x2976d44: mov    QWORD PTR [rbx],rax
    0x2976d47: pop    rbx
    0x2976d48: ret
    */
    xp2::unimplemented(0x2976d30);
}

// XP2 pending 0x2976d50
// XP2 pending 0x2976d60
IInstance::~IInstance() {
    /* XP2 assembly
    0x2976d50: jmp    1e13310 <CoreComponent<GameCore::Game::IInstance>::~CoreComponent()@plt>
    */
    /* XP2 assembly
    0x2976d60: ud2
    */
    xp2::unimplemented(0x2976d50);
}

// XP2 pending 0x2976d90
bool IInstance::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2976d90: mov    al,0x1
    0x2976d92: ret
    */
    xp2::unimplemented(0x2976d90);
}

// XP2 pending 0x2976da0
bool IInstance::InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2976da0: mov    al,0x1
    0x2976da2: ret
    */
    xp2::unimplemented(0x2976da0);
}

} // namespace xp2::GameCore::Game::Component
