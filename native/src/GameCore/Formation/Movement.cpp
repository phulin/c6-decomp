#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/Formation/MovementPathFinder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Formation/UnitPathCacheData.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/LocalOptions/Functions.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "fastdelegate/FastDelegate4.inl"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include <functional>

namespace GameCore::Formation {

static uint MoveOptionsToPlacementValidateOptions(uint flags) {
    return ((flags & 4u) << 1) | ((flags >> 4) & 3u) | ((flags >> 6) & 0x80u);
}

void AddPathMetaData(GameCore::Pathfinder::ResultNodeArray & path,
                     const GameCore::Formation::Instance * formation) {
    const auto * map = Context::Globals::GetMap();
    const auto hidden = [map, formation](const GameCore::Pathfinder::ResultNode & node) {
        const auto location = node.GetLocation();
        if (!map->IsPlot(location)) return false;
        const auto * plot = map->GetPlot(location);
        return !Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(
            static_cast<uint>(plot->GetIndex()));
    };
    for (size_t i = path.size(); i > 0; --i) {
        if (hidden(path[i - 1])) {
            path[i - 1].SetFlag(1);
            if (i + 1 < path.size()) path[i].SetFlag(2);
            if (hidden(path.front())) path.front().SetFlag(1);
            break;
        }
    }
}

// Linux XP2 RVA 0x2948b90
bool Movement::GeneratePath(GameCore::Pathfinder::ResultNodeArray * output,
                            const Formation::Instance * formation,
                            const PlotCoord & destination, uint modifiers,
                            bool reuse, int * pathTurns) {
    auto * finder = Movement::GetInstance().AcquirePathFinder();
    finder->SetData(formation);
    if (!formation->m_bHasMoved.get()) modifiers |= 0x100;
    if (formation->GetDomain() == static_cast<DomainTypes>(0) &&
        formation->GetUnitCount() >= 2 &&
        (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2)) ||
         formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4)))) {
        modifiers |= 0x2000;
    }
    const bool found = finder->GeneratePathTo(formation, destination.x, destination.y,
                                               static_cast<int>(modifiers), reuse);
    if (output) {
        GameCore::Pathfinder::Instance::CopyPath(finder->GetLastNode(), *output);
        AddPathMetaData(*output, formation);
        if (pathTurns) {
            *pathTurns = 0x7fffffff;
            if (found && output->size()) *pathTurns = output->front().m_iData2;
        }
    } else if (pathTurns) {
        *pathTurns = 0x7fffffff;
        if (found) {
            *pathTurns = GameCore::Pathfinder::Instance::GetPathTurns(finder->GetLastNode());
        }
    }
    finder->ReleaseLock();
    return found;
}

// Linux XP2 RVA 0x2948d20
bool Movement::GeneratePath(Formation::Instance * formation, const PlotCoord & destination,
                            uint modifiers, bool reuse, int * pathTurns) {
    auto * finder = Movement::GetInstance().AcquirePathFinder();
    finder->SetData(formation);
    if (!formation->m_bHasMoved.get()) modifiers |= 0x100;
    if (formation->GetDomain() == static_cast<DomainTypes>(0) &&
        formation->GetUnitCount() >= 2 &&
        (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2)) ||
         formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4)))) {
        modifiers |= 0x2000;
    }
    const bool found = finder->GeneratePathTo(formation, destination.x, destination.y,
                                               static_cast<int>(modifiers), reuse);
    CopyAssignment(formation->m_kLastPathCacheLocation, destination);
    auto & output = formation->m_kLastPath.edit();
    GameCore::Pathfinder::Instance::CopyPath(finder->GetLastNode(), output);
    AddPathMetaData(output, formation);
    if (pathTurns) {
        *pathTurns = 0x7fffffff;
        if (found && output.size()) *pathTurns = output.front().m_iData2;
    }
    finder->ReleaseLock();
    return found;
}

// Linux XP2 RVA 0x2945f10
Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1), m_kPathFinders() {}

Movement Movement::ms_kInstance;

// Linux XP2 RVA 0x2142ae0
Movement & Movement::GetInstance() { return ms_kInstance; }

// Linux XP2 RVA 0x2945100
MovementPathFinder * Movement::AcquirePathFinder() {
    for (;;) {
        for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end(); ++itr) {
            auto * pkFinder = itr->get();
            if (pkFinder->TryLock()) return pkFinder;
        }
    }
}

// Linux XP2 RVA 0x2946400
int Movement::PathDest(int x, int y, const void *, GameCore::Pathfinder::Instance * finder) {
    if (finder->GetDestX() == x) {
        if (finder->GetDestY() == y) return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x21a3bc0
int Movement::TestMoveTo(Formation::Instance * formation, const Map::Plot::Instance * plot,
                         uint modifiers) {
    if (!plot) return 0;
    const PlotCoord location = plot->GetLocation();
    return TestMoveTo(formation, location, modifiers);
}

// Linux XP2 RVA 0x26b0db0
int Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray & outputPathList,
                         const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    return TestMoveTo(&outputPathList, formation, location, modifiers);
}

// Linux XP2 RVA 0x29482c0
int Movement::TestMoveTo(Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    if (formation->GetLocation() == location) return 0;
    auto * map = Context::Globals::GetMap();
    if (!map->IsPlot(location)) return 0;
    if (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1))) {
        PlotCoord outputLocation;
        std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
        if (Unit::Placement::IsValidLocation(formation, location, 1, &outputLocation,
                0x7fffffff, territoryCheck) == 1) {
            formation->ClearPathCache();
            return 1;
        }
        return 0;
    }
    if (!(modifiers & 0x10)) {
        const auto & visibility = Context::Globals::GetPlayerVisibility(formation->GetOwner());
        if (visibility.IsVisible(location)) {
            PlotCoord outputLocation;
            std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
            if (!Unit::Placement::IsValidLocation(formation, location, 0, &outputLocation,
                    0x7fffffff, territoryCheck)) {
                formation->ClearPathCache();
                return 0;
            }
        }
    }
    if (!UpdatePathCache(formation, location, modifiers)) return 0;
    const auto & path = formation->GetPathNodeArray();
    return path.size() ? path.front().GetTurns() : 0;
}

// Linux XP2 RVA 0x2948a30
int Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray * outputPathList,
                         const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    if (formation->GetLocation() == location) return 0;
    if (!Context::Globals::GetMap()->IsPlot(location)) return 0;
    if (formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1))) {
        PlotCoord outputLocation;
        std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
        return Unit::Placement::IsValidLocation(formation, location, 1, &outputLocation,
            0x7fffffff, territoryCheck) == 1;
    }
    if (!(modifiers & 0x10) && Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(location)) {
        PlotCoord outputLocation;
        std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
        if (!Unit::Placement::IsValidLocation(formation, location, 0, &outputLocation,
                0x7fffffff, territoryCheck)) return 0;
    }
    int turns = 0x7fffffff;
    return GeneratePath(outputPathList, formation, location, modifiers, false, &turns) ? turns : 0;
}

// Linux XP2 RVA 0x2948ce0
int Movement::TestMoveTo(const Formation::Instance * formation, const PlotCoord location,
                         uint modifiers) {
    PlotCoord copy(location);
    return TestMoveTo(static_cast<GameCore::Pathfinder::ResultNodeArray *>(nullptr),
                      formation, copy, modifiers);
}

