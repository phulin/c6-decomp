#include "GameCore/Reporting/Notification/Instance.hpp"
#include "XP2/Types.hpp"
#include "Simulation/PlayerDecisions.hpp"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2dd00
void Instance::SetPlayerID(std::int32_t player) { owner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x2d2e410
void Instance::SetAddedTurn(const Simulation::PlayerDecisions& player) { added_turn = player.turn; }

// Linux XP2 RVA 0x2722dd0
bool Instance::IsDismissed() const { return dismissed; }

// Linux XP2 RVA 0x2cd05c0
std::uint32_t Instance::GetSeverity() const { return severity; }

// Linux XP2 RVA 0x2d313c0
bool Instance::HasBeenActivated() const { return activated; }

// Linux XP2 RVA 0x2ab70e0
bool Instance::IsLocked() const { return locks > 0; }

// Linux XP2 RVA 0x2722e10
GameCore::Player::ComponentID Instance::GetID() const { return {owner, component_type, id}; }

// XP2 pending 0x2722dc0
GameCore::Notifications::Types Instance::GetType() const {
    /* XP2 assembly
    0x2722dc0: mov    eax,DWORD PTR [rdi+0x10]
    0x2722dc3: ret
    */
    ::xp2::unimplemented(0x2722dc0);
}

// XP2 pending 0x2cd0310
Localization::String & Instance::GetMessageA() const {
    /* XP2 assembly
    0x2cd0310: lea    rax,[rdi+0x20]
    0x2cd0314: ret
    */
    ::xp2::unimplemented(0x2cd0310);
}

// XP2 pending 0x2cd0320
Localization::String & Instance::GetSummary() const {
    /* XP2 assembly
    0x2cd0320: lea    rax,[rdi+0xa0]
    0x2cd0327: ret
    */
    ::xp2::unimplemented(0x2cd0320);
}

// XP2 pending 0x2cd0490
int Instance::GetExpireTurn() const {
    /* XP2 assembly
    0x2cd0490: mov    eax,DWORD PTR [rdi+0x18c]
    0x2cd0496: add    eax,DWORD PTR [rdi+0x188]
    0x2cd049c: ret
    */
    ::xp2::unimplemented(0x2cd0490);
}

// XP2 pending 0x2cd04f0
GameCore::Notifications::Group::Types Instance::GetGroup() const {
    /* XP2 assembly
    0x2cd04f0: mov    eax,DWORD PTR [rdi+0x18]
    0x2cd04f3: ret
    */
    ::xp2::unimplemented(0x2cd04f0);
}

// XP2 pending 0x2cd0640
bool Instance::IsAutoNotify() const {
    /* XP2 assembly
    0x2cd0640: mov    al,BYTE PTR [rdi+0x19b]
    0x2cd0646: ret
    */
    ::xp2::unimplemented(0x2cd0640);
}

// XP2 pending 0x2cd0650
bool Instance::IsLocationValid() const {
    /* XP2 assembly
    0x2cd0650: add    rdi,0x120
    0x2cd0657: jmp    1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    */
    ::xp2::unimplemented(0x2cd0650);
}

// XP2 pending 0x2d2d780
// XP2 pending 0x2d2d7c0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d2d780: push   rbx
    0x2d2d781: mov    rbx,rdi
    0x2d2d784: mov    rax,QWORD PTR [rip+0xdf19a5]        # 3b1f130 <vtable for GameCore::Reporting::Notification::Instance+0x28f08>
    0x2d2d78b: add    rax,0x10
    0x2d2d78f: mov    QWORD PTR [rbx],rax
    0x2d2d792: lea    rdi,[rbx+0x140]
    0x2d2d799: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2d2d79e: lea    rdi,[rbx+0xa0]
    0x2d2d7a5: call   1e2f960 <Localization::String::~String()@plt>
    0x2d2d7aa: add    rbx,0x20
    0x2d2d7ae: mov    rdi,rbx
    0x2d2d7b1: pop    rbx
    0x2d2d7b2: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    /* XP2 assembly
    0x2d2d7c0: push   rbx
    0x2d2d7c1: mov    rbx,rdi
    0x2d2d7c4: call   1e36190 <GameCore::Reporting::Notification::Instance::~Instance()@plt>
    0x2d2d7c9: mov    rdi,rbx
    0x2d2d7cc: pop    rbx
    0x2d2d7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d2d780);
}

// XP2 pending 0x2d2df60
bool Instance::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d2df60: push   r14
    0x2d2df62: push   rbx
    0x2d2df63: push   rax
    0x2d2df64: mov    rbx,rsi
    0x2d2df67: mov    r14,rdi
    0x2d2df6a: lea    rsi,[rsp+0x4]
    0x2d2df6f: mov    rdi,rbx
    0x2d2df72: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2df77: lea    rsi,[r14+0x8]
    0x2d2df7b: mov    rdi,rbx
    0x2d2df7e: call   1f4f720 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::NotificationID&)@plt>
    0x2d2df83: lea    rsi,[r14+0x10]
    0x2d2df87: mov    rdi,rbx
    0x2d2df8a: call   1f2b710 <Serialization::operator>>(Serialization::IStream&, GameCore::Notifications::Types&)@plt>
    0x2d2df8f: lea    rsi,[r14+0x14]
    0x2d2df93: mov    rdi,rbx
    0x2d2df96: call   1f25770 <Serialization::operator>>(Serialization::IStream&, GameCore::Notifications::Severity::Types&)@plt>
    0x2d2df9b: lea    rsi,[r14+0x20]
    0x2d2df9f: mov    rdi,rbx
    0x2d2dfa2: call   1f0f6b0 <Serialization::operator>>(Serialization::IStream&, Localization::String&)@plt>
    0x2d2dfa7: lea    rsi,[r14+0xa0]
    0x2d2dfae: mov    rdi,rbx
    0x2d2dfb1: call   1f0f6b0 <Serialization::operator>>(Serialization::IStream&, Localization::String&)@plt>
    0x2d2dfb6: lea    rsi,[r14+0x120]
    0x2d2dfbd: mov    rdi,rbx
    0x2d2dfc0: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x2d2dfc5: lea    rsi,[r14+0x128]
    0x2d2dfcc: mov    rdi,rbx
    0x2d2dfcf: call   1fa2730 <Serialization::operator>>(Serialization::IStream&, GameCore::Player::ComponentID&)@plt>
    0x2d2dfd4: lea    rsi,[r14+0x188]
    0x2d2dfdb: mov    rdi,rbx
    0x2d2dfde: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2dfe3: lea    rsi,[r14+0x18c]
    0x2d2dfea: mov    rdi,rbx
    0x2d2dfed: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2dff2: lea    rsi,[r14+0x198]
    0x2d2dff9: mov    rdi,rbx
    0x2d2dffc: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e001: lea    rsi,[r14+0x199]
    0x2d2e008: mov    rdi,rbx
    0x2d2e00b: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e010: lea    rsi,[r14+0x19a]
    0x2d2e017: mov    rdi,rbx
    0x2d2e01a: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e01f: cmp    DWORD PTR [rsp+0x4],0x2
    0x2d2e024: jl     2d2e098
    0x2d2e026: lea    rsi,[r14+0x190]
    0x2d2e02d: mov    rdi,rbx
    0x2d2e030: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d2e035: cmp    DWORD PTR [rsp+0x4],0x3
    0x2d2e03a: jl     2d2e098
    0x2d2e03c: lea    rsi,[r14+0x19b]
    0x2d2e043: mov    rdi,rbx
    0x2d2e046: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e04b: cmp    DWORD PTR [rsp+0x4],0x4
    0x2d2e050: jl     2d2e098
    0x2d2e052: lea    rsi,[r14+0x19c]
    0x2d2e059: mov    rdi,rbx
    0x2d2e05c: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e061: lea    rsi,[r14+0x140]
    0x2d2e068: mov    rdi,rbx
    0x2d2e06b: call   1f9da30 <Data::operator>>(Serialization::IStream&, Data::TypedVariantVectorMap&)@plt>
    0x2d2e070: cmp    DWORD PTR [rsp+0x4],0x5
    0x2d2e075: jl     2d2e098
    0x2d2e077: lea    rsi,[r14+0x19d]
    0x2d2e07e: mov    rdi,rbx
    0x2d2e081: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e086: add    r14,0x19e
    0x2d2e08d: mov    rdi,rbx
    0x2d2e090: mov    rsi,r14
    0x2d2e093: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x2d2e098: mov    al,0x1
    0x2d2e09a: add    rsp,0x8
    0x2d2e09e: pop    rbx
    0x2d2e09f: pop    r14
    0x2d2e0a1: ret
    */
    ::xp2::unimplemented(0x2d2df60);
}

