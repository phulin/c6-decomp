#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return m_kCities.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return m_kCities.end();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.end();
}
}
inline void GameCore::Player::Cities::SetCitiesFreshWaterHousingBonus(bool value) { this->m_bCitiesFreshWaterHousingBonus = value; }
inline bool GameCore::Player::Cities::HasCitiesFreshWaterHousingBonus() const { return m_bCitiesFreshWaterHousingBonus; }
inline int GameCore::Player::Cities::GetExtraStartingPopulationOffHomeContinent() const { return m_iExtraStartingPopulationOffHomeContinent.get(); }
inline GameCore::ContinentTypes GameCore::Player::Cities::GetHomeContinent() const { return m_eHomeContinent.get(); }
namespace GameCore::Player {
inline uint Cities::GetCount() const {
    return m_kCities.Size();
}
}
namespace GameCore::Player {
inline bool Cities::HasEverBuiltACity() const {
    return m_uiPeakCities != 0;
}
}
namespace GameCore::Player {
inline void Cities::SetHomeContinent(ContinentTypes eNewValue) {
    m_eHomeContinent = eNewValue;
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::Begin() {
    return m_kCities.Begin();
}
}
namespace GameCore::Player {
inline RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::End() {
    return m_kCities.End();
}
}
namespace GameCore::Player {
inline BuildingTypes Cities::GetBuildBuilding(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index < 0 ? BuildingTypes(-1) : m_buildingBuildMap.get()[index];
}
}
namespace GameCore::Player {
inline bool Cities::CanEverConstruct(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index >= 0 && m_buildingBuildMap.get()[index] == eBuilding;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.parts/BuildingReplaceAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingConditionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.inl"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
namespace GameCore::Player {
inline Instance & Cities::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline int Cities::GetNumOriginalCities() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        count += city.GetOwner() == city.GetOriginalOwner();
    }
    return count;
}
}
namespace GameCore::Player {
inline void Cities::AddBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace,
                                            GameCore::BuildingTypes eBuildingOverride) {
    if (eBuildingToReplace == GameCore::BuildingTypes(-1) ||
        eBuildingOverride == GameCore::BuildingTypes(-1)) return;
    const auto & overrides = m_buildingBuildOverrides.get();
    const auto * const pFound = eastl::find_if(
        overrides.begin(), overrides.end(),
        // Linux XP2 RVA 0x2a5b820
        [eBuildingToReplace, eBuildingOverride](const eastl::pair<GameCore::BuildingTypes,
                                                                     GameCore::BuildingTypes> & kPair) {
            if (kPair.first == eBuildingToReplace && kPair.second != eBuildingOverride) return true;
            if (kPair.first != eBuildingToReplace && kPair.second == eBuildingOverride) return true;
            return false;
        });
    if (pFound && pFound != overrides.end()) return;

    const auto k = eastl::make_pair<GameCore::BuildingTypes, GameCore::BuildingTypes>(
        GameCore::BuildingTypes(eBuildingToReplace), GameCore::BuildingTypes(eBuildingOverride));
    m_buildingBuildOverrides.edit().push_back(k);
    GameCore::BuildingTypes eOldBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    SetCanEverConstruct();
    GameCore::BuildingTypes eNewBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    if (eOldBuildBuilding != eNewBuildBuilding) {
        auto it = Begin();
        while (it != End()) {
            auto & kCity = *it;
            const auto & kCityBuildings = kCity.GetBuildings();
            if (kCityBuildings.HasBuilding(eOldBuildBuilding)) {
                eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aGreatWorkIndices;
                for (int i = 0; i < kCityBuildings.GetNumGreatWorkSlots(eOldBuildBuilding); ++i) {
                    GameCore::GreatWorkListIndex iW = kCityBuildings.GetGreatWorkInSlot(eOldBuildBuilding, i);
                    if (iW != GameCore::GreatWorkListIndex(-1)) aGreatWorkIndices.push_back(iW);
                }
                kCity.EditBuildings().ReplaceBuilding(eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().OnCityBuildingOverrideAdded(
                    kCity, eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().RelocateBuildingGreatWorks(kCity, aGreatWorkIndices);
            } else {
                kCity.EditBuildQueue().RemoveBuilding(eOldBuildBuilding);
            }
            it++;
        }
    }
    GameCore::Reporting::Event::Send(0xa8dbf775,
                                     static_cast<int>(m_pPlayer->GetID()));
}
}
namespace GameCore::Player {
inline void Cities::RemoveBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace,
                                               GameCore::BuildingTypes eBuildingOverride) {
    BuildingOverrideList vOldList(m_buildingBuildOverrides.get());
    m_buildingBuildOverrides.edit().clear();
    bool bRemoved = false;
    for (const auto & k : vOldList) {
        if (!bRemoved && k.first == eBuildingToReplace && k.second == eBuildingOverride) {
            bRemoved = true;
        } else {
            m_buildingBuildOverrides.edit().push_back(k);
        }
    }

    GameCore::BuildingTypes eOldBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    SetCanEverConstruct();
    GameCore::BuildingTypes eNewBuildBuilding = GetBuildBuilding(eBuildingToReplace);
    if (eOldBuildBuilding != eNewBuildBuilding) {
        for (auto it = Begin(); it != End(); it++) {
            auto & kCity = *it;
            const auto & kCityBuildings = kCity.GetBuildings();
            if (kCityBuildings.HasBuilding(eOldBuildBuilding)) {
                eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> aGreatWorkIndices;
                for (int i = 0; i < kCityBuildings.GetNumGreatWorkSlots(eOldBuildBuilding); ++i) {
                    GameCore::GreatWorkListIndex iW = kCityBuildings.GetGreatWorkInSlot(eOldBuildBuilding, i);
                    if (iW != GameCore::GreatWorkListIndex(-1)) aGreatWorkIndices.push_back(iW);
                }
                kCity.EditBuildings().ReplaceBuilding(eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().OnCityBuildingOverrideRemoved(
                    kCity, eOldBuildBuilding, eNewBuildBuilding);
                GameCore::Rules::Cities::Get().RelocateBuildingGreatWorks(kCity, aGreatWorkIndices);
            } else {
                kCity.EditBuildQueue().RemoveBuilding(eOldBuildBuilding);
            }
        }
    }
    GameCore::Reporting::Event::Send(0xa8dbf775,
                                     static_cast<int>(m_pPlayer->GetID()));
}
}
namespace GameCore::Player {
inline void Cities::DoTurnActivate() {
    GameCore::Rules::Improvements::Get().HandleImprovementVisResets(GetPlayer().GetID());
}
}
