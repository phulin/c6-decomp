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
inline void GameCore::City::Buildings::DoFoundCity() {
}
namespace GameCore::City {
inline void Buildings::ReplaceBuilding(GameCore::BuildingTypes eBuildingToReplace,
                                GameCore::BuildingTypes eNewBuilding) {
    const auto& kOwner = Context::Globals::GetPlayer(GetCity().GetOwner());
    if (kOwner.GetCities().GetBuildBuilding(eBuildingToReplace) != eNewBuilding) return;
    if (!HasBuilding(eBuildingToReplace)) return;
    if (!kOwner.GetCities().CanEverConstruct(eNewBuilding)) return;

    ExtraGreatWorkSlotsArray vReplacedBuildingExtraSlots;
    for (const auto& it : m_aExtraGreatWorks)
        if (it.m_eBuilding == eBuildingToReplace) vReplacedBuildingExtraSlots.push_back(it);

    RemoveBuilding(eBuildingToReplace);
    PlotCoord kBuildingPlot;
    EditCity().EditBuildQueue().CreateBuilding(eNewBuilding, kBuildingPlot, 100, true, false);
    if (!vReplacedBuildingExtraSlots.empty()) {
        for (const auto& it : vReplacedBuildingExtraSlots)
            ChangeExtraGreatWorkSlots(eNewBuilding, it.m_eSlot, it.m_iAmount);
    }
}
}
namespace GameCore::City {
inline bool Buildings::CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork,
                                   GameCore::GreatWorkListIndex iTradedWork) const {
    const auto& greatWorks = Definitions::GetGreatWorkDefinitions();
    for (const auto& kBuilding : m_aGreatWorkBuildings) {
        for (const auto& kSlot : kBuilding.m_kSlots) {
            if (kSlot.m_eGreatWorkIndex != iExistingWork) continue;
            const auto& culture = Game::Culture::Get();
            const auto eGreatWork = culture.GetGreatWorks()[static_cast<uint>(iTradedWork)].m_eType;
            if (eGreatWork == GreatWorkTypes::NO_GREATWORK) continue;
            const auto eSlotType = kSlot.m_eSlotType;
            const auto* pkGreatWorkInfo = greatWorks.At(static_cast<uint>(eGreatWork));
            const auto* object = pkGreatWorkInfo->GetGreatWorkObjectReference();
            if (culture.IsValidObjectForSlot(eSlotType,
                    static_cast<GreatWorkObjectTypes>(object->GetCollectionIndex()))) return true;
        }
    }
    return false;
}
}
namespace GameCore::City {
inline ::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldModifiers.end();
    auto it = m_aYieldModifiers.begin();
    for (; it != m_aYieldModifiers.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}
}
namespace GameCore::City {
inline int Buildings::GetExtraGreatWorkSlotsAnyType(GameCore::BuildingTypes eBuilding) const {
    unsigned total = 0;
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding) total += row.m_iAmount;
    return static_cast<int>(total);
}
}
namespace GameCore::City {
inline int Buildings::GetExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot) const {
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding && row.m_eSlot == eSlot) return row.m_iAmount;
    return 0;
}
}
namespace GameCore::City {
inline void Buildings::SetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String NameLocString) {
    if (eBuilding == BuildingTypes::NO_BUILDING) return;
    auto& names = m_aBuildingNameOverrides;
    for (auto it = names.rbegin(); it != names.rend(); it++) {
        if ((*it).m_eBuilding != eBuilding) continue;
        if (NameLocString.IsEmpty()) names.erase(it);
        else (*it).m_sNameLocString = NameLocString;
        return;
    }
    BuildingName row;
    row.m_eBuilding = eBuilding;
    row.m_sNameLocString = NameLocString;
    names.push_back(row);
}
}