// XP2 pending 0x2d2e0b0
bool Instance::Write(Serialization::OStream & writeTo) const {
    /* XP2 assembly
    0x2d2e0b0: push   r14
    0x2d2e0b2: push   rbx
    0x2d2e0b3: push   rax
    0x2d2e0b4: mov    rbx,rsi
    0x2d2e0b7: mov    r14,rdi
    0x2d2e0ba: lea    rsi,[rip+0x258d7f]        # 2f86e40 <GameCore::Reporting::Notification::CurrentVersion>
    0x2d2e0c1: mov    rdi,rbx
    0x2d2e0c4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e0c9: lea    rsi,[r14+0x8]
    0x2d2e0cd: mov    rdi,rbx
    0x2d2e0d0: call   1ef3a30 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::NotificationID const&)@plt>
    0x2d2e0d5: lea    rsi,[r14+0x10]
    0x2d2e0d9: mov    rdi,rbx
    0x2d2e0dc: call   1e5f750 <Serialization::operator<<(Serialization::OStream&, GameCore::Notifications::Types const&)@plt>
    0x2d2e0e1: lea    rsi,[r14+0x14]
    0x2d2e0e5: mov    rdi,rbx
    0x2d2e0e8: call   1e853d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Notifications::Severity::Types const&)@plt>
    0x2d2e0ed: lea    rsi,[r14+0x20]
    0x2d2e0f1: mov    rdi,rbx
    0x2d2e0f4: call   1f857a0 <Serialization::operator<<(Serialization::OStream&, Localization::String const&)@plt>
    0x2d2e0f9: lea    rsi,[r14+0xa0]
    0x2d2e100: mov    rdi,rbx
    0x2d2e103: call   1f857a0 <Serialization::operator<<(Serialization::OStream&, Localization::String const&)@plt>
    0x2d2e108: lea    rsi,[r14+0x120]
    0x2d2e10f: mov    rdi,rbx
    0x2d2e112: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x2d2e117: lea    rsi,[r14+0x128]
    0x2d2e11e: mov    rdi,rbx
    0x2d2e121: call   1f446f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Player::ComponentID const&)@plt>
    0x2d2e126: lea    rsi,[r14+0x188]
    0x2d2e12d: mov    rdi,rbx
    0x2d2e130: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e135: lea    rsi,[r14+0x18c]
    0x2d2e13c: mov    rdi,rbx
    0x2d2e13f: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e144: lea    rsi,[r14+0x198]
    0x2d2e14b: mov    rdi,rbx
    0x2d2e14e: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e153: lea    rsi,[r14+0x199]
    0x2d2e15a: mov    rdi,rbx
    0x2d2e15d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e162: lea    rsi,[r14+0x19a]
    0x2d2e169: mov    rdi,rbx
    0x2d2e16c: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e171: lea    rsi,[r14+0x190]
    0x2d2e178: mov    rdi,rbx
    0x2d2e17b: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d2e180: lea    rsi,[r14+0x19b]
    0x2d2e187: mov    rdi,rbx
    0x2d2e18a: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e18f: lea    rsi,[r14+0x19c]
    0x2d2e196: mov    rdi,rbx
    0x2d2e199: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e19e: lea    rdi,[r14+0x140]
    0x2d2e1a5: mov    edx,0x1
    0x2d2e1aa: mov    rsi,rbx
    0x2d2e1ad: call   1e24a60 <Data::TypedVariantVectorMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d2e1b2: lea    rsi,[r14+0x19d]
    0x2d2e1b9: mov    rdi,rbx
    0x2d2e1bc: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e1c1: lea    rsi,[r14+0x19e]
    0x2d2e1c8: mov    rdi,rbx
    0x2d2e1cb: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x2d2e1d0: mov    al,0x1
    0x2d2e1d2: add    rsp,0x8
    0x2d2e1d6: pop    rbx
    0x2d2e1d7: pop    r14
    0x2d2e1d9: ret
    */
    ::xp2::unimplemented(0x2d2e0b0);
}

