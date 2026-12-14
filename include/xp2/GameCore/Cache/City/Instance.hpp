#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Instance {
public:
    class Values;
    // XP2 declaration 0x270bb30
    GameCore::Player::CityID GetComponentID() const;
    // XP2 declaration 0x270e560
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x271a440
    Instance();
    // XP2 declaration 0x271a5f0
    void Initialize(const GameCore::City::Instance * pkCity, bool bInitializeChildObjects);
    // XP2 declaration 0x271a7c0
    // DWARF: static void Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues);
    static void Fill(const GameCore::City::Instance * pkCity, xp2::Type<"GameCore::Cache::City::Instance::Values"> & kValues);
    // XP2 declaration 0x271a830
    void Update(const GameCore::City::Instance * pkCity, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271aa30
    // DWARF: static void Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues);
    static void Check(const GameCore::City::Instance * pkCity, const xp2::Type<"GameCore::Cache::City::Instance::Values"> & kValues);
    // XP2 declaration 0x271aa80
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab50
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab70
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab90
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271abb0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData);
    // XP2 declaration 0x271abe0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x271ac50
    unsigned int GetDistrictID() const;
    // XP2 declaration 0x271ac90
    GameCore::FixedPoint GetYield(unsigned int eYieldType) const;
    // XP2 declaration 0x271ad10
    GameCore::FixedPoint GetBuildingYield(unsigned int uiBuildingType, unsigned int uiYieldType) const;
    // XP2 declaration 0x271ad90
    // DWARF: const GameCore::City::Instance::BuildingYields * GetBuildingYields(uint uiBuildingType) const;
    const xp2::Type<"GameCore::City::Instance::BuildingYields"> * GetBuildingYields(unsigned int uiBuildingType) const;
    // XP2 declaration 0x271adf0
    GameCore::FixedPoint GetBuildingPotentialYield(unsigned int uiBuildingType, unsigned int uiYieldType, bool bWithCityPower) const;
    // XP2 declaration 0x271ae80
    // DWARF: const GameCore::City::Instance::BuildingYields * GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const;
    const xp2::Type<"GameCore::City::Instance::BuildingYields"> * GetBuildingPotentialYields(unsigned int uiBuildingType, bool bWithCityPower) const;
    // XP2 declaration 0x271af20
    // DWARF: std::__1::string GetYieldToolTip(uint eYieldType) const;
    xp2::Type<"std::__1::string"> GetYieldToolTip(unsigned int eYieldType) const;
    // XP2 declaration 0x271afa0
    // DWARF: std::__1::string GetAmenityAdvice() const;
    xp2::Type<"std::__1::string"> GetAmenityAdvice() const;
    // XP2 declaration 0x271b010
    // DWARF: std::__1::string GetHousingAdvice() const;
    xp2::Type<"std::__1::string"> GetHousingAdvice() const;
    // XP2 declaration 0x271b080
    // DWARF: std::__1::string GetLoyaltyAdvice() const;
    xp2::Type<"std::__1::string"> GetLoyaltyAdvice() const;
    // XP2 declaration 0x271b0f0
    // DWARF: std::__1::string GetPowerAdvice() const;
    xp2::Type<"std::__1::string"> GetPowerAdvice() const;
    // XP2 declaration 0x271b160
    bool CanRaze() const;
    // XP2 declaration 0x271b1b0
    GameCore::CityTransferTypes GetLastTransferType() const;
    // XP2 declaration 0x271b1f0
    GameCore::PlayerTypes GetJustConqueredFrom() const;
    // XP2 declaration 0x271b340
    GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x27265b0
    GameCore::Cache::City::Districts & EditDistricts();
    // XP2 declaration 0x27526f0
    const GameCore::Cache::City::Buildings & GetBuildings() const;
    // XP2 declaration 0x2772170
    GameCore::Cache::City::Buildings & EditBuildings();
    // XP2 declaration 0x27723f0
    GameCore::Cache::City::BuildQueue & EditBuildQueue();
    // XP2 declaration 0x2772670
    GameCore::Cache::City::Citizens & EditCitizens();
    // XP2 declaration 0x2772b60
    GameCore::Cache::City::Gold & EditGold();
    // XP2 declaration 0x2772de0
    GameCore::Cache::City::Growth & EditGrowth();
    // XP2 declaration 0x2773060
    GameCore::Cache::City::Culture & EditCulture();
    // XP2 declaration 0x27732e0
    GameCore::Cache::City::Religion & EditReligion();
    // XP2 declaration 0x2773560
    GameCore::Cache::City::Trade & EditTrade();
    // XP2 declaration 0x27737e0
    GameCore::Cache::AI::CityBuild & EditCityAi();
    // XP2 declaration 0x27737f0
    char * GetName() const;
    // XP2 declaration 0x2773800
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const xp2::Type<"Data::TypedVariantMap"> & GetProperties() const;
    // XP2 declaration 0x27739c0
    int GetX() const;
    // XP2 declaration 0x27739d0
    int GetY() const;
    // XP2 declaration 0x2773a30
    unsigned int GetID() const;
    // XP2 declaration 0x2773aa0
    GameCore::PlayerTypes GetOriginalOwner() const;
    // XP2 declaration 0x2773ab0
    GameCore::PlayerTypes GetOwnerBeforeOccupation() const;
    // XP2 declaration 0x2773ac0
    int GetPopulation() const;
    // XP2 declaration 0x2773b20
    bool IsCapital() const;
    // XP2 declaration 0x2773b30
    bool IsOriginalCapital() const;
    // XP2 declaration 0x2773b40
    bool IsOccupied() const;
    // XP2 declaration 0x277ebd0
    const GameCore::Cache::City::Districts & GetDistricts() const;
    // XP2 declaration 0x27c9ff0
    ~Instance();
    // XP2 declaration 0x280ddc0
    GameCore::Cache::City::CulturalIdentity & EditCulturalIdentity();
    // XP2 declaration 0x280fac0
    GameCore::Cache::City::Power & EditPower();
    // XP2 declaration 0x28178a0
    const GameCore::Cache::City::BuildQueue & GetBuildQueue() const;
    // XP2 declaration 0x2c7a4f0
    const GameCore::Cache::City::Citizens & GetCitizens() const;
    // XP2 declaration 0x2c7a500
    const GameCore::Cache::City::Growth & GetGrowth() const;
    // XP2 declaration 0x2c7a510
    const GameCore::Cache::City::Culture & GetCulture() const;
    // XP2 declaration 0x2c7a520
    const GameCore::Cache::City::Gold & GetGold() const;
    // XP2 declaration 0x2c7a530
    const GameCore::Cache::City::Religion & GetReligion() const;
    // XP2 declaration 0x2c7a540
    const GameCore::Cache::City::Power & GetPower();
