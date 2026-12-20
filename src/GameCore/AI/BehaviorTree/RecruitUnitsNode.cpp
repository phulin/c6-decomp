#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/OpRecruitEvaluator.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f9550
ACTION_STATE RecruitUnitsNode::Update(NodeData& data, ACTION_STATE currentState, bool,
                                      const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    using enum Simulation::AICities::Progress;
    auto* operation = tree.EditOperation();
    if (!operation) return BT_ERROR;
    auto& d = data.get<RecruitUnitsData>();
    const auto& control = owner.GetAiControlManager();
    auto& grants = *owner.game->grants;
    bool changed = false;
    if (currentState == BT_READY) {
        IdList before;
        control.GetMyUnits(tree.GetControlId(), before);
        changed = int(before.size()) != d.LastNumUnits;
        if (changed) {
            for (auto id : before)
                if (auto* unit = grants.State(owner.GetID()).FindByID(id))
                    operation->AssignToTeam(unit, 0);
            operation->UpdateUnits(false, false);
        }
        d.LastNumUnits = int(before.size());
        d.UnitToMake = UnitTypes{-1};
    }

    const bool steal = d.AllowStealing.Get() && *d.AllowStealing.Get();
    const bool ongoing = d.OperationInProgress.Get() && *d.OperationInProgress.Get();
    const bool create = !d.AllowCreation.Get() || *d.AllowCreation.Get();
    const int range = d.AllowedRange.Get() ? *d.AllowedRange.Get() : -1;
    OpRecruitEvaluator evaluator(*operation, ongoing, range);
    control.RecruitUnits(owner, grants, tree.GetRecruitPriority(), tree.GetControlId(),
                         &evaluator, tree.GetPresentValue().AsInt(), steal);
    IdList units;
    control.GetMyUnits(tree.GetControlId(), units);
    d.CurNumUnits = int(units.size());
    for (auto id : units) {
        auto* unit = grants.State(owner.GetID()).FindByID(id);
        if (!unit) continue;
        const auto role = UnitProduction::DefaultUnitAi(UnitTypes(unit->GetType()));
        if (auto* view = control.findUnit(unit->GetID()); view && view->record == unit)
            view->SetAIType(int(role));
        else
            unit->ai_type = int(role);
    }
    if (changed || d.CurNumUnits > d.LastNumUnits) operation->UpdateUnits(true, false);

    if (d.RecruitedToReady && units.empty()) return BT_FAILURE;
    bool hasContract = false;
    if (auto* id = d.UnitContract.Get()) {
        const auto contract = tree.GetContract(*id);
        if (contract.get()) {
            if (contract->GetProgress() == CP_FAILED) return BT_FAILURE;
            // A completed request still counts for this update.
            hasContract = true;
            if (contract->GetProgress() == CP_COMPLETED) tree.RemoveContract(*id);
        }
    }
    if (create && operation->GetNeededUnit() != UnitTypes{-1})
        d.UnitToMake = operation->GetNeededUnit();
    if (d.RecruitedToReady || operation->IsReady() || ongoing) {
        d.RecruitedToReady = true;
        return BT_SUCCESS;
    }
    return hasContract || (create && d.UnitToMake != UnitTypes{-1}) ? BT_RUNNING : BT_FAILURE;
}

// XP2 pending 0x26f9b10
const char * RecruitUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f9b10: push   rbp
    0x26f9b11: push   r15
    0x26f9b13: push   r14
    0x26f9b15: push   rbx
    0x26f9b16: push   rax
    0x26f9b17: mov    r15,rcx
    0x26f9b1a: mov    r14d,esi
    0x26f9b1d: mov    rbx,rdi
    0x26f9b20: mov    ebp,DWORD PTR [rbx+0x84]
    0x26f9b26: sub    ebp,DWORD PTR [rbx+0x80]
    0x26f9b2c: cmp    DWORD PTR [rbx+0x8c],0xffffffff
    0x26f9b33: je     26f9b55
    0x26f9b35: call   1ec9000 <GameCore::Definitions::GetUnitAiInfoDefinitions()@plt>
    0x26f9b3a: mov    esi,DWORD PTR [rbx+0x8c]
    0x26f9b40: mov    rdi,rax
    0x26f9b43: call   1e67eb0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::At(unsigned int) const@plt>
    0x26f9b48: mov    rdi,rax
    0x26f9b4b: call   1f6d7e0 <GameCore::Definition::UnitAiInfo::GetUnitType() const@plt>
    0x26f9b50: mov    rcx,rax
    0x26f9b53: jmp    26f9b5c
    0x26f9b55: lea    rcx,[rip+0x7a6166]        # 2e9fcc2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa592>
    0x26f9b5c: mov    r8d,DWORD PTR [rbx+0x84]
    0x26f9b63: cmp    r14d,0x1
    0x26f9b67: lea    rax,[rip+0x88e668]        # 2f881d6 <GameSummaryRepository_CurrentVersion+0xb66>
    0x26f9b6e: lea    r9,[rip+0x8824ff]        # 2f7c074 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x804>
    0x26f9b75: cmove  r9,rax
    0x26f9b79: lea    rsi,[rip+0x80d54d]        # 2f070cd <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0xcd>
    0x26f9b80: xor    eax,eax
    0x26f9b82: mov    rdi,r15
    0x26f9b85: mov    edx,ebp
    0x26f9b87: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26f9b8c: mov    rdi,r15
    0x26f9b8f: add    rsp,0x8
    0x26f9b93: pop    rbx
    0x26f9b94: pop    r14
    0x26f9b96: pop    r15
    0x26f9b98: pop    rbp
    0x26f9b99: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f9b10);
}

