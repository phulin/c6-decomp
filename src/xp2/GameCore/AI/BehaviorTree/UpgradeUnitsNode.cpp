#include "xp2/GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d98a0
GameCore::AI::BehaviorTree::ACTION_STATE UpgradeUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d98a0: push   rbp
    0x26d98a1: push   r15
    0x26d98a3: push   r14
    0x26d98a5: push   rbx
    0x26d98a6: sub    rsp,0x18
    0x26d98aa: mov    r15,rdx
    0x26d98ad: mov    rbx,rsi
    0x26d98b0: mov    rdi,rsp
    0x26d98b3: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d98b8: mov    rdi,rbx
    0x26d98bb: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d98c0: mov    r14,rax
    0x26d98c3: mov    rdi,r15
    0x26d98c6: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d98cb: mov    rdx,rsp
    0x26d98ce: mov    rdi,r14
    0x26d98d1: mov    esi,eax
    0x26d98d3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d98d8: mov    rbx,rsp
    0x26d98db: mov    rdi,rbx
    0x26d98de: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d98e3: xor    ecx,ecx
    0x26d98e5: test   eax,eax
    0x26d98e7: sete   cl
    0x26d98ea: lea    ebp,[rcx+rcx*1]
    0x26d98ed: add    ebp,0x1
    0x26d98f0: mov    rdi,rbx
    0x26d98f3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d98f8: mov    eax,ebp
    0x26d98fa: add    rsp,0x18
    0x26d98fe: pop    rbx
    0x26d98ff: pop    r14
    0x26d9901: pop    r15
    0x26d9903: pop    rbp
    0x26d9904: ret
    0x26d9905: mov    rbx,rax
    0x26d9908: mov    rdi,rsp
    0x26d990b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9910: mov    rdi,rbx
    0x26d9913: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d98a0);
}

// XP2 pending 0x26d9920
const char * UpgradeUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d9920: mov    rdi,rcx
    0x26d9923: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d9920);
}

