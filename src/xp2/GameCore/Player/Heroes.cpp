#include "xp2/GameCore/Player/Heroes.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x265b010
GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    /* XP2 assembly
    0x265b010: push   rbx
    0x265b011: mov    rbx,rdi
    0x265b014: add    rsi,0x158
    0x265b01b: call   1f3cd00 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::vector(eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator> const&)@plt>
    0x265b020: mov    rax,rbx
    0x265b023: pop    rbx
    0x265b024: ret
    */
    xp2::unimplemented(0x265b010);
}

// XP2 pending 0x269b610
Heroes::Heroes(GameCore::Player::Instance * pkParent) {
    /* XP2 assembly
    0x269b610: push   rbp
    0x269b611: push   r15
    0x269b613: push   r14
    0x269b615: push   r13
    0x269b617: push   r12
    0x269b619: push   rbx
    0x269b61a: sub    rsp,0x58
    0x269b61e: mov    rbp,rsi
    0x269b621: mov    rbx,rdi
    0x269b624: lea    rsi,[rip+0x866f21]        # 2f0254c <Serialization::CurrentVersion+0x1a0>
    0x269b62b: lea    rdi,[rsp+0x8]
    0x269b630: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b635: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x269b63a: lea    rdx,[rsp+0x8]
    0x269b63f: mov    rdi,rbx
    0x269b642: mov    rsi,rbx
    0x269b645: mov    rcx,rax
    0x269b648: call   1f4d850 <FAutoArchiveClassContainer<GameCore::Player::Heroes>::FAutoArchiveClassContainer(GameCore::Player::Heroes&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x269b64d: lea    rdi,[rsp+0x8]
    0x269b652: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b657: mov    QWORD PTR [rbx+0x98],rbp
    0x269b65e: lea    rsi,[rip+0x866d4b]        # 2f023b0 <Serialization::CurrentVersion+0x4>
    0x269b665: lea    rdi,[rsp+0x8]
    0x269b66a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b66f: lea    r14,[rbx+0xa0]
    0x269b676: mov    DWORD PTR [rsp+0x2c],0x0
    0x269b67e: lea    rsi,[rsp+0x8]
    0x269b683: lea    rcx,[rsp+0x2c]
    0x269b688: xor    r8d,r8d
    0x269b68b: mov    rdi,r14
    0x269b68e: mov    rdx,rbx
    0x269b691: call   1e93b80 <FAutoVariable<int, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x269b696: lea    rdi,[rsp+0x8]
    0x269b69b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b6a0: lea    rsi,[rip+0x866d24]        # 2f023cb <Serialization::CurrentVersion+0x1f>
    0x269b6a7: lea    rdi,[rsp+0x8]
    0x269b6ac: mov    QWORD PTR [rsp+0x50],r14
    0x269b6b1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b6b6: lea    r15,[rbx+0xb8]
    0x269b6bd: lea    rsi,[rsp+0x8]
    0x269b6c2: mov    rdi,r15
    0x269b6c5: mov    rdx,rbx
    0x269b6c8: call   1e9bcb0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b6cd: lea    rdi,[rsp+0x8]
    0x269b6d2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b6d7: lea    rsi,[rip+0x866d02]        # 2f023e0 <Serialization::CurrentVersion+0x34>
    0x269b6de: lea    rdi,[rsp+0x8]
    0x269b6e3: mov    QWORD PTR [rsp+0x48],r15
    0x269b6e8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b6ed: lea    r12,[rbx+0xe8]
    0x269b6f4: lea    rsi,[rsp+0x8]
    0x269b6f9: mov    rdi,r12
    0x269b6fc: mov    rdx,rbx
    0x269b6ff: call   1f29b10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b704: lea    rdi,[rsp+0x8]
    0x269b709: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b70e: lea    rsi,[rip+0x866ce6]        # 2f023fb <Serialization::CurrentVersion+0x4f>
    0x269b715: lea    rdi,[rsp+0x8]
    0x269b71a: mov    QWORD PTR [rsp+0x40],r12
    0x269b71f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b724: lea    r13,[rbx+0x118]
    0x269b72b: lea    rsi,[rsp+0x8]
    0x269b730: mov    rdi,r13
    0x269b733: mov    rdx,rbx
    0x269b736: call   1f29b10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b73b: lea    rdi,[rsp+0x8]
    0x269b740: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b745: lea    rsi,[rip+0x866cc7]        # 2f02413 <Serialization::CurrentVersion+0x67>
    0x269b74c: lea    rdi,[rsp+0x8]
    0x269b751: mov    QWORD PTR [rsp+0x38],r13
    0x269b756: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b75b: lea    rbp,[rbx+0x148]
    0x269b762: lea    rsi,[rsp+0x8]
    0x269b767: mov    rdi,rbp
    0x269b76a: mov    rdx,rbx
    0x269b76d: call   1f36910 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b772: lea    rdi,[rsp+0x8]
    0x269b777: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b77c: lea    rsi,[rip+0x866ca7]        # 2f0242a <Serialization::CurrentVersion+0x7e>
    0x269b783: lea    rdi,[rsp+0x8]
    0x269b788: mov    QWORD PTR [rsp+0x30],rbp
    0x269b78d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b792: lea    r14,[rbx+0x178]
    0x269b799: lea    rsi,[rsp+0x8]
    0x269b79e: mov    rdi,r14
    0x269b7a1: mov    rdx,rbx
    0x269b7a4: call   1e9ba50 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b7a9: lea    rdi,[rsp+0x8]
    0x269b7ae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b7b3: lea    r15,[rbx+0x1a8]
    0x269b7ba: mov    rdi,r15
    0x269b7bd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7c2: lea    r12,[rbx+0x1b8]
    0x269b7c9: mov    rdi,r12
    0x269b7cc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7d1: lea    r13,[rbx+0x1c8]
    0x269b7d8: mov    rdi,r13
    0x269b7db: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7e0: lea    rdi,[rbx+0x1d8]
    0x269b7e7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7ec: mov    DWORD PTR [rbx+0x1e8],0xffffffff
    0x269b7f6: add    rsp,0x58
    0x269b7fa: pop    rbx
    0x269b7fb: pop    r12
    0x269b7fd: pop    r13
    0x269b7ff: pop    r14
    0x269b801: pop    r15
    0x269b803: pop    rbp
    0x269b804: ret
    0x269b805: mov    rbp,rax
    0x269b808: mov    rdi,r13
    0x269b80b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b810: jmp    269b815
    0x269b812: mov    rbp,rax
    0x269b815: mov    rdi,r12
    0x269b818: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b81d: jmp    269b822
    0x269b81f: mov    rbp,rax
    0x269b822: mov    rdi,r15
    0x269b825: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b82a: jmp    269b82f
    0x269b82c: mov    rbp,rax
    0x269b82f: mov    rdi,r14
    0x269b832: call   1e923f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b837: jmp    269b84b
    0x269b839: mov    rbp,rax
    0x269b83c: lea    rdi,[rsp+0x8]
    0x269b841: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b846: jmp    269b84b
    0x269b848: mov    rbp,rax
    0x269b84b: mov    rdi,QWORD PTR [rsp+0x30]
    0x269b850: call   1e1e9f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b855: mov    rdi,QWORD PTR [rsp+0x38]
    0x269b85a: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b85f: mov    rdi,QWORD PTR [rsp+0x40]
    0x269b864: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b869: mov    rdi,QWORD PTR [rsp+0x48]
    0x269b86e: call   1f93b60 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b873: mov    rdi,QWORD PTR [rsp+0x50]
    0x269b878: call   1fa28a0 <FAutoVariable<int, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b87d: mov    rdi,rbx
    0x269b880: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x269b885: mov    rdi,rbp
    0x269b888: call   1f76d40 <_Unwind_Resume@plt>
    0x269b88d: mov    rbp,rax
    0x269b890: lea    rdi,[rsp+0x8]
    0x269b895: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b89a: jmp    269b855
    0x269b89c: mov    rbp,rax
    0x269b89f: jmp    269b855
    0x269b8a1: mov    rbp,rax
    0x269b8a4: lea    rdi,[rsp+0x8]
    0x269b8a9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8ae: jmp    269b85f
    0x269b8b0: mov    rbp,rax
    0x269b8b3: jmp    269b85f
    0x269b8b5: mov    rbp,rax
    0x269b8b8: lea    rdi,[rsp+0x8]
    0x269b8bd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8c2: jmp    269b869
    0x269b8c4: mov    rbp,rax
    0x269b8c7: jmp    269b869
    0x269b8c9: mov    rbp,rax
    0x269b8cc: lea    rdi,[rsp+0x8]
    0x269b8d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8d6: jmp    269b873
    0x269b8d8: mov    rbp,rax
    0x269b8db: jmp    269b873
    0x269b8dd: mov    rbp,rax
    0x269b8e0: lea    rdi,[rsp+0x8]
    0x269b8e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8ea: jmp    269b87d
    0x269b8ec: mov    rbp,rax
    0x269b8ef: jmp    269b87d
    0x269b8f1: mov    rbp,rax
    0x269b8f4: lea    rdi,[rsp+0x8]
    0x269b8f9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8fe: mov    rdi,rbp
    0x269b901: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269b610);
}

// XP2 pending 0x269b910
Heroes::~Heroes() {
    /* XP2 assembly
    0x269b910: push   rbx
    0x269b911: mov    rbx,rdi
    0x269b914: lea    rdi,[rbx+0x1d8]
    0x269b91b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b920: lea    rdi,[rbx+0x1c8]
    0x269b927: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b92c: lea    rdi,[rbx+0x1b8]
    0x269b933: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b938: lea    rdi,[rbx+0x1a8]
    0x269b93f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b944: lea    rdi,[rbx+0x178]
    0x269b94b: call   1e923f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b950: lea    rdi,[rbx+0x148]
    0x269b957: call   1e1e9f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b95c: lea    rdi,[rbx+0x118]
    0x269b963: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b968: lea    rdi,[rbx+0xe8]
    0x269b96f: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b974: lea    rdi,[rbx+0xb8]
    0x269b97b: call   1f93b60 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b980: lea    rdi,[rbx+0xa0]
    0x269b987: call   1fa28a0 <FAutoVariable<int, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b98c: mov    rdi,rbx
    0x269b98f: pop    rbx
    0x269b990: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x269b910);
}

// XP2 pending 0x269b9a0
void Heroes::Initialize(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x269b9a0: push   r14
    0x269b9a2: push   rbx
    0x269b9a3: push   rax
    0x269b9a4: mov    rbx,rsi
    0x269b9a7: mov    r14,rdi
    0x269b9aa: mov    QWORD PTR [r14+0x98],rbx
    0x269b9b1: mov    rdi,rbx
    0x269b9b4: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x269b9b9: test   al,al
    0x269b9bb: je     269b9e9
    0x269b9bd: mov    rdi,rbx
    0x269b9c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269b9c5: mov    rbx,rsp
    0x269b9c8: xor    edx,edx
    0x269b9ca: mov    ecx,0x5b
    0x269b9cf: mov    rdi,rbx
    0x269b9d2: mov    esi,eax
    0x269b9d4: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x269b9d9: mov    rdi,rbx
    0x269b9dc: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x269b9e1: mov    rdi,r14
    0x269b9e4: mov    rsi,rax
    0x269b9e7: jmp    269b9f1
    0x269b9e9: mov    esi,0xffffffff
    0x269b9ee: mov    rdi,r14
    0x269b9f1: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x269b9f6: mov    rdi,r14
    0x269b9f9: call   1eb6f80 <GameCore::Player::Heroes::Reset()@plt>
    0x269b9fe: mov    rdi,r14
    0x269ba01: call   1f5aab0 <GameCore::Player::Heroes::IsAllowedToUse() const@plt>
    0x269ba06: test   al,al
    0x269ba08: je     269ba44
    0x269ba0a: mov    rdi,r14
    0x269ba0d: call   1e459c0 <GameCore::Player::Heroes::SubscribeToSignals()@plt>
    0x269ba12: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x269ba17: mov    rbx,rax
    0x269ba1a: lea    rdi,[rip+0x866a18]        # 2f02439 <Serialization::CurrentVersion+0x8d>
    0x269ba21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x269ba26: mov    rdi,rbx
    0x269ba29: mov    esi,eax
    0x269ba2b: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x269ba30: test   rax,rax
    0x269ba33: je     269ba44
    0x269ba35: mov    rdi,rax
    0x269ba38: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x269ba3d: mov    DWORD PTR [r14+0x1e8],eax
    0x269ba44: add    rsp,0x8
    0x269ba48: pop    rbx
    0x269ba49: pop    r14
    0x269ba4b: ret
    */
    xp2::unimplemented(0x269b9a0);
}

