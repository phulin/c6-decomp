#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Map/Plot/RiverCrossing.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Map/IInstance.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Game/Signals.inl"
#include "FixedPointT.inl"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/RevealedState.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <limits>
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Formations.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementObstacles.hpp"
#include "Serialization/IStream.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x26aee70
void GameCore::Unit::Manager::Uninitialize() {
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aee10
Manager::Manager() = default;

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x26aeff0
bool Manager::Kill(Instance* pkUnit, bool bDelayDeletion, PlayerTypes eKillingPlayer) {
    return DestroyUnit(pkUnit, bDelayDeletion);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(Instance* pkUnit, int iMovesDelta) {
    pkUnit->ChangeMovesRemaining(FixedPoint(iMovesDelta));
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(Instance* pkUnit) {
    pkUnit->FinishMoves();
}

// Linux XP2 RVA 0x26aece0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed00
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x26aeda0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Unit_Manager.cpp",
        91, 51, 0) Manager();
}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x26aee30
// Linux XP2 RVA 0x26aee40
Manager::~Manager() = default;

} // namespace GameCore::Unit

#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/MovementNode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Reporting/Value.inl"
#include "GameCore/District/Instance.inl"
#include "GameCore/Types/Functions.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Context/ScriptSystem.inl"

#include <algorithm>
#include <vector>

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aeeb0
Instance* Manager::InitUnit(Player::Instance* player, const char* unitType, PlotCoord location) {
    player->EditUnits();
    InitializationParameters parameters;
    parameters.m_eUnitTypeHash = Utilities::MakeHash(unitType);
    return InitUnit(player, location, parameters);
}

// Linux XP2 RVA 0x26aef20
Instance* Manager::InitUnit(Player::Instance* player, UnitTypes unitType, PlotCoord location) {
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    if (!definition) return nullptr;
    InitializationParameters parameters;
    parameters.m_eUnitTypeHash = definition->GetUnitTypeHash();
    return InitUnit(player, location, parameters);
}

// Linux XP2 RVA 0x26aefa0
Instance* Manager::InitUnit(Player::Instance* player, PlotCoord location,
                            const InitializationParameters& parameters) {
    auto* unit = player->EditUnits().Create(parameters);
    if (unit && location.IsValid()) {
        Placement::Set(unit, location, 1, 0);
    }
    return unit;
}

// Linux XP2 RVA 0x26af000
bool Manager::DestroyUnit(Instance* unit, bool delayDeletion) {
    if (!unit) return false;

    const auto layer = unit->GetLocationLayer();
    const auto& map = Map::GetInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto* adjacent = map.GetAdjacentPlot(unit->GetLocation(), static_cast<DirectionTypes>(direction));
        if (!adjacent) continue;
        const auto& occupants = map.GetUnits().GetUnits(adjacent->GetLocation(), layer);
        auto occupant = occupants.begin();
        while (occupant != occupants.end()) {
            auto* other = CManager::EditUnit(*occupant);
            if (other) {
                auto* formation = other->EditFormation();
                if (formation && formation->HasMovedIntoZOC()) {
                    formation->SetHasMovedIntoZOC(Formation::Movement::IsInZOC(formation));
                }
            }
            ++occupant;
        }
    }

    auto& pairings = ObjectPairing::Manager::GetInstance();
    const eastl::vector<Player::ComponentID, eastl::allocator> children(
        pairings.GetChildren(unit->GetComponentID()));
    for (eastl::vector<Player::ComponentID, eastl::allocator>::const_iterator itr = children.begin();
         itr != children.end(); ++itr) {
        const Player::Instance& owner = Context::Globals::GetPlayer(unit->GetOwner());
        const auto& playerUnits = owner.GetUnits();
        auto* childUnit = playerUnits.Find(itr->GetID());
        if (childUnit) Kill(childUnit, true, PlayerTypes::NO_PLAYER);
    }
    const Player::ComponentID parentID = pairings.GetParent(unit->GetComponentID());
    pairings.RemoveChild(parentID, unit->GetComponentID());
    Rules::Combat::Get().CheckForSiegeNear(unit->GetLocation(), unit->GetOwner());
    if (!unit->IsDelayedDeath() || !delayDeletion) {
        auto& units = Context::Globals::EditPlayer(unit->GetOwner()).EditUnits();
        if (delayDeletion) units.DelayedDestroy(unit);
        else units.Destroy(unit);
    }
    return true;
}

// Linux XP2 RVA 0x26af2c0
void Manager::ChangeDamage(Instance* unit, int delta, PlayerTypes damagedBy) {
    unit->ChangeDamage(delta);
    if (unit->IsDead()) Kill(unit, true, damagedBy);
}

