#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b2ac0
ACTION_STATE BarbarianRecruitNode::Update(NodeData& data, ACTION_STATE, bool,
    const Player::Instance& owner, BehaviorTree& tree) {
    auto& request = data.get<BarbarianRecruitData>();
    if (!request.TribeNumber.Get()) return ACTION_STATE::BT_ERROR;
    auto count = [](SharedData<const int>& field) -> unsigned {
        return field.Get() ? *field.Get() : 0;
    };
    unsigned melee = count(request.NumMelee);
    unsigned ranged = count(request.NumRanged);
    unsigned siege = count(request.NumSiege);
    unsigned support = count(request.NumSupport);
    auto& manager = *tree.manager().barbarians;
    const auto tribe = *request.TribeNumber.Get();
    const auto handicap = tree.GetTrigger().Handicap;
    const bool raid = request.RaidingParty.Get() && *request.RaidingParty.Get();
    manager.AdjustForceNeeded(tribe, melee, ranged, siege, support, handicap, raid);
    const auto* force = manager.GetAttackForceForTribe(tribe, handicap, raid);
    BarbarianRecruiter recruiter(manager, tribe, melee, ranged, siege, support, force);
    const auto& control = owner.GetAiControlManager();
    control.RecruitUnits(owner, *tree.manager().grants, tree.GetRecruitPriority(), tree.GetControlId(),
                         &recruiter, 0, false);
    std::vector<unsigned> units;
    control.GetMyUnits(tree.GetControlId(), units);
    if (units.empty()) {
        manager.SetNeededSpawns(tribe, recruiter.GetNeededUnitTags());
        return ACTION_STATE::BT_RUNNING;
    }
    if (auto* operation = tree.EditOperation()) {
        auto& roster = tree.manager().grants->State(owner.GetID());
        for (auto id : units) operation->AssignToTeam(roster.FindByID(id), 0);
    }
    return ACTION_STATE::BT_SUCCESS;
}

// XP2 pending 0x26b2dc0
const char * BarbarianRecruitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b2dc0: push   rbp
    0x26b2dc1: push   r14
    0x26b2dc3: push   rbx
    0x26b2dc4: mov    rbx,rcx
    0x26b2dc7: mov    r14d,esi
    0x26b2dca: mov    rbp,rdi
    0x26b2dcd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2dd2: test   rax,rax
    0x26b2dd5: je     26b2de3
    0x26b2dd7: mov    rdi,rbp
    0x26b2dda: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2ddf: mov    edx,DWORD PTR [rax]
    0x26b2de1: jmp    26b2de8
    0x26b2de3: mov    edx,0xffffffff
    0x26b2de8: cmp    r14d,0x1
    0x26b2dec: lea    rax,[rip+0x85d30f]        # 2f10102 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>+0x142>
    0x26b2df3: lea    rcx,[rip+0x850eaf]        # 2f03ca9 <typeinfo name for GameCore::Unit::IManager+0x59>
    0x26b2dfa: cmove  rcx,rax
    0x26b2dfe: lea    rsi,[rip+0x850e97]        # 2f03c9c <typeinfo name for GameCore::Unit::IManager+0x4c>
    0x26b2e05: xor    eax,eax
    0x26b2e07: mov    rdi,rbx
    0x26b2e0a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b2e0f: mov    rdi,rbx
    0x26b2e12: pop    rbx
    0x26b2e13: pop    r14
    0x26b2e15: pop    rbp
    0x26b2e16: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b2dc0);
}

} // namespace GameCore::AI::BehaviorTree
