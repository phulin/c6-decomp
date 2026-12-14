
#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAttackTarget
// XP2 pending 0x26f2060
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationAttackTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f2060: push   rbp
    0x26f2061: push   r14
    0x26f2063: push   rbx
    0x26f2064: sub    rsp,0x20
    0x26f2068: mov    rbx,rdx
    0x26f206b: mov    r14,rsi
    0x26f206e: mov    rdi,rbx
    0x26f2071: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f2076: mov    rdi,rax
    0x26f2079: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f207e: mov    ebp,0x1
    0x26f2083: test   al,al
    0x26f2085: jne    26f20d3
    0x26f2087: lea    rdi,[rsp+0x8]
    0x26f208c: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f2091: mov    rdi,r14
    0x26f2094: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f2099: mov    rbp,rax
    0x26f209c: mov    rdi,rbx
    0x26f209f: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f20a4: lea    rdx,[rsp+0x8]
    0x26f20a9: mov    rdi,rbp
    0x26f20ac: mov    esi,eax
    0x26f20ae: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f20b3: lea    rbx,[rsp+0x8]
    0x26f20b8: mov    rdi,rbx
    0x26f20bb: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f20c0: xor    ebp,ebp
    0x26f20c2: test   eax,eax
    0x26f20c4: sete   bpl
    0x26f20c8: or     ebp,0x2
    0x26f20cb: mov    rdi,rbx
    0x26f20ce: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f20d3: mov    eax,ebp
    0x26f20d5: add    rsp,0x20
    0x26f20d9: pop    rbx
    0x26f20da: pop    r14
    0x26f20dc: pop    rbp
    0x26f20dd: ret
    0x26f20de: mov    rbx,rax
    0x26f20e1: lea    rdi,[rsp+0x8]
    0x26f20e6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f20eb: mov    rdi,rbx
    0x26f20ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f2060";
}
// XP2 pending 0x26f2100
const char * GameCore::AI::BehaviorTree::OperationAttackTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f2100: mov    rdi,rcx
    0x26f2103: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f2100";
}
// XP2 pending 0x26f2110
void GameCore::AI::BehaviorTree::OperationAttackTarget::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f2110: push   rbp
    0x26f2111: push   r15
    0x26f2113: push   r14
    0x26f2115: push   r13
    0x26f2117: push   r12
    0x26f2119: push   rbx
    0x26f211a: sub    rsp,0xd8
    0x26f2121: mov    r12,rcx
    0x26f2124: mov    rdi,rsi
    0x26f2127: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f212c: mov    QWORD PTR [rsp+0x38],rax
    0x26f2131: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f2136: mov    r14,rax
    0x26f2139: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f213e: mov    rcx,QWORD PTR [rax]
    0x26f2141: mov    esi,0x52137a3f
    0x26f2146: mov    rdi,rax
    0x26f2149: call   QWORD PTR [rcx+0x48]
    0x26f214c: mov    QWORD PTR [rsp+0x40],rax
    0x26f2151: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f2156: mov    rdi,rax
    0x26f2159: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f215e: mov    DWORD PTR [rsp+0x14],eax
    0x26f2162: mov    rdi,r12
    0x26f2165: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f216a: test   al,al
    0x26f216c: je     26f2180
    0x26f216e: add    rsp,0xd8
    0x26f2175: pop    rbx
    0x26f2176: pop    r12
    0x26f2178: pop    r13
    0x26f217a: pop    r14
    0x26f217c: pop    r15
    0x26f217e: pop    rbp
    0x26f217f: ret
    0x26f2180: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f2185: mov    rdi,rbx
    0x26f2188: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f218d: mov    rdi,rbx
    0x26f2190: mov    rbx,rax
    0x26f2193: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f2198: mov    QWORD PTR [rsp+0x88],rax
    0x26f21a0: cmp    rbx,rax
    0x26f21a3: mov    QWORD PTR [rsp+0x20],r12
    0x26f21a8: je     26f2a87
    0x26f21ae: mov    QWORD PTR [rsp+0x80],r14
    0x26f21b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26f21c0: mov    esi,0x1
    0x26f21c5: mov    rdi,rbx
    0x26f21c8: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f21cd: mov    rbp,rax
    0x26f21d0: mov    rdi,rbp
    0x26f21d3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f21d8: test   al,al
    0x26f21da: je     26f216e
    0x26f21dc: mov    QWORD PTR [rsp+0x18],rbp
    0x26f21e1: mov    rdi,rbx
    0x26f21e4: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f21e9: mov    rbp,rax
    0x26f21ec: mov    QWORD PTR [rsp+0x78],rbx
    0x26f21f1: mov    rdi,rbx
    0x26f21f4: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f21f9: mov    r15,rax
    0x26f21fc: cmp    rbp,r15
    0x26f21ff: mov    QWORD PTR [rsp+0x28],r15
    0x26f2204: je     26f260d
    0x26f220a: nop    WORD PTR [rax+rax*1+0x0]
    0x26f2210: mov    ebx,DWORD PTR [rbp+0x0]
    0x26f2213: mov    rdi,r12
    0x26f2216: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f221b: mov    rdi,rax
    0x26f221e: mov    esi,ebx
    0x26f2220: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f2225: mov    r14,rax
    0x26f2228: test   r14,r14
    0x26f222b: je     26f2600
    0x26f2231: mov    rdi,r14
    0x26f2234: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f2239: test   al,al
    0x26f223b: jne    26f2600
    0x26f2241: lea    r13,[rsp+0xd0]
    0x26f2249: mov    rdi,r13
    0x26f224c: mov    rsi,r14
    0x26f224f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f2254: xor    esi,esi
    0x26f2256: lea    rbx,[rsp+0x90]
    0x26f225e: mov    rdi,rbx
    0x26f2261: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f2266: mov    rdi,r13
    0x26f2269: mov    rsi,rbx
    0x26f226c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f2271: test   al,al
    0x26f2273: je     26f2600
    0x26f2279: mov    rdi,r14
    0x26f227c: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f2281: mov    ebx,eax
    0x26f2283: test   ebx,ebx
    0x26f2285: mov    eax,0x1
    0x26f228a: cmovle ebx,eax
    0x26f228d: mov    rdi,r14
    0x26f2290: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2295: mov    r13,QWORD PTR [rsp+0x80]
    0x26f229d: mov    rdi,r13
    0x26f22a0: mov    rsi,rax
    0x26f22a3: mov    r15,QWORD PTR [rsp+0x18]
    0x26f22a8: mov    rdx,r15
    0x26f22ab: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f22b0: cmp    eax,ebx
    0x26f22b2: jle    26f2438
    0x26f22b8: lea    r12,[rsp+0x8]
    0x26f22bd: mov    rdi,r12
    0x26f22c0: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f22c5: mov    rdi,r14
    0x26f22c8: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f22cd: test   rax,rax
    0x26f22d0: je     26f24b5
    0x26f22d6: mov    rdi,r14
    0x26f22d9: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f22de: mov    edx,0x2
    0x26f22e3: xor    ecx,ecx
    0x26f22e5: mov    rdi,rax
    0x26f22e8: mov    rsi,QWORD PTR [rsp+0x18]
    0x26f22ed: mov    r8d,ebx
    0x26f22f0: mov    r9,r12
    0x26f22f3: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26f22f8: test   al,al
    0x26f22fa: je     26f24b5
    0x26f2300: mov    rdi,r14
    0x26f2303: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2308: lea    rdi,[rsp+0x48]
    0x26f230d: mov    rsi,rax
    0x26f2310: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f2315: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f231a: mov    r13,rax
    0x26f231d: mov    rax,QWORD PTR [r13+0x0]
    0x26f2321: mov    r12,QWORD PTR [rax+0x68]
    0x26f2325: mov    esi,DWORD PTR [rsp+0x8]
    0x26f2329: mov    edx,DWORD PTR [rsp+0xc]
    0x26f232d: mov    ecx,0x10
    0x26f2332: lea    rbx,[rsp+0x90]
    0x26f233a: mov    rdi,rbx
    0x26f233d: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f2342: xor    ecx,ecx
    0x26f2344: mov    rdi,r13
    0x26f2347: mov    rsi,r14
    0x26f234a: mov    rdx,rbx
    0x26f234d: call   r12
    0x26f2350: mov    rdi,rbx
    0x26f2353: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f2358: mov    r13,QWORD PTR [rsp+0x40]
    0x26f235d: test   r13,r13
    0x26f2360: mov    r12,QWORD PTR [rsp+0x20]
    0x26f2365: je     26f25ea
    0x26f236b: mov    rax,QWORD PTR [r13+0x0]
    0x26f236f: mov    r15,QWORD PTR [rax+0x10]
    0x26f2373: mov    rdi,r12
    0x26f2376: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f237b: mov    DWORD PTR [rsp+0x30],eax
    0x26f237f: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f2384: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f2389: mov    rdi,rax
    0x26f238c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f2391: mov    QWORD PTR [rsp+0x68],rax
    0x26f2396: mov    rdi,r14
    0x26f2399: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f239e: mov    rdi,rax
    0x26f23a1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f23a6: mov    r12,rax
    0x26f23a9: mov    eax,DWORD PTR [rsp+0x48]
    0x26f23ad: mov    QWORD PTR [rsp+0x70],rax
    0x26f23b2: mov    eax,DWORD PTR [rsp+0x4c]
    0x26f23b6: mov    QWORD PTR [rsp+0x60],rax
    0x26f23bb: mov    eax,DWORD PTR [rsp+0x8]
    0x26f23bf: mov    QWORD PTR [rsp+0x58],rax
    0x26f23c4: mov    eax,DWORD PTR [rsp+0xc]
    0x26f23c8: mov    QWORD PTR [rsp+0x50],rax
    0x26f23cd: mov    rdi,r14
    0x26f23d0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f23d5: mov    eax,DWORD PTR [rax]
    0x26f23d7: mov    QWORD PTR [rsp+0xb0],rax
    0x26f23df: mov    rdi,r14
    0x26f23e2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f23e7: mov    ebx,DWORD PTR [rax+0x4]
    0x26f23ea: mov    eax,0x0
    0x26f23ef: mov    rdi,r13
    0x26f23f2: lea    rsi,[rip+0x813e3a]        # 2f06233 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x153>
    0x26f23f9: mov    edx,DWORD PTR [rsp+0x14]
    0x26f23fd: mov    ecx,DWORD PTR [rsp+0x30]
    0x26f2401: mov    r8,QWORD PTR [rsp+0x68]
    0x26f2406: mov    r9,r12
    0x26f2409: mov    r12,QWORD PTR [rsp+0x20]
    0x26f240e: push   rbx
    0x26f240f: push   QWORD PTR [rsp+0xb8]
    0x26f2416: push   QWORD PTR [rsp+0x60]
    0x26f241a: push   QWORD PTR [rsp+0x70]
    0x26f241e: push   QWORD PTR [rsp+0x80]
    0x26f2425: push   QWORD PTR [rsp+0x98]
    0x26f242c: call   r15
    0x26f242f: add    rsp,0x30
    0x26f2433: jmp    26f25ea
    0x26f2438: mov    rdi,r14
    0x26f243b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2440: mov    rdi,r13
    0x26f2443: mov    rsi,rax
    0x26f2446: mov    rdx,r15
    0x26f2449: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f244e: test   eax,eax
    0x26f2450: mov    r15,QWORD PTR [rsp+0x28]
    0x26f2455: jne    26f25ef
    0x26f245b: lea    rdi,[rsp+0x90]
    0x26f2463: call   1f6c940 <GameCore::Unit::Commands::DisperseClan::MakeRequest()@plt>
    0x26f2468: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f246d: mov    rbx,QWORD PTR [rax]
    0x26f2470: xor    ecx,ecx
    0x26f2472: xor    r8d,r8d
    0x26f2475: mov    rdi,rax
    0x26f2478: mov    rsi,r14
    0x26f247b: lea    rdx,[rsp+0x90]
    0x26f2483: call   QWORD PTR [rbx+0x50]
    0x26f2486: test   al,al
    0x26f2488: je     26f24a3
    0x26f248a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f248f: mov    rcx,QWORD PTR [rax]
    0x26f2492: mov    rdi,rax
    0x26f2495: mov    rsi,r14
    0x26f2498: lea    rdx,[rsp+0x90]
    0x26f24a0: call   QWORD PTR [rcx+0x60]
    0x26f24a3: lea    rdi,[rsp+0x90]
    0x26f24ab: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f24b0: jmp    26f25ef
    0x26f24b5: mov    rdi,r14
    0x26f24b8: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f24bd: lea    rdi,[rsp+0x48]
    0x26f24c2: mov    rsi,rax
    0x26f24c5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f24ca: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f24cf: mov    r13,rax
    0x26f24d2: mov    rax,QWORD PTR [r13+0x0]
    0x26f24d6: mov    r12,QWORD PTR [rax+0x68]
    0x26f24da: mov    rax,QWORD PTR [rsp+0x18]
    0x26f24df: mov    esi,DWORD PTR [rax]
    0x26f24e1: mov    edx,DWORD PTR [rax+0x4]
    0x26f24e4: mov    ecx,0x10
    0x26f24e9: lea    rbx,[rsp+0x90]
    0x26f24f1: mov    rdi,rbx
    0x26f24f4: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f24f9: xor    ecx,ecx
    0x26f24fb: mov    rdi,r13
    0x26f24fe: mov    rsi,r14
    0x26f2501: mov    rdx,rbx
    0x26f2504: call   r12
    0x26f2507: mov    rdi,rbx
    0x26f250a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f250f: mov    r13,QWORD PTR [rsp+0x40]
    0x26f2514: test   r13,r13
    0x26f2517: mov    r12,QWORD PTR [rsp+0x20]
    0x26f251c: je     26f25ea
    0x26f2522: mov    rax,QWORD PTR [r13+0x0]
    0x26f2526: mov    r15,QWORD PTR [rax+0x10]
    0x26f252a: mov    rdi,r12
    0x26f252d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f2532: mov    DWORD PTR [rsp+0x30],eax
    0x26f2536: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f253b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f2540: mov    rdi,rax
    0x26f2543: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f2548: mov    QWORD PTR [rsp+0x68],rax
    0x26f254d: mov    rdi,r14
    0x26f2550: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f2555: mov    rdi,rax
    0x26f2558: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f255d: mov    r12,rax
    0x26f2560: mov    eax,DWORD PTR [rsp+0x48]
    0x26f2564: mov    QWORD PTR [rsp+0x70],rax
    0x26f2569: mov    eax,DWORD PTR [rsp+0x4c]
    0x26f256d: mov    QWORD PTR [rsp+0x60],rax
    0x26f2572: mov    eax,DWORD PTR [rsp+0x8]
    0x26f2576: mov    QWORD PTR [rsp+0x58],rax
    0x26f257b: mov    eax,DWORD PTR [rsp+0xc]
    0x26f257f: mov    QWORD PTR [rsp+0x50],rax
    0x26f2584: mov    rdi,r14
    0x26f2587: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f258c: mov    eax,DWORD PTR [rax]
    0x26f258e: mov    QWORD PTR [rsp+0xb0],rax
    0x26f2596: mov    rdi,r14
    0x26f2599: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f259e: mov    ebx,DWORD PTR [rax+0x4]
    0x26f25a1: mov    eax,0x0
    0x26f25a6: mov    rdi,r13
    0x26f25a9: lea    rsi,[rip+0x813cca]        # 2f0627a <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x19a>
    0x26f25b0: mov    edx,DWORD PTR [rsp+0x14]
    0x26f25b4: mov    ecx,DWORD PTR [rsp+0x30]
    0x26f25b8: mov    r8,QWORD PTR [rsp+0x68]
    0x26f25bd: mov    r9,r12
    0x26f25c0: mov    r12,QWORD PTR [rsp+0x20]
    0x26f25c5: push   rbx
    0x26f25c6: push   QWORD PTR [rsp+0xb8]
    0x26f25cd: push   QWORD PTR [rsp+0x60]
    0x26f25d1: push   QWORD PTR [rsp+0x70]
    0x26f25d5: push   QWORD PTR [rsp+0x80]
    0x26f25dc: push   QWORD PTR [rsp+0x98]
    0x26f25e3: call   r15
    0x26f25e6: add    rsp,0x30
    0x26f25ea: mov    r15,QWORD PTR [rsp+0x28]
    0x26f25ef: mov    esi,0x1
    0x26f25f4: mov    rdi,r14
    0x26f25f7: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f25fc: nop    DWORD PTR [rax+0x0]
    0x26f2600: add    rbp,0x4
    0x26f2604: cmp    r15,rbp
    0x26f2607: jne    26f2210
    0x26f260d: mov    rbx,QWORD PTR [rsp+0x78]
    0x26f2612: mov    rdi,rbx
    0x26f2615: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f261a: mov    r15,rax
    0x26f261d: mov    rdi,rbx
    0x26f2620: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f2625: mov    r13,rax
    0x26f2628: cmp    r15,r13
    0x26f262b: lea    r14,[rsp+0x90]
    0x26f2633: mov    QWORD PTR [rsp+0x28],r13
    0x26f2638: je     26f2a6d
    0x26f263e: xchg   ax,ax
    0x26f2640: mov    ebx,DWORD PTR [r15]
    0x26f2643: mov    rdi,r12
    0x26f2646: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f264b: mov    rdi,rax
    0x26f264e: mov    esi,ebx
    0x26f2650: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f2655: mov    rbx,rax
    0x26f2658: test   rbx,rbx
    0x26f265b: je     26f2a60
    0x26f2661: mov    rdi,rbx
    0x26f2664: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f2669: test   al,al
    0x26f266b: jne    26f2a60
    0x26f2671: lea    rbp,[rsp+0xc8]
    0x26f2679: mov    rdi,rbp
    0x26f267c: mov    rsi,rbx
    0x26f267f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f2684: xor    esi,esi
    0x26f2686: mov    rdi,r14
    0x26f2689: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f268e: mov    rdi,rbp
    0x26f2691: mov    rsi,r14
    0x26f2694: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f2699: test   al,al
    0x26f269b: je     26f2a60
    0x26f26a1: mov    rdi,rbx
    0x26f26a4: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26f26a9: mov    rbp,rax
    0x26f26ac: test   rbp,rbp
    0x26f26af: je     26f28b8
    0x26f26b5: lea    r13,[rsp+0x8]
    0x26f26ba: mov    rdi,r13
    0x26f26bd: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f26c2: mov    rdi,rbp
    0x26f26c5: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x26f26ca: mov    rbp,rax
    0x26f26cd: mov    rdi,rbp
    0x26f26d0: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26f26d5: mov    r14,rax
    0x26f26d8: mov    rdi,rbp
    0x26f26db: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26f26e0: mov    rbp,rax
    0x26f26e3: cmp    r14,rbp
    0x26f26e6: je     26f2a3d
    0x26f26ec: xor    r12d,r12d
    0x26f26ef: nop
    0x26f26f0: lea    rdi,[r14+0x10]
    0x26f26f4: mov    rsi,QWORD PTR [rsp+0x18]
    0x26f26f9: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f26fe: test   al,al
    0x26f2700: je     26f2760
    0x26f2702: cmp    DWORD PTR [r14+0x18],0x0
    0x26f2707: jle    26f2760
    0x26f2709: xor    r13d,r13d
    0x26f270c: nop    DWORD PTR [rax+0x0]
    0x26f2710: lea    rdi,[rsp+0x8]
    0x26f2715: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f271a: test   al,al
    0x26f271c: je     26f2725
    0x26f271e: cmp    DWORD PTR [r14+r13*4+0x4c],r12d
    0x26f2723: jge    26f274d
    0x26f2725: mov    r12d,DWORD PTR [r14+r13*4+0x4c]
    0x26f272a: mov    rax,QWORD PTR [r14+r13*8+0x1c]
    0x26f272f: mov    QWORD PTR [rsp+0x8],rax
    0x26f2734: mov    rdi,rbx
    0x26f2737: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f273c: lea    rdi,[rsp+0x8]
    0x26f2741: mov    rsi,rax
    0x26f2744: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f2749: test   al,al
    0x26f274b: jne    26f275c
    0x26f274d: add    r13,0x1
    0x26f2751: movsxd rax,DWORD PTR [r14+0x18]
    0x26f2755: cmp    r13,rax
    0x26f2758: jl     26f2710
    0x26f275a: jmp    26f2760
    0x26f275c: xor    r12d,r12d
    0x26f275f: nop
    0x26f2760: add    r14,0xd0
    0x26f2767: cmp    r14,rbp
    0x26f276a: jne    26f26f0
    0x26f276c: lea    rdi,[rsp+0x8]
    0x26f2771: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f2776: test   r12d,r12d
    0x26f2779: mov    r12,QWORD PTR [rsp+0x20]
    0x26f277e: je     26f2a45
    0x26f2784: test   al,al
    0x26f2786: je     26f2a45
    0x26f278c: mov    esi,0x1
    0x26f2791: mov    rdi,rbx
    0x26f2794: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f2799: mov    rdi,rbx
    0x26f279c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f27a1: lea    rdi,[rsp+0x48]
    0x26f27a6: mov    rsi,rax
    0x26f27a9: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f27ae: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f27b3: mov    r13,rax
    0x26f27b6: mov    rax,QWORD PTR [r13+0x0]
    0x26f27ba: mov    r14,QWORD PTR [rax+0x68]
    0x26f27be: mov    esi,DWORD PTR [rsp+0x8]
    0x26f27c2: mov    edx,DWORD PTR [rsp+0xc]
    0x26f27c6: xor    ecx,ecx
    0x26f27c8: lea    rbp,[rsp+0x90]
    0x26f27d0: mov    rdi,rbp
    0x26f27d3: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f27d8: xor    ecx,ecx
    0x26f27da: mov    rdi,r13
    0x26f27dd: mov    rsi,rbx
    0x26f27e0: mov    rdx,rbp
    0x26f27e3: call   r14
    0x26f27e6: mov    rdi,rbp
    0x26f27e9: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f27ee: mov    r13,QWORD PTR [rsp+0x40]
    0x26f27f3: test   r13,r13
    0x26f27f6: je     26f2a45
    0x26f27fc: mov    rax,QWORD PTR [r13+0x0]
    0x26f2800: mov    rax,QWORD PTR [rax+0x10]
    0x26f2804: mov    QWORD PTR [rsp+0x30],rax
    0x26f2809: mov    rdi,r12
    0x26f280c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f2811: mov    DWORD PTR [rsp+0x70],eax
    0x26f2815: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f281a: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f281f: mov    rdi,rax
    0x26f2822: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f2827: mov    QWORD PTR [rsp+0x60],rax
    0x26f282c: mov    rdi,rbx
    0x26f282f: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f2834: mov    rdi,rax
    0x26f2837: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f283c: mov    r14,rax
    0x26f283f: mov    eax,DWORD PTR [rsp+0x48]
    0x26f2843: mov    QWORD PTR [rsp+0x68],rax
    0x26f2848: mov    eax,DWORD PTR [rsp+0x4c]
    0x26f284c: mov    QWORD PTR [rsp+0x58],rax
    0x26f2851: mov    eax,DWORD PTR [rsp+0x8]
    0x26f2855: mov    QWORD PTR [rsp+0x50],rax
    0x26f285a: mov    r12d,DWORD PTR [rsp+0xc]
    0x26f285f: mov    rdi,rbx
    0x26f2862: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2867: mov    ebp,DWORD PTR [rax]
    0x26f2869: mov    rdi,rbx
    0x26f286c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2871: mov    ebx,DWORD PTR [rax+0x4]
    0x26f2874: mov    eax,0x0
    0x26f2879: mov    rdi,r13
    0x26f287c: lea    rsi,[rip+0x813a45]        # 2f062c8 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x1e8>
    0x26f2883: mov    edx,DWORD PTR [rsp+0x14]
    0x26f2887: mov    ecx,DWORD PTR [rsp+0x70]
    0x26f288b: mov    r8,QWORD PTR [rsp+0x60]
    0x26f2890: mov    r9,r14
    0x26f2893: push   rbx
    0x26f2894: push   rbp
    0x26f2895: push   r12
    0x26f2897: mov    r12,QWORD PTR [rsp+0x38]
    0x26f289c: push   QWORD PTR [rsp+0x68]
    0x26f28a0: push   QWORD PTR [rsp+0x78]
    0x26f28a4: push   QWORD PTR [rsp+0x90]
    0x26f28ab: call   QWORD PTR [rsp+0x60]
    0x26f28af: add    rsp,0x30
    0x26f28b3: jmp    26f2a45
    0x26f28b8: mov    rdi,rbx
    0x26f28bb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f28c0: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f28c8: mov    rsi,rax
    0x26f28cb: mov    rdx,QWORD PTR [rsp+0x18]
    0x26f28d0: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f28d5: mov    ebp,eax
    0x26f28d7: mov    rdi,rbx
    0x26f28da: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f28df: cmp    ebp,0x2
    0x26f28e2: jl     26f28e8
    0x26f28e4: test   eax,eax
    0x26f28e6: je     26f2908
    0x26f28e8: mov    rdi,rbx
    0x26f28eb: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f28f0: test   eax,eax
    0x26f28f2: jle    26f2a60
    0x26f28f8: mov    rdi,rbx
    0x26f28fb: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f2900: cmp    ebp,eax
    0x26f2902: jle    26f2a60
    0x26f2908: mov    esi,0x1
    0x26f290d: mov    rdi,rbx
    0x26f2910: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f2915: mov    rdi,rbx
    0x26f2918: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f291d: lea    rdi,[rsp+0x8]
    0x26f2922: mov    rsi,rax
    0x26f2925: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f292a: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f292f: mov    rbp,rax
    0x26f2932: mov    rax,QWORD PTR [rbp+0x0]
    0x26f2936: mov    r13,r14
    0x26f2939: mov    r14,QWORD PTR [rax+0x68]
    0x26f293d: mov    rax,QWORD PTR [rsp+0x18]
    0x26f2942: mov    esi,DWORD PTR [rax]
    0x26f2944: mov    edx,DWORD PTR [rax+0x4]
    0x26f2947: xor    ecx,ecx
    0x26f2949: mov    rdi,r13
    0x26f294c: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f2951: xor    ecx,ecx
    0x26f2953: mov    rdi,rbp
    0x26f2956: mov    rsi,rbx
    0x26f2959: mov    rdx,r13
    0x26f295c: call   r14
    0x26f295f: mov    rdi,r13
    0x26f2962: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f2967: mov    rbp,QWORD PTR [rsp+0x40]
    0x26f296c: test   rbp,rbp
    0x26f296f: mov    r14,r13
    0x26f2972: je     26f2a4d
    0x26f2978: mov    rax,QWORD PTR [rbp+0x0]
    0x26f297c: mov    rax,QWORD PTR [rax+0x10]
    0x26f2980: mov    QWORD PTR [rsp+0x30],rax
    0x26f2985: mov    rdi,r12
    0x26f2988: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f298d: mov    DWORD PTR [rsp+0x70],eax
    0x26f2991: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f2996: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f299b: mov    rdi,rax
    0x26f299e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f29a3: mov    QWORD PTR [rsp+0x60],rax
    0x26f29a8: mov    rdi,rbx
    0x26f29ab: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f29b0: mov    rdi,rax
    0x26f29b3: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f29b8: mov    r14,rax
    0x26f29bb: mov    eax,DWORD PTR [rsp+0x8]
    0x26f29bf: mov    QWORD PTR [rsp+0x68],rax
    0x26f29c4: mov    eax,DWORD PTR [rsp+0xc]
    0x26f29c8: mov    QWORD PTR [rsp+0x58],rax
    0x26f29cd: mov    rax,QWORD PTR [rsp+0x18]
    0x26f29d2: mov    ecx,DWORD PTR [rax]
    0x26f29d4: mov    QWORD PTR [rsp+0x50],rcx
    0x26f29d9: mov    r12d,DWORD PTR [rax+0x4]
    0x26f29dd: mov    rdi,rbx
    0x26f29e0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f29e5: mov    r13d,DWORD PTR [rax]
    0x26f29e8: mov    rdi,rbx
    0x26f29eb: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f29f0: mov    ebx,DWORD PTR [rax+0x4]
    0x26f29f3: mov    eax,0x0
    0x26f29f8: mov    rdi,rbp
    0x26f29fb: lea    rsi,[rip+0x8138c6]        # 2f062c8 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x1e8>
    0x26f2a02: mov    edx,DWORD PTR [rsp+0x14]
    0x26f2a06: mov    ecx,DWORD PTR [rsp+0x70]
    0x26f2a0a: mov    r8,QWORD PTR [rsp+0x60]
    0x26f2a0f: mov    r9,r14
    0x26f2a12: lea    r14,[rsp+0x90]
    0x26f2a1a: push   rbx
    0x26f2a1b: push   r13
    0x26f2a1d: push   r12
    0x26f2a1f: mov    r12,QWORD PTR [rsp+0x38]
    0x26f2a24: push   QWORD PTR [rsp+0x68]
    0x26f2a28: push   QWORD PTR [rsp+0x78]
    0x26f2a2c: push   QWORD PTR [rsp+0x90]
    0x26f2a33: call   QWORD PTR [rsp+0x60]
    0x26f2a37: add    rsp,0x30
    0x26f2a3b: jmp    26f2a4d
    0x26f2a3d: mov    rdi,r13
    0x26f2a40: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f2a45: lea    r14,[rsp+0x90]
    0x26f2a4d: mov    r13,QWORD PTR [rsp+0x28]
    0x26f2a52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f2a60: add    r15,0x4
    0x26f2a64: cmp    r15,r13
    0x26f2a67: jne    26f2640
    0x26f2a6d: mov    rbx,QWORD PTR [rsp+0x78]
    0x26f2a72: add    rbx,0x118
    0x26f2a79: cmp    rbx,QWORD PTR [rsp+0x88]
    0x26f2a81: jne    26f21c0
    0x26f2a87: mov    rbp,QWORD PTR [rsp+0x38]
    0x26f2a8c: mov    rdi,rbp
    0x26f2a8f: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f2a94: mov    rbx,rax
    0x26f2a97: mov    rdi,rbp
    0x26f2a9a: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f2a9f: mov    r14,rax
    0x26f2aa2: cmp    rbx,r14
    0x26f2aa5: je     26f2ccd
    0x26f2aab: mov    QWORD PTR [rsp+0x28],r14
    0x26f2ab0: mov    esi,0x1
    0x26f2ab5: mov    rdi,rbx
    0x26f2ab8: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f2abd: mov    rbp,rax
    0x26f2ac0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f2ac5: mov    rcx,QWORD PTR [rax]
    0x26f2ac8: mov    rdi,rax
    0x26f2acb: mov    QWORD PTR [rsp+0x80],rbp
    0x26f2ad3: mov    rsi,rbp
    0x26f2ad6: call   QWORD PTR [rcx+0x78]
    0x26f2ad9: mov    rdi,rax
    0x26f2adc: call   1fb95c8 <GameCore::Map::Plot::Instance::GetUnitCount() const@plt>
    0x26f2ae1: test   eax,eax
    0x26f2ae3: jle    26f2cbd
    0x26f2ae9: mov    rdi,rbx
    0x26f2aec: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f2af1: mov    r15,rax
    0x26f2af4: mov    rdi,rbx
    0x26f2af7: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f2afc: mov    r13,rax
    0x26f2aff: cmp    r15,r13
    0x26f2b02: je     26f2cbd
    0x26f2b08: mov    QWORD PTR [rsp+0x18],r13
    0x26f2b0d: nop    DWORD PTR [rax]
    0x26f2b10: mov    ebp,DWORD PTR [r15]
    0x26f2b13: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f2b18: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f2b1d: mov    rdi,rax
    0x26f2b20: mov    esi,ebp
    0x26f2b22: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f2b27: mov    rbp,rax
    0x26f2b2a: test   rbp,rbp
    0x26f2b2d: je     26f2cb0
    0x26f2b33: mov    rdi,rbp
    0x26f2b36: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f2b3b: test   al,al
    0x26f2b3d: jne    26f2cb0
    0x26f2b43: mov    rdi,rbp
    0x26f2b46: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f2b4b: test   al,al
    0x26f2b4d: je     26f2cb0
    0x26f2b53: mov    rdi,rbp
    0x26f2b56: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f2b5b: test   eax,eax
    0x26f2b5d: jle    26f2cb0
    0x26f2b63: mov    r12,rbx
    0x26f2b66: lea    rbx,[rsp+0xc0]
    0x26f2b6e: mov    rdi,rbx
    0x26f2b71: mov    rsi,rbp
    0x26f2b74: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f2b79: xor    esi,esi
    0x26f2b7b: mov    r13,r14
    0x26f2b7e: lea    r14,[rsp+0x90]
    0x26f2b86: mov    rdi,r14
    0x26f2b89: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f2b8e: mov    rdi,rbx
    0x26f2b91: mov    rbx,r12
    0x26f2b94: mov    rsi,r14
    0x26f2b97: mov    r14,r13
    0x26f2b9a: mov    r13,QWORD PTR [rsp+0x18]
    0x26f2b9f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f2ba4: test   al,al
    0x26f2ba6: je     26f2cb0
    0x26f2bac: lea    r14,[rsp+0x90]
    0x26f2bb4: mov    rdi,r14
    0x26f2bb7: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f2bbc: mov    rdi,QWORD PTR [rsp+0x80]
    0x26f2bc4: mov    rsi,r14
    0x26f2bc7: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f2bcc: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f2bd1: mov    r8,QWORD PTR [rax]
    0x26f2bd4: xor    ecx,ecx
    0x26f2bd6: mov    rdi,rax
    0x26f2bd9: mov    rsi,rbp
    0x26f2bdc: lea    rdx,[rsp+0x90]
    0x26f2be4: call   QWORD PTR [r8+0x68]
    0x26f2be8: mov    rdi,rbp
    0x26f2beb: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f2bf0: mov    esi,0x1
    0x26f2bf5: mov    rdi,rbp
    0x26f2bf8: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f2bfd: cmp    QWORD PTR [rsp+0x40],0x0
    0x26f2c03: je     26f2c94
    0x26f2c09: mov    rax,QWORD PTR [rsp+0x40]
    0x26f2c0e: mov    rax,QWORD PTR [rax]
    0x26f2c11: mov    r12,QWORD PTR [rax+0x10]
    0x26f2c15: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f2c1a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f2c1f: mov    DWORD PTR [rsp+0x78],eax
    0x26f2c23: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f2c28: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f2c2d: mov    rdi,rax
    0x26f2c30: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f2c35: mov    QWORD PTR [rsp+0x88],rax
    0x26f2c3d: mov    rdi,rbp
    0x26f2c40: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f2c45: mov    rdi,rax
    0x26f2c48: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f2c4d: mov    r14,rax
    0x26f2c50: mov    rdi,rbp
    0x26f2c53: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2c58: mov    r13d,DWORD PTR [rax]
    0x26f2c5b: mov    rdi,rbp
    0x26f2c5e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2c63: mov    ebp,DWORD PTR [rax+0x4]
    0x26f2c66: mov    eax,0x0
    0x26f2c6b: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f2c70: lea    rsi,[rip+0x81369e]        # 2f06315 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x235>
    0x26f2c77: mov    edx,DWORD PTR [rsp+0x14]
    0x26f2c7b: mov    ecx,DWORD PTR [rsp+0x78]
    0x26f2c7f: mov    r8,QWORD PTR [rsp+0x88]
    0x26f2c87: mov    r9,r14
    0x26f2c8a: push   rbp
    0x26f2c8b: push   r13
    0x26f2c8d: call   r12
    0x26f2c90: add    rsp,0x10
    0x26f2c94: lea    rdi,[rsp+0x90]
    0x26f2c9c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f2ca1: mov    r14,QWORD PTR [rsp+0x28]
    0x26f2ca6: mov    r13,QWORD PTR [rsp+0x18]
    0x26f2cab: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f2cb0: add    r15,0x4
    0x26f2cb4: cmp    r13,r15
    0x26f2cb7: jne    26f2b10
    0x26f2cbd: add    rbx,0x118
    0x26f2cc4: cmp    rbx,r14
    0x26f2cc7: jne    26f2ab0
    0x26f2ccd: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f2cd2: mov    rdi,rbx
    0x26f2cd5: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f2cda: mov    rbp,rax
    0x26f2cdd: mov    rdi,rbx
    0x26f2ce0: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f2ce5: mov    QWORD PTR [rsp+0x30],rax
    0x26f2cea: cmp    rbp,rax
    0x26f2ced: je     26f216e
    0x26f2cf3: lea    r14,[rsp+0xb8]
    0x26f2cfb: lea    rbx,[rsp+0x90]
    0x26f2d03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f2d10: mov    esi,0x1
    0x26f2d15: mov    rdi,rbp
    0x26f2d18: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f2d1d: mov    QWORD PTR [rsp+0x18],rax
    0x26f2d22: mov    rdi,rbp
    0x26f2d25: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f2d2a: mov    r15,rax
    0x26f2d2d: mov    QWORD PTR [rsp+0x80],rbp
    0x26f2d35: mov    rdi,rbp
    0x26f2d38: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f2d3d: mov    r12,rax
    0x26f2d40: cmp    r15,r12
    0x26f2d43: je     26f2ecd
    0x26f2d49: nop    DWORD PTR [rax+0x0]
    0x26f2d50: mov    ebp,DWORD PTR [r15]
    0x26f2d53: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f2d58: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f2d5d: mov    rdi,rax
    0x26f2d60: mov    esi,ebp
    0x26f2d62: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f2d67: mov    r13,rax
    0x26f2d6a: test   r13,r13
    0x26f2d6d: je     26f2ec0
    0x26f2d73: mov    rdi,r13
    0x26f2d76: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f2d7b: test   al,al
    0x26f2d7d: jne    26f2ec0
    0x26f2d83: mov    rdi,r13
    0x26f2d86: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f2d8b: test   al,al
    0x26f2d8d: je     26f2ec0
    0x26f2d93: mov    rdi,r14
    0x26f2d96: mov    rsi,r13
    0x26f2d99: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f2d9e: xor    esi,esi
    0x26f2da0: mov    rdi,rbx
    0x26f2da3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f2da8: mov    rdi,r14
    0x26f2dab: mov    rsi,rbx
    0x26f2dae: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f2db3: test   al,al
    0x26f2db5: je     26f2ec0
    0x26f2dbb: mov    esi,0x1
    0x26f2dc0: mov    rdi,r13
    0x26f2dc3: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f2dc8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f2dcd: mov    rbp,rax
    0x26f2dd0: mov    rax,QWORD PTR [rbp+0x0]
    0x26f2dd4: mov    r14,QWORD PTR [rax+0x68]
    0x26f2dd8: mov    rax,QWORD PTR [rsp+0x18]
    0x26f2ddd: mov    esi,DWORD PTR [rax]
    0x26f2ddf: mov    edx,DWORD PTR [rax+0x4]
    0x26f2de2: mov    ecx,0x10
    0x26f2de7: mov    rdi,rbx
    0x26f2dea: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f2def: xor    ecx,ecx
    0x26f2df1: mov    rdi,rbp
    0x26f2df4: mov    rsi,r13
    0x26f2df7: mov    rdx,rbx
    0x26f2dfa: call   r14
    0x26f2dfd: mov    rdi,rbx
    0x26f2e00: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f2e05: mov    rax,QWORD PTR [rsp+0x40]
    0x26f2e0a: test   rax,rax
    0x26f2e0d: je     26f2e9b
    0x26f2e13: mov    rax,QWORD PTR [rax]
    0x26f2e16: mov    r14,QWORD PTR [rax+0x10]
    0x26f2e1a: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f2e1f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f2e24: mov    DWORD PTR [rsp+0x28],eax
    0x26f2e28: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f2e2d: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f2e32: mov    rdi,rax
    0x26f2e35: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f2e3a: mov    QWORD PTR [rsp+0x78],rax
    0x26f2e3f: mov    rdi,r13
    0x26f2e42: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f2e47: mov    rdi,rax
    0x26f2e4a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f2e4f: mov    QWORD PTR [rsp+0x88],rax
    0x26f2e57: mov    rdi,r13
    0x26f2e5a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2e5f: mov    ebx,DWORD PTR [rax]
    0x26f2e61: mov    rdi,r13
    0x26f2e64: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f2e69: mov    ebp,DWORD PTR [rax+0x4]
    0x26f2e6c: mov    eax,0x0
    0x26f2e71: mov    rdi,QWORD PTR [rsp+0x40]
    0x26f2e76: lea    rsi,[rip+0x8134cd]        # 2f0634a <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x26a>
    0x26f2e7d: mov    edx,DWORD PTR [rsp+0x14]
    0x26f2e81: mov    ecx,DWORD PTR [rsp+0x28]
    0x26f2e85: mov    r8,QWORD PTR [rsp+0x78]
    0x26f2e8a: mov    r9,QWORD PTR [rsp+0x88]
    0x26f2e92: push   rbp
    0x26f2e93: push   rbx
    0x26f2e94: call   r14
    0x26f2e97: add    rsp,0x10
    0x26f2e9b: mov    rdi,r13
    0x26f2e9e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f2ea3: lea    r14,[rsp+0xb8]
    0x26f2eab: lea    rbx,[rsp+0x90]
    0x26f2eb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f2ec0: add    r15,0x4
    0x26f2ec4: cmp    r12,r15
    0x26f2ec7: jne    26f2d50
    0x26f2ecd: mov    rbp,QWORD PTR [rsp+0x80]
    0x26f2ed5: add    rbp,0x118
    0x26f2edc: cmp    rbp,QWORD PTR [rsp+0x30]
    0x26f2ee1: jne    26f2d10
    0x26f2ee7: jmp    26f216e
    0x26f2eec: mov    rbx,rax
    0x26f2eef: jmp    26f2f1a
    0x26f2ef1: mov    rbx,rax
    0x26f2ef4: jmp    26f2f1a
    0x26f2ef6: mov    rbx,rax
    0x26f2ef9: jmp    26f2f1a
    0x26f2efb: mov    rbx,rax
    0x26f2efe: jmp    26f2f1a
    0x26f2f00: mov    rbx,rax
    0x26f2f03: jmp    26f2f1a
    0x26f2f05: mov    rbx,rax
    0x26f2f08: lea    rdi,[rsp+0x90]
    0x26f2f10: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f2f15: jmp    26f2f27
    0x26f2f17: mov    rbx,rax
    0x26f2f1a: lea    rdi,[rsp+0x90]
    0x26f2f22: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f2f27: mov    rdi,rbx
    0x26f2f2a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f2110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAttackUnits
