#include "xp2/GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b1a50
GameCore::AI::BehaviorTree::ACTION_STATE ArcheologistDigNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b1a50: push   rbp
    0x26b1a51: push   r15
    0x26b1a53: push   r14
    0x26b1a55: push   r13
    0x26b1a57: push   r12
    0x26b1a59: push   rbx
    0x26b1a5a: sub    rsp,0x28
    0x26b1a5e: mov    rbp,rdx
    0x26b1a61: mov    r15,rsi
    0x26b1a64: mov    r14,rdi
    0x26b1a67: lea    rdi,[rsp+0x10]
    0x26b1a6c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b1a71: mov    rdi,r15
    0x26b1a74: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b1a79: mov    rbx,rax
    0x26b1a7c: mov    rdi,rbp
    0x26b1a7f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b1a84: lea    rdx,[rsp+0x10]
    0x26b1a89: mov    rdi,rbx
    0x26b1a8c: mov    esi,eax
    0x26b1a8e: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b1a93: lea    rdi,[rsp+0x10]
    0x26b1a98: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b1a9d: mov    ebx,0x3
    0x26b1aa2: test   eax,eax
    0x26b1aa4: je     26b1c18
    0x26b1aaa: mov    rdi,r14
    0x26b1aad: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26b1ab2: test   rax,rax
    0x26b1ab5: je     26b1c18
    0x26b1abb: mov    rdi,r14
    0x26b1abe: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26b1ac3: mov    rdi,rax
    0x26b1ac6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26b1acb: test   al,al
    0x26b1acd: je     26b1c18
    0x26b1ad3: mov    rdi,r14
    0x26b1ad6: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26b1adb: lea    rdi,[rsp+0x8]
    0x26b1ae0: mov    rsi,rax
    0x26b1ae3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26b1ae8: mov    DWORD PTR [r14+0x10],0xffffffff
    0x26b1af0: lea    rbp,[rsp+0x10]
    0x26b1af5: mov    rdi,rbp
    0x26b1af8: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b1afd: mov    rbx,rax
    0x26b1b00: mov    rdi,rbp
    0x26b1b03: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b1b08: xor    r13d,r13d
    0x26b1b0b: cmp    rbx,rax
    0x26b1b0e: je     26b1bfe
    0x26b1b14: lea    r12,[rsp+0x10]
    0x26b1b19: nop    DWORD PTR [rax+0x0]
    0x26b1b20: mov    rdi,r15
    0x26b1b23: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b1b28: mov    esi,DWORD PTR [rbx]
    0x26b1b2a: mov    rdi,rax
    0x26b1b2d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b1b32: mov    rbp,rax
    0x26b1b35: test   rbp,rbp
    0x26b1b38: je     26b1be9
    0x26b1b3e: mov    rdi,rbp
    0x26b1b41: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b1b46: mov    rdi,rax
    0x26b1b49: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x26b1b4e: cmp    eax,0xffffffff
    0x26b1b51: je     26b1be9
    0x26b1b57: mov    rdi,rbp
    0x26b1b5a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26b1b5f: mov    rdi,rax
    0x26b1b62: lea    rsi,[rsp+0x8]
    0x26b1b67: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26b1b6c: test   al,al
    0x26b1b6e: jne    26b1c33
    0x26b1b74: mov    rdi,rbp
    0x26b1b77: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26b1b7c: test   rax,rax
    0x26b1b7f: je     26b1bae
    0x26b1b81: mov    rdi,rbp
    0x26b1b84: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26b1b89: mov    edx,0x1
    0x26b1b8e: mov    ecx,0x1
    0x26b1b93: xor    r8d,r8d
    0x26b1b96: xor    r9d,r9d
    0x26b1b99: mov    rdi,rax
    0x26b1b9c: lea    rsi,[rsp+0x8]
    0x26b1ba1: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26b1ba6: test   al,al
    0x26b1ba8: jne    26b1c33
    0x26b1bae: mov    rdi,rbp
    0x26b1bb1: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26b1bb6: test   rax,rax
    0x26b1bb9: je     26b1be9
    0x26b1bbb: mov    rdi,rbp
    0x26b1bbe: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26b1bc3: mov    edx,0x1
    0x26b1bc8: xor    ecx,ecx
    0x26b1bca: xor    r8d,r8d
    0x26b1bcd: xor    r9d,r9d
    0x26b1bd0: mov    rdi,rax
    0x26b1bd3: lea    rsi,[rsp+0x8]
    0x26b1bd8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26b1bdd: mov    cl,0x1
    0x26b1bdf: test   al,al
    0x26b1be1: jne    26b1be6
    0x26b1be3: mov    ecx,r13d
    0x26b1be6: mov    r13d,ecx
    0x26b1be9: add    rbx,0x4
    0x26b1bed: mov    rdi,r12
    0x26b1bf0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b1bf5: cmp    rbx,rax
    0x26b1bf8: jne    26b1b20
    0x26b1bfe: mov    eax,DWORD PTR [r14+0x10]
    0x26b1c02: mov    ebx,0x1
    0x26b1c07: cmp    eax,0xffffffff
    0x26b1c0a: jne    26b1c18
    0x26b1c0c: and    r13b,0x1
    0x26b1c10: xor    r13b,0x3
    0x26b1c14: movzx  ebx,r13b
    0x26b1c18: lea    rdi,[rsp+0x10]
    0x26b1c1d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b1c22: mov    eax,ebx
    0x26b1c24: add    rsp,0x28
    0x26b1c28: pop    rbx
    0x26b1c29: pop    r12
    0x26b1c2b: pop    r13
    0x26b1c2d: pop    r14
    0x26b1c2f: pop    r15
    0x26b1c31: pop    rbp
    0x26b1c32: ret
    0x26b1c33: mov    rdi,rbp
    0x26b1c36: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26b1c3b: mov    DWORD PTR [r14+0x10],eax
    0x26b1c3f: jmp    26b1c02
    0x26b1c41: jmp    26b1c47
    0x26b1c43: jmp    26b1c47
    0x26b1c45: jmp    26b1c47
    0x26b1c47: mov    rbx,rax
    0x26b1c4a: lea    rdi,[rsp+0x10]
    0x26b1c4f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b1c54: mov    rdi,rbx
    0x26b1c57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b1a50);
}

