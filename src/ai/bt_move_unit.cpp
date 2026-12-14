
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::MakeFormationNode
// XP2 pending 0x26d9c50
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::MakeFormationNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    throw "TODO: reconstruct 0x26d9c50";
}
// XP2 pending 0x26d9e00
const char * GameCore::AI::BehaviorTree::MakeFormationNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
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
    throw "TODO: reconstruct 0x26d9e00";
}
// XP2 pending 0x26d9e20
void GameCore::AI::BehaviorTree::MakeFormationNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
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
    throw "TODO: reconstruct 0x26d9e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::MoveUnitNode
// XP2 pending 0x26d8180
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::MoveUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d8180: push   rbp
    0x26d8181: push   r15
    0x26d8183: push   r14
    0x26d8185: push   r13
    0x26d8187: push   r12
    0x26d8189: push   rbx
    0x26d818a: sub    rsp,0x68
    0x26d818e: mov    rbx,rdx
    0x26d8191: mov    r14,rsi
    0x26d8194: mov    r15,rdi
    0x26d8197: lea    rbp,[r15+0x40]
    0x26d819b: mov    rdi,rbp
    0x26d819e: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d81a3: test   rax,rax
    0x26d81a6: je     26d81b5
    0x26d81a8: mov    rdi,rbp
    0x26d81ab: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d81b0: mov    r12d,DWORD PTR [rax]
    0x26d81b3: jmp    26d81b8
    0x26d81b5: xor    r12d,r12d
    0x26d81b8: lea    rdi,[rsp+0x20]
    0x26d81bd: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d81c2: lea    r13,[r15+0x10]
    0x26d81c6: mov    rdi,r13
    0x26d81c9: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d81ce: test   rax,rax
    0x26d81d1: je     26d822a
    0x26d81d3: mov    rdi,r15
    0x26d81d6: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d81db: test   rax,rax
    0x26d81de: je     26d82d3
    0x26d81e4: mov    rdi,r15
    0x26d81e7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d81ec: mov    rdi,rax
    0x26d81ef: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d81f4: mov    rbx,rax
    0x26d81f7: lea    rbp,[rsp+0x20]
    0x26d81fc: jmp    26d8204
    0x26d81fe: xchg   ax,ax
    0x26d8200: add    rbx,0xc
    0x26d8204: mov    rdi,r15
    0x26d8207: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d820c: mov    rdi,rax
    0x26d820f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8214: cmp    rbx,rax
    0x26d8217: je     26d82f5
    0x26d821d: mov    rdi,rbp
    0x26d8220: mov    rsi,rbx
    0x26d8223: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8228: jmp    26d8200
    0x26d822a: mov    rdi,r15
    0x26d822d: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8232: test   rax,rax
    0x26d8235: je     26d81d3
    0x26d8237: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d823f: lea    rbx,[r15+0x20]
    0x26d8243: mov    rdi,rbx
    0x26d8246: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d824b: test   rax,rax
    0x26d824e: je     26d8261
    0x26d8250: mov    rdi,rbx
    0x26d8253: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8258: cmp    BYTE PTR [rax],0x0
    0x26d825b: je     26d87a9
    0x26d8261: mov    rdi,r15
    0x26d8264: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8269: mov    ebp,0x1
    0x26d826e: test   rax,rax
    0x26d8271: je     26d87ae
    0x26d8277: mov    rdi,r15
    0x26d827a: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d827f: mov    rdi,rax
    0x26d8282: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8287: mov    rbx,rax
    0x26d828a: jmp    26d8294
    0x26d828c: nop    DWORD PTR [rax+0x0]
    0x26d8290: add    rbx,0xc
    0x26d8294: mov    rdi,r15
    0x26d8297: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d829c: mov    rdi,rax
    0x26d829f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d82a4: cmp    rbx,rax
    0x26d82a7: je     26d87ae
    0x26d82ad: mov    rdi,r14
    0x26d82b0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d82b5: mov    esi,DWORD PTR [rbx]
    0x26d82b7: mov    rdi,rax
    0x26d82ba: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d82bf: test   rax,rax
    0x26d82c2: je     26d8290
    0x26d82c4: mov    esi,0xffffffff
    0x26d82c9: mov    rdi,rax
    0x26d82cc: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d82d1: jmp    26d8290
    0x26d82d3: mov    rdi,r14
    0x26d82d6: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d82db: mov    rbp,rax
    0x26d82de: mov    rdi,rbx
    0x26d82e1: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d82e6: lea    rdx,[rsp+0x20]
    0x26d82eb: mov    rdi,rbp
    0x26d82ee: mov    esi,eax
    0x26d82f0: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d82f5: lea    rdi,[rsp+0x20]
    0x26d82fa: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d82ff: test   eax,eax
    0x26d8301: je     26d87a1
    0x26d8307: mov    rdi,r13
    0x26d830a: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d830f: test   rax,rax
    0x26d8312: je     26d832b
    0x26d8314: mov    rdi,r13
    0x26d8317: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d831c: lea    rdi,[rsp+0x10]
    0x26d8321: mov    rsi,rax
    0x26d8324: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8329: jmp    26d8335
    0x26d832b: lea    rdi,[rsp+0x10]
    0x26d8330: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d8335: lea    rbx,[r15+0x30]
    0x26d8339: mov    rdi,rbx
    0x26d833c: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8341: test   rax,rax
    0x26d8344: je     26d8388
    0x26d8346: mov    rdi,rbx
    0x26d8349: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d834e: mov    bl,BYTE PTR [rax]
    0x26d8350: lea    rdi,[rsp+0x10]
    0x26d8355: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d835a: cmp    bl,0x0
    0x26d835d: setne  BYTE PTR [rsp+0x8]
    0x26d8362: mov    r13b,0x1
    0x26d8365: jne    26d839a
    0x26d8367: test   al,al
    0x26d8369: je     26d839a
    0x26d836b: mov    rdi,r14
    0x26d836e: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8373: lea    rsi,[rsp+0x10]
    0x26d8378: mov    rdi,rax
    0x26d837b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d8380: test   eax,eax
    0x26d8382: sete   r13b
    0x26d8386: jmp    26d839a
    0x26d8388: lea    rdi,[rsp+0x10]
    0x26d838d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8392: mov    BYTE PTR [rsp+0x8],0x1
    0x26d8397: mov    r13b,0x1
    0x26d839a: mov    eax,DWORD PTR [r15+0x50]
    0x26d839e: add    eax,0x1
    0x26d83a1: cmp    eax,0x2
    0x26d83a4: jb     26d83da
    0x26d83a6: mov    rdi,r14
    0x26d83a9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d83ae: mov    esi,DWORD PTR [r15+0x50]
    0x26d83b2: mov    rdi,rax
    0x26d83b5: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d83ba: mov    rbx,rax
    0x26d83bd: test   rbx,rbx
    0x26d83c0: je     26d83d2
    0x26d83c2: mov    rdi,rbx
    0x26d83c5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d83ca: test   al,al
    0x26d83cc: je     26d8764
    0x26d83d2: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d83da: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d83e2: lea    rdi,[rsp+0x10]
    0x26d83e7: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d83ec: mov    ebp,eax
    0x26d83ee: lea    r12,[rsp+0x20]
    0x26d83f3: mov    rdi,r12
    0x26d83f6: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d83fb: mov    rbx,rax
    0x26d83fe: mov    rdi,r12
    0x26d8401: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8406: mov    r12,rax
    0x26d8409: test   bpl,bpl
    0x26d840c: je     26d8629
    0x26d8412: mov    ebp,0x3
    0x26d8417: cmp    rbx,r12
    0x26d841a: je     26d87ae
    0x26d8420: xor    eax,eax
    0x26d8422: mov    QWORD PTR [rsp+0x8],rax
    0x26d8427: lea    r12,[rsp+0x20]
    0x26d842c: xor    eax,eax
    0x26d842e: mov    QWORD PTR [rsp+0x38],rax
    0x26d8433: xor    eax,eax
    0x26d8435: mov    QWORD PTR [rsp+0x40],rax
    0x26d843a: mov    DWORD PTR [rsp+0x18],0x0
    0x26d8442: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8450: mov    rdi,r14
    0x26d8453: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8458: mov    esi,DWORD PTR [rbx]
    0x26d845a: mov    rdi,rax
    0x26d845d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8462: mov    rbp,rax
    0x26d8465: test   rbp,rbp
    0x26d8468: je     26d85b0
    0x26d846e: mov    rdi,rbp
    0x26d8471: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d8476: test   al,al
    0x26d8478: jne    26d85b0
    0x26d847e: mov    r12d,r13d
    0x26d8481: mov    rdi,rbp
    0x26d8484: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8489: mov    r13,rax
    0x26d848c: test   r13,r13
    0x26d848f: je     26d84ef
    0x26d8491: mov    edx,0x1
    0x26d8496: xor    ecx,ecx
    0x26d8498: xor    r8d,r8d
    0x26d849b: xor    r9d,r9d
    0x26d849e: mov    rdi,r13
    0x26d84a1: lea    rsi,[rsp+0x10]
    0x26d84a6: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d84ab: test   al,al
    0x26d84ad: je     26d84ef
    0x26d84af: test   BYTE PTR [rsp+0x40],0x1
    0x26d84b4: jne    26d8510
    0x26d84b6: mov    edx,0x1
    0x26d84bb: mov    ecx,0x1
    0x26d84c0: xor    r8d,r8d
    0x26d84c3: xor    r9d,r9d
    0x26d84c6: mov    rdi,r13
    0x26d84c9: lea    rsi,[rsp+0x10]
    0x26d84ce: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d84d3: test   al,al
    0x26d84d5: je     26d8510
    0x26d84d7: mov    al,0x1
    0x26d84d9: mov    QWORD PTR [rsp+0x40],rax
    0x26d84de: mov    DWORD PTR [rsp+0x18],0x1
    0x26d84e6: mov    al,0x1
    0x26d84e8: mov    QWORD PTR [rsp+0x38],rax
    0x26d84ed: jmp    26d852c
    0x26d84ef: mov    r13d,r12d
    0x26d84f2: test   r13b,r13b
    0x26d84f5: je     26d8506
    0x26d84f7: cmp    DWORD PTR [rsp+0x18],0x1
    0x26d84fc: jg     26d853b
    0x26d84fe: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d8504: je     26d853b
    0x26d8506: lea    r12,[rsp+0x20]
    0x26d850b: jmp    26d85b0
    0x26d8510: mov    rax,QWORD PTR [rsp+0x8]
    0x26d8515: test   rax,rax
    0x26d8518: je     26d851d
    0x26d851a: mov    rbp,rax
    0x26d851d: mov    al,0x1
    0x26d851f: mov    QWORD PTR [rsp+0x38],rax
    0x26d8524: mov    DWORD PTR [rsp+0x18],0x1
    0x26d852c: mov    QWORD PTR [rsp+0x8],rbp
    0x26d8531: mov    r13d,r12d
    0x26d8534: lea    r12,[rsp+0x20]
    0x26d8539: jmp    26d85b0
    0x26d853b: mov    rdi,rbp
    0x26d853e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26d8543: mov    r12,rax
    0x26d8546: lea    rax,[rsp+0x48]
    0x26d854b: mov    rdi,rax
    0x26d854e: lea    rsi,[rsp+0x10]
    0x26d8553: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8558: mov    edx,0x1000
    0x26d855d: mov    rdi,r12
    0x26d8560: lea    rsi,[rsp+0x48]
    0x26d8565: call   1f23110 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance const*, GameCore::PlotCoord, unsigned int)@plt>
    0x26d856a: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d856f: mov    r8,rdi
    0x26d8572: test   r8,r8
    0x26d8575: sete   sil
    0x26d8579: test   eax,eax
    0x26d857b: setg   dl
    0x26d857e: mov    edi,DWORD PTR [rsp+0x18]
    0x26d8582: cmp    eax,edi
    0x26d8584: setl   cl
    0x26d8587: or     cl,sil
    0x26d858a: test   dl,cl
    0x26d858c: lea    r12,[rsp+0x20]
    0x26d8591: jne    26d8598
    0x26d8593: mov    eax,edi
    0x26d8595: mov    rbp,r8
    0x26d8598: mov    DWORD PTR [rsp+0x18],eax
    0x26d859c: mov    QWORD PTR [rsp+0x8],rbp
    0x26d85a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d85b0: add    rbx,0x4
    0x26d85b4: mov    rdi,r12
    0x26d85b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d85bc: cmp    rbx,rax
    0x26d85bf: jne    26d8450
    0x26d85c5: mov    rax,QWORD PTR [rsp+0x8]
    0x26d85ca: test   rax,rax
    0x26d85cd: mov    ebp,0x3
    0x26d85d2: je     26d87ae
    0x26d85d8: mov    rdi,rax
    0x26d85db: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d85e0: mov    DWORD PTR [r15+0x50],eax
    0x26d85e4: mov    rax,QWORD PTR [rsp+0x40]
    0x26d85e9: and    al,0x1
    0x26d85eb: mov    rbx,rax
    0x26d85ee: test   BYTE PTR [rsp+0x38],al
    0x26d85f2: je     26d8621
    0x26d85f4: add    r15,0x20
    0x26d85f8: mov    rdi,r15
    0x26d85fb: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d8600: test   rax,rax
    0x26d8603: je     26d8612
    0x26d8605: mov    rdi,r15
    0x26d8608: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d860d: cmp    BYTE PTR [rax],0x0
    0x26d8610: je     26d8621
    0x26d8612: mov    esi,0xffffffff
    0x26d8617: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d861c: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x26d8621: movzx  eax,bl
    0x26d8624: jmp    26d8798
    0x26d8629: cmp    rbx,r12
    0x26d862c: je     26d87a9
    0x26d8632: lea    r15,[rsp+0x60]
    0x26d8637: mov    QWORD PTR [rsp+0x18],r12
    0x26d863c: nop    DWORD PTR [rax+0x0]
    0x26d8640: mov    ebp,DWORD PTR [rbx]
    0x26d8642: mov    rdi,r14
    0x26d8645: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d864a: mov    rdi,rax
    0x26d864d: mov    esi,ebp
    0x26d864f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8654: mov    r13,rax
    0x26d8657: test   r13,r13
    0x26d865a: je     26d8755
    0x26d8660: mov    rdi,r15
    0x26d8663: mov    rsi,r13
    0x26d8666: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d866b: mov    rdi,r15
    0x26d866e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8673: test   al,al
    0x26d8675: je     26d8755
    0x26d867b: mov    rdi,r13
    0x26d867e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8683: test   rax,rax
    0x26d8686: je     26d8705
    0x26d8688: mov    r12,r14
    0x26d868b: mov    r14,r15
    0x26d868e: mov    rdi,r13
    0x26d8691: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8696: mov    rbp,rax
    0x26d8699: lea    r15,[rsp+0x58]
    0x26d869e: mov    rdi,r15
    0x26d86a1: mov    rsi,r13
    0x26d86a4: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d86a9: mov    edx,0x1
    0x26d86ae: xor    ecx,ecx
    0x26d86b0: xor    r8d,r8d
    0x26d86b3: xor    r9d,r9d
    0x26d86b6: mov    rdi,rbp
    0x26d86b9: mov    rsi,r15
    0x26d86bc: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d86c1: xor    al,0x1
    0x26d86c3: or     al,BYTE PTR [rsp+0x8]
    0x26d86c7: mov    r15,r14
    0x26d86ca: mov    r14,r12
    0x26d86cd: je     26d86d6
    0x26d86cf: mov    r12,QWORD PTR [rsp+0x18]
    0x26d86d4: jmp    26d8705
    0x26d86d6: mov    rdi,r14
    0x26d86d9: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d86de: mov    rbp,rax
    0x26d86e1: lea    r12,[rsp+0x50]
    0x26d86e6: mov    rdi,r12
    0x26d86e9: mov    rsi,r13
    0x26d86ec: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d86f1: mov    rdi,rbp
    0x26d86f4: mov    rsi,r12
    0x26d86f7: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d86fc: test   eax,eax
    0x26d86fe: mov    r12,QWORD PTR [rsp+0x18]
    0x26d8703: jne    26d8755
    0x26d8705: mov    rdi,r13
    0x26d8708: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d870d: mov    ebp,0x2
    0x26d8712: test   rax,rax
    0x26d8715: je     26d87ae
    0x26d871b: mov    rdi,r13
    0x26d871e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8723: mov    rbp,rax
    0x26d8726: mov    rdi,r15
    0x26d8729: mov    rsi,r13
    0x26d872c: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8731: mov    edx,0x1
    0x26d8736: mov    ecx,0x1
    0x26d873b: xor    r8d,r8d
    0x26d873e: xor    r9d,r9d
    0x26d8741: mov    rdi,rbp
    0x26d8744: mov    rsi,r15
    0x26d8747: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d874c: test   al,al
    0x26d874e: mov    ebp,0x2
    0x26d8753: je     26d87ae
    0x26d8755: add    rbx,0x4
    0x26d8759: cmp    r12,rbx
    0x26d875c: jne    26d8640
    0x26d8762: jmp    26d87a9
    0x26d8764: mov    rdi,rbx
    0x26d8767: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d876c: test   rax,rax
    0x26d876f: je     26d87c9
    0x26d8771: lea    rsi,[rsp+0x10]
    0x26d8776: mov    edx,0x1
    0x26d877b: xor    ecx,ecx
    0x26d877d: xor    r9d,r9d
    0x26d8780: mov    rdi,rax
    0x26d8783: mov    r8d,r12d
    0x26d8786: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d878b: mov    ecx,eax
    0x26d878d: xor    cl,0x1
    0x26d8790: or     r13b,cl
    0x26d8793: je     26d87a1
    0x26d8795: movzx  eax,al
    0x26d8798: mov    ebp,0x2
    0x26d879d: sub    ebp,eax
    0x26d879f: jmp    26d87ae
    0x26d87a1: mov    DWORD PTR [r15+0x50],0xffffffff
    0x26d87a9: mov    ebp,0x1
    0x26d87ae: lea    rdi,[rsp+0x20]
    0x26d87b3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d87b8: mov    eax,ebp
    0x26d87ba: add    rsp,0x68
    0x26d87be: pop    rbx
    0x26d87bf: pop    r12
    0x26d87c1: pop    r13
    0x26d87c3: pop    r14
    0x26d87c5: pop    r15
    0x26d87c7: pop    rbp
    0x26d87c8: ret
    0x26d87c9: mov    ebp,0x3
    0x26d87ce: jmp    26d87ae
    0x26d87d0: jmp    26d87f6
    0x26d87d2: jmp    26d87f6
    0x26d87d4: jmp    26d87f6
    0x26d87d6: jmp    26d87f6
    0x26d87d8: jmp    26d87f6
    0x26d87da: jmp    26d87f6
    0x26d87dc: jmp    26d87f6
    0x26d87de: jmp    26d87f6
    0x26d87e0: jmp    26d87f6
    0x26d87e2: jmp    26d87f6
    0x26d87e4: jmp    26d87f6
    0x26d87e6: jmp    26d87f6
    0x26d87e8: jmp    26d87f6
    0x26d87ea: jmp    26d87f6
    0x26d87ec: jmp    26d87f6
    0x26d87ee: jmp    26d87f6
    0x26d87f0: jmp    26d87f6
    0x26d87f2: jmp    26d87f6
    0x26d87f4: jmp    26d87f6
    0x26d87f6: mov    rbx,rax
    0x26d87f9: lea    rdi,[rsp+0x20]
    0x26d87fe: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8803: mov    rdi,rbx
    0x26d8806: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d8180";
}
// XP2 pending 0x26d8810
const char * GameCore::AI::BehaviorTree::MoveUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8810: push   rbp
    0x26d8811: push   r14
    0x26d8813: push   rbx
    0x26d8814: mov    rbx,rcx
    0x26d8817: mov    ebp,esi
    0x26d8819: mov    r14,rdi
    0x26d881c: lea    rsi,[rip+0x72452f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8823: mov    rdi,rbx
    0x26d8826: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d882b: test   ebp,ebp
    0x26d882d: je     26d886a
    0x26d882f: cmp    ebp,0x3
    0x26d8832: je     26d886a
    0x26d8834: cmp    DWORD PTR [r14+0x50],0xffffffff
    0x26d8839: je     26d886a
    0x26d883b: add    r14,0x10
    0x26d883f: mov    rdi,r14
    0x26d8842: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8847: test   rax,rax
    0x26d884a: je     26d886a
    0x26d884c: mov    rdi,r14
    0x26d884f: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26d8854: mov    edx,DWORD PTR [rax]
    0x26d8856: mov    ecx,DWORD PTR [rax+0x4]
    0x26d8859: lea    rsi,[rip+0x82c68d]        # 2f04eed <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x2d>
    0x26d8860: xor    eax,eax
    0x26d8862: mov    rdi,rbx
    0x26d8865: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d886a: mov    rdi,rbx
    0x26d886d: pop    rbx
    0x26d886e: pop    r14
    0x26d8870: pop    rbp
    0x26d8871: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d8810";
}
// XP2 pending 0x26d8880
void GameCore::AI::BehaviorTree::MoveUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d8880: push   rbp
    0x26d8881: push   r15
    0x26d8883: push   r14
    0x26d8885: push   r13
    0x26d8887: push   r12
    0x26d8889: push   rbx
    0x26d888a: sub    rsp,0x58
    0x26d888e: mov    r12,rcx
    0x26d8891: mov    r15,rsi
    0x26d8894: mov    rbp,rdi
    0x26d8897: lea    rbx,[rbp+0x30]
    0x26d889b: mov    rdi,rbx
    0x26d889e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d88a3: test   rax,rax
    0x26d88a6: je     26d88b9
    0x26d88a8: mov    rdi,rbx
    0x26d88ab: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d88b0: cmp    BYTE PTR [rax],0x0
    0x26d88b3: setne  r14b
    0x26d88b7: jmp    26d88bc
    0x26d88b9: mov    r14b,0x1
    0x26d88bc: lea    rbx,[rbp+0x40]
    0x26d88c0: mov    rdi,rbx
    0x26d88c3: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d88c8: test   rax,rax
    0x26d88cb: je     26d88da
    0x26d88cd: mov    rdi,rbx
    0x26d88d0: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26d88d5: mov    r13d,DWORD PTR [rax]
    0x26d88d8: jmp    26d88dd
    0x26d88da: xor    r13d,r13d
    0x26d88dd: mov    BYTE PTR [rsp+0x7],r14b
    0x26d88e2: test   r14b,r14b
    0x26d88e5: mov    eax,0x1000
    0x26d88ea: mov    ebx,0x100a
    0x26d88ef: cmovne ebx,eax
    0x26d88f2: mov    rdi,r12
    0x26d88f5: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d88fa: test   al,al
    0x26d88fc: je     26d890d
    0x26d88fe: add    rsp,0x58
    0x26d8902: pop    rbx
    0x26d8903: pop    r12
    0x26d8905: pop    r13
    0x26d8907: pop    r14
    0x26d8909: pop    r15
    0x26d890b: pop    rbp
    0x26d890c: ret
    0x26d890d: cmp    DWORD PTR [rbp+0x50],0xffffffff
    0x26d8911: je     26d8a64
    0x26d8917: mov    rdi,r12
    0x26d891a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d891f: mov    esi,DWORD PTR [rbp+0x50]
    0x26d8922: mov    rdi,rax
    0x26d8925: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d892a: mov    r15,rax
    0x26d892d: test   r15,r15
    0x26d8930: je     26d88fe
    0x26d8932: mov    rdi,r15
    0x26d8935: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d893a: test   al,al
    0x26d893c: jne    26d88fe
    0x26d893e: add    rbp,0x10
    0x26d8942: mov    rdi,rbp
    0x26d8945: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d894a: test   rax,rax
    0x26d894d: je     26d88fe
    0x26d894f: mov    rdi,rbp
    0x26d8952: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26d8957: lea    rdi,[rsp+0x18]
    0x26d895c: mov    rsi,rax
    0x26d895f: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d8964: mov    rdi,r15
    0x26d8967: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d896c: test   rax,rax
    0x26d896f: je     26d8993
    0x26d8971: mov    rdi,r15
    0x26d8974: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8979: lea    rsi,[rsp+0x18]
    0x26d897e: mov    edx,0x1
    0x26d8983: xor    ecx,ecx
    0x26d8985: mov    rdi,rax
    0x26d8988: mov    r8d,r13d
    0x26d898b: mov    r9,rsi
    0x26d898e: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d8993: mov    esi,0x1
    0x26d8998: mov    rdi,r15
    0x26d899b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d89a0: cmp    BYTE PTR [rsp+0x7],0x0
    0x26d89a5: jne    26d89c4
    0x26d89a7: mov    rdi,r12
    0x26d89aa: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d89af: lea    rsi,[rsp+0x18]
    0x26d89b4: mov    rdi,rax
    0x26d89b7: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d89bc: test   eax,eax
    0x26d89be: jne    26d88fe
    0x26d89c4: mov    rdi,r15
    0x26d89c7: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d89cc: lea    rsi,[rsp+0x18]
    0x26d89d1: mov    rdi,rax
    0x26d89d4: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d89d9: test   al,al
    0x26d89db: je     26d88fe
    0x26d89e1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d89e6: mov    rbp,rax
    0x26d89e9: mov    rax,QWORD PTR [rbp+0x0]
    0x26d89ed: mov    r14,QWORD PTR [rax+0x68]
    0x26d89f1: mov    esi,DWORD PTR [rsp+0x18]
    0x26d89f5: mov    edx,DWORD PTR [rsp+0x1c]
    0x26d89f9: lea    r12,[rsp+0x30]
    0x26d89fe: mov    rdi,r12
    0x26d8a01: mov    ecx,ebx
    0x26d8a03: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26d8a08: xor    ecx,ecx
    0x26d8a0a: mov    rdi,rbp
    0x26d8a0d: mov    rsi,r15
    0x26d8a10: mov    rdx,r12
    0x26d8a13: call   r14
    0x26d8a16: lea    rdi,[rsp+0x30]
    0x26d8a1b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8a20: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8a25: mov    rbp,rax
    0x26d8a28: mov    rax,QWORD PTR [rbp+0x0]
    0x26d8a2c: mov    r14,QWORD PTR [rax+0x68]
    0x26d8a30: mov    esi,DWORD PTR [rsp+0x18]
    0x26d8a34: mov    edx,DWORD PTR [rsp+0x1c]
    0x26d8a38: lea    r12,[rsp+0x30]
    0x26d8a3d: mov    rdi,r12
    0x26d8a40: mov    ecx,ebx
    0x26d8a42: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d8a47: xor    ecx,ecx
    0x26d8a49: mov    rdi,rbp
    0x26d8a4c: mov    rsi,r15
    0x26d8a4f: mov    rdx,r12
    0x26d8a52: call   r14
    0x26d8a55: lea    rdi,[rsp+0x30]
    0x26d8a5a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8a5f: jmp    26d88fe
    0x26d8a64: mov    DWORD PTR [rsp+0x14],ebx
    0x26d8a68: lea    rdi,[rsp+0x18]
    0x26d8a6d: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8a72: mov    rdi,r12
    0x26d8a75: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d8a7a: mov    rbp,rax
    0x26d8a7d: mov    rdi,r15
    0x26d8a80: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8a85: lea    rdx,[rsp+0x18]
    0x26d8a8a: mov    rdi,rbp
    0x26d8a8d: mov    esi,eax
    0x26d8a8f: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8a94: lea    rbx,[rsp+0x18]
    0x26d8a99: mov    rdi,rbx
    0x26d8a9c: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d8aa1: mov    rbp,rax
    0x26d8aa4: mov    rdi,rbx
    0x26d8aa7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8aac: mov    r15,rax
    0x26d8aaf: cmp    rbp,r15
    0x26d8ab2: je     26d8c6d
    0x26d8ab8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d8ac0: mov    ebx,DWORD PTR [rbp+0x0]
    0x26d8ac3: mov    rdi,r12
    0x26d8ac6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8acb: mov    rdi,rax
    0x26d8ace: mov    esi,ebx
    0x26d8ad0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8ad5: mov    r13,rax
    0x26d8ad8: test   r13,r13
    0x26d8adb: je     26d8c60
    0x26d8ae1: lea    rbx,[rsp+0x30]
    0x26d8ae6: mov    rdi,rbx
    0x26d8ae9: mov    rsi,r13
    0x26d8aec: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8af1: mov    rdi,rbx
    0x26d8af4: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d8af9: test   al,al
    0x26d8afb: je     26d8c60
    0x26d8b01: mov    rdi,r13
    0x26d8b04: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d8b09: mov    rbx,rax
    0x26d8b0c: mov    r14,r12
    0x26d8b0f: mov    r12,r15
    0x26d8b12: lea    r15,[rsp+0x8]
    0x26d8b17: mov    rdi,r15
    0x26d8b1a: mov    rsi,r13
    0x26d8b1d: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8b22: mov    rdi,rbx
    0x26d8b25: mov    rsi,r15
    0x26d8b28: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d8b2d: test   al,al
    0x26d8b2f: mov    rbx,r15
    0x26d8b32: mov    r15,r12
    0x26d8b35: mov    r12,r14
    0x26d8b38: je     26d8c60
    0x26d8b3e: mov    esi,0x1
    0x26d8b43: mov    rdi,r13
    0x26d8b46: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d8b4b: mov    rdi,rbx
    0x26d8b4e: mov    rsi,r13
    0x26d8b51: call   1f8cae0 <GameCore::Unit::Instance::GetAiGoal() const@plt>
    0x26d8b56: mov    rdi,r13
    0x26d8b59: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d8b5e: mov    rdi,rax
    0x26d8b61: lea    rbx,[rsp+0x8]
    0x26d8b66: mov    rsi,rbx
    0x26d8b69: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d8b6e: test   al,al
    0x26d8b70: je     26d8c60
    0x26d8b76: cmp    BYTE PTR [rsp+0x7],0x0
    0x26d8b7b: jne    26d8bd5
    0x26d8b7d: mov    rdi,r12
    0x26d8b80: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8b85: mov    rdi,rax
    0x26d8b88: mov    rsi,rbx
    0x26d8b8b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d8b90: test   eax,eax
    0x26d8b92: lea    rbx,[rsp+0x8]
    0x26d8b97: je     26d8bd5
    0x26d8b99: mov    rdi,r13
    0x26d8b9c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8ba1: test   rax,rax
    0x26d8ba4: je     26d8c60
    0x26d8baa: mov    rdi,r13
    0x26d8bad: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d8bb2: mov    edx,0x1
    0x26d8bb7: mov    ecx,0x1
    0x26d8bbc: xor    r8d,r8d
    0x26d8bbf: xor    r9d,r9d
    0x26d8bc2: mov    rdi,rax
    0x26d8bc5: mov    rsi,rbx
    0x26d8bc8: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d8bcd: test   al,al
    0x26d8bcf: je     26d8c60
    0x26d8bd5: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8bda: mov    rbx,rax
    0x26d8bdd: mov    rax,QWORD PTR [rbx]
    0x26d8be0: mov    rax,QWORD PTR [rax+0x68]
    0x26d8be4: mov    QWORD PTR [rsp+0x50],rax
    0x26d8be9: mov    esi,DWORD PTR [rsp+0x8]
    0x26d8bed: mov    edx,DWORD PTR [rsp+0xc]
    0x26d8bf1: lea    r14,[rsp+0x30]
    0x26d8bf6: mov    rdi,r14
    0x26d8bf9: mov    ecx,DWORD PTR [rsp+0x14]
    0x26d8bfd: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26d8c02: xor    ecx,ecx
    0x26d8c04: mov    rdi,rbx
    0x26d8c07: mov    rsi,r13
    0x26d8c0a: mov    rdx,r14
    0x26d8c0d: call   QWORD PTR [rsp+0x50]
    0x26d8c11: mov    rdi,r14
    0x26d8c14: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c19: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d8c1e: mov    rbx,rax
    0x26d8c21: mov    rax,QWORD PTR [rbx]
    0x26d8c24: mov    r14,QWORD PTR [rax+0x68]
    0x26d8c28: mov    esi,DWORD PTR [rsp+0x8]
    0x26d8c2c: mov    edx,DWORD PTR [rsp+0xc]
    0x26d8c30: lea    rax,[rsp+0x30]
    0x26d8c35: mov    rdi,rax
    0x26d8c38: mov    ecx,DWORD PTR [rsp+0x14]
    0x26d8c3c: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d8c41: xor    ecx,ecx
    0x26d8c43: mov    rdi,rbx
    0x26d8c46: mov    rsi,r13
    0x26d8c49: lea    rbx,[rsp+0x30]
    0x26d8c4e: mov    rdx,rbx
    0x26d8c51: call   r14
    0x26d8c54: mov    rdi,rbx
    0x26d8c57: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c5c: nop    DWORD PTR [rax+0x0]
    0x26d8c60: add    rbp,0x4
    0x26d8c64: cmp    r15,rbp
    0x26d8c67: jne    26d8ac0
    0x26d8c6d: lea    rdi,[rsp+0x18]
    0x26d8c72: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8c77: jmp    26d88fe
    0x26d8c7c: jmp    26d8c7e
    0x26d8c7e: mov    rbx,rax
    0x26d8c81: lea    rdi,[rsp+0x30]
    0x26d8c86: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8c8b: mov    rdi,rbx
    0x26d8c8e: call   1f76d40 <_Unwind_Resume@plt>
    0x26d8c93: jmp    26d8cb0
    0x26d8c95: jmp    26d8c99
    0x26d8c97: jmp    26d8cb0
    0x26d8c99: mov    rbx,rax
    0x26d8c9c: lea    rdi,[rsp+0x30]
    0x26d8ca1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d8ca6: jmp    26d8cb3
    0x26d8ca8: jmp    26d8cb0
    0x26d8caa: jmp    26d8cb0
    0x26d8cac: jmp    26d8cb0
    0x26d8cae: jmp    26d8cb0
    0x26d8cb0: mov    rbx,rax
    0x26d8cb3: lea    rdi,[rsp+0x18]
    0x26d8cb8: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8cbd: mov    rdi,rbx
    0x26d8cc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d8880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ProtectUnitNode