// Linux XP2 RVA 0x26af300
bool Manager::DoDelayedDeath(Instance* unit) {
    if (!unit->IsDelayedDeath()) return false;
    Kill(unit, false, PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x26af340
void Manager::ChangeOwner(Instance* unit, PlayerTypes newOwner, bool levied,
                          bool moveToValidLocation, Instance** outputUnit) {
    if (!unit) return;
    Player::ComponentID originalUnitId = unit->GetComponentID();
    (void)originalUnitId;
    UnitTypes type = unit->GetType();
    PlayerTypes originalOwner = unit->GetOriginalOwner();
    bool isEmbarked = unit->IsEmbarked();
    (void)isEmbarked;
    int buildCharges = unit->GetBuildCharges();
    int damage = unit->GetDamage();
    PlotCoord location = unit->GetLocation();
    MilitaryFormationTypes militaryFormation = unit->GetMilitaryFormation();
    const int experiencePoints = unit->GetExperience().GetExperiencePoints();
    const int level = unit->GetExperience().GetLevel();
    const bool canPromote = unit->GetExperience().CanPromote();

    const int promotionCount = Definitions::GetUnitPromotionDefinitions().GetCount();
    std::vector<UnitPromotionTypes> promotions;
    for (int i = 0; i < promotionCount; ++i) {
        if (unit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(i)))
            promotions.push_back(static_cast<UnitPromotionTypes>(i));
    }

    Kill(unit, true, PlayerTypes::NO_PLAYER);
    auto& player = Context::Globals::GetPlayer(newOwner);
    InitializationParameters parameters;
    parameters.m_StartsLevied = levied;
    parameters.m_eUnitTypeHash = Types::GetHash(type);
    auto* replacement = InitUnit(&player, PlotCoord(), parameters);
    if (replacement) {
        replacement->SetOriginalOwner(originalOwner);
        const uint validateOptions = moveToValidLocation ? 0x10 : 0;
        if (Placement::Set(replacement, location, 1, validateOptions)) {
            replacement->SetLevied(levied);
            if (buildCharges > 0) replacement->ChangeBuildCharges(buildCharges - replacement->GetBuildCharges());
            replacement->SetDamage(damage);
            replacement->SetMilitaryFormation(militaryFormation);
            for (const auto promotion : promotions) replacement->EditExperience().SetPromotion(promotion);
            replacement->EditExperience().SetLevelAndExperience(level, experiencePoints);
            replacement->EditExperience().ResetCanPromote(canPromote);
            replacement->FinishMoves();
            replacement->SetProcessedTurn(true);
            Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(replacement, nullptr);
        } else {
            Kill(replacement, true, PlayerTypes::NO_PLAYER);
        }
    }
    if (outputUnit) *outputUnit = replacement;
}

// Linux XP2 RVA 0x26af6a0
void Manager::Heal(Instance* unit) {
    Rules::Units::Get().HealUnit(unit);
}

// Linux XP2 RVA 0x26af6c0
void Manager::RestoreMovement(Instance* unit) {
    if (!unit) return;
    FixedPoint xMaxMoves(unit->GetMaxMoves());
    FixedPoint xMovesRemaining(unit->GetMovesRemaining());
    if (xMaxMoves != xMovesRemaining) {
        unit->ChangeMovesRemaining(xMaxMoves - unit->GetMovesRemaining());
        Reporting::Event::Send(Reporting::Event::Type(0x6e8a2f93), unit->GetComponentID(), xMaxMoves);
    }
    bool bCanHeal = !unit->IsBarbarian();
    if (unit->GetActivityType() == static_cast<UnitActivityTypes>(0x5ff1bbdf)) {
        bCanHeal &= unit->GetHealthModifiers().CanHealAfterAction();
    }
    unit->SetEligibleToHeal(bCanHeal);
}

// Linux XP2 RVA 0x26af7d0
void Manager::RestoreMovement(Formation::Instance* formation) {
    if (!formation) return;
    auto& units = Context::Globals::EditPlayer(formation->GetOwner()).EditUnits();
    const auto count = formation->GetUnitCount();
    for (unsigned int i = 0; i < count; ++i) {
        if (auto* unit = units.Find(formation->GetUnitID(i))) RestoreMovement(unit);
    }
    formation->RestoreMovement();
}

// Linux XP2 RVA 0x26af860
void Manager::RestoreAttacksRemaining(Instance* unit) {
    unit->SetAttacksRemaining(unit->GetMaxNumAttacks());
}

// Linux XP2 RVA 0x26af8c0
bool Manager::AreTheSameType(UnitTypes firstType, UnitTypes secondType) const {
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto* first = definitions.At(static_cast<uint>(firstType));
    const auto* second = definitions.At(static_cast<uint>(secondType));
    if (!first || !second) return false;
    DomainTypes firstDomain = static_cast<DomainTypes>(first->GetDomainHash());
    DomainTypes secondDomain = static_cast<DomainTypes>(second->GetDomainHash());
    if (!(firstDomain == DomainTypes::HASH_DOMAIN_HOVER && secondDomain == DomainTypes::HASH_DOMAIN_HOVER)) {
        if (firstDomain == DomainTypes::HASH_DOMAIN_HOVER)
            firstDomain = secondDomain;
        else if (secondDomain == DomainTypes::HASH_DOMAIN_HOVER)
            secondDomain = firstDomain;
    }
    if (firstDomain != secondDomain || firstDomain == DomainTypes::HASH_DOMAIN_AIR) return false;
    if (first->IsMakeTradeRoute() || second->IsMakeTradeRoute()) return false;
    if (AreSameFormationClass(first, second)) return true;
    bool bUnit1Combat = true;
    if (first->GetCombat() <= 0) bUnit1Combat = first->GetRange() > 0;
    bool bUnit2Combat = true;
    if (second->GetCombat() <= 0) bUnit2Combat = second->GetRange() > 0;
    if (bUnit1Combat == bUnit2Combat && AreSameFormationClass(first, second)) return true;
    return false;
}

// Linux XP2 RVA 0x26af9f0
bool Manager::AreSameFormationClass(UnitTypes firstType, UnitTypes secondType) const {
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto* first = definitions.At(static_cast<uint>(firstType));
    const auto* second = definitions.At(static_cast<uint>(secondType));
    return AreSameFormationClass(first, second);
}

// Linux XP2 RVA 0x26afa40
bool Manager::AreSameFormationClass(Definition::UnitReference first,
                                    Definition::UnitReference second) const {
    return first && second && first->GetFormationClassHash() == second->GetFormationClassHash();
}

// Linux XP2 RVA 0x26afb70
void Manager::SetHiddenVisibility(Instance* unit, bool hidden) {
    if (!unit) return;
    PlotCoord kUnitLocation = unit->GetLocation();
    if (kUnitLocation.IsValid()) {
        const auto& kLocalPlayerVisibility = Context::Globals::GetLocalPlayerVisibility();
        bool bPrevLocalVisibility = kLocalPlayerVisibility.IsVisible(kUnitLocation) &&
                                    kLocalPlayerVisibility.IsVisible(unit);
        unit->SetHiddenVisibility(hidden);

        bool bNewLocalVisibility = false;
        RevealedState eNewLocalRevealedState = RevealedState::NOT_REVEALED;
        const auto& kPlayerVisibility = Context::Globals::GetPlayerVisibility(unit->GetOwner());
        PlayerTypes eLocalPlayer = Context::Globals::GetLocalPlayer();
        if (eLocalPlayer == unit->GetOwner() || kPlayerVisibility.HasOutgoingVisibilityTo(eLocalPlayer)) {
            bNewLocalVisibility = true;
            eNewLocalRevealedState = RevealedState::REVEALED_VISIBLE;
        } else if (kLocalPlayerVisibility.IsVisible(kUnitLocation) && kLocalPlayerVisibility.IsVisible(unit)) {
            bNewLocalVisibility = true;
            eNewLocalRevealedState = kLocalPlayerVisibility.GetRevealedState(kUnitLocation);
        }
        if (bNewLocalVisibility != bPrevLocalVisibility) {
            if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                Reporting::Event::Send(Reporting::Event::Type(0xc1300ee7),
                    Reporting::Value(0xf0548bb7, unit->GetComponentID()),
                    Reporting::Value(0xd6fcf3e4, static_cast<int>(eNewLocalRevealedState)),
                    Reporting::Value(0x6e05ff7, false));
            }
        }
    } else {
        unit->SetHiddenVisibility(hidden);
    }
}

