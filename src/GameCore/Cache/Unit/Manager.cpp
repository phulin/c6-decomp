#include "GameCore/FixedPoint.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Rules/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "auto/GameCore/AI/Planning/PlotsOnly.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Cache/Unit/PlotListWithTurns.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Unit/Movement/PlotEntryWithTurns.hpp"
#include "GameCore/Cache/Unit/InstanceID.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Cache/Unit/InstanceOwner.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "Localization/String.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Unit/Functions.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "au/GameCore/Cache/Unit/Manager.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2806020
bool Manager::CanStartOperation(const GameCore::Player::ComponentID& kUnit,
                                GameCore::Unit::Operations::Types::TypeHash eOperation,
                                const GameCore::Cache::Map::Plot::Instance* pkPlot,
                                const ::Data::TypedVariantMap& kParameters,
                                bool bIsExclusionTest,
                                ::Data::TypedVariantMap* pkResults) {
    bool bResult = false;
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Operations::Request kRequest;
            if (GameCore::Unit::Operations::Manager::Get().MakeRequest(
                    eOperation, kParameters, &kRequest)) {
                if (pkPlot) {
                    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
                    bResult = GameCore::Unit::Operations::Manager::Get().CanStart(
                        pkUnit, kRequest, pkMap->GetPlot(pkPlot->GetLocation()),
                        bIsExclusionTest, pkResults);
                } else {
                    bResult = GameCore::Unit::Operations::Manager::Get().CanStart(
                        pkUnit, kRequest, nullptr, bIsExclusionTest, pkResults);
                }
            }
        }
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    }
    return bResult;
}

// Linux XP2 RVA 0x28061a0
void Manager::RequestOperation(const GameCore::Player::ComponentID& kUnit,
                               GameCore::Unit::Operations::Types::TypeHash eOperation,
                               const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    const GameCore::Cache::Player::Instance& kPlayer =
        GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;

    GameCore::Unit::Operations::Request kRequest;
    if (!GameCore::Unit::Operations::Manager::Get().MakeRequest(
            eOperation, kParameters, &kRequest)) return;
    GameCore::Messages::UnitOperation kMsg;
    kMsg.Init(kUnit, kRequest, GameCore::Unit::Operations::USE_REQUEST);
    GameCore::Messages::Manager::BroadcastMessage(kMsg);
}

// Linux XP2 RVA 0x2806280
bool Manager::CanStartCommand(const GameCore::Player::ComponentID& kUnit,
                              GameCore::Unit::Commands::Types::TypeHash eCommand,
                              const ::Data::TypedVariantMap& kParameters,
                              bool bIsExclusionTest,
                              ::Data::TypedVariantMap* pkResults) {
    bool bResult = false;
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Commands::Request kRequest;
            if (GameCore::Unit::Commands::Manager::Get().MakeRequest(
                    eCommand, kParameters, &kRequest)) {
                bResult = GameCore::Unit::Commands::Manager::Edit().CanStart(
                    pkUnit, kRequest, bIsExclusionTest, pkResults);
            }
        }
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    }
    return bResult;
}

