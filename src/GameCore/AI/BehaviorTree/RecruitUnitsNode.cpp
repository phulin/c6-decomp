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
    /* XP2 assembly
    0x26f9ba0: push   rbp
    0x26f9ba1: push   r15
    0x26f9ba3: push   r14
    0x26f9ba5: push   r13
    0x26f9ba7: push   r12
    0x26f9ba9: push   rbx
    0x26f9baa: sub    rsp,0x148
    0x26f9bb1: mov    rbx,rcx
    0x26f9bb4: mov    QWORD PTR [rsp],rsi
    0x26f9bb8: mov    r15,rdi
    0x26f9bbb: mov    rdi,rbx
    0x26f9bbe: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f9bc3: test   al,al
    0x26f9bc5: mov    QWORD PTR [rsp+0x10],rbx
    0x26f9bca: jne    26f9e0b
    0x26f9bd0: cmp    DWORD PTR [r15+0x8c],0xffffffff
    0x26f9bd8: je     26f9e0b
    0x26f9bde: lea    r12,[r15+0x10]
    0x26f9be2: mov    rdi,r12
    0x26f9be5: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9bea: test   rax,rax
    0x26f9bed: je     26f9e0b
    0x26f9bf3: mov    rdi,r12
    0x26f9bf6: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9bfb: mov    edx,DWORD PTR [rax]
    0x26f9bfd: lea    r14,[rsp+0x40]
    0x26f9c02: mov    rdi,r14
    0x26f9c05: mov    rsi,QWORD PTR [rsp]
    0x26f9c09: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26f9c0e: mov    rdi,r14
    0x26f9c11: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f9c16: mov    r14,rax
    0x26f9c19: lea    rdi,[rsp+0x40]
    0x26f9c1e: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9c23: test   r14,r14
    0x26f9c26: je     26f9c7c
    0x26f9c28: mov    rdi,r14
    0x26f9c2b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f9c30: cmp    eax,0x3
    0x26f9c33: je     26f9c42
    0x26f9c35: mov    rdi,r14
    0x26f9c38: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f9c3d: cmp    eax,0x5
    0x26f9c40: jne    26f9c69
    0x26f9c42: mov    rdi,r14
    0x26f9c45: call   1e5bb00 <GameCore::AI::Control::UnitRequestContract::GetUnit() const@plt>
    0x26f9c4a: cmp    eax,DWORD PTR [r15+0x8c]
    0x26f9c51: je     26f9e0b
    0x26f9c57: mov    rdi,r14
    0x26f9c5a: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x26f9c5f: mov    rdi,r14
    0x26f9c62: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9c67: jmp    26f9c71
    0x26f9c69: mov    rdi,r14
    0x26f9c6c: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9c71: mov    rdi,QWORD PTR [rsp]
    0x26f9c75: mov    esi,eax
    0x26f9c77: call   1ee1390 <GameCore::AI::BehaviorTree::BehaviorTree::RemoveContract(unsigned int)@plt>
    0x26f9c7c: mov    QWORD PTR [rsp+0x8],r15
    0x26f9c81: lea    rbp,[r15+0x40]
    0x26f9c85: mov    rdi,rbp
    0x26f9c88: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9c8d: test   rax,rax
    0x26f9c90: je     26f9c9f
    0x26f9c92: mov    rdi,rbp
    0x26f9c95: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9c9a: mov    r13d,DWORD PTR [rax]
    0x26f9c9d: jmp    26f9ca2
    0x26f9c9f: xor    r13d,r13d
    0x26f9ca2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f9ca7: mov    rdi,rax
    0x26f9caa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f9caf: mov    rdi,rax
    0x26f9cb2: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26f9cb7: lea    rbp,[rsp+0x40]
    0x26f9cbc: xor    edx,edx
    0x26f9cbe: mov    rdi,rbp
    0x26f9cc1: mov    rsi,rax
    0x26f9cc4: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26f9cc9: mov    rdi,rbp
    0x26f9ccc: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f9cd1: mov    r14,rax
    0x26f9cd4: test   r14,r14
    0x26f9cd7: je     26f9da0
    0x26f9cdd: mov    QWORD PTR [rsp+0x18],r12
    0x26f9ce2: mov    rax,QWORD PTR [rsp+0x8]
    0x26f9ce7: mov    r15d,DWORD PTR [rax+0x8c]
    0x26f9cee: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26f9cf3: mov    rdi,rax
    0x26f9cf6: mov    esi,r15d
    0x26f9cf9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26f9cfe: mov    rdi,rax
    0x26f9d01: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x26f9d06: test   eax,eax
    0x26f9d08: lea    r12d,[r13+r13*2+0x0]
    0x26f9d0d: cmovle r12d,r13d
    0x26f9d11: mov    rdi,rbx
    0x26f9d14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9d19: mov    r13d,eax
    0x26f9d1c: mov    rdi,QWORD PTR [rsp]
    0x26f9d20: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f9d25: mov    ebp,eax
    0x26f9d27: mov    rdi,QWORD PTR [rsp]
    0x26f9d2b: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26f9d30: sub    rsp,0x8
    0x26f9d34: lea    rdi,[rsp+0xb8]
    0x26f9d3c: mov    rsi,r14
    0x26f9d3f: mov    edx,r15d
    0x26f9d42: mov    ecx,r13d
    0x26f9d45: mov    r8d,ebp
    0x26f9d48: mov    r9d,eax
    0x26f9d4b: push   0x1
    0x26f9d4d: push   0xffffffffffffffff
    0x26f9d4f: push   r12
    0x26f9d51: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x26f9d56: add    rsp,0x20
    0x26f9d5a: lea    rdi,[rsp+0x40]
    0x26f9d5f: lea    rsi,[rsp+0xb0]
    0x26f9d67: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26f9d6c: lea    rdi,[rsp+0xb0]
    0x26f9d74: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9d79: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9d7e: lea    rbp,[r15+0x50]
    0x26f9d82: mov    rdi,rbp
    0x26f9d85: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9d8a: mov    rbx,QWORD PTR [rsp+0x10]
    0x26f9d8f: test   rax,rax
    0x26f9d92: je     26f9daf
    0x26f9d94: mov    rdi,rbp
    0x26f9d97: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f9d9c: mov    esi,DWORD PTR [rax]
    0x26f9d9e: jmp    26f9db4
    0x26f9da0: lea    rdi,[rsp+0x40]
    0x26f9da5: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9daa: jmp    26f9f84
    0x26f9daf: mov    esi,0xffffffff
    0x26f9db4: mov    rdi,r14
    0x26f9db7: call   1f593c0 <GameCore::AI::Control::Contract::SetTimeLimit(int)@plt>
    0x26f9dbc: lea    rsi,[rsp+0x40]
    0x26f9dc1: mov    rdi,QWORD PTR [rsp]
    0x26f9dc5: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26f9dca: mov    rdi,rbx
    0x26f9dcd: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f9dd2: lea    rsi,[rsp+0x40]
    0x26f9dd7: mov    rdi,rax
    0x26f9dda: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26f9ddf: lea    rdi,[rsp+0x40]
    0x26f9de4: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26f9de9: mov    rdi,rax
    0x26f9dec: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f9df1: mov    r14d,eax
    0x26f9df4: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9df9: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26f9dfe: mov    DWORD PTR [rax],r14d
    0x26f9e01: lea    rdi,[rsp+0x40]
    0x26f9e06: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f9e0b: mov    rdi,rbx
    0x26f9e0e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f9e13: test   al,al
    0x26f9e15: jne    26f9f79
    0x26f9e1b: lea    rbx,[r15+0x70]
    0x26f9e1f: mov    rdi,rbx
    0x26f9e22: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f9e27: test   rax,rax
    0x26f9e2a: je     26f9f70
    0x26f9e30: mov    rdi,rbx
    0x26f9e33: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f9e38: mov    bl,BYTE PTR [rax]
    0x26f9e3a: mov    rdi,QWORD PTR [rsp]
    0x26f9e3e: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f9e43: mov    QWORD PTR [rsp+0x20],rax
    0x26f9e48: cmp    bl,0x0
    0x26f9e4b: je     26f9f79
    0x26f9e51: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f9e56: call   1fa45a0 <GameCore::AI::Operation::Operation::IsFullStrength() const@plt>
    0x26f9e5b: test   al,al
    0x26f9e5d: jne    26f9f79
    0x26f9e63: mov    r14,QWORD PTR [rsp+0x10]
    0x26f9e68: mov    rdi,r14
    0x26f9e6b: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x26f9e70: mov    rbx,rax
    0x26f9e73: mov    rdi,rbx
    0x26f9e76: call   1e8ba00 <GameCore::AI::Military::GetLevyCosts() const@plt>
    0x26f9e7b: mov    rbp,rax
    0x26f9e7e: mov    rdi,rbx
    0x26f9e81: call   1ec3330 <GameCore::AI::Military::GetLevyValues() const@plt>
    0x26f9e86: mov    rbx,rax
    0x26f9e89: mov    rdi,r14
    0x26f9e8c: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x26f9e91: mov    QWORD PTR [rsp+0x30],rax
    0x26f9e96: mov    QWORD PTR [rsp+0x18],rbp
    0x26f9e9b: mov    rdi,rbp
    0x26f9e9e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f9ea3: test   eax,eax
    0x26f9ea5: je     26f9f79
    0x26f9eab: xor    r12d,r12d
    0x26f9eae: lea    r13,[rsp+0x40]
    0x26f9eb3: mov    QWORD PTR [rsp+0x8],r15
    0x26f9eb8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f9ec0: mov    rdi,rbx
    0x26f9ec3: mov    rsi,r12
    0x26f9ec6: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9ecb: mov    r14,rax
    0x26f9ece: xor    esi,esi
    0x26f9ed0: mov    rdi,r13
    0x26f9ed3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f9ed8: mov    rdi,r14
    0x26f9edb: mov    rsi,r13
    0x26f9ede: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f9ee3: test   al,al
    0x26f9ee5: je     26f9f55
    0x26f9ee7: mov    rdi,rbx
    0x26f9eea: mov    rsi,r12
    0x26f9eed: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9ef2: mov    rbp,rax
    0x26f9ef5: lea    r14,[rsp+0xb0]
    0x26f9efd: mov    rdi,r14
    0x26f9f00: mov    rsi,QWORD PTR [rsp]
    0x26f9f04: call   1ebc330 <GameCore::AI::BehaviorTree::BehaviorTree::GetPresentValue() const@plt>
    0x26f9f09: lea    r15,[rsp+0x38]
    0x26f9f0e: mov    rdi,r15
    0x26f9f11: mov    rsi,rbp
    0x26f9f14: mov    rdx,r14
    0x26f9f17: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x26f9f1c: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9f21: mov    rsi,r12
    0x26f9f24: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26f9f29: mov    rdi,r15
    0x26f9f2c: mov    rsi,rax
    0x26f9f2f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f9f34: test   al,al
    0x26f9f36: je     26f9f50
    0x26f9f38: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f9f3d: mov    esi,r12d
    0x26f9f40: call   1eaa4d0 <GameCore::Player::Influence::CanLevyMilitary(GameCore::PlayerTypes) const@plt>
    0x26f9f45: test   al,al
    0x26f9f47: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9f4c: je     26f9f55
    0x26f9f4e: jmp    26f9f96
    0x26f9f50: mov    r15,QWORD PTR [rsp+0x8]
    0x26f9f55: add    r12,0x1
    0x26f9f59: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f9f5e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f9f63: mov    eax,eax
    0x26f9f65: cmp    r12,rax
    0x26f9f68: jb     26f9ec0
    0x26f9f6e: jmp    26f9f79
    0x26f9f70: mov    rdi,QWORD PTR [rsp]
    0x26f9f74: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f9f79: mov    DWORD PTR [r15+0x8c],0xffffffff
    0x26f9f84: add    rsp,0x148
    0x26f9f8b: pop    rbx
    0x26f9f8c: pop    r12
    0x26f9f8e: pop    r13
    0x26f9f90: pop    r14
    0x26f9f92: pop    r15
    0x26f9f94: pop    rbp
    0x26f9f95: ret
    0x26f9f96: lea    rdi,[rsp+0xb0]
    0x26f9f9e: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x26f9fa3: lea    rdi,[rsp+0x100]
    0x26f9fab: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x26f9fb0: lea    rdi,[rsp+0x100]
    0x26f9fb8: mov    esi,0x483191c
    0x26f9fbd: mov    edx,r12d
    0x26f9fc0: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x26f9fc5: mov    rbp,QWORD PTR [rsp+0x10]
    0x26f9fca: mov    rdi,rbp
    0x26f9fcd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9fd2: lea    rdx,[rsp+0x100]
    0x26f9fda: lea    rcx,[rsp+0xb0]
    0x26f9fe2: mov    esi,0xe6e2dbb2
    0x26f9fe7: mov    edi,eax
    0x26f9fe9: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x26f9fee: mov    rdi,rbp
    0x26f9ff1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f9ff6: lea    rsi,[rsp+0xb0]
    0x26f9ffe: xor    edx,edx
    0x26fa000: xor    ecx,ecx
    0x26fa002: mov    edi,eax
    0x26fa004: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x26fa009: test   al,al
    0x26fa00b: je     26fa03d
    0x26fa00d: mov    rdi,rbp
    0x26fa010: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fa015: lea    rdi,[rsp+0x40]
    0x26fa01a: lea    rdx,[rsp+0xb0]
    0x26fa022: mov    esi,eax
    0x26fa024: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x26fa029: lea    rdi,[rsp+0x40]
    0x26fa02e: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x26fa033: lea    rdi,[rsp+0x40]
    0x26fa038: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26fa03d: mov    rdi,rbp
    0x26fa040: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x26fa045: mov    rbp,rax
    0x26fa048: mov    rdi,rbp
    0x26fa04b: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x26fa050: mov    QWORD PTR [rsp+0x40],rax
    0x26fa055: mov    rdi,rbp
    0x26fa058: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x26fa05d: mov    QWORD PTR [rsp+0x28],rax
    0x26fa062: lea    rdi,[rsp+0x40]
    0x26fa067: lea    rsi,[rsp+0x28]
    0x26fa06c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26fa071: test   al,al
    0x26fa073: je     26fa0cd
    0x26fa075: lea    r15,[rsp+0x40]
    0x26fa07a: lea    rbx,[rsp+0x28]
    0x26fa07f: mov    rdi,r15
    0x26fa082: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x26fa087: mov    rbp,rax
    0x26fa08a: mov    rdi,rbp
    0x26fa08d: call   1ebe810 <GameCore::Unit::Instance::IsLevied() const@plt>
    0x26fa092: test   al,al
    0x26fa094: je     26fa0b6
    0x26fa096: mov    rdi,rbp
    0x26fa099: call   1f7e020 <GameCore::Unit::IInstance::GetOriginalOwner() const@plt>
    0x26fa09e: cmp    eax,r12d
    0x26fa0a1: jne    26fa0b6
    0x26fa0a3: mov    rdi,QWORD PTR [rsp]
    0x26fa0a7: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fa0ac: mov    rdi,rbp
    0x26fa0af: mov    esi,eax
    0x26fa0b1: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26fa0b6: mov    rdi,r15
    0x26fa0b9: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x26fa0be: mov    rdi,r15
    0x26fa0c1: mov    rsi,rbx
    0x26fa0c4: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26fa0c9: test   al,al
    0x26fa0cb: jne    26fa07f
    0x26fa0cd: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26fa0d2: mov    rcx,QWORD PTR [rax]
    0x26fa0d5: mov    esi,0x52137a3f
    0x26fa0da: mov    rdi,rax
    0x26fa0dd: call   QWORD PTR [rcx+0x48]
    0x26fa0e0: mov    rbp,rax
    0x26fa0e3: test   rbp,rbp
    0x26fa0e6: je     26fa139
    0x26fa0e8: mov    rax,QWORD PTR [rbp+0x0]
    0x26fa0ec: mov    rbx,QWORD PTR [rax+0x10]
    0x26fa0f0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26fa0f5: mov    rdi,rax
    0x26fa0f8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26fa0fd: mov    r13d,eax
    0x26fa100: mov    rdi,QWORD PTR [rsp+0x10]
    0x26fa105: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fa10a: mov    r15d,eax
    0x26fa10d: mov    rdi,QWORD PTR [rsp+0x20]
    0x26fa112: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26fa117: mov    rdi,rax
    0x26fa11a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fa11f: mov    r8,rax
    0x26fa122: lea    rsi,[rip+0x80cfd7]        # 2f07100 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x100>
    0x26fa129: xor    eax,eax
    0x26fa12b: mov    rdi,rbp
    0x26fa12e: mov    edx,r13d
    0x26fa131: mov    ecx,r15d
    0x26fa134: mov    r9d,r12d
    0x26fa137: call   rbx
    0x26fa139: lea    rdi,[rsp+0x100]
    0x26fa141: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26fa146: lea    rdi,[rsp+0xb0]
    0x26fa14e: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26fa153: mov    r15,QWORD PTR [rsp+0x8]
    0x26fa158: jmp    26f9f79
    0x26fa15d: mov    rbx,rax
    0x26fa160: lea    rdi,[rsp+0x40]
    0x26fa165: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26fa16a: jmp    26fa1aa
    0x26fa16c: jmp    26fa1a7
    0x26fa16e: jmp    26fa1a7
    0x26fa170: jmp    26fa1a7
    0x26fa172: mov    rbx,rax
    0x26fa175: jmp    26fa1b7
    0x26fa177: jmp    26fa1a7
    0x26fa179: jmp    26fa1a7
    0x26fa17b: mov    rbx,rax
    0x26fa17e: lea    rdi,[rsp+0xb0]
    0x26fa186: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fa18b: jmp    26fa19b
    0x26fa18d: jmp    26fa198
    0x26fa18f: jmp    26fa198
    0x26fa191: mov    rbx,rax
    0x26fa194: jmp    26fa19b
    0x26fa196: jmp    26fa198
    0x26fa198: mov    rbx,rax
    0x26fa19b: lea    rdi,[rsp+0x40]
    0x26fa1a0: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26fa1a5: jmp    26fa1c4
    0x26fa1a7: mov    rbx,rax
    0x26fa1aa: lea    rdi,[rsp+0x100]
    0x26fa1b2: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26fa1b7: lea    rdi,[rsp+0xb0]
    0x26fa1bf: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26fa1c4: mov    rdi,rbx
    0x26fa1c7: call   1f76d40 <_Unwind_Resume@plt>
    */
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
        if (levy && !operation->IsFullStrength()) {
            const auto& military = player.GetMilitaryAI();
            const auto& costs = military.GetLevyCosts();
            const auto& values = military.GetLevyValues();
            for (std::size_t i = 0; i < costs.size(); ++i) {
                if (values[i].raw <= 0) continue;
                const auto total = int(unsigned(values[i].raw) + unsigned(tree.GetPresentValue().raw));
                if (total > costs[i].raw)
                    throw std::logic_error("operation levy requires the player influence and order path");
            }
        }
    }
    d.UnitToMake = UnitTypes{-1};
}

} // namespace GameCore::AI::BehaviorTree
