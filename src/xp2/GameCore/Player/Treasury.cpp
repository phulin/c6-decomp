#include "xp2/GameCore/Player/Treasury.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b99a40
Treasury::~Treasury() {
    /* XP2 assembly
    0x2b99a40: push   rbx
    0x2b99a41: mov    rbx,rdi
    0x2b99a44: lea    rdi,[rbx+0x1b8]
    0x2b99a4b: call   1f6f7e0 <FAutoVariable<Types::Vector<std::__1::pair<unsigned int, unsigned int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a50: lea    rdi,[rbx+0x190]
    0x2b99a57: call   1e9d180 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a5c: lea    rdi,[rbx+0x178]
    0x2b99a63: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a68: lea    rdi,[rbx+0x160]
    0x2b99a6f: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a74: lea    rdi,[rbx+0x148]
    0x2b99a7b: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a80: lea    rdi,[rbx+0x130]
    0x2b99a87: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a8c: lea    rdi,[rbx+0x118]
    0x2b99a93: call   1f7bd90 <FAutoVariable<int, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99a98: lea    rdi,[rbx+0x100]
    0x2b99a9f: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99aa4: lea    rdi,[rbx+0xe8]
    0x2b99aab: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ab0: lea    rdi,[rbx+0xd0]
    0x2b99ab7: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99abc: lea    rdi,[rbx+0xb8]
    0x2b99ac3: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ac8: lea    rdi,[rbx+0xa0]
    0x2b99acf: call   1ea49f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Treasury>::~FAutoVariable()@plt>
    0x2b99ad4: lea    rdi,[rbx+0x98]
    0x2b99adb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b99ae0: mov    rdi,rbx
    0x2b99ae3: pop    rbx
    0x2b99ae4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b99a40);
}

} // namespace xp2::GameCore::Player
