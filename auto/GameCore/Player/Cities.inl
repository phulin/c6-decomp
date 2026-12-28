#pragma once
#include "GameCore/Player/Cities.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Cities.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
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
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/CivilizationTraits.inl"
#include "c6elems.hpp"
#include "GameCore/Definition/LeaderTraits.inl"
#include "GameCore/Definition/BuildingReplaceAccess.inl"
#include "GameCore/Definition/BuildingConditionAccess.inl"
#include "GameCore/Definition/BuildingTraits.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/CitiesOwner.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BuildingCollection.hpp"
#include "GameCore/Definition/CivilizationCollection.hpp"
#include "GameCore/Definition/CivilizationLevelCollection.hpp"
#include "GameCore/Definition/CivilizationLevelReference.hpp"
#include "GameCore/Definition/CivilizationReference.hpp"
#include "GameCore/Definition/LeaderCollection.hpp"
#include "GameCore/Definition/LeaderReference.hpp"
#include "GameCore/Map/LayerUnitIDVector.hpp"
#include "GameCore/Player/IDList.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Functions.hpp"
#include "Platform/Math.inl"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.inl"
#include "GameCore/City/Placement.inl"
#include "AutoVariableBodies.hpp"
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
