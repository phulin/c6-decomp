#include "xp2/GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f2060
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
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
    xp2::unimplemented(0x26f2060);
}

// XP2 pending 0x26f2100
const char * OperationAttackTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f2100: mov    rdi,rcx
    0x26f2103: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f2100);
}

// XP2 pending 0x26f2110
void OperationAttackTarget::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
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
    xp2::unimplemented(0x26f2110);
}

} // namespace xp2::GameCore::AI::BehaviorTree
