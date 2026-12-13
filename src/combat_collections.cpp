#include "c6/combat_collections.hpp"

namespace c6::modifiers::collections {
namespace {
const combat::ProposedCombat* info(const Object& object) {
    const auto* proposal = dynamic_cast<const combat::ProposalObject*>(object.get());
    return proposal ? &proposal->GetCombat() : nullptr;
}
}

// Linux XP2 RVA 0x23413b0
std::string_view PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

// Linux XP2 RVA 0x23413d0
bool PlayerCombat::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2341490
bool PlayerCombat::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
    return c && c->HasPlayer(player_);
}

// Linux XP2 RVA 0x23414d0
bool PlayerCombat::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto player = data_.player_id(GetOwner());
    if (!player || *player == -1) return false;
    player_ = *player;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->WhenPlayerCombatProposed(player_,
        // Linux XP2 RVA 0x23fb8d0
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2341740
void PlayerCombat::OnCombatProposed(const Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23433c0
std::string_view UnitCombat::GetTypeName() { return "COLLECTION_UNIT_COMBAT"; }

// Linux XP2 RVA 0x23433e0
bool UnitCombat::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2343490
bool UnitCombat::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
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
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2343790
void UnitCombat::OnCombatProposed(const Object& object) {
    AddItem(object);
}

// Linux XP2 RVA 0x23997a0
std::string_view AllianceCombats::GetTypeName() { return "COLLECTION_ALLIANCE_COMBATS"; }

// Linux XP2 RVA 0x23998c0
bool AllianceCombats::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2399950
bool AllianceCombats::ObjectRelevant(const Object& object) const {
    const auto* c = info(object);
    return c && ((pair_.first != -1 && c->HasPlayer(pair_.first)) ||
                 (pair_.second != -1 && c->HasPlayer(pair_.second)));
}

// Linux XP2 RVA 0x23997c0
bool AllianceCombats::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    const auto pair = groups_.alliance(GetOwner());
    if (!pair) return false;
    pair_ = *pair;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240b220
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x23999b0
void AllianceCombats::OnCombatProposed(const Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

// Linux XP2 RVA 0x239c2d0
std::string_view EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

// Linux XP2 RVA 0x239c3d0
bool EmergencyCombats::GetItems(Objects& out) {
    if (!proposals_) return true;
    const auto& objects = proposals_->GetCollection();
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x239c460
bool EmergencyCombats::ObjectRelevant(const Object& object) const {
    const auto* event = EditEvent();
    if (!event) return false;
    const auto* c = info(object);
    if (!c) return false;
    return (c->attacker && event->ContainsPlayerID(c->attacker->owner)) ||
           (c->attacking_district_owner && event->ContainsPlayerID(*c->attacking_district_owner)) ||
           (c->defender && event->ContainsPlayerID(c->defender->owner)) ||
           (c->defending_district_owner && event->ContainsPlayerID(*c->defending_district_owner));
}

// Linux XP2 RVA 0x239c2f0
bool EmergencyCombats::OnInitialize() {
    Disconnect();
    proposals_ = nullptr;
    if (!groups_.emergency(GetOwner())) return false;
    proposals_ = &roster_.proposals;
    handles_[0] = proposals_->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240c870
        [this](const Object& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x239c540
void EmergencyCombats::OnCombatProposed(const Object& object) {
    if (ObjectRelevant(object)) AddItem(object);
}

namespace {
template<class T>
CollectionFactory MakeFactory(CombatRoster& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

std::optional<CollectionFactory> CombatRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == PlayerCombat::GetTypeName()) return MakeFactory<PlayerCombat>(*this, type);
    if (name == UnitCombat::GetTypeName()) return MakeFactory<UnitCombat>(*this, type);
    if (name == AllianceCombats::GetTypeName()) return MakeFactory<AllianceCombats>(*this, type);
    if (name == EmergencyCombats::GetTypeName()) return MakeFactory<EmergencyCombats>(*this, type);
    return {};
}

} // namespace c6::modifiers::collections

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceCombats
// XP2 pending 0x25626c0
c6::modifiers::collections::AllianceCombats::AllianceCombats() {
    throw "TODO: reconstruct 0x25626c0";
}
// XP2 pending 0x2399710
c6::modifiers::collections::AllianceCombats::~AllianceCombats() {
    throw "TODO: reconstruct 0x2399710";
}
// XP2 pending 0x2399780
c6::modifiers::collections::AllianceCombats::~AllianceCombats() {
    throw "TODO: reconstruct 0x2399780";
}
// XP2 pending 0x23997b0
void c6::modifiers::collections::AllianceCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23997b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyCombats
// XP2 pending 0x25683d0
c6::modifiers::collections::EmergencyCombats::EmergencyCombats() {
    throw "TODO: reconstruct 0x25683d0";
}
// XP2 pending 0x239c240
c6::modifiers::collections::EmergencyCombats::~EmergencyCombats() {
    throw "TODO: reconstruct 0x239c240";
}
// XP2 pending 0x239c2b0
c6::modifiers::collections::EmergencyCombats::~EmergencyCombats() {
    throw "TODO: reconstruct 0x239c2b0";
}
// XP2 pending 0x239c2e0
void c6::modifiers::collections::EmergencyCombats::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239c2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerCombat
// XP2 pending 0x2462890
c6::modifiers::collections::PlayerCombat::PlayerCombat() {
    throw "TODO: reconstruct 0x2462890";
}
// XP2 pending 0x2341330
c6::modifiers::collections::PlayerCombat::~PlayerCombat() {
    throw "TODO: reconstruct 0x2341330";
}
// XP2 pending 0x2341390
c6::modifiers::collections::PlayerCombat::~PlayerCombat() {
    throw "TODO: reconstruct 0x2341390";
}
// XP2 pending 0x23413c0
void c6::modifiers::collections::PlayerCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23413c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::UnitCombat
// XP2 pending 0x2467f50
c6::modifiers::collections::UnitCombat::UnitCombat() {
    throw "TODO: reconstruct 0x2467f50";
}
// XP2 pending 0x2343340
c6::modifiers::collections::UnitCombat::~UnitCombat() {
    throw "TODO: reconstruct 0x2343340";
}
// XP2 pending 0x23433a0
c6::modifiers::collections::UnitCombat::~UnitCombat() {
    throw "TODO: reconstruct 0x23433a0";
}
// XP2 pending 0x23433d0
void c6::modifiers::collections::UnitCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23433d0";
}
#endif // XP2 scaffold
