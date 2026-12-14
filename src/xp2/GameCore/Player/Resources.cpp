#include "xp2/GameCore/Player/Resources.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b6c440
Resources::~Resources() {
    /* XP2 assembly
    0x2b6c440: push   r14
    0x2b6c442: push   rbx
    0x2b6c443: push   rax
    0x2b6c444: mov    rbx,rdi
    0x2b6c447: call   1ee0d70 <GameCore::Player::Resources::Uninitialize()@plt>
    0x2b6c44c: lea    rdi,[rbx+0x368]
    0x2b6c453: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b6c458: lea    rdi,[rbx+0x338]
    0x2b6c45f: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c464: lea    rdi,[rbx+0x308]
    0x2b6c46b: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c470: lea    rdi,[rbx+0x2d8]
    0x2b6c477: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c47c: lea    rdi,[rbx+0x2a8]
    0x2b6c483: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c488: lea    rdi,[rbx+0x278]
    0x2b6c48f: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c494: lea    rdi,[rbx+0x250]
    0x2b6c49b: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4a0: lea    rdi,[rbx+0x228]
    0x2b6c4a7: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4ac: lea    rdi,[rbx+0x200]
    0x2b6c4b3: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4b8: lea    rdi,[rbx+0x1d8]
    0x2b6c4bf: call   1e83910 <FAutoVariable<Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4c4: lea    rdi,[rbx+0x1a8]
    0x2b6c4cb: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4d0: lea    rdi,[rbx+0x178]
    0x2b6c4d7: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4dc: lea    rdi,[rbx+0x148]
    0x2b6c4e3: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4e8: lea    rdi,[rbx+0x120]
    0x2b6c4ef: call   1f50e90 <FAutoVariable<Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c4f4: lea    rdi,[rbx+0x108]
    0x2b6c4fb: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c500: lea    rdi,[rbx+0xf0]
    0x2b6c507: call   1e42630 <FAutoVariable<bool, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c50c: lea    rdi,[rbx+0xd8]
    0x2b6c513: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c518: lea    rdi,[rbx+0xc0]
    0x2b6c51f: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c524: lea    rdi,[rbx+0x98]
    0x2b6c52b: call   1f9c9e0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c530: mov    rdi,rbx
    0x2b6c533: add    rsp,0x8
    0x2b6c537: pop    rbx
    0x2b6c538: pop    r14
    0x2b6c53a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b6c53f: mov    r14,rax
    0x2b6c542: lea    rdi,[rbx+0x368]
    0x2b6c549: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b6c54e: lea    rdi,[rbx+0x338]
    0x2b6c555: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c55a: lea    rdi,[rbx+0x308]
    0x2b6c561: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c566: lea    rdi,[rbx+0x2d8]
    0x2b6c56d: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c572: lea    rdi,[rbx+0x2a8]
    0x2b6c579: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c57e: lea    rdi,[rbx+0x278]
    0x2b6c585: call   1e48410 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c58a: lea    rdi,[rbx+0x250]
    0x2b6c591: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c596: lea    rdi,[rbx+0x228]
    0x2b6c59d: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5a2: lea    rdi,[rbx+0x200]
    0x2b6c5a9: call   1ec50a0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ae: lea    rdi,[rbx+0x1d8]
    0x2b6c5b5: call   1e83910 <FAutoVariable<Types::Vector<GameCore::Player::CityResource, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ba: lea    rdi,[rbx+0x1a8]
    0x2b6c5c1: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5c6: lea    rdi,[rbx+0x178]
    0x2b6c5cd: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5d2: lea    rdi,[rbx+0x148]
    0x2b6c5d9: call   1e34c50 <FAutoVariable<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5de: lea    rdi,[rbx+0x120]
    0x2b6c5e5: call   1f50e90 <FAutoVariable<Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5ea: lea    rdi,[rbx+0x108]
    0x2b6c5f1: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c5f6: lea    rdi,[rbx+0xf0]
    0x2b6c5fd: call   1e42630 <FAutoVariable<bool, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c602: lea    rdi,[rbx+0xd8]
    0x2b6c609: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c60e: lea    rdi,[rbx+0xc0]
    0x2b6c615: call   1f56f10 <FAutoVariable<int, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c61a: lea    rdi,[rbx+0x98]
    0x2b6c621: call   1f9c9e0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Resources>::~FAutoVariable()@plt>
    0x2b6c626: mov    rdi,rbx
    0x2b6c629: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b6c62e: mov    rdi,r14
    0x2b6c631: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2b6c440);
}

// XP2 pending 0x2b74c30
Resources::ConvertResourceResults & Resources::ConvertResourceResults::operator=(Resources::ConvertResourceResults &&) {
    /* XP2 assembly
    0x2b74c30: push   r14
    0x2b74c32: push   rbx
    0x2b74c33: push   rax
    0x2b74c34: mov    rbx,rsi
    0x2b74c37: mov    r14,rdi
    0x2b74c3a: mov    eax,DWORD PTR [rbx]
    0x2b74c3c: mov    DWORD PTR [r14],eax
    0x2b74c3f: lea    rdi,[r14+0x4]
    0x2b74c43: lea    rsi,[rbx+0x4]
    0x2b74c47: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b74c4c: lea    rdi,[r14+0x8]
    0x2b74c50: add    rbx,0x8
    0x2b74c54: mov    rsi,rbx
    0x2b74c57: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b74c5c: mov    rax,r14
    0x2b74c5f: add    rsp,0x8
    0x2b74c63: pop    rbx
    0x2b74c64: pop    r14
    0x2b74c66: ret
    */
    xp2::unimplemented(0x2b74c30);
}

} // namespace xp2::GameCore::Player
