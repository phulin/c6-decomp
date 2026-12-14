
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ArchaeologistDonateNode
// XP2 pending 0x26b1d70
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b1d70: push   rbp
    0x26b1d71: push   r15
    0x26b1d73: push   r14
    0x26b1d75: push   r13
    0x26b1d77: push   r12
    0x26b1d79: push   rbx
    0x26b1d7a: sub    rsp,0x28
    0x26b1d7e: mov    rbp,rdx
    0x26b1d81: mov    r15,rsi
    0x26b1d84: mov    r14,rdi
    0x26b1d87: lea    rdi,[rsp+0x8]
    0x26b1d8c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b1d91: mov    rdi,r15
    0x26b1d94: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26b1d99: mov    rbx,rax
    0x26b1d9c: mov    rdi,rbp
    0x26b1d9f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26b1da4: lea    rdx,[rsp+0x8]
    0x26b1da9: mov    rdi,rbx
    0x26b1dac: mov    esi,eax
    0x26b1dae: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26b1db3: lea    rdi,[rsp+0x8]
    0x26b1db8: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b1dbd: test   eax,eax
    0x26b1dbf: je     26b1eb6
    0x26b1dc5: mov    DWORD PTR [r14],0xffffffff
    0x26b1dcc: lea    rbp,[rsp+0x8]
    0x26b1dd1: mov    rdi,rbp
    0x26b1dd4: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b1dd9: mov    rbx,rax
    0x26b1ddc: mov    rdi,rbp
    0x26b1ddf: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b1de4: cmp    rbx,rax
    0x26b1de7: je     26b1ea5
    0x26b1ded: lea    r12,[rsp+0x8]
    0x26b1df2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b1e00: mov    rdi,r15
    0x26b1e03: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b1e08: mov    esi,DWORD PTR [rbx]
    0x26b1e0a: mov    rdi,rax
    0x26b1e0d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b1e12: mov    rbp,rax
    0x26b1e15: test   rbp,rbp
    0x26b1e18: je     26b1e90
    0x26b1e1a: mov    rdi,rbp
    0x26b1e1d: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b1e22: mov    rdi,rax
    0x26b1e25: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x26b1e2a: cmp    eax,0xffffffff
    0x26b1e2d: je     26b1e90
    0x26b1e2f: mov    rdi,rbp
    0x26b1e32: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26b1e37: mov    DWORD PTR [r14],eax
    0x26b1e3a: mov    rdi,r15
    0x26b1e3d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26b1e42: mov    r13,rax
    0x26b1e45: mov    rdi,rbp
    0x26b1e48: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b1e4d: mov    rdi,rax
    0x26b1e50: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x26b1e55: mov    rdi,r13
    0x26b1e58: mov    esi,eax
    0x26b1e5a: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26b1e5f: mov    rbp,rax
    0x26b1e62: test   rbp,rbp
    0x26b1e65: je     26b1e90
    0x26b1e67: mov    rdi,rbp
    0x26b1e6a: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x26b1e6f: test   al,al
    0x26b1e71: jne    26b1e90
    0x26b1e73: mov    rdi,rbp
    0x26b1e76: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26b1e7b: lea    rdi,[rsp+0x20]
    0x26b1e80: mov    rsi,rax
    0x26b1e83: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26b1e88: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b1e90: add    rbx,0x4
    0x26b1e94: mov    rdi,r12
    0x26b1e97: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b1e9c: cmp    rbx,rax
    0x26b1e9f: jne    26b1e00
    0x26b1ea5: xor    eax,eax
    0x26b1ea7: cmp    DWORD PTR [r14],0xffffffff
    0x26b1eab: sete   al
    0x26b1eae: lea    ebx,[rax+rax*1]
    0x26b1eb1: add    ebx,0x1
    0x26b1eb4: jmp    26b1ebb
    0x26b1eb6: mov    ebx,0x3
    0x26b1ebb: lea    rdi,[rsp+0x8]
    0x26b1ec0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b1ec5: mov    eax,ebx
    0x26b1ec7: add    rsp,0x28
    0x26b1ecb: pop    rbx
    0x26b1ecc: pop    r12
    0x26b1ece: pop    r13
    0x26b1ed0: pop    r14
    0x26b1ed2: pop    r15
    0x26b1ed4: pop    rbp
    0x26b1ed5: ret
    0x26b1ed6: jmp    26b1edc
    0x26b1ed8: jmp    26b1edc
    0x26b1eda: jmp    26b1edc
    0x26b1edc: mov    rbx,rax
    0x26b1edf: lea    rdi,[rsp+0x8]
    0x26b1ee4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b1ee9: mov    rdi,rbx
    0x26b1eec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b1d70";
}
// XP2 pending 0x26b1f00
const char * GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b1f00: push   rbx
    0x26b1f01: mov    rbx,rcx
    0x26b1f04: cmp    DWORD PTR [rdi],0xffffffff
    0x26b1f07: je     26b1f18
    0x26b1f09: lea    rsi,[rip+0x851d6e]        # 2f03c7e <typeinfo name for GameCore::Unit::IManager+0x2e>
    0x26b1f10: mov    rdi,rbx
    0x26b1f13: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26b1f18: mov    rdi,rbx
    0x26b1f1b: pop    rbx
    0x26b1f1c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26b1f00";
}
// XP2 pending 0x26b1f30
void GameCore::AI::BehaviorTree::ArchaeologistDonateNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b1f30: push   rbp
    0x26b1f31: push   r15
    0x26b1f33: push   r14
    0x26b1f35: push   r13
    0x26b1f37: push   r12
    0x26b1f39: push   rbx
    0x26b1f3a: sub    rsp,0x128
    0x26b1f41: mov    rbp,rcx
    0x26b1f44: mov    rbx,rdi
    0x26b1f47: cmp    DWORD PTR [rbx],0xffffffff
    0x26b1f4a: je     26b2223
    0x26b1f50: mov    rdi,rbp
    0x26b1f53: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26b1f58: mov    esi,DWORD PTR [rbx]
    0x26b1f5a: mov    rdi,rax
    0x26b1f5d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26b1f62: mov    rbx,rax
    0x26b1f65: test   rbx,rbx
    0x26b1f68: je     26b2223
    0x26b1f6e: mov    rdi,rbx
    0x26b1f71: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26b1f76: test   al,al
    0x26b1f78: jne    26b2223
    0x26b1f7e: mov    rdi,rbx
    0x26b1f81: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b1f86: mov    rdi,rax
    0x26b1f89: call   1e8d340 <GameCore::Unit::Archaeology::IsChoosingArtifact() const@plt>
    0x26b1f8e: test   al,al
    0x26b1f90: je     26b2223
    0x26b1f96: call   1f66f30 <GameCore::Game::Archaeology::Get()@plt>
    0x26b1f9b: mov    r15,rax
    0x26b1f9e: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x26b1fa3: mov    QWORD PTR [rsp+0x18],rax
    0x26b1fa8: mov    rdi,r15
    0x26b1fab: call   1e9bf10 <GameCore::Game::Archaeology::GetArchaeologyList() const@plt>
    0x26b1fb0: mov    r14,rax
    0x26b1fb3: mov    rdi,rbx
    0x26b1fb6: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26b1fbb: mov    rdi,rax
    0x26b1fbe: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26b1fc3: mov    rdi,r15
    0x26b1fc6: mov    esi,eax
    0x26b1fc8: call   1e44950 <GameCore::Game::Archaeology::GetObjectAtPlot(int) const@plt>
    0x26b1fcd: mov    rdi,r14
    0x26b1fd0: mov    esi,eax
    0x26b1fd2: call   1f34ff0 <eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>::operator[](unsigned int) const@plt>
    0x26b1fd7: mov    QWORD PTR [rsp+0x8],rax
    0x26b1fdc: mov    rdi,rbp
    0x26b1fdf: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26b1fe4: mov    r14,rax
    0x26b1fe7: mov    rdi,rbx
    0x26b1fea: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b1fef: mov    rdi,rax
    0x26b1ff2: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x26b1ff7: mov    rdi,r14
    0x26b1ffa: mov    esi,eax
    0x26b1ffc: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x26b2001: mov    r14,rax
    0x26b2004: test   r14,r14
    0x26b2007: je     26b2223
    0x26b200d: mov    rdi,r14
    0x26b2010: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x26b2015: test   al,al
    0x26b2017: jne    26b2223
    0x26b201d: mov    QWORD PTR [rsp+0x10],rbp
    0x26b2022: mov    rdi,rbx
    0x26b2025: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x26b202a: mov    rdi,rax
    0x26b202d: call   1ea9120 <GameCore::Unit::Archaeology::GetHomeBuilding() const@plt>
    0x26b2032: mov    r13d,eax
    0x26b2035: mov    rdi,r14
    0x26b2038: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x26b203d: mov    r14,rax
    0x26b2040: mov    rdi,r14
    0x26b2043: mov    esi,r13d
    0x26b2046: call   1e8edb0 <GameCore::City::Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes) const@plt>
    0x26b204b: mov    r12d,eax
    0x26b204e: mov    rbp,QWORD PTR [rsp+0x8]
    0x26b2053: cmp    DWORD PTR [rbp+0xc],0xffffffff
    0x26b2057: je     26b20b3
    0x26b2059: mov    al,0x1
    0x26b205b: test   r12d,r12d
    0x26b205e: jle    26b20cb
    0x26b2060: mov    DWORD PTR [rsp],eax
    0x26b2063: xor    r15d,r15d
    0x26b2066: cs nop WORD PTR [rax+rax*1+0x0]
    0x26b2070: mov    rdi,r14
    0x26b2073: mov    esi,r13d
    0x26b2076: mov    edx,r15d
    0x26b2079: call   1f72970 <GameCore::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes, int) const@plt>
    0x26b207e: mov    ebx,eax
    0x26b2080: cmp    ebx,0xffffffff
    0x26b2083: je     26b20a8
    0x26b2085: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b208a: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x26b208f: mov    rdi,rax
    0x26b2092: mov    esi,ebx
    0x26b2094: call   1e35300 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::at(unsigned int) const@plt>
    0x26b2099: mov    eax,DWORD PTR [rax+0x4]
    0x26b209c: cmp    eax,DWORD PTR [rbp+0xc]
    0x26b209f: jne    26b20a8
    0x26b20a1: mov    DWORD PTR [rsp],0x0
    0x26b20a8: add    r15d,0x1
    0x26b20ac: cmp    r12d,r15d
    0x26b20af: jne    26b2070
    0x26b20b1: jmp    26b20ce
    0x26b20b3: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x26b20bb: mov    al,0x1
    0x26b20bd: mov    DWORD PTR [rsp],eax
    0x26b20c0: cmp    DWORD PTR [rbp+0x14],0xffffffff
    0x26b20c4: jne    26b20df
    0x26b20c6: jmp    26b2168
    0x26b20cb: mov    DWORD PTR [rsp],eax
    0x26b20ce: mov    eax,DWORD PTR [rbp+0xc]
    0x26b20d1: mov    DWORD PTR [rsp+0x4],eax
    0x26b20d5: cmp    DWORD PTR [rbp+0x14],0xffffffff
    0x26b20d9: je     26b2168
    0x26b20df: mov    r15b,0x1
    0x26b20e2: test   r12d,r12d
    0x26b20e5: jle    26b2130
    0x26b20e7: xor    ebx,ebx
    0x26b20e9: nop    DWORD PTR [rax+0x0]
    0x26b20f0: mov    rdi,r14
    0x26b20f3: mov    esi,r13d
    0x26b20f6: mov    edx,ebx
    0x26b20f8: call   1f72970 <GameCore::City::Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes, int) const@plt>
    0x26b20fd: mov    ebp,eax
    0x26b20ff: cmp    ebp,0xffffffff
    0x26b2102: je     26b2128
    0x26b2104: mov    rdi,QWORD PTR [rsp+0x18]
    0x26b2109: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x26b210e: mov    rdi,rax
    0x26b2111: mov    esi,ebp
    0x26b2113: call   1e35300 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::at(unsigned int) const@plt>
    0x26b2118: mov    eax,DWORD PTR [rax+0x4]
    0x26b211b: mov    rcx,QWORD PTR [rsp+0x8]
    0x26b2120: cmp    eax,DWORD PTR [rcx+0x14]
    0x26b2123: jne    26b2128
    0x26b2125: xor    r15d,r15d
    0x26b2128: add    ebx,0x1
    0x26b212b: cmp    r12d,ebx
    0x26b212e: jne    26b20f0
    0x26b2130: mov    ebp,DWORD PTR [rsp+0x4]
    0x26b2134: cmp    ebp,0xffffffff
    0x26b2137: mov    rbx,QWORD PTR [rsp+0x10]
    0x26b213c: je     26b2156
    0x26b213e: test   BYTE PTR [rsp],0x1
    0x26b2142: jne    26b214a
    0x26b2144: and    r15b,0x1
    0x26b2148: jne    26b2156
    0x26b214a: mov    rdi,rbx
    0x26b214d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b2152: cmp    ebp,eax
    0x26b2154: jne    26b217a
    0x26b2156: mov    rax,QWORD PTR [rsp+0x8]
    0x26b215b: mov    ebp,DWORD PTR [rax+0x14]
    0x26b215e: cmp    ebp,0xffffffff
    0x26b2161: jne    26b217a
    0x26b2163: jmp    26b2223
    0x26b2168: mov    rbx,QWORD PTR [rsp+0x10]
    0x26b216d: mov    ebp,DWORD PTR [rsp+0x4]
    0x26b2171: cmp    ebp,0xffffffff
    0x26b2174: je     26b2223
    0x26b217a: lea    rdi,[rsp+0x20]
    0x26b217f: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x26b2184: lea    rdi,[rsp+0x70]
    0x26b2189: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x26b218e: lea    rdi,[rsp+0x70]
    0x26b2193: mov    esi,0x483191c
    0x26b2198: mov    edx,ebp
    0x26b219a: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x26b219f: mov    rdi,rbx
    0x26b21a2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b21a7: lea    rdx,[rsp+0x70]
    0x26b21ac: lea    rcx,[rsp+0x20]
    0x26b21b1: mov    esi,0x7247e03
    0x26b21b6: mov    edi,eax
    0x26b21b8: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x26b21bd: mov    rdi,rbx
    0x26b21c0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b21c5: lea    rsi,[rsp+0x20]
    0x26b21ca: xor    edx,edx
    0x26b21cc: xor    ecx,ecx
    0x26b21ce: mov    edi,eax
    0x26b21d0: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x26b21d5: test   al,al
    0x26b21d7: je     26b220f
    0x26b21d9: mov    rdi,rbx
    0x26b21dc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b21e1: lea    rdi,[rsp+0xb8]
    0x26b21e9: lea    rdx,[rsp+0x20]
    0x26b21ee: mov    esi,eax
    0x26b21f0: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x26b21f5: lea    rdi,[rsp+0xb8]
    0x26b21fd: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x26b2202: lea    rdi,[rsp+0xb8]
    0x26b220a: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26b220f: lea    rdi,[rsp+0x70]
    0x26b2214: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26b2219: lea    rdi,[rsp+0x20]
    0x26b221e: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26b2223: add    rsp,0x128
    0x26b222a: pop    rbx
    0x26b222b: pop    r12
    0x26b222d: pop    r13
    0x26b222f: pop    r14
    0x26b2231: pop    r15
    0x26b2233: pop    rbp
    0x26b2234: ret
    0x26b2235: mov    rbx,rax
    0x26b2238: lea    rdi,[rsp+0xb8]
    0x26b2240: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x26b2245: jmp    26b2251
    0x26b2247: jmp    26b224e
    0x26b2249: mov    rbx,rax
    0x26b224c: jmp    26b225b
    0x26b224e: mov    rbx,rax
    0x26b2251: lea    rdi,[rsp+0x70]
    0x26b2256: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26b225b: lea    rdi,[rsp+0x20]
    0x26b2260: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x26b2265: mov    rdi,rbx
    0x26b2268: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26b1f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ArcheologistDigNode
// XP2 pending 0x26b1a50
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::ArcheologistDigNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    throw "TODO: reconstruct 0x26b1a50";
}
// XP2 pending 0x26b1c60
const char * GameCore::AI::BehaviorTree::ArcheologistDigNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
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
    throw "TODO: reconstruct 0x26b1c60";
}
// XP2 pending 0x26b1cc0
void GameCore::AI::BehaviorTree::ArcheologistDigNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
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
    throw "TODO: reconstruct 0x26b1cc0";
}
#endif // XP2 scaffold
