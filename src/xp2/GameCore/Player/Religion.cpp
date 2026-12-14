#include "xp2/GameCore/Player/Religion.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b5e670
Religion::~Religion() {
    /* XP2 assembly
    0x2b5e670: push   rbx
    0x2b5e671: mov    rbx,rdi
    0x2b5e674: lea    rdi,[rbx+0x410]
    0x2b5e67b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b5e680: lea    rdi,[rbx+0x3e8]
    0x2b5e687: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e68c: lea    rdi,[rbx+0x3d0]
    0x2b5e693: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e698: lea    rdi,[rbx+0x3b8]
    0x2b5e69f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6a4: lea    rdi,[rbx+0x3a0]
    0x2b5e6ab: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6b0: lea    rdi,[rbx+0x388]
    0x2b5e6b7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6bc: lea    rdi,[rbx+0x370]
    0x2b5e6c3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6c8: lea    rdi,[rbx+0x358]
    0x2b5e6cf: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6d4: lea    rdi,[rbx+0x340]
    0x2b5e6db: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6e0: lea    rdi,[rbx+0x328]
    0x2b5e6e7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6ec: lea    rdi,[rbx+0x310]
    0x2b5e6f3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6f8: lea    rdi,[rbx+0x2e8]
    0x2b5e6ff: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e704: lea    rdi,[rbx+0x2d0]
    0x2b5e70b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e710: lea    rdi,[rbx+0x2b8]
    0x2b5e717: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e71c: lea    rdi,[rbx+0x2a0]
    0x2b5e723: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e728: lea    rdi,[rbx+0x288]
    0x2b5e72f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e734: lea    rdi,[rbx+0x270]
    0x2b5e73b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e740: lea    rdi,[rbx+0x258]
    0x2b5e747: call   1f377d0 <FAutoVariable<GameCore::TechTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e74c: lea    rdi,[rbx+0x240]
    0x2b5e753: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e758: lea    rdi,[rbx+0x228]
    0x2b5e75f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e764: lea    rdi,[rbx+0x210]
    0x2b5e76b: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e770: lea    rdi,[rbx+0x1f8]
    0x2b5e777: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e77c: lea    rdi,[rbx+0x1e0]
    0x2b5e783: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e788: lea    rdi,[rbx+0x1c8]
    0x2b5e78f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e794: lea    rdi,[rbx+0x1b0]
    0x2b5e79b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7a0: lea    rdi,[rbx+0x198]
    0x2b5e7a7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7ac: lea    rdi,[rbx+0x168]
    0x2b5e7b3: call   1fb2960 <FAutoVariable<eastl::vector<GameCore::Player::ReligionBuildingYieldModifier, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7b8: lea    rdi,[rbx+0x138]
    0x2b5e7bf: call   1e0d390 <FAutoVariable<eastl::vector<GameCore::Player::BeliefYield, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7c4: lea    rdi,[rbx+0x120]
    0x2b5e7cb: call   1f778c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7d0: lea    rdi,[rbx+0x108]
    0x2b5e7d7: call   1ed8210 <FAutoVariable<GameCore::GreatPersonIndividualTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7dc: lea    rdi,[rbx+0xf0]
    0x2b5e7e3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7e8: lea    rdi,[rbx+0xd8]
    0x2b5e7ef: call   1e23420 <FAutoVariable<GameCore::BeliefTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7f4: lea    rdi,[rbx+0xc0]
    0x2b5e7fb: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e800: lea    rdi,[rbx+0xa8]
    0x2b5e807: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e80c: lea    rdi,[rbx+0x98]
    0x2b5e813: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b5e818: mov    rdi,rbx
    0x2b5e81b: pop    rbx
    0x2b5e81c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b5e670);
}

} // namespace xp2::GameCore::Player
