#include "GameEffects/Requirements/PlotAdjacentToOwner.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238bdd0
const char * PlotAdjacentToOwner::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER"; }

// Linux XP2 RVA 0x238bde0
void PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238c130
// Linux XP2 RVA 0x238c1b0
PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    m_OnContextMovedEventHandle.Unsubscribe();
    m_OnSubjectMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238c1d0
RequirementState PlotAdjacentToOwner::Test() {
    const auto* context = GetContext()->QueryInterface<IPlotInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlotInterface>();
    if (!context || !subject) return RequirementState::NeverMet;
    const auto a = context->GetPlotLocation();
    const auto b = subject->GetPlotLocation();
    const bool valid = a.IsValid() && b.IsValid();
    const int distance = valid ? GameCore::Context::Globals::GetMap()->GetPlotDistance(a, b) : 0;
    const bool fixed = context->IsFixedLocation() && subject->IsFixedLocation();
    const bool match = valid && m_MinDistance <= distance && distance <= m_MaxDistance;
    if (fixed) return match ? RequirementState::AlwaysMet : RequirementState::NeverMet;
    return match ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