// Linux XP2 RVA 0x2806380
bool Manager::GetCommandResults(const GameCore::Player::ComponentID& kUnit,
                                GameCore::Unit::Commands::Types::TypeHash eCommand,
                                const ::Data::TypedVariantMap& kParameters,
                                bool bIsExclusionTest,
                                ::Data::TypedVariantMap* pkResults) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Commands::Request kRequest;
            if (GameCore::Unit::Commands::Manager::Get().MakeRequest(
                    eCommand, kParameters, &kRequest)) {
                return GameCore::Unit::Commands::Manager::Edit().GetResults(
                    pkUnit, kRequest, bIsExclusionTest, pkResults);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2806550
void Manager::RequestCommand(const GameCore::Player::ComponentID& kUnit,
                             GameCore::Unit::Commands::Types::TypeHash eCommand,
                             const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    const GameCore::Cache::Player::Instance& kPlayer =
        GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;

    GameCore::Unit::Commands::Request kRequest;
    if (!GameCore::Unit::Commands::Manager::Get().MakeRequest(
            eCommand, kParameters, &kRequest)) return;
    GameCore::Messages::UnitCommand kMsg;
    kMsg.Init(kUnit, kRequest);
    GameCore::Messages::Manager::BroadcastMessage(kMsg);
}

// Linux XP2 RVA 0x2806630
void Manager::RequestCommandImmediate(const GameCore::Player::ComponentID& kUnit,
                                      GameCore::Unit::Commands::Types::TypeHash eCommand,
                                      const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
    if (!pkUnit) return;

    GameCore::Unit::Commands::Request kRequest;
    if (!GameCore::Unit::Commands::Manager::Get().MakeRequest(
            eCommand, kParameters, &kRequest)) return;
    if (GameCore::Unit::Commands::Manager::Edit().CanStart(
            pkUnit, kRequest, false, nullptr)) {
        GameCore::Unit::Commands::Manager::Edit().Start(pkUnit, kRequest);
    }
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x28068c0
const char * Manager::GetTypeName(GameCore::UnitTypes eType) {
    return GameCore::Types::GetName(eType);
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2807920
int Manager::GetEstablishInCityTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    auto& units = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits();
    auto* value = units.Find(pkUnit->GetID());
    auto& cities = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()).GetCities();
    auto* value2 = cities.Find(pkCity->GetID());
    if (value && value2) {
        auto& value3 = GameCore::Rules::Espionage::Get();
        return value3.GetEstablishInCityTime(value, value2);
    }
    return 0;
}

// Linux XP2 RVA 0x28077d0
Localization::String Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    auto& units = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits();
    auto* value = units.Find(pkUnit->GetID());
    auto* map = GameCore::Context::Globals::GetMap();
    auto& value2 = GameCore::Unit::Operations::Manager::Get();
#ifdef _MSC_VER
    return value2.GetOperationDetailText(eOperation, value, pkPlot ? map->GetPlot(pkPlot->GetLocation()) : nullptr);
#else
    map->GetPlot(pkPlot->GetLocation());
    return value2.GetOperationConfirmationText(eOperation, value);
#endif
}

// Linux XP2 RVA 0x2807680
GameCore::FixedPoint Manager::GetResultProbability(GameCore::Rules::EspionageResultTypes eResult, GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation) {
    auto& units = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits();
    auto* value = units.Find(pkUnit->GetID());
    auto& value2 = GameCore::Rules::Espionage::Get();
    return value2.GetResultProbability(eResult, eOperation, value, nullptr, kLocation);
}

// Linux XP2 RVA 0x2807890
int Manager::GetTravelTime(GameCore::Cache::Unit::Instance * pkUnit, GameCore::Cache::City::Instance * pkCity) {
    auto& units = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits();
    auto* value = units.Find(pkUnit->GetID());
    auto& cities = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner()).GetCities();
    auto* value2 = cities.Find(pkCity->GetID());
    if (value && value2) {
        auto& value3 = GameCore::Rules::Espionage::Get();
        return value3.GetTravelTime(value, value2);
    }
    return 0;
}

// Linux XP2 RVA 0x2805fd0
const GameCore::Cache::Unit::Instance * Manager::GetUnit(const GameCore::Player::ComponentID & kUnitID) {
    if (kUnitID.IsValid()) {
        auto& units = GameCore::Cache::Context::GetPlayer(kUnitID.GetOwner()).GetUnits();
        return units.Find(kUnitID.GetID());
    }
    return nullptr;
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2807700
int Manager::GetTimeToComplete(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit) {
    auto* unit = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner()).GetUnits().Find(pkUnit->GetID());
    return GameCore::Unit::Operations::Manager::Get().GetTimeToComplete(eOperation, unit);
}

} // namespace GameCore::Cache::Unit

#ifdef _MSC_VER