// XP2 pending 0x269bb90
void Heroes::SubscribeToSignals() {
    /* XP2 assembly
    0x269bb90: push   r15
    0x269bb92: push   r14
    0x269bb94: push   r12
    0x269bb96: push   rbx
    0x269bb97: sub    rsp,0xd8
    0x269bb9e: mov    rbx,rdi
    0x269bba1: cmp    QWORD PTR [rbx+0x98],0x0
    0x269bba9: je     269bd14
    0x269bbaf: mov    rdi,rbx
    0x269bbb2: call   1f5aab0 <GameCore::Player::Heroes::IsAllowedToUse() const@plt>
    0x269bbb7: test   al,al
    0x269bbb9: je     269bd14
    0x269bbbf: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x269bbc4: mov    rdi,rax
    0x269bbc7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x269bbcc: mov    r14,rax
    0x269bbcf: lea    r15,[r14+0x8e8]
    0x269bbd6: mov    rdx,QWORD PTR [rip+0x146a193]        # 3b05d70 <GameCore::Player::Heroes::OnPlayerInitialized(GameCore::Player::Instance*)+0x1468340>
    0x269bbdd: lea    r12,[rsp+0xa0]
    0x269bbe5: xor    ecx,ecx
    0x269bbe7: mov    rdi,r12
    0x269bbea: mov    rsi,rbx
    0x269bbed: call   1e42910 <std::__1::function<void (GameCore::Player::Instance*)> GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance*>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance*))@plt>
    0x269bbf2: mov    rdi,rsp
    0x269bbf5: mov    rsi,r15
    0x269bbf8: mov    rdx,r12
    0x269bbfb: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x269bc00: lea    rdi,[rbx+0x1a8]
    0x269bc07: mov    rsi,rsp
    0x269bc0a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x269bc0f: mov    rdi,rsp
    0x269bc12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bc17: lea    rdi,[rsp+0xa0]
    0x269bc1f: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x269bc24: lea    r15,[r14+0x960]
    0x269bc2b: mov    rdx,QWORD PTR [rip+0x1476056]        # 3b11c88 <GameCore::Player::Heroes::OnPlayerPropertyChanged(GameCore::Player::Instance const*, unsigned int, int)+0x1474218>
    0x269bc32: lea    r12,[rsp+0x70]
    0x269bc37: xor    ecx,ecx
    0x269bc39: mov    rdi,r12
    0x269bc3c: mov    rsi,rbx
    0x269bc3f: call   1fad280 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)> GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::Player::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::Player::Instance const*, unsigned int, int))@plt>
    0x269bc44: mov    rdi,rsp
    0x269bc47: mov    rsi,r15
    0x269bc4a: mov    rdx,r12
    0x269bc4d: call   1e57480 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>)@plt>
    0x269bc52: lea    rdi,[rbx+0x1b8]
    0x269bc59: mov    rsi,rsp
    0x269bc5c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x269bc61: mov    rdi,rsp
    0x269bc64: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bc69: lea    rdi,[rsp+0x70]
    0x269bc6e: call   1e6b440 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::~function()@plt>
    0x269bc73: lea    r15,[r14+0x1920]
    0x269bc7a: mov    rdx,QWORD PTR [rip+0x1474ce7]        # 3b10968 <GameCore::Player::Heroes::OnCityPropertyChanged(GameCore::City::Instance const*, unsigned int, int)+0x1472d28>
    0x269bc81: lea    r12,[rsp+0x40]
    0x269bc86: xor    ecx,ecx
    0x269bc88: mov    rdi,r12
    0x269bc8b: mov    rsi,rbx
    0x269bc8e: call   1f9a7f0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)> GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance const*, unsigned int, int>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance const*, unsigned int, int))@plt>
    0x269bc93: mov    rdi,rsp
    0x269bc96: mov    rsi,r15
    0x269bc99: mov    rdx,r12
    0x269bc9c: call   1eb6880 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>)@plt>
    0x269bca1: lea    rdi,[rbx+0x1c8]
    0x269bca8: mov    rsi,rsp
    0x269bcab: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x269bcb0: mov    rdi,rsp
    0x269bcb3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bcb8: lea    rdi,[rsp+0x40]
    0x269bcbd: call   1f2acc0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::~function()@plt>
    0x269bcc2: add    r14,0x1f8
    0x269bcc9: mov    rdx,QWORD PTR [rip+0x1480528]        # 3b1c1f8 <GameCore::Player::Heroes::OnBuildingConstructed(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)+0x147e378>
    0x269bcd0: lea    r15,[rsp+0x10]
    0x269bcd5: xor    ecx,ecx
    0x269bcd7: mov    rdi,r15
    0x269bcda: mov    rsi,rbx
    0x269bcdd: call   1e10570 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> GameCore::Message::Slot<GameCore::Player::Heroes, void, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool>(GameCore::Player::Heroes*, void (GameCore::Player::Heroes::*)(GameCore::City::Instance*, GameCore::BuildingTypes, int, bool))@plt>
    0x269bce2: mov    rdi,rsp
    0x269bce5: mov    rsi,r14
    0x269bce8: mov    rdx,r15
    0x269bceb: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x269bcf0: add    rbx,0x1d8
    0x269bcf7: mov    rsi,rsp
    0x269bcfa: mov    rdi,rbx
    0x269bcfd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x269bd02: mov    rdi,rsp
    0x269bd05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bd0a: lea    rdi,[rsp+0x10]
    0x269bd0f: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x269bd14: add    rsp,0xd8
    0x269bd1b: pop    rbx
    0x269bd1c: pop    r12
    0x269bd1e: pop    r14
    0x269bd20: pop    r15
    0x269bd22: ret
    0x269bd23: mov    rbx,rax
    0x269bd26: mov    rdi,rsp
    0x269bd29: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bd2e: jmp    269bd33
    0x269bd30: mov    rbx,rax
    0x269bd33: lea    rdi,[rsp+0x10]
    0x269bd38: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x269bd3d: mov    rdi,rbx
    0x269bd40: call   1f76d40 <_Unwind_Resume@plt>
    0x269bd45: mov    rbx,rax
    0x269bd48: mov    rdi,rsp
    0x269bd4b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bd50: jmp    269bd55
    0x269bd52: mov    rbx,rax
    0x269bd55: lea    rdi,[rsp+0x40]
    0x269bd5a: call   1f2acc0 <std::__1::function<void (GameCore::City::Instance const*, unsigned int, int)>::~function()@plt>
    0x269bd5f: mov    rdi,rbx
    0x269bd62: call   1f76d40 <_Unwind_Resume@plt>
    0x269bd67: mov    rbx,rax
    0x269bd6a: mov    rdi,rsp
    0x269bd6d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bd72: jmp    269bd77
    0x269bd74: mov    rbx,rax
    0x269bd77: lea    rdi,[rsp+0x70]
    0x269bd7c: call   1e6b440 <std::__1::function<void (GameCore::Player::Instance const*, unsigned int, int)>::~function()@plt>
    0x269bd81: mov    rdi,rbx
    0x269bd84: call   1f76d40 <_Unwind_Resume@plt>
    0x269bd89: mov    rbx,rax
    0x269bd8c: mov    rdi,rsp
    0x269bd8f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269bd94: jmp    269bd99
    0x269bd96: mov    rbx,rax
    0x269bd99: lea    rdi,[rsp+0xa0]
    0x269bda1: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x269bda6: mov    rdi,rbx
    0x269bda9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269bb90);
}

// XP2 pending 0x269bdb0
void Heroes::Uninitialize() {
    /* XP2 assembly
    0x269bdb0: push   rbx
    0x269bdb1: mov    rbx,rdi
    0x269bdb4: mov    esi,0xffffffff
    0x269bdb9: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x269bdbe: lea    rdi,[rbx+0xb8]
    0x269bdc5: call   1e260c0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269bdca: mov    rdi,rax
    0x269bdcd: call   1fa7bd0 <eastl::vector<bool, eastl::allocator>::clear()@plt>
    0x269bdd2: lea    rdi,[rbx+0xe8]
    0x269bdd9: call   1e6a750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269bdde: mov    rdi,rax
    0x269bde1: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x269bde6: lea    rdi,[rbx+0x118]
    0x269bded: call   1e6a750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269bdf2: mov    rdi,rax
    0x269bdf5: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x269bdfa: lea    rdi,[rbx+0x148]
    0x269be01: call   1f24520 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269be06: mov    rdi,rax
    0x269be09: call   1e44420 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::clear()@plt>
    0x269be0e: lea    rdi,[rbx+0x178]
    0x269be15: call   1fb1230 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269be1a: mov    rdi,rax
    0x269be1d: call   1e1bfb0 <eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>::clear()@plt>
    0x269be22: mov    rdi,rbx
    0x269be25: pop    rbx
    0x269be26: jmp    1e194a0 <GameCore::Player::Heroes::UnsubscribeFromSignals()@plt>
    */
    xp2::unimplemented(0x269bdb0);
}