// XP2 pending 0x26d8cd0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ProtectUnitNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d8cd0: push   rbp
    0x26d8cd1: push   r15
    0x26d8cd3: push   r14
    0x26d8cd5: push   r13
    0x26d8cd7: push   r12
    0x26d8cd9: push   rbx
    0x26d8cda: sub    rsp,0x28
    0x26d8cde: mov    rbx,rdx
    0x26d8ce1: mov    r14,rsi
    0x26d8ce4: mov    r12,rdi
    0x26d8ce7: lea    rdi,[rsp+0x8]
    0x26d8cec: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8cf1: mov    rdi,r12
    0x26d8cf4: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8cf9: test   rax,rax
    0x26d8cfc: je     26d8d46
    0x26d8cfe: mov    rdi,r12
    0x26d8d01: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8d06: mov    rdi,rax
    0x26d8d09: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8d0e: mov    rbx,rax
    0x26d8d11: lea    rbp,[rsp+0x8]
    0x26d8d16: jmp    26d8d24
    0x26d8d18: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d8d20: add    rbx,0xc
    0x26d8d24: mov    rdi,r12
    0x26d8d27: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8d2c: mov    rdi,rax
    0x26d8d2f: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8d34: cmp    rbx,rax
    0x26d8d37: je     26d8d68
    0x26d8d39: mov    rdi,rbp
    0x26d8d3c: mov    rsi,rbx
    0x26d8d3f: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8d44: jmp    26d8d20
    0x26d8d46: mov    rdi,r14
    0x26d8d49: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d8d4e: mov    rbp,rax
    0x26d8d51: mov    rdi,rbx
    0x26d8d54: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8d59: lea    rdx,[rsp+0x8]
    0x26d8d5e: mov    rdi,rbp
    0x26d8d61: mov    esi,eax
    0x26d8d63: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8d68: lea    rbx,[r12+0x10]
    0x26d8d6d: mov    rdi,rbx
    0x26d8d70: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8d75: test   rax,rax
    0x26d8d78: je     26d8d8f
    0x26d8d7a: mov    rdi,rbx
    0x26d8d7d: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8d82: mov    rdi,rsp
    0x26d8d85: mov    rsi,rax
    0x26d8d88: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26d8d8d: jmp    26d8d9a
    0x26d8d8f: mov    rdi,rsp
    0x26d8d92: xorps  xmm0,xmm0
    0x26d8d95: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x26d8d9a: mov    DWORD PTR [r12+0x20],0x0
    0x26d8da3: lea    rdi,[rsp+0x8]
    0x26d8da8: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d8dad: test   eax,eax
    0x26d8daf: je     26d8e9d
    0x26d8db5: mov    rdi,r14
    0x26d8db8: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d8dbd: mov    QWORD PTR [rsp+0x20],rax
    0x26d8dc2: lea    rbp,[rsp+0x8]
    0x26d8dc7: mov    rdi,rbp
    0x26d8dca: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d8dcf: mov    rbx,rax
    0x26d8dd2: mov    rdi,rbp
    0x26d8dd5: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d8dda: mov    r13,rax
    0x26d8ddd: cmp    rbx,r13
    0x26d8de0: je     26d8e8d
    0x26d8de6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8df0: mov    rdi,r14
    0x26d8df3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d8df8: mov    esi,DWORD PTR [rbx]
    0x26d8dfa: mov    rdi,rax
    0x26d8dfd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d8e02: mov    rbp,rax
    0x26d8e05: mov    rdi,rbp
    0x26d8e08: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d8e0d: test   rax,rax
    0x26d8e10: je     26d8e80
    0x26d8e12: mov    rdi,rbp
    0x26d8e15: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26d8e1a: mov    r15d,eax
    0x26d8e1d: mov    rdi,rsp
    0x26d8e20: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26d8e25: movss  DWORD PTR [rsp+0x4],xmm0
    0x26d8e2b: mov    rdi,rbp
    0x26d8e2e: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26d8e33: xorps  xmm0,xmm0
    0x26d8e36: cvtsi2ss xmm0,r15d
    0x26d8e3b: xorps  xmm1,xmm1
    0x26d8e3e: cvtsi2ss xmm1,eax
    0x26d8e42: movss  xmm2,DWORD PTR [rsp+0x4]
    0x26d8e48: mulss  xmm2,xmm1
    0x26d8e4c: ucomiss xmm0,xmm2
    0x26d8e4f: jb     26d8e80
    0x26d8e51: mov    rdi,rbp
    0x26d8e54: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d8e59: mov    rdi,rax
    0x26d8e5c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d8e61: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d8e66: mov    esi,eax
    0x26d8e68: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d8e6d: test   eax,eax
    0x26d8e6f: jle    26d8e80
    0x26d8e71: add    DWORD PTR [r12+0x20],0x1
    0x26d8e77: nop    WORD PTR [rax+rax*1+0x0]
    0x26d8e80: add    rbx,0x4
    0x26d8e84: cmp    r13,rbx
    0x26d8e87: jne    26d8df0
    0x26d8e8d: xor    ebx,ebx
    0x26d8e8f: cmp    DWORD PTR [r12+0x20],0x0
    0x26d8e95: setg   bl
    0x26d8e98: add    ebx,0x1
    0x26d8e9b: jmp    26d8ea2
    0x26d8e9d: mov    ebx,0x3
    0x26d8ea2: lea    rdi,[rsp+0x8]
    0x26d8ea7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8eac: mov    eax,ebx
    0x26d8eae: add    rsp,0x28
    0x26d8eb2: pop    rbx
    0x26d8eb3: pop    r12
    0x26d8eb5: pop    r13
    0x26d8eb7: pop    r14
    0x26d8eb9: pop    r15
    0x26d8ebb: pop    rbp
    0x26d8ebc: ret
    0x26d8ebd: jmp    26d8ec5
    0x26d8ebf: jmp    26d8ec5
    0x26d8ec1: jmp    26d8ec5
    0x26d8ec3: jmp    26d8ec5
    0x26d8ec5: mov    rbx,rax
    0x26d8ec8: lea    rdi,[rsp+0x8]
    0x26d8ecd: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d8ed2: mov    rdi,rbx
    0x26d8ed5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d8cd0";
}
// XP2 pending 0x26d8ee0
const char * GameCore::AI::BehaviorTree::ProtectUnitNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d8ee0: push   rbp
    0x26d8ee1: push   r14
    0x26d8ee3: push   rbx
    0x26d8ee4: mov    rbx,rcx
    0x26d8ee7: mov    ebp,esi
    0x26d8ee9: mov    r14,rdi
    0x26d8eec: lea    rsi,[rip+0x723e5f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d8ef3: mov    rdi,rbx
    0x26d8ef6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d8efb: test   ebp,ebp
    0x26d8efd: je     26d8f19
    0x26d8eff: cmp    ebp,0x3
    0x26d8f02: je     26d8f19
    0x26d8f04: mov    edx,DWORD PTR [r14+0x20]
    0x26d8f08: lea    rsi,[rip+0x82bff3]        # 2f04f02 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x42>
    0x26d8f0f: xor    eax,eax
    0x26d8f11: mov    rdi,rbx
    0x26d8f14: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d8f19: mov    rdi,rbx
    0x26d8f1c: pop    rbx
    0x26d8f1d: pop    r14
    0x26d8f1f: pop    rbp
    0x26d8f20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d8ee0";
}
// XP2 pending 0x26d8f30
void GameCore::AI::BehaviorTree::ProtectUnitNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d8f30: push   rbp
    0x26d8f31: push   r15
    0x26d8f33: push   r14
    0x26d8f35: push   r13
    0x26d8f37: push   r12
    0x26d8f39: push   rbx
    0x26d8f3a: sub    rsp,0x88
    0x26d8f41: mov    r15,rcx
    0x26d8f44: mov    rbp,rsi
    0x26d8f47: mov    rbx,rdi
    0x26d8f4a: mov    rdi,r15
    0x26d8f4d: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d8f52: test   al,al
    0x26d8f54: jne    26d9237
    0x26d8f5a: cmp    DWORD PTR [rbx+0x20],0x0
    0x26d8f5e: jle    26d9237
    0x26d8f64: lea    rdi,[rsp+0x48]
    0x26d8f69: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d8f6e: mov    rdi,rbx
    0x26d8f71: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8f76: test   rax,rax
    0x26d8f79: je     26d8fc6
    0x26d8f7b: mov    rdi,rbx
    0x26d8f7e: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8f83: mov    rdi,rax
    0x26d8f86: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d8f8b: mov    rbp,rax
    0x26d8f8e: lea    r14,[rsp+0x48]
    0x26d8f93: jmp    26d8fa4
    0x26d8f95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d8fa0: add    rbp,0xc
    0x26d8fa4: mov    rdi,rbx
    0x26d8fa7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d8fac: mov    rdi,rax
    0x26d8faf: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d8fb4: cmp    rbp,rax
    0x26d8fb7: je     26d8fe8
    0x26d8fb9: mov    rdi,r14
    0x26d8fbc: mov    rsi,rbp
    0x26d8fbf: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d8fc4: jmp    26d8fa0
    0x26d8fc6: mov    rdi,r15
    0x26d8fc9: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d8fce: mov    r14,rax
    0x26d8fd1: mov    rdi,rbp
    0x26d8fd4: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d8fd9: lea    rdx,[rsp+0x48]
    0x26d8fde: mov    rdi,r14
    0x26d8fe1: mov    esi,eax
    0x26d8fe3: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d8fe8: add    rbx,0x10
    0x26d8fec: mov    rdi,rbx
    0x26d8fef: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d8ff4: test   rax,rax
    0x26d8ff7: je     26d9010
    0x26d8ff9: mov    rdi,rbx
    0x26d8ffc: call   1ed3cf0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Get()@plt>
    0x26d9001: lea    rdi,[rsp+0x8]
    0x26d9006: mov    rsi,rax
    0x26d9009: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26d900e: jmp    26d901d
    0x26d9010: lea    rdi,[rsp+0x8]
    0x26d9015: xorps  xmm0,xmm0
    0x26d9018: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x26d901d: mov    rdi,r15
    0x26d9020: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d9025: mov    QWORD PTR [rsp+0x20],rax
    0x26d902a: lea    rbp,[rsp+0x48]
    0x26d902f: mov    rdi,rbp
    0x26d9032: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9037: mov    rbx,rax
    0x26d903a: mov    rdi,rbp
    0x26d903d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9042: mov    r12,rax
    0x26d9045: cmp    rbx,r12
    0x26d9048: je     26d922d
    0x26d904e: xchg   ax,ax
    0x26d9050: mov    rdi,r15
    0x26d9053: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9058: mov    esi,DWORD PTR [rbx]
    0x26d905a: mov    rdi,rax
    0x26d905d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9062: mov    r14,rax
    0x26d9065: mov    rdi,r14
    0x26d9068: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26d906d: mov    ebp,eax
    0x26d906f: lea    rdi,[rsp+0x8]
    0x26d9074: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x26d9079: movss  DWORD PTR [rsp+0x10],xmm0
    0x26d907f: mov    rdi,r14
    0x26d9082: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26d9087: xorps  xmm0,xmm0
    0x26d908a: cvtsi2ss xmm0,ebp
    0x26d908e: xorps  xmm1,xmm1
    0x26d9091: cvtsi2ss xmm1,eax
    0x26d9095: movss  xmm2,DWORD PTR [rsp+0x10]
    0x26d909b: mulss  xmm2,xmm1
    0x26d909f: ucomiss xmm0,xmm2
    0x26d90a2: jb     26d9220
    0x26d90a8: mov    rdi,r14
    0x26d90ab: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d90b0: mov    rdi,rax
    0x26d90b3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d90b8: test   al,al
    0x26d90ba: je     26d9220
    0x26d90c0: mov    rdi,r14
    0x26d90c3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d90c8: mov    rdi,rax
    0x26d90cb: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d90d0: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d90d5: mov    esi,eax
    0x26d90d7: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d90dc: test   eax,eax
    0x26d90de: jle    26d9220
    0x26d90e4: mov    rdi,r14
    0x26d90e7: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26d90ec: lea    rdi,[rsp+0x18]
    0x26d90f1: mov    rsi,rax
    0x26d90f4: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26d90f9: lea    rbp,[rsp+0x80]
    0x26d9101: mov    rdi,rbp
    0x26d9104: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d9109: mov    DWORD PTR [rsp],0x0
    0x26d9110: xor    ecx,ecx
    0x26d9112: xor    r8d,r8d
    0x26d9115: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d911a: mov    rsi,r14
    0x26d911d: lea    rdx,[rsp+0x18]
    0x26d9122: mov    r9,rbp
    0x26d9125: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26d912a: mov    r13,rax
    0x26d912d: test   r13,r13
    0x26d9130: je     26d9220
    0x26d9136: lea    rdi,[rsp+0x40]
    0x26d913b: mov    rsi,r13
    0x26d913e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d9143: mov    rdi,r14
    0x26d9146: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d914b: lea    rdi,[rsp+0x40]
    0x26d9150: mov    rsi,rax
    0x26d9153: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26d9158: test   al,al
    0x26d915a: je     26d9220
    0x26d9160: mov    esi,0x1
    0x26d9165: mov    rdi,r14
    0x26d9168: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d916d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d9172: mov    rbp,rax
    0x26d9175: mov    rax,QWORD PTR [rbp+0x0]
    0x26d9179: mov    rax,QWORD PTR [rax+0x68]
    0x26d917d: mov    QWORD PTR [rsp+0x10],rax
    0x26d9182: lea    rdi,[rsp+0x38]
    0x26d9187: mov    rsi,r13
    0x26d918a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d918f: mov    QWORD PTR [rsp+0x28],rbp
    0x26d9194: mov    ebp,DWORD PTR [rsp+0x38]
    0x26d9198: lea    rdi,[rsp+0x30]
    0x26d919d: mov    rsi,r13
    0x26d91a0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d91a5: lea    r13,[rsp+0x60]
    0x26d91aa: mov    edx,DWORD PTR [rsp+0x34]
    0x26d91ae: xor    ecx,ecx
    0x26d91b0: mov    rdi,r13
    0x26d91b3: mov    esi,ebp
    0x26d91b5: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26d91ba: xor    ecx,ecx
    0x26d91bc: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d91c1: mov    rsi,r14
    0x26d91c4: mov    rdx,r13
    0x26d91c7: call   QWORD PTR [rsp+0x10]
    0x26d91cb: mov    rdi,r13
    0x26d91ce: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d91d3: mov    rdi,r14
    0x26d91d6: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x26d91db: test   al,al
    0x26d91dd: je     26d9217
    0x26d91df: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d91e4: mov    rbp,rax
    0x26d91e7: mov    rax,QWORD PTR [rbp+0x0]
    0x26d91eb: mov    r13,QWORD PTR [rax+0x68]
    0x26d91ef: lea    rax,[rsp+0x60]
    0x26d91f4: mov    rdi,rax
    0x26d91f7: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26d91fc: xor    ecx,ecx
    0x26d91fe: mov    rdi,rbp
    0x26d9201: mov    rsi,r14
    0x26d9204: lea    rbp,[rsp+0x60]
    0x26d9209: mov    rdx,rbp
    0x26d920c: call   r13
    0x26d920f: mov    rdi,rbp
    0x26d9212: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9217: mov    rdi,r14
    0x26d921a: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26d921f: nop
    0x26d9220: add    rbx,0x4
    0x26d9224: cmp    r12,rbx
    0x26d9227: jne    26d9050
    0x26d922d: lea    rdi,[rsp+0x48]
    0x26d9232: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9237: add    rsp,0x88
    0x26d923e: pop    rbx
    0x26d923f: pop    r12
    0x26d9241: pop    r13
    0x26d9243: pop    r14
    0x26d9245: pop    r15
    0x26d9247: pop    rbp
    0x26d9248: ret
    0x26d9249: jmp    26d926a
    0x26d924b: jmp    26d926a
    0x26d924d: jmp    26d926a
    0x26d924f: jmp    26d9253
    0x26d9251: jmp    26d926a
    0x26d9253: mov    rbx,rax
    0x26d9256: lea    rdi,[rsp+0x60]
    0x26d925b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9260: jmp    26d926d
    0x26d9262: jmp    26d926a
    0x26d9264: jmp    26d926a
    0x26d9266: jmp    26d926a
    0x26d9268: jmp    26d926a
    0x26d926a: mov    rbx,rax
    0x26d926d: lea    rdi,[rsp+0x48]
    0x26d9272: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9277: mov    rdi,rbx
    0x26d927a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d8f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SettleActionNode