namespace GameCore::Cache::Unit {

Localization::String Manager::GetOperationConfirmationText(UnitOperationTypes operation, Instance* unit) {
    auto& units = GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetUnits();
    auto* live = units.Find(unit->GetID());
    return GameCore::Unit::Operations::Manager::Get().GetOperationConfirmationText(operation, live);
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
namespace GameCore::Cache::Unit {

Localization::String Manager::GetCommandHelpText(GameCore::Unit::Commands::Types::TypeHash command,
                                                  PlayerTypes player, Instance* unit) {
    Localization::String text("");
    auto* handler = GameCore::Unit::Commands::Manager::Get().GetHandlerFromHash(command);
    if (handler) {
        auto* live = unit ? GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetUnits().Find(unit->GetID()) : nullptr;
        text = handler->GetCommandHelpText(player, live);
    }
    return text;
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/OperationQueue.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "auto/GameCore/LayeredPlotCoord.inl"

namespace GameCore::Unit::Movement {
inline PlotEntryWithTurns::PlotEntryWithTurns(int plot, int count) : plotIndex(plot), turns(count) {}
}
namespace GameCore::Cache::Unit {

int Manager::GetQueuedDestination(const GameCore::Player::ComponentID& id) {
    const auto& map = Context::GetMap();
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto* unit = GameCore::Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
    int destination = -1;
    if (unit) {
        const auto& queue = unit->GetOperationQueue();
        for (auto it = queue.Begin(); it != queue.End(); ++it) {
            const auto* handler = GameCore::Unit::Operations::Manager::Get().GetHandler(it->eOperation);
            if (handler->GetHash() == GameCore::Unit::Operations::Types::MOVE_TO) {
                destination = map.GetPlotIndex(handler->GetTargetPlot(unit, *it)->GetLocation());
                break;
            }
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return destination;
}

// Both movement bindings populate the caller's list and return false in XP2.
bool Manager::GetReachableMovement(const GameCore::Player::ComponentID& id, int turns, PlotListWithTurns& plots) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto& map = Context::GetMap();
    auto* unit = GameCore::Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
    if (unit && unit->GetLocation().IsValid()) {
        auto* formation = unit->GetFormation();
        GameCore::AI::Planning::PlotsOnly positions;
        positions.Initialize(unit, false, 1);
        Formation::Movement::BreadthFirstSearch(formation, positions, false, turns, 0x11);
        for (const auto& pos : positions) {
            if (const auto* plot = Context::GetMap().GetPlot(pos)) {
                const auto loc = plot->GetLocation();
                plots.push_back(GameCore::Unit::Movement::PlotEntryWithTurns(map.GetPlotIndex(loc.x, loc.y), 1));
            }
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return false;
}

bool Manager::GetReachableZonesOfControl(const GameCore::Player::ComponentID& id, PlotList& plots, bool visibleOnly) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto& map = Context::GetMap();
    const auto& player = GameCore::Context::Globals::GetPlayer(id.GetOwner());
    auto* unit = player.GetUnits().Find(id.GetID());
    if (unit && unit->GetLocation().IsValid()) {
        const auto* formation = unit->GetFormation();
        const auto domain = formation->GetDomain();
        const auto origin = unit->GetLocation();
        const auto layer = unit->GetLocationLayer();
        const auto& visibility = map.GetPlayerVisibility(unit->GetOwner());
        const auto& units = map.GetUnits().GetUnits(origin, layer);
        const uint count = GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false);
        const bool stacked = count >= static_cast<uint>(GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT());
        GameCore::AI::Planning::PlotsOnly positions;
        positions.Initialize(unit, false, 1);
        Formation::Movement::BreadthFirstSearch(formation, positions, false, 1, 0x800);
        for (const auto& pos : positions) {
            const auto* plot = Context::GetMap().GetPlot(pos);
            if (!plot || (visibleOnly && !visibility.IsVisible(pos))) continue;
            const LayeredPlotCoord location(plot->GetLocation(), layer);
            if (Rules::Movement::Get().IsInEnemyZOC(player.GetID(), domain, unit->GetReligion().GetReligionType(),
                                                    location, location, stacked) && !unit->IgnoresZOC())
                plots.push_back(GameCore::Unit::Movement::PlotEntry(map.GetPlotIndex(location.x, location.y)));
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return false;
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/TextProvider.hpp"
namespace GameCore::Cache::Unit {

void Manager::GetUnitAbilitySummaries(UnitAbilityTypes type,
        ::Types::Vector<::String::Basic, ::Types::LinearAlloc::Default<1, 0>>& lines) {
    lines.clear();
    if (static_cast<int>(type) == -1) return;
    auto* effects = GameCore::Context::Globals::GetGame()->GetGameEffects();
    if (!effects) return;
    const auto* ability = Definitions::GetUnitAbilityDefinitions().At(static_cast<uint>(type));
    if (!ability) return;
    auto& text = effects->GetTextProvider();
    auto& database = effects->GetDatabaseUtility();
    auto modifiers = database.GetModifierDefinitions(GameEffects::DatabaseUtility::GetUnitAbilityModifiersSql(),
                                                      ability->GetUnitAbilityType());
    for (const auto& modifier : modifiers) {
        ::String::Basic line(text.GetSummary(modifier->GetId()).toUTF8());
        if (line.GetLength()) lines.push_back(line);
    }
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
#include "GameCore/Cache/Unit/MovementNodeArray.hpp"
#include "GameCore/Cache/Unit/MovementObstacles.hpp"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "auto/GameCore/Pathfinder/ResultNode.inl"
#include "auto/GameCore/Cache/Unit/MovementNode.inl"
namespace GameCore::Cache::Unit {

bool Manager::GetMoveToPath(const GameCore::Player::ComponentID& unitID, uint endPlotID,
                            MovementNodeArray& movementNodes, MovementObstacles& obstacles) {
    obstacles.rivers.clear();
    const auto& kMap = Context::GetMap();
    if (static_cast<uint>(kMap.GetPlotCount()) <= endPlotID) return false;
    movementNodes.clear();

    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(unitID.GetOwner());
    auto* pkUnit = kPlayer.GetUnits().Find(unitID.GetID());
    const Map::Plot::Instance* pkPlot = kMap.GetPlot(static_cast<int>(endPlotID));
    const auto& kPlayerVis = kMap.GetPlayerVisibility(unitID.GetOwner());
    bool bResult = false;
    if (pkUnit && pkPlot) {
        uint uiModifiers = 0x4000;
        if (pkUnit->CanAttack() && pkUnit->GetAttacksRemaining() > 0) uiModifiers |= 0x10;
        Pathfinder::ResultNodeArray pathList;
        int iTurns = Formation::Movement::TestMoveTo(pathList, pkUnit->GetFormation(), pkPlot->GetLocation(), uiModifiers);
        if (iTurns > 0) {
            bResult = true;
            if (pathList.size() > 0) {
                const auto& kRouteManager = GameCore::Map::Route::Manager::Get();
                int iMapWidth = kMap.GetGridWidth();
                int iMapHeight = kMap.GetGridHeight();
                bool bMapWrapX = kMap.IsWrapX();
                bool bMapWrapY = kMap.IsWrapY();
                movementNodes.resize(pathList.size());
                uint uiIndex = pathList.size();
                int iNextNodePortalDestination = -1;
                while (uiIndex != 0) {
                    --uiIndex;
                    const Pathfinder::ResultNode& kSourceNode = pathList[uiIndex];
                    MovementNode& kDestNode = movementNodes[uiIndex];
                    kDestNode.Copy(kSourceNode);
                    kDestNode.m_iPortalDestination = static_cast<short>(iNextNodePortalDestination);
                    iNextNodePortalDestination = -1;
                    pkPlot = kMap.GetPlot(kSourceNode.m_iX, kSourceNode.m_iY);
                    bool bIsRevealed = kPlayerVis.IsRevealed(pkPlot->GetIndex());

                    if (pkPlot->IsRiver() && uiIndex > 0) {
                        const Pathfinder::ResultNode& kNextSourceNode = pathList[uiIndex - 1];
                        DirectionTypes direction = kMap.GetDirectionToPlot(
                            kSourceNode.m_iX, kSourceNode.m_iY,
                            kNextSourceNode.m_iX, kNextSourceNode.m_iY);
                        if (pkPlot->IsRiverCrossing(direction)) {
                            if (kPlayerVis.IsRevealed(pkPlot->GetIndex()) ||
                                (kMap.IsPlot(kNextSourceNode.m_iX, kNextSourceNode.m_iY) &&
                                 kPlayerVis.IsRevealed(kMap.GetPlotIndex(kNextSourceNode.m_iX, kNextSourceNode.m_iY)))) {
                                obstacles.rivers.push_back(GameCore::Unit::Movement::PlotEntry(
                                    kMap.GetPlotIndex(kSourceNode.m_iX, kSourceNode.m_iY)));
                            }
                        }
                    }

                    if (bIsRevealed && uiIndex > 0) {
                        const Pathfinder::ResultNode& kNextSourceNode = pathList[uiIndex - 1];
                        if (kSourceNode.GetLocation() != kNextSourceNode.GetLocation()) {
                            if (!GameCore::Map::IsAdjacentPlotCoord(kSourceNode.GetLocation(), kNextSourceNode.GetLocation(),
                                                          iMapWidth, iMapHeight, bMapWrapX, bMapWrapY)) {
                                const auto* pkFromPlotPortal = kRouteManager.GetPortalAtPlot(kSourceNode.GetLocation());
                                const auto* pkToPlotPortal = kRouteManager.GetPortalAtPlot(kNextSourceNode.GetLocation());
                                if (pkFromPlotPortal && pkToPlotPortal) {
                                    const auto* pkArea = kRouteManager.GetSharedArea(
                                        kSourceNode.GetLocation(), kNextSourceNode.GetLocation());
                                    if (pkArea) {
                                        kDestNode.m_iPortalSource = static_cast<short>(
                                            kRouteManager.GetSourcePlotInArea(pkArea, pkFromPlotPortal->GetSourcePlots()));
                                        iNextNodePortalDestination = kRouteManager.GetSourcePlotInArea(
                                            pkArea, pkToPlotPortal->GetSourcePlots());
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return bResult;
}

} // namespace GameCore::Cache::Unit
#endif

#ifdef _MSC_VER
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
namespace GameCore::Cache::Unit {

bool Manager::GetReachableTargets(const GameCore::Player::ComponentID& id, int turns, PlotListWithTurns& plots,
                                  const CombatTypesArray* exclude, const CombatTypesArray* include) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    const auto& map = Context::GetMap();
    auto* unit = GameCore::Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID());
    if (unit && unit->GetLocation().IsValid()) {
        auto* formation = unit->GetFormation();
        GameCore::AI::Planning::PlotsOnly positions;
        positions.Initialize(unit, false, 1);
        Formation::Movement::BreadthFirstSearch(formation, positions, false, turns, 0x10);
        for (const auto& pos : positions) {
            auto* plot = map.GetPlot(pos);
            if (!plot) continue;
            auto* target = Combat::Manager::GetBestDefender(pos, PlayerTypes::NO_PLAYER, unit->GetOwner(), unit, 8);
            if (!target) continue;
            auto type = Combat::Manager::GetCombatType(unit, target);
            if (exclude && std::find(exclude->begin(), exclude->end(), type) != exclude->end()) continue;
            if (include && std::find(include->begin(), include->end(), type) == include->end()) continue;
            if (Rules::Combat::Get().CanAttackTarget(unit, target, type)) {
                auto loc = plot->GetLocation();
                plots.push_back(GameCore::Unit::Movement::PlotEntryWithTurns(map.GetPlotIndex(loc.x, loc.y), 1));
            }
        }
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return false;
}

} // namespace GameCore::Cache::Unit
#endif