// Linux XP2 RVA 0x2947680
int Movement::MoveTo(Formation::Instance * formation, const PlotCoord destination, uint modifiers) {
    int result = 0;
    if (!TestMoveTo(formation, destination, modifiers)) return result;
    auto * map = Context::Globals::GetMap();
    const auto * target = map->GetPlot(destination);
    const PlotCoord from = formation->GetLocation();
    const bool air = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1));
    const auto * first = air ? target : formation->GetPathFirstPlot();
    if (!first) return result;
    bool requeue = false;
    auto & path = formation->m_kLastPath.edit();
    if (path.size()) {
        if (!air && path.size() > 1 && path[path.size() - 2].GetTurns() > 1) return -1;
        if (!(modifiers & 0x10) && path.front().GetTurns() == 1) {
            PlotCoord outputLocation;
            std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                               const Definition::Unit *)> territoryCheck;
            if (Unit::Placement::IsValidLocation(formation, destination, 0, &outputLocation,
                                                  0x7fffffff, territoryCheck) != 1 &&
                !Combat::Manager::GetBestDefender(destination, static_cast<PlayerTypes>(-1),
                                                   formation->GetOwner(), nullptr, 0x101) &&
                !Combat::Manager::IsEnemyCity(destination, formation->GetOwner())) {
                PlotCoord attackLocation;
                std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                                   const Definition::Unit *)> attackTerritoryCheck;
                if (Unit::Placement::IsValidLocation(formation, destination, 1, &attackLocation,
                                                      0x7fffffff, attackTerritoryCheck) == 1) {
                    modifiers |= 0x10;
                }
            }
        }
        const uint placementOptions = (modifiers >> 4) & 1;
        const PlotCoord to = first->GetLocation();
        PlotCoord outputLocation;
        std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                           const Definition::Unit *)> territoryCheck;
        if (Unit::Placement::IsValidLocation(formation, to, placementOptions, &outputLocation,
                                              0x7fffffff, territoryCheck) != 1 &&
            formation->GetMovesRemaining() > GameCore::FixedPoint(0) &&
            formation->IncludesUnitOfDomain(static_cast<DomainTypes>(0)) && !first->IsWater()) {
            PlotCoord relaxedLocation;
            std::function<bool(const Map::Plot::Instance *, const Unit::Instance *,
                               const Definition::Unit *)> relaxedTerritoryCheck;
            if (Unit::Placement::IsValidLocation(formation, to, placementOptions | 0x80,
                                                  &relaxedLocation, 0x7fffffff,
                                                  relaxedTerritoryCheck) == 1) {
                Unit::InstanceArray units;
                formation->GetUnits(&units);
                for (auto unit = units.begin(); unit != units.end(); ++unit) {
                    if ((*unit)->GetDomain() != static_cast<DomainTypes>(0)) continue;
                    formation->RemoveUnit((*unit)->GetID());
                    Context::Globals::EditPlayer((*unit)->GetOwner()).EditFormations().Create((*unit)->GetID());
                    Unit::Placement::Set(*unit, (*unit)->GetLocation(), 1, 0);
                    if ((*unit)->GetOperationQueue().GetSize()) requeue = true;
                }
            }
        }
    }

    const PlotCoord to = first->GetLocation();
    const auto * fromPlot = map->GetPlot(from);
    const auto * toPlot = first;
    const int baseMoves = formation->GetBaseMoves(
        static_cast<DomainTypes>(toPlot->IsWater() ? 0 : -1));
    const auto maxMoves = GameCore::FixedPoint(formation->GetMaxMoves());
    const auto movesRemaining = formation->GetMovesRemaining();
    GameCore::FixedPoint cost;
    if (formation->CanAttack()) {
        cost = MovementCostNoZOC(formation, fromPlot, toPlot, target, baseMoves,
                                 maxMoves, movesRemaining, modifiers);
    } else {
        cost = MovementCost(formation, fromPlot, toPlot, target, baseMoves,
                            maxMoves, movesRemaining, modifiers);
    }
    if (formation->HasMoved() && cost > formation->GetMovesRemaining()) {
        Unit::Placement::CompleteMovement(formation);
        result = -1;
        if (requeue) {
            Unit::InstanceArray units;
            formation->GetUnits(&units);
            auto unit = units.begin();
            if (unit != units.end()) {
                Unit::Operations::Manager::Edit().Add(
                    *unit, Unit::Operations::MoveTo::MakeRequest(destination.x, destination.y,
                                                                 static_cast<int>(modifiers)),
                    static_cast<Unit::Operations::InsertMode>(0));
            }
        }
        return result;
    }

    uint validateOptions = MoveOptionsToPlacementValidateOptions(modifiers);
    if (first != target) validateOptions |= 8;
    const uint placed = Unit::Placement::Set(formation, to, 3, validateOptions);
    if (placed == 1) {
        if (formation->CanCapture()) {
            const auto & unitsAtPlot = map->GetUnits().GetUnits(to, formation->GetLocationLayer());
            auto & unitManager = Unit::Manager::Edit();
            for (uint i = unitsAtPlot.size(); i > 0; --i) {
                auto * unit = unitManager.EditUnit(unitsAtPlot[i - 1]);
                if (!unit || unit->IsDelayedDeath() || unit->IsCombat() || unit->GetDefinition()->IsSpy() ||
                    !Context::Globals::GetPlayer(formation->GetOwner()).IsAtWarWith(unit->GetOwner())) continue;
                auto * capturingUnit = formation->EditCombatUnit();
                if (!capturingUnit || static_cast<int>(Combat::Manager::TryCaptureUnit(
                        unit, capturingUnit, unit->GetLocation(), static_cast<UnitTypes>(-1), false,
                        Player::CityID())) != 0) continue;
                unitManager.Kill(unit, true, formation->GetOwner());
                Localization::String message;
                const Localization::String messageText = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                message = messageText;
                Localization::String summary;
                const Localization::String summaryText =
                    Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                summary = summaryText;
                summary << Unit::CManager::GetOwnerCivilizationAdjective(unit);
                summary << Unit::CManager::GetTypeName(unit);
                summary << Unit::CManager::GetOwnerCivilizationAdjective(capturingUnit);
                summary << Unit::CManager::GetTypeName(capturingUnit) << 0;
                Reporting::Notification::Send(
                    unit->GetOwner(), Reporting::Notification::Type(0x3f11d594), destination,
                    message, summary);
                if (unit->GetReligion().GetReligiousStrength() > 0) {
                    Context::Globals::EditPlayer(formation->GetOwner()).EditReligion().ApplyReligiousCombatImpact(
                        static_cast<ReligionTypes>(-1), unit->GetReligion().GetReligionType(),
                        formation->GetLocation(), formation->GetOwner(), true);
                }
            }
        }
        formation->ChangeMovesRemaining(-cost);
        const bool moveComplete = first == target || cost > formation->GetMovesRemaining();
        MoveChildren(formation, from, to, moveComplete);
        formation->UpdateAttributes();
        formation->SetHasMoved(true);
        const bool inZOC = IsInZOC(formation);
        if (formation->m_bHasMovedIntoZOC.get() != inZOC) {
            formation->SetHasMovedIntoZOC(inZOC);
        }
        if (requeue) {
            Unit::InstanceArray units;
            formation->GetUnits(&units);
            auto unit = units.begin();
            if (unit != units.end()) {
                Unit::Operations::Manager::Edit().Add(
                    *unit, Unit::Operations::MoveTo::MakeRequest(destination.x, destination.y,
                                                                 static_cast<int>(modifiers)),
                    static_cast<Unit::Operations::InsertMode>(0));
            }
        }
        if (moveComplete) Unit::Placement::CompleteMovement(formation);
    }
    if (path.size() == 0) return 1;
    result = placed == 1 ? path.front().m_iData2 : 0;
    if (placed == 1 && path.size() >= 3) {
        path.pop_back();
    } else {
        formation->ClearPathCache();
    }
    return result;
}

// Linux XP2 RVA 0x2948820
bool Movement::UpdatePathCache(Formation::Instance * formation, const PlotCoord & destination,
                               uint modifiers) {
    const auto * pkMap = Context::Globals::GetMap();
    if (formation->IsEvaluatingOperation()) {
        const auto & kLastPath = formation->m_kLastPath.get();
        if (kLastPath.size() >= 2) {
            if (kLastPath[0].GetFlag(1)) {
                const auto * pkPathDest = pkMap->GetPlot(kLastPath[0].m_iX, kLastPath[0].m_iY);
                if (pkPathDest && Context::Globals::GetPlayerVisibility(formation->GetOwner()).IsVisible(
                        static_cast<uint>(pkPathDest->GetIndex()))) {
                    const PlotCoord kPathLocation = pkPathDest->GetLocation();
                    if (GeneratePath(formation, kPathLocation, modifiers, false, nullptr)) return true;
                    if (destination != kPathLocation &&
                        GeneratePath(formation, destination, modifiers, false, nullptr)) return true;
                }
            }
            if (!kLastPath[kLastPath.size() - 2].GetFlag(1)) return true;
            const auto * pkPathNode = kLastPath.GetTurnDest(1);
            if (!pkPathNode) {
                return GeneratePath(formation, destination, modifiers, false, nullptr);
            }
            const PlotCoord kTurnLocation = pkPathNode->GetLocation();
            const auto * pkTurnDest = pkMap->GetPlot(kTurnLocation);
            if (!pkTurnDest) return false;
            if (GeneratePath(formation, kTurnLocation, modifiers, false, nullptr)) return true;
            if (destination != kTurnLocation) {
                return GeneratePath(formation, destination, modifiers, false, nullptr);
            }
            return false;
        }
        if (formation->m_kLastPathCacheLocation.get() != destination) {
            return GeneratePath(formation, destination, modifiers, false, nullptr);
        }
        return false;
    }
    return GeneratePath(formation, destination, modifiers, false, nullptr);
}

