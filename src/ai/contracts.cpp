
#if 0 // XP2 scaffold
// GameCore::AI::Control::CivicResearchContract
// XP2 pending 0x200e760
GameCore::AI::Control::CivicResearchContract::~CivicResearchContract() {
    /* XP2 assembly
    0x200e760: push   rbx
    0x200e761: mov    rbx,rdi
    0x200e764: mov    rax,QWORD PTR [rip+0x1af8fcd]        # 3b07738 <vtable for GameCore::AI::Control::CivicResearchContract+0x102748>
    0x200e76b: add    rax,0x10
    0x200e76f: mov    QWORD PTR [rbx],rax
    0x200e772: lea    rdi,[rbx+0x188]
    0x200e779: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200e77e: lea    rdi,[rbx+0x170]
    0x200e785: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200e78a: mov    rdi,rbx
    0x200e78d: pop    rbx
    0x200e78e: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    throw "TODO: reconstruct 0x200e760";
}
// XP2 pending 0x200e7a0
GameCore::AI::Control::CivicResearchContract::~CivicResearchContract() {
    /* XP2 assembly
    0x200e7a0: push   rbx
    0x200e7a1: mov    rbx,rdi
    0x200e7a4: call   1eb3460 <GameCore::AI::Control::CivicResearchContract::~CivicResearchContract()@plt>
    0x200e7a9: mov    rdi,rbx
    0x200e7ac: pop    rbx
    0x200e7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x200e7a0";
}
// XP2 pending 0x200c9d0
GameCore::AI::Control::CivicResearchContract::CivicResearchContract() {
    /* XP2 assembly
    0x200c9d0: push   r15
    0x200c9d2: push   r14
    0x200c9d4: push   rbx
    0x200c9d5: sub    rsp,0x30
    0x200c9d9: mov    rbx,rdi
    0x200c9dc: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200c9e1: mov    rax,QWORD PTR [rip+0x1afad50]        # 3b07738 <vtable for GameCore::AI::Control::CivicResearchContract+0x102748>
    0x200c9e8: add    rax,0x10
    0x200c9ec: mov    QWORD PTR [rbx],rax
    0x200c9ef: lea    rsi,[rip+0xdf1683]        # 2dfe079 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x549>
    0x200c9f6: lea    rdi,[rsp+0x10]
    0x200c9fb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200ca00: lea    r14,[rbx+0x170]
    0x200ca07: lea    r15,[rbx+0x8]
    0x200ca0b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200ca13: lea    rsi,[rsp+0x10]
    0x200ca18: lea    rcx,[rsp+0xc]
    0x200ca1d: xor    r8d,r8d
    0x200ca20: mov    rdi,r14
    0x200ca23: mov    rdx,r15
    0x200ca26: call   1f3d590 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::CivicTypes&&, bool)@plt>
    0x200ca2b: lea    rdi,[rsp+0x10]
    0x200ca30: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca35: lea    rsi,[rip+0xdf1649]        # 2dfe085 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x555>
    0x200ca3c: lea    rdi,[rsp+0x10]
    0x200ca41: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200ca46: lea    rdi,[rbx+0x188]
    0x200ca4d: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200ca55: lea    rsi,[rsp+0x10]
    0x200ca5a: lea    rcx,[rsp+0xc]
    0x200ca5f: xor    r8d,r8d
    0x200ca62: mov    rdx,r15
    0x200ca65: call   1f3d590 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::CivicTypes&&, bool)@plt>
    0x200ca6a: lea    rdi,[rsp+0x10]
    0x200ca6f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca74: add    rsp,0x30
    0x200ca78: pop    rbx
    0x200ca79: pop    r14
    0x200ca7b: pop    r15
    0x200ca7d: ret
    0x200ca7e: mov    r15,rax
    0x200ca81: lea    rdi,[rsp+0x10]
    0x200ca86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200ca8b: jmp    200ca90
    0x200ca8d: mov    r15,rax
    0x200ca90: mov    rdi,r14
    0x200ca93: call   1f656e0 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::~FAutoVariable()@plt>
    0x200ca98: jmp    200caac
    0x200ca9a: mov    r15,rax
    0x200ca9d: lea    rdi,[rsp+0x10]
    0x200caa2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200caa7: jmp    200caac
    0x200caa9: mov    r15,rax
    0x200caac: mov    rdi,rbx
    0x200caaf: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200cab4: mov    rdi,r15
    0x200cab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200c9d0";
}
// XP2 pending 0x200cac0
GameCore::AI::Control::Handle GameCore::AI::Control::CivicResearchContract::Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner) {
    /* XP2 assembly
    0x200cac0: push   rbp
    0x200cac1: push   r15
    0x200cac3: push   r14
    0x200cac5: push   r13
    0x200cac7: push   r12
    0x200cac9: push   rbx
    0x200caca: sub    rsp,0x18
    0x200cace: mov    r14d,r9d
    0x200cad1: mov    r12d,r8d
    0x200cad4: mov    r15d,ecx
    0x200cad7: mov    rbp,rsi
    0x200cada: mov    r13,rdi
    0x200cadd: mov    DWORD PTR [rsp+0xc],edx
    0x200cae1: cmp    edx,0xffffffff
    0x200cae4: jne    200caf0
    0x200cae6: xor    esi,esi
    0x200cae8: mov    rdi,rbp
    0x200caeb: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200caf0: lea    rdi,[rbp+0x170]
    0x200caf7: lea    rsi,[rsp+0xc]
    0x200cafc: call   1e05150 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> >(FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>&, GameCore::CivicTypes const&)@plt>
    0x200cb01: lea    rbx,[rsp+0x10]
    0x200cb06: mov    rdi,rbx
    0x200cb09: mov    esi,r12d
    0x200cb0c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200cb11: mov    rdi,rbp
    0x200cb14: mov    rsi,rbx
    0x200cb17: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200cb1c: mov    ecx,0xffffffff
    0x200cb21: mov    rdi,r13
    0x200cb24: mov    rsi,rbp
    0x200cb27: mov    edx,r14d
    0x200cb2a: mov    r8d,r15d
    0x200cb2d: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200cb32: mov    rax,r13
    0x200cb35: add    rsp,0x18
    0x200cb39: pop    rbx
    0x200cb3a: pop    r12
    0x200cb3c: pop    r13
    0x200cb3e: pop    r14
    0x200cb40: pop    r15
    0x200cb42: pop    rbp
    0x200cb43: ret
    */
    throw "TODO: reconstruct 0x200cac0";
}
// XP2 pending 0x200cb50
bool GameCore::AI::Control::CivicResearchContract::Execute(GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200cb50: push   rbp
    0x200cb51: push   r14
    0x200cb53: push   rbx
    0x200cb54: sub    rsp,0x10
    0x200cb58: mov    rbx,rsi
    0x200cb5b: mov    rax,rdi
    0x200cb5e: mov    ebp,DWORD PTR [rax+0x180]
    0x200cb64: lea    r14,[rsp+0x8]
    0x200cb69: mov    rdi,r14
    0x200cb6c: mov    rsi,rax
    0x200cb6f: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200cb74: mov    rdi,rbx
    0x200cb77: mov    esi,ebp
    0x200cb79: mov    rdx,r14
    0x200cb7c: call   1f20540 <GameCore::AI::CultureAi::IncreasePriority(GameCore::CivicTypes, FixedPointT<8u>)@plt>
    0x200cb81: mov    al,0x1
    0x200cb83: add    rsp,0x10
    0x200cb87: pop    rbx
    0x200cb88: pop    r14
    0x200cb8a: pop    rbp
    0x200cb8b: ret
    */
    throw "TODO: reconstruct 0x200cb50";
}
// XP2 pending 0x200cb90
bool GameCore::AI::Control::CivicResearchContract::Update(const GameCore::AI::CultureAi & controller) {
    /* XP2 assembly
    0x200cb90: push   rbp
    0x200cb91: push   r14
    0x200cb93: push   rbx
    0x200cb94: sub    rsp,0x10
    0x200cb98: mov    rbx,rdi
    0x200cb9b: mov    rdi,rsi
    0x200cb9e: call   1ee9060 <GameCore::AI::CultureAi::GetCulture() const@plt>
    0x200cba3: mov    rbp,rax
    0x200cba6: lea    rdi,[rbx+0x170]
    0x200cbad: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cbb5: lea    rsi,[rsp+0xc]
    0x200cbba: call   1f7ae30 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator==(GameCore::CivicTypes const&) const@plt>
    0x200cbbf: test   al,al
    0x200cbc1: je     200cbc7
    0x200cbc3: xor    ebp,ebp
    0x200cbc5: jmp    200cc20
    0x200cbc7: mov    esi,DWORD PTR [rbx+0x180]
    0x200cbcd: mov    rdi,rbp
    0x200cbd0: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x200cbd5: test   al,al
    0x200cbd7: je     200cbeb
    0x200cbd9: mov    esi,0x7
    0x200cbde: mov    rdi,rbx
    0x200cbe1: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200cbe6: mov    bpl,0x1
    0x200cbe9: jmp    200cc20
    0x200cbeb: lea    r14,[rbx+0x180]
    0x200cbf2: mov    esi,DWORD PTR [r14]
    0x200cbf5: mov    rdi,rbp
    0x200cbf8: call   1fad5a0 <GameCore::Player::Culture::IsProgressingCivic(GameCore::CivicTypes) const@plt>
    0x200cbfd: mov    bpl,0x1
    0x200cc00: test   al,al
    0x200cc02: je     200cc20
    0x200cc04: lea    rdi,[rbx+0x188]
    0x200cc0b: mov    rsi,r14
    0x200cc0e: call   1e05150 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> >(FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>&, GameCore::CivicTypes const&)@plt>
    0x200cc13: mov    esi,0x5
    0x200cc18: mov    rdi,rbx
    0x200cc1b: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200cc20: mov    eax,ebp
    0x200cc22: add    rsp,0x10
    0x200cc26: pop    rbx
    0x200cc27: pop    r14
    0x200cc29: pop    rbp
    0x200cc2a: ret
    */
    throw "TODO: reconstruct 0x200cb90";
}
// XP2 pending 0x200cc30
bool GameCore::AI::Control::CivicResearchContract::Validate(const GameCore::AI::CultureAi & controller) const {
    /* XP2 assembly
    0x200cc30: push   r14
    0x200cc32: push   rbx
    0x200cc33: push   rax
    0x200cc34: mov    r14,rsi
    0x200cc37: mov    rbx,rdi
    0x200cc3a: lea    rdi,[rbx+0x170]
    0x200cc41: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200cc49: lea    rsi,[rsp+0x4]
    0x200cc4e: call   1fb8340 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator!=(GameCore::CivicTypes const&) const@plt>
    0x200cc53: test   al,al
    0x200cc55: je     200cc71
    0x200cc57: mov    rdi,r14
    0x200cc5a: call   1ee9060 <GameCore::AI::CultureAi::GetCulture() const@plt>
    0x200cc5f: mov    esi,DWORD PTR [rbx+0x180]
    0x200cc65: mov    rdi,rax
    0x200cc68: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x200cc6d: test   al,al
    0x200cc6f: je     200cc75
    0x200cc71: xor    eax,eax
    0x200cc73: jmp    200cc83
    0x200cc75: mov    rdi,rbx
    0x200cc78: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200cc7d: cmp    eax,0x7
    0x200cc80: setne  al
    0x200cc83: add    rsp,0x8
    0x200cc87: pop    rbx
    0x200cc88: pop    r14
    0x200cc8a: ret
    */
    throw "TODO: reconstruct 0x200cc30";
}
// XP2 pending 0x26d16a0
GameCore::CivicTypes GameCore::AI::Control::CivicResearchContract::GetCivic() const {
    /* XP2 assembly
    0x26d16a0: mov    eax,DWORD PTR [rdi+0x180]
    0x26d16a6: ret
    */
    throw "TODO: reconstruct 0x26d16a0";
}
// XP2 pending 0x200cc90
void GameCore::AI::Control::CivicResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cc90: push   r14
    0x200cc92: push   rbx
    0x200cc93: sub    rsp,0x18
    0x200cc97: mov    r14,rsi
    0x200cc9a: mov    rbx,rdi
    0x200cc9d: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cca2: lea    rsi,[rsp+0x14]
    0x200cca7: mov    rdi,r14
    0x200ccaa: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200ccaf: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccb4: mov    rdi,r14
    0x200ccb7: mov    rsi,rax
    0x200ccba: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200ccbf: mov    DWORD PTR [rsp+0x10],eax
    0x200ccc3: lea    rdi,[rbx+0x170]
    0x200ccca: lea    rsi,[rsp+0x10]
    0x200cccf: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccd4: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200ccd9: mov    rdi,r14
    0x200ccdc: mov    rsi,rax
    0x200ccdf: call   1eff870 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cce4: mov    DWORD PTR [rsp+0xc],eax
    0x200cce8: add    rbx,0x188
    0x200ccef: lea    rsi,[rsp+0xc]
    0x200ccf4: mov    rdi,rbx
    0x200ccf7: call   1fb3e90 <FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>::operator=(GameCore::CivicTypes&&)@plt>
    0x200ccfc: add    rsp,0x18
    0x200cd00: pop    rbx
    0x200cd01: pop    r14
    0x200cd03: ret
    */
    throw "TODO: reconstruct 0x200cc90";
}
// XP2 pending 0x200cd10
void GameCore::AI::Control::CivicResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cd10: push   rbp
    0x200cd11: push   r14
    0x200cd13: push   rbx
    0x200cd14: sub    rsp,0x10
    0x200cd18: mov    rbx,rsi
    0x200cd1b: mov    r14,rdi
    0x200cd1e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cd23: mov    DWORD PTR [rsp+0xc],0x1
    0x200cd2b: lea    rsi,[rsp+0xc]
    0x200cd30: mov    rdi,rbx
    0x200cd33: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cd38: mov    ebp,DWORD PTR [r14+0x180]
    0x200cd3f: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd44: mov    rdi,rbx
    0x200cd47: mov    esi,ebp
    0x200cd49: mov    rdx,rax
    0x200cd4c: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd51: mov    ebp,DWORD PTR [r14+0x198]
    0x200cd58: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x200cd5d: mov    rdi,rbx
    0x200cd60: mov    esi,ebp
    0x200cd62: mov    rdx,rax
    0x200cd65: call   1eff2d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> const&)@plt>
    0x200cd6a: add    rsp,0x10
    0x200cd6e: pop    rbx
    0x200cd6f: pop    r14
    0x200cd71: pop    rbp
    0x200cd72: ret
    */
    throw "TODO: reconstruct 0x200cd10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::DiplomaticActionContract
// XP2 pending 0x200e810
GameCore::AI::Control::DiplomaticActionContract::~DiplomaticActionContract() {
    /* XP2 assembly
    0x200e810: push   rbx
    0x200e811: mov    rbx,rdi
    0x200e814: mov    rax,QWORD PTR [rip+0x1b0d6ad]        # 3b1bec8 <vtable for GameCore::AI::Control::DiplomaticActionContract+0x116d28>
    0x200e81b: add    rax,0x10
    0x200e81f: mov    QWORD PTR [rbx],rax
    0x200e822: lea    rdi,[rbx+0x188]
    0x200e829: call   1e41310 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200e82e: lea    rdi,[rbx+0x170]
    0x200e835: call   1fb80d0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200e83a: mov    rdi,rbx
    0x200e83d: pop    rbx
    0x200e83e: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    throw "TODO: reconstruct 0x200e810";
}
// XP2 pending 0x200e850
GameCore::AI::Control::DiplomaticActionContract::~DiplomaticActionContract() {
    /* XP2 assembly
    0x200e850: push   rbx
    0x200e851: mov    rbx,rdi
    0x200e854: call   1fb3100 <GameCore::AI::Control::DiplomaticActionContract::~DiplomaticActionContract()@plt>
    0x200e859: mov    rdi,rbx
    0x200e85c: pop    rbx
    0x200e85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x200e850";
}
// XP2 pending 0x200cf40
GameCore::AI::Control::DiplomaticActionContract::DiplomaticActionContract() {
    /* XP2 assembly
    0x200cf40: push   r15
    0x200cf42: push   r14
    0x200cf44: push   rbx
    0x200cf45: sub    rsp,0x30
    0x200cf49: mov    rbx,rdi
    0x200cf4c: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200cf51: mov    rax,QWORD PTR [rip+0x1b0ef70]        # 3b1bec8 <vtable for GameCore::AI::Control::DiplomaticActionContract+0x116d28>
    0x200cf58: add    rax,0x10
    0x200cf5c: mov    QWORD PTR [rbx],rax
    0x200cf5f: lea    rsi,[rip+0xdf113a]        # 2dfe0a0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x570>
    0x200cf66: lea    rdi,[rsp+0x10]
    0x200cf6b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cf70: lea    r14,[rbx+0x170]
    0x200cf77: lea    r15,[rbx+0x8]
    0x200cf7b: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cf83: lea    rsi,[rsp+0x10]
    0x200cf88: lea    rcx,[rsp+0xc]
    0x200cf8d: xor    r8d,r8d
    0x200cf90: mov    rdi,r14
    0x200cf93: mov    rdx,r15
    0x200cf96: call   1e396b0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlayerTypes&&, bool)@plt>
    0x200cf9b: lea    rdi,[rsp+0x10]
    0x200cfa0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cfa5: lea    rsi,[rip+0xdf10fc]        # 2dfe0a8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x578>
    0x200cfac: lea    rdi,[rsp+0x10]
    0x200cfb1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cfb6: lea    rdi,[rbx+0x188]
    0x200cfbd: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200cfc5: lea    rsi,[rsp+0x10]
    0x200cfca: lea    rcx,[rsp+0xc]
    0x200cfcf: xor    r8d,r8d
    0x200cfd2: mov    rdx,r15
    0x200cfd5: call   1f400c0 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::DiplomaticActions&&, bool)@plt>
    0x200cfda: lea    rdi,[rsp+0x10]
    0x200cfdf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cfe4: add    rsp,0x30
    0x200cfe8: pop    rbx
    0x200cfe9: pop    r14
    0x200cfeb: pop    r15
    0x200cfed: ret
    0x200cfee: mov    r15,rax
    0x200cff1: lea    rdi,[rsp+0x10]
    0x200cff6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cffb: jmp    200d000
    0x200cffd: mov    r15,rax
    0x200d000: mov    rdi,r14
    0x200d003: call   1fb80d0 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::~FAutoVariable()@plt>
    0x200d008: jmp    200d01c
    0x200d00a: mov    r15,rax
    0x200d00d: lea    rdi,[rsp+0x10]
    0x200d012: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200d017: jmp    200d01c
    0x200d019: mov    r15,rax
    0x200d01c: mov    rdi,rbx
    0x200d01f: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200d024: mov    rdi,r15
    0x200d027: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200cf40";
}
// XP2 pending 0x200d030
GameCore::AI::Control::Handle GameCore::AI::Control::DiplomaticActionContract::Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority) {
    /* XP2 assembly
    0x200d030: push   rbp
    0x200d031: push   r15
    0x200d033: push   r14
    0x200d035: push   r12
    0x200d037: push   rbx
    0x200d038: sub    rsp,0x10
    0x200d03c: mov    r14d,r9d
    0x200d03f: mov    r15d,edx
    0x200d042: mov    rbx,rsi
    0x200d045: mov    rbp,rdi
    0x200d048: mov    DWORD PTR [rsp+0xc],ecx
    0x200d04c: mov    r12d,DWORD PTR [rsp+0x40]
    0x200d051: mov    DWORD PTR [rsp+0x8],r8d
    0x200d056: lea    rdi,[rbx+0x170]
    0x200d05d: lea    rsi,[rsp+0xc]
    0x200d062: call   1ef7d40 <void CopyAssignment<GameCore::PlayerTypes, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> >(FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&, GameCore::PlayerTypes const&)@plt>
    0x200d067: lea    rdi,[rbx+0x188]
    0x200d06e: lea    rsi,[rsp+0x8]
    0x200d073: call   1eb25f0 <void CopyAssignment<GameCore::AI::DiplomaticActions, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> >(FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&, GameCore::AI::DiplomaticActions const&)@plt>
    0x200d078: mov    rdi,rbp
    0x200d07b: mov    rsi,rbx
    0x200d07e: mov    edx,r15d
    0x200d081: mov    ecx,r14d
    0x200d084: mov    r8d,r12d
    0x200d087: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200d08c: mov    rax,rbp
    0x200d08f: add    rsp,0x10
    0x200d093: pop    rbx
    0x200d094: pop    r12
    0x200d096: pop    r14
    0x200d098: pop    r15
    0x200d09a: pop    rbp
    0x200d09b: ret
    */
    throw "TODO: reconstruct 0x200d030";
}
// XP2 pending 0x200d0a0
bool GameCore::AI::Control::DiplomaticActionContract::Execute(GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200d0a0: push   rbp
    0x200d0a1: push   r15
    0x200d0a3: push   r14
    0x200d0a5: push   rbx
    0x200d0a6: push   rax
    0x200d0a7: mov    r14,rsi
    0x200d0aa: mov    rax,rdi
    0x200d0ad: mov    ebp,DWORD PTR [rax+0x180]
    0x200d0b3: mov    ebx,DWORD PTR [rax+0x198]
    0x200d0b9: mov    r15,rsp
    0x200d0bc: mov    rdi,r15
    0x200d0bf: mov    rsi,rax
    0x200d0c2: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200d0c7: mov    rdi,r14
    0x200d0ca: mov    esi,ebx
    0x200d0cc: mov    edx,ebp
    0x200d0ce: mov    rcx,r15
    0x200d0d1: call   1ecbfb0 <GameCore::AI::Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x200d0d6: mov    al,0x1
    0x200d0d8: add    rsp,0x8
    0x200d0dc: pop    rbx
    0x200d0dd: pop    r14
    0x200d0df: pop    r15
    0x200d0e1: pop    rbp
    0x200d0e2: ret
    */
    throw "TODO: reconstruct 0x200d0a0";
}
// XP2 pending 0x200d0f0
bool GameCore::AI::Control::DiplomaticActionContract::Update(const GameCore::AI::Diplomatic & controller) {
    /* XP2 assembly
    0x200d0f0: push   rbp
    0x200d0f1: push   r15
    0x200d0f3: push   r14
    0x200d0f5: push   rbx
    0x200d0f6: sub    rsp,0x18
    0x200d0fa: mov    r14,rsi
    0x200d0fd: mov    rbx,rdi
    0x200d100: lea    rdi,[rbx+0x170]
    0x200d107: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x200d10f: lea    rsi,[rsp+0x14]
    0x200d114: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d119: test   al,al
    0x200d11b: je     200d124
    0x200d11d: xor    ebp,ebp
    0x200d11f: jmp    200d237
    0x200d124: mov    rdi,r14
    0x200d127: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x200d12c: mov    edi,eax
    0x200d12e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200d133: mov    r15,rax
    0x200d136: lea    rbp,[rbx+0x188]
    0x200d13d: mov    rsi,QWORD PTR [rip+0x1b047d4]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x200d144: mov    rdi,rbp
    0x200d147: call   1f5d180 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::AI::DiplomaticActions const&) const@plt>
    0x200d14c: test   al,al
    0x200d14e: je     200d194
    0x200d150: mov    rdi,r15
    0x200d153: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d158: mov    esi,DWORD PTR [rbx+0x180]
    0x200d15e: mov    rdi,rax
    0x200d161: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x200d166: test   al,al
    0x200d168: jne    200d184
    0x200d16a: mov    rdi,r15
    0x200d16d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d172: mov    esi,DWORD PTR [rbx+0x180]
    0x200d178: mov    rdi,rax
    0x200d17b: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x200d180: test   al,al
    0x200d182: je     200d1d2
    0x200d184: mov    rdi,rbx
    0x200d187: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200d18c: mov    bpl,0x1
    0x200d18f: jmp    200d237
    0x200d194: mov    rsi,QWORD PTR [rip+0x1aff145]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x200d19b: mov    rdi,rbp
    0x200d19e: call   1f5d180 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::AI::DiplomaticActions const&) const@plt>
    0x200d1a3: mov    bpl,0x1
    0x200d1a6: test   al,al
    0x200d1a8: je     200d237
    0x200d1ae: mov    rdi,r15
    0x200d1b1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d1b6: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1bc: mov    rdi,rax
    0x200d1bf: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x200d1c4: test   al,al
    0x200d1c6: je     200d1ea
    0x200d1c8: mov    rdi,rbx
    0x200d1cb: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200d1d0: jmp    200d237
    0x200d1d2: mov    rax,QWORD PTR [r14]
    0x200d1d5: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1db: mov    rdi,r14
    0x200d1de: call   QWORD PTR [rax+0x38]
    0x200d1e1: mov    bpl,0x1
    0x200d1e4: test   al,al
    0x200d1e6: jne    200d22f
    0x200d1e8: jmp    200d237
    0x200d1ea: mov    rdi,r15
    0x200d1ed: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x200d1f2: mov    esi,DWORD PTR [rbx+0x180]
    0x200d1f8: mov    QWORD PTR [rsp],0x0
    0x200d200: mov    edx,0x4396d725
    0x200d205: xor    ecx,ecx
    0x200d207: xor    r8d,r8d
    0x200d20a: mov    r9d,0xffffffff
    0x200d210: mov    rdi,rax
    0x200d213: call   1eabcc0 <GameCore::Player::Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, int, Data::TypedVariantMap*) const@plt>
    0x200d218: test   al,al
    0x200d21a: je     200d22f
    0x200d21c: mov    rax,QWORD PTR [r14]
    0x200d21f: mov    esi,DWORD PTR [rbx+0x180]
    0x200d225: mov    rdi,r14
    0x200d228: call   QWORD PTR [rax+0x38]
    0x200d22b: test   al,al
    0x200d22d: je     200d237
    0x200d22f: mov    rdi,rbx
    0x200d232: call   1e22d20 <GameCore::AI::Control::Contract::FailContract()@plt>
    0x200d237: mov    eax,ebp
    0x200d239: add    rsp,0x18
    0x200d23d: pop    rbx
    0x200d23e: pop    r14
    0x200d240: pop    r15
    0x200d242: pop    rbp
    0x200d243: ret
    */
    throw "TODO: reconstruct 0x200d0f0";
}
// XP2 pending 0x200d250
bool GameCore::AI::Control::DiplomaticActionContract::Validate(const GameCore::AI::Diplomatic & controller) const {
    /* XP2 assembly
    0x200d250: push   rbx
    0x200d251: sub    rsp,0x10
    0x200d255: lea    rbx,[rdi+0x170]
    0x200d25c: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x200d261: mov    DWORD PTR [rsp+0xc],eax
    0x200d265: lea    rsi,[rsp+0xc]
    0x200d26a: mov    rdi,rbx
    0x200d26d: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d272: test   al,al
    0x200d274: jne    200d293
    0x200d276: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200d27e: lea    rsi,[rsp+0x8]
    0x200d283: mov    rdi,rbx
    0x200d286: call   1e24640 <FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>::operator==(GameCore::PlayerTypes const&) const@plt>
    0x200d28b: mov    ecx,eax
    0x200d28d: mov    al,0x1
    0x200d28f: test   cl,cl
    0x200d291: je     200d295
    0x200d293: xor    eax,eax
    0x200d295: add    rsp,0x10
    0x200d299: pop    rbx
    0x200d29a: ret
    */
    throw "TODO: reconstruct 0x200d250";
}
// XP2 pending 0x200d2a0
void GameCore::AI::Control::DiplomaticActionContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200d2a0: push   r14
    0x200d2a2: push   rbx
    0x200d2a3: sub    rsp,0x18
    0x200d2a7: mov    r14,rsi
    0x200d2aa: mov    rbx,rdi
    0x200d2ad: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200d2b2: lea    rsi,[rsp+0x8]
    0x200d2b7: mov    rdi,r14
    0x200d2ba: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200d2bf: lea    rsi,[rbx+0x170]
    0x200d2c6: mov    rdi,r14
    0x200d2c9: call   1fb1750 <Serialization::IStream& operator>><GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>&)@plt>
    0x200d2ce: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x200d2d3: mov    edx,DWORD PTR [rsp+0x8]
    0x200d2d7: mov    DWORD PTR [rsp+0x10],0x2
    0x200d2df: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200d2e7: lea    rcx,[rsp+0x10]
    0x200d2ec: lea    r8,[rsp+0xc]
    0x200d2f1: mov    rdi,r14
    0x200d2f4: mov    rsi,rax
    0x200d2f7: call   1e9f410 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&, int, int&&, int&&)@plt>
    0x200d2fc: mov    DWORD PTR [rsp+0x14],eax
    0x200d300: add    rbx,0x188
    0x200d307: lea    rsi,[rsp+0x14]
    0x200d30c: mov    rdi,rbx
    0x200d30f: call   1e4d4e0 <FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>::operator=(GameCore::AI::DiplomaticActions&&)@plt>
    0x200d314: cmp    DWORD PTR [rsp+0x8],0x1
    0x200d319: ja     200d326
    0x200d31b: mov    rdi,r14
    0x200d31e: mov    rsi,rbx
    0x200d321: call   1e7bdb0 <Serialization::IStream& operator>><GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>(Serialization::IStream&, FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract>&)@plt>
    0x200d326: add    rsp,0x18
    0x200d32a: pop    rbx
    0x200d32b: pop    r14
    0x200d32d: ret
    */
    throw "TODO: reconstruct 0x200d2a0";
}
// XP2 pending 0x200d330
void GameCore::AI::Control::DiplomaticActionContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200d330: push   rbp
    0x200d331: push   r14
    0x200d333: push   rbx
    0x200d334: sub    rsp,0x10
    0x200d338: mov    rbx,rsi
    0x200d33b: mov    r14,rdi
    0x200d33e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200d343: mov    DWORD PTR [rsp+0xc],0x2
    0x200d34b: lea    rsi,[rsp+0xc]
    0x200d350: mov    rdi,rbx
    0x200d353: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200d358: lea    rsi,[r14+0x170]
    0x200d35f: mov    rdi,rbx
    0x200d362: call   1f35540 <Serialization::OStream& operator<< <GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>(Serialization::OStream&, FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> const&)@plt>
    0x200d367: mov    ebp,DWORD PTR [r14+0x198]
    0x200d36e: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x200d373: mov    rdi,rbx
    0x200d376: mov    esi,ebp
    0x200d378: mov    rdx,rax
    0x200d37b: call   1e25d30 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> const&)@plt>
    0x200d380: add    rsp,0x10
    0x200d384: pop    rbx
    0x200d385: pop    r14
    0x200d387: pop    rbp
    0x200d388: ret
    */
    throw "TODO: reconstruct 0x200d330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::PurchasePlotContract