// XP2 pending 0x26b1c60
const char * ArcheologistDigNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b1c60: push   r14
    0x26b1c62: push   rbx
    0x26b1c63: push   rax
    0x26b1c64: mov    r14,rcx
    0x26b1c67: mov    rbx,rdi
    0x26b1c6a: add    esi,0xffffffff
    0x26b1c6d: cmp    esi,0x1
    0x26b1c70: ja     26b1ca1
    0x26b1c72: mov    rdi,rbx
    0x26b1c75: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26b1c7a: mov    rdi,rsp
    0x26b1c7d: mov    rsi,rax
    0x26b1c80: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26b1c85: mov    edx,DWORD PTR [rbx+0x10]
    0x26b1c88: mov    ecx,DWORD PTR [rsp]
    0x26b1c8b: mov    r8d,DWORD PTR [rsp+0x4]
    0x26b1c90: lea    rsi,[rip+0x851fd3]        # 2f03c6a <typeinfo name for GameCore::Unit::IManager+0x1a>
    0x26b1c97: xor    eax,eax
    0x26b1c99: mov    rdi,r14
    0x26b1c9c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b1ca1: mov    rdi,r14
    0x26b1ca4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b1ca9: add    rsp,0x8
    0x26b1cad: pop    rbx
    0x26b1cae: pop    r14
    0x26b1cb0: ret
    */
    xp2::unimplemented(0x26b1c60);
}

// XP2 pending 0x26b1cc0
void ArcheologistDigNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b1cc0: push   r14
    0x26b1cc2: push   rbx
    0x26b1cc3: sub    rsp,0x28
    0x26b1cc7: mov    r14,rcx
    0x26b1cca: mov    rbx,rdi
    0x26b1ccd: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26b1cd2: mov    rdi,rsp
    0x26b1cd5: mov    rsi,rax
    0x26b1cd8: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26b1cdd: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x26b1ce1: je     26b1d4c
    0x26b1ce3: mov    rdi,rsp
    0x26b1ce6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26b1ceb: test   al,al
    0x26b1ced: je     26b1d4c
    0x26b1cef: mov    rdi,r14
    0x26b1cf2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b1cf7: mov    esi,DWORD PTR [rbx+0x10]
    0x26b1cfa: mov    rdi,rax
    0x26b1cfd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b1d02: mov    rbx,rax
    0x26b1d05: test   rbx,rbx
    0x26b1d08: je     26b1d4c
    0x26b1d0a: mov    rdi,rbx
    0x26b1d0d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26b1d12: test   al,al
    0x26b1d14: jne    26b1d4c
    0x26b1d16: lea    rdi,[rsp+0x8]
    0x26b1d1b: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26b1d20: call   1e2d530 <GameCore::Unit::Operations::ExtractArtifact::GetOperationType()@plt>
    0x26b1d25: mov    DWORD PTR [rsp+0x8],eax
    0x26b1d29: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26b1d2e: mov    r8,QWORD PTR [rax]
    0x26b1d31: lea    rdx,[rsp+0x8]
    0x26b1d36: xor    ecx,ecx
    0x26b1d38: mov    rdi,rax
    0x26b1d3b: mov    rsi,rbx
    0x26b1d3e: call   QWORD PTR [r8+0x68]
    0x26b1d42: lea    rdi,[rsp+0x8]
    0x26b1d47: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26b1d4c: add    rsp,0x28
    0x26b1d50: pop    rbx
    0x26b1d51: pop    r14
    0x26b1d53: ret
    0x26b1d54: mov    rbx,rax
    0x26b1d57: lea    rdi,[rsp+0x8]
    0x26b1d5c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26b1d61: mov    rdi,rbx
    0x26b1d64: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b1cc0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
