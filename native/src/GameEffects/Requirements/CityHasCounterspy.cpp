#include "GameEffects/Requirements/CityHasCounterspy.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2375820
void CityHasCounterspy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2375970
// Linux XP2 RVA 0x23759f0
CityHasCounterspy::~CityHasCounterspy() {
    m_OnUnitDestroyedHandle.Unsubscribe();
    m_OnUnitMovedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375810
const char* CityHasCounterspy::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_COUNTERSPY";
}

} // namespace GameEffects::Requirements