// Linux XP2 RVA 0x26aff80
bool Manager::GetMoveToPath(const Player::ComponentID& unitID, uint endPlotID,
                            MovementNodeArray& movementNodes, MovementObstacles& obstacles) {
    obstacles.rivers.clear();
    const Map::Instance& kMap = *Context::Globals::GetMap();
    if (static_cast<uint>(kMap.GetPlotCount()) <= endPlotID) return false;
    movementNodes.clear();

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(unitID.GetOwner());
    Instance* pkUnit = kPlayer.GetUnits().Find(unitID.GetID());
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
                const auto& kRouteManager = Map::Route::Manager::Get();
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
                                obstacles.rivers.push_back(Movement::PlotEntry(
                                    kMap.GetPlotIndex(kSourceNode.m_iX, kSourceNode.m_iY)));
                            }
                        }
                    }

                    if (bIsRevealed && uiIndex > 0) {
                        const Pathfinder::ResultNode& kNextSourceNode = pathList[uiIndex - 1];
                        if (kSourceNode.GetLocation() != kNextSourceNode.GetLocation()) {
                            if (!Map::IsAdjacentPlotCoord(kSourceNode.GetLocation(), kNextSourceNode.GetLocation(),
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
    return bResult;
}

// Linux XP2 RVA 0x26b04a0
bool Manager::TryReBase(Instance* unit, const Map::Plot::Instance* currentBasePlot, bool forced) {
    if (!unit || unit->IsDelayedDeath()) return false;
    eastl::vector<unsigned int, eastl::allocator> locations;
    locations.reserve(0x40);
    Rules::Movement::Get().GetReBaseLocations(unit, currentBasePlot, locations);
    if (locations.size() == 0) return false;
    const auto* destination = Map::GetInstance().GetPlot(static_cast<int>(locations.front()));
    if (!destination) return false;
    return ReBaseUnit(unit, currentBasePlot->GetLocation(), destination->GetLocation(), forced);
}

// Linux XP2 RVA 0x26b05c0
bool Manager::ReBaseUnit(Instance* unit, const PlotCoord& currentLocation,
                         const PlotCoord& targetLocation, bool forced) {
    if (!currentLocation.IsValid()) return false;

    auto& kPairingMgr = ObjectPairing::Manager::GetInstance();
    bool bIsRebased = false;
    if (auto* pkDistrict = City::CManager::EditDistrictAt(currentLocation)) {
        if (pkDistrict->GetOwner() == unit->GetOwner() && pkDistrict->IsComplete() &&
            !pkDistrict->IsPillaged() && pkDistrict->GetAirSlots() > 0) {
            const Player::ComponentID& kUnitID = unit->GetComponentID();
            const Player::ComponentID& kParentID = kPairingMgr.GetParent(kUnitID);
            const Player::ComponentID& kDistrictID = pkDistrict->GetComponentID();
            if (kParentID == kDistrictID) {
                bIsRebased = true;
            } else {
                const int airSlotCount = pkDistrict->GetAirSlots();
                const Player::ComponentID& kCountDistrictID = pkDistrict->GetComponentID();
                const int childCount = kPairingMgr.GetNumChildren(kCountDistrictID);
                if (airSlotCount > childCount) {
                    const Player::ComponentID& kMoveDistrictID = pkDistrict->GetComponentID();
                    const Player::ComponentID& kMoveUnitID = unit->GetComponentID();
                    kPairingMgr.MoveChild(kMoveDistrictID, kMoveUnitID);
                    bIsRebased = true;
                }
            }
        }
    }

    if (!bIsRebased) {
        const Map::Instance& kMap = Map::GetInstance();
        const Map::ComponentIDFixedVector& kPlotUnits = kMap.GetUnits().GetUnits(currentLocation);
        const auto itEnd = kPlotUnits.end();
        auto it = kPlotUnits.begin();
        while (it != itEnd) {
            Player::ComponentID kPlotUnit = *it;
            const Unit::Instance* pkPlotUnit = CManager::GetUnit(kPlotUnit);
            if (pkPlotUnit && pkPlotUnit->GetOwner() == unit->GetOwner()) {
                const Player::ComponentID& kUnitID = unit->GetComponentID();
                if (kPairingMgr.GetParent(kUnitID) == kPlotUnit) {
                    bIsRebased = true;
                    break;
                }
                if (pkPlotUnit->GetAirSlots() > 0) {
                    const int airSlotCount = pkPlotUnit->GetAirSlots();
                    const int childCount = kPairingMgr.GetNumChildren(kPlotUnit);
                    if (airSlotCount > childCount) {
                        const Player::ComponentID& kMoveUnitID = unit->GetComponentID();
                        kPairingMgr.MoveChild(kPlotUnit, kMoveUnitID);
                        bIsRebased = true;
                        break;
                    }
                }
            }
            ++it;
        }
    }

    if (!bIsRebased) {
        const Map::Instance& kMap = Map::GetInstance();
        const Map::Plot::Instance* plot = kMap.GetPlot(currentLocation);
        if (plot && plot->GetImprovementType() != static_cast<ImprovementTypes>(-1) &&
            plot->GetImprovementOwner() == unit->GetOwner()) {
            const Definition::ImprovementReference& improvementDef =
                Definitions::GetImprovementDefinitions().At(static_cast<uint>(plot->GetImprovementType()));
            const int airSlotCount = improvementDef->GetAirSlots();
            if (airSlotCount > 0) {
                Player::ComponentID kImprovementID = plot->GetImprovementID();
                const Player::ComponentID& kUnitID = unit->GetComponentID();
                if (kPairingMgr.GetParent(kUnitID) == kImprovementID) {
                    bIsRebased = true;
                } else {
                    const int childCount = kPairingMgr.GetNumChildren(plot->GetImprovementID());
                    if (airSlotCount > childCount) {
                        const Player::ComponentID& kMoveUnitID = unit->GetComponentID();
                        kPairingMgr.MoveChild(kImprovementID, kMoveUnitID);
                        bIsRebased = true;
                    }
                }
            }
        }
    }
    if (!bIsRebased) return false;

    Operations::Manager::Edit().SetActivityType(unit, static_cast<UnitActivityTypes>(0xb29e7722));
    unit->ChangeMovesRemaining(FixedPoint(unit->GetMaxMoves()));
    unit->EditFormation()->RestoreMovement();
    Formation::Movement::MoveTo(unit->EditFormation(), targetLocation, 0x800);
    unit->FinishMoves();
    if (forced) {
        auto message = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_FORCED_REBASE_MESSAGE");
        auto summary = Localization::Lookup("LOC_NOTIFICATION_AIRCRAFT_FORCED_REBASE_SUMMARY");
        summary << unit->GetName();
        Reporting::Notification::Send(unit->GetOwner(), Reporting::Notification::Type(0xf9daff70),
                                      currentLocation, message, summary);
    }
    return true;
}

// Linux XP2 RVA 0x26b0aa0
bool Manager::MoveUnit(Instance* unit, const PlotCoord& location) {
    if (!location.IsValid()) return false;
    const auto& map = Map::GetInstance();
    if (!map.GetPlot(location)) return false;
    Formation::Movement::MoveTo(unit->EditFormation(), location, 0x800);
    unit->FinishMoves();
    return true;
}

// Linux XP2 RVA 0x26b0b20
bool Manager::PlaceUnit(Instance* unit, const PlotCoord& location) {
    if (!location.IsValid()) return false;
    const auto& map = Map::GetInstance();
    if (!map.GetPlot(location)) return false;
    const bool placed = Placement::Set(unit->EditFormation(), location, 1, 0x50);
    unit->FinishMoves();
    return placed;
}

// Linux XP2 RVA 0x26afd90
FAutoArchive* Manager::CreateUnit(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* unit = Context::Globals::EditPlayer(id.GetPlayer()).EditUnits().CreateAt(id.GetID());
    if (!unit) return nullptr;
    unit->GetAutoArchive().load(archiveData);
    unit->PostAutoArchiveCreate();
    unit->RestoreVisualState();
    return &unit->GetAutoArchive();
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto* unit = Edit().EditUnit(id);
    if (!unit) return false;
    Edit().Kill(unit, false, PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x26afe80
FAutoArchive* Manager::CreateFormation(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* formation = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations().CreateAt(id.GetID());
    if (!formation) return nullptr;
    formation->GetAutoArchive().load(archiveData);
    formation->PostAutoArchiveCreate();
    return &formation->GetAutoArchive();
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& formations = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations();
    auto* formation = formations.Find(id.GetID());
    if (!formation) return false;
    formations.Destroy(formation);
    return true;
}

// Linux XP2 RVA 0x26afa70
const EraTypes Manager::GetEra(Definition::UnitReference pUnitInfo) const {
    auto result = EraTypes::NO_ERA;
    if (!pUnitInfo) return result;
    if (Context::Globals::GetContext()) {
        const auto& eras = Definitions::GetEraDefinitions();
        const auto start = Context::Globals::GetContext()->GetConfiguration().GetStartEra();
        // XP2 uses chronology for the fallback and collection indices for prerequisites.
        result = static_cast<EraTypes>(eras.Find(static_cast<uint>(start))->GetChronologyIndex());
    }
    int chronology = std::numeric_limits<int>::min();
    if (const auto* tech = pUnitInfo->GetPrereqTechReference()) {
        const auto* era = tech->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    if (const auto* civic = pUnitInfo->GetPrereqCivicReference()) {
        const auto* era = civic->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    return result;
}

} // namespace GameCore::Unit