// XP2 pending 0x26f11b0
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationAttackUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f11b0: push   rbp
    0x26f11b1: push   r15
    0x26f11b3: push   r14
    0x26f11b5: push   r12
    0x26f11b7: push   rbx
    0x26f11b8: sub    rsp,0x20
    0x26f11bc: mov    r14,rdx
    0x26f11bf: mov    r15,rsi
    0x26f11c2: mov    r12,rdi
    0x26f11c5: mov    rdi,r14
    0x26f11c8: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f11cd: mov    rbx,rax
    0x26f11d0: test   rbx,rbx
    0x26f11d3: je     26f12a7
    0x26f11d9: mov    rdi,rbx
    0x26f11dc: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f11e1: mov    ebp,0x1
    0x26f11e6: test   al,al
    0x26f11e8: jne    26f12ac
    0x26f11ee: mov    BYTE PTR [r12+0x50],0x0
    0x26f11f4: mov    rdi,rbx
    0x26f11f7: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f11fc: mov    rbp,rax
    0x26f11ff: mov    rdi,rbx
    0x26f1202: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f1207: mov    rbx,rax
    0x26f120a: cmp    rbp,rbx
    0x26f120d: je     26f122e
    0x26f120f: nop
    0x26f1210: mov    rdi,rbp
    0x26f1213: call   1f5c010 <GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const@plt>
    0x26f1218: test   al,al
    0x26f121a: je     26f1222
    0x26f121c: mov    BYTE PTR [r12+0x50],0x1
    0x26f1222: add    rbp,0x118
    0x26f1229: cmp    rbx,rbp
    0x26f122c: jne    26f1210
    0x26f122e: lea    rdi,[rsp+0x8]
    0x26f1233: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f1238: mov    rdi,r15
    0x26f123b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26f1240: mov    rbx,rax
    0x26f1243: mov    rdi,r14
    0x26f1246: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f124b: lea    rdx,[rsp+0x8]
    0x26f1250: mov    rdi,rbx
    0x26f1253: mov    esi,eax
    0x26f1255: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26f125a: lea    rbx,[r12+0x30]
    0x26f125f: mov    rdi,rbx
    0x26f1262: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1267: test   rax,rax
    0x26f126a: je     26f12bb
    0x26f126c: mov    rdi,rbx
    0x26f126f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1274: cmp    BYTE PTR [rax],0x1
    0x26f1277: mov    ebp,0x2
    0x26f127c: sbb    ebp,0x0
    0x26f127f: cmp    BYTE PTR [r12+0x50],0x0
    0x26f1285: je     26f129b
    0x26f1287: lea    rdi,[rsp+0x8]
    0x26f128c: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f1291: test   eax,eax
    0x26f1293: mov    eax,0x3
    0x26f1298: cmove  ebp,eax
    0x26f129b: lea    rdi,[rsp+0x8]
    0x26f12a0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f12a5: jmp    26f12ac
    0x26f12a7: mov    ebp,0x3
    0x26f12ac: mov    eax,ebp
    0x26f12ae: add    rsp,0x20
    0x26f12b2: pop    rbx
    0x26f12b3: pop    r12
    0x26f12b5: pop    r14
    0x26f12b7: pop    r15
    0x26f12b9: pop    rbp
    0x26f12ba: ret
    0x26f12bb: mov    ebp,0x1
    0x26f12c0: cmp    BYTE PTR [r12+0x50],0x0
    0x26f12c6: jne    26f1287
    0x26f12c8: jmp    26f129b
    0x26f12ca: jmp    26f12cc
    0x26f12cc: mov    rbx,rax
    0x26f12cf: lea    rdi,[rsp+0x8]
    0x26f12d4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f12d9: mov    rdi,rbx
    0x26f12dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f11b0";
}
// XP2 pending 0x26f12f0
const char * GameCore::AI::BehaviorTree::OperationAttackUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f12f0: mov    rdi,rcx
    0x26f12f3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f12f0";
}
// XP2 pending 0x26f1300
void GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f1300: push   rbp
    0x26f1301: push   r15
    0x26f1303: push   r14
    0x26f1305: push   r13
    0x26f1307: push   r12
    0x26f1309: push   rbx
    0x26f130a: sub    rsp,0x198
    0x26f1311: mov    r14,rcx
    0x26f1314: mov    rbx,rsi
    0x26f1317: mov    r15,rdi
    0x26f131a: lea    rbp,[r15+0x20]
    0x26f131e: mov    rdi,rbp
    0x26f1321: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1326: test   rax,rax
    0x26f1329: je     26f133c
    0x26f132b: mov    rdi,rbp
    0x26f132e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1333: cmp    BYTE PTR [rax],0x0
    0x26f1336: setne  r13b
    0x26f133a: jmp    26f133f
    0x26f133c: xor    r13d,r13d
    0x26f133f: mov    rdi,rbx
    0x26f1342: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f1347: mov    rbp,rax
    0x26f134a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f134f: mov    QWORD PTR [rsp+0x38],rax
    0x26f1354: mov    rdi,rbp
    0x26f1357: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26f135c: mov    r12d,eax
    0x26f135f: mov    rdi,r14
    0x26f1362: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f1367: test   al,al
    0x26f1369: jne    26f1c02
    0x26f136f: mov    rdi,rbp
    0x26f1372: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f1377: lea    rbx,[rsp+0x98]
    0x26f137f: mov    rdi,rbx
    0x26f1382: mov    rsi,rax
    0x26f1385: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f138a: mov    rdi,rbx
    0x26f138d: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f1392: test   al,al
    0x26f1394: je     26f140b
    0x26f1396: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f139b: mov    rax,QWORD PTR [rdi]
    0x26f139e: lea    rsi,[rsp+0x98]
    0x26f13a6: call   QWORD PTR [rax+0x78]
    0x26f13a9: test   rax,rax
    0x26f13ac: je     26f140b
    0x26f13ae: mov    rdi,QWORD PTR [rsp+0x38]
    0x26f13b3: mov    rax,QWORD PTR [rdi]
    0x26f13b6: lea    rsi,[rsp+0x98]
    0x26f13be: call   QWORD PTR [rax+0x78]
    0x26f13c1: mov    rcx,QWORD PTR [rax]
    0x26f13c4: mov    rdi,rax
    0x26f13c7: call   QWORD PTR [rcx+0x38]
    0x26f13ca: lea    rbx,[rsp+0xb0]
    0x26f13d2: mov    rdi,rbx
    0x26f13d5: mov    rsi,rax
    0x26f13d8: call   1f92670 <GameCore::Map::Plot::CityAttributes::CityAttributes(GameCore::Map::Plot::CityAttributes const&)@plt>
    0x26f13dd: mov    rdi,rbx
    0x26f13e0: call   1efa070 <GameCore::Map::Plot::CityAttributes::IsCity() const@plt>
    0x26f13e5: test   al,al
    0x26f13e7: je     26f140b
    0x26f13e9: lea    rdi,[rsp+0xb0]
    0x26f13f1: call   1ebcee0 <GameCore::Map::Plot::CityAttributes::GetPlayer() const@plt>
    0x26f13f6: mov    ebx,eax
    0x26f13f8: mov    rdi,r14
    0x26f13fb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1400: cmp    ebx,eax
    0x26f1402: sete   al
    0x26f1405: mov    DWORD PTR [rsp+0xc],eax
    0x26f1409: jmp    26f1413
    0x26f140b: mov    DWORD PTR [rsp+0xc],0x0
    0x26f1413: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f1418: mov    rcx,QWORD PTR [rax]
    0x26f141b: mov    esi,0x52137a3f
    0x26f1420: mov    rdi,rax
    0x26f1423: call   QWORD PTR [rcx+0x48]
    0x26f1426: mov    QWORD PTR [rsp+0x10],rax
    0x26f142b: mov    rdi,rbp
    0x26f142e: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f1433: mov    rbx,rax
    0x26f1436: mov    rdi,rbp
    0x26f1439: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f143e: cmp    rbx,rax
    0x26f1441: je     26f1c02
    0x26f1447: lea    rcx,[r15+0x10]
    0x26f144b: mov    QWORD PTR [rsp+0x90],rcx
    0x26f1453: lea    rcx,[r15+0x40]
    0x26f1457: mov    QWORD PTR [rsp+0x88],rcx
    0x26f145f: mov    DWORD PTR [rsp+0x50],r13d
    0x26f1464: mov    QWORD PTR [rsp+0x48],rbp
    0x26f1469: mov    DWORD PTR [rsp+0x54],r12d
    0x26f146e: mov    QWORD PTR [rsp+0x100],rax
    0x26f1476: jmp    26f1590
    0x26f147b: mov    rdi,QWORD PTR [rsp+0x90]
    0x26f1483: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1488: test   rax,rax
    0x26f148b: je     26f149f
    0x26f148d: mov    rdi,QWORD PTR [rsp+0x90]
    0x26f1495: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f149a: cmp    BYTE PTR [rax],0x0
    0x26f149d: je     26f1505
    0x26f149f: lea    rax,[rsp+0x148]
    0x26f14a7: mov    QWORD PTR [rsp+0x130],rax
    0x26f14af: lea    rax,[rsp+0x78]
    0x26f14b4: mov    QWORD PTR [rsp+0x138],rax
    0x26f14bc: mov    DWORD PTR [rsp+0x140],r12d
    0x26f14c4: sub    rsp,0x20
    0x26f14c8: mov    rax,QWORD PTR [rsp+0x160]
    0x26f14d0: mov    QWORD PTR [rsp+0x10],rax
    0x26f14d5: movups xmm0,XMMWORD PTR [rsp+0x150]
    0x26f14dd: movups XMMWORD PTR [rsp],xmm0
    0x26f14e1: lea    rbx,[rsp+0x78]
    0x26f14e6: mov    rdi,rbx
    0x26f14e9: mov    rsi,r13
    0x26f14ec: call   26f1e20 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_2) const>
    0x26f14f1: add    rsp,0x20
    0x26f14f5: mov    rdi,r13
    0x26f14f8: mov    rsi,rbx
    0x26f14fb: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f1500: jmp    26f188d
    0x26f1505: mov    rdi,QWORD PTR [rsp+0x88]
    0x26f150d: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1512: test   rax,rax
    0x26f1515: je     26f1564
    0x26f1517: mov    rdi,QWORD PTR [rsp+0x88]
    0x26f151f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1524: cmp    BYTE PTR [rax],0x0
    0x26f1527: je     26f1564
    0x26f1529: lea    rbp,[rsp+0x178]
    0x26f1531: mov    rdi,rbp
    0x26f1534: lea    rsi,[rsp+0xb0]
    0x26f153c: call   26f1f90 <GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3::$_3($_3 const&)>
    0x26f1541: lea    rbx,[rsp+0x58]
    0x26f1546: mov    rdi,rbx
    0x26f1549: mov    rsi,r13
    0x26f154c: mov    rdx,rbp
    0x26f154f: call   26f1ee0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_3) const>
    0x26f1554: mov    rdi,r13
    0x26f1557: mov    rsi,rbx
    0x26f155a: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f155f: jmp    26f188d
    0x26f1564: lea    rbx,[rsp+0x58]
    0x26f1569: mov    rdi,rbx
    0x26f156c: mov    rsi,r13
    0x26f156f: call   26f1fc0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_4) const>
    0x26f1574: mov    rdi,r13
    0x26f1577: mov    rsi,rbx
    0x26f157a: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f157f: jmp    26f188d
    0x26f1584: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f1590: mov    rdi,rbx
    0x26f1593: call   1f5c010 <GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const@plt>
    0x26f1598: test   al,al
    0x26f159a: jne    26f15b4
    0x26f159c: mov    rdi,rbx
    0x26f159f: call   1e9cfb0 <GameCore::AI::Operation::OperationTeam::GetNewUnits() const@plt>
    0x26f15a4: mov    rdi,rax
    0x26f15a7: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f15ac: test   eax,eax
    0x26f15ae: je     26f1bea
    0x26f15b4: mov    esi,0x1
    0x26f15b9: mov    rdi,rbx
    0x26f15bc: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f15c1: mov    rdi,rax
    0x26f15c4: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26f15c9: mov    QWORD PTR [rsp+0x30],rbx
    0x26f15ce: mov    ebx,eax
    0x26f15d0: mov    esi,0x1
    0x26f15d5: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f15da: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f15df: mov    edx,DWORD PTR [rax+0x4]
    0x26f15e2: lea    rdi,[rsp+0xa0]
    0x26f15ea: mov    esi,ebx
    0x26f15ec: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26f15f1: mov    esi,0x4
    0x26f15f6: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f15fb: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f1600: mov    rdi,rax
    0x26f1603: call   1ebac80 <GameCore::Map::Hexspace::PlotXToX(GameCore::PlotCoord const&)@plt>
    0x26f1608: mov    ebx,eax
    0x26f160a: mov    esi,0x4
    0x26f160f: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f1614: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f1619: mov    edx,DWORD PTR [rax+0x4]
    0x26f161c: lea    rdi,[rsp+0x78]
    0x26f1621: mov    esi,ebx
    0x26f1623: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f1628: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x26f162d: mov    esi,DWORD PTR [rsp+0xa0]
    0x26f1634: mov    edx,DWORD PTR [rsp+0xa4]
    0x26f163b: sub    esi,DWORD PTR [rsp+0x78]
    0x26f163f: sub    edx,DWORD PTR [rsp+0x7c]
    0x26f1643: mov    ecx,DWORD PTR [rsp+0xa8]
    0x26f164a: sub    ecx,DWORD PTR [rsp+0x80]
    0x26f1651: lea    rdi,[rsp+0x148]
    0x26f1659: call   1f75a00 <HEXVec_i::HEXVec_i(int, int, int)@plt>
    0x26f165e: mov    esi,0x1
    0x26f1663: mov    rdi,rbx
    0x26f1666: call   1eafe00 <GameCore::AI::Operation::OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS) const@plt>
    0x26f166b: lea    rdi,[rsp+0x108]
    0x26f1673: mov    rsi,rax
    0x26f1676: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f167b: lea    r13,[rsp+0xd0]
    0x26f1683: mov    rdi,r13
    0x26f1686: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f168b: mov    rdi,rbx
    0x26f168e: call   1e542c0 <GameCore::AI::Operation::OperationTeam::size() const@plt>
    0x26f1693: mov    esi,eax
    0x26f1695: mov    rdi,r13
    0x26f1698: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f169d: mov    rdi,rbx
    0x26f16a0: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f16a5: mov    rdi,rbx
    0x26f16a8: mov    rbx,rax
    0x26f16ab: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f16b0: mov    r12,rax
    0x26f16b3: cmp    rbx,r12
    0x26f16b6: lea    r13,[rsp+0x158]
    0x26f16be: je     26f176d
    0x26f16c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f16d0: mov    rdi,r14
    0x26f16d3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f16d8: mov    esi,DWORD PTR [rbx]
    0x26f16da: mov    rdi,rax
    0x26f16dd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f16e2: mov    rbp,rax
    0x26f16e5: test   rbp,rbp
    0x26f16e8: je     26f1760
    0x26f16ea: mov    rdi,rbp
    0x26f16ed: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f16f2: test   al,al
    0x26f16f4: jne    26f1760
    0x26f16f6: mov    rdi,rbp
    0x26f16f9: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f16fe: test   al,al
    0x26f1700: je     26f1760
    0x26f1702: mov    rdi,rbp
    0x26f1705: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f170a: mov    rdi,rax
    0x26f170d: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x26f1712: cmp    eax,0x1
    0x26f1715: jne    26f1760
    0x26f1717: mov    rdi,rbp
    0x26f171a: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f171f: test   eax,eax
    0x26f1721: sete   al
    0x26f1724: or     al,BYTE PTR [rsp+0xc]
    0x26f1728: jne    26f1737
    0x26f172a: mov    rdi,rbp
    0x26f172d: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x26f1732: cmp    eax,0x4
    0x26f1735: jne    26f1760
    0x26f1737: mov    QWORD PTR [rsp+0xb0],rbp
    0x26f173f: lea    rdi,[rsp+0xd0]
    0x26f1747: lea    rsi,[rsp+0xb0]
    0x26f174f: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x26f1754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f1760: add    rbx,0x4
    0x26f1764: cmp    r12,rbx
    0x26f1767: jne    26f16d0
    0x26f176d: mov    rdi,r14
    0x26f1770: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1775: mov    r12d,eax
    0x26f1778: mov    rdi,r14
    0x26f177b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x26f1780: mov    rbp,rax
    0x26f1783: mov    DWORD PTR [rsp+0xb0],r12d
    0x26f178b: mov    DWORD PTR [rsp+0xb4],0x3
    0x26f1796: lea    rdi,[rsp+0xb8]
    0x26f179e: lea    rsi,[rsp+0x108]
    0x26f17a6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f17ab: mov    QWORD PTR [rsp+0xc0],rbp
    0x26f17b3: lea    rax,[rsp+0x38]
    0x26f17b8: mov    QWORD PTR [rsp+0xc8],rax
    0x26f17c0: mov    rdi,r13
    0x26f17c3: call   1e92b80 <GameCore::AI::TargetList::TargetList()@plt>
    0x26f17c8: mov    rdi,r14
    0x26f17cb: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f17d0: mov    rdi,rax
    0x26f17d3: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f17d8: lea    rbx,[rsp+0x58]
    0x26f17dd: mov    rdi,rbx
    0x26f17e0: mov    rsi,rax
    0x26f17e3: call   26f1cb0 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0) const>
    0x26f17e8: mov    rdi,r13
    0x26f17eb: mov    rsi,rbx
    0x26f17ee: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f17f3: mov    rdi,rbx
    0x26f17f6: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f17fb: mov    rdi,r15
    0x26f17fe: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1803: mov    ebx,DWORD PTR [rsp+0x54]
    0x26f1807: test   rax,rax
    0x26f180a: je     26f181d
    0x26f180c: mov    rdi,r15
    0x26f180f: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26f1814: cmp    BYTE PTR [rax],0x0
    0x26f1817: je     26f147b
    0x26f181d: lea    rax,[rsp+0xd0]
    0x26f1825: mov    QWORD PTR [rsp+0x110],rax
    0x26f182d: lea    rax,[rsp+0x38]
    0x26f1832: mov    QWORD PTR [rsp+0x118],rax
    0x26f183a: mov    QWORD PTR [rsp+0x120],rbp
    0x26f1842: mov    DWORD PTR [rsp+0x128],r12d
    0x26f184a: mov    DWORD PTR [rsp+0x12c],ebx
    0x26f1851: sub    rsp,0x20
    0x26f1855: movups xmm0,XMMWORD PTR [rsp+0x130]
    0x26f185d: movups xmm1,XMMWORD PTR [rsp+0x140]
    0x26f1865: movups XMMWORD PTR [rsp+0x10],xmm1
    0x26f186a: movups XMMWORD PTR [rsp],xmm0
    0x26f186e: lea    rbx,[rsp+0x78]
    0x26f1873: mov    rdi,rbx
    0x26f1876: mov    rsi,r13
    0x26f1879: call   26f1d60 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::OperationAttackUnits::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26f187e: add    rsp,0x20
    0x26f1882: mov    rdi,r13
    0x26f1885: mov    rsi,rbx
    0x26f1888: call   1f2bb00 <GameCore::AI::TargetList::operator=(GameCore::AI::TargetList&&)@plt>
    0x26f188d: mov    rdi,rbx
    0x26f1890: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1895: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f189a: mov    rdi,rax
    0x26f189d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f18a2: mov    DWORD PTR [rsp+0x1c],eax
    0x26f18a6: mov    rdi,r13
    0x26f18a9: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x26f18ae: cmp    QWORD PTR [rsp+0x10],0x0
    0x26f18b4: mov    QWORD PTR [rsp+0xe8],r15
    0x26f18bc: je     26f1a0e
    0x26f18c2: test   eax,eax
    0x26f18c4: je     26f1a0e
    0x26f18ca: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f18cf: mov    rax,QWORD PTR [rdi]
    0x26f18d2: call   QWORD PTR [rax+0x38]
    0x26f18d5: test   al,al
    0x26f18d7: je     26f1a0e
    0x26f18dd: xor    ebp,ebp
    0x26f18df: jmp    26f18f8
    0x26f18e1: mov    ebp,DWORD PTR [rsp+0x28]
    0x26f18e5: add    ebp,0x1
    0x26f18e8: mov    r14,r13
    0x26f18eb: lea    r13,[rsp+0x158]
    0x26f18f3: lea    rbx,[rsp+0x58]
    0x26f18f8: mov    rdi,r13
    0x26f18fb: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x26f1900: cmp    ebp,eax
    0x26f1902: jae    26f1a0e
    0x26f1908: mov    rdi,r13
    0x26f190b: mov    r13,r14
    0x26f190e: mov    DWORD PTR [rsp+0x28],ebp
    0x26f1912: mov    esi,ebp
    0x26f1914: call   1e51610 <GameCore::AI::TargetList::operator[](unsigned int) const@plt>
    0x26f1919: add    rax,0x10
    0x26f191d: mov    rdi,rax
    0x26f1920: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x26f1925: mov    rbp,rax
    0x26f1928: mov    rax,QWORD PTR [rsp+0x10]
    0x26f192d: mov    rax,QWORD PTR [rax]
    0x26f1930: mov    rax,QWORD PTR [rax+0x10]
    0x26f1934: mov    QWORD PTR [rsp+0x20],rax
    0x26f1939: test   rbp,rbp
    0x26f193c: je     26f19ca
    0x26f1942: mov    rdi,r13
    0x26f1945: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f194a: mov    DWORD PTR [rsp+0x40],eax
    0x26f194e: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f1953: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f1958: mov    rdi,rax
    0x26f195b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f1960: mov    r14,rax
    0x26f1963: mov    rdi,rbp
    0x26f1966: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26f196b: mov    r15d,eax
    0x26f196e: mov    rdi,rbp
    0x26f1971: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f1976: mov    rdi,rax
    0x26f1979: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f197e: mov    r12,rax
    0x26f1981: mov    rdi,rbp
    0x26f1984: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1989: mov    ebx,DWORD PTR [rax]
    0x26f198b: mov    rdi,rbp
    0x26f198e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1993: mov    ebp,DWORD PTR [rax+0x4]
    0x26f1996: mov    eax,0x0
    0x26f199b: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f19a0: lea    rsi,[rip+0x8147c1]        # 2f06168 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x88>
    0x26f19a7: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f19ab: mov    ecx,DWORD PTR [rsp+0x40]
    0x26f19af: mov    r8,r14
    0x26f19b2: mov    r9d,DWORD PTR [rsp+0x28]
    0x26f19b7: push   rbp
    0x26f19b8: push   rbx
    0x26f19b9: push   r12
    0x26f19bb: push   r15
    0x26f19bd: call   QWORD PTR [rsp+0x40]
    0x26f19c1: add    rsp,0x20
    0x26f19c5: jmp    26f18e1
    0x26f19ca: mov    rdi,r13
    0x26f19cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f19d2: mov    ebx,eax
    0x26f19d4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f19d9: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f19de: mov    rdi,rax
    0x26f19e1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f19e6: mov    rbp,rax
    0x26f19e9: xor    eax,eax
    0x26f19eb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f19f0: lea    rsi,[rip+0x8147b5]        # 2f061ac <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0xcc>
    0x26f19f7: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f19fb: mov    ecx,ebx
    0x26f19fd: mov    r8,rbp
    0x26f1a00: mov    r9d,DWORD PTR [rsp+0x28]
    0x26f1a05: call   QWORD PTR [rsp+0x20]
    0x26f1a09: jmp    26f18e1
    0x26f1a0e: mov    rdi,rbx
    0x26f1a11: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f1a16: mov    rdi,r14
    0x26f1a19: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f1a1e: mov    rbx,rax
    0x26f1a21: cmp    BYTE PTR [rsp+0x50],0x0
    0x26f1a26: je     26f1a34
    0x26f1a28: xor    eax,eax
    0x26f1a2a: lea    rbp,[rsp+0xd0]
    0x26f1a32: jmp    26f1a4a
    0x26f1a34: lea    rbp,[rsp+0xd0]
    0x26f1a3c: mov    rdi,rbp
    0x26f1a3f: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f1a44: cmp    eax,0x1
    0x26f1a47: sete   al
    0x26f1a4a: movzx  r8d,al
    0x26f1a4e: mov    r9d,0x1
    0x26f1a54: mov    rdi,rbx
    0x26f1a57: mov    rsi,rbp
    0x26f1a5a: mov    rdx,r13
    0x26f1a5d: lea    rbp,[rsp+0x58]
    0x26f1a62: mov    rcx,rbp
    0x26f1a65: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x26f1a6a: mov    QWORD PTR [rsp+0x20],r14
    0x26f1a6f: mov    rdi,rbp
    0x26f1a72: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f1a77: mov    rbx,rax
    0x26f1a7a: mov    rdi,rbp
    0x26f1a7d: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f1a82: mov    QWORD PTR [rsp+0x28],rax
    0x26f1a87: cmp    rbx,rax
    0x26f1a8a: je     26f1b96
    0x26f1a90: cmp    QWORD PTR [rsp+0x10],0x0
    0x26f1a96: je     26f1b87
    0x26f1a9c: mov    eax,DWORD PTR [rbx+0x2c]
    0x26f1a9f: test   eax,eax
    0x26f1aa1: js     26f1b87
    0x26f1aa7: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f1aac: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f1ab1: mov    rbp,rax
    0x26f1ab4: mov    rdi,rbx
    0x26f1ab7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26f1abc: mov    rdi,rbp
    0x26f1abf: mov    esi,eax
    0x26f1ac1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f1ac6: mov    r15,rax
    0x26f1ac9: test   r15,r15
    0x26f1acc: je     26f1b87
    0x26f1ad2: mov    rax,QWORD PTR [rsp+0x10]
    0x26f1ad7: mov    rax,QWORD PTR [rax]
    0x26f1ada: mov    rax,QWORD PTR [rax+0x10]
    0x26f1ade: mov    QWORD PTR [rsp+0x40],rax
    0x26f1ae3: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f1ae8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f1aed: mov    ebp,eax
    0x26f1aef: mov    rdi,QWORD PTR [rsp+0x48]
    0x26f1af4: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f1af9: mov    rdi,rax
    0x26f1afc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f1b01: mov    r12,rax
    0x26f1b04: mov    rdi,r15
    0x26f1b07: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f1b0c: mov    rdi,rax
    0x26f1b0f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f1b14: mov    r13,rax
    0x26f1b17: mov    rdi,r15
    0x26f1b1a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1b1f: mov    r14d,DWORD PTR [rax]
    0x26f1b22: mov    rdi,r15
    0x26f1b25: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f1b2a: mov    eax,DWORD PTR [rax+0x4]
    0x26f1b2d: mov    QWORD PTR [rsp+0xf8],rax
    0x26f1b35: mov    eax,DWORD PTR [rbx+0x10]
    0x26f1b38: mov    QWORD PTR [rsp+0xf0],rax
    0x26f1b40: mov    r15d,DWORD PTR [rbx+0x14]
    0x26f1b44: mov    r10d,DWORD PTR [rbx+0x18]
    0x26f1b48: mov    r11d,DWORD PTR [rbx+0x1c]
    0x26f1b4c: mov    eax,0x0
    0x26f1b51: mov    rdi,QWORD PTR [rsp+0x10]
    0x26f1b56: lea    rsi,[rip+0x81468b]        # 2f061e8 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x108>
    0x26f1b5d: mov    edx,DWORD PTR [rsp+0x1c]
    0x26f1b61: mov    ecx,ebp
    0x26f1b63: mov    r8,r12
    0x26f1b66: mov    r9,r13
    0x26f1b69: push   r11
    0x26f1b6b: push   r10
    0x26f1b6d: push   r15
    0x26f1b6f: push   QWORD PTR [rsp+0x108]
    0x26f1b76: push   QWORD PTR [rsp+0x118]
    0x26f1b7d: push   r14
    0x26f1b7f: call   QWORD PTR [rsp+0x70]
    0x26f1b83: add    rsp,0x30
    0x26f1b87: add    rbx,0x38
    0x26f1b8b: cmp    QWORD PTR [rsp+0x28],rbx
    0x26f1b90: jne    26f1a90
    0x26f1b96: mov    r14,QWORD PTR [rsp+0x20]
    0x26f1b9b: mov    rdi,r14
    0x26f1b9e: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x26f1ba3: mov    rdi,rax
    0x26f1ba6: lea    r13,[rsp+0x58]
    0x26f1bab: mov    rsi,r13
    0x26f1bae: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26f1bb3: mov    r15,QWORD PTR [rsp+0xe8]
    0x26f1bbb: lea    rbx,[rsp+0xd0]
    0x26f1bc3: lea    rbp,[rsp+0x158]
    0x26f1bcb: lea    rdi,[rsp+0x58]
    0x26f1bd0: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1bd5: mov    rdi,rbp
    0x26f1bd8: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1bdd: mov    rdi,rbx
    0x26f1be0: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1be5: mov    rbx,QWORD PTR [rsp+0x30]
    0x26f1bea: add    rbx,0x118
    0x26f1bf1: mov    rax,QWORD PTR [rsp+0x100]
    0x26f1bf9: cmp    rbx,rax
    0x26f1bfc: jne    26f1590
    0x26f1c02: add    rsp,0x198
    0x26f1c09: pop    rbx
    0x26f1c0a: pop    r12
    0x26f1c0c: pop    r13
    0x26f1c0e: pop    r14
    0x26f1c10: pop    r15
    0x26f1c12: pop    rbp
    0x26f1c13: ret
    0x26f1c14: mov    rbx,rax
    0x26f1c17: jmp    26f1c4d
    0x26f1c19: mov    rbx,rax
    0x26f1c1c: jmp    26f1c4d
    0x26f1c1e: mov    rbx,rax
    0x26f1c21: jmp    26f1c86
    0x26f1c23: mov    rbx,rax
    0x26f1c26: jmp    26f1c86
    0x26f1c28: mov    rbx,rax
    0x26f1c2b: jmp    26f1c4d
    0x26f1c2d: mov    rbx,rax
    0x26f1c30: jmp    26f1c86
    0x26f1c32: mov    rbx,rax
    0x26f1c35: jmp    26f1c86
    0x26f1c37: jmp    26f1c95
    0x26f1c39: mov    rbx,rax
    0x26f1c3c: jmp    26f1c4d
    0x26f1c3e: mov    rbx,rax
    0x26f1c41: jmp    26f1c86
    0x26f1c43: mov    rbx,rax
    0x26f1c46: jmp    26f1c86
    0x26f1c48: jmp    26f1c79
    0x26f1c4a: mov    rbx,rax
    0x26f1c4d: lea    rdi,[rsp+0x58]
    0x26f1c52: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1c57: jmp    26f1c86
    0x26f1c59: jmp    26f1c95
    0x26f1c5b: jmp    26f1c95
    0x26f1c5d: jmp    26f1c95
    0x26f1c5f: mov    rbx,rax
    0x26f1c62: jmp    26f1c86
    0x26f1c64: mov    rbx,rax
    0x26f1c67: jmp    26f1c86
    0x26f1c69: mov    rbx,rax
    0x26f1c6c: jmp    26f1c86
    0x26f1c6e: jmp    26f1c95
    0x26f1c70: jmp    26f1c95
    0x26f1c72: jmp    26f1c95
    0x26f1c74: mov    rbx,rax
    0x26f1c77: jmp    26f1c86
    0x26f1c79: mov    rbx,rax
    0x26f1c7c: lea    rdi,[rsp+0x58]
    0x26f1c81: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1c86: lea    rdi,[rsp+0x158]
    0x26f1c8e: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f1c93: jmp    26f1c98
    0x26f1c95: mov    rbx,rax
    0x26f1c98: lea    rdi,[rsp+0xd0]
    0x26f1ca0: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f1ca5: mov    rdi,rbx
    0x26f1ca8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f1300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationProtectUnits
