#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Trade {

enum class RouteEndedReason : int { EXPIRED = 0, CANCELED = 1, PLUNDERED = 2, UNIT_DESTROYED = 3, CITY_DESTROYED = 4, PLAYER_DESTROYED = 5, WAR_DECLARED = 6, DISABLED_BY_EFFECT = 7, };

struct PathTransportationFeatures {
    int foreignTradingPosts{};
    int ownTradingPosts{};
    int multipleDomainFeatures{};
    int portalUses{};
    int bestRouteTiles{};
    int waterTiles{};
    // XP2 declaration 0x2c05140
    int CalculateTransportationEfficiencyScore() const;
};

} // namespace GameCore::Trade

class FAutoArchive;
class FAutoArchiveHeader;
class FAutoVariableBase;
namespace GameCore::City { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route { class Builder; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { struct CityRouteInfo; }
namespace GameCore::Trade { struct PathTransportationFeatures; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { class MakeTradeRoute; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Trade { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Trade::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Trade::Manager &);
}

namespace GameCore::Trade {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Trade::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Trade::Manager &);
    friend class GameCore::Unit::Operations::MakeTradeRoute;
    friend class GameCore::Map::Route::Builder;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const int GAME_TRADEMANAGER_LOGGING = -1883967289;
    FAutoArchiveClassContainer<GameCore::Trade::Manager> m_syncArchive;
    FAutoVariable<int, GameCore::Trade::Manager> m_iTotalRoutesCreated;
    GameCore::Trade::Graph m_kGraph;
    std::vector<GameCore::Trade::Route, std::allocator<GameCore::Trade::Route> > m_tempRoutes;
    GameCore::Message::Handle m_onUnitDestroyed;
    GameCore::Message::Handle m_onCityDestroyed;
    GameCore::Message::Handle m_onPlayerDestroyed;
    GameCore::Message::Handle m_onWarDeclared;
public:
    // XP2 declaration 0x2c051d0
    static const GameCore::Trade::Manager & Get();
    // XP2 declaration 0x2c051f0
    static GameCore::Trade::Manager & Edit();
    // XP2 declaration 0x2c05210
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c05290
    static GameCore::Trade::Manager * CreateComponent();
    // XP2 declaration 0x2c05300
    Manager();
    // XP2 declaration 0x2c054f0
    // XP2 declaration 0x2c05570
    virtual ~Manager();
    Manager(const GameCore::Trade::Manager &);
    GameCore::Trade::Manager & operator=(const GameCore::Trade::Manager &);
    // XP2 declaration 0x2c05590
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2c058a0
    virtual void Uninitialize();
    // XP2 declaration 0x2c05930
    virtual void Reset();
    // XP2 declaration 0x2c05960
    virtual void DoTurn();
    // XP2 declaration 0x2c05a00
    void StartRoute(GameCore::Unit::Instance & traderUnit, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::ResourceTypes resourceType);
    // XP2 declaration 0x2c06870
    void ExpireRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity);
    // XP2 declaration 0x2c070d0
    void CancelRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity);
    // XP2 declaration 0x2c071a0
    void PlunderTrader(GameCore::Unit::Instance & plunderingUnit, GameCore::Unit::Instance & traderUnit, GameCore::PlayerTypes plunderPlayer);
    // XP2 declaration 0x2c07800
    void RelocateTrader(GameCore::Unit::Instance * pTraderUnit, GameCore::PlotCoord preferredLocation);
    // XP2 declaration 0x2c079e0
    void DisableInternationalMajorsRoutesForPlayer(GameCore::PlayerTypes disablePlayer);
    // XP2 declaration 0x2c07b80
    void DisableInternationalMinorsRoutesForPlayer(GameCore::PlayerTypes disablePlayer);
    // XP2 declaration 0x2c07cb0
    void DisableDomesticRoutesForPlayer(GameCore::PlayerTypes disablePlayer);
    // XP2 declaration 0x2c07d30
    void UpdatePathsForIdleTrader(const GameCore::Unit::Instance & traderUnit);
    // XP2 declaration 0x2c0ab70
    GameCore::Trade::Route & CreateTempRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::ResourceTypes resourceType);
    // XP2 declaration 0x2c0c890
    void IterateTempRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x2c06540
    void DestroyTempRoute(GameCore::Trade::Route & toDestroy);
    // XP2 declaration 0x2c05990
    uint ClearTempRoutes();
    // XP2 declaration 0x2427e40
    size_t CountTempRoutes() const;
    // XP2 declaration 0x2c064a0
    GameCore::Trade::Route * EditTempRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity);
    // XP2 declaration 0x2c0c8d0
    const GameCore::Trade::Route * GetTempRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2c07e00
    bool CanStartRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, bool ignoreCapacity);
    // XP2 declaration 0x2c06120
    bool CanStartRouteWithResource(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::ResourceTypes resourceType);
    // XP2 declaration 0x2c07e90
    bool IsRouteAllowed(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, bool ignoreCapacity);
    // XP2 declaration 0x2c08270
    bool FindPotentialRouteDestinations(const GameCore::Unit::Instance & traderUnit, GameCore::Trade::PlotIndexFixedArray * pDestinations);
    // XP2 declaration 0x2c084a0
    bool IsWaterRouteAllowed(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2c08510
    bool IsLandRouteAllowed(GameCore::PlayerTypes originPlayer, int iX, int iY) const;
    // XP2 declaration 0x2c08580
    int GetLandTileRange(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2c085a0
    int GetWaterTileRange(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2c085c0
    GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c08780
    void CalculateOriginYieldsFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x2c08990
    GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c089a0
    void CalculateDestinationYieldsFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x2c089e0
    GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c089f0
    void CalculateOriginYieldsFromAttachingResource(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c08a30
    GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c08a40
    void CalculateDestinationYieldsFromAttachingResource(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType) const;
    // XP2 declaration 0x2c08a80
    GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c09140
    void CalculateOriginYieldsFromPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x2c095b0
    GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c095c0
    void CalculateDestinationYieldsFromPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields) const;
    // XP2 declaration 0x2c09600
    GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield, GameCore::ResourceTypes resourceType, bool includeTempRoute);
    // XP2 declaration 0x2c096f0
    void CalculateOriginYieldsFromModifiers(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield);
    // XP2 declaration 0x2c0ac80
    GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::YieldTypes yield, GameCore::ResourceTypes resourceType, bool includeTempRoute);
    // XP2 declaration 0x2c0ad70
    void CalculateDestinationYieldsFromModifiers(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::FixedPointBufferVector * paYields, GameCore::ResourceTypes resourceType, bool includeTempRoute, GameCore::YieldTypes onlyYield);
    // XP2 declaration 0x2c0b460
    GameCore::FixedPoint CalculateOriginReligiousPressureFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::ReligionTypes religion) const;
    // XP2 declaration 0x2c0b570
    GameCore::FixedPoint CalculateDestinationReligiousPressureFromPotentialRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::ReligionTypes religion) const;
    // XP2 declaration 0x2c66d40
    void IterateRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x20e0820
    void IterateOutgoingRoutes(GameCore::Player::CityID city, const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x20e07c0
    void IterateIncomingRoutes(GameCore::Player::CityID city, const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x2c0b670
    GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::Player::CityID city, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c0b6c0
    GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::Player::CityID city, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2c0b710
    bool HasAnyRoute(GameCore::PlayerTypes firstPlayer, GameCore::PlayerTypes secondPlayer) const;
    // XP2 declaration 0x2c0b8f0
    bool HasRouteTo(GameCore::PlayerTypes firstPlayer, GameCore::PlayerTypes secondPlayer) const;
    // XP2 declaration 0x2c06c10
    bool HasOutgoingRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c0b900
    bool HasOutgoingRoute(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::Player::UnitID traderUnit) const;
    // XP2 declaration 0x2c0b970
    int CountOutgoingRoutes(GameCore::Player::CityID originCity) const;
    // XP2 declaration 0x2c08190
    int CountOutgoingRoutes(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2c0b9a0
    int CountOutgoingRoutesTo(GameCore::Player::CityID originCity, GameCore::PlayerTypes destinationPlayer) const;
    // XP2 declaration 0x2c0b740
    int CountOutgoingRoutesTo(GameCore::PlayerTypes originPlayer, GameCore::PlayerTypes destinationPlayer) const;
    // XP2 declaration 0x2c0ba90
    int CountIncomingRoutes(GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c0bac0
    int CountOutgoingMajorTradingPartners(GameCore::Player::CityID originCity) const;
    // XP2 declaration 0x2c0bb80
    int CountOutgoingMajorTradingPartners(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2430020
    GameCore::Trade::Route * EditRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity);
    // XP2 declaration 0x2430070
    const GameCore::Trade::Route * GetRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2c0bc00
    bool HasActiveRoute(const GameCore::Map::Plot::Instance & plot) const;
    // XP2 declaration 0x2c0bc30
    bool HasActiveRoute(GameCore::PlotCoord plotLocation) const;
    // XP2 declaration 0x2c0bc20
    bool HasActiveRoute(int plotIndex) const;
    // XP2 declaration 0x2c0bc60
    uint64 GetPlotRouteConnectivity(GameCore::PlotCoord kPlot) const;
    // XP2 declaration 0x2c08eb0
    const GameCore::Trade::PlotIndexArray * GetExistingPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c061c0
    bool HasExistingPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c0bc90
    int BestPathConnectingValue(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c084d0
    GameCore::UnitTypes GetTraderUnitType() const;
    // XP2 declaration 0x2c0be40
    int GetEarliestEndTurnForRoute(int startTurn) const;
    // XP2 declaration 0x2c0bf20
    static FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x2c0bf50
    static bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2c0bf70
    static void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
private:
    // XP2 declaration 0x2c06c60
    void CleanupRemovedRoute(const GameCore::Trade::CityRouteInfo & removedRoute, bool relocateTrader, GameCore::Trade::RouteEndedReason reason);
    // XP2 declaration 0x2c07b10
    void CleanupRemovedRoutes(const GameCore::Trade::CityRouteInfoArray & removedRoutes, bool relocateTrader, GameCore::Trade::RouteEndedReason reason);
    // XP2 declaration 0x2c08f00
    void CountTransportationFeaturesAlongPath(const GameCore::Trade::PlotIndexArray & pathPlots, GameCore::PlayerTypes tradePlayer, GameCore::Trade::PathTransportationFeatures & transportationFeatures, bool includeOrigin) const;
    // XP2 declaration 0x2c0bd40
    int CheckRoadAlongPath(const GameCore::Trade::PlotIndexArray & pathPlots) const;
    // XP2 declaration 0x2c066c0
    void PlaceRoadAlongPath(const GameCore::Trade::PlotIndexArray & pathPlots, GameCore::PlayerTypes tradePlayer);
    // XP2 declaration 0x2c065d0
    void UpdateCitiesAlongPath(const GameCore::Trade::PlotIndexArray & pathPlots, GameCore::PlayerTypes tradePlayer, int routeChange);
    // XP2 declaration 0x2c066b0
    bool IsInstantRoadPlacement(GameCore::PlayerTypes originPlayer) const;
    // XP2 declaration 0x2c08110
    bool HasAnyPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c0c150
    bool HasNewPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity) const;
    // XP2 declaration 0x2c06210
    bool FindNewPath(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, GameCore::Trade::PlotIndexArray & pathPlots) const;
    // XP2 declaration 0x2c05670
    void SubscribeToSignals();
    // XP2 declaration 0x2c058e0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2c0c1d0
    void OnUnitDestroyed(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2c0c2d0
    void OnCityDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x2c0c600
    void OnPlayerDestroyed(GameCore::Player::Instance * player);
    // XP2 declaration 0x2c0c690
    void OnWarDeclared(GameCore::Player::Instance * declaringPlayer, GameCore::Player::Instance * receivingPlayer, GameCore::WarTypes warType, bool);
    // XP2 declaration 0x2c055e0
    void InitializeLogging() const;
    // XP2 declaration 0x2c06420
    void LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0bf90
    void LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0c740
    void LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const;
};

inline size_t Manager::CountTempRoutes() const {
    return m_tempRoutes.size();
}
}
namespace GameCore::Trade {
inline void Manager::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateRoutes(fnCallback);
}
}
namespace GameCore::Trade {
inline void Manager::IterateIncomingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateIncomingRoutes(city, fnCallback);
}
}
namespace GameCore::Trade {
inline void Manager::IterateOutgoingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateOutgoingRoutes(city, fnCallback);
}
}

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

namespace GameCore::Trade {
inline Route * Manager::EditRoute(Player::CityID fromCity, Player::CityID toCity) {
    return m_kGraph.EditRoute(fromCity, toCity);
}
}
namespace GameCore::Trade {
inline const Route * Manager::GetRoute(Player::CityID fromCity, Player::CityID toCity) const {
    return m_kGraph.GetRoute(fromCity, toCity);
}
}
namespace GameCore::Trade {
inline bool Manager::HasActiveRoute(int plotIndex) const {
    return m_kGraph.HasActiveRoute(plotIndex);
}
}
namespace GameCore::Trade {
inline bool Manager::HasActiveRoute(const Map::Plot::Instance & plot) const {
    return HasActiveRoute(plot.GetIndex());
}
}
