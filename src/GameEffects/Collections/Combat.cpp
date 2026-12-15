#include "GameEffects/Collections/Combat.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <algorithm>

namespace Simulation::Modifiers::Collections {

CombatCollection::CombatCollection(CombatRoster& roster) : DiplomaticCollection(roster.groups), roster_(roster) {}

namespace {
const Combat::ProposedCombat* info(const Object& object) {
    const auto* proposal = object ? object->QueryInterface<GameEffects::IProposedCombatInterface>() : nullptr;
    return proposal ? proposal->GetCombat() : nullptr;
}
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23413b0
std::string_view PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

// Linux XP2 RVA 0x23413d0
bool PlayerCombat::GetItems(Simulation::Modifiers::Objects& out) {
    if (!m_CombatProposals) return true;
    const auto& objects = m_CombatProposals->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2341490
bool PlayerCombat::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* c = Simulation::Modifiers::Collections::info(object);
    return c && c->HasPlayer(int(m_PlayerId));
}

// Linux XP2 RVA 0x23414d0
bool PlayerCombat::OnInitialize() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposals = nullptr;
    const auto& owner = GetOwner();
    const auto* player = owner ? owner->QueryInterface<IPlayerInterface>() : nullptr;
    if (!player) return false;
    const auto id = player->GetPlayerId();
    if (int(id) == -1) return false;
    m_PlayerId = id;
    m_CombatProposals = &proposals_;
    m_CombatProposalAdded = m_CombatProposals->WhenPlayerCombatProposed(m_PlayerId,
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
    if (!m_CombatProposals) return true;
    const auto& objects = m_CombatProposals->GetCollection();
    out.reserve(objects.size());
    for (const auto& object : objects)
        if (object && ObjectRelevant(object)) out.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2343490
bool UnitCombat::ObjectRelevant(const Simulation::Modifiers::Object& object) const {
    const auto* c = Simulation::Modifiers::Collections::info(object);
    return c && c->HasUnit({int(m_UnitId.GetOwner()), m_UnitId.GetID()});
}

// Linux XP2 RVA 0x23434f0
bool UnitCombat::OnInitialize() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposals = nullptr;
    const auto& owner = GetOwner();
    const auto* view = owner ? owner->QueryInterface<IUnitInterface>() : nullptr;
    const auto* unit = view ? view->GetUnit() : nullptr;
    if (!unit) return false;
    m_UnitId.Set(Simulation::UnitLifetime::GetComponentID(*unit));
    m_CombatProposals = &proposals_;
    m_CombatProposalAdded = m_CombatProposals->WhenUnitCombatProposed(m_UnitId,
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
CollectionFactory MakeFactory(auto& data, std::uint32_t type) {
    return {type, [&data](const Object& owner) -> std::shared_ptr<GameEffects::Collections::SimpleCollection> {
        auto collection = std::make_shared<T>(data);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}
}

void RegisterCombatCollections(ModifierRegistry& registry, GameEffects::CombatProposals& proposals) {
    const auto bind = [&]<class Collection>() {
        const auto type = GameCore::Utilities::MakeHash(Collection::GetTypeName().data());
        if (std::ranges::any_of(registry.collections, [type](const auto& item) { return item && item->type == type; })) return;
        registry.collections.push_back(std::make_shared<CollectionFactory>(MakeFactory<Collection>(proposals, type)));
    };
    bind.operator()<GameEffects::Collections::PlayerCombat>();
    bind.operator()<GameEffects::Collections::UnitCombat>();
}

std::optional<CollectionFactory> CombatRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name == GameEffects::Collections::PlayerCombat::GetTypeName()) return MakeFactory<GameEffects::Collections::PlayerCombat>(proposals, type);
    if (name == GameEffects::Collections::UnitCombat::GetTypeName()) return MakeFactory<GameEffects::Collections::UnitCombat>(proposals, type);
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

// Linux XP2 RVA 0x2462890
PlayerCombat::PlayerCombat(CombatProposals& proposals) : proposals_(proposals) {}

// Linux XP2 RVA 0x2341330
// Linux XP2 RVA 0x2341390
PlayerCombat::~PlayerCombat() {
    m_CombatProposalAdded.Unsubscribe();
}

// Linux XP2 RVA 0x23413c0
void PlayerCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2467f50
UnitCombat::UnitCombat(CombatProposals& proposals) : proposals_(proposals) {}

// Linux XP2 RVA 0x2343340
// Linux XP2 RVA 0x23433a0
UnitCombat::~UnitCombat() {
    m_CombatProposalAdded.Unsubscribe();
}

// Linux XP2 RVA 0x23433d0
void UnitCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Collections
