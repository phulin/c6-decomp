#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/CInstance.hpp"

namespace xp2::GameCore::City {

class Instance : public GameCore::City::CInstance {
public:
    class BuildingYields;
    // XP2 declaration 0x1fcd170
    const GameCore::AI::CityBuild & GetCityBuildAI() const;
    // XP2 declaration 0x1fe4b70
    void SetCityBuildAI(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x20214b0
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x21274c0
    GameCore::AI::CityBuild & EditCityBuildAI();
    // XP2 declaration 0x21d5240
    int GetYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2422c30
    void ChangeMaxUnitLevel(int iDelta);
    // XP2 declaration 0x2717930
    bool HasCityBuildAI() const;
    // XP2 declaration 0x2894350
    virtual ~Instance();
    // XP2 declaration 0x2894370
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2894380
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2894b30
    virtual const char * GetName() const;
    // XP2 declaration 0x2894b40
    const GameCore::LocalizationString & GetLocalizedName() const;
    // XP2 declaration 0x2894c30
    void SetLocalizedName(const GameCore::LocalizationString & szName);
    // XP2 declaration 0x2897460
    void SetYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x2897520
    void SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x28975e0
    void SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x28976c0
    void SetYieldChange(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x2898500
    bool RestoreVisualState();
    // XP2 declaration 0x2898630
    bool RestoreVisibility();
    // XP2 declaration 0x2898780
    void PostAutoArchiveCreate();
    // XP2 declaration 0x28bcfb0
    // DWARF: FAutoArchive & GetAutoArchive();
    xp2::Type<"FAutoArchive"> & GetAutoArchive();
private:
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance>"> m_eOwnerBeforeOccupation;  // 0x218
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance>"> m_eLiberator;  // 0x230
    xp2::Type<"FAutoVariable<unsigned int, GameCore::City::Instance>"> m_cityAiId;  // 0x248
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iPopulation;  // 0x260
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bCapital;  // 0x278
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bOriginalCapital;  // 0x290
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bTransferring;  // 0x2a8
    xp2::Type<"FAutoVariable<GameCore::CityTransferTypes, GameCore::City::Instance>"> m_eLastTransferType;  // 0x2c0
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance>"> m_eJustConqueredFrom;  // 0x2d8
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance>"> m_eJustRebelledFrom;  // 0x2f0
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iLastBarbarianInvasionTurn;  // 0x308
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bOccupied;  // 0x320
    xp2::Type<"FAutoVariable<Types::StaticArray<int, 64>, GameCore::City::Instance>"> m_iLastWarmongerPenalty;  // 0x338
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iProductionUnitChanges;  // 0x448
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iProductionBuildingChanges;  // 0x460
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iProductionDistrictChanges;  // 0x478
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iWonderEnvoy;  // 0x490
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldModifiers;  // 0x4a8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aFollowerYieldModifiers;  // 0x4d8
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldModifiersPerGovernorTitle;  // 0x508
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldChanges;  // 0x538
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerDistrict;  // 0x568
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerUnitComplete;  // 0x598
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerBuildingComplete;  // 0x5c8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerWonderComplete;  // 0x5f8
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldModifierFromFaithCity;  // 0x628
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerTerrainClassCities;  // 0x658
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aExtraYieldPerPopulation;  // 0x688
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aAllowIncomingRegionalStackingCounts;  // 0x6b8
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aProjectYield;  // 0x6e8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::HappinessModifiers, eastl::allocator>, GameCore::City::Instance>"> m_aCityHappinessModifierList;  // 0x718
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::TerrainModifiers, eastl::allocator>, GameCore::City::Instance>"> m_aCityTerrainModifierList;  // 0x748
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::ImprovementValidTerrain, eastl::allocator>, GameCore::City::Instance>"> m_aCityImprovementValidTerrainList;  // 0x778
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::TerrainClassYieldImprovementModifiers, eastl::allocator>, GameCore::City::Instance>"> m_aCityYieldPerTerrainClassCitiesImprovementList;  // 0x7a8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::City::Instance>"> m_uiProjectYieldProjectHash;  // 0x7d8
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iHousingPerDistrict;  // 0x7f0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>, GameCore::City::Instance>"> m_aDynamicBonuses;  // 0x808
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::City::YieldPerTerrainType, eastl::allocator>, GameCore::City::Instance>"> m_aYieldPerTerrainType;  // 0x838
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iMaxUnitLevel;  // 0x868
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::City::Instance>"> m_xUnitExperienceModifier;  // 0x880
    xp2::Type<"FAutoVariable<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::City::Instance>"> m_szName;  // 0x898
    xp2::Type<"FAutoVariable<GameCore::City::Gold, GameCore::City::Instance>"> m_kGold;  // 0x8b0
    xp2::Type<"FAutoVariable<GameCore::City::Growth, GameCore::City::Instance>"> m_kGrowth;  // 0x968
    xp2::Type<"FAutoVariable<GameCore::City::Combat, GameCore::City::Instance>"> m_kCombat;  // 0xa18
    xp2::Type<"FAutoVariable<GameCore::City::Religion, GameCore::City::Instance>"> m_kReligion;  // 0xa58
    xp2::Type<"FAutoVariable<GameCore::City::Districts, GameCore::City::Instance>"> m_kDistricts;  // 0xb50
    xp2::Type<"FAutoVariable<GameCore::City::Culture, GameCore::City::Instance>"> m_kCulture;  // 0xb88
    xp2::Type<"FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance>"> m_kCitizens;  // 0xc20
    xp2::Type<"FAutoVariable<GameCore::City::Buildings, GameCore::City::Instance>"> m_kBuildings;  // 0xca8
    xp2::Type<"FAutoVariable<GameCore::City::Resources, GameCore::City::Instance>"> m_kResources;  // 0xde8
    xp2::Type<"FAutoVariable<GameCore::City::Trade, GameCore::City::Instance>"> m_kTrade;  // 0xe80
    xp2::Type<"FAutoVariable<GameCore::City::BuildQueue, GameCore::City::Instance>"> m_kBuildQueue;  // 0x10c8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::City::Instance>"> m_aiController;  // 0x14b0
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iTurnCityFounded;  // 0x14c8
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iAttacksPerTurn;  // 0x14e0
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iGreatPersonPointBonusPercent;  // 0x14f8
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bSettlerConsumePop;  // 0x1510
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldPerFlood;  // 0x1528
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::City::Instance>"> m_aAllowedImprovements;  // 0x1558
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::City::Instance>"> m_aPopulationChangeOnCreation;  // 0x1580
    xp2::Type<"FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance>"> m_aYieldChangeBonusWithPowerModifier;  // 0x15a8
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iEspionageDefenseBonus;  // 0x15d8
    xp2::Type<"FAutoVariable<bool, GameCore::City::Instance>"> m_bProjectProduction;  // 0x15f0
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iPreventBypassOuterDefenses;  // 0x1608
    xp2::Type<"FAutoVariable<int, GameCore::City::Instance>"> m_iPreventMeleeAttackOuterDefenses;  // 0x1620
    xp2::Type<"GameCore::City::CulturalIdentity"> m_kCulturalIdentity;  // 0x1638
    xp2::Type<"FAutoVariable<GameCore::City::Power, GameCore::City::Instance>"> m_kPower;  // 0x1848
    xp2::Type<"GameCore::City::TurnManager"> m_kTurnManager;  // 0x1908
    xp2::Type<"GameCore::City::EventManager"> m_kEventManager;  // 0x1910
    xp2::Type<"GameCore::Message::Handle"> m_kOnPlayerGaveInfluenceTokenHandle;  // 0x1928
    xp2::Type<"GameCore::Message::Handle"> m_kOnGreatPersonActivatedHandle;  // 0x1938
    xp2::Type<"GameCore::Message::Handle"> m_kOnBuildingConstructedHandle;  // 0x1948
    GameCore::AI::CityBuild * m_pCityBuildAI;  // 0x1958
    xp2::Type<"GameCore::City::Instance::CachedYieldsArray"> m_aCachedYields;  // 0x1960
    GameEffects::ModifierObjectReference m_ModifierObject;  // 0x1978
};

class Instance::BuildingYields {
public:
    // XP2 declaration 0x2718770
    ~BuildingYields();
    // XP2 declaration 0x271bc90
    Instance::BuildingYields & operator=(const Instance::BuildingYields &);
    // XP2 declaration 0x271bcb0
    BuildingYields(const Instance::BuildingYields &);
    // XP2 declaration 0x28b8980
    BuildingYields();
private:
    GameCore::BuildingTypes m_eBuildingType;  // 0x0
    xp2::Type<"GameCore::YieldIndexList<GameCore::FixedPoint>"> m_axYields;  // 0x8
};

} // namespace xp2::GameCore::City