// XP2 pending 0x269be30
void Heroes::UnsubscribeFromSignals() {
    /* XP2 assembly
    0x269be30: push   rbx
    0x269be31: mov    rbx,rdi
    0x269be34: lea    rdi,[rbx+0x1a8]
    0x269be3b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x269be40: lea    rdi,[rbx+0x1b8]
    0x269be47: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x269be4c: lea    rdi,[rbx+0x1c8]
    0x269be53: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x269be58: add    rbx,0x1d8
    0x269be5f: mov    rdi,rbx
    0x269be62: pop    rbx
    0x269be63: jmp    1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    */
    xp2::unimplemented(0x269be30);
}

// XP2 pending 0x269c3c0
String::Basic Heroes::DiscoveryOrderToString() const {
    /* XP2 assembly
    0x269c3c0: push   rbp
    0x269c3c1: push   r15
    0x269c3c3: push   r14
    0x269c3c5: push   r13
    0x269c3c7: push   r12
    0x269c3c9: push   rbx
    0x269c3ca: sub    rsp,0xa8
    0x269c3d1: mov    rbx,rsi
    0x269c3d4: lea    rsi,[rip+0x8660cb]        # 2f024a6 <Serialization::CurrentVersion+0xfa>
    0x269c3db: mov    QWORD PTR [rsp+0x8],rdi
    0x269c3e0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c3e5: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x269c3ea: mov    r13,rax
    0x269c3ed: mov    QWORD PTR [rsp+0x18],rbx
    0x269c3f2: lea    rbp,[rbx+0x158]
    0x269c3f9: mov    rdi,rbp
    0x269c3fc: call   1edb810 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::begin() const@plt>
    0x269c401: mov    rbx,rax
    0x269c404: mov    QWORD PTR [rsp+0x20],rbp
    0x269c409: mov    rdi,rbp
    0x269c40c: call   1ecb3a0 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::end() const@plt>
    0x269c411: mov    rbp,rax
    0x269c414: cmp    rbx,rbp
    0x269c417: je     269c4b0
    0x269c41d: lea    r14,[rsp+0x10]
    0x269c422: lea    r15,[rsp+0x28]
    0x269c427: nop    WORD PTR [rax+rax*1+0x0]
    0x269c430: mov    esi,DWORD PTR [rbx]
    0x269c432: mov    rdi,r13
    0x269c435: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x269c43a: lea    r12,[rip+0x761b30]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x269c441: test   rax,rax
    0x269c444: je     269c451
    0x269c446: mov    rdi,rax
    0x269c449: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x269c44e: mov    r12,rax
    0x269c451: mov    rdi,r14
    0x269c454: lea    rsi,[rip+0x7608f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x269c45b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c460: mov    rdi,r15
    0x269c463: mov    rsi,r12
    0x269c466: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x269c46b: mov    rdi,r15
    0x269c46e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x269c473: mov    rdx,rax
    0x269c476: mov    ecx,DWORD PTR [rbx+0x4]
    0x269c479: xor    eax,eax
    0x269c47b: mov    rdi,r14
    0x269c47e: lea    rsi,[rip+0x86603c]        # 2f024c1 <Serialization::CurrentVersion+0x115>
    0x269c485: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x269c48a: mov    rdi,r15
    0x269c48d: call   1e2f960 <Localization::String::~String()@plt>
    0x269c492: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c497: mov    rsi,r14
    0x269c49a: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x269c49f: mov    rdi,r14
    0x269c4a2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c4a7: add    rbx,0x8
    0x269c4ab: cmp    rbx,rbp
    0x269c4ae: jne    269c430
    0x269c4b0: mov    rdi,r13
    0x269c4b3: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x269c4b8: mov    rbx,rax
    0x269c4bb: mov    rdi,r13
    0x269c4be: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x269c4c3: mov    r13,rax
    0x269c4c6: cmp    rbx,r13
    0x269c4c9: je     269c5c5
    0x269c4cf: mov    r12,QWORD PTR [rsp+0x20]
    0x269c4d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x269c4e0: mov    r15,QWORD PTR [rbx]
    0x269c4e3: test   r15,r15
    0x269c4e6: je     269c5b8
    0x269c4ec: mov    rdi,r15
    0x269c4ef: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x269c4f4: mov    ebp,eax
    0x269c4f6: mov    rdi,r12
    0x269c4f9: call   1edb810 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::begin() const@plt>
    0x269c4fe: mov    r14,rax
    0x269c501: mov    rdi,r12
    0x269c504: call   1ecb3a0 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::end() const@plt>
    0x269c509: cmp    r14,rax
    0x269c50c: je     269c53f
    0x269c50e: add    r14,0x8
    0x269c512: xor    ecx,ecx
    0x269c514: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x269c520: lea    rsi,[r14+0x8]
    0x269c524: cmp    DWORD PTR [r14-0x8],ebp
    0x269c528: mov    dl,0x1
    0x269c52a: je     269c52e
    0x269c52c: mov    edx,ecx
    0x269c52e: je     269c53a
    0x269c530: cmp    rax,r14
    0x269c533: mov    r14,rsi
    0x269c536: mov    ecx,edx
    0x269c538: jne    269c520
    0x269c53a: test   dl,0x1
    0x269c53d: jne    269c5b8
    0x269c53f: mov    rdi,QWORD PTR [rsp+0x18]
    0x269c544: mov    esi,ebp
    0x269c546: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x269c54b: mov    ebp,eax
    0x269c54d: lea    r14,[rsp+0x10]
    0x269c552: mov    rdi,r14
    0x269c555: lea    rsi,[rip+0x7607f6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x269c55c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c561: mov    rdi,r15
    0x269c564: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x269c569: lea    r15,[rsp+0x28]
    0x269c56e: mov    rdi,r15
    0x269c571: mov    rsi,rax
    0x269c574: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x269c579: mov    rdi,r15
    0x269c57c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x269c581: mov    rdx,rax
    0x269c584: movzx  ecx,bpl
    0x269c588: neg    ecx
    0x269c58a: xor    eax,eax
    0x269c58c: mov    rdi,r14
    0x269c58f: lea    rsi,[rip+0x865f2b]        # 2f024c1 <Serialization::CurrentVersion+0x115>
    0x269c596: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x269c59b: mov    rdi,r15
    0x269c59e: call   1e2f960 <Localization::String::~String()@plt>
    0x269c5a3: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c5a8: mov    rsi,r14
    0x269c5ab: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x269c5b0: mov    rdi,r14
    0x269c5b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c5b8: add    rbx,0x8
    0x269c5bc: cmp    rbx,r13
    0x269c5bf: jne    269c4e0
    0x269c5c5: mov    rax,QWORD PTR [rsp+0x8]
    0x269c5ca: add    rsp,0xa8
    0x269c5d1: pop    rbx
    0x269c5d2: pop    r12
    0x269c5d4: pop    r13
    0x269c5d6: pop    r14
    0x269c5d8: pop    r15
    0x269c5da: pop    rbp
    0x269c5db: ret
    0x269c5dc: jmp    269c5f1
    0x269c5de: jmp    269c5ec
    0x269c5e0: jmp    269c5f1
    0x269c5e2: jmp    269c5f1
    0x269c5e4: jmp    269c5f6
    0x269c5e6: jmp    269c5ec
    0x269c5e8: jmp    269c5f1
    0x269c5ea: jmp    269c5ec
    0x269c5ec: mov    rbx,rax
    0x269c5ef: jmp    269c603
    0x269c5f1: mov    rbx,rax
    0x269c5f4: jmp    269c60d
    0x269c5f6: mov    rbx,rax
    0x269c5f9: lea    rdi,[rsp+0x28]
    0x269c5fe: call   1e2f960 <Localization::String::~String()@plt>
    0x269c603: lea    rdi,[rsp+0x10]
    0x269c608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c60d: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c612: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c617: mov    rdi,rbx
    0x269c61a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269c3c0);
}

// XP2 pending 0x269cad0
bool Heroes::AIAttemptDiscoverHero() {
    /* XP2 assembly
    0x269cad0: push   rbp
    0x269cad1: push   r15
    0x269cad3: push   r14
    0x269cad5: push   r13
    0x269cad7: push   r12
    0x269cad9: push   rbx
    0x269cada: sub    rsp,0x28
    0x269cade: mov    rdi,QWORD PTR [rdi+0x98]
    0x269cae5: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x269caea: test   al,al
    0x269caec: je     269cc1a
    0x269caf2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269caf7: mov    r14,rax
    0x269cafa: xor    ebp,ebp
    0x269cafc: test   r14,r14
    0x269caff: je     269cc21
    0x269cb05: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cb0a: mov    rdi,rax
    0x269cb0d: call   1e6cc10 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const@plt>
    0x269cb12: test   eax,eax
    0x269cb14: js     269cb25
    0x269cb16: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cb1b: mov    rdi,rax
    0x269cb1e: call   1e6cc10 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const@plt>
    0x269cb23: mov    ebp,eax
    0x269cb25: lea    rbx,[rsp+0x10]
    0x269cb2a: mov    rdi,rbx
    0x269cb2d: mov    esi,ebp
    0x269cb2f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cb34: lea    rbp,[rsp+0x8]
    0x269cb39: xor    r15d,r15d
    0x269cb3c: xor    esi,esi
    0x269cb3e: mov    rdi,rbp
    0x269cb41: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cb46: mov    rdi,rbx
    0x269cb49: mov    rsi,rbp
    0x269cb4c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x269cb51: test   al,al
    0x269cb53: je     269cba6
    0x269cb55: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269cb5a: mov    rbx,rax
    0x269cb5d: lea    r13,[rsp+0x20]
    0x269cb62: lea    r12,[rsp+0x10]
    0x269cb67: mov    rdi,r13
    0x269cb6a: mov    rsi,r12
    0x269cb6d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269cb72: lea    rbp,[rsp+0x8]
    0x269cb77: mov    rdi,rbp
    0x269cb7a: mov    rsi,rbx
    0x269cb7d: mov    rdx,r13
    0x269cb80: call   1fafe60 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(FixedPointT<8u>)@plt>
    0x269cb85: mov    rdi,r12
    0x269cb88: mov    rsi,rbp
    0x269cb8b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269cb90: mov    rdi,r14
    0x269cb93: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x269cb98: mov    ebx,eax
    0x269cb9a: mov    rdi,r12
    0x269cb9d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269cba2: cmp    ebx,eax
    0x269cba4: jl     269cc1a
    0x269cba6: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cbab: mov    rdi,rax
    0x269cbae: call   1f025f0 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const@plt>
    0x269cbb3: test   eax,eax
    0x269cbb5: js     269cbc7
    0x269cbb7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cbbc: mov    rdi,rax
    0x269cbbf: call   1f025f0 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const@plt>
    0x269cbc4: mov    r15d,eax
    0x269cbc7: lea    rbx,[rsp+0x8]
    0x269cbcc: mov    rdi,rbx
    0x269cbcf: mov    esi,r15d
    0x269cbd2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cbd7: lea    rbp,[rsp+0x18]
    0x269cbdc: xor    esi,esi
    0x269cbde: mov    rdi,rbp
    0x269cbe1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cbe6: mov    rdi,rbx
    0x269cbe9: mov    rsi,rbp
    0x269cbec: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x269cbf1: test   al,al
    0x269cbf3: je     269cc1e
    0x269cbf5: lea    rdx,[rip+0x865926]        # 2f02522 <Serialization::CurrentVersion+0x176>
    0x269cbfc: mov    esi,0x64
    0x269cc01: mov    rdi,r14
    0x269cc04: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x269cc09: movzx  ebx,ax
    0x269cc0c: lea    rdi,[rsp+0x8]
    0x269cc11: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269cc16: cmp    eax,ebx
    0x269cc18: jge    269cc1e
    0x269cc1a: xor    ebp,ebp
    0x269cc1c: jmp    269cc21
    0x269cc1e: mov    bpl,0x1
    0x269cc21: mov    eax,ebp
    0x269cc23: add    rsp,0x28
    0x269cc27: pop    rbx
    0x269cc28: pop    r12
    0x269cc2a: pop    r13
    0x269cc2c: pop    r14
    0x269cc2e: pop    r15
    0x269cc30: pop    rbp
    0x269cc31: ret
    */
    xp2::unimplemented(0x269cad0);
}

