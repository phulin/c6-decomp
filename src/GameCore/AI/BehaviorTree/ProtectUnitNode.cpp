#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
template<class Owner>
std::vector<unsigned> protectUnits(ProtectUnitData& fields, Owner& owner, BehaviorTree& tree) {
    std::vector<unsigned> ids;
    if (const auto* list = fields.UnitList.Get()) {
        for (const auto& item : *list) ids.push_back(item.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    }
    return ids;
}

FixedPointT<8> damageThreshold(ProtectUnitData& fields) {
    const auto* value = fields.DamagePercentage.Get();
    return value ? *value : FixedPointT<8>{};
}

bool meetsThreshold(const Unit::Instance& unit, FixedPointT<8> percentage) {
    const float fraction = static_cast<float>(percentage.GetRaw()) / 256.0f;
    return static_cast<float>(unit.health.damage) >= fraction * static_cast<float>(unit.health.max_damage);
}
} // namespace

// Linux XP2 RVA 0x26d8cd0
ACTION_STATE ProtectUnitNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& fields = data.get<ProtectUnitData>();
    const auto ids = protectUnits(fields, owner, tree);
    const auto threshold = damageThreshold(fields);
    fields.NumUnitsToProtect = 0;
    if (ids.empty()) return BT_FAILURE;

    const auto& influence = owner.GetInfluenceMap();
    const auto& map = *owner.game->map;
    for (const auto id : ids) {
        const auto* unit = owner.roster->grants.FindByID(id);
        const auto* plot = unit->GetPlot(map);
        if (plot && meetsThreshold(*unit, threshold) && influence.GetInfluence(plot->GetIndex(map)) > 0)
            ++fields.NumUnitsToProtect;
    }
    return fields.NumUnitsToProtect > 0 ? BT_RUNNING : BT_SUCCESS;
}

// XP2 pending 0x26d8ee0
const char * ProtectUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8ee0: push   rbp
    0x26d8ee1: push   r14
    0x26d8ee3: push   rbx
    0x26d8ee4: mov    rbx,rcx
    0x26d8ee7: mov    ebp,esi
    0x26d8ee9: mov    r14,rdi
    0x26d8eec: lea    rsi,[rip+0x723e5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8ef3: mov    rdi,rbx
    0x26d8ef6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d8efb: test   ebp,ebp
    0x26d8efd: je     26d8f19
    0x26d8eff: cmp    ebp,0x3
    0x26d8f02: je     26d8f19
    0x26d8f04: mov    edx,DWORD PTR [r14+0x20]
    0x26d8f08: lea    rsi,[rip+0x82bff3]        # 2f04f02 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x42>
    0x26d8f0f: xor    eax,eax
    0x26d8f11: mov    rdi,rbx
    0x26d8f14: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d8f19: mov    rdi,rbx
    0x26d8f1c: pop    rbx
    0x26d8f1d: pop    r14
    0x26d8f1f: pop    rbp
    0x26d8f20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d8ee0);
}

// Linux XP2 RVA 0x26d8f30
void ProtectUnitNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    if (player.game->config.GetPlayerConfiguration(player.id).IsHuman()) return;
    auto& fields = data.get<ProtectUnitData>();
    if (fields.NumUnitsToProtect <= 0) return;

    const auto ids = protectUnits(fields, player, tree);
    const auto threshold = damageThreshold(fields);
    const auto& influence = player.GetInfluenceMap();
    const auto& map = *player.game->map;
    for (const auto id : ids) {
        auto* unit = player.roster->grants.FindByID(id);
        if (!meetsThreshold(*unit, threshold) || !unit->GetLocation().IsValid()) continue;
        if (influence.GetInfluence(unit->GetPlot(map)->GetIndex(map)) <= 0) continue;
        const auto& movement = player.GetUnits()->movement;
        const auto* formation = movement.GetFormation(id);
        const auto* safest = influence.GetSafestMovePlotFor(
            unit, FixedPointT<8>::FromRaw(formation->GetMovesRemaining()), nullptr, false, PlotCoord::Default(), 0);
        if (!safest || safest->plot.GetLocation() == unit->GetLocation()) continue;

        player.roster->manager.SetProcessedTurn(id, true);
        auto& commands = *player.game->commands->worlds.formation;
        auto& move = commands.operations(*unit);
        const auto target = safest->plot.GetLocation();
        move.Add(Unit::Operations::MoveTo::MakeRequest(move.context, target.x, target.y, 0));
        if (Simulation::Fortify::IsFortifyable(movement.units.at(id))) {
            auto& fortify = commands.operations(*unit);
            fortify.Add(Unit::Operations::Fortify::MakeRequest(fortify.context));
        }
        commands.lifetime.FinishMoves(*unit);
    }
}

} // namespace GameCore::AI::BehaviorTree
