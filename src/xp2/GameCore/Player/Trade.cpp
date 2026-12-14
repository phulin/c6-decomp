#include "xp2/GameCore/Player/Trade.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b33cd0
Trade::~Trade() {
    /* XP2 assembly
    0x2b33cd0: push   rbx
    0x2b33cd1: mov    rbx,rdi
    0x2b33cd4: lea    rdi,[rbx+0x860]
    0x2b33cdb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b33ce0: lea    rdi,[rbx+0x848]
    0x2b33ce7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33cec: lea    rdi,[rbx+0x830]
    0x2b33cf3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33cf8: lea    rdi,[rbx+0x818]
    0x2b33cff: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d04: lea    rdi,[rbx+0x800]
    0x2b33d0b: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d10: lea    rdi,[rbx+0x7e8]
    0x2b33d17: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d1c: lea    rdi,[rbx+0x7d0]
    0x2b33d23: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d28: lea    rdi,[rbx+0x7a0]
    0x2b33d2f: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d34: lea    rdi,[rbx+0x770]
    0x2b33d3b: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d40: lea    rdi,[rbx+0x740]
    0x2b33d47: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d4c: lea    rdi,[rbx+0x710]
    0x2b33d53: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d58: lea    rdi,[rbx+0x6e0]
    0x2b33d5f: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d64: lea    rdi,[rbx+0x6b0]
    0x2b33d6b: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d70: lea    rdi,[rbx+0x680]
    0x2b33d77: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d7c: lea    rdi,[rbx+0x650]
    0x2b33d83: call   1f7f340 <FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d88: lea    rdi,[rbx+0x620]
    0x2b33d8f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33d94: lea    rdi,[rbx+0x5f0]
    0x2b33d9b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33da0: lea    rdi,[rbx+0x5c0]
    0x2b33da7: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dac: lea    rdi,[rbx+0x590]
    0x2b33db3: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33db8: lea    rdi,[rbx+0x560]
    0x2b33dbf: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dc4: lea    rdi,[rbx+0x530]
    0x2b33dcb: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33dd0: lea    rdi,[rbx+0x500]
    0x2b33dd7: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ddc: lea    rdi,[rbx+0x4e8]
    0x2b33de3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33de8: lea    rdi,[rbx+0x4b8]
    0x2b33def: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33df4: lea    rdi,[rbx+0x488]
    0x2b33dfb: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e00: lea    rdi,[rbx+0x458]
    0x2b33e07: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e0c: lea    rdi,[rbx+0x428]
    0x2b33e13: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e18: lea    rdi,[rbx+0x3f8]
    0x2b33e1f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e24: lea    rdi,[rbx+0x3c8]
    0x2b33e2b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e30: lea    rdi,[rbx+0x398]
    0x2b33e37: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e3c: lea    rdi,[rbx+0x368]
    0x2b33e43: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e48: lea    rdi,[rbx+0x338]
    0x2b33e4f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e54: lea    rdi,[rbx+0x308]
    0x2b33e5b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e60: lea    rdi,[rbx+0x2d8]
    0x2b33e67: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e6c: lea    rdi,[rbx+0x2a8]
    0x2b33e73: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e78: lea    rdi,[rbx+0x278]
    0x2b33e7f: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e84: lea    rdi,[rbx+0x248]
    0x2b33e8b: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e90: lea    rdi,[rbx+0x218]
    0x2b33e97: call   1f2da30 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33e9c: lea    rdi,[rbx+0x1e8]
    0x2b33ea3: call   1e7d380 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ea8: lea    rdi,[rbx+0x1b8]
    0x2b33eaf: call   1e7d380 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33eb4: lea    rdi,[rbx+0x1a0]
    0x2b33ebb: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ec0: lea    rdi,[rbx+0x188]
    0x2b33ec7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ecc: lea    rdi,[rbx+0x170]
    0x2b33ed3: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ed8: lea    rdi,[rbx+0x158]
    0x2b33edf: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ee4: lea    rdi,[rbx+0x140]
    0x2b33eeb: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33ef0: lea    rdi,[rbx+0x128]
    0x2b33ef7: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33efc: lea    rdi,[rbx+0x110]
    0x2b33f03: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f08: lea    rdi,[rbx+0xf8]
    0x2b33f0f: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f14: lea    rdi,[rbx+0xe0]
    0x2b33f1b: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f20: lea    rdi,[rbx+0xc8]
    0x2b33f27: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f2c: lea    rdi,[rbx+0xb0]
    0x2b33f33: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f38: lea    rdi,[rbx+0x98]
    0x2b33f3f: call   1f73d80 <FAutoVariable<int, GameCore::Player::Trade>::~FAutoVariable()@plt>
    0x2b33f44: mov    rdi,rbx
    0x2b33f47: pop    rbx
    0x2b33f48: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b33cd0);
}

} // namespace xp2::GameCore::Player
