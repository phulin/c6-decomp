#pragma once
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Definition/Route.hpp"
namespace GameCore::Trade {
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
namespace GameCore::Trade {
inline bool Manager::HasRouteTo(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    return CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0;
}
}
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Game/GlobalParametersTrade.inl"
#include "GameCore/Game/TradeParameters.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/City/IInstance.inl"
#include "GameCore/City/IInstanceID.inl"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "Types/BufferVector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Message/Functions.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Trade/CityRouteInfo.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Era_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/PathTransportationFeatures.hpp"
#include "GameCore/Definition/District_TradeRouteYield.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/InitializeOnUse.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/InitializeOnUse.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
namespace GameCore::Trade {
inline void Manager::UnsubscribeFromSignals() {
    if (!Context::Globals::EditGame()) return;
    m_onUnitDestroyed.Unsubscribe();
    m_onCityDestroyed.Unsubscribe();
    m_onPlayerDestroyed.Unsubscribe();
    m_onWarDeclared.Unsubscribe();
}
}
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
namespace GameCore::Trade {
inline int Manager::GetLandTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetLandRangeRefuel();
}
}
namespace GameCore::Trade {
inline int Manager::GetWaterTileRange(PlayerTypes originPlayer) const {
    return Context::Globals::GetPlayer(originPlayer).GetTrade().GetWaterRangeRefuel();
}
}
namespace GameCore::Trade {
inline void Manager::CleanupRemovedRoutes(const CityRouteInfoArray & removedRoutes, bool relocateTrader, RouteEndedReason reason) {
    for (const auto& route : removedRoutes) CleanupRemovedRoute(route, relocateTrader, reason);
}
}
namespace GameCore::Trade {
inline UnitTypes Manager::GetTraderUnitType() const {
    const auto* trader = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_TRADER"));
    return trader ? static_cast<UnitTypes>(trader->GetCollectionIndex()) : UnitTypes::NO_UNIT;
}
}
