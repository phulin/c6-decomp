#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_PlayerUnitCombatResults.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <functional>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fbd0
// Linux XP2 RVA 0x239fc30
PlayerUnitCombatResults::~PlayerUnitCombatResults() {
    m_OnCombatOccurredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239fc50
const char* PlayerUnitCombatResults::GetTypeName() { return "COLLECTION_PLAYER_COMBAT_RESULTS"; }

// Linux XP2 RVA 0x239fc60
void PlayerUnitCombatResults::GetTypeInfo(TypeInfo& info) {
    info.CommonName("CombatResults");
    info.Description("A collection of all combat results.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// Linux XP2 RVA 0x239fc90
bool PlayerUnitCombatResults::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x239fca0
bool PlayerUnitCombatResults::OnInitialize(const CollectionParameters& parameters) {
    if (auto* owner = GetOwner()->QueryInterface<IPlayerInterface>())
        m_OwningPlayer = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCombatOccurredEventHandle = signals.OnCombatOccurred.Subscribe(
        std::bind(&PlayerUnitCombatResults::OnCombatOccurred, this, std::placeholders::_1));
    return true;
}

// Linux XP2 RVA 0x239fe20
bool PlayerUnitCombatResults::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x239fd80
void PlayerUnitCombatResults::OnCombatOccurred(const GameCore::Combat::Results& results) {
    const auto* attacker = results.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
    const auto* defender = results.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
    if ((attacker && attacker->GetOwner() == m_OwningPlayer) ||
        (defender && defender->GetOwner() == m_OwningPlayer))
        SimpleCollection::AddItem(MakeObject(&results));
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>> autoregPlayerUnitCombatResults;

} // namespace
