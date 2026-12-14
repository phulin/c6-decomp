#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::AI::BehaviorTree {
namespace {
bool pillageEnabled(const SharedData<const bool>& field) {
    return !field.Get() || *field.Get();
}
} // namespace

// Linux XP2 RVA 0x26f6970
GameCore::AI::BehaviorTree::ACTION_STATE OperationPillageCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f6970: push   rbp
    0x26f6971: push   r15
    0x26f6973: push   r14
    0x26f6975: push   r13
    0x26f6977: push   r12
    0x26f6979: push   rbx
    0x26f697a: sub    rsp,0x18
    0x26f697e: mov    r15,rdx
    0x26f6981: mov    r14,rsi
    0x26f6984: mov    rbx,rdi
    0x26f6987: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f698c: mov    bpl,0x1
    0x26f698f: mov    r13b,0x1
    0x26f6992: test   rax,rax
    0x26f6995: je     26f69a6
    0x26f6997: mov    rdi,rbx
    0x26f699a: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f699f: cmp    BYTE PTR [rax],0x0
    0x26f69a2: setne  r13b
    0x26f69a6: lea    r12,[rbx+0x10]
    0x26f69aa: mov    rdi,r12
    0x26f69ad: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69b2: test   rax,rax
    0x26f69b5: je     26f69c6
    0x26f69b7: mov    rdi,r12
    0x26f69ba: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69bf: cmp    BYTE PTR [rax],0x0
    0x26f69c2: setne  bpl
    0x26f69c6: add    rbx,0x20
    0x26f69ca: mov    rdi,rbx
    0x26f69cd: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69d2: test   rax,rax
    0x26f69d5: je     26f69ef
    0x26f69d7: mov    rdi,rbx
    0x26f69da: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f69df: or     r13b,bpl
    0x26f69e2: jne    26f69ef
    0x26f69e4: mov    al,BYTE PTR [rax]
    0x26f69e6: mov    ebx,0x4
    0x26f69eb: test   al,al
    0x26f69ed: je     26f6a50
    0x26f69ef: mov    rdi,r15
    0x26f69f2: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f69f7: mov    rdi,rax
    0x26f69fa: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f69ff: mov    ebx,0x1
    0x26f6a04: test   al,al
    0x26f6a06: jne    26f6a50
    0x26f6a08: mov    rdi,rsp
    0x26f6a0b: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f6a10: mov    rdi,r14
    0x26f6a13: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f6a18: mov    rbx,rax
    0x26f6a1b: mov    rdi,r15
    0x26f6a1e: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f6a23: mov    rdx,rsp
    0x26f6a26: mov    rdi,rbx
    0x26f6a29: mov    esi,eax
    0x26f6a2b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f6a30: mov    r14,rsp
    0x26f6a33: mov    rdi,r14
    0x26f6a36: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f6a3b: xor    ecx,ecx
    0x26f6a3d: test   eax,eax
    0x26f6a3f: sete   cl
    0x26f6a42: lea    ebx,[rcx+rcx*1]
    0x26f6a45: add    ebx,0x1
    0x26f6a48: mov    rdi,r14
    0x26f6a4b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6a50: mov    eax,ebx
    0x26f6a52: add    rsp,0x18
    0x26f6a56: pop    rbx
    0x26f6a57: pop    r12
    0x26f6a59: pop    r13
    0x26f6a5b: pop    r14
    0x26f6a5d: pop    r15
    0x26f6a5f: pop    rbp
    0x26f6a60: ret
    0x26f6a61: mov    rbx,rax
    0x26f6a64: mov    rdi,rsp
    0x26f6a67: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f6a6c: mov    rdi,rbx
    0x26f6a6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    const auto& config = owner.game->GetConfiguration(owner.id);
    if (!config.IsMinor() && config.level != Simulation::Initialization::barbarian) return BT_FAILURE;
    const auto& fields = data.get<OperationPillageData>();
    const bool districts = pillageEnabled(fields.PillageDistricts);
    const bool improvements = pillageEnabled(fields.PillageImprovements);
    const bool huts = pillageEnabled(fields.GoodyHuts);
    if (!districts && !improvements && !huts) return BT_ERROR;
    const auto* operation = currentTree.GetOperation();
    if (!operation) return BT_FAILURE;
    if (operation->IsFinished()) return BT_SUCCESS;
    IdList units;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), units);
    return units.empty() ? BT_FAILURE : BT_SUCCESS;
}

// XP2 pending 0x26f6a80
const char * OperationPillageCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f6a80: mov    rdi,rcx
    0x26f6a83: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f6a80);
}

