#pragma once

#include "XP2/Types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/City/Instance/BuildingYields.hpp"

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
#include "Data/TypedVariant.hpp"

#include <string>
#include <vector>

namespace Simulation::CityTransfer { struct World; }

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x27c9ff0
class Instance {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x2718010 0x2718640 0x271b2a0
    class Values {
    public:
        GameCore::City::Reflection::Constants1 m_kConstants;  // 0x0
        GameCore::City::Reflection::Variants1 m_kVariants;  // 0x18
        std::vector<::GameAttribute> m_axCityYields;  // 0x38
        std::vector<Simulation::FoundCity::BuildingYieldRow> m_aCityBuildingYields;  // 0x50
        std::vector<Simulation::FoundCity::BuildingYieldRow> m_aCityBuildingPotentialYieldsWithoutCityPower;  // 0x68
        std::vector<Simulation::FoundCity::BuildingYieldRow> m_aCityBuildingPotentialYieldsWithCityPower;  // 0x80
    };

    GameCore::Player::CityID GetComponentID() const;
    GameCore::PlayerTypes GetOwner() const;
    Instance();
    // XP2 declaration 0x271a5f0
    void Initialize(const GameCore::City::Instance * pkCity, bool bInitializeChildObjects);
    // DWARF: static void Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues);
    static void Fill(const GameCore::City::Instance* city, Values& values, const Simulation::CityTransfer::World& transfers);
    // XP2 declaration 0x271a830
    void Update(const GameCore::City::Instance * pkCity, bool bUpdateChildObjects, bool bSyncCheck);
    // DWARF: static void Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues);
    static void Check(const GameCore::City::Instance* city, const Values&, const Simulation::CityTransfer::World& transfers);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab50
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab70
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x271ab90
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    static void Fill(const GameCore::City::Instance* city, GameCore::City::Reflection::Constants1* data);
    static void Fill(const GameCore::City::Instance* city, GameCore::City::Reflection::Variants1* data, bool, const Simulation::CityTransfer::World& transfers);
    // XP2 declaration 0x271ac50
    unsigned int GetDistrictID() const;
    // XP2 declaration 0x271ac90
    GameCore::FixedPoint GetYield(unsigned int eYieldType) const;
    // XP2 declaration 0x271ad10
    GameCore::FixedPoint GetBuildingYield(unsigned int uiBuildingType, unsigned int uiYieldType) const;
    // XP2 declaration 0x271ad90
    // DWARF: const GameCore::City::Instance::BuildingYields * GetBuildingYields(uint uiBuildingType) const;
    const Simulation::FoundCity::BuildingYieldRow * GetBuildingYields(unsigned int uiBuildingType) const;
    // XP2 declaration 0x271adf0
    GameCore::FixedPoint GetBuildingPotentialYield(unsigned int uiBuildingType, unsigned int uiYieldType, bool bWithCityPower) const;
    // XP2 declaration 0x271ae80
    // DWARF: const GameCore::City::Instance::BuildingYields * GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const;
    const Simulation::FoundCity::BuildingYieldRow * GetBuildingPotentialYields(unsigned int uiBuildingType, bool bWithCityPower) const;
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
    Simulation::PlotCoord GetLocation() const;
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
    GameCore::Cache::AI::CityBuild & EditCityAi();
    const char * GetName() const;
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const;
    int GetX() const;
    int GetY() const;
    unsigned int GetID() const;
    GameCore::PlayerTypes GetOriginalOwner() const;
    GameCore::PlayerTypes GetOwnerBeforeOccupation() const;
    int GetPopulation() const;
    bool IsCapital() const;
    bool IsOriginalCapital() const;
    bool IsOccupied() const;
    const GameCore::Cache::City::Districts & GetDistricts() const;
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
