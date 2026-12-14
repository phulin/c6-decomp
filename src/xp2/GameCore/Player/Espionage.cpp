#include "xp2/GameCore/Player/Espionage.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2af0df0
Espionage::~Espionage() {
    /* XP2 assembly
    0x2af0df0: push   rbx
    0x2af0df1: mov    rbx,rdi
    0x2af0df4: lea    rdi,[rbx+0x2d0]
    0x2af0dfb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e00: lea    rdi,[rbx+0x2c0]
    0x2af0e07: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e0c: lea    rdi,[rbx+0x2b0]
    0x2af0e13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e18: lea    rdi,[rbx+0x2a0]
    0x2af0e1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e24: lea    rdi,[rbx+0x290]
    0x2af0e2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e30: lea    rdi,[rbx+0x280]
    0x2af0e37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e3c: lea    rdi,[rbx+0x270]
    0x2af0e43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e48: lea    rdi,[rbx+0x260]
    0x2af0e4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e54: lea    rdi,[rbx+0x250]
    0x2af0e5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e60: lea    rdi,[rbx+0x240]
    0x2af0e67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e6c: lea    rdi,[rbx+0x230]
    0x2af0e73: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e78: lea    rdi,[rbx+0x220]
    0x2af0e7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2af0e84: lea    rdi,[rbx+0x1f0]
    0x2af0e8b: call   1e78560 <FAutoVariable<eastl::vector<GameCore::Player::TargetCitySpyYieldPercent, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0e90: lea    rdi,[rbx+0x1c0]
    0x2af0e97: call   1f12e10 <FAutoVariable<eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0e9c: lea    rdi,[rbx+0x190]
    0x2af0ea3: call   1f94010 <FAutoVariable<eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ea8: lea    rdi,[rbx+0x160]
    0x2af0eaf: call   1f67570 <FAutoVariable<eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0eb4: lea    rdi,[rbx+0x130]
    0x2af0ebb: call   1f03450 <FAutoVariable<eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ec0: lea    rdi,[rbx+0x100]
    0x2af0ec7: call   1edf450 <FAutoVariable<eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ecc: lea    rdi,[rbx+0xe8]
    0x2af0ed3: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ed8: lea    rdi,[rbx+0xd0]
    0x2af0edf: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ee4: lea    rdi,[rbx+0xb8]
    0x2af0eeb: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0ef0: lea    rdi,[rbx+0xa0]
    0x2af0ef7: call   1e04e40 <FAutoVariable<int, GameCore::Player::Espionage>::~FAutoVariable()@plt>
    0x2af0efc: lea    rdi,[rbx+0x98]
    0x2af0f03: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2af0f08: mov    rdi,rbx
    0x2af0f0b: pop    rbx
    0x2af0f0c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2af0df0);
}

} // namespace xp2::GameCore::Player
