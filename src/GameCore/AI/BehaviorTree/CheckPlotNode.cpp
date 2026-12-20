#include "GameCore/Definition/Feature.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Unit/Promotions.hpp"

namespace GameCore::AI::BehaviorTree {

namespace {
template<class T>
int firstChoice(const SharedData<const PriorityList<T>>& list) {
    const auto* values = list.Get();
    return values && !values->empty() ? int(values->front().Item) : -1;
}

UnitTypes cheapestBuilder(const Player::Instance& owner, int improvement) {
    UnitTypes best{-1};
    int bestCost{};
    const auto* units = owner.GetUnits();
    if (!units || !units->unit_manager) return best;
    const auto& training = units->unit_manager->training;
    auto consider = [&](const Definition::Unit& unit) {
        const int index = int(unit.GetCollectionIndex());
        const int cost = training.player.GetCost(index);
        if (best != UnitTypes{-1} && cost >= bestCost) return;
        for (const auto& [id, city] : owner.GetCities()->GetList()) {
            if (!city.queue.CanTrain(index, 0, false, false, true)) continue;
            best = UnitTypes{index};
            bestCost = cost;
            break;
        }
    };
    if (improvement != -1) {
        const auto* row = Definitions::GetImprovementDefinitions().At(improvement);
        for (const auto* entry : row->GetValidBuildUnits())
            if (entry && entry->GetUnitReference()) consider(*entry->GetUnitReference());
    } else {
        for (const auto& unit : Definitions::GetUnitDefinitions())
            if (unit->m_BuildCharges > 0 && training.CanEverTrain(unit->GetCollectionIndex())) consider(*unit);
    }
    return best;
}
} // namespace

// Linux XP2 RVA 0x26debc0
ACTION_STATE CheckPlotNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance& owner, BehaviorTree&) {
    using enum ACTION_STATE;
    auto& state = data.get<CheckPlotData>();
    state.BlockingFeature = FeatureTypes{-1};
    if (auto* harvest = state.HarvestResource.Get()) *harvest = false;
    const auto* point = state.PlotToCheck.Get();
    if (!point || !point->IsValid()) return BT_SUCCESS;
    const auto& map = *Context::Globals::GetMap();
    const auto* site = map.grid.GetPlot(*point);
    if (!site) return BT_FAILURE;
    auto* move = state.PlotToMove.Get();
    if (move) *move = site->GetLocation();
    const int improvement = firstChoice(state.ImprovementsToCheck);
    if (state.BuilderType == UnitTypes{0}) {
        const auto builder = cheapestBuilder(owner, improvement);
        if (builder == UnitTypes{-1} && improvement != -1) return BT_FAILURE;
        state.BuilderType = builder;
        if (builder == UnitTypes{-1}) return BT_ERROR;
    }
    if (auto* list = state.BuilderList.Get()) {
        list->clear();
        list->emplace_back(state.BuilderType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY);
    }
    const int district = firstChoice(state.DistrictToCheck);
    const int building = firstChoice(state.BuildingsToCheck);
    if (district == -1 && building == -1 && improvement == -1)
        return state.DistrictToCheck.Get() || state.BuildingsToCheck.Get() || state.ImprovementsToCheck.Get()
            ? BT_SUCCESS : BT_ERROR;

    const auto& yields = map.GetImprovementYields();
    const auto& tile = yields.plots.at(site->index);
    const int player = owner.GetID();
    auto canPlace = [&](int type) {
        for (const auto& [id, city] : owner.GetCities()->GetList()) {
            const auto* zones = city.queue.effects.districts;
            if (zones && zones->sites) return zones->sites->world.CanHaveDistrict(site, type, player, {}, nullptr);
        }
        return false;
    };
    if (district != -1 && (canPlace(district) || tile.GetDistrictType() == district)) return BT_SUCCESS;
    if (building != -1) {
        const auto* row = Definitions::GetBuildingDefinitions().At(building);
        if (row->IsRequiresPlacement()) {
            if (map.GetTerrainBuilder().land.CanHaveWonder(site, building, player, {.skip_district = true}, nullptr))
                return BT_SUCCESS;
        } else if (const auto* required = row->GetPrereqDistrictReference()) {
            const int type = int(required->GetCollectionIndex());
            if (tile.GetDistrictType() == type || canPlace(type)) return BT_SUCCESS;
        }
    }
    if ((improvement != -1 && map.GetImprovementBuilder().CanHaveImprovement(*site, improvement, player, false)) ||
        (tile.IsImprovementPillaged() && tile.GetImprovementType() == improvement)) {
        if (move && tile.impassable) {
            // Callback 0x26e0190 keeps the last free tile until it finds an owned one.
            bool owned = false;
            map.grid.IterateRing(site, 1, [&](const auto* neighbor) {
                if (owned || !neighbor) return;
                const auto& next = yields.plots.at(neighbor->index);
                if (next.impassable || Simulation::Initialization::GetUnitCount(*owner.game->grants, *neighbor)) return;
                *move = neighbor->GetLocation();
                owned = next.GetOwner() == player;
            });
        }
        return BT_SUCCESS;
    }
    if (tile.GetImprovementType() != -1) return BT_FAILURE;
    if (tile.feature != -1) state.BlockingFeature = FeatureTypes{tile.feature};
    else if (tile.resource != -1 && state.HarvestResource.Get()) *state.HarvestResource.Get() = true;
    return BT_FAILURE;
}

// XP2 pending 0x26df4b0
const char * CheckPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df4b0: push   rbp
    0x26df4b1: push   r15
    0x26df4b3: push   r14
    0x26df4b5: push   rbx
    0x26df4b6: push   rax
    0x26df4b7: mov    rbx,rcx
    0x26df4ba: mov    rbp,rdi
    0x26df4bd: lea    rsi,[rip+0x71d88e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df4c4: mov    rdi,rbx
    0x26df4c7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df4cc: mov    rdi,rbp
    0x26df4cf: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4d4: test   rax,rax
    0x26df4d7: je     26df513
    0x26df4d9: mov    rdi,rbp
    0x26df4dc: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4e1: mov    r14d,DWORD PTR [rax]
    0x26df4e4: mov    rdi,rbp
    0x26df4e7: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4ec: mov    r15d,DWORD PTR [rax+0x4]
    0x26df4f0: cmp    DWORD PTR [rbp+0x74],0xffffffff
    0x26df4f4: je     26df524
    0x26df4f6: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x26df4fb: mov    esi,DWORD PTR [rbp+0x74]
    0x26df4fe: mov    rdi,rax
    0x26df501: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x26df506: mov    rdi,rax
    0x26df509: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x26df50e: mov    r8,rax
    0x26df511: jmp    26df52b
    0x26df513: lea    rsi,[rip+0x825d9c]        # 2f052b6 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x86>
    0x26df51a: mov    rdi,rbx
    0x26df51d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df522: jmp    26df542
    0x26df524: lea    r8,[rip+0x71d3b6]        # 2dfc8e1 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x111>
    0x26df52b: lea    rsi,[rip+0x825d9c]        # 2f052ce <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x9e>
    0x26df532: xor    eax,eax
    0x26df534: mov    rdi,rbx
    0x26df537: mov    edx,r14d
    0x26df53a: mov    ecx,r15d
    0x26df53d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df542: mov    rdi,rbx
    0x26df545: add    rsp,0x8
    0x26df549: pop    rbx
    0x26df54a: pop    r14
    0x26df54c: pop    r15
    0x26df54e: pop    rbp
    0x26df54f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26df4b0);
}

} // namespace GameCore::AI::BehaviorTree