// Linux XP2 RVA 0x29485a0
bool Movement::MoveChildren(Formation::Instance * formation, const PlotCoord,
                            const PlotCoord & destination, bool moveComplete) {
    bool bChildMoved = false;
    const auto * pkMap = Context::Globals::GetMap();
    auto & kPlayer = Context::Globals::GetPlayer(formation->GetOwner());
    const uint uiCount = formation->GetUnitCount();
    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
        auto * pkParentUnit = kPlayer.GetUnits().Find(formation->GetUnitID(uiIndex));
        if (pkParentUnit) {
            const ObjectPairing::IDArray kChildArray =
                ObjectPairing::Manager::GetInstance().GetChildren(pkParentUnit->GetComponentID());
            auto it = kChildArray.begin();
            while (it != kChildArray.end()) {
                if (it->GetType() == GameCore::Player::ComponentID::UNIT) {
                    const auto & pkPlayer = Context::Globals::GetPlayer(pkParentUnit->GetOwner());
                    const auto & pkPlayerUnits = pkPlayer.GetUnits();
                    auto * pkChildUnit = pkPlayerUnits.Find(it->GetID());
                    if (pkChildUnit) {
                        if (pkChildUnit->GetActivityType() ==
                            static_cast<GameCore::UnitActivityTypes>(0x5ff1bbdf)) {
                            const int iRange = pkChildUnit->GetMaxMoves();
                            if (pkMap->GetPlotDistance(pkChildUnit->GetLocation(), destination) > iRange) {
                                Unit::Manager::Edit().ReBaseUnit(pkChildUnit, pkChildUnit->GetLocation(),
                                                                 pkParentUnit->GetLocation(), true);
                            }
                        } else {
                            Unit::Placement::Set(pkChildUnit, destination, 0xa, 0);
                        }
                        bChildMoved = true;
                        if (moveComplete) Unit::Placement::CompleteMovement(pkChildUnit);
                    }
                }
                ++it;
            }
        }
    }
    return bChildMoved;
}

// Linux XP2 RVA 0x2948fc0
int Movement::PathHeuristic(int fromX, int fromY, int toX, int toY, GameCore::FixedPoint cost) {
    GameCore::FixedPoint zero(0);
    int factor = 1000;
    if (cost < zero) {
        factor = 1000;
    } else {
        const int integerCost = cost.AsInt();
        if (integerCost < 1001) factor = integerCost;
    }
    return m_pkParent->GetPlotDistance(fromX, fromY, toX, toY) * factor;
}

// Linux XP2 RVA 0x2946440
int Movement::PathDestValid(int x, int y, const void * pointer, GameCore::Pathfinder::Instance * finder) {
    auto * pkCacheData = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const auto * pkFormation = static_cast<const Formation::Instance *>(pointer);
    if (!pkFormation) return 1;
    if ((pkCacheData->m_uiModifiers & 0x4000) &&
        !pkCacheData->GetPlayerVisibility().IsVisible(x, y)) return 1;
    PlotCoord kLocation(x, y);
    PlotCoord kOutputLocation;
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> kTerritoryCheck;
    return Unit::Placement::IsValidLocation(
        pkFormation, kLocation, MoveOptionsToPlacementValidateOptions(finder->GetInfo()),
        &kOutputLocation, 0x7fffffff, kTerritoryCheck) == 1;
}

// Linux XP2 RVA 0x2947510
int Movement::PathNodeExtraChildrenCount(GameCore::Pathfinder::WorkingNode * node,
                                         GameCore::Pathfinder::Instance * finder) {
    if (static_cast<UnitPathCacheData *>(finder->GetScratchBuffer())->IncludesNavalUnit()) return 0;
    const auto * portal = Map::Route::Manager::Get().GetPortalAtPlot(node->m_iX, node->m_iY);
    return portal ? static_cast<int>(portal->GetExitCount()) : 0;
}

// Linux XP2 RVA 0x2947550
int Movement::PathNodeGetExtraChildren(GameCore::Pathfinder::WorkingNode * node, int index,
                                       int & x, int & y, GameCore::Pathfinder::Instance *) {
    const auto * portal = Map::Route::Manager::Get().GetPortalAtPlot(node->m_iX, node->m_iY);
    if (!portal || static_cast<int>(portal->GetExitCount()) <= index) return 0;
    const auto location = portal->GetExitPlotLocation(index);
    x = location.x;
    y = location.y;
    return 1;
}

// Linux XP2 RVA 0x2945c40
int Movement::PathAdd(GameCore::Pathfinder::WorkingNode * parent,
                      GameCore::Pathfinder::WorkingNode * node, int data,
                      const void * pointer, GameCore::Pathfinder::Instance * finder) {
    if (data != 5) {
        CalculateMovementPoints(parent, node, pointer, finder);
        auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
        node->m_xData1 = cache->GetLastMovementRemaining();
        node->m_iData2 = cache->GetLastMovementTurns();
        node->m_xExitCost = cache->GetLastMovementExitCost();
    }
    return 1;
}

// Linux XP2 RVA 0x29455e0
int Movement::PathNodeAdd(GameCore::Pathfinder::WorkingNode *,
                          GameCore::Pathfinder::WorkingNode * node, int data,
                          const void *, GameCore::Pathfinder::Instance * finder) {
    if (static_cast<uint>(data) > 1) return 1;
    if (!(node->m_xData1 > GameCore::FixedPoint(0))) return 1;
    if (finder->IsPathDest(node->m_iX, node->m_iY)) return 1;
    if (!(finder->GetInfo() & 4)) return 1;
    if (!m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY)->IsMountain() &&
        !m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY)->IsCanyon()) return 1;
    auto * partial = static_cast<GameCore::Pathfinder::TwoLayer *>(finder)->GetPartialMoveNode(
        node->m_iX, node->m_iY);
    partial->m_xData1 = 0;
    partial->m_iData2 = node->m_iData2;
    partial->m_iHeuristicCost = node->m_iHeuristicCost;
    GameCore::FixedPoint scale(1000);
    const auto stepCost = node->m_xData1 * scale;
    partial->m_xKnownCost = node->m_xKnownCost.AddClamped(stepCost, nullptr);
    partial->m_xTotalCost = node->m_xTotalCost;
    partial->m_xExitCost = node->m_xExitCost;
    partial->m_iX = node->m_iX;
    partial->m_iY = node->m_iY;
    partial->m_pParent = node->m_pParent;
    partial->m_eListType = static_cast<GameCore::Pathfinder::ListType>(0);
    partial->m_kCostCacheData = node->m_kCostCacheData;
    finder->AddToOpen(partial);
    return 1;
}

