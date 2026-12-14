#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "GameCore/Cache/City/Districts.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/Cache/City/Religion.hpp"
#include "GameCore/Cache/City/Trade.hpp"
#include "GameCore/City/Reflection/Constants1.hpp"
#include "GameCore/City/Reflection/Variants1.hpp"
#include "Data/typed_variant.hpp"

#include <string>

namespace GameCore::Cache::City {

class Instance {
public:
    class Values {
    public:
        // XP2 declaration 0x2718010
        Values();
        // XP2 declaration 0x2718640
        ~Values();
        // XP2 declaration 0x271b2a0
        Instance::Values & operator=(const Instance::Values &);
        GameCore::City::Reflection::Constants1 m_kConstants;  // 0x0
        GameCore::City::Reflection::Variants1 m_kVariants;  // 0x18
        xp2::Type<"GameCore::City::Instance::CityYieldsArray"> m_axCityYields;  // 0x38
        xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingYields;  // 0x50
        xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingPotentialYieldsWithoutCityPower;  // 0x68
        xp2::Type<"GameCore::City::Instance::CityBuildingYieldsArray"> m_aCityBuildingPotentialYieldsWithCityPower;  // 0x80
    };

    // XP2 declaration 0x270bb30
    GameCore::Player::CityID GetComponentID() const;
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x271a440
    Instance();
    // XP2 declaration 0x271a5f0
    void Initialize(const GameCore::City::Instance * pkCity, bool bInitializeChildObjects);
    // XP2 declaration 0x271a7c0
    // DWARF: static void Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues);
    static void Fill(const GameCore::City::Instance * pkCity, Values & kValues);
    // XP2 declaration 0x271a830
    void Update(const GameCore::City::Instance * pkCity, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x271aa30
    // DWARF: static void Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues);
    static void Check(const GameCore::City::Instance * pkCity, const Values & kValues);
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
    std::string GetYieldToolTip(unsigned int eYieldType) const;
    // XP2 declaration 0x271afa0
    // DWARF: std::__1::string GetAmenityAdvice() const;
    std::string GetAmenityAdvice() const;
    // XP2 declaration 0x271b010
    // DWARF: std::__1::string GetHousingAdvice() const;
    std::string GetHousingAdvice() const;
    // XP2 declaration 0x271b080
    // DWARF: std::__1::string GetLoyaltyAdvice() const;
    std::string GetLoyaltyAdvice() const;
    // XP2 declaration 0x271b0f0
    // DWARF: std::__1::string GetPowerAdvice() const;
    std::string GetPowerAdvice() const;
    // XP2 declaration 0x271b160
    bool CanRaze() const;
    // XP2 declaration 0x271b1b0
    GameCore::CityTransferTypes GetLastTransferType() const;
    // XP2 declaration 0x271b1f0
    GameCore::PlayerTypes GetJustConqueredFrom() const;
    // XP2 declaration 0x271b340
    GameCore::PlotCoord GetLocation() const;
    GameCore::Cache::City::Districts & EditDistricts();
    const GameCore::Cache::City::Buildings & GetBuildings() const;
    GameCore::Cache::City::Buildings & EditBuildings();
    GameCore::Cache::City::BuildQueue & EditBuildQueue();
    GameCore::Cache::City::Citizens & EditCitizens();
    GameCore::Cache::City::Gold & EditGold();
    GameCore::Cache::City::Growth & EditGrowth();
    GameCore::Cache::City::Culture & EditCulture();
    GameCore::Cache::City::Religion & EditReligion();
    GameCore::Cache::City::Trade & EditTrade();
    // XP2 declaration 0x27737e0
    GameCore::Cache::AI::CityBuild & EditCityAi();
    // XP2 declaration 0x27737f0
    char * GetName() const;
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x27739c0
    int GetX() const;
    // XP2 declaration 0x27739d0
    int GetY() const;
    unsigned int GetID() const;
    GameCore::PlayerTypes GetOriginalOwner() const;
    GameCore::PlayerTypes GetOwnerBeforeOccupation() const;
    int GetPopulation() const;
    bool IsCapital() const;
    bool IsOriginalCapital() const;
    bool IsOccupied() const;
    const GameCore::Cache::City::Districts & GetDistricts() const;
    // XP2 declaration 0x27c9ff0
    ~Instance();
    GameCore::Cache::City::CulturalIdentity & EditCulturalIdentity();
    GameCore::Cache::City::Power & EditPower();
    const GameCore::Cache::City::BuildQueue & GetBuildQueue() const;
    const GameCore::Cache::City::Citizens & GetCitizens() const;
    const GameCore::Cache::City::Growth & GetGrowth() const;
    const GameCore::Cache::City::Culture & GetCulture() const;
    const GameCore::Cache::City::Gold & GetGold() const;
    const GameCore::Cache::City::Religion & GetReligion() const;
    const GameCore::Cache::City::Power & GetPower();
private:
    Values m_kValues;  // 0x0
    GameCore::Cache::City::Buildings m_kBuildings{this};  // 0x98
    GameCore::Cache::City::BuildQueue m_kBuildQueue{this};  // 0xd8
    GameCore::Cache::City::Citizens m_kCitizens{this};  // 0x448
    GameCore::Cache::City::Districts m_kDistricts{this};  // 0x4b0
    GameCore::Cache::City::Growth m_kGrowth{this};  // 0x4d8
    GameCore::Cache::City::Culture m_kCulture{this};  // 0x580
    GameCore::Cache::City::Gold m_kGold{this};  // 0x5a0
    GameCore::Cache::City::Religion m_kReligion{this};  // 0x5b0
    GameCore::Cache::City::Trade m_kTrade{this};  // 0x610
    GameCore::Cache::City::CulturalIdentity m_kCulturalIdentity{this};  // 0x6d8
    GameCore::Cache::City::Power m_kPower{this};  // 0x7c0
    GameCore::Cache::AI::CityBuild m_kCityAi{this};  // 0x858
    ::Data::TypedVariantMap m_kProperties;  // 0x910
};


} // namespace GameCore::Cache::City
