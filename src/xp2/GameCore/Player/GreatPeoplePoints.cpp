#include "xp2/GameCore/Player/GreatPeoplePoints.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b33f70
GreatPeoplePoints::~GreatPeoplePoints() {
    /* XP2 assembly
    0x2b33f70: push   rbx
    0x2b33f71: mov    rbx,rdi
    0x2b33f74: lea    rdi,[rbx+0x2a0]
    0x2b33f7b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b33f80: lea    rdi,[rbx+0x270]
    0x2b33f87: call   1f58640 <FAutoVariable<eastl::vector<GameCore::GreatPersonClassTypes, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33f8c: lea    rdi,[rbx+0x240]
    0x2b33f93: call   1ee44b0 <FAutoVariable<eastl::vector<GameCore::Player::GreatPersonEarnedBoost, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33f98: lea    rdi,[rbx+0x228]
    0x2b33f9f: call   1e81b80 <FAutoVariable<bool, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fa4: lea    rdi,[rbx+0x210]
    0x2b33fab: call   1e81b80 <FAutoVariable<bool, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fb0: lea    rdi,[rbx+0x1e0]
    0x2b33fb7: call   1f440f0 <FAutoVariable<eastl::vector<GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fbc: lea    rdi,[rbx+0x1b0]
    0x2b33fc3: call   1f6a900 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fc8: lea    rdi,[rbx+0x180]
    0x2b33fcf: call   1fa2e30 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fd4: lea    rdi,[rbx+0x168]
    0x2b33fdb: call   1e295f0 <FAutoVariable<int, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fe0: lea    rdi,[rbx+0x150]
    0x2b33fe7: call   1e295f0 <FAutoVariable<int, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33fec: lea    rdi,[rbx+0x120]
    0x2b33ff3: call   1fa2e30 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b33ff8: lea    rdi,[rbx+0xf0]
    0x2b33fff: call   1f6a900 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b34004: lea    rdi,[rbx+0xc8]
    0x2b3400b: call   1f216e0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b34010: lea    rdi,[rbx+0x98]
    0x2b34017: call   1f6a900 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>::~FAutoVariable()@plt>
    0x2b3401c: mov    rdi,rbx
    0x2b3401f: pop    rbx
    0x2b34020: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b33f70);
}

} // namespace xp2::GameCore::Player