// Linux XP2 RVA 0x2946a80
int Movement::PathValid(GameCore::Pathfinder::WorkingNode * parent,
                        GameCore::Pathfinder::WorkingNode * node, int data,
                        const void * pointer, GameCore::Pathfinder::Instance * finder) {
    PathNodeInitializeCache(parent, node, data, pointer, finder);
    CalculateMovementPoints(parent, node, pointer, finder);
    if (!parent) return 1;
    const PlotCoord location(node->m_iX, node->m_iY);
    auto & cache = *static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const auto & child = node->m_kCostCacheData;
    if (location == cache.m_kStartLocation || child.bBlockEntry) return 0;
    const PlotCoord fromLocation(parent->m_iX, parent->m_iY);
    const auto * from = m_pkParent->GetPlotUnchecked(fromLocation);
    const bool manual = cache.IsHuman() && !cache.IsAutomated();
    const bool unrestricted = (finder->GetInfo() & 4) != 0;
    int nextTurn = -1;
    bool obstruction = false;
    auto * current = node;
    int turn = cache.GetLastMovementTurns();
    bool first = true;
    while (current) {
        const bool destination = finder->IsPathDest(current->m_iX, current->m_iY);
        const auto & stop = current->m_kCostCacheData;
        if ((nextTurn != -1 || destination) && (turn != nextTurn || obstruction)) {
            if (stop.bPlotVisibleToTeam) {
                if (!(stop.bContainsVisibleEnemyCity && cache.CanAttack()) &&
                    stop.GetNumFriendlyUnitsOfType() >= cache.m_uiUnitPlotLimit &&
                    !unrestricted && (!(finder->GetInfo() & 0x1000) || turn < 2)) {
                    if (destination) finder->SetAbort(true);
                    return 0;
                }
                if ((stop.bIsMountain || stop.bIsCanyon) &&
                    (!stop.bCanEndTurnOnTerrain || (!unrestricted && !manual))) return 0;
                if ((finder->GetInfo() & 0x80) && stop.bIsWater) return 0;
            }
            if (!unrestricted && stop.bContainsVisibleOtherFriendlyTeamCity) return 0;
        }
        obstruction = stop.bContainsVisibleEnemyCity ||
            (stop.bContainsVisibleEnemy && stop.bContainsVisibleEnemyDefender);
        nextTurn = turn;
        current = first ? parent : current->m_pParent;
        first = false;
        if (current) turn = current->m_iData2;
    }

    const auto & previous = parent->m_kCostCacheData;
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    if (child.bIsRevealedToTeam && (cache.IncludesLandUnit() || cache.IncludesNavalUnit())) {
        if (cache.IncludesLandUnit() && child.bIsWater != previous.bIsWater) {
            if (child.bIsWater) {
                if (!Rules::Movement::Get().CanEmbarkTo(formation, from,
                        m_pkParent->GetPlotUnchecked(location), true)) return 0;
            } else if (!Rules::Movement::Get().CanDisembarkTo(formation, from,
                           m_pkParent->GetPlotUnchecked(location), true,
                           (finder->GetInfo() & 0x2000) != 0)) return 0;
        } else if (!child.bCanEnterTerrain) {
            return 0;
        }
    }
    if (cache.GetDomainType() != static_cast<DomainTypes>(1)) {
        const bool attack = cache.CanAttack() &&
            ((finder->GetInfo() & 0x10)
                ? finder->GetDestX() == -9999 || finder->GetDestY() == -9999 ||
                    finder->IsPathDest(node->m_iX, node->m_iY)
                : (finder->GetInfo() & 0x1000) && cache.GetLastMovementTurns() > 1);
        if (!attack && (child.bContainsVisibleEnemyCity || child.bContainsVisibleEnemyOutpost ||
                        child.bContainsVisibleEnemy)) return 0;
        if (cache.CanAttack() && !unrestricted && child.bContainsVisibleEnemy &&
            Map::IsAdjacentPlotCoord(cache.m_kStartLocation, location,
                m_pkParent->GetGridWidth(), m_pkParent->GetGridHeight(),
                m_pkParent->IsWrapX(), m_pkParent->IsWrapY()) &&
            child.bContainsVisibleEnemyDefender && previous.bIsAtFriendlyLimit) return 0;
    }
    const PlayerTypes territory = from->GetOwner();
    if (territory != static_cast<PlayerTypes>(-1)) {
        const auto & diplomacy = Context::Globals::GetPlayer(cache.GetOwner()).GetDiplomacy();
        if ((finder->GetInfo() & 2) && diplomacy.IsAtWarWith(territory)) return 0;
        if (cache.GetBarbarianTribeIndex() >= 0 && Barbarian::ClansManager::IsActive()) {
            const auto * tribe = Barbarian::Manager::Get().GetTribe(cache.GetBarbarianTribeIndex());
            if (tribe && tribe->GetPlayerBribeTurnsRemaining(territory) > 0) return 0;
        }
    }
    const auto & player = Context::Globals::GetPlayer(cache.GetOwner());
    const bool influenced = player.GetInfluenceMap().GetInfluence(location) > 0;
    if (((finder->GetInfo() & 8) || cache.IsAutomated()) && parent->m_iData2 <= 1 && influenced)
        return 0;
    if ((finder->GetInfo() & 0x8000) && parent->m_iData2 <= 1 && child.bIsWater && influenced)
        return 0;
    if (!(finder->GetInfo() & 1) || fromLocation == cache.m_kStartLocation) return 1;
    if (!previous.bIsRevealedToTeam) return 0;
    if (territory == cache.GetOwner() || territory == static_cast<PlayerTypes>(-1)) return 1;
    const auto & foreignDiplomacy = Context::Globals::GetPlayer(territory).GetDiplomacy();
    return !foreignDiplomacy.CanEnforceBorders() || foreignDiplomacy.IsAtWarWith(cache.GetOwner()) ||
        player.GetDiplomacy().HasOpenBordersFrom(territory);
}

