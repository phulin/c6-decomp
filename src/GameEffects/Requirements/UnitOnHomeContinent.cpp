#include "GameEffects/Requirements/UnitOnHomeContinent.hpp"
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
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/UnitOnHomeContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2398270
void UnitOnHomeContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2398350
// Linux XP2 RVA 0x23983b0
UnitOnHomeContinent::~UnitOnHomeContinent() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2398260
const char* UnitOnHomeContinent::GetTypeName() {
    return "REQUIREMENT_UNIT_ON_HOME_CONTINENT";
}

// Linux XP2 RVA 0x2398460
void UnitOnHomeContinent::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2398280
bool UnitOnHomeContinent::OnInitialize(const RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>() || !subject->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x240a110
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23983d0
RequirementState UnitOnHomeContinent::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlotInterface>();
    if (!subject) return RequirementState::NeverMet;
    const auto* view = GetContext()->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* plot = subject->GetPlot();
    if (!plot) return RequirementState::NotMet;
    const auto home = GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetCapitalContinent();
    return home == plot->GetContinentType() ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitOnHomeContinent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnHomeContinent>> autoregUnitOnHomeContinent;
}
