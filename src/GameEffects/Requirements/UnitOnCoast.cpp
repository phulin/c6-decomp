#include "GameEffects/Requirements/UnitOnCoast.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Signals.hpp"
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
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/UnitOnCoast.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397fc0
void UnitOnCoast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397fd0
bool UnitOnCoast::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    m_bWater = argumentProcessor.GetBooleanValue("Water", false);

    const auto & subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    const auto* unit = plot ? subject->TryQueryInterface<IUnitInterface>() : nullptr;
    if (!unit) return true;
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x240a030
        [this](GameCore::Unit::Instance * pUnit,
               const GameCore::PlotCoord & from,
               const GameCore::PlotCoord & to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x2398100
// Linux XP2 RVA 0x2398160
UnitOnCoast::~UnitOnCoast() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397fb0
const char* UnitOnCoast::GetTypeName() {
    return "REQUIREMENT_UNIT_ON_COAST";
}

// Linux XP2 RVA 0x23981f0
void UnitOnCoast::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x2398180
RequirementState UnitOnCoast::Test() {
    auto* subjectPlotIFace = GetSubject()->QueryInterface<IPlotInterface>();
    if (subjectPlotIFace) {
        auto* pkPlot = subjectPlotIFace->GetPlot();
        if (pkPlot != nullptr) {
            if (m_bWater && (pkPlot->IsShallowWater() || pkPlot->IsCoastalLand(-1)))
                return RequirementState::Met;
            return RequirementState::NotMet;
        }
        return RequirementState::NotMet;
    }
    return RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitOnCoast.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitOnCoast>> autoregUnitOnCoast;
}