// XP2 pending 0x200e7c0
GameCore::AI::Control::PurchasePlotContract::~PurchasePlotContract() {
    /* XP2 assembly
    0x200e7c0: push   rbx
    0x200e7c1: mov    rbx,rdi
    0x200e7c4: mov    rax,QWORD PTR [rip+0x1b04255]        # 3b12a20 <vtable for GameCore::AI::Control::PurchasePlotContract+0x10d958>
    0x200e7cb: add    rax,0x10
    0x200e7cf: mov    QWORD PTR [rbx],rax
    0x200e7d2: lea    rdi,[rbx+0x170]
    0x200e7d9: call   1e08cf0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>::~FAutoVariable()@plt>
    0x200e7de: mov    rdi,rbx
    0x200e7e1: pop    rbx
    0x200e7e2: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    throw "TODO: reconstruct 0x200e7c0";
}
// XP2 pending 0x200e7f0
GameCore::AI::Control::PurchasePlotContract::~PurchasePlotContract() {
    /* XP2 assembly
    0x200e7f0: push   rbx
    0x200e7f1: mov    rbx,rdi
    0x200e7f4: call   1f0c2b0 <GameCore::AI::Control::PurchasePlotContract::~PurchasePlotContract()@plt>
    0x200e7f9: mov    rdi,rbx
    0x200e7fc: pop    rbx
    0x200e7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x200e7f0";
}
// XP2 pending 0x200cd80
GameCore::AI::Control::PurchasePlotContract::PurchasePlotContract() {
    /* XP2 assembly
    0x200cd80: push   r14
    0x200cd82: push   rbx
    0x200cd83: sub    rsp,0x28
    0x200cd87: mov    rbx,rdi
    0x200cd8a: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200cd8f: mov    rax,QWORD PTR [rip+0x1b05c8a]        # 3b12a20 <vtable for GameCore::AI::Control::PurchasePlotContract+0x10d958>
    0x200cd96: add    rax,0x10
    0x200cd9a: mov    QWORD PTR [rbx],rax
    0x200cd9d: lea    rsi,[rip+0xdf12ed]        # 2dfe091 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x561>
    0x200cda4: lea    rdi,[rsp+0x8]
    0x200cda9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200cdae: lea    rdi,[rbx+0x170]
    0x200cdb5: lea    rdx,[rbx+0x8]
    0x200cdb9: lea    rsi,[rsp+0x8]
    0x200cdbe: call   1f51480 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x200cdc3: lea    rdi,[rsp+0x8]
    0x200cdc8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cdcd: add    rsp,0x28
    0x200cdd1: pop    rbx
    0x200cdd2: pop    r14
    0x200cdd4: ret
    0x200cdd5: mov    r14,rax
    0x200cdd8: lea    rdi,[rsp+0x8]
    0x200cddd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200cde2: jmp    200cde7
    0x200cde4: mov    r14,rax
    0x200cde7: mov    rdi,rbx
    0x200cdea: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200cdef: mov    rdi,r14
    0x200cdf2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200cd80";
}
// XP2 pending 0x200ce00
GameCore::AI::Control::Handle GameCore::AI::Control::PurchasePlotContract::Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority) {
    /* XP2 assembly
    0x200ce00: push   rbp
    0x200ce01: push   r15
    0x200ce03: push   r14
    0x200ce05: push   r12
    0x200ce07: push   rbx
    0x200ce08: mov    r14d,r9d
    0x200ce0b: mov    r15d,r8d
    0x200ce0e: mov    r12d,ecx
    0x200ce11: mov    rbp,rsi
    0x200ce14: mov    rbx,rdi
    0x200ce17: lea    rdi,[rbp+0x170]
    0x200ce1e: mov    rsi,rdx
    0x200ce21: call   1ec4810 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&, GameCore::PlotCoord const&)@plt>
    0x200ce26: mov    rdi,rbx
    0x200ce29: mov    rsi,rbp
    0x200ce2c: mov    edx,r12d
    0x200ce2f: mov    ecx,r15d
    0x200ce32: mov    r8d,r14d
    0x200ce35: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200ce3a: mov    rax,rbx
    0x200ce3d: pop    rbx
    0x200ce3e: pop    r12
    0x200ce40: pop    r14
    0x200ce42: pop    r15
    0x200ce44: pop    rbp
    0x200ce45: ret
    */
    throw "TODO: reconstruct 0x200ce00";
}
// XP2 pending 0x200ce50
bool GameCore::AI::Control::PurchasePlotContract::Execute(GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200ce50: lea    rax,[rdi+0x180]
    0x200ce57: mov    rdi,rsi
    0x200ce5a: mov    rsi,rax
    0x200ce5d: jmp    1f75930 <GameCore::AI::Economic::TryPurchasePlot(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x200ce50";
}
// XP2 pending 0x200ce70
bool GameCore::AI::Control::PurchasePlotContract::Update(const GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200ce70: push   rbx
    0x200ce71: mov    rbx,rdi
    0x200ce74: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200ce79: mov    rcx,QWORD PTR [rax]
    0x200ce7c: lea    rsi,[rbx+0x180]
    0x200ce83: mov    rdi,rax
    0x200ce86: call   QWORD PTR [rcx+0x78]
    0x200ce89: mov    rdi,rax
    0x200ce8c: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x200ce91: cmp    eax,0xffffffff
    0x200ce94: sete   al
    0x200ce97: pop    rbx
    0x200ce98: ret
    */
    throw "TODO: reconstruct 0x200ce70";
}
// XP2 pending 0x200cea0
bool GameCore::AI::Control::PurchasePlotContract::Validate(const GameCore::AI::Economic & controller) const {
    /* XP2 assembly
    0x200cea0: lea    rax,[rdi+0x180]
    0x200cea7: mov    rdi,rsi
    0x200ceaa: mov    rsi,rax
    0x200cead: jmp    1f9e8e0 <GameCore::AI::Economic::CanPurchasePlot(GameCore::PlotCoord const&) const@plt>
    */
    throw "TODO: reconstruct 0x200cea0";
}
// XP2 pending 0x200cec0
void GameCore::AI::Control::PurchasePlotContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200cec0: push   r14
    0x200cec2: push   rbx
    0x200cec3: push   rax
    0x200cec4: mov    rbx,rsi
    0x200cec7: mov    r14,rdi
    0x200ceca: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200cecf: lea    rsi,[rsp+0x4]
    0x200ced4: mov    rdi,rbx
    0x200ced7: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200cedc: lea    rsi,[r14+0x170]
    0x200cee3: mov    rdi,rbx
    0x200cee6: call   1e4f020 <Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>&)@plt>
    0x200ceeb: add    rsp,0x8
    0x200ceef: pop    rbx
    0x200cef0: pop    r14
    0x200cef2: ret
    */
    throw "TODO: reconstruct 0x200cec0";
}
// XP2 pending 0x200cf00
void GameCore::AI::Control::PurchasePlotContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200cf00: push   r14
    0x200cf02: push   rbx
    0x200cf03: push   rax
    0x200cf04: mov    rbx,rsi
    0x200cf07: mov    r14,rdi
    0x200cf0a: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200cf0f: mov    DWORD PTR [rsp+0x4],0x1
    0x200cf17: lea    rsi,[rsp+0x4]
    0x200cf1c: mov    rdi,rbx
    0x200cf1f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200cf24: lea    rsi,[r14+0x170]
    0x200cf2b: mov    rdi,rbx
    0x200cf2e: call   1f50d50 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> const&)@plt>
    0x200cf33: add    rsp,0x8
    0x200cf37: pop    rbx
    0x200cf38: pop    r14
    0x200cf3a: ret
    */
    throw "TODO: reconstruct 0x200cf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::TechResearchContract
