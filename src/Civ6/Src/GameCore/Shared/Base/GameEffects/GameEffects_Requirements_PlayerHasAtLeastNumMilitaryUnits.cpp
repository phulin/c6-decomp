#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasAtLeastNumMilitaryUnits.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>> autoregPlayerHasAtLeastNumMilitaryUnits;
}