// Linux XP2 RVA 0x2945160
int Movement::BreadthFirstPathValid(GameCore::Pathfinder::WorkingNode * parent,
                                    GameCore::Pathfinder::WorkingNode * node, int data,
                                    const void * pointer,
                                    GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    PathNodeInitializeCache(parent, node, data, pointer, finder);
    CalculateMovementPoints(parent, node, pointer, finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (parent && parent->m_kCostCacheData.bContainsVisibleEnemyDefender) return 0;
    bool forcedStop = false;
    const PlotCoord location(node->m_iX, node->m_iY);
    if (const auto * plot = m_pkParent->GetPlotUnchecked(location)) {
        const auto districtType = plot->GetCityAttributes().GetDistrictType();
        if (districtType != static_cast<DistrictTypes>(-1) &&
            Context::Globals::GetPlayer(cache->GetOwner()).GetDiplomacy().IsAtWarWith(
                plot->GetOwner())) {
            const auto * districtDefinition = Definitions::GetDistrictDefinitions().At(
                static_cast<uint>(districtType));
            if (districtDefinition) {
                const auto hitPoints = districtDefinition->GetHitPoints();
                forcedStop = hitPoints.IsValid() && hitPoints.Get() > 0;
            }
        }
        if (!forcedStop && plot->IsUnit() && !(finder->GetInfo() & 0x200)) {
            const auto & occupants = m_pkParent->GetUnits().GetUnits(location, cache->m_uiLayerID);
            for (const auto & occupant : occupants) {
                if (!Context::Globals::GetPlayer(cache->GetOwner()).GetDiplomacy().IsAtWarWith(
                        occupant.GetOwner())) continue;
                const auto * unit = Unit::CManager::GetUnit(occupant);
                if (unit && unit->IsCombat()) forcedStop = true;
            }
        }
    }
    if (forcedStop) {
        cache->m_xLastMovementCost = cache->GetLastMovementCost() +
                                     cache->GetLastMovementRemaining();
        cache->m_xLastMovementRemaining = 0;
        cache->m_xLastMovementExitCost = 0;
    }
    if (parent && !(finder->GetInfo() & 0x200) &&
        !(parent->m_iX == cache->m_kStartLocation.x &&
          parent->m_iY == cache->m_kStartLocation.y)) {
        const auto * from = m_pkParent->GetPlotUnchecked(parent->m_iX, parent->m_iY);
        if (!forcedStop && !IsSlowedByZOC(static_cast<const Formation::Instance *>(pointer),
                                          nullptr, from, nullptr)) return 0;
    }
    const int turns = cache->GetLastMovementTurns();
    if (turns > finder->m_searchTurns) return 0;
    if (turns == finder->m_searchTurns &&
        cache->GetLastMovementRemaining() < GameCore::FixedPoint(finder->m_searchMovesRemaining))
        return 0;
    return PathValid(parent, node, data, pointer, finder);
}

// Linux XP2 RVA 0x2946520
GameCore::FixedPoint Movement::PathCost(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int, const void * pointer, GameCore::Pathfinder::Instance * finder) {
    const auto * from = m_pkParent->GetPlotUnchecked(parent->m_iX, parent->m_iY);
    const auto * to = m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    CalculateMovementPoints(parent, node, pointer, finder);

    GameCore::FixedPoint score = cache->GetLastMovementCost() * GameCore::FixedPoint(1000);
    const uint modifiers = finder->GetInfo();
    const bool explore = (modifiers & 0x40) != 0;
    const bool revealed = node->m_kCostCacheData.bIsRevealedToTeam;
    const bool water = to->IsWater();
    GameCore::FixedPoint zero(0);
    if (cache->GetLastMovementRemaining() <= zero) {
        score += GameCore::FixedPoint(4);
        if (revealed) {
            if (cache->IncludesLandUnit() && !from->IsWater() && water &&
                !Rules::Movement::Get().CanEmbarkTo(
                    static_cast<const Formation::Instance *>(pointer), from, to, true)) {
                score += GameCore::FixedPoint(1000000);
            }
            if (cache->IncludesLandUnit() && from->IsWater() && !water &&
                !Rules::Movement::Get().CanDisembarkTo(
                    static_cast<const Formation::Instance *>(pointer), from, to, true,
                    (modifiers & 0x2000) != 0)) {
                score += GameCore::FixedPoint(1000000);
            }
            if (explore && !to->IsHills()) score += GameCore::FixedPoint(300);
            const uint unitLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
            if (unitLimit && !(modifiers & 4)) {
                const auto & occupants = m_pkParent->GetUnits().GetUnits(to->GetLocation(), cache->m_uiLayerID);
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        static_cast<const Formation::Instance *>(pointer), occupants, false) >= unitLimit) {
                    score += GameCore::FixedPoint(1000000);
                }
            }
            if (to->IsMountain() && (!cache->IsHuman() || cache->IsAutomated()))
                score += GameCore::FixedPoint(1000000);
            if (to->IsCanyon() && (!cache->IsHuman() || cache->IsAutomated()))
                score += GameCore::FixedPoint(1000000);
            if (to->GetOwner() != cache->GetOwner()) score += GameCore::FixedPoint(3);
        }
    }
    if (explore) {
        const PlotCoord location = to->GetLocation();
        const auto & visibility = cache->GetPlayerVisibility();
        const unsigned int count = visibility.GetAdjacentNonRevealedCount(location);
        const unsigned int unseen = !visibility.IsRevealed(location);
        score += GameCore::FixedPoint(static_cast<int>(7u - count - unseen) * 10);
    }
    if (revealed && cache->IncludesLandUnit() && water &&
        (!cache->IsHuman() || cache->IsAutomated())) {
        score += GameCore::FixedPoint(1000);
    }
    score += GameCore::FixedPoint(revealed || explore ? 2 : 3);
    return score;
}

// Linux XP2 RVA 0x2945150
int Movement::BreadthFirstPathDest(int, int, const void *, GameCore::Pathfinder::Instance *) { return 0; }

// Linux XP2 RVA 0x2949730
int Movement::BreadthFirstPathHeuristic(int, int, int, int, GameCore::FixedPoint) { return 0; }

// Linux XP2 RVA 0x2949850
void Movement::ApplyMovementRules(GameCore::Formation::MovementCost::Values & values) {
    auto & rules = Rules::Movement::Get();
    rules.ToPlotCity(values);
    rules.ToPlotTerrain(values);
    rules.ToPlotFeature(values);
    rules.ToPlotImprovement(values);
    rules.AlongRoute(values);
    rules.CrossingRiver(values);
    rules.CrossingPortal(values);
    rules.Embarking(values);
    rules.Disembarking(values);
}

// Linux XP2 RVA 0x2948430
GameCore::FixedPoint Movement::MovementCostNoZOC(
    const Formation::Instance * formation, const Map::Plot::Instance * from,
    const Map::Plot::Instance * to, const Map::Plot::Instance *, int baseMoves,
    GameCore::FixedPoint maxMoves, GameCore::FixedPoint movesRemaining, uint) {
    GameCore::FixedPoint exitMoves(0);
    GameCore::Formation::MovementCost::Values values(
        formation, from, to, baseMoves, maxMoves, movesRemaining, exitMoves,
        static_cast<decltype(GameCore::Formation::MovementCost::Values().eInZOC)>(1));
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

// Linux XP2 RVA 0x29484e0
GameCore::FixedPoint Movement::MovementCost(
    const Formation::Instance * formation, const Map::Plot::Instance * from,
    const Map::Plot::Instance * to, const Map::Plot::Instance * finalDestination,
    int baseMoves, GameCore::FixedPoint maxMoves, GameCore::FixedPoint movesRemaining,
    uint modifiers) {
    GameCore::FixedPoint exitMoves(0);
    GameCore::Formation::MovementCost::Values values(
        formation, from, to, baseMoves, maxMoves, movesRemaining, exitMoves,
        static_cast<decltype(GameCore::Formation::MovementCost::Values().eInZOC)>(0));
    return MovementCost(values, finalDestination, modifiers);
}

// Linux XP2 RVA 0x2949170
GameCore::FixedPoint Movement::MovementCost(
    GameCore::Formation::MovementCost::Values & values,
    const Map::Plot::Instance * finalDestination, uint modifiers) {
    if (!(modifiers & 0x800) &&
        (static_cast<int>(values.eInZOC) == 2 ||
         (static_cast<int>(values.eInZOC) == 0 &&
          IsSlowedByZOC(values.pFormation, values.pkFromPlot,
                        values.pkToPlot, finalDestination)))) {
        GameCore::FixedPoint zero(0);
        if (values.xMovesRemaining > zero) {
            values.UpdateHardMinimumCost(values.xMovesRemaining);
        } else {
            values.UpdateHardMinimumCost(values.xExitMoves);
        }
    } else {
        values.UpdateHardMinimumCost(values.GetToPlotExitCost());
    }
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

// Linux XP2 RVA 0x2949740
bool Movement::IsSlowedByZOC(const Formation::Instance * formation,
                              const Map::Plot::Instance *,
                              const Map::Plot::Instance * to,
                              const Map::Plot::Instance * finalDestination) {
    if (formation->IgnoresZOC()) return false;
    const PlayerTypes player = formation->GetOwner();
    const DomainTypes domain = formation->GetDomain();
    const ReligionTypes religion = formation->GetReligionType();
    const PlotCoord location = to->GetLocation();
    const uint layer = formation->GetLocationLayer();
    const LayeredPlotCoord layeredLocation(location, layer);
    auto * map = Context::Globals::GetMap();
    const auto & occupants = map->GetUnits().GetUnits(layeredLocation);
    const auto unitLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    const bool full = Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, occupants, false) >= unitLimit;
    return Rules::Movement::Get().IsInEnemyZOC(
        player, domain, religion, layeredLocation, finalDestination, full);
}

// Linux XP2 RVA 0x2949060
bool Movement::IsSlowedByZOC(const Formation::Instance * formation,
                              const Map::Plot::Instance *,
                              const Map::Plot::Instance * to,
                              const Map::Plot::Instance * finalDestination,
                              GameCore::Pathfinder::Instance * finder) {
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (cache->IgnoresZOC()) return false;
    const auto location = to->GetLocation();
    const LayeredPlotCoord layeredLocation(location, cache->m_uiLayerID);
    auto * map = Context::Globals::GetMap();
    const auto & occupants = map->GetUnits().GetUnits(layeredLocation);
    const bool full = Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, occupants, false) >=
                      Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    return Rules::Movement::Get().IsInEnemyZOC(cache->GetOwner(), cache->GetDomainType(),
        cache->GetReligion(), layeredLocation, finalDestination, full);
}

// Linux XP2 RVA 0x29487d0
bool Movement::IsInZOC(const Formation::Instance * formation) {
    auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(formation->GetLocation());
    return plot && IsSlowedByZOC(formation, nullptr, plot, nullptr);
}

