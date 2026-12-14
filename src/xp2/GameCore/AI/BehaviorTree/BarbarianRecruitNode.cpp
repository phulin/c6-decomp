#include "xp2/GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b2ac0
GameCore::AI::BehaviorTree::ACTION_STATE BarbarianRecruitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b2ac0: push   rbp
    0x26b2ac1: push   r15
    0x26b2ac3: push   r14
    0x26b2ac5: push   r13
    0x26b2ac7: push   r12
    0x26b2ac9: push   rbx
    0x26b2aca: sub    rsp,0x78
    0x26b2ace: mov    r15,r8
    0x26b2ad1: mov    r14,rcx
    0x26b2ad4: mov    r13,rdi
    0x26b2ad7: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2adc: test   rax,rax
    0x26b2adf: je     26b2bb0
    0x26b2ae5: lea    rbx,[r13+0x10]
    0x26b2ae9: mov    rdi,rbx
    0x26b2aec: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2af1: xor    ebp,ebp
    0x26b2af3: mov    ecx,0x0
    0x26b2af8: test   rax,rax
    0x26b2afb: je     26b2b07
    0x26b2afd: mov    rdi,rbx
    0x26b2b00: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b05: mov    ecx,DWORD PTR [rax]
    0x26b2b07: mov    DWORD PTR [rsp+0x14],ecx
    0x26b2b0b: lea    rbx,[r13+0x20]
    0x26b2b0f: mov    rdi,rbx
    0x26b2b12: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b17: test   rax,rax
    0x26b2b1a: je     26b2b26
    0x26b2b1c: mov    rdi,rbx
    0x26b2b1f: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b24: mov    ebp,DWORD PTR [rax]
    0x26b2b26: mov    DWORD PTR [rsp+0x10],ebp
    0x26b2b2a: lea    rbx,[r13+0x30]
    0x26b2b2e: mov    rdi,rbx
    0x26b2b31: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b36: xor    ebp,ebp
    0x26b2b38: mov    ecx,0x0
    0x26b2b3d: test   rax,rax
    0x26b2b40: je     26b2b4c
    0x26b2b42: mov    rdi,rbx
    0x26b2b45: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b4a: mov    ecx,DWORD PTR [rax]
    0x26b2b4c: mov    DWORD PTR [rsp+0xc],ecx
    0x26b2b50: lea    rbx,[r13+0x40]
    0x26b2b54: mov    rdi,rbx
    0x26b2b57: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b5c: test   rax,rax
    0x26b2b5f: je     26b2b6b
    0x26b2b61: mov    rdi,rbx
    0x26b2b64: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b69: mov    ebp,DWORD PTR [rax]
    0x26b2b6b: mov    DWORD PTR [rsp+0x8],ebp
    0x26b2b6f: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b2b74: mov    QWORD PTR [rsp+0x18],rax
    0x26b2b79: mov    rdi,r13
    0x26b2b7c: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2b81: mov    ebp,DWORD PTR [rax]
    0x26b2b83: mov    rdi,r15
    0x26b2b86: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2b8b: mov    r12d,DWORD PTR [rax+0x34]
    0x26b2b8f: lea    rbx,[r13+0x50]
    0x26b2b93: mov    rdi,rbx
    0x26b2b96: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2b9b: test   rax,rax
    0x26b2b9e: je     26b2bbb
    0x26b2ba0: mov    rdi,rbx
    0x26b2ba3: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2ba8: cmp    BYTE PTR [rax],0x0
    0x26b2bab: setne  al
    0x26b2bae: jmp    26b2bbd
    0x26b2bb0: mov    r15d,0x4
    0x26b2bb6: jmp    26b2d78
    0x26b2bbb: xor    eax,eax
    0x26b2bbd: movzx  eax,al
    0x26b2bc0: lea    rdx,[rsp+0x14]
    0x26b2bc5: lea    rcx,[rsp+0x10]
    0x26b2bca: lea    r8,[rsp+0xc]
    0x26b2bcf: lea    r9,[rsp+0x8]
    0x26b2bd4: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2bd9: mov    esi,ebp
    0x26b2bdb: push   rax
    0x26b2bdc: push   r12
    0x26b2bde: call   1f2bc80 <GameCore::Barbarian::Manager::AdjustForceNeeded(int, unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool) const@plt>
    0x26b2be3: add    rsp,0x10
    0x26b2be7: mov    rdi,r13
    0x26b2bea: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2bef: mov    ebp,DWORD PTR [rax]
    0x26b2bf1: mov    rdi,r15
    0x26b2bf4: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2bf9: mov    r12d,DWORD PTR [rax+0x34]
    0x26b2bfd: mov    rdi,rbx
    0x26b2c00: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2c05: test   rax,rax
    0x26b2c08: je     26b2c1a
    0x26b2c0a: mov    rdi,rbx
    0x26b2c0d: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2c12: cmp    BYTE PTR [rax],0x0
    0x26b2c15: setne  al
    0x26b2c18: jmp    26b2c1c
    0x26b2c1a: xor    eax,eax
    0x26b2c1c: movzx  ecx,al
    0x26b2c1f: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2c24: mov    esi,ebp
    0x26b2c26: mov    edx,r12d
    0x26b2c29: call   1eb93c0 <GameCore::Barbarian::Manager::GetAttackForceForTribe(int, GameCore::HandicapTypes, bool) const@plt>
    0x26b2c2e: mov    rbx,rax
    0x26b2c31: mov    rdi,r13
    0x26b2c34: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2c39: mov    esi,DWORD PTR [rax]
    0x26b2c3b: mov    edx,DWORD PTR [rsp+0x14]
    0x26b2c3f: mov    ecx,DWORD PTR [rsp+0x10]
    0x26b2c43: mov    r8d,DWORD PTR [rsp+0xc]
    0x26b2c48: mov    r9d,DWORD PTR [rsp+0x8]
    0x26b2c4d: sub    rsp,0x8
    0x26b2c51: lea    rdi,[rsp+0x40]
    0x26b2c56: push   rbx
    0x26b2c57: call   1f1a750 <GameCore::AI::BehaviorTree::BarbarianRecruiter::BarbarianRecruiter(int, unsigned int, unsigned int, unsigned int, unsigned int, GameCore::Definition::BarbarianAttackForce const*)@plt>
    0x26b2c5c: add    rsp,0x10
    0x26b2c60: mov    rdi,r14
    0x26b2c63: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b2c68: mov    rbx,rax
    0x26b2c6b: mov    rdi,r15
    0x26b2c6e: call   1e5edf0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRecruitPriority() const@plt>
    0x26b2c73: mov    ebp,eax
    0x26b2c75: mov    rdi,r15
    0x26b2c78: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b2c7d: lea    rcx,[rsp+0x38]
    0x26b2c82: xor    r8d,r8d
    0x26b2c85: xor    r9d,r9d
    0x26b2c88: mov    rdi,rbx
    0x26b2c8b: mov    esi,ebp
    0x26b2c8d: mov    edx,eax
    0x26b2c8f: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x26b2c94: lea    rdi,[rsp+0x20]
    0x26b2c99: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b2c9e: mov    rdi,r14
    0x26b2ca1: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b2ca6: mov    rbx,rax
    0x26b2ca9: mov    rdi,r15
    0x26b2cac: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b2cb1: lea    rdx,[rsp+0x20]
    0x26b2cb6: mov    rdi,rbx
    0x26b2cb9: mov    esi,eax
    0x26b2cbb: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b2cc0: lea    rdi,[rsp+0x20]
    0x26b2cc5: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2cca: test   eax,eax
    0x26b2ccc: je     26b2d3b
    0x26b2cce: mov    rdi,r15
    0x26b2cd1: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26b2cd6: mov    r12,rax
    0x26b2cd9: mov    r15d,0x1
    0x26b2cdf: test   r12,r12
    0x26b2ce2: je     26b2d64
    0x26b2ce8: lea    rbx,[rsp+0x20]
    0x26b2ced: mov    rdi,rbx
    0x26b2cf0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2cf5: mov    rbp,rax
    0x26b2cf8: mov    rdi,rbx
    0x26b2cfb: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b2d00: mov    rbx,rax
    0x26b2d03: cmp    rbp,rbx
    0x26b2d06: je     26b2d64
    0x26b2d08: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2d10: mov    rdi,r14
    0x26b2d13: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b2d18: mov    esi,DWORD PTR [rbp+0x0]
    0x26b2d1b: mov    rdi,rax
    0x26b2d1e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b2d23: xor    edx,edx
    0x26b2d25: mov    rdi,r12
    0x26b2d28: mov    rsi,rax
    0x26b2d2b: call   1ed2800 <GameCore::AI::Operation::Operation::AssignToTeam(GameCore::Unit::Instance*, unsigned int)@plt>
    0x26b2d30: add    rbp,0x4
    0x26b2d34: cmp    rbx,rbp
    0x26b2d37: jne    26b2d10
    0x26b2d39: jmp    26b2d64
    0x26b2d3b: mov    rdi,r13
    0x26b2d3e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2d43: mov    ebx,DWORD PTR [rax]
    0x26b2d45: lea    rdi,[rsp+0x38]
    0x26b2d4a: call   1e77010 <GameCore::AI::BehaviorTree::BarbarianRecruiter::GetNeededUnitTags()@plt>
    0x26b2d4f: mov    r15d,0x2
    0x26b2d55: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2d5a: mov    esi,ebx
    0x26b2d5c: mov    rdx,rax
    0x26b2d5f: call   1ed51a0 <GameCore::Barbarian::Manager::SetNeededSpawns(int, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26b2d64: lea    rdi,[rsp+0x20]
    0x26b2d69: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2d6e: lea    rdi,[rsp+0x38]
    0x26b2d73: call   1f92390 <GameCore::AI::BehaviorTree::BarbarianRecruiter::~BarbarianRecruiter()@plt>
    0x26b2d78: mov    eax,r15d
    0x26b2d7b: add    rsp,0x78
    0x26b2d7f: pop    rbx
    0x26b2d80: pop    r12
    0x26b2d82: pop    r13
    0x26b2d84: pop    r14
    0x26b2d86: pop    r15
    0x26b2d88: pop    rbp
    0x26b2d89: ret
    0x26b2d8a: jmp    26b2d98
    0x26b2d8c: mov    rbx,rax
    0x26b2d8f: jmp    26b2da5
    0x26b2d91: jmp    26b2d98
    0x26b2d93: mov    rbx,rax
    0x26b2d96: jmp    26b2da5
    0x26b2d98: mov    rbx,rax
    0x26b2d9b: lea    rdi,[rsp+0x20]
    0x26b2da0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2da5: lea    rdi,[rsp+0x38]
    0x26b2daa: call   1f92390 <GameCore::AI::BehaviorTree::BarbarianRecruiter::~BarbarianRecruiter()@plt>
    0x26b2daf: mov    rdi,rbx
    0x26b2db2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b2ac0);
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

} // namespace xp2::GameCore::AI::BehaviorTree
