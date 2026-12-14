
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Techs
// XP2 pending 0x27ec5d0
GameCore::Cache::Player::Techs::Techs(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27ec5d0: push   rbx
    0x27ec5d1: mov    rbx,rdi
    0x27ec5d4: mov    QWORD PTR [rbx],rsi
    0x27ec5d7: lea    rdi,[rbx+0x8]
    0x27ec5db: call   1e60e10 <GameCore::Cache::Player::Techs::Values::Values()@plt>
    0x27ec5e0: xorps  xmm0,xmm0
    0x27ec5e3: movups XMMWORD PTR [rbx+0x100],xmm0
    0x27ec5ea: mov    QWORD PTR [rbx+0x110],0x0
    0x27ec5f5: pop    rbx
    0x27ec5f6: ret
    */
    throw "TODO: reconstruct 0x27ec5d0";
}
// XP2 pending 0x27ec600
GameCore::Cache::Player::Techs::~Techs() {
    /* XP2 assembly
    0x27ec600: push   rbx
    0x27ec601: mov    rbx,rdi
    0x27ec604: lea    rdi,[rbx+0x100]
    0x27ec60b: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27ec610: add    rbx,0x8
    0x27ec614: mov    rdi,rbx
    0x27ec617: pop    rbx
    0x27ec618: jmp    1f17be0 <GameCore::Cache::Player::Techs::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27ec600";
}
// XP2 pending 0x27ec620
void GameCore::Cache::Player::Techs::Initialize(const GameCore::Player::Techs * pkTechs, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27ec620: xor    ecx,ecx
    0x27ec622: jmp    1e26f30 <GameCore::Cache::Player::Techs::Update(GameCore::Player::Techs const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27ec620";
}
// XP2 pending 0x27ec6a0
void GameCore::Cache::Player::Techs::Uninitialize() {
    /* XP2 assembly
    0x27ec6a0: sub    rdi,0xffffffffffffff80
    0x27ec6a4: jmp    1e463a0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x27ec6a0";
}
// XP2 pending 0x27ec630
void GameCore::Cache::Player::Techs::Update(const GameCore::Player::Techs * pkTechs, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27ec630: push   r15
    0x27ec632: push   r14
    0x27ec634: push   r12
    0x27ec636: push   rbx
    0x27ec637: push   rax
    0x27ec638: mov    r14,rsi
    0x27ec63b: mov    rbx,rdi
    0x27ec63e: test   ecx,ecx
    0x27ec640: je     27ec64e
    0x27ec642: lea    rsi,[rbx+0x8]
    0x27ec646: mov    rdi,r14
    0x27ec649: call   1e60e60 <GameCore::Cache::Player::Techs::Check(GameCore::Player::Techs const*, GameCore::Cache::Player::Techs::Values const&)@plt>
    0x27ec64e: lea    rsi,[rbx+0x8]
    0x27ec652: xor    edx,edx
    0x27ec654: mov    rdi,r14
    0x27ec657: call   1e81d80 <GameCore::Cache::Player::Techs::Fill(GameCore::Player::Techs const*, GameCore::Cache::Player::Techs::Values&, bool)@plt>
    0x27ec65c: lea    r15,[rbx+0x100]
    0x27ec663: add    rbx,0x98
    0x27ec66a: mov    r12,rsp
    0x27ec66d: mov    rdi,r12
    0x27ec670: mov    rsi,rbx
    0x27ec673: call   1f54110 <GameAttribute::Value() const@plt>
    0x27ec678: mov    rdi,r14
    0x27ec67b: mov    rsi,r15
    0x27ec67e: mov    rdx,r12
    0x27ec681: call   1f004e0 <GameCore::Cache::Player::Techs::GetTurnsLeftForTechs(GameCore::Player::Techs const*, std::__1::vector<int, std::__1::allocator<int> >&, FixedPointT<8u>)@plt>
    0x27ec686: add    rsp,0x8
    0x27ec68a: pop    rbx
    0x27ec68b: pop    r12
    0x27ec68d: pop    r14
    0x27ec68f: pop    r15
    0x27ec691: ret
    */
    throw "TODO: reconstruct 0x27ec630";
}
// XP2 pending 0x27ec9d0
void GameCore::Cache::Player::Techs::Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27ec9d0: push   r15
    0x27ec9d2: push   r14
    0x27ec9d4: push   r12
    0x27ec9d6: push   rbx
    0x27ec9d7: push   rax
    0x27ec9d8: mov    r14,rsi
    0x27ec9db: mov    rbx,rdi
    0x27ec9de: lea    r15,[r14+0x8]
    0x27ec9e2: sub    rsi,0xffffffffffffff80
    0x27ec9e6: lea    r12,[rbx+0x8]
    0x27ec9ea: sub    rdi,0xffffffffffffff80
    0x27ec9ee: call   1e8ce00 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27ec9f3: mov    rax,QWORD PTR [r14+0xf8]
    0x27ec9fa: mov    QWORD PTR [rbx+0xf8],rax
    0x27eca01: lea    rsi,[r14+0x38]
    0x27eca05: lea    rdi,[rbx+0x38]
    0x27eca09: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27eca0e: lea    rsi,[r14+0x50]
    0x27eca12: lea    rdi,[rbx+0x50]
    0x27eca16: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27eca1b: mov    rdi,r12
    0x27eca1e: mov    rsi,r15
    0x27eca21: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27eca26: lea    rsi,[r14+0x20]
    0x27eca2a: lea    rdi,[rbx+0x20]
    0x27eca2e: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27eca33: lea    rsi,[r14+0x68]
    0x27eca37: lea    rdi,[rbx+0x68]
    0x27eca3b: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27eca40: lea    rsi,[r14+0x98]
    0x27eca47: lea    rdi,[rbx+0x98]
    0x27eca4e: call   1edb2b0 <GameAttribute::operator=(GameAttribute const&)@plt>
    0x27eca53: cmp    rbx,r14
    0x27eca56: je     27eca80
    0x27eca58: add    rbx,0x100
    0x27eca5f: mov    rsi,QWORD PTR [r14+0x100]
    0x27eca66: mov    rdx,QWORD PTR [r14+0x108]
    0x27eca6d: mov    rdi,rbx
    0x27eca70: add    rsp,0x8
    0x27eca74: pop    rbx
    0x27eca75: pop    r12
    0x27eca77: pop    r14
    0x27eca79: pop    r15
    0x27eca7b: jmp    1edaed0 <std::__1::enable_if<__is_forward_iterator<int*>::value&&is_constructible<int, std::__1::iterator_traits<int*>::reference>::value, void>::type std::__1::vector<int, std::__1::allocator<int> >::assign<int*>(int*, int*)@plt>
    0x27eca80: add    rsp,0x8
    0x27eca84: pop    rbx
    0x27eca85: pop    r12
    0x27eca87: pop    r14
    0x27eca89: pop    r15
    0x27eca8b: ret
    */
    throw "TODO: reconstruct 0x27ec9d0";
}
// XP2 pending 0x27a8be0
GameCore::FixedPoint GameCore::Cache::Player::Techs::GetScienceYield() const {
    /* XP2 assembly
    0x27a8be0: push   rbx
    0x27a8be1: mov    rbx,rdi
    0x27a8be4: add    rsi,0x98
    0x27a8beb: call   1f54110 <GameAttribute::Value() const@plt>
    0x27a8bf0: mov    rax,rbx
    0x27a8bf3: pop    rbx
    0x27a8bf4: ret
    */
    throw "TODO: reconstruct 0x27a8be0";
}
// XP2 pending 0x27eca90
std::__1::string GameCore::Cache::Player::Techs::GetScienceYieldToolTip() const {
    /* XP2 assembly
    0x27eca90: push   rbx
    0x27eca91: mov    rbx,rdi
    0x27eca94: add    rsi,0x98
    0x27eca9b: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ecaa0: mov    rax,rbx
    0x27ecaa3: pop    rbx
    0x27ecaa4: ret
    */
    throw "TODO: reconstruct 0x27eca90";
}
// XP2 pending 0x27ecae0
bool GameCore::Cache::Player::Techs::IsResearchingTech(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27ecae0: push   rbp
    0x27ecae1: push   rbx
    0x27ecae2: push   rax
    0x27ecae3: mov    ebp,esi
    0x27ecae5: mov    rbx,rdi
    0x27ecae8: sub    rbx,0xffffffffffffff80
    0x27ecaec: mov    rdi,rbx
    0x27ecaef: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ecaf4: test   eax,eax
    0x27ecaf6: je     27ecb07
    0x27ecaf8: mov    rdi,rbx
    0x27ecafb: call   1e0f7f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x27ecb00: cmp    DWORD PTR [rax],ebp
    0x27ecb02: sete   al
    0x27ecb05: jmp    27ecb09
    0x27ecb07: xor    eax,eax
    0x27ecb09: add    rsp,0x8
    0x27ecb0d: pop    rbx
    0x27ecb0e: pop    rbp
    0x27ecb0f: ret
    */
    throw "TODO: reconstruct 0x27ecae0";
}
// XP2 pending 0x27a8d50
GameCore::TechTypes GameCore::Cache::Player::Techs::GetResearchingTech() const {
    /* XP2 assembly
    0x27a8d50: mov    eax,DWORD PTR [rdi+0xf8]
    0x27a8d56: ret
    */
    throw "TODO: reconstruct 0x27a8d50";
}
// XP2 pending 0x27ecb10
int GameCore::Cache::Player::Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27ecb10: push   rbx
    0x27ecb11: mov    ebx,esi
    0x27ecb13: cmp    ebx,0xffffffff
    0x27ecb16: je     27ecb3a
    0x27ecb18: mov    rdi,QWORD PTR [rdi]
    0x27ecb1b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ecb20: mov    edi,eax
    0x27ecb22: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ecb27: mov    rdi,rax
    0x27ecb2a: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x27ecb2f: mov    rdi,rax
    0x27ecb32: mov    esi,ebx
    0x27ecb34: pop    rbx
    0x27ecb35: jmp    1fb9178 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const@plt>
    0x27ecb3a: xor    eax,eax
    0x27ecb3c: pop    rbx
    0x27ecb3d: ret
    */
    throw "TODO: reconstruct 0x27ecb10";
}
// XP2 pending 0x27a8e50
GameCore::FixedPoint GameCore::Cache::Player::Techs::GetResearchProgress(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27a8e50: push   rbp
    0x27a8e51: push   r14
    0x27a8e53: push   rbx
    0x27a8e54: mov    ebp,edx
    0x27a8e56: mov    rbx,rsi
    0x27a8e59: mov    r14,rdi
    0x27a8e5c: add    rbx,0x68
    0x27a8e60: mov    rdi,rbx
    0x27a8e63: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8e68: cmp    eax,ebp
    0x27a8e6a: jbe    27a8e84
    0x27a8e6c: movsxd rsi,ebp
    0x27a8e6f: mov    rdi,rbx
    0x27a8e72: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a8e77: mov    rdi,r14
    0x27a8e7a: mov    rsi,rax
    0x27a8e7d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27a8e82: jmp    27a8e91
    0x27a8e84: mov    esi,0xffffffff
    0x27a8e89: mov    rdi,r14
    0x27a8e8c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27a8e91: mov    rax,r14
    0x27a8e94: pop    rbx
    0x27a8e95: pop    r14
    0x27a8e97: pop    rbp
    0x27a8e98: ret
    */
    throw "TODO: reconstruct 0x27a8e50";
}
// XP2 pending 0x27a8b30
int GameCore::Cache::Player::Techs::GetTurnsLeft() const {
    /* XP2 assembly
    0x27a8b30: mov    eax,DWORD PTR [rdi+0xfc]
    0x27a8b36: ret
    */
    throw "TODO: reconstruct 0x27a8b30";
}
// XP2 pending 0x27ecb40
int GameCore::Cache::Player::Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27ecb40: mov    eax,0xffffffff
    0x27ecb45: test   esi,esi
    0x27ecb47: js     27ecb6c
    0x27ecb49: mov    rcx,QWORD PTR [rdi+0x108]
    0x27ecb50: sub    rcx,QWORD PTR [rdi+0x100]
    0x27ecb57: shr    rcx,0x2
    0x27ecb5b: cmp    ecx,esi
    0x27ecb5d: jle    27ecb6c
    0x27ecb5f: movsxd rax,esi
    0x27ecb62: mov    rcx,QWORD PTR [rdi+0x100]
    0x27ecb69: mov    eax,DWORD PTR [rcx+rax*4]
    0x27ecb6c: ret
    */
    throw "TODO: reconstruct 0x27ecb40";
}
// XP2 pending 0x27ecb70
bool GameCore::Cache::Player::Techs::CanResearch(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27ecb70: push   rbx
    0x27ecb71: mov    ebx,esi
    0x27ecb73: mov    rdi,QWORD PTR [rdi]
    0x27ecb76: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ecb7b: mov    edi,eax
    0x27ecb7d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ecb82: mov    rdi,rax
    0x27ecb85: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x27ecb8a: mov    rdi,rax
    0x27ecb8d: mov    esi,ebx
    0x27ecb8f: pop    rbx
    0x27ecb90: jmp    1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ecb70";
}
// XP2 pending 0x27a8b00
const GameCore::Cache::Player::Techs::ResearchQueue & GameCore::Cache::Player::Techs::GetResearchQueue() const {
    /* XP2 assembly
    0x27a8b00: sub    rdi,0xffffffffffffff80
    0x27a8b04: mov    rax,rdi
    0x27a8b07: ret
    */
    throw "TODO: reconstruct 0x27a8b00";
}
// XP2 pending 0x27a8b40
bool GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27a8b40: push   rbp
    0x27a8b41: push   rbx
    0x27a8b42: push   rax
    0x27a8b43: mov    ebp,esi
    0x27a8b45: mov    rbx,rdi
    0x27a8b48: add    rbx,0x8
    0x27a8b4c: mov    rdi,rbx
    0x27a8b4f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8b54: cmp    eax,ebp
    0x27a8b56: jbe    27a8b6b
    0x27a8b58: movsxd rsi,ebp
    0x27a8b5b: mov    rdi,rbx
    0x27a8b5e: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a8b63: cmp    BYTE PTR [rax],0x0
    0x27a8b66: setne  al
    0x27a8b69: jmp    27a8b6d
    0x27a8b6b: xor    eax,eax
    0x27a8b6d: add    rsp,0x8
    0x27a8b71: pop    rbx
    0x27a8b72: pop    rbp
    0x27a8b73: ret
    */
    throw "TODO: reconstruct 0x27a8b40";
}
// XP2 pending 0x27a8f20
bool GameCore::Cache::Player::Techs::IsTechRevealed(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27a8f20: push   rbp
    0x27a8f21: push   rbx
    0x27a8f22: push   rax
    0x27a8f23: mov    ebp,esi
    0x27a8f25: mov    rbx,rdi
    0x27a8f28: add    rbx,0x20
    0x27a8f2c: mov    rdi,rbx
    0x27a8f2f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8f34: cmp    eax,ebp
    0x27a8f36: jbe    27a8f4b
    0x27a8f38: movsxd rsi,ebp
    0x27a8f3b: mov    rdi,rbx
    0x27a8f3e: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a8f43: cmp    BYTE PTR [rax],0x0
    0x27a8f46: setne  al
    0x27a8f49: jmp    27a8f4d
    0x27a8f4b: xor    eax,eax
    0x27a8f4d: add    rsp,0x8
    0x27a8f51: pop    rbx
    0x27a8f52: pop    rbp
    0x27a8f53: ret
    */
    throw "TODO: reconstruct 0x27a8f20";
}
// XP2 pending 0x27a8ea0
bool GameCore::Cache::Player::Techs::HasBoostBeenTriggered(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27a8ea0: push   rbp
    0x27a8ea1: push   rbx
    0x27a8ea2: push   rax
    0x27a8ea3: mov    ebp,esi
    0x27a8ea5: mov    rbx,rdi
    0x27a8ea8: add    rbx,0x38
    0x27a8eac: mov    rdi,rbx
    0x27a8eaf: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8eb4: cmp    eax,ebp
    0x27a8eb6: jbe    27a8ecb
    0x27a8eb8: movsxd rsi,ebp
    0x27a8ebb: mov    rdi,rbx
    0x27a8ebe: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a8ec3: cmp    BYTE PTR [rax],0x0
    0x27a8ec6: setne  al
    0x27a8ec9: jmp    27a8ecd
    0x27a8ecb: xor    eax,eax
    0x27a8ecd: add    rsp,0x8
    0x27a8ed1: pop    rbx
    0x27a8ed2: pop    rbp
    0x27a8ed3: ret
    */
    throw "TODO: reconstruct 0x27a8ea0";
}
// XP2 pending 0x27a8ee0
bool GameCore::Cache::Player::Techs::CanTriggerBoost(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x27a8ee0: push   rbp
    0x27a8ee1: push   rbx
    0x27a8ee2: push   rax
    0x27a8ee3: mov    ebp,esi
    0x27a8ee5: mov    rbx,rdi
    0x27a8ee8: lea    rdi,[rbx+0x38]
    0x27a8eec: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a8ef1: cmp    eax,ebp
    0x27a8ef3: jbe    27a8f0c
    0x27a8ef5: add    rbx,0x50
    0x27a8ef9: movsxd rsi,ebp
    0x27a8efc: mov    rdi,rbx
    0x27a8eff: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a8f04: cmp    BYTE PTR [rax],0x0
    0x27a8f07: setne  al
    0x27a8f0a: jmp    27a8f0e
    0x27a8f0c: xor    eax,eax
    0x27a8f0e: add    rsp,0x8
    0x27a8f12: pop    rbx
    0x27a8f13: pop    rbp
    0x27a8f14: ret
    */
    throw "TODO: reconstruct 0x27a8ee0";
}
// XP2 pending 0x27ec760
void GameCore::Cache::Player::Techs::Fill(const GameCore::Player::Techs * pkTechs, GameCore::Cache::Player::Techs::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27ec760: push   rbp
    0x27ec761: push   r15
    0x27ec763: push   r14
    0x27ec765: push   r13
    0x27ec767: push   r12
    0x27ec769: push   rbx
    0x27ec76a: sub    rsp,0x68
    0x27ec76e: mov    r14,rsi
    0x27ec771: mov    r15,rdi
    0x27ec774: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x27ec779: mov    rdi,rax
    0x27ec77c: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x27ec781: lea    r12,[r14+0x78]
    0x27ec785: mov    ebx,eax
    0x27ec787: mov    rdi,r12
    0x27ec78a: mov    rsi,rbx
    0x27ec78d: call   1e02cf0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec792: mov    rdi,r12
    0x27ec795: call   1f36f60 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ec79a: mov    r12,rax
    0x27ec79d: mov    rdi,r15
    0x27ec7a0: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x27ec7a5: mov    rdi,rax
    0x27ec7a8: call   1f9e040 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() const@plt>
    0x27ec7ad: shl    rbx,0x2
    0x27ec7b1: mov    rdi,r12
    0x27ec7b4: mov    rsi,rax
    0x27ec7b7: mov    rdx,rbx
    0x27ec7ba: call   1e25e30 <memcpy@plt>
    0x27ec7bf: lea    rsi,[r14+0xf0]
    0x27ec7c6: mov    rdi,r15
    0x27ec7c9: call   1ec6560 <GameCore::Cache::Player::Techs::Fill(GameCore::Player::Techs const*, GameCore::PlayerTechs::Reflection::Variants1*)@plt>
    0x27ec7ce: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x27ec7d3: mov    rdi,rax
    0x27ec7d6: call   1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x27ec7db: mov    ebp,eax
    0x27ec7dd: lea    rbx,[r14+0x30]
    0x27ec7e1: mov    r12d,ebp
    0x27ec7e4: mov    rdi,rbx
    0x27ec7e7: mov    rsi,r12
    0x27ec7ea: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec7ef: mov    rdi,rbx
    0x27ec7f2: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ec7f7: mov    rbx,rax
    0x27ec7fa: lea    rdi,[r15+0x168]
    0x27ec801: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27ec806: mov    rdi,rbx
    0x27ec809: mov    rsi,rax
    0x27ec80c: mov    rdx,r12
    0x27ec80f: call   1e25e30 <memcpy@plt>
    0x27ec814: lea    r13,[r14+0x48]
    0x27ec818: mov    rdi,r13
    0x27ec81b: mov    rsi,r12
    0x27ec81e: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec823: test   ebp,ebp
    0x27ec825: je     27ec853
    0x27ec827: xor    ebx,ebx
    0x27ec829: nop    DWORD PTR [rax+0x0]
    0x27ec830: mov    rdi,r15
    0x27ec833: mov    esi,ebx
    0x27ec835: call   1f98d90 <GameCore::Player::Techs::CanTriggerBoost(GameCore::TechTypes) const@plt>
    0x27ec83a: mov    ebp,eax
    0x27ec83c: mov    rdi,r13
    0x27ec83f: mov    rsi,rbx
    0x27ec842: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ec847: mov    BYTE PTR [rax],bpl
    0x27ec84a: add    rbx,0x1
    0x27ec84e: cmp    r12,rbx
    0x27ec851: jne    27ec830
    0x27ec853: mov    rdi,r14
    0x27ec856: mov    rsi,r12
    0x27ec859: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec85e: mov    rdi,r14
    0x27ec861: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ec866: mov    rbx,rax
    0x27ec869: lea    rdi,[r15+0x140]
    0x27ec870: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27ec875: mov    rdi,rbx
    0x27ec878: mov    rsi,rax
    0x27ec87b: mov    rdx,r12
    0x27ec87e: call   1e25e30 <memcpy@plt>
    0x27ec883: lea    r13,[r14+0x18]
    0x27ec887: mov    rdi,r13
    0x27ec88a: mov    rsi,r12
    0x27ec88d: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec892: test   r12d,r12d
    0x27ec895: je     27ec8c3
    0x27ec897: xor    ebx,ebx
    0x27ec899: nop    DWORD PTR [rax+0x0]
    0x27ec8a0: mov    rdi,r15
    0x27ec8a3: mov    esi,ebx
    0x27ec8a5: call   1f08b10 <GameCore::Player::Techs::IsTechRevealed(GameCore::TechTypes) const@plt>
    0x27ec8aa: mov    ebp,eax
    0x27ec8ac: mov    rdi,r13
    0x27ec8af: mov    rsi,rbx
    0x27ec8b2: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ec8b7: mov    BYTE PTR [rax],bpl
    0x27ec8ba: add    rbx,0x1
    0x27ec8be: cmp    r12,rbx
    0x27ec8c1: jne    27ec8a0
    0x27ec8c3: lea    rbx,[r14+0x60]
    0x27ec8c7: mov    rdi,rbx
    0x27ec8ca: mov    rsi,r12
    0x27ec8cd: call   1f74be0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ec8d2: mov    rdi,rbx
    0x27ec8d5: call   1f44d30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ec8da: mov    rbx,rax
    0x27ec8dd: lea    rdi,[r15+0x190]
    0x27ec8e4: call   1e01130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27ec8e9: shl    r12,0x2
    0x27ec8ed: mov    rdi,rbx
    0x27ec8f0: mov    rsi,rax
    0x27ec8f3: mov    rdx,r12
    0x27ec8f6: call   1e25e30 <memcpy@plt>
    0x27ec8fb: lea    rbx,[rsp+0x8]
    0x27ec900: mov    edx,0x1
    0x27ec905: mov    rdi,rbx
    0x27ec908: mov    rsi,r15
    0x27ec90b: call   1fa2ff0 <GameCore::Player::Techs::CalculateScienceYield(bool) const@plt>
    0x27ec910: add    r14,0x90
    0x27ec917: mov    rdi,r14
    0x27ec91a: mov    rsi,rbx
    0x27ec91d: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27ec922: lea    rdi,[rsp+0x8]
    0x27ec927: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ec92c: add    rsp,0x68
    0x27ec930: pop    rbx
    0x27ec931: pop    r12
    0x27ec933: pop    r13
    0x27ec935: pop    r14
    0x27ec937: pop    r15
    0x27ec939: pop    rbp
    0x27ec93a: ret
    0x27ec93b: mov    rbx,rax
    0x27ec93e: lea    rdi,[rsp+0x8]
    0x27ec943: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ec948: mov    rdi,rbx
    0x27ec94b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ec760";
}
// XP2 pending 0x27ec6b0
void GameCore::Cache::Player::Techs::Check(const GameCore::Player::Techs * pkTechs, const GameCore::Cache::Player::Techs::Values & kValues) {
    /* XP2 assembly
    0x27ec6b0: push   r15
    0x27ec6b2: push   r14
    0x27ec6b4: push   rbx
    0x27ec6b5: sub    rsp,0x130
    0x27ec6bc: mov    rbx,rsi
    0x27ec6bf: mov    r14,rdi
    0x27ec6c2: lea    r15,[rsp+0x38]
    0x27ec6c7: mov    rdi,r15
    0x27ec6ca: call   1e60e10 <GameCore::Cache::Player::Techs::Values::Values()@plt>
    0x27ec6cf: xor    edx,edx
    0x27ec6d1: mov    rdi,r14
    0x27ec6d4: mov    rsi,r15
    0x27ec6d7: call   1e81d80 <GameCore::Cache::Player::Techs::Fill(GameCore::Player::Techs const*, GameCore::Cache::Player::Techs::Values&, bool)@plt>
    0x27ec6dc: add    rbx,0x90
    0x27ec6e3: lea    rdi,[rsp+0x8]
    0x27ec6e8: mov    rsi,rbx
    0x27ec6eb: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ec6f0: lea    rsi,[rsp+0xc8]
    0x27ec6f8: lea    rdi,[rsp+0x20]
    0x27ec6fd: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ec702: lea    rdi,[rsp+0x20]
    0x27ec707: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ec70c: lea    rdi,[rsp+0x8]
    0x27ec711: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ec716: lea    rdi,[rsp+0x38]
    0x27ec71b: call   1f17be0 <GameCore::Cache::Player::Techs::Values::~Values()@plt>
    0x27ec720: add    rsp,0x130
    0x27ec727: pop    rbx
    0x27ec728: pop    r14
    0x27ec72a: pop    r15
    0x27ec72c: ret
    0x27ec72d: mov    rbx,rax
    0x27ec730: lea    rdi,[rsp+0x8]
    0x27ec735: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ec73a: jmp    27ec741
    0x27ec73c: jmp    27ec73e
    0x27ec73e: mov    rbx,rax
    0x27ec741: lea    rdi,[rsp+0x38]
    0x27ec746: call   1f17be0 <GameCore::Cache::Player::Techs::Values::~Values()@plt>
    0x27ec74b: mov    rdi,rbx
    0x27ec74e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ec6b0";
}
// XP2 pending 0x27ecab0
void GameCore::Cache::Player::Techs::Fill(const GameCore::Player::Techs * pkTechs, GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27ecab0: push   r14
    0x27ecab2: push   rbx
    0x27ecab3: push   rax
    0x27ecab4: mov    r14,rsi
    0x27ecab7: mov    rbx,rdi
    0x27ecaba: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x27ecabf: mov    DWORD PTR [r14],eax
    0x27ecac2: mov    rdi,rbx
    0x27ecac5: call   1e6ce10 <GameCore::Player::Techs::GetTurnsLeft() const@plt>
    0x27ecaca: mov    DWORD PTR [r14+0x4],eax
    0x27ecace: add    rsp,0x8
    0x27ecad2: pop    rbx
    0x27ecad3: pop    r14
    0x27ecad5: ret
    */
    throw "TODO: reconstruct 0x27ecab0";
}
// XP2 pending 0x27ec950
void GameCore::Cache::Player::Techs::GetTurnsLeftForTechs(const GameCore::Player::Techs * pkTechs, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForTech, GameCore::FixedPoint xScienceYield) {
    /* XP2 assembly
    0x27ec950: push   rbp
    0x27ec951: push   r15
    0x27ec953: push   r14
    0x27ec955: push   r13
    0x27ec957: push   r12
    0x27ec959: push   rbx
    0x27ec95a: push   rax
    0x27ec95b: mov    r14,rdx
    0x27ec95e: mov    r12,rsi
    0x27ec961: mov    r15,rdi
    0x27ec964: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x27ec969: mov    rdi,rax
    0x27ec96c: call   1e4c6d0 <GameCore::Game::Techs::GetNumTechs() const@plt>
    0x27ec971: mov    ebx,eax
    0x27ec973: mov    r13d,ebx
    0x27ec976: mov    rdi,r12
    0x27ec979: mov    rsi,r13
    0x27ec97c: call   1e5b3f0 <std::__1::vector<int, std::__1::allocator<int> >::resize(unsigned long)@plt>
    0x27ec981: test   ebx,ebx
    0x27ec983: je     27ec9b8
    0x27ec985: xor    ebx,ebx
    0x27ec987: mov    rbp,rsp
    0x27ec98a: nop    WORD PTR [rax+rax*1+0x0]
    0x27ec990: mov    rdi,rbp
    0x27ec993: mov    rsi,r14
    0x27ec996: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27ec99b: mov    rdi,r15
    0x27ec99e: mov    esi,ebx
    0x27ec9a0: mov    rdx,rbp
    0x27ec9a3: call   1faa090 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes, FixedPointT<8u>) const@plt>
    0x27ec9a8: mov    rcx,QWORD PTR [r12]
    0x27ec9ac: mov    DWORD PTR [rcx+rbx*4],eax
    0x27ec9af: add    rbx,0x1
    0x27ec9b3: cmp    r13,rbx
    0x27ec9b6: jne    27ec990
    0x27ec9b8: add    rsp,0x8
    0x27ec9bc: pop    rbx
    0x27ec9bd: pop    r12
    0x27ec9bf: pop    r13
    0x27ec9c1: pop    r14
    0x27ec9c3: pop    r15
    0x27ec9c5: pop    rbp
    0x27ec9c6: ret
    */
    throw "TODO: reconstruct 0x27ec950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Techs::Values
// XP2 pending 0x27ecba0
GameCore::Cache::Player::Techs::Values::Values() {
    /* XP2 assembly
    0x27ecba0: push   rbp
    0x27ecba1: push   r15
    0x27ecba3: push   r14
    0x27ecba5: push   r13
    0x27ecba7: push   r12
    0x27ecba9: push   rbx
    0x27ecbaa: sub    rsp,0x18
    0x27ecbae: mov    rbx,rdi
    0x27ecbb1: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbb6: lea    r14,[rbx+0x18]
    0x27ecbba: mov    rdi,r14
    0x27ecbbd: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbc2: lea    r15,[rbx+0x30]
    0x27ecbc6: mov    rdi,r15
    0x27ecbc9: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbce: lea    r12,[rbx+0x48]
    0x27ecbd2: mov    rdi,r12
    0x27ecbd5: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbda: lea    r13,[rbx+0x60]
    0x27ecbde: mov    rdi,r13
    0x27ecbe1: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbe6: lea    rbp,[rbx+0x78]
    0x27ecbea: mov    rdi,rbp
    0x27ecbed: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27ecbf2: lea    rdi,[rsp+0x10]
    0x27ecbf7: xor    esi,esi
    0x27ecbf9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27ecbfe: lea    rdi,[rsp+0x8]
    0x27ecc03: xor    esi,esi
    0x27ecc05: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27ecc0a: lea    rdi,[rbx+0x90]
    0x27ecc11: lea    rdx,[rsp+0x10]
    0x27ecc16: lea    rcx,[rsp+0x8]
    0x27ecc1b: mov    esi,0x1
    0x27ecc20: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27ecc25: add    rbx,0xf0
    0x27ecc2c: mov    rdi,rbx
    0x27ecc2f: call   1f1e940 <GameCore::PlayerTechs::Reflection::Variants1::Variants1()@plt>
    0x27ecc34: add    rsp,0x18
    0x27ecc38: pop    rbx
    0x27ecc39: pop    r12
    0x27ecc3b: pop    r13
    0x27ecc3d: pop    r14
    0x27ecc3f: pop    r15
    0x27ecc41: pop    rbp
    0x27ecc42: ret
    0x27ecc43: mov    QWORD PTR [rsp],rax
    0x27ecc47: jmp    27ecc6d
    0x27ecc49: mov    QWORD PTR [rsp],rax
    0x27ecc4d: jmp    27ecc75
    0x27ecc4f: mov    QWORD PTR [rsp],rax
    0x27ecc53: jmp    27ecc7d
    0x27ecc55: mov    QWORD PTR [rsp],rax
    0x27ecc59: jmp    27ecc85
    0x27ecc5b: mov    QWORD PTR [rsp],rax
    0x27ecc5f: jmp    27ecc8d
    0x27ecc61: mov    QWORD PTR [rsp],rax
    0x27ecc65: mov    rdi,rbp
    0x27ecc68: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc6d: mov    rdi,r13
    0x27ecc70: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc75: mov    rdi,r12
    0x27ecc78: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc7d: mov    rdi,r15
    0x27ecc80: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc85: mov    rdi,r14
    0x27ecc88: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc8d: mov    rdi,rbx
    0x27ecc90: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecc95: mov    rdi,QWORD PTR [rsp]
    0x27ecc99: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ecba0";
}
// XP2 pending 0x27ecca0
GameCore::Cache::Player::Techs::Values::~Values() {
    /* XP2 assembly
    0x27ecca0: push   rbx
    0x27ecca1: mov    rbx,rdi
    0x27ecca4: lea    rdi,[rbx+0x90]
    0x27eccab: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27eccb0: lea    rdi,[rbx+0x78]
    0x27eccb4: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27eccb9: lea    rdi,[rbx+0x60]
    0x27eccbd: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27eccc2: lea    rdi,[rbx+0x48]
    0x27eccc6: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ecccb: lea    rdi,[rbx+0x30]
    0x27ecccf: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27eccd4: lea    rdi,[rbx+0x18]
    0x27eccd8: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27eccdd: mov    rdi,rbx
    0x27ecce0: pop    rbx
    0x27ecce1: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27ecca0";
}
#endif // XP2 scaffold
