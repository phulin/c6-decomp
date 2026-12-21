#include "GameEffects/Requirements/CityHasGarrisonUnit.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0cd0
const char * CityHasGarrisonUnit::GetTypeName() { return "REQUIREMENT_CITY_HAS_GARRISON_UNIT"; }

// Linux XP2 RVA 0x23b0ce0
void CityHasGarrisonUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b0e50
// Linux XP2 RVA 0x23b0eb0
CityHasGarrisonUnit::~CityHasGarrisonUnit() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0ed0
RequirementState CityHasGarrisonUnit::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    const auto& districtIDs = city->GetDistricts();
    for (auto id = districtIDs.begin(), end = districtIDs.end(); id != end; ++id) {
        const auto* district = city->GetDistricts().GetDistrictByID(*id);
        if (!district) continue;
        const auto* movedUnit = pMovedUnit;
        const bool defensible = district->IsDefensible();
        if (movedUnit) {
            if (!defensible) continue;
            if (district->GetDefinition()->IsInternalOnly()) continue;
            if (!(district->GetLocation() == pMovedUnit->GetLocation())) continue;
            if (m_MilitaryFormation != GameCore::MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                m_MilitaryFormation != pMovedUnit->GetMilitaryFormation()) continue;
            return RequirementState::Met;
        } else {
            if (!defensible) continue;
            if (!district->HasGarrisonedUnit()) continue;
            const auto* unit = district->GetGarrisonedUnit();
            if (!unit) continue;
            if (m_MilitaryFormation != GameCore::MilitaryFormationTypes::NO_MILITARY_FORMATION &&
                m_MilitaryFormation != unit->GetMilitaryFormation()) continue;
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
