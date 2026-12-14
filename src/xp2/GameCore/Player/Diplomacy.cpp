#include "xp2/GameCore/Player/Diplomacy.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2aa0a90
Diplomacy::~Diplomacy() {
    /* XP2 assembly
    0x2aa0a90: push   rbx
    0x2aa0a91: mov    rbx,rdi
    0x2aa0a94: lea    rdi,[rbx+0x2c10]
    0x2aa0a9b: call   1eeebc0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0aa0: lea    rdi,[rbx+0x2bd0]
    0x2aa0aa7: call   1efc310 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0aac: lea    rdi,[rbx+0x2b90]
    0x2aa0ab3: call   1e1a5e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ab8: lea    rdi,[rbx+0x2b50]
    0x2aa0abf: call   1e1a5e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ac4: lea    rdi,[rbx+0x2b28]
    0x2aa0acb: call   1eb50b0 <FAutoVariable<Types::Vector<GameCore::Player::MessageData, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ad0: lea    rdi,[rbx+0x2b18]
    0x2aa0ad7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0adc: lea    rdi,[rbx+0x2b08]
    0x2aa0ae3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0ae8: lea    rdi,[rbx+0x2af8]
    0x2aa0aef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0af4: lea    rdi,[rbx+0x2ae8]
    0x2aa0afb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b00: lea    rdi,[rbx+0x2ad8]
    0x2aa0b07: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b0c: lea    rdi,[rbx+0x2ac8]
    0x2aa0b13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b18: lea    rdi,[rbx+0x2ab8]
    0x2aa0b1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b24: lea    rdi,[rbx+0x2aa8]
    0x2aa0b2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b30: lea    rdi,[rbx+0x2a98]
    0x2aa0b37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b3c: lea    rdi,[rbx+0x2a88]
    0x2aa0b43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b48: lea    rdi,[rbx+0x2a78]
    0x2aa0b4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b54: lea    rdi,[rbx+0x2a68]
    0x2aa0b5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b60: lea    rdi,[rbx+0x2a58]
    0x2aa0b67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b6c: lea    rdi,[rbx+0x2a48]
    0x2aa0b73: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b78: lea    rdi,[rbx+0x2a38]
    0x2aa0b7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b84: lea    rdi,[rbx+0x2a28]
    0x2aa0b8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b90: lea    rdi,[rbx+0x2a10]
    0x2aa0b97: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0b9c: lea    rdi,[rbx+0x29f8]
    0x2aa0ba3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ba8: lea    rdi,[rbx+0x29e0]
    0x2aa0baf: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bb4: lea    rdi,[rbx+0x29c8]
    0x2aa0bbb: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bc0: lea    rdi,[rbx+0x29b0]
    0x2aa0bc7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bcc: lea    rdi,[rbx+0x2998]
    0x2aa0bd3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bd8: lea    rdi,[rbx+0x2980]
    0x2aa0bdf: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0be4: lea    rdi,[rbx+0x2968]
    0x2aa0beb: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bf0: lea    rdi,[rbx+0x2950]
    0x2aa0bf7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bfc: lea    rdi,[rbx+0x2140]
    0x2aa0c03: call   1ef3130 <FAutoVariable<Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c08: lea    rdi,[rbx+0x2110]
    0x2aa0c0f: call   1ed7290 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c14: lea    rdi,[rbx+0x20e0]
    0x2aa0c1b: call   1ed7290 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c20: lea    rdi,[rbx+0x20c8]
    0x2aa0c27: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c2c: lea    rdi,[rbx+0x20b0]
    0x2aa0c33: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c38: lea    rdi,[rbx+0x2098]
    0x2aa0c3f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c44: lea    rdi,[rbx+0x2080]
    0x2aa0c4b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c50: lea    rdi,[rbx+0x2068]
    0x2aa0c57: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c5c: lea    rdi,[rbx+0x2050]
    0x2aa0c63: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c68: lea    rdi,[rbx+0x2038]
    0x2aa0c6f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c74: lea    rdi,[rbx+0x2020]
    0x2aa0c7b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c80: lea    rdi,[rbx+0x2008]
    0x2aa0c87: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c8c: lea    rdi,[rbx+0x1ff0]
    0x2aa0c93: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c98: lea    rdi,[rbx+0x1fc0]
    0x2aa0c9f: call   1f845d0 <FAutoVariable<eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ca4: lea    rdi,[rbx+0x1f90]
    0x2aa0cab: call   1ee3e80 <FAutoVariable<eastl::vector<GameCore::Player::DiploActionPrereqOverride, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cb0: lea    rdi,[rbx+0x1f60]
    0x2aa0cb7: call   1f083a0 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticCombatModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cbc: lea    rdi,[rbx+0x1f30]
    0x2aa0cc3: call   1ef9e70 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticMovementModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cc8: lea    rdi,[rbx+0x1f00]
    0x2aa0ccf: call   1e9ff90 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cd4: lea    rdi,[rbx+0x1cb0]
    0x2aa0cdb: call   1e54480 <FAutoVariable<Types::StaticArray<GameCore::Player::CasusBelliData, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ce0: lea    rdi,[rbx+0x1c88]
    0x2aa0ce7: call   1e21ed0 <FAutoVariable<Types::Vector<GameCore::Player::CityWarWeariness, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cec: lea    rdi,[rbx+0x12b8]
    0x2aa0cf3: call   1edf8f0 <FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cf8: lea    rdi,[rbx+0x12a0]
    0x2aa0cff: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d04: lea    rdi,[rbx+0x1288]
    0x2aa0d0b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d10: lea    rdi,[rbx+0x1270]
    0x2aa0d17: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d1c: lea    rdi,[rbx+0x1258]
    0x2aa0d23: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d28: lea    rdi,[rbx+0x1240]
    0x2aa0d2f: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d34: lea    rdi,[rbx+0x1228]
    0x2aa0d3b: call   1ed1f40 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d40: lea    rdi,[rbx+0x1210]
    0x2aa0d47: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d4c: lea    rdi,[rbx+0x11f8]
    0x2aa0d53: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d58: lea    rdi,[rbx+0x11e0]
    0x2aa0d5f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d64: lea    rdi,[rbx+0x11c8]
    0x2aa0d6b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d70: lea    rdi,[rbx+0x11b0]
    0x2aa0d77: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d7c: lea    rdi,[rbx+0x1198]
    0x2aa0d83: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d88: lea    rdi,[rbx+0x1180]
    0x2aa0d8f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d94: lea    rdi,[rbx+0x1168]
    0x2aa0d9b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0da0: lea    rdi,[rbx+0x1150]
    0x2aa0da7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dac: lea    rdi,[rbx+0x1138]
    0x2aa0db3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0db8: lea    rdi,[rbx+0x1108]
    0x2aa0dbf: call   1e3d440 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dc4: lea    rdi,[rbx+0x10d8]
    0x2aa0dcb: call   1e3d440 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dd0: lea    rdi,[rbx+0xfc8]
    0x2aa0dd7: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ddc: lea    rdi,[rbx+0xeb8]
    0x2aa0de3: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0de8: lea    rdi,[rbx+0xda8]
    0x2aa0def: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0df4: lea    rdi,[rbx+0xc98]
    0x2aa0dfb: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e00: lea    rdi,[rbx+0xc48]
    0x2aa0e07: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e0c: lea    rdi,[rbx+0xbf8]
    0x2aa0e13: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e18: lea    rdi,[rbx+0xae8]
    0x2aa0e1f: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e24: lea    rdi,[rbx+0x9d8]
    0x2aa0e2b: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e30: lea    rdi,[rbx+0x8c8]
    0x2aa0e37: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e3c: lea    rdi,[rbx+0x7b8]
    0x2aa0e43: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e48: lea    rdi,[rbx+0x6a8]
    0x2aa0e4f: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e54: lea    rdi,[rbx+0x598]
    0x2aa0e5b: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e60: lea    rdi,[rbx+0x488]
    0x2aa0e67: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e6c: lea    rdi,[rbx+0x470]
    0x2aa0e73: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e78: lea    rdi,[rbx+0x420]
    0x2aa0e7f: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e84: lea    rdi,[rbx+0x3d0]
    0x2aa0e8b: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e90: lea    rdi,[rbx+0x380]
    0x2aa0e97: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e9c: lea    rdi,[rbx+0x350]
    0x2aa0ea3: call   1fa9890 <FAutoVariable<eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>, GameCore::Player::Instance>::~FAutoVariable()@plt>
    0x2aa0ea8: lea    rdi,[rbx+0x310]
    0x2aa0eaf: call   1f378e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0eb4: lea    rdi,[rbx+0x1d8]
    0x2aa0ebb: call   1f75e70 <FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilitySources, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilitySources, 64u, 1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ec0: lea    rdi,[rbx+0xa0]
    0x2aa0ec7: call   1eb6f90 <FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilityTypes, 64u, 1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ecc: lea    rdi,[rbx+0x98]
    0x2aa0ed3: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aa0ed8: mov    rdi,rbx
    0x2aa0edb: pop    rbx
    0x2aa0edc: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2aa0a90);
}

// XP2 pending 0x2aa7920
void Diplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    /* XP2 assembly
    0x2aa7920: push   rbx
    0x2aa7921: mov    ebx,esi
    0x2aa7923: call   1ec0a10 <GameCore::Player::Diplomacy::EditPlayer()@plt>
    0x2aa7928: mov    rdi,rax
    0x2aa792b: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2aa7930: mov    edx,0x8bbf84cc
    0x2aa7935: mov    ecx,0x209afa81
    0x2aa793a: mov    rdi,rax
    0x2aa793d: mov    esi,ebx
    0x2aa793f: pop    rbx
    0x2aa7940: jmp    1e5d270 <GameCore::AI::Diplomatic::SetExcludedItem(GameCore::PlayerTypes, unsigned int, unsigned int)@plt>
    */
    xp2::unimplemented(0x2aa7920);
}

// XP2 pending 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    /* XP2 assembly
    0x2aaec30: push   rbx
    0x2aaec31: mov    ebx,esi
    0x2aaec33: add    rdi,0x98
    0x2aaec3a: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x2aaec3f: mov    rdi,rax
    0x2aaec42: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x2aaec47: mov    rcx,QWORD PTR [rax]
    0x2aaec4a: mov    rcx,QWORD PTR [rcx+0x18]
    0x2aaec4e: mov    rdi,rax
    0x2aaec51: mov    esi,ebx
    0x2aaec53: pop    rbx
    0x2aaec54: jmp    rcx
    */
    xp2::unimplemented(0x2aaec30);
}

} // namespace xp2::GameCore::Player
