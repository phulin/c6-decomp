#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/FreeCities/Instance.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x294b990
OStream& operator<<(OStream& stream, const GameCore::FreeCities::Instance& value) {
    int version = 5;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_cityIndex;
    stream << value.m_cityLocation;
    stream << value.m_living;
    stream << value.m_turnsSinceLastUnit;
    stream << value.m_iUrbanDefenses;
    stream << value.m_retaliationTarget;
    stream << value.m_retaliationBehaviorTree;
    stream << value.m_buildableUnits;
    stream << value.m_buildableWalls;
    return stream;
}

// Linux XP2 RVA 0x294ba50
IStream& operator>>(IStream& stream, GameCore::FreeCities::Instance& value) {
    int version;
    stream >> version;

    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);

    stream >> value.m_cityIndex;
    stream >> value.m_cityLocation;
    stream >> value.m_living;
    ReadVersioned(stream, value.m_turnsSinceLastUnit, version, 2, 0);
    ReadVersioned(stream, value.m_iUrbanDefenses, version, 5, 0);
    ReadVersioned(stream, value.m_retaliationTarget, version, 4, GameCore::PlayerTypes(-1));
    ReadVersioned(stream, value.m_retaliationBehaviorTree, version, 4, GameCore::INVALID_ID);

    value.m_buildableUnits.Reset();
    stream >> value.m_buildableUnits;
    ReadVersioned(stream, value.m_buildableWalls, version, 3, value.m_buildableWalls);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "au/GameCore/FreeCities/Instance.cpp.h"

namespace GameCore::AI {
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::FreeCities {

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
        GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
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
        GameCore::BuildingTypes building = GameCore::BuildingTypes(buildingDef->GetCollectionIndex());
        if (buildingDef->GetOuterDefenseHitPoints().IsValid() &&
            buildingDef->GetOuterDefenseHitPoints().Get() > 0 &&
            referenceCity->GetBuildQueue().CanConstruct(building, false, GameCore::PlotCoord(), nullptr,
                false, false, true, false, false)) {
            m_buildableWalls.edit()[static_cast<int>(building)] = true;
        }
    }

    const GameCore::Player::Instance & kPreviousOwner =
        GameCore::Context::Globals::GetPlayer(referenceCity->GetOwner());
    int iPreviousUrbanDefenses = kPreviousOwner.GetCities().GetCityUrbanDefenses();
    if (iPreviousUrbanDefenses > 0) m_iUrbanDefenses = iPreviousUrbanDefenses;
    const char * const DEFENDER_CLASS = "CLASS_MELEE";
    CreateUnits(DEFENDER_CLASS, m_cityLocation, 3, 2);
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
            const GameCore::AI::Targets & targets = m_player->GetTargets();
            if (!builder) {
                int numPlotsAroundCity = GameCore::City::CityHexspace::GetNumPlots();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCityAt(m_cityLocation);
                if (city) {
                    const GameCore::Map::Instance & map = GameCore::Context::Globals::GetGame()->GetMap();
                    GameCore::AI::TargetList validTargets = targets.GetTargetList().Filter(
                        [this, &map](const GameCore::AI::AiTarget & target) {
                            if (target.TargetType != GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) return false;
                            const GameCore::Unit::Instance * unit = GameCore::Unit::CManager::GetUnit(target.TargetId);
                            return unit && map.GetPlotDistance(unit->GetLocation(), m_cityLocation) < 6;
                        });
                    if (validTargets.size() == 0) {
                        for (int i = 0; i < numPlotsAroundCity; ++i) {
                            const GameCore::Map::Plot::Instance * plot =
                                GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
                            if (plot && plot->GetImprovementType() != GameCore::ImprovementTypes(-1) &&
                                plot->IsImprovementPillaged()) {
                                CreateUnits("CLASS_BUILDER", m_cityLocation, 3, 1);
                                creatingUnit = true;
                                break;
                            }
                        }
                    }
                }
            }

            if (!creatingUnit) {
                GameCore::Utilities::WeightedVector<const char *, 1> unitClassList;
                unitClassList.push_back("CLASS_MELEE", 1);
                unitClassList.push_back("CLASS_RANGED", 1);
                unitClassList.push_back("CLASS_LIGHT_CAVALRY", 1);
                auto random = fastdelegate::MakeDelegate(
                    GameCore::Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const char * chosenClass = unitClassList.ChooseAtRandom(&random, "Free Cities Unit Choice");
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
        if (cityDistricts.AreAllPillaged(GameCore::DistrictTypes(district->GetCollectionIndex())) &&
            city->GetBuildQueue().CanZone(GameCore::DistrictTypes(district->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr)) {
            const GameCore::PlotCoord districtLocation =
                cityDistricts.GetDistrict(
                    GameCore::DistrictTypes(district->GetCollectionIndex()), false)->GetLocation();
            GameCore::City::Operations::Request request;
            GameCore::City::Operations::Build::MakeRequest(
                GameCore::DistrictTypes(district->GetCollectionIndex()), districtLocation, &request);
            if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
                GameCore::City::Operations::Manager::Edit().Add(city, request,
                    GameCore::City::Operations::Request::USE_REQUEST);
                repairing = true;
                break;
            }
        }
    }
    if (repairing) return;

    const GameCore::City::Buildings & cityBuildings = city->GetBuildings();
    GameCore::BuildingTypes bestWall = GameCore::BuildingTypes(-1);
    for (const auto & building : GameCore::Definitions::GetBuildingDefinitions()) {
        if (cityBuildings.IsPillaged(GameCore::BuildingTypes(building->GetCollectionIndex())) &&
            city->GetBuildQueue().CanConstruct(GameCore::BuildingTypes(building->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr, false, false, false, false, false)) {
            GameCore::City::Operations::Request request;
            GameCore::City::Operations::Build::MakeRequest(
                GameCore::BuildingTypes(building->GetCollectionIndex()), &request);
            if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
                GameCore::City::Operations::Manager::Edit().Add(city, request,
                    GameCore::City::Operations::Request::USE_REQUEST);
                repairing = true;
                break;
            }
        } else if (m_buildableWalls.get()[building->GetCollectionIndex()] &&
            city->GetBuildQueue().CanConstruct(GameCore::BuildingTypes(building->GetCollectionIndex()),
                false, GameCore::PlotCoord(), nullptr, false, false, false, false, false)) {
            bestWall = GameCore::BuildingTypes(building->GetCollectionIndex());
        }
    }
    if (!repairing && bestWall != GameCore::BuildingTypes(-1)) {
        GameCore::City::Operations::Request request;
        GameCore::City::Operations::Build::MakeRequest(bestWall, &request);
        if (GameCore::City::Operations::Manager::Get().CanStart(city, request, false, nullptr)) {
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
    if (tag) {
        for (const auto & unitDef : GameCore::Definitions::GetUnitDefinitions()) {
            GameCore::UnitTypes unit = GameCore::UnitTypes(unitDef->GetCollectionIndex());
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
    if (enemyCities.GetCount() > 0) {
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

// Linux XP2 RVA 0x294bbd0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreeCities::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::FreeCities {
Instance::Instance() = default;
}
