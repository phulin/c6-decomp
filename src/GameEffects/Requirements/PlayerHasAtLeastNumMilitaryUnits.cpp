#include "GameEffects/Requirements/PlayerHasAtLeastNumMilitaryUnits.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasAtLeastNumMilitaryUnits.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237f960
const char * PlayerHasAtLeastNumMilitaryUnits::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS";
}

// Linux XP2 RVA 0x237f970
void PlayerHasAtLeastNumMilitaryUnits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237f980
bool PlayerHasAtLeastNumMilitaryUnits::OnInitialize(
    const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();

    auto & signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreated = signals.OnUnitCreated.Subscribe(
        [this](GameCore::Unit::Instance * unit, const GameCore::City::Instance *) {
            OnUnitCreatedOrDestroyed(unit);
        });
    m_OnUnitDestroyed = signals.OnUnitDestroyed.Subscribe(
        [this](GameCore::Unit::Instance * unit) {
            OnUnitCreatedOrDestroyed(unit);
        });
    return true;
}

// Linux XP2 RVA 0x237fb40
// Linux XP2 RVA 0x237fbc0
PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    m_OnUnitCreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x237fbe0
RequirementState PlayerHasAtLeastNumMilitaryUnits::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && player->GetStats().GetNumCombatUnits() >= m_Amount)
        return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237fc30
void PlayerHasAtLeastNumMilitaryUnits::OnUnitCreatedOrDestroyed(
    const GameEffects::UnitReference unit) {
    if (!unit || !unit->IsCombat()) return;

    const auto * player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && player->GetID() == unit->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasAtLeastNumMilitaryUnits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>> autoregPlayerHasAtLeastNumMilitaryUnits;
}