// Linux XP2 RVA 0x2947610
void Movement::SetMaxPathFinders(uint maxPathFinders) {
    m_uiMaxPathFinders = maxPathFinders > 1 ? maxPathFinders : 1;
}

// Linux XP2 RVA 0x2947620
void Movement::Uninitialize() {
    m_kPathFinders.clear();
}

// Linux XP2 RVA 0x2947500
void Movement::PathUninitialize(const void *, GameCore::Pathfinder::Instance *) {}

// Linux XP2 RVA 0x2947210
void Movement::PathInitialize(const void * pointer, GameCore::Pathfinder::Instance * finder) {
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    cache->m_ePlayerID = formation->GetOwner();
    cache->m_bIncludesLandUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(2));
    cache->m_bIncludesNavalUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(0));
    cache->m_bIncludesAirUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(1));
    cache->m_bIncludesHoverUnit = formation->IncludesUnitOfDomain(static_cast<DomainTypes>(4));
    cache->m_eReligion = formation->GetReligionType();
    cache->m_bIgnoresZOC = formation->IgnoresZOC();
    cache->m_iBarbarianTribeIndex = formation->GetBarbarianTribeIndex();
    cache->m_bIsEmbarked = false;
    cache->m_bIsAutomated = false;
    cache->m_bCanAttack = false;
    cache->m_iMaxMoves = 0x7fffffff;
    cache->m_pkPlayerVisibility = &m_pkParent->GetPlayerVisibility(cache->m_ePlayerID);
    cache->m_uiUnitPlotLimit = Context::Globals::GetParameters()->PLOT_UNIT_LIMIT();
    cache->m_kStartLocation = formation->GetLocation();
    cache->m_pkFinalDestination = m_pkParent->GetPlot(finder->GetDestX(), finder->GetDestY());
    auto & player = Context::Globals::GetPlayer(cache->m_ePlayerID);
    cache->m_bIsHuman = player.IsHuman();
    cache->m_uiModifiers = finder->GetInfo();
    cache->m_pkLastCostSource = nullptr;
    cache->m_pkLastCostDest = nullptr;
    cache->m_xLastMovementCost = 0;
    cache->m_xLastMovementRemaining = 0;
    cache->m_xLastMovementExitCost = 0;
    cache->m_iLastMovementTurns = 0;
    for (int i = 0; i < 5; ++i) cache->m_aBaseMoves[i] = 0x7fffffff;
    for (uint i = 0; i < formation->GetUnitCount(); ++i) {
        const auto * unit = player.GetUnits().Find(formation->GetUnitID(i));
        if (!unit) continue;
        cache->m_bIsEmbarked |= unit->IsEmbarked();
        cache->m_bIsAutomated |= unit->IsAutomated();
        cache->m_bCanAttack |= unit->CanAttack();
        if (cache->m_iMaxMoves >= unit->GetMaxMoves()) cache->m_iMaxMoves = unit->GetMaxMoves();
        for (int domain = 0; domain < 5; ++domain) {
            if (cache->m_aBaseMoves[domain] >= unit->GetBaseMoves(static_cast<DomainTypes>(domain)))
                cache->m_aBaseMoves[domain] = unit->GetBaseMoves(static_cast<DomainTypes>(domain));
        }
    }
    if (cache->IncludesNavalUnit() || cache->IsEmbarked()) {
        cache->m_eDomainType = static_cast<DomainTypes>(0);
    } else if (cache->IncludesLandUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(2);
    } else if (cache->IncludesAirUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(1);
    } else if (cache->IncludesHoverUnit()) {
        cache->m_eDomainType = static_cast<DomainTypes>(4);
    }
    cache->m_uiLayerID = formation->GetLocationLayer();
    cache->m_xStartingMovementRemaining = formation->GetMovesRemaining();
}

// Linux XP2 RVA 0x2949230
void Movement::PathNodeInitializeCache(GameCore::Pathfinder::WorkingNode * parent,
                                       GameCore::Pathfinder::WorkingNode * node, int,
                                       const void * pointer,
                                       GameCore::Pathfinder::Instance * finder) {
    auto & nodeCache = node->m_kCostCacheData;
    if (nodeCache.bInitialized) return;
    const PlotCoord location(node->m_iX, node->m_iY);
    const auto * plot = m_pkParent->GetPlotUnchecked(location);
    const auto * formation = static_cast<const Formation::Instance *>(pointer);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const auto & units = m_pkParent->GetUnits().GetUnits(location, cache->m_uiLayerID);
    nodeCache.bInitialized = true;
    nodeCache.bPlotVisibleToTeam = cache->GetPlayerVisibility().IsVisible(
        static_cast<uint>(plot->GetIndex()));
    int friendly = Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false);
    if (location == formation->GetLocation()) --friendly;
    nodeCache.SetNumFriendlyUnitsOfType(static_cast<uint>(friendly));
    nodeCache.bIsMountain = plot->IsMountain();
    nodeCache.bIsCanyon = plot->IsImpassable() && !nodeCache.bIsMountain;
    nodeCache.bIsWater = plot->IsWater();
    PlotCoord outputLocation;
    std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
    nodeCache.bCanEnterTerrain = Unit::Placement::IsValidLocation(
        formation, location, 1, &outputLocation, 0x7fffffff, territoryCheck) == 1;
    nodeCache.bCanEndTurnOnTerrain = nodeCache.bCanEnterTerrain;
    nodeCache.bIsRevealedToTeam = cache->GetPlayerVisibility().IsRevealed(
        static_cast<uint>(plot->GetIndex()));
    nodeCache.bIsAtFriendlyLimit = nodeCache.GetNumFriendlyUnitsOfType() >= cache->m_uiUnitPlotLimit;
    nodeCache.bContainsVisibleOtherFriendlyTeamCity = false;
    nodeCache.bContainsVisibleEnemyCity = false;
    nodeCache.bContainsVisibleOtherFriendlyTeamOutpost = false;
    nodeCache.bContainsVisibleEnemyOutpost = false;
    nodeCache.bContainsVisibleEnemy = false;
    nodeCache.bContainsVisibleEnemyDefender = false;
    nodeCache.bBlockEntry = false;
    if (nodeCache.bPlotVisibleToTeam) {
        const auto & city = plot->GetCityAttributes();
        if (city.IsCity()) {
            const auto cityOwner = city.GetWorkingCity().GetOwner();
            if (cityOwner != static_cast<PlayerTypes>(-1) && cityOwner != cache->GetOwner()) {
                const bool atWar = Context::Globals::GetPlayer(cache->GetOwner())
                    .GetDiplomacy().IsAtWarWith(cityOwner);
                nodeCache.bContainsVisibleEnemyCity = atWar;
                nodeCache.bContainsVisibleOtherFriendlyTeamCity = !atWar;
            }
        }
        const auto districtID = city.GetDistrict();
        if (districtID.IsValid()) {
            const auto * district = City::CManager::GetDistrict(districtID);
            if (district && district->IsDefensible() && district->GetOwner() != cache->GetOwner()) {
                const bool atWar = Context::Globals::GetPlayer(cache->GetOwner())
                    .GetDiplomacy().IsAtWarWith(district->GetOwner());
                nodeCache.bContainsVisibleEnemyOutpost = atWar;
                nodeCache.bContainsVisibleOtherFriendlyTeamOutpost = !atWar;
            }
        }
        bool defender = false;
        nodeCache.bContainsVisibleEnemy = Unit::Placement::HasVisibleEnemyUnit(
            formation, units, &defender);
        nodeCache.bContainsVisibleEnemyDefender = defender;
        const auto feature = plot->GetFeature();
        if (feature.IsValid()) {
            const auto * definition = Definitions::GetFeatureDefinitions().At(
                static_cast<uint>(feature.GetType()));
            if (definition) {
                const auto & movements = definition->GetUnitMovements();
                if (movements.GetCount()) {
                    const auto * movement = movements.At(0);
                    nodeCache.bBlockEntry = !movement->IsAllowPassthrough() &&
                        !(movement->IsAllowDestination() &&
                          finder->GetDestX() == node->m_iX && finder->GetDestY() == node->m_iY);
                } else if (definition->GetDangerValue() > 0 &&
                           finder->GetDestX() != node->m_iX &&
                           finder->GetDestY() != node->m_iY) {
                    nodeCache.bBlockEntry = !cache->IsHuman() || cache->IsAutomated();
                }
            }
        }
    }
    nodeCache.bLastRevealedIsWater =
        (nodeCache.bIsRevealedToTeam || (parent && parent->m_kCostCacheData.bIsRevealedToTeam))
            ? nodeCache.bIsWater
            : parent && parent->m_kCostCacheData.bLastRevealedIsWater;
}