// XP2 pending 0x2d2e430
void Instance::SetAddedTurn(int iTurn) {
    /* XP2 assembly
    0x2d2e430: mov    DWORD PTR [rdi+0x188],esi
    0x2d2e436: ret
    */
    ::xp2::unimplemented(0x2d2e430);
}

// XP2 pending 0x2d2e440
void Instance::SetExpireTurnDelta(int iTurnDelta) {
    /* XP2 assembly
    0x2d2e440: mov    DWORD PTR [rdi+0x18c],esi
    0x2d2e446: ret
    */
    ::xp2::unimplemented(0x2d2e440);
}

// XP2 pending 0x2d2e4a0
void Instance::SetPool(GameCore::Reporting::Notification::PoolType * pkPool) {
    /* XP2 assembly
    0x2d2e4a0: mov    QWORD PTR [rdi+0x138],rsi
    0x2d2e4a7: ret
    */
    ::xp2::unimplemented(0x2d2e4a0);
}

// XP2 pending 0x2d2e500
bool Instance::IsVisibleInUI() const {
    /* XP2 assembly
    0x2d2e500: push   rbx
    0x2d2e501: mov    rbx,rdi
    0x2d2e504: lea    rdi,[rbx+0x140]
    0x2d2e50b: mov    esi,0x7c60c60f
    0x2d2e510: call   1ec9460 <Data::TypedVariantVectorMap::FindVariant(unsigned int) const@plt>
    0x2d2e515: test   rax,rax
    0x2d2e518: je     2d2e523
    0x2d2e51a: mov    rdi,rax
    0x2d2e51d: pop    rbx
    0x2d2e51e: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d2e523: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2d2e528: mov    esi,DWORD PTR [rbx+0x10]
    0x2d2e52b: mov    rdi,rax
    0x2d2e52e: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2d2e533: test   rax,rax
    0x2d2e536: je     2d2e541
    0x2d2e538: mov    rdi,rax
    0x2d2e53b: pop    rbx
    0x2d2e53c: jmp    1eb2f00 <GameCore::Definition::Notification::IsVisibleInUI() const@plt>
    0x2d2e541: mov    al,0x1
    0x2d2e543: pop    rbx
    0x2d2e544: ret
    */
    ::xp2::unimplemented(0x2d2e500);
}

