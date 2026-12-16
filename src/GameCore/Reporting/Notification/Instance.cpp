#include "Serialization/Enums.hpp"
#include "Serialization/NotificationStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"
#include "Serialization/PropertyStream.hpp"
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
GameCore::Player::ComponentID Instance::GetID() const { return {GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::Type(component_type)}; }

// Linux XP2 RVA 0x2722dc0
GameCore::Notifications::Types Instance::GetType() const {
    return GameCore::Notifications::Types(type);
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

// Linux XP2 RVA 0x2d2df60
bool Instance::Read(Serialization::IStream & loadFrom) {
    namespace wire = Simulation::MessageStream;
    auto& in = loadFrom.bytes;
    int version;
    wire::Read(in, version);
    if (version != 5) throw std::runtime_error("unsupported notification version");
    GameCore::Player::NotificationID identity;
    GameCore::Notifications::Types kind;
    GameCore::Notifications::Severity::Types level;
    loadFrom >> identity;
    Serialization::operator>>(in, kind);
    Serialization::operator>>(in, level);
    owner = static_cast<std::int16_t>(identity.GetOwner());
    component_type = static_cast<std::int16_t>(identity.GetType());
    id = identity.GetID();
    type = static_cast<unsigned>(kind);
    severity = static_cast<unsigned>(level);
    Simulation::SavedText text;
    wire::ReadText(in, text);
    message = std::move(text.key);
    message_arguments = std::move(text.arguments);
    wire::ReadText(in, text);
    summary = std::move(text.key);
    summary_arguments = std::move(text.arguments);
    wire::Read(in, location);
    wire::Read(in, target);
    if (promotion) promotion->SetTarget(target);
    wire::Read(in, added_turn);
    wire::Read(in, expire_delta);
    wire::Read(in, dismissed);
    wire::Read(in, can_user_dismiss);
    wire::Read(in, blocks_turn_advancement);
    wire::Read(in, count);
    wire::Read(in, automatic);
    wire::Read(in, expired);
    wire::ReadProperties(in, parameters, wire::DefaultPropertyNames());
    wire::Read(in, auto_activate);
    wire::Read(in, activated);

    // The simulator's decision and duplicate queries use the integer projection.
    Simulation::NotificationParameters decoded;
    for (const auto& [key, value] : parameters) decoded.SetInteger(key, value.AsInt());
    integers = std::move(decoded.integers);
    allow_duplicates = decoded.allow_duplicates;
    duplicate_key = decoded.duplicate_key;
    bypass_severity = decoded.bypass_severity.value_or(false);
    defeated_player = decoded.defeated_player;
    request_defeat_session = decoded.request_defeat_session;
    return true;
}

// Linux XP2 RVA 0x2d2e0b0
bool Instance::Write(Serialization::OStream & writeTo) const {
    namespace wire = Simulation::MessageStream;
    auto& out = writeTo.bytes;
    wire::Write(out, 5);
    GameCore::Player::NotificationID identity{GameCore::PlayerTypes(owner), id};
    identity.SetType(GameCore::Player::ComponentID::Type(component_type));
    writeTo << identity;
    Serialization::operator<<(out, GetType());
    Serialization::operator<<(out, GameCore::Notifications::Severity::Types(severity));
    wire::WriteText(out, {message, message_arguments});
    wire::WriteText(out, {summary, summary_arguments});
    wire::Write(out, location);
    wire::Write(out, promotion ? promotion->GetTarget() : target);
    wire::Write(out, added_turn);
    wire::Write(out, expire_delta);
    wire::Write(out, dismissed);
    wire::Write(out, can_user_dismiss);
    wire::Write(out, blocks_turn_advancement);
    wire::Write(out, count);
    wire::Write(out, automatic);
    wire::Write(out, expired);
    // Keep original key order and variant types when gameplay has not changed them.
    auto values = parameters;
    for (const auto& [key, value] : integers) {
        const auto* existing = values.FindVariant(key);
        if (!existing || existing->AsInt() != value) values.CreateVariant(key).Set(value);
    }
    wire::WriteProperties(out, values, wire::PropertyKeys::names, wire::DefaultPropertyNames());
    wire::Write(out, auto_activate);
    wire::Write(out, activated);
    return true;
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

// Linux XP2 RVA 0x2d2e650
void Instance::RegisterDefault() {}

} // namespace GameCore::Reporting::Notification

namespace Data {
bool operator==(const TypedVariantVectorMap& lhs, const TypedVariantVectorMap& rhs) {
    if (lhs.GetSize() != rhs.GetSize()) return false;
    auto other = rhs.begin();
    for (const auto& entry : lhs) {
        if (entry.m_key != other->m_key || !(entry.m_kVariant == other->m_kVariant)) return false;
        ++other;
    }
    return true;
}
} // namespace Data

namespace Serialization {

// Linux XP2 RVA 0x2c9ae70
OStream& operator<<(OStream& stream, const GameCore::Player::NotificationID& value) {
    Simulation::MessageStream::Write(stream.bytes, value);
    return stream;
}

// Linux XP2 RVA 0x2c9aed0
IStream& operator>>(IStream& stream, GameCore::Player::NotificationID& value) {
    Simulation::MessageStream::Read(stream.bytes, value);
    return stream;
}

} // namespace Serialization
