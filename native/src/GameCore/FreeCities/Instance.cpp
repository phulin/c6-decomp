#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/IndexList.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/FreeCities/Instance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "String/BasicT.inl"
#include "GameCore/Utilities/WeightedVector.inl"

namespace GameCore::AI {
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;

template<class MethodT0>
TargetList TargetList::Filter(MethodT0 func) const {
    TargetList result;
    result.m_targets.reserve(size());
    for (auto candidate : *this) {
        if (func(candidate)) result.m_targets.push_back(std::move(candidate));
    }
    return result;
}
}

// Linux XP2 RVA 0x294bbc0
void GameCore::FreeCities::Instance::InitializeSignals() {
}

// Linux XP2 RVA 0x2cb2690
int GameCore::FreeCities::Instance::GetIndex() const {
    return m_cityIndex;
}

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x294bc80
Instance::Instance() = default;

} // namespace GameCore::FreeCities

// Linux XP2 RVA 0x2cb2630
const GameCore::PlotCoord & GameCore::FreeCities::Instance::GetLocation() const { return m_cityLocation; }

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x2cb26a0
int Instance::GetX() const {
    return m_cityLocation.x;
}

// Linux XP2 RVA 0x2cb26b0
int Instance::GetY() const {
    return m_cityLocation.y;
}

// Linux XP2 RVA 0x294bce0
void Instance::Initialize(GameCore::Player::Instance * player,
                          const GameCore::City::Instance * referenceCity, int index) {
    m_player = GameCore::ParentPtr<GameCore::Player::Instance>(player);
    m_cityIndex = index;
    m_cityLocation = referenceCity->GetLocation();
    m_living = true;
    m_turnsSinceLastUnit = 0;
    m_iUrbanDefenses = 0;
    m_retaliationTarget = GameCore::PlayerTypes(-1);
    m_retaliationBehaviorTree = GameCore::IDType(-1);

    m_buildableUnits.Reset(false);
    m_buildableWalls.Reset(false);
    for (const auto & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
        const GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
        if (unitDef->IsEnabledByReligion() || unitDef->GetReligiousStrength() > 0) continue;
        if (unitDef->GetFormationClassHash() == 2 && unitDef->GetBuildCharges() == 0) continue;
        const auto * unitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(unitDef->GetTypeHash());
        if (unitXP2 && unitXP2->IsMajorCivOnly()) continue;
        if (!referenceCity->GetBuildQueue().CanTrain(unit, false, nullptr,
                GameCore::MilitaryFormationTypes(0), false, true)) continue;

        const auto * trait = unitDef->GetTraitReference();
        if (trait) {
            for (const auto & unitReplaces : unitDef->GetReplacesCollection()) {
                if (!unitReplaces) continue;
                if (!unitReplaces->GetBaseUnitReference()->GetTraitReference()) {
                    m_buildableUnits.edit()[unitReplaces->GetBaseUnitReference()->GetCollectionIndex()] = true;
                }
            }
        } else {
            m_buildableUnits.edit()[static_cast<int>(unit)] = true;
        }
    }

    for (const auto & buildingDef : GameCore::Definitions::GetBuildingDefinitions()) {
        const GameCore::BuildingTypes building = GameCore::BuildingTypes(buildingDef->GetCollectionIndex());
        const auto outerDefenseHitPoints = buildingDef->GetOuterDefenseHitPoints();
        if (!outerDefenseHitPoints.IsValid()) continue;
        if (buildingDef->GetOuterDefenseHitPoints().Get() <= 0) continue;
        const GameCore::City::BuildQueue & buildQueue = referenceCity->GetBuildQueue();
        GameCore::PlotCoord districtLocation;
        if (buildQueue.CanConstruct(building, false, districtLocation, nullptr,
                false, false, true, false, false)) {
            m_buildableWalls.edit()[static_cast<int>(building)] = true;
        }
    }

    const GameCore::Player::Instance & kPreviousOwner =
        GameCore::Context::Globals::GetPlayer(referenceCity->GetOwner());
    const int iPreviousUrbanDefenses = kPreviousOwner.GetCities().GetCityUrbanDefenses();
    if (iPreviousUrbanDefenses > 0) m_iUrbanDefenses = iPreviousUrbanDefenses;
    const char * DEFENDER_CLASS = "CLASS_MELEE";
    CreateUnits(DEFENDER_CLASS, m_cityLocation, 3, 2);
}