// XP2 pending 0x200e660
GameCore::AI::Control::TechResearchContract::~TechResearchContract() {
    /* XP2 assembly
    0x200e660: push   rbx
    0x200e661: mov    rbx,rdi
    0x200e664: mov    rax,QWORD PTR [rip+0x1b135fd]        # 3b21c68 <vtable for GameCore::AI::Control::TechResearchContract+0x11cd50>
    0x200e66b: add    rax,0x10
    0x200e66f: mov    QWORD PTR [rbx],rax
    0x200e672: lea    rdi,[rbx+0x1a0]
    0x200e679: call   1e99f10 <FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e67e: lea    rdi,[rbx+0x188]
    0x200e685: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e68a: lea    rdi,[rbx+0x170]
    0x200e691: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200e696: mov    rdi,rbx
    0x200e699: pop    rbx
    0x200e69a: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    */
    throw "TODO: reconstruct 0x200e660";
}
// XP2 pending 0x200e6a0
GameCore::AI::Control::TechResearchContract::~TechResearchContract() {
    /* XP2 assembly
    0x200e6a0: push   rbx
    0x200e6a1: mov    rbx,rdi
    0x200e6a4: call   1ee9f40 <GameCore::AI::Control::TechResearchContract::~TechResearchContract()@plt>
    0x200e6a9: mov    rdi,rbx
    0x200e6ac: pop    rbx
    0x200e6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x200e6a0";
}
// XP2 pending 0x200c310
GameCore::AI::Control::TechResearchContract::TechResearchContract() {
    /* XP2 assembly
    0x200c310: push   r15
    0x200c312: push   r14
    0x200c314: push   r12
    0x200c316: push   rbx
    0x200c317: sub    rsp,0x28
    0x200c31b: mov    r15,rdi
    0x200c31e: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x200c323: mov    rax,QWORD PTR [rip+0x1b1593e]        # 3b21c68 <vtable for GameCore::AI::Control::TechResearchContract+0x11cd50>
    0x200c32a: add    rax,0x10
    0x200c32e: mov    QWORD PTR [r15],rax
    0x200c331: lea    rsi,[rip+0xdf1cf6]        # 2dfe02e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4fe>
    0x200c338: lea    rdi,[rsp+0x8]
    0x200c33d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c342: lea    r14,[r15+0x170]
    0x200c349: lea    rbx,[r15+0x8]
    0x200c34d: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c355: lea    rsi,[rsp+0x8]
    0x200c35a: lea    rcx,[rsp+0x4]
    0x200c35f: xor    r8d,r8d
    0x200c362: mov    rdi,r14
    0x200c365: mov    rdx,rbx
    0x200c368: call   1f5cd00 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x200c36d: lea    rdi,[rsp+0x8]
    0x200c372: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c377: lea    rsi,[rip+0xdf1cbb]        # 2dfe039 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x509>
    0x200c37e: lea    rdi,[rsp+0x8]
    0x200c383: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c388: lea    r12,[r15+0x188]
    0x200c38f: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c397: lea    rsi,[rsp+0x8]
    0x200c39c: lea    rcx,[rsp+0x4]
    0x200c3a1: xor    r8d,r8d
    0x200c3a4: mov    rdi,r12
    0x200c3a7: mov    rdx,rbx
    0x200c3aa: call   1f5cd00 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::TechTypes&&, bool)@plt>
    0x200c3af: lea    rdi,[rsp+0x8]
    0x200c3b4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c3b9: lea    rsi,[rip+0xdf1c84]        # 2dfe044 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x514>
    0x200c3c0: lea    rdi,[rsp+0x8]
    0x200c3c5: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200c3ca: lea    rdi,[r15+0x1a0]
    0x200c3d1: lea    rcx,[rip+0xdf1ce8]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200c3d8: lea    rsi,[rsp+0x8]
    0x200c3dd: xor    r8d,r8d
    0x200c3e0: mov    rdx,rbx
    0x200c3e3: call   1f4bf50 <FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x200c3e8: lea    rdi,[rsp+0x8]
    0x200c3ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c3f2: add    rsp,0x28
    0x200c3f6: pop    rbx
    0x200c3f7: pop    r12
    0x200c3f9: pop    r14
    0x200c3fb: pop    r15
    0x200c3fd: ret
    0x200c3fe: mov    rbx,rax
    0x200c401: lea    rdi,[rsp+0x8]
    0x200c406: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c40b: jmp    200c410
    0x200c40d: mov    rbx,rax
    0x200c410: mov    rdi,r12
    0x200c413: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200c418: jmp    200c42c
    0x200c41a: mov    rbx,rax
    0x200c41d: lea    rdi,[rsp+0x8]
    0x200c422: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c427: jmp    200c42c
    0x200c429: mov    rbx,rax
    0x200c42c: mov    rdi,r14
    0x200c42f: call   1ea0e40 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::~FAutoVariable()@plt>
    0x200c434: jmp    200c448
    0x200c436: mov    rbx,rax
    0x200c439: lea    rdi,[rsp+0x8]
    0x200c43e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x200c443: jmp    200c448
    0x200c445: mov    rbx,rax
    0x200c448: mov    rdi,r15
    0x200c44b: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x200c450: mov    rdi,rbx
    0x200c453: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200c310";
}
// XP2 pending 0x200c460
GameCore::AI::Control::Handle GameCore::AI::Control::TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    /* XP2 assembly
    0x200c460: push   rbp
    0x200c461: push   r15
    0x200c463: push   r14
    0x200c465: push   r13
    0x200c467: push   r12
    0x200c469: push   rbx
    0x200c46a: sub    rsp,0x18
    0x200c46e: mov    r14d,r9d
    0x200c471: mov    r12d,r8d
    0x200c474: mov    r15d,ecx
    0x200c477: mov    rbx,rsi
    0x200c47a: mov    rbp,rdi
    0x200c47d: mov    DWORD PTR [rsp+0xc],edx
    0x200c481: lea    rdi,[rbx+0x170]
    0x200c488: lea    rsi,[rsp+0xc]
    0x200c48d: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c492: lea    r13,[rsp+0x10]
    0x200c497: mov    rdi,r13
    0x200c49a: mov    esi,r12d
    0x200c49d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200c4a2: mov    rdi,rbx
    0x200c4a5: mov    rsi,r13
    0x200c4a8: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200c4ad: mov    ecx,0xffffffff
    0x200c4b2: mov    rdi,rbp
    0x200c4b5: mov    rsi,rbx
    0x200c4b8: mov    edx,r14d
    0x200c4bb: mov    r8d,r15d
    0x200c4be: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200c4c3: mov    rax,rbp
    0x200c4c6: add    rsp,0x18
    0x200c4ca: pop    rbx
    0x200c4cb: pop    r12
    0x200c4cd: pop    r13
    0x200c4cf: pop    r14
    0x200c4d1: pop    r15
    0x200c4d3: pop    rbp
    0x200c4d4: ret
    */
    throw "TODO: reconstruct 0x200c460";
}
// XP2 pending 0x200c4e0
bool GameCore::AI::Control::TechResearchContract::Execute(GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200c4e0: push   rbp
    0x200c4e1: push   r14
    0x200c4e3: push   rbx
    0x200c4e4: sub    rsp,0x10
    0x200c4e8: mov    rbx,rsi
    0x200c4eb: mov    rax,rdi
    0x200c4ee: mov    ebp,DWORD PTR [rax+0x180]
    0x200c4f4: lea    r14,[rsp+0x8]
    0x200c4f9: mov    rdi,r14
    0x200c4fc: mov    rsi,rax
    0x200c4ff: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c504: mov    rdi,rbx
    0x200c507: mov    esi,ebp
    0x200c509: mov    rdx,r14
    0x200c50c: call   1f2a950 <GameCore::AI::Research::IncreasePriority(GameCore::TechTypes, FixedPointT<8u>)@plt>
    0x200c511: mov    al,0x1
    0x200c513: add    rsp,0x10
    0x200c517: pop    rbx
    0x200c518: pop    r14
    0x200c51a: pop    rbp
    0x200c51b: ret
    */
    throw "TODO: reconstruct 0x200c4e0";
}
// XP2 pending 0x200c520
bool GameCore::AI::Control::TechResearchContract::Update(const GameCore::AI::Research & controller) {
    /* XP2 assembly
    0x200c520: push   rbp
    0x200c521: push   r15
    0x200c523: push   r14
    0x200c525: push   r13
    0x200c527: push   r12
    0x200c529: push   rbx
    0x200c52a: sub    rsp,0x28
    0x200c52e: mov    rbp,rsi
    0x200c531: mov    rbx,rdi
    0x200c534: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x200c539: mov    edi,eax
    0x200c53b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200c540: mov    rdi,rax
    0x200c543: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x200c548: mov    r12,rax
    0x200c54b: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x200c550: mov    r14,rax
    0x200c553: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c558: lea    rdi,[rbx+0x170]
    0x200c55f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c567: lea    rsi,[rsp+0x8]
    0x200c56c: call   1e0f930 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator==(GameCore::TechTypes const&) const@plt>
    0x200c571: test   al,al
    0x200c573: je     200c581
    0x200c575: mov    rdi,rbx
    0x200c578: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x200c57d: xor    eax,eax
    0x200c57f: jmp    200c5ec
    0x200c581: mov    rdi,rbx
    0x200c584: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c589: cmp    eax,0x5
    0x200c58c: jne    200c59e
    0x200c58e: mov    rdi,rbp
    0x200c591: call   1ea8a20 <GameCore::AI::Research::GetCurrentResearch() const@plt>
    0x200c596: cmp    eax,DWORD PTR [rbx+0x198]
    0x200c59c: jne    200c575
    0x200c59e: mov    esi,DWORD PTR [rbx+0x180]
    0x200c5a4: mov    rdi,r12
    0x200c5a7: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x200c5ac: test   al,al
    0x200c5ae: je     200c5b7
    0x200c5b0: mov    esi,0x7
    0x200c5b5: jmp    200c5e2
    0x200c5b7: lea    r13,[rbx+0x180]
    0x200c5be: mov    rdi,r12
    0x200c5c1: call   1fb9360 <GameCore::Player::Techs::GetResearchingTech() const@plt>
    0x200c5c6: mov    esi,DWORD PTR [r13+0x0]
    0x200c5ca: cmp    eax,esi
    0x200c5cc: jne    200c5fb
    0x200c5ce: lea    rdi,[rbx+0x188]
    0x200c5d5: mov    rsi,r13
    0x200c5d8: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c5dd: mov    esi,0x5
    0x200c5e2: mov    rdi,rbx
    0x200c5e5: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200c5ea: mov    al,0x1
    0x200c5ec: add    rsp,0x28
    0x200c5f0: pop    rbx
    0x200c5f1: pop    r12
    0x200c5f3: pop    r13
    0x200c5f5: pop    r14
    0x200c5f7: pop    r15
    0x200c5f9: pop    rbp
    0x200c5fa: ret
    0x200c5fb: mov    rdi,r12
    0x200c5fe: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x200c603: lea    rbp,[rbx+0x188]
    0x200c60a: test   al,al
    0x200c60c: je     200c61b
    0x200c60e: mov    rdi,rbp
    0x200c611: mov    rsi,r13
    0x200c614: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c619: jmp    200c5ea
    0x200c61b: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c623: lea    rsi,[rsp+0x8]
    0x200c628: mov    rdi,rbp
    0x200c62b: call   1e0f930 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator==(GameCore::TechTypes const&) const@plt>
    0x200c630: test   al,al
    0x200c632: jne    200c64a
    0x200c634: mov    esi,DWORD PTR [rbx+0x198]
    0x200c63a: mov    rdi,r12
    0x200c63d: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x200c642: mov    ecx,eax
    0x200c644: mov    al,0x1
    0x200c646: test   cl,cl
    0x200c648: jne    200c5ec
    0x200c64a: mov    QWORD PTR [rsp+0x20],rbp
    0x200c64f: lea    rbx,[rsp+0x8]
    0x200c654: mov    rdi,rbx
    0x200c657: call   1f402c0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x200c65c: mov    rdi,rbx
    0x200c65f: mov    rsi,r13
    0x200c662: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x200c667: lea    rdi,[rsp+0x8]
    0x200c66c: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x200c671: test   eax,eax
    0x200c673: je     200c70f
    0x200c679: lea    r15,[rsp+0x8]
    0x200c67e: mov    rdi,r15
    0x200c681: call   1e01850 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x200c686: mov    eax,DWORD PTR [rax]
    0x200c688: mov    DWORD PTR [rsp],eax
    0x200c68b: mov    rdi,r15
    0x200c68e: call   1eb7740 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::pop_back()@plt>
    0x200c693: mov    esi,DWORD PTR [rsp]
    0x200c696: mov    rdi,r14
    0x200c699: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x200c69e: mov    rbx,rax
    0x200c6a1: mov    rdi,rbx
    0x200c6a4: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x200c6a9: mov    rbp,rax
    0x200c6ac: mov    rdi,rbx
    0x200c6af: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x200c6b4: mov    r13,rax
    0x200c6b7: cmp    rbp,r13
    0x200c6ba: je     200c702
    0x200c6bc: mov    bl,0x1
    0x200c6be: xchg   ax,ax
    0x200c6c0: mov    esi,DWORD PTR [rbp+0x0]
    0x200c6c3: mov    DWORD PTR [rsp+0x4],esi
    0x200c6c7: mov    rdi,r12
    0x200c6ca: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x200c6cf: test   al,al
    0x200c6d1: jne    200c6e2
    0x200c6d3: mov    rdi,r15
    0x200c6d6: lea    rsi,[rsp+0x4]
    0x200c6db: call   1e7ec70 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x200c6e0: xor    ebx,ebx
    0x200c6e2: add    rbp,0x4
    0x200c6e6: cmp    r13,rbp
    0x200c6e9: jne    200c6c0
    0x200c6eb: test   bl,0x1
    0x200c6ee: jne    200c702
    0x200c6f0: mov    rdi,r15
    0x200c6f3: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x200c6f8: test   eax,eax
    0x200c6fa: jne    200c67e
    0x200c700: jmp    200c70f
    0x200c702: mov    rsi,rsp
    0x200c705: mov    rdi,QWORD PTR [rsp+0x20]
    0x200c70a: call   1eb32f0 <void CopyAssignment<GameCore::TechTypes, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> >(FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&, GameCore::TechTypes const&)@plt>
    0x200c70f: lea    rdi,[rsp+0x8]
    0x200c714: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200c719: jmp    200c5ea
    0x200c71e: jmp    200c724
    0x200c720: jmp    200c724
    0x200c722: jmp    200c724
    0x200c724: mov    rbx,rax
    0x200c727: lea    rdi,[rsp+0x8]
    0x200c72c: call   1f3a1b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x200c731: mov    rdi,rbx
    0x200c734: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200c520";
}
// XP2 pending 0x200c740
bool GameCore::AI::Control::TechResearchContract::Validate(const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200c740: push   r14
    0x200c742: push   rbx
    0x200c743: push   rax
    0x200c744: mov    r14,rsi
    0x200c747: mov    rbx,rdi
    0x200c74a: lea    rdi,[rbx+0x170]
    0x200c751: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200c759: lea    rsi,[rsp+0x4]
    0x200c75e: call   1f9c7f0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator!=(GameCore::TechTypes const&) const@plt>
    0x200c763: test   al,al
    0x200c765: je     200c779
    0x200c767: mov    esi,DWORD PTR [rbx+0x180]
    0x200c76d: mov    rdi,r14
    0x200c770: call   1e9aa10 <GameCore::AI::Research::HasTech(GameCore::TechTypes) const@plt>
    0x200c775: test   al,al
    0x200c777: je     200c77d
    0x200c779: xor    eax,eax
    0x200c77b: jmp    200c78b
    0x200c77d: mov    rdi,rbx
    0x200c780: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c785: cmp    eax,0x7
    0x200c788: setne  al
    0x200c78b: add    rsp,0x8
    0x200c78f: pop    rbx
    0x200c790: pop    r14
    0x200c792: ret
    */
    throw "TODO: reconstruct 0x200c740";
}
// XP2 pending 0x26d1680
GameCore::TechTypes GameCore::AI::Control::TechResearchContract::GetTech() const {
    /* XP2 assembly
    0x26d1680: mov    eax,DWORD PTR [rdi+0x180]
    0x26d1686: ret
    */
    throw "TODO: reconstruct 0x26d1680";
}
// XP2 pending 0x200c7a0
void GameCore::AI::Control::TechResearchContract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    /* XP2 assembly
    0x200c7a0: push   rbp
    0x200c7a1: push   r15
    0x200c7a3: push   r14
    0x200c7a5: push   r13
    0x200c7a7: push   r12
    0x200c7a9: push   rbx
    0x200c7aa: sub    rsp,0x18
    0x200c7ae: mov    rbx,rdx
    0x200c7b1: mov    r13,rsi
    0x200c7b4: mov    rbp,rdi
    0x200c7b7: test   r13,r13
    0x200c7ba: je     200c84b
    0x200c7c0: mov    rax,QWORD PTR [r13+0x0]
    0x200c7c4: mov    rax,QWORD PTR [rax+0x10]
    0x200c7c8: mov    QWORD PTR [rsp+0x8],rax
    0x200c7cd: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x200c7d2: mov    rdi,rax
    0x200c7d5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200c7da: mov    DWORD PTR [rsp+0x4],eax
    0x200c7de: mov    rdi,rbx
    0x200c7e1: call   1e35a70 <GameCore::AI::Research::GetOwner() const@plt>
    0x200c7e6: mov    r15d,eax
    0x200c7e9: mov    rdi,rbp
    0x200c7ec: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200c7f1: mov    r12d,eax
    0x200c7f4: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c7f9: mov    esi,DWORD PTR [rbp+0x180]
    0x200c7ff: mov    rdi,rax
    0x200c802: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x200c807: mov    rdi,rax
    0x200c80a: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x200c80f: mov    rbx,rax
    0x200c812: lea    r14,[rsp+0x10]
    0x200c817: mov    rdi,r14
    0x200c81a: mov    rsi,rbp
    0x200c81d: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c822: mov    rdi,r14
    0x200c825: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x200c82a: cvtss2sd xmm0,xmm0
    0x200c82e: lea    rsi,[rip+0xdf1820]        # 2dfe055 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x525>
    0x200c835: mov    al,0x1
    0x200c837: mov    rdi,r13
    0x200c83a: mov    edx,DWORD PTR [rsp+0x4]
    0x200c83e: mov    ecx,r15d
    0x200c841: mov    r8d,r12d
    0x200c844: mov    r9,rbx
    0x200c847: call   QWORD PTR [rsp+0x8]
    0x200c84b: add    rsp,0x18
    0x200c84f: pop    rbx
    0x200c850: pop    r12
    0x200c852: pop    r13
    0x200c854: pop    r14
    0x200c856: pop    r15
    0x200c858: pop    rbp
    0x200c859: ret
    */
    throw "TODO: reconstruct 0x200c7a0";
}
// XP2 pending 0x200c860
void GameCore::AI::Control::TechResearchContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200c860: push   r15
    0x200c862: push   r14
    0x200c864: push   r12
    0x200c866: push   rbx
    0x200c867: sub    rsp,0x18
    0x200c86b: mov    rbx,rsi
    0x200c86e: mov    r14,rdi
    0x200c871: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200c876: lea    rsi,[rsp+0x14]
    0x200c87b: mov    rdi,rbx
    0x200c87e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200c883: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c888: mov    edx,DWORD PTR [rsp+0x14]
    0x200c88c: mov    DWORD PTR [rsp+0xc],0x2
    0x200c894: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c89c: lea    rcx,[rsp+0xc]
    0x200c8a1: lea    r8,[rsp+0x8]
    0x200c8a6: mov    rdi,rbx
    0x200c8a9: mov    rsi,rax
    0x200c8ac: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8b1: mov    DWORD PTR [rsp+0x10],eax
    0x200c8b5: lea    r15,[r14+0x170]
    0x200c8bc: lea    rsi,[rsp+0x10]
    0x200c8c1: mov    rdi,r15
    0x200c8c4: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c8c9: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c8ce: mov    edx,DWORD PTR [rsp+0x14]
    0x200c8d2: mov    DWORD PTR [rsp+0xc],0x2
    0x200c8da: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200c8e2: lea    rcx,[rsp+0xc]
    0x200c8e7: lea    r8,[rsp+0x8]
    0x200c8ec: mov    rdi,rbx
    0x200c8ef: mov    rsi,rax
    0x200c8f2: call   1ebbba0 <int Serialization::ReadHashToIndexVersioned<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&, int, int&&, int&&)@plt>
    0x200c8f7: mov    DWORD PTR [rsp+0x10],eax
    0x200c8fb: lea    r12,[r14+0x188]
    0x200c902: lea    rsi,[rsp+0x10]
    0x200c907: mov    rdi,r12
    0x200c90a: call   1f23dd0 <FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>::operator=(GameCore::TechTypes&&)@plt>
    0x200c90f: cmp    DWORD PTR [rsp+0x14],0x1
    0x200c914: jne    200c92c
    0x200c916: mov    rdi,rbx
    0x200c919: mov    rsi,r15
    0x200c91c: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c921: mov    rdi,rbx
    0x200c924: mov    rsi,r12
    0x200c927: call   1e92d50 <Serialization::IStream& operator>><GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c92c: add    r14,0x1a0
    0x200c933: mov    rdi,rbx
    0x200c936: mov    rsi,r14
    0x200c939: call   1ef1cf0 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>&)@plt>
    0x200c93e: add    rsp,0x18
    0x200c942: pop    rbx
    0x200c943: pop    r12
    0x200c945: pop    r14
    0x200c947: pop    r15
    0x200c949: ret
    */
    throw "TODO: reconstruct 0x200c860";
}
// XP2 pending 0x200c950
void GameCore::AI::Control::TechResearchContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200c950: push   rbp
    0x200c951: push   r14
    0x200c953: push   rbx
    0x200c954: sub    rsp,0x10
    0x200c958: mov    rbx,rsi
    0x200c95b: mov    r14,rdi
    0x200c95e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200c963: mov    DWORD PTR [rsp+0xc],0x2
    0x200c96b: lea    rsi,[rsp+0xc]
    0x200c970: mov    rdi,rbx
    0x200c973: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200c978: mov    ebp,DWORD PTR [r14+0x180]
    0x200c97f: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c984: mov    rdi,rbx
    0x200c987: mov    esi,ebp
    0x200c989: mov    rdx,rax
    0x200c98c: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c991: mov    ebp,DWORD PTR [r14+0x198]
    0x200c998: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x200c99d: mov    rdi,rbx
    0x200c9a0: mov    esi,ebp
    0x200c9a2: mov    rdx,rax
    0x200c9a5: call   1e4f5c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> const&)@plt>
    0x200c9aa: lea    rsi,[r14+0x1a0]
    0x200c9b1: mov    rdi,rbx
    0x200c9b4: call   1f23c10 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::TechResearchContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> const&)@plt>
    0x200c9b9: add    rsp,0x10
    0x200c9bd: pop    rbx
    0x200c9be: pop    r14
    0x200c9c0: pop    rbp
    0x200c9c1: ret
    */
    throw "TODO: reconstruct 0x200c950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::UnitRequestContract