// Linux XP2 RVA 0x2945570
void Movement::CustomMovesRemainingPathInitialize(const void * pointer,
                                                   GameCore::Pathfinder::Instance * finder) {
    PathInitialize(pointer, finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    cache->m_xStartingMovementRemaining =
        static_cast<const Formation::Instance *>(pointer)->GetMaxMoves();
}

// Linux XP2 RVA 0x2945790
void Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode * parent,
                                       GameCore::Pathfinder::WorkingNode * node,
                                       const void * pointer,
                                       GameCore::Pathfinder::Instance * finder) {
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    if (cache->m_pkLastCostSource == parent && cache->m_pkLastCostDest == node) return;
    if (!parent) {
        cache->m_pkLastCostSource = nullptr;
        cache->m_pkLastCostDest = node;
        cache->m_xLastMovementCost = 0;
        cache->m_xLastMovementRemaining = cache->m_xStartingMovementRemaining;
        cache->m_xLastMovementExitCost = 0;
        cache->m_iLastMovementTurns = 1;
        return;
    }
    const auto * from = m_pkParent->GetPlotUnchecked(parent->m_iX, parent->m_iY);
    const auto * to = m_pkParent->GetPlotUnchecked(node->m_iX, node->m_iY);
    const bool revealed = parent->m_kCostCacheData.bIsRevealedToTeam ||
                          node->m_kCostCacheData.bIsRevealedToTeam;
    const bool water = revealed ? to->IsWater() : parent->m_kCostCacheData.bLastRevealedIsWater;
    int turns = parent->m_iData2;
    GameCore::FixedPoint available = parent->m_xData1;
    bool slowed = false;
    if (available <= GameCore::FixedPoint(0)) {
        ++turns;
        slowed = IsSlowedByZOC(static_cast<const Formation::Instance *>(pointer), from, to,
                               cache->m_pkFinalDestination, finder);
        const bool renewWater = slowed ? from->IsWater() : water;
        available = GameCore::FixedPoint(cache->GetBaseMoves(
            static_cast<DomainTypes>(renewWater ? 0 : 2)));
    }
    GameCore::FixedPoint cost = parent->m_xExitCost;
    GameCore::FixedPoint exit(0);
    if (revealed) {
        const auto * formation = static_cast<const Formation::Instance *>(pointer);
        const auto baseMoves = cache->GetBaseMoves(static_cast<DomainTypes>(water ? 0 : 2));
        const auto zoc = static_cast<decltype(GameCore::Formation::MovementCost::Values().eInZOC)>(
            slowed ? 2 : 1);
        GameCore::Formation::MovementCost::Values values(
            formation, from, to, baseMoves, GameCore::FixedPoint(cache->GetMaxMoves()),
            available, parent->m_xExitCost, zoc);
        cost += MovementCost(values, cache->m_pkFinalDestination, finder->GetInfo());
        exit = values.GetToPlotExitCost();
    } else if (cost == GameCore::FixedPoint(0)) {
        cost = 1;
    }
    GameCore::FixedPoint remaining = available - cost;
    if (remaining < GameCore::FixedPoint(0)) {
        remaining = 0;
        exit = 0;
        if (parent->m_iData2 == turns &&
            !(from->GetLocation() == cache->m_kStartLocation && (finder->GetInfo() & 0x100))) {
            ++turns;
        } else if (available > GameCore::FixedPoint(0)) {
            cost = available;
        } else if (cost <= GameCore::FixedPoint(0)) {
            cost = 1;
        }
    }
    cache->m_pkLastCostSource = parent;
    cache->m_pkLastCostDest = node;
    cache->m_xLastMovementCost = cost;
    cache->m_xLastMovementRemaining = remaining;
    cache->m_xLastMovementExitCost = exit;
    cache->m_iLastMovementTurns = turns;
}

// Linux XP2 RVA 0x29475d0
void Movement::Initialize() {
    const auto & options = LocalOptions::GetLocalOptions(0xfbb4e6a9);
    const uint count = options.GetVariant(0xc181eb6e);
    if (count) SetMaxPathFinders(count);
}

// Linux XP2 RVA 0x2945f40
void Movement::Initialize(GameCore::Map::Instance * parent) {
    m_pkParent = parent;
    if (m_kPathFinders.size() > m_uiMaxPathFinders) m_kPathFinders.resize(m_uiMaxPathFinders);
    for (auto itr = m_kPathFinders.begin(); itr != m_kPathFinders.end();) {
        auto * pkPathfinder = itr->get();
        if (pkPathfinder->GetWidth() != m_pkParent->GetGridWidth() ||
            pkPathfinder->GetHeight() != m_pkParent->GetGridHeight()) {
            itr = m_kPathFinders.erase(itr);
            itr = m_kPathFinders.begin();
        } else {
            pkPathfinder->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
            pkPathfinder->ForceReset();
            ++itr;
        }
    }
    GameCore::Pathfinder::InitializationParameters kParams;
    kParams.iColumns = m_pkParent->GetGridWidth();
    kParams.iRows = m_pkParent->GetGridHeight();
    kParams.bWrapX = m_pkParent->IsWrapX();
    kParams.bWrapY = m_pkParent->IsWrapY();
    kParams.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDest);
    kParams.DestValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathDestValid);
    kParams.HeuristicDelegate = nullptr;
    kParams.CostDelegate = fastdelegate::MakeDelegate(this, &Movement::PathCost);
    kParams.ValidDelegate = fastdelegate::MakeDelegate(this, &Movement::PathValid);
    kParams.NotifyChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathAdd);
    kParams.NumExtraChildrenDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeExtraChildrenCount);
    kParams.GetExtraChildDelegate = fastdelegate::MakeDelegate(this, &Movement::PathNodeGetExtraChildren);
    kParams.InitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathInitialize);
    kParams.UninitializeDelegate = fastdelegate::MakeDelegate(this, &Movement::PathUninitialize);
    while (m_kPathFinders.size() < m_uiMaxPathFinders) {
        MovementPathFinderPtr pkPathfinder(new MovementPathFinder());
        pkPathfinder->Initialize(kParams);
        pkPathfinder->SetScratchPointer1(nullptr);
        pkPathfinder->SetScratchPointer2(nullptr);
        m_kPathFinders.push_back(std::move(pkPathfinder));
    }
}

} // namespace GameCore::Formation

namespace GameCore::Formation {

// Linux XP2 RVA 0x2945f30
Movement::~Movement() = default;

} // namespace GameCore::Formation

// Linux XP2 RVA 0x2947670
uint GameCore::Formation::Movement::GetMaxPathFinders() const { return m_uiMaxPathFinders; }


// Linux XP2 RVA 0x2949050
bool GameCore::Formation::Movement::ConsumesAllMoves(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }

// Linux XP2 RVA 0x2949840
bool GameCore::Formation::Movement::CostsOnlyOne(const GameCore::Formation::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) { return false; }

