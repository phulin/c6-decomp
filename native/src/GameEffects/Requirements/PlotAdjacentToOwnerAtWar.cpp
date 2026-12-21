#include "GameEffects/Requirements/PlotAdjacentToOwnerAtWar.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4f90
void PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c52d0
// Linux XP2 RVA 0x23c5380
PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c4f80
const char* PlotAdjacentToOwnerAtWar::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR";
}

// Linux XP2 RVA 0x23c54e0
void PlotAdjacentToOwnerAtWar::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* context = SimpleRequirement::GetContext()->TryQueryInterface<IUnitInterface>();
    if (context && context->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
    const auto* subject = SimpleRequirement::GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23c53a0
RequirementState PlotAdjacentToOwnerAtWar::Test() {
    const auto& contextObject = GetContext();
    const auto* owner = contextObject->QueryInterface<IPlayerInterface>();
    const auto& subjectObject = GetSubject();
    const auto* other = subjectObject->QueryInterface<IPlayerInterface>();
    if (!owner || !other || owner->GetPlayerId() == other->GetPlayerId()) return RequirementState::NeverMet;
    const auto* context = contextObject->QueryInterface<IPlotInterface>();
    const auto* subject = subjectObject->QueryInterface<IPlotInterface>();
    if (!context || !subject) return RequirementState::NeverMet;
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto a = context->GetPlotLocation();
    const auto b = subject->GetPlotLocation();
    const int distance = map->GetPlotDistance(a, b);
    if (distance < m_MinDistance || distance > m_MaxDistance)
        return context->IsFixedLocation() && subject->IsFixedLocation()
            ? RequirementState::NeverMet : RequirementState::NotMet;
    return owner->GetPlayer()->IsAtWarWith(other->GetPlayerId()) ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
