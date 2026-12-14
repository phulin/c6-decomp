#include "xp2/GameCore/Game/Techs.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x276a2e0
const GameCore::Game::TechList & Techs::GetActiveTechs() const {
    /* XP2 assembly
    0x276a2e0: lea    rax,[rdi+0xf0]
    0x276a2e7: ret
    */
    xp2::unimplemented(0x276a2e0);
}

// XP2 pending 0x2a2c840
// XP2 pending 0x2a2c890
Techs::~Techs() {
    /* XP2 assembly
    0x2a2c840: push   rbx
    0x2a2c841: mov    rbx,rdi
    0x2a2c844: mov    rax,QWORD PTR [rip+0x10f5575]        # 3b21dc0 <vtable for GameCore::Game::Techs+0x4d660>
    0x2a2c84b: add    rax,0x10
    0x2a2c84f: mov    QWORD PTR [rbx],rax
    0x2a2c852: lea    rdi,[rbx+0x110]
    0x2a2c859: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x2a2c85e: lea    rdi,[rbx+0xe0]
    0x2a2c865: call   1e99f30 <FAutoVariable<eastl::vector<GameCore::TechTypes, eastl::allocator>, GameCore::Game::Techs>::~FAutoVariable()@plt>
    0x2a2c86a: lea    rdi,[rbx+0xb0]
    0x2a2c871: call   1e6b710 <FAutoVariable<eastl::vector<GameCore::Game::TechNode, eastl::allocator>, GameCore::Game::Techs>::~FAutoVariable()@plt>
    0x2a2c876: lea    rdi,[rbx+0x18]
    0x2a2c87a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a2c87f: mov    rdi,rbx
    0x2a2c882: pop    rbx
    0x2a2c883: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a2c890: push   rbx
    0x2a2c891: mov    rbx,rdi
    0x2a2c894: call   1eea5e0 <GameCore::Game::Techs::~Techs()@plt>
    0x2a2c899: mov    rdi,rbx
    0x2a2c89c: pop    rbx
    0x2a2c89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2a2c840);
}

} // namespace xp2::GameCore::Game
