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
    if (!a.IsValid() || !b.IsValid()) {
        return context->IsFixedLocation() && subject->IsFixedLocation()
            ? RequirementState::NeverMet : RequirementState::NotMet;
    }
    const int distance = GameCore::Context::Globals::GetMap()->GetPlotDistance(a, b);
    if (context->IsFixedLocation() && subject->IsFixedLocation()) {
        if (distance >= m_MinDistance) {
            if (distance <= m_MaxDistance) return RequirementState::AlwaysMet;
        }
        return RequirementState::NeverMet;
    }
    if (distance >= m_MinDistance) {
        if (distance <= m_MaxDistance) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
