#include "GameEffects/Requirements/UnitInOwnerTerritory.hpp"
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
#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Player/CityID.hpp"
#include "au/GameEffects/Requirements/UnitInOwnerTerritory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23975b0
void UnitInOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397720
// Linux XP2 RVA 0x23977a0
UnitInOwnerTerritory::~UnitInOwnerTerritory() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_PlotAnnexedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23975a0
const char* UnitInOwnerTerritory::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_OWNER_TERRITORY";
}

// Linux XP2 RVA 0x2397840
void UnitInOwnerTerritory::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23978f0
void UnitInOwnerTerritory::OnPlotAnnexed(GameCore::Map::Plot::Instance * pkPlot) {
    if (pkPlot) Invalidate();
}

// Linux XP2 RVA 0x23975c0
bool UnitInOwnerTerritory::OnInitialize(const RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>() || !subject->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2409bb0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    m_PlotAnnexedEventHandle = signals.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x2409cb0
        [this](
            GameCore::PlayerTypes,
            GameCore::City::Instance*,
            GameCore::Map::Plot::Instance* pkPlot,
            GameCore::Player::CityID) {
            OnPlotAnnexed(pkPlot);
        });
    return true;
}

// Linux XP2 RVA 0x23977c0
RequirementState UnitInOwnerTerritory::Test() {
    const auto* subject = GetSubject()->QueryInterface<IPlotInterface>();
    if (!subject) return RequirementState::NeverMet;
    const auto* view = GetContext()->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    const auto* plot = subject->GetPlot();
    if (!plot) return RequirementState::NotMet;
    const auto owner = unit->GetOwner();
    return owner == plot->GetOwner() ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitInOwnerTerritory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInOwnerTerritory>> autoregUnitInOwnerTerritory;
}
