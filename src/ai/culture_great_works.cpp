
#if 0 // XP2 scaffold
// GameCore::AI::CultureAi_GreatWorks
// XP2 pending 0x2046c80
GameCore::AI::CultureAi_GreatWorks::~CultureAi_GreatWorks() {
    /* XP2 assembly
    0x2046c80: push   rbx
    0x2046c81: mov    rbx,rdi
    0x2046c84: mov    rax,QWORD PTR [rip+0x1abfcbd]        # 3b06948 <vtable for GameCore::AI::CultureAi_GreatWorks+0xfdd98>
    0x2046c8b: add    rax,0x10
    0x2046c8f: mov    QWORD PTR [rbx],rax
    0x2046c92: lea    rdi,[rbx+0x68]
    0x2046c96: call   1f6e300 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2046c9b: lea    rdi,[rbx+0x50]
    0x2046c9f: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2046ca4: lea    rdi,[rbx+0x38]
    0x2046ca8: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2046cad: lea    rdi,[rbx+0x28]
    0x2046cb1: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2046cb6: mov    rdi,rbx
    0x2046cb9: pop    rbx
    0x2046cba: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x2046c80";
}
// XP2 pending 0x2059b20
GameCore::AI::CultureAi_GreatWorks::~CultureAi_GreatWorks() {
    /* XP2 assembly
    0x2059b20: push   rbx
    0x2059b21: mov    rbx,rdi
    0x2059b24: call   1e451d0 <GameCore::AI::CultureAi_GreatWorks::~CultureAi_GreatWorks()@plt>
    0x2059b29: mov    rdi,rbx
    0x2059b2c: pop    rbx
    0x2059b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2059b20";
}
// XP2 pending 0x203de40
GameCore::AI::CultureAi_GreatWorks & GameCore::AI::CultureAi_GreatWorks::operator=(const GameCore::AI::CultureAi_GreatWorks &) {
    /* XP2 assembly
    0x203de40: push   r14
    0x203de42: push   rbx
    0x203de43: push   rax
    0x203de44: mov    rbx,rsi
    0x203de47: mov    r14,rdi
    0x203de4a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x203de4f: lea    rdi,[r14+0x28]
    0x203de53: lea    rsi,[rbx+0x28]
    0x203de57: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x203de5c: mov    al,BYTE PTR [rbx+0x30]
    0x203de5f: mov    BYTE PTR [r14+0x30],al
    0x203de63: lea    rdi,[r14+0x38]
    0x203de67: lea    rsi,[rbx+0x38]
    0x203de6b: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203de70: lea    rdi,[r14+0x50]
    0x203de74: lea    rsi,[rbx+0x50]
    0x203de78: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203de7d: lea    rdi,[r14+0x68]
    0x203de81: add    rbx,0x68
    0x203de85: mov    rsi,rbx
    0x203de88: call   1eb8870 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203de8d: mov    rax,r14
    0x203de90: add    rsp,0x8
    0x203de94: pop    rbx
    0x203de95: pop    r14
    0x203de97: ret
    */
    throw "TODO: reconstruct 0x203de40";
}
// XP2 pending 0x2046d00
GameCore::AI::CultureAi_GreatWorks & GameCore::AI::CultureAi_GreatWorks::operator=(GameCore::AI::CultureAi_GreatWorks &&) {
    /* XP2 assembly
    0x2046d00: push   r14
    0x2046d02: push   rbx
    0x2046d03: push   rax
    0x2046d04: mov    rbx,rsi
    0x2046d07: mov    r14,rdi
    0x2046d0a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x2046d0f: lea    rdi,[r14+0x28]
    0x2046d13: lea    rsi,[rbx+0x28]
    0x2046d17: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x2046d1c: mov    al,BYTE PTR [rbx+0x30]
    0x2046d1f: mov    BYTE PTR [r14+0x30],al
    0x2046d23: lea    rdi,[r14+0x38]
    0x2046d27: lea    rsi,[rbx+0x38]
    0x2046d2b: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2046d30: lea    rdi,[r14+0x50]
    0x2046d34: lea    rsi,[rbx+0x50]
    0x2046d38: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2046d3d: lea    rdi,[r14+0x68]
    0x2046d41: add    rbx,0x68
    0x2046d45: mov    rsi,rbx
    0x2046d48: call   1e1ab00 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2046d4d: mov    rax,r14
    0x2046d50: add    rsp,0x8
    0x2046d54: pop    rbx
    0x2046d55: pop    r14
    0x2046d57: ret
    */
    throw "TODO: reconstruct 0x2046d00";
}
// XP2 pending 0x2053f80
GameCore::AI::CultureAi_GreatWorks::CultureAi_GreatWorks() {
    /* XP2 assembly
    0x2053f80: push   r15
    0x2053f82: push   r14
    0x2053f84: push   r13
    0x2053f86: push   r12
    0x2053f88: push   rbx
    0x2053f89: mov    rbx,rdi
    0x2053f8c: call   1f4b010 <Platform::Job::Job()@plt>
    0x2053f91: mov    rax,QWORD PTR [rip+0x1ab29b0]        # 3b06948 <vtable for GameCore::AI::CultureAi_GreatWorks+0xfdd98>
    0x2053f98: add    rax,0x10
    0x2053f9c: mov    QWORD PTR [rbx],rax
    0x2053f9f: lea    r14,[rbx+0x28]
    0x2053fa3: mov    rdi,r14
    0x2053fa6: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2053fab: mov    BYTE PTR [rbx+0x30],0x0
    0x2053faf: lea    r15,[rbx+0x38]
    0x2053fb3: mov    rdi,r15
    0x2053fb6: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2053fbb: lea    r13,[rbx+0x50]
    0x2053fbf: mov    rdi,r13
    0x2053fc2: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2053fc7: lea    rdi,[rbx+0x68]
    0x2053fcb: call   1e379b0 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2053fd0: pop    rbx
    0x2053fd1: pop    r12
    0x2053fd3: pop    r13
    0x2053fd5: pop    r14
    0x2053fd7: pop    r15
    0x2053fd9: ret
    0x2053fda: mov    r12,rax
    0x2053fdd: mov    rdi,r13
    0x2053fe0: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2053fe5: jmp    2053fea
    0x2053fe7: mov    r12,rax
    0x2053fea: mov    rdi,r15
    0x2053fed: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2053ff2: jmp    2053ff7
    0x2053ff4: mov    r12,rax
    0x2053ff7: mov    rdi,r14
    0x2053ffa: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2053fff: mov    rdi,rbx
    0x2054002: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2054007: mov    rdi,r12
    0x205400a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2053f80";
}
// XP2 pending 0x2054010
void GameCore::AI::CultureAi_GreatWorks::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2054010: push   r14
    0x2054012: push   rbx
    0x2054013: push   rax
    0x2054014: mov    rbx,rdi
    0x2054017: mov    r14,rsp
    0x205401a: mov    rdi,r14
    0x205401d: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x2054022: lea    rdi,[rbx+0x28]
    0x2054026: mov    rsi,r14
    0x2054029: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x205402e: mov    rdi,r14
    0x2054031: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2054036: mov    BYTE PTR [rbx+0x30],0x0
    0x205403a: add    rbx,0x68
    0x205403e: mov    rdi,rbx
    0x2054041: call   1fad790 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2054046: add    rsp,0x8
    0x205404a: pop    rbx
    0x205404b: pop    r14
    0x205404d: ret
    */
    throw "TODO: reconstruct 0x2054010";
}
// XP2 pending 0x2051800
void GameCore::AI::CultureAi_GreatWorks::ResetTurn() {
    /* XP2 assembly
    0x2051800: mov    BYTE PTR [rdi+0x30],0x0
    0x2051804: add    rdi,0x68
    0x2051808: jmp    1fad790 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2051800";
}
// XP2 pending 0x2054050
void GameCore::AI::CultureAi_GreatWorks::DoTurnActivate() {
    /* XP2 assembly
    0x2054050: lea    rsi,[rdi+0x50]
    0x2054054: add    rdi,0x38
    0x2054058: jmp    1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2054050";
}
// XP2 pending 0x2054060
void GameCore::AI::CultureAi_GreatWorks::ExecuteRequests() {
    /* XP2 assembly
    0x2054060: push   r15
    0x2054062: push   r14
    0x2054064: push   r13
    0x2054066: push   r12
    0x2054068: push   rbx
    0x2054069: sub    rsp,0x70
    0x205406d: mov    r15,rdi
    0x2054070: lea    r14,[r15+0x68]
    0x2054074: mov    rdi,r14
    0x2054077: call   1ee1dd0 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205407c: mov    rbx,rax
    0x205407f: mov    rdi,r14
    0x2054082: call   1f45c80 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054087: mov    r12,rax
    0x205408a: cmp    rbx,r12
    0x205408d: je     20540f8
    0x205408f: add    r15,0x28
    0x2054093: mov    r13,rsp
    0x2054096: cs nop WORD PTR [rax+rax*1+0x0]
    0x20540a0: mov    rdi,r15
    0x20540a3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20540a8: mov    rdi,rax
    0x20540ab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20540b0: xor    edx,edx
    0x20540b2: xor    ecx,ecx
    0x20540b4: mov    edi,eax
    0x20540b6: mov    rsi,rbx
    0x20540b9: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x20540be: test   al,al
    0x20540c0: je     20540ef
    0x20540c2: mov    rdi,r15
    0x20540c5: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20540ca: mov    rdi,rax
    0x20540cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20540d2: mov    rdi,r13
    0x20540d5: mov    esi,eax
    0x20540d7: mov    rdx,rbx
    0x20540da: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x20540df: mov    rdi,r13
    0x20540e2: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x20540e7: mov    rdi,r13
    0x20540ea: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x20540ef: add    rbx,0x50
    0x20540f3: cmp    r12,rbx
    0x20540f6: jne    20540a0
    0x20540f8: mov    rdi,r14
    0x20540fb: call   1fad790 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2054100: add    rsp,0x70
    0x2054104: pop    rbx
    0x2054105: pop    r12
    0x2054107: pop    r13
    0x2054109: pop    r14
    0x205410b: pop    r15
    0x205410d: ret
    0x205410e: mov    rbx,rax
    0x2054111: mov    rdi,rsp
    0x2054114: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2054119: mov    rdi,rbx
    0x205411c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2054060";
}
// XP2 pending 0x2054130
GameCore::FixedPoint GameCore::AI::CultureAi_GreatWorks::GetGreatWorkValue(GameCore::GreatWorkListIndex index) const {
    /* XP2 assembly
    0x2054130: push   rbp
    0x2054131: push   r14
    0x2054133: push   rbx
    0x2054134: mov    ebp,edx
    0x2054136: mov    rbx,rsi
    0x2054139: mov    r14,rdi
    0x205413c: test   ebp,ebp
    0x205413e: js     2054168
    0x2054140: add    rbx,0x38
    0x2054144: mov    rdi,rbx
    0x2054147: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205414c: cmp    eax,ebp
    0x205414e: jle    2054168
    0x2054150: movsxd rsi,ebp
    0x2054153: mov    rdi,rbx
    0x2054156: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x205415b: mov    rdi,r14
    0x205415e: mov    rsi,rax
    0x2054161: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2054166: jmp    2054175
    0x2054168: mov    esi,0x186a0
    0x205416d: mov    rdi,r14
    0x2054170: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054175: mov    rax,r14
    0x2054178: pop    rbx
    0x2054179: pop    r14
    0x205417b: pop    rbp
    0x205417c: ret
    */
    throw "TODO: reconstruct 0x2054130";
}
// XP2 pending 0x2053f40
AutoVariableString GameCore::AI::CultureAi_GreatWorks::toString() const {
    /* XP2 assembly
    0x2053f40: push   r14
    0x2053f42: push   rbx
    0x2053f43: push   rax
    0x2053f44: mov    rbx,rdi
    0x2053f47: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2053f4c: mov    esi,0x40
    0x2053f51: mov    rdi,rbx
    0x2053f54: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2053f59: mov    rax,rbx
    0x2053f5c: add    rsp,0x8
    0x2053f60: pop    rbx
    0x2053f61: pop    r14
    0x2053f63: ret
    0x2053f64: mov    r14,rax
    0x2053f67: mov    rdi,rbx
    0x2053f6a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2053f6f: mov    rdi,r14
    0x2053f72: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2053f40";
}
// XP2 pending 0x2054d10
void GameCore::AI::CultureAi_GreatWorks::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x2054d10: push   rbp
    0x2054d11: push   r15
    0x2054d13: push   r14
    0x2054d15: push   r13
    0x2054d17: push   r12
    0x2054d19: push   rbx
    0x2054d1a: sub    rsp,0x328
    0x2054d21: mov    rbx,rdi
    0x2054d24: lea    rdi,[rsp+0x28]
    0x2054d29: call   1f51220 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054d2e: lea    rdi,[rsp+0x60]
    0x2054d33: call   1e35270 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054d38: mov    QWORD PTR [rsp+0xa0],rbx
    0x2054d40: lea    rdi,[rbx+0x28]
    0x2054d44: mov    QWORD PTR [rsp+0x18],rdi
    0x2054d49: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2054d4e: mov    rdi,rax
    0x2054d51: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2054d56: mov    rdi,rax
    0x2054d59: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2054d5e: lea    esi,[rax+rax*4]
    0x2054d61: lea    rdi,[rsp+0x28]
    0x2054d66: call   1e13d80 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2054d6b: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2054d70: mov    rdi,rax
    0x2054d73: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2054d78: mov    rdi,rax
    0x2054d7b: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2054d80: mov    ebx,eax
    0x2054d82: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2054d87: mov    rdi,rax
    0x2054d8a: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2054d8f: mov    rdi,rax
    0x2054d92: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2054d97: imul   ebx,eax
    0x2054d9a: lea    rdi,[rsp+0x60]
    0x2054d9f: mov    rsi,rbx
    0x2054da2: call   1f2a560 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2054da7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2054dac: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2054db1: mov    rdi,rax
    0x2054db4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2054db9: mov    rbx,rax
    0x2054dbc: mov    rdi,rbx
    0x2054dbf: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2054dc4: mov    QWORD PTR [rsp+0x148],rax
    0x2054dcc: mov    rdi,rbx
    0x2054dcf: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2054dd4: mov    QWORD PTR [rsp+0x280],rax
    0x2054ddc: lea    rdi,[rsp+0x148]
    0x2054de4: lea    rsi,[rsp+0x280]
    0x2054dec: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2054df1: test   al,al
    0x2054df3: je     2055030
    0x2054df9: lea    rbp,[rsp+0x148]
    0x2054e01: lea    r14,[rsp+0x28]
    0x2054e06: mov    rdi,rbp
    0x2054e09: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2054e0e: mov    r15,rax
    0x2054e11: mov    rdi,r15
    0x2054e14: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2054e19: mov    rdi,rax
    0x2054e1c: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x2054e21: mov    rbx,rax
    0x2054e24: mov    rdi,rbx
    0x2054e27: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054e2c: mov    r12,rax
    0x2054e2f: mov    rdi,rbx
    0x2054e32: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054e37: mov    rbx,rax
    0x2054e3a: cmp    r12,rbx
    0x2054e3d: je     2055010
    0x2054e43: mov    QWORD PTR [rsp+0x50],rbx
    0x2054e48: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2054e4d: mov    esi,DWORD PTR [r12]
    0x2054e51: mov    rdi,rax
    0x2054e54: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2054e59: mov    rdi,rax
    0x2054e5c: call   1f93ad0 <GameCore::Definition::Building::GetGreatWorkCollection() const@plt>
    0x2054e61: mov    rbp,rax
    0x2054e64: mov    rdi,rbp
    0x2054e67: call   1f83bc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::begin() const@plt>
    0x2054e6c: mov    rbx,rax
    0x2054e6f: mov    rdi,rbp
    0x2054e72: call   1ebebd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::end() const@plt>
    0x2054e77: mov    QWORD PTR [rsp+0x58],rax
    0x2054e7c: cmp    rbx,rax
    0x2054e7f: je     2054ff0
    0x2054e85: lea    rax,[r12+0x8]
    0x2054e8a: mov    QWORD PTR [rsp+0x8],rax
    0x2054e8f: mov    DWORD PTR [rsp+0x4],0x0
    0x2054e97: mov    QWORD PTR [rsp+0x48],r15
    0x2054e9c: mov    QWORD PTR [rsp+0x40],r12
    0x2054ea1: mov    rdi,r14
    0x2054ea4: call   1ed3480 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054ea9: mov    DWORD PTR [rsp+0x24],eax
    0x2054ead: mov    rdi,r15
    0x2054eb0: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2054eb5: mov    DWORD PTR [rsp+0x14],eax
    0x2054eb9: mov    rdi,QWORD PTR [rsp+0x18]
    0x2054ebe: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2054ec3: mov    QWORD PTR [rsp+0x80],rax
    0x2054ecb: mov    rdi,r14
    0x2054ece: mov    rsi,r12
    0x2054ed1: lea    rdx,[rsp+0x14]
    0x2054ed6: lea    rcx,[rsp+0x24]
    0x2054edb: mov    r8,rbx
    0x2054ede: lea    r9,[rsp+0x80]
    0x2054ee6: call   1e87cd0 <unsigned int Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back<GameCore::BuildingTypes const&, unsigned int, unsigned int&, GameCore::Definition::Building_GreatWork const* const&, GameCore::Player::Instance const*>(GameCore::BuildingTypes const&, unsigned int&&, unsigned int&, GameCore::Definition::Building_GreatWork const* const&, GameCore::Player::Instance const*&&)@plt>
    0x2054eeb: mov    rdi,QWORD PTR [rbx]
    0x2054eee: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x2054ef3: test   eax,eax
    0x2054ef5: je     2054fba
    0x2054efb: mov    r15d,DWORD PTR [rsp+0x4]
    0x2054f00: xor    ebp,ebp
    0x2054f02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054f10: lea    r13,[r15+rbp*1]
    0x2054f14: mov    esi,r13d
    0x2054f17: mov    rdi,QWORD PTR [rsp+0x8]
    0x2054f1c: call   1ef24d0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2054f21: mov    r14,rax
    0x2054f24: cmp    DWORD PTR [r14+0x4],0xffffffff
    0x2054f29: je     2054f80
    0x2054f2b: add    r14,0x4
    0x2054f2f: lea    r12,[rsp+0x60]
    0x2054f34: mov    rdi,r12
    0x2054f37: call   1f5cde0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054f3c: mov    DWORD PTR [rsp+0x14],eax
    0x2054f40: mov    DWORD PTR [rsp+0x7c],r13d
    0x2054f45: mov    rdi,QWORD PTR [rsp+0x18]
    0x2054f4a: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2054f4f: mov    QWORD PTR [rsp+0x80],rax
    0x2054f57: mov    rdi,r12
    0x2054f5a: mov    rsi,r14
    0x2054f5d: lea    rdx,[rsp+0x14]
    0x2054f62: lea    rcx,[rsp+0x24]
    0x2054f67: lea    r8,[rsp+0x7c]
    0x2054f6c: lea    r9,[rsp+0x80]
    0x2054f74: call   1f3c240 <unsigned int Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back<GameCore::GreatWorkListIndex const&, unsigned int&, unsigned int&, unsigned int, GameCore::Player::Instance const*>(GameCore::GreatWorkListIndex const&, unsigned int&, unsigned int&, unsigned int&&, GameCore::Player::Instance const*&&)@plt>
    0x2054f79: jmp    2054fa3
    0x2054f7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2054f80: lea    rdi,[rsp+0x28]
    0x2054f85: call   1ea4b30 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2054f8a: lea    rdi,[rax+0x28]
    0x2054f8e: mov    DWORD PTR [rsp+0x80],r13d
    0x2054f96: lea    rsi,[rsp+0x80]
    0x2054f9e: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x2054fa3: add    rbp,0x1
    0x2054fa7: mov    rdi,QWORD PTR [rbx]
    0x2054faa: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x2054faf: mov    eax,eax
    0x2054fb1: cmp    rbp,rax
    0x2054fb4: jb     2054f10
    0x2054fba: mov    rdi,QWORD PTR [rbx]
    0x2054fbd: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x2054fc2: add    DWORD PTR [rsp+0x4],eax
    0x2054fc6: add    rbx,0x8
    0x2054fca: cmp    rbx,QWORD PTR [rsp+0x58]
    0x2054fcf: lea    r14,[rsp+0x28]
    0x2054fd4: mov    r15,QWORD PTR [rsp+0x48]
    0x2054fd9: mov    r12,QWORD PTR [rsp+0x40]
    0x2054fde: jne    2054ea1
    0x2054fe4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054ff0: add    r12,0x20
    0x2054ff4: mov    rbx,QWORD PTR [rsp+0x50]
    0x2054ff9: cmp    r12,rbx
    0x2054ffc: lea    rbp,[rsp+0x148]
    0x2055004: jne    2054e48
    0x205500a: nop    WORD PTR [rax+rax*1+0x0]
    0x2055010: mov    rdi,rbp
    0x2055013: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2055018: mov    rdi,rbp
    0x205501b: lea    rsi,[rsp+0x280]
    0x2055023: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2055028: test   al,al
    0x205502a: jne    2054e06
    0x2055030: lea    rdi,[rsp+0x60]
    0x2055035: call   1f5cde0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205503a: test   eax,eax
    0x205503c: je     2055214
    0x2055042: mov    ecx,eax
    0x2055044: mov    DWORD PTR [rsp+0x48],0x2
    0x205504c: mov    edx,0x1
    0x2055051: mov    QWORD PTR [rsp+0x40],rdx
    0x2055056: xor    ebx,ebx
    0x2055058: lea    r14,[rsp+0x60]
    0x205505d: lea    rbp,[rsp+0x280]
    0x2055065: mov    DWORD PTR [rsp+0x4],eax
    0x2055069: mov    QWORD PTR [rsp+0xa8],rcx
    0x2055071: lea    rdx,[rbx+0x1]
    0x2055075: mov    QWORD PTR [rsp+0x58],rdx
    0x205507a: cmp    rdx,rcx
    0x205507d: jae    20551f0
    0x2055083: mov    ecx,DWORD PTR [rsp+0x48]
    0x2055087: mov    QWORD PTR [rsp+0x8],rcx
    0x205508c: mov    r13,QWORD PTR [rsp+0x40]
    0x2055091: mov    QWORD PTR [rsp+0x50],rbx
    0x2055096: cs nop WORD PTR [rax+rax*1+0x0]
    0x20550a0: mov    rdi,r14
    0x20550a3: call   1f5cde0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20550a8: mov    r12d,eax
    0x20550ab: mov    rdi,r14
    0x20550ae: mov    rsi,rbx
    0x20550b1: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20550b6: mov    r15,rax
    0x20550b9: mov    rdi,r14
    0x20550bc: mov    rsi,r13
    0x20550bf: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20550c4: mov    rdi,r15
    0x20550c7: mov    rsi,rax
    0x20550ca: call   1e71ec0 <GameCore::AI::GreatWorkComboInfo::CanCombine(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x20550cf: test   al,al
    0x20550d1: je     20551d8
    0x20550d7: mov    rdi,r14
    0x20550da: mov    rsi,rbx
    0x20550dd: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20550e2: mov    r15,rax
    0x20550e5: mov    rdi,r14
    0x20550e8: mov    rsi,r13
    0x20550eb: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20550f0: lea    rbx,[rsp+0x148]
    0x20550f8: mov    rdi,rbx
    0x20550fb: mov    rsi,r15
    0x20550fe: mov    rdx,rax
    0x2055101: call   1e428d0 <GameCore::AI::GreatWorkComboInfo::operator+(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x2055106: mov    rdi,r14
    0x2055109: mov    rsi,rbx
    0x205510c: call   1ea7ac0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::GreatWorkComboInfo&&)@plt>
    0x2055111: lea    rbx,[rsp+0x148]
    0x2055119: mov    rdi,rbx
    0x205511c: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x2055121: mov    rdi,r14
    0x2055124: call   1e8bf20 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2055129: mov    DWORD PTR [rax],r12d
    0x205512c: mov    rdi,r14
    0x205512f: call   1e8bf20 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2055134: mov    rdi,rbx
    0x2055137: mov    rsi,rax
    0x205513a: call   1ead090 <GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo const&)@plt>
    0x205513f: lea    eax,[r13+0x1]
    0x2055143: mov    r12,QWORD PTR [rsp+0x8]
    0x2055148: mov    ebx,DWORD PTR [rsp+0x4]
    0x205514c: cmp    eax,ebx
    0x205514e: jae    20551c6
    0x2055150: mov    rdi,r14
    0x2055153: mov    rsi,r12
    0x2055156: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205515b: lea    rdi,[rsp+0x148]
    0x2055163: mov    rsi,rax
    0x2055166: call   1e71ec0 <GameCore::AI::GreatWorkComboInfo::CanCombine(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x205516b: test   al,al
    0x205516d: je     20551bd
    0x205516f: mov    rdi,r14
    0x2055172: mov    rsi,r12
    0x2055175: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205517a: mov    rdi,rbp
    0x205517d: lea    rsi,[rsp+0x148]
    0x2055185: mov    rdx,rax
    0x2055188: call   1e428d0 <GameCore::AI::GreatWorkComboInfo::operator+(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x205518d: mov    rdi,r14
    0x2055190: mov    rsi,rbp
    0x2055193: call   1ea7ac0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::GreatWorkComboInfo&&)@plt>
    0x2055198: mov    rdi,rbp
    0x205519b: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x20551a0: mov    rdi,r14
    0x20551a3: call   1f5cde0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20551a8: mov    r15,rbp
    0x20551ab: mov    ebp,eax
    0x20551ad: add    ebp,0xffffffff
    0x20551b0: mov    rdi,r14
    0x20551b3: call   1e8bf20 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x20551b8: mov    DWORD PTR [rax],ebp
    0x20551ba: mov    rbp,r15
    0x20551bd: add    r12,0x1
    0x20551c1: cmp    r12d,ebx
    0x20551c4: jb     2055150
    0x20551c6: lea    rdi,[rsp+0x148]
    0x20551ce: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x20551d3: mov    rbx,QWORD PTR [rsp+0x50]
    0x20551d8: add    r13,0x1
    0x20551dc: add    QWORD PTR [rsp+0x8],0x1
    0x20551e2: mov    eax,DWORD PTR [rsp+0x4]
    0x20551e6: cmp    r13d,eax
    0x20551e9: jb     20550a0
    0x20551ef: nop
    0x20551f0: add    DWORD PTR [rsp+0x48],0x1
    0x20551f5: add    QWORD PTR [rsp+0x40],0x1
    0x20551fb: mov    rdx,QWORD PTR [rsp+0x58]
    0x2055200: mov    rbx,rdx
    0x2055203: mov    rcx,QWORD PTR [rsp+0xa8]
    0x205520b: cmp    rdx,rcx
    0x205520e: jb     2055071
    0x2055214: lea    rbp,[rsp+0x60]
    0x2055219: mov    rdi,rbp
    0x205521c: call   1f5cde0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2055221: mov    r14d,eax
    0x2055224: lea    rbx,[rsp+0x28]
    0x2055229: mov    rdi,rbx
    0x205522c: call   1ed3480 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2055231: mov    r13d,eax
    0x2055234: lea    rdi,[rsp+0x110]
    0x205523c: call   20558a0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_0, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_0)>
    0x2055241: lea    rdi,[rsp+0xe0]
    0x2055249: mov    rsi,rbp
    0x205524c: mov    rdx,rbx
    0x205524f: call   20558b0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_1, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_1)>
    0x2055254: lea    r15,[rsp+0x250]
    0x205525c: mov    rdi,r15
    0x205525f: mov    rsi,rbp
    0x2055262: call   20558d0 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_2, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_2)>
    0x2055267: lea    rdi,[rsp+0xb0]
    0x205526f: mov    rsi,rbx
    0x2055272: call   20558f0 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_3, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_3)>
    0x2055277: lea    r12,[rsp+0x220]
    0x205527f: mov    rdi,r12
    0x2055282: mov    rsi,rbp
    0x2055285: mov    rdx,rbx
    0x2055288: call   2055910 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_4, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_4)>
    0x205528d: lea    rbx,[rsp+0x1f0]
    0x2055295: mov    rdi,rbx
    0x2055298: mov    rsi,rbp
    0x205529b: call   2055930 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5, void>(GameCore::AI::CultureAi_GreatWorks::Execute(unsigned int)::$_5)>
    0x20552a0: lea    rdi,[rsp+0x80]
    0x20552a8: mov    esi,r14d
    0x20552ab: mov    edx,r13d
    0x20552ae: lea    rcx,[rsp+0x110]
    0x20552b6: lea    r8,[rsp+0xe0]
    0x20552be: mov    r9,r15
    0x20552c1: push   0x1
    0x20552c3: push   rbx
    0x20552c4: push   r12
    0x20552c6: lea    rax,[rsp+0xc8]
    0x20552ce: push   rax
    0x20552cf: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x20552d4: add    rsp,0x20
    0x20552d8: lea    rdi,[rsp+0x1f0]
    0x20552e0: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x20552e5: lea    rdi,[rsp+0x220]
    0x20552ed: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x20552f2: lea    rdi,[rsp+0xb0]
    0x20552fa: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x20552ff: lea    rdi,[rsp+0x250]
    0x2055307: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x205530c: lea    rdi,[rsp+0xe0]
    0x2055314: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x2055319: lea    rdi,[rsp+0x110]
    0x2055321: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x2055326: lea    rdi,[rsp+0x80]
    0x205532e: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2055333: test   eax,eax
    0x2055335: je     205543d
    0x205533b: xor    ebx,ebx
    0x205533d: lea    rbp,[rsp+0x80]
    0x2055345: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2055350: mov    rdi,rbp
    0x2055353: mov    QWORD PTR [rsp+0x8],rbx
    0x2055358: mov    esi,ebx
    0x205535a: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x205535f: cmp    DWORD PTR [rax],0x0
    0x2055362: js     2055419
    0x2055368: lea    rdi,[rsp+0x80]
    0x2055370: mov    rbx,QWORD PTR [rsp+0x8]
    0x2055375: mov    esi,ebx
    0x2055377: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x205537c: mov    r12d,DWORD PTR [rax]
    0x205537f: lea    rdi,[rsp+0x60]
    0x2055384: mov    rsi,rbx
    0x2055387: call   1ef4c00 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205538c: mov    rbp,rax
    0x205538f: add    rbp,0x8
    0x2055393: mov    rdi,rbp
    0x2055396: call   1ed5320 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205539b: mov    rbx,rax
    0x205539e: mov    rdi,rbp
    0x20553a1: call   1f50b30 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20553a6: mov    r13,rax
    0x20553a9: cmp    rbx,r13
    0x20553ac: je     2055419
    0x20553ae: xchg   ax,ax
    0x20553b0: lea    r14,[rsp+0x60]
    0x20553b5: mov    rdi,r14
    0x20553b8: call   1e03f40 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20553bd: mov    rbp,rax
    0x20553c0: mov    rdi,r14
    0x20553c3: call   1eaa9f0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20553c8: mov    r14,rax
    0x20553cb: cmp    rbp,r14
    0x20553ce: je     2055410
    0x20553d0: lea    r15,[rbp+0x8]
    0x20553d4: mov    rdi,r15
    0x20553d7: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20553dc: cmp    eax,0x1
    0x20553df: ja     2055410
    0x20553e1: mov    rdi,r15
    0x20553e4: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20553e9: test   eax,eax
    0x20553eb: je     2055404
    0x20553ed: xor    esi,esi
    0x20553ef: mov    rdi,r15
    0x20553f2: call   1f1e2a0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20553f7: mov    eax,DWORD PTR [rax]
    0x20553f9: cmp    eax,DWORD PTR [rbx]
    0x20553fb: jne    2055404
    0x20553fd: mov    DWORD PTR [rbp+0xa4],r12d
    0x2055404: add    rbp,0xa8
    0x205540b: cmp    r14,rbp
    0x205540e: jne    20553d0
    0x2055410: add    rbx,0x4
    0x2055414: cmp    rbx,r13
    0x2055417: jne    20553b0
    0x2055419: mov    rbx,QWORD PTR [rsp+0x8]
    0x205541e: add    rbx,0x1
    0x2055422: lea    rbp,[rsp+0x80]
    0x205542a: mov    rdi,rbp
    0x205542d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2055432: mov    eax,eax
    0x2055434: cmp    rbx,rax
    0x2055437: jb     2055350
    0x205543d: lea    rbp,[rsp+0x60]
    0x2055442: mov    rdi,rbp
    0x2055445: call   1e03f40 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x205544a: mov    rbx,rax
    0x205544d: mov    rdi,rbp
    0x2055450: call   1eaa9f0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2055455: mov    r12,rax
    0x2055458: cmp    rbx,r12
    0x205545b: je     2055759
    0x2055461: mov    rax,QWORD PTR [rsp+0xa0]
    0x2055469: lea    r15,[rax+0x68]
    0x205546d: lea    r13,[rsp+0x148]
    0x2055475: lea    r14,[rsp+0x280]
    0x205547d: mov    QWORD PTR [rsp+0x8],r15
    0x2055482: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2055490: lea    rbp,[rbx+0x8]
    0x2055494: mov    rdi,rbp
    0x2055497: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205549c: cmp    eax,0x1
    0x205549f: ja     2055759
    0x20554a5: mov    eax,DWORD PTR [rbx+0xa4]
    0x20554ab: test   eax,eax
    0x20554ad: js     20556ff
    0x20554b3: cmp    eax,DWORD PTR [rbx+0x80]
    0x20554b9: je     20556ff
    0x20554bf: mov    rdi,r13
    0x20554c2: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x20554c7: mov    rdi,r14
    0x20554ca: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x20554cf: mov    rdi,QWORD PTR [rsp+0x18]
    0x20554d4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20554d9: mov    rdi,rax
    0x20554dc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20554e1: mov    esi,0x483191c
    0x20554e6: mov    rdi,r14
    0x20554e9: mov    edx,eax
    0x20554eb: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x20554f0: movsxd rsi,DWORD PTR [rbx+0x80]
    0x20554f7: lea    rdi,[rsp+0x28]
    0x20554fc: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055501: mov    edx,DWORD PTR [rax+0x4]
    0x2055504: mov    esi,0x262cb79e
    0x2055509: mov    rdi,r14
    0x205550c: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2055511: movsxd rsi,DWORD PTR [rbx+0x80]
    0x2055518: lea    rdi,[rsp+0x28]
    0x205551d: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055522: mov    edx,DWORD PTR [rax]
    0x2055524: mov    esi,0x84dbad68
    0x2055529: mov    rdi,r14
    0x205552c: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2055531: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055538: lea    rdi,[rsp+0x28]
    0x205553d: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055542: mov    edx,DWORD PTR [rax+0x4]
    0x2055545: mov    esi,0xe5f2cf9b
    0x205554a: mov    rdi,r14
    0x205554d: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2055552: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055559: lea    rdi,[rsp+0x28]
    0x205555e: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055563: mov    edx,DWORD PTR [rax]
    0x2055565: mov    esi,0xb18e6fa8
    0x205556a: mov    rdi,r14
    0x205556d: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2055572: xor    esi,esi
    0x2055574: mov    rdi,rbp
    0x2055577: call   1f1e2a0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205557c: mov    edx,DWORD PTR [rax]
    0x205557e: mov    esi,0xdc6e26b0
    0x2055583: mov    rdi,r14
    0x2055586: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x205558b: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055592: lea    rdi,[rsp+0x28]
    0x2055597: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205559c: lea    rdi,[rax+0x28]
    0x20555a0: call   1eb2ba0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::empty() const@plt>
    0x20555a5: test   al,al
    0x20555a7: je     205560d
    0x20555a9: lea    r15,[rsp+0x60]
    0x20555ae: mov    rdi,r15
    0x20555b1: call   1e03f40 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20555b6: mov    rbp,rax
    0x20555b9: mov    rdi,r15
    0x20555bc: call   1eaa9f0 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20555c1: mov    r15,rax
    0x20555c4: cmp    rbp,r15
    0x20555c7: je     20556ac
    0x20555cd: nop    DWORD PTR [rax]
    0x20555d0: lea    rdi,[rbp+0x8]
    0x20555d4: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20555d9: cmp    eax,0x1
    0x20555dc: ja     20556ac
    0x20555e2: mov    eax,DWORD PTR [rbx+0xa4]
    0x20555e8: cmp    DWORD PTR [rbp+0x80],eax
    0x20555ee: jne    20555fc
    0x20555f0: cmp    DWORD PTR [rbp+0xa4],eax
    0x20555f6: jne    2055711
    0x20555fc: add    rbp,0xa8
    0x2055603: cmp    r15,rbp
    0x2055606: jne    20555d0
    0x2055608: jmp    20556ac
    0x205560d: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055614: lea    r15,[rsp+0x28]
    0x2055619: mov    rdi,r15
    0x205561c: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055621: lea    rdi,[rax+0x28]
    0x2055625: call   1efbc40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x205562a: mov    r13d,DWORD PTR [rax]
    0x205562d: mov    esi,0x2baddf94
    0x2055632: mov    rdi,r14
    0x2055635: mov    edx,r13d
    0x2055638: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x205563d: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055644: mov    rdi,r15
    0x2055647: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205564c: lea    r15,[rax+0x28]
    0x2055650: movsxd rsi,DWORD PTR [rbx+0xa4]
    0x2055657: lea    rdi,[rsp+0x28]
    0x205565c: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055661: lea    rdi,[rax+0x28]
    0x2055665: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205566a: lea    esi,[rax-0x1]
    0x205566d: mov    rdi,r15
    0x2055670: lea    rbp,[rsp+0x28]
    0x2055675: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x205567a: movsxd rsi,DWORD PTR [rbx+0x80]
    0x2055681: mov    rdi,rbp
    0x2055684: call   1ea7650 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055689: lea    rdi,[rax+0x28]
    0x205568d: lea    rsi,[rbx+0x84]
    0x2055694: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x2055699: mov    DWORD PTR [rbx+0x84],r13d
    0x20556a0: mov    eax,DWORD PTR [rbx+0xa4]
    0x20556a6: mov    DWORD PTR [rbx+0x80],eax
    0x20556ac: mov    r15,QWORD PTR [rsp+0x8]
    0x20556b1: mov    rdi,r15
    0x20556b4: call   1f88d00 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x20556b9: lea    r13,[rsp+0x148]
    0x20556c1: mov    rdi,QWORD PTR [rsp+0x18]
    0x20556c6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20556cb: mov    rdi,rax
    0x20556ce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20556d3: mov    ebp,eax
    0x20556d5: mov    rdi,r15
    0x20556d8: call   1e48db0 <Types::Vector<GameCore::Player::Operations::Request, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x20556dd: mov    esi,0x291d387e
    0x20556e2: mov    edi,ebp
    0x20556e4: mov    rdx,r14
    0x20556e7: mov    rcx,rax
    0x20556ea: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x20556ef: mov    rdi,r14
    0x20556f2: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x20556f7: mov    rdi,r13
    0x20556fa: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x20556ff: add    rbx,0xa8
    0x2055706: cmp    rbx,r12
    0x2055709: jne    2055490
    0x205570f: jmp    2055759
    0x2055711: mov    edx,DWORD PTR [rbp+0x84]
    0x2055717: mov    esi,0x2baddf94
    0x205571c: mov    rdi,r14
    0x205571f: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2055724: mov    eax,DWORD PTR [rbp+0x84]
    0x205572a: mov    ecx,DWORD PTR [rbx+0x80]
    0x2055730: mov    DWORD PTR [rbp+0x80],ecx
    0x2055736: mov    ecx,DWORD PTR [rbx+0x84]
    0x205573c: mov    DWORD PTR [rbp+0x84],ecx
    0x2055742: mov    ecx,DWORD PTR [rbx+0xa4]
    0x2055748: mov    DWORD PTR [rbx+0x80],ecx
    0x205574e: mov    DWORD PTR [rbx+0x84],eax
    0x2055754: jmp    20556ac
    0x2055759: mov    rbx,QWORD PTR [rsp+0xa0]
    0x2055761: mov    rdi,rbx
    0x2055764: call   1f93e50 <GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()@plt>
    0x2055769: mov    BYTE PTR [rbx+0x30],0x1
    0x205576d: lea    rdi,[rsp+0x80]
    0x2055775: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x205577a: lea    rdi,[rsp+0x60]
    0x205577f: call   1e1f450 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2055784: lea    rdi,[rsp+0x28]
    0x2055789: call   1e94bf0 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205578e: add    rsp,0x328
    0x2055795: pop    rbx
    0x2055796: pop    r12
    0x2055798: pop    r13
    0x205579a: pop    r14
    0x205579c: pop    r15
    0x205579e: pop    rbp
    0x205579f: ret
    0x20557a0: jmp    2055810
    0x20557a2: mov    rbx,rax
    0x20557a5: lea    rdi,[rsp+0x1f0]
    0x20557ad: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x20557b2: lea    rdi,[rsp+0x220]
    0x20557ba: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x20557bf: lea    rdi,[rsp+0xb0]
    0x20557c7: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x20557cc: lea    rdi,[rsp+0x250]
    0x20557d4: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x20557d9: lea    rdi,[rsp+0xe0]
    0x20557e1: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x20557e6: lea    rdi,[rsp+0x110]
    0x20557ee: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x20557f3: jmp    2055881
    0x20557f8: jmp    205587e
    0x20557fd: jmp    205587e
    0x20557ff: mov    rbx,rax
    0x2055802: jmp    205588b
    0x2055807: jmp    205587e
    0x2055809: jmp    205582a
    0x205580b: mov    rbx,rax
    0x205580e: jmp    205583a
    0x2055810: mov    rbx,rax
    0x2055813: jmp    2055847
    0x2055815: jmp    205582a
    0x2055817: jmp    205587e
    0x2055819: jmp    205587e
    0x205581b: jmp    205587e
    0x205581d: jmp    205587e
    0x205581f: jmp    205587e
    0x2055821: mov    rbx,rax
    0x2055824: jmp    205586f
    0x2055826: jmp    205587e
    0x2055828: jmp    205587e
    0x205582a: mov    rbx,rax
    0x205582d: lea    rdi,[rsp+0x280]
    0x2055835: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x205583a: lea    rdi,[rsp+0x148]
    0x2055842: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2055847: lea    rdi,[rsp+0x80]
    0x205584f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2055854: jmp    2055881
    0x2055856: jmp    205587e
    0x2055858: jmp    205587e
    0x205585a: mov    rbx,rax
    0x205585d: lea    rdi,[rsp+0x280]
    0x2055865: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x205586a: jmp    205586f
    0x205586c: mov    rbx,rax
    0x205586f: lea    rdi,[rsp+0x148]
    0x2055877: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x205587c: jmp    2055881
    0x205587e: mov    rbx,rax
    0x2055881: lea    rdi,[rsp+0x60]
    0x2055886: call   1e1f450 <Types::Vector<GameCore::AI::GreatWorkComboInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205588b: lea    rdi,[rsp+0x28]
    0x2055890: call   1e94bf0 <Types::Vector<GameCore::AI::GreatWorkBuildingInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2055895: mov    rdi,rbx
    0x2055898: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2054d10";
}
// XP2 pending 0x2055950
void GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues() {
    /* XP2 assembly
    0x2055950: push   rbp
    0x2055951: push   r15
    0x2055953: push   r14
    0x2055955: push   r13
    0x2055957: push   r12
    0x2055959: push   rbx
    0x205595a: sub    rsp,0x128
    0x2055961: mov    r14,rdi
    0x2055964: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2055969: mov    rdi,rax
    0x205596c: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2055971: mov    r15,rax
    0x2055974: lea    r12,[r14+0x50]
    0x2055978: mov    rdi,r15
    0x205597b: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2055980: mov    ebx,eax
    0x2055982: lea    rbp,[rsp+0xb0]
    0x205598a: xor    esi,esi
    0x205598c: mov    rdi,rbp
    0x205598f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055994: mov    rdi,r12
    0x2055997: mov    esi,ebx
    0x2055999: mov    rdx,rbp
    0x205599c: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x20559a1: lea    rdi,[rsp+0xb0]
    0x20559a9: call   2056680 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x20559ae: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x20559b3: mov    rdi,rax
    0x20559b6: call   1e96f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::GetCount() const@plt>
    0x20559bb: mov    esi,eax
    0x20559bd: lea    rdi,[rsp+0xb0]
    0x20559c5: call   20566b0 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)>
    0x20559ca: lea    rdi,[rsp+0xc8]
    0x20559d2: call   2056740 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x20559d7: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x20559dc: mov    rdi,rax
    0x20559df: call   1e0ea30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::GetCount() const@plt>
    0x20559e4: mov    esi,eax
    0x20559e6: lea    rdi,[rsp+0xc8]
    0x20559ee: call   2056770 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)>
    0x20559f3: add    r14,0x28
    0x20559f7: mov    rdi,r14
    0x20559fa: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20559ff: mov    rdi,rax
    0x2055a02: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2055a07: mov    rbx,rax
    0x2055a0a: mov    rdi,rbx
    0x2055a0d: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2055a12: mov    QWORD PTR [rsp+0x40],rax
    0x2055a17: mov    rdi,rbx
    0x2055a1a: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2055a1f: mov    QWORD PTR [rsp+0x8],rax
    0x2055a24: lea    rdi,[rsp+0x40]
    0x2055a29: lea    rsi,[rsp+0x8]
    0x2055a2e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2055a33: test   al,al
    0x2055a35: je     2055f40
    0x2055a3b: lea    rbp,[rsp+0x40]
    0x2055a40: lea    r13,[rsp+0x8]
    0x2055a45: mov    QWORD PTR [rsp+0x20],r12
    0x2055a4a: mov    rdi,rbp
    0x2055a4d: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2055a52: mov    QWORD PTR [rsp+0x18],rax
    0x2055a57: mov    rdi,rax
    0x2055a5a: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2055a5f: mov    rdi,rax
    0x2055a62: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x2055a67: mov    rbx,rax
    0x2055a6a: mov    rdi,rbx
    0x2055a6d: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2055a72: mov    r12,rax
    0x2055a75: mov    rdi,rbx
    0x2055a78: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2055a7d: cmp    r12,rax
    0x2055a80: je     2055f20
    0x2055a86: mov    QWORD PTR [rsp+0xe8],rax
    0x2055a8e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2055a93: mov    esi,DWORD PTR [r12]
    0x2055a97: mov    rdi,rax
    0x2055a9a: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2055a9f: mov    rbx,rax
    0x2055aa2: mov    esi,0x1
    0x2055aa7: lea    r13,[rsp+0xa8]
    0x2055aaf: mov    rdi,r13
    0x2055ab2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055ab7: mov    esi,0x1
    0x2055abc: lea    rdi,[rsp+0x60]
    0x2055ac1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055ac6: mov    QWORD PTR [rsp+0x70],r12
    0x2055acb: test   rbx,rbx
    0x2055ace: je     2055b73
    0x2055ad4: mov    rdi,rbx
    0x2055ad7: call   1f93ad0 <GameCore::Definition::Building::GetGreatWorkCollection() const@plt>
    0x2055adc: mov    rbp,rax
    0x2055adf: mov    rdi,rbp
    0x2055ae2: call   1f83bc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::begin() const@plt>
    0x2055ae7: mov    rbx,rax
    0x2055aea: mov    rdi,rbp
    0x2055aed: call   1ebebd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::end() const@plt>
    0x2055af2: mov    r12,rax
    0x2055af5: cmp    rbx,r12
    0x2055af8: je     2055b73
    0x2055afa: nop    WORD PTR [rax+rax*1+0x0]
    0x2055b00: mov    rdi,QWORD PTR [rbx]
    0x2055b03: test   rdi,rdi
    0x2055b06: je     2055b6a
    0x2055b08: mov    rbp,r15
    0x2055b0b: call   1f71fb0 <GameCore::Definition::Building_GreatWork::GetThemingYieldMultiplier() const@plt>
    0x2055b10: xorps  xmm0,xmm0
    0x2055b13: cvtsi2ss xmm0,eax
    0x2055b17: movss  xmm1,DWORD PTR [rip+0xda8065]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2055b1f: mulss  xmm0,xmm1
    0x2055b23: lea    r15,[rsp+0x30]
    0x2055b28: mov    rdi,r15
    0x2055b2b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2055b30: mov    rdi,r13
    0x2055b33: mov    rsi,r15
    0x2055b36: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2055b3b: mov    rdi,QWORD PTR [rbx]
    0x2055b3e: call   1f90d20 <GameCore::Definition::Building_GreatWork::GetThemingTourismMultiplier() const@plt>
    0x2055b43: xorps  xmm0,xmm0
    0x2055b46: cvtsi2ss xmm0,eax
    0x2055b4a: mulss  xmm0,DWORD PTR [rip+0xda8032]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2055b52: mov    rdi,r15
    0x2055b55: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2055b5a: lea    rdi,[rsp+0x60]
    0x2055b5f: mov    rsi,r15
    0x2055b62: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2055b67: mov    r15,rbp
    0x2055b6a: add    rbx,0x8
    0x2055b6e: cmp    r12,rbx
    0x2055b71: jne    2055b00
    0x2055b73: mov    rdi,QWORD PTR [rsp+0x18]
    0x2055b78: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2055b7d: mov    rbx,QWORD PTR [rsp+0x70]
    0x2055b82: mov    esi,DWORD PTR [rbx]
    0x2055b84: mov    rdi,rax
    0x2055b87: call   1f3eef0 <GameCore::City::Buildings::IsBuildingThemedCorrectly(GameCore::BuildingTypes) const@plt>
    0x2055b8c: mov    BYTE PTR [rsp+0x28],al
    0x2055b90: mov    QWORD PTR [rsp+0x10],r14
    0x2055b95: lea    rbx,[rbx+0x8]
    0x2055b99: mov    rdi,rbx
    0x2055b9c: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2055ba1: mov    r13,rax
    0x2055ba4: mov    rdi,rbx
    0x2055ba7: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2055bac: mov    QWORD PTR [rsp+0x78],rax
    0x2055bb1: cmp    r13,rax
    0x2055bb4: lea    r12,[rsp+0xa0]
    0x2055bbc: mov    QWORD PTR [rsp+0x68],r15
    0x2055bc1: je     2055eef
    0x2055bc7: movsxd r14,DWORD PTR [r13+0x4]
    0x2055bcb: cmp    r14,0xffffffffffffffff
    0x2055bcf: je     2055ee0
    0x2055bd5: mov    rdi,r15
    0x2055bd8: mov    esi,r14d
    0x2055bdb: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2055be0: mov    rbx,rax
    0x2055be3: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2055be8: mov    esi,DWORD PTR [rbx]
    0x2055bea: mov    rdi,rax
    0x2055bed: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2055bf2: mov    QWORD PTR [rsp+0xe0],rbx
    0x2055bfa: mov    QWORD PTR [rsp+0x38],rax
    0x2055bff: mov    rdi,rax
    0x2055c02: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x2055c07: mov    rbx,rax
    0x2055c0a: mov    rdi,rbx
    0x2055c0d: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x2055c12: mov    r15,rax
    0x2055c15: mov    rdi,rbx
    0x2055c18: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x2055c1d: mov    rbx,rax
    0x2055c20: cmp    r15,rbx
    0x2055c23: je     2055cf2
    0x2055c29: nop    DWORD PTR [rax+0x0]
    0x2055c30: mov    rdi,QWORD PTR [r15]
    0x2055c33: test   rdi,rdi
    0x2055c36: je     2055ce5
    0x2055c3c: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x2055c41: mov    rdi,r12
    0x2055c44: mov    esi,eax
    0x2055c46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055c4b: mov    rdi,QWORD PTR [r15]
    0x2055c4e: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x2055c53: mov    rdi,rax
    0x2055c56: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2055c5b: mov    ebp,eax
    0x2055c5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2055c62: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2055c67: lea    rdi,[rsp+0x98]
    0x2055c6f: mov    rsi,r12
    0x2055c72: mov    edx,ebp
    0x2055c74: lea    rbp,[rsp+0x58]
    0x2055c79: mov    rcx,rax
    0x2055c7c: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2055c81: cmp    BYTE PTR [rsp+0x28],0x0
    0x2055c86: je     2055ca0
    0x2055c88: mov    rdi,rbp
    0x2055c8b: lea    rsi,[rsp+0xa8]
    0x2055c93: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2055c98: lea    r12,[rsp+0x30]
    0x2055c9d: jmp    2055cb2
    0x2055c9f: nop
    0x2055ca0: mov    esi,0x1
    0x2055ca5: mov    rdi,rbp
    0x2055ca8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055cad: lea    r12,[rsp+0x30]
    0x2055cb2: mov    rdi,r12
    0x2055cb5: lea    rsi,[rsp+0x98]
    0x2055cbd: mov    rdx,rbp
    0x2055cc0: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2055cc5: mov    rdi,QWORD PTR [rsp+0x20]
    0x2055cca: mov    rsi,r14
    0x2055ccd: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055cd2: mov    rdi,rax
    0x2055cd5: mov    rsi,r12
    0x2055cd8: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2055cdd: lea    r12,[rsp+0xa0]
    0x2055ce5: add    r15,0x8
    0x2055ce9: cmp    rbx,r15
    0x2055cec: jne    2055c30
    0x2055cf2: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055cf7: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x2055cfc: lea    rbp,[rsp+0x120]
    0x2055d04: mov    rdi,rbp
    0x2055d07: mov    esi,eax
    0x2055d09: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055d0e: mov    rax,QWORD PTR [rip+0x1ac7a53]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x2055d15: mov    ebx,DWORD PTR [rax]
    0x2055d17: mov    rdi,QWORD PTR [rsp+0x10]
    0x2055d1c: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2055d21: mov    r8d,0xffffffff
    0x2055d27: lea    rdi,[rsp+0x90]
    0x2055d2f: mov    rsi,rbp
    0x2055d32: mov    edx,ebx
    0x2055d34: mov    rcx,rax
    0x2055d37: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2055d3c: cmp    BYTE PTR [rsp+0x28],0x0
    0x2055d41: lea    rbp,[rsp+0x30]
    0x2055d46: je     2055d61
    0x2055d48: lea    rbx,[rsp+0x58]
    0x2055d4d: mov    rdi,rbx
    0x2055d50: lea    rsi,[rsp+0x60]
    0x2055d55: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2055d5a: mov    r15,QWORD PTR [rsp+0x68]
    0x2055d5f: jmp    2055d78
    0x2055d61: mov    esi,0x1
    0x2055d66: lea    rbx,[rsp+0x58]
    0x2055d6b: mov    rdi,rbx
    0x2055d6e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055d73: mov    r15,QWORD PTR [rsp+0x68]
    0x2055d78: mov    rdi,rbp
    0x2055d7b: lea    rsi,[rsp+0x90]
    0x2055d83: mov    rdx,rbx
    0x2055d86: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2055d8b: mov    rdi,QWORD PTR [rsp+0x20]
    0x2055d90: mov    rsi,r14
    0x2055d93: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055d98: mov    rdi,rax
    0x2055d9b: mov    rsi,rbp
    0x2055d9e: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2055da3: cmp    BYTE PTR [rsp+0x28],0x0
    0x2055da8: jne    2055ee0
    0x2055dae: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055db3: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2055db8: mov    rdi,rax
    0x2055dbb: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x2055dc0: mov    ebx,eax
    0x2055dc2: mov    rax,QWORD PTR [rip+0x1aba2e7]        # 3b100b0 <GameCore::GREATWORKOBJECT_ARTIFACT-0xf5430>
    0x2055dc9: cmp    ebx,DWORD PTR [rax]
    0x2055dcb: je     2055e6d
    0x2055dd1: mov    rax,QWORD PTR [rip+0x1ab03b8]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x2055dd8: cmp    ebx,DWORD PTR [rax]
    0x2055dda: je     2055e6d
    0x2055de0: mov    rax,QWORD PTR [rip+0x1ab2429]        # 3b08210 <GameCore::GREATWORKOBJECT_LANDSCAPE-0xfd2c8>
    0x2055de7: cmp    ebx,DWORD PTR [rax]
    0x2055de9: je     2055e10
    0x2055deb: mov    rax,QWORD PTR [rip+0x1ab8bde]        # 3b0e9d0 <GameCore::GREATWORKOBJECT_PORTRAIT-0xf6b04>
    0x2055df2: cmp    ebx,DWORD PTR [rax]
    0x2055df4: je     2055e10
    0x2055df6: mov    rax,QWORD PTR [rip+0x1ac1e83]        # 3b17c80 <GameCore::GREATWORKOBJECT_SCULPTURE-0xed850>
    0x2055dfd: cmp    ebx,DWORD PTR [rax]
    0x2055dff: je     2055e10
    0x2055e01: mov    rax,QWORD PTR [rip+0x1ab2030]        # 3b07e38 <GameCore::GREATWORKOBJECT_RELIGIOUS-0xfd6a4>
    0x2055e08: cmp    ebx,DWORD PTR [rax]
    0x2055e0a: jne    2055ee0
    0x2055e10: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055e15: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x2055e1a: test   rax,rax
    0x2055e1d: je     2055ee0
    0x2055e23: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055e28: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x2055e2d: mov    rdi,rax
    0x2055e30: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x2055e35: mov    ebp,eax
    0x2055e37: cmp    ebp,0xffffffff
    0x2055e3a: je     2055ee0
    0x2055e40: movsxd rbx,ebx
    0x2055e43: lea    r14,[rsp+0xc8]
    0x2055e4b: mov    rdi,r14
    0x2055e4e: mov    rsi,rbx
    0x2055e51: call   2056820 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x2055e56: add    DWORD PTR [rax],0x1
    0x2055e59: mov    rdi,r14
    0x2055e5c: mov    rsi,rbx
    0x2055e5f: call   2056820 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x2055e64: lea    rdi,[rax+0x8]
    0x2055e68: movsxd rsi,ebp
    0x2055e6b: jmp    2055eca
    0x2055e6d: mov    rax,QWORD PTR [rsp+0xe0]
    0x2055e75: movsxd rbx,DWORD PTR [rax+0x4]
    0x2055e79: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055e7e: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2055e83: test   rax,rax
    0x2055e86: je     2055ee0
    0x2055e88: mov    rdi,QWORD PTR [rsp+0x38]
    0x2055e8d: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2055e92: mov    rdi,rax
    0x2055e95: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x2055e9a: cmp    eax,0xffffffff
    0x2055e9d: je     2055ee0
    0x2055e9f: movsxd rbp,eax
    0x2055ea2: lea    r14,[rsp+0xb0]
    0x2055eaa: mov    rdi,r14
    0x2055ead: mov    rsi,rbp
    0x2055eb0: call   2056800 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x2055eb5: add    DWORD PTR [rax],0x1
    0x2055eb8: mov    rdi,r14
    0x2055ebb: mov    rsi,rbp
    0x2055ebe: call   2056800 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x2055ec3: lea    rdi,[rax+0x8]
    0x2055ec7: mov    rsi,rbx
    0x2055eca: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055ecf: add    DWORD PTR [rax],0x1
    0x2055ed2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2055ee0: add    r13,0x8
    0x2055ee4: cmp    r13,QWORD PTR [rsp+0x78]
    0x2055ee9: jne    2055bc7
    0x2055eef: mov    r12,QWORD PTR [rsp+0x70]
    0x2055ef4: add    r12,0x20
    0x2055ef8: mov    rax,QWORD PTR [rsp+0xe8]
    0x2055f00: cmp    r12,rax
    0x2055f03: mov    r14,QWORD PTR [rsp+0x10]
    0x2055f08: lea    rbp,[rsp+0x40]
    0x2055f0d: lea    r13,[rsp+0x8]
    0x2055f12: jne    2055a8e
    0x2055f18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2055f20: mov    rdi,rbp
    0x2055f23: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2055f28: mov    rdi,rbp
    0x2055f2b: mov    rsi,r13
    0x2055f2e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2055f33: test   al,al
    0x2055f35: mov    r12,QWORD PTR [rsp+0x20]
    0x2055f3a: jne    2055a4a
    0x2055f40: mov    rdi,r14
    0x2055f43: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2055f48: mov    rdi,rax
    0x2055f4b: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2055f50: lea    rdi,[rsp+0x40]
    0x2055f55: mov    rsi,rax
    0x2055f58: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2055f5d: mov    QWORD PTR [rsp+0x10],r14
    0x2055f62: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2055f67: mov    rdi,rax
    0x2055f6a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2055f6f: mov    esi,0x1
    0x2055f74: mov    rdi,rax
    0x2055f77: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x2055f7c: mov    r13d,eax
    0x2055f7f: mov    rdi,r15
    0x2055f82: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2055f87: test   eax,eax
    0x2055f89: je     20565de
    0x2055f8f: xor    r14d,r14d
    0x2055f92: mov    QWORD PTR [rsp+0x68],r15
    0x2055f97: mov    DWORD PTR [rsp+0x70],r13d
    0x2055f9c: mov    rdi,r12
    0x2055f9f: mov    rsi,r14
    0x2055fa2: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055fa7: mov    rbx,rax
    0x2055faa: xor    esi,esi
    0x2055fac: lea    rbp,[rsp+0x8]
    0x2055fb1: mov    rdi,rbp
    0x2055fb4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2055fb9: mov    rdi,rbx
    0x2055fbc: mov    rsi,rbp
    0x2055fbf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2055fc4: test   al,al
    0x2055fc6: je     2056030
    0x2055fc8: mov    rdi,r12
    0x2055fcb: mov    rsi,r14
    0x2055fce: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2055fd3: lea    rbx,[rsp+0x118]
    0x2055fdb: mov    rdi,rbx
    0x2055fde: mov    rsi,rax
    0x2055fe1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2055fe6: lea    rdi,[rsp+0x88]
    0x2055fee: lea    rsi,[rsp+0x40]
    0x2055ff3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2055ff8: xor    ecx,ecx
    0x2055ffa: lea    rdi,[rsp+0x8]
    0x2055fff: mov    rsi,rbx
    0x2056002: lea    rdx,[rsp+0x88]
    0x205600a: mov    r8d,r13d
    0x205600d: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x2056012: mov    rdi,r12
    0x2056015: mov    rsi,r14
    0x2056018: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205601d: mov    rdi,rax
    0x2056020: lea    rsi,[rsp+0x8]
    0x2056025: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205602a: jmp    2056565
    0x205602f: nop
    0x2056030: mov    rdi,r15
    0x2056033: mov    esi,r14d
    0x2056036: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x205603b: mov    rbx,rax
    0x205603e: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2056043: mov    esi,DWORD PTR [rbx]
    0x2056045: mov    rdi,rax
    0x2056048: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x205604d: test   rax,rax
    0x2056050: je     2056565
    0x2056056: mov    QWORD PTR [rsp+0x18],rax
    0x205605b: mov    rdi,rax
    0x205605e: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2056063: mov    rdi,rax
    0x2056066: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x205606b: mov    r15d,eax
    0x205606e: mov    rax,QWORD PTR [rip+0x1ac7f0b]        # 3b1df80 <GameCore::GREATWORKOBJECT_WRITING-0xe7564>
    0x2056075: cmp    r15d,DWORD PTR [rax]
    0x2056078: je     2056265
    0x205607e: mov    rax,QWORD PTR [rip+0x1abbffb]        # 3b12080 <GameCore::GREATWORKOBJECT_MUSIC-0xf3468>
    0x2056085: cmp    r15d,DWORD PTR [rax]
    0x2056088: je     2056265
    0x205608e: mov    rax,QWORD PTR [rip+0x1ac65a3]        # 3b1c638 <GameCore::GREATWORKOBJECT_RELIC-0xe8eb4>
    0x2056095: cmp    r15d,DWORD PTR [rax]
    0x2056098: je     2056265
    0x205609e: mov    rax,QWORD PTR [rip+0x1ab62db]        # 3b0c380 <GameCore::GREATWORKOBJECT_PRODUCT-0xf9174>
    0x20560a5: cmp    r15d,DWORD PTR [rax]
    0x20560a8: je     2056265
    0x20560ae: mov    QWORD PTR [rsp+0x20],r12
    0x20560b3: mov    rax,QWORD PTR [rip+0x1ab9ff6]        # 3b100b0 <GameCore::GREATWORKOBJECT_ARTIFACT-0xf5430>
    0x20560ba: mov    eax,DWORD PTR [rax]
    0x20560bc: mov    DWORD PTR [rsp+0x28],eax
    0x20560c0: mov    rax,QWORD PTR [rip+0x1ab00c9]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x20560c7: mov    eax,DWORD PTR [rax]
    0x20560c9: mov    DWORD PTR [rsp+0x78],eax
    0x20560cd: mov    rdi,QWORD PTR [rsp+0x18]
    0x20560d2: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x20560d7: mov    rbp,rax
    0x20560da: mov    rdi,rbp
    0x20560dd: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x20560e2: mov    r12,rax
    0x20560e5: mov    rdi,rbp
    0x20560e8: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x20560ed: mov    r13,rax
    0x20560f0: cmp    r15d,DWORD PTR [rsp+0x28]
    0x20560f5: je     2056385
    0x20560fb: cmp    r15d,DWORD PTR [rsp+0x78]
    0x2056100: je     2056385
    0x2056106: cmp    r12,r13
    0x2056109: lea    rbx,[rsp+0x48]
    0x205610e: je     2056182
    0x2056110: mov    rdi,QWORD PTR [r12]
    0x2056114: test   rdi,rdi
    0x2056117: je     2056179
    0x2056119: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x205611e: mov    rdi,rbx
    0x2056121: mov    esi,eax
    0x2056123: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2056128: lea    rbp,[rsp+0x8]
    0x205612d: mov    rdi,QWORD PTR [r12]
    0x2056131: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x2056136: mov    rdi,rax
    0x2056139: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x205613e: mov    ebx,eax
    0x2056140: mov    rdi,QWORD PTR [rsp+0x10]
    0x2056145: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x205614a: mov    rdi,rbp
    0x205614d: lea    rsi,[rsp+0x48]
    0x2056152: mov    edx,ebx
    0x2056154: lea    rbx,[rsp+0x48]
    0x2056159: mov    rcx,rax
    0x205615c: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2056161: mov    rdi,QWORD PTR [rsp+0x20]
    0x2056166: mov    rsi,r14
    0x2056169: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205616e: mov    rdi,rax
    0x2056171: mov    rsi,rbp
    0x2056174: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2056179: add    r12,0x8
    0x205617d: cmp    r13,r12
    0x2056180: jne    2056110
    0x2056182: mov    rdi,QWORD PTR [rsp+0x18]
    0x2056187: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x205618c: lea    r12,[rsp+0xf8]
    0x2056194: mov    rdi,r12
    0x2056197: mov    esi,eax
    0x2056199: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205619e: mov    rbx,QWORD PTR [rsp+0x10]
    0x20561a3: lea    r13,[rsp+0x8]
    0x20561a8: mov    rax,QWORD PTR [rip+0x1ac75b9]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20561af: mov    ebp,DWORD PTR [rax]
    0x20561b1: mov    rdi,rbx
    0x20561b4: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x20561b9: mov    r8d,0xffffffff
    0x20561bf: mov    rdi,r13
    0x20561c2: mov    rsi,r12
    0x20561c5: mov    edx,ebp
    0x20561c7: mov    rcx,rax
    0x20561ca: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20561cf: mov    r12,QWORD PTR [rsp+0x20]
    0x20561d4: mov    rdi,r12
    0x20561d7: mov    rsi,r14
    0x20561da: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20561df: mov    rdi,rax
    0x20561e2: mov    rsi,r13
    0x20561e5: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20561ea: mov    rbx,QWORD PTR [rsp+0x18]
    0x20561ef: mov    rdi,rbx
    0x20561f2: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x20561f7: test   rax,rax
    0x20561fa: je     20564f8
    0x2056200: mov    rdi,rbx
    0x2056203: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x2056208: mov    rdi,rax
    0x205620b: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x2056210: mov    ebp,eax
    0x2056212: cmp    ebp,0xffffffff
    0x2056215: je     20564f8
    0x205621b: movsxd rbx,r15d
    0x205621e: lea    rdi,[rsp+0xc8]
    0x2056226: mov    rsi,rbx
    0x2056229: call   2056820 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x205622e: cmp    DWORD PTR [rax],0x0
    0x2056231: je     205624b
    0x2056233: add    rax,0x8
    0x2056237: movsxd rsi,ebp
    0x205623a: mov    rdi,rax
    0x205623d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056242: cmp    DWORD PTR [rax],0x0
    0x2056245: jle    205657e
    0x205624b: lea    rbx,[rsp+0x8]
    0x2056250: mov    rdi,rbx
    0x2056253: movss  xmm0,DWORD PTR [rip+0xda60f9]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x205625b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2056260: jmp    20564e2
    0x2056265: mov    rdi,QWORD PTR [rsp+0x18]
    0x205626a: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x205626f: mov    rbp,rax
    0x2056272: mov    rdi,rbp
    0x2056275: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x205627a: mov    rbx,rax
    0x205627d: mov    rdi,rbp
    0x2056280: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x2056285: mov    QWORD PTR [rsp+0x28],rax
    0x205628a: cmp    rbx,rax
    0x205628d: lea    r13,[rsp+0x110]
    0x2056295: je     2056320
    0x205629b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20562a0: mov    rdi,QWORD PTR [rbx]
    0x20562a3: test   rdi,rdi
    0x20562a6: je     2056315
    0x20562a8: mov    r15,r14
    0x20562ab: mov    rbp,r12
    0x20562ae: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x20562b3: mov    rdi,r13
    0x20562b6: mov    esi,eax
    0x20562b8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20562bd: mov    r12,r13
    0x20562c0: lea    r13,[rsp+0x8]
    0x20562c5: mov    rdi,QWORD PTR [rbx]
    0x20562c8: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x20562cd: mov    rdi,rax
    0x20562d0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x20562d5: mov    r14d,eax
    0x20562d8: mov    rdi,QWORD PTR [rsp+0x10]
    0x20562dd: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x20562e2: mov    rdi,r13
    0x20562e5: mov    rsi,r12
    0x20562e8: mov    edx,r14d
    0x20562eb: mov    rcx,rax
    0x20562ee: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20562f3: mov    r14,rbp
    0x20562f6: mov    rdi,r14
    0x20562f9: mov    rsi,r15
    0x20562fc: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056301: mov    rdi,rax
    0x2056304: mov    rsi,r13
    0x2056307: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x205630c: mov    r13,r12
    0x205630f: mov    r12,r14
    0x2056312: mov    r14,r15
    0x2056315: add    rbx,0x8
    0x2056319: cmp    QWORD PTR [rsp+0x28],rbx
    0x205631e: jne    20562a0
    0x2056320: mov    rdi,QWORD PTR [rsp+0x18]
    0x2056325: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x205632a: lea    rbx,[rsp+0x108]
    0x2056332: mov    rdi,rbx
    0x2056335: mov    esi,eax
    0x2056337: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205633c: lea    r15,[rsp+0x8]
    0x2056341: mov    rax,QWORD PTR [rip+0x1ac7420]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x2056348: mov    ebp,DWORD PTR [rax]
    0x205634a: mov    rdi,QWORD PTR [rsp+0x10]
    0x205634f: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2056354: mov    r8d,0xffffffff
    0x205635a: mov    rdi,r15
    0x205635d: mov    rsi,rbx
    0x2056360: mov    edx,ebp
    0x2056362: mov    rcx,rax
    0x2056365: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x205636a: mov    rdi,r12
    0x205636d: mov    rsi,r14
    0x2056370: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056375: mov    rdi,rax
    0x2056378: mov    rsi,r15
    0x205637b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2056380: jmp    20564f8
    0x2056385: cmp    r12,r13
    0x2056388: lea    r15,[rsp+0x8]
    0x205638d: lea    rbp,[rsp+0x50]
    0x2056392: je     205640d
    0x2056394: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20563a0: mov    rdi,QWORD PTR [r12]
    0x20563a4: test   rdi,rdi
    0x20563a7: je     2056404
    0x20563a9: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x20563ae: mov    rdi,rbp
    0x20563b1: mov    esi,eax
    0x20563b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20563b8: mov    rdi,QWORD PTR [r12]
    0x20563bc: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x20563c1: mov    rdi,rax
    0x20563c4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x20563c9: mov    ebp,eax
    0x20563cb: mov    rdi,QWORD PTR [rsp+0x10]
    0x20563d0: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x20563d5: mov    rdi,r15
    0x20563d8: lea    rsi,[rsp+0x50]
    0x20563dd: mov    edx,ebp
    0x20563df: lea    rbp,[rsp+0x50]
    0x20563e4: mov    rcx,rax
    0x20563e7: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20563ec: mov    rdi,QWORD PTR [rsp+0x20]
    0x20563f1: mov    rsi,r14
    0x20563f4: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20563f9: mov    rdi,rax
    0x20563fc: mov    rsi,r15
    0x20563ff: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2056404: add    r12,0x8
    0x2056408: cmp    r13,r12
    0x205640b: jne    20563a0
    0x205640d: mov    rdi,QWORD PTR [rsp+0x18]
    0x2056412: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x2056417: lea    r13,[rsp+0x100]
    0x205641f: mov    rdi,r13
    0x2056422: mov    esi,eax
    0x2056424: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2056429: mov    rbp,QWORD PTR [rsp+0x10]
    0x205642e: mov    rax,QWORD PTR [rip+0x1ac7333]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x2056435: mov    r12d,DWORD PTR [rax]
    0x2056438: mov    rdi,rbp
    0x205643b: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2056440: mov    r8d,0xffffffff
    0x2056446: mov    rdi,r15
    0x2056449: mov    rsi,r13
    0x205644c: mov    edx,r12d
    0x205644f: mov    rcx,rax
    0x2056452: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2056457: mov    r12,QWORD PTR [rsp+0x20]
    0x205645c: mov    rdi,r12
    0x205645f: mov    rsi,r14
    0x2056462: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056467: mov    rdi,rax
    0x205646a: mov    rsi,r15
    0x205646d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2056472: movsxd rbx,DWORD PTR [rbx+0x4]
    0x2056476: mov    rbp,QWORD PTR [rsp+0x18]
    0x205647b: mov    rdi,rbp
    0x205647e: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2056483: test   rax,rax
    0x2056486: je     20564f8
    0x2056488: mov    rdi,rbp
    0x205648b: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2056490: mov    rdi,rax
    0x2056493: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x2056498: cmp    eax,0xffffffff
    0x205649b: je     20564f8
    0x205649d: movsxd rbp,eax
    0x20564a0: lea    rdi,[rsp+0xb0]
    0x20564a8: mov    rsi,rbp
    0x20564ab: call   2056800 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x20564b0: cmp    DWORD PTR [rax],0x0
    0x20564b3: je     20564cd
    0x20564b5: add    rax,0x8
    0x20564b9: mov    rdi,rax
    0x20564bc: mov    rsi,rbx
    0x20564bf: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20564c4: cmp    DWORD PTR [rax],0x0
    0x20564c7: jle    20565ae
    0x20564cd: lea    rbx,[rsp+0x8]
    0x20564d2: mov    rdi,rbx
    0x20564d5: movss  xmm0,DWORD PTR [rip+0xda5e77]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20564dd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20564e2: mov    rdi,r12
    0x20564e5: mov    rsi,r14
    0x20564e8: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20564ed: mov    rdi,rax
    0x20564f0: mov    rsi,rbx
    0x20564f3: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20564f8: mov    rdi,r12
    0x20564fb: mov    rsi,r14
    0x20564fe: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056503: lea    rbp,[rsp+0xf0]
    0x205650b: mov    rdi,rbp
    0x205650e: mov    rsi,rax
    0x2056511: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2056516: mov    r13d,DWORD PTR [rsp+0x70]
    0x205651b: lea    rbx,[rsp+0x8]
    0x2056520: lea    rdi,[rsp+0x80]
    0x2056528: lea    rsi,[rsp+0x40]
    0x205652d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2056532: xor    ecx,ecx
    0x2056534: mov    rdi,rbx
    0x2056537: mov    rsi,rbp
    0x205653a: lea    rdx,[rsp+0x80]
    0x2056542: mov    r8d,r13d
    0x2056545: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x205654a: mov    rdi,r12
    0x205654d: mov    rsi,r14
    0x2056550: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2056555: mov    rdi,rax
    0x2056558: mov    rsi,rbx
    0x205655b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2056560: mov    r15,QWORD PTR [rsp+0x68]
    0x2056565: add    r14,0x1
    0x2056569: mov    rdi,r15
    0x205656c: call   1e39f50 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::size() const@plt>
    0x2056571: mov    eax,eax
    0x2056573: cmp    r14,rax
    0x2056576: jb     2055f9c
    0x205657c: jmp    20565de
    0x205657e: lea    rdi,[rsp+0xc8]
    0x2056586: mov    rsi,rbx
    0x2056589: call   2056820 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x205658e: cmp    DWORD PTR [rax],0x2
    0x2056591: jl     20564f8
    0x2056597: mov    esi,0x2
    0x205659c: lea    rbx,[rsp+0x8]
    0x20565a1: mov    rdi,rbx
    0x20565a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20565a9: jmp    20564e2
    0x20565ae: lea    rdi,[rsp+0xb0]
    0x20565b6: mov    rsi,rbp
    0x20565b9: call   2056800 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x20565be: cmp    DWORD PTR [rax],0x2
    0x20565c1: jl     20564f8
    0x20565c7: mov    esi,0x2
    0x20565cc: lea    rbx,[rsp+0x8]
    0x20565d1: mov    rdi,rbx
    0x20565d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20565d9: jmp    20564e2
    0x20565de: lea    rdi,[rsp+0xc8]
    0x20565e6: call   2056840 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x20565eb: lea    rdi,[rsp+0xb0]
    0x20565f3: call   2056870 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x20565f8: add    rsp,0x128
    0x20565ff: pop    rbx
    0x2056600: pop    r12
    0x2056602: pop    r13
    0x2056604: pop    r14
    0x2056606: pop    r15
    0x2056608: pop    rbp
    0x2056609: ret
    0x205660a: jmp    2056652
    0x205660c: jmp    2056652
    0x205660e: jmp    2056652
    0x2056610: jmp    2056652
    0x2056612: mov    rbx,rax
    0x2056615: jmp    2056662
    0x2056617: jmp    2056652
    0x2056619: mov    rbx,rax
    0x205661c: jmp    2056662
    0x205661e: jmp    2056652
    0x2056620: jmp    2056652
    0x2056622: jmp    2056652
    0x2056624: jmp    2056652
    0x2056626: jmp    2056652
    0x2056628: jmp    2056652
    0x205662a: jmp    2056652
    0x205662c: jmp    2056652
    0x205662e: jmp    2056652
    0x2056630: jmp    2056652
    0x2056632: jmp    2056652
    0x2056634: jmp    2056652
    0x2056636: jmp    2056652
    0x2056638: jmp    2056652
    0x205663a: jmp    2056652
    0x205663c: jmp    2056652
    0x205663e: jmp    2056652
    0x2056640: jmp    2056652
    0x2056642: jmp    2056652
    0x2056644: jmp    2056652
    0x2056646: jmp    2056652
    0x2056648: jmp    2056652
    0x205664a: jmp    2056652
    0x205664c: jmp    2056652
    0x205664e: jmp    2056652
    0x2056650: jmp    2056652
    0x2056652: mov    rbx,rax
    0x2056655: lea    rdi,[rsp+0xc8]
    0x205665d: call   2056840 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArt, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x2056662: lea    rdi,[rsp+0xb0]
    0x205666a: call   2056870 <Types::Vector<GameCore::AI::CultureAi_GreatWorks::CalculateGreatWorkValues()::OwnedArtifacts, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x205666f: mov    rdi,rbx
    0x2056672: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2055950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkBuildingInfo
// XP2 pending 0x205a230
GameCore::AI::GreatWorkBuildingInfo::~GreatWorkBuildingInfo() {
    /* XP2 assembly
    0x205a230: add    rdi,0x28
    0x205a234: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x205a230";
}
// XP2 pending 0x205a450
GameCore::AI::GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::AI::GreatWorkBuildingInfo &&) {
    /* XP2 assembly
    0x205a450: push   r14
    0x205a452: push   rbx
    0x205a453: push   rax
    0x205a454: mov    r14,rsi
    0x205a457: mov    rbx,rdi
    0x205a45a: mov    rax,QWORD PTR [r14+0xe]
    0x205a45e: mov    QWORD PTR [rbx+0xe],rax
    0x205a462: movups xmm0,XMMWORD PTR [r14]
    0x205a466: movups XMMWORD PTR [rbx],xmm0
    0x205a469: lea    rdi,[rbx+0x18]
    0x205a46d: lea    rsi,[r14+0x18]
    0x205a471: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a476: lea    rdi,[rbx+0x1c]
    0x205a47a: lea    rsi,[r14+0x1c]
    0x205a47e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a483: mov    rax,QWORD PTR [r14+0x20]
    0x205a487: mov    QWORD PTR [rbx+0x20],rax
    0x205a48b: add    rbx,0x28
    0x205a48f: add    r14,0x28
    0x205a493: mov    rdi,rbx
    0x205a496: mov    rsi,r14
    0x205a499: add    rsp,0x8
    0x205a49d: pop    rbx
    0x205a49e: pop    r14
    0x205a4a0: jmp    1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x205a450";
}
// XP2 pending 0x2054180
GameCore::AI::GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, uint index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2054180: push   rbp
    0x2054181: push   r15
    0x2054183: push   r14
    0x2054185: push   r13
    0x2054187: push   r12
    0x2054189: push   rbx
    0x205418a: sub    rsp,0x38
    0x205418e: mov    QWORD PTR [rsp+0x30],r9
    0x2054193: mov    r14,r8
    0x2054196: mov    r12d,ecx
    0x2054199: mov    r15d,edx
    0x205419c: mov    r13d,esi
    0x205419f: mov    rbx,rdi
    0x20541a2: lea    rdi,[rbx+0x18]
    0x20541a6: mov    QWORD PTR [rsp+0x28],rdi
    0x20541ab: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20541b0: lea    rbp,[rbx+0x1c]
    0x20541b4: mov    rdi,rbp
    0x20541b7: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x20541bc: lea    rdi,[rbx+0x28]
    0x20541c0: mov    QWORD PTR [rsp+0x18],rdi
    0x20541c5: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20541ca: test   r14,r14
    0x20541cd: je     20542a7
    0x20541d3: mov    QWORD PTR [rsp+0x20],rbp
    0x20541d8: mov    DWORD PTR [rbx+0x10],r12d
    0x20541dc: mov    DWORD PTR [rbx],r13d
    0x20541df: mov    DWORD PTR [rbx+0x4],r15d
    0x20541e3: mov    rdi,r14
    0x20541e6: call   1e31110 <GameCore::Definition::Building_GreatWork::GetNumSlots() const@plt>
    0x20541eb: mov    DWORD PTR [rbx+0xc],eax
    0x20541ee: mov    rdi,r14
    0x20541f1: call   1f0cfa0 <GameCore::Definition::Building_GreatWork::GetGreatWorkSlotTypeHash() const@plt>
    0x20541f6: mov    edi,eax
    0x20541f8: call   1f5fe90 <GameCore::Definition::Utility::NameToGreatWorkSlotType(int)@plt>
    0x20541fd: mov    DWORD PTR [rbx+0x8],eax
    0x2054200: mov    rdi,r14
    0x2054203: call   1f9d6d0 <GameCore::Definition::Building_GreatWork::IsThemingUniquePerson() const@plt>
    0x2054208: mov    BYTE PTR [rbx+0x14],al
    0x205420b: mov    rdi,r14
    0x205420e: call   1e06070 <GameCore::Definition::Building_GreatWork::IsThemingSameEras() const@plt>
    0x2054213: mov    BYTE PTR [rbx+0x15],al
    0x2054216: mov    rdi,r14
    0x2054219: call   1f19ce0 <GameCore::Definition::Building_GreatWork::GetNonUniquePersonYield() const@plt>
    0x205421e: lea    rdi,[rsp+0x10]
    0x2054223: mov    esi,eax
    0x2054225: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205422a: mov    rbp,QWORD PTR [rsp+0x30]
    0x205422f: mov    rdi,rsp
    0x2054232: lea    rsi,[rsp+0x10]
    0x2054237: mov    edx,0x4
    0x205423c: mov    rcx,rbp
    0x205423f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x2054244: mov    rsi,rsp
    0x2054247: mov    rdi,QWORD PTR [rsp+0x28]
    0x205424c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054251: mov    rdi,r14
    0x2054254: call   1f0fce0 <GameCore::Definition::Building_GreatWork::GetNonUniquePersonTourism() const@plt>
    0x2054259: lea    rdi,[rsp+0x8]
    0x205425e: mov    esi,eax
    0x2054260: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054265: mov    rax,QWORD PTR [rip+0x1ac94fc]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x205426c: mov    edx,DWORD PTR [rax]
    0x205426e: mov    rdi,rsp
    0x2054271: lea    rsi,[rsp+0x8]
    0x2054276: mov    r8d,0xffffffff
    0x205427c: mov    rcx,rbp
    0x205427f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2054284: mov    rsi,rsp
    0x2054287: mov    rdi,QWORD PTR [rsp+0x20]
    0x205428c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054291: mov    rdi,r14
    0x2054294: call   1f71fb0 <GameCore::Definition::Building_GreatWork::GetThemingYieldMultiplier() const@plt>
    0x2054299: mov    DWORD PTR [rbx+0x20],eax
    0x205429c: mov    rdi,r14
    0x205429f: call   1f90d20 <GameCore::Definition::Building_GreatWork::GetThemingTourismMultiplier() const@plt>
    0x20542a4: mov    DWORD PTR [rbx+0x24],eax
    0x20542a7: add    rsp,0x38
    0x20542ab: pop    rbx
    0x20542ac: pop    r12
    0x20542ae: pop    r13
    0x20542b0: pop    r14
    0x20542b2: pop    r15
    0x20542b4: pop    rbp
    0x20542b5: ret
    0x20542b6: jmp    20542ba
    0x20542b8: jmp    20542ba
    0x20542ba: mov    rbx,rax
    0x20542bd: mov    rdi,QWORD PTR [rsp+0x18]
    0x20542c2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20542c7: mov    rdi,rbx
    0x20542ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2054180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkComboInfo
// XP2 pending 0x2059390
GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(const GameCore::AI::GreatWorkComboInfo &) {
    /* XP2 assembly
    0x2059390: push   rbp
    0x2059391: push   r15
    0x2059393: push   r14
    0x2059395: push   r13
    0x2059397: push   r12
    0x2059399: push   rbx
    0x205939a: push   rax
    0x205939b: mov    r13,rsi
    0x205939e: mov    rbx,rdi
    0x20593a1: mov    eax,DWORD PTR [r13+0x0]
    0x20593a5: mov    DWORD PTR [rbx],eax
    0x20593a7: lea    rdi,[rbx+0x8]
    0x20593ab: lea    rsi,[r13+0x8]
    0x20593af: mov    QWORD PTR [rsp],rdi
    0x20593b3: call   1f6e9d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20593b8: lea    r15,[rbx+0x20]
    0x20593bc: lea    rsi,[r13+0x20]
    0x20593c0: mov    rdi,r15
    0x20593c3: call   1e8d150 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20593c8: lea    r12,[rbx+0x38]
    0x20593cc: lea    rsi,[r13+0x38]
    0x20593d0: mov    rdi,r12
    0x20593d3: call   1ee0dd0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20593d8: lea    rbp,[rbx+0x50]
    0x20593dc: lea    rsi,[r13+0x50]
    0x20593e0: mov    rdi,rbp
    0x20593e3: call   1dffd70 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20593e8: lea    r14,[rbx+0x68]
    0x20593ec: lea    rsi,[r13+0x68]
    0x20593f0: mov    rdi,r14
    0x20593f3: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20593f8: mov    eax,DWORD PTR [r13+0x90]
    0x20593ff: mov    DWORD PTR [rbx+0x90],eax
    0x2059405: movups xmm0,XMMWORD PTR [r13+0x80]
    0x205940d: movups XMMWORD PTR [rbx+0x80],xmm0
    0x2059414: lea    rdi,[rbx+0x94]
    0x205941b: lea    rsi,[r13+0x94]
    0x2059422: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2059427: lea    rdi,[rbx+0x98]
    0x205942e: lea    rsi,[r13+0x98]
    0x2059435: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205943a: lea    rdi,[rbx+0x9c]
    0x2059441: lea    rsi,[r13+0x9c]
    0x2059448: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205944d: lea    rdi,[rbx+0xa0]
    0x2059454: lea    rsi,[r13+0xa0]
    0x205945b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2059460: mov    eax,DWORD PTR [r13+0xa4]
    0x2059467: mov    DWORD PTR [rbx+0xa4],eax
    0x205946d: add    rsp,0x8
    0x2059471: pop    rbx
    0x2059472: pop    r12
    0x2059474: pop    r13
    0x2059476: pop    r14
    0x2059478: pop    r15
    0x205947a: pop    rbp
    0x205947b: ret
    0x205947c: mov    rbx,rax
    0x205947f: jmp    205949b
    0x2059481: mov    rbx,rax
    0x2059484: jmp    20594a3
    0x2059486: mov    rbx,rax
    0x2059489: jmp    20594ab
    0x205948b: mov    rbx,rax
    0x205948e: jmp    20594b3
    0x2059490: mov    rbx,rax
    0x2059493: mov    rdi,r14
    0x2059496: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205949b: mov    rdi,rbp
    0x205949e: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20594a3: mov    rdi,r12
    0x20594a6: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20594ab: mov    rdi,r15
    0x20594ae: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20594b3: mov    rdi,QWORD PTR [rsp]
    0x20594b7: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20594bc: mov    rdi,rbx
    0x20594bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2059390";
}
// XP2 pending 0x2059630
GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo() {
    /* XP2 assembly
    0x2059630: push   rbx
    0x2059631: mov    rbx,rdi
    0x2059634: lea    rdi,[rbx+0x68]
    0x2059638: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205963d: lea    rdi,[rbx+0x50]
    0x2059641: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2059646: lea    rdi,[rbx+0x38]
    0x205964a: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205964f: lea    rdi,[rbx+0x20]
    0x2059653: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2059658: add    rbx,0x8
    0x205965c: mov    rdi,rbx
    0x205965f: pop    rbx
    0x2059660: jmp    1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2059630";
}
// XP2 pending 0x205a5f0
GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo &&) {
    /* XP2 assembly
    0x205a5f0: push   rbp
    0x205a5f1: push   r15
    0x205a5f3: push   r14
    0x205a5f5: push   r13
    0x205a5f7: push   r12
    0x205a5f9: push   rbx
    0x205a5fa: push   rax
    0x205a5fb: mov    r13,rsi
    0x205a5fe: mov    rbx,rdi
    0x205a601: mov    eax,DWORD PTR [r13+0x0]
    0x205a605: mov    DWORD PTR [rbx],eax
    0x205a607: lea    rdi,[rbx+0x8]
    0x205a60b: lea    rsi,[r13+0x8]
    0x205a60f: mov    QWORD PTR [rsp],rdi
    0x205a613: call   1f8b2d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205a618: lea    r15,[rbx+0x20]
    0x205a61c: lea    rsi,[r13+0x20]
    0x205a620: mov    rdi,r15
    0x205a623: call   1f477f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205a628: lea    r12,[rbx+0x38]
    0x205a62c: lea    rsi,[r13+0x38]
    0x205a630: mov    rdi,r12
    0x205a633: call   1e3fe70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205a638: lea    rbp,[rbx+0x50]
    0x205a63c: lea    rsi,[r13+0x50]
    0x205a640: mov    rdi,rbp
    0x205a643: call   1e5bd20 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205a648: lea    r14,[rbx+0x68]
    0x205a64c: lea    rsi,[r13+0x68]
    0x205a650: mov    rdi,r14
    0x205a653: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205a658: mov    eax,DWORD PTR [r13+0x90]
    0x205a65f: mov    DWORD PTR [rbx+0x90],eax
    0x205a665: movups xmm0,XMMWORD PTR [r13+0x80]
    0x205a66d: movups XMMWORD PTR [rbx+0x80],xmm0
    0x205a674: lea    rdi,[rbx+0x94]
    0x205a67b: lea    rsi,[r13+0x94]
    0x205a682: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a687: lea    rdi,[rbx+0x98]
    0x205a68e: lea    rsi,[r13+0x98]
    0x205a695: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a69a: lea    rdi,[rbx+0x9c]
    0x205a6a1: lea    rsi,[r13+0x9c]
    0x205a6a8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a6ad: lea    rdi,[rbx+0xa0]
    0x205a6b4: lea    rsi,[r13+0xa0]
    0x205a6bb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205a6c0: mov    eax,DWORD PTR [r13+0xa4]
    0x205a6c7: mov    DWORD PTR [rbx+0xa4],eax
    0x205a6cd: add    rsp,0x8
    0x205a6d1: pop    rbx
    0x205a6d2: pop    r12
    0x205a6d4: pop    r13
    0x205a6d6: pop    r14
    0x205a6d8: pop    r15
    0x205a6da: pop    rbp
    0x205a6db: ret
    0x205a6dc: mov    rbx,rax
    0x205a6df: jmp    205a6fb
    0x205a6e1: mov    rbx,rax
    0x205a6e4: jmp    205a703
    0x205a6e6: mov    rbx,rax
    0x205a6e9: jmp    205a70b
    0x205a6eb: mov    rbx,rax
    0x205a6ee: jmp    205a713
    0x205a6f0: mov    rbx,rax
    0x205a6f3: mov    rdi,r14
    0x205a6f6: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205a6fb: mov    rdi,rbp
    0x205a6fe: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205a703: mov    rdi,r12
    0x205a706: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205a70b: mov    rdi,r15
    0x205a70e: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205a713: mov    rdi,QWORD PTR [rsp]
    0x205a717: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205a71c: mov    rdi,rbx
    0x205a71f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x205a5f0";
}
// XP2 pending 0x205af70
GameCore::AI::GreatWorkComboInfo & GameCore::AI::GreatWorkComboInfo::operator=(const GameCore::AI::GreatWorkComboInfo &) {
    /* XP2 assembly
    0x205af70: push   r14
    0x205af72: push   rbx
    0x205af73: push   rax
    0x205af74: mov    r14,rsi
    0x205af77: mov    rbx,rdi
    0x205af7a: mov    eax,DWORD PTR [r14]
    0x205af7d: mov    DWORD PTR [rbx],eax
    0x205af7f: lea    rdi,[rbx+0x8]
    0x205af83: lea    rsi,[r14+0x8]
    0x205af87: call   1f0ab50 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x205af8c: lea    rdi,[rbx+0x20]
    0x205af90: lea    rsi,[r14+0x20]
    0x205af94: call   1e11ab0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x205af99: lea    rdi,[rbx+0x38]
    0x205af9d: lea    rsi,[r14+0x38]
    0x205afa1: call   1e00b70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x205afa6: lea    rdi,[rbx+0x50]
    0x205afaa: lea    rsi,[r14+0x50]
    0x205afae: call   1e6aad0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x205afb3: lea    rdi,[rbx+0x68]
    0x205afb7: lea    rsi,[r14+0x68]
    0x205afbb: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x205afc0: movups xmm0,XMMWORD PTR [r14+0x80]
    0x205afc8: movups XMMWORD PTR [rbx+0x80],xmm0
    0x205afcf: mov    eax,DWORD PTR [r14+0x90]
    0x205afd6: mov    DWORD PTR [rbx+0x90],eax
    0x205afdc: lea    rdi,[rbx+0x94]
    0x205afe3: lea    rsi,[r14+0x94]
    0x205afea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205afef: lea    rdi,[rbx+0x98]
    0x205aff6: lea    rsi,[r14+0x98]
    0x205affd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b002: lea    rdi,[rbx+0x9c]
    0x205b009: lea    rsi,[r14+0x9c]
    0x205b010: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b015: lea    rdi,[rbx+0xa0]
    0x205b01c: lea    rsi,[r14+0xa0]
    0x205b023: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b028: mov    eax,DWORD PTR [r14+0xa4]
    0x205b02f: mov    DWORD PTR [rbx+0xa4],eax
    0x205b035: mov    rax,rbx
    0x205b038: add    rsp,0x8
    0x205b03c: pop    rbx
    0x205b03d: pop    r14
    0x205b03f: ret
    */
    throw "TODO: reconstruct 0x205af70";
}
// XP2 pending 0x205b170
GameCore::AI::GreatWorkComboInfo & GameCore::AI::GreatWorkComboInfo::operator=(GameCore::AI::GreatWorkComboInfo &&) {
    /* XP2 assembly
    0x205b170: push   r14
    0x205b172: push   rbx
    0x205b173: push   rax
    0x205b174: mov    r14,rsi
    0x205b177: mov    rbx,rdi
    0x205b17a: mov    eax,DWORD PTR [r14]
    0x205b17d: mov    DWORD PTR [rbx],eax
    0x205b17f: lea    rdi,[rbx+0x8]
    0x205b183: lea    rsi,[r14+0x8]
    0x205b187: call   1eae720 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205b18c: lea    rdi,[rbx+0x20]
    0x205b190: lea    rsi,[r14+0x20]
    0x205b194: call   1ed69c0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205b199: lea    rdi,[rbx+0x38]
    0x205b19d: lea    rsi,[r14+0x38]
    0x205b1a1: call   1eb84d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205b1a6: lea    rdi,[rbx+0x50]
    0x205b1aa: lea    rsi,[r14+0x50]
    0x205b1ae: call   1ea5250 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205b1b3: lea    rdi,[rbx+0x68]
    0x205b1b7: lea    rsi,[r14+0x68]
    0x205b1bb: call   1e8a5d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x205b1c0: movups xmm0,XMMWORD PTR [r14+0x80]
    0x205b1c8: movups XMMWORD PTR [rbx+0x80],xmm0
    0x205b1cf: mov    eax,DWORD PTR [r14+0x90]
    0x205b1d6: mov    DWORD PTR [rbx+0x90],eax
    0x205b1dc: lea    rdi,[rbx+0x94]
    0x205b1e3: lea    rsi,[r14+0x94]
    0x205b1ea: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b1ef: lea    rdi,[rbx+0x98]
    0x205b1f6: lea    rsi,[r14+0x98]
    0x205b1fd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b202: lea    rdi,[rbx+0x9c]
    0x205b209: lea    rsi,[r14+0x9c]
    0x205b210: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b215: lea    rdi,[rbx+0xa0]
    0x205b21c: lea    rsi,[r14+0xa0]
    0x205b223: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x205b228: mov    eax,DWORD PTR [r14+0xa4]
    0x205b22f: mov    DWORD PTR [rbx+0xa4],eax
    0x205b235: mov    rax,rbx
    0x205b238: add    rsp,0x8
    0x205b23c: pop    rbx
    0x205b23d: pop    r14
    0x205b23f: ret
    */
    throw "TODO: reconstruct 0x205b170";
}
// XP2 pending 0x20542d0
GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo() {
    /* XP2 assembly
    0x20542d0: push   rbp
    0x20542d1: push   r15
    0x20542d3: push   r14
    0x20542d5: push   r13
    0x20542d7: push   r12
    0x20542d9: push   rbx
    0x20542da: push   rax
    0x20542db: mov    rbx,rdi
    0x20542de: mov    DWORD PTR [rbx],0xffffffff
    0x20542e4: lea    r14,[rbx+0x8]
    0x20542e8: mov    rdi,r14
    0x20542eb: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20542f0: lea    r15,[rbx+0x20]
    0x20542f4: mov    rdi,r15
    0x20542f7: call   1e641f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20542fc: lea    r12,[rbx+0x38]
    0x2054300: mov    rdi,r12
    0x2054303: call   1f5a0a0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054308: lea    r13,[rbx+0x50]
    0x205430c: mov    rdi,r13
    0x205430f: call   1e3e430 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054314: lea    rbp,[rbx+0x68]
    0x2054318: mov    rdi,rbp
    0x205431b: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054320: mov    QWORD PTR [rbx+0x80],0xffffffffffffffff
    0x205432b: mov    WORD PTR [rbx+0x88],0x101
    0x2054334: mov    QWORD PTR [rbx+0x8c],0x0
    0x205433f: lea    rdi,[rbx+0x94]
    0x2054346: xor    esi,esi
    0x2054348: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205434d: lea    rdi,[rbx+0x98]
    0x2054354: xor    esi,esi
    0x2054356: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x205435b: lea    rdi,[rbx+0x9c]
    0x2054362: xor    esi,esi
    0x2054364: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054369: lea    rdi,[rbx+0xa0]
    0x2054370: xor    esi,esi
    0x2054372: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054377: mov    DWORD PTR [rbx+0xa4],0xffffffff
    0x2054381: add    rsp,0x8
    0x2054385: pop    rbx
    0x2054386: pop    r12
    0x2054388: pop    r13
    0x205438a: pop    r14
    0x205438c: pop    r15
    0x205438e: pop    rbp
    0x205438f: ret
    0x2054390: mov    rbx,rax
    0x2054393: jmp    20543af
    0x2054395: mov    rbx,rax
    0x2054398: jmp    20543b7
    0x205439a: mov    rbx,rax
    0x205439d: jmp    20543bf
    0x205439f: mov    rbx,rax
    0x20543a2: jmp    20543c7
    0x20543a4: mov    rbx,rax
    0x20543a7: mov    rdi,rbp
    0x20543aa: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20543af: mov    rdi,r13
    0x20543b2: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20543b7: mov    rdi,r12
    0x20543ba: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20543bf: mov    rdi,r15
    0x20543c2: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20543c7: mov    rdi,r14
    0x20543ca: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20543cf: mov    rdi,rbx
    0x20543d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20542d0";
}
// XP2 pending 0x20543e0
GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(GameCore::GreatWorkListIndex gwIndex, int index, int building, uint slot, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20543e0: push   rbp
    0x20543e1: push   r15
    0x20543e3: push   r14
    0x20543e5: push   r13
    0x20543e7: push   r12
    0x20543e9: push   rbx
    0x20543ea: sub    rsp,0x68
    0x20543ee: mov    QWORD PTR [rsp+0x28],r9
    0x20543f3: mov    ebx,r8d
    0x20543f6: mov    ebp,ecx
    0x20543f8: mov    r12d,edx
    0x20543fb: mov    r14,rdi
    0x20543fe: mov    DWORD PTR [rsp+0x4],esi
    0x2054402: lea    rdi,[r14+0x8]
    0x2054406: mov    r13,rdi
    0x2054409: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205440e: lea    r15,[r14+0x20]
    0x2054412: mov    rdi,r15
    0x2054415: call   1e641f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x205441a: lea    rdi,[r14+0x38]
    0x205441e: mov    QWORD PTR [rsp+0x10],rdi
    0x2054423: call   1f5a0a0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054428: lea    rdi,[r14+0x50]
    0x205442c: mov    QWORD PTR [rsp+0x8],rdi
    0x2054431: call   1e3e430 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054436: lea    rdi,[r14+0x68]
    0x205443a: mov    QWORD PTR [rsp+0x20],rdi
    0x205443f: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2054444: mov    DWORD PTR [rsp+0x1c],ebp
    0x2054448: lea    rdi,[r14+0x94]
    0x205444f: mov    QWORD PTR [rsp+0x30],rdi
    0x2054454: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2054459: lea    rdi,[r14+0x98]
    0x2054460: mov    QWORD PTR [rsp+0x48],rdi
    0x2054465: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205446a: lea    rdi,[r14+0x9c]
    0x2054471: mov    QWORD PTR [rsp+0x58],rdi
    0x2054476: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205447b: lea    rdi,[r14+0xa0]
    0x2054482: mov    QWORD PTR [rsp+0x50],rdi
    0x2054487: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x205448c: mov    DWORD PTR [r14],r12d
    0x205448f: mov    QWORD PTR [rsp+0x40],r13
    0x2054494: mov    QWORD PTR [rsp+0x38],r15
    0x2054499: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x205449e: mov    rdi,rax
    0x20544a1: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x20544a6: mov    esi,DWORD PTR [rsp+0x4]
    0x20544aa: mov    rdi,rax
    0x20544ad: call   1e35300 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::at(unsigned int) const@plt>
    0x20544b2: mov    r12,rax
    0x20544b5: mov    rbp,r13
    0x20544b8: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x20544bd: mov    esi,DWORD PTR [r12]
    0x20544c1: mov    rdi,rax
    0x20544c4: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x20544c9: mov    r13,rax
    0x20544cc: lea    rsi,[rsp+0x4]
    0x20544d1: mov    rdi,rbp
    0x20544d4: call   1f1b900 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const&)@plt>
    0x20544d9: mov    rdi,r13
    0x20544dc: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x20544e1: mov    rdi,rax
    0x20544e4: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x20544e9: mov    DWORD PTR [rsp],eax
    0x20544ec: mov    rsi,rsp
    0x20544ef: mov    rdi,r15
    0x20544f2: call   1ed8d00 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkObjectTypes&&)@plt>
    0x20544f7: mov    rdi,r13
    0x20544fa: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x20544ff: test   rax,rax
    0x2054502: je     2054516
    0x2054504: mov    rdi,r13
    0x2054507: call   1ea6b30 <GameCore::Definition::GreatWork::GetGreatPersonReference() const@plt>
    0x205450c: mov    rdi,rax
    0x205450f: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x2054514: jmp    205451b
    0x2054516: mov    eax,0xffffffff
    0x205451b: mov    DWORD PTR [rsp],eax
    0x205451e: mov    rsi,rsp
    0x2054521: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054526: call   1eb1920 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatPersonIndividualTypes&&)@plt>
    0x205452b: mov    rdi,r13
    0x205452e: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2054533: test   rax,rax
    0x2054536: je     205454a
    0x2054538: mov    rdi,r13
    0x205453b: call   1f8df00 <GameCore::Definition::GreatWork::GetEraReference() const@plt>
    0x2054540: mov    rdi,rax
    0x2054543: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x2054548: jmp    205454f
    0x205454a: mov    eax,0xffffffff
    0x205454f: mov    DWORD PTR [rsp],eax
    0x2054552: mov    rsi,rsp
    0x2054555: mov    rdi,QWORD PTR [rsp+0x8]
    0x205455a: call   1f9bc10 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::EraTypes&&)@plt>
    0x205455f: add    r12,0x4
    0x2054563: mov    rdi,QWORD PTR [rsp+0x20]
    0x2054568: mov    rsi,r12
    0x205456b: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x2054570: mov    eax,DWORD PTR [rsp+0x1c]
    0x2054574: mov    DWORD PTR [r14+0x80],eax
    0x205457b: mov    DWORD PTR [r14+0x84],ebx
    0x2054582: xor    esi,esi
    0x2054584: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054589: call   1f5a420 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x205458e: cmp    DWORD PTR [rax],0xffffffff
    0x2054591: setne  BYTE PTR [r14+0x88]
    0x2054599: xor    esi,esi
    0x205459b: mov    rdi,QWORD PTR [rsp+0x8]
    0x20545a0: call   1fa5f20 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20545a5: cmp    DWORD PTR [rax],0xffffffff
    0x20545a8: setne  BYTE PTR [r14+0x89]
    0x20545b0: mov    QWORD PTR [r14+0x8c],0x0
    0x20545bb: xor    esi,esi
    0x20545bd: mov    rdi,QWORD PTR [rsp+0x30]
    0x20545c2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20545c7: mov    rdi,r13
    0x20545ca: call   1fb3ae0 <GameCore::Definition::GreatWork::GetYieldChanges() const@plt>
    0x20545cf: mov    rbx,rax
    0x20545d2: mov    rdi,rbx
    0x20545d5: call   1e4bca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::begin() const@plt>
    0x20545da: mov    rbp,rax
    0x20545dd: mov    rdi,rbx
    0x20545e0: call   1ecf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::end() const@plt>
    0x20545e5: mov    rbx,rax
    0x20545e8: cmp    rbp,rbx
    0x20545eb: je     2054651
    0x20545ed: lea    r12,[rsp+0x60]
    0x20545f2: mov    r15,rsp
    0x20545f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054600: mov    rdi,QWORD PTR [rbp+0x0]
    0x2054604: test   rdi,rdi
    0x2054607: je     2054648
    0x2054609: call   1f0fa50 <GameCore::Definition::GreatWork_YieldChange::GetYieldChange() const@plt>
    0x205460e: mov    rdi,r12
    0x2054611: mov    esi,eax
    0x2054613: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054618: mov    rdi,QWORD PTR [rbp+0x0]
    0x205461c: call   1f78570 <GameCore::Definition::GreatWork_YieldChange::GetYieldReference() const@plt>
    0x2054621: mov    rdi,rax
    0x2054624: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2054629: mov    rdi,r15
    0x205462c: mov    rsi,r12
    0x205462f: mov    edx,eax
    0x2054631: mov    rcx,QWORD PTR [rsp+0x28]
    0x2054636: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x205463b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2054640: mov    rsi,r15
    0x2054643: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2054648: add    rbp,0x8
    0x205464c: cmp    rbx,rbp
    0x205464f: jne    2054600
    0x2054651: mov    rdi,r13
    0x2054654: call   1e0f030 <GameCore::Definition::GreatWork::GetTourism() const@plt>
    0x2054659: lea    rdi,[rsp+0x18]
    0x205465e: mov    esi,eax
    0x2054660: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2054665: mov    rax,QWORD PTR [rip+0x1ac90fc]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x205466c: mov    edx,DWORD PTR [rax]
    0x205466e: mov    rdi,rsp
    0x2054671: lea    rsi,[rsp+0x18]
    0x2054676: mov    r8d,0xffffffff
    0x205467c: mov    rcx,QWORD PTR [rsp+0x28]
    0x2054681: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2054686: mov    rsi,rsp
    0x2054689: mov    rdi,QWORD PTR [rsp+0x48]
    0x205468e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2054693: xor    esi,esi
    0x2054695: mov    rdi,QWORD PTR [rsp+0x58]
    0x205469a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x205469f: xor    esi,esi
    0x20546a1: mov    rdi,QWORD PTR [rsp+0x50]
    0x20546a6: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20546ab: mov    DWORD PTR [r14+0xa4],0xffffffff
    0x20546b6: add    rsp,0x68
    0x20546ba: pop    rbx
    0x20546bb: pop    r12
    0x20546bd: pop    r13
    0x20546bf: pop    r14
    0x20546c1: pop    r15
    0x20546c3: pop    rbp
    0x20546c4: ret
    0x20546c5: jmp    20546e7
    0x20546c7: jmp    20546e7
    0x20546c9: jmp    20546e7
    0x20546cb: mov    rbp,rax
    0x20546ce: jmp    20546fe
    0x20546d0: mov    rbp,rax
    0x20546d3: jmp    2054708
    0x20546d5: mov    rbp,rax
    0x20546d8: jmp    2054712
    0x20546da: mov    rbp,rax
    0x20546dd: jmp    205471a
    0x20546df: jmp    20546e7
    0x20546e1: jmp    20546e7
    0x20546e3: jmp    20546e7
    0x20546e5: jmp    20546e7
    0x20546e7: mov    rbp,rax
    0x20546ea: mov    rdi,QWORD PTR [rsp+0x20]
    0x20546ef: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20546f4: mov    r13,QWORD PTR [rsp+0x40]
    0x20546f9: mov    r15,QWORD PTR [rsp+0x38]
    0x20546fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2054703: call   1e96ae0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054708: mov    rdi,QWORD PTR [rsp+0x10]
    0x205470d: call   1f26930 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054712: mov    rdi,r15
    0x2054715: call   1fb9770 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x205471a: mov    rdi,r13
    0x205471d: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2054722: mov    rdi,rbp
    0x2054725: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20543e0";
}
// XP2 pending 0x2054730
bool GameCore::AI::GreatWorkComboInfo::CanCombine(const GameCore::AI::GreatWorkComboInfo & other) const {
    /* XP2 assembly
    0x2054730: push   rbp
    0x2054731: push   r15
    0x2054733: push   r14
    0x2054735: push   r12
    0x2054737: push   rbx
    0x2054738: mov    r14,rsi
    0x205473b: mov    r12,rdi
    0x205473e: lea    rdi,[r12+0x8]
    0x2054743: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054748: mov    r15b,0x1
    0x205474b: test   eax,eax
    0x205474d: je     205488f
    0x2054753: lea    rdi,[r14+0x8]
    0x2054757: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205475c: test   eax,eax
    0x205475e: je     205488f
    0x2054764: lea    rbp,[r12+0x38]
    0x2054769: mov    rdi,rbp
    0x205476c: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054771: mov    rbx,rax
    0x2054774: mov    rdi,rbp
    0x2054777: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x205477c: cmp    rbx,rax
    0x205477f: je     205479e
    0x2054781: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054790: cmp    DWORD PTR [rbx],0xffffffff
    0x2054793: je     205479e
    0x2054795: add    rbx,0x4
    0x2054799: cmp    rax,rbx
    0x205479c: jne    2054790
    0x205479e: mov    rdi,rbp
    0x20547a1: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547a6: cmp    rbx,rax
    0x20547a9: jne    20547ef
    0x20547ab: lea    rbp,[r14+0x38]
    0x20547af: mov    rdi,rbp
    0x20547b2: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20547b7: mov    rbx,rax
    0x20547ba: mov    rdi,rbp
    0x20547bd: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547c2: cmp    rbx,rax
    0x20547c5: je     20547de
    0x20547c7: nop    WORD PTR [rax+rax*1+0x0]
    0x20547d0: cmp    DWORD PTR [rbx],0xffffffff
    0x20547d3: je     20547de
    0x20547d5: add    rbx,0x4
    0x20547d9: cmp    rax,rbx
    0x20547dc: jne    20547d0
    0x20547de: mov    rdi,rbp
    0x20547e1: call   1f115d0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20547e6: cmp    rbx,rax
    0x20547e9: je     205488f
    0x20547ef: lea    rbp,[r12+0x50]
    0x20547f4: mov    rdi,rbp
    0x20547f7: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20547fc: mov    rbx,rax
    0x20547ff: mov    rdi,rbp
    0x2054802: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054807: cmp    rbx,rax
    0x205480a: je     205481e
    0x205480c: nop    DWORD PTR [rax+0x0]
    0x2054810: cmp    DWORD PTR [rbx],0xffffffff
    0x2054813: je     205481e
    0x2054815: add    rbx,0x4
    0x2054819: cmp    rax,rbx
    0x205481c: jne    2054810
    0x205481e: mov    rdi,rbp
    0x2054821: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054826: cmp    rbx,rax
    0x2054829: jne    205486b
    0x205482b: lea    rbp,[r14+0x50]
    0x205482f: mov    rdi,rbp
    0x2054832: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054837: mov    rbx,rax
    0x205483a: mov    rdi,rbp
    0x205483d: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054842: cmp    rbx,rax
    0x2054845: je     205485e
    0x2054847: nop    WORD PTR [rax+rax*1+0x0]
    0x2054850: cmp    DWORD PTR [rbx],0xffffffff
    0x2054853: je     205485e
    0x2054855: add    rbx,0x4
    0x2054859: cmp    rax,rbx
    0x205485c: jne    2054850
    0x205485e: mov    rdi,rbp
    0x2054861: call   1f42970 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2054866: cmp    rbx,rax
    0x2054869: je     205488f
    0x205486b: add    r12,0x20
    0x205486f: xor    esi,esi
    0x2054871: mov    rdi,r12
    0x2054874: call   1eaef60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2054879: mov    ebx,DWORD PTR [rax]
    0x205487b: add    r14,0x20
    0x205487f: xor    esi,esi
    0x2054881: mov    rdi,r14
    0x2054884: call   1eaef60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2054889: cmp    ebx,DWORD PTR [rax]
    0x205488b: sete   r15b
    0x205488f: mov    eax,r15d
    0x2054892: pop    rbx
    0x2054893: pop    r12
    0x2054895: pop    r14
    0x2054897: pop    r15
    0x2054899: pop    rbp
    0x205489a: ret
    */
    throw "TODO: reconstruct 0x2054730";
}
// XP2 pending 0x20548a0
GameCore::AI::GreatWorkComboInfo GameCore::AI::GreatWorkComboInfo::operator+(const GameCore::AI::GreatWorkComboInfo & rhs) const {
    /* XP2 assembly
    0x20548a0: push   rbp
    0x20548a1: push   r15
    0x20548a3: push   r14
    0x20548a5: push   r13
    0x20548a7: push   r12
    0x20548a9: push   rbx
    0x20548aa: sub    rsp,0x28
    0x20548ae: mov    r13,rdx
    0x20548b1: mov    rbx,rsi
    0x20548b4: mov    r14,rdi
    0x20548b7: call   1ead090 <GameCore::AI::GreatWorkComboInfo::GreatWorkComboInfo(GameCore::AI::GreatWorkComboInfo const&)@plt>
    0x20548bc: mov    rdi,rbx
    0x20548bf: mov    rsi,r13
    0x20548c2: call   1e71ec0 <GameCore::AI::GreatWorkComboInfo::CanCombine(GameCore::AI::GreatWorkComboInfo const&) const@plt>
    0x20548c7: test   al,al
    0x20548c9: je     2054b4c
    0x20548cf: mov    QWORD PTR [rsp+0x20],rbx
    0x20548d4: mov    DWORD PTR [r14],0xffffffff
    0x20548db: lea    r15,[r14+0x8]
    0x20548df: lea    rbp,[r13+0x8]
    0x20548e3: mov    rdi,rbp
    0x20548e6: call   1f6f610 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20548eb: mov    rbx,rax
    0x20548ee: mov    rdi,rbp
    0x20548f1: call   1f9e010 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20548f6: mov    rdi,r15
    0x20548f9: mov    rsi,rbx
    0x20548fc: mov    edx,eax
    0x20548fe: call   1e84710 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkListIndex const*, unsigned int)@plt>
    0x2054903: lea    rbp,[r14+0x20]
    0x2054907: lea    rbx,[r13+0x20]
    0x205490b: mov    rdi,rbx
    0x205490e: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054913: mov    r15,rax
    0x2054916: mov    rdi,rbx
    0x2054919: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205491e: mov    QWORD PTR [rsp+0x10],rbp
    0x2054923: mov    rdi,rbp
    0x2054926: mov    rsi,r15
    0x2054929: mov    edx,eax
    0x205492b: call   1fac9f0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatWorkObjectTypes const*, unsigned int)@plt>
    0x2054930: lea    r12,[r14+0x38]
    0x2054934: lea    rbx,[r13+0x38]
    0x2054938: mov    rdi,rbx
    0x205493b: call   1fada70 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054940: mov    rbp,rax
    0x2054943: mov    rdi,rbx
    0x2054946: call   1e3d160 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205494b: mov    rdi,r12
    0x205494e: mov    rsi,rbp
    0x2054951: mov    edx,eax
    0x2054953: call   1f55310 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GreatPersonIndividualTypes const*, unsigned int)@plt>
    0x2054958: lea    rbp,[r14+0x50]
    0x205495c: lea    rbx,[r13+0x50]
    0x2054960: mov    rdi,rbx
    0x2054963: call   1f8b470 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054968: mov    r15,rax
    0x205496b: mov    rdi,rbx
    0x205496e: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054973: mov    QWORD PTR [rsp],rbp
    0x2054977: mov    rdi,rbp
    0x205497a: mov    rsi,r15
    0x205497d: mov    edx,eax
    0x205497f: call   1f64bc0 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::EraTypes const*, unsigned int)@plt>
    0x2054984: lea    r15,[r14+0x68]
    0x2054988: lea    rbx,[r13+0x68]
    0x205498c: mov    rdi,rbx
    0x205498f: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2054994: mov    rbp,rax
    0x2054997: mov    rdi,rbx
    0x205499a: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x205499f: mov    rdi,r15
    0x20549a2: mov    rsi,rbp
    0x20549a5: mov    edx,eax
    0x20549a7: call   1eb1180 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const*, unsigned int)@plt>
    0x20549ac: mov    rcx,QWORD PTR [rsp+0x20]
    0x20549b1: mov    eax,DWORD PTR [rcx+0x80]
    0x20549b7: cmp    eax,DWORD PTR [r13+0x80]
    0x20549be: je     20549cb
    0x20549c0: mov    DWORD PTR [r14+0x80],0xffffffff
    0x20549cb: mov    DWORD PTR [r14+0x84],0xffffffff
    0x20549d6: cmp    BYTE PTR [rcx+0x88],0x0
    0x20549dd: setne  al
    0x20549e0: cmp    BYTE PTR [r13+0x88],0x0
    0x20549e8: setne  cl
    0x20549eb: and    cl,al
    0x20549ed: mov    BYTE PTR [r14+0x88],cl
    0x20549f4: mov    QWORD PTR [rsp+0x18],r13
    0x20549f9: mov    QWORD PTR [rsp+0x8],r15
    0x20549fe: je     2054a71
    0x2054a00: mov    r15,QWORD PTR [rsp+0x10]
    0x2054a05: mov    rdi,r15
    0x2054a08: call   1e899d0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054a0d: mov    rbx,rax
    0x2054a10: mov    rdi,r15
    0x2054a13: call   1ee5790 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054a18: mov    rbp,rax
    0x2054a1b: xor    r13d,r13d
    0x2054a1e: xor    esi,esi
    0x2054a20: mov    rdi,r15
    0x2054a23: call   1ee4b60 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2054a28: cmp    rbx,rbp
    0x2054a2b: je     2054a53
    0x2054a2d: mov    eax,DWORD PTR [rax]
    0x2054a2f: xor    r13d,r13d
    0x2054a32: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2054a40: xor    ecx,ecx
    0x2054a42: cmp    DWORD PTR [rbx],eax
    0x2054a44: sete   cl
    0x2054a47: add    r13,rcx
    0x2054a4a: add    rbx,0x4
    0x2054a4e: cmp    rbp,rbx
    0x2054a51: jne    2054a40
    0x2054a53: mov    rdi,QWORD PTR [rsp+0x10]
    0x2054a58: call   1f6c680 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054a5d: mov    eax,eax
    0x2054a5f: cmp    r13,rax
    0x2054a62: mov    r15,QWORD PTR [rsp+0x8]
    0x2054a67: je     2054a71
    0x2054a69: mov    BYTE PTR [r14+0x88],0x0
    0x2054a71: mov    DWORD PTR [r14+0x8c],0x0
    0x2054a7c: mov    rbp,QWORD PTR [rsp]
    0x2054a80: mov    rdi,rbp
    0x2054a83: call   1f0f490 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054a88: mov    rbx,rax
    0x2054a8b: mov    rdi,rbp
    0x2054a8e: call   1f63460 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054a93: xor    ebp,ebp
    0x2054a95: cmp    rbx,rax
    0x2054a98: je     2054ab4
    0x2054a9a: nop    WORD PTR [rax+rax*1+0x0]
    0x2054aa0: xor    ecx,ecx
    0x2054aa2: cmp    DWORD PTR [rbx],0xffffffff
    0x2054aa5: sete   cl
    0x2054aa8: add    rbp,rcx
    0x2054aab: add    rbx,0x4
    0x2054aaf: cmp    rax,rbx
    0x2054ab2: jne    2054aa0
    0x2054ab4: mov    rdi,QWORD PTR [rsp]
    0x2054ab8: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054abd: mov    eax,eax
    0x2054abf: cmp    rbp,rax
    0x2054ac2: jne    2054b6d
    0x2054ac8: mov    rdi,r12
    0x2054acb: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054ad0: mov    rbp,rax
    0x2054ad3: mov    rdi,r12
    0x2054ad6: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054adb: mov    r13,rax
    0x2054ade: cmp    rbp,r13
    0x2054ae1: jne    2054af9
    0x2054ae3: jmp    2054b6d
    0x2054ae8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2054af0: add    rbp,0x4
    0x2054af4: cmp    rbp,r13
    0x2054af7: je     2054b6d
    0x2054af9: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x2054afd: je     2054af0
    0x2054aff: mov    rdi,r12
    0x2054b02: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054b07: mov    rbx,rax
    0x2054b0a: mov    rdi,r12
    0x2054b0d: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054b12: cmp    rbx,rax
    0x2054b15: je     2054b3a
    0x2054b17: mov    ecx,DWORD PTR [rbp+0x0]
    0x2054b1a: xor    edx,edx
    0x2054b1c: nop    DWORD PTR [rax+0x0]
    0x2054b20: xor    esi,esi
    0x2054b22: cmp    DWORD PTR [rbx],ecx
    0x2054b24: sete   sil
    0x2054b28: add    rdx,rsi
    0x2054b2b: add    rbx,0x4
    0x2054b2f: cmp    rax,rbx
    0x2054b32: jne    2054b20
    0x2054b34: cmp    rdx,0x1
    0x2054b38: je     2054af0
    0x2054b3a: mov    BYTE PTR [r14+0x88],0x0
    0x2054b42: add    DWORD PTR [r14+0x8c],0x1
    0x2054b4a: jmp    2054af0
    0x2054b4c: lea    rdi,[r14+0x98]
    0x2054b53: xor    esi,esi
    0x2054b55: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2054b5a: lea    rdi,[r14+0x94]
    0x2054b61: xor    esi,esi
    0x2054b63: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2054b68: jmp    2054ce2
    0x2054b6d: mov    rax,QWORD PTR [rsp+0x20]
    0x2054b72: cmp    BYTE PTR [rax+0x89],0x0
    0x2054b79: setne  al
    0x2054b7c: mov    r13,QWORD PTR [rsp+0x18]
    0x2054b81: cmp    BYTE PTR [r13+0x89],0x0
    0x2054b89: setne  cl
    0x2054b8c: and    cl,al
    0x2054b8e: mov    BYTE PTR [r14+0x89],cl
    0x2054b95: je     2054c05
    0x2054b97: mov    r15,QWORD PTR [rsp]
    0x2054b9b: mov    rdi,r15
    0x2054b9e: call   1f0f490 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054ba3: mov    rbx,rax
    0x2054ba6: mov    rdi,r15
    0x2054ba9: call   1f63460 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054bae: mov    r13,rax
    0x2054bb1: xor    ebp,ebp
    0x2054bb3: xor    esi,esi
    0x2054bb5: mov    rdi,r15
    0x2054bb8: call   1fa5f20 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2054bbd: cmp    rbx,r13
    0x2054bc0: je     2054be3
    0x2054bc2: mov    eax,DWORD PTR [rax]
    0x2054bc4: xor    ebp,ebp
    0x2054bc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2054bd0: xor    ecx,ecx
    0x2054bd2: cmp    DWORD PTR [rbx],eax
    0x2054bd4: sete   cl
    0x2054bd7: add    rbp,rcx
    0x2054bda: add    rbx,0x4
    0x2054bde: cmp    r13,rbx
    0x2054be1: jne    2054bd0
    0x2054be3: mov    rdi,QWORD PTR [rsp]
    0x2054be7: call   1e66280 <Types::Vector<GameCore::EraTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054bec: mov    eax,eax
    0x2054bee: cmp    rbp,rax
    0x2054bf1: mov    r13,QWORD PTR [rsp+0x18]
    0x2054bf6: mov    r15,QWORD PTR [rsp+0x8]
    0x2054bfb: je     2054c05
    0x2054bfd: mov    BYTE PTR [r14+0x89],0x0
    0x2054c05: mov    DWORD PTR [r14+0x90],0x0
    0x2054c10: mov    rdi,r12
    0x2054c13: call   1f799f0 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c18: mov    rbx,rax
    0x2054c1b: mov    rdi,r12
    0x2054c1e: call   1e8ec00 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c23: xor    ebp,ebp
    0x2054c25: cmp    rbx,rax
    0x2054c28: je     2054c44
    0x2054c2a: nop    WORD PTR [rax+rax*1+0x0]
    0x2054c30: xor    ecx,ecx
    0x2054c32: cmp    DWORD PTR [rbx],0xffffffff
    0x2054c35: sete   cl
    0x2054c38: add    rbp,rcx
    0x2054c3b: add    rbx,0x4
    0x2054c3f: cmp    rax,rbx
    0x2054c42: jne    2054c30
    0x2054c44: mov    rdi,r12
    0x2054c47: call   1e3d160 <Types::Vector<GameCore::GreatPersonIndividualTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2054c4c: mov    eax,eax
    0x2054c4e: cmp    rbp,rax
    0x2054c51: jne    2054ccc
    0x2054c53: mov    rdi,r15
    0x2054c56: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c5b: mov    rbp,rax
    0x2054c5e: mov    rdi,r15
    0x2054c61: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c66: mov    r12,rax
    0x2054c69: cmp    rbp,r12
    0x2054c6c: jne    2054c79
    0x2054c6e: jmp    2054ccc
    0x2054c70: add    rbp,0x4
    0x2054c74: cmp    rbp,r12
    0x2054c77: je     2054ccc
    0x2054c79: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x2054c7d: je     2054c70
    0x2054c7f: mov    rdi,r15
    0x2054c82: call   1f43c80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2054c87: mov    rbx,rax
    0x2054c8a: mov    rdi,r15
    0x2054c8d: call   1f29740 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2054c92: cmp    rbx,rax
    0x2054c95: je     2054cba
    0x2054c97: mov    ecx,DWORD PTR [rbp+0x0]
    0x2054c9a: xor    edx,edx
    0x2054c9c: nop    DWORD PTR [rax+0x0]
    0x2054ca0: xor    esi,esi
    0x2054ca2: cmp    DWORD PTR [rbx],ecx
    0x2054ca4: sete   sil
    0x2054ca8: add    rdx,rsi
    0x2054cab: add    rbx,0x4
    0x2054caf: cmp    rax,rbx
    0x2054cb2: jne    2054ca0
    0x2054cb4: cmp    rdx,0x1
    0x2054cb8: je     2054c70
    0x2054cba: mov    BYTE PTR [r14+0x89],0x0
    0x2054cc2: add    DWORD PTR [r14+0x90],0x1
    0x2054cca: jmp    2054c70
    0x2054ccc: add    r13,0x9c
    0x2054cd3: lea    rdi,[r14+0x9c]
    0x2054cda: mov    rsi,r13
    0x2054cdd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2054ce2: mov    rax,r14
    0x2054ce5: add    rsp,0x28
    0x2054ce9: pop    rbx
    0x2054cea: pop    r12
    0x2054cec: pop    r13
    0x2054cee: pop    r14
    0x2054cf0: pop    r15
    0x2054cf2: pop    rbp
    0x2054cf3: ret
    0x2054cf4: mov    rbx,rax
    0x2054cf7: mov    rdi,r14
    0x2054cfa: call   1f8e580 <GameCore::AI::GreatWorkComboInfo::~GreatWorkComboInfo()@plt>
    0x2054cff: mov    rdi,rbx
    0x2054d02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20548a0";
}
#endif // XP2 scaffold
