#include "xp2/GameCore/Cache/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Cache::Game::Component {

// XP2 pending 0x284a740
IInstance::IInstance() {
    /* XP2 assembly
    0x284a740: push   rbx
    0x284a741: mov    rbx,rdi
    0x284a744: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x284a749: mov    rax,QWORD PTR [rip+0x12ca528]        # 3b14c78 <vtable for GameCore::Cache::Game::Component::IInstance+0x56c90>
    0x284a750: add    rax,0x10
    0x284a754: mov    QWORD PTR [rbx],rax
    0x284a757: pop    rbx
    0x284a758: ret
    */
    xp2::unimplemented(0x284a740);
}

// XP2 pending 0x284a760
IInstance::~IInstance() {
    /* XP2 assembly
    0x284a760: ud2
    */
    xp2::unimplemented(0x284a760);
}

} // namespace xp2::GameCore::Cache::Game::Component