namespace GameCore::Formation {

template<class Planning>
int Movement::BreadthFirstPlanningPathNodeAdd(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int event, const void * pointer, GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    auto * output = static_cast<Planning *>(finder->GetScratchPointer1());
    if (output && (event == 5 || (!parent && event == 3))) {
        const PlotCoord location(node->m_iX, node->m_iY);
        const PlotCoord parentLocation = node->m_pParent
            ? PlotCoord(node->m_pParent->m_iX, node->m_pParent->m_iY) : location;
        const auto & cacheData = node->m_kCostCacheData;
        bool allowed = !cacheData.bPlotVisibleToTeam ||
            (cacheData.bCanEnterTerrain && !cacheData.bIsMountain && !cacheData.bIsCanyon);
        if (allowed && cacheData.bPlotVisibleToTeam && cacheData.GetNumFriendlyUnitsOfType()) {
            const auto & occupants = m_pkParent->GetUnits().GetUnits(
                location, static_cast<UnitPathCacheData *>(finder->GetScratchBuffer())->m_uiLayerID);
            allowed = occupants.empty() || occupants.front().GetOwner() ==
                static_cast<const Formation::Instance *>(pointer)->GetOwner();
        }
        if (allowed) {
            PlotCoord outputLocation;
            std::function<bool(const Map::Plot::Instance *, const Unit::Instance *, const Definition::Unit *)> territoryCheck;
            if (Unit::Placement::IsValidLocation(
                    static_cast<const Formation::Instance *>(pointer), location,
                    MoveOptionsToPlacementValidateOptions(static_cast<uint>(finder->GetInfo())),
                    &outputLocation, 0x7fffffff, territoryCheck)) {
                output->AddReachablePosition(location, parentLocation, node->m_iData2,
                                             node->m_xData1, false);
            }
        }
    }
    return PathNodeAdd(parent, node, event, pointer, finder);
}

template<class Planning>
int Movement::BreadthFirstPlanningChildNodeAdd(
    GameCore::Pathfinder::WorkingNode * parent, GameCore::Pathfinder::WorkingNode * node,
    int event, const void * pointer, GameCore::Pathfinder::Instance * baseFinder) {
    auto * finder = static_cast<MovementPathFinder *>(baseFinder);
    auto * output = static_cast<Planning *>(finder->GetScratchPointer1());
    if (!output || !output->GetsCombatInfo()) return PathAdd(parent, node, event, pointer, finder);
    CalculateMovementPoints(parent, node, pointer, finder);
    auto * cache = static_cast<UnitPathCacheData *>(finder->GetScratchBuffer());
    const PlotCoord location(node->m_iX, node->m_iY);
    const PlotCoord parentLocation = parent
        ? PlotCoord(parent->m_iX, parent->m_iY) : location;
    output->AddReachablePosition(location, parentLocation, cache->GetLastMovementTurns(),
                                 cache->GetLastMovementRemaining(), true);
    if (event != 5) {
        node->m_xData1 = cache->GetLastMovementRemaining();
        node->m_iData2 = cache->GetLastMovementTurns();
        node->m_xExitCost = cache->GetLastMovementExitCost();
    }
    return 1;
}

namespace {

template<class Planning>
void RunBreadthFirstSearch(Movement & movement, MovementPathFinder & finder,
                           const Formation::Instance * formation, Planning & output,
                           bool resetMovement, int turns, uint modifiers) {
    finder.SetScratchPointer1(&output);
    const auto oldDest = finder.SetIsPathDestDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathDest));
    const auto oldValid = finder.SetValidDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathValid));
    const auto oldList = finder.SetNotifyListDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningPathNodeAdd<Planning>));
    const auto oldChild = finder.SetNotifyChildDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningChildNodeAdd<Planning>));
    const auto oldDestValid = finder.SetDestValidDelegate(GameCore::Pathfinder::APointDelegate());
    auto oldInitialize = finder.GetInitializeDelegate();
    if (resetMovement) {
        oldInitialize = finder.SetInitializeDelegate(
            fastdelegate::MakeDelegate(&movement, &Movement::CustomMovesRemainingPathInitialize));
    }
    finder.GeneratePathTo(formation, -9999, -9999, static_cast<int>(modifiers), false);
    finder.SetIsPathDestDelegate(oldDest);
    finder.SetHeuristicDelegate(GameCore::Pathfinder::AHeuristicDelegate());
    finder.SetValidDelegate(oldValid);
    finder.SetNotifyListDelegate(oldList);
    finder.SetNotifyChildDelegate(oldChild);
    finder.SetInitializeDelegate(oldInitialize);
    finder.SetDestValidDelegate(oldDestValid);
    finder.SetScratchPointer1(nullptr);
}

} // namespace

template<>
void Movement::BreadthFirstSearch<GameCore::AI::Planning::Instance>(
    const Formation::Instance * formation, GameCore::AI::Planning::Instance & output,
    bool resetMovement, int turns, uint modifiers) {
    if (turns != 1 && turns != 2) return;
    auto & movement = Movement::GetInstance();
    auto * finder = movement.AcquirePathFinder();
    finder->SetScratchPointer1(&output);
    const auto oldDest = finder->SetIsPathDestDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathDest));
    GameCore::Pathfinder::AHeuristicDelegate emptyHeuristic;
    const auto oldValid = finder->SetValidDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathValid));
    const auto oldList = finder->SetNotifyListDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>));
    const auto oldChild = finder->SetNotifyChildDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>));
    const auto oldDestValid = finder->SetDestValidDelegate(GameCore::Pathfinder::APointDelegate());
    auto oldInitialize = finder->GetInitializeDelegate();
    if (resetMovement) {
        oldInitialize = finder->SetInitializeDelegate(
            fastdelegate::MakeDelegate(&movement, &Movement::CustomMovesRemainingPathInitialize));
    }
    finder->m_pkPathFormation = formation;
    finder->m_searchTurns = turns;
    finder->m_searchMovesRemaining = 0;
    finder->m_uiModifiers = modifiers | 0x800;
    if (!formation->m_bHasMoved.get()) finder->m_uiModifiers |= 0x100;
    finder->GeneratePathTo(formation, -9999, -9999, static_cast<int>(finder->m_uiModifiers), false);
    finder->SetIsPathDestDelegate(oldDest);
    finder->SetHeuristicDelegate(emptyHeuristic);
    finder->SetValidDelegate(oldValid);
    finder->SetNotifyListDelegate(oldList);
    finder->SetNotifyChildDelegate(oldChild);
    finder->SetInitializeDelegate(oldInitialize);
    finder->SetDestValidDelegate(oldDestValid);
    finder->SetScratchPointer1(nullptr);
    finder->ReleaseLock();
}

template<>
void Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(
    const Formation::Instance * formation, GameCore::AI::Planning::PlotsOnly & output,
    bool resetMovement, int turns, uint modifiers) {
    if (turns != 1 && turns != 2) return;
    auto & movement = Movement::GetInstance();
    auto * finder = movement.AcquirePathFinder();
    finder->SetScratchPointer1(&output);
    const auto oldDest = finder->SetIsPathDestDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathDest));
    GameCore::Pathfinder::AHeuristicDelegate emptyHeuristic;
    const auto oldValid = finder->SetValidDelegate(
        fastdelegate::MakeDelegate(&movement, &Movement::BreadthFirstPathValid));
    const auto oldList = finder->SetNotifyListDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::PlotsOnly>));
    const auto oldChild = finder->SetNotifyChildDelegate(fastdelegate::MakeDelegate(
        &movement, &Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::PlotsOnly>));
    const auto oldDestValid = finder->SetDestValidDelegate(GameCore::Pathfinder::APointDelegate());
    auto oldInitialize = finder->GetInitializeDelegate();
    if (resetMovement) {
        oldInitialize = finder->SetInitializeDelegate(
            fastdelegate::MakeDelegate(&movement, &Movement::CustomMovesRemainingPathInitialize));
    }
    finder->m_pkPathFormation = formation;
    finder->m_searchTurns = turns;
    finder->m_searchMovesRemaining = 0;
    finder->m_uiModifiers = modifiers | 0x800;
    if (!formation->m_bHasMoved.get()) finder->m_uiModifiers |= 0x100;
    finder->GeneratePathTo(formation, -9999, -9999, static_cast<int>(finder->m_uiModifiers), false);
    finder->SetIsPathDestDelegate(oldDest);
    finder->SetHeuristicDelegate(emptyHeuristic);
    finder->SetValidDelegate(oldValid);
    finder->SetNotifyListDelegate(oldList);
    finder->SetNotifyChildDelegate(oldChild);
    finder->SetInitializeDelegate(oldInitialize);
    finder->SetDestValidDelegate(oldDestValid);
    finder->SetScratchPointer1(nullptr);
    finder->ReleaseLock();
}

template int Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::PlotsOnly>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);
template int Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::PlotsOnly>(
    GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int,
    const void *, GameCore::Pathfinder::Instance *);

} // namespace GameCore::Formation
