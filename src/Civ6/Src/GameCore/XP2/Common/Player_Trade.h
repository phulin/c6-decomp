#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Yield; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class Trade; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Trade &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Trade &);
}

namespace GameCore::Player {

class Trade {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Trade &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Trade &);
    FAutoArchiveClassContainer<GameCore::Player::Trade> m_syncArchive;
    FAutoVariable<int, GameCore::Player::Trade> m_iOutgoingRouteCapacity;
    FAutoVariable<int, GameCore::Player::Trade> m_iNotifiedOutgoingRouteCapacity;
    FAutoVariable<int, GameCore::Player::Trade> m_iExtraRouteRange;
    FAutoVariable<int, GameCore::Player::Trade> m_iImprovedRouteLevel;
    FAutoVariable<int, GameCore::Player::Trade> m_iImmediateTradingPostCount;
    FAutoVariable<int, GameCore::Player::Trade> m_iExtraLandRangeRefuel;
    FAutoVariable<int, GameCore::Player::Trade> m_iExtraWaterRangeRefuel;
    FAutoVariable<int, GameCore::Player::Trade> m_iFreeTechBoostFirstTradingPostEachCiv;
    FAutoVariable<int, GameCore::Player::Trade> m_iFreeCivicBoostFirstTradingPostEachCiv;
    FAutoVariable<int, GameCore::Player::Trade> m_iTradeRouteCapacityIncreaseOnMeeting;
    FAutoVariable<int, GameCore::Player::Trade> m_iForbidLandRouteDomestic;
    FAutoVariable<int, GameCore::Player::Trade> m_iForbidLandRouteInternational;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade> m_vbCivReceivedCivicBoostFirstTradingPost;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Trade> m_vbCivReceivedTechBoostFirstTradingPost;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonus;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForDomestic;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForCityState;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axPerSpecialtyDistrictYieldBonusForDomestic;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axPerSpecialtyDistrictYieldBonusForInternational;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForInternational;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForIntercontinentalDomestic;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForIntercontinentalInternational;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusForCulturalDominance;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axYieldBonusForDistrictsCityState;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axOriginYieldForAllyRoute;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axDestinationYieldForAllyRoute;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axOriginYieldForSuzerainRoute;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axDestinationYieldForSuzerainRoute;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusToOthers;
    FAutoVariable<int, GameCore::Player::Trade> m_iTechsCivicsPerYield;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axYieldBonusPerTradingPostInForeignCity;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axYieldBonusPerTradingPostInOwnCity;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axYieldBonusPerPathTile;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axYieldBonusPerFollower;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axInternationalYieldModifier;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axOriginYieldModifier;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Trade> m_axDestinationYieldModifier;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatYieldBonusPerPlayer;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatOriginYieldPerImprovementAtDestination;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatDestinationYieldPerImprovementAtDestination;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatInternationalYieldPerImprovementAtOrigin;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatOriginYieldPerTerrainForDomestic;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatDestinationYieldPerTerrainForDomestic;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatOriginYieldPerTerrainForInternational;
    FAutoVariable<eastl::vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, eastl::allocator>, GameCore::Player::Trade> m_axFlatDestinationYieldPerTerrainForInternational;
    FAutoVariable<int, GameCore::Player::Trade> m_iGainTilesEnRouteRadius;
    FAutoVariable<int, GameCore::Player::Trade> m_iAnyonePlunderFavor;
    FAutoVariable<int, GameCore::Player::Trade> m_iAnyoneTradeToFavor;
    FAutoVariable<int, GameCore::Player::Trade> m_iInternationalMajorsTradeDisabledCount;
    FAutoVariable<int, GameCore::Player::Trade> m_iInternationalMinorsTradeDisabledCount;
    FAutoVariable<int, GameCore::Player::Trade> m_iDomesticTradeDisabledCount;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
public:
    // XP2 declaration 0x2b93ea0
    Trade();
    // XP2 declaration 0x2b93e00
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b95c40
    void Uninitialize();
    // XP2 declaration 0x2b95270
    void Reset();
    // XP2 declaration 0x2b97f60
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b95c50
    void DoTurnActivate();
    // XP2 declaration 0x2b95d30
    void CheckCapacityNotification();
    // XP2 declaration 0x2b95dc0
    int GetOutgoingRouteCapacity() const;
    // XP2 declaration 0x2b95e20
    void ChangeOutgoingRouteCapacity(int iChange);
    // XP2 declaration 0x2b95dd0
    int CountOutgoingRoutes() const;
    // XP2 declaration 0x2b95e80
    int GetRouteRange() const;
    // XP2 declaration 0x2b95ea0
    void ChangeExtraRouteRange(int iChange);
    // XP2 declaration 0x2b95f00
    int GetImprovedRouteLevel() const;
    // XP2 declaration 0x2b95f10
    void ChangeImprovedRouteLevel(int iChange);
    // XP2 declaration 0x2c0d3a0
    int IsImmediateTradingPost() const;
    // XP2 declaration 0x2428c80
    void ChangeImmediateTradingPost(int iChange);
    // XP2 declaration 0x2b95f40
    int GetLandRangeRefuel() const;
    // XP2 declaration 0x2b95f60
    void ChangeExtraLandRangeRefuel(int iChange);
    // XP2 declaration 0x2b95fc0
    int GetWaterRangeRefuel() const;
    // XP2 declaration 0x2b95fe0
    void ChangeExtraWaterRangeRefuel(int iChange);
    // XP2 declaration 0x2c10d00
    bool IsGainTilesEnRoute() const;
    // XP2 declaration 0x2c10d10
    int GetGainTilesEnRouteRadius() const;
    // XP2 declaration 0x2428c30
    void SetGainTilesEnRouteRadius(int iNewValue);
    // XP2 declaration 0x2d940e0
    bool IsAnyonePlunder() const;
    // XP2 declaration 0x2d940f0
    int GetAnyonePlunderFavor() const;
    // XP2 declaration 0x242aff0
    void ChangeAnyonePlunderFavor(int iDelta);
    // XP2 declaration 0x2dc6c80
    int GetAnyoneTradeToFavor() const;
    // XP2 declaration 0x242b020
    void ChangeAnyoneTradeToFavor(int iDelta);
    // XP2 declaration 0x2b96040
    bool IsInternationalMajorsTradeDisabled() const;
    // XP2 declaration 0x2b96050
    void ChangeInternationalMajorsTradeDisabledCount(int iDelta);
    // XP2 declaration 0x2b960c0
    bool IsInternationalMinorsTradeDisabled() const;
    // XP2 declaration 0x2b960d0
    void ChangeInternationalMinorsTradeDisabledCount(int iDelta);
    // XP2 declaration 0x2b96140
    bool IsDomesticTradeDisabled() const;
    // XP2 declaration 0x2b96150
    void ChangeDomesticTradeDisabledCount(int iDelta);
    // XP2 declaration 0x2c0d680
    bool IsForbidLandRouteDomestic() const;
    // XP2 declaration 0x2421130
    void AddForbidLandRouteDomestic();
    // XP2 declaration 0x2421170
    void RemoveForbidLandRouteDomestic();
    // XP2 declaration 0x2c0d690
    bool IsForbidLandRouteInternational() const;
    // XP2 declaration 0x2421150
    void AddForbidLandRouteInternational();
    // XP2 declaration 0x2421190
    void RemoveForbidLandRouteInternational();
    // XP2 declaration 0x2b961c0
    int CalcFavorPerTurnFromTradePartners() const;
    // XP2 declaration 0x2b96210
    GameCore::FixedPoint GetFlatYieldBonus(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96260
    void ChangeFlatYieldBonus(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b962d0
    GameCore::FixedPoint GetFlatYieldBonusForDomestic(GameCore::YieldTypes eYield, bool bIntercontinental) const;
    // XP2 declaration 0x2b96330
    void ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes eYield, bool bIntercontinental, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b963e0
    GameCore::FixedPoint GetPerSpecialtyDistrictYieldBonusForDomestic(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96430
    void ChangePerSpecialtyDistrictYieldBonusForDomestic(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b964a0
    GameCore::FixedPoint GetPerSpecialtyDistrictYieldBonusForInternational(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b964f0
    void ChangePerSpecialtyDistrictYieldBonusForInternational(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96560
    GameCore::FixedPoint GetFlatYieldBonusForCulturalDominance(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b965b0
    void ChangeFlatYieldBonusForCulturalDominance(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96620
    GameCore::FixedPoint GetFlatYieldBonusForInternational(GameCore::YieldTypes eYield, bool bIntercontinental) const;
    // XP2 declaration 0x2b96680
    void ChangeFlatYieldBonusForInternational(GameCore::YieldTypes eYield, bool bIntercontinental, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97ea0
    GameCore::FixedPoint GetFlatYieldBonusForCityState(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b97ef0
    void ChangeFlatYieldBonusForCityState(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96730
    GameCore::FixedPoint GetCityStateDistrictTradeRouteBonus(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96780
    void ChangeCityStateDistrictTradeRouteBonus(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b967f0
    GameCore::FixedPoint GetOriginYieldForAllyRoute(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96840
    void ChangeOriginYieldForAllyRoute(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b968b0
    GameCore::FixedPoint GetDestinationYieldForAllyRoute(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96900
    void ChangeDestinationYieldForAllyRoute(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96970
    GameCore::FixedPoint GetOriginYieldForSuzerainRoute(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b969c0
    void ChangeOriginYieldForSuzerainRoute(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96a30
    GameCore::FixedPoint GetDestinationYieldForSuzerainRoute(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96a80
    void ChangeDestinationYieldForSuzerainRoute(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96af0
    GameCore::FixedPoint GetFlatYieldBonusToOthers(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96b40
    void ChangeFlatYieldBonusToOthers(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96bb0
    GameCore::FixedPoint GetYieldBonusForProgressDifference(GameCore::YieldTypes eYield, GameCore::PlayerTypes eTradingPartner) const;
    // XP2 declaration 0x2b96cb0
    void ChangeYieldBonusForProgressDifference(int iTechsCivicsPerYield);
    // XP2 declaration 0x2b974a0
    GameCore::FixedPoint GetInternationalYieldPerImprovementAtOrigin(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2b97520
    void ChangeInternationalYieldPerImprovementAtOrigin(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96cd0
    GameCore::FixedPoint GetYieldPerTradingPostInForeignCity(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96d50
    void ChangeYieldPerTradingPostInForeignCity(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96da0
    GameCore::FixedPoint GetYieldPerTradingPostInOwnCity(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96e20
    void ChangeYieldPerTradingPostInOwnCity(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97590
    GameCore::FixedPoint GetYieldPerPathTile(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b975e0
    void ChangeYieldPerPathTile(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97630
    GameCore::FixedPoint GetYieldPerFollower(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b97680
    GameCore::ReligionTypes GetYieldPerFollowerReligion() const;
    // XP2 declaration 0x2b976d0
    void ChangeYieldPerFollower(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b98640
    int GetFreeTechBoostFirstTradingPostEachCiv() const;
    // XP2 declaration 0x2421220
    void ChangeFreeTechBoostFirstTradingPostEachCiv(int iChange);
    // XP2 declaration 0x2b98650
    int GetFreeCivicBoostFirstTradingPostEachCiv() const;
    // XP2 declaration 0x24211c0
    void ChangeFreeCivicBoostFirstTradingPostEachCiv(int iChange);
    // XP2 declaration 0x2b98660
    int GetTradeRouteCapacityIncreaseOnMeeting() const;
    // XP2 declaration 0x2422440
    void ChangeTradeRouteCapacityIncreaseOnMeeting(int iChange);
    // XP2 declaration 0x2b970b0
    bool HasTradingPostInOpponentCity(GameCore::PlayerTypes eOpponent, bool bMustBeActive) const;
    // XP2 declaration 0x2b96e70
    GameCore::FixedPoint GetInternationalYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96ec0
    void ChangeInternationalYieldModifier(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96f30
    GameCore::FixedPoint GetOriginYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b96f80
    void ChangeOriginYieldModifier(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b96ff0
    GameCore::FixedPoint GetDestinationYieldModifier(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b97040
    void ChangeDestinationYieldModifier(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b971d0
    GameCore::FixedPoint GetYieldForPlayer(GameCore::YieldTypes eYield, GameCore::PlayerTypes eTradingPartner) const;
    // XP2 declaration 0x2b97250
    void ChangeYieldForPlayer(GameCore::YieldTypes eYield, GameCore::PlayerTypes eTradingPartner, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b972c0
    GameCore::FixedPoint GetOriginYieldPerImprovementAtDestination(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2b97340
    void ChangeOriginYieldPerImprovementAtDestination(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b973b0
    GameCore::FixedPoint GetDestinationYieldPerImprovementAtDestination(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2b97430
    void ChangeDestinationYieldPerImprovementAtDestination(GameCore::YieldTypes eYield, GameCore::ImprovementTypes eImprovement, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97720
    GameCore::FixedPoint GetOriginYieldPerTerrainForDomestic(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2b977a0
    void ChangeOriginYieldPerTerrainForDomestic(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97810
    GameCore::FixedPoint GetDestinationYieldPerTerrainForDomestic(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2b97890
    void ChangeDestinationYieldPerTerrainForDomestic(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97900
    GameCore::FixedPoint GetOriginYieldPerTerrainForInternational(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2b97980
    void ChangeOriginYieldPerTerrainForInternational(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b979f0
    GameCore::FixedPoint GetDestinationYieldPerTerrainForInternational(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x2b97a70
    void ChangeDestinationYieldPerTerrainForInternational(GameCore::YieldTypes eYield, GameCore::TerrainTypes eTerrain, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b97ae0
    void OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes era);
    // XP2 declaration 0x2b97cc0
    void OnTradePostToBeCreated(GameCore::City::Instance * city, GameCore::Player::Instance & player);
    // XP2 declaration 0x2b97e00
    void OnPlayersMet(GameCore::Player::Instance * firstPlayer, GameCore::Player::Instance * secondPlayer);
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/FAutoVariableArithmetic.inl"
namespace GameCore::Player {
inline const GameCore::Player::Instance & Trade::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void Trade::AddForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += 1;
}
}
namespace GameCore::Player {
inline void Trade::AddForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += 1;
}
}
namespace GameCore::Player {
inline void Trade::RemoveForbidLandRouteDomestic() {
    m_iForbidLandRouteDomestic.edit() += -1;
}
}
namespace GameCore::Player {
inline void Trade::RemoveForbidLandRouteInternational() {
    m_iForbidLandRouteInternational.edit() += -1;
}
}
namespace GameCore::Player {
inline void Trade::ChangeFreeCivicBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeCivicBoostFirstTradingPostEachCiv.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeFreeTechBoostFirstTradingPostEachCiv(int iChange) {
    m_iFreeTechBoostFirstTradingPostEachCiv.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Trade::SetGainTilesEnRouteRadius(int iNewValue) {
    m_iGainTilesEnRouteRadius = iNewValue;
}
}
namespace GameCore::Player {
inline void Trade::ChangeImmediateTradingPost(int iChange) {
    m_iImmediateTradingPostCount += iChange;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyonePlunderFavor(int iDelta) {
    m_iAnyonePlunderFavor += iDelta;
}
}
namespace GameCore::Player {
inline void Trade::ChangeAnyoneTradeToFavor(int iDelta) {
    m_iAnyoneTradeToFavor += iDelta;
}
}
namespace GameCore::Player {
inline int Trade::IsImmediateTradingPost() const {
    return m_iImmediateTradingPostCount.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsForbidLandRouteDomestic() const {
    return m_iForbidLandRouteDomestic.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsForbidLandRouteInternational() const {
    return m_iForbidLandRouteInternational.get() > 0;
}
}
namespace GameCore::Player {
inline bool Trade::IsGainTilesEnRoute() const {
    return m_iGainTilesEnRouteRadius.get() > 0;
}
}
namespace GameCore::Player {
inline int Trade::GetGainTilesEnRouteRadius() const {
    return m_iGainTilesEnRouteRadius.get();
}
}
namespace GameCore::Player {
inline bool Trade::IsAnyonePlunder() const {
    return m_iAnyonePlunderFavor.get() > 0;
}
}
namespace GameCore::Player {
inline int Trade::GetAnyonePlunderFavor() const {
    return m_iAnyonePlunderFavor.get();
}
}
namespace GameCore::Player {
inline int Trade::GetAnyoneTradeToFavor() const {
    return m_iAnyoneTradeToFavor.get();
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeFlatYieldBonusForCityState(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axFlatYieldBonusForCityState.get().size())
        m_axFlatYieldBonusForCityState.edit()[index] = m_axFlatYieldBonusForCityState.get()[index] + xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeOriginYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axOriginYieldForSuzerainRoute.get().size())
        m_axOriginYieldForSuzerainRoute.edit()[index] = m_axOriginYieldForSuzerainRoute.get()[index] + xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeDestinationYieldForSuzerainRoute(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axDestinationYieldForSuzerainRoute.get().size())
        m_axDestinationYieldForSuzerainRoute.edit()[index] = m_axDestinationYieldForSuzerainRoute.get()[index] + xChange;
}
}

namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeYieldPerFollower(YieldTypes eYield, FixedPoint xChange) {
    const auto index = static_cast<unsigned>(eYield);
    if (index < m_axYieldBonusPerFollower.get().size())
        m_axYieldBonusPerFollower.edit()[index] += xChange;
}
}
namespace GameCore::Player {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void Trade::ChangeExtraWaterRangeRefuel(int iChange) {
    if (!iChange) return;
    m_iExtraWaterRangeRefuel += iChange;
    Reporting::Event::Send(0x39a17bf7u, static_cast<int>(GetPlayer().GetID()));
}
}
namespace GameCore::Player {
inline int Trade::GetTradeRouteCapacityIncreaseOnMeeting() const {
    return m_iTradeRouteCapacityIncreaseOnMeeting.get();
}
}
namespace GameCore::Player {
inline void Trade::ChangeTradeRouteCapacityIncreaseOnMeeting(int iChange) {
    m_iTradeRouteCapacityIncreaseOnMeeting.edit() += iChange;
}
}
namespace GameCore::Player {
inline int Trade::GetFreeTechBoostFirstTradingPostEachCiv() const {
    return m_iFreeTechBoostFirstTradingPostEachCiv.get();
}
}
namespace GameCore::Player {
inline int Trade::GetFreeCivicBoostFirstTradingPostEachCiv() const {
    return m_iFreeCivicBoostFirstTradingPostEachCiv.get();
}
}
