#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Instance
namespace GameCore::Cache::City {
class Instance {
public:
    // XP2 declaration 0x27c9ff0
    ~Instance();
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
    std::__1::string GetYieldToolTip(uint eYieldType) const;
    // XP2 declaration 0x271afa0
    std::__1::string GetAmenityAdvice() const;
    // XP2 declaration 0x271b010
    std::__1::string GetHousingAdvice() const;
    // XP2 declaration 0x271b080
    std::__1::string GetLoyaltyAdvice() const;
    // XP2 declaration 0x271b0f0
    std::__1::string GetPowerAdvice() const;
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
    // No separate body
    const GameCore::Cache::City::Trade & GetTrade() const;
    // XP2 declaration 0x280ddc0
    GameCore::Cache::City::CulturalIdentity & EditCulturalIdentity();
    // No separate body
    const GameCore::Cache::City::CulturalIdentity & GetCulturalIdentity() const;
    // XP2 declaration 0x280fac0
    GameCore::Cache::City::Power & EditPower();
    // XP2 declaration 0x2c7a540
    const GameCore::Cache::City::Power & GetPower();
    // XP2 declaration 0x27737e0
    GameCore::Cache::AI::CityBuild & EditCityAi();
    // No separate body
    const GameCore::Cache::AI::CityBuild & GetCityAi() const;
    // No separate body
    Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x2773800
    const Data::TypedVariantMap & GetProperties() const;
private:
    struct Values;
public:
    // XP2 declaration 0x271a7c0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues);
    // XP2 declaration 0x271abb0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData);
    // XP2 declaration 0x271abe0
    static void Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x271aa30
    static void Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues);
protected:
    GameCore::Cache::City::Instance::Values m_kValues;  // offset 0x0
    GameCore::Cache::City::Buildings m_kBuildings;  // offset 0x98
    GameCore::Cache::City::BuildQueue m_kBuildQueue;  // offset 0xd8
    GameCore::Cache::City::Citizens m_kCitizens;  // offset 0x448
    GameCore::Cache::City::Districts m_kDistricts;  // offset 0x4b0
    GameCore::Cache::City::Growth m_kGrowth;  // offset 0x4d8
    GameCore::Cache::City::Culture m_kCulture;  // offset 0x580
    GameCore::Cache::City::Gold m_kGold;  // offset 0x5a0
    GameCore::Cache::City::Religion m_kReligion;  // offset 0x5b0
    GameCore::Cache::City::Trade m_kTrade;  // offset 0x610
    GameCore::Cache::City::CulturalIdentity m_kCulturalIdentity;  // offset 0x6d8
    GameCore::Cache::City::Power m_kPower;  // offset 0x7c0
    GameCore::Cache::AI::CityBuild m_kCityAi;  // offset 0x858
    Data::TypedVariantMap m_kProperties;  // offset 0x910
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Instance::Values
namespace GameCore::Cache::City {
struct Instance::Values {
public:
    // XP2 declaration 0x2718010
    Values();
    // XP2 declaration 0x2718640
    ~Values();
    // XP2 declaration 0x271b2a0
    GameCore::Cache::City::Instance::Values & operator=(const GameCore::Cache::City::Instance::Values &);
    GameCore::City::Reflection::Constants1 m_kConstants;  // offset 0x0
    GameCore::City::Reflection::Variants1 m_kVariants;  // offset 0x18
    GameCore::City::Instance::CityYieldsArray m_axCityYields;  // offset 0x38
    GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingYields;  // offset 0x50
    GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingPotentialYieldsWithoutCityPower;  // offset 0x68
    GameCore::City::Instance::CityBuildingYieldsArray m_aCityBuildingPotentialYieldsWithCityPower;  // offset 0x80
};
}
#endif // XP2 scaffold
