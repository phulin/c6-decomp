
#if 0 // XP2 scaffold
// GameCore::AI::Control::Factory
// XP2 pending 0x201c9a0
GameCore::AI::Control::Factory::Factory() {
    /* XP2 assembly
    0x201c9a0: jmp    1e15100 <GameCore::AI::Control::Factory::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x201c9a0";
}
// XP2 pending 0x201c9b0
void GameCore::AI::Control::Factory::Initialize() {
    /* XP2 assembly
    0x201c9b0: mov    DWORD PTR [rdi],0x1
    0x201c9b6: ret
    */
    throw "TODO: reconstruct 0x201c9b0";
}
// XP2 pending 0x201c9c0
GameCore::AI::Control::Handle GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType contractType) {
    /* XP2 assembly
    0x201c9c0: push   rbp
    0x201c9c1: push   r14
    0x201c9c3: push   rbx
    0x201c9c4: mov    r14d,edx
    0x201c9c7: mov    rbp,rsi
    0x201c9ca: mov    rbx,rdi
    0x201c9cd: call   1ed8370 <GameCore::AI::Control::Handle::Handle()@plt>
    0x201c9d2: mov    rdi,rbp
    0x201c9d5: mov    esi,r14d
    0x201c9d8: call   1f88480 <GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType)@plt>
    0x201c9dd: mov    rdi,rbx
    0x201c9e0: mov    rsi,rax
    0x201c9e3: call   1e06cc0 <GameCore::AI::Control::Handle::Subscribe(GameCore::AI::Control::Contract*)@plt>
    0x201c9e8: mov    rax,rbx
    0x201c9eb: pop    rbx
    0x201c9ec: pop    r14
    0x201c9ee: pop    rbp
    0x201c9ef: ret
    0x201c9f0: mov    rbp,rax
    0x201c9f3: mov    rdi,rbx
    0x201c9f6: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x201c9fb: mov    rdi,rbp
    0x201c9fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201c9c0";
}
// XP2 pending 0x201cc00
FAutoArchive * GameCore::AI::Control::Factory::CreateContract(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x201cc00: push   r15
    0x201cc02: push   r14
    0x201cc04: push   rbx
    0x201cc05: sub    rsp,0x10
    0x201cc09: mov    r14,rsi
    0x201cc0c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x201cc11: lea    rbx,[rsp+0x8]
    0x201cc16: mov    rdi,rbx
    0x201cc19: mov    rsi,rax
    0x201cc1c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x201cc21: mov    rdi,rbx
    0x201cc24: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x201cc29: mov    edi,eax
    0x201cc2b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201cc30: mov    r15,rax
    0x201cc33: mov    rdi,rbx
    0x201cc36: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x201cc3b: mov    ebx,eax
    0x201cc3d: shr    ebx,0x10
    0x201cc40: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201cc45: mov    rdi,rax
    0x201cc48: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x201cc4d: mov    rdi,rax
    0x201cc50: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x201cc55: mov    rdi,rax
    0x201cc58: mov    esi,ebx
    0x201cc5a: call   1f88480 <GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType)@plt>
    0x201cc5f: mov    rbx,rax
    0x201cc62: test   rbx,rbx
    0x201cc65: je     201cc97
    0x201cc67: mov    rdi,rbx
    0x201cc6a: call   1e2eae0 <GameCore::AI::Control::Contract::GetAutoArchive()@plt>
    0x201cc6f: mov    rdi,rax
    0x201cc72: mov    rsi,r14
    0x201cc75: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x201cc7a: mov    rdi,r15
    0x201cc7d: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x201cc82: mov    rdi,rax
    0x201cc85: mov    rsi,rbx
    0x201cc88: call   1fa8680 <GameCore::AI::Control::Manager::DirectlyAddContract(GameCore::AI::Control::Contract*)@plt>
    0x201cc8d: mov    rdi,rbx
    0x201cc90: call   1e2eae0 <GameCore::AI::Control::Contract::GetAutoArchive()@plt>
    0x201cc95: jmp    201cc99
    0x201cc97: xor    eax,eax
    0x201cc99: add    rsp,0x10
    0x201cc9d: pop    rbx
    0x201cc9e: pop    r14
    0x201cca0: pop    r15
    0x201cca2: ret
    */
    throw "TODO: reconstruct 0x201cc00";
}
// XP2 pending 0x201ccb0
bool GameCore::AI::Control::Factory::DestroyContract(FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x201ccb0: push   rbp
    0x201ccb1: push   r14
    0x201ccb3: push   rbx
    0x201ccb4: sub    rsp,0x10
    0x201ccb8: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x201ccbd: lea    r14,[rsp+0x8]
    0x201ccc2: mov    rdi,r14
    0x201ccc5: mov    rsi,rax
    0x201ccc8: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x201cccd: mov    rdi,r14
    0x201ccd0: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x201ccd5: mov    edi,eax
    0x201ccd7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201ccdc: mov    rbx,rax
    0x201ccdf: mov    rdi,r14
    0x201cce2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x201cce7: movzx  ebp,ax
    0x201ccea: mov    rdi,rbx
    0x201cced: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x201ccf2: mov    rdi,rax
    0x201ccf5: mov    esi,ebp
    0x201ccf7: call   1ed1d60 <GameCore::AI::Control::Manager::FindContract(unsigned int)@plt>
    0x201ccfc: test   rax,rax
    0x201ccff: je     201cd0a
    0x201cd01: mov    rcx,QWORD PTR [rax]
    0x201cd04: mov    rdi,rax
    0x201cd07: call   QWORD PTR [rcx+0x8]
    0x201cd0a: mov    al,0x1
    0x201cd0c: add    rsp,0x10
    0x201cd10: pop    rbx
    0x201cd11: pop    r14
    0x201cd13: pop    rbp
    0x201cd14: ret
    */
    throw "TODO: reconstruct 0x201ccb0";
}
// XP2 pending 0x201c950
AutoVariableString GameCore::AI::Control::Factory::toString() const {
    /* XP2 assembly
    0x201c950: push   r14
    0x201c952: push   rbx
    0x201c953: push   rax
    0x201c954: mov    r14,rsi
    0x201c957: mov    rbx,rdi
    0x201c95a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x201c95f: mov    esi,0x20
    0x201c964: mov    rdi,rbx
    0x201c967: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x201c96c: mov    edx,DWORD PTR [r14]
    0x201c96f: lea    rsi,[rip+0xde2660]        # 2dfefd6 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xa6>
    0x201c976: xor    eax,eax
    0x201c978: mov    rdi,rbx
    0x201c97b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x201c980: mov    rax,rbx
    0x201c983: add    rsp,0x8
    0x201c987: pop    rbx
    0x201c988: pop    r14
    0x201c98a: ret
    0x201c98b: mov    r14,rax
    0x201c98e: mov    rdi,rbx
    0x201c991: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201c996: mov    rdi,r14
    0x201c999: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201c950";
}
// XP2 pending 0x201ca10
GameCore::AI::Control::Contract * GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType contractType) {
    /* XP2 assembly
    0x201ca10: push   rbp
    0x201ca11: push   r15
    0x201ca13: push   r14
    0x201ca15: push   rbx
    0x201ca16: push   rax
    0x201ca17: mov    ebp,esi
    0x201ca19: mov    r14,rdi
    0x201ca1c: cmp    ebp,0x4
    0x201ca1f: ja     201cb7c
    0x201ca25: mov    eax,ebp
    0x201ca27: lea    rcx,[rip+0xde2546]        # 2dfef74 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x44>
    0x201ca2e: movsxd rax,DWORD PTR [rcx+rax*4]
    0x201ca32: add    rax,rcx
    0x201ca35: jmp    rax
    0x201ca37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x201ca3c: mov    r15d,eax
    0x201ca3f: lea    rdx,[rip+0xde2542]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201ca46: mov    edi,0x230
    0x201ca4b: mov    ecx,0x69
    0x201ca50: mov    r8d,0x33
    0x201ca56: xor    r9d,r9d
    0x201ca59: mov    esi,r15d
    0x201ca5c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x201ca61: mov    rbx,rax
    0x201ca64: mov    rdi,rbx
    0x201ca67: call   1f736c0 <GameCore::AI::Control::UnitRequestContract::UnitRequestContract()@plt>
    0x201ca6c: jmp    201cb4e
    0x201ca71: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x201ca76: mov    r15d,eax
    0x201ca79: lea    rdx,[rip+0xde2508]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201ca80: mov    edi,0x1a0
    0x201ca85: mov    ecx,0x6f
    0x201ca8a: mov    r8d,0x33
    0x201ca90: xor    r9d,r9d
    0x201ca93: mov    esi,r15d
    0x201ca96: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x201ca9b: mov    rbx,rax
    0x201ca9e: mov    rdi,rbx
    0x201caa1: call   1e466a0 <GameCore::AI::Control::CivicResearchContract::CivicResearchContract()@plt>
    0x201caa6: jmp    201cb4e
    0x201caab: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x201cab0: mov    r15d,eax
    0x201cab3: lea    rdx,[rip+0xde24ce]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201caba: mov    edi,0x188
    0x201cabf: mov    ecx,0x72
    0x201cac4: mov    r8d,0x33
    0x201caca: xor    r9d,r9d
    0x201cacd: mov    esi,r15d
    0x201cad0: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x201cad5: mov    rbx,rax
    0x201cad8: mov    rdi,rbx
    0x201cadb: call   1f53370 <GameCore::AI::Control::PurchasePlotContract::PurchasePlotContract()@plt>
    0x201cae0: jmp    201cb4e
    0x201cae2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x201cae7: mov    r15d,eax
    0x201caea: lea    rdx,[rip+0xde2497]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201caf1: mov    edi,0x1a0
    0x201caf6: mov    ecx,0x75
    0x201cafb: mov    r8d,0x33
    0x201cb01: xor    r9d,r9d
    0x201cb04: mov    esi,r15d
    0x201cb07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x201cb0c: mov    rbx,rax
    0x201cb0f: mov    rdi,rbx
    0x201cb12: call   1f7b690 <GameCore::AI::Control::DiplomaticActionContract::DiplomaticActionContract()@plt>
    0x201cb17: jmp    201cb4e
    0x201cb19: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x201cb1e: mov    r15d,eax
    0x201cb21: lea    rdx,[rip+0xde2460]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cb28: mov    edi,0x1b8
    0x201cb2d: mov    ecx,0x6c
    0x201cb32: mov    r8d,0x33
    0x201cb38: xor    r9d,r9d
    0x201cb3b: mov    esi,r15d
    0x201cb3e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x201cb43: mov    rbx,rax
    0x201cb46: mov    rdi,rbx
    0x201cb49: call   1fb5740 <GameCore::AI::Control::TechResearchContract::TechResearchContract()@plt>
    0x201cb4e: test   rbx,rbx
    0x201cb51: je     201cb7c
    0x201cb53: mov    DWORD PTR [rbx+0xa0],ebp
    0x201cb59: mov    eax,DWORD PTR [r14]
    0x201cb5c: lea    ecx,[rax+0x1]
    0x201cb5f: mov    DWORD PTR [r14],ecx
    0x201cb62: mov    DWORD PTR [rsp+0x4],eax
    0x201cb66: mov    rdi,rbx
    0x201cb69: add    rdi,0x108
    0x201cb70: lea    rsi,[rsp+0x4]
    0x201cb75: call   1ee6b00 <FAutoVariable<unsigned int, GameCore::AI::Control::Contract>::operator=(unsigned int&&)@plt>
    0x201cb7a: jmp    201cb7e
    0x201cb7c: xor    ebx,ebx
    0x201cb7e: mov    rax,rbx
    0x201cb81: add    rsp,0x8
    0x201cb85: pop    rbx
    0x201cb86: pop    r14
    0x201cb88: pop    r15
    0x201cb8a: pop    rbp
    0x201cb8b: ret
    0x201cb8c: mov    rbp,rax
    0x201cb8f: lea    rdx,[rip+0xde23f2]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cb96: mov    ecx,0x6c
    0x201cb9b: jmp    201cbdf
    0x201cb9d: mov    rbp,rax
    0x201cba0: lea    rdx,[rip+0xde23e1]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cba7: mov    ecx,0x75
    0x201cbac: jmp    201cbdf
    0x201cbae: mov    rbp,rax
    0x201cbb1: lea    rdx,[rip+0xde23d0]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cbb8: mov    ecx,0x72
    0x201cbbd: jmp    201cbdf
    0x201cbbf: mov    rbp,rax
    0x201cbc2: lea    rdx,[rip+0xde23bf]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cbc9: mov    ecx,0x6f
    0x201cbce: jmp    201cbdf
    0x201cbd0: mov    rbp,rax
    0x201cbd3: lea    rdx,[rip+0xde23ae]        # 2dfef88 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0x58>
    0x201cbda: mov    ecx,0x69
    0x201cbdf: mov    r8d,0x33
    0x201cbe5: xor    r9d,r9d
    0x201cbe8: mov    rdi,rbx
    0x201cbeb: mov    esi,r15d
    0x201cbee: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x201cbf3: mov    rdi,rbp
    0x201cbf6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x201ca10";
}
#endif // XP2 scaffold
