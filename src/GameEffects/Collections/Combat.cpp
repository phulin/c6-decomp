#include "GameEffects/Collections/Combat.hpp"

namespace Simulation::Modifiers::Collections {
namespace {
const Combat::ProposedCombat* info(const Object& object) {
    const auto* proposal = dynamic_cast<const GameEffects::Objects::ProposedCombat*>(object.get());
    return proposal ? &proposal->GetCombat() : nullptr;
}
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23413b0
std::string_view PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

// Linux XP2 RVA 0x23413d0
bool PlayerCombat::GetItems(Simulation::Modifiers::Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2341490
bool PlayerCombat::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* c = Simulation::Modifiers::Collections::info(object);
    return c && c->HasPlayer(player_);
}

// Linux XP2 RVA 0x23414d0
bool PlayerCombat::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto player = OwnerPlayerID();
    if (!player || *player == -1) return false;
    player_ = *player;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->WhenPlayerCombatProposed(player_,
        // Linux XP2 RVA 0x23fb8d0
        [this](const Simulation::Modifiers::Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2341740
void PlayerCombat::OnCombatProposed(const Simulation::Modifiers::Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23433c0
std::string_view UnitCombat::GetTypeName() { return "COLLECTION_UNIT_COMBAT"; }

// Linux XP2 RVA 0x23433e0
bool UnitCombat::GetItems(Simulation::Modifiers::Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2343490
bool UnitCombat::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* c = Simulation::Modifiers::Collections::info(object);
    return c && c->HasUnit(unit_);
}

// Linux XP2 RVA 0x23434f0
bool UnitCombat::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto* unit = roster_.unit(GetOwner());
    if (!unit) return false;
    unit_ = {unit->owner, unit->id};
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->WhenUnitCombatProposed(unit_,
        // Linux XP2 RVA 0x23fca90
        [this](const Simulation::Modifiers::Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2343790
void UnitCombat::OnCombatProposed(const Simulation::Modifiers::Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23997a0
std::string_view AllianceCombats::GetTypeName() { return "COLLECTION_ALLIANCE_COMBATS"; }

// Linux XP2 RVA 0x23998c0
bool AllianceCombats::GetItems(Simulation::Modifiers::Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2399950
bool AllianceCombats::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* c = Simulation::Modifiers::Collections::info(object);
    return c && ((m_PlayerA != -1 && c->HasPlayer(m_PlayerA)) ||
                 (m_PlayerB != -1 && c->HasPlayer(m_PlayerB)));
}

// Linux XP2 RVA 0x23997c0
bool AllianceCombats::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto pair = groups_.AllianceFor(GetOwner());
    if (!pair) return false;
    m_PlayerA = pair->first;
    m_PlayerB = pair->second;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240b220
        [this](const Simulation::Modifiers::Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x23999b0
void AllianceCombats::OnCombatProposed(const Simulation::Modifiers::Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

// Linux XP2 RVA 0x239c2d0
std::string_view EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

// Linux XP2 RVA 0x239c3d0
bool EmergencyCombats::GetItems(Simulation::Modifiers::Objects& out) {
    if (!m_CombatProposals) return true;
    const auto& objects = m_CombatProposals->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x239c460
bool EmergencyCombats::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* event = roster_.groups.EditEvent(GetOwner());
    if (!event) return false;
    const auto* c = Simulation::Modifiers::Collections::info(object);
    if (!c) return false;
    return (c->attacker && event->ContainsPlayerID(c->attacker->owner)) ||
           (c->attacking_district_owner && event->ContainsPlayerID(*c->attacking_district_owner)) ||
           (c->defender && event->ContainsPlayerID(c->defender->owner)) ||
           (c->defending_district_owner && event->ContainsPlayerID(*c->defending_district_owner));
}

// Linux XP2 RVA 0x239c2f0
bool EmergencyCombats::OnInitialize() {
    Disconnect();
    m_CombatProposals = nullptr;
    if (!roster_.groups.EmergencyFor(GetOwner())) return false;
    m_CombatProposals = &roster_.proposals;
    m_CombatProposalAdded = m_CombatProposals->GetCombatProposedEvent().SubscribeHandle(
        // Linux XP2 RVA 0x240c870
        [this](const Simulation::Modifiers::Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x239c540
void EmergencyCombats::OnCombatProposed(const Simulation::Modifiers::Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

} // namespace GameEffects::Collections

namespace Simulation::Modifiers::Collections {

namespace {
template<class T>
CollectionFactory MakeFactory(CombatRoster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<GameEffects::Collections::SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> CombatRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == GameEffects::Collections::PlayerCombat::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerCombat>(*this, type);
    if (name == GameEffects::Collections::UnitCombat::GetTypeName()) return MakeFactory<GameEffects::Collections::UnitCombat>(*this, type);
    if (name == GameEffects::Collections::AllianceCombats::GetTypeName()) return MakeFactory<GameEffects::Collections::AllianceCombats>(*this, type);
    if (name == GameEffects::Collections::EmergencyCombats::GetTypeName()) return MakeFactory<GameEffects::Collections::EmergencyCombats>(*this, type);
    return {};
}

} // namespace Simulation::Modifiers::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x25626c0
AllianceCombats::AllianceCombats(Simulation::Modifiers::Collections::CombatRoster& roster) : Simulation::Modifiers::Collections::CombatCollection(roster) {}

// Linux XP2 RVA 0x2399710
// Linux XP2 RVA 0x2399780
AllianceCombats::~AllianceCombats() = default;

// Linux XP2 RVA 0x23997b0
void AllianceCombats::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25683d0
EmergencyCombats::EmergencyCombats(Simulation::Modifiers::Collections::CombatRoster& roster) : roster_(roster) {}

// Linux XP2 RVA 0x239c240
// Linux XP2 RVA 0x239c2b0
EmergencyCombats::~EmergencyCombats() { Disconnect(); }

void EmergencyCombats::Disconnect() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposalRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x239c2e0
void EmergencyCombats::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2341330
// XP2 pending 0x2341390
void PlayerCombat::Destruct() {
    /* XP2 assembly
    0x2341330: push   r15
    0x2341332: push   r14
    0x2341334: push   rbx
    0x2341335: mov    rbx,rdi
    0x2341338: mov    rax,QWORD PTR [rip+0x17cb471]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x234133f: add    rax,0x10
    0x2341343: mov    QWORD PTR [rbx],rax
    0x2341346: lea    r14,[rbx+0x68]
    0x234134a: mov    rdi,r14
    0x234134d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341352: mov    rdi,r14
    0x2341355: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234135a: mov    rdi,rbx
    0x234135d: pop    rbx
    0x234135e: pop    r14
    0x2341360: pop    r15
    0x2341362: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341367: mov    r15,rax
    0x234136a: mov    rdi,r14
    0x234136d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341372: mov    rdi,rbx
    0x2341375: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234137a: mov    rdi,r15
    0x234137d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2341390: push   rbx
    0x2341391: mov    rbx,rdi
    0x2341394: call   1e54960 <GameEffects::Collections::PlayerCombat::~PlayerCombat()@plt>
    0x2341399: mov    rdi,rbx
    0x234139c: pop    rbx
    0x234139d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2341330);
}

// Linux XP2 RVA 0x23413c0
void PlayerCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2462890
void PlayerCombat::Construct() {
    /* XP2 assembly
    0x2462890: push   r14
    0x2462892: push   rbx
    0x2462893: push   rax
    0x2462894: mov    rbx,rdi
    0x2462897: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x246289c: mov    rax,QWORD PTR [rip+0x16a9f0d]        # 3b0c7b0 <vtable for GameEffects::Collections::PlayerCombat+0xe3318>
    0x24628a3: add    rax,0x10
    0x24628a7: mov    QWORD PTR [rbx],rax
    0x24628aa: lea    rdi,[rbx+0x68]
    0x24628ae: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24628b3: add    rsp,0x8
    0x24628b7: pop    rbx
    0x24628b8: pop    r14
    0x24628ba: ret
    0x24628bb: mov    r14,rax
    0x24628be: mov    rdi,rbx
    0x24628c1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24628c6: mov    rdi,r14
    0x24628c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2462890);
}

// XP2 pending 0x2343340
// XP2 pending 0x23433a0
void UnitCombat::Destruct() {
    /* XP2 assembly
    0x2343340: push   r15
    0x2343342: push   r14
    0x2343344: push   rbx
    0x2343345: mov    rbx,rdi
    0x2343348: mov    rax,QWORD PTR [rip+0x17dea09]        # 3b21d58 <vtable for GameEffects::Collections::UnitCombat+0xf83b0>
    0x234334f: add    rax,0x10
    0x2343353: mov    QWORD PTR [rbx],rax
    0x2343356: lea    r14,[rbx+0x68]
    0x234335a: mov    rdi,r14
    0x234335d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2343362: mov    rdi,r14
    0x2343365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x234336a: mov    rdi,rbx
    0x234336d: pop    rbx
    0x234336e: pop    r14
    0x2343370: pop    r15
    0x2343372: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2343377: mov    r15,rax
    0x234337a: mov    rdi,r14
    0x234337d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2343382: mov    rdi,rbx
    0x2343385: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x234338a: mov    rdi,r15
    0x234338d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23433a0: push   rbx
    0x23433a1: mov    rbx,rdi
    0x23433a4: call   1e7aef0 <GameEffects::Collections::UnitCombat::~UnitCombat()@plt>
    0x23433a9: mov    rdi,rbx
    0x23433ac: pop    rbx
    0x23433ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2343340);
}

// Linux XP2 RVA 0x23433d0
void UnitCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Collections
