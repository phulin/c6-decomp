#pragma once

#include <EASTL/utility.h>
#include <EASTL/vector.h>

namespace GameCore::City { struct InitializationParameters; }
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Player { class Cities; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Cities &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Cities &);
}

namespace GameCore::Player {

class Cities {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Cities &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Cities &);
    using CityList = RecycledIDContainer<GameCore::City::Instance, 8, 16>;
    using BuildingOverrideList = eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>;
protected:
    FAutoArchiveClassContainer<GameCore::Player::Cities> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    GameCore::Player::Cities::CityList m_kCities;
    bool m_Initialized;
    uint m_uiPeakCities;
    bool m_bCitiesFreshWaterHousingBonus;
    int m_iCityUrbanDefenses;
    GameCore::Message::Handle m_kOnGameStateLocked;
    FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities> m_eHomeContinent;
    FAutoVariable<::Types::Vector<GameCore::ContinentTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_aeSettledContinents;
    FAutoVariable<::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_buildingBuildMap;
    FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>, GameCore::Player::Cities> m_buildingBuildOverrides;
    FAutoVariable<int, GameCore::Player::Cities> m_iExtraStartingPopulationOffHomeContinent;
    FAutoVariable<int, GameCore::Player::Cities> m_iPopulationAfterConquest;
    FAutoVariable<::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedBuildings;
    FAutoVariable<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedDistricts;
    FAutoVariable<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedDistrictBuildings;
    FAutoVariable<::Types::Vector<GameCore::ProjectTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedProjects;
public:
    // XP2 declaration 0x2a58540
    Cities(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a589c0
    ~Cities();
    // XP2 declaration 0x2a58b80
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a58d30
    void Uninitialize();
    // XP2 declaration 0x2a58a70
    void Reset();
    // XP2 declaration 0x2a5c5b0
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2a58ef0
    GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters, const GameCore::City::Placement::Parameters & kPlacement, bool bCopyingCity);
    // XP2 declaration 0x2a59720
    GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const GameCore::City::Placement::Parameters * pkPlacement);
    // XP2 declaration 0x2a59790
    GameCore::City::Instance * CreateAt(GameCore::IDType listID);
    // XP2 declaration 0x2a591e0
    void Destroy(GameCore::City::Instance * pkCity, bool toStayCity);
    // XP2 declaration 0x2a597e0
    GameCore::City::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2a597f0
    GameCore::City::Instance * FindClosest(const GameCore::Map::Plot::Instance * pkPlot, bool bCheckOwner, GameCore::PlayerTypes eOwningPlayer) const;
    // XP2 declaration 0x2a59930
    GameCore::City::Instance * GetCapitalCity() const;
    // XP2 declaration 0x2a599e0
    GameCore::City::Instance * EditCapitalCity();
    // XP2 declaration 0x2a59a90
    const GameCore::City::Instance * GetOriginalCapitalCity() const;
    // XP2 declaration 0x2a59ba0
    GameCore::City::Instance * EditOriginalCapitalCity();
    // XP2 declaration 0x2a59cb0
    GameCore::IDType GetNextCapturedCityID() const;
    // XP2 declaration 0x2a59d70
    GameCore::IDType GetNextRebelledCityID() const;
    // XP2 declaration 0x2a59e30
    GameCore::IDType GetFirstRangedAttackCityID() const;
    // XP2 declaration 0x2a59fd0
    uint GetAICitiesCaptured(bool neverHuman) const;
    // XP2 declaration 0x1fcd090
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x1fcd0b0
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x20a8d10
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Begin();
    // XP2 declaration 0x20a8d20
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator End();
    // XP2 declaration 0x1fe2870
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x1fe2880
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x20a8cc0
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x20a8cd0
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator end();
    // XP2 declaration 0x20039a0
    const GameCore::Player::Cities::CityList & GetList() const;
    // XP2 declaration 0x1fcd080
    uint GetCount() const;
    // XP2 declaration 0x242a020
    bool HasEverBuiltACity() const;
    // XP2 declaration 0x2425490
    uint GetPeakCities() const;
    // XP2 declaration 0x2a59150
    void AddPalace(GameCore::City::Instance * pCity);
    // XP2 declaration 0x241ff20
    void SetCitiesFreshWaterHousingBonus(bool iValue);
    // XP2 declaration 0x288c680
    bool HasCitiesFreshWaterHousingBonus() const;
    // XP2 declaration 0x2a5b460
    void SetCityUrbanDefenses(int iDefenseValue);
    // XP2 declaration 0x2167870
    int GetCityUrbanDefenses() const;
    // XP2 declaration 0x2a5a120
    int CityPopulationAfterConquest(int oldPopulation) const;
    // XP2 declaration 0x287ecd0
    int GetExtraStartingPopulationOffHomeContinent() const;
    // XP2 declaration 0x2a5a1d0
    void ChangeExtraStartingPopulationOffHomeContinent(int iChange);
    int GetPopulationAfterConquest() const;
    // XP2 declaration 0x2a5a200
    void SetPopulationAfterConquest(int iPercent);
    // XP2 declaration 0x2a5a220
    void SetCityProductionBanned(GameCore::BuildingTypes eBuilding, bool bBan);
    // XP2 declaration 0x2a5a390
    void SetCityProductionBanned(GameCore::DistrictTypes eDistrict, bool bBan);
    // XP2 declaration 0x2a5a4f0
    void SetCityProductionBanned(GameCore::ProjectTypes eProject, bool bBan);
    // XP2 declaration 0x2a5a650
    bool IsCityProductionBanned(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a5a6a0
    bool IsCityProductionBanned(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2a5a6f0
    bool IsCityProductionBanned(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2a5a740
    void SetDistrictBuildingBanned(GameCore::DistrictTypes eDistrict, bool bBan);
    // XP2 declaration 0x2a5a7e0
    bool IsDistrictBuildingBanned(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x2a5a830
    bool HasSlotForGreatWork(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x2a5a8f0
    void AddGreatWork(GameCore::GreatWorkListIndex iIndex);
    // XP2 declaration 0x1fe29e0
    bool CanEverConstruct(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x1fccc30
    GameCore::BuildingTypes GetBuildBuilding(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a5a9c0
    void AddBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace, GameCore::BuildingTypes eBuildingOverride);
    // XP2 declaration 0x2a5ac80
    void RemoveBuildingReplacementOverride(GameCore::BuildingTypes eBuildingToReplace, GameCore::BuildingTypes eBuildingOverride);
    // XP2 declaration 0x2a5b4b0
    int GetNumBuildings(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x212a220
    GameCore::ContinentTypes GetHomeContinent() const;
    // XP2 declaration 0x28bcf90
    void SetHomeContinent(GameCore::ContinentTypes eNewValue);
    // XP2 declaration 0x2a5af10
    bool HasCityOnContinent(GameCore::ContinentTypes continent) const;
    // XP2 declaration 0x2a5af60
    int GetNumCapturedCityStates() const;
    // XP2 declaration 0x2a5b040
    int GetNumOriginalCities() const;
    // XP2 declaration 0x2a5b0e0
    int GetNumOriginalCapitalsCaptured() const;
    // XP2 declaration 0x2a5b190
    void DoEndTurn();
    // XP2 declaration 0x2a5b250
    void DoTurnActivate();
    // XP2 declaration 0x2a5b280
    void DoTurnDeactivate();
    // XP2 declaration 0x2a5b640
    void DoSetTurnComplete(GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
protected:
    // XP2 declaration 0x2a58e10
    GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters);
    // XP2 declaration 0x2a57e70
    void SetCanEverConstruct();
    // XP2 declaration 0x2a58ca0
    void OnGameStateLocked(bool bState);
    // XP2 declaration 0x2a5b290
    void CheckUnhandledCityDecisions();
    // XP2 declaration 0x2a5b570
    void RemoveUnassignedProductionOverflow();
};

// Linux XP2 RVA 0x20039a0
inline const Cities::CityList & Cities::GetList() const {
    return m_kCities;
}

// Linux XP2 RVA 0x2425490
inline uint Cities::GetPeakCities() const { return m_uiPeakCities; }

// Linux XP2 RVA 0x2a5c5b0
inline const Instance & Cities::GetPlayer() const {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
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
    return m_uiPeakCities > 0;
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
    if (index >= 0) return m_buildingBuildMap.get()[index];
    return BuildingTypes(-1);
}
}
namespace GameCore::Player {
inline bool Cities::CanEverConstruct(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index >= 0 ? m_buildingBuildMap.get()[index] == eBuilding : false;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Player {
inline Instance & Cities::EditPlayer() {
    return *m_pPlayer;
}
}

// Linux XP2 RVA 0x2167870
inline int GameCore::Player::Cities::GetCityUrbanDefenses() const { return m_iCityUrbanDefenses; }
