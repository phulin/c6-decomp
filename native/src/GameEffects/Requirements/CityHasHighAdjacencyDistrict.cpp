#include "GameEffects/Requirements/CityHasHighAdjacencyDistrict.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1b60
const char * CityHasHighAdjacencyDistrict::GetTypeName() { return "REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT"; }

// Linux XP2 RVA 0x23b1b70
void CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b1db0
// Linux XP2 RVA 0x23b1e30
CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b1e50
RequirementState CityHasHighAdjacencyDistrict::Test() {
    auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    RequirementState result;
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto* district = city->GetDistricts().GetDistrict(m_District, true);
            if (district) {
                result = RequirementState::Met;
                if (district->GetAdjacencyYield(m_Yield, false) >= m_Amount) goto done;
            }
        }
    }
    result = RequirementState::NotMet;
done:
    return result;
}

} // namespace GameEffects::Requirements