// XP2 pending 0x269cf90
GameCore::HeroClassTypes Heroes::InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance * pkToPlayer, bool bForce) {
    /* XP2 assembly
    0x269cf90: push   rbp
    0x269cf91: push   r15
    0x269cf93: push   r14
    0x269cf95: push   r13
    0x269cf97: push   r12
    0x269cf99: push   rbx
    0x269cf9a: sub    rsp,0x58
    0x269cf9e: mov    ebp,edx
    0x269cfa0: mov    rbx,rsi
    0x269cfa3: mov    r12,rdi
    0x269cfa6: mov    r14d,0xffffffff
    0x269cfac: test   rbx,rbx
    0x269cfaf: je     269d33f
    0x269cfb5: mov    rdi,rbx
    0x269cfb8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269cfbd: mov    r15d,eax
    0x269cfc0: cmp    r15d,0x3f
    0x269cfc4: ja     269d33f
    0x269cfca: mov    rdi,r12
    0x269cfcd: call   1f7e110 <GameCore::Player::Heroes::CanDiscoverHeroes() const@plt>
    0x269cfd2: test   al,al
    0x269cfd4: je     269d33f
    0x269cfda: mov    rdi,QWORD PTR [r12+0x98]
    0x269cfe2: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x269cfe7: test   al,al
    0x269cfe9: je     269cffb
    0x269cfeb: mov    rdi,r12
    0x269cfee: call   1f06b20 <GameCore::Player::Heroes::AIAttemptDiscoverHero()@plt>
    0x269cff3: test   al,al
    0x269cff5: je     269d33f
    0x269cffb: mov    DWORD PTR [rsp+0x14],ebp
    0x269cfff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269d004: mov    QWORD PTR [rsp+0x50],rax
    0x269d009: mov    rdi,rbx
    0x269d00c: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x269d011: mov    rdi,rax
    0x269d014: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x269d019: mov    ebp,eax
    0x269d01b: mov    rdi,QWORD PTR [r12+0x98]
    0x269d023: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269d028: cmp    ebp,eax
    0x269d02a: jne    269d093
    0x269d02c: mov    rdi,rbx
    0x269d02f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269d034: mov    r13d,eax
    0x269d037: test   r13d,r13d
    0x269d03a: mov    ebp,DWORD PTR [rsp+0x14]
    0x269d03e: js     269d0a9
    0x269d040: lea    rdi,[r12+0x128]
    0x269d048: mov    QWORD PTR [rsp+0x18],rdi
    0x269d04d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x269d052: cmp    r13d,eax
    0x269d055: jge    269d0a9
    0x269d057: lea    rdi,[r12+0x118]
    0x269d05f: call   1e6a750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269d064: mov    rdi,rax
    0x269d067: mov    esi,r13d
    0x269d06a: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x269d06f: add    DWORD PTR [rax],0x1
    0x269d072: mov    rdi,QWORD PTR [rsp+0x18]
    0x269d077: mov    esi,r13d
    0x269d07a: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x269d07f: cmp    DWORD PTR [rax],0x1
    0x269d082: sete   al
    0x269d085: mov    DWORD PTR [rsp+0x18],eax
    0x269d089: test   bpl,bpl
    0x269d08c: je     269d0ba
    0x269d08e: jmp    269d260
    0x269d093: mov    DWORD PTR [rsp+0x18],0x0
    0x269d09b: mov    ebp,DWORD PTR [rsp+0x14]
    0x269d09f: test   bpl,bpl
    0x269d0a2: je     269d0ba
    0x269d0a4: jmp    269d260
    0x269d0a9: mov    DWORD PTR [rsp+0x18],0x0
    0x269d0b1: test   bpl,bpl
    0x269d0b4: jne    269d260
    0x269d0ba: lea    rdi,[rsp+0x8]
    0x269d0bf: xor    r13d,r13d
    0x269d0c2: xor    esi,esi
    0x269d0c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d0c9: cmp    BYTE PTR [rsp+0x18],0x0
    0x269d0ce: je     269d137
    0x269d0d0: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d0d5: mov    rdi,rax
    0x269d0d8: call   1e1d030 <GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const@plt>
    0x269d0dd: test   eax,eax
    0x269d0df: js     269d0f1
    0x269d0e1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d0e6: mov    rdi,rax
    0x269d0e9: call   1e1d030 <GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() const@plt>
    0x269d0ee: mov    r13d,eax
    0x269d0f1: lea    rdi,[rsp+0x8]
    0x269d0f6: mov    esi,r13d
    0x269d0f9: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x269d0fe: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269d103: mov    rbp,rax
    0x269d106: lea    rdi,[rsp+0x40]
    0x269d10b: lea    rsi,[rsp+0x8]
    0x269d110: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269d115: lea    r13,[rsp+0x10]
    0x269d11a: mov    rdi,r13
    0x269d11d: mov    rsi,rbp
    0x269d120: lea    rdx,[rsp+0x40]
    0x269d125: call   1e93e50 <GameCore::Rules::Economic::Instance::AdjustForGameSpeedInverted(FixedPointT<8u>)@plt>
    0x269d12a: lea    rdi,[rsp+0x8]
    0x269d12f: mov    rsi,r13
    0x269d132: jmp    269d203
    0x269d137: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d13c: mov    rdi,rax
    0x269d13f: call   1eeb150 <GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const@plt>
    0x269d144: test   eax,eax
    0x269d146: js     269d159
    0x269d148: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d14d: mov    rdi,rax
    0x269d150: call   1eeb150 <GameCore::Game::GlobalParameters::HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() const@plt>
    0x269d155: mov    esi,eax
    0x269d157: jmp    269d15b
    0x269d159: xor    esi,esi
    0x269d15b: lea    r13,[rsp+0x10]
    0x269d160: mov    rdi,r13
    0x269d163: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d168: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269d16d: mov    rbp,rax
    0x269d170: lea    rdi,[rsp+0x30]
    0x269d175: mov    rsi,r13
    0x269d178: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269d17d: lea    r13,[rsp+0x38]
    0x269d182: mov    rdi,r13
    0x269d185: mov    rsi,rbp
    0x269d188: lea    rdx,[rsp+0x30]
    0x269d18d: call   1e93e50 <GameCore::Rules::Economic::Instance::AdjustForGameSpeedInverted(FixedPointT<8u>)@plt>
    0x269d192: lea    rdi,[rsp+0x10]
    0x269d197: mov    rsi,r13
    0x269d19a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269d19f: lea    rax,[r12+0xe8]
    0x269d1a7: mov    QWORD PTR [rsp+0x48],rax
    0x269d1ac: lea    rdi,[r12+0xf8]
    0x269d1b4: mov    esi,r15d
    0x269d1b7: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x269d1bc: mov    esi,DWORD PTR [rax]
    0x269d1be: lea    rbp,[rsp+0x38]
    0x269d1c3: mov    rdi,rbp
    0x269d1c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d1cb: mov    rdi,rbp
    0x269d1ce: lea    rsi,[rsp+0x10]
    0x269d1d3: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x269d1d8: mov    rdi,rbp
    0x269d1db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269d1e0: mov    r13d,eax
    0x269d1e3: mov    rdi,QWORD PTR [rsp+0x48]
    0x269d1e8: call   1e6a750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269d1ed: mov    rdi,rax
    0x269d1f0: mov    esi,r15d
    0x269d1f3: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x269d1f8: mov    DWORD PTR [rax],r13d
    0x269d1fb: lea    rdi,[rsp+0x8]
    0x269d200: mov    rsi,rbp
    0x269d203: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269d208: lea    rbp,[rsp+0x10]
    0x269d20d: mov    esi,0x64
    0x269d212: mov    rdi,rbp
    0x269d215: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d21a: lea    rdi,[rsp+0x8]
    0x269d21f: mov    rsi,rbp
    0x269d222: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x269d227: test   al,al
    0x269d229: je     269d231
    0x269d22b: mov    ebp,DWORD PTR [rsp+0x14]
    0x269d22f: jmp    269d260
    0x269d231: lea    rdx,[rip+0x865381]        # 2f025b9 <Serialization::CurrentVersion+0x20d>
    0x269d238: mov    esi,0x64
    0x269d23d: mov    rdi,QWORD PTR [rsp+0x50]
    0x269d242: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x269d247: movzx  ebp,ax
    0x269d24a: lea    rdi,[rsp+0x8]
    0x269d24f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269d254: cmp    eax,ebp
    0x269d256: mov    ebp,DWORD PTR [rsp+0x14]
    0x269d25a: jl     269d33f
    0x269d260: mov    rdi,r12
    0x269d263: call   1eaa0b0 <GameCore::Player::Heroes::GetNextHeroClassDiscovery() const@plt>
    0x269d268: mov    r13d,eax
    0x269d26b: cmp    r13d,0xffffffff
    0x269d26f: je     269d33f
    0x269d275: mov    r14d,ebp
    0x269d278: lea    rdi,[rsp+0x8]
    0x269d27d: call   1eba520 <GameCore::Player::HeroDiscoverySourceData::HeroDiscoverySourceData()@plt>
    0x269d282: mov    ebp,DWORD PTR [rsp+0x18]
    0x269d286: mov    eax,ebp
    0x269d288: add    al,0x3
    0x269d28a: movzx  eax,al
    0x269d28d: mov    DWORD PTR [rsp+0x8],eax
    0x269d291: mov    rdi,rbx
    0x269d294: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269d299: mov    DWORD PTR [rsp+0xc],eax
    0x269d29d: mov    rax,QWORD PTR [rsp+0x8]
    0x269d2a2: mov    QWORD PTR [rsp+0x28],rax
    0x269d2a7: lea    rcx,[rsp+0x28]
    0x269d2ac: mov    edx,0x1
    0x269d2b1: mov    rdi,r12
    0x269d2b4: mov    esi,r13d
    0x269d2b7: call   1f4e050 <GameCore::Player::Heroes::SetHeroDiscovered(GameCore::HeroClassTypes, bool, GameCore::Player::HeroDiscoverySourceData)@plt>
    0x269d2bc: lea    rdi,[rsp+0x28]
    0x269d2c1: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x269d2c6: test   bpl,bpl
    0x269d2c9: jne    269d2ee
    0x269d2cb: test   r14b,r14b
    0x269d2ce: jne    269d2ee
    0x269d2d0: lea    rdi,[r12+0xe8]
    0x269d2d8: call   1e6a750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::edit()@plt>
    0x269d2dd: mov    rdi,rax
    0x269d2e0: mov    esi,r15d
    0x269d2e3: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x269d2e8: mov    DWORD PTR [rax],0x0
    0x269d2ee: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x269d2f3: mov    rbx,rax
    0x269d2f6: mov    rdi,QWORD PTR [r12+0x98]
    0x269d2fe: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269d303: mov    ebp,eax
    0x269d305: lea    rsi,[rip+0x8652f9]        # 2f02605 <Serialization::CurrentVersion+0x259>
    0x269d30c: lea    rdi,[rsp+0x20]
    0x269d311: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269d316: lea    rcx,[rsp+0x20]
    0x269d31b: mov    rdi,rbx
    0x269d31e: mov    esi,r13d
    0x269d321: mov    edx,ebp
    0x269d323: call   1e5afc0 <GameCore::Game::HeroesManager::LogEvent(GameCore::HeroClassTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>) const@plt>
    0x269d328: lea    rdi,[rsp+0x20]
    0x269d32d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269d332: lea    rdi,[rsp+0x8]
    0x269d337: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x269d33c: mov    r14d,r13d
    0x269d33f: mov    eax,r14d
    0x269d342: add    rsp,0x58
    0x269d346: pop    rbx
    0x269d347: pop    r12
    0x269d349: pop    r13
    0x269d34b: pop    r14
    0x269d34d: pop    r15
    0x269d34f: pop    rbp
    0x269d350: ret
    0x269d351: mov    rbx,rax
    0x269d354: lea    rdi,[rsp+0x20]
    0x269d359: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269d35e: jmp    269d372
    0x269d360: mov    rbx,rax
    0x269d363: lea    rdi,[rsp+0x28]
    0x269d368: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x269d36d: jmp    269d372
    0x269d36f: mov    rbx,rax
    0x269d372: lea    rdi,[rsp+0x8]
    0x269d377: call   1f4ac30 <GameCore::Player::HeroDiscoverySourceData::~HeroDiscoverySourceData()@plt>
    0x269d37c: mov    rdi,rbx
    0x269d37f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x269cf90);
}

// XP2 pending 0x269d7f0
bool Heroes::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    /* XP2 assembly
    0x269d7f0: push   rbp
    0x269d7f1: push   r15
    0x269d7f3: push   r14
    0x269d7f5: push   r13
    0x269d7f7: push   r12
    0x269d7f9: push   rbx
    0x269d7fa: sub    rsp,0x18
    0x269d7fe: mov    rbx,rdi
    0x269d801: mov    rdi,QWORD PTR [rbx+0x98]
    0x269d808: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x269d80d: mov    bpl,0x1
    0x269d810: test   al,al
    0x269d812: je     269d8cf
    0x269d818: add    rbx,0x188
    0x269d81f: mov    rdi,rbx
    0x269d822: call   1e95fa0 <eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>::size() const@plt>
    0x269d827: test   eax,eax
    0x269d829: je     269d8cf
    0x269d82f: mov    rdi,rbx
    0x269d832: call   1e92bf0 <eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>::back() const@plt>
    0x269d837: mov    r14,rax
    0x269d83a: call   1e3f090 <GameCore::Player::Heroes::GetCurrentEra() const@plt>
    0x269d83f: cmp    DWORD PTR [r14+0x4],eax
    0x269d843: je     269d8cd
    0x269d849: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d84e: mov    rdi,rax
    0x269d851: call   1e53f00 <GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const@plt>
    0x269d856: test   eax,eax
    0x269d858: js     269d86b
    0x269d85a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d85f: mov    rdi,rax
    0x269d862: call   1e53f00 <GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const@plt>
    0x269d867: mov    esi,eax
    0x269d869: jmp    269d86d
    0x269d86b: xor    esi,esi
    0x269d86d: lea    r15,[rsp+0x10]
    0x269d872: mov    rdi,r15
    0x269d875: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d87a: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269d87f: mov    rbx,rax
    0x269d882: mov    r12,rsp
    0x269d885: mov    rdi,r12
    0x269d888: mov    rsi,r15
    0x269d88b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269d890: lea    r13,[rsp+0x8]
    0x269d895: mov    rdi,r13
    0x269d898: mov    rsi,rbx
    0x269d89b: mov    rdx,r12
    0x269d89e: call   1fafe60 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(FixedPointT<8u>)@plt>
    0x269d8a3: mov    rdi,r15
    0x269d8a6: mov    rsi,r13
    0x269d8a9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269d8ae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269d8b3: mov    rdi,rax
    0x269d8b6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x269d8bb: mov    ebx,eax
    0x269d8bd: sub    ebx,DWORD PTR [r14+0x8]
    0x269d8c1: mov    rdi,r15
    0x269d8c4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269d8c9: cmp    ebx,eax
    0x269d8cb: jge    269d8cf
    0x269d8cd: xor    ebp,ebp
    0x269d8cf: mov    eax,ebp
    0x269d8d1: add    rsp,0x18
    0x269d8d5: pop    rbx
    0x269d8d6: pop    r12
    0x269d8d8: pop    r13
    0x269d8da: pop    r14
    0x269d8dc: pop    r15
    0x269d8de: pop    rbp
    0x269d8df: ret
    */
    xp2::unimplemented(0x269d7f0);
}

