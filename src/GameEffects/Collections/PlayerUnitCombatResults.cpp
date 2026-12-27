#include "GameEffects/Collections/PlayerUnitCombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerUnitCombatResults.cpp.h"
#include <functional>

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239fc90
bool PlayerUnitCombatResults::IsStreamingCollection() const {
    return true;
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

// Linux XP2 RVA 0x239fbd0
// Linux XP2 RVA 0x239fc30
PlayerUnitCombatResults::~PlayerUnitCombatResults() {
    m_OnCombatOccurredEventHandle.Unsubscribe();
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

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerUnitCombatResults.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>> autoregPlayerUnitCombatResults;
}
