#pragma once

#include <memory>
#include <vector>
#include <EASTL/vector.h>

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::City {

struct DynamicAdjacencyBonus {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::ImprovementTypes m_eImprovementType;
    bool m_bRiver;
    bool m_bAdjacentDistrict;
    int m_iAppeal;
    GameCore::YieldTypes m_eYield;
    int m_iTilesRequired;
    int m_iAmount;
    GameCore::LocalizationString m_szDescription;
    // XP2 declaration 0x289ccd0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct DynamicAdjacencyBonus; }

namespace GameCore::City {

using DynamicBonusList = eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::City {

struct YieldPerTerrainType {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::YieldTypes m_eYieldType;
    GameCore::FixedPoint m_xAmount;
    // XP2 declaration 0x289cd50
    AutoVariableString toString() const;
};

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct HappinessModifiers {
    GameCore::HappinessTypes m_eHappinessType;
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;
    GameCore::YieldTypes m_eYieldType;
    int iYieldAmount;
    int iGreatPersonAmount;
    // XP2 declaration 0x289cdc0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct HappinessModifiers; }

namespace GameCore::City {

using CityHappinessModifiersList = eastl::vector<GameCore::City::HappinessModifiers, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct TerrainModifiers {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ImprovementTypes m_eAdjacentImprovementType;
    GameCore::YieldTypes m_eYieldType;
    int iYieldAmount;
    // XP2 declaration 0x289ce20
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct TerrainModifiers; }

namespace GameCore::City {

using CityTerrainModifiersList = eastl::vector<GameCore::City::TerrainModifiers, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct ImprovementValidTerrain {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::ImprovementTypes m_eImprovementType;
    // XP2 declaration 0x289ce80
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct ImprovementValidTerrain; }

namespace GameCore::City {

using CityImprovementValidTerrainList = eastl::vector<GameCore::City::ImprovementValidTerrain, eastl::allocator>;

} // namespace GameCore::City

class AutoVariableString;

namespace GameCore::City {

struct TerrainClassYieldImprovementModifiers {
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
    // XP2 declaration 0x289cee0
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct TerrainClassYieldImprovementModifiers; }

namespace GameCore::City {

using TerrainClassYieldImprovementModifiersList = eastl::vector<GameCore::City::TerrainClassYieldImprovementModifiers, eastl::allocator>;

} // namespace GameCore::City

namespace Data { class TypedVariantMap; }
namespace Data { class VariantMap; }
class FAutoArchive;
class GameAttribute;
namespace GameCore::AI { class CityBuild; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { struct IInitializationParameters; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::District { class Instance; }
namespace GameCore::Exports { class City; }
namespace GameCore::Player { class Cities; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
class TrackedValue;

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::City { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Instance &);
}

namespace GameCore::City {

class Instance : public GameCore::City::CInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Instance &);
    friend class BuildQueue;
    friend class GameCore::Cache::City::Instance;
    friend class GameCore::Exports::City;
    friend class GameCore::Player::Cities;
public:
    struct BuildingYields;
    using CityYieldsArray = std::vector<GameAttribute, std::allocator<GameAttribute> >;
    using CityBuildingYieldsArray = std::vector<GameCore::City::Instance::BuildingYields, std::allocator<GameCore::City::Instance::BuildingYields> >;
private:
    using YieldArray = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>;
    using CachedYieldsArray = ::Types::Vector<GameCore::CachedValue<FixedPointT<8> >, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct BuildingYields {
        GameCore::BuildingTypes m_eBuildingType;
        GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_axYields;
    };
protected:
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance> m_eOwnerBeforeOccupation;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance> m_eLiberator;
    FAutoVariable<unsigned int, GameCore::City::Instance> m_cityAiId;
    FAutoVariable<int, GameCore::City::Instance> m_iPopulation;
    FAutoVariable<bool, GameCore::City::Instance> m_bCapital;
    FAutoVariable<bool, GameCore::City::Instance> m_bOriginalCapital;
    FAutoVariable<bool, GameCore::City::Instance> m_bTransferring;
    FAutoVariable<GameCore::CityTransferTypes, GameCore::City::Instance> m_eLastTransferType;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance> m_eJustConqueredFrom;
    FAutoVariable<GameCore::PlayerTypes, GameCore::City::Instance> m_eJustRebelledFrom;
    FAutoVariable<int, GameCore::City::Instance> m_iLastBarbarianInvasionTurn;
    FAutoVariable<bool, GameCore::City::Instance> m_bOccupied;
    FAutoVariable<::Types::StaticArray<int, 64>, GameCore::City::Instance> m_iLastWarmongerPenalty;
    FAutoVariable<int, GameCore::City::Instance> m_iProductionUnitChanges;
    FAutoVariable<int, GameCore::City::Instance> m_iProductionBuildingChanges;
    FAutoVariable<int, GameCore::City::Instance> m_iProductionDistrictChanges;
    FAutoVariable<int, GameCore::City::Instance> m_iWonderEnvoy;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldModifiers;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aFollowerYieldModifiers;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldModifiersPerGovernorTitle;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldChanges;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerDistrict;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerUnitComplete;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerBuildingComplete;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerWonderComplete;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldModifierFromFaithCity;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerTerrainClassCities;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aExtraYieldPerPopulation;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aAllowIncomingRegionalStackingCounts;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aProjectYield;
    FAutoVariable<eastl::vector<GameCore::City::HappinessModifiers, eastl::allocator>, GameCore::City::Instance> m_aCityHappinessModifierList;
    FAutoVariable<eastl::vector<GameCore::City::TerrainModifiers, eastl::allocator>, GameCore::City::Instance> m_aCityTerrainModifierList;
    FAutoVariable<eastl::vector<GameCore::City::ImprovementValidTerrain, eastl::allocator>, GameCore::City::Instance> m_aCityImprovementValidTerrainList;
    FAutoVariable<eastl::vector<GameCore::City::TerrainClassYieldImprovementModifiers, eastl::allocator>, GameCore::City::Instance> m_aCityYieldPerTerrainClassCitiesImprovementList;
    FAutoVariable<unsigned int, GameCore::City::Instance> m_uiProjectYieldProjectHash;
    FAutoVariable<int, GameCore::City::Instance> m_iHousingPerDistrict;
    FAutoVariable<eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>, GameCore::City::Instance> m_aDynamicBonuses;
    FAutoVariable<eastl::vector<GameCore::City::YieldPerTerrainType, eastl::allocator>, GameCore::City::Instance> m_aYieldPerTerrainType;
    FAutoVariable<int, GameCore::City::Instance> m_iMaxUnitLevel;
    FAutoVariable<FixedPointT<8>, GameCore::City::Instance> m_xUnitExperienceModifier;
    FAutoVariable<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, GameCore::City::Instance> m_szName;
    FAutoVariable<GameCore::City::Gold, GameCore::City::Instance> m_kGold;
    FAutoVariable<GameCore::City::Growth, GameCore::City::Instance> m_kGrowth;
    FAutoVariable<GameCore::City::Combat, GameCore::City::Instance> m_kCombat;
    FAutoVariable<GameCore::City::Religion, GameCore::City::Instance> m_kReligion;
    FAutoVariable<GameCore::City::Districts, GameCore::City::Instance> m_kDistricts;
    FAutoVariable<GameCore::City::Culture, GameCore::City::Instance> m_kCulture;
    FAutoVariable<GameCore::City::Citizens, GameCore::City::Instance> m_kCitizens;
    FAutoVariable<GameCore::City::Buildings, GameCore::City::Instance> m_kBuildings;
    FAutoVariable<GameCore::City::Resources, GameCore::City::Instance> m_kResources;
    FAutoVariable<GameCore::City::Trade, GameCore::City::Instance> m_kTrade;
    FAutoVariable<GameCore::City::BuildQueue, GameCore::City::Instance> m_kBuildQueue;
    FAutoVariable<unsigned int, GameCore::City::Instance> m_aiController;
    FAutoVariable<int, GameCore::City::Instance> m_iTurnCityFounded;
    FAutoVariable<int, GameCore::City::Instance> m_iAttacksPerTurn;
    FAutoVariable<int, GameCore::City::Instance> m_iGreatPersonPointBonusPercent;
    FAutoVariable<bool, GameCore::City::Instance> m_bSettlerConsumePop;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldPerFlood;
    FAutoVariable<::Types::Vector<GameCore::ImprovementTypes, ::Types::LinearAlloc::Default<1, 0> >, GameCore::City::Instance> m_aAllowedImprovements;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::City::Instance> m_aPopulationChangeOnCreation;
    FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::City::Instance> m_aYieldChangeBonusWithPowerModifier;
    FAutoVariable<int, GameCore::City::Instance> m_iEspionageDefenseBonus;
    FAutoVariable<bool, GameCore::City::Instance> m_bProjectProduction;
    FAutoVariable<int, GameCore::City::Instance> m_iPreventBypassOuterDefenses;
    FAutoVariable<int, GameCore::City::Instance> m_iPreventMeleeAttackOuterDefenses;
    GameCore::City::CulturalIdentity m_kCulturalIdentity;
    FAutoVariable<GameCore::City::Power, GameCore::City::Instance> m_kPower;
    GameCore::City::TurnManager m_kTurnManager;
    GameCore::City::EventManager m_kEventManager;
    GameCore::Message::Handle m_kOnPlayerGaveInfluenceTokenHandle;
    GameCore::Message::Handle m_kOnGreatPersonActivatedHandle;
    GameCore::Message::Handle m_kOnBuildingConstructedHandle;
    GameCore::AI::CityBuild * m_pCityBuildAI;
    GameCore::City::Instance::CachedYieldsArray m_aCachedYields;
private:
    GameEffects::ModifierObjectReference m_ModifierObject;
public:
    // XP2 declaration 0x2892010
    Instance();
    // XP2 declaration 0x2893ac0
    // XP2 declaration 0x2894350
    virtual ~Instance();
    // XP2 declaration 0x2894370
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2894380
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2894390
    virtual void Initialize(const GameCore::City::IInitializationParameters & kParams);
    // XP2 declaration 0x28949a0
    void SetComponentID(GameCore::PlayerTypes eOwner, GameCore::IDType id);
    ::Data::VariantMap & EditAttributes();
    // XP2 declaration 0x2420350
    ::Data::TypedVariantMap & EditDynamicProperties();
    // XP2 declaration 0x2894b30
    virtual const char * GetName() const;
    // XP2 declaration 0x2894b40
    const GameCore::LocalizationString & GetLocalizedName() const;
    // XP2 declaration 0x2894b50
    void SetName(const char * pszName);
    // XP2 declaration 0x2894c30
    void SetLocalizedName(const GameCore::LocalizationString & szName);
    // XP2 declaration 0x2898500
    bool RestoreVisualState();
    // XP2 declaration 0x2898630
    bool RestoreVisibility();
    // XP2 declaration 0x2894940
    bool IsStateLocked() const;
    // XP2 declaration 0x206e2e0
    GameCore::PlayerTypes GetOwnerBeforeOccupation() const;
    // XP2 declaration 0x281a2d0
    void SetOwnerBeforeOccupation(GameCore::PlayerTypes ePreviousOwner);
    // XP2 declaration 0x2713030
    GameCore::PlayerTypes GetLiberator() const;
    // XP2 declaration 0x2820620
    void SetLiberator(GameCore::PlayerTypes eLiberator);
    // XP2 declaration 0x1fe4bc0
    int GetPopulation() const;
    // XP2 declaration 0x2894cf0
    void ChangePopulation(int iChange);
    // XP2 declaration 0x1fe56d0
    bool IsCapital() const;
    // XP2 declaration 0x2894da0
    void SetAsCapital(bool bNewValue);
    // XP2 declaration 0x2002a40
    bool IsOriginalCapital() const;
    // XP2 declaration 0x2894e30
    void SetAsOriginalCapital(bool bNewValue);
    // XP2 declaration 0x2424f70
    GameCore::CityTransferTypes GetLastTransferType() const;
    // XP2 declaration 0x289bd60
    void SetLastTransferType(GameCore::CityTransferTypes eNewValue);
    // XP2 declaration 0x206e2d0
    GameCore::PlayerTypes GetJustConqueredFrom() const;
    // XP2 declaration 0x281a2b0
    void SetJustConqueredFrom(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x206e2f0
    GameCore::PlayerTypes GetJustRebelledFrom() const;
    // XP2 declaration 0x2820600
    void SetJustRebelledFrom(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x2bf0ec0
    int GetLastBarbarianInvasionTurn() const;
    // XP2 declaration 0x2bf0ed0
    void SetLastBarbarianInvasionTurn(int iNewValue);
    // XP2 declaration 0x2894a10
    bool IsOccupied(bool ignoreNoPenalty) const;
    // XP2 declaration 0x2894a50
    void SetOccupied(bool bNewValue);
    // XP2 declaration 0x2ab7860
    int GetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2ab7820
    void SetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer, int iNewValue);
    // XP2 declaration 0x2894ac0
    bool CanBuildUnitsOfDomain(GameCore::DomainTypes domain) const;
    // XP2 declaration 0x242a030
    bool IsTransferring() const;
    // XP2 declaration 0x2894ea0
    GameAttribute CalculateYield(GameCore::YieldTypes eYield, bool bIncludeSteps) const;
    // XP2 declaration 0x2894ee0
    GameAttribute CalculateYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const;
    // XP2 declaration 0x28968f0
    GameAttribute CalculateProductionSpecificYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind, bool bIncludeSteps) const;
    // XP2 declaration 0x2895b60
    TrackedValue CalculateYieldFromBuildings(GameCore::YieldTypes eYield, bool bIncludeSteps) const;
    // XP2 declaration 0x2896100
    TrackedValue CalculateYieldFromDistricts(GameCore::YieldTypes eYield, bool bIncludeSteps) const;
    // XP2 declaration 0x2897020
    GameCore::FixedPoint CalculateYieldFromOwnedBuilding(GameCore::BuildingTypes eBuildingType, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897270
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897370
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionType) const;
    // XP2 declaration 0x2895950
    GameCore::FixedPoint GetYieldFromTiles(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28973c0
    GameCore::FixedPoint GetYieldFromBuildings(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2895f50
    GameCore::FixedPoint GetYieldFromPopulation(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897410
    GameCore::FixedPoint GetYieldFromDistricts(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2896290
    GameCore::FixedPoint GetYieldFromOutgoingTradeRoutes(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28962e0
    GameCore::FixedPoint GetYieldFromIncomingTradeRoutes(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2896330
    GameCore::FixedPoint GetYieldFromMajorTradePartners(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897460
    void SetYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x28974c0
    void ChangeYieldModifier(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x21d5240
    int GetYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897520
    void SetFollowerYieldModifier(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x2897580
    void ChangeFollowerYieldModifier(GameCore::YieldTypes eYield, int iDelta);
    int GetFollowerYieldModifier(GameCore::YieldTypes) const;
    // XP2 declaration 0x28975e0
    void SetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2897650
    void ChangeYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield, GameCore::FixedPoint xDelta);
    // XP2 declaration 0x289c200
    GameCore::FixedPoint GetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x28976c0
    void SetYieldChange(GameCore::YieldTypes eYield, int iValue);
    // XP2 declaration 0x2897720
    void ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta);
    int GetYieldChange(GameCore::YieldTypes);
    // XP2 declaration 0x2420320
    void ChangeUnitProductionBonus(int iValue);
    // XP2 declaration 0x289c260
    int GetUnitProductionBonus() const;
    // XP2 declaration 0x24202c0
    void ChangeBuildingProductionBonus(int iValue);
    // XP2 declaration 0x289c2c0
    int GetBuildingProductionBonus() const;
    // XP2 declaration 0x24202f0
    void ChangeDistrictProductionBonus(int iValue);
    // XP2 declaration 0x289c290
    int GetDistrictProductionBonus() const;
    void SetHousingPerDistrict(int);
    // XP2 declaration 0x2428590
    void ChangeHousingPerDistrict(int iDelta);
    // XP2 declaration 0x288c6c0
    int GetHousingPerDistrict() const;
    void SetYieldPerDistrict(GameCore::YieldTypes, int);
    // XP2 declaration 0x2420810
    void ChangeYieldPerDistrict(GameCore::YieldTypes eYield, int iDelta);
    int GetYieldPerDistrict(GameCore::YieldTypes);
    void SetExtraYieldPerPopulation(GameCore::YieldTypes, GameCore::FixedPoint);
    // XP2 declaration 0x2428740
    void ChangeExtraYieldPerPopulation(GameCore::YieldTypes eYield, GameCore::FixedPoint iDelta);
    // XP2 declaration 0x289c490
    GameCore::FixedPoint GetExtraYieldPerPopulation(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2898800
    void ChangeAllowIncomingRegionalStackingCount(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x2896ff0
    bool IsAllowIncomingRegionalStacking(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2898840
    void AddDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString);
    // XP2 declaration 0x2898910
    void RemoveDynamicAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::TerrainTypes eTerrain, GameCore::FeatureTypes eFeature, bool bIsRiver, int iAppeal, bool bAdjacentDistrict, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2898a90
    void AddImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, int iTilesRequired, int iValue, GameCore::LocalizationString szString);
    // XP2 declaration 0x2898b50
    void RemoveImprovementAdjacencyBonus(GameCore::DistrictTypes eDistrict, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2898c80
    GameCore::City::DynamicBonusList GetDynamicAdjacencyBonuses(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2898d10
    void AddYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2898d70
    void RemoveYieldPerTerrainType(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x28963f0
    int CalculateYieldPerTerrainType(GameCore::YieldTypes eYield) const;
    int GetMaxUnitLevel() const;
    // XP2 declaration 0x2422c30
    void ChangeMaxUnitLevel(int iDelta);
    GameCore::FixedPoint GetUnitExperienceModifier() const;
    void ChangeUnitExperienceModifier(GameCore::FixedPoint);
    // XP2 declaration 0x2423b00
    void ChangeWonderGrantEnvoys(int iDelta);
    // XP2 declaration 0x2bd7b60
    int GetWonderGrantEnvoys() const;
    // XP2 declaration 0x2423bc0
    void ChangeYieldPerUnitComplete(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x285fe40
    int GetYieldPerUnitComplete(GameCore::YieldTypes eYield);
    // XP2 declaration 0x2423b50
    void ChangeYieldPerBuildingComplete(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x2860280
    int GetYieldPerBuildingComplete(GameCore::YieldTypes eYield);
    // XP2 declaration 0x2423b80
    void ChangeYieldPerWonderComplete(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x2860260
    int GetYieldPerWonderComplete(GameCore::YieldTypes eYield);
    // XP2 declaration 0x24207d0
    void ChangeYieldModifierFromFaithCity(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x26adbc0
    int GetYieldModifierFromFaithCity(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x24284d0
    void ChangeAttacksPerTurn(int iDelta);
    // XP2 declaration 0x291cc00
    int GetAttacksPerTurn() const;
    // XP2 declaration 0x2428560
    void ChangeGreatPersonPointBonusPercent(int iDelta);
    // XP2 declaration 0x2b146b0
    int GetGreatPersonPointBonusPercent() const;
    // XP2 declaration 0x24286e0
    void SetSettlerConsumePop(bool bConsume);
    // XP2 declaration 0x28214a0
    bool GetSettlerConsumePop() const;
    // XP2 declaration 0x242b550
    void ChangeYieldPerFlood(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x2bf6b70
    int GetYieldPerFlood(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2420490
    void ChangeEspionageDefenseBonus(int iDelta);
    // XP2 declaration 0x2bea3e0
    int GetEspionageDefenseBonus() const;
    // XP2 declaration 0x2898eb0
    void AddCityAllowedImprovement(GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2898ed0
    void RemoveCityAllowedImprovement(GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2898fb0
    bool GetCityAllowedImprovement(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x28c9010
    void SetProjectProduction(bool bChange);
    // XP2 declaration 0x2d8f8e0
    bool GetProjectProduction();
    // XP2 declaration 0x242b3b0
    void ChangePopulationUnitCreated(int iDelta, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2705c90
    int GetPopulationUnitCreated(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x242b590
    void ChangeYieldPerTerrainClassCities(GameCore::YieldTypes eYield, int iDelta);
    int GetYieldPerTerrainClassCities(GameCore::YieldTypes) const;
    // XP2 declaration 0x2898350
    void AddYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta);
    // XP2 declaration 0x2898390
    void RemoveYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, int iDelta);
    // XP2 declaration 0x2898490
    int GetYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x28981d0
    void AddCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x2898200
    void RemoveCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain);
    // XP2 declaration 0x28982f0
    bool HasCityValidTerrainImprovement(GameCore::ImprovementTypes eImprovement, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x242b510
    void ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x289c340
    int GetYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x242b3f0
    void SetPreventBypassOuterDefenses();
    // XP2 declaration 0x242b410
    void RemovePreventBypassOuterDefenses();
    // XP2 declaration 0x26f92d0
    bool GetPreventBypassOuterDefenses() const;
    // XP2 declaration 0x242b440
    void SetPreventMeleeAttackOuterDefenses();
    // XP2 declaration 0x242b460
    void RemovePreventMeleeAttackOuterDefenses();
    // XP2 declaration 0x26f92e0
    bool GetPreventMeleeAttackOuterDefenses() const;
    // XP2 declaration 0x24200c0
    GameCore::City::Districts & EditDistricts();
    // XP2 declaration 0x1fe24a0
    const GameCore::City::Districts & GetDistricts() const;
    // XP2 declaration 0x2898710
    const GameCore::District::Instance & GetDistrict() const;
    // XP2 declaration 0x2898730
    GameCore::District::Instance & EditDistrict();
    // XP2 declaration 0x2898760
    bool HasDistrict() const;
    // XP2 declaration 0x2819910
    GameCore::City::Citizens & EditCitizens();
    // XP2 declaration 0x1fe4bd0
    const GameCore::City::Citizens & GetCitizens() const;
    // XP2 declaration 0x241f8b0
    GameCore::City::Culture & EditCulture();
    // XP2 declaration 0x20de150
    const GameCore::City::Culture & GetCulture() const;
    // XP2 declaration 0x241fea0
    GameCore::City::Gold & EditGold();
    // XP2 declaration 0x200de00
    const GameCore::City::Gold & GetGold() const;
    // XP2 declaration 0x241f9a0
    GameCore::City::Growth & EditGrowth();
    // XP2 declaration 0x1fe4ba0
    const GameCore::City::Growth & GetGrowth() const;
    // XP2 declaration 0x1fe4890
    GameCore::City::BuildQueue & EditBuildQueue();
    // XP2 declaration 0x1fcd0d0
    const GameCore::City::BuildQueue & GetBuildQueue() const;
    // XP2 declaration 0x241ff00
    GameCore::City::Buildings & EditBuildings();
    // XP2 declaration 0x1fe26d0
    const GameCore::City::Buildings & GetBuildings() const;
    // XP2 declaration 0x241f750
    GameCore::City::Combat & EditCombat();
    // XP2 declaration 0x21d52f0
    const GameCore::City::Combat & GetCombat() const;
    // XP2 declaration 0x2420430
    GameCore::City::Religion & EditReligion();
    // XP2 declaration 0x2002a70
    const GameCore::City::Religion & GetReligion() const;
    // XP2 declaration 0x24222e0
    GameCore::City::Resources & EditResources();
    // XP2 declaration 0x2002be0
    const GameCore::City::Resources & GetResources() const;
    // XP2 declaration 0x2420510
    GameCore::City::Trade & EditTrade();
    // XP2 declaration 0x20e0360
    const GameCore::City::Trade & GetTrade() const;
    // XP2 declaration 0x1fe5be0
    const GameCore::City::CulturalIdentity & GetCulturalIdentity() const;
    // XP2 declaration 0x2428490
    GameCore::City::CulturalIdentity & EditCulturalIdentity();
    // XP2 declaration 0x1fe5080
    const GameCore::City::Power & GetPower() const;
    // XP2 declaration 0x242b310
    GameCore::City::Power & EditPower();
    const GameCore::City::TurnManager & GetTurnManager();
    // XP2 declaration 0x28bdee0
    GameCore::City::TurnManager & EditTurnManager();
    // XP2 declaration 0x2897780
    void GetCityYields(GameCore::City::Instance::CityYieldsArray & yields) const;
    // XP2 declaration 0x2897840
    void GetCityBuildingYields(GameCore::City::Instance::CityBuildingYieldsArray & rOut) const;
    // XP2 declaration 0x28979d0
    void GetCityBuildingPotentialYields(GameCore::City::Instance::CityBuildingYieldsArray & rOut, bool bWithCityPower) const;
    // XP2 declaration 0x2897cf0
    void AddCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange);
    // XP2 declaration 0x2897d40
    void RemoveCityHappinessModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eGreatPersonClass, int iYieldChange, int iGreatPersonChange);
    // XP2 declaration 0x2897e70
    GameCore::FixedPoint GetCityHappinessYieldModifier(GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2897f00
    GameCore::FixedPoint GetCityHappinessGreatPersonModifier(GameCore::HappinessTypes eHappiness, GameCore::GreatPersonClassTypes eGreatPerson) const;
    // XP2 declaration 0x21274c0
    GameCore::AI::CityBuild & EditCityBuildAI();
    // XP2 declaration 0x1fcd170
    const GameCore::AI::CityBuild & GetCityBuildAI() const;
    // XP2 declaration 0x2717930
    bool HasCityBuildAI() const;
    // XP2 declaration 0x1fe4b70
    void SetCityBuildAI(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x20214b0
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x20216e0
    void SetAiController(GameCore::IDType controller);
    // XP2 declaration 0x28bcfb0
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2898780
    void PostAutoArchiveCreate();
    // XP2 declaration 0x2899050
    bool GetManagedPlots(GameCore::City::Commands::ResultsType * pkResults) const;
    // XP2 declaration 0x1fe5950
    int GetTurnCityFounded() const;
    // XP2 declaration 0x289bd90
    void SetTurnCityFounded(int iNewTurn);
    // XP2 declaration 0x28992e0
    bool IsCityState() const;
    // XP2 declaration 0x2897f90
    void AddCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange);
    // XP2 declaration 0x2897fd0
    void RemoveCityTerrainModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield, int iYieldChange);
    // XP2 declaration 0x28980d0
    GameCore::FixedPoint GetCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::ImprovementTypes eAdjacentImprovement, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2898170
    bool HasCityTerrainAdjacentImprovementModifier(GameCore::TerrainTypes eTerrain, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2899300
    GameEffects::ModifierObjectReference GetModifierObject() const;
    // XP2 declaration 0x2894300
    void SetModifierObject(GameEffects::ModifierObjectReference o) const;
protected:
    // XP2 declaration 0x28939b0
    void SubscribeToSignals();
    // XP2 declaration 0x28942c0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2894950
    void OnGameStateLocked(bool bState);
    // XP2 declaration 0x2891fc0
    void ResetCache();
    // XP2 declaration 0x28965a0
    void AddProductionSpecificYield(GameAttribute & attr, GameCore::YieldTypes eYield, GameCore::City::ProductionKind eProductionKind) const;
};

} // namespace GameCore::City

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString DynamicAdjacencyBonus::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTerrainType=%i, m_eFeatureType=%i , m_bAdjacentDistrict=%i, m_eYield=%i , m_iTilesRequired=%i , m_iAmount=%i",
        m_eDistrict, m_eTerrainType, m_eFeatureType, m_bAdjacentDistrict, m_eYield,
        m_iTilesRequired, m_iAmount);
    return text;
}
}

namespace GameCore::City {
inline AutoVariableString YieldPerTerrainType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eYieldType=%i , m_xAmount=%i",
        m_eTerrainType, m_eYieldType, m_xAmount.AsInt());
    return text;
}
}

namespace GameCore::City {
inline AutoVariableString HappinessModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eHappinessType=%i, m_eGreatPersonClassType=%i, m_eYieldType=%i, iYieldAmount=%i, iGreatPersondAmount=%i",
        m_eHappinessType, m_eGreatPersonClassType, m_eYieldType, iYieldAmount,
        iGreatPersonAmount);
    return text;
}
}

namespace GameCore {
inline AutoVariableString City::TerrainModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eAdjacentImprovementType=%i, m_eYieldType=%i, m_eYieldType=%i, iYieldAmount=%i",
        m_eTerrainType, m_eAdjacentImprovementType, m_eYieldType, iYieldAmount);
    return text;
}
}

namespace GameCore::City {
inline AutoVariableString ImprovementValidTerrain::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eTerrainType=%i, m_eImprovementType=%i", m_eTerrainType, m_eImprovementType);
    return text;
}
}

namespace GameCore::City {
inline AutoVariableString TerrainClassYieldImprovementModifiers::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eImprovementType=%i, m_eYieldType=%i, m_iAmount=%i",
        m_eImprovementType, m_eYieldType, m_iAmount);
    return text;
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x28bdee0
inline GameCore::City::TurnManager & Instance::EditTurnManager() {
    return m_kTurnManager;
}

// Linux XP2 RVA 0x1fe5be0
inline const GameCore::City::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x1fe4890
inline BuildQueue& Instance::EditBuildQueue() {
    return m_kBuildQueue.edit();
}

// Linux XP2 RVA 0x241f750
inline Combat& Instance::EditCombat() {
    return m_kCombat.edit();
}

// Linux XP2 RVA 0x241f8b0
inline Culture& Instance::EditCulture() {
    return m_kCulture.edit();
}

// Linux XP2 RVA 0x241f9a0
inline Growth& Instance::EditGrowth() {
    return m_kGrowth.edit();
}

// Linux XP2 RVA 0x241fea0
inline Gold& Instance::EditGold() {
    return m_kGold.edit();
}

// Linux XP2 RVA 0x241ff00
inline Buildings& Instance::EditBuildings() {
    return m_kBuildings.edit();
}

// Linux XP2 RVA 0x24200c0
inline Districts& Instance::EditDistricts() {
    return m_kDistricts.edit();
}

// Linux XP2 RVA 0x2420350
inline Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2420430
inline Religion& Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2420510
inline Trade& Instance::EditTrade() { return m_kTrade.edit(); }

// Linux XP2 RVA 0x24222e0
inline Resources& Instance::EditResources() {
    return m_kResources.edit();
}

// Linux XP2 RVA 0x242b310
inline Power& Instance::EditPower() {
    return m_kPower.edit();
}

// Linux XP2 RVA 0x2819910
inline Citizens& Instance::EditCitizens() {
    return m_kCitizens.edit();
}

// Linux XP2 RVA 0x1fcd170
inline const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    return *m_pCityBuildAI;
}

// Linux XP2 RVA 0x2428490
inline GameCore::City::CulturalIdentity & Instance::EditCulturalIdentity() {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x1fe26d0
inline const Buildings & Instance::GetBuildings() const {
    return m_kBuildings.get();
}

// Linux XP2 RVA 0x2002a70
inline const Religion & Instance::GetReligion() const {
    return m_kReligion.get();
}

// Linux XP2 RVA 0x2002be0
inline const Resources & Instance::GetResources() const {
    return m_kResources.get();
}

// Linux XP2 RVA 0x2713030
inline GameCore::PlayerTypes Instance::GetLiberator() const {
    return m_eLiberator.get();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x1fe4bc0
inline int GameCore::City::Instance::GetPopulation() const {
    return m_iPopulation.get();
}

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::City {
inline const GameCore::City::Citizens & Instance::GetCitizens() const {
    return m_kCitizens.get();
}
}
namespace GameCore::City {
inline GameCore::AI::CityBuild & Instance::EditCityBuildAI() {
    return *m_pCityBuildAI;
}
}
namespace GameCore::City {
inline bool Instance::HasCityBuildAI() const {
    return m_pCityBuildAI != nullptr;
}
}
namespace GameCore::City {
inline bool Instance::IsCapital() const {
    return m_bCapital.get();
}
}
namespace GameCore::City {
inline int Instance::GetLastBarbarianInvasionTurn() const {
    return m_iLastBarbarianInvasionTurn.get();
}
}
namespace GameCore::City {
inline void Instance::SetLastBarbarianInvasionTurn(int iNewValue) {
    m_iLastBarbarianInvasionTurn = iNewValue;
}
}
namespace GameCore::City {
inline int Instance::GetYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiers.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeUnitProductionBonus(int iValue) {
    m_iProductionUnitChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeBuildingProductionBonus(int iValue) {
    m_iProductionBuildingChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeDistrictProductionBonus(int iValue) {
    m_iProductionDistrictChanges.edit() += iValue;
}
}
namespace GameCore::City {
inline void Instance::ChangeHousingPerDistrict(int iDelta) {
    m_iHousingPerDistrict.edit() += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetHousingPerDistrict() const {
    return m_iHousingPerDistrict.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerDistrict(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerDistrict.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeExtraYieldPerPopulation(GameCore::YieldTypes eYield, GameCore::FixedPoint iDelta) {
    m_aExtraYieldPerPopulation.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeMaxUnitLevel(int iDelta) {
    m_iMaxUnitLevel += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeWonderGrantEnvoys(int iDelta) {
    m_iWonderEnvoy += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetWonderGrantEnvoys() const {
    return m_iWonderEnvoy.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerUnitComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerUnitComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerUnitComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerUnitComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerBuildingComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerBuildingComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerBuildingComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerBuildingComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerWonderComplete(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerWonderComplete.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerWonderComplete(GameCore::YieldTypes eYield) {
    return m_aYieldPerWonderComplete.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldModifierFromFaithCity(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldModifierFromFaithCity.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldModifierFromFaithCity(GameCore::YieldTypes eYield) const {
    return m_aYieldModifierFromFaithCity.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeAttacksPerTurn(int iDelta) {
    m_iAttacksPerTurn += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetAttacksPerTurn() const {
    return m_iAttacksPerTurn.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeGreatPersonPointBonusPercent(int iDelta) {
    m_iGreatPersonPointBonusPercent += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetGreatPersonPointBonusPercent() const {
    return m_iGreatPersonPointBonusPercent.get();
}
}
namespace GameCore::City {
inline void Instance::SetSettlerConsumePop(bool bConsume) {
    m_bSettlerConsumePop = bConsume;
}
}
namespace GameCore::City {
inline bool Instance::GetSettlerConsumePop() const {
    return m_bSettlerConsumePop.get();
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerFlood(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerFlood.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldPerFlood(GameCore::YieldTypes eYield) const {
    return m_aYieldPerFlood.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::ChangeEspionageDefenseBonus(int iDelta) {
    m_iEspionageDefenseBonus += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetEspionageDefenseBonus() const {
    return m_iEspionageDefenseBonus.get();
}
}
namespace GameCore::City {
inline void Instance::ChangePopulationUnitCreated(int iDelta, GameCore::UnitTypes eUnit) {
    m_aPopulationChangeOnCreation.edit()[int(eUnit)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldPerTerrainClassCities(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldPerTerrainClassCities.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline void Instance::ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield, int iDelta) {
    m_aYieldChangeBonusWithPowerModifier.edit()[int(eYield)] += iDelta;
}
}
namespace GameCore::City {
inline int Instance::GetYieldChangesBonusWithPowerModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldChangeBonusWithPowerModifier.get()[int(eYield)];
}
}
namespace GameCore::City {
inline void Instance::SetPreventBypassOuterDefenses() {
    ++m_iPreventBypassOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::RemovePreventBypassOuterDefenses() {
    --m_iPreventBypassOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::SetPreventMeleeAttackOuterDefenses() {
    ++m_iPreventMeleeAttackOuterDefenses.edit();
}
}
namespace GameCore::City {
inline void Instance::RemovePreventMeleeAttackOuterDefenses() {
    --m_iPreventMeleeAttackOuterDefenses.edit();
}
}
namespace GameCore::City {
inline const GameCore::City::Districts & Instance::GetDistricts() const {
    return m_kDistricts.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Culture & Instance::GetCulture() const {
    return m_kCulture.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Gold & Instance::GetGold() const {
    return m_kGold.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Growth & Instance::GetGrowth() const {
    return m_kGrowth.get();
}
}
namespace GameCore::City {
inline const GameCore::City::BuildQueue & Instance::GetBuildQueue() const {
    return m_kBuildQueue.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Combat & Instance::GetCombat() const {
    return m_kCombat.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Trade & Instance::GetTrade() const {
    return m_kTrade.get();
}
}
namespace GameCore::City {
inline const GameCore::City::Power & Instance::GetPower() const {
    return m_kPower.get();
}
}
namespace GameCore::City {
inline void Instance::SetCityBuildAI(GameCore::AI::CityBuild * ai) {
    m_pCityBuildAI = ai;
}
}
namespace GameCore::City {
inline GameCore::IDType Instance::GetAiController() const {
    return m_aiController.get();
}
}
namespace GameCore::City {
inline void Instance::SetAiController(GameCore::IDType controller) {
    m_aiController = controller;
}
}
namespace GameCore::City {
inline FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}
}
inline GameCore::PlayerTypes GameCore::City::Instance::GetOwnerBeforeOccupation() const { return m_eOwnerBeforeOccupation.get(); }
inline bool GameCore::City::Instance::IsOriginalCapital() const { return m_bOriginalCapital.get(); }
inline GameCore::CityTransferTypes GameCore::City::Instance::GetLastTransferType() const { return m_eLastTransferType.get(); }
inline GameCore::PlayerTypes GameCore::City::Instance::GetJustConqueredFrom() const { return m_eJustConqueredFrom.get(); }
inline GameCore::PlayerTypes GameCore::City::Instance::GetJustRebelledFrom() const { return m_eJustRebelledFrom.get(); }
inline bool GameCore::City::Instance::IsTransferring() const { return m_bTransferring.get(); }
inline bool GameCore::City::Instance::GetProjectProduction() { return m_bProjectProduction.get(); }
namespace GameCore::City {
inline int Instance::GetPopulationUnitCreated(GameCore::UnitTypes eUnit) const {
    return m_aPopulationChangeOnCreation.get()[int(eUnit)];
}
}
namespace GameCore::City {
inline void Instance::SetJustConqueredFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustConqueredFrom = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetOwnerBeforeOccupation(GameCore::PlayerTypes ePreviousOwner) {
    m_eOwnerBeforeOccupation = ePreviousOwner;
}
}
namespace GameCore::City {
inline void Instance::SetJustRebelledFrom(GameCore::PlayerTypes eNewValue) {
    m_eJustRebelledFrom = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetLiberator(GameCore::PlayerTypes eLiberator) {
    m_eLiberator = eLiberator;
}
}
namespace GameCore::City {
inline void Instance::SetLastTransferType(GameCore::CityTransferTypes eNewValue) {
    m_eLastTransferType = eNewValue;
}
}
namespace GameCore::City {
inline void Instance::SetProjectProduction(bool bChange) {
    m_bProjectProduction = bChange;
}
}
namespace GameCore::City {
inline void Instance::SetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_iLastWarmongerPenalty.edit()[int(ePlayer)] = iNewValue;
}
}
namespace GameCore::City {
inline int Instance::GetLastWarmongerPenalty(GameCore::PlayerTypes ePlayer) const {
    return m_iLastWarmongerPenalty.get()[int(ePlayer)];
}
}
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::City {
inline GameCore::FixedPoint Instance::GetExtraYieldPerPopulation(GameCore::YieldTypes eYield) const {
    return m_aExtraYieldPerPopulation.get()[int(eYield)];
}
}

namespace GameCore::City {
inline int Instance::GetUnitProductionBonus() const {
    return m_iProductionUnitChanges.get();
}
}
namespace GameCore::City {
inline int Instance::GetBuildingProductionBonus() const {
    return m_iProductionBuildingChanges.get();
}
}
namespace GameCore::City {
inline int Instance::GetDistrictProductionBonus() const {
    return m_iProductionDistrictChanges.get();
}
}

namespace GameCore::City {
inline void Instance::SetTurnCityFounded(int iNewTurn) {
    m_iTurnCityFounded = iNewTurn;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint Instance::GetYieldModifierPerGovernorTitle(GameCore::YieldTypes eYield) const {
    return m_aYieldModifiersPerGovernorTitle.get()[int(eYield)];
}
}

// Linux XP2 RVA 0x26f92d0
inline bool GameCore::City::Instance::GetPreventBypassOuterDefenses() const {
    return m_iPreventBypassOuterDefenses.get() > 0;
}

// Linux XP2 RVA 0x26f92e0
inline bool GameCore::City::Instance::GetPreventMeleeAttackOuterDefenses() const {
    return m_iPreventMeleeAttackOuterDefenses.get() > 0;
}

namespace GameCore::City {

// Linux XP2 RVA 0x1fe5950
inline int Instance::GetTurnCityFounded() const { return m_iTurnCityFounded.get(); }

} // namespace GameCore::City

namespace GameCore::City { class Buildings; }

namespace GameCore::City {

// XP2 declaration 0x2896bb0
GameCore::FixedPoint ApplyYieldModifiers(GameCore::FixedPoint xBuildingYield, GameCore::YieldTypes eYield, GameCore::BuildingTypes eBuildingType, const GameCore::City::Buildings & rCityBuildings);
// XP2 declaration 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(const GameCore::Definition::BuildingReference & pkBuildingType, GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield);

} // namespace GameCore::City