// XP2 pending 0x269da30
void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x269da30: push   rbx
    0x269da31: mov    rbx,rdi
    0x269da34: test   rsi,rsi
    0x269da37: je     269da5e
    0x269da39: cmp    QWORD PTR [rbx+0x98],rsi
    0x269da40: jne    269da5e
    0x269da42: mov    rdi,rbx
    0x269da45: call   1f5aab0 <GameCore::Player::Heroes::IsAllowedToUse() const@plt>
    0x269da4a: test   al,al
    0x269da4c: je     269da5e
    0x269da4e: lea    rdi,[rbx+0x158]
    0x269da55: call   1e5ef80 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::size() const@plt>
    0x269da5a: test   eax,eax
    0x269da5c: je     269da60
    0x269da5e: pop    rbx
    0x269da5f: ret
    0x269da60: mov    rdi,rbx
    0x269da63: pop    rbx
    0x269da64: jmp    1ed03c0 <GameCore::Player::Heroes::RebuildHeroDiscoveryOrder()@plt>
    */
    xp2::unimplemented(0x269da30);
}

// XP2 pending 0x269da70
void Heroes::OnPlayerPropertyChanged(const GameCore::Player::Instance * pkPlayer, unsigned int uiKey, int iDelta) {
    /* XP2 assembly
    0x269da70: push   rbp
    0x269da71: push   r15
    0x269da73: push   r14
    0x269da75: push   r13
    0x269da77: push   r12
    0x269da79: push   rbx
    0x269da7a: sub    rsp,0x38
    0x269da7e: mov    DWORD PTR [rsp+0xc],ecx
    0x269da82: mov    ebp,edx
    0x269da84: mov    rbx,rdi
    0x269da87: mov    rdi,rsi
    0x269da8a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269da8f: mov    r14d,eax
    0x269da92: mov    rdi,QWORD PTR [rbx+0x98]
    0x269da99: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269da9e: mov    DWORD PTR [rsp+0x8],ebp
    0x269daa2: cmp    ebp,0x625f6199
    0x269daa8: jne    269dc2e
    0x269daae: cmp    r14d,eax
    0x269dab1: jne    269dc2e
    0x269dab7: mov    rdi,QWORD PTR [rbx+0x98]
    0x269dabe: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x269dac3: mov    rbx,rax
    0x269dac6: mov    rdi,rbx
    0x269dac9: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x269dace: mov    QWORD PTR [rsp+0x10],rax
    0x269dad3: mov    rdi,rbx
    0x269dad6: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x269dadb: mov    QWORD PTR [rsp],rax
    0x269dadf: lea    rdi,[rsp+0x10]
    0x269dae4: mov    rsi,rsp
    0x269dae7: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x269daec: test   al,al
    0x269daee: je     269dc2e
    0x269daf4: lea    r13,[rsp+0x10]
    0x269daf9: lea    r15,[rsp+0x30]
    0x269dafe: lea    r12,[rsp+0x28]
    0x269db03: mov    rbp,rsp
    0x269db06: cs nop WORD PTR [rax+rax*1+0x0]
    0x269db10: mov    rdi,r13
    0x269db13: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x269db18: mov    rbx,rax
    0x269db1b: mov    rdi,rbx
    0x269db1e: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x269db23: test   al,al
    0x269db25: je     269dc13
    0x269db2b: mov    rdi,rbx
    0x269db2e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x269db33: mov    edi,eax
    0x269db35: call   1ebc620 <GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(GameCore::UnitTypes)@plt>
    0x269db3a: mov    rdi,r15
    0x269db3d: mov    esi,eax
    0x269db3f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269db44: lea    rbp,[rsp+0x20]
    0x269db49: mov    rdi,rbp
    0x269db4c: mov    esi,DWORD PTR [rsp+0xc]
    0x269db50: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269db55: xor    ecx,ecx
    0x269db57: mov    rdi,r12
    0x269db5a: mov    rsi,r15
    0x269db5d: mov    rdx,rbp
    0x269db60: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x269db65: mov    rdi,r15
    0x269db68: mov    rsi,rbx
    0x269db6b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x269db70: mov    rdi,r15
    0x269db73: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x269db78: mov    r14,rax
    0x269db7b: mov    rdi,r14
    0x269db7e: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x269db83: mov    rcx,QWORD PTR [rax]
    0x269db86: mov    esi,0xb16c65f9
    0x269db8b: mov    rdi,rax
    0x269db8e: call   QWORD PTR [rcx+0x70]
    0x269db91: mov    rdi,rax
    0x269db94: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x269db99: mov    ebx,eax
    0x269db9b: test   ebx,ebx
    0x269db9d: je     269dc10
    0x269db9f: mov    rdi,r12
    0x269dba2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269dba7: add    ebx,eax
    0x269dba9: mov    rdi,r14
    0x269dbac: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x269dbb1: mov    rcx,QWORD PTR [rax]
    0x269dbb4: mov    esi,0xb16c65f9
    0x269dbb9: mov    rdi,rax
    0x269dbbc: mov    edx,ebx
    0x269dbbe: call   QWORD PTR [rcx+0x90]
    0x269dbc4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269dbc9: mov    rdi,rax
    0x269dbcc: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x269dbd1: lea    rdi,[rax+0x1620]
    0x269dbd8: mov    edx,0xb16c65f9
    0x269dbdd: mov    rsi,r14
    0x269dbe0: call   1ee3650 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance*, unsigned int)@plt>
    0x269dbe5: mov    esi,0xbba42db5
    0x269dbea: lea    rdi,[rsp+0x18]
    0x269dbef: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x269dbf4: mov    rdi,r15
    0x269dbf7: mov    rsi,r14
    0x269dbfa: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x269dbff: mov    rdi,QWORD PTR [rsp+0x18]
    0x269dc04: mov    rsi,r15
    0x269dc07: mov    edx,DWORD PTR [rsp+0x8]
    0x269dc0b: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x269dc10: mov    rbp,rsp
    0x269dc13: mov    rdi,r13
    0x269dc16: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x269dc1b: mov    rdi,r13
    0x269dc1e: mov    rsi,rbp
    0x269dc21: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x269dc26: test   al,al
    0x269dc28: jne    269db10
    0x269dc2e: add    rsp,0x38
    0x269dc32: pop    rbx
    0x269dc33: pop    r12
    0x269dc35: pop    r13
    0x269dc37: pop    r14
    0x269dc39: pop    r15
    0x269dc3b: pop    rbp
    0x269dc3c: ret
    */
    xp2::unimplemented(0x269da70);
}

