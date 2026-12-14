
#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance
// XP2 pending 0x21bbda0
GameCore::AI::Planning::Instance::Instance(const GameCore::AI::Planning::Instance &) {
    /* XP2 assembly
    0x21bbda0: push   r15
    0x21bbda2: push   r14
    0x21bbda4: push   rbx
    0x21bbda5: mov    r14,rsi
    0x21bbda8: mov    rbx,rdi
    0x21bbdab: mov    rax,QWORD PTR [r14+0x10]
    0x21bbdaf: mov    QWORD PTR [rbx+0x10],rax
    0x21bbdb3: movups xmm0,XMMWORD PTR [r14]
    0x21bbdb7: movups XMMWORD PTR [rbx],xmm0
    0x21bbdba: lea    rdi,[rbx+0x18]
    0x21bbdbe: lea    rsi,[r14+0x18]
    0x21bbdc2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21bbdc7: mov    al,BYTE PTR [r14+0x2a]
    0x21bbdcb: mov    BYTE PTR [rbx+0x2a],al
    0x21bbdce: movzx  eax,WORD PTR [r14+0x28]
    0x21bbdd3: mov    WORD PTR [rbx+0x28],ax
    0x21bbdd7: mov    rax,QWORD PTR [r14+0x20]
    0x21bbddb: mov    QWORD PTR [rbx+0x20],rax
    0x21bbddf: lea    r15,[rbx+0x30]
    0x21bbde3: lea    rsi,[r14+0x30]
    0x21bbde7: mov    rdi,r15
    0x21bbdea: call   1f70870 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bbdef: lea    rdi,[rbx+0x48]
    0x21bbdf3: lea    rsi,[r14+0x48]
    0x21bbdf7: call   1f9bc50 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21bbdfc: mov    al,BYTE PTR [r14+0x60]
    0x21bbe00: mov    BYTE PTR [rbx+0x60],al
    0x21bbe03: pop    rbx
    0x21bbe04: pop    r14
    0x21bbe06: pop    r15
    0x21bbe08: ret
    0x21bbe09: mov    rbx,rax
    0x21bbe0c: mov    rdi,r15
    0x21bbe0f: call   1fa75f0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21bbe14: mov    rdi,rbx
    0x21bbe17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21bbda0";
}
// XP2 pending 0x21b79b0
GameCore::AI::Planning::Instance::Instance() {
    /* XP2 assembly
    0x21b79b0: push   r14
    0x21b79b2: push   rbx
    0x21b79b3: push   rax
    0x21b79b4: mov    rbx,rdi
    0x21b79b7: mov    QWORD PTR [rbx],0x0
    0x21b79be: lea    rdi,[rbx+0x18]
    0x21b79c2: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21b79c7: lea    r14,[rbx+0x30]
    0x21b79cb: mov    rdi,r14
    0x21b79ce: call   1f91370 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b79d3: lea    rdi,[rbx+0x48]
    0x21b79d7: call   1e77980 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b79dc: mov    BYTE PTR [rbx+0x60],0x0
    0x21b79e0: add    rsp,0x8
    0x21b79e4: pop    rbx
    0x21b79e5: pop    r14
    0x21b79e7: ret
    0x21b79e8: mov    rbx,rax
    0x21b79eb: mov    rdi,r14
    0x21b79ee: call   1fa75f0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b79f3: mov    rdi,rbx
    0x21b79f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b79b0";
}
// XP2 pending 0x21b7a00
GameCore::AI::Planning::Instance::~Instance() {
    /* XP2 assembly
    0x21b7a00: push   r14
    0x21b7a02: push   rbx
    0x21b7a03: push   rax
    0x21b7a04: mov    rbx,rdi
    0x21b7a07: lea    r14,[rbx+0x30]
    0x21b7a0b: mov    rdi,r14
    0x21b7a0e: call   1e8f140 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b7a13: add    rbx,0x48
    0x21b7a17: mov    rdi,rbx
    0x21b7a1a: call   1f795e0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b7a1f: mov    rdi,r14
    0x21b7a22: add    rsp,0x8
    0x21b7a26: pop    rbx
    0x21b7a27: pop    r14
    0x21b7a29: jmp    1fa75f0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21b7a00";
}
// XP2 pending 0x21b7a30
void GameCore::AI::Planning::Instance::Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns) {
    /* XP2 assembly
    0x21b7a30: push   rbp
    0x21b7a31: push   r14
    0x21b7a33: push   rbx
    0x21b7a34: mov    ebp,ecx
    0x21b7a36: mov    r14,rdx
    0x21b7a39: mov    rbx,rdi
    0x21b7a3c: mov    QWORD PTR [rbx],rsi
    0x21b7a3f: mov    rdi,rsi
    0x21b7a42: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21b7a47: mov    DWORD PTR [rbx+0xc],eax
    0x21b7a4a: mov    BYTE PTR [rbx+0x60],0x0
    0x21b7a4e: mov    DWORD PTR [rbx+0x8],ebp
    0x21b7a51: mov    rdi,QWORD PTR [rbx]
    0x21b7a54: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x21b7a59: imul   eax,ebp
    0x21b7a5c: lea    rdi,[rbx+0x30]
    0x21b7a60: lea    ecx,[rax+0x1]
    0x21b7a63: imul   ecx,eax
    0x21b7a66: lea    eax,[rcx+rcx*2]
    0x21b7a69: add    eax,0x1
    0x21b7a6c: movsxd rsi,eax
    0x21b7a6f: call   1ed62d0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21b7a74: mov    rdi,rbx
    0x21b7a77: mov    rsi,r14
    0x21b7a7a: pop    rbx
    0x21b7a7b: pop    r14
    0x21b7a7d: pop    rbp
    0x21b7a7e: jmp    1f5ccd0 <GameCore::AI::Planning::Instance::SetupTargets(GameCore::AI::Targets const&)@plt>
    */
    throw "TODO: reconstruct 0x21b7a30";
}
// XP2 pending 0x21b7c20
void GameCore::AI::Planning::Instance::Reinitialize(const GameCore::AI::Targets & targets, int numTurns) {
    /* XP2 assembly
    0x21b7c20: push   r14
    0x21b7c22: push   rbx
    0x21b7c23: push   rax
    0x21b7c24: mov    r14,rsi
    0x21b7c27: mov    rbx,rdi
    0x21b7c2a: lea    rdi,[rbx+0x30]
    0x21b7c2e: call   1e8f140 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b7c33: mov    rdi,rbx
    0x21b7c36: mov    rsi,r14
    0x21b7c39: add    rsp,0x8
    0x21b7c3d: pop    rbx
    0x21b7c3e: pop    r14
    0x21b7c40: jmp    1f5ccd0 <GameCore::AI::Planning::Instance::SetupTargets(GameCore::AI::Targets const&)@plt>
    */
    throw "TODO: reconstruct 0x21b7c20";
}
// XP2 pending 0x21b7cc0
void GameCore::AI::Planning::Instance::Execute() {
    /* XP2 assembly
    0x21b7cc0: push   rbx
    0x21b7cc1: mov    rbx,rdi
    0x21b7cc4: mov    rdi,QWORD PTR [rbx]
    0x21b7cc7: test   rdi,rdi
    0x21b7cca: je     21b7d19
    0x21b7ccc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21b7cd1: test   al,al
    0x21b7cd3: jne    21b7d19
    0x21b7cd5: mov    rdi,QWORD PTR [rbx]
    0x21b7cd8: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21b7cdd: cmp    eax,0x1
    0x21b7ce0: je     21b7d19
    0x21b7ce2: mov    rdi,rbx
    0x21b7ce5: call   1f082c0 <GameCore::AI::Planning::Instance::UpdateCachedValues()@plt>
    0x21b7cea: mov    rdi,QWORD PTR [rbx]
    0x21b7ced: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21b7cf2: test   rax,rax
    0x21b7cf5: je     21b7d19
    0x21b7cf7: mov    rdi,QWORD PTR [rbx]
    0x21b7cfa: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21b7cff: mov    ecx,DWORD PTR [rbx+0x8]
    0x21b7d02: mov    edx,0x1
    0x21b7d07: mov    r8d,0x115
    0x21b7d0d: mov    rdi,rax
    0x21b7d10: mov    rsi,rbx
    0x21b7d13: pop    rbx
    0x21b7d14: jmp    1f58df0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::Instance>(GameCore::Formation::Instance const*, GameCore::AI::Planning::Instance&, bool, int, unsigned int)@plt>
    0x21b7d19: pop    rbx
    0x21b7d1a: ret
    */
    throw "TODO: reconstruct 0x21b7cc0";
}
// XP2 pending 0x21b8200
void GameCore::AI::Planning::Instance::AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent, uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    /* XP2 assembly
    0x21b8200: push   rbp
    0x21b8201: push   r15
    0x21b8203: push   r14
    0x21b8205: push   r13
    0x21b8207: push   r12
    0x21b8209: push   rbx
    0x21b820a: sub    rsp,0xa8
    0x21b8211: mov    r12d,r9d
    0x21b8214: mov    QWORD PTR [rsp+0x28],r8
    0x21b8219: mov    QWORD PTR [rsp+0x18],rcx
    0x21b821e: mov    QWORD PTR [rsp+0x60],rdx
    0x21b8223: mov    QWORD PTR [rsp+0x40],rsi
    0x21b8228: mov    QWORD PTR [rsp+0x10],rdi
    0x21b822d: test   r12d,r12d
    0x21b8230: jne    21b8255
    0x21b8232: mov    rax,QWORD PTR [rsp+0x10]
    0x21b8237: lea    rbx,[rax+0x30]
    0x21b823b: mov    rdi,rbx
    0x21b823e: call   1eb8e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8243: mov    ebp,eax
    0x21b8245: mov    rdi,rbx
    0x21b8248: call   1e62360 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::capacity() const@plt>
    0x21b824d: cmp    ebp,eax
    0x21b824f: jae    21b88c8
    0x21b8255: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21b825a: mov    rbx,rax
    0x21b825d: mov    rdi,rbx
    0x21b8260: call   1f26a80 <GameCore::Map::IInstance::GetGridWidth() const@plt>
    0x21b8265: mov    rax,QWORD PTR [rbx]
    0x21b8268: mov    QWORD PTR [rsp+0x38],rbx
    0x21b826d: mov    rdi,rbx
    0x21b8270: mov    rbx,QWORD PTR [rsp+0x40]
    0x21b8275: mov    rsi,rbx
    0x21b8278: call   QWORD PTR [rax+0x78]
    0x21b827b: mov    r14,rax
    0x21b827e: mov    rax,QWORD PTR [rsp+0x10]
    0x21b8283: mov    rdi,QWORD PTR [rax]
    0x21b8286: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21b828b: mov    QWORD PTR [rsp+0x90],0x0
    0x21b8297: lea    r9,[rsp+0x70]
    0x21b829c: mov    edx,0x1
    0x21b82a1: xor    ecx,ecx
    0x21b82a3: mov    r8d,0x7fffffff
    0x21b82a9: mov    rdi,rax
    0x21b82ac: mov    rsi,rbx
    0x21b82af: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21b82b4: mov    ebx,eax
    0x21b82b6: lea    rdi,[rsp+0x70]
    0x21b82bb: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21b82c0: test   ebx,ebx
    0x21b82c2: je     21b88c8
    0x21b82c8: test   r12b,r12b
    0x21b82cb: je     21b833f
    0x21b82cd: mov    rdi,r14
    0x21b82d0: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21b82d5: mov    BYTE PTR [rsp+0xd],al
    0x21b82d9: mov    rdi,r14
    0x21b82dc: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x21b82e1: mov    BYTE PTR [rsp+0xe],al
    0x21b82e5: mov    rax,QWORD PTR [rsp+0x10]
    0x21b82ea: lea    rbx,[rax+0x48]
    0x21b82ee: mov    rdi,rbx
    0x21b82f1: call   1e1b1d0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b82f6: mov    r13,rax
    0x21b82f9: mov    rdi,rbx
    0x21b82fc: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8301: mov    QWORD PTR [rsp+0x68],rax
    0x21b8306: cmp    r13,rax
    0x21b8309: je     21b88c8
    0x21b830f: mov    al,BYTE PTR [rsp+0xd]
    0x21b8313: xor    al,0x1
    0x21b8315: mov    BYTE PTR [rsp+0xf],al
    0x21b8319: mov    rax,QWORD PTR [rsp+0x18]
    0x21b831e: lea    eax,[rax+0x1]
    0x21b8321: mov    DWORD PTR [rsp+0x50],eax
    0x21b8325: mov    rax,QWORD PTR [rsp+0x10]
    0x21b832a: lea    rax,[rax+0x18]
    0x21b832e: mov    QWORD PTR [rsp+0x58],rax
    0x21b8333: mov    r14,r13
    0x21b8336: add    r14,0x1c
    0x21b833a: jmp    21b8510
    0x21b833f: mov    r14,QWORD PTR [rsp+0x10]
    0x21b8344: add    r14,0x30
    0x21b8348: mov    rdi,r14
    0x21b834b: call   1e87390 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8350: mov    rbp,rax
    0x21b8353: mov    rdi,r14
    0x21b8356: call   1ebedd0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b835b: mov    rbx,rax
    0x21b835e: cmp    rbp,rbx
    0x21b8361: je     21b838e
    0x21b8363: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8370: mov    rdi,rbp
    0x21b8373: mov    rsi,QWORD PTR [rsp+0x40]
    0x21b8378: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21b837d: test   al,al
    0x21b837f: jne    21b888b
    0x21b8385: add    rbp,0x10
    0x21b8389: cmp    rbx,rbp
    0x21b838c: jne    21b8370
    0x21b838e: mov    rdi,r14
    0x21b8391: call   1e6d070 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x21b8396: mov    rdi,r14
    0x21b8399: call   1eacfe0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21b839e: mov    rcx,QWORD PTR [rsp+0x40]
    0x21b83a3: mov    rcx,QWORD PTR [rcx]
    0x21b83a6: mov    QWORD PTR [rax],rcx
    0x21b83a9: mov    rdi,r14
    0x21b83ac: call   1eacfe0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21b83b1: mov    rcx,QWORD PTR [rsp+0x18]
    0x21b83b6: mov    DWORD PTR [rax+0x8],ecx
    0x21b83b9: mov    rdi,r14
    0x21b83bc: call   1eacfe0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21b83c1: lea    rdi,[rax+0xc]
    0x21b83c5: jmp    21b88be
    0x21b83ca: cmp    eax,ecx
    0x21b83cc: setne  al
    0x21b83cf: or     dl,al
    0x21b83d1: jne    21b840c
    0x21b83d3: test   bl,bl
    0x21b83d5: je     21b840c
    0x21b83d7: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x21b83dc: mov    rbx,rax
    0x21b83df: mov    rax,QWORD PTR [rsp+0x10]
    0x21b83e4: mov    r12d,DWORD PTR [rax+0x20]
    0x21b83e8: lea    rdi,[r13+0x8]
    0x21b83ec: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21b83f1: mov    rdi,rbx
    0x21b83f4: mov    esi,r12d
    0x21b83f7: mov    r12,QWORD PTR [rsp+0x10]
    0x21b83fc: mov    edx,eax
    0x21b83fe: call   1e251a0 <GameCore::Game::DiplomaticRelations::GetWarType(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x21b8403: cmp    eax,0xffffffff
    0x21b8406: je     21b8870
    0x21b840c: mov    eax,DWORD PTR [r13+0x0]
    0x21b8410: mov    rcx,QWORD PTR [rip+0x19637e9]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b8417: cmp    eax,DWORD PTR [rcx]
    0x21b8419: jl     21b8449
    0x21b841b: mov    rcx,QWORD PTR [rip+0x194df26]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b8422: cmp    eax,DWORD PTR [rcx]
    0x21b8424: jg     21b8449
    0x21b8426: lea    rdi,[r13+0x8]
    0x21b842a: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x21b842f: test   rax,rax
    0x21b8432: je     21b8870
    0x21b8438: mov    rdi,rax
    0x21b843b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21b8440: test   al,al
    0x21b8442: je     21b846a
    0x21b8444: jmp    21b8870
    0x21b8449: mov    rcx,QWORD PTR [rip+0x195bcc8]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b8450: cmp    eax,DWORD PTR [rcx]
    0x21b8452: jne    21b8870
    0x21b8458: lea    rdi,[r13+0x8]
    0x21b845c: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21b8461: test   rax,rax
    0x21b8464: je     21b8870
    0x21b846a: cmp    r15d,0x2
    0x21b846e: jl     21b849b
    0x21b8470: cmp    DWORD PTR [r12+0xc],0x2
    0x21b8476: jl     21b849b
    0x21b8478: mov    rdi,QWORD PTR [r12]
    0x21b847c: mov    esi,DWORD PTR [r12+0x20]
    0x21b8481: mov    edx,r15d
    0x21b8484: lea    rcx,[rsp+0x20]
    0x21b8489: lea    r8,[rsp+0x48]
    0x21b848e: call   1faa5d0 <GameCore::Unit::Sight::Manager::CanSeePlot(GameCore::Unit::Instance const*, GameCore::PlayerTypes, int, GameCore::PlotCoord const&, GameCore::PlotCoord const&)@plt>
    0x21b8493: test   al,al
    0x21b8495: je     21b8870
    0x21b849b: movsxd rax,DWORD PTR [r13+0x18]
    0x21b849f: mov    rcx,QWORD PTR [rsp+0x20]
    0x21b84a4: mov    QWORD PTR [r13+rax*8+0x1c],rcx
    0x21b84a9: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84ad: mov    ecx,DWORD PTR [rsp+0x54]
    0x21b84b1: mov    DWORD PTR [r13+rax*4+0x4c],ecx
    0x21b84b6: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84ba: mov    DWORD PTR [r13+rax*4+0x64],0x0
    0x21b84c3: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84c7: mov    DWORD PTR [r13+rax*4+0x7c],0x0
    0x21b84d0: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84d4: mov    DWORD PTR [r13+rax*4+0x94],0x0
    0x21b84e0: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84e4: mov    DWORD PTR [r13+rax*4+0xac],0x0
    0x21b84f0: movsxd rax,DWORD PTR [r13+0x18]
    0x21b84f4: mov    BYTE PTR [r13+rax*1+0xc4],0x0
    0x21b84fd: add    DWORD PTR [r13+0x18],0x1
    0x21b8502: jmp    21b8870
    0x21b8507: nop    WORD PTR [rax+rax*1+0x0]
    0x21b8510: lea    rbp,[rsp+0x20]
    0x21b8515: mov    rdi,rbp
    0x21b8518: mov    rsi,QWORD PTR [rsp+0x40]
    0x21b851d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21b8522: lea    rbx,[r13+0x10]
    0x21b8526: lea    rdi,[rsp+0x48]
    0x21b852b: mov    rsi,rbx
    0x21b852e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21b8533: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b8538: mov    rsi,rbp
    0x21b853b: mov    rdx,rbx
    0x21b853e: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21b8543: mov    r12d,eax
    0x21b8546: mov    eax,DWORD PTR [r13+0x0]
    0x21b854a: mov    rcx,QWORD PTR [rip+0x195bbc7]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b8551: cmp    eax,DWORD PTR [rcx]
    0x21b8553: je     21b8573
    0x21b8555: mov    rcx,QWORD PTR [rip+0x19636a4]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b855c: cmp    eax,DWORD PTR [rcx]
    0x21b855e: jl     21b8600
    0x21b8564: mov    rcx,QWORD PTR [rip+0x194dddd]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b856b: cmp    eax,DWORD PTR [rcx]
    0x21b856d: jg     21b8600
    0x21b8573: mov    rcx,QWORD PTR [rsp+0x10]
    0x21b8578: cmp    DWORD PTR [rcx+0xc],0x0
    0x21b857c: je     21b85a0
    0x21b857e: mov    ebp,r12d
    0x21b8581: test   r12d,r12d
    0x21b8584: jne    21b8700
    0x21b858a: mov    rcx,QWORD PTR [rip+0x196366f]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b8591: cmp    eax,DWORD PTR [rcx]
    0x21b8593: je     21b85b2
    0x21b8595: jmp    21b8700
    0x21b859a: nop    WORD PTR [rax+rax*1+0x0]
    0x21b85a0: cmp    r12d,0x1
    0x21b85a4: je     21b860f
    0x21b85a6: mov    ebp,r12d
    0x21b85a9: test   r12d,r12d
    0x21b85ac: jne    21b8700
    0x21b85b2: mov    rax,QWORD PTR [rsp+0x10]
    0x21b85b7: mov    eax,DWORD PTR [rax+0x14]
    0x21b85ba: cmp    eax,0x2
    0x21b85bd: setne  cl
    0x21b85c0: or     cl,BYTE PTR [rsp+0xf]
    0x21b85c4: cmp    cl,0x1
    0x21b85c7: jne    21b8870
    0x21b85cd: test   eax,eax
    0x21b85cf: setne  al
    0x21b85d2: or     al,BYTE PTR [rsp+0xd]
    0x21b85d6: or     al,BYTE PTR [rsp+0xe]
    0x21b85da: cmp    al,0x1
    0x21b85dc: jne    21b8870
    0x21b85e2: mov    rax,QWORD PTR [rsp+0x60]
    0x21b85e7: mov    rax,QWORD PTR [rax]
    0x21b85ea: mov    QWORD PTR [rsp+0x20],rax
    0x21b85ef: xor    ebp,ebp
    0x21b85f1: jmp    21b8744
    0x21b85f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8600: mov    rax,QWORD PTR [rsp+0x18]
    0x21b8605: mov    ecx,eax
    0x21b8607: mov    ebp,r12d
    0x21b860a: jmp    21b874b
    0x21b860f: xor    esi,esi
    0x21b8611: lea    rbx,[rsp+0x30]
    0x21b8616: mov    rdi,rbx
    0x21b8619: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b861e: mov    rdi,QWORD PTR [rsp+0x28]
    0x21b8623: mov    rsi,rbx
    0x21b8626: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21b862b: test   al,al
    0x21b862d: jne    21b864b
    0x21b862f: lea    rdi,[rsp+0x20]
    0x21b8634: mov    rsi,QWORD PTR [rsp+0x58]
    0x21b8639: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21b863e: mov    ebp,0x1
    0x21b8643: test   al,al
    0x21b8645: je     21b8700
    0x21b864b: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b8650: mov    rax,QWORD PTR [rdi]
    0x21b8653: call   QWORD PTR [rax+0xc0]
    0x21b8659: mov    rcx,QWORD PTR [rsp+0x10]
    0x21b865e: mov    edx,DWORD PTR [rcx+0x10]
    0x21b8661: mov    rdi,rax
    0x21b8664: lea    rsi,[rsp+0x48]
    0x21b8669: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21b866e: mov    rbx,rax
    0x21b8671: mov    rdi,rbx
    0x21b8674: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x21b8679: mov    rbp,rax
    0x21b867c: mov    rdi,rbx
    0x21b867f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x21b8684: mov    rbx,rax
    0x21b8687: cmp    rbp,rbx
    0x21b868a: je     21b86cd
    0x21b868c: add    rbx,0xfffffffffffffff8
    0x21b8690: mov    r15b,0x1
    0x21b8693: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b86a0: mov    rdi,rbp
    0x21b86a3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x21b86a8: mov    rcx,QWORD PTR [rsp+0x10]
    0x21b86ad: mov    ecx,DWORD PTR [rcx+0x20]
    0x21b86b0: cmp    eax,ecx
    0x21b86b2: je     21b86b7
    0x21b86b4: xor    r15d,r15d
    0x21b86b7: cmp    rbx,rbp
    0x21b86ba: je     21b86c4
    0x21b86bc: add    rbp,0x8
    0x21b86c0: cmp    eax,ecx
    0x21b86c2: je     21b86a0
    0x21b86c4: mov    ebp,r12d
    0x21b86c7: test   r15b,0x1
    0x21b86cb: je     21b8700
    0x21b86cd: xor    ebp,ebp
    0x21b86cf: xor    esi,esi
    0x21b86d1: lea    rbx,[rsp+0x30]
    0x21b86d6: mov    rdi,rbx
    0x21b86d9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b86de: mov    rdi,QWORD PTR [rsp+0x28]
    0x21b86e3: mov    rsi,rbx
    0x21b86e6: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21b86eb: mov    rcx,QWORD PTR [rsp+0x18]
    0x21b86f0: test   al,al
    0x21b86f2: je     21b874b
    0x21b86f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8700: xor    esi,esi
    0x21b8702: lea    rbx,[rsp+0x30]
    0x21b8707: mov    rdi,rbx
    0x21b870a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b870f: mov    rdi,QWORD PTR [rsp+0x28]
    0x21b8714: mov    rsi,rbx
    0x21b8717: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21b871c: test   al,al
    0x21b871e: je     21b8726
    0x21b8720: mov    ecx,DWORD PTR [rsp+0x50]
    0x21b8724: jmp    21b874b
    0x21b8726: lea    rdi,[rsp+0x20]
    0x21b872b: mov    rsi,QWORD PTR [rsp+0x58]
    0x21b8730: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21b8735: test   al,al
    0x21b8737: je     21b8744
    0x21b8739: mov    rax,QWORD PTR [rsp+0x10]
    0x21b873e: cmp    BYTE PTR [rax+0x28],0x0
    0x21b8742: je     21b8720
    0x21b8744: mov    rax,QWORD PTR [rsp+0x18]
    0x21b8749: mov    ecx,eax
    0x21b874b: mov    DWORD PTR [rsp+0x54],ecx
    0x21b874f: mov    r12,QWORD PTR [rsp+0x10]
    0x21b8754: mov    r15d,ebp
    0x21b8757: cmp    ebp,DWORD PTR [r12+0xc]
    0x21b875c: jg     21b8870
    0x21b8762: cmp    DWORD PTR [r13+0x18],0x5
    0x21b8767: jg     21b8870
    0x21b876d: cmp    DWORD PTR [r12+0x14],0x2
    0x21b8773: jne    21b87d2
    0x21b8775: mov    eax,DWORD PTR [r12+0x24]
    0x21b877a: test   eax,eax
    0x21b877c: je     21b87a6
    0x21b877e: test   eax,eax
    0x21b8780: jle    21b87d2
    0x21b8782: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b8787: mov    rax,QWORD PTR [rdi]
    0x21b878a: lea    rsi,[rsp+0x20]
    0x21b878f: call   QWORD PTR [rax+0xb8]
    0x21b8795: mov    rdi,rax
    0x21b8798: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21b879d: test   al,al
    0x21b879f: je     21b87d2
    0x21b87a1: jmp    21b8870
    0x21b87a6: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b87ab: mov    rax,QWORD PTR [rdi]
    0x21b87ae: lea    rsi,[rsp+0x48]
    0x21b87b3: call   QWORD PTR [rax+0xb8]
    0x21b87b9: mov    rdi,rax
    0x21b87bc: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x21b87c1: test   al,al
    0x21b87c3: jne    21b8870
    0x21b87c9: mov    eax,DWORD PTR [r12+0x24]
    0x21b87ce: test   eax,eax
    0x21b87d0: jg     21b8782
    0x21b87d2: test   r15d,r15d
    0x21b87d5: jle    21b8800
    0x21b87d7: mov    eax,DWORD PTR [r13+0x0]
    0x21b87db: mov    rcx,QWORD PTR [rip+0x196341e]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b87e2: cmp    eax,DWORD PTR [rcx]
    0x21b87e4: je     21b8870
    0x21b87ea: mov    rcx,QWORD PTR [rip+0x19507cf]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b87f1: cmp    eax,DWORD PTR [rcx]
    0x21b87f3: je     21b8870
    0x21b87f5: mov    rcx,QWORD PTR [rip+0x1955a54]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21b87fc: cmp    eax,DWORD PTR [rcx]
    0x21b87fe: je     21b8870
    0x21b8800: cmp    DWORD PTR [r13+0x18],0x0
    0x21b8805: jle    21b8832
    0x21b8807: mov    rbx,r14
    0x21b880a: xor    ebp,ebp
    0x21b880c: nop    DWORD PTR [rax+0x0]
    0x21b8810: mov    rdi,rbx
    0x21b8813: lea    rsi,[rsp+0x20]
    0x21b8818: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21b881d: test   al,al
    0x21b881f: jne    21b8870
    0x21b8821: add    rbp,0x1
    0x21b8825: movsxd rax,DWORD PTR [r13+0x18]
    0x21b8829: add    rbx,0x8
    0x21b882d: cmp    rbp,rax
    0x21b8830: jl     21b8810
    0x21b8832: mov    eax,DWORD PTR [r13+0x0]
    0x21b8836: mov    rcx,QWORD PTR [rip+0x1950783]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b883d: mov    ecx,DWORD PTR [rcx]
    0x21b883f: cmp    eax,ecx
    0x21b8841: jne    21b884e
    0x21b8843: cmp    BYTE PTR [r12+0x2a],0x0
    0x21b8849: setne  dl
    0x21b884c: jmp    21b8850
    0x21b884e: xor    edx,edx
    0x21b8850: mov    bl,BYTE PTR [r12+0x29]
    0x21b8855: test   dl,dl
    0x21b8857: jne    21b83ca
    0x21b885d: test   bl,bl
    0x21b885f: jne    21b83ca
    0x21b8865: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8870: add    r13,0xd0
    0x21b8877: add    r14,0xd0
    0x21b887e: cmp    r13,QWORD PTR [rsp+0x68]
    0x21b8883: jne    21b8510
    0x21b8889: jmp    21b88c8
    0x21b888b: mov    eax,DWORD PTR [rbp+0x8]
    0x21b888e: lea    ecx,[rax-0x1]
    0x21b8891: cmp    ecx,DWORD PTR [rsp+0x18]
    0x21b8895: jae    21b88af
    0x21b8897: cmp    eax,DWORD PTR [rsp+0x18]
    0x21b889b: jne    21b88c8
    0x21b889d: lea    rsi,[rbp+0xc]
    0x21b88a1: mov    rdi,QWORD PTR [rsp+0x28]
    0x21b88a6: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21b88ab: test   al,al
    0x21b88ad: je     21b88c8
    0x21b88af: mov    rax,QWORD PTR [rsp+0x18]
    0x21b88b4: mov    DWORD PTR [rbp+0x8],eax
    0x21b88b7: add    rbp,0xc
    0x21b88bb: mov    rdi,rbp
    0x21b88be: mov    rsi,QWORD PTR [rsp+0x28]
    0x21b88c3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b88c8: add    rsp,0xa8
    0x21b88cf: pop    rbx
    0x21b88d0: pop    r12
    0x21b88d2: pop    r13
    0x21b88d4: pop    r14
    0x21b88d6: pop    r15
    0x21b88d8: pop    rbp
    0x21b88d9: ret
    0x21b88da: mov    rbx,rax
    0x21b88dd: lea    rdi,[rsp+0x70]
    0x21b88e2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21b88e7: mov    rdi,rbx
    0x21b88ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b8200";
}
// XP2 pending 0x21b88f0
bool GameCore::AI::Planning::Instance::IsUnit(GameCore::IDType id) const {
    /* XP2 assembly
    0x21b88f0: push   rbx
    0x21b88f1: mov    ebx,esi
    0x21b88f3: mov    rdi,QWORD PTR [rdi]
    0x21b88f6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b88fb: cmp    eax,ebx
    0x21b88fd: sete   al
    0x21b8900: pop    rbx
    0x21b8901: ret
    */
    throw "TODO: reconstruct 0x21b88f0";
}
// XP2 pending 0x21b8910
bool GameCore::AI::Planning::Instance::CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain, uint distance, GameCore::PlotCoord * goodLocation) const {
    /* XP2 assembly
    0x21b8910: push   r15
    0x21b8912: push   r14
    0x21b8914: push   r13
    0x21b8916: push   r12
    0x21b8918: push   rbx
    0x21b8919: sub    rsp,0x50
    0x21b891d: mov    DWORD PTR [rsp+0x10],edx
    0x21b8921: mov    BYTE PTR [rsp+0xf],cl
    0x21b8925: mov    r14,r9
    0x21b8928: mov    r13,rsi
    0x21b892b: mov    r15,rdi
    0x21b892e: mov    DWORD PTR [rsp+0x14],r8d
    0x21b8933: test   r8d,r8d
    0x21b8936: je     21b89db
    0x21b893c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21b8941: mov    QWORD PTR [rsp+0x18],rax
    0x21b8946: lea    r12,[r15+0x30]
    0x21b894a: mov    rdi,r12
    0x21b894d: call   1f82eb0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b8952: mov    rbx,rax
    0x21b8955: mov    rdi,r12
    0x21b8958: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b895d: lea    rcx,[rsp+0x18]
    0x21b8962: mov    QWORD PTR [rsp+0x20],rcx
    0x21b8967: mov    QWORD PTR [rsp+0x28],r13
    0x21b896c: lea    rcx,[rsp+0x14]
    0x21b8971: mov    QWORD PTR [rsp+0x30],rcx
    0x21b8976: lea    rcx,[rsp+0x10]
    0x21b897b: mov    QWORD PTR [rsp+0x38],rcx
    0x21b8980: lea    rcx,[rsp+0xf]
    0x21b8985: mov    QWORD PTR [rsp+0x40],rcx
    0x21b898a: mov    r13,rax
    0x21b898d: mov    QWORD PTR [rsp+0x48],r15
    0x21b8992: cmp    rbx,r13
    0x21b8995: je     21b89b8
    0x21b8997: lea    r15,[rsp+0x20]
    0x21b899c: nop    DWORD PTR [rax+0x0]
    0x21b89a0: mov    rdi,r15
    0x21b89a3: mov    rsi,rbx
    0x21b89a6: call   21b9590 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const::$_1::operator()(GameCore::AI::Planning::Instance::MoveInformation const&) const>
    0x21b89ab: test   al,al
    0x21b89ad: jne    21b89b8
    0x21b89af: add    rbx,0x10
    0x21b89b3: cmp    r13,rbx
    0x21b89b6: jne    21b89a0
    0x21b89b8: mov    rdi,r12
    0x21b89bb: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b89c0: cmp    rbx,rax
    0x21b89c3: je     21b8a54
    0x21b89c9: test   r14,r14
    0x21b89cc: je     21b89d4
    0x21b89ce: mov    rax,QWORD PTR [rbx]
    0x21b89d1: mov    QWORD PTR [r14],rax
    0x21b89d4: mov    al,0x1
    0x21b89d6: jmp    21b8a56
    0x21b89db: add    r15,0x30
    0x21b89df: mov    rdi,r15
    0x21b89e2: call   1f82eb0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b89e7: mov    rbx,rax
    0x21b89ea: mov    rdi,r15
    0x21b89ed: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b89f2: mov    QWORD PTR [rsp+0x20],r13
    0x21b89f7: mov    r12,rax
    0x21b89fa: lea    rax,[rsp+0x10]
    0x21b89ff: mov    QWORD PTR [rsp+0x28],rax
    0x21b8a04: lea    rax,[rsp+0xf]
    0x21b8a09: mov    QWORD PTR [rsp+0x30],rax
    0x21b8a0e: cmp    rbx,r12
    0x21b8a11: je     21b8a38
    0x21b8a13: lea    r13,[rsp+0x20]
    0x21b8a18: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b8a20: mov    rdi,r13
    0x21b8a23: mov    rsi,rbx
    0x21b8a26: call   21b9530 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const::$_0::operator()(GameCore::AI::Planning::Instance::MoveInformation const&) const>
    0x21b8a2b: test   al,al
    0x21b8a2d: jne    21b8a38
    0x21b8a2f: add    rbx,0x10
    0x21b8a33: cmp    r12,rbx
    0x21b8a36: jne    21b8a20
    0x21b8a38: mov    rdi,r15
    0x21b8a3b: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b8a40: cmp    rbx,rax
    0x21b8a43: je     21b8a54
    0x21b8a45: mov    al,0x1
    0x21b8a47: test   r14,r14
    0x21b8a4a: je     21b8a56
    0x21b8a4c: mov    rcx,QWORD PTR [rbx]
    0x21b8a4f: mov    QWORD PTR [r14],rcx
    0x21b8a52: jmp    21b8a56
    0x21b8a54: xor    eax,eax
    0x21b8a56: add    rsp,0x50
    0x21b8a5a: pop    rbx
    0x21b8a5b: pop    r12
    0x21b8a5d: pop    r13
    0x21b8a5f: pop    r14
    0x21b8a61: pop    r15
    0x21b8a63: ret
    */
    throw "TODO: reconstruct 0x21b8910";
}
// XP2 pending 0x21b8a70
bool GameCore::AI::Planning::Instance::TurnsTo(const GameCore::PlotCoord & location, uint & numTurns, GameCore::FixedPoint & movesLeft) const {
    /* XP2 assembly
    0x21b8a70: push   rbp
    0x21b8a71: push   r15
    0x21b8a73: push   r14
    0x21b8a75: push   r13
    0x21b8a77: push   r12
    0x21b8a79: push   rbx
    0x21b8a7a: push   rax
    0x21b8a7b: mov    r14,rcx
    0x21b8a7e: mov    r15,rdx
    0x21b8a81: mov    rbp,rsi
    0x21b8a84: mov    r12,rdi
    0x21b8a87: add    r12,0x30
    0x21b8a8b: mov    rdi,r12
    0x21b8a8e: call   1f82eb0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b8a93: mov    rbx,rax
    0x21b8a96: mov    rdi,r12
    0x21b8a99: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b8a9e: mov    r13,rax
    0x21b8aa1: mov    QWORD PTR [rsp],rbp
    0x21b8aa5: cmp    rbx,r13
    0x21b8aa8: je     21b8ac8
    0x21b8aaa: mov    rbp,rsp
    0x21b8aad: nop    DWORD PTR [rax]
    0x21b8ab0: mov    rdi,rbp
    0x21b8ab3: mov    rsi,rbx
    0x21b8ab6: call   21b9680 <GameCore::AI::Planning::Instance::TurnsTo(GameCore::PlotCoord const&, unsigned int&, FixedPointT<8u>&) const::$_2::operator()(GameCore::AI::Planning::Instance::MoveInformation const&) const>
    0x21b8abb: test   al,al
    0x21b8abd: jne    21b8ac8
    0x21b8abf: add    rbx,0x10
    0x21b8ac3: cmp    r13,rbx
    0x21b8ac6: jne    21b8ab0
    0x21b8ac8: mov    rdi,r12
    0x21b8acb: call   1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b8ad0: cmp    rbx,rax
    0x21b8ad3: je     21b8aee
    0x21b8ad5: mov    eax,DWORD PTR [rbx+0x8]
    0x21b8ad8: mov    DWORD PTR [r15],eax
    0x21b8adb: add    rbx,0xc
    0x21b8adf: mov    rdi,r14
    0x21b8ae2: mov    rsi,rbx
    0x21b8ae5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b8aea: mov    al,0x1
    0x21b8aec: jmp    21b8af0
    0x21b8aee: xor    eax,eax
    0x21b8af0: add    rsp,0x8
    0x21b8af4: pop    rbx
    0x21b8af5: pop    r12
    0x21b8af7: pop    r13
    0x21b8af9: pop    r14
    0x21b8afb: pop    r15
    0x21b8afd: pop    rbp
    0x21b8afe: ret
    */
    throw "TODO: reconstruct 0x21b8a70";
}
// XP2 pending 0x21a36f0
bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    /* XP2 assembly
    0x21a36f0: mov    al,BYTE PTR [rdi+0x60]
    0x21a36f3: ret
    */
    throw "TODO: reconstruct 0x21a36f0";
}
// XP2 pending 0x294a970
bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    /* XP2 assembly
    0x294a970: mov    al,0x1
    0x294a972: ret
    */
    throw "TODO: reconstruct 0x294a970";
}
// XP2 pending 0x213ca10
GameCore::AI::Planning::Instance::const_iterator GameCore::AI::Planning::Instance::begin() const {
    /* XP2 assembly
    0x213ca10: add    rdi,0x30
    0x213ca14: jmp    1f82eb0 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x213ca10";
}
// XP2 pending 0x213ca20
GameCore::AI::Planning::Instance::const_iterator GameCore::AI::Planning::Instance::end() const {
    /* XP2 assembly
    0x213ca20: add    rdi,0x30
    0x213ca24: jmp    1f99e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x213ca20";
}
// XP2 pending 0x21b9d90
size_t GameCore::AI::Planning::Instance::size() const {
    /* XP2 assembly
    0x21b9d90: push   rax
    0x21b9d91: add    rdi,0x30
    0x21b9d95: call   1eb8e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b9d9a: mov    eax,eax
    0x21b9d9c: pop    rcx
    0x21b9d9d: ret
    */
    throw "TODO: reconstruct 0x21b9d90";
}
// XP2 pending 0x21b9d80
const GameCore::Unit::Instance * GameCore::AI::Planning::Instance::GetUnit() const {
    /* XP2 assembly
    0x21b9d80: mov    rax,QWORD PTR [rdi]
    0x21b9d83: ret
    */
    throw "TODO: reconstruct 0x21b9d80";
}
// XP2 pending 0x21a39d0
const GameCore::AI::Planning::Instance::TargetPlanning & GameCore::AI::Planning::Instance::GetPotentialTargets() const {
    /* XP2 assembly
    0x21a39d0: lea    rax,[rdi+0x48]
    0x21a39d4: ret
    */
    throw "TODO: reconstruct 0x21a39d0";
}
// XP2 pending 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    /* XP2 assembly
    0x21b8b00: push   rbp
    0x21b8b01: push   r15
    0x21b8b03: push   r14
    0x21b8b05: push   r12
    0x21b8b07: push   rbx
    0x21b8b08: sub    rsp,0x10
    0x21b8b0c: mov    r12d,edx
    0x21b8b0f: mov    rbp,rsi
    0x21b8b12: mov    r14,rdi
    0x21b8b15: add    r14,0x48
    0x21b8b19: mov    rdi,r14
    0x21b8b1c: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b8b21: mov    rbx,rax
    0x21b8b24: mov    rdi,r14
    0x21b8b27: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b8b2c: mov    QWORD PTR [rsp],rbp
    0x21b8b30: mov    r15,rax
    0x21b8b33: mov    DWORD PTR [rsp+0x8],r12d
    0x21b8b38: cmp    rbx,r15
    0x21b8b3b: je     21b8b5b
    0x21b8b3d: mov    r12,rsp
    0x21b8b40: mov    rdi,r12
    0x21b8b43: mov    rsi,rbx
    0x21b8b46: call   21b9690 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const::$_3::operator()(GameCore::AI::Planning::Instance::TargetInformation const&) const>
    0x21b8b4b: test   al,al
    0x21b8b4d: jne    21b8b5b
    0x21b8b4f: add    rbx,0xd0
    0x21b8b56: cmp    r15,rbx
    0x21b8b59: jne    21b8b40
    0x21b8b5b: mov    rdi,r14
    0x21b8b5e: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b8b63: xor    ecx,ecx
    0x21b8b65: cmp    rbx,rax
    0x21b8b68: cmovne rcx,rbx
    0x21b8b6c: mov    rax,rcx
    0x21b8b6f: add    rsp,0x10
    0x21b8b73: pop    rbx
    0x21b8b74: pop    r12
    0x21b8b76: pop    r14
    0x21b8b78: pop    r15
    0x21b8b7a: pop    rbp
    0x21b8b7b: ret
    */
    throw "TODO: reconstruct 0x21b8b00";
}
// XP2 pending 0x21b7820
AutoVariableString GameCore::AI::Planning::Instance::toString() const {
    /* XP2 assembly
    0x21b7820: push   rbp
    0x21b7821: push   r15
    0x21b7823: push   r14
    0x21b7825: push   r12
    0x21b7827: push   rbx
    0x21b7828: mov    rbx,rsi
    0x21b782b: mov    r14,rdi
    0x21b782e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b7833: mov    esi,0x200
    0x21b7838: mov    rdi,r14
    0x21b783b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b7840: mov    rdi,QWORD PTR [rbx]
    0x21b7843: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b7848: mov    r15d,eax
    0x21b784b: mov    rdi,QWORD PTR [rbx]
    0x21b784e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b7853: mov    r12d,eax
    0x21b7856: lea    rdi,[rbx+0x30]
    0x21b785a: call   1eb8e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b785f: mov    ebp,eax
    0x21b7861: add    rbx,0x48
    0x21b7865: mov    rdi,rbx
    0x21b7868: call   1e0a370 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b786d: mov    ebx,eax
    0x21b786f: lea    rsi,[rip+0xc7a801]        # 2e32077 <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x27>
    0x21b7876: xor    eax,eax
    0x21b7878: mov    rdi,r14
    0x21b787b: mov    edx,r15d
    0x21b787e: mov    ecx,r12d
    0x21b7881: mov    r8d,ebp
    0x21b7884: mov    r9d,ebx
    0x21b7887: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b788c: mov    rax,r14
    0x21b788f: pop    rbx
    0x21b7890: pop    r12
    0x21b7892: pop    r14
    0x21b7894: pop    r15
    0x21b7896: pop    rbp
    0x21b7897: ret
    0x21b7898: mov    rbx,rax
    0x21b789b: mov    rdi,r14
    0x21b789e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b78a3: mov    rdi,rbx
    0x21b78a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b7820";
}
// XP2 pending 0x21b7d20
void GameCore::AI::Planning::Instance::DoCombatSimulations() {
    /* XP2 assembly
    0x21b7d20: push   rbp
    0x21b7d21: push   r15
    0x21b7d23: push   r14
    0x21b7d25: push   r13
    0x21b7d27: push   r12
    0x21b7d29: push   rbx
    0x21b7d2a: sub    rsp,0xfc8
    0x21b7d31: mov    r13,rdi
    0x21b7d34: lea    r15,[r13+0x48]
    0x21b7d38: mov    rdi,r15
    0x21b7d3b: call   1e1b1d0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7d40: mov    rbx,rax
    0x21b7d43: mov    rdi,r15
    0x21b7d46: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b7d4b: cmp    rbx,rax
    0x21b7d4e: je     21b81bc
    0x21b7d54: xor    ecx,ecx
    0x21b7d56: cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7d60: add    ecx,DWORD PTR [rbx+0x18]
    0x21b7d63: add    rbx,0xd0
    0x21b7d6a: cmp    rax,rbx
    0x21b7d6d: jne    21b7d60
    0x21b7d6f: test   ecx,ecx
    0x21b7d71: je     21b81bc
    0x21b7d77: mov    rdi,r15
    0x21b7d7a: call   1e1b1d0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7d7f: mov    rbx,rax
    0x21b7d82: mov    rdi,r15
    0x21b7d85: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b7d8a: cmp    rbx,rax
    0x21b7d8d: je     21b81bc
    0x21b7d93: mov    r12,rbx
    0x21b7d96: add    r12,0x1c
    0x21b7d9a: lea    rbp,[rsp+0x20]
    0x21b7d9f: nop
    0x21b7da0: mov    eax,DWORD PTR [rbx+0x18]
    0x21b7da3: test   eax,eax
    0x21b7da5: jle    21b819d
    0x21b7dab: xor    ecx,ecx
    0x21b7dad: nop    DWORD PTR [rax]
    0x21b7db0: mov    DWORD PTR [rbx+rcx*4+0x64],0x0
    0x21b7db8: mov    DWORD PTR [rbx+rcx*4+0x7c],0x0
    0x21b7dc0: mov    BYTE PTR [rbx+rcx*1+0xc4],0x0
    0x21b7dc8: mov    DWORD PTR [rbx+rcx*4+0x94],0x0
    0x21b7dd3: mov    DWORD PTR [rbx+rcx*4+0xac],0x0
    0x21b7dde: add    rcx,0x1
    0x21b7de2: cmp    rax,rcx
    0x21b7de5: jne    21b7db0
    0x21b7de7: mov    rdi,rbp
    0x21b7dea: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21b7def: mov    rdx,QWORD PTR [r13+0x0]
    0x21b7df3: xor    esi,esi
    0x21b7df5: mov    rdi,rbp
    0x21b7df8: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b7dfd: mov    eax,DWORD PTR [rbx]
    0x21b7dff: mov    rcx,QWORD PTR [rip+0x1963dfa]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b7e06: cmp    eax,DWORD PTR [rcx]
    0x21b7e08: jl     21b7e70
    0x21b7e0a: mov    rcx,QWORD PTR [rip+0x194e537]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b7e11: cmp    eax,DWORD PTR [rcx]
    0x21b7e13: jg     21b7e70
    0x21b7e15: lea    rdi,[rbx+0x8]
    0x21b7e19: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x21b7e1e: mov    rbp,rax
    0x21b7e21: test   rbp,rbp
    0x21b7e24: je     21b8190
    0x21b7e2a: mov    rdi,rbp
    0x21b7e2d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21b7e32: test   al,al
    0x21b7e34: jne    21b8190
    0x21b7e3a: mov    esi,0x1
    0x21b7e3f: lea    rdi,[rsp+0x20]
    0x21b7e44: mov    rdx,rbp
    0x21b7e47: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b7e4c: mov    rdi,rbp
    0x21b7e4f: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x21b7e54: mov    r14d,eax
    0x21b7e57: mov    rdi,rbp
    0x21b7e5a: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x21b7e5f: jmp    21b7ec3
    0x21b7e61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7e70: mov    rcx,QWORD PTR [rip+0x195c2a1]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b7e77: cmp    eax,DWORD PTR [rcx]
    0x21b7e79: jne    21b8190
    0x21b7e7f: lea    rdi,[rbx+0x8]
    0x21b7e83: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x21b7e88: mov    rbp,rax
    0x21b7e8b: test   rbp,rbp
    0x21b7e8e: je     21b8190
    0x21b7e94: mov    esi,0x1
    0x21b7e99: lea    rdi,[rsp+0x20]
    0x21b7e9e: mov    rdx,rbp
    0x21b7ea1: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21b7ea6: mov    esi,0x5e97d629
    0x21b7eab: mov    rdi,rbp
    0x21b7eae: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x21b7eb3: mov    r14d,eax
    0x21b7eb6: mov    esi,0x5e97d629
    0x21b7ebb: mov    rdi,rbp
    0x21b7ebe: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x21b7ec3: sub    r14d,eax
    0x21b7ec6: lea    rbp,[rsp+0x20]
    0x21b7ecb: lea    rsi,[rbx+0x10]
    0x21b7ecf: mov    rdi,rbp
    0x21b7ed2: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x21b7ed7: mov    rdi,rbp
    0x21b7eda: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21b7edf: mov    esi,0x40
    0x21b7ee4: mov    rdi,rbp
    0x21b7ee7: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x21b7eec: mov    esi,0x1
    0x21b7ef1: mov    edx,0x1
    0x21b7ef6: mov    rdi,rbp
    0x21b7ef9: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21b7efe: mov    QWORD PTR [rsp+0x10],r15
    0x21b7f03: mov    r15,r13
    0x21b7f06: mov    esi,0x1
    0x21b7f0b: mov    rdi,rbp
    0x21b7f0e: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f13: mov    r13d,eax
    0x21b7f16: mov    esi,0x1
    0x21b7f1b: mov    rdi,rbp
    0x21b7f1e: call   1e0cec0 <GameCore::Combat::Results::GetDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f23: cmp    r13d,eax
    0x21b7f26: cmovl  r13d,eax
    0x21b7f2a: mov    eax,DWORD PTR [rbx]
    0x21b7f2c: mov    rcx,QWORD PTR [rip+0x195631d]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21b7f33: cmp    eax,DWORD PTR [rcx]
    0x21b7f35: mov    edx,0x96
    0x21b7f3a: cmove  r13d,edx
    0x21b7f3e: mov    rcx,QWORD PTR [rip+0x1963cbb]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x21b7f45: cmp    eax,DWORD PTR [rcx]
    0x21b7f47: cmove  r13d,edx
    0x21b7f4b: xor    esi,esi
    0x21b7f4d: mov    rdi,rbp
    0x21b7f50: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b7f55: mov    rdi,rbp
    0x21b7f58: mov    ebp,eax
    0x21b7f5a: call   1e53970 <GameCore::Combat::Results::GetType() const@plt>
    0x21b7f5f: cmp    eax,0x5e2f7468
    0x21b7f64: je     21b7f93
    0x21b7f66: cvtsi2ss xmm0,r14d
    0x21b7f6b: mulss  xmm0,DWORD PTR [rip+0xc443d5]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21b7f73: cvttss2si eax,xmm0
    0x21b7f77: mov    ecx,DWORD PTR [rbx]
    0x21b7f79: mov    rdx,QWORD PTR [rip+0x19562d0]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x21b7f80: cmp    ecx,DWORD PTR [rdx]
    0x21b7f82: cmove  r13d,eax
    0x21b7f86: mov    rdx,QWORD PTR [rip+0x1951033]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b7f8d: cmp    ecx,DWORD PTR [rdx]
    0x21b7f8f: cmove  r13d,eax
    0x21b7f93: mov    DWORD PTR [rbx+0x64],r13d
    0x21b7f97: mov    DWORD PTR [rbx+0x7c],ebp
    0x21b7f9a: cmp    r13d,r14d
    0x21b7f9d: setge  BYTE PTR [rbx+0xc4]
    0x21b7fa4: mov    r13,r15
    0x21b7fa7: jle    21b7fae
    0x21b7fa9: mov    BYTE PTR [r13+0x60],0x1
    0x21b7fae: cmp    DWORD PTR [rbx+0x18],0x2
    0x21b7fb2: mov    r15,QWORD PTR [rsp+0x10]
    0x21b7fb7: lea    rbp,[rsp+0x20]
    0x21b7fbc: jb     21b8009
    0x21b7fbe: mov    eax,0xc5
    0x21b7fc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7fd0: mov    ecx,DWORD PTR [rbx+rax*4-0x2b0]
    0x21b7fd7: mov    edx,DWORD PTR [rbx+rax*4-0x298]
    0x21b7fde: mov    DWORD PTR [rbx+rax*4-0x2ac],ecx
    0x21b7fe5: mov    DWORD PTR [rbx+rax*4-0x294],edx
    0x21b7fec: movzx  ecx,BYTE PTR [rbx+rax*1-0x1]
    0x21b7ff1: mov    BYTE PTR [rbx+rax*1],cl
    0x21b7ff4: mov    ecx,DWORD PTR [rbx+0x18]
    0x21b7ff7: lea    rdx,[rax+0x1]
    0x21b7ffb: add    rax,0xffffffffffffff3d
    0x21b8001: cmp    rax,rcx
    0x21b8004: mov    rax,rdx
    0x21b8007: jb     21b7fd0
    0x21b8009: mov    eax,DWORD PTR [rbx]
    0x21b800b: mov    rcx,QWORD PTR [rip+0x1950fae]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21b8012: cmp    eax,DWORD PTR [rcx]
    0x21b8014: jne    21b802f
    0x21b8016: mov    rdi,QWORD PTR [r13+0x0]
    0x21b801a: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21b801f: mov    rdi,rax
    0x21b8022: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x21b8027: test   eax,eax
    0x21b8029: setg   sil
    0x21b802d: jmp    21b8031
    0x21b802f: xor    esi,esi
    0x21b8031: mov    eax,DWORD PTR [rbx]
    0x21b8033: mov    rcx,QWORD PTR [rip+0x196803e]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21b803a: cmp    eax,DWORD PTR [rcx]
    0x21b803c: setge  dl
    0x21b803f: mov    rcx,QWORD PTR [rip+0x194e302]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21b8046: cmp    eax,DWORD PTR [rcx]
    0x21b8048: setle  cl
    0x21b804b: test   sil,sil
    0x21b804e: jne    21b80c2
    0x21b8050: and    dl,cl
    0x21b8052: jne    21b80c2
    0x21b8054: mov    rcx,QWORD PTR [rip+0x195c0bd]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21b805b: cmp    eax,DWORD PTR [rcx]
    0x21b805d: jne    21b8190
    0x21b8063: mov    esi,0x1
    0x21b8068: lea    rdi,[rsp+0x20]
    0x21b806d: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b8072: xor    edx,edx
    0x21b8074: mov    rdi,rsp
    0x21b8077: mov    rsi,rax
    0x21b807a: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x21b807f: xor    esi,esi
    0x21b8081: lea    rbp,[rsp+0x18]
    0x21b8086: mov    rdi,rbp
    0x21b8089: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b808e: mov    rdi,rsp
    0x21b8091: mov    rsi,rbp
    0x21b8094: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21b8099: test   al,al
    0x21b809b: jne    21b8190
    0x21b80a1: mov    esi,0x1
    0x21b80a6: lea    rbp,[rsp+0x20]
    0x21b80ab: mov    rdi,rbp
    0x21b80ae: call   1f36f10 <GameCore::Combat::Results::GetDistrict(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b80b3: xor    esi,esi
    0x21b80b5: mov    rdi,rbp
    0x21b80b8: mov    rdx,rax
    0x21b80bb: call   1e9a570 <GameCore::Combat::Results::SetDistrict(GameCore::Combat::CombatMemberTypes, GameCore::District::Instance*)@plt>
    0x21b80c0: jmp    21b80dc
    0x21b80c2: mov    esi,0x1
    0x21b80c7: mov    rdi,rbp
    0x21b80ca: call   1e6d1a0 <GameCore::Combat::Results::GetUnit(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b80cf: xor    esi,esi
    0x21b80d1: mov    rdi,rbp
    0x21b80d4: mov    rdx,rax
    0x21b80d7: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b80dc: mov    rdx,QWORD PTR [r13+0x0]
    0x21b80e0: mov    esi,0x1
    0x21b80e5: mov    rdi,rbp
    0x21b80e8: call   1ef2640 <GameCore::Combat::Results::SetUnit(GameCore::Combat::CombatMemberTypes, GameCore::Unit::Instance*)@plt>
    0x21b80ed: cmp    DWORD PTR [rbx+0x18],0x0
    0x21b80f1: je     21b8190
    0x21b80f7: mov    r14,r12
    0x21b80fa: xor    ebp,ebp
    0x21b80fc: mov    QWORD PTR [rsp+0x8],r12
    0x21b8101: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b8110: mov    r12,r15
    0x21b8113: mov    r15,r13
    0x21b8116: lea    r13,[rsp+0x20]
    0x21b811b: mov    rdi,r13
    0x21b811e: mov    rsi,r14
    0x21b8121: call   1f49ae0 <GameCore::Combat::Results::SetLocation(GameCore::PlotCoord const&)@plt>
    0x21b8126: mov    rdi,r13
    0x21b8129: call   1ea7a40 <GameCore::Combat::Manager::SetCombatTypeFromMembers(GameCore::Combat::Results*)@plt>
    0x21b812e: mov    esi,0x40
    0x21b8133: mov    rdi,r13
    0x21b8136: call   1eb4240 <GameCore::Combat::Manager::AddSupportMembers(GameCore::Combat::Results*, unsigned int)@plt>
    0x21b813b: mov    esi,0x1
    0x21b8140: mov    edx,0x1
    0x21b8145: mov    rdi,r13
    0x21b8148: call   1f58060 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::Combat::Results*, bool, bool)@plt>
    0x21b814d: mov    esi,0x1
    0x21b8152: mov    rdi,r13
    0x21b8155: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b815a: mov    DWORD PTR [rbx+rbp*4+0x94],eax
    0x21b8161: xor    esi,esi
    0x21b8163: mov    rdi,r13
    0x21b8166: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21b816b: mov    DWORD PTR [rbx+rbp*4+0xac],eax
    0x21b8172: add    rbp,0x1
    0x21b8176: mov    eax,DWORD PTR [rbx+0x18]
    0x21b8179: add    r14,0x8
    0x21b817d: cmp    rbp,rax
    0x21b8180: mov    r13,r15
    0x21b8183: mov    r15,r12
    0x21b8186: mov    r12,QWORD PTR [rsp+0x8]
    0x21b818b: jb     21b8110
    0x21b818d: nop    DWORD PTR [rax]
    0x21b8190: lea    rbp,[rsp+0x20]
    0x21b8195: mov    rdi,rbp
    0x21b8198: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21b819d: add    rbx,0xd0
    0x21b81a4: mov    rdi,r15
    0x21b81a7: call   1e9c830 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b81ac: add    r12,0xd0
    0x21b81b3: cmp    rbx,rax
    0x21b81b6: jne    21b7da0
    0x21b81bc: add    rsp,0xfc8
    0x21b81c3: pop    rbx
    0x21b81c4: pop    r12
    0x21b81c6: pop    r13
    0x21b81c8: pop    r14
    0x21b81ca: pop    r15
    0x21b81cc: pop    rbp
    0x21b81cd: ret
    0x21b81ce: jmp    21b81e0
    0x21b81d0: jmp    21b81e0
    0x21b81d2: jmp    21b81e0
    0x21b81d4: jmp    21b81e0
    0x21b81d6: jmp    21b81e0
    0x21b81d8: jmp    21b81e0
    0x21b81da: jmp    21b81e0
    0x21b81dc: jmp    21b81e0
    0x21b81de: jmp    21b81e0
    0x21b81e0: mov    rbx,rax
    0x21b81e3: lea    rdi,[rsp+0x20]
    0x21b81e8: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21b81ed: mov    rdi,rbx
    0x21b81f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b7d20";
}
// XP2 pending 0x21b7c50
void GameCore::AI::Planning::Instance::UpdateCachedValues() {
    /* XP2 assembly
    0x21b7c50: push   rbx
    0x21b7c51: mov    rbx,rdi
    0x21b7c54: mov    rdi,QWORD PTR [rbx]
    0x21b7c57: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x21b7c5c: mov    DWORD PTR [rbx+0x10],eax
    0x21b7c5f: mov    rdi,QWORD PTR [rbx]
    0x21b7c62: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21b7c67: mov    DWORD PTR [rbx+0x14],eax
    0x21b7c6a: mov    rdi,QWORD PTR [rbx]
    0x21b7c6d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21b7c72: mov    rax,QWORD PTR [rax]
    0x21b7c75: mov    QWORD PTR [rbx+0x18],rax
    0x21b7c79: mov    rdi,QWORD PTR [rbx]
    0x21b7c7c: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21b7c81: mov    DWORD PTR [rbx+0x20],eax
    0x21b7c84: mov    rdi,QWORD PTR [rbx]
    0x21b7c87: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21b7c8c: mov    DWORD PTR [rbx+0x24],eax
    0x21b7c8f: mov    rdi,QWORD PTR [rbx]
    0x21b7c92: call   1e538e0 <GameCore::Unit::Instance::GetCanAttackAfterMoving() const@plt>
    0x21b7c97: mov    BYTE PTR [rbx+0x28],al
    0x21b7c9a: mov    rdi,QWORD PTR [rbx]
    0x21b7c9d: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x21b7ca2: mov    BYTE PTR [rbx+0x29],al
    0x21b7ca5: mov    rdi,QWORD PTR [rbx]
    0x21b7ca8: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x21b7cad: mov    rdi,rax
    0x21b7cb0: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x21b7cb5: test   eax,eax
    0x21b7cb7: setg   BYTE PTR [rbx+0x2a]
    0x21b7cbb: pop    rbx
    0x21b7cbc: ret
    */
    throw "TODO: reconstruct 0x21b7c50";
}
// XP2 pending 0x21b7a90
void GameCore::AI::Planning::Instance::SetupTargets(const GameCore::AI::Targets & targets) {
    /* XP2 assembly
    0x21b7a90: push   rbp
    0x21b7a91: push   r15
    0x21b7a93: push   r14
    0x21b7a95: push   r13
    0x21b7a97: push   r12
    0x21b7a99: push   rbx
    0x21b7a9a: sub    rsp,0xe8
    0x21b7aa1: mov    rbx,rsi
    0x21b7aa4: mov    rbp,rdi
    0x21b7aa7: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b7aab: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x21b7ab0: mov    r14d,eax
    0x21b7ab3: imul   r14d,DWORD PTR [rbp+0x8]
    0x21b7ab8: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b7abc: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21b7ac1: mov    r13d,eax
    0x21b7ac4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x21b7ac9: mov    r12,rax
    0x21b7acc: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b7ad0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21b7ad5: lea    rdi,[rsp+0x8]
    0x21b7ada: mov    rsi,rax
    0x21b7add: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21b7ae2: add    rbp,0x48
    0x21b7ae6: mov    QWORD PTR [rsp],rbp
    0x21b7aea: mov    rdi,rbp
    0x21b7aed: call   1f9a3c0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b7af2: mov    rdi,rbx
    0x21b7af5: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x21b7afa: mov    rdi,rax
    0x21b7afd: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x21b7b02: test   eax,eax
    0x21b7b04: je     21b7c04
    0x21b7b0a: mov    rdi,rbx
    0x21b7b0d: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21b7b12: mov    rbp,rax
    0x21b7b15: mov    rdi,rbx
    0x21b7b18: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21b7b1d: mov    r15,rax
    0x21b7b20: cmp    rbp,r15
    0x21b7b23: je     21b7c04
    0x21b7b29: mov    QWORD PTR [rsp+0x10],rbx
    0x21b7b2e: add    r13d,r14d
    0x21b7b31: sub    r15,rbp
    0x21b7b34: add    rbp,0x4
    0x21b7b38: xor    r14d,r14d
    0x21b7b3b: lea    rbx,[rsp+0x8]
    0x21b7b40: mov    rdi,r12
    0x21b7b43: mov    rsi,rbx
    0x21b7b46: mov    rdx,rbp
    0x21b7b49: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21b7b4e: xor    ecx,ecx
    0x21b7b50: cmp    eax,r13d
    0x21b7b53: setle  cl
    0x21b7b56: add    r14d,ecx
    0x21b7b59: add    rbp,0x28
    0x21b7b5d: add    r15,0xffffffffffffffd8
    0x21b7b61: jne    21b7b40
    0x21b7b63: test   r14d,r14d
    0x21b7b66: mov    rbp,QWORD PTR [rsp+0x10]
    0x21b7b6b: je     21b7c04
    0x21b7b71: mov    esi,r14d
    0x21b7b74: mov    rdi,QWORD PTR [rsp]
    0x21b7b78: call   1e13430 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21b7b7d: mov    rdi,rbp
    0x21b7b80: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21b7b85: mov    rbx,rax
    0x21b7b88: mov    rdi,rbp
    0x21b7b8b: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21b7b90: mov    rbp,rax
    0x21b7b93: cmp    rbx,rbp
    0x21b7b96: je     21b7c04
    0x21b7b98: sub    rbp,rbx
    0x21b7b9b: add    rbx,0x10
    0x21b7b9f: lea    r15,[rsp+0x18]
    0x21b7ba4: mov    r14,QWORD PTR [rsp]
    0x21b7ba8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b7bb0: lea    rdx,[rbx-0xc]
    0x21b7bb4: mov    rdi,r12
    0x21b7bb7: lea    rsi,[rsp+0x8]
    0x21b7bbc: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21b7bc1: cmp    eax,r13d
    0x21b7bc4: jg     21b7bfa
    0x21b7bc6: mov    rdi,r15
    0x21b7bc9: call   1e0b0e0 <GameCore::AI::Planning::Instance::TargetInformation::TargetInformation()@plt>
    0x21b7bce: mov    rdi,r14
    0x21b7bd1: mov    rsi,r15
    0x21b7bd4: call   1f43080 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Planning::Instance::TargetInformation&&)@plt>
    0x21b7bd9: mov    rdi,r14
    0x21b7bdc: call   1f82090 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x21b7be1: mov    ecx,DWORD PTR [rbx-0x10]
    0x21b7be4: mov    DWORD PTR [rax],ecx
    0x21b7be6: mov    rcx,QWORD PTR [rbx-0xc]
    0x21b7bea: mov    QWORD PTR [rax+0x10],rcx
    0x21b7bee: lea    rdi,[rax+0x8]
    0x21b7bf2: mov    rsi,rbx
    0x21b7bf5: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21b7bfa: add    rbx,0x28
    0x21b7bfe: add    rbp,0xffffffffffffffd8
    0x21b7c02: jne    21b7bb0
    0x21b7c04: add    rsp,0xe8
    0x21b7c0b: pop    rbx
    0x21b7c0c: pop    r12
    0x21b7c0e: pop    r13
    0x21b7c10: pop    r14
    0x21b7c12: pop    r15
    0x21b7c14: pop    rbp
    0x21b7c15: ret
    */
    throw "TODO: reconstruct 0x21b7a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::MoveInformation
// XP2 pending 0x21ba120
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation(GameCore::AI::Planning::Instance::MoveInformation &&) {
    /* XP2 assembly
    0x21ba120: push   r14
    0x21ba122: push   rbx
    0x21ba123: push   rax
    0x21ba124: mov    r14,rsi
    0x21ba127: mov    rbx,rdi
    0x21ba12a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba12f: mov    eax,DWORD PTR [r14+0x8]
    0x21ba133: mov    DWORD PTR [rbx+0x8],eax
    0x21ba136: add    rbx,0xc
    0x21ba13a: add    r14,0xc
    0x21ba13e: mov    rdi,rbx
    0x21ba141: mov    rsi,r14
    0x21ba144: add    rsp,0x8
    0x21ba148: pop    rbx
    0x21ba149: pop    r14
    0x21ba14b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x21ba120";
}
// XP2 pending 0x21ba370
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation() {
    /* XP2 assembly
    0x21ba370: push   rbx
    0x21ba371: mov    rbx,rdi
    0x21ba374: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21ba379: add    rbx,0xc
    0x21ba37d: mov    rdi,rbx
    0x21ba380: pop    rbx
    0x21ba381: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x21ba370";
}
// XP2 pending 0x21bbfa0
GameCore::AI::Planning::Instance::MoveInformation::MoveInformation(const GameCore::AI::Planning::Instance::MoveInformation &) {
    /* XP2 assembly
    0x21bbfa0: push   r14
    0x21bbfa2: push   rbx
    0x21bbfa3: push   rax
    0x21bbfa4: mov    r14,rsi
    0x21bbfa7: mov    rbx,rdi
    0x21bbfaa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21bbfaf: mov    eax,DWORD PTR [r14+0x8]
    0x21bbfb3: mov    DWORD PTR [rbx+0x8],eax
    0x21bbfb6: add    rbx,0xc
    0x21bbfba: add    r14,0xc
    0x21bbfbe: mov    rdi,rbx
    0x21bbfc1: mov    rsi,r14
    0x21bbfc4: add    rsp,0x8
    0x21bbfc8: pop    rbx
    0x21bbfc9: pop    r14
    0x21bbfcb: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x21bbfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Instance::TargetInformation
// XP2 pending 0x21ba290
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(GameCore::AI::Planning::Instance::TargetInformation &&) {
    /* XP2 assembly
    0x21ba290: push   r15
    0x21ba292: push   r14
    0x21ba294: push   r13
    0x21ba296: push   r12
    0x21ba298: push   rbx
    0x21ba299: mov    r15,rsi
    0x21ba29c: mov    r14,rdi
    0x21ba29f: mov    eax,DWORD PTR [r15]
    0x21ba2a2: mov    DWORD PTR [r14],eax
    0x21ba2a5: lea    rdi,[r14+0x8]
    0x21ba2a9: lea    rsi,[r15+0x8]
    0x21ba2ad: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21ba2b2: lea    rdi,[r14+0x10]
    0x21ba2b6: lea    rsi,[r15+0x10]
    0x21ba2ba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2bf: mov    eax,DWORD PTR [r15+0x18]
    0x21ba2c3: mov    DWORD PTR [r14+0x18],eax
    0x21ba2c7: lea    r12,[r15+0x1c]
    0x21ba2cb: lea    rbx,[r14+0x1c]
    0x21ba2cf: mov    r13d,0x6
    0x21ba2d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ba2e0: mov    rdi,rbx
    0x21ba2e3: mov    rsi,r12
    0x21ba2e6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2eb: add    r12,0x8
    0x21ba2ef: add    rbx,0x8
    0x21ba2f3: add    r13,0xffffffffffffffff
    0x21ba2f7: jne    21ba2e0
    0x21ba2f9: movups xmm0,XMMWORD PTR [r15+0xba]
    0x21ba301: movups XMMWORD PTR [r14+0xba],xmm0
    0x21ba309: movups xmm0,XMMWORD PTR [r15+0xac]
    0x21ba311: movups XMMWORD PTR [r14+0xac],xmm0
    0x21ba319: movups xmm0,XMMWORD PTR [r15+0x9c]
    0x21ba321: movups XMMWORD PTR [r14+0x9c],xmm0
    0x21ba329: movups xmm0,XMMWORD PTR [r15+0x8c]
    0x21ba331: movups XMMWORD PTR [r14+0x8c],xmm0
    0x21ba339: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x21ba33e: movups xmm1,XMMWORD PTR [r15+0x5c]
    0x21ba343: movups xmm2,XMMWORD PTR [r15+0x6c]
    0x21ba348: movups xmm3,XMMWORD PTR [r15+0x7c]
    0x21ba34d: movups XMMWORD PTR [r14+0x7c],xmm3
    0x21ba352: movups XMMWORD PTR [r14+0x6c],xmm2
    0x21ba357: movups XMMWORD PTR [r14+0x5c],xmm1
    0x21ba35c: movups XMMWORD PTR [r14+0x4c],xmm0
    0x21ba361: pop    rbx
    0x21ba362: pop    r12
    0x21ba364: pop    r13
    0x21ba366: pop    r14
    0x21ba368: pop    r15
    0x21ba36a: ret
    */
    throw "TODO: reconstruct 0x21ba290";
}
// XP2 pending 0x21bc050
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation(const GameCore::AI::Planning::Instance::TargetInformation &) {
    /* XP2 assembly
    0x21bc050: push   r15
    0x21bc052: push   r14
    0x21bc054: push   r13
    0x21bc056: push   r12
    0x21bc058: push   rbx
    0x21bc059: mov    r15,rsi
    0x21bc05c: mov    r14,rdi
    0x21bc05f: mov    eax,DWORD PTR [r15]
    0x21bc062: mov    DWORD PTR [r14],eax
    0x21bc065: lea    rdi,[r14+0x8]
    0x21bc069: lea    rsi,[r15+0x8]
    0x21bc06d: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21bc072: lea    rdi,[r14+0x10]
    0x21bc076: lea    rsi,[r15+0x10]
    0x21bc07a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21bc07f: mov    eax,DWORD PTR [r15+0x18]
    0x21bc083: mov    DWORD PTR [r14+0x18],eax
    0x21bc087: lea    r12,[r15+0x1c]
    0x21bc08b: lea    rbx,[r14+0x1c]
    0x21bc08f: mov    r13d,0x6
    0x21bc095: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bc0a0: mov    rdi,rbx
    0x21bc0a3: mov    rsi,r12
    0x21bc0a6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21bc0ab: add    r12,0x8
    0x21bc0af: add    rbx,0x8
    0x21bc0b3: add    r13,0xffffffffffffffff
    0x21bc0b7: jne    21bc0a0
    0x21bc0b9: movups xmm0,XMMWORD PTR [r15+0xba]
    0x21bc0c1: movups XMMWORD PTR [r14+0xba],xmm0
    0x21bc0c9: movups xmm0,XMMWORD PTR [r15+0xac]
    0x21bc0d1: movups XMMWORD PTR [r14+0xac],xmm0
    0x21bc0d9: movups xmm0,XMMWORD PTR [r15+0x9c]
    0x21bc0e1: movups XMMWORD PTR [r14+0x9c],xmm0
    0x21bc0e9: movups xmm0,XMMWORD PTR [r15+0x8c]
    0x21bc0f1: movups XMMWORD PTR [r14+0x8c],xmm0
    0x21bc0f9: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x21bc0fe: movups xmm1,XMMWORD PTR [r15+0x5c]
    0x21bc103: movups xmm2,XMMWORD PTR [r15+0x6c]
    0x21bc108: movups xmm3,XMMWORD PTR [r15+0x7c]
    0x21bc10d: movups XMMWORD PTR [r14+0x7c],xmm3
    0x21bc112: movups XMMWORD PTR [r14+0x6c],xmm2
    0x21bc117: movups XMMWORD PTR [r14+0x5c],xmm1
    0x21bc11c: movups XMMWORD PTR [r14+0x4c],xmm0
    0x21bc121: pop    rbx
    0x21bc122: pop    r12
    0x21bc124: pop    r13
    0x21bc126: pop    r14
    0x21bc128: pop    r15
    0x21bc12a: ret
    */
    throw "TODO: reconstruct 0x21bc050";
}
// XP2 pending 0x21b9870
GameCore::AI::Planning::Instance::TargetInformation::TargetInformation() {
    /* XP2 assembly
    0x21b9870: push   r14
    0x21b9872: push   rbx
    0x21b9873: push   rax
    0x21b9874: mov    r14,rdi
    0x21b9877: lea    rdi,[r14+0x8]
    0x21b987b: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21b9880: lea    rdi,[r14+0x10]
    0x21b9884: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21b9889: mov    DWORD PTR [r14+0x18],0x0
    0x21b9891: add    r14,0x1c
    0x21b9895: mov    ebx,0x30
    0x21b989a: nop    WORD PTR [rax+rax*1+0x0]
    0x21b98a0: mov    rdi,r14
    0x21b98a3: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21b98a8: add    r14,0x8
    0x21b98ac: add    rbx,0xfffffffffffffff8
    0x21b98b0: jne    21b98a0
    0x21b98b2: add    rsp,0x8
    0x21b98b6: pop    rbx
    0x21b98b7: pop    r14
    0x21b98b9: ret
    */
    throw "TODO: reconstruct 0x21b9870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::Manager
// XP2 pending 0x21b8b80
GameCore::AI::Planning::Manager::Manager() {
    /* XP2 assembly
    0x21b8b80: push   r15
    0x21b8b82: push   r14
    0x21b8b84: push   r13
    0x21b8b86: push   r12
    0x21b8b88: push   rbx
    0x21b8b89: sub    rsp,0x30
    0x21b8b8d: mov    rbx,rdi
    0x21b8b90: lea    rsi,[rip+0xc79501]        # 2e32098 <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x48>
    0x21b8b97: lea    rdi,[rsp+0x10]
    0x21b8b9c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8ba1: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x21b8ba6: lea    rdx,[rsp+0x10]
    0x21b8bab: mov    rdi,rbx
    0x21b8bae: mov    rsi,rbx
    0x21b8bb1: mov    rcx,rax
    0x21b8bb4: call   1f2c6d0 <FAutoArchiveClassContainer<GameCore::AI::Planning::Manager>::FAutoArchiveClassContainer(GameCore::AI::Planning::Manager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x21b8bb9: lea    rdi,[rsp+0x10]
    0x21b8bbe: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8bc3: mov    BYTE PTR [rbx+0x98],0x0
    0x21b8bca: mov    QWORD PTR [rbx+0xa0],0x0
    0x21b8bd5: lea    rsi,[rip+0xc43ce0]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x21b8bdc: lea    rdi,[rsp+0x10]
    0x21b8be1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8be6: lea    r14,[rbx+0xa8]
    0x21b8bed: mov    DWORD PTR [rsp+0xc],0x3
    0x21b8bf5: lea    rsi,[rsp+0x10]
    0x21b8bfa: lea    rcx,[rsp+0xc]
    0x21b8bff: xor    r8d,r8d
    0x21b8c02: mov    rdi,r14
    0x21b8c05: mov    rdx,rbx
    0x21b8c08: call   1f667a0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x21b8c0d: lea    rdi,[rsp+0x10]
    0x21b8c12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c17: lea    r12,[rbx+0xc0]
    0x21b8c1e: mov    rdi,r12
    0x21b8c21: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21b8c26: lea    r13,[rbx+0xd0]
    0x21b8c2d: mov    rdi,r13
    0x21b8c30: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21b8c35: lea    rsi,[rip+0xc79472]        # 2e320ae <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x5e>
    0x21b8c3c: lea    rdi,[rsp+0x10]
    0x21b8c41: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b8c46: lea    rdi,[rbx+0xe0]
    0x21b8c4d: lea    rsi,[rsp+0x10]
    0x21b8c52: mov    rdx,rbx
    0x21b8c55: call   1ec1440 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21b8c5a: lea    rdi,[rsp+0x10]
    0x21b8c5f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c64: add    rsp,0x30
    0x21b8c68: pop    rbx
    0x21b8c69: pop    r12
    0x21b8c6b: pop    r13
    0x21b8c6d: pop    r14
    0x21b8c6f: pop    r15
    0x21b8c71: ret
    0x21b8c72: mov    r15,rax
    0x21b8c75: lea    rdi,[rsp+0x10]
    0x21b8c7a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8c7f: jmp    21b8c84
    0x21b8c81: mov    r15,rax
    0x21b8c84: mov    rdi,r13
    0x21b8c87: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8c8c: jmp    21b8c91
    0x21b8c8e: mov    r15,rax
    0x21b8c91: mov    rdi,r12
    0x21b8c94: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8c99: jmp    21b8c9e
    0x21b8c9b: mov    r15,rax
    0x21b8c9e: mov    rdi,r14
    0x21b8ca1: call   1fa0be0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8ca6: jmp    21b8cba
    0x21b8ca8: mov    r15,rax
    0x21b8cab: lea    rdi,[rsp+0x10]
    0x21b8cb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8cb5: jmp    21b8cba
    0x21b8cb7: mov    r15,rax
    0x21b8cba: mov    rdi,rbx
    0x21b8cbd: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x21b8cc2: mov    rdi,r15
    0x21b8cc5: call   1f76d40 <_Unwind_Resume@plt>
    0x21b8cca: mov    r15,rax
    0x21b8ccd: lea    rdi,[rsp+0x10]
    0x21b8cd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b8cd7: mov    rdi,r15
    0x21b8cda: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b8b80";
}
// XP2 pending 0x21b8ce0
GameCore::AI::Planning::Manager::~Manager() {
    /* XP2 assembly
    0x21b8ce0: push   rbx
    0x21b8ce1: mov    rbx,rdi
    0x21b8ce4: lea    rdi,[rbx+0xe0]
    0x21b8ceb: call   1f03f30 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8cf0: lea    rdi,[rbx+0xd0]
    0x21b8cf7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8cfc: lea    rdi,[rbx+0xc0]
    0x21b8d03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b8d08: lea    rdi,[rbx+0xa8]
    0x21b8d0f: call   1fa0be0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::~FAutoVariable()@plt>
    0x21b8d14: mov    rdi,rbx
    0x21b8d17: pop    rbx
    0x21b8d18: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x21b8ce0";
}
// XP2 pending 0x21b8d20
bool GameCore::AI::Planning::Manager::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21b8d20: push   rbx
    0x21b8d21: mov    rbx,rdi
    0x21b8d24: cmp    BYTE PTR [rbx+0x98],0x0
    0x21b8d2b: jne    21b8d4b
    0x21b8d2d: mov    QWORD PTR [rbx+0xa0],rsi
    0x21b8d34: mov    rdi,rbx
    0x21b8d37: call   1e0fbd0 <GameCore::AI::Planning::Manager::InitArchive()@plt>
    0x21b8d3c: mov    rdi,rbx
    0x21b8d3f: call   1e906b0 <GameCore::AI::Planning::Manager::InitializeSignals()@plt>
    0x21b8d44: mov    BYTE PTR [rbx+0x98],0x1
    0x21b8d4b: mov    al,0x1
    0x21b8d4d: pop    rbx
    0x21b8d4e: ret
    */
    throw "TODO: reconstruct 0x21b8d20";
}
// XP2 pending 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    /* XP2 assembly
    0x21b8d50: mov    al,BYTE PTR [rdi+0x98]
    0x21b8d56: ret
    */
    throw "TODO: reconstruct 0x21b8d50";
}
// XP2 pending 0x21b8d60
void GameCore::AI::Planning::Manager::Uninitialize() {
    /* XP2 assembly
    0x21b8d60: push   rbx
    0x21b8d61: mov    rbx,rdi
    0x21b8d64: cmp    BYTE PTR [rbx+0x98],0x0
    0x21b8d6b: je     21b8ddc
    0x21b8d6d: mov    BYTE PTR [rbx+0x98],0x0
    0x21b8d74: mov    esi,0xffffffff
    0x21b8d79: mov    rdi,rbx
    0x21b8d7c: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21b8d81: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b8d88: test   rdi,rdi
    0x21b8d8b: je     21b8dc4
    0x21b8d8d: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b8d92: lea    rdi,[rax+0x1f8]
    0x21b8d99: lea    rsi,[rbx+0xc0]
    0x21b8da0: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21b8da5: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b8dac: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b8db1: lea    rdi,[rax+0x228]
    0x21b8db8: lea    rsi,[rbx+0xd0]
    0x21b8dbf: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21b8dc4: add    rbx,0xe0
    0x21b8dcb: mov    rdi,rbx
    0x21b8dce: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8dd3: mov    rdi,rax
    0x21b8dd6: pop    rbx
    0x21b8dd7: jmp    1e00960 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b8ddc: pop    rbx
    0x21b8ddd: ret
    */
    throw "TODO: reconstruct 0x21b8d60";
}
// XP2 pending 0x21b9280
void GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x21b9280: push   rbp
    0x21b9281: push   r15
    0x21b9283: push   r14
    0x21b9285: push   r13
    0x21b9287: push   r12
    0x21b9289: push   rbx
    0x21b928a: sub    rsp,0x78
    0x21b928e: mov    r14,rdi
    0x21b9291: mov    DWORD PTR [rsp+0xc],esi
    0x21b9295: lea    rdi,[r14+0xa8]
    0x21b929c: lea    rsi,[rsp+0xc]
    0x21b92a1: call   1e6b020 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Planning::Manager>::operator==(GameCore::AI::Control::ControlPriority const&) const@plt>
    0x21b92a6: test   al,al
    0x21b92a8: je     21b93dc
    0x21b92ae: cmp    QWORD PTR [r14+0xa0],0x0
    0x21b92b6: je     21b93dc
    0x21b92bc: lea    rbx,[r14+0xe0]
    0x21b92c3: mov    rdi,rbx
    0x21b92c6: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b92cb: mov    r15,rax
    0x21b92ce: lea    r12,[rsp+0x10]
    0x21b92d3: mov    rdi,r12
    0x21b92d6: call   1ec88a0 <GameCore::AI::Planning::Instance::Instance()@plt>
    0x21b92db: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b92e2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21b92e7: mov    rdi,rax
    0x21b92ea: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x21b92ef: mov    rdi,rax
    0x21b92f2: call   1e72c70 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Size() const@plt>
    0x21b92f7: mov    rdi,r15
    0x21b92fa: mov    rsi,r12
    0x21b92fd: mov    edx,eax
    0x21b92ff: call   1eb9bb0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(GameCore::AI::Planning::Instance const&, unsigned int)@plt>
    0x21b9304: lea    rdi,[rsp+0x10]
    0x21b9309: call   1e08a10 <GameCore::AI::Planning::Instance::~Instance()@plt>
    0x21b930e: mov    rdi,rbx
    0x21b9311: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b9316: mov    rdi,rax
    0x21b9319: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b931e: mov    rbx,rax
    0x21b9321: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b9328: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21b932d: mov    r15,rax
    0x21b9330: mov    rdi,r15
    0x21b9333: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21b9338: mov    QWORD PTR [rsp+0x10],rax
    0x21b933d: mov    rdi,r15
    0x21b9340: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9345: mov    QWORD PTR [rsp],rax
    0x21b9349: lea    rdi,[rsp+0x10]
    0x21b934e: mov    rsi,rsp
    0x21b9351: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b9356: test   al,al
    0x21b9358: je     21b93d4
    0x21b935a: lea    r12,[rsp+0x10]
    0x21b935f: mov    r13,rsp
    0x21b9362: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9370: mov    rdi,r12
    0x21b9373: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21b9378: mov    rdi,rax
    0x21b937b: mov    rsi,rbx
    0x21b937e: call   1fa5070 <GameCore::Unit::Instance::SetAiPlanner(GameCore::AI::Planning::Instance*)@plt>
    0x21b9383: mov    rdi,r12
    0x21b9386: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21b938b: mov    rbp,rax
    0x21b938e: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b9395: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b939a: mov    ecx,0x2
    0x21b939f: mov    rdi,rbx
    0x21b93a2: mov    rsi,rbp
    0x21b93a5: mov    rdx,rax
    0x21b93a8: call   1e2fc90 <GameCore::AI::Planning::Instance::Initialize(GameCore::Unit::Instance*, GameCore::AI::Targets const&, int)@plt>
    0x21b93ad: add    rbx,0x68
    0x21b93b1: mov    rdi,r12
    0x21b93b4: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21b93b9: mov    rdi,r15
    0x21b93bc: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b93c1: mov    QWORD PTR [rsp],rax
    0x21b93c5: mov    rdi,r12
    0x21b93c8: mov    rsi,r13
    0x21b93cb: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b93d0: test   al,al
    0x21b93d2: jne    21b9370
    0x21b93d4: mov    rdi,r14
    0x21b93d7: call   1e5d630 <GameCore::AI::Planning::Manager::RunPlanningJobs()@plt>
    0x21b93dc: add    rsp,0x78
    0x21b93e0: pop    rbx
    0x21b93e1: pop    r12
    0x21b93e3: pop    r13
    0x21b93e5: pop    r14
    0x21b93e7: pop    r15
    0x21b93e9: pop    rbp
    0x21b93ea: ret
    0x21b93eb: mov    rbx,rax
    0x21b93ee: lea    rdi,[rsp+0x10]
    0x21b93f3: call   1e08a10 <GameCore::AI::Planning::Instance::~Instance()@plt>
    0x21b93f8: mov    rdi,rbx
    0x21b93fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b9280";
}
// XP2 pending 0x21b9400
void GameCore::AI::Planning::Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x21b9400: push   r15
    0x21b9402: push   r14
    0x21b9404: push   rbx
    0x21b9405: sub    rsp,0x10
    0x21b9409: mov    rbx,rdi
    0x21b940c: lea    rdi,[rbx+0xe0]
    0x21b9413: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b9418: mov    rdi,rax
    0x21b941b: call   1e00960 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b9420: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b9427: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21b942c: mov    r14,rax
    0x21b942f: mov    rdi,r14
    0x21b9432: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x21b9437: mov    QWORD PTR [rsp+0x8],rax
    0x21b943c: mov    rdi,r14
    0x21b943f: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9444: mov    QWORD PTR [rsp],rax
    0x21b9448: lea    rdi,[rsp+0x8]
    0x21b944d: mov    rsi,rsp
    0x21b9450: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b9455: test   al,al
    0x21b9457: je     21b94a5
    0x21b9459: lea    rbx,[rsp+0x8]
    0x21b945e: mov    r15,rsp
    0x21b9461: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9470: mov    rdi,rbx
    0x21b9473: call   1f46460 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21b9478: xor    esi,esi
    0x21b947a: mov    rdi,rax
    0x21b947d: call   1fa5070 <GameCore::Unit::Instance::SetAiPlanner(GameCore::AI::Planning::Instance*)@plt>
    0x21b9482: mov    rdi,rbx
    0x21b9485: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x21b948a: mov    rdi,r14
    0x21b948d: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x21b9492: mov    QWORD PTR [rsp],rax
    0x21b9496: mov    rdi,rbx
    0x21b9499: mov    rsi,r15
    0x21b949c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21b94a1: test   al,al
    0x21b94a3: jne    21b9470
    0x21b94a5: add    rsp,0x10
    0x21b94a9: pop    rbx
    0x21b94aa: pop    r14
    0x21b94ac: pop    r15
    0x21b94ae: ret
    */
    throw "TODO: reconstruct 0x21b9400";
}
// XP2 pending 0x21b94b0
void GameCore::AI::Planning::Manager::OnWarDeclared() {
    /* XP2 assembly
    0x21b94b0: push   r15
    0x21b94b2: push   r14
    0x21b94b4: push   r12
    0x21b94b6: push   rbx
    0x21b94b7: push   rax
    0x21b94b8: mov    r14,rdi
    0x21b94bb: mov    rdi,QWORD PTR [r14+0xa0]
    0x21b94c2: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b94c7: mov    r15,rax
    0x21b94ca: lea    rdi,[r14+0xe0]
    0x21b94d1: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b94d6: mov    r12,rax
    0x21b94d9: mov    rdi,r12
    0x21b94dc: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b94e1: mov    rbx,rax
    0x21b94e4: mov    rdi,r12
    0x21b94e7: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b94ec: mov    r12,rax
    0x21b94ef: cmp    rbx,r12
    0x21b94f2: je     21b9514
    0x21b94f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b9500: mov    rdi,rbx
    0x21b9503: mov    rsi,r15
    0x21b9506: call   1ec56c0 <GameCore::AI::Planning::Instance::Reinitialize(GameCore::AI::Targets const&, int)@plt>
    0x21b950b: add    rbx,0x68
    0x21b950f: cmp    r12,rbx
    0x21b9512: jne    21b9500
    0x21b9514: mov    rdi,r14
    0x21b9517: add    rsp,0x8
    0x21b951b: pop    rbx
    0x21b951c: pop    r12
    0x21b951e: pop    r14
    0x21b9520: pop    r15
    0x21b9522: jmp    1e5d630 <GameCore::AI::Planning::Manager::RunPlanningJobs()@plt>
    */
    throw "TODO: reconstruct 0x21b94b0";
}
// XP2 pending 0x21b7720
void GameCore::AI::Planning::Manager::InitArchive() {
    /* XP2 assembly
    0x21b7720: push   r14
    0x21b7722: push   rbx
    0x21b7723: push   rax
    0x21b7724: mov    rbx,rdi
    0x21b7727: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b772e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x21b7733: test   al,al
    0x21b7735: je     21b7767
    0x21b7737: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b773e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b7743: mov    r14,rsp
    0x21b7746: xor    edx,edx
    0x21b7748: mov    ecx,0x3d
    0x21b774d: mov    rdi,r14
    0x21b7750: mov    esi,eax
    0x21b7752: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21b7757: mov    rdi,r14
    0x21b775a: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21b775f: mov    rdi,rbx
    0x21b7762: mov    rsi,rax
    0x21b7765: jmp    21b776f
    0x21b7767: mov    esi,0xffffffff
    0x21b776c: mov    rdi,rbx
    0x21b776f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21b7774: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b7779: mov    rbx,QWORD PTR [rax]
    0x21b777c: lea    rdx,[rip+0xc7a989]        # 2e3210c <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0xbc>
    0x21b7783: lea    r8,[rip+0xc7a933]        # 2e320bd <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x6d>
    0x21b778a: mov    esi,0x5a8a30ce
    0x21b778f: xor    ecx,ecx
    0x21b7791: mov    rdi,rax
    0x21b7794: call   QWORD PTR [rbx+0x40]
    0x21b7797: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b779c: mov    rbx,rax
    0x21b779f: mov    rax,QWORD PTR [rbx]
    0x21b77a2: mov    r14,QWORD PTR [rax+0x28]
    0x21b77a6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b77ab: mov    rcx,QWORD PTR [rax]
    0x21b77ae: mov    esi,0x10b39140
    0x21b77b3: mov    rdi,rax
    0x21b77b6: call   QWORD PTR [rcx+0x20]
    0x21b77b9: movzx  edx,al
    0x21b77bc: mov    esi,0x5a8a30ce
    0x21b77c1: mov    rdi,rbx
    0x21b77c4: call   r14
    0x21b77c7: add    rsp,0x8
    0x21b77cb: pop    rbx
    0x21b77cc: pop    r14
    0x21b77ce: ret
    */
    throw "TODO: reconstruct 0x21b7720";
}
// XP2 pending 0x21b7600
void GameCore::AI::Planning::Manager::InitializeSignals() {
    /* XP2 assembly
    0x21b7600: push   r15
    0x21b7602: push   r14
    0x21b7604: push   rbx
    0x21b7605: sub    rsp,0x70
    0x21b7609: mov    rbx,rdi
    0x21b760c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b7613: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b7618: lea    r14,[rax+0x1f8]
    0x21b761f: mov    rdx,QWORD PTR [rip+0x1955682]        # 3b0cca8 <GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1953a28>
    0x21b7626: lea    r15,[rsp+0x40]
    0x21b762b: xor    ecx,ecx
    0x21b762d: mov    rdi,r15
    0x21b7630: mov    rsi,rbx
    0x21b7633: call   1ee9790 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21b7638: mov    rdi,rsp
    0x21b763b: mov    rsi,r14
    0x21b763e: mov    rdx,r15
    0x21b7641: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21b7646: lea    rdi,[rbx+0xc0]
    0x21b764d: mov    rsi,rsp
    0x21b7650: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21b7655: mov    rdi,rsp
    0x21b7658: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b765d: lea    rdi,[rsp+0x40]
    0x21b7662: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21b7667: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21b766e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b7673: lea    r14,[rax+0x228]
    0x21b767a: mov    rdx,QWORD PTR [rip+0x196a387]        # 3b21a08 <GameCore::AI::Planning::Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1968608>
    0x21b7681: lea    r15,[rsp+0x10]
    0x21b7686: xor    ecx,ecx
    0x21b7688: mov    rdi,r15
    0x21b768b: mov    rsi,rbx
    0x21b768e: call   1e26bc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21b7693: mov    rdi,rsp
    0x21b7696: mov    rsi,r14
    0x21b7699: mov    rdx,r15
    0x21b769c: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21b76a1: add    rbx,0xd0
    0x21b76a8: mov    rsi,rsp
    0x21b76ab: mov    rdi,rbx
    0x21b76ae: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21b76b3: mov    rdi,rsp
    0x21b76b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76bb: lea    rdi,[rsp+0x10]
    0x21b76c0: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21b76c5: add    rsp,0x70
    0x21b76c9: pop    rbx
    0x21b76ca: pop    r14
    0x21b76cc: pop    r15
    0x21b76ce: ret
    0x21b76cf: mov    rbx,rax
    0x21b76d2: mov    rdi,rsp
    0x21b76d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76da: jmp    21b76df
    0x21b76dc: mov    rbx,rax
    0x21b76df: lea    rdi,[rsp+0x10]
    0x21b76e4: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21b76e9: mov    rdi,rbx
    0x21b76ec: call   1f76d40 <_Unwind_Resume@plt>
    0x21b76f1: mov    rbx,rax
    0x21b76f4: mov    rdi,rsp
    0x21b76f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21b76fc: jmp    21b7701
    0x21b76fe: mov    rbx,rax
    0x21b7701: lea    rdi,[rsp+0x40]
    0x21b7706: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x21b770b: mov    rdi,rbx
    0x21b770e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b7600";
}
// XP2 pending 0x21b8de0
void GameCore::AI::Planning::Manager::RunPlanningJobs() {
    /* XP2 assembly
    0x21b8de0: push   rbp
    0x21b8de1: push   r15
    0x21b8de3: push   r14
    0x21b8de5: push   r13
    0x21b8de7: push   r12
    0x21b8de9: push   rbx
    0x21b8dea: sub    rsp,0x38
    0x21b8dee: mov    r15,rdi
    0x21b8df1: lea    r12,[r15+0xf0]
    0x21b8df8: mov    rdi,r12
    0x21b8dfb: call   1f48010 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8e00: mov    ebx,eax
    0x21b8e02: test   ebx,ebx
    0x21b8e04: je     21b8ff6
    0x21b8e0a: lea    r14,[r15+0xe0]
    0x21b8e11: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x21b8e16: mov    rdi,rax
    0x21b8e19: call   1e986e0 <GameCore::Game::Instance::IncrementGameStateLock()@plt>
    0x21b8e1e: call   1f19e30 <GameCore::Formation::Movement::GetInstance()@plt>
    0x21b8e23: mov    rdi,rax
    0x21b8e26: call   1ef3600 <GameCore::Formation::Movement::GetMaxPathFinders() const@plt>
    0x21b8e2b: cmp    eax,ebx
    0x21b8e2d: cmovb  ebx,eax
    0x21b8e30: cmp    ebx,0x1
    0x21b8e33: ja     21b8e76
    0x21b8e35: mov    rdi,r14
    0x21b8e38: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8e3d: mov    rbp,rax
    0x21b8e40: mov    rdi,rbp
    0x21b8e43: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8e48: mov    rbx,rax
    0x21b8e4b: mov    rdi,rbp
    0x21b8e4e: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8e53: mov    rbp,rax
    0x21b8e56: cmp    rbx,rbp
    0x21b8e59: je     21b8fa7
    0x21b8e5f: nop
    0x21b8e60: mov    rdi,rbx
    0x21b8e63: call   1eec400 <GameCore::AI::Planning::Instance::Execute()@plt>
    0x21b8e68: add    rbx,0x68
    0x21b8e6c: cmp    rbp,rbx
    0x21b8e6f: jne    21b8e60
    0x21b8e71: jmp    21b8fa7
    0x21b8e76: lea    rbp,[rsp+0x20]
    0x21b8e7b: mov    rdi,rbp
    0x21b8e7e: call   1f73de0 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b8e83: mov    rdi,r12
    0x21b8e86: call   1f48010 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8e8b: mov    QWORD PTR [rsp+0x8],0x0
    0x21b8e94: lea    rdx,[rsp+0x8]
    0x21b8e99: mov    rdi,rbp
    0x21b8e9c: mov    esi,eax
    0x21b8e9e: call   1e31450 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, long const&)@plt>
    0x21b8ea3: lea    rdi,[rsp+0x8]
    0x21b8ea8: call   1f04550 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b8ead: mov    esi,ebx
    0x21b8eaf: lea    rdi,[rsp+0x8]
    0x21b8eb4: call   1f4b8b0 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x21b8eb9: mov    rdi,r14
    0x21b8ebc: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8ec1: mov    r12,rax
    0x21b8ec4: lea    rbx,[rsp+0x8]
    0x21b8ec9: mov    rdi,rbx
    0x21b8ecc: call   1fb69d0 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8ed1: mov    rbp,rax
    0x21b8ed4: mov    rdi,rbx
    0x21b8ed7: call   1e5b210 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8edc: mov    rbx,rax
    0x21b8edf: cmp    rbp,rbx
    0x21b8ee2: je     21b8f07
    0x21b8ee4: lea    r13,[rsp+0x20]
    0x21b8ee9: nop    DWORD PTR [rax+0x0]
    0x21b8ef0: mov    rdi,rbp
    0x21b8ef3: mov    rsi,r12
    0x21b8ef6: mov    rdx,r13
    0x21b8ef9: call   1edc1c0 <GameCore::AI::Planning::UnitPlanningJob::Intialize(Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*)@plt>
    0x21b8efe: add    rbp,0x38
    0x21b8f02: cmp    rbx,rbp
    0x21b8f05: jne    21b8ef0
    0x21b8f07: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21b8f0c: mov    rdi,rax
    0x21b8f0f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21b8f14: mov    r12,rax
    0x21b8f17: lea    rdi,[rsp+0x8]
    0x21b8f1c: call   1f06960 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8f21: cmp    eax,0x2
    0x21b8f24: jb     21b8f6c
    0x21b8f26: mov    ebx,0x1
    0x21b8f2b: lea    r13,[rsp+0x8]
    0x21b8f30: lea    rbp,[rip+0xc791b4]        # 2e320eb <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x9b>
    0x21b8f37: nop    WORD PTR [rax+rax*1+0x0]
    0x21b8f40: mov    rdi,r13
    0x21b8f43: mov    rsi,rbx
    0x21b8f46: call   1f9af80 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21b8f4b: mov    rdi,r12
    0x21b8f4e: mov    rsi,rax
    0x21b8f51: mov    rdx,rbp
    0x21b8f54: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x21b8f59: add    rbx,0x1
    0x21b8f5d: mov    rdi,r13
    0x21b8f60: call   1f06960 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b8f65: mov    eax,eax
    0x21b8f67: cmp    rbx,rax
    0x21b8f6a: jb     21b8f40
    0x21b8f6c: mov    rdi,r12
    0x21b8f6f: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x21b8f74: lea    rdi,[rsp+0x8]
    0x21b8f79: xor    esi,esi
    0x21b8f7b: call   1f9af80 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21b8f80: mov    rcx,QWORD PTR [rax]
    0x21b8f83: xor    esi,esi
    0x21b8f85: mov    rdi,rax
    0x21b8f88: call   QWORD PTR [rcx+0x10]
    0x21b8f8b: mov    rdi,r12
    0x21b8f8e: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x21b8f93: lea    rdi,[rsp+0x8]
    0x21b8f98: call   1f2b970 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b8f9d: lea    rdi,[rsp+0x20]
    0x21b8fa2: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b8fa7: mov    rdi,r14
    0x21b8faa: call   1e296a0 <FAutoVariable<Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Planning::Manager>::edit()@plt>
    0x21b8faf: mov    rbp,rax
    0x21b8fb2: mov    rdi,rbp
    0x21b8fb5: call   1f6ac90 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b8fba: mov    rbx,rax
    0x21b8fbd: mov    rdi,rbp
    0x21b8fc0: call   1f5a510 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b8fc5: mov    rbp,rax
    0x21b8fc8: cmp    rbx,rbp
    0x21b8fcb: je     21b8fe1
    0x21b8fcd: nop    DWORD PTR [rax]
    0x21b8fd0: mov    rdi,rbx
    0x21b8fd3: call   1e96660 <GameCore::AI::Planning::Instance::DoCombatSimulations()@plt>
    0x21b8fd8: add    rbx,0x68
    0x21b8fdc: cmp    rbp,rbx
    0x21b8fdf: jne    21b8fd0
    0x21b8fe1: call   1f88190 <GameCore::Game::Instance::Edit()@plt>
    0x21b8fe6: mov    rdi,rax
    0x21b8fe9: call   1e3d4f0 <GameCore::Game::Instance::DecrementGameStateLock()@plt>
    0x21b8fee: mov    rdi,r15
    0x21b8ff1: call   1e292f0 <GameCore::AI::Planning::Manager::LogPlanningOutput() const@plt>
    0x21b8ff6: add    rsp,0x38
    0x21b8ffa: pop    rbx
    0x21b8ffb: pop    r12
    0x21b8ffd: pop    r13
    0x21b8fff: pop    r14
    0x21b9001: pop    r15
    0x21b9003: pop    rbp
    0x21b9004: ret
    0x21b9005: jmp    21b9015
    0x21b9007: jmp    21b9015
    0x21b9009: mov    rbx,rax
    0x21b900c: jmp    21b9022
    0x21b900e: mov    rbx,rax
    0x21b9011: jmp    21b9022
    0x21b9013: jmp    21b9015
    0x21b9015: mov    rbx,rax
    0x21b9018: lea    rdi,[rsp+0x8]
    0x21b901d: call   1f2b970 <Types::Vector<GameCore::AI::Planning::UnitPlanningJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b9022: lea    rdi,[rsp+0x20]
    0x21b9027: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b902c: mov    rdi,rbx
    0x21b902f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b8de0";
}
// XP2 pending 0x21b9040
void GameCore::AI::Planning::Manager::LogPlanningOutput() const {
    /* XP2 assembly
    0x21b9040: push   rbp
    0x21b9041: push   r15
    0x21b9043: push   r14
    0x21b9045: push   r13
    0x21b9047: push   r12
    0x21b9049: push   rbx
    0x21b904a: sub    rsp,0x48
    0x21b904e: mov    r14,rdi
    0x21b9051: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21b9056: mov    rcx,QWORD PTR [rax]
    0x21b9059: mov    esi,0x5a8a30ce
    0x21b905e: mov    rdi,rax
    0x21b9061: call   QWORD PTR [rcx+0x48]
    0x21b9064: mov    r15,rax
    0x21b9067: test   r15,r15
    0x21b906a: je     21b9235
    0x21b9070: mov    rax,QWORD PTR [r15]
    0x21b9073: mov    rdi,r15
    0x21b9076: call   QWORD PTR [rax+0x38]
    0x21b9079: test   al,al
    0x21b907b: je     21b9235
    0x21b9081: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21b9086: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21b908b: mov    rdi,rax
    0x21b908e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21b9093: mov    r13d,eax
    0x21b9096: lea    rbx,[r14+0xf0]
    0x21b909d: mov    rdi,rbx
    0x21b90a0: call   1f1b910 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b90a5: mov    rbp,rax
    0x21b90a8: mov    rdi,rbx
    0x21b90ab: call   1f102a0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b90b0: mov    r12,rax
    0x21b90b3: cmp    rbp,r12
    0x21b90b6: je     21b9235
    0x21b90bc: mov    QWORD PTR [rsp+0x30],r14
    0x21b90c1: mov    QWORD PTR [rsp+0x28],r15
    0x21b90c6: mov    DWORD PTR [rsp+0x14],r13d
    0x21b90cb: mov    QWORD PTR [rsp+0x20],r12
    0x21b90d0: mov    rdi,rbp
    0x21b90d3: call   1e77340 <GameCore::AI::Planning::Instance::GetUnit() const@plt>
    0x21b90d8: mov    rbx,rax
    0x21b90db: test   rbx,rbx
    0x21b90de: je     21b9228
    0x21b90e4: lea    rdi,[rsp+0x8]
    0x21b90e9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b90ee: mov    rdi,rsp
    0x21b90f1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b90f6: mov    rdi,rbp
    0x21b90f9: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x21b90fe: mov    r13,rax
    0x21b9101: mov    QWORD PTR [rsp+0x38],rbx
    0x21b9106: mov    rdi,rbp
    0x21b9109: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21b910e: mov    QWORD PTR [rsp+0x18],rbp
    0x21b9113: cmp    r13,rax
    0x21b9116: mov    r14,rax
    0x21b9119: je     21b9174
    0x21b911b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b9120: mov    ebx,DWORD PTR [r13+0x0]
    0x21b9124: mov    r12d,DWORD PTR [r13+0x4]
    0x21b9128: mov    r15d,DWORD PTR [r13+0x8]
    0x21b912c: add    r13,0xc
    0x21b9130: mov    rdi,r13
    0x21b9133: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21b9138: mov    ebp,eax
    0x21b913a: xor    eax,eax
    0x21b913c: mov    rdi,rsp
    0x21b913f: lea    rsi,[rip+0xc78fb6]        # 2e320fc <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0xac>
    0x21b9146: mov    edx,ebx
    0x21b9148: mov    ecx,r12d
    0x21b914b: mov    r8d,r15d
    0x21b914e: mov    r9d,ebp
    0x21b9151: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21b9156: mov    rdi,rsp
    0x21b9159: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21b915e: lea    rdi,[rsp+0x8]
    0x21b9163: mov    rsi,rax
    0x21b9166: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x21b916b: add    r13,0x4
    0x21b916f: cmp    r13,r14
    0x21b9172: jne    21b9120
    0x21b9174: lea    rbp,[rsp+0x40]
    0x21b9179: mov    rdi,rbp
    0x21b917c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21b9181: mov    rax,QWORD PTR [rsp+0x30]
    0x21b9186: mov    rdi,QWORD PTR [rax+0xa0]
    0x21b918d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b9192: mov    r14d,eax
    0x21b9195: mov    r15,QWORD PTR [rsp+0x28]
    0x21b919a: mov    r13d,DWORD PTR [rsp+0x14]
    0x21b919f: mov    rdi,QWORD PTR [rsp+0x38]
    0x21b91a4: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21b91a9: mov    rdi,rax
    0x21b91ac: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21b91b1: mov    r12,rax
    0x21b91b4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21b91b9: call   1e506f0 <GameCore::AI::Planning::Instance::size() const@plt>
    0x21b91be: mov    r9,rax
    0x21b91c1: xor    eax,eax
    0x21b91c3: mov    rdi,rbp
    0x21b91c6: lea    rsi,[rip+0xc6e78e]        # 2e2795b <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x14b>
    0x21b91cd: mov    edx,r13d
    0x21b91d0: mov    ecx,r14d
    0x21b91d3: mov    r8,r12
    0x21b91d6: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21b91db: mov    rdi,rbp
    0x21b91de: lea    rsi,[rsp+0x8]
    0x21b91e3: call   1eb3bd0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21b91e8: mov    rax,QWORD PTR [r15]
    0x21b91eb: mov    rbx,QWORD PTR [rax+0x10]
    0x21b91ef: mov    rdi,rbp
    0x21b91f2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21b91f7: mov    rcx,rax
    0x21b91fa: xor    eax,eax
    0x21b91fc: mov    rdi,r15
    0x21b91ff: mov    rsi,rcx
    0x21b9202: call   rbx
    0x21b9204: mov    rdi,rbp
    0x21b9207: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b920c: mov    rdi,rsp
    0x21b920f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9214: lea    rdi,[rsp+0x8]
    0x21b9219: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b921e: mov    rbp,QWORD PTR [rsp+0x18]
    0x21b9223: mov    r12,QWORD PTR [rsp+0x20]
    0x21b9228: add    rbp,0x68
    0x21b922c: cmp    rbp,r12
    0x21b922f: jne    21b90d0
    0x21b9235: add    rsp,0x48
    0x21b9239: pop    rbx
    0x21b923a: pop    r12
    0x21b923c: pop    r13
    0x21b923e: pop    r14
    0x21b9240: pop    r15
    0x21b9242: pop    rbp
    0x21b9243: ret
    0x21b9244: jmp    21b925e
    0x21b9246: jmp    21b925e
    0x21b9248: jmp    21b925e
    0x21b924a: mov    rbx,rax
    0x21b924d: jmp    21b9269
    0x21b924f: mov    rbx,rax
    0x21b9252: lea    rdi,[rsp+0x40]
    0x21b9257: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b925c: jmp    21b9261
    0x21b925e: mov    rbx,rax
    0x21b9261: mov    rdi,rsp
    0x21b9264: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9269: lea    rdi,[rsp+0x8]
    0x21b926e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21b9273: mov    rdi,rbx
    0x21b9276: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b9040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Planning::UnitPlanningJob
// XP2 pending 0x21bc6c0
GameCore::AI::Planning::UnitPlanningJob::UnitPlanningJob(GameCore::AI::Planning::UnitPlanningJob &&) {
    /* XP2 assembly
    0x21bc6c0: push   r14
    0x21bc6c2: push   rbx
    0x21bc6c3: push   rax
    0x21bc6c4: mov    r14,rsi
    0x21bc6c7: mov    rbx,rdi
    0x21bc6ca: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x21bc6cf: mov    rax,QWORD PTR [rip+0x194fb02]        # 3b0c1d8 <vtable for GameCore::AI::Planning::UnitPlanningJob+0xea110>
    0x21bc6d6: add    rax,0x10
    0x21bc6da: mov    QWORD PTR [rbx],rax
    0x21bc6dd: movups xmm0,XMMWORD PTR [r14+0x28]
    0x21bc6e2: movups XMMWORD PTR [rbx+0x28],xmm0
    0x21bc6e6: add    rsp,0x8
    0x21bc6ea: pop    rbx
    0x21bc6eb: pop    r14
    0x21bc6ed: ret
    */
    throw "TODO: reconstruct 0x21bc6c0";
}
// XP2 pending 0x21bc6f0
GameCore::AI::Planning::UnitPlanningJob::~UnitPlanningJob() {
    /* XP2 assembly
    0x21bc6f0: push   rbx
    0x21bc6f1: mov    rbx,rdi
    0x21bc6f4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21bc6f9: mov    rdi,rbx
    0x21bc6fc: pop    rbx
    0x21bc6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x21bc6f0";
}
// XP2 pending 0x21bc630
GameCore::AI::Planning::UnitPlanningJob::UnitPlanningJob() {
    /* XP2 assembly
    0x21bc630: push   rbx
    0x21bc631: mov    rbx,rdi
    0x21bc634: call   1f4b010 <Platform::Job::Job()@plt>
    0x21bc639: mov    rax,QWORD PTR [rip+0x194fb98]        # 3b0c1d8 <vtable for GameCore::AI::Planning::UnitPlanningJob+0xea110>
    0x21bc640: add    rax,0x10
    0x21bc644: mov    QWORD PTR [rbx],rax
    0x21bc647: xorps  xmm0,xmm0
    0x21bc64a: movups XMMWORD PTR [rbx+0x28],xmm0
    0x21bc64e: pop    rbx
    0x21bc64f: ret
    */
    throw "TODO: reconstruct 0x21bc630";
}
// XP2 pending 0x21b9ce0
void GameCore::AI::Planning::UnitPlanningJob::Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners) {
    /* XP2 assembly
    0x21b9ce0: mov    QWORD PTR [rdi+0x28],rsi
    0x21b9ce4: mov    QWORD PTR [rdi+0x30],rdx
    0x21b9ce8: ret
    */
    throw "TODO: reconstruct 0x21b9ce0";
}
// XP2 pending 0x21bc710
void GameCore::AI::Planning::UnitPlanningJob::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x21bc710: push   r15
    0x21bc712: push   r14
    0x21bc714: push   rbx
    0x21bc715: mov    r14,rdi
    0x21bc718: mov    rdi,QWORD PTR [r14+0x30]
    0x21bc71c: call   1f02930 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21bc721: test   eax,eax
    0x21bc723: je     21bc76c
    0x21bc725: mov    r15d,eax
    0x21bc728: xor    ebx,ebx
    0x21bc72a: nop    WORD PTR [rax+rax*1+0x0]
    0x21bc730: mov    rdi,QWORD PTR [r14+0x30]
    0x21bc734: mov    rsi,rbx
    0x21bc737: call   1f0d830 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21bc73c: mov    esi,0x1
    0x21bc741: xor    edx,edx
    0x21bc743: mov    rdi,rax
    0x21bc746: call   1e98080 <_InterlockedCompareExchange@plt>
    0x21bc74b: test   eax,eax
    0x21bc74d: jne    21bc763
    0x21bc74f: mov    rdi,QWORD PTR [r14+0x28]
    0x21bc753: mov    rsi,rbx
    0x21bc756: call   1ec57d0 <Types::Vector<GameCore::AI::Planning::Instance, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21bc75b: mov    rdi,rax
    0x21bc75e: call   1eec400 <GameCore::AI::Planning::Instance::Execute()@plt>
    0x21bc763: add    rbx,0x1
    0x21bc767: cmp    r15,rbx
    0x21bc76a: jne    21bc730
    0x21bc76c: pop    rbx
    0x21bc76d: pop    r14
    0x21bc76f: pop    r15
    0x21bc771: ret
    */
    throw "TODO: reconstruct 0x21bc710";
}
#endif // XP2 scaffold
