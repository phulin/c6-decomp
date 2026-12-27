#pragma once
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Buildings.inl"
#include "AutoVariable/ToString.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/City/BuildingName.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Building_GreatWork.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/GreatWorkObjectType.inl"
#include "GameCore/Definition/GreatWork_YieldChange.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/DomainMask.hpp"
#include "GameCore/Map/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.inl"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Cities/Shared/Instance.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/ExtraGreatWorkSlots.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/WonderYieldModifier.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "GameCore/Game/Eras.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
namespace GameCore::City {
inline GameCore::EraTypes Buildings::GetEraCreated(GameCore::BuildingTypes eBuilding) const {
    return static_cast<EraTypes>(m_aeEraCreated[int(eBuilding)]);
}
}
namespace GameCore::City {
inline void Buildings::SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(eNewValue);
}
}
namespace GameCore::City {
inline int Buildings::GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const {
    return m_aiNumUnitsSupported[int(eBuilding)];
}
}
namespace GameCore::City {
inline void Buildings::ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiNumUnitsSupported[int(eBuilding)] += iDelta;
}
}
namespace GameCore::City {
inline ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChanges.end();
    auto it = m_aYieldChanges.begin();
    for (; it != m_aYieldChanges.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}
}
namespace GameCore::City {
inline ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChangesCityStates.end();
    auto it = m_aYieldChangesCityStates.begin();
    for (; it != m_aYieldChangesCityStates.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}
}
namespace GameCore::City {
inline int Buildings::GetFreeSlotOfType(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes slotType) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding != eBuilding) continue;
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM &&
                row.m_kSlots[i].m_eSlotType == slotType) return i;
    }
    return -1;
}
}
namespace GameCore::City {
inline bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (eBuilding == BuildingTypes::NO_BUILDING) return false;
    for (const auto row : m_aBuildingNameOverrides) {
        if (row.m_eBuilding != eBuilding) continue;
        OutNameLocString = row.m_sNameLocString;
        return true;
    }
    return false;
}
}