// XP2 pending 0x26f2f30
GameCore::AI::BehaviorTree::ACTION_STATE GameCore::AI::BehaviorTree::OperationProtectUnits::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f2f30: push   rbp
    0x26f2f31: push   r15
    0x26f2f33: push   r14
    0x26f2f35: push   r13
    0x26f2f37: push   r12
    0x26f2f39: push   rbx
    0x26f2f3a: sub    rsp,0x28
    0x26f2f3e: mov    rbx,rsi
    0x26f2f41: mov    rbp,rdi
    0x26f2f44: mov    rdi,rdx
    0x26f2f47: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f2f4c: mov    r14,rax
    0x26f2f4f: test   r14,r14
    0x26f2f52: je     26f2f77
    0x26f2f54: mov    rdi,rbp
    0x26f2f57: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f2f5c: test   rax,rax
    0x26f2f5f: je     26f2f81
    0x26f2f61: mov    rdi,rbp
    0x26f2f64: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f2f69: cvtsi2ss xmm0,DWORD PTR [rax]
    0x26f2f6d: mulss  xmm0,DWORD PTR [rip+0x70ac0f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x26f2f75: jmp    26f2f89
    0x26f2f77: mov    eax,0x3
    0x26f2f7c: jmp    26f3115
    0x26f2f81: movss  xmm0,DWORD PTR [rip+0x8131db]        # 2f06164 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x84>
    0x26f2f89: movss  DWORD PTR [rsp+0xc],xmm0
    0x26f2f8f: mov    QWORD PTR [rsp+0x10],rbp
    0x26f2f94: mov    BYTE PTR [rbp+0x20],0x0
    0x26f2f98: mov    rdi,rbx
    0x26f2f9b: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26f2fa0: mov    QWORD PTR [rsp+0x20],rax
    0x26f2fa5: mov    rdi,r14
    0x26f2fa8: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f2fad: mov    rbp,rax
    0x26f2fb0: mov    rdi,r14
    0x26f2fb3: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f2fb8: mov    r13,rax
    0x26f2fbb: mov    eax,0x1
    0x26f2fc0: cmp    rbp,r13
    0x26f2fc3: je     26f3115
    0x26f2fc9: nop    DWORD PTR [rax+0x0]
    0x26f2fd0: mov    rdi,rbp
    0x26f2fd3: call   1f199b0 <GameCore::AI::Operation::OperationTeam::GetEndangeredMembers() const@plt>
    0x26f2fd8: mov    rdi,rax
    0x26f2fdb: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f2fe0: test   eax,eax
    0x26f2fe2: je     26f3000
    0x26f2fe4: mov    rax,QWORD PTR [rsp+0x10]
    0x26f2fe9: mov    BYTE PTR [rax+0x20],0x1
    0x26f2fed: jmp    26f3100
    0x26f2ff2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f3000: mov    rdi,rbp
    0x26f3003: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f3008: mov    r12,rax
    0x26f300b: mov    rdi,rbp
    0x26f300e: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f3013: mov    r15,rax
    0x26f3016: cmp    r12,r15
    0x26f3019: je     26f3100
    0x26f301f: nop
    0x26f3020: mov    rdi,rbx
    0x26f3023: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f3028: mov    esi,DWORD PTR [r12]
    0x26f302c: mov    rdi,rax
    0x26f302f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f3034: mov    r14,rax
    0x26f3037: test   r14,r14
    0x26f303a: je     26f30f0
    0x26f3040: mov    rdi,r14
    0x26f3043: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3048: test   al,al
    0x26f304a: jne    26f30f0
    0x26f3050: mov    rdi,r14
    0x26f3053: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3058: mov    rdi,rax
    0x26f305b: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f3060: test   al,al
    0x26f3062: je     26f30f0
    0x26f3068: mov    rdi,r14
    0x26f306b: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f3070: xorps  xmm0,xmm0
    0x26f3073: cvtsi2ss xmm0,eax
    0x26f3077: movss  DWORD PTR [rsp+0x1c],xmm0
    0x26f307d: mov    rdi,r14
    0x26f3080: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f3085: xorps  xmm0,xmm0
    0x26f3088: cvtsi2ss xmm0,eax
    0x26f308c: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x26f3092: movss  xmm1,DWORD PTR [rsp+0x1c]
    0x26f3098: ucomiss xmm1,xmm0
    0x26f309b: jae    26f2fe4
    0x26f30a1: mov    rdi,r14
    0x26f30a4: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f30a9: cmp    eax,0x2
    0x26f30ac: jne    26f30f0
    0x26f30ae: mov    rdi,r14
    0x26f30b1: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f30b6: mov    esi,0x3
    0x26f30bb: mov    rdi,rax
    0x26f30be: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26f30c3: test   al,al
    0x26f30c5: jne    26f30f0
    0x26f30c7: mov    rdi,r14
    0x26f30ca: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f30cf: mov    rdi,rax
    0x26f30d2: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26f30d7: mov    rdi,QWORD PTR [rsp+0x20]
    0x26f30dc: mov    esi,eax
    0x26f30de: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26f30e3: test   eax,eax
    0x26f30e5: jg     26f2fe4
    0x26f30eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f30f0: add    r12,0x4
    0x26f30f4: cmp    r15,r12
    0x26f30f7: jne    26f3020
    0x26f30fd: nop    DWORD PTR [rax]
    0x26f3100: add    rbp,0x118
    0x26f3107: cmp    rbp,r13
    0x26f310a: jne    26f2fd0
    0x26f3110: mov    eax,0x1
    0x26f3115: add    rsp,0x28
    0x26f3119: pop    rbx
    0x26f311a: pop    r12
    0x26f311c: pop    r13
    0x26f311e: pop    r14
    0x26f3120: pop    r15
    0x26f3122: pop    rbp
    0x26f3123: ret
    */
    throw "TODO: reconstruct 0x26f2f30";
}
// XP2 pending 0x26f3130
const char * GameCore::AI::BehaviorTree::OperationProtectUnits::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f3130: mov    rdi,rcx
    0x26f3133: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x26f3130";
}
// XP2 pending 0x26f3140
void GameCore::AI::BehaviorTree::OperationProtectUnits::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f3140: push   rbp
    0x26f3141: push   r15
    0x26f3143: push   r14
    0x26f3145: push   r13
    0x26f3147: push   r12
    0x26f3149: push   rbx
    0x26f314a: sub    rsp,0x188
    0x26f3151: mov    r13,rcx
    0x26f3154: mov    rbx,rdi
    0x26f3157: mov    rdi,rsi
    0x26f315a: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f315f: mov    r15,rax
    0x26f3162: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f3167: mov    QWORD PTR [rsp+0xc0],rax
    0x26f316f: mov    rdi,r13
    0x26f3172: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26f3177: mov    r12,rax
    0x26f317a: mov    rdi,r15
    0x26f317d: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3182: mov    QWORD PTR [rsp+0x100],rax
    0x26f318a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f318f: mov    rcx,QWORD PTR [rax]
    0x26f3192: mov    esi,0x52137a3f
    0x26f3197: mov    rdi,rax
    0x26f319a: call   QWORD PTR [rcx+0x48]
    0x26f319d: mov    QWORD PTR [rsp+0x18],rax
    0x26f31a2: mov    rdi,rbx
    0x26f31a5: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31aa: test   rax,rax
    0x26f31ad: je     26f31bc
    0x26f31af: mov    rdi,rbx
    0x26f31b2: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31b7: mov    r14d,DWORD PTR [rax]
    0x26f31ba: jmp    26f31c2
    0x26f31bc: mov    r14d,0x21
    0x26f31c2: lea    rbp,[rbx+0x10]
    0x26f31c6: mov    rdi,rbp
    0x26f31c9: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31ce: test   rax,rax
    0x26f31d1: je     26f31ec
    0x26f31d3: mov    rdi,rbp
    0x26f31d6: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f31db: mov    eax,DWORD PTR [rax]
    0x26f31dd: mov    DWORD PTR [rsp+0x2c],eax
    0x26f31e1: cmp    BYTE PTR [rbx+0x20],0x0
    0x26f31e5: jne    26f31fe
    0x26f31e7: jmp    26f46be
    0x26f31ec: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x26f31f4: cmp    BYTE PTR [rbx+0x20],0x0
    0x26f31f8: je     26f46be
    0x26f31fe: mov    rdi,r15
    0x26f3201: call   1e63d70 <GameCore::AI::Operation::Operation::begin()@plt>
    0x26f3206: mov    rbx,rax
    0x26f3209: mov    rdi,r15
    0x26f320c: call   1ef9660 <GameCore::AI::Operation::Operation::end()@plt>
    0x26f3211: mov    QWORD PTR [rsp+0x38],rbx
    0x26f3216: cmp    rbx,rax
    0x26f3219: je     26f46be
    0x26f321f: cvtsi2ss xmm0,r14d
    0x26f3224: mulss  xmm0,DWORD PTR [rip+0x70a958]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x26f322c: movss  DWORD PTR [rsp+0xcc],xmm0
    0x26f3235: mov    QWORD PTR [rsp+0x68],r15
    0x26f323a: mov    QWORD PTR [rsp+0xb8],r12
    0x26f3242: mov    QWORD PTR [rsp+0x128],rax
    0x26f324a: mov    QWORD PTR [rsp+0xd0],r13
    0x26f3252: mov    rbx,QWORD PTR [rsp+0x38]
    0x26f3257: mov    rdi,rbx
    0x26f325a: call   1ed6fa0 <GameCore::AI::Operation::OperationTeam::GetStrengthAdvantage() const@plt>
    0x26f325f: mov    rdi,rbx
    0x26f3262: call   1f199b0 <GameCore::AI::Operation::OperationTeam::GetEndangeredMembers() const@plt>
    0x26f3267: mov    rbx,rax
    0x26f326a: mov    rdi,rbx
    0x26f326d: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26f3272: mov    rbp,rax
    0x26f3275: mov    rdi,rbx
    0x26f3278: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26f327d: mov    r12,rax
    0x26f3280: cmp    rbp,r12
    0x26f3283: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f3288: jne    26f36e0
    0x26f328e: jmp    26f373e
    0x26f3293: mov    rdi,rbx
    0x26f3296: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f329b: mov    rdi,rax
    0x26f329e: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x26f32a3: xor    r14d,r14d
    0x26f32a6: test   al,al
    0x26f32a8: je     26f32e8
    0x26f32aa: mov    rdi,rbx
    0x26f32ad: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f32b2: xorps  xmm0,xmm0
    0x26f32b5: cvtsi2ss xmm0,eax
    0x26f32b9: movss  DWORD PTR [rsp+0x20],xmm0
    0x26f32bf: mov    rdi,rbx
    0x26f32c2: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f32c7: xorps  xmm0,xmm0
    0x26f32ca: cvtsi2ss xmm0,eax
    0x26f32ce: mulss  xmm0,DWORD PTR [rsp+0xcc]
    0x26f32d7: movss  xmm1,DWORD PTR [rsp+0x20]
    0x26f32dd: ucomiss xmm1,xmm0
    0x26f32e0: jb     26f32e8
    0x26f32e2: mov    r14d,0x1
    0x26f32e8: mov    rdi,rbx
    0x26f32eb: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f32f0: mov    rdi,rax
    0x26f32f3: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26f32f8: test   al,al
    0x26f32fa: je     26f3329
    0x26f32fc: mov    rdi,rbx
    0x26f32ff: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3304: mov    r15,rax
    0x26f3307: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f330c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3311: mov    rdi,r15
    0x26f3314: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f3319: mov    rsi,rax
    0x26f331c: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f3321: test   al,al
    0x26f3323: jne    26f3735
    0x26f3329: mov    rdi,rbx
    0x26f332c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3331: test   al,al
    0x26f3333: jne    26f3735
    0x26f3339: mov    QWORD PTR [rsp+0x20],r14
    0x26f333e: lea    r14,[rsp+0x160]
    0x26f3346: mov    rdi,r14
    0x26f3349: mov    rsi,rbx
    0x26f334c: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3351: xor    esi,esi
    0x26f3353: lea    r13,[rsp+0x40]
    0x26f3358: mov    rdi,r13
    0x26f335b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3360: mov    rdi,r14
    0x26f3363: mov    rsi,r13
    0x26f3366: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f336b: test   al,al
    0x26f336d: je     26f3512
    0x26f3373: mov    rdi,rbx
    0x26f3376: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f337b: test   rax,rax
    0x26f337e: je     26f3512
    0x26f3384: mov    rdi,rbx
    0x26f3387: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f338c: mov    rcx,QWORD PTR [rax]
    0x26f338f: mov    rdi,rax
    0x26f3392: call   QWORD PTR [rcx+0x38]
    0x26f3395: mov    rdi,rax
    0x26f3398: call   1efa070 <GameCore::Map::Plot::CityAttributes::IsCity() const@plt>
    0x26f339d: test   al,al
    0x26f339f: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f33a7: jne    26f3735
    0x26f33ad: mov    rdi,rbx
    0x26f33b0: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f33b5: mov    rdi,rax
    0x26f33b8: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26f33bd: mov    r15d,eax
    0x26f33c0: mov    rdi,rbx
    0x26f33c3: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f33c8: lea    r14,[rsp+0xf8]
    0x26f33d0: mov    rdi,r14
    0x26f33d3: mov    rsi,rax
    0x26f33d6: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f33db: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f33e0: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f33e5: lea    r14,[rsp+0x180]
    0x26f33ed: mov    rdi,r14
    0x26f33f0: mov    rsi,rax
    0x26f33f3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f33f8: sub    rsp,0x8
    0x26f33fc: movzx  r8d,r15b
    0x26f3400: mov    r15d,DWORD PTR [rsp+0x34]
    0x26f3405: mov    ecx,0x0
    0x26f340a: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3412: mov    rsi,rbx
    0x26f3415: lea    rdx,[rsp+0x100]
    0x26f341d: mov    r9,r14
    0x26f3420: push   QWORD PTR [rsp+0x28]
    0x26f3424: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f3429: add    rsp,0x10
    0x26f342d: mov    r14,rax
    0x26f3430: mov    esi,0x1
    0x26f3435: mov    rdi,rbx
    0x26f3438: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f343d: mov    rdi,rbx
    0x26f3440: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f3445: test   r14,r14
    0x26f3448: je     26f3735
    0x26f344e: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3456: mov    DWORD PTR [rsp+0x78],eax
    0x26f345a: mov    rax,QWORD PTR [rdi]
    0x26f345d: call   QWORD PTR [rax+0xc0]
    0x26f3463: mov    r15,rax
    0x26f3466: mov    r13,r14
    0x26f3469: lea    r14,[rsp+0x40]
    0x26f346e: mov    rdi,r14
    0x26f3471: mov    rsi,r13
    0x26f3474: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3479: mov    rdi,r15
    0x26f347c: mov    rsi,r14
    0x26f347f: mov    edx,DWORD PTR [rsp+0x78]
    0x26f3483: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f3488: mov    r15,rax
    0x26f348b: mov    rdi,rbx
    0x26f348e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3493: xor    edx,edx
    0x26f3495: mov    rdi,rax
    0x26f3498: mov    rsi,r15
    0x26f349b: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f34a0: mov    r15d,eax
    0x26f34a3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f34a8: mov    QWORD PTR [rsp+0x78],rax
    0x26f34ad: mov    rax,QWORD PTR [rax]
    0x26f34b0: mov    rax,QWORD PTR [rax+0x68]
    0x26f34b4: mov    QWORD PTR [rsp+0x30],rax
    0x26f34b9: test   r15d,r15d
    0x26f34bc: mov    QWORD PTR [rsp+0x20],r13
    0x26f34c1: je     26f351f
    0x26f34c3: lea    rdi,[rsp+0x90]
    0x26f34cb: mov    rsi,r13
    0x26f34ce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f34d3: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f34db: lea    rdi,[rsp+0x108]
    0x26f34e3: mov    rsi,r13
    0x26f34e6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f34eb: mov    edx,DWORD PTR [rsp+0x10c]
    0x26f34f2: xor    ecx,ecx
    0x26f34f4: mov    rdi,r14
    0x26f34f7: mov    esi,r15d
    0x26f34fa: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f34ff: xor    ecx,ecx
    0x26f3501: mov    rdi,QWORD PTR [rsp+0x78]
    0x26f3506: mov    rsi,rbx
    0x26f3509: mov    rdx,r14
    0x26f350c: call   QWORD PTR [rsp+0x30]
    0x26f3510: jmp    26f356c
    0x26f3512: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f351a: jmp    26f3735
    0x26f351f: lea    rdi,[rsp+0x90]
    0x26f3527: mov    rsi,r13
    0x26f352a: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f352f: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3537: lea    rdi,[rsp+0x108]
    0x26f353f: mov    rsi,r13
    0x26f3542: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3547: mov    edx,DWORD PTR [rsp+0x10c]
    0x26f354e: xor    ecx,ecx
    0x26f3550: mov    rdi,r14
    0x26f3553: mov    esi,r15d
    0x26f3556: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f355b: xor    ecx,ecx
    0x26f355d: mov    rdi,QWORD PTR [rsp+0x78]
    0x26f3562: mov    rsi,rbx
    0x26f3565: mov    rdx,r14
    0x26f3568: call   QWORD PTR [rsp+0x30]
    0x26f356c: mov    rdi,r14
    0x26f356f: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3574: lea    r15,[rsp+0x158]
    0x26f357c: mov    rdi,r15
    0x26f357f: mov    rsi,rbx
    0x26f3582: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3587: xor    esi,esi
    0x26f3589: mov    rdi,r14
    0x26f358c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3591: mov    rdi,r15
    0x26f3594: mov    rsi,r14
    0x26f3597: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26f359c: test   al,al
    0x26f359e: mov    r13,QWORD PTR [rsp+0xd0]
    0x26f35a6: jne    26f35d4
    0x26f35a8: lea    r14,[rsp+0x178]
    0x26f35b0: mov    rdi,r14
    0x26f35b3: mov    rsi,QWORD PTR [rsp+0x20]
    0x26f35b8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f35bd: mov    rdi,rbx
    0x26f35c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f35c5: mov    rdi,r14
    0x26f35c8: mov    rsi,rax
    0x26f35cb: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f35d0: test   al,al
    0x26f35d2: je     26f35dc
    0x26f35d4: mov    rdi,rbx
    0x26f35d7: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f35dc: mov    r15,QWORD PTR [rsp+0x18]
    0x26f35e1: test   r15,r15
    0x26f35e4: je     26f36aa
    0x26f35ea: mov    rax,QWORD PTR [r15]
    0x26f35ed: mov    rax,QWORD PTR [rax+0x10]
    0x26f35f1: mov    QWORD PTR [rsp+0x78],rax
    0x26f35f6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f35fb: mov    rdi,rax
    0x26f35fe: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3603: mov    DWORD PTR [rsp+0x30],eax
    0x26f3607: mov    rdi,r13
    0x26f360a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f360f: mov    DWORD PTR [rsp+0x8],eax
    0x26f3613: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3618: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f361d: mov    rdi,rax
    0x26f3620: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3625: mov    QWORD PTR [rsp+0x10],rax
    0x26f362a: mov    rdi,rbx
    0x26f362d: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3632: mov    rdi,rax
    0x26f3635: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f363a: mov    QWORD PTR [rsp+0x60],rax
    0x26f363f: lea    rdi,[rsp+0x40]
    0x26f3644: mov    r14,QWORD PTR [rsp+0x20]
    0x26f3649: mov    rsi,r14
    0x26f364c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3651: mov    eax,DWORD PTR [rsp+0x40]
    0x26f3655: mov    QWORD PTR [rsp+0x80],rax
    0x26f365d: lea    rdi,[rsp+0x90]
    0x26f3665: mov    rsi,r14
    0x26f3668: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f366d: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f3675: mov    eax,0x0
    0x26f367a: mov    rdi,r15
    0x26f367d: lea    rsi,[rip+0x812cfb]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f3684: mov    edx,DWORD PTR [rsp+0x30]
    0x26f3688: mov    ecx,DWORD PTR [rsp+0x8]
    0x26f368c: mov    r8,QWORD PTR [rsp+0x10]
    0x26f3691: mov    r9,QWORD PTR [rsp+0x60]
    0x26f3696: push   r10
    0x26f3698: push   QWORD PTR [rsp+0x88]
    0x26f369f: call   QWORD PTR [rsp+0x88]
    0x26f36a6: add    rsp,0x10
    0x26f36aa: xor    esi,esi
    0x26f36ac: mov    rdi,rbx
    0x26f36af: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f36b4: mov    r15d,eax
    0x26f36b7: mov    rdi,rbx
    0x26f36ba: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f36bf: cmp    r15d,eax
    0x26f36c2: jle    26f36d0
    0x26f36c4: xor    esi,esi
    0x26f36c6: mov    rdi,rbx
    0x26f36c9: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x26f36ce: jmp    26f36d8
    0x26f36d0: mov    rdi,rbx
    0x26f36d3: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x26f36d8: mov    r15d,DWORD PTR [rsp+0x2c]
    0x26f36dd: jmp    26f3735
    0x26f36df: nop
    0x26f36e0: mov    rdi,r13
    0x26f36e3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f36e8: mov    esi,DWORD PTR [rbp+0x0]
    0x26f36eb: mov    rdi,rax
    0x26f36ee: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f36f3: mov    rbx,rax
    0x26f36f6: test   rbx,rbx
    0x26f36f9: je     26f3735
    0x26f36fb: test   r15d,r15d
    0x26f36fe: js     26f3725
    0x26f3700: mov    rdi,rbx
    0x26f3703: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3708: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3710: mov    rsi,QWORD PTR [rsp+0x100]
    0x26f3718: mov    rdx,rax
    0x26f371b: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f3720: cmp    eax,r15d
    0x26f3723: jl     26f3735
    0x26f3725: mov    rdi,rbx
    0x26f3728: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f372d: test   eax,eax
    0x26f372f: jle    26f3293
    0x26f3735: add    rbp,0x4
    0x26f3739: cmp    r12,rbp
    0x26f373c: jne    26f36e0
    0x26f373e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3743: mov    rdi,rax
    0x26f3746: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f374b: xor    esi,esi
    0x26f374d: mov    rdi,rax
    0x26f3750: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x26f3755: mov    DWORD PTR [rsp+0x78],eax
    0x26f3759: lea    rdi,[rsp+0x108]
    0x26f3761: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f3766: mov    r14,QWORD PTR [rsp+0x38]
    0x26f376b: mov    rdi,r14
    0x26f376e: call   1f136a0 <GameCore::AI::Operation::OperationTeam::begin()@plt>
    0x26f3773: mov    r12,rax
    0x26f3776: mov    rdi,r14
    0x26f3779: call   1f16040 <GameCore::AI::Operation::OperationTeam::end()@plt>
    0x26f377e: mov    rbp,rax
    0x26f3781: cmp    r12,rbp
    0x26f3784: je     26f4651
    0x26f378a: mov    QWORD PTR [rsp+0x20],rbp
    0x26f378f: jmp    26f4590
    0x26f3794: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3799: mov    rdi,QWORD PTR [rsp]
    0x26f379d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f37a2: mov    DWORD PTR [rsp+0x30],eax
    0x26f37a6: mov    rdi,QWORD PTR [rsp]
    0x26f37aa: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26f37af: mov    r15d,eax
    0x26f37b2: mov    rdi,QWORD PTR [rsp]
    0x26f37b6: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x26f37bb: mov    ebx,eax
    0x26f37bd: mov    rdi,QWORD PTR [rsp]
    0x26f37c1: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f37c6: cmp    eax,0x2
    0x26f37c9: jne    26f37fe
    0x26f37cb: mov    rdi,QWORD PTR [rsp]
    0x26f37cf: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f37d4: mov    rdi,rax
    0x26f37d7: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f37dc: test   al,al
    0x26f37de: je     26f37fe
    0x26f37e0: mov    rdi,QWORD PTR [rsp]
    0x26f37e4: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f37e9: mov    esi,0x3
    0x26f37ee: mov    rdi,rax
    0x26f37f1: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x26f37f6: test   al,al
    0x26f37f8: je     26f3d00
    0x26f37fe: xor    eax,eax
    0x26f3800: cvtsi2ss xmm0,r15d
    0x26f3805: cvtsi2ss xmm1,ebx
    0x26f3809: mulss  xmm1,DWORD PTR [rsp+0xcc]
    0x26f3812: ucomiss xmm0,xmm1
    0x26f3815: jae    26f381f
    0x26f3817: test   al,al
    0x26f3819: je     26f4644
    0x26f381f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3824: mov    rdi,rax
    0x26f3827: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x26f382c: mov    rdi,rax
    0x26f382f: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x26f3834: mov    QWORD PTR [rsp+0x10],rax
    0x26f3839: call   1ef89c0 <GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql()@plt>
    0x26f383e: mov    rbx,rax
    0x26f3841: mov    rdi,QWORD PTR [rsp]
    0x26f3845: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f384a: mov    rdi,rax
    0x26f384d: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x26f3852: test   al,al
    0x26f3854: je     26f3b57
    0x26f385a: mov    rdi,QWORD PTR [rsp]
    0x26f385e: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x26f3863: mov    QWORD PTR [rsp+0x60],rax
    0x26f3868: xor    esi,esi
    0x26f386a: lea    rdi,[rsp+0x70]
    0x26f386f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3874: mov    rdi,r13
    0x26f3877: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26f387c: lea    rdi,[rsp+0xe8]
    0x26f3884: mov    rsi,rax
    0x26f3887: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x26f388c: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f3894: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x26f3899: mov    rbx,rax
    0x26f389c: mov    rdi,rbx
    0x26f389f: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x26f38a4: mov    r15,rax
    0x26f38a7: mov    rdi,rbx
    0x26f38aa: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x26f38af: mov    rcx,r15
    0x26f38b2: mov    r15,rax
    0x26f38b5: cmp    rcx,r15
    0x26f38b8: je     26f3b57
    0x26f38be: mov    DWORD PTR [rsp+0x8c],0xffffffff
    0x26f38c9: lea    rbx,[rsp+0x40]
    0x26f38ce: mov    QWORD PTR [rsp+0x120],r15
    0x26f38d6: mov    QWORD PTR [rsp+0x8],rcx
    0x26f38db: mov    rdi,QWORD PTR [rcx]
    0x26f38de: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x26f38e3: xor    edx,edx
    0x26f38e5: mov    rdi,QWORD PTR [rsp+0x60]
    0x26f38ea: mov    DWORD PTR [rsp+0x80],eax
    0x26f38f1: mov    esi,eax
    0x26f38f3: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x26f38f8: test   al,al
    0x26f38fa: je     26f3a3c
    0x26f3900: mov    rax,QWORD PTR [rsp+0x8]
    0x26f3905: mov    rdi,QWORD PTR [rax]
    0x26f3908: call   1fa20c0 <GameCore::Definition::UnitPromotion::GetUnitPromotionType() const@plt>
    0x26f390d: mov    rsi,QWORD PTR [rsp+0x10]
    0x26f3912: mov    rdi,rbx
    0x26f3915: mov    rdx,QWORD PTR [rsp+0xb0]
    0x26f391d: mov    rcx,rax
    0x26f3920: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x26f3925: lea    rbx,[rsp+0x90]
    0x26f392d: mov    rdi,rbx
    0x26f3930: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f3935: mov    rax,QWORD PTR [rsp+0x48]
    0x26f393a: sub    rax,QWORD PTR [rsp+0x40]
    0x26f393f: shr    rax,0x4
    0x26f3943: mov    esi,eax
    0x26f3945: mov    rdi,rbx
    0x26f3948: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f394d: mov    r15,QWORD PTR [rsp+0x40]
    0x26f3952: mov    r14,QWORD PTR [rsp+0x48]
    0x26f3957: cmp    r15,r14
    0x26f395a: je     26f399b
    0x26f395c: mov    rdi,rbx
    0x26f395f: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26f3964: mov    rbx,rax
    0x26f3967: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f396c: mov    rdi,rax
    0x26f396f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f3974: mov    rdi,rax
    0x26f3977: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x26f397c: mov    rdi,rax
    0x26f397f: mov    rsi,r15
    0x26f3982: mov    rdx,rbx
    0x26f3985: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x26f398a: add    r15,0x10
    0x26f398e: cmp    r14,r15
    0x26f3991: lea    rbx,[rsp+0x90]
    0x26f3999: jne    26f395c
    0x26f399b: lea    r15,[rsp+0x148]
    0x26f39a3: mov    rdi,r15
    0x26f39a6: lea    rsi,[rsp+0xe8]
    0x26f39ae: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x26f39b3: lea    r14,[rsp+0x150]
    0x26f39bb: mov    ebp,DWORD PTR [rsp+0x80]
    0x26f39c2: mov    r9,QWORD PTR [rsp]
    0x26f39c6: sub    rsp,0x8
    0x26f39ca: mov    ecx,0x0
    0x26f39cf: mov    rdi,r14
    0x26f39d2: mov    esi,ebp
    0x26f39d4: mov    rdx,r15
    0x26f39d7: mov    r8d,DWORD PTR [rsp+0x80]
    0x26f39df: push   rbx
    0x26f39e0: call   1e176d0 <GameCore::AI::ValueManager::Value(GameCore::UnitPromotionTypes, FixedPointT<8u>, int, int, GameCore::Unit::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x26f39e5: add    rsp,0x10
    0x26f39e9: mov    rdi,r14
    0x26f39ec: lea    rsi,[rsp+0x70]
    0x26f39f1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f39f6: test   al,al
    0x26f39f8: je     26f3a0e
    0x26f39fa: lea    rdi,[rsp+0x70]
    0x26f39ff: mov    rsi,r14
    0x26f3a02: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26f3a07: mov    DWORD PTR [rsp+0x8c],ebp
    0x26f3a0e: mov    rdi,rbx
    0x26f3a11: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f3a16: lea    rbx,[rsp+0x40]
    0x26f3a1b: mov    rdi,rbx
    0x26f3a1e: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x26f3a23: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3a28: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3a2d: mov    rcx,QWORD PTR [rsp+0x8]
    0x26f3a32: mov    r15,QWORD PTR [rsp+0x120]
    0x26f3a3a: jmp    26f3a41
    0x26f3a3c: mov    rcx,QWORD PTR [rsp+0x8]
    0x26f3a41: add    rcx,0x8
    0x26f3a45: cmp    rcx,r15
    0x26f3a48: jne    26f38d6
    0x26f3a4e: cmp    DWORD PTR [rsp+0x8c],0xffffffff
    0x26f3a56: je     26f3b57
    0x26f3a5c: lea    rbx,[rsp+0x40]
    0x26f3a61: mov    rdi,rbx
    0x26f3a64: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26f3a69: mov    edi,DWORD PTR [rsp+0x8c]
    0x26f3a70: mov    rsi,rbx
    0x26f3a73: call   1f98f40 <GameCore::Unit::Commands::Promote::MakeRequests(GameCore::UnitPromotionTypes, GameCore::Unit::Commands::Request*)@plt>
    0x26f3a78: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3a7d: mov    rcx,QWORD PTR [rax]
    0x26f3a80: mov    rsi,QWORD PTR [rsp]
    0x26f3a84: mov    rdi,rax
    0x26f3a87: call   QWORD PTR [rcx+0x70]
    0x26f3a8a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f3a8f: mov    rbx,QWORD PTR [rax]
    0x26f3a92: mov    rsi,QWORD PTR [rsp]
    0x26f3a96: xor    ecx,ecx
    0x26f3a98: xor    r8d,r8d
    0x26f3a9b: mov    rdi,rax
    0x26f3a9e: lea    rdx,[rsp+0x40]
    0x26f3aa3: call   QWORD PTR [rbx+0x50]
    0x26f3aa6: test   al,al
    0x26f3aa8: je     26f3ac1
    0x26f3aaa: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26f3aaf: mov    rcx,QWORD PTR [rax]
    0x26f3ab2: mov    rsi,QWORD PTR [rsp]
    0x26f3ab6: mov    rdi,rax
    0x26f3ab9: lea    rdx,[rsp+0x40]
    0x26f3abe: call   QWORD PTR [rcx+0x60]
    0x26f3ac1: mov    rdi,QWORD PTR [rsp]
    0x26f3ac5: mov    esi,0x1
    0x26f3aca: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f3acf: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f3ad5: je     26f3b48
    0x26f3ad7: mov    rax,QWORD PTR [rsp+0x18]
    0x26f3adc: mov    rax,QWORD PTR [rax]
    0x26f3adf: mov    r14,QWORD PTR [rax+0x10]
    0x26f3ae3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3ae8: mov    rdi,rax
    0x26f3aeb: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3af0: mov    DWORD PTR [rsp+0x8],eax
    0x26f3af4: mov    rdi,r13
    0x26f3af7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3afc: mov    DWORD PTR [rsp+0x10],eax
    0x26f3b00: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3b05: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f3b0a: mov    rdi,rax
    0x26f3b0d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3b12: mov    r15,rax
    0x26f3b15: mov    rdi,QWORD PTR [rsp]
    0x26f3b19: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3b1e: mov    rdi,rax
    0x26f3b21: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f3b26: mov    rbx,rax
    0x26f3b29: xor    eax,eax
    0x26f3b2b: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f3b30: lea    rsi,[rip+0x81287c]        # 2f063b3 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x2d3>
    0x26f3b37: mov    edx,DWORD PTR [rsp+0x8]
    0x26f3b3b: mov    ecx,DWORD PTR [rsp+0x10]
    0x26f3b3f: mov    r8,r15
    0x26f3b42: mov    r9,rbx
    0x26f3b45: call   r14
    0x26f3b48: lea    rdi,[rsp+0x40]
    0x26f3b4d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f3b52: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3b57: mov    rdi,QWORD PTR [rsp]
    0x26f3b5b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f3b60: test   eax,eax
    0x26f3b62: jg     26f4644
    0x26f3b68: mov    rdi,QWORD PTR [rsp]
    0x26f3b6c: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f3b71: test   eax,eax
    0x26f3b73: je     26f3d2a
    0x26f3b79: mov    rdi,QWORD PTR [rsp]
    0x26f3b7d: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f3b82: cmp    eax,0x2
    0x26f3b85: jne    26f3f42
    0x26f3b8b: mov    rdi,QWORD PTR [rsp]
    0x26f3b8f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3b94: mov    rdi,rax
    0x26f3b97: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26f3b9c: test   al,al
    0x26f3b9e: je     26f3f42
    0x26f3ba4: mov    rbx,QWORD PTR [rsp]
    0x26f3ba8: mov    rdi,rbx
    0x26f3bab: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3bb0: lea    r15,[rsp+0x140]
    0x26f3bb8: mov    rdi,r15
    0x26f3bbb: mov    rsi,rax
    0x26f3bbe: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f3bc3: lea    rbp,[rsp+0x170]
    0x26f3bcb: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3bd0: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f3bd5: mov    rdi,rbp
    0x26f3bd8: mov    rsi,rax
    0x26f3bdb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f3be0: sub    rsp,0x8
    0x26f3be4: mov    ecx,0x0
    0x26f3be9: xor    r8d,r8d
    0x26f3bec: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3bf4: mov    rsi,rbx
    0x26f3bf7: mov    rdx,r15
    0x26f3bfa: mov    r9,rbp
    0x26f3bfd: push   0x0
    0x26f3bff: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f3c04: add    rsp,0x10
    0x26f3c08: mov    rbx,rax
    0x26f3c0b: mov    rdi,QWORD PTR [rsp]
    0x26f3c0f: mov    esi,0x1
    0x26f3c14: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f3c19: mov    rdi,QWORD PTR [rsp]
    0x26f3c1d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x26f3c22: mov    r15d,eax
    0x26f3c25: test   rbx,rbx
    0x26f3c28: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f3c2d: je     26f3f42
    0x26f3c33: mov    QWORD PTR [rsp+0x8],rbx
    0x26f3c38: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f3c40: mov    rax,QWORD PTR [rdi]
    0x26f3c43: call   QWORD PTR [rax+0xc0]
    0x26f3c49: mov    rbx,rax
    0x26f3c4c: lea    r14,[rsp+0x40]
    0x26f3c51: mov    rdi,r14
    0x26f3c54: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f3c59: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3c5e: mov    rdi,rbx
    0x26f3c61: mov    rsi,r14
    0x26f3c64: mov    edx,r15d
    0x26f3c67: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f3c6c: mov    rbx,rax
    0x26f3c6f: mov    rdi,QWORD PTR [rsp]
    0x26f3c73: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f3c78: xor    edx,edx
    0x26f3c7a: mov    rdi,rax
    0x26f3c7d: mov    rsi,rbx
    0x26f3c80: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f3c85: test   eax,eax
    0x26f3c87: je     26f3d82
    0x26f3c8d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3c92: mov    rbx,rax
    0x26f3c95: mov    rax,QWORD PTR [rbx]
    0x26f3c98: mov    rax,QWORD PTR [rax+0x68]
    0x26f3c9c: mov    QWORD PTR [rsp+0x10],rax
    0x26f3ca1: mov    rax,QWORD PTR [rsp]
    0x26f3ca5: mov    QWORD PTR [rsp+0x60],rax
    0x26f3caa: lea    rdi,[rsp+0x90]
    0x26f3cb2: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3cb7: mov    rsi,r14
    0x26f3cba: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3cbf: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3cc7: lea    rdi,[rsp+0x70]
    0x26f3ccc: mov    rsi,r14
    0x26f3ccf: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3cd4: lea    r14,[rsp+0x40]
    0x26f3cd9: mov    edx,DWORD PTR [rsp+0x74]
    0x26f3cdd: xor    ecx,ecx
    0x26f3cdf: mov    rdi,r14
    0x26f3ce2: mov    esi,r15d
    0x26f3ce5: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f3cea: xor    ecx,ecx
    0x26f3cec: mov    rdi,rbx
    0x26f3cef: mov    rsi,QWORD PTR [rsp+0x60]
    0x26f3cf4: mov    rdx,r14
    0x26f3cf7: call   QWORD PTR [rsp+0x10]
    0x26f3cfb: jmp    26f3df0
    0x26f3d00: mov    rdi,QWORD PTR [rsp]
    0x26f3d04: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d09: mov    rdi,rax
    0x26f3d0c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26f3d11: mov    rdi,QWORD PTR [rsp+0xb8]
    0x26f3d19: mov    esi,eax
    0x26f3d1b: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26f3d20: test   eax,eax
    0x26f3d22: setg   al
    0x26f3d25: jmp    26f3800
    0x26f3d2a: mov    rdi,QWORD PTR [rsp]
    0x26f3d2e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d33: test   rax,rax
    0x26f3d36: je     26f3b79
    0x26f3d3c: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x26f3d41: mov    r15,rax
    0x26f3d44: mov    rdi,r13
    0x26f3d47: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3d4c: mov    ebx,eax
    0x26f3d4e: mov    rdi,QWORD PTR [rsp]
    0x26f3d52: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3d57: mov    rdi,r15
    0x26f3d5a: mov    esi,ebx
    0x26f3d5c: mov    rdx,rax
    0x26f3d5f: call   1e6bfe0 <GameCore::Rules::Movement::Instance::GetDiplomaticTerritory(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*)@plt>
    0x26f3d64: cmp    eax,0x1
    0x26f3d67: je     26f3b79
    0x26f3d6d: lea    rdi,[rsp+0x108]
    0x26f3d75: mov    rsi,rsp
    0x26f3d78: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f3d7d: jmp    26f4644
    0x26f3d82: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3d87: mov    rbx,rax
    0x26f3d8a: mov    rax,QWORD PTR [rbx]
    0x26f3d8d: mov    rax,QWORD PTR [rax+0x68]
    0x26f3d91: mov    QWORD PTR [rsp+0x10],rax
    0x26f3d96: mov    rax,QWORD PTR [rsp]
    0x26f3d9a: mov    QWORD PTR [rsp+0x60],rax
    0x26f3d9f: lea    rdi,[rsp+0x90]
    0x26f3da7: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3dac: mov    rsi,r14
    0x26f3daf: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3db4: mov    r15d,DWORD PTR [rsp+0x90]
    0x26f3dbc: lea    rdi,[rsp+0x70]
    0x26f3dc1: mov    rsi,r14
    0x26f3dc4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3dc9: lea    r14,[rsp+0x40]
    0x26f3dce: mov    edx,DWORD PTR [rsp+0x74]
    0x26f3dd2: xor    ecx,ecx
    0x26f3dd4: mov    rdi,r14
    0x26f3dd7: mov    esi,r15d
    0x26f3dda: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f3ddf: xor    ecx,ecx
    0x26f3de1: mov    rdi,rbx
    0x26f3de4: mov    rsi,QWORD PTR [rsp+0x60]
    0x26f3de9: mov    rdx,r14
    0x26f3dec: call   QWORD PTR [rsp+0x10]
    0x26f3df0: mov    rdi,r14
    0x26f3df3: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3df8: mov    rsi,QWORD PTR [rsp]
    0x26f3dfc: lea    rdi,[rsp+0xe0]
    0x26f3e04: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f3e09: xor    esi,esi
    0x26f3e0b: lea    rbx,[rsp+0x40]
    0x26f3e10: mov    rdi,rbx
    0x26f3e13: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f3e18: lea    rdi,[rsp+0xe0]
    0x26f3e20: mov    rsi,rbx
    0x26f3e23: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x26f3e28: test   al,al
    0x26f3e2a: jne    26f3e5b
    0x26f3e2c: lea    rdi,[rsp+0x138]
    0x26f3e34: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f3e39: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3e3e: mov    rdi,QWORD PTR [rsp]
    0x26f3e42: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f3e47: lea    rdi,[rsp+0x138]
    0x26f3e4f: mov    rsi,rax
    0x26f3e52: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f3e57: test   al,al
    0x26f3e59: je     26f3e64
    0x26f3e5b: mov    rdi,QWORD PTR [rsp]
    0x26f3e5f: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f3e64: mov    rax,QWORD PTR [rsp+0x18]
    0x26f3e69: test   rax,rax
    0x26f3e6c: je     26f3f2c
    0x26f3e72: mov    rax,QWORD PTR [rax]
    0x26f3e75: mov    rbx,QWORD PTR [rax+0x10]
    0x26f3e79: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f3e7e: mov    rdi,rax
    0x26f3e81: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f3e86: mov    DWORD PTR [rsp+0x10],eax
    0x26f3e8a: mov    rdi,r13
    0x26f3e8d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f3e92: mov    DWORD PTR [rsp+0x60],eax
    0x26f3e96: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f3e9b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f3ea0: mov    rdi,rax
    0x26f3ea3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f3ea8: mov    QWORD PTR [rsp+0x80],rax
    0x26f3eb0: mov    rdi,QWORD PTR [rsp]
    0x26f3eb4: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f3eb9: mov    rdi,rax
    0x26f3ebc: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f3ec1: mov    r15,rax
    0x26f3ec4: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f3ecc: lea    rdi,[rsp+0x40]
    0x26f3ed1: mov    r14,QWORD PTR [rsp+0x8]
    0x26f3ed6: mov    rsi,r14
    0x26f3ed9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3ede: mov    ebx,DWORD PTR [rsp+0x40]
    0x26f3ee2: lea    rdi,[rsp+0x90]
    0x26f3eea: mov    rsi,r14
    0x26f3eed: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f3ef2: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f3efa: mov    eax,0x0
    0x26f3eff: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f3f04: lea    rsi,[rip+0x812474]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f3f0b: mov    edx,DWORD PTR [rsp+0x10]
    0x26f3f0f: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f3f13: mov    r8,QWORD PTR [rsp+0x80]
    0x26f3f1b: mov    r9,r15
    0x26f3f1e: push   r10
    0x26f3f20: push   rbx
    0x26f3f21: call   QWORD PTR [rsp+0xc0]
    0x26f3f28: add    rsp,0x10
    0x26f3f2c: mov    rdi,QWORD PTR [rsp]
    0x26f3f30: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f3f35: test   al,al
    0x26f3f37: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3f3c: jne    26f4644
    0x26f3f42: mov    rdi,QWORD PTR [rsp]
    0x26f3f46: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f3f4b: test   al,al
    0x26f3f4d: je     26f4131
    0x26f3f53: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f3f58: mov    rbx,rax
    0x26f3f5b: mov    rax,QWORD PTR [rbx]
    0x26f3f5e: mov    r14,QWORD PTR [rax+0x50]
    0x26f3f62: mov    r15,QWORD PTR [rsp]
    0x26f3f66: lea    rax,[rsp+0x40]
    0x26f3f6b: mov    rdi,rax
    0x26f3f6e: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f3f73: xor    ecx,ecx
    0x26f3f75: xor    r8d,r8d
    0x26f3f78: xor    r9d,r9d
    0x26f3f7b: mov    rdi,rbx
    0x26f3f7e: mov    rsi,r15
    0x26f3f81: lea    r15,[rsp+0x40]
    0x26f3f86: mov    rdx,r15
    0x26f3f89: call   r14
    0x26f3f8c: mov    ebx,eax
    0x26f3f8e: mov    rdi,r15
    0x26f3f91: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f3f96: test   bl,bl
    0x26f3f98: mov    r14,QWORD PTR [rsp+0x38]
    0x26f3f9d: je     26f4131
    0x26f3fa3: mov    rdi,QWORD PTR [rsp]
    0x26f3fa7: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f3fac: mov    rbx,rax
    0x26f3faf: mov    rax,QWORD PTR [rbx]
    0x26f3fb2: mov    rdi,rbx
    0x26f3fb5: call   QWORD PTR [rax+0x38]
    0x26f3fb8: mov    rdi,rax
    0x26f3fbb: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f3fc0: mov    r14d,eax
    0x26f3fc3: mov    QWORD PTR [rsp+0x8],rbx
    0x26f3fc8: mov    rdi,rbx
    0x26f3fcb: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26f3fd0: mov    r15d,eax
    0x26f3fd3: cmp    r14d,0xffffffff
    0x26f3fd7: je     26f3fef
    0x26f3fd9: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f3fde: mov    rsi,QWORD PTR [rsp]
    0x26f3fe2: mov    rdi,rax
    0x26f3fe5: mov    edx,r14d
    0x26f3fe8: call   1f85bd0 <GameCore::Rules::Combat::Instance::CalculatePlunder(GameCore::Unit::Instance const*, GameCore::DistrictTypes)@plt>
    0x26f3fed: jmp    26f400d
    0x26f3fef: cmp    r15d,0xffffffff
    0x26f3ff3: je     26f411b
    0x26f3ff9: call   1fa03a0 <GameCore::Rules::Combat::Get()@plt>
    0x26f3ffe: mov    rsi,QWORD PTR [rsp]
    0x26f4002: mov    rdi,rax
    0x26f4005: mov    edx,r15d
    0x26f4008: call   1ebaa60 <GameCore::Rules::Combat::Instance::CalculatePlunder(GameCore::Unit::Instance const*, GameCore::ImprovementTypes)@plt>
    0x26f400d: test   eax,eax
    0x26f400f: jle    26f411b
    0x26f4015: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f401a: mov    rbx,rax
    0x26f401d: mov    rax,QWORD PTR [rbx]
    0x26f4020: mov    r14,QWORD PTR [rax+0x68]
    0x26f4024: mov    r15,QWORD PTR [rsp]
    0x26f4028: lea    rax,[rsp+0x40]
    0x26f402d: mov    rdi,rax
    0x26f4030: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x26f4035: xor    ecx,ecx
    0x26f4037: mov    rdi,rbx
    0x26f403a: mov    rsi,r15
    0x26f403d: lea    rbx,[rsp+0x40]
    0x26f4042: mov    rdx,rbx
    0x26f4045: call   r14
    0x26f4048: mov    rdi,rbx
    0x26f404b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4050: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f4056: je     26f411b
    0x26f405c: mov    rax,QWORD PTR [rsp+0x18]
    0x26f4061: mov    rax,QWORD PTR [rax]
    0x26f4064: mov    rbx,QWORD PTR [rax+0x10]
    0x26f4068: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f406d: mov    rdi,rax
    0x26f4070: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f4075: mov    DWORD PTR [rsp+0x10],eax
    0x26f4079: mov    rdi,r13
    0x26f407c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f4081: mov    DWORD PTR [rsp+0x60],eax
    0x26f4085: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f408a: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f408f: mov    rdi,rax
    0x26f4092: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f4097: mov    QWORD PTR [rsp+0x80],rax
    0x26f409f: mov    rdi,QWORD PTR [rsp]
    0x26f40a3: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f40a8: mov    rdi,rax
    0x26f40ab: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f40b0: mov    r15,rax
    0x26f40b3: mov    QWORD PTR [rsp+0xb0],rbx
    0x26f40bb: lea    rdi,[rsp+0x40]
    0x26f40c0: mov    r14,QWORD PTR [rsp+0x8]
    0x26f40c5: mov    rsi,r14
    0x26f40c8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f40cd: mov    ebx,DWORD PTR [rsp+0x40]
    0x26f40d1: lea    rdi,[rsp+0x90]
    0x26f40d9: mov    rsi,r14
    0x26f40dc: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f40e1: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f40e9: mov    eax,0x0
    0x26f40ee: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f40f3: lea    rsi,[rip+0x8122ea]        # 2f063e4 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x304>
    0x26f40fa: mov    edx,DWORD PTR [rsp+0x10]
    0x26f40fe: mov    ecx,DWORD PTR [rsp+0x60]
    0x26f4102: mov    r8,QWORD PTR [rsp+0x80]
    0x26f410a: mov    r9,r15
    0x26f410d: push   r10
    0x26f410f: push   rbx
    0x26f4110: call   QWORD PTR [rsp+0xc0]
    0x26f4117: add    rsp,0x10
    0x26f411b: mov    rdi,QWORD PTR [rsp]
    0x26f411f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4124: test   al,al
    0x26f4126: mov    r14,QWORD PTR [rsp+0x38]
    0x26f412b: jne    26f4644
    0x26f4131: mov    rdi,QWORD PTR [rsp]
    0x26f4135: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f413a: test   al,al
    0x26f413c: je     26f4644
    0x26f4142: mov    rdi,r13
    0x26f4145: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x26f414a: test   al,al
    0x26f414c: jne    26f4644
    0x26f4152: mov    rdi,QWORD PTR [rsp]
    0x26f4156: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f415b: mov    rdi,rax
    0x26f415e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26f4163: cmp    eax,0xffffffff
    0x26f4166: je     26f4187
    0x26f4168: mov    rdi,QWORD PTR [rsp]
    0x26f416c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f4171: mov    rdi,rax
    0x26f4174: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x26f4179: mov    rdi,r13
    0x26f417c: mov    esi,eax
    0x26f417e: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x26f4183: test   al,al
    0x26f4185: jne    26f41a8
    0x26f4187: mov    rdi,QWORD PTR [rsp]
    0x26f418b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4190: mov    rdi,QWORD PTR [rsp+0xb8]
    0x26f4198: mov    rsi,rax
    0x26f419b: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26f41a0: test   eax,eax
    0x26f41a2: jle    26f446a
    0x26f41a8: mov    rbx,QWORD PTR [rsp]
    0x26f41ac: mov    rdi,rbx
    0x26f41af: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f41b4: lea    rdi,[rsp+0xd8]
    0x26f41bc: mov    rsi,rax
    0x26f41bf: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x26f41c4: lea    rbp,[rsp+0x168]
    0x26f41cc: mov    rdi,rbp
    0x26f41cf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26f41d4: sub    rsp,0x8
    0x26f41d8: mov    ecx,0x0
    0x26f41dd: xor    r8d,r8d
    0x26f41e0: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f41e8: mov    rsi,rbx
    0x26f41eb: lea    rdx,[rsp+0xe0]
    0x26f41f3: mov    r9,rbp
    0x26f41f6: mov    rbp,QWORD PTR [rsp+0x28]
    0x26f41fb: push   0x0
    0x26f41fd: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x26f4202: add    rsp,0x10
    0x26f4206: mov    r15,rax
    0x26f4209: mov    rdi,QWORD PTR [rsp]
    0x26f420d: mov    esi,0x1
    0x26f4212: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f4217: test   r15,r15
    0x26f421a: je     26f446a
    0x26f4220: lea    rdi,[rsp+0x130]
    0x26f4228: mov    rsi,r15
    0x26f422b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4230: mov    rdi,QWORD PTR [rsp]
    0x26f4234: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4239: lea    rdi,[rsp+0x130]
    0x26f4241: mov    rsi,rax
    0x26f4244: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f4249: test   al,al
    0x26f424b: je     26f446a
    0x26f4251: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f4259: mov    rax,QWORD PTR [rdi]
    0x26f425c: call   QWORD PTR [rax+0xc0]
    0x26f4262: mov    rbx,rax
    0x26f4265: lea    r14,[rsp+0x40]
    0x26f426a: mov    rdi,r14
    0x26f426d: mov    rsi,r15
    0x26f4270: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4275: mov    rdi,rbx
    0x26f4278: mov    rsi,r14
    0x26f427b: mov    edx,DWORD PTR [rsp+0x30]
    0x26f427f: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x26f4284: mov    rbx,rax
    0x26f4287: mov    rdi,QWORD PTR [rsp]
    0x26f428b: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x26f4290: xor    edx,edx
    0x26f4292: mov    rdi,rax
    0x26f4295: mov    rsi,rbx
    0x26f4298: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x26f429d: test   eax,eax
    0x26f429f: je     26f4318
    0x26f42a1: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f42a6: mov    QWORD PTR [rsp+0x30],rax
    0x26f42ab: mov    rax,QWORD PTR [rax]
    0x26f42ae: mov    r14,QWORD PTR [rax+0x68]
    0x26f42b2: mov    rax,QWORD PTR [rsp]
    0x26f42b6: mov    QWORD PTR [rsp+0x8],rax
    0x26f42bb: lea    rdi,[rsp+0x90]
    0x26f42c3: mov    rsi,r15
    0x26f42c6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f42cb: mov    ebx,DWORD PTR [rsp+0x90]
    0x26f42d2: lea    rdi,[rsp+0x70]
    0x26f42d7: mov    rsi,r15
    0x26f42da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f42df: lea    rax,[rsp+0x40]
    0x26f42e4: mov    rdi,rax
    0x26f42e7: mov    edx,DWORD PTR [rsp+0x74]
    0x26f42eb: xor    ecx,ecx
    0x26f42ed: mov    esi,ebx
    0x26f42ef: mov    rbx,rdi
    0x26f42f2: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x26f42f7: mov    rdx,rbx
    0x26f42fa: xor    ecx,ecx
    0x26f42fc: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f4301: mov    rsi,QWORD PTR [rsp+0x8]
    0x26f4306: call   r14
    0x26f4309: mov    rdi,rbx
    0x26f430c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4311: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4316: jmp    26f438e
    0x26f4318: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f431d: mov    rbp,rax
    0x26f4320: mov    rax,QWORD PTR [rbp+0x0]
    0x26f4324: mov    r14,QWORD PTR [rax+0x68]
    0x26f4328: mov    rax,QWORD PTR [rsp]
    0x26f432c: mov    QWORD PTR [rsp+0x30],rax
    0x26f4331: lea    rdi,[rsp+0x90]
    0x26f4339: mov    rsi,r15
    0x26f433c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4341: mov    ebx,DWORD PTR [rsp+0x90]
    0x26f4348: lea    rdi,[rsp+0x70]
    0x26f434d: mov    rsi,r15
    0x26f4350: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4355: mov    edx,DWORD PTR [rsp+0x74]
    0x26f4359: xor    ecx,ecx
    0x26f435b: lea    rdi,[rsp+0x40]
    0x26f4360: mov    esi,ebx
    0x26f4362: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x26f4367: xor    ecx,ecx
    0x26f4369: mov    rdi,rbp
    0x26f436c: mov    rsi,QWORD PTR [rsp+0x30]
    0x26f4371: lea    rbx,[rsp+0x40]
    0x26f4376: mov    rdx,rbx
    0x26f4379: call   r14
    0x26f437c: mov    rdi,rbx
    0x26f437f: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4384: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4389: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f438e: mov    rdi,QWORD PTR [rsp]
    0x26f4392: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f4397: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f439d: je     26f4459
    0x26f43a3: mov    rax,QWORD PTR [rsp+0x18]
    0x26f43a8: mov    rax,QWORD PTR [rax]
    0x26f43ab: mov    r14,QWORD PTR [rax+0x10]
    0x26f43af: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f43b4: mov    rdi,rax
    0x26f43b7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f43bc: mov    ebp,eax
    0x26f43be: mov    rdi,r13
    0x26f43c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f43c6: mov    DWORD PTR [rsp+0x30],eax
    0x26f43ca: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f43cf: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f43d4: mov    rdi,rax
    0x26f43d7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f43dc: mov    QWORD PTR [rsp+0x8],rax
    0x26f43e1: mov    rdi,QWORD PTR [rsp]
    0x26f43e5: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f43ea: mov    rdi,rax
    0x26f43ed: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f43f2: mov    rbx,rax
    0x26f43f5: mov    QWORD PTR [rsp+0x10],r14
    0x26f43fa: lea    rdi,[rsp+0x40]
    0x26f43ff: mov    rsi,r15
    0x26f4402: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f4407: mov    r14d,DWORD PTR [rsp+0x40]
    0x26f440c: lea    rdi,[rsp+0x90]
    0x26f4414: mov    rsi,r15
    0x26f4417: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f441c: mov    r10d,DWORD PTR [rsp+0x94]
    0x26f4424: mov    eax,0x0
    0x26f4429: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f442e: lea    rsi,[rip+0x811f4a]        # 2f0637f <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x29f>
    0x26f4435: mov    edx,ebp
    0x26f4437: mov    ecx,DWORD PTR [rsp+0x30]
    0x26f443b: mov    r8,QWORD PTR [rsp+0x8]
    0x26f4440: mov    r9,rbx
    0x26f4443: push   r10
    0x26f4445: push   r14
    0x26f4447: call   QWORD PTR [rsp+0x20]
    0x26f444b: add    rsp,0x10
    0x26f444f: mov    r14,QWORD PTR [rsp+0x38]
    0x26f4454: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4459: mov    rdi,QWORD PTR [rsp]
    0x26f445d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f4462: test   al,al
    0x26f4464: jne    26f4644
    0x26f446a: lea    rdi,[rsp+0x40]
    0x26f446f: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f4474: mov    rdi,QWORD PTR [rsp]
    0x26f4478: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x26f447d: test   al,al
    0x26f447f: je     26f44a0
    0x26f4481: lea    rbx,[rsp+0x90]
    0x26f4489: mov    rdi,rbx
    0x26f448c: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x26f4491: lea    rdi,[rsp+0x40]
    0x26f4496: mov    rsi,rbx
    0x26f4499: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26f449e: jmp    26f44bd
    0x26f44a0: lea    rbx,[rsp+0x90]
    0x26f44a8: mov    rdi,rbx
    0x26f44ab: call   1e0b5b0 <GameCore::Unit::Operations::SkipTurn::MakeRequest()@plt>
    0x26f44b0: lea    rdi,[rsp+0x40]
    0x26f44b5: mov    rsi,rbx
    0x26f44b8: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x26f44bd: mov    rdi,rbx
    0x26f44c0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f44c5: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f44ca: mov    rbx,QWORD PTR [rax]
    0x26f44cd: mov    rsi,QWORD PTR [rsp]
    0x26f44d1: xor    ecx,ecx
    0x26f44d3: mov    rdi,rax
    0x26f44d6: lea    rdx,[rsp+0x40]
    0x26f44db: call   QWORD PTR [rbx+0x68]
    0x26f44de: mov    rdi,QWORD PTR [rsp]
    0x26f44e2: mov    esi,0x1
    0x26f44e7: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f44ec: mov    rdi,QWORD PTR [rsp]
    0x26f44f0: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f44f5: cmp    QWORD PTR [rsp+0x18],0x0
    0x26f44fb: je     26f456e
    0x26f44fd: mov    rax,QWORD PTR [rsp+0x18]
    0x26f4502: mov    rax,QWORD PTR [rax]
    0x26f4505: mov    r14,QWORD PTR [rax+0x10]
    0x26f4509: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f450e: mov    rdi,rax
    0x26f4511: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f4516: mov    DWORD PTR [rsp+0x30],eax
    0x26f451a: mov    rdi,r13
    0x26f451d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f4522: mov    DWORD PTR [rsp+0x8],eax
    0x26f4526: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f452b: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f4530: mov    rdi,rax
    0x26f4533: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f4538: mov    r15,rax
    0x26f453b: mov    rdi,QWORD PTR [rsp]
    0x26f453f: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f4544: mov    rdi,rax
    0x26f4547: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f454c: mov    rbx,rax
    0x26f454f: xor    eax,eax
    0x26f4551: mov    rdi,QWORD PTR [rsp+0x18]
    0x26f4556: lea    rsi,[rip+0x811ebe]        # 2f0641b <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x33b>
    0x26f455d: mov    edx,DWORD PTR [rsp+0x30]
    0x26f4561: mov    ecx,DWORD PTR [rsp+0x8]
    0x26f4565: mov    r8,r15
    0x26f4568: mov    r9,rbx
    0x26f456b: call   r14
    0x26f456e: lea    rdi,[rsp+0x40]
    0x26f4573: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4578: mov    r14,QWORD PTR [rsp+0x38]
    0x26f457d: jmp    26f4644
    0x26f4582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f4590: mov    rdi,r13
    0x26f4593: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f4598: mov    esi,DWORD PTR [r12]
    0x26f459c: mov    rdi,rax
    0x26f459f: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f45a4: mov    QWORD PTR [rsp],rax
    0x26f45a8: test   rax,rax
    0x26f45ab: je     26f4644
    0x26f45b1: mov    rdi,rax
    0x26f45b4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f45b9: test   al,al
    0x26f45bb: jne    26f4644
    0x26f45c1: mov    rsi,QWORD PTR [rsp]
    0x26f45c5: lea    rdi,[rsp+0xf0]
    0x26f45cd: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x26f45d2: xor    esi,esi
    0x26f45d4: lea    rbp,[rsp+0x40]
    0x26f45d9: mov    rdi,rbp
    0x26f45dc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26f45e1: mov    ebx,DWORD PTR [rsp+0x2c]
    0x26f45e5: lea    rdi,[rsp+0xf0]
    0x26f45ed: mov    rsi,rbp
    0x26f45f0: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26f45f5: test   al,al
    0x26f45f7: je     26f463f
    0x26f45f9: mov    rdi,QWORD PTR [rsp]
    0x26f45fd: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f4602: test   rax,rax
    0x26f4605: je     26f463f
    0x26f4607: test   ebx,ebx
    0x26f4609: js     26f3794
    0x26f460f: mov    rdi,QWORD PTR [rsp]
    0x26f4613: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f4618: mov    rdi,QWORD PTR [rsp+0xc0]
    0x26f4620: mov    rsi,QWORD PTR [rsp+0x100]
    0x26f4628: mov    rdx,rax
    0x26f462b: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f4630: cmp    eax,ebx
    0x26f4632: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4637: jge    26f3799
    0x26f463d: jmp    26f4644
    0x26f463f: mov    rbp,QWORD PTR [rsp+0x20]
    0x26f4644: add    r12,0x4
    0x26f4648: cmp    r12,rbp
    0x26f464b: jne    26f4590
    0x26f4651: lea    rbp,[rsp+0x108]
    0x26f4659: mov    rdi,rbp
    0x26f465c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f4661: mov    rbx,rax
    0x26f4664: mov    rdi,rbp
    0x26f4667: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f466c: mov    rbp,rax
    0x26f466f: cmp    rbx,rbp
    0x26f4672: mov    r15,QWORD PTR [rsp+0x68]
    0x26f4677: je     26f4694
    0x26f4679: nop    DWORD PTR [rax+0x0]
    0x26f4680: mov    rsi,QWORD PTR [rbx]
    0x26f4683: mov    rdi,r15
    0x26f4686: call   1f3f740 <GameCore::AI::Operation::Operation::RemoveUnit(GameCore::Unit::Instance*)@plt>
    0x26f468b: add    rbx,0x8
    0x26f468f: cmp    rbp,rbx
    0x26f4692: jne    26f4680
    0x26f4694: lea    rdi,[rsp+0x108]
    0x26f469c: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f46a1: add    r14,0x118
    0x26f46a8: mov    QWORD PTR [rsp+0x38],r14
    0x26f46ad: mov    rax,QWORD PTR [rsp+0x128]
    0x26f46b5: cmp    r14,rax
    0x26f46b8: jne    26f3252
    0x26f46be: add    rsp,0x188
    0x26f46c5: pop    rbx
    0x26f46c6: pop    r12
    0x26f46c8: pop    r13
    0x26f46ca: pop    r14
    0x26f46cc: pop    r15
    0x26f46ce: pop    rbp
    0x26f46cf: ret
    0x26f46d0: mov    rbx,rax
    0x26f46d3: jmp    26f4789
    0x26f46d8: jmp    26f47f2
    0x26f46dd: jmp    26f47f2
    0x26f46e2: mov    rbx,rax
    0x26f46e5: jmp    26f4789
    0x26f46ea: jmp    26f47f2
    0x26f46ef: jmp    26f47f2
    0x26f46f4: jmp    26f47f2
    0x26f46f9: jmp    26f47f2
    0x26f46fe: mov    rbx,rax
    0x26f4701: jmp    26f4789
    0x26f4706: jmp    26f47f2
    0x26f470b: jmp    26f47f2
    0x26f4710: jmp    26f47f2
    0x26f4715: jmp    26f4786
    0x26f4717: jmp    26f4786
    0x26f4719: jmp    26f47f2
    0x26f471e: mov    rbx,rax
    0x26f4721: jmp    26f4789
    0x26f4723: jmp    26f47f2
    0x26f4728: jmp    26f47f2
    0x26f472d: jmp    26f47f2
    0x26f4732: jmp    26f47f2
    0x26f4737: mov    rbx,rax
    0x26f473a: jmp    26f4789
    0x26f473c: jmp    26f47f2
    0x26f4741: jmp    26f47f2
    0x26f4746: jmp    26f47f2
    0x26f474b: jmp    26f47f2
    0x26f4750: jmp    26f47f2
    0x26f4755: jmp    26f47f2
    0x26f475a: jmp    26f47f2
    0x26f475f: jmp    26f47f2
    0x26f4764: jmp    26f47f2
    0x26f4769: jmp    26f47f2
    0x26f476e: mov    rbx,rax
    0x26f4771: jmp    26f4789
    0x26f4773: jmp    26f47f2
    0x26f4775: jmp    26f47f2
    0x26f4777: mov    rbx,rax
    0x26f477a: lea    rdi,[rsp+0x40]
    0x26f477f: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26f4784: jmp    26f47f5
    0x26f4786: mov    rbx,rax
    0x26f4789: lea    rdi,[rsp+0x40]
    0x26f478e: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f4793: jmp    26f47f5
    0x26f4795: jmp    26f47f2
    0x26f4797: jmp    26f47f2
    0x26f4799: jmp    26f47f2
    0x26f479b: jmp    26f47c8
    0x26f479d: mov    rbx,rax
    0x26f47a0: jmp    26f47d8
    0x26f47a2: jmp    26f47c8
    0x26f47a4: jmp    26f47f2
    0x26f47a6: jmp    26f47f2
    0x26f47a8: mov    rbx,rax
    0x26f47ab: jmp    26f47b4
    0x26f47ad: jmp    26f47f2
    0x26f47af: jmp    26f47f2
    0x26f47b1: mov    rbx,rax
    0x26f47b4: lea    rdi,[rsp+0x40]
    0x26f47b9: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f47be: jmp    26f4802
    0x26f47c0: jmp    26f47f2
    0x26f47c2: jmp    26f47f2
    0x26f47c4: jmp    26f47f2
    0x26f47c6: jmp    26f47f2
    0x26f47c8: mov    rbx,rax
    0x26f47cb: lea    rdi,[rsp+0x90]
    0x26f47d3: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f47d8: lea    rdi,[rsp+0x40]
    0x26f47dd: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x26f47e2: jmp    26f47f5
    0x26f47e4: jmp    26f47f2
    0x26f47e6: jmp    26f47f2
    0x26f47e8: jmp    26f47f2
    0x26f47ea: jmp    26f47f2
    0x26f47ec: jmp    26f47f2
    0x26f47ee: jmp    26f47f2
    0x26f47f0: jmp    26f47f2
    0x26f47f2: mov    rbx,rax
    0x26f47f5: lea    rdi,[rsp+0x108]
    0x26f47fd: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f4802: mov    rdi,rbx
    0x26f4805: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26f3140";
}
#endif // XP2 scaffold