// Linux XP2 RVA 0x294c230
void Instance::Reset() {
    m_living = false;
    m_turnsSinceLastUnit = 0;
    m_iUrbanDefenses = 0;
    m_retaliationTarget = GameCore::PlayerTypes(-1);
    m_player->GetBehaviorTreeManager().RemoveTree(m_retaliationBehaviorTree);
    m_retaliationBehaviorTree = GameCore::IDType(-1);
    m_buildableUnits.Reset(false);
    m_buildableWalls.Reset(false);
}

// Linux XP2 RVA 0x294c2a0
void Instance::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x294c2b0
void Instance::SetAlive(bool living) {
    m_living = living;
    if (living) return;
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > myUnits;
    for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
        if (unit.GetBarbarianTribeIndex() != m_cityIndex) continue;
        myUnits.push_back(&unit);
    }
    for (GameCore::Unit::Instance *& unit : myUnits) {
        GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
    }
    if (m_retaliationBehaviorTree != GameCore::IDType(-1)) {
        m_player->GetBehaviorTreeManager().DestroyTree(
            m_retaliationBehaviorTree, GameCore::IDType(-1));
        m_retaliationBehaviorTree = GameCore::IDType(-1);
    }
}

// Linux XP2 RVA 0x294c420
void Instance::OnTurnActivate() {
    if (!m_living) return;
    const GameCore::AI::BehaviorTree::Manager & behaviorManager = m_player->GetBehaviorTreeManager();
    if (m_retaliationBehaviorTree != GameCore::IDType(-1) &&
        !behaviorManager.FindById(m_retaliationBehaviorTree)) {
        m_retaliationBehaviorTree = GameCore::IDType(-1);
    }

    const int FREE_CITY_BUILD_TIME = 4;
    const int MAX_FREE_CITIES_UNITS = 6;
    if (m_turnsSinceLastUnit++ >= FREE_CITY_BUILD_TIME) {
        int curUnits = 0;
        GameCore::Unit::Instance * builder = nullptr;
        for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
            if (unit.GetBarbarianTribeIndex() != m_cityIndex ||
                unit.GetAiController() != GameCore::IDType(-1)) continue;
            if (unit.GetBuildCharges() > 0) builder = &unit;
            else ++curUnits;
        }
        if (curUnits < MAX_FREE_CITIES_UNITS) {
            bool creatingUnit = false;
            if (!builder) {
                const GameCore::AI::Targets & targets = m_player->GetTargets();
                const int numPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCityAt(m_cityLocation);
                if (city) {
                    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();
                    GameCore::AI::TargetList validTargets = targets.GetTargetList().Filter(
                        [this, &map](const GameCore::AI::AiTarget & target) {
                            if (target.TargetType != GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) return false;
                            const GameCore::Unit::Instance * unit = GameCore::Unit::CManager::GetUnit(target.TargetId);
                            return unit && map.GetPlotDistance(unit->GetLocation(), m_cityLocation) < 6;
                        });
                    if (validTargets.size() == 0 && numPlotsAroundCity > 0) {
                        for (int i = 0; i < numPlotsAroundCity; ++i) {
                            const GameCore::Map::Plot::Instance * plot =
                                GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
                            if (plot && plot->GetImprovementType() != GameCore::ImprovementTypes(-1) &&
                                plot->IsImprovementPillaged()) {
                                creatingUnit = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (creatingUnit) {
                CreateUnits("CLASS_BUILDER", m_cityLocation, 3, 1);
            } else {
                GameCore::Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
                    GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                GameCore::Utilities::WeightedVector<const char *, 1> unitClassList;
                unitClassList.push_back("CLASS_MELEE", 1);
                unitClassList.push_back("CLASS_RANGED", 1);
                unitClassList.push_back("CLASS_LIGHT_CAVALRY", 1);
                const char * chosenClass = unitClassList.ChooseAtRandom(
                    &random, "Free Cities Unit Choice");
                CreateUnits(chosenClass, m_cityLocation, 3, 1);
            }
            m_turnsSinceLastUnit = 0;
        }
    }

    GameCore::City::Instance * city = GameCore::City::CManager::EditCityAt(m_cityLocation);
    if (!city) return;
    if (!city->GetBuildQueue().IsEmpty()) return;
    const GameCore::City::Districts & cityDistricts = city->GetDistricts();
    bool repairing = false;
    for (const auto & district : GameCore::Definitions::GetDistrictDefinitions()) {
        if (cityDistricts.AreAllPillaged(
                GameCore::DistrictTypes(district->GetCollectionIndex()))) {
            const GameCore::City::BuildQueue & buildQueue = city->GetBuildQueue();
            const GameCore::DistrictTypes type =
                GameCore::DistrictTypes(district->GetCollectionIndex());
            GameCore::PlotCoord districtLocation;
            if (buildQueue.CanZone(type, false, districtLocation, nullptr)) {
                const GameCore::PlotCoord districtLocationCopy =
                    cityDistricts.GetDistrict(
                        GameCore::DistrictTypes(district->GetCollectionIndex()), false)->GetLocation();
                GameCore::City::Operations::Request request;
                GameCore::City::Operations::Build::MakeRequest(
                    GameCore::DistrictTypes(district->GetCollectionIndex()), districtLocationCopy, &request);
                const GameCore::City::Operations::Manager & manager = GameCore::City::Operations::Manager::Get();
                if (manager.CanStart(city, request, false, nullptr)) {
                    GameCore::City::Operations::Manager::Edit().Add(city, request,
                        GameCore::City::Operations::Request::USE_REQUEST);
                    repairing = true;
                }
            }
        }
        if (repairing) break;
    }
    if (repairing) return;

    const GameCore::City::Buildings & cityBuildings = city->GetBuildings();
    GameCore::BuildingTypes bestWall = GameCore::BuildingTypes(-1);
    for (const auto & building : GameCore::Definitions::GetBuildingDefinitions()) {
        if (cityBuildings.IsPillaged(
                GameCore::BuildingTypes(building->GetCollectionIndex()))) {
            const GameCore::City::BuildQueue & buildQueue = city->GetBuildQueue();
            const GameCore::BuildingTypes type =
                GameCore::BuildingTypes(building->GetCollectionIndex());
            GameCore::PlotCoord districtLocation;
            if (buildQueue.CanConstruct(type, false, districtLocation, nullptr,
                    false, false, false, false, false)) {
                GameCore::City::Operations::Request request;
                GameCore::City::Operations::Build::MakeRequest(
                    GameCore::BuildingTypes(building->GetCollectionIndex()), &request);
                const GameCore::City::Operations::Manager & manager = GameCore::City::Operations::Manager::Get();
                if (manager.CanStart(city, request, false, nullptr)) {
                    GameCore::City::Operations::Manager::Edit().Add(city, request,
                        GameCore::City::Operations::Request::USE_REQUEST);
                    return;
                }
            }
        } else if (m_buildableWalls.get()[building->GetCollectionIndex()]) {
            const GameCore::City::BuildQueue & buildQueue = city->GetBuildQueue();
            const GameCore::BuildingTypes type =
                GameCore::BuildingTypes(building->GetCollectionIndex());
            GameCore::PlotCoord districtLocation;
            if (buildQueue.CanConstruct(type, false, districtLocation, nullptr,
                    false, false, false, false, false)) {
                bestWall = GameCore::BuildingTypes(building->GetCollectionIndex());
            }
        }
    }
    if (bestWall != GameCore::BuildingTypes(-1)) {
        GameCore::City::Operations::Request request;
        GameCore::City::Operations::Build::MakeRequest(bestWall, &request);
        const GameCore::City::Operations::Manager & manager = GameCore::City::Operations::Manager::Get();
        if (manager.CanStart(city, request, false, nullptr)) {
            GameCore::City::Operations::Manager::Edit().Add(city, request,
                GameCore::City::Operations::Request::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x294c040
::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> >
Instance::CreateUnits(const char * tag, const GameCore::PlotCoord & location, int range, int numUnits) {
    const GameCore::Tag::Repository * const & globalTags = GameCore::Context::Globals::GetTags();
    GameCore::UnitTypes bestUnit = GameCore::UnitTypes(-1);
    int bestCombat = 0;
    GameCore::DomainTypes domain = GameCore::DomainTypes(-1);
    ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > createdUnits;
    if (!tag) return createdUnits;

    for (const auto & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
        const GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
        if (!m_buildableUnits.get()[static_cast<int>(unit)] ||
            !globalTags->HasTag(unitDef->GetTypeHash(), tag)) continue;
        if (bestUnit != GameCore::UnitTypes(-1) && unitDef->GetCombat() <= bestCombat) continue;
        bestUnit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
        bestCombat = unitDef->GetCombat();
    }
    if (bestUnit == GameCore::UnitTypes(-1)) return createdUnits;

    int numSpawned = 0;
    int numToSpawn = numUnits;
    auto unitPlacer = [&numSpawned, &createdUnits, numToSpawn, domain, bestUnit, this]
        (const GameCore::Map::Plot::Instance * plot) {
            if (numSpawned >= numToSpawn || plot->IsImpassable()) return;
            if (plot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes(-1)) return;
            if (plot->GetUnitCount() != 0) return;
            if (plot->IsWater() != (domain == GameCore::DomainTypes::DOMAIN_SEA)) return;

            GameCore::Unit::Instance * unit = GameCore::Unit::Manager::Edit().InitUnit(
                m_player.edit(), bestUnit, plot->GetLocation());
            if (!unit->GetLocation().IsValid()) {
                GameCore::Unit::Manager::Edit().Kill(unit, true, GameCore::PlayerTypes(-1));
                return;
            }
            unit->SetBarbarianTribeIndex(m_cityIndex);
            createdUnits.push_back(unit);
            ++numSpawned;
        };
    GameCore::Context::Globals::GetMap()->IterateNeighbors(location, range, unitPlacer);
    return createdUnits;
}

// Linux XP2 RVA 0x294cbd0
bool Instance::StartRetaliationBehaviorTree(GameCore::PlayerTypes target) {
    if (m_retaliationBehaviorTree != GameCore::IDType(-1) ||
        m_retaliationTarget != GameCore::PlayerTypes(-1)) return false;
    GameCore::AI::Military & militaryAi = m_player->GetMilitaryAI();
    uint opHash = GameCore::Utilities::MakeHash("Free Cities Raid");
    GameCore::Player::Instance & targetPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(target);
    const GameCore::Player::Cities & enemyCities = targetPlayer.GetCities();
    GameCore::PlotCoord initialLocation;
    if (enemyCities.GetCount() != 0) {
        initialLocation = enemyCities.GetList().cbegin()->GetLocation();
    }
    GameCore::AI::Operation::Operation * operation =
        militaryAi.StartMilitaryOperation(opHash, initialLocation, true);
    const bool started = operation != nullptr;
    if (operation) {
        operation->SetTargetAndRallyPoints(initialLocation, m_cityLocation);
        GameCore::AI::BehaviorTree::Manager & behaviorManager = m_player->GetBehaviorTreeManager();
        GameCore::AI::BehaviorTree::BehaviorTree * tree =
            behaviorManager.FindById(operation->GetTreeManagerId());
        if (tree) {
            ::String::Basic treeOwner;
            treeOwner.Format("Free City %d", m_cityIndex);
            tree->ChangeOwnerName(treeOwner);
            m_retaliationBehaviorTree = tree->GetTreeId();
            m_retaliationTarget = target;
        }
    }
    return started;
}

} // namespace GameCore::FreeCities

// Linux XP2 RVA 0x2167860
const int GameCore::FreeCities::Instance::GetUrbanDefenses() const {
    return m_iUrbanDefenses;
}