// XP2 pending 0x26d9930
void UpgradeUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d9930: push   rbp
    0x26d9931: push   r15
    0x26d9933: push   r14
    0x26d9935: push   r13
    0x26d9937: push   r12
    0x26d9939: push   rbx
    0x26d993a: sub    rsp,0x48
    0x26d993e: mov    r14,rcx
    0x26d9941: mov    r15,rsi
    0x26d9944: mov    rbx,rdi
    0x26d9947: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26d994c: test   rax,rax
    0x26d994f: je     26d9962
    0x26d9951: mov    rdi,rbx
    0x26d9954: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26d9959: cmp    BYTE PTR [rax],0x0
    0x26d995c: setne  r12b
    0x26d9960: jmp    26d9965
    0x26d9962: mov    r12b,0x1
    0x26d9965: mov    rdi,r14
    0x26d9968: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d996d: test   al,al
    0x26d996f: jne    26d9c07
    0x26d9975: lea    rdi,[rsp+0x30]
    0x26d997a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d997f: mov    rdi,r14
    0x26d9982: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d9987: mov    rbx,rax
    0x26d998a: mov    rdi,r15
    0x26d998d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9992: lea    rdx,[rsp+0x30]
    0x26d9997: mov    rdi,rbx
    0x26d999a: mov    esi,eax
    0x26d999c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d99a1: lea    rbp,[rsp+0x30]
    0x26d99a6: mov    rdi,rbp
    0x26d99a9: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d99ae: mov    rbx,rax
    0x26d99b1: mov    rdi,rbp
    0x26d99b4: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d99b9: mov    r15,rax
    0x26d99bc: cmp    rbx,r15
    0x26d99bf: je     26d9bfd
    0x26d99c5: mov    eax,r12d
    0x26d99c8: xor    al,0x1
    0x26d99ca: mov    BYTE PTR [rsp+0xf],al
    0x26d99ce: xchg   ax,ax
    0x26d99d0: mov    ebp,DWORD PTR [rbx]
    0x26d99d2: mov    rdi,r14
    0x26d99d5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d99da: mov    rdi,rax
    0x26d99dd: mov    esi,ebp
    0x26d99df: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d99e4: mov    r13,rax
    0x26d99e7: test   r13,r13
    0x26d99ea: je     26d9bf0
    0x26d99f0: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d99f5: xor    edx,edx
    0x26d99f7: xor    ecx,ecx
    0x26d99f9: mov    rdi,rax
    0x26d99fc: mov    rsi,r13
    0x26d99ff: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x26d9a04: test   al,al
    0x26d9a06: je     26d9ad0
    0x26d9a0c: mov    rdi,r14
    0x26d9a0f: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x26d9a14: mov    rdi,rax
    0x26d9a17: mov    rsi,r13
    0x26d9a1a: call   1e2d8d0 <GameCore::AI::Economic::TryUpgradeUnit(GameCore::Unit::Instance*)@plt>
    0x26d9a1f: or     al,BYTE PTR [rsp+0xf]
    0x26d9a23: jne    26d9bf0
    0x26d9a29: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d9a2e: mov    rdi,rax
    0x26d9a31: mov    rsi,r13
    0x26d9a34: call   1f32b50 <GameCore::Unit::Upgrade::Manager::ResourceForUpgrade(GameCore::Unit::Instance const*) const@plt>
    0x26d9a39: cmp    eax,0xffffffff
    0x26d9a3c: je     26d9a7d
    0x26d9a3e: mov    rdi,r13
    0x26d9a41: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26d9a46: mov    rdi,rax
    0x26d9a49: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x26d9a4e: cmp    eax,0x1
    0x26d9a51: jg     26d9bf0
    0x26d9a57: mov    rdi,r14
    0x26d9a5a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9a5f: mov    rbp,rax
    0x26d9a62: mov    rdi,r13
    0x26d9a65: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d9a6a: mov    rdi,rbp
    0x26d9a6d: mov    esi,eax
    0x26d9a6f: call   1e04780 <GameCore::Player::Units::GetNumUnitsOfType(GameCore::UnitTypes) const@plt>
    0x26d9a74: cmp    eax,0xb
    0x26d9a77: jl     26d9bf0
    0x26d9a7d: lea    rdi,[rsp+0x10]
    0x26d9a82: call   1e930f0 <GameCore::Unit::Commands::Delete::MakeRequest()@plt>
    0x26d9a87: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9a8c: mov    rbp,QWORD PTR [rax]
    0x26d9a8f: xor    ecx,ecx
    0x26d9a91: xor    r8d,r8d
    0x26d9a94: mov    rdi,rax
    0x26d9a97: mov    rsi,r13
    0x26d9a9a: lea    rdx,[rsp+0x10]
    0x26d9a9f: call   QWORD PTR [rbp+0x50]
    0x26d9aa2: test   al,al
    0x26d9aa4: je     26d9be3
    0x26d9aaa: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9aaf: mov    rcx,QWORD PTR [rax]
    0x26d9ab2: mov    rdi,rax
    0x26d9ab5: mov    rsi,r13
    0x26d9ab8: lea    rdx,[rsp+0x10]
    0x26d9abd: call   QWORD PTR [rcx+0x60]
    0x26d9ac0: jmp    26d9be3
    0x26d9ac5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d9ad0: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d9ad5: mov    edx,0x1
    0x26d9ada: xor    ecx,ecx
    0x26d9adc: mov    rdi,rax
    0x26d9adf: mov    rsi,r13
    0x26d9ae2: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x26d9ae7: test   al,al
    0x26d9ae9: je     26d9b85
    0x26d9aef: test   r12b,r12b
    0x26d9af2: je     26d9bf0
    0x26d9af8: mov    rdi,r13
    0x26d9afb: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d9b00: test   rax,rax
    0x26d9b03: je     26d9bf0
    0x26d9b09: mov    rdi,r13
    0x26d9b0c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d9b11: mov    rdi,rax
    0x26d9b14: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26d9b19: mov    ebp,eax
    0x26d9b1b: mov    rdi,r13
    0x26d9b1e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26d9b23: cmp    ebp,eax
    0x26d9b25: jne    26d9bf0
    0x26d9b2b: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d9b30: mov    rdi,rax
    0x26d9b33: mov    rsi,r13
    0x26d9b36: call   1f32b50 <GameCore::Unit::Upgrade::Manager::ResourceForUpgrade(GameCore::Unit::Instance const*) const@plt>
    0x26d9b3b: cmp    eax,0xffffffff
    0x26d9b3e: jne    26d9bf0
    0x26d9b44: lea    rdi,[rsp+0x10]
    0x26d9b49: call   1e930f0 <GameCore::Unit::Commands::Delete::MakeRequest()@plt>
    0x26d9b4e: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9b53: mov    rbp,QWORD PTR [rax]
    0x26d9b56: xor    ecx,ecx
    0x26d9b58: xor    r8d,r8d
    0x26d9b5b: mov    rdi,rax
    0x26d9b5e: mov    rsi,r13
    0x26d9b61: lea    rdx,[rsp+0x10]
    0x26d9b66: call   QWORD PTR [rbp+0x50]
    0x26d9b69: test   al,al
    0x26d9b6b: je     26d9be3
    0x26d9b6d: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9b72: mov    rcx,QWORD PTR [rax]
    0x26d9b75: mov    rdi,rax
    0x26d9b78: mov    rsi,r13
    0x26d9b7b: lea    rdx,[rsp+0x10]
    0x26d9b80: call   QWORD PTR [rcx+0x60]
    0x26d9b83: jmp    26d9be3
    0x26d9b85: mov    esi,0xffffffff
    0x26d9b8a: mov    rdi,r13
    0x26d9b8d: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d9b92: mov    esi,0x1
    0x26d9b97: mov    rdi,r13
    0x26d9b9a: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d9b9f: test   r12b,r12b
    0x26d9ba2: je     26d9bf0
    0x26d9ba4: lea    rdi,[rsp+0x10]
    0x26d9ba9: call   1e930f0 <GameCore::Unit::Commands::Delete::MakeRequest()@plt>
    0x26d9bae: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9bb3: mov    rbp,QWORD PTR [rax]
    0x26d9bb6: xor    ecx,ecx
    0x26d9bb8: xor    r8d,r8d
    0x26d9bbb: mov    rdi,rax
    0x26d9bbe: mov    rsi,r13
    0x26d9bc1: lea    rdx,[rsp+0x10]
    0x26d9bc6: call   QWORD PTR [rbp+0x50]
    0x26d9bc9: test   al,al
    0x26d9bcb: je     26d9be3
    0x26d9bcd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9bd2: mov    rcx,QWORD PTR [rax]
    0x26d9bd5: mov    rdi,rax
    0x26d9bd8: mov    rsi,r13
    0x26d9bdb: lea    rdx,[rsp+0x10]
    0x26d9be0: call   QWORD PTR [rcx+0x60]
    0x26d9be3: lea    rdi,[rsp+0x10]
    0x26d9be8: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d9bed: nop    DWORD PTR [rax]
    0x26d9bf0: add    rbx,0x4
    0x26d9bf4: cmp    r15,rbx
    0x26d9bf7: jne    26d99d0
    0x26d9bfd: lea    rdi,[rsp+0x30]
    0x26d9c02: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9c07: add    rsp,0x48
    0x26d9c0b: pop    rbx
    0x26d9c0c: pop    r12
    0x26d9c0e: pop    r13
    0x26d9c10: pop    r14
    0x26d9c12: pop    r15
    0x26d9c14: pop    rbp
    0x26d9c15: ret
    0x26d9c16: jmp    26d9c31
    0x26d9c18: jmp    26d9c31
    0x26d9c1a: jmp    26d9c22
    0x26d9c1c: jmp    26d9c31
    0x26d9c1e: jmp    26d9c31
    0x26d9c20: jmp    26d9c22
    0x26d9c22: mov    rbx,rax
    0x26d9c25: lea    rdi,[rsp+0x10]
    0x26d9c2a: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d9c2f: jmp    26d9c34
    0x26d9c31: mov    rbx,rax
    0x26d9c34: lea    rdi,[rsp+0x30]
    0x26d9c39: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9c3e: mov    rdi,rbx
    0x26d9c41: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d9930);
}

} // namespace xp2::GameCore::AI::BehaviorTree