// XP2 pending 0x26d9280
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::SettleActionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d9280: push   rbp
    0x26d9281: push   r15
    0x26d9283: push   r14
    0x26d9285: push   r13
    0x26d9287: push   r12
    0x26d9289: push   rbx
    0x26d928a: sub    rsp,0x38
    0x26d928e: mov    rbp,rdx
    0x26d9291: mov    r12,rsi
    0x26d9294: mov    r15,rdi
    0x26d9297: mov    rdi,rbp
    0x26d929a: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d929f: mov    QWORD PTR [rsp+0x8],rax
    0x26d92a4: mov    rdi,r15
    0x26d92a7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d92ac: mov    rbx,rax
    0x26d92af: mov    DWORD PTR [r15+0x10],0xffffffff
    0x26d92b7: lea    rdi,[rsp+0x18]
    0x26d92bc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d92c1: test   rbx,rbx
    0x26d92c4: je     26d930e
    0x26d92c6: mov    rdi,rbx
    0x26d92c9: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d92ce: test   eax,eax
    0x26d92d0: je     26d930e
    0x26d92d2: mov    rdi,rbx
    0x26d92d5: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d92da: mov    rbp,rax
    0x26d92dd: mov    rdi,rbx
    0x26d92e0: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d92e5: cmp    rbp,rax
    0x26d92e8: je     26d9330
    0x26d92ea: lea    r14,[rsp+0x18]
    0x26d92ef: nop
    0x26d92f0: mov    rdi,r14
    0x26d92f3: mov    rsi,rbp
    0x26d92f6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d92fb: add    rbp,0xc
    0x26d92ff: mov    rdi,rbx
    0x26d9302: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d9307: cmp    rbp,rax
    0x26d930a: jne    26d92f0
    0x26d930c: jmp    26d9330
    0x26d930e: mov    rdi,r12
    0x26d9311: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d9316: mov    rbx,rax
    0x26d9319: mov    rdi,rbp
    0x26d931c: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9321: lea    rdx,[rsp+0x18]
    0x26d9326: mov    rdi,rbx
    0x26d9329: mov    esi,eax
    0x26d932b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9330: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d9335: mov    QWORD PTR [rsp+0x30],rax
    0x26d933a: lea    rbx,[rsp+0x18]
    0x26d933f: mov    rdi,rbx
    0x26d9342: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9347: mov    rbp,rax
    0x26d934a: mov    rdi,rbx
    0x26d934d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9352: cmp    rbp,rax
    0x26d9355: je     26d9457
    0x26d935b: mov    QWORD PTR [rsp+0x10],r15
    0x26d9360: mov    rdi,r12
    0x26d9363: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9368: mov    esi,DWORD PTR [rbp+0x0]
    0x26d936b: mov    rdi,rax
    0x26d936e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9373: mov    r14,rax
    0x26d9376: test   r14,r14
    0x26d9379: je     26d9440
    0x26d937f: mov    rdi,r14
    0x26d9382: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9387: test   al,al
    0x26d9389: jne    26d9440
    0x26d938f: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x26d9394: mov    rbx,rax
    0x26d9397: mov    rdi,r14
    0x26d939a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d939f: mov    rdi,rax
    0x26d93a2: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x26d93a7: mov    rdi,rbx
    0x26d93aa: mov    esi,eax
    0x26d93ac: call   1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    0x26d93b1: mov    r15,rax
    0x26d93b4: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d93ba: je     26d93fd
    0x26d93bc: mov    rdi,r14
    0x26d93bf: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d93c4: test   rax,rax
    0x26d93c7: je     26d93fd
    0x26d93c9: mov    rdi,r14
    0x26d93cc: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d93d1: mov    r13,rax
    0x26d93d4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d93d9: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26d93de: mov    edx,0x1
    0x26d93e3: mov    ecx,0x1
    0x26d93e8: xor    r8d,r8d
    0x26d93eb: xor    r9d,r9d
    0x26d93ee: mov    rdi,r13
    0x26d93f1: mov    rsi,rax
    0x26d93f4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d93f9: test   al,al
    0x26d93fb: je     26d9440
    0x26d93fd: mov    rdi,r14
    0x26d9400: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d9405: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d940a: mov    esi,eax
    0x26d940c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d9411: mov    rdi,rax
    0x26d9414: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26d9419: test   al,al
    0x26d941b: jne    26d9477
    0x26d941d: test   r15,r15
    0x26d9420: je     26d9440
    0x26d9422: mov    rdi,r15
    0x26d9425: call   1f81d40 <GameCore::Definition::Unit_XP2::IsCanCauseDisasters() const@plt>
    0x26d942a: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d9430: je     26d9440
    0x26d9432: test   al,al
    0x26d9434: jne    26d948e
    0x26d9436: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d9440: add    rbp,0x4
    0x26d9444: lea    rdi,[rsp+0x18]
    0x26d9449: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d944e: cmp    rbp,rax
    0x26d9451: jne    26d9360
    0x26d9457: mov    ebx,0x3
    0x26d945c: lea    rdi,[rsp+0x18]
    0x26d9461: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9466: mov    eax,ebx
    0x26d9468: add    rsp,0x38
    0x26d946c: pop    rbx
    0x26d946d: pop    r12
    0x26d946f: pop    r13
    0x26d9471: pop    r14
    0x26d9473: pop    r15
    0x26d9475: pop    rbp
    0x26d9476: ret
    0x26d9477: mov    rdi,r14
    0x26d947a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d947f: mov    rcx,QWORD PTR [rsp+0x10]
    0x26d9484: mov    DWORD PTR [rcx+0x10],eax
    0x26d9487: mov    ebx,0x1
    0x26d948c: jmp    26d945c
    0x26d948e: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d9493: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d9498: cmp    eax,0xffffffff
    0x26d949b: mov    rbx,QWORD PTR [rsp+0x10]
    0x26d94a0: je     26d94b4
    0x26d94a2: mov    rdi,r14
    0x26d94a5: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d94aa: mov    DWORD PTR [rbx+0x10],eax
    0x26d94ad: mov    ebx,0x1
    0x26d94b2: jmp    26d945c
    0x26d94b4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d94b9: mov    r13,rax
    0x26d94bc: mov    ebx,0x3
    0x26d94c1: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x26d94c6: mov    rdi,r14
    0x26d94c9: mov    esi,eax
    0x26d94cb: call   1e88eb0 <GameCore::Unit::Instance::IsOperationDisabled(GameCore::UnitOperationTypes) const@plt>
    0x26d94d0: test   al,al
    0x26d94d2: jne    26d945c
    0x26d94d4: lea    rdi,[rsp+0x18]
    0x26d94d9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d94de: cmp    eax,0x2
    0x26d94e1: jb     26d945c
    0x26d94e7: lea    rbx,[rsp+0x18]
    0x26d94ec: mov    rdi,rbx
    0x26d94ef: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d94f4: mov    r15,rax
    0x26d94f7: mov    rdi,rbx
    0x26d94fa: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d94ff: cmp    r15,rax
    0x26d9502: je     26d957f
    0x26d9504: mov    QWORD PTR [rsp+0x8],r13
    0x26d9509: lea    r13,[rsp+0x18]
    0x26d950e: cmp    rbp,r15
    0x26d9511: je     26d956e
    0x26d9513: mov    rdi,r12
    0x26d9516: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d951b: mov    esi,DWORD PTR [r15]
    0x26d951e: mov    rdi,rax
    0x26d9521: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9526: mov    rbx,rax
    0x26d9529: test   rbx,rbx
    0x26d952c: je     26d956e
    0x26d952e: mov    rdi,rbx
    0x26d9531: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9536: test   al,al
    0x26d9538: jne    26d956e
    0x26d953a: mov    rdi,rbx
    0x26d953d: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26d9542: test   al,al
    0x26d9544: je     26d956e
    0x26d9546: mov    rdi,rbx
    0x26d9549: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d954e: mov    rbx,rax
    0x26d9551: mov    rdi,r14
    0x26d9554: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d9559: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d955e: mov    rsi,rbx
    0x26d9561: mov    rdx,rax
    0x26d9564: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d9569: cmp    eax,0x1
    0x26d956c: jle    26d9589
    0x26d956e: add    r15,0x4
    0x26d9572: mov    rdi,r13
    0x26d9575: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d957a: cmp    r15,rax
    0x26d957d: jne    26d950e
    0x26d957f: mov    ebx,0x2
    0x26d9584: jmp    26d945c
    0x26d9589: mov    rdi,r14
    0x26d958c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d9591: mov    rcx,QWORD PTR [rsp+0x10]
    0x26d9596: jmp    26d9484
    0x26d959b: jmp    26d95ad
    0x26d959d: jmp    26d95ad
    0x26d959f: jmp    26d95ad
    0x26d95a1: jmp    26d95ad
    0x26d95a3: jmp    26d95ad
    0x26d95a5: jmp    26d95ad
    0x26d95a7: jmp    26d95ad
    0x26d95a9: jmp    26d95ad
    0x26d95ab: jmp    26d95ad
    0x26d95ad: mov    rbx,rax
    0x26d95b0: lea    rdi,[rsp+0x18]
    0x26d95b5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d95ba: mov    rdi,rbx
    0x26d95bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d9280";
}
// XP2 pending 0x26d95d0
const char * GameCore::AI::BehaviorTree::SettleActionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d95d0: push   rbp
    0x26d95d1: push   r14
    0x26d95d3: push   rbx
    0x26d95d4: mov    rbx,rcx
    0x26d95d7: mov    ebp,esi
    0x26d95d9: mov    r14,rdi
    0x26d95dc: lea    rsi,[rip+0x72376f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d95e3: mov    rdi,rbx
    0x26d95e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d95eb: cmp    ebp,0x3
    0x26d95ee: je     26d9606
    0x26d95f0: cmp    DWORD PTR [r14+0x10],0xffffffff
    0x26d95f5: je     26d9606
    0x26d95f7: lea    rsi,[rip+0x82b918]        # 2f04f16 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x56>
    0x26d95fe: mov    rdi,rbx
    0x26d9601: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d9606: mov    rdi,rbx
    0x26d9609: pop    rbx
    0x26d960a: pop    r14
    0x26d960c: pop    rbp
    0x26d960d: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d95d0";
}
// XP2 pending 0x26d9620
void GameCore::AI::BehaviorTree::SettleActionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d9620: push   rbp
    0x26d9621: push   r15
    0x26d9623: push   r14
    0x26d9625: push   r13
    0x26d9627: push   r12
    0x26d9629: push   rbx
    0x26d962a: sub    rsp,0x58
    0x26d962e: mov    r13,rcx
    0x26d9631: mov    rbx,rsi
    0x26d9634: mov    r15,rdi
    0x26d9637: mov    rdi,rbx
    0x26d963a: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d963f: mov    rbp,rax
    0x26d9642: mov    rdi,r13
    0x26d9645: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d964a: test   al,al
    0x26d964c: jne    26d9736
    0x26d9652: cmp    DWORD PTR [r15+0x10],0xffffffff
    0x26d9657: je     26d9736
    0x26d965d: mov    rdi,r13
    0x26d9660: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9665: mov    esi,DWORD PTR [r15+0x10]
    0x26d9669: mov    rdi,rax
    0x26d966c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9671: mov    r14,rax
    0x26d9674: test   r14,r14
    0x26d9677: je     26d9736
    0x26d967d: mov    rdi,r14
    0x26d9680: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9685: test   al,al
    0x26d9687: jne    26d9736
    0x26d968d: mov    rdi,r14
    0x26d9690: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d9695: mov    rdi,rax
    0x26d9698: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26d969d: test   al,al
    0x26d969f: je     26d96e1
    0x26d96a1: lea    rdi,[rsp+0x8]
    0x26d96a6: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d96ab: lea    rdi,[rsp+0x50]
    0x26d96b0: mov    rsi,r14
    0x26d96b3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26d96b8: lea    rdi,[rsp+0x50]
    0x26d96bd: lea    rsi,[rsp+0x8]
    0x26d96c2: call   1ee1e60 <GameCore::Unit::Operations::FoundCity::MakeRequest(GameCore::Player::UnitID, GameCore::Unit::Operations::Request*)@plt>
    0x26d96c7: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d96cc: mov    rbp,QWORD PTR [rax]
    0x26d96cf: lea    rdx,[rsp+0x8]
    0x26d96d4: xor    ecx,ecx
    0x26d96d6: mov    rdi,rax
    0x26d96d9: mov    rsi,r14
    0x26d96dc: call   QWORD PTR [rbp+0x68]
    0x26d96df: jmp    26d972c
    0x26d96e1: mov    rdi,rbp
    0x26d96e4: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d96e9: cmp    eax,0xffffffff
    0x26d96ec: je     26d9745
    0x26d96ee: lea    rdi,[rsp+0x8]
    0x26d96f3: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d96f8: lea    rdi,[rsp+0x48]
    0x26d96fd: mov    rsi,r14
    0x26d9700: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26d9705: lea    rdi,[rsp+0x48]
    0x26d970a: lea    rsi,[rsp+0x8]
    0x26d970f: call   1f91440 <GameCore::Unit::Operations::XP3::CauseDisaster::MakeRequest(GameCore::Player::UnitID, GameCore::Unit::Operations::Request*)@plt>
    0x26d9714: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d9719: mov    rbp,QWORD PTR [rax]
    0x26d971c: lea    rdx,[rsp+0x8]
    0x26d9721: xor    ecx,ecx
    0x26d9723: mov    rdi,rax
    0x26d9726: mov    rsi,r14
    0x26d9729: call   QWORD PTR [rbp+0x68]
    0x26d972c: lea    rdi,[rsp+0x8]
    0x26d9731: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9736: add    rsp,0x58
    0x26d973a: pop    rbx
    0x26d973b: pop    r12
    0x26d973d: pop    r13
    0x26d973f: pop    r14
    0x26d9741: pop    r15
    0x26d9743: pop    rbp
    0x26d9744: ret
    0x26d9745: lea    rdi,[rsp+0x30]
    0x26d974a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d974f: mov    rdi,r13
    0x26d9752: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d9757: mov    rbp,rax
    0x26d975a: mov    rdi,rbx
    0x26d975d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9762: lea    rdx,[rsp+0x30]
    0x26d9767: mov    rdi,rbp
    0x26d976a: mov    esi,eax
    0x26d976c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9771: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d9776: mov    QWORD PTR [rsp+0x28],rax
    0x26d977b: lea    rbp,[rsp+0x30]
    0x26d9780: mov    rdi,rbp
    0x26d9783: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9788: mov    rbx,rax
    0x26d978b: mov    rdi,rbp
    0x26d978e: jmp    26d9799
    0x26d9790: add    rbx,0x4
    0x26d9794: lea    rdi,[rsp+0x30]
    0x26d9799: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d979e: cmp    rbx,rax
    0x26d97a1: je     26d984a
    0x26d97a7: mov    eax,DWORD PTR [rbx]
    0x26d97a9: cmp    eax,DWORD PTR [r15+0x10]
    0x26d97ad: je     26d9790
    0x26d97af: mov    rdi,r13
    0x26d97b2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d97b7: mov    esi,DWORD PTR [rbx]
    0x26d97b9: mov    rdi,rax
    0x26d97bc: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d97c1: mov    r12,rax
    0x26d97c4: test   r12,r12
    0x26d97c7: je     26d9790
    0x26d97c9: mov    rdi,r12
    0x26d97cc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d97d1: test   al,al
    0x26d97d3: jne    26d9790
    0x26d97d5: mov    rdi,r12
    0x26d97d8: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26d97dd: test   al,al
    0x26d97df: je     26d9790
    0x26d97e1: mov    rdi,r12
    0x26d97e4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d97e9: mov    rbp,rax
    0x26d97ec: mov    rdi,r14
    0x26d97ef: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d97f4: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d97f9: mov    rsi,rbp
    0x26d97fc: mov    rdx,rax
    0x26d97ff: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d9804: cmp    eax,0x1
    0x26d9807: jg     26d9790
    0x26d9809: lea    rdi,[rsp+0x8]
    0x26d980e: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d9813: mov    rdi,r12
    0x26d9816: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d981b: lea    rsi,[rsp+0x8]
    0x26d9820: mov    rdi,rax
    0x26d9823: call   1fb5260 <GameCore::Unit::Operations::XP3::SacrificeUnit::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26d9828: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d982d: mov    rbp,QWORD PTR [rax]
    0x26d9830: lea    rdx,[rsp+0x8]
    0x26d9835: xor    ecx,ecx
    0x26d9837: mov    rdi,rax
    0x26d983a: mov    rsi,r14
    0x26d983d: call   QWORD PTR [rbp+0x68]
    0x26d9840: lea    rdi,[rsp+0x8]
    0x26d9845: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d984a: lea    rdi,[rsp+0x30]
    0x26d984f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9854: jmp    26d9736
    0x26d9859: jmp    26d9885
    0x26d985b: mov    rbx,rax
    0x26d985e: lea    rdi,[rsp+0x8]
    0x26d9863: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9868: jmp    26d9888
    0x26d986a: jmp    26d9885
    0x26d986c: jmp    26d9885
    0x26d986e: jmp    26d9870
    0x26d9870: mov    rbx,rax
    0x26d9873: lea    rdi,[rsp+0x8]
    0x26d9878: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d987d: mov    rdi,rbx
    0x26d9880: call   1f76d40 <_Unwind_Resume@plt>
    0x26d9885: mov    rbx,rax
    0x26d9888: lea    rdi,[rsp+0x30]
    0x26d988d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9892: mov    rdi,rbx
    0x26d9895: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26d9620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UpgradeUnitsNode
// XP2 pending 0x26d98a0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::UpgradeUnitsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    throw "TODO: reconstruct 0x26d98a0";
}
// XP2 pending 0x26d9920
const char * GameCore::AI::BehaviorTree::UpgradeUnitsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d9920: mov    rdi,rcx
    0x26d9923: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26d9920";
}
// XP2 pending 0x26d9930
void GameCore::AI::BehaviorTree::UpgradeUnitsNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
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
    throw "TODO: reconstruct 0x26d9930";
}
#endif // XP2 scaffold
