#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "BuilderSelection.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Commands/Production.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d3fc0
ACTION_STATE BuildProductionNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    auto& state = data.get<BuildProductionData>();
    const auto* location = state.Location.Get();
    if (!location) return BT_ERROR;
    state.ChosenBuilder = UINT32_MAX;
    const auto& map = *Context::Globals::GetMap();
    const auto* site = map.grid.GetPlot(*location);
    if (!site) return BT_FAILURE;
    const auto& tile = map.GetImprovementYields().plots.at(site->index);
    const auto* commands = owner.game->commands;
    const auto* production = commands ? commands->worlds.production : nullptr;
    const auto* modifiers = production && production->players.contains(owner.GetID())
        ? &production->players.at(owner.GetID()) : nullptr;
    if (tile.wonder != -1) {
        if (!modifiers || modifiers->GetUnitModifiedWonderPercent() <= 0) return BT_FAILURE;
    } else if (tile.GetDistrictType() != -1 &&
               (!modifiers || modifiers->GetUnitModifiedDistrictPercent() <= 0)) return BT_FAILURE;
    const auto ids = Simulation::BuilderSelection::candidates(owner, tree, nullptr);
    if (ids.empty()) return BT_SUCCESS;
    const auto result = Simulation::BuilderSelection::select(owner, ids, location, false, state.ChosenBuilder);
    if (result == BT_SUCCESS && (!state.Release.Get() || *state.Release.Get()))
        Simulation::BuilderSelection::release(owner, state.ChosenBuilder);
    return result;
}

// XP2 pending 0x26d4230
const char * BuildProductionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d4230: push   rbp
    0x26d4231: push   r14
    0x26d4233: push   rbx
    0x26d4234: mov    rbx,rcx
    0x26d4237: mov    ebp,esi
    0x26d4239: mov    r14,rdi
    0x26d423c: lea    rsi,[rip+0x728b0f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d4243: mov    rdi,rbx
    0x26d4246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d424b: add    ebp,0xfffffffd
    0x26d424e: cmp    ebp,0x2
    0x26d4251: jb     26d4288
    0x26d4253: mov    rdi,r14
    0x26d4256: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d425b: test   rax,rax
    0x26d425e: je     26d4288
    0x26d4260: mov    rdi,r14
    0x26d4263: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4268: mov    ebp,DWORD PTR [rax]
    0x26d426a: mov    rdi,r14
    0x26d426d: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d4272: mov    ecx,DWORD PTR [rax+0x4]
    0x26d4275: lea    rsi,[rip+0x830958]        # 2f04bd4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x694>
    0x26d427c: xor    eax,eax
    0x26d427e: mov    rdi,rbx
    0x26d4281: mov    edx,ebp
    0x26d4283: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d4288: mov    rdi,rbx
    0x26d428b: pop    rbx
    0x26d428c: pop    r14
    0x26d428e: pop    rbp
    0x26d428f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d4230);
}

// Linux XP2 RVA 0x26d42a0
void BuildProductionNode::Execute(NodeData& data, BehaviorTree&, Manager&, Player::Instance& player) {
    if (player.game->GetConfiguration(player.GetID()).IsHuman()) return;
    auto& state = data.get<BuildProductionData>();
    auto* unit = player.EditUnits()->FindByID(state.ChosenBuilder);
    const auto* location = state.Location.Get();
    if (!unit || unit->operations.IsDelayedDeath() || !location || unit->GetLocation() != *location) return;
    const auto& map = *Context::Globals::GetMap();
    const auto* site = map.grid.GetPlot(*location);
    if (!site) return;
    const auto& tile = map.GetImprovementYields().plots.at(site->index);
    auto& commands = *player.game->commands;
    auto submit = [&](const Unit::Commands::Request& request) {
        Simulation::UnitCommands::Actor actor{commands.worlds.formation->operations(*unit), *unit};
        if (commands.CanStart(actor, request, false, nullptr)) commands.Start(actor, request);
    };
    if (tile.wonder != -1) submit(Unit::Commands::WonderProduction::MakeRequest(commands));
    if (tile.GetDistrictType() != -1) submit(Unit::Commands::DistrictProduction::MakeRequest(commands));
}

} // namespace GameCore::AI::BehaviorTree
