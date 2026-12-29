#pragma once
namespace GameCore::Cache::Lua { class ICities; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::CityBuildQueue::EventStream { class Entry; }
namespace GameCore::Cache::CityBuildings::EventStream { class Entry; }
namespace GameCore::Cache::CityCitizens::EventStream { class Entry; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_City_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::City {

class Instance {
    friend class ::GameCore::Cache::Lua::ICities;
public:
    struct Values;
    struct Values {
        GameCore::City::Reflection::Constants1 m_kConstants;
        GameCore::City::Reflection::Variants1 m_kVariants;
        GameCore::City::Instance::CityYieldsArray m_axCityYields;
        GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingYields;
        GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingPotentialYieldsWithoutCityPower;
        GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingPotentialYieldsWithCityPower;
    };
protected:
    GameCore::Cache::City::Instance::Values m_kValues;
    GameCore::Cache::City::Buildings m_kBuildings;
    GameCore::Cache::City::BuildQueue m_kBuildQueue;
    GameCore::Cache::City::Citizens m_kCitizens;
    GameCore::Cache::City::Districts m_kDistricts;
    GameCore::Cache::City::Growth m_kGrowth;
    GameCore::Cache::City::Culture m_kCulture;
    GameCore::Cache::City::Gold m_kGold;
    GameCore::Cache::City::Religion m_kReligion;
    GameCore::Cache::City::Trade m_kTrade;
    GameCore::Cache::City::CulturalIdentity m_kCulturalIdentity;
    GameCore::Cache::City::Power m_kPower;
    GameCore::Cache::AI::CityBuild m_kCityAi;
    ::Data::TypedVariantMap m_kProperties;
public:
    // XP2 declaration 0x271a440
    Instance();
    // XP2 declaration 0x271a5f0
    void Initialize(const GameCore::City::Instance * pkCity, bool bInitializeChildObjects);
    // XP2 declaration 0x271a830
    void Update(const GameCore::City::Instance * pkCity, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271aa80
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab50
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab70
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab90
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27739c0
    int GetX() const;
    // XP2 declaration 0x27739d0
    int GetY() const;
    // XP2 declaration 0x271b340
    GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x270e560
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2773aa0
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x2773ab0
    GameCore::PlayerTypes GetOwnerBeforeOccupation() const;
    // XP2 declaration 0x2773a30
    uint GetID() const;
    // XP2 declaration 0x270bb30
    GameCore::Player::CityID GetComponentID() const;
    // XP2 declaration 0x271ac50
    uint GetDistrictID() const;
    // XP2 declaration 0x2773b20
    bool IsCapital() const;
    // XP2 declaration 0x271b160
    bool CanRaze() const;
    // XP2 declaration 0x271b1b0
    GameCore::CityTransferTypes GetLastTransferType() const;
    // XP2 declaration 0x271b1f0
    GameCore::PlayerTypes GetJustConqueredFrom() const;
    // XP2 declaration 0x2773b30
    bool IsOriginalCapital() const;
    // XP2 declaration 0x2773b40
    bool IsOccupied() const;
    // XP2 declaration 0x2773ac0
    int GetPopulation() const;
    // XP2 declaration 0x27737f0
    char * GetName() const;
    // XP2 declaration 0x271ac90
    GameCore::FixedPoint GetYield(uint eYieldType) const;
    // XP2 declaration 0x271ad10
    GameCore::FixedPoint GetBuildingYield(uint uiBuildingType, uint uiYieldType) const;
    // XP2 declaration 0x271adf0
    GameCore::FixedPoint GetBuildingPotentialYield(uint uiBuildingType, uint uiYieldType, bool bWithCityPower) const;
    // XP2 declaration 0x271ad90
    const GameCore::City::Instance::BuildingYields * GetBuildingYields(uint uiBuildingType) const;
    // XP2 declaration 0x271ae80
    const GameCore::City::Instance::BuildingYields * GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const;
    // XP2 declaration 0x271af20
    std::string GetYieldToolTip(uint eYieldType) const;
    // XP2 declaration 0x271afa0
    std::string GetAmenityAdvice() const;
    // XP2 declaration 0x271b010
    std::string GetHousingAdvice() const;
    // XP2 declaration 0x271b080
    std::string GetLoyaltyAdvice() const;
    // XP2 declaration 0x271b0f0
    std::string GetPowerAdvice() const;
    // XP2 declaration 0x2772170
    GameCore::Cache::City::Buildings & EditBuildings();
    // XP2 declaration 0x27526f0
    const GameCore::Cache::City::Buildings & GetBuildings() const;
    // XP2 declaration 0x27723f0
    GameCore::Cache::City::BuildQueue & EditBuildQueue();
    // XP2 declaration 0x28178a0
    const GameCore::Cache::City::BuildQueue & GetBuildQueue() const;
    // XP2 declaration 0x2772670
    GameCore::Cache::City::Citizens & EditCitizens();
    // XP2 declaration 0x2c7a4f0
    const GameCore::Cache::City::Citizens & GetCitizens() const;
    // XP2 declaration 0x27265b0
    GameCore::Cache::City::Districts & EditDistricts();
    // XP2 declaration 0x277ebd0
    const GameCore::Cache::City::Districts & GetDistricts() const;
    // XP2 declaration 0x2772de0
    GameCore::Cache::City::Growth & EditGrowth();
    // XP2 declaration 0x2c7a500
    const GameCore::Cache::City::Growth & GetGrowth() const;
    // XP2 declaration 0x2773060
    GameCore::Cache::City::Culture & EditCulture();
    // XP2 declaration 0x2c7a510
    const GameCore::Cache::City::Culture & GetCulture() const;
    // XP2 declaration 0x2772b60
    GameCore::Cache::City::Gold & EditGold();
    // XP2 declaration 0x2c7a520
    const GameCore::Cache::City::Gold & GetGold() const;
    // XP2 declaration 0x27732e0
    GameCore::Cache::City::Religion & EditReligion();
    // XP2 declaration 0x2c7a530
    const GameCore::Cache::City::Religion & GetReligion() const;
    // XP2 declaration 0x2773560
    GameCore::Cache::City::Trade & EditTrade();
    const GameCore::Cache::City::Trade & GetTrade() const;
    // XP2 declaration 0x280ddc0
    GameCore::Cache::City::CulturalIdentity & EditCulturalIdentity();
    const GameCore::Cache::City::CulturalIdentity & GetCulturalIdentity() const;
    // XP2 declaration 0x280fac0
    GameCore::Cache::City::Power & EditPower();
    // XP2 declaration 0x2c7a540
    const GameCore::Cache::City::Power & GetPower();
    // XP2 declaration 0x27737e0
    GameCore::Cache::AI::CityBuild & EditCityAi();
    const GameCore::Cache::AI::CityBuild & GetCityAi() const;
    ::Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x2773800
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x271a7c0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues);
    // XP2 declaration 0x271abb0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData);
    // XP2 declaration 0x271abe0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x271aa30
    static void Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues);
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
namespace GameCore::Cache::City {
inline GameCore::Player::CityID Instance::GetComponentID() const {
    return {m_kValues.m_kVariants.m_eOwner, m_kValues.m_kConstants.m_id};
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kValues.m_kVariants.m_eOwner;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Districts & Instance::EditDistricts() {
    return m_kDistricts;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Buildings & Instance::GetBuildings() const {
    return m_kBuildings;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Buildings & Instance::EditBuildings() {
    return m_kBuildings;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::BuildQueue & Instance::EditBuildQueue() {
    return m_kBuildQueue;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Citizens & Instance::EditCitizens() {
    return m_kCitizens;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Gold & Instance::EditGold() {
    return m_kGold;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Growth & Instance::EditGrowth() {
    return m_kGrowth;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Culture & Instance::EditCulture() {
    return m_kCulture;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Religion & Instance::EditReligion() {
    return m_kReligion;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Trade & Instance::EditTrade() {
    return m_kTrade;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::AI::CityBuild & Instance::EditCityAi() {
    return m_kCityAi;
}
}
namespace GameCore::Cache::City {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::City {
inline uint Instance::GetID() const {
    return m_kValues.m_kConstants.m_id;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOriginalOwner() const {
    return m_kValues.m_kConstants.m_eOriginalOwner;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlayerTypes Instance::GetOwnerBeforeOccupation() const {
    return m_kValues.m_kVariants.m_eOwnerBeforeOccupation;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetPopulation() const {
    return m_kValues.m_kVariants.m_iPopulation;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsCapital() const {
    return m_kValues.m_kVariants.m_bCapital;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsOriginalCapital() const {
    return m_kValues.m_kConstants.m_bOriginalCapital;
}
}
namespace GameCore::Cache::City {
inline bool Instance::IsOccupied() const {
    return m_kValues.m_kVariants.m_bOccupied;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Culture & Instance::GetCulture() const {
    return m_kCulture;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Gold & Instance::GetGold() const {
    return m_kGold;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Religion & Instance::GetReligion() const {
    return m_kReligion;
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::City::Power & Instance::GetPower() {
    return m_kPower;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetX() const {
    return m_kValues.m_kConstants.m_kLocation.x;
}
}
namespace GameCore::Cache::City {
inline int Instance::GetY() const {
    return m_kValues.m_kConstants.m_kLocation.y;
}
}
namespace GameCore::Cache::City {
inline GameCore::PlotCoord Instance::GetLocation() const {
    return m_kValues.m_kConstants.m_kLocation;
}
}
namespace GameCore::Cache::City {
inline char * Instance::GetName() const {
    return const_cast<char*>(m_kValues.m_kVariants.m_szName.c_str());
}
}

namespace GameCore::Cache::City {
inline GameCore::Cache::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Power & Instance::EditPower() {
    return m_kPower;
}
}