// Linux XP2 RVA 0x26f6a90
void OperationPillageCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f6a90: push   rbp
    0x26f6a91: push   r15
    0x26f6a93: push   r14
    0x26f6a95: push   r13
    0x26f6a97: push   r12
    0x26f6a99: push   rbx
    0x26f6a9a: sub    rsp,0x108
    0x26f6aa1: mov    rbx,rcx
    0x26f6aa4: mov    r14,rdi
    0x26f6aa7: mov    rdi,rsi
    0x26f6aaa: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f6aaf: mov    r12,rax
    0x26f6ab2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f6ab7: mov    QWORD PTR [rsp+0x58],rax
    0x26f6abc: mov    rdi,rbx
    0x26f6abf: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f6ac4: test   al,al
    0x26f6ac6: jne    26f7577
    0x26f6acc: mov    rbp,QWORD PTR [rsp+0x58]
    0x26f6ad1: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6ad5: mov    r15,QWORD PTR [rax+0x78]
    0x26f6ad9: mov    rdi,r12
    0x26f6adc: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f6ae1: mov    rdi,rbp
    0x26f6ae4: mov    rsi,rax
    0x26f6ae7: call   r15
    0x26f6aea: test   rax,rax
    0x26f6aed: je     26f6b19
    0x26f6aef: mov    rcx,QWORD PTR [rax]
    0x26f6af2: mov    rdi,rax
    0x26f6af5: call   QWORD PTR [rcx+0x38]
    0x26f6af8: lea    rbp,[rsp+0x90]
    0x26f6b00: mov    rdi,rbp
    0x26f6b03: mov    rsi,rax
    0x26f6b06: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f6b0b: mov    rdi,rbp
    0x26f6b0e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f6b13: mov    DWORD PTR [rsp+0x2c],eax
    0x26f6b17: jmp    26f6b21
    0x26f6b19: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x26f6b21: mov    rdi,r14
    0x26f6b24: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b29: mov    BYTE PTR [rsp+0x7],0x1
    0x26f6b2e: mov    BYTE PTR [rsp+0x6],0x1
    0x26f6b33: test   rax,rax
    0x26f6b36: je     26f6b48
    0x26f6b38: mov    rdi,r14
    0x26f6b3b: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b40: cmp    BYTE PTR [rax],0x0
    0x26f6b43: setne  BYTE PTR [rsp+0x6]
    0x26f6b48: lea    rbp,[r14+0x10]
    0x26f6b4c: mov    rdi,rbp
    0x26f6b4f: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b54: test   rax,rax
    0x26f6b57: je     26f6b69
    0x26f6b59: mov    rdi,rbp
    0x26f6b5c: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b61: cmp    BYTE PTR [rax],0x0
    0x26f6b64: setne  BYTE PTR [rsp+0x7]
    0x26f6b69: add    r14,0x20
    0x26f6b6d: mov    rdi,r14
    0x26f6b70: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b75: test   rax,rax
    0x26f6b78: je     26f6b8c
    0x26f6b7a: mov    rdi,r14
    0x26f6b7d: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26f6b82: cmp    BYTE PTR [rax],0x0
    0x26f6b85: setne  BYTE PTR [rsp+0x5]
    0x26f6b8a: jmp    26f6b91
    0x26f6b8c: mov    BYTE PTR [rsp+0x5],0x1
    0x26f6b91: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f6b96: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f6b9b: mov    rcx,QWORD PTR [rax]
    0x26f6b9e: mov    esi,0x52137a3f
    0x26f6ba3: mov    rdi,rax
    0x26f6ba6: call   QWORD PTR [rcx+0x48]
    0x26f6ba9: mov    QWORD PTR [rsp+0x50],rax
    0x26f6bae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f6bb3: mov    rdi,rax
    0x26f6bb6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f6bbb: mov    DWORD PTR [rsp+0x6c],eax
    0x26f6bbf: mov    rdi,rbx
    0x26f6bc2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f6bc7: mov    rbp,rax
    0x26f6bca: mov    rdi,rbp
    0x26f6bcd: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x26f6bd2: mov    rdi,rbp
    0x26f6bd5: mov    rbp,rax
    0x26f6bd8: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x26f6bdd: mov    QWORD PTR [rsp+0xb8],rax
    0x26f6be5: cmp    rbp,rax
    0x26f6be8: je     26f7577
    0x26f6bee: mov    QWORD PTR [rsp+0x80],r12
    0x26f6bf6: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f6bfe: xchg   ax,ax
    0x26f6c00: cmp    BYTE PTR [rsp+0x7],0x0
    0x26f6c05: je     26f6c15
    0x26f6c07: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c0a: mov    rcx,QWORD PTR [rip+0x140fd97]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f6c11: cmp    eax,DWORD PTR [rcx]
    0x26f6c13: je     26f6c47
    0x26f6c15: cmp    BYTE PTR [rsp+0x6],0x0
    0x26f6c1a: je     26f6c2a
    0x26f6c1c: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c1f: mov    rcx,QWORD PTR [rip+0x1414142]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f6c26: cmp    eax,DWORD PTR [rcx]
    0x26f6c28: je     26f6c47
    0x26f6c2a: cmp    BYTE PTR [rsp+0x5],0x0
    0x26f6c2f: je     26f7565
    0x26f6c35: mov    eax,DWORD PTR [rbp+0x0]
    0x26f6c38: mov    rcx,QWORD PTR [rip+0x1416a99]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6c3f: cmp    eax,DWORD PTR [rcx]
    0x26f6c41: jne    26f7565
    0x26f6c47: lea    rdi,[rsp+0x48]
    0x26f6c4c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f6c51: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6c56: mov    rax,QWORD PTR [rdi]
    0x26f6c59: mov    QWORD PTR [rsp+0x38],rbp
    0x26f6c5e: lea    rsi,[rbp+0x4]
    0x26f6c62: mov    QWORD PTR [rsp+0x30],rsi
    0x26f6c67: call   QWORD PTR [rax+0x78]
    0x26f6c6a: mov    rbp,rax
    0x26f6c6d: mov    rdi,rbp
    0x26f6c70: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f6c75: mov    r15d,eax
    0x26f6c78: cmp    r14d,0xffffffff
    0x26f6c7c: je     26f6cac
    0x26f6c7e: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6c82: mov    rdi,rbp
    0x26f6c85: call   QWORD PTR [rax+0x38]
    0x26f6c88: lea    r13,[rsp+0x90]
    0x26f6c90: mov    rdi,r13
    0x26f6c93: mov    rsi,rax
    0x26f6c96: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f6c9b: mov    rdi,r13
    0x26f6c9e: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f6ca3: cmp    eax,r14d
    0x26f6ca6: jne    26f7560
    0x26f6cac: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6cb1: mov    eax,DWORD PTR [rax]
    0x26f6cb3: mov    rcx,QWORD PTR [rip+0x140fcee]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f6cba: cmp    eax,DWORD PTR [rcx]
    0x26f6cbc: jne    26f6cce
    0x26f6cbe: mov    rdi,rbp
    0x26f6cc1: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x26f6cc6: test   al,al
    0x26f6cc8: jne    26f7560
    0x26f6cce: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6cd3: mov    eax,DWORD PTR [rax]
    0x26f6cd5: mov    rcx,QWORD PTR [rip+0x141408c]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f6cdc: cmp    eax,DWORD PTR [rcx]
    0x26f6cde: jne    26f6d2f
    0x26f6ce0: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6ce4: mov    rdi,rbp
    0x26f6ce7: call   QWORD PTR [rax+0x38]
    0x26f6cea: mov    rdi,rax
    0x26f6ced: call   1e961e0 <GameCore::Map::Plot::CityAttributes::IsDistrictComplete() const@plt>
    0x26f6cf2: test   al,al
    0x26f6cf4: je     26f7560
    0x26f6cfa: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6cfe: mov    rdi,rbp
    0x26f6d01: call   QWORD PTR [rax+0x38]
    0x26f6d04: mov    rdi,rax
    0x26f6d07: call   1f1f810 <GameCore::Map::Plot::CityAttributes::IsDistrictPillaged() const@plt>
    0x26f6d0c: test   al,al
    0x26f6d0e: jne    26f7560
    0x26f6d14: mov    rax,QWORD PTR [rbp+0x0]
    0x26f6d18: mov    rdi,rbp
    0x26f6d1b: call   QWORD PTR [rax+0x38]
    0x26f6d1e: mov    rdi,rax
    0x26f6d21: call   1eb62d0 <GameCore::Map::Plot::CityAttributes::GetWonderType() const@plt>
    0x26f6d26: cmp    eax,0xffffffff
    0x26f6d29: jne    26f7560
    0x26f6d2f: mov    rdi,r12
    0x26f6d32: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f6d37: mov    rbp,rax
    0x26f6d3a: mov    rdi,r12
    0x26f6d3d: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f6d42: mov    QWORD PTR [rsp+0x60],rax
    0x26f6d47: cmp    rbp,rax
    0x26f6d4a: je     26f7310
    0x26f6d50: xor    r15b,0x1
    0x26f6d54: xor    eax,eax
    0x26f6d56: mov    QWORD PTR [rsp+0x88],rax
    0x26f6d5e: xor    eax,eax
    0x26f6d60: mov    QWORD PTR [rsp+0x8],rax
    0x26f6d65: xor    eax,eax
    0x26f6d67: mov    QWORD PTR [rsp+0x78],rax
    0x26f6d6c: nop    DWORD PTR [rax+0x0]
    0x26f6d70: mov    rdi,rbp
    0x26f6d73: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f6d78: mov    r14,rax
    0x26f6d7b: mov    rdi,rbp
    0x26f6d7e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f6d83: mov    r12,rax
    0x26f6d86: cmp    r14,r12
    0x26f6d89: je     26f713d
    0x26f6d8f: nop
    0x26f6d90: mov    rdi,rbx
    0x26f6d93: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f6d98: mov    esi,DWORD PTR [r14]
    0x26f6d9b: mov    rdi,rax
    0x26f6d9e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f6da3: mov    r13,rax
    0x26f6da6: test   r13,r13
    0x26f6da9: je     26f7130
    0x26f6daf: mov    rdi,r13
    0x26f6db2: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f6db7: cmp    eax,0x2
    0x26f6dba: setne  al
    0x26f6dbd: or     al,r15b
    0x26f6dc0: cmp    al,0x1
    0x26f6dc2: jne    26f7130
    0x26f6dc8: mov    rdi,r13
    0x26f6dcb: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f6dd0: test   eax,eax
    0x26f6dd2: jg     26f7130
    0x26f6dd8: mov    rdi,r13
    0x26f6ddb: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f6de0: mov    rdi,rax
    0x26f6de3: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26f6de8: cmp    eax,0x1
    0x26f6deb: ja     26f7130
    0x26f6df1: mov    rdi,r13
    0x26f6df4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f6df9: test   al,al
    0x26f6dfb: jne    26f7130
    0x26f6e01: mov    QWORD PTR [rsp+0x20],rbp
    0x26f6e06: lea    rbp,[rsp+0xc8]
    0x26f6e0e: mov    rdi,rbp
    0x26f6e11: mov    rsi,r13
    0x26f6e14: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f6e19: xor    esi,esi
    0x26f6e1b: lea    rbx,[rsp+0x90]
    0x26f6e23: mov    rdi,rbx
    0x26f6e26: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f6e2b: mov    rdi,rbp
    0x26f6e2e: mov    rsi,rbx
    0x26f6e31: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f6e36: test   al,al
    0x26f6e38: je     26f6e5b
    0x26f6e3a: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6e3f: mov    eax,DWORD PTR [rax]
    0x26f6e41: mov    rcx,QWORD PTR [rip+0x1416890]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6e48: cmp    eax,DWORD PTR [rcx]
    0x26f6e4a: jne    26f6e6d
    0x26f6e4c: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e54: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e59: jmp    26f6e92
    0x26f6e5b: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e63: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e68: jmp    26f7130
    0x26f6e6d: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f6e72: mov    rdi,rax
    0x26f6e75: mov    rsi,r13
    0x26f6e78: call   1f3bde0 <GameCore::Rules::Combat::Instance::CanPillage(GameCore::Unit::Instance const*)@plt>
    0x26f6e7d: test   al,al
    0x26f6e7f: mov    rbx,QWORD PTR [rsp+0xb0]
    0x26f6e87: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f6e8c: je     26f7130
    0x26f6e92: mov    rdi,r13
    0x26f6e95: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6e9a: mov    rdi,rax
    0x26f6e9d: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6ea2: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f6ea7: test   al,al
    0x26f6ea9: jne    26f7130
    0x26f6eaf: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x26f6eb4: mov    QWORD PTR [rsp+0x18],rax
    0x26f6eb9: mov    rcx,QWORD PTR [rax]
    0x26f6ebc: mov    rax,QWORD PTR [rcx+0x50]
    0x26f6ec0: mov    QWORD PTR [rsp+0x10],rax
    0x26f6ec5: lea    rax,[rsp+0x90]
    0x26f6ecd: mov    rdi,rax
    0x26f6ed0: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f6ed5: xor    ecx,ecx
    0x26f6ed7: xor    r8d,r8d
    0x26f6eda: xor    r9d,r9d
    0x26f6edd: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f6ee2: mov    rsi,r13
    0x26f6ee5: lea    rdx,[rsp+0x90]
    0x26f6eed: call   QWORD PTR [rsp+0x10]
    0x26f6ef1: lea    rdi,[rsp+0x90]
    0x26f6ef9: mov    BYTE PTR [rsp+0x10],al
    0x26f6efd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f6f02: cmp    BYTE PTR [rsp+0x10],0x0
    0x26f6f07: je     26f7130
    0x26f6f0d: mov    rdi,r13
    0x26f6f10: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f6f15: lea    rdi,[rsp+0x40]
    0x26f6f1a: mov    rsi,rax
    0x26f6f1d: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f6f22: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f6f27: mov    rdi,rax
    0x26f6f2a: mov    rsi,r13
    0x26f6f2d: call   1f98b90 <GameCore::Rules::Combat::Instance::GetMinimumCoastalRaidMovement(GameCore::Unit::Instance const*)@plt>
    0x26f6f32: mov    rdi,r13
    0x26f6f35: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f6f3a: test   eax,eax
    0x26f6f3c: je     26f6f48
    0x26f6f3e: mov    DWORD PTR [rsp+0x18],0x0
    0x26f6f46: jmp    26f6f5c
    0x26f6f48: mov    rdi,r13
    0x26f6f4b: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x26f6f50: mov    rdi,rax
    0x26f6f53: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x26f6f58: mov    DWORD PTR [rsp+0x18],eax
    0x26f6f5c: mov    rdi,r13
    0x26f6f5f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f6f64: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f6f69: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6f6e: mov    QWORD PTR [rsp+0x70],rax
    0x26f6f73: mov    rdx,rax
    0x26f6f76: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f6f7b: mov    DWORD PTR [rsp+0x10],eax
    0x26f6f7f: lea    rdi,[rsp+0x40]
    0x26f6f84: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x26f6f89: add    eax,eax
    0x26f6f8b: cmp    DWORD PTR [rsp+0x10],eax
    0x26f6f8f: jl     26f6fa7
    0x26f6f91: mov    rax,QWORD PTR [rsp+0x38]
    0x26f6f96: mov    eax,DWORD PTR [rax]
    0x26f6f98: mov    rcx,QWORD PTR [rip+0x1416739]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f6f9f: cmp    eax,DWORD PTR [rcx]
    0x26f6fa1: jne    26f7130
    0x26f6fa7: lea    rdi,[rsp+0x90]
    0x26f6faf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f6fb4: mov    rdi,r13
    0x26f6fb7: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6fbc: test   rax,rax
    0x26f6fbf: je     26f70a9
    0x26f6fc5: movzx  eax,BYTE PTR [rsp+0x18]
    0x26f6fca: mov    DWORD PTR [rsp+0x10],eax
    0x26f6fce: mov    rdi,r13
    0x26f6fd1: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f6fd6: mov    edx,0x2
    0x26f6fdb: mov    ecx,0x1
    0x26f6fe0: mov    rdi,rax
    0x26f6fe3: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f6fe8: mov    r8d,DWORD PTR [rsp+0x10]
    0x26f6fed: lea    r9,[rsp+0x90]
    0x26f6ff5: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f6ffa: test   al,al
    0x26f6ffc: je     26f70a9
    0x26f7002: mov    rdi,r13
    0x26f7005: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f700a: mov    QWORD PTR [rsp+0xf0],0x0
    0x26f7016: xor    edx,edx
    0x26f7018: xor    ecx,ecx
    0x26f701a: mov    r8d,0x7fffffff
    0x26f7020: mov    rdi,rax
    0x26f7023: lea    rsi,[rsp+0x90]
    0x26f702b: lea    rbp,[rsp+0xd0]
    0x26f7033: mov    r9,rbp
    0x26f7036: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x26f703b: mov    rdi,rbp
    0x26f703e: mov    ebp,eax
    0x26f7040: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26f7045: test   ebp,ebp
    0x26f7047: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f704c: je     26f70a9
    0x26f704e: lea    rdi,[rsp+0x48]
    0x26f7053: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f7058: test   al,al
    0x26f705a: je     26f7080
    0x26f705c: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f7061: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f7066: lea    rdx,[rsp+0x90]
    0x26f706e: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f7073: cmp    eax,DWORD PTR [rsp+0x88]
    0x26f707a: jge    26f7130
    0x26f7080: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f7085: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f708a: lea    rdx,[rsp+0x90]
    0x26f7092: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f7097: mov    QWORD PTR [rsp+0x88],rax
    0x26f709f: mov    rax,QWORD PTR [rsp+0x90]
    0x26f70a7: jmp    26f710e
    0x26f70a9: mov    rax,QWORD PTR [rsp+0x38]
    0x26f70ae: mov    eax,DWORD PTR [rax]
    0x26f70b0: mov    rcx,QWORD PTR [rip+0x1416621]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x26f70b7: cmp    eax,DWORD PTR [rcx]
    0x26f70b9: jne    26f7130
    0x26f70bb: lea    rdi,[rsp+0x48]
    0x26f70c0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f70c5: test   al,al
    0x26f70c7: je     26f70e6
    0x26f70c9: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f70ce: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f70d3: mov    rdx,QWORD PTR [rsp+0x30]
    0x26f70d8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f70dd: cmp    eax,DWORD PTR [rsp+0x88]
    0x26f70e4: jge    26f7130
    0x26f70e6: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f70eb: mov    rsi,QWORD PTR [rsp+0x70]
    0x26f70f0: mov    rbp,QWORD PTR [rsp+0x30]
    0x26f70f5: mov    rdx,rbp
    0x26f70f8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f70fd: mov    QWORD PTR [rsp+0x88],rax
    0x26f7105: mov    rax,QWORD PTR [rbp+0x0]
    0x26f7109: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f710e: mov    QWORD PTR [rsp+0x48],rax
    0x26f7113: mov    eax,DWORD PTR [rsp+0x18]
    0x26f7117: mov    QWORD PTR [rsp+0x78],rax
    0x26f711c: mov    QWORD PTR [rsp+0x8],r13
    0x26f7121: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7130: add    r14,0x4
    0x26f7134: cmp    r12,r14
    0x26f7137: jne    26f6d90
    0x26f713d: add    rbp,0x118
    0x26f7144: cmp    rbp,QWORD PTR [rsp+0x60]
    0x26f7149: jne    26f6d70
    0x26f714f: lea    rdi,[rsp+0x48]
    0x26f7154: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f7159: cmp    QWORD PTR [rsp+0x8],0x0
    0x26f715f: mov    r12,QWORD PTR [rsp+0x80]
    0x26f7167: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f716c: je     26f7560
    0x26f7172: test   al,al
    0x26f7174: je     26f7560
    0x26f717a: mov    esi,0x1
    0x26f717f: mov    r12,QWORD PTR [rsp+0x8]
    0x26f7184: mov    rdi,r12
    0x26f7187: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f718c: mov    rdi,r12
    0x26f718f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7194: lea    rdi,[rsp+0x40]
    0x26f7199: mov    rsi,rax
    0x26f719c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f71a1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f71a6: mov    rbp,rax
    0x26f71a9: mov    rax,QWORD PTR [rbp+0x0]
    0x26f71ad: mov    r14,QWORD PTR [rax+0x68]
    0x26f71b1: mov    esi,DWORD PTR [rsp+0x48]
    0x26f71b5: mov    edx,DWORD PTR [rsp+0x4c]
    0x26f71b9: xor    ecx,ecx
    0x26f71bb: lea    r15,[rsp+0x90]
    0x26f71c3: mov    rdi,r15
    0x26f71c6: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f71cb: xor    ecx,ecx
    0x26f71cd: mov    rdi,rbp
    0x26f71d0: mov    rsi,r12
    0x26f71d3: mov    rdx,r15
    0x26f71d6: call   r14
    0x26f71d9: mov    rdi,r15
    0x26f71dc: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f71e1: test   BYTE PTR [rsp+0x78],0x1
    0x26f71e6: jne    26f731f
    0x26f71ec: mov    rdi,r12
    0x26f71ef: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f71f4: mov    rdi,rax
    0x26f71f7: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f71fc: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7201: test   al,al
    0x26f7203: je     26f7442
    0x26f7209: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f720e: mov    rbp,rax
    0x26f7211: mov    rax,QWORD PTR [rbp+0x0]
    0x26f7215: mov    r14,QWORD PTR [rax+0x68]
    0x26f7219: mov    rdi,r15
    0x26f721c: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f7221: xor    ecx,ecx
    0x26f7223: mov    rdi,rbp
    0x26f7226: mov    rsi,r12
    0x26f7229: mov    rdx,r15
    0x26f722c: call   r14
    0x26f722f: mov    rdi,r15
    0x26f7232: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f7237: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f723d: je     26f7442
    0x26f7243: mov    r14,QWORD PTR [rsp+0x50]
    0x26f7248: mov    rax,QWORD PTR [r14]
    0x26f724b: mov    rax,QWORD PTR [rax+0x10]
    0x26f724f: mov    QWORD PTR [rsp+0x20],rax
    0x26f7254: mov    rdi,rbx
    0x26f7257: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f725c: mov    DWORD PTR [rsp+0x60],eax
    0x26f7260: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f7268: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f726d: mov    rdi,rax
    0x26f7270: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f7275: mov    QWORD PTR [rsp+0x18],rax
    0x26f727a: mov    rdi,r12
    0x26f727d: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f7282: mov    rdi,rax
    0x26f7285: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f728a: mov    r15,rax
    0x26f728d: mov    eax,DWORD PTR [rsp+0x40]
    0x26f7291: mov    QWORD PTR [rsp+0x10],rax
    0x26f7296: mov    eax,DWORD PTR [rsp+0x44]
    0x26f729a: mov    QWORD PTR [rsp+0x70],rax
    0x26f729f: mov    rax,QWORD PTR [rsp+0x38]
    0x26f72a4: mov    ecx,DWORD PTR [rax+0x4]
    0x26f72a7: mov    QWORD PTR [rsp+0x78],rcx
    0x26f72ac: mov    r13d,DWORD PTR [rax+0x8]
    0x26f72b0: mov    rdi,r12
    0x26f72b3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f72b8: mov    r12d,DWORD PTR [rax]
    0x26f72bb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f72c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f72c5: mov    ebp,DWORD PTR [rax+0x4]
    0x26f72c8: mov    eax,0x0
    0x26f72cd: mov    rdi,r14
    0x26f72d0: lea    rsi,[rip+0x80f2e2]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f72d7: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f72db: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f72df: mov    r8,QWORD PTR [rsp+0x18]
    0x26f72e4: mov    r9,r15
    0x26f72e7: push   rbp
    0x26f72e8: push   r12
    0x26f72ea: mov    r12,QWORD PTR [rsp+0x18]
    0x26f72ef: push   r13
    0x26f72f1: push   QWORD PTR [rsp+0x90]
    0x26f72f8: push   QWORD PTR [rsp+0x90]
    0x26f72ff: push   QWORD PTR [rsp+0x38]
    0x26f7303: call   QWORD PTR [rsp+0x50]
    0x26f7307: add    rsp,0x30
    0x26f730b: jmp    26f7442
    0x26f7310: lea    rdi,[rsp+0x48]
    0x26f7315: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f731a: jmp    26f7560
    0x26f731f: mov    rdi,r15
    0x26f7322: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f7327: lea    rdi,[rsp+0xc0]
    0x26f732f: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f7334: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f7339: lea    rdi,[rsp+0xc0]
    0x26f7341: lea    rsi,[rsp+0x90]
    0x26f7349: call   1ecf700 <GameCore::Unit::Operations::CoastalRaid::MakeRequest(GameCore::PlotCoord, GameCore::Unit::Operations::Request*)@plt>
    0x26f734e: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f7353: mov    rbp,QWORD PTR [rax]
    0x26f7356: xor    ecx,ecx
    0x26f7358: mov    rdi,rax
    0x26f735b: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f7360: lea    rdx,[rsp+0x90]
    0x26f7368: call   QWORD PTR [rbp+0x68]
    0x26f736b: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f7371: je     26f7430
    0x26f7377: mov    rax,QWORD PTR [rsp+0x50]
    0x26f737c: mov    rax,QWORD PTR [rax]
    0x26f737f: mov    rax,QWORD PTR [rax+0x10]
    0x26f7383: mov    QWORD PTR [rsp+0x20],rax
    0x26f7388: mov    rdi,rbx
    0x26f738b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f7390: mov    DWORD PTR [rsp+0x60],eax
    0x26f7394: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f739c: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f73a1: mov    rdi,rax
    0x26f73a4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f73a9: mov    QWORD PTR [rsp+0x10],rax
    0x26f73ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73b3: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f73b8: mov    rdi,rax
    0x26f73bb: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f73c0: mov    rbp,rax
    0x26f73c3: mov    eax,DWORD PTR [rsp+0x40]
    0x26f73c7: mov    QWORD PTR [rsp+0x18],rax
    0x26f73cc: mov    r12d,DWORD PTR [rsp+0x44]
    0x26f73d1: mov    rax,QWORD PTR [rsp+0x38]
    0x26f73d6: mov    r14d,DWORD PTR [rax+0x4]
    0x26f73da: mov    r13d,DWORD PTR [rax+0x8]
    0x26f73de: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73e3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f73e8: mov    r15d,DWORD PTR [rax]
    0x26f73eb: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f73f0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f73f5: mov    r10d,DWORD PTR [rax+0x4]
    0x26f73f9: mov    eax,0x0
    0x26f73fe: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f7403: lea    rsi,[rip+0x80f1af]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f740a: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f740e: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f7412: mov    r8,QWORD PTR [rsp+0x10]
    0x26f7417: mov    r9,rbp
    0x26f741a: push   r10
    0x26f741c: push   r15
    0x26f741e: push   r13
    0x26f7420: push   r14
    0x26f7422: push   r12
    0x26f7424: push   QWORD PTR [rsp+0x40]
    0x26f7428: call   QWORD PTR [rsp+0x50]
    0x26f742c: add    rsp,0x30
    0x26f7430: lea    rdi,[rsp+0x90]
    0x26f7438: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f743d: mov    r12,QWORD PTR [rsp+0x8]
    0x26f7442: mov    rdi,r12
    0x26f7445: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f744a: mov    rdi,rax
    0x26f744d: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f7452: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7457: test   al,al
    0x26f7459: je     26f7463
    0x26f745b: mov    rdi,r12
    0x26f745e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f7463: mov    rdi,r12
    0x26f7466: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f746b: lea    rdi,[rsp+0x40]
    0x26f7470: mov    rsi,rax
    0x26f7473: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f7478: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f747e: je     26f7547
    0x26f7484: test   al,al
    0x26f7486: je     26f7547
    0x26f748c: mov    r14,QWORD PTR [rsp+0x50]
    0x26f7491: mov    rax,QWORD PTR [r14]
    0x26f7494: mov    rax,QWORD PTR [rax+0x10]
    0x26f7498: mov    QWORD PTR [rsp+0x20],rax
    0x26f749d: mov    rdi,rbx
    0x26f74a0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f74a5: mov    DWORD PTR [rsp+0x60],eax
    0x26f74a9: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f74b1: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f74b6: mov    rdi,rax
    0x26f74b9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f74be: mov    QWORD PTR [rsp+0x10],rax
    0x26f74c3: mov    rdi,r12
    0x26f74c6: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f74cb: mov    rdi,rax
    0x26f74ce: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f74d3: mov    r15,rax
    0x26f74d6: mov    eax,DWORD PTR [rsp+0x40]
    0x26f74da: mov    QWORD PTR [rsp+0x30],rax
    0x26f74df: mov    eax,DWORD PTR [rsp+0x44]
    0x26f74e3: mov    QWORD PTR [rsp+0x18],rax
    0x26f74e8: mov    rax,QWORD PTR [rsp+0x38]
    0x26f74ed: mov    ecx,DWORD PTR [rax+0x4]
    0x26f74f0: mov    QWORD PTR [rsp+0x8],rcx
    0x26f74f5: mov    r13d,DWORD PTR [rax+0x8]
    0x26f74f9: mov    rdi,r12
    0x26f74fc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f7501: mov    rdi,r12
    0x26f7504: mov    r12d,DWORD PTR [rax]
    0x26f7507: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f750c: mov    ebp,DWORD PTR [rax+0x4]
    0x26f750f: mov    eax,0x0
    0x26f7514: mov    rdi,r14
    0x26f7517: lea    rsi,[rip+0x80f09b]        # 2f065b9 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4d9>
    0x26f751e: mov    edx,DWORD PTR [rsp+0x6c]
    0x26f7522: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f7526: mov    r8,QWORD PTR [rsp+0x10]
    0x26f752b: mov    r9,r15
    0x26f752e: push   rbp
    0x26f752f: push   r12
    0x26f7531: push   r13
    0x26f7533: push   QWORD PTR [rsp+0x20]
    0x26f7537: push   QWORD PTR [rsp+0x38]
    0x26f753b: push   QWORD PTR [rsp+0x58]
    0x26f753f: call   QWORD PTR [rsp+0x50]
    0x26f7543: add    rsp,0x30
    0x26f7547: mov    r12,QWORD PTR [rsp+0x80]
    0x26f754f: mov    r14d,DWORD PTR [rsp+0x2c]
    0x26f7554: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f7560: mov    rbp,QWORD PTR [rsp+0x38]
    0x26f7565: add    rbp,0x28
    0x26f7569: cmp    rbp,QWORD PTR [rsp+0xb8]
    0x26f7571: jne    26f6c00
    0x26f7577: add    rsp,0x108
    0x26f757e: pop    rbx
    0x26f757f: pop    r12
    0x26f7581: pop    r13
    0x26f7583: pop    r14
    0x26f7585: pop    r15
    0x26f7587: pop    rbp
    0x26f7588: ret
    0x26f7589: mov    rbx,rax
    0x26f758c: jmp    26f75ad
    0x26f758e: mov    rbx,rax
    0x26f7591: lea    rdi,[rsp+0xd0]
    0x26f7599: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x26f759e: jmp    26f75ba
    0x26f75a0: mov    rbx,rax
    0x26f75a3: jmp    26f75ad
    0x26f75a5: mov    rbx,rax
    0x26f75a8: jmp    26f75ad
    0x26f75aa: mov    rbx,rax
    0x26f75ad: lea    rdi,[rsp+0x90]
    0x26f75b5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f75ba: mov    rdi,rbx
    0x26f75bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    using namespace Unit::Operations;
    const auto* operation = currentTree.GetOperation();
    const auto& config = player.game->GetConfiguration(player.id);
    if (!operation || config.IsHuman() ||
        (!config.IsMinor() && config.level != Simulation::Initialization::barbarian)) return;

    const auto* registry = player.game->operations;
    if (!registry && player.game->components)
        registry = Simulation::UnitOperations::Registry::Get(*player.game->components);
    if (!registry || !player.game->commands || !player.game->commands->worlds.formation) return;
    const auto* pillage = dynamic_cast<const Unit::Operations::XP2::Pillage*>(
        registry->GetHandlerFromHash(Pillage::GetOperationHash()));
    if (!pillage) return;
    const auto& yields = pillage->world.build.yields;
    const auto& map = yields.map;
    const auto* center = map.GetPlot(operation->GetTargetPoint());
    const unsigned city = center ? yields.plots.at(center->index).city_id : UINT32_MAX;
    const auto& fields = data.get<OperationPillageData>();
    const bool districts = pillageEnabled(fields.PillageDistricts);
    const bool improvements = pillageEnabled(fields.PillageImprovements);
    const bool huts = pillageEnabled(fields.GoodyHuts);
    const auto& targets = player.GetTargets();
    if (targets.begin() == targets.end()) return;
    const auto improvement = targets.resolve("TARGET_ENEMY_IMPROVEMENT");
    const auto district = targets.resolve("TARGET_ENEMY_PASSIVE_DISTRICT");
    const auto hut = targets.resolve("TARGET_GOODY_HUT");
    for (const auto& target : targets) {
        const auto type = target.TargetType;
        if (type == AiTargetType{-1} || !((improvements && type == improvement) ||
            (districts && type == district) || (huts && type == hut))) continue;
        const auto* point = map.GetPlot(target.Location);
        if (!point) continue;
        const auto& tile = yields.plots.at(point->index);
        const bool water = tile.IsWater(yields.defs);
        if (city != UINT32_MAX && tile.city_id != city) continue;
        if (type == improvement && tile.IsImprovementPillaged()) continue;
        if (type == district && (!tile.IsDistrictComplete() || tile.IsDistrictPillaged() ||
                                 tile.GetWonderType() != -1)) continue;

        auto destination = PlotCoord::Default();
        Unit::Instance* selected = nullptr;
        int bestDistance = 0;
        bool raid = false;
        for (const auto& team : *operation) {
            for (auto id : team) {
                auto& roster = *player.EditUnits();
                auto* unit = RecycledIDContainer<Unit::Instance>::Find(roster.units, id);
                if (!unit) continue;
                const auto& moving = roster.movement.units.at(unit->GetID());
                if (moving.GetDomain() == 2 && water) continue;
                const auto& row = player.game->grants->types.at(unit->GetType());
                const Simulation::Stats::Unit stats{unit->health, unit->GetType(), row.domain,
                    row.ranged, row.bombard, unit->hero_ranged_modifier};
                if (stats.GetBombardCombat() > 0) continue;
                const auto* group = roster.movement.GetFormation(unit->GetID());
                if (!group || Simulation::FormationCommands::GetUnitCount(*group) > 1 ||
                    unit->operations.IsDelayedDeath() || moving.GetMovesRemaining() <= 0) continue;
                if (type != hut && !Simulation::UnitPillage::CanPillage(moving)) continue;
                // The unequal branch at 0x26f6ea9 skips the unit, even for huts.
                if (unit->GetLocation() != target.Location) continue;
                auto& orders = player.game->commands->worlds.formation->operations(*unit);
                if (orders.context.registry != registry || !orders.CanStart(Pillage::MakeRequest(orders.context)))
                    continue;

                const auto moves = FixedPointT<8>::FromRaw(group->GetMovesRemaining());
                const auto* coastal = dynamic_cast<const Unit::Operations::XP2::CoastalRaid*>(
                    registry->GetHandlerFromHash(CoastalRaid::GetOperationHash()));
                if (coastal) (void)coastal->world.GetMinimumCoastalRaidMovement(*unit);
                if (moving.GetDomain() == 0 && !coastal) continue;
                const bool canRaid = moving.GetDomain() == 0 && coastal->world.capture.Effects(*unit).CanConductRaid();
                const auto& origin = unit->GetLocation();
                if (map.GetPlotDistance(target.Location, origin) >= 2 * moves.AsInt() && type != hut) continue;
                auto candidate = PlotCoord::Default();
                const auto* planner = unit->GetAiPlanner();
                bool reachable = planner && planner->CanReach(target.Location, 2, true, canRaid, &candidate);
                if (reachable) {
                    if (!orders.moves || !orders.moves->placement_rules)
                        throw std::logic_error("operation pillage requires formation placement");
                    const auto& rules = *orders.moves->placement_rules;
                    reachable = group->IsValidLocation(rules.units, candidate, 0, nullptr,
                                                       INT32_MAX, {}, rules.Validator()) != 0;
                }
                if (!reachable) {
                    if (type != hut) continue;
                    candidate = target.Location;
                }
                const int distance = map.GetPlotDistance(origin, candidate);
                if (destination.IsValid() && distance >= bestDistance) continue;
                bestDistance = distance;
                destination = candidate;
                selected = unit;
                raid = canRaid;
            }
        }
        if (!destination.IsValid() || !selected) continue;
        player.roster->manager.SetProcessedTurn(selected->GetID(), true);
        auto& formations = *player.game->commands->worlds.formation;
        auto& orders = formations.operations(*selected);
        orders.Add(MoveTo::MakeRequest(orders.context, destination.x, destination.y, 0));
        if (raid) {
            Simulation::SkipTurn::Request request;
            CoastalRaid::MakeRequest(*registry, target.Location, request);
            orders.Add(request);
        } else if (selected->GetLocation() == target.Location) {
            orders.Add(Pillage::MakeRequest(orders.context));
        }
        if (selected->GetLocation() == target.Location) formations.lifetime.FinishMoves(*selected);
    }
}

} // namespace GameCore::AI::BehaviorTree
