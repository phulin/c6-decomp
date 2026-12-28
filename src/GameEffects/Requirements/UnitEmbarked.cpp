#include "GameEffects/Requirements/UnitEmbarked.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "au/GameEffects/Requirements/UnitEmbarked.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9c90
void UnitEmbarked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9d60
// Linux XP2 RVA 0x23c9dc0
UnitEmbarked::~UnitEmbarked() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c9c80
const char* UnitEmbarked::GetTypeName() {
    return "REQUIREMENT_UNIT_EMBARKED";
}

// Linux XP2 RVA 0x23c9ca0
bool UnitEmbarked::OnInitialize(const RequirementParameters& parameters) {
    if (!GetSubject()->QueryInterface<IUnitInterface>()) return false;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x24194d0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23c9de0
RequirementState UnitEmbarked::Test() {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* unit = view->GetUnit();
    if (unit && unit->IsEmbarked()) return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c9e20
void UnitEmbarked::OnUnitMoved(GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (view && view->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitEmbarked.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>> autoregUnitEmbarked;
}
