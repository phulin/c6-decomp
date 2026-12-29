#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldDistrictCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_YieldChange.parts/GreatWork_YieldChange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_BuildingPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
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