// XP2 pending 0x2009b70
GameCore::AI::Control::UnitRequestContract::~UnitRequestContract() {
    /* XP2 assembly
    0x2009b70: push   r14
    0x2009b72: push   rbx
    0x2009b73: push   rax
    0x2009b74: mov    rbx,rdi
    0x2009b77: mov    rax,QWORD PTR [rip+0x1b0327a]        # 3b0cdf8 <vtable for GameCore::AI::Control::UnitRequestContract+0x107fb8>
    0x2009b7e: add    rax,0x10
    0x2009b82: mov    QWORD PTR [rbx],rax
    0x2009b85: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x2009b8a: cmp    eax,0xffffffff
    0x2009b8d: je     2009bf2
    0x2009b8f: mov    rdi,rbx
    0x2009b92: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x2009b97: mov    edi,eax
    0x2009b99: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2009b9e: mov    r14,rax
    0x2009ba1: mov    rdi,r14
    0x2009ba4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009ba9: lea    rdi,[rax+0x90]
    0x2009bb0: lea    rsi,[rbx+0x210]
    0x2009bb7: call   1e0b530 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2009bbc: mov    rdi,r14
    0x2009bbf: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009bc4: lea    rdi,[rax+0xa8]
    0x2009bcb: lea    rsi,[rbx+0x220]
    0x2009bd2: call   1ee4190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2009bd7: mov    rdi,r14
    0x2009bda: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009bdf: lea    rdi,[rax+0xc0]
    0x2009be6: lea    rsi,[rbx+0x200]
    0x2009bed: call   1ea4a70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2009bf2: lea    rdi,[rbx+0x220]
    0x2009bf9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009bfe: lea    rdi,[rbx+0x210]
    0x2009c05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009c0a: lea    rdi,[rbx+0x200]
    0x2009c11: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009c16: lea    rdi,[rbx+0x1e8]
    0x2009c1d: call   1efe500 <FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c22: lea    rdi,[rbx+0x1d0]
    0x2009c29: call   1fb6bc0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c2e: lea    rdi,[rbx+0x1b8]
    0x2009c35: call   1ef04e0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c3a: lea    rdi,[rbx+0x1a0]
    0x2009c41: call   1e28bb0 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c46: lea    rdi,[rbx+0x188]
    0x2009c4d: call   1e37a40 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c52: lea    rdi,[rbx+0x170]
    0x2009c59: call   1e53b40 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009c5e: mov    rdi,rbx
    0x2009c61: add    rsp,0x8
    0x2009c65: pop    rbx
    0x2009c66: pop    r14
    0x2009c68: jmp    1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x2009c6d: jmp    2009c6f
    0x2009c6f: mov    r14,rax
    0x2009c72: lea    rdi,[rbx+0x220]
    0x2009c79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009c7e: lea    rdi,[rbx+0x210]
    0x2009c85: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009c8a: lea    rdi,[rbx+0x200]
    0x2009c91: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009c96: lea    rdi,[rbx+0x1e8]
    0x2009c9d: call   1efe500 <FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009ca2: lea    rdi,[rbx+0x1d0]
    0x2009ca9: call   1fb6bc0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009cae: lea    rdi,[rbx+0x1b8]
    0x2009cb5: call   1ef04e0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009cba: lea    rdi,[rbx+0x1a0]
    0x2009cc1: call   1e28bb0 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009cc6: lea    rdi,[rbx+0x188]
    0x2009ccd: call   1e37a40 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009cd2: lea    rdi,[rbx+0x170]
    0x2009cd9: call   1e53b40 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009cde: mov    rdi,rbx
    0x2009ce1: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x2009ce6: mov    rdi,r14
    0x2009ce9: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2009b70";
}
// XP2 pending 0x2009cf0
GameCore::AI::Control::UnitRequestContract::~UnitRequestContract() {
    /* XP2 assembly
    0x2009cf0: push   rbx
    0x2009cf1: mov    rbx,rdi
    0x2009cf4: call   1e13470 <GameCore::AI::Control::UnitRequestContract::~UnitRequestContract()@plt>
    0x2009cf9: mov    rdi,rbx
    0x2009cfc: pop    rbx
    0x2009cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2009cf0";
}
// XP2 pending 0x2009d10
void GameCore::AI::Control::UnitRequestContract::InitializePostLoad() {
    /* XP2 assembly
    0x2009d10: push   r15
    0x2009d12: push   r14
    0x2009d14: push   r13
    0x2009d16: push   r12
    0x2009d18: push   rbx
    0x2009d19: sub    rsp,0xa0
    0x2009d20: mov    rbx,rdi
    0x2009d23: lea    rdi,[rbx+0x1d0]
    0x2009d2a: lea    rsi,[rip+0xdf438f]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x2009d31: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x2009d36: test   al,al
    0x2009d38: je     2009ee4
    0x2009d3e: mov    rdi,rbx
    0x2009d41: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x2009d46: cmp    eax,0x5
    0x2009d49: jne    2009ee4
    0x2009d4f: mov    rdi,rbx
    0x2009d52: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x2009d57: mov    edi,eax
    0x2009d59: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2009d5e: mov    r14,rax
    0x2009d61: lea    rdi,[rbx+0x188]
    0x2009d68: mov    DWORD PTR [rsp],0xffffffff
    0x2009d6f: mov    rsi,rsp
    0x2009d72: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x2009d77: test   al,al
    0x2009d79: je     2009de2
    0x2009d7b: lea    r15,[rbx+0x210]
    0x2009d82: mov    rdi,r15
    0x2009d85: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009d8a: test   rax,rax
    0x2009d8d: jne    2009de2
    0x2009d8f: mov    rdi,r14
    0x2009d92: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009d97: lea    r12,[rax+0x90]
    0x2009d9e: mov    rdx,QWORD PTR [rip+0x1b0683b]        # 3b105e0 <GameCore::AI::Control::UnitRequestContract::BuildingCreated(GameCore::BuildingTypes, unsigned int)+0x1b06670>
    0x2009da5: lea    r13,[rsp+0x70]
    0x2009daa: xor    ecx,ecx
    0x2009dac: mov    rdi,r13
    0x2009daf: mov    rsi,rbx
    0x2009db2: call   1ec36c0 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int))@plt>
    0x2009db7: mov    rdi,rsp
    0x2009dba: mov    rsi,r12
    0x2009dbd: mov    rdx,r13
    0x2009dc0: call   1eaba30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::BuildingTypes, unsigned int)>)@plt>
    0x2009dc5: mov    rsi,rsp
    0x2009dc8: mov    rdi,r15
    0x2009dcb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009dd0: mov    rdi,rsp
    0x2009dd3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009dd8: lea    rdi,[rsp+0x70]
    0x2009ddd: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2009de2: lea    rdi,[rbx+0x170]
    0x2009de9: mov    DWORD PTR [rsp],0xffffffff
    0x2009df0: mov    rsi,rsp
    0x2009df3: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x2009df8: test   al,al
    0x2009dfa: je     2009e63
    0x2009dfc: lea    r15,[rbx+0x200]
    0x2009e03: mov    rdi,r15
    0x2009e06: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009e0b: test   rax,rax
    0x2009e0e: jne    2009e63
    0x2009e10: mov    rdi,r14
    0x2009e13: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009e18: lea    r12,[rax+0xc0]
    0x2009e1f: mov    rdx,QWORD PTR [rip+0x1b00efa]        # 3b0ad20 <GameCore::AI::Control::UnitRequestContract::UnitCreated(GameCore::Unit::Instance*, unsigned int)+0x1b00d70>
    0x2009e26: lea    r13,[rsp+0x40]
    0x2009e2b: xor    ecx,ecx
    0x2009e2d: mov    rdi,r13
    0x2009e30: mov    rsi,rbx
    0x2009e33: call   1f22230 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance*, unsigned int))@plt>
    0x2009e38: mov    rdi,rsp
    0x2009e3b: mov    rsi,r12
    0x2009e3e: mov    rdx,r13
    0x2009e41: call   1e761f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x2009e46: mov    rsi,rsp
    0x2009e49: mov    rdi,r15
    0x2009e4c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009e51: mov    rdi,rsp
    0x2009e54: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009e59: lea    rdi,[rsp+0x40]
    0x2009e5e: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2009e63: lea    rdi,[rbx+0x1a0]
    0x2009e6a: mov    DWORD PTR [rsp],0xffffffff
    0x2009e71: mov    rsi,rsp
    0x2009e74: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x2009e79: test   al,al
    0x2009e7b: je     2009ee4
    0x2009e7d: lea    r15,[rbx+0x220]
    0x2009e84: mov    rdi,r15
    0x2009e87: call   1eac260 <GameCore::Message::Handle::get() const@plt>
    0x2009e8c: test   rax,rax
    0x2009e8f: jne    2009ee4
    0x2009e91: mov    rdi,r14
    0x2009e94: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2009e99: lea    r14,[rax+0xa8]
    0x2009ea0: mov    rdx,QWORD PTR [rip+0x1b03251]        # 3b0d0f8 <GameCore::AI::Control::UnitRequestContract::DistrictCreated(GameCore::DistrictTypes, unsigned int)+0x1b03058>
    0x2009ea7: lea    r12,[rsp+0x10]
    0x2009eac: xor    ecx,ecx
    0x2009eae: mov    rdi,r12
    0x2009eb1: mov    rsi,rbx
    0x2009eb4: call   1f1bd20 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int))@plt>
    0x2009eb9: mov    rdi,rsp
    0x2009ebc: mov    rsi,r14
    0x2009ebf: mov    rdx,r12
    0x2009ec2: call   1e2dbf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::DistrictTypes, unsigned int)>)@plt>
    0x2009ec7: mov    rsi,rsp
    0x2009eca: mov    rdi,r15
    0x2009ecd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2009ed2: mov    rdi,rsp
    0x2009ed5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009eda: lea    rdi,[rsp+0x10]
    0x2009edf: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2009ee4: mov    rdi,rbx
    0x2009ee7: call   1f26400 <GameCore::AI::Control::Contract::InitializePostLoad()@plt>
    0x2009eec: add    rsp,0xa0
    0x2009ef3: pop    rbx
    0x2009ef4: pop    r12
    0x2009ef6: pop    r13
    0x2009ef8: pop    r14
    0x2009efa: pop    r15
    0x2009efc: ret
    0x2009efd: mov    rbx,rax
    0x2009f00: mov    rdi,rsp
    0x2009f03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f08: jmp    2009f0d
    0x2009f0a: mov    rbx,rax
    0x2009f0d: lea    rdi,[rsp+0x10]
    0x2009f12: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x2009f17: mov    rdi,rbx
    0x2009f1a: call   1f76d40 <_Unwind_Resume@plt>
    0x2009f1f: mov    rbx,rax
    0x2009f22: mov    rdi,rsp
    0x2009f25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f2a: jmp    2009f2f
    0x2009f2c: mov    rbx,rax
    0x2009f2f: lea    rdi,[rsp+0x40]
    0x2009f34: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x2009f39: mov    rdi,rbx
    0x2009f3c: call   1f76d40 <_Unwind_Resume@plt>
    0x2009f41: mov    rbx,rax
    0x2009f44: mov    rdi,rsp
    0x2009f47: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009f4c: jmp    2009f51
    0x2009f4e: mov    rbx,rax
    0x2009f51: lea    rdi,[rsp+0x70]
    0x2009f56: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x2009f5b: mov    rdi,rbx
    0x2009f5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2009d10";
}
// XP2 pending 0x200a0e0
GameCore::AI::Control::Handle GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes unit, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity, bool keepControl) {
    /* XP2 assembly
    0x200a0e0: push   rbp
    0x200a0e1: push   r15
    0x200a0e3: push   r14
    0x200a0e5: push   r13
    0x200a0e7: push   r12
    0x200a0e9: push   rbx
    0x200a0ea: sub    rsp,0x28
    0x200a0ee: mov    DWORD PTR [rsp+0x18],r9d
    0x200a0f3: mov    DWORD PTR [rsp+0x1c],r8d
    0x200a0f8: mov    r13d,ecx
    0x200a0fb: mov    rbx,rsi
    0x200a0fe: mov    r15,rdi
    0x200a101: mov    r14d,DWORD PTR [rsp+0x60]
    0x200a106: mov    DWORD PTR [rsp+0x14],edx
    0x200a10a: mov    al,BYTE PTR [rsp+0x70]
    0x200a10e: mov    BYTE PTR [rsp+0xf],al
    0x200a112: lea    r12,[rbx+0x170]
    0x200a119: lea    rsi,[rsp+0x14]
    0x200a11e: mov    rdi,r12
    0x200a121: call   1fa1930 <void CopyAssignment<GameCore::UnitTypes, FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>&, GameCore::UnitTypes const&)@plt>
    0x200a126: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200a12e: lea    rdi,[rbx+0x188]
    0x200a135: lea    rsi,[rsp+0x10]
    0x200a13a: call   1f30400 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::BuildingTypes&&)@plt>
    0x200a13f: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200a147: lea    rdi,[rbx+0x1a0]
    0x200a14e: lea    rsi,[rsp+0x10]
    0x200a153: call   1ee7b40 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::DistrictTypes&&)@plt>
    0x200a158: lea    rdi,[rbx+0x1d0]
    0x200a15f: lea    rsi,[rsp+0x68]
    0x200a164: call   1ea4bf0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&, unsigned int const&)@plt>
    0x200a169: lea    rdi,[rbx+0x1e8]
    0x200a170: lea    rsi,[rsp+0xf]
    0x200a175: call   1f6b9f0 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>&, bool const&)@plt>
    0x200a17a: lea    rbp,[rsp+0x20]
    0x200a17f: mov    rdi,rbp
    0x200a182: mov    esi,r14d
    0x200a185: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200a18a: mov    rdi,rbx
    0x200a18d: mov    rsi,rbp
    0x200a190: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200a195: mov    edi,r13d
    0x200a198: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200a19d: mov    rbp,rax
    0x200a1a0: mov    rdi,rbp
    0x200a1a3: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x200a1a8: mov    esi,DWORD PTR [rsp+0x14]
    0x200a1ac: mov    rdi,rax
    0x200a1af: call   1fab6e0 <GameCore::AI::GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes) const@plt>
    0x200a1b4: mov    r14d,eax
    0x200a1b7: add    r14d,DWORD PTR [rsp+0x18]
    0x200a1bc: mov    rdi,rbp
    0x200a1bf: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x200a1c4: mov    rdi,rax
    0x200a1c7: call   1fb9760 <GameCore::AI::Military::CanConstructUnits() const@plt>
    0x200a1cc: test   al,al
    0x200a1ce: jne    200a1e5
    0x200a1d0: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200a1d8: lea    rsi,[rsp+0x10]
    0x200a1dd: mov    rdi,r12
    0x200a1e0: call   1eeb220 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::UnitTypes&&)@plt>
    0x200a1e5: mov    rdi,r15
    0x200a1e8: mov    rsi,rbx
    0x200a1eb: mov    edx,r13d
    0x200a1ee: mov    ecx,DWORD PTR [rsp+0x1c]
    0x200a1f2: mov    r8d,r14d
    0x200a1f5: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200a1fa: mov    rax,r15
    0x200a1fd: add    rsp,0x28
    0x200a201: pop    rbx
    0x200a202: pop    r12
    0x200a204: pop    r13
    0x200a206: pop    r14
    0x200a208: pop    r15
    0x200a20a: pop    rbp
    0x200a20b: ret
    */
    throw "TODO: reconstruct 0x200a0e0";
}
// XP2 pending 0x200a210
GameCore::AI::Control::Handle GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::BuildingTypes building, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity) {
    /* XP2 assembly
    0x200a210: push   rbp
    0x200a211: push   r15
    0x200a213: push   r14
    0x200a215: push   r13
    0x200a217: push   r12
    0x200a219: push   rbx
    0x200a21a: sub    rsp,0x18
    0x200a21e: mov    r14d,r9d
    0x200a221: mov    r15d,r8d
    0x200a224: mov    r12,rcx
    0x200a227: mov    rbp,rsi
    0x200a22a: mov    r13,rdi
    0x200a22d: mov    DWORD PTR [rsp+0xc],edx
    0x200a231: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a239: lea    rdi,[rbp+0x170]
    0x200a240: lea    rsi,[rsp+0x8]
    0x200a245: call   1eeb220 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::UnitTypes&&)@plt>
    0x200a24a: lea    rdi,[rbp+0x188]
    0x200a251: lea    rsi,[rsp+0xc]
    0x200a256: call   1e0da70 <void CopyAssignment<GameCore::BuildingTypes, FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>&, GameCore::BuildingTypes const&)@plt>
    0x200a25b: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200a263: lea    rdi,[rbp+0x1a0]
    0x200a26a: lea    rsi,[rsp+0x4]
    0x200a26f: call   1ee7b40 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::DistrictTypes&&)@plt>
    0x200a274: lea    rdi,[rbp+0x1b8]
    0x200a27b: mov    rsi,r12
    0x200a27e: call   1e1a6a0 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&, GameCore::PlotCoord const&)@plt>
    0x200a283: lea    rdi,[rbp+0x1d0]
    0x200a28a: lea    rsi,[rsp+0x60]
    0x200a28f: call   1ea4bf0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&, unsigned int const&)@plt>
    0x200a294: lea    rbx,[rsp+0x10]
    0x200a299: mov    rdi,rbx
    0x200a29c: mov    esi,DWORD PTR [rsp+0x58]
    0x200a2a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200a2a5: mov    rdi,rbp
    0x200a2a8: mov    rsi,rbx
    0x200a2ab: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200a2b0: mov    rdi,r13
    0x200a2b3: mov    rsi,rbp
    0x200a2b6: mov    edx,r15d
    0x200a2b9: mov    ecx,r14d
    0x200a2bc: mov    r8d,DWORD PTR [rsp+0x50]
    0x200a2c1: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200a2c6: mov    rax,r13
    0x200a2c9: add    rsp,0x18
    0x200a2cd: pop    rbx
    0x200a2ce: pop    r12
    0x200a2d0: pop    r13
    0x200a2d2: pop    r14
    0x200a2d4: pop    r15
    0x200a2d6: pop    rbp
    0x200a2d7: ret
    */
    throw "TODO: reconstruct 0x200a210";
}
// XP2 pending 0x200a2e0
GameCore::AI::Control::Handle GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::DistrictTypes district, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity) {
    /* XP2 assembly
    0x200a2e0: push   rbp
    0x200a2e1: push   r15
    0x200a2e3: push   r14
    0x200a2e5: push   r13
    0x200a2e7: push   r12
    0x200a2e9: push   rbx
    0x200a2ea: sub    rsp,0x18
    0x200a2ee: mov    r14d,r9d
    0x200a2f1: mov    r15d,r8d
    0x200a2f4: mov    r12,rcx
    0x200a2f7: mov    rbp,rsi
    0x200a2fa: mov    r13,rdi
    0x200a2fd: mov    DWORD PTR [rsp+0xc],edx
    0x200a301: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a309: lea    rdi,[rbp+0x170]
    0x200a310: lea    rsi,[rsp+0x8]
    0x200a315: call   1eeb220 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::UnitTypes&&)@plt>
    0x200a31a: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200a322: lea    rdi,[rbp+0x188]
    0x200a329: lea    rsi,[rsp+0x4]
    0x200a32e: call   1f30400 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::BuildingTypes&&)@plt>
    0x200a333: lea    rdi,[rbp+0x1a0]
    0x200a33a: lea    rsi,[rsp+0xc]
    0x200a33f: call   1f68970 <void CopyAssignment<GameCore::DistrictTypes, FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>&, GameCore::DistrictTypes const&)@plt>
    0x200a344: lea    rdi,[rbp+0x1b8]
    0x200a34b: mov    rsi,r12
    0x200a34e: call   1e1a6a0 <void CopyAssignment<GameCore::PlotCoord, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&, GameCore::PlotCoord const&)@plt>
    0x200a353: lea    rdi,[rbp+0x1d0]
    0x200a35a: lea    rsi,[rsp+0x60]
    0x200a35f: call   1ea4bf0 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> >(FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&, unsigned int const&)@plt>
    0x200a364: lea    rbx,[rsp+0x10]
    0x200a369: mov    rdi,rbx
    0x200a36c: mov    esi,DWORD PTR [rsp+0x58]
    0x200a370: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200a375: mov    rdi,rbp
    0x200a378: mov    rsi,rbx
    0x200a37b: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200a380: mov    rdi,r13
    0x200a383: mov    rsi,rbp
    0x200a386: mov    edx,r15d
    0x200a389: mov    ecx,r14d
    0x200a38c: mov    r8d,DWORD PTR [rsp+0x50]
    0x200a391: call   1f262b0 <GameCore::AI::Control::Contract::InitializeBase(GameCore::PlayerTypes, unsigned int, int)@plt>
    0x200a396: mov    rax,r13
    0x200a399: add    rsp,0x18
    0x200a39d: pop    rbx
    0x200a39e: pop    r12
    0x200a3a0: pop    r13
    0x200a3a2: pop    r14
    0x200a3a4: pop    r15
    0x200a3a6: pop    rbp
    0x200a3a7: ret
    */
    throw "TODO: reconstruct 0x200a2e0";
}
// XP2 pending 0x200a3b0
bool GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::CityBuild & controller) {
    /* XP2 assembly
    0x200a3b0: push   rbp
    0x200a3b1: push   r15
    0x200a3b3: push   r14
    0x200a3b5: push   r13
    0x200a3b7: push   r12
    0x200a3b9: push   rbx
    0x200a3ba: sub    rsp,0xf8
    0x200a3c1: mov    r13,rsi
    0x200a3c4: mov    r15,rdi
    0x200a3c7: mov    esi,0x5
    0x200a3cc: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200a3d1: mov    rdi,r15
    0x200a3d4: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200a3d9: lea    rdi,[rsp+0x48]
    0x200a3de: xor    ecx,ecx
    0x200a3e0: mov    rsi,r13
    0x200a3e3: mov    edx,eax
    0x200a3e5: call   1f4e550 <GameCore::AI::CityBuild::GetReservedPlot(unsigned int, unsigned int) const@plt>
    0x200a3ea: lea    r12,[r15+0x170]
    0x200a3f1: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a3f9: lea    rsi,[rsp+0x8]
    0x200a3fe: mov    rdi,r12
    0x200a401: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200a406: test   al,al
    0x200a408: je     200a436
    0x200a40a: mov    ebp,DWORD PTR [r15+0x180]
    0x200a411: lea    rbx,[rsp+0x40]
    0x200a416: mov    rdi,rbx
    0x200a419: mov    rsi,r15
    0x200a41c: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200a421: mov    rdi,r13
    0x200a424: mov    esi,ebp
    0x200a426: mov    rdx,rbx
    0x200a429: call   1e778e0 <GameCore::AI::CityBuild::BuildUnit(GameCore::UnitTypes, FixedPointT<8u>)@plt>
    0x200a42e: test   al,al
    0x200a430: jne    200a4f4
    0x200a436: lea    rdi,[r15+0x188]
    0x200a43d: mov    DWORD PTR [rsp+0x2c],0xffffffff
    0x200a445: lea    rsi,[rsp+0x2c]
    0x200a44a: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200a44f: test   al,al
    0x200a451: je     200a492
    0x200a453: mov    ebx,DWORD PTR [r15+0x198]
    0x200a45a: lea    r14,[rsp+0x38]
    0x200a45f: mov    rdi,r14
    0x200a462: mov    rsi,r15
    0x200a465: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200a46a: lea    rsi,[r15+0x1c8]
    0x200a471: lea    rbp,[rsp+0x58]
    0x200a476: mov    rdi,rbp
    0x200a479: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x200a47e: mov    rdi,r13
    0x200a481: mov    esi,ebx
    0x200a483: mov    rdx,r14
    0x200a486: mov    rcx,rbp
    0x200a489: call   1f89b90 <GameCore::AI::CityBuild::BuildBuilding(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::PlotCoord)@plt>
    0x200a48e: test   al,al
    0x200a490: jne    200a4f4
    0x200a492: lea    rdi,[r15+0x1a0]
    0x200a499: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x200a4a1: lea    rsi,[rsp+0x28]
    0x200a4a6: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200a4ab: test   al,al
    0x200a4ad: je     200a68e
    0x200a4b3: mov    ebx,DWORD PTR [r15+0x1b0]
    0x200a4ba: lea    r14,[rsp+0x30]
    0x200a4bf: mov    rdi,r14
    0x200a4c2: mov    rsi,r15
    0x200a4c5: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200a4ca: lea    rbp,[rsp+0x50]
    0x200a4cf: lea    rsi,[rsp+0x48]
    0x200a4d4: mov    rdi,rbp
    0x200a4d7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x200a4dc: mov    rdi,r13
    0x200a4df: mov    esi,ebx
    0x200a4e1: mov    rdx,r14
    0x200a4e4: mov    rcx,rbp
    0x200a4e7: call   1ec27e0 <GameCore::AI::CityBuild::BuildDistrict(GameCore::DistrictTypes, FixedPointT<8u>, GameCore::PlotCoord)@plt>
    0x200a4ec: test   al,al
    0x200a4ee: je     200a68e
    0x200a4f4: mov    rdi,r13
    0x200a4f7: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a4fc: mov    rdi,rax
    0x200a4ff: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x200a504: mov    DWORD PTR [rsp+0x8],eax
    0x200a508: lea    rdi,[r15+0x1d0]
    0x200a50f: lea    rsi,[rsp+0x8]
    0x200a514: call   1ec0280 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator=(unsigned int&&)@plt>
    0x200a519: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200a51e: mov    rcx,QWORD PTR [rax]
    0x200a521: mov    esi,0xcbf885ac
    0x200a526: mov    rdi,rax
    0x200a529: call   QWORD PTR [rcx+0x48]
    0x200a52c: mov    bpl,0x1
    0x200a52f: mov    QWORD PTR [rsp+0x18],rax
    0x200a534: test   rax,rax
    0x200a537: je     200a982
    0x200a53d: mov    rdi,r13
    0x200a540: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a545: mov    rdi,rax
    0x200a548: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200a54d: mov    edi,eax
    0x200a54f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200a554: mov    r14,rax
    0x200a557: mov    rdi,r14
    0x200a55a: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x200a55f: mov    rbx,rax
    0x200a562: mov    rdi,r15
    0x200a565: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200a56a: mov    rdi,rbx
    0x200a56d: mov    esi,eax
    0x200a56f: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x200a574: mov    rbx,rax
    0x200a577: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a57f: lea    rsi,[rsp+0x8]
    0x200a584: mov    rdi,r12
    0x200a587: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200a58c: test   al,al
    0x200a58e: je     200a6a2
    0x200a594: mov    r12,rbx
    0x200a597: mov    rdi,r14
    0x200a59a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200a59f: lea    rbx,[rax+0xc0]
    0x200a5a6: mov    rdx,QWORD PTR [rip+0x1b00773]        # 3b0ad20 <GameCore::AI::Control::UnitRequestContract::UnitCreated(GameCore::Unit::Instance*, unsigned int)+0x1b00d70>
    0x200a5ad: lea    rbp,[rsp+0xc0]
    0x200a5b5: xor    ecx,ecx
    0x200a5b7: mov    rdi,rbp
    0x200a5ba: mov    rsi,r15
    0x200a5bd: call   1f22230 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::Unit::Instance*, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::Unit::Instance*, unsigned int))@plt>
    0x200a5c2: lea    rdi,[rsp+0x8]
    0x200a5c7: mov    rsi,rbx
    0x200a5ca: mov    rdx,rbp
    0x200a5cd: call   1e761f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>)@plt>
    0x200a5d2: lea    rdi,[r15+0x200]
    0x200a5d9: lea    rsi,[rsp+0x8]
    0x200a5de: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x200a5e3: mov    rbx,r12
    0x200a5e6: lea    rdi,[rsp+0x8]
    0x200a5eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a5f0: lea    rdi,[rsp+0xc0]
    0x200a5f8: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x200a5fd: mov    rax,QWORD PTR [rsp+0x18]
    0x200a602: mov    rax,QWORD PTR [rax]
    0x200a605: mov    rax,QWORD PTR [rax+0x10]
    0x200a609: mov    QWORD PTR [rsp+0x20],rax
    0x200a60e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200a613: mov    rdi,rax
    0x200a616: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200a61b: mov    DWORD PTR [rsp+0x4],eax
    0x200a61f: mov    rdi,r13
    0x200a622: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a627: mov    rdi,rax
    0x200a62a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200a62f: mov    r12d,eax
    0x200a632: mov    rdi,r13
    0x200a635: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a63a: mov    rcx,QWORD PTR [rax]
    0x200a63d: mov    rdi,rax
    0x200a640: call   QWORD PTR [rcx+0x30]
    0x200a643: mov    r13,rax
    0x200a646: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200a64b: mov    esi,DWORD PTR [r15+0x180]
    0x200a652: mov    rdi,rax
    0x200a655: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200a65a: mov    rdi,rax
    0x200a65d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200a662: mov    rbp,rax
    0x200a665: test   rbx,rbx
    0x200a668: je     200a8cf
    0x200a66e: mov    rdi,rbx
    0x200a671: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200a676: mov    rcx,QWORD PTR [rax]
    0x200a679: mov    rdi,rax
    0x200a67c: call   QWORD PTR [rcx]
    0x200a67e: mov    rdi,rax
    0x200a681: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200a686: mov    r14,rax
    0x200a689: jmp    200a8d6
    0x200a68e: mov    esi,0x4
    0x200a693: mov    rdi,r15
    0x200a696: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200a69b: xor    ebp,ebp
    0x200a69d: jmp    200a982
    0x200a6a2: lea    rdi,[r15+0x188]
    0x200a6a9: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a6b1: lea    rsi,[rsp+0x8]
    0x200a6b6: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200a6bb: test   al,al
    0x200a6bd: je     200a7bd
    0x200a6c3: mov    r12,rbx
    0x200a6c6: mov    rdi,r14
    0x200a6c9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200a6ce: lea    rbx,[rax+0x90]
    0x200a6d5: mov    rdx,QWORD PTR [rip+0x1b05f04]        # 3b105e0 <GameCore::AI::Control::UnitRequestContract::BuildingCreated(GameCore::BuildingTypes, unsigned int)+0x1b06670>
    0x200a6dc: lea    rbp,[rsp+0x90]
    0x200a6e4: xor    ecx,ecx
    0x200a6e6: mov    rdi,rbp
    0x200a6e9: mov    rsi,r15
    0x200a6ec: call   1ec36c0 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::BuildingTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::BuildingTypes, unsigned int))@plt>
    0x200a6f1: lea    rdi,[rsp+0x8]
    0x200a6f6: mov    rsi,rbx
    0x200a6f9: mov    rdx,rbp
    0x200a6fc: call   1eaba30 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BuildingTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::BuildingTypes, unsigned int)>)@plt>
    0x200a701: lea    rdi,[r15+0x210]
    0x200a708: lea    rsi,[rsp+0x8]
    0x200a70d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x200a712: mov    rbx,r12
    0x200a715: lea    rdi,[rsp+0x8]
    0x200a71a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a71f: lea    rdi,[rsp+0x90]
    0x200a727: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x200a72c: mov    rax,QWORD PTR [rsp+0x18]
    0x200a731: mov    rax,QWORD PTR [rax]
    0x200a734: mov    rax,QWORD PTR [rax+0x10]
    0x200a738: mov    QWORD PTR [rsp+0x20],rax
    0x200a73d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200a742: mov    rdi,rax
    0x200a745: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200a74a: mov    DWORD PTR [rsp+0x4],eax
    0x200a74e: mov    rdi,r13
    0x200a751: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a756: mov    rdi,rax
    0x200a759: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200a75e: mov    r12d,eax
    0x200a761: mov    rdi,r13
    0x200a764: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a769: mov    rcx,QWORD PTR [rax]
    0x200a76c: mov    rdi,rax
    0x200a76f: call   QWORD PTR [rcx+0x30]
    0x200a772: mov    r13,rax
    0x200a775: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200a77a: mov    esi,DWORD PTR [r15+0x198]
    0x200a781: mov    rdi,rax
    0x200a784: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200a789: mov    rdi,rax
    0x200a78c: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200a791: mov    r14,rax
    0x200a794: test   rbx,rbx
    0x200a797: je     200a90b
    0x200a79d: mov    rdi,rbx
    0x200a7a0: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200a7a5: mov    rcx,QWORD PTR [rax]
    0x200a7a8: mov    rdi,rax
    0x200a7ab: call   QWORD PTR [rcx]
    0x200a7ad: mov    rdi,rax
    0x200a7b0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200a7b5: mov    rbp,rax
    0x200a7b8: jmp    200a912
    0x200a7bd: lea    rdi,[r15+0x1a0]
    0x200a7c4: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200a7cc: lea    rsi,[rsp+0x8]
    0x200a7d1: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200a7d6: test   al,al
    0x200a7d8: je     200a982
    0x200a7de: mov    r12,rbx
    0x200a7e1: mov    rdi,r14
    0x200a7e4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200a7e9: lea    rbx,[rax+0xa8]
    0x200a7f0: mov    rdx,QWORD PTR [rip+0x1b02901]        # 3b0d0f8 <GameCore::AI::Control::UnitRequestContract::DistrictCreated(GameCore::DistrictTypes, unsigned int)+0x1b03058>
    0x200a7f7: lea    rbp,[rsp+0x60]
    0x200a7fc: xor    ecx,ecx
    0x200a7fe: mov    rdi,rbp
    0x200a801: mov    rsi,r15
    0x200a804: call   1f1bd20 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)> GameCore::Message::Slot<GameCore::AI::Control::UnitRequestContract, void, GameCore::DistrictTypes, unsigned int>(GameCore::AI::Control::UnitRequestContract*, void (GameCore::AI::Control::UnitRequestContract::*)(GameCore::DistrictTypes, unsigned int))@plt>
    0x200a809: lea    rdi,[rsp+0x8]
    0x200a80e: mov    rsi,rbx
    0x200a811: mov    rdx,rbp
    0x200a814: call   1e2dbf0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::DistrictTypes, unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::DistrictTypes, unsigned int)>)@plt>
    0x200a819: lea    rdi,[r15+0x220]
    0x200a820: lea    rsi,[rsp+0x8]
    0x200a825: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x200a82a: mov    rbx,r12
    0x200a82d: lea    rdi,[rsp+0x8]
    0x200a832: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a837: lea    rdi,[rsp+0x60]
    0x200a83c: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x200a841: mov    rax,QWORD PTR [rsp+0x18]
    0x200a846: mov    rax,QWORD PTR [rax]
    0x200a849: mov    rax,QWORD PTR [rax+0x10]
    0x200a84d: mov    QWORD PTR [rsp+0x20],rax
    0x200a852: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200a857: mov    rdi,rax
    0x200a85a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200a85f: mov    DWORD PTR [rsp+0x4],eax
    0x200a863: mov    rdi,r13
    0x200a866: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a86b: mov    rdi,rax
    0x200a86e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200a873: mov    r12d,eax
    0x200a876: mov    rdi,r13
    0x200a879: call   1f30940 <GameCore::AI::CityBuild::GetCity()@plt>
    0x200a87e: mov    rcx,QWORD PTR [rax]
    0x200a881: mov    rdi,rax
    0x200a884: call   QWORD PTR [rcx+0x30]
    0x200a887: mov    r13,rax
    0x200a88a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200a88f: mov    esi,DWORD PTR [r15+0x1b0]
    0x200a896: mov    rdi,rax
    0x200a899: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200a89e: mov    rdi,rax
    0x200a8a1: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x200a8a6: mov    r14,rax
    0x200a8a9: test   rbx,rbx
    0x200a8ac: je     200a946
    0x200a8b2: mov    rdi,rbx
    0x200a8b5: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200a8ba: mov    rcx,QWORD PTR [rax]
    0x200a8bd: mov    rdi,rax
    0x200a8c0: call   QWORD PTR [rcx]
    0x200a8c2: mov    rdi,rax
    0x200a8c5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200a8ca: mov    rbp,rax
    0x200a8cd: jmp    200a94d
    0x200a8cf: lea    r14,[rip+0xdf369b]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200a8d6: mov    rdi,r15
    0x200a8d9: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200a8de: mov    ebx,eax
    0x200a8e0: lea    rsi,[rip+0xdf3666]        # 2dfdf4d <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x41d>
    0x200a8e7: mov    eax,0x0
    0x200a8ec: mov    rdi,QWORD PTR [rsp+0x18]
    0x200a8f1: mov    edx,DWORD PTR [rsp+0x4]
    0x200a8f5: mov    ecx,r12d
    0x200a8f8: mov    r8,r13
    0x200a8fb: mov    r9,rbp
    0x200a8fe: push   rbx
    0x200a8ff: push   r14
    0x200a901: call   QWORD PTR [rsp+0x30]
    0x200a905: add    rsp,0x10
    0x200a909: jmp    200a97f
    0x200a90b: lea    rbp,[rip+0xdf365f]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200a912: mov    rdi,r15
    0x200a915: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200a91a: mov    ebx,eax
    0x200a91c: lea    rsi,[rip+0xdf362a]        # 2dfdf4d <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x41d>
    0x200a923: mov    eax,0x0
    0x200a928: mov    rdi,QWORD PTR [rsp+0x18]
    0x200a92d: mov    edx,DWORD PTR [rsp+0x4]
    0x200a931: mov    ecx,r12d
    0x200a934: mov    r8,r13
    0x200a937: mov    r9,r14
    0x200a93a: push   rbx
    0x200a93b: push   rbp
    0x200a93c: call   QWORD PTR [rsp+0x30]
    0x200a940: add    rsp,0x10
    0x200a944: jmp    200a97f
    0x200a946: lea    rbp,[rip+0xdf3624]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200a94d: mov    rdi,r15
    0x200a950: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200a955: mov    ebx,eax
    0x200a957: lea    rsi,[rip+0xdf35ef]        # 2dfdf4d <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x41d>
    0x200a95e: mov    eax,0x0
    0x200a963: mov    rdi,QWORD PTR [rsp+0x18]
    0x200a968: mov    edx,DWORD PTR [rsp+0x4]
    0x200a96c: mov    ecx,r12d
    0x200a96f: mov    r8,r13
    0x200a972: mov    r9,r14
    0x200a975: push   rbx
    0x200a976: push   rbp
    0x200a977: call   QWORD PTR [rsp+0x30]
    0x200a97b: add    rsp,0x10
    0x200a97f: mov    bpl,0x1
    0x200a982: mov    eax,ebp
    0x200a984: add    rsp,0xf8
    0x200a98b: pop    rbx
    0x200a98c: pop    r12
    0x200a98e: pop    r13
    0x200a990: pop    r14
    0x200a992: pop    r15
    0x200a994: pop    rbp
    0x200a995: ret
    0x200a996: mov    rbx,rax
    0x200a999: lea    rdi,[rsp+0x8]
    0x200a99e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a9a3: jmp    200a9a8
    0x200a9a5: mov    rbx,rax
    0x200a9a8: lea    rdi,[rsp+0x60]
    0x200a9ad: call   1fa3210 <std::__1::function<void (GameCore::DistrictTypes, unsigned int)>::~function()@plt>
    0x200a9b2: jmp    200a9f4
    0x200a9b4: mov    rbx,rax
    0x200a9b7: lea    rdi,[rsp+0x8]
    0x200a9bc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a9c1: jmp    200a9c6
    0x200a9c3: mov    rbx,rax
    0x200a9c6: lea    rdi,[rsp+0x90]
    0x200a9ce: call   1f47120 <std::__1::function<void (GameCore::BuildingTypes, unsigned int)>::~function()@plt>
    0x200a9d3: jmp    200a9f4
    0x200a9d5: mov    rbx,rax
    0x200a9d8: lea    rdi,[rsp+0x8]
    0x200a9dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200a9e2: jmp    200a9e7
    0x200a9e4: mov    rbx,rax
    0x200a9e7: lea    rdi,[rsp+0xc0]
    0x200a9ef: call   1fa8710 <std::__1::function<void (GameCore::Unit::Instance*, unsigned int)>::~function()@plt>
    0x200a9f4: mov    rdi,rbx
    0x200a9f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200a3b0";
}
// XP2 pending 0x200aa00
bool GameCore::AI::Control::UnitRequestContract::Update(const GameCore::AI::CityBuild & controller) {
    /* XP2 assembly
    0x200aa00: push   rbp
    0x200aa01: push   r15
    0x200aa03: push   r14
    0x200aa05: push   r13
    0x200aa07: push   r12
    0x200aa09: push   rbx
    0x200aa0a: sub    rsp,0x48
    0x200aa0e: mov    r14,rsi
    0x200aa11: mov    r13,rdi
    0x200aa14: lea    r15,[r13+0x188]
    0x200aa1b: mov    DWORD PTR [rsp],0xffffffff
    0x200aa22: mov    rbx,rsp
    0x200aa25: mov    rdi,r15
    0x200aa28: mov    rsi,rbx
    0x200aa2b: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200aa30: test   al,al
    0x200aa32: je     200aae7
    0x200aa38: mov    rdi,rbx
    0x200aa3b: mov    rsi,r13
    0x200aa3e: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200aa43: mov    r12d,DWORD PTR [r13+0x198]
    0x200aa4a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200aa4f: mov    rcx,QWORD PTR [rax]
    0x200aa52: lea    rsi,[r13+0x1c8]
    0x200aa59: mov    rdi,rax
    0x200aa5c: call   QWORD PTR [rcx+0x78]
    0x200aa5f: lea    rbp,[rsp+0x8]
    0x200aa64: mov    rdi,rbp
    0x200aa67: mov    rsi,r14
    0x200aa6a: mov    edx,r12d
    0x200aa6d: mov    rcx,rax
    0x200aa70: call   1e52ca0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::BuildingTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x200aa75: mov    rdi,rbx
    0x200aa78: mov    rsi,rbp
    0x200aa7b: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x200aa80: test   al,al
    0x200aa82: cmovne rbx,rbp
    0x200aa86: lea    rbp,[rsp+0x40]
    0x200aa8b: mov    rdi,rbp
    0x200aa8e: mov    rsi,rbx
    0x200aa91: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200aa96: mov    rdi,r13
    0x200aa99: mov    rsi,rbp
    0x200aa9c: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200aaa1: mov    rdi,r14
    0x200aaa4: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200aaa9: mov    rdi,rax
    0x200aaac: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200aab1: mov    rbx,rax
    0x200aab4: mov    ebp,DWORD PTR [r13+0x198]
    0x200aabb: lea    r12,[rsp+0x38]
    0x200aac0: xor    esi,esi
    0x200aac2: mov    rdi,r12
    0x200aac5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200aaca: mov    ecx,0xffffffff
    0x200aacf: mov    r8d,0xffffffff
    0x200aad5: mov    rdi,rbx
    0x200aad8: mov    esi,ebp
    0x200aada: mov    rdx,r12
    0x200aadd: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x200aae2: jmp    200ac5f
    0x200aae7: lea    rdi,[r13+0x170]
    0x200aaee: mov    DWORD PTR [rsp],0xffffffff
    0x200aaf5: mov    rbx,rsp
    0x200aaf8: mov    rsi,rbx
    0x200aafb: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200ab00: test   al,al
    0x200ab02: je     200ab93
    0x200ab08: mov    rdi,rbx
    0x200ab0b: mov    rsi,r13
    0x200ab0e: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200ab13: mov    edx,DWORD PTR [r13+0x180]
    0x200ab1a: lea    rbp,[rsp+0x8]
    0x200ab1f: mov    rdi,rbp
    0x200ab22: mov    rsi,r14
    0x200ab25: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x200ab2a: mov    rdi,rbx
    0x200ab2d: mov    rsi,rbp
    0x200ab30: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x200ab35: test   al,al
    0x200ab37: cmovne rbx,rbp
    0x200ab3b: lea    rbp,[rsp+0x30]
    0x200ab40: mov    rdi,rbp
    0x200ab43: mov    rsi,rbx
    0x200ab46: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200ab4b: mov    rdi,r13
    0x200ab4e: mov    rsi,rbp
    0x200ab51: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200ab56: mov    rdi,r14
    0x200ab59: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ab5e: mov    rdi,rax
    0x200ab61: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ab66: mov    rbx,rax
    0x200ab69: mov    ebp,DWORD PTR [r13+0x180]
    0x200ab70: lea    r12,[rsp+0x28]
    0x200ab75: xor    esi,esi
    0x200ab77: mov    rdi,r12
    0x200ab7a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200ab7f: xor    edx,edx
    0x200ab81: mov    rdi,rbx
    0x200ab84: mov    esi,ebp
    0x200ab86: mov    rcx,r12
    0x200ab89: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x200ab8e: jmp    200ac5f
    0x200ab93: lea    rdi,[r13+0x1a0]
    0x200ab9a: mov    DWORD PTR [rsp],0xffffffff
    0x200aba1: mov    r12,rsp
    0x200aba4: mov    rsi,r12
    0x200aba7: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200abac: test   al,al
    0x200abae: je     200ac69
    0x200abb4: mov    rdi,r12
    0x200abb7: mov    rsi,r13
    0x200abba: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200abbf: mov    ebx,DWORD PTR [r13+0x1b0]
    0x200abc6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200abcb: mov    rcx,QWORD PTR [rax]
    0x200abce: lea    rsi,[r13+0x1c8]
    0x200abd5: mov    rdi,rax
    0x200abd8: call   QWORD PTR [rcx+0x78]
    0x200abdb: lea    rbp,[rsp+0x8]
    0x200abe0: mov    rdi,rbp
    0x200abe3: mov    rsi,r14
    0x200abe6: mov    edx,ebx
    0x200abe8: mov    rcx,rax
    0x200abeb: call   1f11f10 <GameCore::AI::CityBuild::PresentValueOf(GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x200abf0: mov    rdi,r12
    0x200abf3: mov    rsi,rbp
    0x200abf6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x200abfb: test   al,al
    0x200abfd: cmovne r12,rbp
    0x200ac01: lea    rbx,[rsp+0x20]
    0x200ac06: mov    rdi,rbx
    0x200ac09: mov    rsi,r12
    0x200ac0c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x200ac11: mov    rdi,r13
    0x200ac14: mov    rsi,rbx
    0x200ac17: call   1e7d5b0 <GameCore::AI::Control::Contract::SetPresentValue(FixedPointT<8u>)@plt>
    0x200ac1c: mov    rdi,r14
    0x200ac1f: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ac24: mov    rdi,rax
    0x200ac27: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ac2c: mov    rbx,rax
    0x200ac2f: mov    ebp,DWORD PTR [r13+0x1b0]
    0x200ac36: lea    r12,[rsp+0x18]
    0x200ac3b: xor    esi,esi
    0x200ac3d: mov    rdi,r12
    0x200ac40: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200ac45: mov    edx,0xffffffff
    0x200ac4a: mov    ecx,0xffffffff
    0x200ac4f: xor    r9d,r9d
    0x200ac52: mov    rdi,rbx
    0x200ac55: mov    esi,ebp
    0x200ac57: mov    r8,r12
    0x200ac5a: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x200ac5f: mov    rdi,r13
    0x200ac62: mov    esi,eax
    0x200ac64: call   1e381a0 <GameCore::AI::Control::Contract::SetEstimate(int)@plt>
    0x200ac69: mov    DWORD PTR [rsp],0xffffffff
    0x200ac70: mov    rsi,rsp
    0x200ac73: mov    rdi,r15
    0x200ac76: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200ac7b: test   al,al
    0x200ac7d: je     200acb4
    0x200ac7f: mov    rdi,r14
    0x200ac82: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ac87: mov    rdi,rax
    0x200ac8a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ac8f: mov    rdi,rax
    0x200ac92: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x200ac97: mov    DWORD PTR [rsp+0x8],eax
    0x200ac9b: lea    rsi,[rsp+0x8]
    0x200aca0: mov    rdi,r15
    0x200aca3: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200aca8: mov    ecx,eax
    0x200acaa: mov    bl,0x1
    0x200acac: mov    al,0x1
    0x200acae: test   cl,cl
    0x200acb0: je     200acb6
    0x200acb2: jmp    200ad05
    0x200acb4: xor    ebx,ebx
    0x200acb6: add    r13,0x170
    0x200acbd: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x200acc5: lea    rsi,[rsp+0x14]
    0x200acca: mov    rdi,r13
    0x200accd: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200acd2: test   al,al
    0x200acd4: je     200ad01
    0x200acd6: mov    rdi,r14
    0x200acd9: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200acde: mov    rdi,rax
    0x200ace1: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ace6: mov    rdi,rax
    0x200ace9: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x200acee: mov    DWORD PTR [rsp+0x10],eax
    0x200acf2: lea    rsi,[rsp+0x10]
    0x200acf7: mov    rdi,r13
    0x200acfa: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200acff: jmp    200ad03
    0x200ad01: xor    eax,eax
    0x200ad03: test   bl,bl
    0x200ad05: xor    al,0x1
    0x200ad07: add    rsp,0x48
    0x200ad0b: pop    rbx
    0x200ad0c: pop    r12
    0x200ad0e: pop    r13
    0x200ad10: pop    r14
    0x200ad12: pop    r15
    0x200ad14: pop    rbp
    0x200ad15: ret
    */
    throw "TODO: reconstruct 0x200aa00";
}
// XP2 pending 0x200ad20
bool GameCore::AI::Control::UnitRequestContract::Validate(const GameCore::AI::CityBuild & controller) const {
    /* XP2 assembly
    0x200ad20: push   rbp
    0x200ad21: push   r15
    0x200ad23: push   r14
    0x200ad25: push   r13
    0x200ad27: push   r12
    0x200ad29: push   rbx
    0x200ad2a: sub    rsp,0xe8
    0x200ad31: mov    r14,rsi
    0x200ad34: mov    r15,rdi
    0x200ad37: lea    rdi,[r15+0x1d0]
    0x200ad3e: lea    rsi,[rip+0xdf337b]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200ad45: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200ad4a: test   al,al
    0x200ad4c: je     200ad6b
    0x200ad4e: mov    rdi,r14
    0x200ad51: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ad56: mov    rdi,rax
    0x200ad59: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x200ad5e: cmp    eax,DWORD PTR [r15+0x1e0]
    0x200ad65: jne    200b3fd
    0x200ad6b: lea    rdi,[r15+0x188]
    0x200ad72: mov    DWORD PTR [rsp+0x48],0xffffffff
    0x200ad7a: lea    rsi,[rsp+0x48]
    0x200ad7f: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200ad84: test   al,al
    0x200ad86: je     200aef9
    0x200ad8c: mov    rdi,r14
    0x200ad8f: call   1e0c250 <GameCore::AI::CityBuild::DefensiveBuildsOnly() const@plt>
    0x200ad94: test   al,al
    0x200ad96: je     200addc
    0x200ad98: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200ad9d: mov    esi,DWORD PTR [r15+0x198]
    0x200ada4: mov    rdi,rax
    0x200ada7: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200adac: mov    rdi,rax
    0x200adaf: call   1f20170 <GameCore::Definition::Building::GetDefenseModifier() const@plt>
    0x200adb4: test   eax,eax
    0x200adb6: jne    200addc
    0x200adb8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200adbd: mov    esi,DWORD PTR [r15+0x198]
    0x200adc4: mov    rdi,rax
    0x200adc7: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200adcc: mov    rdi,rax
    0x200adcf: call   1e54180 <GameCore::Definition::Building::GetOuterDefenseStrength() const@plt>
    0x200add4: test   eax,eax
    0x200add6: je     200b3fd
    0x200addc: mov    rdi,r15
    0x200addf: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200ade4: cmp    eax,0x5
    0x200ade7: jne    200ae0e
    0x200ade9: mov    rdi,r14
    0x200adec: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200adf1: mov    rdi,rax
    0x200adf4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200adf9: mov    rdi,rax
    0x200adfc: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x200ae01: cmp    eax,DWORD PTR [r15+0x198]
    0x200ae08: jne    200b3fd
    0x200ae0e: mov    rdi,r15
    0x200ae11: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200ae16: test   eax,eax
    0x200ae18: jle    200ae6f
    0x200ae1a: mov    rdi,r14
    0x200ae1d: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ae22: mov    rdi,rax
    0x200ae25: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ae2a: mov    r12,rax
    0x200ae2d: mov    ebp,DWORD PTR [r15+0x198]
    0x200ae34: lea    r13,[rsp+0x40]
    0x200ae39: xor    ebx,ebx
    0x200ae3b: xor    esi,esi
    0x200ae3d: mov    rdi,r13
    0x200ae40: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200ae45: mov    ecx,0xffffffff
    0x200ae4a: mov    r8d,0xffffffff
    0x200ae50: mov    rdi,r12
    0x200ae53: mov    esi,ebp
    0x200ae55: mov    rdx,r13
    0x200ae58: call   1e316c0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::BuildingTypes, FixedPointT<8u>, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x200ae5d: mov    ebp,eax
    0x200ae5f: mov    rdi,r15
    0x200ae62: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200ae67: cmp    ebp,eax
    0x200ae69: jg     200b3ff
    0x200ae6f: lea    rbx,[rsp+0x48]
    0x200ae74: mov    rdi,rbx
    0x200ae77: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x200ae7c: mov    rdi,r14
    0x200ae7f: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200ae84: mov    rdi,rax
    0x200ae87: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200ae8c: mov    esi,DWORD PTR [r15+0x198]
    0x200ae93: mov    DWORD PTR [rsp+0x8],0x0
    0x200ae9b: mov    DWORD PTR [rsp],0x0
    0x200aea2: xor    ecx,ecx
    0x200aea4: xor    r8d,r8d
    0x200aea7: xor    r9d,r9d
    0x200aeaa: mov    rdi,rax
    0x200aead: mov    rdx,rbx
    0x200aeb0: call   1efe120 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, GameCore::Requirements::Results&, bool, bool, bool, bool, bool) const@plt>
    0x200aeb5: mov    rdi,r15
    0x200aeb8: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200aebd: mov    bl,0x1
    0x200aebf: cmp    eax,0x7
    0x200aec2: je     200b3ff
    0x200aec8: cmp    BYTE PTR [rsp+0x49],0x0
    0x200aecd: jne    200b3fd
    0x200aed3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200aed8: mov    esi,DWORD PTR [r15+0x198]
    0x200aedf: mov    rdi,rax
    0x200aee2: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200aee7: mov    rdi,rax
    0x200aeea: call   1edf210 <GameCore::Definition::Building::IsMustPurchase() const@plt>
    0x200aeef: mov    ebx,eax
    0x200aef1: xor    bl,0x1
    0x200aef4: jmp    200b3ff
    0x200aef9: lea    rdi,[r15+0x1a0]
    0x200af00: mov    DWORD PTR [rsp+0x48],0xffffffff
    0x200af08: lea    rsi,[rsp+0x48]
    0x200af0d: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200af12: test   al,al
    0x200af14: je     200b091
    0x200af1a: mov    rdi,r14
    0x200af1d: call   1e0c250 <GameCore::AI::CityBuild::DefensiveBuildsOnly() const@plt>
    0x200af22: test   al,al
    0x200af24: je     200af8f
    0x200af26: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200af2b: mov    esi,DWORD PTR [r15+0x1b0]
    0x200af32: mov    rdi,rax
    0x200af35: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200af3a: lea    rbx,[rsp+0x48]
    0x200af3f: mov    rdi,rbx
    0x200af42: mov    rsi,rax
    0x200af45: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x200af4a: mov    rdi,rbx
    0x200af4d: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x200af52: test   al,al
    0x200af54: je     200b3fd
    0x200af5a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200af5f: mov    esi,DWORD PTR [r15+0x1b0]
    0x200af66: mov    rdi,rax
    0x200af69: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200af6e: lea    rbx,[rsp+0x10]
    0x200af73: mov    rdi,rbx
    0x200af76: mov    rsi,rax
    0x200af79: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x200af7e: mov    rdi,rbx
    0x200af81: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x200af86: cmp    DWORD PTR [rax],0x0
    0x200af89: je     200b3fd
    0x200af8f: mov    rdi,r15
    0x200af92: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200af97: cmp    eax,0x5
    0x200af9a: jne    200afc1
    0x200af9c: mov    rdi,r14
    0x200af9f: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200afa4: mov    rdi,rax
    0x200afa7: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200afac: mov    rdi,rax
    0x200afaf: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x200afb4: cmp    eax,DWORD PTR [r15+0x1b0]
    0x200afbb: jne    200b3fd
    0x200afc1: mov    rdi,r15
    0x200afc4: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200afc9: test   eax,eax
    0x200afcb: jle    200b024
    0x200afcd: mov    rdi,r14
    0x200afd0: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200afd5: mov    rdi,rax
    0x200afd8: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200afdd: mov    r12,rax
    0x200afe0: mov    ebp,DWORD PTR [r15+0x1b0]
    0x200afe7: lea    r13,[rsp+0x38]
    0x200afec: xor    ebx,ebx
    0x200afee: xor    esi,esi
    0x200aff0: mov    rdi,r13
    0x200aff3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200aff8: mov    edx,0xffffffff
    0x200affd: mov    ecx,0xffffffff
    0x200b002: xor    r9d,r9d
    0x200b005: mov    rdi,r12
    0x200b008: mov    esi,ebp
    0x200b00a: mov    r8,r13
    0x200b00d: call   1f4a9f0 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes, FixedPointT<8u>, GameCore::Map::Plot::Instance const*) const@plt>
    0x200b012: mov    ebp,eax
    0x200b014: mov    rdi,r15
    0x200b017: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200b01c: cmp    ebp,eax
    0x200b01e: jg     200b3ff
    0x200b024: lea    rbx,[rsp+0x48]
    0x200b029: mov    rdi,rbx
    0x200b02c: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x200b031: mov    rdi,r14
    0x200b034: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b039: mov    rdi,rax
    0x200b03c: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200b041: mov    esi,DWORD PTR [r15+0x1b0]
    0x200b048: lea    rdx,[r15+0x1c8]
    0x200b04f: mov    DWORD PTR [rsp],0x0
    0x200b056: xor    r8d,r8d
    0x200b059: xor    r9d,r9d
    0x200b05c: mov    rdi,rax
    0x200b05f: mov    rcx,rbx
    0x200b062: call   1fa5290 <GameCore::City::BuildQueue::CanZone(GameCore::DistrictTypes, GameCore::PlotCoord const&, GameCore::Requirements::Results&, bool, bool, bool) const@plt>
    0x200b067: mov    rdi,r15
    0x200b06a: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200b06f: mov    bl,0x1
    0x200b071: cmp    eax,0x7
    0x200b074: je     200b3ff
    0x200b07a: cmp    BYTE PTR [rsp+0x49],0x0
    0x200b07f: sete   al
    0x200b082: cmp    DWORD PTR [rsp+0x68],0x0
    0x200b087: sete   bl
    0x200b08a: and    bl,al
    0x200b08c: jmp    200b3ff
    0x200b091: lea    rdi,[r15+0x170]
    0x200b098: mov    DWORD PTR [rsp+0x48],0xffffffff
    0x200b0a0: lea    rsi,[rsp+0x48]
    0x200b0a5: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b0aa: test   al,al
    0x200b0ac: je     200b3fd
    0x200b0b2: mov    rdi,r15
    0x200b0b5: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200b0ba: cmp    eax,0x2
    0x200b0bd: jne    200b104
    0x200b0bf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b0c4: mov    esi,DWORD PTR [r15+0x180]
    0x200b0cb: mov    rdi,rax
    0x200b0ce: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b0d3: mov    rdi,rax
    0x200b0d6: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x200b0db: test   eax,eax
    0x200b0dd: jne    200b104
    0x200b0df: mov    rdi,r14
    0x200b0e2: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b0e7: mov    rdi,rax
    0x200b0ea: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200b0ef: mov    rdi,rax
    0x200b0f2: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x200b0f7: cmp    eax,DWORD PTR [r15+0x180]
    0x200b0fe: je     200b3fd
    0x200b104: mov    rdi,r14
    0x200b107: call   1e0c250 <GameCore::AI::CityBuild::DefensiveBuildsOnly() const@plt>
    0x200b10c: test   al,al
    0x200b10e: je     200b199
    0x200b114: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b119: mov    esi,DWORD PTR [r15+0x180]
    0x200b120: mov    rdi,rax
    0x200b123: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b128: mov    rdi,rax
    0x200b12b: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x200b130: test   eax,eax
    0x200b132: je     200b3fd
    0x200b138: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b13d: mov    esi,DWORD PTR [r15+0x180]
    0x200b144: mov    rdi,rax
    0x200b147: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b14c: mov    rdi,rax
    0x200b14f: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x200b154: test   eax,eax
    0x200b156: jg     200b3fd
    0x200b15c: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x200b161: mov    rbx,rax
    0x200b164: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b169: mov    esi,DWORD PTR [r15+0x180]
    0x200b170: mov    rdi,rax
    0x200b173: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b178: mov    rdi,rax
    0x200b17b: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x200b180: lea    rdx,[rip+0xf560a6]        # 2f6122d <Serialization::CurrentVersion+0x5d>
    0x200b187: mov    rdi,rbx
    0x200b18a: mov    esi,eax
    0x200b18c: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x200b191: test   al,al
    0x200b193: jne    200b3fd
    0x200b199: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b19e: mov    esi,DWORD PTR [r15+0x180]
    0x200b1a5: mov    rdi,rax
    0x200b1a8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b1ad: mov    rdi,rax
    0x200b1b0: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x200b1b5: mov    edi,eax
    0x200b1b7: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x200b1bc: test   eax,eax
    0x200b1be: jne    200b348
    0x200b1c4: mov    rdi,r14
    0x200b1c7: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b1cc: mov    rdi,rax
    0x200b1cf: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x200b1d4: lea    r12,[rsp+0x48]
    0x200b1d9: mov    rdi,r12
    0x200b1dc: mov    rsi,rax
    0x200b1df: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x200b1e4: mov    BYTE PTR [rsp+0x10],0x0
    0x200b1e9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200b1ee: mov    rbp,rax
    0x200b1f1: lea    rbx,[rsp+0xb0]
    0x200b1f9: lea    rsi,[rsp+0x10]
    0x200b1fe: mov    rdi,rbx
    0x200b201: call   200b460 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Control::UnitRequestContract::Validate(GameCore::AI::CityBuild const&) const::$_0, void>(GameCore::AI::Control::UnitRequestContract::Validate(GameCore::AI::CityBuild const&) const::$_0)>
    0x200b206: mov    edx,0x1
    0x200b20b: mov    rdi,rbp
    0x200b20e: mov    rsi,r12
    0x200b211: mov    rcx,rbx
    0x200b214: call   1f5d740 <GameCore::Map::IInstance::IterateNeighbors(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x200b219: lea    rdi,[rsp+0xb0]
    0x200b221: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x200b226: cmp    BYTE PTR [rsp+0x10],0x0
    0x200b22b: jne    200b348
    0x200b231: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200b236: mov    r13,rax
    0x200b239: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200b23e: mov    rbx,rax
    0x200b241: mov    rdi,r14
    0x200b244: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b249: mov    rdi,rax
    0x200b24c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200b251: mov    rdi,rbx
    0x200b254: mov    esi,eax
    0x200b256: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b25b: mov    rdi,rax
    0x200b25e: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x200b263: mov    QWORD PTR [rsp+0x28],rax
    0x200b268: mov    rdi,r14
    0x200b26b: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b270: mov    rdi,rax
    0x200b273: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x200b278: mov    rbp,rax
    0x200b27b: mov    rdi,rbp
    0x200b27e: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x200b283: mov    rbx,rax
    0x200b286: mov    rdi,rbp
    0x200b289: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x200b28e: mov    rbp,rax
    0x200b291: cmp    rbx,rbp
    0x200b294: je     200b33d
    0x200b29a: mov    QWORD PTR [rsp+0x18],r13
    0x200b29f: mov    esi,DWORD PTR [rbx]
    0x200b2a1: mov    rdi,QWORD PTR [rsp+0x28]
    0x200b2a6: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x200b2ab: mov    r12,rax
    0x200b2ae: test   r12,r12
    0x200b2b1: je     200b330
    0x200b2b3: mov    rdi,r12
    0x200b2b6: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x200b2bb: test   al,al
    0x200b2bd: je     200b330
    0x200b2bf: mov    rdi,r12
    0x200b2c2: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x200b2c7: mov    rdi,r13
    0x200b2ca: mov    esi,eax
    0x200b2cc: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200b2d1: mov    rdi,rax
    0x200b2d4: call   1e97070 <GameCore::Definition::District::GetMilitaryDomainHash() const@plt>
    0x200b2d9: mov    edi,eax
    0x200b2db: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x200b2e0: test   eax,eax
    0x200b2e2: jne    200b330
    0x200b2e4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x200b2e9: mov    r13,rax
    0x200b2ec: mov    rax,QWORD PTR [r13+0x0]
    0x200b2f0: mov    rax,QWORD PTR [rax+0x78]
    0x200b2f4: mov    QWORD PTR [rsp+0x20],rax
    0x200b2f9: mov    rdi,r12
    0x200b2fc: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x200b301: mov    rdi,r13
    0x200b304: mov    r13,QWORD PTR [rsp+0x18]
    0x200b309: mov    rsi,rax
    0x200b30c: call   QWORD PTR [rsp+0x20]
    0x200b310: mov    r12,rax
    0x200b313: mov    rdi,r12
    0x200b316: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x200b31b: test   al,al
    0x200b31d: je     200b330
    0x200b31f: mov    rdi,r12
    0x200b322: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x200b327: test   al,al
    0x200b329: jne    200b330
    0x200b32b: mov    BYTE PTR [rsp+0x10],0x1
    0x200b330: add    rbx,0x4
    0x200b334: cmp    rbp,rbx
    0x200b337: jne    200b29f
    0x200b33d: cmp    BYTE PTR [rsp+0x10],0x0
    0x200b342: je     200b3fd
    0x200b348: mov    rdi,r15
    0x200b34b: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200b350: cmp    eax,0x5
    0x200b353: jne    200b37a
    0x200b355: mov    rdi,r14
    0x200b358: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b35d: mov    rdi,rax
    0x200b360: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200b365: mov    rdi,rax
    0x200b368: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x200b36d: cmp    eax,DWORD PTR [r15+0x180]
    0x200b374: jne    200b3fd
    0x200b37a: mov    rdi,r15
    0x200b37d: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200b382: test   eax,eax
    0x200b384: jle    200b3ce
    0x200b386: mov    rdi,r14
    0x200b389: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b38e: mov    rdi,rax
    0x200b391: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200b396: mov    r12,rax
    0x200b399: mov    ebp,DWORD PTR [r15+0x180]
    0x200b3a0: lea    r13,[rsp+0x30]
    0x200b3a5: xor    ebx,ebx
    0x200b3a7: xor    esi,esi
    0x200b3a9: mov    rdi,r13
    0x200b3ac: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x200b3b1: xor    edx,edx
    0x200b3b3: mov    rdi,r12
    0x200b3b6: mov    esi,ebp
    0x200b3b8: mov    rcx,r13
    0x200b3bb: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x200b3c0: mov    ebp,eax
    0x200b3c2: mov    rdi,r15
    0x200b3c5: call   1f386a0 <GameCore::AI::Control::Contract::GetTimeLimit() const@plt>
    0x200b3ca: cmp    ebp,eax
    0x200b3cc: jg     200b3ff
    0x200b3ce: mov    rdi,r15
    0x200b3d1: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200b3d6: mov    bl,0x1
    0x200b3d8: cmp    eax,0x7
    0x200b3db: je     200b3ff
    0x200b3dd: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b3e2: mov    esi,DWORD PTR [r15+0x180]
    0x200b3e9: mov    rdi,rax
    0x200b3ec: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b3f1: mov    rdi,rax
    0x200b3f4: call   1eed5a0 <GameCore::Definition::Unit::IsMustPurchase() const@plt>
    0x200b3f9: test   al,al
    0x200b3fb: je     200b413
    0x200b3fd: xor    ebx,ebx
    0x200b3ff: mov    eax,ebx
    0x200b401: add    rsp,0xe8
    0x200b408: pop    rbx
    0x200b409: pop    r12
    0x200b40b: pop    r13
    0x200b40d: pop    r14
    0x200b40f: pop    r15
    0x200b411: pop    rbp
    0x200b412: ret
    0x200b413: mov    rdi,r14
    0x200b416: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200b41b: mov    rdi,rax
    0x200b41e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x200b423: mov    esi,DWORD PTR [r15+0x180]
    0x200b42a: mov    DWORD PTR [rsp],0x0
    0x200b431: xor    edx,edx
    0x200b433: xor    ecx,ecx
    0x200b435: xor    r8d,r8d
    0x200b438: xor    r9d,r9d
    0x200b43b: mov    rdi,rax
    0x200b43e: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x200b443: mov    ebx,eax
    0x200b445: jmp    200b3ff
    0x200b447: mov    rbx,rax
    0x200b44a: lea    rdi,[rsp+0xb0]
    0x200b452: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x200b457: mov    rdi,rbx
    0x200b45a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200ad20";
}
// XP2 pending 0x200b480
bool GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200b480: push   rbp
    0x200b481: push   r15
    0x200b483: push   r14
    0x200b485: push   r13
    0x200b487: push   r12
    0x200b489: push   rbx
    0x200b48a: sub    rsp,0x28
    0x200b48e: mov    r12,rsi
    0x200b491: mov    rbx,rdi
    0x200b494: lea    rbp,[rbx+0x170]
    0x200b49b: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b4a3: lea    rsi,[rsp+0x8]
    0x200b4a8: mov    rdi,rbp
    0x200b4ab: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b4b0: test   al,al
    0x200b4b2: je     200b4f9
    0x200b4b4: lea    rdi,[rbx+0x1d0]
    0x200b4bb: lea    rsi,[rip+0xdf2bfe]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b4c2: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b4c7: test   al,al
    0x200b4c9: je     200b565
    0x200b4cf: mov    rdi,r12
    0x200b4d2: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b4d7: mov    edi,eax
    0x200b4d9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b4de: mov    rdi,rax
    0x200b4e1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b4e6: mov    esi,DWORD PTR [rbx+0x1e0]
    0x200b4ec: mov    rdi,rax
    0x200b4ef: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b4f4: mov    rsi,rax
    0x200b4f7: jmp    200b567
    0x200b4f9: lea    rbp,[rbx+0x188]
    0x200b500: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b508: lea    rsi,[rsp+0x8]
    0x200b50d: mov    rdi,rbp
    0x200b510: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b515: test   al,al
    0x200b517: je     200b76e
    0x200b51d: lea    rdi,[rbx+0x1d0]
    0x200b524: lea    rsi,[rip+0xdf2b95]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b52b: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b530: test   al,al
    0x200b532: je     200b676
    0x200b538: mov    rdi,r12
    0x200b53b: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b540: mov    edi,eax
    0x200b542: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b547: mov    rdi,rax
    0x200b54a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b54f: mov    esi,DWORD PTR [rbx+0x1e0]
    0x200b555: mov    rdi,rax
    0x200b558: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b55d: mov    rsi,rax
    0x200b560: jmp    200b678
    0x200b565: xor    esi,esi
    0x200b567: mov    edx,DWORD PTR [rbx+0x180]
    0x200b56d: xor    r14d,r14d
    0x200b570: xor    ecx,ecx
    0x200b572: mov    rdi,r12
    0x200b575: call   1e21960 <GameCore::AI::Economic::TryPurchaseUnit(GameCore::City::Instance*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)@plt>
    0x200b57a: test   al,al
    0x200b57c: je     200b771
    0x200b582: mov    esi,0x7
    0x200b587: mov    rdi,rbx
    0x200b58a: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200b58f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200b594: mov    rcx,QWORD PTR [rax]
    0x200b597: mov    esi,0xcbf885ac
    0x200b59c: mov    rdi,rax
    0x200b59f: call   QWORD PTR [rcx+0x48]
    0x200b5a2: mov    r15,rax
    0x200b5a5: mov    r14b,0x1
    0x200b5a8: test   r15,r15
    0x200b5ab: je     200b771
    0x200b5b1: mov    rdi,r12
    0x200b5b4: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b5b9: mov    edi,eax
    0x200b5bb: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b5c0: mov    rdi,rax
    0x200b5c3: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200b5c8: mov    r13,rax
    0x200b5cb: mov    rdi,rbx
    0x200b5ce: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200b5d3: mov    rdi,r13
    0x200b5d6: mov    esi,eax
    0x200b5d8: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200b5dd: mov    r13,rax
    0x200b5e0: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b5e8: lea    rsi,[rsp+0x8]
    0x200b5ed: mov    rdi,rbp
    0x200b5f0: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b5f5: test   al,al
    0x200b5f7: je     200b771
    0x200b5fd: mov    rax,QWORD PTR [r15]
    0x200b600: mov    rax,QWORD PTR [rax+0x10]
    0x200b604: mov    QWORD PTR [rsp+0x10],rax
    0x200b609: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200b60e: mov    rdi,rax
    0x200b611: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200b616: mov    DWORD PTR [rsp+0xc],eax
    0x200b61a: mov    rdi,r12
    0x200b61d: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b622: mov    ebp,eax
    0x200b624: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b629: mov    esi,DWORD PTR [rbx+0x180]
    0x200b62f: mov    rdi,rax
    0x200b632: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b637: mov    rdi,rax
    0x200b63a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200b63f: test   r13,r13
    0x200b642: mov    DWORD PTR [rsp+0x20],ebp
    0x200b646: mov    QWORD PTR [rsp+0x18],rax
    0x200b64b: je     200b783
    0x200b651: mov    r12d,DWORD PTR [rsp+0xc]
    0x200b656: mov    rdi,r13
    0x200b659: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200b65e: mov    rcx,QWORD PTR [rax]
    0x200b661: mov    rdi,rax
    0x200b664: call   QWORD PTR [rcx]
    0x200b666: mov    rdi,rax
    0x200b669: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200b66e: mov    r13,rax
    0x200b671: jmp    200b78f
    0x200b676: xor    esi,esi
    0x200b678: mov    edx,DWORD PTR [rbx+0x198]
    0x200b67e: mov    rdi,r12
    0x200b681: call   1e7f070 <GameCore::AI::Economic::TryPurchaseBuilding(GameCore::City::Instance*, GameCore::BuildingTypes)@plt>
    0x200b686: test   al,al
    0x200b688: je     200b76e
    0x200b68e: mov    esi,0x7
    0x200b693: mov    rdi,rbx
    0x200b696: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200b69b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200b6a0: mov    rcx,QWORD PTR [rax]
    0x200b6a3: mov    esi,0xcbf885ac
    0x200b6a8: mov    rdi,rax
    0x200b6ab: call   QWORD PTR [rcx+0x48]
    0x200b6ae: mov    r15,rax
    0x200b6b1: mov    r14b,0x1
    0x200b6b4: test   r15,r15
    0x200b6b7: je     200b771
    0x200b6bd: mov    rdi,r12
    0x200b6c0: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b6c5: mov    edi,eax
    0x200b6c7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b6cc: mov    rdi,rax
    0x200b6cf: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200b6d4: mov    r13,rax
    0x200b6d7: mov    rdi,rbx
    0x200b6da: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200b6df: mov    rdi,r13
    0x200b6e2: mov    esi,eax
    0x200b6e4: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200b6e9: mov    r13,rax
    0x200b6ec: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b6f4: lea    rsi,[rsp+0x8]
    0x200b6f9: mov    rdi,rbp
    0x200b6fc: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b701: test   al,al
    0x200b703: je     200b771
    0x200b705: mov    rax,QWORD PTR [r15]
    0x200b708: mov    rax,QWORD PTR [rax+0x10]
    0x200b70c: mov    QWORD PTR [rsp+0x20],rax
    0x200b711: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200b716: mov    rdi,rax
    0x200b719: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200b71e: mov    DWORD PTR [rsp+0x18],eax
    0x200b722: mov    rdi,r12
    0x200b725: call   1f06fb0 <GameCore::AI::Economic::GetOwner() const@plt>
    0x200b72a: mov    DWORD PTR [rsp+0x10],eax
    0x200b72e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b733: mov    esi,DWORD PTR [rbx+0x198]
    0x200b739: mov    rdi,rax
    0x200b73c: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b741: mov    rdi,rax
    0x200b744: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200b749: mov    r12,rax
    0x200b74c: test   r13,r13
    0x200b74f: je     200b7be
    0x200b751: mov    rdi,r13
    0x200b754: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200b759: mov    rcx,QWORD PTR [rax]
    0x200b75c: mov    rdi,rax
    0x200b75f: call   QWORD PTR [rcx]
    0x200b761: mov    rdi,rax
    0x200b764: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200b769: mov    rbp,rax
    0x200b76c: jmp    200b7c5
    0x200b76e: xor    r14d,r14d
    0x200b771: mov    eax,r14d
    0x200b774: add    rsp,0x28
    0x200b778: pop    rbx
    0x200b779: pop    r12
    0x200b77b: pop    r13
    0x200b77d: pop    r14
    0x200b77f: pop    r15
    0x200b781: pop    rbp
    0x200b782: ret
    0x200b783: mov    r12d,DWORD PTR [rsp+0xc]
    0x200b788: lea    r13,[rip+0xdf27e2]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200b78f: mov    rbp,QWORD PTR [rsp+0x10]
    0x200b794: mov    rdi,rbx
    0x200b797: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200b79c: mov    DWORD PTR [rsp],eax
    0x200b79f: lea    rsi,[rip+0xdf27d3]        # 2dfdf79 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x449>
    0x200b7a6: xor    eax,eax
    0x200b7a8: mov    rdi,r15
    0x200b7ab: mov    edx,r12d
    0x200b7ae: mov    ecx,DWORD PTR [rsp+0x20]
    0x200b7b2: mov    r8,QWORD PTR [rsp+0x18]
    0x200b7b7: mov    r9,r13
    0x200b7ba: call   rbp
    0x200b7bc: jmp    200b771
    0x200b7be: lea    rbp,[rip+0xdf27ac]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200b7c5: mov    rdi,rbx
    0x200b7c8: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200b7cd: mov    DWORD PTR [rsp],eax
    0x200b7d0: lea    rsi,[rip+0xdf27a2]        # 2dfdf79 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x449>
    0x200b7d7: xor    eax,eax
    0x200b7d9: mov    rdi,r15
    0x200b7dc: mov    edx,DWORD PTR [rsp+0x18]
    0x200b7e0: mov    ecx,DWORD PTR [rsp+0x10]
    0x200b7e4: mov    r8,r12
    0x200b7e7: mov    r9,rbp
    0x200b7ea: call   QWORD PTR [rsp+0x20]
    0x200b7ee: jmp    200b771
    */
    throw "TODO: reconstruct 0x200b480";
}
// XP2 pending 0x200b7f0
bool GameCore::AI::Control::UnitRequestContract::Update(const GameCore::AI::Economic & controller) {
    /* XP2 assembly
    0x200b7f0: mov    al,0x1
    0x200b7f2: ret
    */
    throw "TODO: reconstruct 0x200b7f0";
}
// XP2 pending 0x200b800
bool GameCore::AI::Control::UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    /* XP2 assembly
    0x200b800: push   rbx
    0x200b801: sub    rsp,0x10
    0x200b805: mov    rbx,rdi
    0x200b808: lea    rdi,[rbx+0x1a0]
    0x200b80f: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200b817: lea    rsi,[rsp+0xc]
    0x200b81c: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200b821: test   al,al
    0x200b823: je     200b82c
    0x200b825: xor    eax,eax
    0x200b827: jmp    200b8c5
    0x200b82c: lea    rdi,[rbx+0x170]
    0x200b833: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200b83b: lea    rsi,[rsp+0x8]
    0x200b840: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b845: test   al,al
    0x200b847: je     200b866
    0x200b849: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200b84e: mov    esi,DWORD PTR [rbx+0x180]
    0x200b854: mov    rdi,rax
    0x200b857: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200b85c: mov    rdi,rax
    0x200b85f: call   1f98ca0 <GameCore::Definition::Unit::GetPurchaseYieldHash() const@plt>
    0x200b864: jmp    200b8bd
    0x200b866: lea    rdi,[rbx+0x188]
    0x200b86d: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x200b875: lea    rsi,[rsp+0x4]
    0x200b87a: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b87f: test   al,al
    0x200b881: je     200b825
    0x200b883: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b888: mov    esi,DWORD PTR [rbx+0x198]
    0x200b88e: mov    rdi,rax
    0x200b891: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b896: mov    rdi,rax
    0x200b899: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x200b89e: test   al,al
    0x200b8a0: jne    200b825
    0x200b8a2: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200b8a7: mov    esi,DWORD PTR [rbx+0x198]
    0x200b8ad: mov    rdi,rax
    0x200b8b0: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200b8b5: mov    rdi,rax
    0x200b8b8: call   1ef1f30 <GameCore::Definition::Building::GetPurchaseYieldHash() const@plt>
    0x200b8bd: cmp    eax,0xb761634a
    0x200b8c2: sete   al
    0x200b8c5: add    rsp,0x10
    0x200b8c9: pop    rbx
    0x200b8ca: ret
    */
    throw "TODO: reconstruct 0x200b800";
}
// XP2 pending 0x200b8d0
bool GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Religious & controller) {
    /* XP2 assembly
    0x200b8d0: push   rbp
    0x200b8d1: push   r15
    0x200b8d3: push   r14
    0x200b8d5: push   r13
    0x200b8d7: push   r12
    0x200b8d9: push   rbx
    0x200b8da: sub    rsp,0x78
    0x200b8de: mov    r14,rsi
    0x200b8e1: mov    r13,rdi
    0x200b8e4: lea    r15,[r13+0x170]
    0x200b8eb: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200b8f3: lea    rsi,[rsp+0x10]
    0x200b8f8: mov    rdi,r15
    0x200b8fb: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200b900: test   al,al
    0x200b902: je     200b952
    0x200b904: mov    rdi,r14
    0x200b907: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200b90c: mov    edi,eax
    0x200b90e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b913: mov    rbp,rax
    0x200b916: lea    rdi,[r13+0x1d0]
    0x200b91d: lea    rsi,[rip+0xdf279c]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b924: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b929: test   al,al
    0x200b92b: mov    QWORD PTR [rsp+0x20],r15
    0x200b930: je     200b9bc
    0x200b936: mov    rdi,rbp
    0x200b939: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b93e: mov    esi,DWORD PTR [r13+0x1e0]
    0x200b945: mov    rdi,rax
    0x200b948: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b94d: mov    r12,rax
    0x200b950: jmp    200b9bf
    0x200b952: lea    rdi,[r13+0x188]
    0x200b959: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200b961: lea    rsi,[rsp+0x10]
    0x200b966: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200b96b: test   al,al
    0x200b96d: je     200bc59
    0x200b973: lea    rdi,[r13+0x1d0]
    0x200b97a: lea    rsi,[rip+0xdf273f]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x200b981: call   1f21ab0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator!=(unsigned int const&) const@plt>
    0x200b986: test   al,al
    0x200b988: je     200bb5b
    0x200b98e: mov    rdi,r14
    0x200b991: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200b996: mov    edi,eax
    0x200b998: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200b99d: mov    rdi,rax
    0x200b9a0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200b9a5: mov    esi,DWORD PTR [r13+0x1e0]
    0x200b9ac: mov    rdi,rax
    0x200b9af: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x200b9b4: mov    rsi,rax
    0x200b9b7: jmp    200bb5d
    0x200b9bc: xor    r12d,r12d
    0x200b9bf: lea    rdi,[rsp+0x10]
    0x200b9c4: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x200b9c9: mov    rdi,rbp
    0x200b9cc: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200b9d1: mov    rbx,rax
    0x200b9d4: lea    r15,[rsp+0x40]
    0x200b9d9: mov    rdi,r15
    0x200b9dc: mov    rsi,r13
    0x200b9df: call   200bd20 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Religious&)::$_1, void>(GameCore::AI::Control::UnitRequestContract::Execute(GameCore::AI::Religious&)::$_1)>
    0x200b9e4: lea    rsi,[rbx+0x60]
    0x200b9e8: lea    rdi,[rsp+0x30]
    0x200b9ed: mov    rdx,r15
    0x200b9f0: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x200b9f5: lea    rdi,[rsp+0x10]
    0x200b9fa: lea    rsi,[rsp+0x30]
    0x200b9ff: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x200ba04: lea    rdi,[rsp+0x30]
    0x200ba09: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200ba0e: lea    rdi,[rsp+0x40]
    0x200ba13: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x200ba18: mov    edx,DWORD PTR [r13+0x180]
    0x200ba1f: xor    ecx,ecx
    0x200ba21: mov    rdi,r14
    0x200ba24: mov    rsi,r12
    0x200ba27: call   1fa3220 <GameCore::AI::Religious::TryPurchaseUnit(GameCore::City::Instance*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)@plt>
    0x200ba2c: test   al,al
    0x200ba2e: je     200bb34
    0x200ba34: mov    esi,0x7
    0x200ba39: mov    rdi,r13
    0x200ba3c: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200ba41: mov    rdi,rbp
    0x200ba44: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200ba49: lea    rdi,[rax+0x60]
    0x200ba4d: lea    rsi,[rsp+0x10]
    0x200ba52: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x200ba57: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200ba5c: mov    rcx,QWORD PTR [rax]
    0x200ba5f: mov    esi,0xcbf885ac
    0x200ba64: mov    rdi,rax
    0x200ba67: call   QWORD PTR [rcx+0x48]
    0x200ba6a: mov    r12,rax
    0x200ba6d: test   r12,r12
    0x200ba70: je     200bc8b
    0x200ba76: mov    rdi,r14
    0x200ba79: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200ba7e: mov    edi,eax
    0x200ba80: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200ba85: mov    rdi,rax
    0x200ba88: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200ba8d: mov    rbx,rax
    0x200ba90: mov    rdi,r13
    0x200ba93: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200ba98: mov    rdi,rbx
    0x200ba9b: mov    esi,eax
    0x200ba9d: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200baa2: mov    rbp,rax
    0x200baa5: mov    DWORD PTR [rsp+0x30],0xffffffff
    0x200baad: lea    rsi,[rsp+0x30]
    0x200bab2: mov    rdi,QWORD PTR [rsp+0x20]
    0x200bab7: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200babc: test   al,al
    0x200babe: je     200bc8b
    0x200bac4: mov    rax,QWORD PTR [r12]
    0x200bac8: mov    rax,QWORD PTR [rax+0x10]
    0x200bacc: mov    QWORD PTR [rsp+0x20],rax
    0x200bad1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bad6: mov    rdi,rax
    0x200bad9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200bade: mov    r15d,eax
    0x200bae1: mov    rdi,r14
    0x200bae4: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bae9: mov    r14d,eax
    0x200baec: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200baf1: mov    esi,DWORD PTR [r13+0x180]
    0x200baf8: mov    rdi,rax
    0x200bafb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200bb00: mov    rdi,rax
    0x200bb03: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200bb08: mov    rbx,rax
    0x200bb0b: test   rbp,rbp
    0x200bb0e: je     200bc5d
    0x200bb14: mov    rdi,rbp
    0x200bb17: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200bb1c: mov    rcx,QWORD PTR [rax]
    0x200bb1f: mov    rdi,rax
    0x200bb22: call   QWORD PTR [rcx]
    0x200bb24: mov    rdi,rax
    0x200bb27: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200bb2c: mov    rbp,rax
    0x200bb2f: jmp    200bc64
    0x200bb34: mov    rdi,rbp
    0x200bb37: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x200bb3c: lea    rdi,[rax+0x60]
    0x200bb40: lea    rsi,[rsp+0x10]
    0x200bb45: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x200bb4a: lea    rdi,[rsp+0x10]
    0x200bb4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bb54: xor    ebp,ebp
    0x200bb56: jmp    200bc98
    0x200bb5b: xor    esi,esi
    0x200bb5d: mov    edx,DWORD PTR [r13+0x198]
    0x200bb64: mov    rdi,r14
    0x200bb67: call   1f40c60 <GameCore::AI::Religious::TryPurchaseBuilding(GameCore::City::Instance*, GameCore::BuildingTypes)@plt>
    0x200bb6c: test   al,al
    0x200bb6e: je     200bc59
    0x200bb74: mov    esi,0x7
    0x200bb79: mov    rdi,r13
    0x200bb7c: call   1e97af0 <GameCore::AI::Control::Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress)@plt>
    0x200bb81: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x200bb86: mov    rcx,QWORD PTR [rax]
    0x200bb89: mov    esi,0xcbf885ac
    0x200bb8e: mov    rdi,rax
    0x200bb91: call   QWORD PTR [rcx+0x48]
    0x200bb94: mov    r12,rax
    0x200bb97: mov    bpl,0x1
    0x200bb9a: test   r12,r12
    0x200bb9d: je     200bc98
    0x200bba3: mov    rdi,r14
    0x200bba6: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bbab: mov    edi,eax
    0x200bbad: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bbb2: mov    rdi,rax
    0x200bbb5: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200bbba: mov    rbx,rax
    0x200bbbd: mov    rdi,r13
    0x200bbc0: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200bbc5: mov    rdi,rbx
    0x200bbc8: mov    esi,eax
    0x200bbca: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200bbcf: mov    rbx,rax
    0x200bbd2: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200bbda: lea    rsi,[rsp+0x10]
    0x200bbdf: mov    rdi,r15
    0x200bbe2: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200bbe7: test   al,al
    0x200bbe9: je     200bc98
    0x200bbef: mov    rax,QWORD PTR [r12]
    0x200bbf3: mov    rax,QWORD PTR [rax+0x10]
    0x200bbf7: mov    QWORD PTR [rsp+0x20],rax
    0x200bbfc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bc01: mov    rdi,rax
    0x200bc04: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200bc09: mov    DWORD PTR [rsp+0x2c],eax
    0x200bc0d: mov    rdi,r14
    0x200bc10: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bc15: mov    r14d,eax
    0x200bc18: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200bc1d: mov    esi,DWORD PTR [r13+0x198]
    0x200bc24: mov    rdi,rax
    0x200bc27: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200bc2c: mov    rdi,rax
    0x200bc2f: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200bc34: mov    r15,rax
    0x200bc37: test   rbx,rbx
    0x200bc3a: je     200bca9
    0x200bc3c: mov    rdi,rbx
    0x200bc3f: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200bc44: mov    rcx,QWORD PTR [rax]
    0x200bc47: mov    rdi,rax
    0x200bc4a: call   QWORD PTR [rcx]
    0x200bc4c: mov    rdi,rax
    0x200bc4f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200bc54: mov    rbx,rax
    0x200bc57: jmp    200bcb0
    0x200bc59: xor    ebp,ebp
    0x200bc5b: jmp    200bc98
    0x200bc5d: lea    rbp,[rip+0xdf230d]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200bc64: mov    rdi,r13
    0x200bc67: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200bc6c: mov    DWORD PTR [rsp],eax
    0x200bc6f: lea    rsi,[rip+0xdf232d]        # 2dfdfa3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x473>
    0x200bc76: xor    eax,eax
    0x200bc78: mov    rdi,r12
    0x200bc7b: mov    edx,r15d
    0x200bc7e: mov    ecx,r14d
    0x200bc81: mov    r8,rbx
    0x200bc84: mov    r9,rbp
    0x200bc87: call   QWORD PTR [rsp+0x20]
    0x200bc8b: lea    rdi,[rsp+0x10]
    0x200bc90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bc95: mov    bpl,0x1
    0x200bc98: mov    eax,ebp
    0x200bc9a: add    rsp,0x78
    0x200bc9e: pop    rbx
    0x200bc9f: pop    r12
    0x200bca1: pop    r13
    0x200bca3: pop    r14
    0x200bca5: pop    r15
    0x200bca7: pop    rbp
    0x200bca8: ret
    0x200bca9: lea    rbx,[rip+0xdf22c1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x200bcb0: mov    rdi,r13
    0x200bcb3: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200bcb8: mov    DWORD PTR [rsp],eax
    0x200bcbb: lea    rsi,[rip+0xdf22e1]        # 2dfdfa3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x473>
    0x200bcc2: xor    eax,eax
    0x200bcc4: mov    rdi,r12
    0x200bcc7: mov    edx,DWORD PTR [rsp+0x2c]
    0x200bccb: mov    ecx,r14d
    0x200bcce: mov    r8,r15
    0x200bcd1: mov    r9,rbx
    0x200bcd4: call   QWORD PTR [rsp+0x20]
    0x200bcd8: jmp    200bc98
    0x200bcda: jmp    200bcfe
    0x200bcdc: jmp    200bcfe
    0x200bcde: mov    rbx,rax
    0x200bce1: lea    rdi,[rsp+0x30]
    0x200bce6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bceb: jmp    200bcf0
    0x200bced: mov    rbx,rax
    0x200bcf0: lea    rdi,[rsp+0x40]
    0x200bcf5: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x200bcfa: jmp    200bd01
    0x200bcfc: jmp    200bcfe
    0x200bcfe: mov    rbx,rax
    0x200bd01: lea    rdi,[rsp+0x10]
    0x200bd06: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x200bd0b: mov    rdi,rbx
    0x200bd0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x200b8d0";
}
// XP2 pending 0x200bd40
bool GameCore::AI::Control::UnitRequestContract::Update(const GameCore::AI::Religious & controller) {
    /* XP2 assembly
    0x200bd40: mov    al,0x1
    0x200bd42: ret
    */
    throw "TODO: reconstruct 0x200bd40";
}
// XP2 pending 0x200bd50
bool GameCore::AI::Control::UnitRequestContract::Validate(const GameCore::AI::Religious & controller) const {
    /* XP2 assembly
    0x200bd50: push   rbp
    0x200bd51: push   r15
    0x200bd53: push   r14
    0x200bd55: push   rbx
    0x200bd56: sub    rsp,0x18
    0x200bd5a: mov    r15,rsi
    0x200bd5d: mov    rbx,rdi
    0x200bd60: lea    rdi,[rbx+0x170]
    0x200bd67: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200bd6f: lea    rsi,[rsp+0x8]
    0x200bd74: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200bd79: test   al,al
    0x200bd7b: je     200be72
    0x200bd81: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200bd86: mov    esi,DWORD PTR [rbx+0x180]
    0x200bd8c: mov    rdi,rax
    0x200bd8f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200bd94: mov    rbp,rax
    0x200bd97: mov    rdi,rbp
    0x200bd9a: call   1f98ca0 <GameCore::Definition::Unit::GetPurchaseYieldHash() const@plt>
    0x200bd9f: mov    r14b,0x1
    0x200bda2: cmp    eax,0x7f0f8e76
    0x200bda7: je     200bf5c
    0x200bdad: mov    rdi,rbp
    0x200bdb0: call   1ece700 <GameCore::Definition::Unit::GetBuildCharges() const@plt>
    0x200bdb5: test   eax,eax
    0x200bdb7: jg     200bf59
    0x200bdbd: mov    rdi,rbp
    0x200bdc0: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x200bdc5: test   al,al
    0x200bdc7: jne    200bf59
    0x200bdcd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bdd2: mov    rbp,rax
    0x200bdd5: mov    rdi,r15
    0x200bdd8: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200bddd: mov    rdi,rbp
    0x200bde0: mov    esi,eax
    0x200bde2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bde7: mov    rdi,rax
    0x200bdea: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200bdef: mov    rbp,rax
    0x200bdf2: mov    rdi,rbp
    0x200bdf5: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x200bdfa: mov    QWORD PTR [rsp+0x8],rax
    0x200bdff: mov    rdi,rbp
    0x200be02: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x200be07: mov    QWORD PTR [rsp+0x10],rax
    0x200be0c: lea    rdi,[rsp+0x8]
    0x200be11: lea    rsi,[rsp+0x10]
    0x200be16: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200be1b: test   al,al
    0x200be1d: je     200bf59
    0x200be23: lea    rbp,[rsp+0x8]
    0x200be28: lea    r15,[rsp+0x10]
    0x200be2d: nop    DWORD PTR [rax]
    0x200be30: mov    rdi,rbp
    0x200be33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x200be38: mov    rdi,rax
    0x200be3b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x200be40: mov    esi,DWORD PTR [rbx+0x180]
    0x200be46: mov    rdi,rax
    0x200be49: call   1e18dc0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes) const@plt>
    0x200be4e: test   al,al
    0x200be50: jne    200bf5c
    0x200be56: mov    rdi,rbp
    0x200be59: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x200be5e: mov    rdi,rbp
    0x200be61: mov    rsi,r15
    0x200be64: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200be69: test   al,al
    0x200be6b: jne    200be30
    0x200be6d: jmp    200bf59
    0x200be72: lea    rdi,[rbx+0x188]
    0x200be79: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200be81: lea    rsi,[rsp+0x8]
    0x200be86: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200be8b: test   al,al
    0x200be8d: je     200bf59
    0x200be93: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200be98: mov    esi,DWORD PTR [rbx+0x198]
    0x200be9e: mov    rdi,rax
    0x200bea1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200bea6: mov    rdi,rax
    0x200bea9: call   1ef1f30 <GameCore::Definition::Building::GetPurchaseYieldHash() const@plt>
    0x200beae: mov    r14b,0x1
    0x200beb1: cmp    eax,0x7f0f8e76
    0x200beb6: je     200bf5c
    0x200bebc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bec1: mov    rbp,rax
    0x200bec4: mov    rdi,r15
    0x200bec7: call   1edbd40 <GameCore::AI::Religious::GetOwner() const@plt>
    0x200becc: mov    rdi,rbp
    0x200becf: mov    esi,eax
    0x200bed1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200bed6: mov    rdi,rax
    0x200bed9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x200bede: mov    rbp,rax
    0x200bee1: mov    rdi,rbp
    0x200bee4: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x200bee9: mov    QWORD PTR [rsp+0x8],rax
    0x200beee: mov    rdi,rbp
    0x200bef1: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x200bef6: mov    QWORD PTR [rsp+0x10],rax
    0x200befb: lea    rdi,[rsp+0x8]
    0x200bf00: lea    rsi,[rsp+0x10]
    0x200bf05: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200bf0a: test   al,al
    0x200bf0c: je     200bf59
    0x200bf0e: lea    rbp,[rsp+0x8]
    0x200bf13: lea    r15,[rsp+0x10]
    0x200bf18: nop    DWORD PTR [rax+rax*1+0x0]
    0x200bf20: mov    rdi,rbp
    0x200bf23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x200bf28: mov    rdi,rax
    0x200bf2b: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x200bf30: mov    esi,DWORD PTR [rbx+0x198]
    0x200bf36: mov    rdi,rax
    0x200bf39: call   1f5ba10 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::BuildingTypes) const@plt>
    0x200bf3e: test   al,al
    0x200bf40: jne    200bf5c
    0x200bf42: mov    rdi,rbp
    0x200bf45: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x200bf4a: mov    rdi,rbp
    0x200bf4d: mov    rsi,r15
    0x200bf50: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x200bf55: test   al,al
    0x200bf57: jne    200bf20
    0x200bf59: xor    r14d,r14d
    0x200bf5c: mov    eax,r14d
    0x200bf5f: add    rsp,0x18
    0x200bf63: pop    rbx
    0x200bf64: pop    r14
    0x200bf66: pop    r15
    0x200bf68: pop    rbp
    0x200bf69: ret
    */
    throw "TODO: reconstruct 0x200bd50";
}
// XP2 pending 0x200bf70
void GameCore::AI::Control::UnitRequestContract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    /* XP2 assembly
    0x200bf70: push   rbp
    0x200bf71: push   r15
    0x200bf73: push   r14
    0x200bf75: push   r13
    0x200bf77: push   r12
    0x200bf79: push   rbx
    0x200bf7a: sub    rsp,0x48
    0x200bf7e: mov    r14,rsi
    0x200bf81: mov    r13,rdi
    0x200bf84: test   r14,r14
    0x200bf87: je     200c191
    0x200bf8d: mov    rdi,rdx
    0x200bf90: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x200bf95: mov    rbp,rax
    0x200bf98: test   rbp,rbp
    0x200bf9b: je     200c191
    0x200bfa1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x200bfa6: mov    rbx,rax
    0x200bfa9: mov    rdi,rbp
    0x200bfac: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200bfb1: mov    rdi,rbx
    0x200bfb4: mov    esi,eax
    0x200bfb6: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x200bfbb: test   rax,rax
    0x200bfbe: je     200c191
    0x200bfc4: mov    rdi,rax
    0x200bfc7: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x200bfcc: mov    rbx,rax
    0x200bfcf: mov    rdi,r13
    0x200bfd2: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200bfd7: mov    rdi,rbx
    0x200bfda: mov    esi,eax
    0x200bfdc: call   1e74ba0 <GameCore::AI::Control::Manager::Find(unsigned int) const@plt>
    0x200bfe1: mov    r12,rax
    0x200bfe4: test   r12,r12
    0x200bfe7: je     200c191
    0x200bfed: mov    rax,QWORD PTR [r14]
    0x200bff0: mov    rax,QWORD PTR [rax+0x10]
    0x200bff4: mov    QWORD PTR [rsp+0x38],rax
    0x200bff9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x200bffe: mov    rdi,rax
    0x200c001: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x200c006: mov    DWORD PTR [rsp+0x8],eax
    0x200c00a: mov    rdi,rbp
    0x200c00d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x200c012: mov    DWORD PTR [rsp+0x4],eax
    0x200c016: mov    rax,QWORD PTR [rbp+0x0]
    0x200c01a: mov    rdi,rbp
    0x200c01d: call   QWORD PTR [rax+0x30]
    0x200c020: mov    QWORD PTR [rsp+0x30],rax
    0x200c025: mov    rdi,r13
    0x200c028: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x200c02d: mov    DWORD PTR [rsp],eax
    0x200c030: mov    rdi,r13
    0x200c033: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200c038: mov    rdi,r13
    0x200c03b: mov    esi,eax
    0x200c03d: call   1f50860 <GameCore::AI::Control::Contract::GetStatusString(GameCore::AI::Control::Contract::ContractProgress) const@plt>
    0x200c042: mov    QWORD PTR [rsp+0x28],rax
    0x200c047: lea    rdi,[r13+0x170]
    0x200c04e: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x200c056: lea    rsi,[rsp+0x14]
    0x200c05b: call   1ef2530 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::UnitTypes const&) const@plt>
    0x200c060: test   al,al
    0x200c062: je     200c082
    0x200c064: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c069: mov    esi,DWORD PTR [r13+0x180]
    0x200c070: mov    rdi,rax
    0x200c073: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x200c078: mov    rdi,rax
    0x200c07b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x200c080: jmp    200c089
    0x200c082: lea    rax,[rip+0xdf1f85]        # 2dfe00e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4de>
    0x200c089: mov    QWORD PTR [rsp+0x18],rax
    0x200c08e: lea    rdi,[r13+0x188]
    0x200c095: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x200c09d: lea    rsi,[rsp+0x10]
    0x200c0a2: call   1fae500 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::BuildingTypes const&) const@plt>
    0x200c0a7: test   al,al
    0x200c0a9: je     200c0cc
    0x200c0ab: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c0b0: mov    esi,DWORD PTR [r13+0x198]
    0x200c0b7: mov    rdi,rax
    0x200c0ba: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x200c0bf: mov    rdi,rax
    0x200c0c2: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x200c0c7: mov    r15,rax
    0x200c0ca: jmp    200c0d3
    0x200c0cc: lea    r15,[rip+0xdf1f43]        # 2dfe016 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4e6>
    0x200c0d3: lea    rdi,[r13+0x1a0]
    0x200c0da: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x200c0e2: lea    rsi,[rsp+0xc]
    0x200c0e7: call   1f32830 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator!=(GameCore::DistrictTypes const&) const@plt>
    0x200c0ec: test   al,al
    0x200c0ee: je     200c111
    0x200c0f0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c0f5: mov    esi,DWORD PTR [r13+0x1b0]
    0x200c0fc: mov    rdi,rax
    0x200c0ff: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x200c104: mov    rdi,rax
    0x200c107: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x200c10c: mov    rbp,rax
    0x200c10f: jmp    200c118
    0x200c111: lea    rbp,[rip+0xdf1f0a]        # 2dfe022 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4f2>
    0x200c118: lea    rbx,[rsp+0x40]
    0x200c11d: mov    rdi,rbx
    0x200c120: mov    rsi,r13
    0x200c123: call   1e0f540 <GameCore::AI::Control::Contract::GetPresentValue() const@plt>
    0x200c128: mov    rdi,rbx
    0x200c12b: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x200c130: cvtss2sd xmm0,xmm0
    0x200c134: movsd  QWORD PTR [rsp+0x20],xmm0
    0x200c13a: mov    rdi,r12
    0x200c13d: call   1e9aec0 <GameCore::AI::Control::Instance::GetCallbacks() const@plt>
    0x200c142: mov    rcx,QWORD PTR [rax]
    0x200c145: mov    rdi,rax
    0x200c148: call   QWORD PTR [rcx]
    0x200c14a: mov    rdi,rax
    0x200c14d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x200c152: mov    rbx,rax
    0x200c155: sub    rsp,0x8
    0x200c159: lea    rsi,[rip+0xdf1e73]        # 2dfdfd3 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4a3>
    0x200c160: mov    al,0x1
    0x200c162: mov    rdi,r14
    0x200c165: mov    edx,DWORD PTR [rsp+0x10]
    0x200c169: mov    ecx,DWORD PTR [rsp+0xc]
    0x200c16d: mov    r8,QWORD PTR [rsp+0x38]
    0x200c172: mov    r9d,DWORD PTR [rsp+0x8]
    0x200c177: movsd  xmm0,QWORD PTR [rsp+0x28]
    0x200c17d: push   rbx
    0x200c17e: push   rbp
    0x200c17f: push   r15
    0x200c181: push   QWORD PTR [rsp+0x38]
    0x200c185: push   QWORD PTR [rsp+0x50]
    0x200c189: call   QWORD PTR [rsp+0x68]
    0x200c18d: add    rsp,0x30
    0x200c191: add    rsp,0x48
    0x200c195: pop    rbx
    0x200c196: pop    r12
    0x200c198: pop    r13
    0x200c19a: pop    r14
    0x200c19c: pop    r15
    0x200c19e: pop    rbp
    0x200c19f: ret
    */
    throw "TODO: reconstruct 0x200bf70";
}
// XP2 pending 0x1fe4c10
GameCore::UnitTypes GameCore::AI::Control::UnitRequestContract::GetUnit() const {
    /* XP2 assembly
    0x1fe4c10: mov    eax,DWORD PTR [rdi+0x180]
    0x1fe4c16: ret
    */
    throw "TODO: reconstruct 0x1fe4c10";
}
// XP2 pending 0x1fe4c40
GameCore::BuildingTypes GameCore::AI::Control::UnitRequestContract::GetBuilding() const {
    /* XP2 assembly
    0x1fe4c40: mov    eax,DWORD PTR [rdi+0x198]
    0x1fe4c46: ret
    */
    throw "TODO: reconstruct 0x1fe4c40";
}
// XP2 pending 0x1fe4c60
GameCore::DistrictTypes GameCore::AI::Control::UnitRequestContract::GetDistrict() const {
    /* XP2 assembly
    0x1fe4c60: mov    eax,DWORD PTR [rdi+0x1b0]
    0x1fe4c66: ret
    */
    throw "TODO: reconstruct 0x1fe4c60";
}
// XP2 pending 0x200c1a0
void GameCore::AI::Control::UnitRequestContract::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x200c1a0: push   r14
    0x200c1a2: push   rbx
    0x200c1a3: push   rax
    0x200c1a4: mov    rbx,rsi
    0x200c1a7: mov    r14,rdi
    0x200c1aa: call   1f214d0 <GameCore::AI::Control::Contract::Read(Serialization::IStream&)@plt>
    0x200c1af: lea    rsi,[rsp+0x4]
    0x200c1b4: mov    rdi,rbx
    0x200c1b7: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x200c1bc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c1c1: mov    rdi,rbx
    0x200c1c4: mov    rsi,rax
    0x200c1c7: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x200c1cc: mov    DWORD PTR [rsp],eax
    0x200c1cf: lea    rdi,[r14+0x170]
    0x200c1d6: mov    rsi,rsp
    0x200c1d9: call   1eeb220 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::UnitTypes&&)@plt>
    0x200c1de: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c1e3: mov    rdi,rbx
    0x200c1e6: mov    rsi,rax
    0x200c1e9: call   1ed4500 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x200c1ee: mov    DWORD PTR [rsp],eax
    0x200c1f1: lea    rdi,[r14+0x188]
    0x200c1f8: mov    rsi,rsp
    0x200c1fb: call   1f30400 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::BuildingTypes&&)@plt>
    0x200c200: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c205: mov    rdi,rbx
    0x200c208: mov    rsi,rax
    0x200c20b: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x200c210: mov    DWORD PTR [rsp],eax
    0x200c213: lea    rdi,[r14+0x1a0]
    0x200c21a: mov    rsi,rsp
    0x200c21d: call   1ee7b40 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::operator=(GameCore::DistrictTypes&&)@plt>
    0x200c222: lea    rsi,[r14+0x1b8]
    0x200c229: mov    rdi,rbx
    0x200c22c: call   1f4c390 <Serialization::IStream& operator>><GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c231: lea    rsi,[r14+0x1d0]
    0x200c238: mov    rdi,rbx
    0x200c23b: call   1e01d50 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c240: lea    rsi,[r14+0x1e8]
    0x200c247: mov    rdi,rbx
    0x200c24a: call   1e90cc0 <Serialization::IStream& operator>><bool, GameCore::AI::Control::UnitRequestContract>(Serialization::IStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>&)@plt>
    0x200c24f: add    rsp,0x8
    0x200c253: pop    rbx
    0x200c254: pop    r14
    0x200c256: ret
    */
    throw "TODO: reconstruct 0x200c1a0";
}
// XP2 pending 0x200c260
void GameCore::AI::Control::UnitRequestContract::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x200c260: push   rbp
    0x200c261: push   r14
    0x200c263: push   rbx
    0x200c264: sub    rsp,0x10
    0x200c268: mov    rbx,rsi
    0x200c26b: mov    r14,rdi
    0x200c26e: call   1e2a660 <GameCore::AI::Control::Contract::Write(Serialization::OStream&) const@plt>
    0x200c273: mov    DWORD PTR [rsp+0xc],0x1
    0x200c27b: lea    rsi,[rsp+0xc]
    0x200c280: mov    rdi,rbx
    0x200c283: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x200c288: mov    ebp,DWORD PTR [r14+0x180]
    0x200c28f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x200c294: mov    rdi,rbx
    0x200c297: mov    esi,ebp
    0x200c299: mov    rdx,rax
    0x200c29c: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x200c2a1: mov    ebp,DWORD PTR [r14+0x198]
    0x200c2a8: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x200c2ad: mov    rdi,rbx
    0x200c2b0: mov    esi,ebp
    0x200c2b2: mov    rdx,rax
    0x200c2b5: call   1e5d6a0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x200c2ba: mov    ebp,DWORD PTR [r14+0x1b0]
    0x200c2c1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x200c2c6: mov    rdi,rbx
    0x200c2c9: mov    esi,ebp
    0x200c2cb: mov    rdx,rax
    0x200c2ce: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x200c2d3: lea    rsi,[r14+0x1b8]
    0x200c2da: mov    rdi,rbx
    0x200c2dd: call   1f91910 <Serialization::OStream& operator<< <GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c2e2: lea    rsi,[r14+0x1d0]
    0x200c2e9: mov    rdi,rbx
    0x200c2ec: call   1e9e2e0 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c2f1: lea    rsi,[r14+0x1e8]
    0x200c2f8: mov    rdi,rbx
    0x200c2fb: call   1f5ff30 <Serialization::OStream& operator<< <bool, GameCore::AI::Control::UnitRequestContract>(Serialization::OStream&, FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> const&)@plt>
    0x200c300: add    rsp,0x10
    0x200c304: pop    rbx
    0x200c305: pop    r14
    0x200c307: pop    rbp
    0x200c308: ret
    */
    throw "TODO: reconstruct 0x200c260";
}
// XP2 pending 0x2009fb0
void GameCore::AI::Control::UnitRequestContract::UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId) {
    /* XP2 assembly
    0x2009fb0: push   rbp
    0x2009fb1: push   r15
    0x2009fb3: push   r14
    0x2009fb5: push   rbx
    0x2009fb6: push   rax
    0x2009fb7: mov    r14,rsi
    0x2009fba: mov    rbx,rdi
    0x2009fbd: mov    DWORD PTR [rsp+0x4],edx
    0x2009fc1: mov    rdi,r14
    0x2009fc4: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2009fc9: cmp    eax,DWORD PTR [rbx+0x180]
    0x2009fcf: jne    200a08b
    0x2009fd5: lea    r15,[rbx+0x1d0]
    0x2009fdc: lea    rsi,[rip+0xdf40dd]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x2009fe3: mov    rdi,r15
    0x2009fe6: call   1f27d30 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator==(unsigned int const&) const@plt>
    0x2009feb: test   al,al
    0x2009fed: jne    200a004
    0x2009fef: lea    rsi,[rsp+0x4]
    0x2009ff4: mov    rdi,r15
    0x2009ff7: call   1f27d30 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator==(unsigned int const&) const@plt>
    0x2009ffc: test   al,al
    0x2009ffe: je     200a08b
    0x200a004: mov    rdi,rbx
    0x200a007: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200a00c: cmp    eax,0x5
    0x200a00f: je     200a01e
    0x200a011: mov    rdi,rbx
    0x200a014: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x200a019: cmp    eax,0x3
    0x200a01c: jne    200a08b
    0x200a01e: mov    rdi,rbx
    0x200a021: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200a026: mov    rdi,rbx
    0x200a029: call   1f6e810 <GameCore::AI::Control::Contract::GetPlayer() const@plt>
    0x200a02e: mov    edi,eax
    0x200a030: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x200a035: mov    rdi,rax
    0x200a038: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x200a03d: mov    r15,rax
    0x200a040: mov    rdi,rbx
    0x200a043: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200a048: mov    rdi,r15
    0x200a04b: mov    esi,eax
    0x200a04d: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x200a052: mov    r15,rax
    0x200a055: test   r15,r15
    0x200a058: je     200a08b
    0x200a05a: cmp    BYTE PTR [rbx+0x1f8],0x0
    0x200a061: je     200a08b
    0x200a063: mov    rdi,rbx
    0x200a066: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200a06b: mov    ebp,eax
    0x200a06d: mov    rdi,r15
    0x200a070: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x200a075: cmp    ebp,eax
    0x200a077: jne    200a08b
    0x200a079: mov    rdi,rbx
    0x200a07c: call   1ef2200 <GameCore::AI::Control::Contract::GetOwner() const@plt>
    0x200a081: mov    rdi,r14
    0x200a084: mov    esi,eax
    0x200a086: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x200a08b: add    rsp,0x8
    0x200a08f: pop    rbx
    0x200a090: pop    r14
    0x200a092: pop    r15
    0x200a094: pop    rbp
    0x200a095: ret
    */
    throw "TODO: reconstruct 0x2009fb0";
}
// XP2 pending 0x2009f70
void GameCore::AI::Control::UnitRequestContract::BuildingCreated(GameCore::BuildingTypes building, GameCore::IDType cityId) {
    /* XP2 assembly
    0x2009f70: push   rbx
    0x2009f71: sub    rsp,0x10
    0x2009f75: mov    rbx,rdi
    0x2009f78: mov    DWORD PTR [rsp+0xc],edx
    0x2009f7c: cmp    DWORD PTR [rbx+0x198],esi
    0x2009f82: jne    2009fa1
    0x2009f84: lea    rdi,[rbx+0x1d0]
    0x2009f8b: lea    rsi,[rsp+0xc]
    0x2009f90: call   1f27d30 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator==(unsigned int const&) const@plt>
    0x2009f95: test   al,al
    0x2009f97: je     2009fa1
    0x2009f99: mov    rdi,rbx
    0x2009f9c: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x2009fa1: add    rsp,0x10
    0x2009fa5: pop    rbx
    0x2009fa6: ret
    */
    throw "TODO: reconstruct 0x2009f70";
}
// XP2 pending 0x200a0a0
void GameCore::AI::Control::UnitRequestContract::DistrictCreated(GameCore::DistrictTypes district, GameCore::IDType cityId) {
    /* XP2 assembly
    0x200a0a0: push   rbx
    0x200a0a1: sub    rsp,0x10
    0x200a0a5: mov    rbx,rdi
    0x200a0a8: mov    DWORD PTR [rsp+0xc],edx
    0x200a0ac: cmp    DWORD PTR [rbx+0x1b0],esi
    0x200a0b2: jne    200a0d1
    0x200a0b4: lea    rdi,[rbx+0x1d0]
    0x200a0bb: lea    rsi,[rsp+0xc]
    0x200a0c0: call   1f27d30 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::operator==(unsigned int const&) const@plt>
    0x200a0c5: test   al,al
    0x200a0c7: je     200a0d1
    0x200a0c9: mov    rdi,rbx
    0x200a0cc: call   1f27dc0 <GameCore::AI::Control::Contract::CompleteContract()@plt>
    0x200a0d1: add    rsp,0x10
    0x200a0d5: pop    rbx
    0x200a0d6: ret
    */
    throw "TODO: reconstruct 0x200a0a0";
}
// XP2 pending 0x2009890
GameCore::AI::Control::UnitRequestContract::UnitRequestContract() {
    /* XP2 assembly
    0x2009890: push   rbp
    0x2009891: push   r15
    0x2009893: push   r14
    0x2009895: push   r13
    0x2009897: push   r12
    0x2009899: push   rbx
    0x200989a: sub    rsp,0x48
    0x200989e: mov    rbx,rdi
    0x20098a1: call   1eb1490 <GameCore::AI::Control::Contract::Contract()@plt>
    0x20098a6: mov    rax,QWORD PTR [rip+0x1b0354b]        # 3b0cdf8 <vtable for GameCore::AI::Control::UnitRequestContract+0x107fb8>
    0x20098ad: add    rax,0x10
    0x20098b1: mov    QWORD PTR [rbx],rax
    0x20098b4: lea    rsi,[rip+0xdf4631]        # 2dfdeec <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x3bc>
    0x20098bb: lea    rdi,[rsp+0x10]
    0x20098c0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20098c5: lea    r14,[rbx+0x170]
    0x20098cc: lea    rbp,[rbx+0x8]
    0x20098d0: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x20098d8: lea    rsi,[rsp+0x10]
    0x20098dd: lea    rcx,[rsp+0x8]
    0x20098e2: xor    r8d,r8d
    0x20098e5: mov    rdi,r14
    0x20098e8: mov    rdx,rbp
    0x20098eb: call   1f64160 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::UnitTypes&&, bool)@plt>
    0x20098f0: lea    rdi,[rsp+0x10]
    0x20098f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20098fa: lea    rsi,[rip+0xdf45f9]        # 2dfdefa <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x3ca>
    0x2009901: lea    rdi,[rsp+0x10]
    0x2009906: mov    QWORD PTR [rsp+0x40],r14
    0x200990b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2009910: lea    r15,[rbx+0x188]
    0x2009917: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x200991f: lea    rsi,[rsp+0x10]
    0x2009924: lea    rcx,[rsp+0x8]
    0x2009929: xor    r8d,r8d
    0x200992c: mov    rdi,r15
    0x200992f: mov    rdx,rbp
    0x2009932: call   1ead270 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::BuildingTypes&&, bool)@plt>
    0x2009937: lea    rdi,[rsp+0x10]
    0x200993c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009941: lea    rsi,[rip+0xdf45c4]        # 2dfdf0c <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x3dc>
    0x2009948: lea    rdi,[rsp+0x10]
    0x200994d: mov    QWORD PTR [rsp+0x38],r15
    0x2009952: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2009957: lea    r12,[rbx+0x1a0]
    0x200995e: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2009966: lea    rsi,[rsp+0x10]
    0x200996b: lea    rcx,[rsp+0x8]
    0x2009970: xor    r8d,r8d
    0x2009973: mov    rdi,r12
    0x2009976: mov    rdx,rbp
    0x2009979: call   1ed2e40 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::DistrictTypes&&, bool)@plt>
    0x200997e: lea    rdi,[rsp+0x10]
    0x2009983: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009988: lea    rsi,[rip+0xdf458f]        # 2dfdf1e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x3ee>
    0x200998f: lea    rdi,[rsp+0x10]
    0x2009994: mov    QWORD PTR [rsp+0x30],r12
    0x2009999: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x200999e: lea    rdi,[rsp+0x8]
    0x20099a3: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x20099a8: lea    r13,[rbx+0x1b8]
    0x20099af: lea    rsi,[rsp+0x10]
    0x20099b4: lea    rcx,[rsp+0x8]
    0x20099b9: xor    r8d,r8d
    0x20099bc: mov    rdi,r13
    0x20099bf: mov    rdx,rbp
    0x20099c2: call   1e48830 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::PlotCoord&&, bool)@plt>
    0x20099c7: lea    rdi,[rsp+0x10]
    0x20099cc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20099d1: lea    rsi,[rip+0xdf4558]        # 2dfdf30 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x400>
    0x20099d8: lea    rdi,[rsp+0x10]
    0x20099dd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x20099e2: lea    r14,[rbx+0x1d0]
    0x20099e9: lea    rcx,[rip+0xdf46d0]        # 2dfe0c0 <GameCore::INVALID_ID>
    0x20099f0: lea    rsi,[rsp+0x10]
    0x20099f5: xor    r8d,r8d
    0x20099f8: mov    rdi,r14
    0x20099fb: mov    rdx,rbp
    0x20099fe: call   1e75410 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x2009a03: lea    rdi,[rsp+0x10]
    0x2009a08: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009a0d: lea    rsi,[rip+0xdf452b]        # 2dfdf3f <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x40f>
    0x2009a14: lea    rdi,[rsp+0x10]
    0x2009a19: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2009a1e: lea    r15,[rbx+0x1e8]
    0x2009a25: mov    BYTE PTR [rsp+0x8],0x0
    0x2009a2a: lea    rsi,[rsp+0x10]
    0x2009a2f: lea    rcx,[rsp+0x8]
    0x2009a34: xor    r8d,r8d
    0x2009a37: mov    rdi,r15
    0x2009a3a: mov    rdx,rbp
    0x2009a3d: call   1e91610 <FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2009a42: lea    rdi,[rsp+0x10]
    0x2009a47: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009a4c: lea    rbp,[rbx+0x200]
    0x2009a53: mov    rdi,rbp
    0x2009a56: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2009a5b: lea    r12,[rbx+0x210]
    0x2009a62: mov    rdi,r12
    0x2009a65: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2009a6a: lea    rdi,[rbx+0x220]
    0x2009a71: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2009a76: add    rsp,0x48
    0x2009a7a: pop    rbx
    0x2009a7b: pop    r12
    0x2009a7d: pop    r13
    0x2009a7f: pop    r14
    0x2009a81: pop    r15
    0x2009a83: pop    rbp
    0x2009a84: ret
    0x2009a85: mov    QWORD PTR [rsp],rax
    0x2009a89: mov    rdi,r12
    0x2009a8c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009a91: jmp    2009a97
    0x2009a93: mov    QWORD PTR [rsp],rax
    0x2009a97: mov    rdi,rbp
    0x2009a9a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2009a9f: jmp    2009aa5
    0x2009aa1: mov    QWORD PTR [rsp],rax
    0x2009aa5: mov    rdi,r15
    0x2009aa8: call   1efe500 <FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009aad: jmp    2009ac3
    0x2009aaf: mov    QWORD PTR [rsp],rax
    0x2009ab3: lea    rdi,[rsp+0x10]
    0x2009ab8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009abd: jmp    2009ac3
    0x2009abf: mov    QWORD PTR [rsp],rax
    0x2009ac3: mov    rdi,r14
    0x2009ac6: call   1fb6bc0 <FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009acb: mov    rdi,r13
    0x2009ace: call   1ef04e0 <FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009ad3: jmp    2009b41
    0x2009ad5: mov    QWORD PTR [rsp],rax
    0x2009ad9: lea    rdi,[rsp+0x10]
    0x2009ade: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009ae3: jmp    2009acb
    0x2009ae5: mov    QWORD PTR [rsp],rax
    0x2009ae9: jmp    2009acb
    0x2009aeb: mov    QWORD PTR [rsp],rax
    0x2009aef: jmp    2009b41
    0x2009af1: mov    QWORD PTR [rsp],rax
    0x2009af5: lea    rdi,[rsp+0x10]
    0x2009afa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009aff: jmp    2009b4b
    0x2009b01: mov    QWORD PTR [rsp],rax
    0x2009b05: jmp    2009b4b
    0x2009b07: mov    QWORD PTR [rsp],rax
    0x2009b0b: lea    rdi,[rsp+0x10]
    0x2009b10: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009b15: jmp    2009b55
    0x2009b17: mov    QWORD PTR [rsp],rax
    0x2009b1b: jmp    2009b55
    0x2009b1d: mov    QWORD PTR [rsp],rax
    0x2009b21: lea    rdi,[rsp+0x10]
    0x2009b26: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009b2b: jmp    2009b5f
    0x2009b2d: mov    QWORD PTR [rsp],rax
    0x2009b31: jmp    2009b5f
    0x2009b33: mov    QWORD PTR [rsp],rax
    0x2009b37: lea    rdi,[rsp+0x10]
    0x2009b3c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2009b41: mov    rdi,QWORD PTR [rsp+0x30]
    0x2009b46: call   1e28bb0 <FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009b4b: mov    rdi,QWORD PTR [rsp+0x38]
    0x2009b50: call   1e37a40 <FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009b55: mov    rdi,QWORD PTR [rsp+0x40]
    0x2009b5a: call   1e53b40 <FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>::~FAutoVariable()@plt>
    0x2009b5f: mov    rdi,rbx
    0x2009b62: call   1ec4f10 <GameCore::AI::Control::Contract::~Contract()@plt>
    0x2009b67: mov    rdi,QWORD PTR [rsp]
    0x2009b6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2009890";
}
#endif // XP2 scaffold
