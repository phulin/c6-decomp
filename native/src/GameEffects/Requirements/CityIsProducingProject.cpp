#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Requirements
