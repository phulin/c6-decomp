#include "xp2/GameCore/Player/Techs.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b8a800
Techs::~Techs() {
    /* XP2 assembly
    0x2b8a800: push   rbx
    0x2b8a801: mov    rbx,rdi
    0x2b8a804: lea    rdi,[rbx+0x1d8]
    0x2b8a80b: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a810: lea    rdi,[rbx+0x1c0]
    0x2b8a817: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a81c: lea    rdi,[rbx+0x1a8]
    0x2b8a823: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a828: lea    rdi,[rbx+0x180]
    0x2b8a82f: call   1eeaa90 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a834: lea    rdi,[rbx+0x158]
    0x2b8a83b: call   1e43be0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a840: lea    rdi,[rbx+0x130]
    0x2b8a847: call   1e43be0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a84c: lea    rdi,[rbx+0x118]
    0x2b8a853: call   1e7ee30 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a858: lea    rdi,[rbx+0x100]
    0x2b8a85f: call   1e7ee30 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a864: lea    rdi,[rbx+0xb8]
    0x2b8a86b: call   1f4b020 <FAutoVariable<GameCore::Utilities::Queue<GameCore::TechTypes, 4>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a870: lea    rdi,[rbx+0xa0]
    0x2b8a877: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a87c: lea    rdi,[rbx+0x98]
    0x2b8a883: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b8a888: mov    rdi,rbx
    0x2b8a88b: pop    rbx
    0x2b8a88c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b8a800);
}

// XP2 pending 0x2b8b9b0
int Techs::EstimateTurnsTo(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2b8b9b0: push   rbp
    0x2b8b9b1: push   r15
    0x2b8b9b3: push   r14
    0x2b8b9b5: push   r12
    0x2b8b9b7: push   rbx
    0x2b8b9b8: mov    r14d,esi
    0x2b8b9bb: mov    r12,rdi
    0x2b8b9be: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2b8b9c3: mov    rbx,rax
    0x2b8b9c6: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x2b8b9cb: mov    r15,rax
    0x2b8b9ce: xor    ebp,ebp
    0x2b8b9d0: cmp    r14d,0xffffffff
    0x2b8b9d4: je     2b8ba76
    0x2b8b9da: mov    rdi,r12
    0x2b8b9dd: mov    esi,r14d
    0x2b8b9e0: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2b8b9e5: test   al,al
    0x2b8b9e7: jne    2b8ba76
    0x2b8b9ed: mov    rdi,rbx
    0x2b8b9f0: mov    esi,r14d
    0x2b8b9f3: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2b8b9f8: test   rax,rax
    0x2b8b9fb: je     2b8ba76
    0x2b8b9fd: mov    rdi,r15
    0x2b8ba00: mov    esi,r14d
    0x2b8ba03: call   1e19410 <GameCore::Game::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2b8ba08: test   al,al
    0x2b8ba0a: je     2b8ba76
    0x2b8ba0c: mov    rdi,r15
    0x2b8ba0f: mov    esi,r14d
    0x2b8ba12: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2b8ba17: mov    rbx,rax
    0x2b8ba1a: mov    rdi,rbx
    0x2b8ba1d: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2b8ba22: mov    rbp,rax
    0x2b8ba25: mov    rdi,rbx
    0x2b8ba28: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2b8ba2d: mov    r15,rax
    0x2b8ba30: xor    ebx,ebx
    0x2b8ba32: cmp    rbp,r15
    0x2b8ba35: je     2b8ba56
    0x2b8ba37: nop    WORD PTR [rax+rax*1+0x0]
    0x2b8ba40: mov    esi,DWORD PTR [rbp+0x0]
    0x2b8ba43: mov    rdi,r12
    0x2b8ba46: call   1ed2a70 <GameCore::Player::Techs::EstimateTurnsTo(GameCore::TechTypes) const@plt>
    0x2b8ba4b: add    ebx,eax
    0x2b8ba4d: add    rbp,0x4
    0x2b8ba51: cmp    r15,rbp
    0x2b8ba54: jne    2b8ba40
    0x2b8ba56: mov    rdi,r12
    0x2b8ba59: mov    esi,r14d
    0x2b8ba5c: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2b8ba61: mov    ebp,eax
    0x2b8ba63: test   ebp,ebp
    0x2b8ba65: jns    2b8ba74
    0x2b8ba67: mov    esi,r14d
    0x2b8ba6a: call   1fb9178 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const@plt>
    0x2b8ba6f: add    eax,eax
    0x2b8ba71: lea    ebp,[rax+rax*4]
    0x2b8ba74: add    ebp,ebx
    0x2b8ba76: mov    eax,ebp
    0x2b8ba78: pop    rbx
    0x2b8ba79: pop    r12
    0x2b8ba7b: pop    r14
    0x2b8ba7d: pop    r15
    0x2b8ba7f: pop    rbp
    0x2b8ba80: ret
    */
    xp2::unimplemented(0x2b8b9b0);
}

} // namespace xp2::GameCore::Player
