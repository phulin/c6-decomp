#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d9c50
ACTION_STATE MakeFormationNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    std::vector<unsigned> ids;
    owner.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);
    auto* operation = tree.EditOperation();
    if (!operation) return BT_ERROR;
    auto& fields = data.get<MakeFormationData>();
    if (auto* destroy = fields.DestroyFormation.Get(); destroy && *destroy) return BT_SUCCESS;
    const auto hash = [](const SharedData<const String::Basic>& field) {
        const auto* value = field.Get();
        return value ? Utilities::MakeHash(value->c_str()) : UINT32_MAX;
    };
    const auto combat = hash(fields.CombatUnitTag);
    const auto civilian = hash(fields.CivilianUnitTag);
    const auto support = hash(fields.SupportUnitTag);
    const auto naval = hash(fields.NavalUnitTag);
    return operation->MatchUnitsForFormation(-1, combat, civilian, support, naval) ? BT_SUCCESS : BT_RUNNING;
}

// XP2 pending 0x26d9e00
const char * MakeFormationNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d9e00: push   rbx
    0x26d9e01: mov    rbx,rcx
    0x26d9e04: lea    rsi,[rip+0x722f47]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d9e0b: mov    rdi,rbx
    0x26d9e0e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d9e13: mov    rdi,rbx
    0x26d9e16: pop    rbx
    0x26d9e17: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d9e00);
}

// Linux XP2 RVA 0x26d9e20
void MakeFormationNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    auto* operation = tree.EditOperation();
    auto& game = *player.game;
    if (!player.IsAI(game.config)) return;
    std::vector<unsigned> ids;
    player.GetAiControlManager().GetMyUnits(tree.GetControlId(), ids);

    auto operations = [&](Unit::Instance& unit) -> Unit::Operations::Manager& {
        return game.commands->worlds.formation->operations(unit);
    };
    auto tryCommand = [&](Unit::Instance& unit, const Unit::Commands::Request& request) {
        Simulation::UnitCommands::Actor actor{operations(unit), unit, nullptr, &game.processor};
        if (game.commands->CanStart(actor, request, false, nullptr))
            game.commands->Start(actor, request);
    };
    if (auto* destroy = data.get<MakeFormationData>().DestroyFormation.Get(); destroy && *destroy) {
        Unit::Commands::Request request;
        Unit::Commands::ExitFormation::MakeRequests(*game.commands, request);
        for (unsigned id : ids) {
            auto* unit = player.EditUnits()->FindByID(id);
            const auto* group = player.GetUnits()->movement.GetFormation(unit->GetID());
            if (Simulation::FormationCommands::GetUnitCount(*group) >= 2) tryCommand(*unit, request);
        }
        return;
    }

    unsigned partner = UINT32_MAX;
    auto location = PlotCoord::Default();
    for (unsigned id : ids) {
        if (!operation->DoesUnitNeedFormation(id, partner, location)) continue;
        auto* unit = player.EditUnits()->FindByID(id);
        if (unit->GetLocation() != location) {
            player.roster->manager.SetProcessedTurn(unit->GetID(), true);
            auto& manager = operations(*unit);
            manager.Add(Unit::Operations::MoveTo::MakeRequest(manager.context, location.x, location.y, 0));
        }
        auto* other = player.EditUnits()->FindByID(partner);
        if (other->GetLocation() != unit->GetLocation()) {
            player.roster->manager.SetProcessedTurn(other->GetID(), true);
            const auto target = unit->GetLocation();
            auto& swap = operations(*other);
            swap.Add(Unit::Operations::SwapUnits::MakeRequest(*swap.context.registry, target.x, target.y, 0));
            auto& move = operations(*other);
            move.Add(Unit::Operations::MoveTo::MakeRequest(move.context, target.x, target.y, 0));
        }
        if (unit->GetLocation() == other->GetLocation()) {
            Unit::Commands::Request request;
            if (Unit::Commands::EnterFormation::MakeRequests(*game.commands, player.GetID(), partner, request))
                tryCommand(*unit, request);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
