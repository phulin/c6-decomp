#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Economic {

enum InstanceKind { ECONOMIC = -489328652, };

} // namespace GameCore::Rules::Economic

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Economic_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Economic {

class Instance : public GameCore::Rules::Economic::Shared::Instance, public GameCore::Rules::IInstance {
public:
    static const int FAVOR_CONSTANT = 5;
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2be2e10
    Instance();
    // XP2 declaration 0x2be2de0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2be2e00
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2be5c90
    virtual uint GetID() const;
    // XP2 declaration 0x2be2e50
    virtual void Initialize();
    // XP2 declaration 0x2be2e60
    virtual void InitializePostLoad();
    // XP2 declaration 0x2be2e70
    virtual void Uninitialize();
    // XP2 declaration 0x2be2e30
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2be2e40
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2be2ea0
    int ComputeCostEscalation(GameCore::CostProgressionModels eModel, int iBaseCost, int iParam1, int iData1, const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2be30c0
    int GetHappinessInEra(GameCore::ResourceTypes eResource, GameCore::EraTypes eEra);
    // XP2 declaration 0x2be31c0
    int GetAmenitiesNeeded(int iPopulation);
    // XP2 declaration 0x2be3230
    int GetGrowthThreshold(int iPopulation);
    // XP2 declaration 0x2be3380
    int GetFoodConsumption(int iPopulation);
    // XP2 declaration 0x2be33a0
    GameCore::FixedPoint GetHousingSurplusReduction(int iPopDifference);
    // XP2 declaration 0x2be3420
    GameCore::HappinessTypes GetHappinessFromSurplusAmenities(int surplus);
    // XP2 declaration 0x2be3500
    GameCore::FixedPoint GetHappinessGrowthModifier(GameCore::HappinessTypes eHappiness);
    // XP2 declaration 0x2be3590
    GameCore::FixedPoint GetHappinessNonFoodYieldModifier(const GameCore::City::Instance & city, GameCore::HappinessTypes eHappiness, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2be3680
    int GetHappinessIdentityPerTurnChange(GameCore::HappinessTypes eHappiness);
    // XP2 declaration 0x2be36b0
    GameCore::FixedPoint GetPowerYieldModifier(GameCore::YieldTypes eYield, const GameCore::City::Instance & kCity);
    // XP2 declaration 0x2be36c0
    bool IsSpecialtyDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be36f0
    bool IsPopulationDistrict(GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2be3740
    int CalculatePurchaseCostFromProductionCost(int iProductionCost, GameCore::YieldTypes ePurchaseYield);
    // XP2 declaration 0x2be3780
    int CalculateHarvestYield(int iBaseAmount, const GameCore::Player::Instance * pkPlayer, const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2be38f0
    int GetDiplomaticActionCost(uint actionHash);
    // XP2 declaration 0x2be3a70
    int AdjustForGameSpeed(int iStandardSpeedValue, GameCore::GameSpeed_ScalingTypes ScalingTypeHash);
    // XP2 declaration 0x2be38b0
    int AdjustForGameSpeed(int iStandardSpeedValue);
    // XP2 declaration 0x2be3930
    int AdjustForGameSpeedInverted(int iStandardSpeedValue);
    // XP2 declaration 0x2be3300
    GameCore::FixedPoint AdjustForGameSpeed(GameCore::FixedPoint xStandardSpeedValue);
    // XP2 declaration 0x2be3af0
    GameCore::FixedPoint AdjustForGameSpeedInverted(GameCore::FixedPoint xStandardSpeedValue);
    // XP2 declaration 0x2be3b70
    GameCore::FixedPoint CalculateTradeRouteOriginYield(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes eYieldType, GameCore::ResourceTypes eResourceType, bool ignorePath);
    // XP2 declaration 0x2be3de0
    void CalculateTradeRouteOriginYields(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * pOutYields, GameCore::ResourceTypes eResourceType, bool ignorePath);
    // XP2 declaration 0x2be4120
    GameCore::FixedPoint CalculateTradeRouteDestinationYield(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes eYieldType, GameCore::ResourceTypes eResourceType, bool ignorePath);
    // XP2 declaration 0x2be4380
    void CalculateTradeRouteDestinationYields(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * pOutYields, GameCore::ResourceTypes eResourceType, bool ignorePath);
    // XP2 declaration 0x2be46c0
    void DoCultureBombAt(GameCore::PlotCoord kLocation, bool bCaptureOwnedTerritory);
    // XP2 declaration 0x2be4ab0
    bool AcquireCultureBombTile(GameCore::City::Instance * pkAcquiringCity, GameCore::PlotCoord kLocation, GameCore::PlotCoord kStealerLocation);
    // XP2 declaration 0x2be51e0
    GameCore::FixedPoint GetGoldPerPlayerForEmergency();
    // XP2 declaration 0x2be5250
    int GetFavorCostOfVotes(int numVotes);
    // XP2 declaration 0x2be5280
    int GetMaxVoteswithFavor(int maxFavor);
    // XP2 declaration 0x2be52f0
    int GetFavorForEmergency();
    // XP2 declaration 0x2be5300
    int GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2be5350
    int GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer);
};

inline uint Instance::GetID() const { return 0xe2d56ff4; }

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Economic {

// XP2 declaration 0x2be2d80
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be3980
int GameSpeedScalingMultiplier(int iStandardSpeedValue, GameCore::GameSpeedTypes eCurrentSpeed, GameCore::GameSpeed_ScalingTypes uScalingHash);
// XP2 declaration 0x2be2dd0
GameCore::Rules::Economic::Instance & Get();

} // namespace GameCore::Rules::Economic
