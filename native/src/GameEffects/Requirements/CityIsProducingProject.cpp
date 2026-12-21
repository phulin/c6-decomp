#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueueNode.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23774e0
void CityIsProducingProject::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23775c0
// Linux XP2 RVA 0x2377620
CityIsProducingProject::~CityIsProducingProject() {
    m_OnTurnBeginsHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23774d0
const char* CityIsProducingProject::GetTypeName() {
    return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT";
}

// Linux XP2 RVA 0x2377640
RequirementState CityIsProducingProject::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* city = view->GetCity();
    if (city && !city->GetBuildQueue().IsEmpty() &&
        city->GetBuildQueue().Front()->GetProjectType() != GameCore::ProjectTypes(-1))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
