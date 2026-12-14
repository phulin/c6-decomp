#include "xp2/GameCore/AI/BehaviorTree/MakeFormationNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d9c50
GameCore::AI::BehaviorTree::ACTION_STATE MakeFormationNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d9c50: push   rbp
    0x26d9c51: push   r15
    0x26d9c53: push   r14
    0x26d9c55: push   r13
    0x26d9c57: push   r12
    0x26d9c59: push   rbx
    0x26d9c5a: sub    rsp,0x18
    0x26d9c5e: mov    rbp,rdx
    0x26d9c61: mov    rbx,rsi
    0x26d9c64: mov    r13,rdi
    0x26d9c67: mov    rdi,rsp
    0x26d9c6a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d9c6f: mov    rdi,rbx
    0x26d9c72: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d9c77: mov    rbx,rax
    0x26d9c7a: mov    rdi,rbp
    0x26d9c7d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9c82: mov    rdx,rsp
    0x26d9c85: mov    rdi,rbx
    0x26d9c88: mov    esi,eax
    0x26d9c8a: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9c8f: mov    rdi,rbp
    0x26d9c92: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26d9c97: mov    r14,rax
    0x26d9c9a: test   r14,r14
    0x26d9c9d: je     26d9cf0
    0x26d9c9f: mov    rdi,r13
    0x26d9ca2: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d9ca7: test   rax,rax
    0x26d9caa: je     26d9cc2
    0x26d9cac: mov    rdi,r13
    0x26d9caf: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d9cb4: mov    ebp,0x1
    0x26d9cb9: cmp    BYTE PTR [rax],0x0
    0x26d9cbc: jne    26d9dba
    0x26d9cc2: lea    rbx,[r13+0x10]
    0x26d9cc6: mov    rdi,rbx
    0x26d9cc9: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9cce: test   rax,rax
    0x26d9cd1: je     26d9cfa
    0x26d9cd3: mov    rdi,rbx
    0x26d9cd6: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9cdb: mov    rdi,rax
    0x26d9cde: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d9ce3: mov    rdi,rax
    0x26d9ce6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d9ceb: mov    r15d,eax
    0x26d9cee: jmp    26d9d00
    0x26d9cf0: mov    ebp,0x4
    0x26d9cf5: jmp    26d9dba
    0x26d9cfa: mov    r15d,0xffffffff
    0x26d9d00: lea    rbx,[r13+0x20]
    0x26d9d04: mov    rdi,rbx
    0x26d9d07: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d0c: test   rax,rax
    0x26d9d0f: je     26d9d2e
    0x26d9d11: mov    rdi,rbx
    0x26d9d14: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d19: mov    rdi,rax
    0x26d9d1c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d9d21: mov    rdi,rax
    0x26d9d24: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d9d29: mov    r12d,eax
    0x26d9d2c: jmp    26d9d34
    0x26d9d2e: mov    r12d,0xffffffff
    0x26d9d34: lea    rbx,[r13+0x30]
    0x26d9d38: mov    rdi,rbx
    0x26d9d3b: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d40: test   rax,rax
    0x26d9d43: je     26d9d61
    0x26d9d45: mov    rdi,rbx
    0x26d9d48: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d4d: mov    rdi,rax
    0x26d9d50: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d9d55: mov    rdi,rax
    0x26d9d58: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d9d5d: mov    ebp,eax
    0x26d9d5f: jmp    26d9d66
    0x26d9d61: mov    ebp,0xffffffff
    0x26d9d66: add    r13,0x40
    0x26d9d6a: mov    rdi,r13
    0x26d9d6d: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d72: test   rax,rax
    0x26d9d75: je     26d9d94
    0x26d9d77: mov    rdi,r13
    0x26d9d7a: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26d9d7f: mov    rdi,rax
    0x26d9d82: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d9d87: mov    rdi,rax
    0x26d9d8a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26d9d8f: mov    r9d,eax
    0x26d9d92: jmp    26d9d9a
    0x26d9d94: mov    r9d,0xffffffff
    0x26d9d9a: mov    esi,0xffffffff
    0x26d9d9f: mov    rdi,r14
    0x26d9da2: mov    edx,r15d
    0x26d9da5: mov    ecx,r12d
    0x26d9da8: mov    r8d,ebp
    0x26d9dab: call   1f77c90 <GameCore::AI::Operation::Operation::MatchUnitsForFormation(int, unsigned int, unsigned int, unsigned int, unsigned int)@plt>
    0x26d9db0: movzx  eax,al
    0x26d9db3: mov    ebp,0x2
    0x26d9db8: sub    ebp,eax
    0x26d9dba: mov    rdi,rsp
    0x26d9dbd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9dc2: mov    eax,ebp
    0x26d9dc4: add    rsp,0x18
    0x26d9dc8: pop    rbx
    0x26d9dc9: pop    r12
    0x26d9dcb: pop    r13
    0x26d9dcd: pop    r14
    0x26d9dcf: pop    r15
    0x26d9dd1: pop    rbp
    0x26d9dd2: ret
    0x26d9dd3: jmp    26d9ddf
    0x26d9dd5: jmp    26d9ddf
    0x26d9dd7: jmp    26d9ddf
    0x26d9dd9: jmp    26d9ddf
    0x26d9ddb: jmp    26d9ddf
    0x26d9ddd: jmp    26d9ddf
    0x26d9ddf: mov    rbx,rax
    0x26d9de2: mov    rdi,rsp
    0x26d9de5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9dea: mov    rdi,rbx
    0x26d9ded: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d9c50);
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

