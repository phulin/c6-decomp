#include "GameEffects/Collections/PlayerUnitCombatResults.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x256fb30
PlayerUnitCombatResults::PlayerUnitCombatResults(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x239fbd0
// Linux XP2 RVA 0x239fc30
PlayerUnitCombatResults::~PlayerUnitCombatResults() {
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
}

// Linux XP2 RVA 0x239fc50
const char* PlayerUnitCombatResults::GetTypeName() { return "COLLECTION_PLAYER_COMBAT_RESULTS"; }

// Linux XP2 RVA 0x239fc60
void PlayerUnitCombatResults::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("CombatResults");
    info.Description("A collection of all combat results.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// Linux XP2 RVA 0x239fc90
bool PlayerUnitCombatResults::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239fe20
bool PlayerUnitCombatResults::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x239fca0
bool PlayerUnitCombatResults::OnInitialize() {
    // allocate_shared zeroes the ID. A failed query leaves the previous ID intact.
    if (const auto* owner = dynamic_cast<const Simulation::Modifiers::Events::PlayerInterface*>(GetOwner().get()))
        m_OwningPlayer = int(owner->GetPlayerId());
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
    m_OnCombatOccurredEventHandle = data_.Grants().game.GetSignals().combat_occurred.Subscribe(
        [this](const GameCore::Combat::Results& results) { OnCombatOccurred(results); });
    return true;
}

// Linux XP2 RVA 0x239fd80
void PlayerUnitCombatResults::OnCombatOccurred(const GameCore::Combat::Results& results) {
    using Simulation::RangedOperations::Slot;
    const auto* attacker = results.GetUnit(Slot::attacker);
    const auto* defender = results.GetUnit(Slot::defender);
    if ((attacker && attacker->xp.state.unit.GetOwner() == m_OwningPlayer) ||
        (defender && defender->xp.state.unit.GetOwner() == m_OwningPlayer))
        AddItem(Simulation::Modifiers::Events::MakeObject(data_.objects, &results));
}

} // namespace GameEffects::Collections
