#include "GameEffects/Requirements/UnitInEnemyTerritory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "au/GameEffects/Requirements/UnitInEnemyTerritory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23970b0
void UnitInEnemyTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397190
// Linux XP2 RVA 0x23971f0
UnitInEnemyTerritory::~UnitInEnemyTerritory() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23970a0
const char* UnitInEnemyTerritory::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_ENEMY_TERRITORY";
}

// Linux XP2 RVA 0x23972d0
void UnitInEnemyTerritory::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23970c0
bool UnitInEnemyTerritory::OnInitialize(const RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>() || !subject->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x24099f0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x2397210
RequirementState UnitInEnemyTerritory::Test() {
    const auto& context = GetContext();
    if (!context->QueryInterface<IPlotInterface>()) return RequirementState::NeverMet;
    const auto* view = context->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(unit->GetLocation());
    if (!plot) return RequirementState::NotMet;
    if (plot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return RequirementState::NotMet;
    const auto& diplomacy = GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetDiplomacy();
    return diplomacy.IsAtWarWith(plot->GetOwner()) ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitInEnemyTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEnemyTerritory>> autoregUnitInEnemyTerritory;
}