// Linux XP2 RVA 0x26f9ba0
void RecruitUnitsNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    using enum Simulation::AICities::Progress;
    auto& d = data.get<RecruitUnitsData>();
    auto& control = player.GetAiControlManager();
    if (!control.human && d.UnitToMake != UnitTypes{-1} && d.UnitContract.Get()) {
        auto* old = tree.GetContract(*d.UnitContract.Get()).As<Control::UnitRequestContract>();
        const bool pending = old && (old->GetProgress() == CP_ACCEPTED || old->GetProgress() == CP_IN_PROGRESS);
        if (!pending || old->GetUnit() != d.UnitToMake) {
            if (old) {
                if (pending) old->CancelContract();
                tree.RemoveContract(old->GetId());
            }
            int value = d.RecruitValue.Get() ? *d.RecruitValue.Get() : 0;
            auto* game = Context::Globals::GetGame();
            if (!game || !game->HasGlobalAi()) return;
            auto handle = game->GetGlobalAi().GetControlFactory().CreateContract(Control::ContractType::CreateUnit);
            auto* request = handle.As<Control::UnitRequestContract>();
            if (!request) return;
            if (Definitions::GetUnitDefinitions().At(unsigned(d.UnitToMake))->GetBombard() > 0)
                value = int(3u * unsigned(value));
            handle = request->Initialize(d.UnitToMake, player, tree.GetControlId(), tree.GetRequestPriority(),
                                         value, UINT32_MAX, true);
            request->SetTimeLimit(d.TimeLimit.Get() ? *d.TimeLimit.Get() : -1);
            tree.ManageContract(handle);
            control.SubmitContract(handle);
            *d.UnitContract.Get() = int(handle->GetId());
        }
    }
    if (!control.human) {
        const bool levy = d.AllowLevying.Get() && *d.AllowLevying.Get();
        auto* operation = tree.EditOperation();
        if (levy && operation && !operation->IsFullStrength()) {
            const auto& military = player.GetMilitaryAI();
            const auto& costs = military.GetLevyCosts();
            const auto& values = military.GetLevyValues();
            for (std::size_t i = 0; i < costs.size(); ++i) {
                if (values[i].raw <= 0) continue;
                const auto total = int(unsigned(values[i].raw) + unsigned(tree.GetPresentValue().raw));
                if (total <= costs[i].raw) continue;
                const auto* upkeep = player.active_upkeep();
                if (!upkeep || !upkeep->levies) throw std::logic_error("missing military levy state");
                const int owner = player.GetID();
                if (!upkeep->levies->CanLevyMilitary(owner, int(i))) continue;

                namespace ops = Simulation::PlayerOperations;
                const auto* messages = player.game->messages;
                const auto* orders = messages ? messages->FindPlayerOperations(owner) : nullptr;
                if (!orders || orders->player != owner) throw std::logic_error("missing levy operation manager");
                Player::Operations::Request request;
                if (orders->MakeRequest(ops::Operation::levy_military, {{ops::Key::player_one, unsigned(i)}}, request) &&
                    orders->CanStart(request, false))
                    Messages::PlayerOperation{owner, request}.Execute(*orders);

                // XP2 scans even when CanStart rejects this request.
                auto& roster = player.game->grants->State(owner);
                for (auto [id, unit] : roster.units)
                    if (unit.levied && roster.movement.units.at(id).GetOriginalOwner() == int(i))
                        unit.SetAiController(tree.GetControlId());
                break;
            }
        }
    }
    d.UnitToMake = UnitTypes{-1};
}

} // namespace GameCore::AI::BehaviorTree