// XP2 pending 0x269dc40
void Heroes::OnCityPropertyChanged(const GameCore::City::Instance * pkCity, unsigned int uiKey, int iDelta) {
    /* XP2 assembly
    0x269dc40: push   rbp
    0x269dc41: push   r15
    0x269dc43: push   r14
    0x269dc45: push   r13
    0x269dc47: push   r12
    0x269dc49: push   rbx
    0x269dc4a: sub    rsp,0x58
    0x269dc4e: mov    DWORD PTR [rsp+0xc],ecx
    0x269dc52: mov    ebp,edx
    0x269dc54: mov    r13,rsi
    0x269dc57: mov    rbx,rdi
    0x269dc5a: mov    rdi,r13
    0x269dc5d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x269dc62: mov    r14d,eax
    0x269dc65: mov    rdi,QWORD PTR [rbx+0x98]
    0x269dc6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269dc71: mov    DWORD PTR [rsp+0x8],ebp
    0x269dc75: cmp    ebp,0xabe36d13
    0x269dc7b: jne    269de6b
    0x269dc81: cmp    r14d,eax
    0x269dc84: jne    269de6b
    0x269dc8a: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x269dc8f: mov    QWORD PTR [rsp+0x28],rax
    0x269dc94: mov    rdi,QWORD PTR [rbx+0x98]
    0x269dc9b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x269dca0: mov    rbx,rax
    0x269dca3: mov    rdi,rbx
    0x269dca6: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x269dcab: mov    QWORD PTR [rsp+0x18],rax
    0x269dcb0: mov    rdi,rbx
    0x269dcb3: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x269dcb8: mov    QWORD PTR [rsp+0x10],rax
    0x269dcbd: lea    rdi,[rsp+0x18]
    0x269dcc2: lea    rsi,[rsp+0x10]
    0x269dcc7: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x269dccc: test   al,al
    0x269dcce: je     269de6b
    0x269dcd4: lea    rbp,[rsp+0x18]
    0x269dcd9: lea    rbx,[rsp+0x48]
    0x269dcde: lea    r14,[rsp+0x50]
    0x269dce3: lea    r15,[rsp+0x10]
    0x269dce8: mov    QWORD PTR [rsp+0x20],r13
    0x269dced: nop    DWORD PTR [rax]
    0x269dcf0: mov    rdi,rbp
    0x269dcf3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x269dcf8: mov    r12,rax
    0x269dcfb: mov    rdi,r12
    0x269dcfe: call   1fb8fd0 <GameCore::Unit::Instance::IsHero() const@plt>
    0x269dd03: test   al,al
    0x269dd05: je     269de50
    0x269dd0b: mov    rdi,r12
    0x269dd0e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x269dd13: mov    edi,eax
    0x269dd15: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x269dd1a: cmp    eax,0xffffffff
    0x269dd1d: je     269de50
    0x269dd23: mov    rdi,rbx
    0x269dd26: mov    rsi,QWORD PTR [rsp+0x28]
    0x269dd2b: mov    edx,eax
    0x269dd2d: call   1f6e3d0 <GameCore::Game::HeroesManager::GetHeroOriginCityID(GameCore::HeroClassTypes) const@plt>
    0x269dd32: mov    rdi,r14
    0x269dd35: mov    rsi,r13
    0x269dd38: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x269dd3d: mov    rdi,rbx
    0x269dd40: mov    rsi,r14
    0x269dd43: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x269dd48: test   al,al
    0x269dd4a: jne    269de50
    0x269dd50: mov    rdi,r12
    0x269dd53: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x269dd58: mov    edi,eax
    0x269dd5a: call   1ebc620 <GameCore::Rules::Units::Shared::Instance::GetUnitBaseLifespan(GameCore::UnitTypes)@plt>
    0x269dd5f: mov    rdi,r14
    0x269dd62: mov    esi,eax
    0x269dd64: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269dd69: lea    rbx,[rsp+0x38]
    0x269dd6e: mov    rdi,rbx
    0x269dd71: mov    esi,DWORD PTR [rsp+0xc]
    0x269dd75: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269dd7a: xor    ecx,ecx
    0x269dd7c: lea    r13,[rsp+0x40]
    0x269dd81: mov    rdi,r13
    0x269dd84: mov    rsi,r14
    0x269dd87: mov    rdx,rbx
    0x269dd8a: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x269dd8f: mov    rdi,r14
    0x269dd92: mov    rsi,r12
    0x269dd95: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x269dd9a: mov    rdi,r14
    0x269dd9d: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x269dda2: mov    r12,rax
    0x269dda5: mov    rdi,r12
    0x269dda8: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x269ddad: mov    rcx,QWORD PTR [rax]
    0x269ddb0: mov    esi,0xb16c65f9
    0x269ddb5: mov    rdi,rax
    0x269ddb8: call   QWORD PTR [rcx+0x70]
    0x269ddbb: mov    rdi,rax
    0x269ddbe: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x269ddc3: mov    ebx,eax
    0x269ddc5: test   ebx,ebx
    0x269ddc7: je     269de3a
    0x269ddc9: mov    rdi,r13
    0x269ddcc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269ddd1: add    ebx,eax
    0x269ddd3: mov    rdi,r12
    0x269ddd6: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x269dddb: mov    rcx,QWORD PTR [rax]
    0x269ddde: mov    esi,0xb16c65f9
    0x269dde3: mov    rdi,rax
    0x269dde6: mov    edx,ebx
    0x269dde8: call   QWORD PTR [rcx+0x90]
    0x269ddee: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269ddf3: mov    rdi,rax
    0x269ddf6: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x269ddfb: lea    rdi,[rax+0x1620]
    0x269de02: mov    edx,0xb16c65f9
    0x269de07: mov    rsi,r12
    0x269de0a: call   1ee3650 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance*, unsigned int)@plt>
    0x269de0f: mov    esi,0xbba42db5
    0x269de14: lea    rdi,[rsp+0x30]
    0x269de19: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x269de1e: mov    rdi,r14
    0x269de21: mov    rsi,r12
    0x269de24: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x269de29: mov    rdi,QWORD PTR [rsp+0x30]
    0x269de2e: mov    rsi,r14
    0x269de31: mov    edx,DWORD PTR [rsp+0x8]
    0x269de35: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x269de3a: lea    rbx,[rsp+0x48]
    0x269de3f: mov    r13,QWORD PTR [rsp+0x20]
    0x269de44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x269de50: mov    rdi,rbp
    0x269de53: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x269de58: mov    rdi,rbp
    0x269de5b: mov    rsi,r15
    0x269de5e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x269de63: test   al,al
    0x269de65: jne    269dcf0
    0x269de6b: add    rsp,0x58
    0x269de6f: pop    rbx
    0x269de70: pop    r12
    0x269de72: pop    r13
    0x269de74: pop    r14
    0x269de76: pop    r15
    0x269de78: pop    rbp
    0x269de79: ret
    */
    xp2::unimplemented(0x269dc40);
}