// XP2 pending 0x2d2e550
bool Instance::IsIconDisplayable() const {
    /* XP2 assembly
    0x2d2e550: push   rbx
    0x2d2e551: mov    rbx,rdi
    0x2d2e554: lea    rdi,[rbx+0x140]
    0x2d2e55b: mov    esi,0xaf9f0e98
    0x2d2e560: call   1ec9460 <Data::TypedVariantVectorMap::FindVariant(unsigned int) const@plt>
    0x2d2e565: test   rax,rax
    0x2d2e568: je     2d2e573
    0x2d2e56a: mov    rdi,rax
    0x2d2e56d: pop    rbx
    0x2d2e56e: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2d2e573: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2d2e578: mov    rdi,rax
    0x2d2e57b: call   1f4b370 <GameCore::Configuration::Game::Instance::IsNetworkMultiplayer() const@plt>
    0x2d2e580: test   al,al
    0x2d2e582: jne    2d2e5a2
    0x2d2e584: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2d2e589: mov    esi,DWORD PTR [rbx+0x10]
    0x2d2e58c: mov    rdi,rax
    0x2d2e58f: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2d2e594: test   rax,rax
    0x2d2e597: je     2d2e5a2
    0x2d2e599: mov    rdi,rax
    0x2d2e59c: pop    rbx
    0x2d2e59d: jmp    1e48080 <GameCore::Definition::Notification::IsShowIconSinglePlayer() const@plt>
    0x2d2e5a2: mov    al,0x1
    0x2d2e5a4: pop    rbx
    0x2d2e5a5: ret
    */
    ::xp2::unimplemented(0x2d2e550);
}

// XP2 pending 0x2d2e630
GameCore::Reporting::Notification::Instance * Instance::Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters) {
    /* XP2 assembly
    0x2d2e630: mov    r9,rcx
    0x2d2e633: mov    eax,edx
    0x2d2e635: mov    ecx,esi
    0x2d2e637: mov    edx,edi
    0x2d2e639: lea    rdi,[rip+0x80]        # 2d2e6c0 <GameCore::Reporting::Notification::Instance::Create(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)::$_0::__invoke(GameCore::Notifications::Types)>
    0x2d2e640: lea    rsi,[rip+0xed91b9]        # 3c07800 <GameCore::Reporting::Notification::ms_InstancePool>
    0x2d2e647: mov    r8d,eax
    0x2d2e64a: jmp    1e0c320 <GameCore::Reporting::Notification::Instance::Create(GameCore::Reporting::Notification::Instance* (*)(GameCore::Notifications::Types), GameCore::Reporting::Notification::PoolType*, GameCore::Notifications::Types, GameCore::PlayerTypes, bool, Data::TypedVariantKeyedContainer const*)@plt>
    */
    ::xp2::unimplemented(0x2d2e630);
}

// XP2 pending 0x2d2e650
void Instance::RegisterDefault() {
    /* XP2 assembly
    0x2d2e650: ret
    */
    ::xp2::unimplemented(0x2d2e650);
}

} // namespace GameCore::Reporting::Notification
