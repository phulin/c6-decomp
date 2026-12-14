
#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::Manager
// XP2 pending 0x2747e30
GameCore::Cache::Game::Economic::Manager::Manager() {
    /* XP2 assembly
    0x2747e30: add    rdi,0x8
    0x2747e34: jmp    1ee0dc0 <GameCore::Cache::Game::Economic::Manager::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2747e30";
}
// XP2 pending 0x2747e40
GameCore::Cache::Game::Economic::Manager::~Manager() {
    /* XP2 assembly
    0x2747e40: add    rdi,0x8
    0x2747e44: jmp    1f373d0 <GameCore::Cache::Game::Economic::Manager::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2747e40";
}
// XP2 pending 0x2747e50
void GameCore::Cache::Game::Economic::Manager::Initialize(const GameCore::Game::Economic::Manager * pkParent, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2747e50: mov    QWORD PTR [rdi],rsi
    0x2747e53: xor    edx,edx
    0x2747e55: xor    ecx,ecx
    0x2747e57: jmp    1e71790 <GameCore::Cache::Game::Economic::Manager::Update(GameCore::Game::Economic::Manager const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2747e50";
}
// XP2 pending 0x2747e70
void GameCore::Cache::Game::Economic::Manager::Uninitialize() {
    /* XP2 assembly
    0x2747e70: ret
    */
    throw "TODO: reconstruct 0x2747e70";
}
// XP2 pending 0x2747e60
void GameCore::Cache::Game::Economic::Manager::Update(const GameCore::Game::Economic::Manager * pkEconomicManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2747e60: lea    rax,[rdi+0x8]
    0x2747e64: mov    rdi,rsi
    0x2747e67: mov    rsi,rax
    0x2747e6a: jmp    1e047b0 <GameCore::Cache::Game::Economic::Manager::Fill(GameCore::Game::Economic::Manager const*, GameCore::Cache::Game::Economic::Manager::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2747e60";
}
// XP2 pending 0x2747f20
void GameCore::Cache::Game::Economic::Manager::Update(const GameCore::Cache::Game::Economic::EventStream::Entry & kEventEntry) {
    /* XP2 assembly
    0x2747f20: mov    rsi,QWORD PTR [rdi]
    0x2747f23: xor    edx,edx
    0x2747f25: xor    ecx,ecx
    0x2747f27: jmp    1e71790 <GameCore::Cache::Game::Economic::Manager::Update(GameCore::Game::Economic::Manager const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2747f20";
}
// XP2 pending 0x2747e80
void GameCore::Cache::Game::Economic::Manager::Fill(const GameCore::Game::Economic::Manager * pkEconomicManager, GameCore::Cache::Game::Economic::Manager::Values & kValues) {
    /* XP2 assembly
    0x2747e80: push   r15
    0x2747e82: push   r14
    0x2747e84: push   rbx
    0x2747e85: mov    r14,rsi
    0x2747e88: mov    rbx,rdi
    0x2747e8b: test   rbx,rbx
    0x2747e8e: je     2747f14
    0x2747e94: mov    rdi,rbx
    0x2747e97: call   1f0a100 <GameCore::Game::Economic::Manager::IsActive() const@plt>
    0x2747e9c: test   al,al
    0x2747e9e: je     2747f14
    0x2747ea0: mov    rdi,r14
    0x2747ea3: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x2747ea8: mov    rdi,rbx
    0x2747eab: mov    rsi,r14
    0x2747eae: call   1faa0c0 <GameCore::Game::Economic::Manager::GetMapResources(eastl::vector<int, eastl::allocator>&) const@plt>
    0x2747eb3: lea    r15,[r14+0x40]
    0x2747eb7: mov    rdi,r15
    0x2747eba: call   1f7de30 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::clear()@plt>
    0x2747ebf: mov    rdi,rbx
    0x2747ec2: mov    rsi,r15
    0x2747ec5: call   1ef0680 <GameCore::Game::Economic::Manager::GetResourceMonopolies(eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>&) const@plt>
    0x2747eca: lea    r15,[r14+0x20]
    0x2747ece: mov    rdi,r15
    0x2747ed1: call   1eeb160 <eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>::clear()@plt>
    0x2747ed6: mov    rdi,rbx
    0x2747ed9: mov    rsi,r15
    0x2747edc: call   1f0a950 <GameCore::Game::Economic::Manager::GetPlayerControlledResources(eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>&) const@plt>
    0x2747ee1: lea    r15,[r14+0x60]
    0x2747ee5: mov    rdi,r15
    0x2747ee8: call   1e24b80 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::clear()@plt>
    0x2747eed: mov    rdi,rbx
    0x2747ef0: mov    rsi,r15
    0x2747ef3: call   1e8a2b0 <GameCore::Game::Economic::Manager::GetPlayerIndustries(eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>&) const@plt>
    0x2747ef8: sub    r14,0xffffffffffffff80
    0x2747efc: mov    rdi,r14
    0x2747eff: call   1dff240 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::clear()@plt>
    0x2747f04: mov    rdi,rbx
    0x2747f07: mov    rsi,r14
    0x2747f0a: pop    rbx
    0x2747f0b: pop    r14
    0x2747f0d: pop    r15
    0x2747f0f: jmp    1e2e760 <GameCore::Game::Economic::Manager::GetPlayerCorporations(eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>&) const@plt>
    0x2747f14: pop    rbx
    0x2747f15: pop    r14
    0x2747f17: pop    r15
    0x2747f19: ret
    */
    throw "TODO: reconstruct 0x2747e80";
}
// XP2 pending 0x2747f30
bool GameCore::Cache::Game::Economic::Manager::GetMapResourceList(GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const {
    /* XP2 assembly
    0x2747f30: push   rbp
    0x2747f31: push   r14
    0x2747f33: push   rbx
    0x2747f34: mov    r14,rsi
    0x2747f37: mov    rbx,rdi
    0x2747f3a: add    rbx,0x8
    0x2747f3e: mov    rdi,rbx
    0x2747f41: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2747f46: test   eax,eax
    0x2747f48: je     2747f74
    0x2747f4a: xor    ebp,ebp
    0x2747f4c: nop    DWORD PTR [rax+0x0]
    0x2747f50: mov    rdi,rbx
    0x2747f53: mov    esi,ebp
    0x2747f55: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2747f5a: mov    rdi,r14
    0x2747f5d: mov    rsi,rax
    0x2747f60: call   1f79c30 <eastl::vector<int, eastl::allocator>::push_back(int const&)@plt>
    0x2747f65: add    ebp,0x1
    0x2747f68: mov    rdi,rbx
    0x2747f6b: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2747f70: cmp    ebp,eax
    0x2747f72: jb     2747f50
    0x2747f74: mov    rdi,r14
    0x2747f77: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2747f7c: test   eax,eax
    0x2747f7e: setne  al
    0x2747f81: pop    rbx
    0x2747f82: pop    r14
    0x2747f84: pop    rbp
    0x2747f85: ret
    */
    throw "TODO: reconstruct 0x2747f30";
}
// XP2 pending 0x2747f90
bool GameCore::Cache::Game::Economic::Manager::GetResourceMonopolyList(GameCore::Cache::Game::Economic::Manager::ResourceMonopolyArray & pMonopolyList) const {
    /* XP2 assembly
    0x2747f90: push   rbp
    0x2747f91: push   r14
    0x2747f93: push   rbx
    0x2747f94: mov    r14,rsi
    0x2747f97: mov    rbx,rdi
    0x2747f9a: add    rbx,0x48
    0x2747f9e: mov    rdi,rbx
    0x2747fa1: call   1ec6b80 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::size() const@plt>
    0x2747fa6: test   eax,eax
    0x2747fa8: je     2747fd4
    0x2747faa: xor    ebp,ebp
    0x2747fac: nop    DWORD PTR [rax+0x0]
    0x2747fb0: mov    rdi,rbx
    0x2747fb3: mov    esi,ebp
    0x2747fb5: call   1f6a600 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2747fba: mov    rdi,r14
    0x2747fbd: mov    rsi,rax
    0x2747fc0: call   1eb0750 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::push_back(GameCore::Game::Economic::ResourceMonopolySummary const&)@plt>
    0x2747fc5: add    ebp,0x1
    0x2747fc8: mov    rdi,rbx
    0x2747fcb: call   1ec6b80 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::size() const@plt>
    0x2747fd0: cmp    ebp,eax
    0x2747fd2: jb     2747fb0
    0x2747fd4: mov    rdi,r14
    0x2747fd7: call   1ec6b80 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::size() const@plt>
    0x2747fdc: test   eax,eax
    0x2747fde: setne  al
    0x2747fe1: pop    rbx
    0x2747fe2: pop    r14
    0x2747fe4: pop    rbp
    0x2747fe5: ret
    */
    throw "TODO: reconstruct 0x2747f90";
}
// XP2 pending 0x2747ff0
int GameCore::Cache::Game::Economic::Manager::GetNumControlledResources(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2747ff0: push   rbx
    0x2747ff1: mov    ebx,edx
    0x2747ff3: add    rdi,0x28
    0x2747ff7: call   1e4b420 <eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2747ffc: mov    rdi,rax
    0x2747fff: mov    esi,ebx
    0x2748001: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2748006: mov    eax,DWORD PTR [rax]
    0x2748008: pop    rbx
    0x2748009: ret
    */
    throw "TODO: reconstruct 0x2747ff0";
}
// XP2 pending 0x2748010
void GameCore::Cache::Game::Economic::Manager::GetPlayerIndustries(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const {
    /* XP2 assembly
    0x2748010: push   rbp
    0x2748011: push   r15
    0x2748013: push   r14
    0x2748015: push   r12
    0x2748017: push   rbx
    0x2748018: sub    rsp,0x10
    0x274801c: mov    r14,rdx
    0x274801f: mov    r15d,esi
    0x2748022: mov    rbp,rdi
    0x2748025: cmp    r15d,0xffffffff
    0x2748029: je     2748080
    0x274802b: mov    rdi,r14
    0x274802e: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x2748033: add    rbp,0x68
    0x2748037: mov    rdi,rbp
    0x274803a: call   1e5e880 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::begin() const@plt>
    0x274803f: mov    rbx,rax
    0x2748042: mov    rdi,rbp
    0x2748045: call   1e7c940 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::end() const@plt>
    0x274804a: mov    rbp,rax
    0x274804d: cmp    rbx,rbp
    0x2748050: je     2748080
    0x2748052: lea    r12,[rsp+0xc]
    0x2748057: nop    WORD PTR [rax+rax*1+0x0]
    0x2748060: cmp    DWORD PTR [rbx],r15d
    0x2748063: jne    2748077
    0x2748065: mov    eax,DWORD PTR [rbx+0x4]
    0x2748068: mov    DWORD PTR [rsp+0xc],eax
    0x274806c: mov    rdi,r14
    0x274806f: mov    rsi,r12
    0x2748072: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x2748077: add    rbx,0xc
    0x274807b: cmp    rbp,rbx
    0x274807e: jne    2748060
    0x2748080: add    rsp,0x10
    0x2748084: pop    rbx
    0x2748085: pop    r12
    0x2748087: pop    r14
    0x2748089: pop    r15
    0x274808b: pop    rbp
    0x274808c: ret
    */
    throw "TODO: reconstruct 0x2748010";
}
// XP2 pending 0x2748090
void GameCore::Cache::Game::Economic::Manager::GetPlayerCorporations(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const {
    /* XP2 assembly
    0x2748090: push   rbp
    0x2748091: push   r15
    0x2748093: push   r14
    0x2748095: push   r13
    0x2748097: push   r12
    0x2748099: push   rbx
    0x274809a: sub    rsp,0x28
    0x274809e: mov    r14,rdx
    0x27480a1: mov    r15d,esi
    0x27480a4: mov    rbp,rdi
    0x27480a7: cmp    r15d,0xffffffff
    0x27480ab: je     2748126
    0x27480ad: mov    rdi,r14
    0x27480b0: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x27480b5: add    rbp,0x88
    0x27480bc: mov    rdi,rbp
    0x27480bf: call   1f15c60 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::begin() const@plt>
    0x27480c4: mov    rbx,rax
    0x27480c7: mov    rdi,rbp
    0x27480ca: call   1eb66b0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::end() const@plt>
    0x27480cf: mov    rbp,rax
    0x27480d2: cmp    rbx,rbp
    0x27480d5: je     2748126
    0x27480d7: lea    r12,[rsp+0x8]
    0x27480dc: lea    r13,[rsp+0x4]
    0x27480e1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27480f0: mov    rdi,r12
    0x27480f3: mov    rsi,rbx
    0x27480f6: call   1f7f330 <GameCore::Game::Economic::PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation const&)@plt>
    0x27480fb: cmp    DWORD PTR [rsp+0x8],r15d
    0x2748100: jne    2748115
    0x2748102: mov    eax,DWORD PTR [rsp+0xc]
    0x2748106: mov    DWORD PTR [rsp+0x4],eax
    0x274810a: mov    rdi,r14
    0x274810d: mov    rsi,r13
    0x2748110: call   1f50de0 <eastl::vector<int, eastl::allocator>::push_back(int&&)@plt>
    0x2748115: mov    rdi,r12
    0x2748118: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x274811d: add    rbx,0x20
    0x2748121: cmp    rbp,rbx
    0x2748124: jne    27480f0
    0x2748126: add    rsp,0x28
    0x274812a: pop    rbx
    0x274812b: pop    r12
    0x274812d: pop    r13
    0x274812f: pop    r14
    0x2748131: pop    r15
    0x2748133: pop    rbp
    0x2748134: ret
    0x2748135: mov    rbx,rax
    0x2748138: lea    rdi,[rsp+0x8]
    0x274813d: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748142: mov    rdi,rbx
    0x2748145: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2748090";
}
// XP2 pending 0x2748150
GameCore::PlayerTypes GameCore::Cache::Game::Economic::Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2748150: push   rax
    0x2748151: add    rdi,0x48
    0x2748155: call   1f6a600 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274815a: mov    eax,DWORD PTR [rax]
    0x274815c: pop    rcx
    0x274815d: ret
    */
    throw "TODO: reconstruct 0x2748150";
}
// XP2 pending 0x2748160
bool GameCore::Cache::Game::Economic::Manager::IsResourceMonopoly(GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2748160: push   rax
    0x2748161: add    rdi,0x48
    0x2748165: call   1f6a600 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274816a: cmp    DWORD PTR [rax],0xffffffff
    0x274816d: setne  al
    0x2748170: pop    rcx
    0x2748171: ret
    */
    throw "TODO: reconstruct 0x2748160";
}
// XP2 pending 0x2748180
bool GameCore::Cache::Game::Economic::Manager::HasIndustry(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2748180: push   rbp
    0x2748181: push   r14
    0x2748183: push   rbx
    0x2748184: mov    ebp,esi
    0x2748186: mov    r14,rdi
    0x2748189: cmp    ebp,0xffffffff
    0x274818c: je     27481bd
    0x274818e: add    r14,0x68
    0x2748192: mov    rdi,r14
    0x2748195: call   1e5e880 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::begin() const@plt>
    0x274819a: mov    rbx,rax
    0x274819d: mov    rdi,r14
    0x27481a0: call   1e7c940 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::end() const@plt>
    0x27481a5: cmp    rbx,rax
    0x27481a8: je     27481bd
    0x27481aa: nop    WORD PTR [rax+rax*1+0x0]
    0x27481b0: cmp    DWORD PTR [rbx],ebp
    0x27481b2: je     27481c1
    0x27481b4: add    rbx,0xc
    0x27481b8: cmp    rax,rbx
    0x27481bb: jne    27481b0
    0x27481bd: xor    eax,eax
    0x27481bf: jmp    27481c3
    0x27481c1: mov    al,0x1
    0x27481c3: pop    rbx
    0x27481c4: pop    r14
    0x27481c6: pop    rbp
    0x27481c7: ret
    */
    throw "TODO: reconstruct 0x2748180";
}
// XP2 pending 0x27481d0
bool GameCore::Cache::Game::Economic::Manager::HasCorporation(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27481d0: push   rbp
    0x27481d1: push   r15
    0x27481d3: push   r14
    0x27481d5: push   r12
    0x27481d7: push   rbx
    0x27481d8: sub    rsp,0x20
    0x27481dc: mov    r14d,esi
    0x27481df: mov    rbp,rdi
    0x27481e2: cmp    r14d,0xffffffff
    0x27481e6: je     2748234
    0x27481e8: add    rbp,0x88
    0x27481ef: mov    rdi,rbp
    0x27481f2: call   1f15c60 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::begin() const@plt>
    0x27481f7: mov    rbx,rax
    0x27481fa: mov    rdi,rbp
    0x27481fd: call   1eb66b0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::end() const@plt>
    0x2748202: mov    r12,rax
    0x2748205: cmp    rbx,r12
    0x2748208: je     2748234
    0x274820a: mov    r15,rsp
    0x274820d: nop    DWORD PTR [rax]
    0x2748210: mov    rdi,r15
    0x2748213: mov    rsi,rbx
    0x2748216: call   1f7f330 <GameCore::Game::Economic::PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation const&)@plt>
    0x274821b: mov    ebp,DWORD PTR [rsp]
    0x274821e: mov    rdi,r15
    0x2748221: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748226: cmp    ebp,r14d
    0x2748229: je     2748238
    0x274822b: add    rbx,0x20
    0x274822f: cmp    r12,rbx
    0x2748232: jne    2748210
    0x2748234: xor    eax,eax
    0x2748236: jmp    274823a
    0x2748238: mov    al,0x1
    0x274823a: add    rsp,0x20
    0x274823e: pop    rbx
    0x274823f: pop    r12
    0x2748241: pop    r14
    0x2748243: pop    r15
    0x2748245: pop    rbp
    0x2748246: ret
    */
    throw "TODO: reconstruct 0x27481d0";
}
// XP2 pending 0x2748250
bool GameCore::Cache::Game::Economic::Manager::HasIndustryOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2748250: push   rbp
    0x2748251: push   r15
    0x2748253: push   r14
    0x2748255: push   rbx
    0x2748256: push   rax
    0x2748257: mov    r14d,edx
    0x274825a: mov    ebp,esi
    0x274825c: mov    r15,rdi
    0x274825f: cmp    ebp,0xffffffff
    0x2748262: je     2748293
    0x2748264: add    r15,0x68
    0x2748268: mov    rdi,r15
    0x274826b: call   1e5e880 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::begin() const@plt>
    0x2748270: mov    rbx,rax
    0x2748273: mov    rdi,r15
    0x2748276: call   1e7c940 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::end() const@plt>
    0x274827b: cmp    rbx,rax
    0x274827e: je     2748293
    0x2748280: cmp    DWORD PTR [rbx],ebp
    0x2748282: jne    274828a
    0x2748284: cmp    DWORD PTR [rbx+0x4],r14d
    0x2748288: je     27482a0
    0x274828a: add    rbx,0xc
    0x274828e: cmp    rax,rbx
    0x2748291: jne    2748280
    0x2748293: xor    eax,eax
    0x2748295: add    rsp,0x8
    0x2748299: pop    rbx
    0x274829a: pop    r14
    0x274829c: pop    r15
    0x274829e: pop    rbp
    0x274829f: ret
    0x27482a0: mov    al,0x1
    0x27482a2: jmp    2748295
    */
    throw "TODO: reconstruct 0x2748250";
}
// XP2 pending 0x27482b0
bool GameCore::Cache::Game::Economic::Manager::HasCorporationOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x27482b0: push   rbp
    0x27482b1: push   r15
    0x27482b3: push   r14
    0x27482b5: push   r12
    0x27482b7: push   rbx
    0x27482b8: sub    rsp,0x20
    0x27482bc: mov    r14d,edx
    0x27482bf: mov    r15d,esi
    0x27482c2: mov    rbp,rdi
    0x27482c5: cmp    r15d,0xffffffff
    0x27482c9: je     2748319
    0x27482cb: add    rbp,0x88
    0x27482d2: mov    rdi,rbp
    0x27482d5: call   1f15c60 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::begin() const@plt>
    0x27482da: mov    rbx,rax
    0x27482dd: mov    rdi,rbp
    0x27482e0: call   1eb66b0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::end() const@plt>
    0x27482e5: mov    rbp,rax
    0x27482e8: cmp    rbx,rbp
    0x27482eb: je     2748319
    0x27482ed: mov    r12,rsp
    0x27482f0: mov    rdi,r12
    0x27482f3: mov    rsi,rbx
    0x27482f6: call   1f7f330 <GameCore::Game::Economic::PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation const&)@plt>
    0x27482fb: cmp    DWORD PTR [rsp],r15d
    0x27482ff: jne    2748308
    0x2748301: cmp    DWORD PTR [rsp+0x4],r14d
    0x2748306: je     2748328
    0x2748308: mov    rdi,r12
    0x274830b: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748310: add    rbx,0x20
    0x2748314: cmp    rbp,rbx
    0x2748317: jne    27482f0
    0x2748319: xor    eax,eax
    0x274831b: add    rsp,0x20
    0x274831f: pop    rbx
    0x2748320: pop    r12
    0x2748322: pop    r14
    0x2748324: pop    r15
    0x2748326: pop    rbp
    0x2748327: ret
    0x2748328: mov    rdi,rsp
    0x274832b: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748330: mov    al,0x1
    0x2748332: jmp    274831b
    */
    throw "TODO: reconstruct 0x27482b0";
}
// XP2 pending 0x2748340
bool GameCore::Cache::Game::Economic::Manager::CanHaveIndustry(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2748340: push   rbp
    0x2748341: push   rbx
    0x2748342: push   rax
    0x2748343: mov    ebx,edx
    0x2748345: mov    ebp,esi
    0x2748347: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274834c: mov    rcx,QWORD PTR [rax]
    0x274834f: mov    rdi,rax
    0x2748352: call   QWORD PTR [rcx+0x40]
    0x2748355: cmp    ebp,0xffffffff
    0x2748358: je     2748371
    0x274835a: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x274835f: xor    ecx,ecx
    0x2748361: mov    rdi,rax
    0x2748364: mov    esi,ebp
    0x2748366: mov    edx,ebx
    0x2748368: call   1ea1620 <GameCore::Game::Economic::Manager::CanHaveIndustry(GameCore::PlayerTypes, GameCore::ResourceTypes, Data::TypedVariantMap*) const@plt>
    0x274836d: mov    ebx,eax
    0x274836f: jmp    2748373
    0x2748371: xor    ebx,ebx
    0x2748373: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2748378: mov    rcx,QWORD PTR [rax]
    0x274837b: mov    rdi,rax
    0x274837e: call   QWORD PTR [rcx+0x38]
    0x2748381: mov    eax,ebx
    0x2748383: add    rsp,0x8
    0x2748387: pop    rbx
    0x2748388: pop    rbp
    0x2748389: ret
    */
    throw "TODO: reconstruct 0x2748340";
}
// XP2 pending 0x2748390
bool GameCore::Cache::Game::Economic::Manager::CanHaveCorporation(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x2748390: push   rbp
    0x2748391: push   rbx
    0x2748392: push   rax
    0x2748393: mov    ebx,edx
    0x2748395: mov    ebp,esi
    0x2748397: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x274839c: mov    rcx,QWORD PTR [rax]
    0x274839f: mov    rdi,rax
    0x27483a2: call   QWORD PTR [rcx+0x40]
    0x27483a5: cmp    ebp,0xffffffff
    0x27483a8: je     27483c1
    0x27483aa: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x27483af: xor    ecx,ecx
    0x27483b1: mov    rdi,rax
    0x27483b4: mov    esi,ebp
    0x27483b6: mov    edx,ebx
    0x27483b8: call   1f09cc0 <GameCore::Game::Economic::Manager::CanHaveCorporation(GameCore::PlayerTypes, GameCore::ResourceTypes, Data::TypedVariantMap*) const@plt>
    0x27483bd: mov    ebx,eax
    0x27483bf: jmp    27483c3
    0x27483c1: xor    ebx,ebx
    0x27483c3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27483c8: mov    rcx,QWORD PTR [rax]
    0x27483cb: mov    rdi,rax
    0x27483ce: call   QWORD PTR [rcx+0x38]
    0x27483d1: mov    eax,ebx
    0x27483d3: add    rsp,0x8
    0x27483d7: pop    rbx
    0x27483d8: pop    rbp
    0x27483d9: ret
    */
    throw "TODO: reconstruct 0x2748390";
}
// XP2 pending 0x27483e0
String::BasicU8 GameCore::Cache::Game::Economic::Manager::GetCorporationName(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const {
    /* XP2 assembly
    0x27483e0: push   rbp
    0x27483e1: push   r15
    0x27483e3: push   r14
    0x27483e5: push   r13
    0x27483e7: push   r12
    0x27483e9: push   rbx
    0x27483ea: sub    rsp,0x28
    0x27483ee: mov    r15d,ecx
    0x27483f1: mov    r12d,edx
    0x27483f4: mov    rbx,rsi
    0x27483f7: mov    r14,rdi
    0x27483fa: cmp    r12d,0xffffffff
    0x27483fe: je     274845a
    0x2748400: cmp    r15d,0xffffffff
    0x2748404: je     274845a
    0x2748406: add    rbx,0x88
    0x274840d: mov    rdi,rbx
    0x2748410: call   1f15c60 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::begin() const@plt>
    0x2748415: mov    rbp,rax
    0x2748418: mov    rdi,rbx
    0x274841b: call   1eb66b0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::end() const@plt>
    0x2748420: mov    rbx,rax
    0x2748423: cmp    rbp,rbx
    0x2748426: je     274845a
    0x2748428: lea    r13,[rsp+0x8]
    0x274842d: nop    DWORD PTR [rax]
    0x2748430: mov    rdi,r13
    0x2748433: mov    rsi,rbp
    0x2748436: call   1f7f330 <GameCore::Game::Economic::PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation const&)@plt>
    0x274843b: cmp    DWORD PTR [rsp+0x8],r12d
    0x2748440: jne    2748449
    0x2748442: cmp    DWORD PTR [rsp+0xc],r15d
    0x2748447: je     274847e
    0x2748449: mov    rdi,r13
    0x274844c: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748451: add    rbp,0x20
    0x2748455: cmp    rbx,rbp
    0x2748458: jne    2748430
    0x274845a: mov    rax,QWORD PTR [rip+0x13c4f6f]        # 3b0d3d0 <String::Base<(String::Encoding)1>::EmptyString>
    0x2748461: mov    rsi,QWORD PTR [rax]
    0x2748464: mov    rdi,r14
    0x2748467: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x274846c: mov    rax,r14
    0x274846f: add    rsp,0x28
    0x2748473: pop    rbx
    0x2748474: pop    r12
    0x2748476: pop    r13
    0x2748478: pop    r14
    0x274847a: pop    r15
    0x274847c: pop    rbp
    0x274847d: ret
    0x274847e: lea    rsi,[rsp+0x20]
    0x2748483: mov    rdi,r14
    0x2748486: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x274848b: lea    rdi,[rsp+0x8]
    0x2748490: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x2748495: jmp    274846c
    0x2748497: mov    rbx,rax
    0x274849a: lea    rdi,[rsp+0x8]
    0x274849f: call   1f254a0 <GameCore::Game::Economic::PlayerCorporation::~PlayerCorporation()@plt>
    0x27484a4: mov    rdi,rbx
    0x27484a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27483e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::Manager::Values
// XP2 pending 0x27484b0
GameCore::Cache::Game::Economic::Manager::Values::Values() {
    /* XP2 assembly
    0x27484b0: push   r15
    0x27484b2: push   r14
    0x27484b4: push   r13
    0x27484b6: push   r12
    0x27484b8: push   rbx
    0x27484b9: mov    rbx,rdi
    0x27484bc: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x27484c1: lea    r14,[rbx+0x20]
    0x27484c5: mov    rdi,r14
    0x27484c8: call   1f61f80 <eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>::vector()@plt>
    0x27484cd: lea    r15,[rbx+0x40]
    0x27484d1: mov    rdi,r15
    0x27484d4: call   1e52f40 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::vector()@plt>
    0x27484d9: lea    r13,[rbx+0x60]
    0x27484dd: mov    rdi,r13
    0x27484e0: call   1f66760 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::vector()@plt>
    0x27484e5: mov    rdi,rbx
    0x27484e8: sub    rdi,0xffffffffffffff80
    0x27484ec: call   1e624c0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::vector()@plt>
    0x27484f1: pop    rbx
    0x27484f2: pop    r12
    0x27484f4: pop    r13
    0x27484f6: pop    r14
    0x27484f8: pop    r15
    0x27484fa: ret
    0x27484fb: mov    r12,rax
    0x27484fe: mov    rdi,r13
    0x2748501: call   1ef9d50 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::~vector()@plt>
    0x2748506: jmp    274850b
    0x2748508: mov    r12,rax
    0x274850b: mov    rdi,r15
    0x274850e: call   1fb1f70 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::~vector()@plt>
    0x2748513: jmp    2748518
    0x2748515: mov    r12,rax
    0x2748518: mov    rdi,r14
    0x274851b: call   1eb5b60 <eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>::~vector()@plt>
    0x2748520: jmp    2748525
    0x2748522: mov    r12,rax
    0x2748525: mov    rdi,rbx
    0x2748528: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x274852d: mov    rdi,r12
    0x2748530: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27484b0";
}
// XP2 pending 0x2748540
GameCore::Cache::Game::Economic::Manager::Values::~Values() {
    /* XP2 assembly
    0x2748540: push   rbx
    0x2748541: mov    rbx,rdi
    0x2748544: sub    rdi,0xffffffffffffff80
    0x2748548: call   1f2a4a0 <eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>::~vector()@plt>
    0x274854d: lea    rdi,[rbx+0x60]
    0x2748551: call   1ef9d50 <eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>::~vector()@plt>
    0x2748556: lea    rdi,[rbx+0x40]
    0x274855a: call   1fb1f70 <eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>::~vector()@plt>
    0x274855f: lea    rdi,[rbx+0x20]
    0x2748563: call   1eb5b60 <eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>::~vector()@plt>
    0x2748568: mov    rdi,rbx
    0x274856b: pop    rbx
    0x274856c: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2748540";
}
#endif // XP2 scaffold