// XP2 pending 0x269de80
void Heroes::OnBuildingConstructed(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    /* XP2 assembly
    0x269de80: push   rbp
    0x269de81: push   r14
    0x269de83: push   rbx
    0x269de84: mov    r14d,edx
    0x269de87: mov    rbx,rdi
    0x269de8a: mov    rdi,rsi
    0x269de8d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x269de92: mov    ebp,eax
    0x269de94: mov    rdi,QWORD PTR [rbx+0x98]
    0x269de9b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x269dea0: cmp    r14d,0xffffffff
    0x269dea4: je     269def1
    0x269dea6: cmp    ebp,eax
    0x269dea8: jne    269def1
    0x269deaa: cmp    DWORD PTR [rbx+0x1e8],0xffffffff
    0x269deb1: je     269def1
    0x269deb3: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x269deb8: mov    esi,DWORD PTR [rbx+0x1e8]
    0x269debe: mov    rdi,rax
    0x269dec1: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x269dec6: test   rax,rax
    0x269dec9: je     269def1
    0x269decb: mov    rdi,rax
    0x269dece: call   1edcf60 <GameCore::Definition::Project::GetRequiredBuildingReference() const@plt>
    0x269ded3: test   rax,rax
    0x269ded6: je     269def1
    0x269ded8: mov    rdi,rax
    0x269dedb: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x269dee0: cmp    eax,r14d
    0x269dee3: jne    269def1
    0x269dee5: mov    rdi,rbx
    0x269dee8: pop    rbx
    0x269dee9: pop    r14
    0x269deeb: pop    rbp
    0x269deec: jmp    1e58ab0 <GameCore::Player::Heroes::RefreshHeroDiscoveryProject()@plt>
    0x269def1: pop    rbx
    0x269def2: pop    r14
    0x269def4: pop    rbp
    0x269def5: ret
    */
    xp2::unimplemented(0x269de80);
}

} // namespace xp2::GameCore::Player