private:
    xp2::Type<"GameCore::Cache::City::Instance::Values"> m_kValues;  // 0x0
    xp2::Type<"GameCore::Cache::City::Buildings"> m_kBuildings;  // 0x98
    xp2::Type<"GameCore::Cache::City::BuildQueue"> m_kBuildQueue;  // 0xd8
    xp2::Type<"GameCore::Cache::City::Citizens"> m_kCitizens;  // 0x448
    xp2::Type<"GameCore::Cache::City::Districts"> m_kDistricts;  // 0x4b0
    xp2::Type<"GameCore::Cache::City::Growth"> m_kGrowth;  // 0x4d8
    xp2::Type<"GameCore::Cache::City::Culture"> m_kCulture;  // 0x580
    xp2::Type<"GameCore::Cache::City::Gold"> m_kGold;  // 0x5a0
    xp2::Type<"GameCore::Cache::City::Religion"> m_kReligion;  // 0x5b0
    xp2::Type<"GameCore::Cache::City::Trade"> m_kTrade;  // 0x610
    xp2::Type<"GameCore::Cache::City::CulturalIdentity"> m_kCulturalIdentity;  // 0x6d8
    xp2::Type<"GameCore::Cache::City::Power"> m_kPower;  // 0x7c0
    xp2::Type<"GameCore::Cache::AI::CityBuild"> m_kCityAi;  // 0x858
    xp2::Type<"Data::TypedVariantMap"> m_kProperties;  // 0x910
};

class Instance::Values {
public:
    // XP2 declaration 0x2718010
    Values();
    // XP2 declaration 0x2718640
    ~Values();
    // XP2 declaration 0x271b2a0
    Instance::Values & operator=(const Instance::Values &);
private:
    xp2::Type<"GameCore::City::Reflection::Constants1"> m_kConstants;  // 0x0
    xp2::Type<"GameCore::City::Reflection::Variants1"> m_kVariants;  // 0x18
    xp2::Type<"GameCore::City::Instance::CityYieldsArray"> m_axCityYields;  // 0x38
    xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingYields;  // 0x50
    xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingPotentialYieldsWithoutCityPower;  // 0x68
    xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingPotentialYieldsWithCityPower;  // 0x80
};

} // namespace xp2::GameCore::Cache::City