// XP2 pending 0x26d9e20
void MakeFormationNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d9e20: push   rbp
    0x26d9e21: push   r15
    0x26d9e23: push   r14
    0x26d9e25: push   r13
    0x26d9e27: push   r12
    0x26d9e29: push   rbx
    0x26d9e2a: sub    rsp,0x68
    0x26d9e2e: mov    r15,rcx
    0x26d9e31: mov    rbp,rsi
    0x26d9e34: mov    r12,rdi
    0x26d9e37: mov    rdi,rbp
    0x26d9e3a: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26d9e3f: mov    QWORD PTR [rsp+0x48],rax
    0x26d9e44: mov    rdi,r15
    0x26d9e47: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d9e4c: test   al,al
    0x26d9e4e: jne    26da1c9
    0x26d9e54: lea    rdi,[rsp+0x50]
    0x26d9e59: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d9e5e: mov    rdi,r15
    0x26d9e61: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d9e66: mov    rbx,rax
    0x26d9e69: mov    rdi,rbp
    0x26d9e6c: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9e71: lea    rdx,[rsp+0x50]
    0x26d9e76: mov    rdi,rbx
    0x26d9e79: mov    esi,eax
    0x26d9e7b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9e80: mov    rdi,r12
    0x26d9e83: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d9e88: test   rax,rax
    0x26d9e8b: je     26d9f56
    0x26d9e91: mov    rdi,r12
    0x26d9e94: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d9e99: cmp    BYTE PTR [rax],0x0
    0x26d9e9c: je     26d9f56
    0x26d9ea2: lea    rdi,[rsp+0x20]
    0x26d9ea7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26d9eac: lea    rdi,[rsp+0x20]
    0x26d9eb1: call   1ebccf0 <GameCore::Unit::Commands::ExitFormation::MakeRequests(GameCore::Unit::Commands::Request*)@plt>
    0x26d9eb6: lea    rbp,[rsp+0x50]
    0x26d9ebb: mov    rdi,rbp
    0x26d9ebe: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9ec3: mov    rbx,rax
    0x26d9ec6: mov    rdi,rbp
    0x26d9ec9: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9ece: mov    r12,rax
    0x26d9ed1: cmp    rbx,r12
    0x26d9ed4: je     26d9f47
    0x26d9ed6: lea    r14,[rsp+0x20]
    0x26d9edb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d9ee0: mov    ebp,DWORD PTR [rbx]
    0x26d9ee2: mov    rdi,r15
    0x26d9ee5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9eea: mov    rdi,rax
    0x26d9eed: mov    esi,ebp
    0x26d9eef: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9ef4: mov    rbp,rax
    0x26d9ef7: mov    rdi,rbp
    0x26d9efa: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26d9eff: mov    rdi,rax
    0x26d9f02: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26d9f07: cmp    eax,0x2
    0x26d9f0a: jb     26d9f3e
    0x26d9f0c: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9f11: mov    r9,QWORD PTR [rax]
    0x26d9f14: xor    ecx,ecx
    0x26d9f16: xor    r8d,r8d
    0x26d9f19: mov    rdi,rax
    0x26d9f1c: mov    rsi,rbp
    0x26d9f1f: mov    rdx,r14
    0x26d9f22: call   QWORD PTR [r9+0x50]
    0x26d9f26: test   al,al
    0x26d9f28: je     26d9f3e
    0x26d9f2a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26d9f2f: mov    rcx,QWORD PTR [rax]
    0x26d9f32: mov    rdi,rax
    0x26d9f35: mov    rsi,rbp
    0x26d9f38: mov    rdx,r14
    0x26d9f3b: call   QWORD PTR [rcx+0x60]
    0x26d9f3e: add    rbx,0x4
    0x26d9f42: cmp    r12,rbx
    0x26d9f45: jne    26d9ee0
    0x26d9f47: lea    rdi,[rsp+0x20]
    0x26d9f4c: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26d9f51: jmp    26da1bf
    0x26d9f56: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x26d9f5e: lea    rdi,[rsp+0x10]
    0x26d9f63: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d9f68: lea    rbp,[rsp+0x50]
    0x26d9f6d: mov    rdi,rbp
    0x26d9f70: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9f75: mov    r14,rax
    0x26d9f78: mov    rdi,rbp
    0x26d9f7b: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9f80: mov    QWORD PTR [rsp+0x40],rax
    0x26d9f85: cmp    r14,rax
    0x26d9f88: je     26da1bf
    0x26d9f8e: lea    r13,[rsp+0x4]
    0x26d9f93: lea    rbx,[rsp+0x10]
    0x26d9f98: mov    ebp,DWORD PTR [r14]
    0x26d9f9b: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d9fa0: mov    esi,ebp
    0x26d9fa2: mov    rdx,r13
    0x26d9fa5: mov    rcx,rbx
    0x26d9fa8: call   1ed80e0 <GameCore::AI::Operation::Operation::DoesUnitNeedFormation(unsigned int, unsigned int&, GameCore::PlotCoord&) const@plt>
    0x26d9fad: test   al,al
    0x26d9faf: je     26da1b0
    0x26d9fb5: mov    rdi,r15
    0x26d9fb8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9fbd: mov    rdi,rax
    0x26d9fc0: mov    esi,ebp
    0x26d9fc2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9fc7: mov    r12,rax
    0x26d9fca: mov    rdi,r12
    0x26d9fcd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d9fd2: mov    rdi,rax
    0x26d9fd5: mov    rsi,rbx
    0x26d9fd8: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d9fdd: test   al,al
    0x26d9fdf: je     26da03a
    0x26d9fe1: mov    esi,0x1
    0x26d9fe6: mov    rdi,r12
    0x26d9fe9: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d9fee: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d9ff3: mov    rbp,rax
    0x26d9ff6: mov    r13,r12
    0x26d9ff9: mov    QWORD PTR [rsp+0x18],r15
    0x26d9ffe: mov    rax,QWORD PTR [rbp+0x0]
    0x26da002: mov    rbx,QWORD PTR [rax+0x68]
    0x26da006: mov    esi,DWORD PTR [rsp+0x10]
    0x26da00a: mov    edx,DWORD PTR [rsp+0x14]
    0x26da00e: xor    ecx,ecx
    0x26da010: lea    r12,[rsp+0x20]
    0x26da015: mov    rdi,r12
    0x26da018: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26da01d: xor    ecx,ecx
    0x26da01f: mov    rdi,rbp
    0x26da022: mov    rsi,r13
    0x26da025: mov    rdx,r12
    0x26da028: call   rbx
    0x26da02a: mov    rdi,r12
    0x26da02d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26da032: mov    r15,QWORD PTR [rsp+0x18]
    0x26da037: mov    r12,r13
    0x26da03a: mov    rdi,r15
    0x26da03d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26da042: mov    esi,DWORD PTR [rsp+0x4]
    0x26da046: mov    rdi,rax
    0x26da049: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26da04e: mov    r13,rax
    0x26da051: mov    rdi,r13
    0x26da054: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26da059: mov    rbp,rax
    0x26da05c: mov    rdi,r12
    0x26da05f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26da064: mov    rdi,rbp
    0x26da067: mov    rsi,rax
    0x26da06a: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26da06f: test   al,al
    0x26da071: je     26da11b
    0x26da077: mov    esi,0x1
    0x26da07c: mov    rdi,r13
    0x26da07f: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26da084: mov    QWORD PTR [rsp+0x18],r12
    0x26da089: mov    rdi,r12
    0x26da08c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26da091: lea    rdi,[rsp+0x8]
    0x26da096: mov    rsi,rax
    0x26da099: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26da09e: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26da0a3: mov    rbp,rax
    0x26da0a6: mov    rax,QWORD PTR [rbp+0x0]
    0x26da0aa: mov    rbx,QWORD PTR [rax+0x68]
    0x26da0ae: mov    esi,DWORD PTR [rsp+0x8]
    0x26da0b2: mov    edx,DWORD PTR [rsp+0xc]
    0x26da0b6: xor    ecx,ecx
    0x26da0b8: lea    r12,[rsp+0x20]
    0x26da0bd: mov    rdi,r12
    0x26da0c0: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26da0c5: xor    ecx,ecx
    0x26da0c7: mov    rdi,rbp
    0x26da0ca: mov    rsi,r13
    0x26da0cd: mov    rdx,r12
    0x26da0d0: call   rbx
    0x26da0d2: mov    rdi,r12
    0x26da0d5: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26da0da: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26da0df: mov    rbp,rax
    0x26da0e2: mov    rax,QWORD PTR [rbp+0x0]
    0x26da0e6: mov    rbx,QWORD PTR [rax+0x68]
    0x26da0ea: mov    esi,DWORD PTR [rsp+0x8]
    0x26da0ee: mov    edx,DWORD PTR [rsp+0xc]
    0x26da0f2: xor    ecx,ecx
    0x26da0f4: lea    r12,[rsp+0x20]
    0x26da0f9: mov    rdi,r12
    0x26da0fc: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26da101: xor    ecx,ecx
    0x26da103: mov    rdi,rbp
    0x26da106: mov    rsi,r13
    0x26da109: mov    rdx,r12
    0x26da10c: call   rbx
    0x26da10e: mov    rdi,r12
    0x26da111: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26da116: mov    r12,QWORD PTR [rsp+0x18]
    0x26da11b: mov    rdi,r12
    0x26da11e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26da123: mov    rbp,rax
    0x26da126: mov    rdi,r13
    0x26da129: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26da12e: mov    rdi,rbp
    0x26da131: mov    rsi,rax
    0x26da134: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26da139: test   al,al
    0x26da13b: lea    r13,[rsp+0x4]
    0x26da140: lea    rbx,[rsp+0x10]
    0x26da145: je     26da1b0
    0x26da147: lea    rbp,[rsp+0x20]
    0x26da14c: mov    rdi,rbp
    0x26da14f: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26da154: mov    rdi,r15
    0x26da157: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26da15c: mov    esi,DWORD PTR [rsp+0x4]
    0x26da160: mov    edi,eax
    0x26da162: mov    rdx,rbp
    0x26da165: call   1fae320 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26da16a: test   al,al
    0x26da16c: je     26da1a6
    0x26da16e: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26da173: mov    rbp,QWORD PTR [rax]
    0x26da176: xor    ecx,ecx
    0x26da178: xor    r8d,r8d
    0x26da17b: mov    rdi,rax
    0x26da17e: mov    rsi,r12
    0x26da181: lea    rdx,[rsp+0x20]
    0x26da186: call   QWORD PTR [rbp+0x50]
    0x26da189: lea    rbp,[rsp+0x20]
    0x26da18e: test   al,al
    0x26da190: je     26da1a6
    0x26da192: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26da197: mov    rcx,QWORD PTR [rax]
    0x26da19a: mov    rdi,rax
    0x26da19d: mov    rsi,r12
    0x26da1a0: mov    rdx,rbp
    0x26da1a3: call   QWORD PTR [rcx+0x60]
    0x26da1a6: mov    rdi,rbp
    0x26da1a9: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26da1ae: xchg   ax,ax
    0x26da1b0: add    r14,0x4
    0x26da1b4: cmp    QWORD PTR [rsp+0x40],r14
    0x26da1b9: jne    26d9f98
    0x26da1bf: lea    rdi,[rsp+0x50]
    0x26da1c4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26da1c9: add    rsp,0x68
    0x26da1cd: pop    rbx
    0x26da1ce: pop    r12
    0x26da1d0: pop    r13
    0x26da1d2: pop    r14
    0x26da1d4: pop    r15
    0x26da1d6: pop    rbp
    0x26da1d7: ret
    0x26da1d8: jmp    26da208
    0x26da1da: jmp    26da203
    0x26da1dc: jmp    26da203
    0x26da1de: jmp    26da203
    0x26da1e0: jmp    26da1ea
    0x26da1e2: jmp    26da203
    0x26da1e4: jmp    26da203
    0x26da1e6: jmp    26da1ea
    0x26da1e8: jmp    26da203
    0x26da1ea: mov    rbx,rax
    0x26da1ed: lea    rdi,[rsp+0x20]
    0x26da1f2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26da1f7: jmp    26da215
    0x26da1f9: jmp    26da203
    0x26da1fb: jmp    26da208
    0x26da1fd: jmp    26da203
    0x26da1ff: jmp    26da203
    0x26da201: jmp    26da203
    0x26da203: mov    rbx,rax
    0x26da206: jmp    26da215
    0x26da208: mov    rbx,rax
    0x26da20b: lea    rdi,[rsp+0x20]
    0x26da210: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26da215: lea    rdi,[rsp+0x50]
    0x26da21a: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26da21f: mov    rdi,rbx
    0x26da222: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d9e20);
}

} // namespace xp2::GameCore::AI::BehaviorTree
