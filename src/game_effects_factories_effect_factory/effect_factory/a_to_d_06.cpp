
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>
// XP2 pending 0x24bbe40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::EffectFactory() {
    /* XP2 assembly
    0x24bbe40: push   r14
    0x24bbe42: push   rbx
    0x24bbe43: push   rax
    0x24bbe44: mov    rbx,rdi
    0x24bbe47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bbe4c: mov    rax,QWORD PTR [rip+0x16650d5]        # 3b20f28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>+0xa2180>
    0x24bbe53: add    rax,0x10
    0x24bbe57: mov    QWORD PTR [rbx],rax
    0x24bbe5a: lea    rdi,[rip+0x9dd0d6]        # 2e98f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3807>
    0x24bbe61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bbe66: mov    DWORD PTR [rbx+0x8],eax
    0x24bbe69: add    rsp,0x8
    0x24bbe6d: pop    rbx
    0x24bbe6e: pop    r14
    0x24bbe70: ret
    0x24bbe71: mov    r14,rax
    0x24bbe74: mov    rdi,rbx
    0x24bbe77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bbe7c: mov    rdi,r14
    0x24bbe7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bbe40";
}
// XP2 pending 0x24bbf60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::~EffectFactory() {
    /* XP2 assembly
    0x24bbf60: push   rbx
    0x24bbf61: mov    rbx,rdi
    0x24bbf64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bbf69: mov    rdi,rbx
    0x24bbf6c: pop    rbx
    0x24bbf6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bbf60";
}
// XP2 pending 0x24bbf80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::GetTypeId() const {
    /* XP2 assembly
    0x24bbf80: mov    eax,DWORD PTR [rdi+0x8]
    0x24bbf83: ret
    */
    throw "TODO: reconstruct 0x24bbf80";
}
// XP2 pending 0x24bbf90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::GetTypeName() const {
    /* XP2 assembly
    0x24bbf90: lea    rax,[rip+0x9dcfa0]        # 2e98f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3807>
    0x24bbf97: ret
    */
    throw "TODO: reconstruct 0x24bbf90";
}
// XP2 pending 0x24bbfa0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bbfa0: ret
    */
    throw "TODO: reconstruct 0x24bbfa0";
}
// XP2 pending 0x24bbfb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bbfb0: mov    al,0x1
    0x24bbfb2: ret
    */
    throw "TODO: reconstruct 0x24bbfb0";
}
// XP2 pending 0x24bbfc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bbfc0: push   r15
    0x24bbfc2: push   r14
    0x24bbfc4: push   rbx
    0x24bbfc5: sub    rsp,0x20
    0x24bbfc9: mov    r14,rdx
    0x24bbfcc: mov    rbx,rdi
    0x24bbfcf: lea    r15,[rsp+0x8]
    0x24bbfd4: mov    rdi,r15
    0x24bbfd7: call   1f209b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHeal>::Allocator()@plt>
    0x24bbfdc: lea    rdi,[rsp+0x10]
    0x24bbfe1: mov    rsi,r15
    0x24bbfe4: call   1f160e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHeal> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHeal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHeal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHeal> const&)@plt>
    0x24bbfe9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bbfee: test   rdi,rdi
    0x24bbff1: je     24bc016
    0x24bbff3: mov    rsi,r14
    0x24bbff6: call   1e2aad0 <GameEffects::Effects::AdjustUnitHeal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bbffb: mov    rax,QWORD PTR [rsp+0x10]
    0x24bc000: mov    QWORD PTR [rbx],rax
    0x24bc003: mov    rax,QWORD PTR [rsp+0x18]
    0x24bc008: mov    QWORD PTR [rbx+0x8],rax
    0x24bc00c: xorps  xmm0,xmm0
    0x24bc00f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bc014: jmp    24bc01c
    0x24bc016: xorps  xmm0,xmm0
    0x24bc019: movups XMMWORD PTR [rbx],xmm0
    0x24bc01c: lea    rdi,[rsp+0x10]
    0x24bc021: call   1e4d650 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHeal>::~shared_ptr()@plt>
    0x24bc026: lea    rdi,[rsp+0x8]
    0x24bc02b: call   1f9cca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHeal>::~Allocator()@plt>
    0x24bc030: mov    rax,rbx
    0x24bc033: add    rsp,0x20
    0x24bc037: pop    rbx
    0x24bc038: pop    r14
    0x24bc03a: pop    r15
    0x24bc03c: ret
    0x24bc03d: mov    rbx,rax
    0x24bc040: lea    rdi,[rsp+0x10]
    0x24bc045: call   1e4d650 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHeal>::~shared_ptr()@plt>
    0x24bc04a: jmp    24bc04f
    0x24bc04c: mov    rbx,rax
    0x24bc04f: lea    rdi,[rsp+0x8]
    0x24bc054: call   1f9cca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHeal>::~Allocator()@plt>
    0x24bc059: mov    rdi,rbx
    0x24bc05c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bbfc0";
}
// XP2 pending 0x24bc070
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHeal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bc070: xor    eax,eax
    0x24bc072: cmp    QWORD PTR [rsi],0x0
    0x24bc076: sete   al
    0x24bc079: lea    eax,[rax+rax*4]
    0x24bc07c: ret
    */
    throw "TODO: reconstruct 0x24bc070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>
// XP2 pending 0x24bc3a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::EffectFactory() {
    /* XP2 assembly
    0x24bc3a0: push   r14
    0x24bc3a2: push   rbx
    0x24bc3a3: push   rax
    0x24bc3a4: mov    rbx,rdi
    0x24bc3a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bc3ac: mov    rax,QWORD PTR [rip+0x1651afd]        # 3b0deb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>+0x8f048>
    0x24bc3b3: add    rax,0x10
    0x24bc3b7: mov    QWORD PTR [rbx],rax
    0x24bc3ba: lea    rdi,[rip+0x9dcb8e]        # 2e98f4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x381f>
    0x24bc3c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bc3c6: mov    DWORD PTR [rbx+0x8],eax
    0x24bc3c9: add    rsp,0x8
    0x24bc3cd: pop    rbx
    0x24bc3ce: pop    r14
    0x24bc3d0: ret
    0x24bc3d1: mov    r14,rax
    0x24bc3d4: mov    rdi,rbx
    0x24bc3d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bc3dc: mov    rdi,r14
    0x24bc3df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bc3a0";
}
// XP2 pending 0x24bc4c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::~EffectFactory() {
    /* XP2 assembly
    0x24bc4c0: push   rbx
    0x24bc4c1: mov    rbx,rdi
    0x24bc4c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bc4c9: mov    rdi,rbx
    0x24bc4cc: pop    rbx
    0x24bc4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bc4c0";
}
// XP2 pending 0x24bc4e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::GetTypeId() const {
    /* XP2 assembly
    0x24bc4e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24bc4e3: ret
    */
    throw "TODO: reconstruct 0x24bc4e0";
}
// XP2 pending 0x24bc4f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::GetTypeName() const {
    /* XP2 assembly
    0x24bc4f0: lea    rax,[rip+0x9dca58]        # 2e98f4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x381f>
    0x24bc4f7: ret
    */
    throw "TODO: reconstruct 0x24bc4f0";
}
// XP2 pending 0x24bc500
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bc500: ret
    */
    throw "TODO: reconstruct 0x24bc500";
}
// XP2 pending 0x24bc510
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bc510: mov    al,0x1
    0x24bc512: ret
    */
    throw "TODO: reconstruct 0x24bc510";
}
// XP2 pending 0x24bc520
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bc520: push   r15
    0x24bc522: push   r14
    0x24bc524: push   rbx
    0x24bc525: sub    rsp,0x20
    0x24bc529: mov    r14,rdx
    0x24bc52c: mov    r15,rdi
    0x24bc52f: lea    rbx,[rsp+0x8]
    0x24bc534: mov    rdi,rbx
    0x24bc537: call   1ec3560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingModifiers>::Allocator()@plt>
    0x24bc53c: lea    rdi,[rsp+0x10]
    0x24bc541: mov    rsi,rbx
    0x24bc544: call   1f76d30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingModifiers> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingModifiers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingModifiers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingModifiers> const&)@plt>
    0x24bc549: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bc54e: test   rdi,rdi
    0x24bc551: je     24bc57a
    0x24bc553: mov    rsi,r14
    0x24bc556: call   1e69760 <GameEffects::Effects::AdjustUnitHealingModifiers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bc55b: test   al,al
    0x24bc55d: je     24bc57a
    0x24bc55f: mov    rax,QWORD PTR [rsp+0x10]
    0x24bc564: mov    QWORD PTR [r15],rax
    0x24bc567: mov    rax,QWORD PTR [rsp+0x18]
    0x24bc56c: mov    QWORD PTR [r15+0x8],rax
    0x24bc570: xorps  xmm0,xmm0
    0x24bc573: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bc578: jmp    24bc581
    0x24bc57a: xorps  xmm0,xmm0
    0x24bc57d: movups XMMWORD PTR [r15],xmm0
    0x24bc581: lea    rdi,[rsp+0x10]
    0x24bc586: call   1e7c780 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingModifiers>::~shared_ptr()@plt>
    0x24bc58b: lea    rdi,[rsp+0x8]
    0x24bc590: call   1dff950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingModifiers>::~Allocator()@plt>
    0x24bc595: mov    rax,r15
    0x24bc598: add    rsp,0x20
    0x24bc59c: pop    rbx
    0x24bc59d: pop    r14
    0x24bc59f: pop    r15
    0x24bc5a1: ret
    0x24bc5a2: mov    rbx,rax
    0x24bc5a5: lea    rdi,[rsp+0x10]
    0x24bc5aa: call   1e7c780 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingModifiers>::~shared_ptr()@plt>
    0x24bc5af: jmp    24bc5b4
    0x24bc5b1: mov    rbx,rax
    0x24bc5b4: lea    rdi,[rsp+0x8]
    0x24bc5b9: call   1dff950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingModifiers>::~Allocator()@plt>
    0x24bc5be: mov    rdi,rbx
    0x24bc5c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bc520";
}
// XP2 pending 0x24bc5d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bc5d0: xor    eax,eax
    0x24bc5d2: cmp    QWORD PTR [rsi],0x0
    0x24bc5d6: sete   al
    0x24bc5d9: lea    eax,[rax+rax*4]
    0x24bc5dc: ret
    */
    throw "TODO: reconstruct 0x24bc5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>
// XP2 pending 0x24bc900
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::EffectFactory() {
    /* XP2 assembly
    0x24bc900: push   r14
    0x24bc902: push   rbx
    0x24bc903: push   rax
    0x24bc904: mov    rbx,rdi
    0x24bc907: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bc90c: mov    rax,QWORD PTR [rip+0x16533dd]        # 3b0fcf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>+0x90dc8>
    0x24bc913: add    rax,0x10
    0x24bc917: mov    QWORD PTR [rbx],rax
    0x24bc91a: lea    rdi,[rip+0x9dc653]        # 2e98f74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3844>
    0x24bc921: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bc926: mov    DWORD PTR [rbx+0x8],eax
    0x24bc929: add    rsp,0x8
    0x24bc92d: pop    rbx
    0x24bc92e: pop    r14
    0x24bc930: ret
    0x24bc931: mov    r14,rax
    0x24bc934: mov    rdi,rbx
    0x24bc937: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bc93c: mov    rdi,r14
    0x24bc93f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bc900";
}
// XP2 pending 0x24bca20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::~EffectFactory() {
    /* XP2 assembly
    0x24bca20: push   rbx
    0x24bca21: mov    rbx,rdi
    0x24bca24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bca29: mov    rdi,rbx
    0x24bca2c: pop    rbx
    0x24bca2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bca20";
}
// XP2 pending 0x24bca40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::GetTypeId() const {
    /* XP2 assembly
    0x24bca40: mov    eax,DWORD PTR [rdi+0x8]
    0x24bca43: ret
    */
    throw "TODO: reconstruct 0x24bca40";
}
// XP2 pending 0x24bca50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::GetTypeName() const {
    /* XP2 assembly
    0x24bca50: lea    rax,[rip+0x9dc51d]        # 2e98f74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3844>
    0x24bca57: ret
    */
    throw "TODO: reconstruct 0x24bca50";
}
// XP2 pending 0x24bca60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bca60: ret
    */
    throw "TODO: reconstruct 0x24bca60";
}
// XP2 pending 0x24bca70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bca70: mov    al,0x1
    0x24bca72: ret
    */
    throw "TODO: reconstruct 0x24bca70";
}
// XP2 pending 0x24bca80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bca80: push   r15
    0x24bca82: push   r14
    0x24bca84: push   rbx
    0x24bca85: sub    rsp,0x20
    0x24bca89: mov    r14,rdx
    0x24bca8c: mov    r15,rdi
    0x24bca8f: lea    rbx,[rsp+0x8]
    0x24bca94: mov    rdi,rbx
    0x24bca97: call   1f596d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::Allocator()@plt>
    0x24bca9c: lea    rdi,[rsp+0x10]
    0x24bcaa1: mov    rsi,rbx
    0x24bcaa4: call   1e83f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingReligionModifiers> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingReligionModifiers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingReligionModifiers> const&)@plt>
    0x24bcaa9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bcaae: test   rdi,rdi
    0x24bcab1: je     24bcada
    0x24bcab3: mov    rsi,r14
    0x24bcab6: call   1f85db0 <GameEffects::Effects::AdjustUnitHealingReligionModifiers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bcabb: test   al,al
    0x24bcabd: je     24bcada
    0x24bcabf: mov    rax,QWORD PTR [rsp+0x10]
    0x24bcac4: mov    QWORD PTR [r15],rax
    0x24bcac7: mov    rax,QWORD PTR [rsp+0x18]
    0x24bcacc: mov    QWORD PTR [r15+0x8],rax
    0x24bcad0: xorps  xmm0,xmm0
    0x24bcad3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bcad8: jmp    24bcae1
    0x24bcada: xorps  xmm0,xmm0
    0x24bcadd: movups XMMWORD PTR [r15],xmm0
    0x24bcae1: lea    rdi,[rsp+0x10]
    0x24bcae6: call   1e69360 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::~shared_ptr()@plt>
    0x24bcaeb: lea    rdi,[rsp+0x8]
    0x24bcaf0: call   1eb36a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::~Allocator()@plt>
    0x24bcaf5: mov    rax,r15
    0x24bcaf8: add    rsp,0x20
    0x24bcafc: pop    rbx
    0x24bcafd: pop    r14
    0x24bcaff: pop    r15
    0x24bcb01: ret
    0x24bcb02: mov    rbx,rax
    0x24bcb05: lea    rdi,[rsp+0x10]
    0x24bcb0a: call   1e69360 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::~shared_ptr()@plt>
    0x24bcb0f: jmp    24bcb14
    0x24bcb11: mov    rbx,rax
    0x24bcb14: lea    rdi,[rsp+0x8]
    0x24bcb19: call   1eb36a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::~Allocator()@plt>
    0x24bcb1e: mov    rdi,rbx
    0x24bcb21: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bca80";
}
// XP2 pending 0x24bcb30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bcb30: xor    eax,eax
    0x24bcb32: cmp    QWORD PTR [rsi],0x0
    0x24bcb36: sete   al
    0x24bcb39: lea    eax,[rax+rax*4]
    0x24bcb3c: ret
    */
    throw "TODO: reconstruct 0x24bcb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>
// XP2 pending 0x24bce60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::EffectFactory() {
    /* XP2 assembly
    0x24bce60: push   r14
    0x24bce62: push   rbx
    0x24bce63: push   rax
    0x24bce64: mov    rbx,rdi
    0x24bce67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bce6c: mov    rax,QWORD PTR [rip+0x165a435]        # 3b172a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>+0x982c0>
    0x24bce73: add    rax,0x10
    0x24bce77: mov    QWORD PTR [rbx],rax
    0x24bce7a: lea    rdi,[rip+0x9dc121]        # 2e98fa2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3872>
    0x24bce81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bce86: mov    DWORD PTR [rbx+0x8],eax
    0x24bce89: add    rsp,0x8
    0x24bce8d: pop    rbx
    0x24bce8e: pop    r14
    0x24bce90: ret
    0x24bce91: mov    r14,rax
    0x24bce94: mov    rdi,rbx
    0x24bce97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bce9c: mov    rdi,r14
    0x24bce9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bce60";
}
// XP2 pending 0x24bcf80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::~EffectFactory() {
    /* XP2 assembly
    0x24bcf80: push   rbx
    0x24bcf81: mov    rbx,rdi
    0x24bcf84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bcf89: mov    rdi,rbx
    0x24bcf8c: pop    rbx
    0x24bcf8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bcf80";
}
// XP2 pending 0x24bcfa0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::GetTypeId() const {
    /* XP2 assembly
    0x24bcfa0: mov    eax,DWORD PTR [rdi+0x8]
    0x24bcfa3: ret
    */
    throw "TODO: reconstruct 0x24bcfa0";
}
// XP2 pending 0x24bcfb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::GetTypeName() const {
    /* XP2 assembly
    0x24bcfb0: lea    rax,[rip+0x9dbfeb]        # 2e98fa2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3872>
    0x24bcfb7: ret
    */
    throw "TODO: reconstruct 0x24bcfb0";
}
// XP2 pending 0x24bcfc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bcfc0: ret
    */
    throw "TODO: reconstruct 0x24bcfc0";
}
// XP2 pending 0x24bcfd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bcfd0: mov    al,0x1
    0x24bcfd2: ret
    */
    throw "TODO: reconstruct 0x24bcfd0";
}
// XP2 pending 0x24bcfe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bcfe0: push   r15
    0x24bcfe2: push   r14
    0x24bcfe4: push   rbx
    0x24bcfe5: sub    rsp,0x20
    0x24bcfe9: mov    r14,rdx
    0x24bcfec: mov    rbx,rdi
    0x24bcfef: lea    r15,[rsp+0x8]
    0x24bcff4: mov    rdi,r15
    0x24bcff7: call   1ef96f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHiddenVisibility>::Allocator()@plt>
    0x24bcffc: lea    rdi,[rsp+0x10]
    0x24bd001: mov    rsi,r15
    0x24bd004: call   1efc7e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHiddenVisibility> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHiddenVisibility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHiddenVisibility>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHiddenVisibility> const&)@plt>
    0x24bd009: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bd00e: test   rdi,rdi
    0x24bd011: je     24bd036
    0x24bd013: mov    rsi,r14
    0x24bd016: call   1e9bb10 <GameEffects::Effects::AdjustUnitHiddenVisibility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bd01b: mov    rax,QWORD PTR [rsp+0x10]
    0x24bd020: mov    QWORD PTR [rbx],rax
    0x24bd023: mov    rax,QWORD PTR [rsp+0x18]
    0x24bd028: mov    QWORD PTR [rbx+0x8],rax
    0x24bd02c: xorps  xmm0,xmm0
    0x24bd02f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bd034: jmp    24bd03c
    0x24bd036: xorps  xmm0,xmm0
    0x24bd039: movups XMMWORD PTR [rbx],xmm0
    0x24bd03c: lea    rdi,[rsp+0x10]
    0x24bd041: call   1fab4a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHiddenVisibility>::~shared_ptr()@plt>
    0x24bd046: lea    rdi,[rsp+0x8]
    0x24bd04b: call   1f76b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHiddenVisibility>::~Allocator()@plt>
    0x24bd050: mov    rax,rbx
    0x24bd053: add    rsp,0x20
    0x24bd057: pop    rbx
    0x24bd058: pop    r14
    0x24bd05a: pop    r15
    0x24bd05c: ret
    0x24bd05d: mov    rbx,rax
    0x24bd060: lea    rdi,[rsp+0x10]
    0x24bd065: call   1fab4a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHiddenVisibility>::~shared_ptr()@plt>
    0x24bd06a: jmp    24bd06f
    0x24bd06c: mov    rbx,rax
    0x24bd06f: lea    rdi,[rsp+0x8]
    0x24bd074: call   1f76b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHiddenVisibility>::~Allocator()@plt>
    0x24bd079: mov    rdi,rbx
    0x24bd07c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bcfe0";
}
// XP2 pending 0x24bd090
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bd090: xor    eax,eax
    0x24bd092: cmp    QWORD PTR [rsi],0x0
    0x24bd096: sete   al
    0x24bd099: lea    eax,[rax+rax*4]
    0x24bd09c: ret
    */
    throw "TODO: reconstruct 0x24bd090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>
// XP2 pending 0x24bd3c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::EffectFactory() {
    /* XP2 assembly
    0x24bd3c0: push   r14
    0x24bd3c2: push   rbx
    0x24bd3c3: push   rax
    0x24bd3c4: mov    rbx,rdi
    0x24bd3c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bd3cc: mov    rax,QWORD PTR [rip+0x166457d]        # 3b21950 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>+0xa28a8>
    0x24bd3d3: add    rax,0x10
    0x24bd3d7: mov    QWORD PTR [rbx],rax
    0x24bd3da: lea    rdi,[rip+0x9dbbe6]        # 2e98fc7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3897>
    0x24bd3e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bd3e6: mov    DWORD PTR [rbx+0x8],eax
    0x24bd3e9: add    rsp,0x8
    0x24bd3ed: pop    rbx
    0x24bd3ee: pop    r14
    0x24bd3f0: ret
    0x24bd3f1: mov    r14,rax
    0x24bd3f4: mov    rdi,rbx
    0x24bd3f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bd3fc: mov    rdi,r14
    0x24bd3ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bd3c0";
}
// XP2 pending 0x24bd4e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24bd4e0: push   rbx
    0x24bd4e1: mov    rbx,rdi
    0x24bd4e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bd4e9: mov    rdi,rbx
    0x24bd4ec: pop    rbx
    0x24bd4ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bd4e0";
}
// XP2 pending 0x24bd500
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24bd500: mov    eax,DWORD PTR [rdi+0x8]
    0x24bd503: ret
    */
    throw "TODO: reconstruct 0x24bd500";
}
// XP2 pending 0x24bd510
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24bd510: lea    rax,[rip+0x9dbab0]        # 2e98fc7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3897>
    0x24bd517: ret
    */
    throw "TODO: reconstruct 0x24bd510";
}
// XP2 pending 0x24bd520
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bd520: ret
    */
    throw "TODO: reconstruct 0x24bd520";
}
// XP2 pending 0x24bd530
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bd530: mov    al,0x1
    0x24bd532: ret
    */
    throw "TODO: reconstruct 0x24bd530";
}
// XP2 pending 0x24bd540
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bd540: push   r15
    0x24bd542: push   r14
    0x24bd544: push   rbx
    0x24bd545: sub    rsp,0x20
    0x24bd549: mov    r14,rdx
    0x24bd54c: mov    rbx,rdi
    0x24bd54f: lea    r15,[rsp+0x8]
    0x24bd554: mov    rdi,r15
    0x24bd557: call   1f7cd00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::Allocator()@plt>
    0x24bd55c: lea    rdi,[rsp+0x10]
    0x24bd561: mov    rsi,r15
    0x24bd564: call   1f9fec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier> const&)@plt>
    0x24bd569: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bd56e: test   rdi,rdi
    0x24bd571: je     24bd596
    0x24bd573: mov    rsi,r14
    0x24bd576: call   1f617b0 <GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bd57b: mov    rax,QWORD PTR [rsp+0x10]
    0x24bd580: mov    QWORD PTR [rbx],rax
    0x24bd583: mov    rax,QWORD PTR [rsp+0x18]
    0x24bd588: mov    QWORD PTR [rbx+0x8],rax
    0x24bd58c: xorps  xmm0,xmm0
    0x24bd58f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bd594: jmp    24bd59c
    0x24bd596: xorps  xmm0,xmm0
    0x24bd599: movups XMMWORD PTR [rbx],xmm0
    0x24bd59c: lea    rdi,[rsp+0x10]
    0x24bd5a1: call   1f001f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::~shared_ptr()@plt>
    0x24bd5a6: lea    rdi,[rsp+0x8]
    0x24bd5ab: call   1e5b1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::~Allocator()@plt>
    0x24bd5b0: mov    rax,rbx
    0x24bd5b3: add    rsp,0x20
    0x24bd5b7: pop    rbx
    0x24bd5b8: pop    r14
    0x24bd5ba: pop    r15
    0x24bd5bc: ret
    0x24bd5bd: mov    rbx,rax
    0x24bd5c0: lea    rdi,[rsp+0x10]
    0x24bd5c5: call   1f001f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::~shared_ptr()@plt>
    0x24bd5ca: jmp    24bd5cf
    0x24bd5cc: mov    rbx,rax
    0x24bd5cf: lea    rdi,[rsp+0x8]
    0x24bd5d4: call   1e5b1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::~Allocator()@plt>
    0x24bd5d9: mov    rdi,rbx
    0x24bd5dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bd540";
}
// XP2 pending 0x24bd5f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bd5f0: xor    eax,eax
    0x24bd5f2: cmp    QWORD PTR [rsi],0x0
    0x24bd5f6: sete   al
    0x24bd5f9: lea    eax,[rax+rax*4]
    0x24bd5fc: ret
    */
    throw "TODO: reconstruct 0x24bd5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>
// XP2 pending 0x24bd920
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::EffectFactory() {
    /* XP2 assembly
    0x24bd920: push   r14
    0x24bd922: push   rbx
    0x24bd923: push   rax
    0x24bd924: mov    rbx,rdi
    0x24bd927: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bd92c: mov    rax,QWORD PTR [rip+0x1650495]        # 3b0ddc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>+0x8ec60>
    0x24bd933: add    rax,0x10
    0x24bd937: mov    QWORD PTR [rbx],rax
    0x24bd93a: lea    rdi,[rip+0x9db6b5]        # 2e98ff6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38c6>
    0x24bd941: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bd946: mov    DWORD PTR [rbx+0x8],eax
    0x24bd949: add    rsp,0x8
    0x24bd94d: pop    rbx
    0x24bd94e: pop    r14
    0x24bd950: ret
    0x24bd951: mov    r14,rax
    0x24bd954: mov    rdi,rbx
    0x24bd957: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bd95c: mov    rdi,r14
    0x24bd95f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bd920";
}
// XP2 pending 0x24bda40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::~EffectFactory() {
    /* XP2 assembly
    0x24bda40: push   rbx
    0x24bda41: mov    rbx,rdi
    0x24bda44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bda49: mov    rdi,rbx
    0x24bda4c: pop    rbx
    0x24bda4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bda40";
}
// XP2 pending 0x24bda60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::GetTypeId() const {
    /* XP2 assembly
    0x24bda60: mov    eax,DWORD PTR [rdi+0x8]
    0x24bda63: ret
    */
    throw "TODO: reconstruct 0x24bda60";
}
// XP2 pending 0x24bda70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::GetTypeName() const {
    /* XP2 assembly
    0x24bda70: lea    rax,[rip+0x9db57f]        # 2e98ff6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38c6>
    0x24bda77: ret
    */
    throw "TODO: reconstruct 0x24bda70";
}
// XP2 pending 0x24bda80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bda80: ret
    */
    throw "TODO: reconstruct 0x24bda80";
}
// XP2 pending 0x24bda90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bda90: mov    al,0x1
    0x24bda92: ret
    */
    throw "TODO: reconstruct 0x24bda90";
}
// XP2 pending 0x24bdaa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bdaa0: push   r15
    0x24bdaa2: push   r14
    0x24bdaa4: push   rbx
    0x24bdaa5: sub    rsp,0x20
    0x24bdaa9: mov    r14,rdx
    0x24bdaac: mov    rbx,rdi
    0x24bdaaf: lea    r15,[rsp+0x8]
    0x24bdab4: mov    rdi,r15
    0x24bdab7: call   1f0c580 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::Allocator()@plt>
    0x24bdabc: lea    rdi,[rsp+0x10]
    0x24bdac1: mov    rsi,r15
    0x24bdac4: call   1f63ac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreCliffWalls> const&)@plt>
    0x24bdac9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bdace: test   rdi,rdi
    0x24bdad1: je     24bdaf6
    0x24bdad3: mov    rsi,r14
    0x24bdad6: call   1e1d090 <GameEffects::Effects::AdjustUnitIgnoreCliffWalls::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bdadb: mov    rax,QWORD PTR [rsp+0x10]
    0x24bdae0: mov    QWORD PTR [rbx],rax
    0x24bdae3: mov    rax,QWORD PTR [rsp+0x18]
    0x24bdae8: mov    QWORD PTR [rbx+0x8],rax
    0x24bdaec: xorps  xmm0,xmm0
    0x24bdaef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bdaf4: jmp    24bdafc
    0x24bdaf6: xorps  xmm0,xmm0
    0x24bdaf9: movups XMMWORD PTR [rbx],xmm0
    0x24bdafc: lea    rdi,[rsp+0x10]
    0x24bdb01: call   1f5c9a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::~shared_ptr()@plt>
    0x24bdb06: lea    rdi,[rsp+0x8]
    0x24bdb0b: call   1e0cfe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::~Allocator()@plt>
    0x24bdb10: mov    rax,rbx
    0x24bdb13: add    rsp,0x20
    0x24bdb17: pop    rbx
    0x24bdb18: pop    r14
    0x24bdb1a: pop    r15
    0x24bdb1c: ret
    0x24bdb1d: mov    rbx,rax
    0x24bdb20: lea    rdi,[rsp+0x10]
    0x24bdb25: call   1f5c9a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::~shared_ptr()@plt>
    0x24bdb2a: jmp    24bdb2f
    0x24bdb2c: mov    rbx,rax
    0x24bdb2f: lea    rdi,[rsp+0x8]
    0x24bdb34: call   1e0cfe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::~Allocator()@plt>
    0x24bdb39: mov    rdi,rbx
    0x24bdb3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bdaa0";
}
// XP2 pending 0x24bdb50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bdb50: xor    eax,eax
    0x24bdb52: cmp    QWORD PTR [rsi],0x0
    0x24bdb56: sete   al
    0x24bdb59: lea    eax,[rax+rax*4]
    0x24bdb5c: ret
    */
    throw "TODO: reconstruct 0x24bdb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>
// XP2 pending 0x2612eb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::EffectFactory() {
    /* XP2 assembly
    0x2612eb0: push   r14
    0x2612eb2: push   rbx
    0x2612eb3: push   rax
    0x2612eb4: mov    rbx,rdi
    0x2612eb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2612ebc: mov    rax,QWORD PTR [rip+0x15092a5]        # 3b1c168 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>+0x781f0>
    0x2612ec3: add    rax,0x10
    0x2612ec7: mov    QWORD PTR [rbx],rax
    0x2612eca: lea    rdi,[rip+0x890e4f]        # 2ea3d20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5f0>
    0x2612ed1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2612ed6: mov    DWORD PTR [rbx+0x8],eax
    0x2612ed9: add    rsp,0x8
    0x2612edd: pop    rbx
    0x2612ede: pop    r14
    0x2612ee0: ret
    0x2612ee1: mov    r14,rax
    0x2612ee4: mov    rdi,rbx
    0x2612ee7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2612eec: mov    rdi,r14
    0x2612eef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2612eb0";
}
// XP2 pending 0x2612fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::~EffectFactory() {
    /* XP2 assembly
    0x2612fd0: push   rbx
    0x2612fd1: mov    rbx,rdi
    0x2612fd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2612fd9: mov    rdi,rbx
    0x2612fdc: pop    rbx
    0x2612fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2612fd0";
}
// XP2 pending 0x2612ff0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::GetTypeId() const {
    /* XP2 assembly
    0x2612ff0: mov    eax,DWORD PTR [rdi+0x8]
    0x2612ff3: ret
    */
    throw "TODO: reconstruct 0x2612ff0";
}
// XP2 pending 0x2613000
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::GetTypeName() const {
    /* XP2 assembly
    0x2613000: lea    rax,[rip+0x890d19]        # 2ea3d20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5f0>
    0x2613007: ret
    */
    throw "TODO: reconstruct 0x2613000";
}
// XP2 pending 0x2613010
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2613010: ret
    */
    throw "TODO: reconstruct 0x2613010";
}
// XP2 pending 0x2613020
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2613020: mov    al,0x1
    0x2613022: ret
    */
    throw "TODO: reconstruct 0x2613020";
}
// XP2 pending 0x2613030
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2613030: push   r15
    0x2613032: push   r14
    0x2613034: push   rbx
    0x2613035: sub    rsp,0x20
    0x2613039: mov    r14,rdx
    0x261303c: mov    rbx,rdi
    0x261303f: lea    r15,[rsp+0x8]
    0x2613044: mov    rdi,r15
    0x2613047: call   1fa0ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::Allocator()@plt>
    0x261304c: lea    rdi,[rsp+0x10]
    0x2613051: mov    rsi,r15
    0x2613054: call   1fa5650 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty> const&)@plt>
    0x2613059: mov    rdi,QWORD PTR [rsp+0x10]
    0x261305e: test   rdi,rdi
    0x2613061: je     2613086
    0x2613063: mov    rsi,r14
    0x2613066: call   1efc740 <GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261306b: mov    rax,QWORD PTR [rsp+0x10]
    0x2613070: mov    QWORD PTR [rbx],rax
    0x2613073: mov    rax,QWORD PTR [rsp+0x18]
    0x2613078: mov    QWORD PTR [rbx+0x8],rax
    0x261307c: xorps  xmm0,xmm0
    0x261307f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2613084: jmp    261308c
    0x2613086: xorps  xmm0,xmm0
    0x2613089: movups XMMWORD PTR [rbx],xmm0
    0x261308c: lea    rdi,[rsp+0x10]
    0x2613091: call   1eaa810 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::~shared_ptr()@plt>
    0x2613096: lea    rdi,[rsp+0x8]
    0x261309b: call   1eaf320 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::~Allocator()@plt>
    0x26130a0: mov    rax,rbx
    0x26130a3: add    rsp,0x20
    0x26130a7: pop    rbx
    0x26130a8: pop    r14
    0x26130aa: pop    r15
    0x26130ac: ret
    0x26130ad: mov    rbx,rax
    0x26130b0: lea    rdi,[rsp+0x10]
    0x26130b5: call   1eaa810 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::~shared_ptr()@plt>
    0x26130ba: jmp    26130bf
    0x26130bc: mov    rbx,rax
    0x26130bf: lea    rdi,[rsp+0x8]
    0x26130c4: call   1eaf320 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::~Allocator()@plt>
    0x26130c9: mov    rdi,rbx
    0x26130cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613030";
}
// XP2 pending 0x26130e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26130e0: xor    eax,eax
    0x26130e2: cmp    QWORD PTR [rsi],0x0
    0x26130e6: sete   al
    0x26130e9: lea    eax,[rax+rax*4]
    0x26130ec: ret
    */
    throw "TODO: reconstruct 0x26130e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>
// XP2 pending 0x24bde80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::EffectFactory() {
    /* XP2 assembly
    0x24bde80: push   r14
    0x24bde82: push   rbx
    0x24bde83: push   rax
    0x24bde84: mov    rbx,rdi
    0x24bde87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bde8c: mov    rax,QWORD PTR [rip+0x1652e45]        # 3b10cd8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>+0x91ab0>
    0x24bde93: add    rax,0x10
    0x24bde97: mov    QWORD PTR [rbx],rax
    0x24bde9a: lea    rdi,[rip+0x9db17b]        # 2e9901c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38ec>
    0x24bdea1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bdea6: mov    DWORD PTR [rbx+0x8],eax
    0x24bdea9: add    rsp,0x8
    0x24bdead: pop    rbx
    0x24bdeae: pop    r14
    0x24bdeb0: ret
    0x24bdeb1: mov    r14,rax
    0x24bdeb4: mov    rdi,rbx
    0x24bdeb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bdebc: mov    rdi,r14
    0x24bdebf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bde80";
}
// XP2 pending 0x24bdfa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::~EffectFactory() {
    /* XP2 assembly
    0x24bdfa0: push   rbx
    0x24bdfa1: mov    rbx,rdi
    0x24bdfa4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bdfa9: mov    rdi,rbx
    0x24bdfac: pop    rbx
    0x24bdfad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bdfa0";
}
// XP2 pending 0x24bdfc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::GetTypeId() const {
    /* XP2 assembly
    0x24bdfc0: mov    eax,DWORD PTR [rdi+0x8]
    0x24bdfc3: ret
    */
    throw "TODO: reconstruct 0x24bdfc0";
}
// XP2 pending 0x24bdfd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::GetTypeName() const {
    /* XP2 assembly
    0x24bdfd0: lea    rax,[rip+0x9db045]        # 2e9901c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38ec>
    0x24bdfd7: ret
    */
    throw "TODO: reconstruct 0x24bdfd0";
}
// XP2 pending 0x24bdfe0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bdfe0: mov    rdi,rsi
    0x24bdfe3: jmp    1f4a940 <GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24bdfe0";
}
// XP2 pending 0x24bdff0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bdff0: mov    al,0x1
    0x24bdff2: ret
    */
    throw "TODO: reconstruct 0x24bdff0";
}
// XP2 pending 0x24be000
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24be000: push   r15
    0x24be002: push   r14
    0x24be004: push   rbx
    0x24be005: sub    rsp,0x20
    0x24be009: mov    r14,rdx
    0x24be00c: mov    rbx,rdi
    0x24be00f: lea    r15,[rsp+0x8]
    0x24be014: mov    rdi,r15
    0x24be017: call   1e61910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::Allocator()@plt>
    0x24be01c: lea    rdi,[rsp+0x10]
    0x24be021: mov    rsi,r15
    0x24be024: call   1e98630 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance> const&)@plt>
    0x24be029: mov    rdi,QWORD PTR [rsp+0x10]
    0x24be02e: test   rdi,rdi
    0x24be031: je     24be056
    0x24be033: mov    rsi,r14
    0x24be036: call   1eaf930 <GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24be03b: mov    rax,QWORD PTR [rsp+0x10]
    0x24be040: mov    QWORD PTR [rbx],rax
    0x24be043: mov    rax,QWORD PTR [rsp+0x18]
    0x24be048: mov    QWORD PTR [rbx+0x8],rax
    0x24be04c: xorps  xmm0,xmm0
    0x24be04f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24be054: jmp    24be05c
    0x24be056: xorps  xmm0,xmm0
    0x24be059: movups XMMWORD PTR [rbx],xmm0
    0x24be05c: lea    rdi,[rsp+0x10]
    0x24be061: call   1f8df80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::~shared_ptr()@plt>
    0x24be066: lea    rdi,[rsp+0x8]
    0x24be06b: call   1ea7350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::~Allocator()@plt>
    0x24be070: mov    rax,rbx
    0x24be073: add    rsp,0x20
    0x24be077: pop    rbx
    0x24be078: pop    r14
    0x24be07a: pop    r15
    0x24be07c: ret
    0x24be07d: mov    rbx,rax
    0x24be080: lea    rdi,[rsp+0x10]
    0x24be085: call   1f8df80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::~shared_ptr()@plt>
    0x24be08a: jmp    24be08f
    0x24be08c: mov    rbx,rax
    0x24be08f: lea    rdi,[rsp+0x8]
    0x24be094: call   1ea7350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::~Allocator()@plt>
    0x24be099: mov    rdi,rbx
    0x24be09c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24be000";
}
// XP2 pending 0x24be0b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24be0b0: xor    eax,eax
    0x24be0b2: cmp    QWORD PTR [rsi],0x0
    0x24be0b6: sete   al
    0x24be0b9: lea    eax,[rax+rax*4]
    0x24be0bc: ret
    */
    throw "TODO: reconstruct 0x24be0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>
// XP2 pending 0x24be3e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::EffectFactory() {
    /* XP2 assembly
    0x24be3e0: push   r14
    0x24be3e2: push   rbx
    0x24be3e3: push   rax
    0x24be3e4: mov    rbx,rdi
    0x24be3e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24be3ec: mov    rax,QWORD PTR [rip+0x164e605]        # 3b0c9f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>+0x8d710>
    0x24be3f3: add    rax,0x10
    0x24be3f7: mov    QWORD PTR [rbx],rax
    0x24be3fa: lea    rdi,[rip+0x9dacf5]        # 2e990f6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c6>
    0x24be401: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24be406: mov    DWORD PTR [rbx+0x8],eax
    0x24be409: add    rsp,0x8
    0x24be40d: pop    rbx
    0x24be40e: pop    r14
    0x24be410: ret
    0x24be411: mov    r14,rax
    0x24be414: mov    rdi,rbx
    0x24be417: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24be41c: mov    rdi,r14
    0x24be41f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24be3e0";
}
// XP2 pending 0x24be500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::~EffectFactory() {
    /* XP2 assembly
    0x24be500: push   rbx
    0x24be501: mov    rbx,rdi
    0x24be504: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24be509: mov    rdi,rbx
    0x24be50c: pop    rbx
    0x24be50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24be500";
}
// XP2 pending 0x24be520
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::GetTypeId() const {
    /* XP2 assembly
    0x24be520: mov    eax,DWORD PTR [rdi+0x8]
    0x24be523: ret
    */
    throw "TODO: reconstruct 0x24be520";
}
// XP2 pending 0x24be530
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::GetTypeName() const {
    /* XP2 assembly
    0x24be530: lea    rax,[rip+0x9dabbf]        # 2e990f6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c6>
    0x24be537: ret
    */
    throw "TODO: reconstruct 0x24be530";
}
// XP2 pending 0x24be540
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24be540: ret
    */
    throw "TODO: reconstruct 0x24be540";
}
// XP2 pending 0x24be550
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24be550: mov    al,0x1
    0x24be552: ret
    */
    throw "TODO: reconstruct 0x24be550";
}
// XP2 pending 0x24be560
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24be560: push   r15
    0x24be562: push   r14
    0x24be564: push   rbx
    0x24be565: sub    rsp,0x20
    0x24be569: mov    r14,rdx
    0x24be56c: mov    rbx,rdi
    0x24be56f: lea    r15,[rsp+0x8]
    0x24be574: mov    rdi,r15
    0x24be577: call   1ead160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRivers>::Allocator()@plt>
    0x24be57c: lea    rdi,[rsp+0x10]
    0x24be581: mov    rsi,r15
    0x24be584: call   1e04eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRivers> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRivers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRivers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRivers> const&)@plt>
    0x24be589: mov    rdi,QWORD PTR [rsp+0x10]
    0x24be58e: test   rdi,rdi
    0x24be591: je     24be5b6
    0x24be593: mov    rsi,r14
    0x24be596: call   1ebb080 <GameEffects::Effects::AdjustUnitIgnoreRivers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24be59b: mov    rax,QWORD PTR [rsp+0x10]
    0x24be5a0: mov    QWORD PTR [rbx],rax
    0x24be5a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24be5a8: mov    QWORD PTR [rbx+0x8],rax
    0x24be5ac: xorps  xmm0,xmm0
    0x24be5af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24be5b4: jmp    24be5bc
    0x24be5b6: xorps  xmm0,xmm0
    0x24be5b9: movups XMMWORD PTR [rbx],xmm0
    0x24be5bc: lea    rdi,[rsp+0x10]
    0x24be5c1: call   1e70060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRivers>::~shared_ptr()@plt>
    0x24be5c6: lea    rdi,[rsp+0x8]
    0x24be5cb: call   1fad7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRivers>::~Allocator()@plt>
    0x24be5d0: mov    rax,rbx
    0x24be5d3: add    rsp,0x20
    0x24be5d7: pop    rbx
    0x24be5d8: pop    r14
    0x24be5da: pop    r15
    0x24be5dc: ret
    0x24be5dd: mov    rbx,rax
    0x24be5e0: lea    rdi,[rsp+0x10]
    0x24be5e5: call   1e70060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreRivers>::~shared_ptr()@plt>
    0x24be5ea: jmp    24be5ef
    0x24be5ec: mov    rbx,rax
    0x24be5ef: lea    rdi,[rsp+0x8]
    0x24be5f4: call   1fad7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreRivers>::~Allocator()@plt>
    0x24be5f9: mov    rdi,rbx
    0x24be5fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24be560";
}
// XP2 pending 0x24be610
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24be610: xor    eax,eax
    0x24be612: cmp    QWORD PTR [rsi],0x0
    0x24be616: sete   al
    0x24be619: lea    eax,[rax+rax*4]
    0x24be61c: ret
    */
    throw "TODO: reconstruct 0x24be610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>
// XP2 pending 0x24be940
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::EffectFactory() {
    /* XP2 assembly
    0x24be940: push   r14
    0x24be942: push   rbx
    0x24be943: push   rax
    0x24be944: mov    rbx,rdi
    0x24be947: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24be94c: mov    rax,QWORD PTR [rip+0x1648075]        # 3b069c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>+0x87620>
    0x24be953: add    rax,0x10
    0x24be957: mov    QWORD PTR [rbx],rax
    0x24be95a: lea    rdi,[rip+0x9da7b6]        # 2e99117 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39e7>
    0x24be961: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24be966: mov    DWORD PTR [rbx+0x8],eax
    0x24be969: add    rsp,0x8
    0x24be96d: pop    rbx
    0x24be96e: pop    r14
    0x24be970: ret
    0x24be971: mov    r14,rax
    0x24be974: mov    rdi,rbx
    0x24be977: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24be97c: mov    rdi,r14
    0x24be97f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24be940";
}
// XP2 pending 0x24bea60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::~EffectFactory() {
    /* XP2 assembly
    0x24bea60: push   rbx
    0x24bea61: mov    rbx,rdi
    0x24bea64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bea69: mov    rdi,rbx
    0x24bea6c: pop    rbx
    0x24bea6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bea60";
}
// XP2 pending 0x24bea80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::GetTypeId() const {
    /* XP2 assembly
    0x24bea80: mov    eax,DWORD PTR [rdi+0x8]
    0x24bea83: ret
    */
    throw "TODO: reconstruct 0x24bea80";
}
// XP2 pending 0x24bea90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::GetTypeName() const {
    /* XP2 assembly
    0x24bea90: lea    rax,[rip+0x9da680]        # 2e99117 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39e7>
    0x24bea97: ret
    */
    throw "TODO: reconstruct 0x24bea90";
}
// XP2 pending 0x24beaa0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24beaa0: ret
    */
    throw "TODO: reconstruct 0x24beaa0";
}
// XP2 pending 0x24beab0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24beab0: mov    al,0x1
    0x24beab2: ret
    */
    throw "TODO: reconstruct 0x24beab0";
}
// XP2 pending 0x24beac0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24beac0: push   r15
    0x24beac2: push   r14
    0x24beac4: push   rbx
    0x24beac5: sub    rsp,0x20
    0x24beac9: mov    r14,rdx
    0x24beacc: mov    rbx,rdi
    0x24beacf: lea    r15,[rsp+0x8]
    0x24bead4: mov    rdi,r15
    0x24bead7: call   1facae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreShores>::Allocator()@plt>
    0x24beadc: lea    rdi,[rsp+0x10]
    0x24beae1: mov    rsi,r15
    0x24beae4: call   1e09190 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreShores> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreShores>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreShores>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreShores> const&)@plt>
    0x24beae9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24beaee: test   rdi,rdi
    0x24beaf1: je     24beb16
    0x24beaf3: mov    rsi,r14
    0x24beaf6: call   1e88d20 <GameEffects::Effects::AdjustUnitIgnoreShores::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24beafb: mov    rax,QWORD PTR [rsp+0x10]
    0x24beb00: mov    QWORD PTR [rbx],rax
    0x24beb03: mov    rax,QWORD PTR [rsp+0x18]
    0x24beb08: mov    QWORD PTR [rbx+0x8],rax
    0x24beb0c: xorps  xmm0,xmm0
    0x24beb0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24beb14: jmp    24beb1c
    0x24beb16: xorps  xmm0,xmm0
    0x24beb19: movups XMMWORD PTR [rbx],xmm0
    0x24beb1c: lea    rdi,[rsp+0x10]
    0x24beb21: call   1ede3d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreShores>::~shared_ptr()@plt>
    0x24beb26: lea    rdi,[rsp+0x8]
    0x24beb2b: call   1eeaad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreShores>::~Allocator()@plt>
    0x24beb30: mov    rax,rbx
    0x24beb33: add    rsp,0x20
    0x24beb37: pop    rbx
    0x24beb38: pop    r14
    0x24beb3a: pop    r15
    0x24beb3c: ret
    0x24beb3d: mov    rbx,rax
    0x24beb40: lea    rdi,[rsp+0x10]
    0x24beb45: call   1ede3d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreShores>::~shared_ptr()@plt>
    0x24beb4a: jmp    24beb4f
    0x24beb4c: mov    rbx,rax
    0x24beb4f: lea    rdi,[rsp+0x8]
    0x24beb54: call   1eeaad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreShores>::~Allocator()@plt>
    0x24beb59: mov    rdi,rbx
    0x24beb5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24beac0";
}
// XP2 pending 0x24beb70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24beb70: xor    eax,eax
    0x24beb72: cmp    QWORD PTR [rsi],0x0
    0x24beb76: sete   al
    0x24beb79: lea    eax,[rax+rax*4]
    0x24beb7c: ret
    */
    throw "TODO: reconstruct 0x24beb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>
// XP2 pending 0x2613410
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::EffectFactory() {
    /* XP2 assembly
    0x2613410: push   r14
    0x2613412: push   rbx
    0x2613413: push   rax
    0x2613414: mov    rbx,rdi
    0x2613417: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261341c: mov    rax,QWORD PTR [rip+0x1506205]        # 3b19628 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>+0x755f0>
    0x2613423: add    rax,0x10
    0x2613427: mov    QWORD PTR [rbx],rax
    0x261342a: lea    rdi,[rip+0x890924]        # 2ea3d55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe625>
    0x2613431: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2613436: mov    DWORD PTR [rbx+0x8],eax
    0x2613439: add    rsp,0x8
    0x261343d: pop    rbx
    0x261343e: pop    r14
    0x2613440: ret
    0x2613441: mov    r14,rax
    0x2613444: mov    rdi,rbx
    0x2613447: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261344c: mov    rdi,r14
    0x261344f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613410";
}
// XP2 pending 0x2613530
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::~EffectFactory() {
    /* XP2 assembly
    0x2613530: push   rbx
    0x2613531: mov    rbx,rdi
    0x2613534: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2613539: mov    rdi,rbx
    0x261353c: pop    rbx
    0x261353d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2613530";
}
// XP2 pending 0x2613550
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::GetTypeId() const {
    /* XP2 assembly
    0x2613550: mov    eax,DWORD PTR [rdi+0x8]
    0x2613553: ret
    */
    throw "TODO: reconstruct 0x2613550";
}
// XP2 pending 0x2613560
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::GetTypeName() const {
    /* XP2 assembly
    0x2613560: lea    rax,[rip+0x8907ee]        # 2ea3d55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe625>
    0x2613567: ret
    */
    throw "TODO: reconstruct 0x2613560";
}
// XP2 pending 0x2613570
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2613570: ret
    */
    throw "TODO: reconstruct 0x2613570";
}
// XP2 pending 0x2613580
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2613580: mov    al,0x1
    0x2613582: ret
    */
    throw "TODO: reconstruct 0x2613580";
}
// XP2 pending 0x2613590
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2613590: push   r15
    0x2613592: push   r14
    0x2613594: push   rbx
    0x2613595: sub    rsp,0x20
    0x2613599: mov    r14,rdx
    0x261359c: mov    rbx,rdi
    0x261359f: lea    r15,[rsp+0x8]
    0x26135a4: mov    rdi,r15
    0x26135a7: call   1e59810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::Allocator()@plt>
    0x26135ac: lea    rdi,[rsp+0x10]
    0x26135b1: mov    rsi,r15
    0x26135b4: call   1ea20e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied> const&)@plt>
    0x26135b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26135be: test   rdi,rdi
    0x26135c1: je     26135e6
    0x26135c3: mov    rsi,r14
    0x26135c6: call   1e7e010 <GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26135cb: mov    rax,QWORD PTR [rsp+0x10]
    0x26135d0: mov    QWORD PTR [rbx],rax
    0x26135d3: mov    rax,QWORD PTR [rsp+0x18]
    0x26135d8: mov    QWORD PTR [rbx+0x8],rax
    0x26135dc: xorps  xmm0,xmm0
    0x26135df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26135e4: jmp    26135ec
    0x26135e6: xorps  xmm0,xmm0
    0x26135e9: movups XMMWORD PTR [rbx],xmm0
    0x26135ec: lea    rdi,[rsp+0x10]
    0x26135f1: call   1fa6da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::~shared_ptr()@plt>
    0x26135f6: lea    rdi,[rsp+0x8]
    0x26135fb: call   1e258b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::~Allocator()@plt>
    0x2613600: mov    rax,rbx
    0x2613603: add    rsp,0x20
    0x2613607: pop    rbx
    0x2613608: pop    r14
    0x261360a: pop    r15
    0x261360c: ret
    0x261360d: mov    rbx,rax
    0x2613610: lea    rdi,[rsp+0x10]
    0x2613615: call   1fa6da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::~shared_ptr()@plt>
    0x261361a: jmp    261361f
    0x261361c: mov    rbx,rax
    0x261361f: lea    rdi,[rsp+0x8]
    0x2613624: call   1e258b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::~Allocator()@plt>
    0x2613629: mov    rdi,rbx
    0x261362c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613590";
}
// XP2 pending 0x2613640
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2613640: xor    eax,eax
    0x2613642: cmp    QWORD PTR [rsi],0x0
    0x2613646: sete   al
    0x2613649: lea    eax,[rax+rax*4]
    0x261364c: ret
    */
    throw "TODO: reconstruct 0x2613640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>
// XP2 pending 0x24beea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::EffectFactory() {
    /* XP2 assembly
    0x24beea0: push   r14
    0x24beea2: push   rbx
    0x24beea3: push   rax
    0x24beea4: mov    rbx,rdi
    0x24beea7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24beeac: mov    rax,QWORD PTR [rip+0x16504cd]        # 3b0f380 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>+0x8ff18>
    0x24beeb3: add    rax,0x10
    0x24beeb7: mov    QWORD PTR [rbx],rax
    0x24beeba: lea    rdi,[rip+0x9543ce]        # 2e1328f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17df>
    0x24beec1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24beec6: mov    DWORD PTR [rbx+0x8],eax
    0x24beec9: add    rsp,0x8
    0x24beecd: pop    rbx
    0x24beece: pop    r14
    0x24beed0: ret
    0x24beed1: mov    r14,rax
    0x24beed4: mov    rdi,rbx
    0x24beed7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24beedc: mov    rdi,r14
    0x24beedf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24beea0";
}
// XP2 pending 0x24befc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::~EffectFactory() {
    /* XP2 assembly
    0x24befc0: push   rbx
    0x24befc1: mov    rbx,rdi
    0x24befc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24befc9: mov    rdi,rbx
    0x24befcc: pop    rbx
    0x24befcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24befc0";
}
// XP2 pending 0x24befe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::GetTypeId() const {
    /* XP2 assembly
    0x24befe0: mov    eax,DWORD PTR [rdi+0x8]
    0x24befe3: ret
    */
    throw "TODO: reconstruct 0x24befe0";
}
// XP2 pending 0x24beff0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::GetTypeName() const {
    /* XP2 assembly
    0x24beff0: lea    rax,[rip+0x954298]        # 2e1328f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17df>
    0x24beff7: ret
    */
    throw "TODO: reconstruct 0x24beff0";
}
// XP2 pending 0x24bf000
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bf000: ret
    */
    throw "TODO: reconstruct 0x24bf000";
}
// XP2 pending 0x24bf010
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bf010: mov    al,0x1
    0x24bf012: ret
    */
    throw "TODO: reconstruct 0x24bf010";
}
// XP2 pending 0x24bf020
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bf020: push   r15
    0x24bf022: push   r14
    0x24bf024: push   rbx
    0x24bf025: sub    rsp,0x20
    0x24bf029: mov    r14,rdx
    0x24bf02c: mov    rbx,rdi
    0x24bf02f: lea    r15,[rsp+0x8]
    0x24bf034: mov    rdi,r15
    0x24bf037: call   1e5ae70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::Allocator()@plt>
    0x24bf03c: lea    rdi,[rsp+0x10]
    0x24bf041: mov    rsi,r15
    0x24bf044: call   1f999a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreTerrainCost> const&)@plt>
    0x24bf049: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bf04e: test   rdi,rdi
    0x24bf051: je     24bf076
    0x24bf053: mov    rsi,r14
    0x24bf056: call   1f37160 <GameEffects::Effects::AdjustUnitIgnoreTerrainCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bf05b: mov    rax,QWORD PTR [rsp+0x10]
    0x24bf060: mov    QWORD PTR [rbx],rax
    0x24bf063: mov    rax,QWORD PTR [rsp+0x18]
    0x24bf068: mov    QWORD PTR [rbx+0x8],rax
    0x24bf06c: xorps  xmm0,xmm0
    0x24bf06f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bf074: jmp    24bf07c
    0x24bf076: xorps  xmm0,xmm0
    0x24bf079: movups XMMWORD PTR [rbx],xmm0
    0x24bf07c: lea    rdi,[rsp+0x10]
    0x24bf081: call   1f41250 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::~shared_ptr()@plt>
    0x24bf086: lea    rdi,[rsp+0x8]
    0x24bf08b: call   1e474f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::~Allocator()@plt>
    0x24bf090: mov    rax,rbx
    0x24bf093: add    rsp,0x20
    0x24bf097: pop    rbx
    0x24bf098: pop    r14
    0x24bf09a: pop    r15
    0x24bf09c: ret
    0x24bf09d: mov    rbx,rax
    0x24bf0a0: lea    rdi,[rsp+0x10]
    0x24bf0a5: call   1f41250 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::~shared_ptr()@plt>
    0x24bf0aa: jmp    24bf0af
    0x24bf0ac: mov    rbx,rax
    0x24bf0af: lea    rdi,[rsp+0x8]
    0x24bf0b4: call   1e474f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::~Allocator()@plt>
    0x24bf0b9: mov    rdi,rbx
    0x24bf0bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bf020";
}
// XP2 pending 0x24bf0d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreTerrainCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bf0d0: xor    eax,eax
    0x24bf0d2: cmp    QWORD PTR [rsi],0x0
    0x24bf0d6: sete   al
    0x24bf0d9: lea    eax,[rax+rax*4]
    0x24bf0dc: ret
    */
    throw "TODO: reconstruct 0x24bf0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>
// XP2 pending 0x24bf410
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::EffectFactory() {
    /* XP2 assembly
    0x24bf410: push   r14
    0x24bf412: push   rbx
    0x24bf413: push   rax
    0x24bf414: mov    rbx,rdi
    0x24bf417: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bf41c: mov    rax,QWORD PTR [rip+0x164acc5]        # 3b0a0e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>+0x8abc0>
    0x24bf423: add    rax,0x10
    0x24bf427: mov    QWORD PTR [rbx],rax
    0x24bf42a: lea    rdi,[rip+0x953fb2]        # 2e133e3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1933>
    0x24bf431: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bf436: mov    DWORD PTR [rbx+0x8],eax
    0x24bf439: add    rsp,0x8
    0x24bf43d: pop    rbx
    0x24bf43e: pop    r14
    0x24bf440: ret
    0x24bf441: mov    r14,rax
    0x24bf444: mov    rdi,rbx
    0x24bf447: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bf44c: mov    rdi,r14
    0x24bf44f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bf410";
}
// XP2 pending 0x24bf530
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::~EffectFactory() {
    /* XP2 assembly
    0x24bf530: push   rbx
    0x24bf531: mov    rbx,rdi
    0x24bf534: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bf539: mov    rdi,rbx
    0x24bf53c: pop    rbx
    0x24bf53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bf530";
}
// XP2 pending 0x24bf550
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::GetTypeId() const {
    /* XP2 assembly
    0x24bf550: mov    eax,DWORD PTR [rdi+0x8]
    0x24bf553: ret
    */
    throw "TODO: reconstruct 0x24bf550";
}
// XP2 pending 0x24bf560
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::GetTypeName() const {
    /* XP2 assembly
    0x24bf560: lea    rax,[rip+0x953e7c]        # 2e133e3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1933>
    0x24bf567: ret
    */
    throw "TODO: reconstruct 0x24bf560";
}
// XP2 pending 0x24bf570
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bf570: ret
    */
    throw "TODO: reconstruct 0x24bf570";
}
// XP2 pending 0x24bf580
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bf580: mov    al,0x1
    0x24bf582: ret
    */
    throw "TODO: reconstruct 0x24bf580";
}
// XP2 pending 0x24bf590
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bf590: push   r15
    0x24bf592: push   r14
    0x24bf594: push   rbx
    0x24bf595: sub    rsp,0x20
    0x24bf599: mov    r14,rdx
    0x24bf59c: mov    rbx,rdi
    0x24bf59f: lea    r15,[rsp+0x8]
    0x24bf5a4: mov    rdi,r15
    0x24bf5a7: call   1eaa530 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreZoc>::Allocator()@plt>
    0x24bf5ac: lea    rdi,[rsp+0x10]
    0x24bf5b1: mov    rsi,r15
    0x24bf5b4: call   1f9b8e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreZoc> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreZoc>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreZoc>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreZoc> const&)@plt>
    0x24bf5b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bf5be: test   rdi,rdi
    0x24bf5c1: je     24bf5e6
    0x24bf5c3: mov    rsi,r14
    0x24bf5c6: call   1ebfe00 <GameEffects::Effects::AdjustUnitIgnoreZoc::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bf5cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24bf5d0: mov    QWORD PTR [rbx],rax
    0x24bf5d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24bf5d8: mov    QWORD PTR [rbx+0x8],rax
    0x24bf5dc: xorps  xmm0,xmm0
    0x24bf5df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bf5e4: jmp    24bf5ec
    0x24bf5e6: xorps  xmm0,xmm0
    0x24bf5e9: movups XMMWORD PTR [rbx],xmm0
    0x24bf5ec: lea    rdi,[rsp+0x10]
    0x24bf5f1: call   1fb1e60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreZoc>::~shared_ptr()@plt>
    0x24bf5f6: lea    rdi,[rsp+0x8]
    0x24bf5fb: call   1eeb130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreZoc>::~Allocator()@plt>
    0x24bf600: mov    rax,rbx
    0x24bf603: add    rsp,0x20
    0x24bf607: pop    rbx
    0x24bf608: pop    r14
    0x24bf60a: pop    r15
    0x24bf60c: ret
    0x24bf60d: mov    rbx,rax
    0x24bf610: lea    rdi,[rsp+0x10]
    0x24bf615: call   1fb1e60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitIgnoreZoc>::~shared_ptr()@plt>
    0x24bf61a: jmp    24bf61f
    0x24bf61c: mov    rbx,rax
    0x24bf61f: lea    rdi,[rsp+0x8]
    0x24bf624: call   1eeb130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitIgnoreZoc>::~Allocator()@plt>
    0x24bf629: mov    rdi,rbx
    0x24bf62c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bf590";
}
// XP2 pending 0x24bf640
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreZoc>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bf640: xor    eax,eax
    0x24bf642: cmp    QWORD PTR [rsi],0x0
    0x24bf646: sete   al
    0x24bf649: lea    eax,[rax+rax*4]
    0x24bf64c: ret
    */
    throw "TODO: reconstruct 0x24bf640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>
// XP2 pending 0x24bf970
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::EffectFactory() {
    /* XP2 assembly
    0x24bf970: push   r14
    0x24bf972: push   rbx
    0x24bf973: push   rax
    0x24bf974: mov    rbx,rdi
    0x24bf977: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bf97c: mov    rax,QWORD PTR [rip+0x16519e5]        # 3b11368 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>+0x91d80>
    0x24bf983: add    rax,0x10
    0x24bf987: mov    QWORD PTR [rbx],rax
    0x24bf98a: lea    rdi,[rip+0x9d97a7]        # 2e99138 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a08>
    0x24bf991: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bf996: mov    DWORD PTR [rbx+0x8],eax
    0x24bf999: add    rsp,0x8
    0x24bf99d: pop    rbx
    0x24bf99e: pop    r14
    0x24bf9a0: ret
    0x24bf9a1: mov    r14,rax
    0x24bf9a4: mov    rdi,rbx
    0x24bf9a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bf9ac: mov    rdi,r14
    0x24bf9af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bf970";
}
// XP2 pending 0x24bfa90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::~EffectFactory() {
    /* XP2 assembly
    0x24bfa90: push   rbx
    0x24bfa91: mov    rbx,rdi
    0x24bfa94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bfa99: mov    rdi,rbx
    0x24bfa9c: pop    rbx
    0x24bfa9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bfa90";
}
// XP2 pending 0x24bfab0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::GetTypeId() const {
    /* XP2 assembly
    0x24bfab0: mov    eax,DWORD PTR [rdi+0x8]
    0x24bfab3: ret
    */
    throw "TODO: reconstruct 0x24bfab0";
}
// XP2 pending 0x24bfac0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::GetTypeName() const {
    /* XP2 assembly
    0x24bfac0: lea    rax,[rip+0x9d9671]        # 2e99138 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a08>
    0x24bfac7: ret
    */
    throw "TODO: reconstruct 0x24bfac0";
}
// XP2 pending 0x24bfad0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bfad0: ret
    */
    throw "TODO: reconstruct 0x24bfad0";
}
// XP2 pending 0x24bfae0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bfae0: mov    al,0x1
    0x24bfae2: ret
    */
    throw "TODO: reconstruct 0x24bfae0";
}
// XP2 pending 0x24bfaf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bfaf0: push   r15
    0x24bfaf2: push   r14
    0x24bfaf4: push   rbx
    0x24bfaf5: sub    rsp,0x20
    0x24bfaf9: mov    r14,rdx
    0x24bfafc: mov    rbx,rdi
    0x24bfaff: lea    r15,[rsp+0x8]
    0x24bfb04: mov    rdi,r15
    0x24bfb07: call   1ed9210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYield>::Allocator()@plt>
    0x24bfb0c: lea    rdi,[rsp+0x10]
    0x24bfb11: mov    rsi,r15
    0x24bfb14: call   1e83e00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYield> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYield> const&)@plt>
    0x24bfb19: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bfb1e: test   rdi,rdi
    0x24bfb21: je     24bfb46
    0x24bfb23: mov    rsi,r14
    0x24bfb26: call   1f4dfd0 <GameEffects::Effects::AdjustUnitInitiationYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bfb2b: mov    rax,QWORD PTR [rsp+0x10]
    0x24bfb30: mov    QWORD PTR [rbx],rax
    0x24bfb33: mov    rax,QWORD PTR [rsp+0x18]
    0x24bfb38: mov    QWORD PTR [rbx+0x8],rax
    0x24bfb3c: xorps  xmm0,xmm0
    0x24bfb3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bfb44: jmp    24bfb4c
    0x24bfb46: xorps  xmm0,xmm0
    0x24bfb49: movups XMMWORD PTR [rbx],xmm0
    0x24bfb4c: lea    rdi,[rsp+0x10]
    0x24bfb51: call   1ee2760 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYield>::~shared_ptr()@plt>
    0x24bfb56: lea    rdi,[rsp+0x8]
    0x24bfb5b: call   1ef9930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYield>::~Allocator()@plt>
    0x24bfb60: mov    rax,rbx
    0x24bfb63: add    rsp,0x20
    0x24bfb67: pop    rbx
    0x24bfb68: pop    r14
    0x24bfb6a: pop    r15
    0x24bfb6c: ret
    0x24bfb6d: mov    rbx,rax
    0x24bfb70: lea    rdi,[rsp+0x10]
    0x24bfb75: call   1ee2760 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYield>::~shared_ptr()@plt>
    0x24bfb7a: jmp    24bfb7f
    0x24bfb7c: mov    rbx,rax
    0x24bfb7f: lea    rdi,[rsp+0x8]
    0x24bfb84: call   1ef9930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYield>::~Allocator()@plt>
    0x24bfb89: mov    rdi,rbx
    0x24bfb8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bfaf0";
}
// XP2 pending 0x24bfba0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bfba0: xor    eax,eax
    0x24bfba2: cmp    QWORD PTR [rsi],0x0
    0x24bfba6: sete   al
    0x24bfba9: lea    eax,[rax+rax*4]
    0x24bfbac: ret
    */
    throw "TODO: reconstruct 0x24bfba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>
// XP2 pending 0x2613970
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::EffectFactory() {
    /* XP2 assembly
    0x2613970: push   r14
    0x2613972: push   rbx
    0x2613973: push   rax
    0x2613974: mov    rbx,rdi
    0x2613977: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261397c: mov    rax,QWORD PTR [rip+0x14f79d5]        # 3b0b358 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>+0x67260>
    0x2613983: add    rax,0x10
    0x2613987: mov    QWORD PTR [rbx],rax
    0x261398a: lea    rdi,[rip+0x8903f8]        # 2ea3d89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe659>
    0x2613991: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2613996: mov    DWORD PTR [rbx+0x8],eax
    0x2613999: add    rsp,0x8
    0x261399d: pop    rbx
    0x261399e: pop    r14
    0x26139a0: ret
    0x26139a1: mov    r14,rax
    0x26139a4: mov    rdi,rbx
    0x26139a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26139ac: mov    rdi,r14
    0x26139af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613970";
}
// XP2 pending 0x2613a90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::~EffectFactory() {
    /* XP2 assembly
    0x2613a90: push   rbx
    0x2613a91: mov    rbx,rdi
    0x2613a94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2613a99: mov    rdi,rbx
    0x2613a9c: pop    rbx
    0x2613a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2613a90";
}
// XP2 pending 0x2613ab0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::GetTypeId() const {
    /* XP2 assembly
    0x2613ab0: mov    eax,DWORD PTR [rdi+0x8]
    0x2613ab3: ret
    */
    throw "TODO: reconstruct 0x2613ab0";
}
// XP2 pending 0x2613ac0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::GetTypeName() const {
    /* XP2 assembly
    0x2613ac0: lea    rax,[rip+0x8902c2]        # 2ea3d89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe659>
    0x2613ac7: ret
    */
    throw "TODO: reconstruct 0x2613ac0";
}
// XP2 pending 0x2613ad0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2613ad0: ret
    */
    throw "TODO: reconstruct 0x2613ad0";
}
// XP2 pending 0x2613ae0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2613ae0: mov    al,0x1
    0x2613ae2: ret
    */
    throw "TODO: reconstruct 0x2613ae0";
}
// XP2 pending 0x2613af0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2613af0: push   r15
    0x2613af2: push   r14
    0x2613af4: push   rbx
    0x2613af5: sub    rsp,0x20
    0x2613af9: mov    r14,rdx
    0x2613afc: mov    rbx,rdi
    0x2613aff: lea    r15,[rsp+0x8]
    0x2613b04: mov    rdi,r15
    0x2613b07: call   1e7a6d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::Allocator()@plt>
    0x2613b0c: lea    rdi,[rsp+0x10]
    0x2613b11: mov    rsi,r15
    0x2613b14: call   1f02970 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> const&)@plt>
    0x2613b19: mov    rdi,QWORD PTR [rsp+0x10]
    0x2613b1e: test   rdi,rdi
    0x2613b21: je     2613b46
    0x2613b23: mov    rsi,r14
    0x2613b26: call   1f1c890 <GameEffects::Effects::AdjustUnitInitiationYieldPopulation::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2613b2b: mov    rax,QWORD PTR [rsp+0x10]
    0x2613b30: mov    QWORD PTR [rbx],rax
    0x2613b33: mov    rax,QWORD PTR [rsp+0x18]
    0x2613b38: mov    QWORD PTR [rbx+0x8],rax
    0x2613b3c: xorps  xmm0,xmm0
    0x2613b3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2613b44: jmp    2613b4c
    0x2613b46: xorps  xmm0,xmm0
    0x2613b49: movups XMMWORD PTR [rbx],xmm0
    0x2613b4c: lea    rdi,[rsp+0x10]
    0x2613b51: call   1eadd90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::~shared_ptr()@plt>
    0x2613b56: lea    rdi,[rsp+0x8]
    0x2613b5b: call   1f34a90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::~Allocator()@plt>
    0x2613b60: mov    rax,rbx
    0x2613b63: add    rsp,0x20
    0x2613b67: pop    rbx
    0x2613b68: pop    r14
    0x2613b6a: pop    r15
    0x2613b6c: ret
    0x2613b6d: mov    rbx,rax
    0x2613b70: lea    rdi,[rsp+0x10]
    0x2613b75: call   1eadd90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::~shared_ptr()@plt>
    0x2613b7a: jmp    2613b7f
    0x2613b7c: mov    rbx,rax
    0x2613b7f: lea    rdi,[rsp+0x8]
    0x2613b84: call   1f34a90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::~Allocator()@plt>
    0x2613b89: mov    rdi,rbx
    0x2613b8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613af0";
}
// XP2 pending 0x2613ba0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2613ba0: xor    eax,eax
    0x2613ba2: cmp    QWORD PTR [rsi],0x0
    0x2613ba6: sete   al
    0x2613ba9: lea    eax,[rax+rax*4]
    0x2613bac: ret
    */
    throw "TODO: reconstruct 0x2613ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>
// XP2 pending 0x2613ed0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::EffectFactory() {
    /* XP2 assembly
    0x2613ed0: push   r14
    0x2613ed2: push   rbx
    0x2613ed3: push   rax
    0x2613ed4: mov    rbx,rdi
    0x2613ed7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2613edc: mov    rax,QWORD PTR [rip+0x150a08d]        # 3b1df70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>+0x79db8>
    0x2613ee3: add    rax,0x10
    0x2613ee7: mov    QWORD PTR [rbx],rax
    0x2613eea: lea    rdi,[rip+0x88fec7]        # 2ea3db8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe688>
    0x2613ef1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2613ef6: mov    DWORD PTR [rbx+0x8],eax
    0x2613ef9: add    rsp,0x8
    0x2613efd: pop    rbx
    0x2613efe: pop    r14
    0x2613f00: ret
    0x2613f01: mov    r14,rax
    0x2613f04: mov    rdi,rbx
    0x2613f07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2613f0c: mov    rdi,r14
    0x2613f0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2613ed0";
}
// XP2 pending 0x2613ff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::~EffectFactory() {
    /* XP2 assembly
    0x2613ff0: push   rbx
    0x2613ff1: mov    rbx,rdi
    0x2613ff4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2613ff9: mov    rdi,rbx
    0x2613ffc: pop    rbx
    0x2613ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2613ff0";
}
// XP2 pending 0x2614010
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::GetTypeId() const {
    /* XP2 assembly
    0x2614010: mov    eax,DWORD PTR [rdi+0x8]
    0x2614013: ret
    */
    throw "TODO: reconstruct 0x2614010";
}
// XP2 pending 0x2614020
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::GetTypeName() const {
    /* XP2 assembly
    0x2614020: lea    rax,[rip+0x88fd91]        # 2ea3db8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe688>
    0x2614027: ret
    */
    throw "TODO: reconstruct 0x2614020";
}
// XP2 pending 0x2614030
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2614030: ret
    */
    throw "TODO: reconstruct 0x2614030";
}
// XP2 pending 0x2614040
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2614040: mov    al,0x1
    0x2614042: ret
    */
    throw "TODO: reconstruct 0x2614040";
}
// XP2 pending 0x2614050
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2614050: push   r15
    0x2614052: push   r14
    0x2614054: push   rbx
    0x2614055: sub    rsp,0x20
    0x2614059: mov    r14,rdx
    0x261405c: mov    rbx,rdi
    0x261405f: lea    r15,[rsp+0x8]
    0x2614064: mov    rdi,r15
    0x2614067: call   1f5b8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitJumpAbility>::Allocator()@plt>
    0x261406c: lea    rdi,[rsp+0x10]
    0x2614071: mov    rsi,r15
    0x2614074: call   1f9a460 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitJumpAbility> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitJumpAbility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitJumpAbility>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitJumpAbility> const&)@plt>
    0x2614079: mov    rdi,QWORD PTR [rsp+0x10]
    0x261407e: test   rdi,rdi
    0x2614081: je     26140a6
    0x2614083: mov    rsi,r14
    0x2614086: call   1f2bc00 <GameEffects::Effects::AdjustUnitJumpAbility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261408b: mov    rax,QWORD PTR [rsp+0x10]
    0x2614090: mov    QWORD PTR [rbx],rax
    0x2614093: mov    rax,QWORD PTR [rsp+0x18]
    0x2614098: mov    QWORD PTR [rbx+0x8],rax
    0x261409c: xorps  xmm0,xmm0
    0x261409f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26140a4: jmp    26140ac
    0x26140a6: xorps  xmm0,xmm0
    0x26140a9: movups XMMWORD PTR [rbx],xmm0
    0x26140ac: lea    rdi,[rsp+0x10]
    0x26140b1: call   1f3a600 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitJumpAbility>::~shared_ptr()@plt>
    0x26140b6: lea    rdi,[rsp+0x8]
    0x26140bb: call   1f7f230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitJumpAbility>::~Allocator()@plt>
    0x26140c0: mov    rax,rbx
    0x26140c3: add    rsp,0x20
    0x26140c7: pop    rbx
    0x26140c8: pop    r14
    0x26140ca: pop    r15
    0x26140cc: ret
    0x26140cd: mov    rbx,rax
    0x26140d0: lea    rdi,[rsp+0x10]
    0x26140d5: call   1f3a600 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitJumpAbility>::~shared_ptr()@plt>
    0x26140da: jmp    26140df
    0x26140dc: mov    rbx,rax
    0x26140df: lea    rdi,[rsp+0x8]
    0x26140e4: call   1f7f230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitJumpAbility>::~Allocator()@plt>
    0x26140e9: mov    rdi,rbx
    0x26140ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2614050";
}
// XP2 pending 0x2614100
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2614100: xor    eax,eax
    0x2614102: cmp    QWORD PTR [rsi],0x0
    0x2614106: sete   al
    0x2614109: lea    eax,[rax+rax*4]
    0x261410c: ret
    */
    throw "TODO: reconstruct 0x2614100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>
// XP2 pending 0x24bfed0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::EffectFactory() {
    /* XP2 assembly
    0x24bfed0: push   r14
    0x24bfed2: push   rbx
    0x24bfed3: push   rax
    0x24bfed4: mov    rbx,rdi
    0x24bfed7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bfedc: mov    rax,QWORD PTR [rip+0x165b49d]        # 3b1b380 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>+0x9bcd8>
    0x24bfee3: add    rax,0x10
    0x24bfee7: mov    QWORD PTR [rbx],rax
    0x24bfeea: lea    rdi,[rip+0x9d926b]        # 2e9915c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a2c>
    0x24bfef1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bfef6: mov    DWORD PTR [rbx+0x8],eax
    0x24bfef9: add    rsp,0x8
    0x24bfefd: pop    rbx
    0x24bfefe: pop    r14
    0x24bff00: ret
    0x24bff01: mov    r14,rax
    0x24bff04: mov    rdi,rbx
    0x24bff07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bff0c: mov    rdi,r14
    0x24bff0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bfed0";
}
// XP2 pending 0x24bfff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::~EffectFactory() {
    /* XP2 assembly
    0x24bfff0: push   rbx
    0x24bfff1: mov    rbx,rdi
    0x24bfff4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bfff9: mov    rdi,rbx
    0x24bfffc: pop    rbx
    0x24bfffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bfff0";
}
// XP2 pending 0x24c0010
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::GetTypeId() const {
    /* XP2 assembly
    0x24c0010: mov    eax,DWORD PTR [rdi+0x8]
    0x24c0013: ret
    */
    throw "TODO: reconstruct 0x24c0010";
}
// XP2 pending 0x24c0020
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::GetTypeName() const {
    /* XP2 assembly
    0x24c0020: lea    rax,[rip+0x9d9135]        # 2e9915c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a2c>
    0x24c0027: ret
    */
    throw "TODO: reconstruct 0x24c0020";
}
// XP2 pending 0x24c0030
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c0030: ret
    */
    throw "TODO: reconstruct 0x24c0030";
}
// XP2 pending 0x24c0040
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c0040: mov    al,0x1
    0x24c0042: ret
    */
    throw "TODO: reconstruct 0x24c0040";
}
// XP2 pending 0x24c0050
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c0050: push   r15
    0x24c0052: push   r14
    0x24c0054: push   rbx
    0x24c0055: sub    rsp,0x20
    0x24c0059: mov    r14,rdx
    0x24c005c: mov    rbx,rdi
    0x24c005f: lea    r15,[rsp+0x8]
    0x24c0064: mov    rdi,r15
    0x24c0067: call   1e100f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitLandVictorySpread>::Allocator()@plt>
    0x24c006c: lea    rdi,[rsp+0x10]
    0x24c0071: mov    rsi,r15
    0x24c0074: call   1e67ce0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitLandVictorySpread> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitLandVictorySpread>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitLandVictorySpread>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitLandVictorySpread> const&)@plt>
    0x24c0079: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c007e: test   rdi,rdi
    0x24c0081: je     24c00a6
    0x24c0083: mov    rsi,r14
    0x24c0086: call   1edc150 <GameEffects::Effects::AdjustUnitLandVictorySpread::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c008b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c0090: mov    QWORD PTR [rbx],rax
    0x24c0093: mov    rax,QWORD PTR [rsp+0x18]
    0x24c0098: mov    QWORD PTR [rbx+0x8],rax
    0x24c009c: xorps  xmm0,xmm0
    0x24c009f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c00a4: jmp    24c00ac
    0x24c00a6: xorps  xmm0,xmm0
    0x24c00a9: movups XMMWORD PTR [rbx],xmm0
    0x24c00ac: lea    rdi,[rsp+0x10]
    0x24c00b1: call   1e8b450 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitLandVictorySpread>::~shared_ptr()@plt>
    0x24c00b6: lea    rdi,[rsp+0x8]
    0x24c00bb: call   1e690b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitLandVictorySpread>::~Allocator()@plt>
    0x24c00c0: mov    rax,rbx
    0x24c00c3: add    rsp,0x20
    0x24c00c7: pop    rbx
    0x24c00c8: pop    r14
    0x24c00ca: pop    r15
    0x24c00cc: ret
    0x24c00cd: mov    rbx,rax
    0x24c00d0: lea    rdi,[rsp+0x10]
    0x24c00d5: call   1e8b450 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitLandVictorySpread>::~shared_ptr()@plt>
    0x24c00da: jmp    24c00df
    0x24c00dc: mov    rbx,rax
    0x24c00df: lea    rdi,[rsp+0x8]
    0x24c00e4: call   1e690b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitLandVictorySpread>::~Allocator()@plt>
    0x24c00e9: mov    rdi,rbx
    0x24c00ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c0050";
}
// XP2 pending 0x24c0100
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitLandVictorySpread>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c0100: xor    eax,eax
    0x24c0102: cmp    QWORD PTR [rsi],0x0
    0x24c0106: sete   al
    0x24c0109: lea    eax,[rax+rax*4]
    0x24c010c: ret
    */
    throw "TODO: reconstruct 0x24c0100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>
// XP2 pending 0x24c0430
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::EffectFactory() {
    /* XP2 assembly
    0x24c0430: push   r14
    0x24c0432: push   rbx
    0x24c0433: push   rax
    0x24c0434: mov    rbx,rdi
    0x24c0437: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c043c: mov    rax,QWORD PTR [rip+0x164a15d]        # 3b0a5a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>+0x8ae38>
    0x24c0443: add    rax,0x10
    0x24c0447: mov    QWORD PTR [rbx],rax
    0x24c044a: lea    rdi,[rip+0x952fb0]        # 2e13401 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1951>
    0x24c0451: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c0456: mov    DWORD PTR [rbx+0x8],eax
    0x24c0459: add    rsp,0x8
    0x24c045d: pop    rbx
    0x24c045e: pop    r14
    0x24c0460: ret
    0x24c0461: mov    r14,rax
    0x24c0464: mov    rdi,rbx
    0x24c0467: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c046c: mov    rdi,r14
    0x24c046f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c0430";
}
// XP2 pending 0x24c0550
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::~EffectFactory() {
    /* XP2 assembly
    0x24c0550: push   rbx
    0x24c0551: mov    rbx,rdi
    0x24c0554: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c0559: mov    rdi,rbx
    0x24c055c: pop    rbx
    0x24c055d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c0550";
}
// XP2 pending 0x24c0570
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::GetTypeId() const {
    /* XP2 assembly
    0x24c0570: mov    eax,DWORD PTR [rdi+0x8]
    0x24c0573: ret
    */
    throw "TODO: reconstruct 0x24c0570";
}
// XP2 pending 0x24c0580
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::GetTypeName() const {
    /* XP2 assembly
    0x24c0580: lea    rax,[rip+0x952e7a]        # 2e13401 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1951>
    0x24c0587: ret
    */
    throw "TODO: reconstruct 0x24c0580";
}
// XP2 pending 0x24c0590
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c0590: ret
    */
    throw "TODO: reconstruct 0x24c0590";
}
// XP2 pending 0x24c05a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c05a0: mov    al,0x1
    0x24c05a2: ret
    */
    throw "TODO: reconstruct 0x24c05a0";
}
// XP2 pending 0x24c05b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c05b0: push   r15
    0x24c05b2: push   r14
    0x24c05b4: push   rbx
    0x24c05b5: sub    rsp,0x20
    0x24c05b9: mov    r14,rdx
    0x24c05bc: mov    rbx,rdi
    0x24c05bf: lea    r15,[rsp+0x8]
    0x24c05c4: mov    rdi,r15
    0x24c05c7: call   1fa1090 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::Allocator()@plt>
    0x24c05cc: lea    rdi,[rsp+0x10]
    0x24c05d1: mov    rsi,r15
    0x24c05d4: call   1eda070 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaintenanceDiscount> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaintenanceDiscount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaintenanceDiscount> const&)@plt>
    0x24c05d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c05de: test   rdi,rdi
    0x24c05e1: je     24c0606
    0x24c05e3: mov    rsi,r14
    0x24c05e6: call   1ea6420 <GameEffects::Effects::AdjustUnitMaintenanceDiscount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c05eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c05f0: mov    QWORD PTR [rbx],rax
    0x24c05f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c05f8: mov    QWORD PTR [rbx+0x8],rax
    0x24c05fc: xorps  xmm0,xmm0
    0x24c05ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c0604: jmp    24c060c
    0x24c0606: xorps  xmm0,xmm0
    0x24c0609: movups XMMWORD PTR [rbx],xmm0
    0x24c060c: lea    rdi,[rsp+0x10]
    0x24c0611: call   1f6b8a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::~shared_ptr()@plt>
    0x24c0616: lea    rdi,[rsp+0x8]
    0x24c061b: call   1f7f670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::~Allocator()@plt>
    0x24c0620: mov    rax,rbx
    0x24c0623: add    rsp,0x20
    0x24c0627: pop    rbx
    0x24c0628: pop    r14
    0x24c062a: pop    r15
    0x24c062c: ret
    0x24c062d: mov    rbx,rax
    0x24c0630: lea    rdi,[rsp+0x10]
    0x24c0635: call   1f6b8a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::~shared_ptr()@plt>
    0x24c063a: jmp    24c063f
    0x24c063c: mov    rbx,rax
    0x24c063f: lea    rdi,[rsp+0x8]
    0x24c0644: call   1f7f670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::~Allocator()@plt>
    0x24c0649: mov    rdi,rbx
    0x24c064c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c05b0";
}
// XP2 pending 0x24c0660
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c0660: xor    eax,eax
    0x24c0662: cmp    QWORD PTR [rsi],0x0
    0x24c0666: sete   al
    0x24c0669: lea    eax,[rax+rax*4]
    0x24c066c: ret
    */
    throw "TODO: reconstruct 0x24c0660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>
// XP2 pending 0x24c0990
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::EffectFactory() {
    /* XP2 assembly
    0x24c0990: push   r14
    0x24c0992: push   rbx
    0x24c0993: push   rax
    0x24c0994: mov    rbx,rdi
    0x24c0997: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c099c: mov    rax,QWORD PTR [rip+0x164c005]        # 3b0c9a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>+0x8d180>
    0x24c09a3: add    rax,0x10
    0x24c09a7: mov    QWORD PTR [rbx],rax
    0x24c09aa: lea    rdi,[rip+0x9d87e4]        # 2e99195 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a65>
    0x24c09b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c09b6: mov    DWORD PTR [rbx+0x8],eax
    0x24c09b9: add    rsp,0x8
    0x24c09bd: pop    rbx
    0x24c09be: pop    r14
    0x24c09c0: ret
    0x24c09c1: mov    r14,rax
    0x24c09c4: mov    rdi,rbx
    0x24c09c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c09cc: mov    rdi,r14
    0x24c09cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c0990";
}
// XP2 pending 0x24c0ab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::~EffectFactory() {
    /* XP2 assembly
    0x24c0ab0: push   rbx
    0x24c0ab1: mov    rbx,rdi
    0x24c0ab4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c0ab9: mov    rdi,rbx
    0x24c0abc: pop    rbx
    0x24c0abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c0ab0";
}
// XP2 pending 0x24c0ad0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::GetTypeId() const {
    /* XP2 assembly
    0x24c0ad0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c0ad3: ret
    */
    throw "TODO: reconstruct 0x24c0ad0";
}
// XP2 pending 0x24c0ae0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::GetTypeName() const {
    /* XP2 assembly
    0x24c0ae0: lea    rax,[rip+0x9d86ae]        # 2e99195 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a65>
    0x24c0ae7: ret
    */
    throw "TODO: reconstruct 0x24c0ae0";
}
// XP2 pending 0x24c0af0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c0af0: ret
    */
    throw "TODO: reconstruct 0x24c0af0";
}
// XP2 pending 0x24c0b00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c0b00: mov    al,0x1
    0x24c0b02: ret
    */
    throw "TODO: reconstruct 0x24c0b00";
}
// XP2 pending 0x24c0b10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c0b10: push   r15
    0x24c0b12: push   r14
    0x24c0b14: push   rbx
    0x24c0b15: sub    rsp,0x20
    0x24c0b19: mov    r14,rdx
    0x24c0b1c: mov    rbx,rdi
    0x24c0b1f: lea    r15,[rsp+0x8]
    0x24c0b24: mov    rdi,r15
    0x24c0b27: call   1e10ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaxLevel>::Allocator()@plt>
    0x24c0b2c: lea    rdi,[rsp+0x10]
    0x24c0b31: mov    rsi,r15
    0x24c0b34: call   1ec13b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaxLevel> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaxLevel>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaxLevel>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaxLevel> const&)@plt>
    0x24c0b39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c0b3e: test   rdi,rdi
    0x24c0b41: je     24c0b66
    0x24c0b43: mov    rsi,r14
    0x24c0b46: call   1e604d0 <GameEffects::Effects::AdjustUnitMaxLevel::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c0b4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c0b50: mov    QWORD PTR [rbx],rax
    0x24c0b53: mov    rax,QWORD PTR [rsp+0x18]
    0x24c0b58: mov    QWORD PTR [rbx+0x8],rax
    0x24c0b5c: xorps  xmm0,xmm0
    0x24c0b5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c0b64: jmp    24c0b6c
    0x24c0b66: xorps  xmm0,xmm0
    0x24c0b69: movups XMMWORD PTR [rbx],xmm0
    0x24c0b6c: lea    rdi,[rsp+0x10]
    0x24c0b71: call   1eac490 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaxLevel>::~shared_ptr()@plt>
    0x24c0b76: lea    rdi,[rsp+0x8]
    0x24c0b7b: call   1ed4050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaxLevel>::~Allocator()@plt>
    0x24c0b80: mov    rax,rbx
    0x24c0b83: add    rsp,0x20
    0x24c0b87: pop    rbx
    0x24c0b88: pop    r14
    0x24c0b8a: pop    r15
    0x24c0b8c: ret
    0x24c0b8d: mov    rbx,rax
    0x24c0b90: lea    rdi,[rsp+0x10]
    0x24c0b95: call   1eac490 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMaxLevel>::~shared_ptr()@plt>
    0x24c0b9a: jmp    24c0b9f
    0x24c0b9c: mov    rbx,rax
    0x24c0b9f: lea    rdi,[rsp+0x8]
    0x24c0ba4: call   1ed4050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMaxLevel>::~Allocator()@plt>
    0x24c0ba9: mov    rdi,rbx
    0x24c0bac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c0b10";
}
// XP2 pending 0x24c0bc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c0bc0: xor    eax,eax
    0x24c0bc2: cmp    QWORD PTR [rsi],0x0
    0x24c0bc6: sete   al
    0x24c0bc9: lea    eax,[rax+rax*4]
    0x24c0bcc: ret
    */
    throw "TODO: reconstruct 0x24c0bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>
// XP2 pending 0x24c0ef0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::EffectFactory() {
    /* XP2 assembly
    0x24c0ef0: push   r14
    0x24c0ef2: push   rbx
    0x24c0ef3: push   rax
    0x24c0ef4: mov    rbx,rdi
    0x24c0ef7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c0efc: mov    rax,QWORD PTR [rip+0x16567f5]        # 3b176f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>+0x97e10>
    0x24c0f03: add    rax,0x10
    0x24c0f07: mov    QWORD PTR [rbx],rax
    0x24c0f0a: lea    rdi,[rip+0x9d82a6]        # 2e991b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a87>
    0x24c0f11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c0f16: mov    DWORD PTR [rbx+0x8],eax
    0x24c0f19: add    rsp,0x8
    0x24c0f1d: pop    rbx
    0x24c0f1e: pop    r14
    0x24c0f20: ret
    0x24c0f21: mov    r14,rax
    0x24c0f24: mov    rdi,rbx
    0x24c0f27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c0f2c: mov    rdi,r14
    0x24c0f2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c0ef0";
}
// XP2 pending 0x24c1010
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::~EffectFactory() {
    /* XP2 assembly
    0x24c1010: push   rbx
    0x24c1011: mov    rbx,rdi
    0x24c1014: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c1019: mov    rdi,rbx
    0x24c101c: pop    rbx
    0x24c101d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c1010";
}
// XP2 pending 0x24c1030
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::GetTypeId() const {
    /* XP2 assembly
    0x24c1030: mov    eax,DWORD PTR [rdi+0x8]
    0x24c1033: ret
    */
    throw "TODO: reconstruct 0x24c1030";
}
// XP2 pending 0x24c1040
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::GetTypeName() const {
    /* XP2 assembly
    0x24c1040: lea    rax,[rip+0x9d8170]        # 2e991b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a87>
    0x24c1047: ret
    */
    throw "TODO: reconstruct 0x24c1040";
}
// XP2 pending 0x24c1050
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c1050: ret
    */
    throw "TODO: reconstruct 0x24c1050";
}
// XP2 pending 0x24c1060
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c1060: mov    al,0x1
    0x24c1062: ret
    */
    throw "TODO: reconstruct 0x24c1060";
}
// XP2 pending 0x24c1070
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c1070: push   r15
    0x24c1072: push   r14
    0x24c1074: push   rbx
    0x24c1075: sub    rsp,0x20
    0x24c1079: mov    r14,rdx
    0x24c107c: mov    rbx,rdi
    0x24c107f: lea    r15,[rsp+0x8]
    0x24c1084: mov    rdi,r15
    0x24c1087: call   1ef5f20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryFormation>::Allocator()@plt>
    0x24c108c: lea    rdi,[rsp+0x10]
    0x24c1091: mov    rsi,r15
    0x24c1094: call   1f71460 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryFormation> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryFormation>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryFormation>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryFormation> const&)@plt>
    0x24c1099: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c109e: test   rdi,rdi
    0x24c10a1: je     24c10c6
    0x24c10a3: mov    rsi,r14
    0x24c10a6: call   1f8b290 <GameEffects::Effects::AdjustUnitMilitaryFormation::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c10ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24c10b0: mov    QWORD PTR [rbx],rax
    0x24c10b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c10b8: mov    QWORD PTR [rbx+0x8],rax
    0x24c10bc: xorps  xmm0,xmm0
    0x24c10bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c10c4: jmp    24c10cc
    0x24c10c6: xorps  xmm0,xmm0
    0x24c10c9: movups XMMWORD PTR [rbx],xmm0
    0x24c10cc: lea    rdi,[rsp+0x10]
    0x24c10d1: call   1e9ce50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryFormation>::~shared_ptr()@plt>
    0x24c10d6: lea    rdi,[rsp+0x8]
    0x24c10db: call   1f28220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryFormation>::~Allocator()@plt>
    0x24c10e0: mov    rax,rbx
    0x24c10e3: add    rsp,0x20
    0x24c10e7: pop    rbx
    0x24c10e8: pop    r14
    0x24c10ea: pop    r15
    0x24c10ec: ret
    0x24c10ed: mov    rbx,rax
    0x24c10f0: lea    rdi,[rsp+0x10]
    0x24c10f5: call   1e9ce50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryFormation>::~shared_ptr()@plt>
    0x24c10fa: jmp    24c10ff
    0x24c10fc: mov    rbx,rax
    0x24c10ff: lea    rdi,[rsp+0x8]
    0x24c1104: call   1f28220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryFormation>::~Allocator()@plt>
    0x24c1109: mov    rdi,rbx
    0x24c110c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c1070";
}
// XP2 pending 0x24c1120
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c1120: xor    eax,eax
    0x24c1122: cmp    QWORD PTR [rsi],0x0
    0x24c1126: sete   al
    0x24c1129: lea    eax,[rax+rax*4]
    0x24c112c: ret
    */
    throw "TODO: reconstruct 0x24c1120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>
// XP2 pending 0x24c1450
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::EffectFactory() {
    /* XP2 assembly
    0x24c1450: push   r14
    0x24c1452: push   rbx
    0x24c1453: push   rax
    0x24c1454: mov    rbx,rdi
    0x24c1457: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c145c: mov    rax,QWORD PTR [rip+0x165cc85]        # 3b1e0e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>+0x9e740>
    0x24c1463: add    rax,0x10
    0x24c1467: mov    QWORD PTR [rbx],rax
    0x24c146a: lea    rdi,[rip+0x9d7d82]        # 2e991f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ac3>
    0x24c1471: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c1476: mov    DWORD PTR [rbx+0x8],eax
    0x24c1479: add    rsp,0x8
    0x24c147d: pop    rbx
    0x24c147e: pop    r14
    0x24c1480: ret
    0x24c1481: mov    r14,rax
    0x24c1484: mov    rdi,rbx
    0x24c1487: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c148c: mov    rdi,r14
    0x24c148f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c1450";
}
// XP2 pending 0x24c1570
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24c1570: push   rbx
    0x24c1571: mov    rbx,rdi
    0x24c1574: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c1579: mov    rdi,rbx
    0x24c157c: pop    rbx
    0x24c157d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c1570";
}
// XP2 pending 0x24c1590
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24c1590: mov    eax,DWORD PTR [rdi+0x8]
    0x24c1593: ret
    */
    throw "TODO: reconstruct 0x24c1590";
}
// XP2 pending 0x24c15a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24c15a0: lea    rax,[rip+0x9d7c4c]        # 2e991f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ac3>
    0x24c15a7: ret
    */
    throw "TODO: reconstruct 0x24c15a0";
}
// XP2 pending 0x24c15b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c15b0: ret
    */
    throw "TODO: reconstruct 0x24c15b0";
}
// XP2 pending 0x24c15c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c15c0: mov    al,0x1
    0x24c15c2: ret
    */
    throw "TODO: reconstruct 0x24c15c0";
}
// XP2 pending 0x24c15d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c15d0: push   r15
    0x24c15d2: push   r14
    0x24c15d4: push   rbx
    0x24c15d5: sub    rsp,0x20
    0x24c15d9: mov    r14,rdx
    0x24c15dc: mov    rbx,rdi
    0x24c15df: lea    r15,[rsp+0x8]
    0x24c15e4: mov    rdi,r15
    0x24c15e7: call   1eb5980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::Allocator()@plt>
    0x24c15ec: lea    rdi,[rsp+0x10]
    0x24c15f1: mov    rsi,r15
    0x24c15f4: call   1f11c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier> const&)@plt>
    0x24c15f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c15fe: test   rdi,rdi
    0x24c1601: je     24c1626
    0x24c1603: mov    rsi,r14
    0x24c1606: call   1f20cf0 <GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c160b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c1610: mov    QWORD PTR [rbx],rax
    0x24c1613: mov    rax,QWORD PTR [rsp+0x18]
    0x24c1618: mov    QWORD PTR [rbx+0x8],rax
    0x24c161c: xorps  xmm0,xmm0
    0x24c161f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c1624: jmp    24c162c
    0x24c1626: xorps  xmm0,xmm0
    0x24c1629: movups XMMWORD PTR [rbx],xmm0
    0x24c162c: lea    rdi,[rsp+0x10]
    0x24c1631: call   1ebe410 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::~shared_ptr()@plt>
    0x24c1636: lea    rdi,[rsp+0x8]
    0x24c163b: call   1e525b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::~Allocator()@plt>
    0x24c1640: mov    rax,rbx
    0x24c1643: add    rsp,0x20
    0x24c1647: pop    rbx
    0x24c1648: pop    r14
    0x24c164a: pop    r15
    0x24c164c: ret
    0x24c164d: mov    rbx,rax
    0x24c1650: lea    rdi,[rsp+0x10]
    0x24c1655: call   1ebe410 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::~shared_ptr()@plt>
    0x24c165a: jmp    24c165f
    0x24c165c: mov    rbx,rax
    0x24c165f: lea    rdi,[rsp+0x8]
    0x24c1664: call   1e525b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::~Allocator()@plt>
    0x24c1669: mov    rdi,rbx
    0x24c166c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c15d0";
}
// XP2 pending 0x24c1680
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c1680: xor    eax,eax
    0x24c1682: cmp    QWORD PTR [rsi],0x0
    0x24c1686: sete   al
    0x24c1689: lea    eax,[rax+rax*4]
    0x24c168c: ret
    */
    throw "TODO: reconstruct 0x24c1680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>
// XP2 pending 0x24c19b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::EffectFactory() {
    /* XP2 assembly
    0x24c19b0: push   r14
    0x24c19b2: push   rbx
    0x24c19b3: push   rax
    0x24c19b4: mov    rbx,rdi
    0x24c19b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c19bc: mov    rax,QWORD PTR [rip+0x164b5ad]        # 3b0cf70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>+0x8d508>
    0x24c19c3: add    rax,0x10
    0x24c19c7: mov    QWORD PTR [rbx],rax
    0x24c19ca: lea    rdi,[rip+0x951a58]        # 2e13429 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1979>
    0x24c19d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c19d6: mov    DWORD PTR [rbx+0x8],eax
    0x24c19d9: add    rsp,0x8
    0x24c19dd: pop    rbx
    0x24c19de: pop    r14
    0x24c19e0: ret
    0x24c19e1: mov    r14,rax
    0x24c19e4: mov    rdi,rbx
    0x24c19e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c19ec: mov    rdi,r14
    0x24c19ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c19b0";
}
// XP2 pending 0x24c1ad0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::~EffectFactory() {
    /* XP2 assembly
    0x24c1ad0: push   rbx
    0x24c1ad1: mov    rbx,rdi
    0x24c1ad4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c1ad9: mov    rdi,rbx
    0x24c1adc: pop    rbx
    0x24c1add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c1ad0";
}
// XP2 pending 0x24c1af0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::GetTypeId() const {
    /* XP2 assembly
    0x24c1af0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c1af3: ret
    */
    throw "TODO: reconstruct 0x24c1af0";
}
// XP2 pending 0x24c1b00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::GetTypeName() const {
    /* XP2 assembly
    0x24c1b00: lea    rax,[rip+0x951922]        # 2e13429 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1979>
    0x24c1b07: ret
    */
    throw "TODO: reconstruct 0x24c1b00";
}
// XP2 pending 0x24c1b10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c1b10: ret
    */
    throw "TODO: reconstruct 0x24c1b10";
}
// XP2 pending 0x24c1b20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c1b20: mov    al,0x1
    0x24c1b22: ret
    */
    throw "TODO: reconstruct 0x24c1b20";
}
// XP2 pending 0x24c1b30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c1b30: push   r15
    0x24c1b32: push   r14
    0x24c1b34: push   rbx
    0x24c1b35: sub    rsp,0x20
    0x24c1b39: mov    r14,rdx
    0x24c1b3c: mov    rbx,rdi
    0x24c1b3f: lea    r15,[rsp+0x8]
    0x24c1b44: mov    rdi,r15
    0x24c1b47: call   1ebbbe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMoveAndAttack>::Allocator()@plt>
    0x24c1b4c: lea    rdi,[rsp+0x10]
    0x24c1b51: mov    rsi,r15
    0x24c1b54: call   1f03060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMoveAndAttack> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMoveAndAttack>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMoveAndAttack>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMoveAndAttack> const&)@plt>
    0x24c1b59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c1b5e: test   rdi,rdi
    0x24c1b61: je     24c1b86
    0x24c1b63: mov    rsi,r14
    0x24c1b66: call   1e9d5f0 <GameEffects::Effects::AdjustUnitMoveAndAttack::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c1b6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c1b70: mov    QWORD PTR [rbx],rax
    0x24c1b73: mov    rax,QWORD PTR [rsp+0x18]
    0x24c1b78: mov    QWORD PTR [rbx+0x8],rax
    0x24c1b7c: xorps  xmm0,xmm0
    0x24c1b7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c1b84: jmp    24c1b8c
    0x24c1b86: xorps  xmm0,xmm0
    0x24c1b89: movups XMMWORD PTR [rbx],xmm0
    0x24c1b8c: lea    rdi,[rsp+0x10]
    0x24c1b91: call   1e43050 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMoveAndAttack>::~shared_ptr()@plt>
    0x24c1b96: lea    rdi,[rsp+0x8]
    0x24c1b9b: call   1f76ff0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMoveAndAttack>::~Allocator()@plt>
    0x24c1ba0: mov    rax,rbx
    0x24c1ba3: add    rsp,0x20
    0x24c1ba7: pop    rbx
    0x24c1ba8: pop    r14
    0x24c1baa: pop    r15
    0x24c1bac: ret
    0x24c1bad: mov    rbx,rax
    0x24c1bb0: lea    rdi,[rsp+0x10]
    0x24c1bb5: call   1e43050 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMoveAndAttack>::~shared_ptr()@plt>
    0x24c1bba: jmp    24c1bbf
    0x24c1bbc: mov    rbx,rax
    0x24c1bbf: lea    rdi,[rsp+0x8]
    0x24c1bc4: call   1f76ff0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMoveAndAttack>::~Allocator()@plt>
    0x24c1bc9: mov    rdi,rbx
    0x24c1bcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c1b30";
}
// XP2 pending 0x24c1be0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c1be0: xor    eax,eax
    0x24c1be2: cmp    QWORD PTR [rsi],0x0
    0x24c1be6: sete   al
    0x24c1be9: lea    eax,[rax+rax*4]
    0x24c1bec: ret
    */
    throw "TODO: reconstruct 0x24c1be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>
// XP2 pending 0x24c1f10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::EffectFactory() {
    /* XP2 assembly
    0x24c1f10: push   r14
    0x24c1f12: push   rbx
    0x24c1f13: push   rax
    0x24c1f14: mov    rbx,rdi
    0x24c1f17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c1f1c: mov    rax,QWORD PTR [rip+0x165a24d]        # 3b1c170 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>+0x9c648>
    0x24c1f23: add    rax,0x10
    0x24c1f27: mov    QWORD PTR [rbx],rax
    0x24c1f2a: lea    rdi,[rip+0x951385]        # 2e132b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1806>
    0x24c1f31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c1f36: mov    DWORD PTR [rbx+0x8],eax
    0x24c1f39: add    rsp,0x8
    0x24c1f3d: pop    rbx
    0x24c1f3e: pop    r14
    0x24c1f40: ret
    0x24c1f41: mov    r14,rax
    0x24c1f44: mov    rdi,rbx
    0x24c1f47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c1f4c: mov    rdi,r14
    0x24c1f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c1f10";
}
// XP2 pending 0x24c2030
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::~EffectFactory() {
    /* XP2 assembly
    0x24c2030: push   rbx
    0x24c2031: mov    rbx,rdi
    0x24c2034: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c2039: mov    rdi,rbx
    0x24c203c: pop    rbx
    0x24c203d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c2030";
}
// XP2 pending 0x24c2050
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::GetTypeId() const {
    /* XP2 assembly
    0x24c2050: mov    eax,DWORD PTR [rdi+0x8]
    0x24c2053: ret
    */
    throw "TODO: reconstruct 0x24c2050";
}
// XP2 pending 0x24c2060
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::GetTypeName() const {
    /* XP2 assembly
    0x24c2060: lea    rax,[rip+0x95124f]        # 2e132b6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1806>
    0x24c2067: ret
    */
    throw "TODO: reconstruct 0x24c2060";
}
// XP2 pending 0x24c2070
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c2070: ret
    */
    throw "TODO: reconstruct 0x24c2070";
}
// XP2 pending 0x24c2080
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c2080: mov    al,0x1
    0x24c2082: ret
    */
    throw "TODO: reconstruct 0x24c2080";
}
// XP2 pending 0x24c2090
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c2090: push   r15
    0x24c2092: push   r14
    0x24c2094: push   rbx
    0x24c2095: sub    rsp,0x20
    0x24c2099: mov    r14,rdx
    0x24c209c: mov    rbx,rdi
    0x24c209f: lea    r15,[rsp+0x8]
    0x24c20a4: mov    rdi,r15
    0x24c20a7: call   1fb7660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMovement>::Allocator()@plt>
    0x24c20ac: lea    rdi,[rsp+0x10]
    0x24c20b1: mov    rsi,r15
    0x24c20b4: call   1f42660 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMovement> const&)@plt>
    0x24c20b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c20be: test   rdi,rdi
    0x24c20c1: je     24c20e6
    0x24c20c3: mov    rsi,r14
    0x24c20c6: call   1ece330 <GameEffects::Effects::AdjustUnitMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c20cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c20d0: mov    QWORD PTR [rbx],rax
    0x24c20d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c20d8: mov    QWORD PTR [rbx+0x8],rax
    0x24c20dc: xorps  xmm0,xmm0
    0x24c20df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c20e4: jmp    24c20ec
    0x24c20e6: xorps  xmm0,xmm0
    0x24c20e9: movups XMMWORD PTR [rbx],xmm0
    0x24c20ec: lea    rdi,[rsp+0x10]
    0x24c20f1: call   1f3ee40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMovement>::~shared_ptr()@plt>
    0x24c20f6: lea    rdi,[rsp+0x8]
    0x24c20fb: call   1f51af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMovement>::~Allocator()@plt>
    0x24c2100: mov    rax,rbx
    0x24c2103: add    rsp,0x20
    0x24c2107: pop    rbx
    0x24c2108: pop    r14
    0x24c210a: pop    r15
    0x24c210c: ret
    0x24c210d: mov    rbx,rax
    0x24c2110: lea    rdi,[rsp+0x10]
    0x24c2115: call   1f3ee40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitMovement>::~shared_ptr()@plt>
    0x24c211a: jmp    24c211f
    0x24c211c: mov    rbx,rax
    0x24c211f: lea    rdi,[rsp+0x8]
    0x24c2124: call   1f51af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitMovement>::~Allocator()@plt>
    0x24c2129: mov    rdi,rbx
    0x24c212c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c2090";
}
// XP2 pending 0x24c2140
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c2140: xor    eax,eax
    0x24c2142: cmp    QWORD PTR [rsi],0x0
    0x24c2146: sete   al
    0x24c2149: lea    eax,[rax+rax*4]
    0x24c214c: ret
    */
    throw "TODO: reconstruct 0x24c2140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>
// XP2 pending 0x24c2470
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::EffectFactory() {
    /* XP2 assembly
    0x24c2470: push   r14
    0x24c2472: push   rbx
    0x24c2473: push   rax
    0x24c2474: mov    rbx,rdi
    0x24c2477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c247c: mov    rax,QWORD PTR [rip+0x1655ff5]        # 3b18478 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>+0x98890>
    0x24c2483: add    rax,0x10
    0x24c2487: mov    QWORD PTR [rbx],rax
    0x24c248a: lea    rdi,[rip+0x9d6d97]        # 2e99228 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3af8>
    0x24c2491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c2496: mov    DWORD PTR [rbx+0x8],eax
    0x24c2499: add    rsp,0x8
    0x24c249d: pop    rbx
    0x24c249e: pop    r14
    0x24c24a0: ret
    0x24c24a1: mov    r14,rax
    0x24c24a4: mov    rdi,rbx
    0x24c24a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c24ac: mov    rdi,r14
    0x24c24af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c2470";
}
// XP2 pending 0x24c2590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::~EffectFactory() {
    /* XP2 assembly
    0x24c2590: push   rbx
    0x24c2591: mov    rbx,rdi
    0x24c2594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c2599: mov    rdi,rbx
    0x24c259c: pop    rbx
    0x24c259d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c2590";
}
// XP2 pending 0x24c25b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::GetTypeId() const {
    /* XP2 assembly
    0x24c25b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c25b3: ret
    */
    throw "TODO: reconstruct 0x24c25b0";
}
// XP2 pending 0x24c25c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::GetTypeName() const {
    /* XP2 assembly
    0x24c25c0: lea    rax,[rip+0x9d6c61]        # 2e99228 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3af8>
    0x24c25c7: ret
    */
    throw "TODO: reconstruct 0x24c25c0";
}
// XP2 pending 0x24c25d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c25d0: ret
    */
    throw "TODO: reconstruct 0x24c25d0";
}
// XP2 pending 0x24c25e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c25e0: mov    al,0x1
    0x24c25e2: ret
    */
    throw "TODO: reconstruct 0x24c25e0";
}
// XP2 pending 0x24c25f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c25f0: push   r15
    0x24c25f2: push   r14
    0x24c25f4: push   rbx
    0x24c25f5: sub    rsp,0x20
    0x24c25f9: mov    r14,rdx
    0x24c25fc: mov    rbx,rdi
    0x24c25ff: lea    r15,[rsp+0x8]
    0x24c2604: mov    rdi,r15
    0x24c2607: call   1ea0350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNWDeferredCharges>::Allocator()@plt>
    0x24c260c: lea    rdi,[rsp+0x10]
    0x24c2611: mov    rsi,r15
    0x24c2614: call   1e7dd10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNWDeferredCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNWDeferredCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNWDeferredCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNWDeferredCharges> const&)@plt>
    0x24c2619: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c261e: test   rdi,rdi
    0x24c2621: je     24c2646
    0x24c2623: mov    rsi,r14
    0x24c2626: call   1f79290 <GameEffects::Effects::AdjustUnitNWDeferredCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c262b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c2630: mov    QWORD PTR [rbx],rax
    0x24c2633: mov    rax,QWORD PTR [rsp+0x18]
    0x24c2638: mov    QWORD PTR [rbx+0x8],rax
    0x24c263c: xorps  xmm0,xmm0
    0x24c263f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c2644: jmp    24c264c
    0x24c2646: xorps  xmm0,xmm0
    0x24c2649: movups XMMWORD PTR [rbx],xmm0
    0x24c264c: lea    rdi,[rsp+0x10]
    0x24c2651: call   1ed9b40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNWDeferredCharges>::~shared_ptr()@plt>
    0x24c2656: lea    rdi,[rsp+0x8]
    0x24c265b: call   1f30b10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNWDeferredCharges>::~Allocator()@plt>
    0x24c2660: mov    rax,rbx
    0x24c2663: add    rsp,0x20
    0x24c2667: pop    rbx
    0x24c2668: pop    r14
    0x24c266a: pop    r15
    0x24c266c: ret
    0x24c266d: mov    rbx,rax
    0x24c2670: lea    rdi,[rsp+0x10]
    0x24c2675: call   1ed9b40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNWDeferredCharges>::~shared_ptr()@plt>
    0x24c267a: jmp    24c267f
    0x24c267c: mov    rbx,rax
    0x24c267f: lea    rdi,[rsp+0x8]
    0x24c2684: call   1f30b10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNWDeferredCharges>::~Allocator()@plt>
    0x24c2689: mov    rdi,rbx
    0x24c268c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c25f0";
}
// XP2 pending 0x24c26a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNWDeferredCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c26a0: xor    eax,eax
    0x24c26a2: cmp    QWORD PTR [rsi],0x0
    0x24c26a6: sete   al
    0x24c26a9: lea    eax,[rax+rax*4]
    0x24c26ac: ret
    */
    throw "TODO: reconstruct 0x24c26a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>
// XP2 pending 0x24c29d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::EffectFactory() {
    /* XP2 assembly
    0x24c29d0: push   r14
    0x24c29d2: push   rbx
    0x24c29d3: push   rax
    0x24c29d4: mov    rbx,rdi
    0x24c29d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c29dc: mov    rax,QWORD PTR [rip+0x164c125]        # 3b0eb08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>+0x8ee60>
    0x24c29e3: add    rax,0x10
    0x24c29e7: mov    QWORD PTR [rbx],rax
    0x24c29ea: lea    rdi,[rip+0x9d686a]        # 2e9925b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b2b>
    0x24c29f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c29f6: mov    DWORD PTR [rbx+0x8],eax
    0x24c29f9: add    rsp,0x8
    0x24c29fd: pop    rbx
    0x24c29fe: pop    r14
    0x24c2a00: ret
    0x24c2a01: mov    r14,rax
    0x24c2a04: mov    rdi,rbx
    0x24c2a07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c2a0c: mov    rdi,r14
    0x24c2a0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c29d0";
}
// XP2 pending 0x24c2af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24c2af0: push   rbx
    0x24c2af1: mov    rbx,rdi
    0x24c2af4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c2af9: mov    rdi,rbx
    0x24c2afc: pop    rbx
    0x24c2afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c2af0";
}
// XP2 pending 0x24c2b10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24c2b10: mov    eax,DWORD PTR [rdi+0x8]
    0x24c2b13: ret
    */
    throw "TODO: reconstruct 0x24c2b10";
}
// XP2 pending 0x24c2b20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24c2b20: lea    rax,[rip+0x9d6734]        # 2e9925b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b2b>
    0x24c2b27: ret
    */
    throw "TODO: reconstruct 0x24c2b20";
}
// XP2 pending 0x24c2b30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c2b30: ret
    */
    throw "TODO: reconstruct 0x24c2b30";
}
// XP2 pending 0x24c2b40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c2b40: mov    al,0x1
    0x24c2b42: ret
    */
    throw "TODO: reconstruct 0x24c2b40";
}
// XP2 pending 0x24c2b50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c2b50: push   r15
    0x24c2b52: push   r14
    0x24c2b54: push   rbx
    0x24c2b55: sub    rsp,0x20
    0x24c2b59: mov    r14,rdx
    0x24c2b5c: mov    rbx,rdi
    0x24c2b5f: lea    r15,[rsp+0x8]
    0x24c2b64: mov    rdi,r15
    0x24c2b67: call   1e92e80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::Allocator()@plt>
    0x24c2b6c: lea    rdi,[rsp+0x10]
    0x24c2b71: mov    rsi,r15
    0x24c2b74: call   1f99e10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNeighborCombatModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNeighborCombatModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNeighborCombatModifier> const&)@plt>
    0x24c2b79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c2b7e: test   rdi,rdi
    0x24c2b81: je     24c2ba6
    0x24c2b83: mov    rsi,r14
    0x24c2b86: call   1f36280 <GameEffects::Effects::AdjustUnitNeighborCombatModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c2b8b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c2b90: mov    QWORD PTR [rbx],rax
    0x24c2b93: mov    rax,QWORD PTR [rsp+0x18]
    0x24c2b98: mov    QWORD PTR [rbx+0x8],rax
    0x24c2b9c: xorps  xmm0,xmm0
    0x24c2b9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c2ba4: jmp    24c2bac
    0x24c2ba6: xorps  xmm0,xmm0
    0x24c2ba9: movups XMMWORD PTR [rbx],xmm0
    0x24c2bac: lea    rdi,[rsp+0x10]
    0x24c2bb1: call   1ea8ad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::~shared_ptr()@plt>
    0x24c2bb6: lea    rdi,[rsp+0x8]
    0x24c2bbb: call   1f07700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::~Allocator()@plt>
    0x24c2bc0: mov    rax,rbx
    0x24c2bc3: add    rsp,0x20
    0x24c2bc7: pop    rbx
    0x24c2bc8: pop    r14
    0x24c2bca: pop    r15
    0x24c2bcc: ret
    0x24c2bcd: mov    rbx,rax
    0x24c2bd0: lea    rdi,[rsp+0x10]
    0x24c2bd5: call   1ea8ad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::~shared_ptr()@plt>
    0x24c2bda: jmp    24c2bdf
    0x24c2bdc: mov    rbx,rax
    0x24c2bdf: lea    rdi,[rsp+0x8]
    0x24c2be4: call   1f07700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::~Allocator()@plt>
    0x24c2be9: mov    rdi,rbx
    0x24c2bec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c2b50";
}
// XP2 pending 0x24c2c00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNeighborCombatModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c2c00: xor    eax,eax
    0x24c2c02: cmp    QWORD PTR [rsi],0x0
    0x24c2c06: sete   al
    0x24c2c09: lea    eax,[rax+rax*4]
    0x24c2c0c: ret
    */
    throw "TODO: reconstruct 0x24c2c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>
// XP2 pending 0x24c2f30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::EffectFactory() {
    /* XP2 assembly
    0x24c2f30: push   r14
    0x24c2f32: push   rbx
    0x24c2f33: push   rax
    0x24c2f34: mov    rbx,rdi
    0x24c2f37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c2f3c: mov    rax,QWORD PTR [rip+0x1647365]        # 3b0a2a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>+0x8a540>
    0x24c2f43: add    rax,0x10
    0x24c2f47: mov    QWORD PTR [rbx],rax
    0x24c2f4a: lea    rdi,[rip+0x94ff7b]        # 2e12ecc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x141c>
    0x24c2f51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c2f56: mov    DWORD PTR [rbx+0x8],eax
    0x24c2f59: add    rsp,0x8
    0x24c2f5d: pop    rbx
    0x24c2f5e: pop    r14
    0x24c2f60: ret
    0x24c2f61: mov    r14,rax
    0x24c2f64: mov    rdi,rbx
    0x24c2f67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c2f6c: mov    rdi,r14
    0x24c2f6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c2f30";
}
// XP2 pending 0x24c3050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::~EffectFactory() {
    /* XP2 assembly
    0x24c3050: push   rbx
    0x24c3051: mov    rbx,rdi
    0x24c3054: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c3059: mov    rdi,rbx
    0x24c305c: pop    rbx
    0x24c305d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c3050";
}
// XP2 pending 0x24c3070
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::GetTypeId() const {
    /* XP2 assembly
    0x24c3070: mov    eax,DWORD PTR [rdi+0x8]
    0x24c3073: ret
    */
    throw "TODO: reconstruct 0x24c3070";
}
// XP2 pending 0x24c3080
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::GetTypeName() const {
    /* XP2 assembly
    0x24c3080: lea    rax,[rip+0x94fe45]        # 2e12ecc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x141c>
    0x24c3087: ret
    */
    throw "TODO: reconstruct 0x24c3080";
}
// XP2 pending 0x24c3090
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c3090: ret
    */
    throw "TODO: reconstruct 0x24c3090";
}
// XP2 pending 0x24c30a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c30a0: mov    al,0x1
    0x24c30a2: ret
    */
    throw "TODO: reconstruct 0x24c30a0";
}
// XP2 pending 0x24c30b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c30b0: push   r15
    0x24c30b2: push   r14
    0x24c30b4: push   rbx
    0x24c30b5: sub    rsp,0x20
    0x24c30b9: mov    r14,rdx
    0x24c30bc: mov    rbx,rdi
    0x24c30bf: lea    r15,[rsp+0x8]
    0x24c30c4: mov    rdi,r15
    0x24c30c7: call   1f35070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoForeignSpread>::Allocator()@plt>
    0x24c30cc: lea    rdi,[rsp+0x10]
    0x24c30d1: mov    rsi,r15
    0x24c30d4: call   1e0a2c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoForeignSpread> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoForeignSpread>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoForeignSpread>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoForeignSpread> const&)@plt>
    0x24c30d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c30de: test   rdi,rdi
    0x24c30e1: je     24c3106
    0x24c30e3: mov    rsi,r14
    0x24c30e6: call   1ee9860 <GameEffects::Effects::AdjustUnitNoForeignSpread::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c30eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c30f0: mov    QWORD PTR [rbx],rax
    0x24c30f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c30f8: mov    QWORD PTR [rbx+0x8],rax
    0x24c30fc: xorps  xmm0,xmm0
    0x24c30ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c3104: jmp    24c310c
    0x24c3106: xorps  xmm0,xmm0
    0x24c3109: movups XMMWORD PTR [rbx],xmm0
    0x24c310c: lea    rdi,[rsp+0x10]
    0x24c3111: call   1e832e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoForeignSpread>::~shared_ptr()@plt>
    0x24c3116: lea    rdi,[rsp+0x8]
    0x24c311b: call   1f5b960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoForeignSpread>::~Allocator()@plt>
    0x24c3120: mov    rax,rbx
    0x24c3123: add    rsp,0x20
    0x24c3127: pop    rbx
    0x24c3128: pop    r14
    0x24c312a: pop    r15
    0x24c312c: ret
    0x24c312d: mov    rbx,rax
    0x24c3130: lea    rdi,[rsp+0x10]
    0x24c3135: call   1e832e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoForeignSpread>::~shared_ptr()@plt>
    0x24c313a: jmp    24c313f
    0x24c313c: mov    rbx,rax
    0x24c313f: lea    rdi,[rsp+0x8]
    0x24c3144: call   1f5b960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoForeignSpread>::~Allocator()@plt>
    0x24c3149: mov    rdi,rbx
    0x24c314c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c30b0";
}
// XP2 pending 0x24c3160
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoForeignSpread>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c3160: xor    eax,eax
    0x24c3162: cmp    QWORD PTR [rsi],0x0
    0x24c3166: sete   al
    0x24c3169: lea    eax,[rax+rax*4]
    0x24c316c: ret
    */
    throw "TODO: reconstruct 0x24c3160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>
// XP2 pending 0x24c3490
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::EffectFactory() {
    /* XP2 assembly
    0x24c3490: push   r14
    0x24c3492: push   rbx
    0x24c3493: push   rax
    0x24c3494: mov    rbx,rdi
    0x24c3497: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c349c: mov    rax,QWORD PTR [rip+0x16583f5]        # 3b1b898 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>+0x9ba70>
    0x24c34a3: add    rax,0x10
    0x24c34a7: mov    QWORD PTR [rbx],rax
    0x24c34aa: lea    rdi,[rip+0x9d5dd6]        # 2e99287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b57>
    0x24c34b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c34b6: mov    DWORD PTR [rbx+0x8],eax
    0x24c34b9: add    rsp,0x8
    0x24c34bd: pop    rbx
    0x24c34be: pop    r14
    0x24c34c0: ret
    0x24c34c1: mov    r14,rax
    0x24c34c4: mov    rdi,rbx
    0x24c34c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c34cc: mov    rdi,r14
    0x24c34cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c3490";
}
// XP2 pending 0x24c35b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::~EffectFactory() {
    /* XP2 assembly
    0x24c35b0: push   rbx
    0x24c35b1: mov    rbx,rdi
    0x24c35b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c35b9: mov    rdi,rbx
    0x24c35bc: pop    rbx
    0x24c35bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c35b0";
}
// XP2 pending 0x24c35d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::GetTypeId() const {
    /* XP2 assembly
    0x24c35d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c35d3: ret
    */
    throw "TODO: reconstruct 0x24c35d0";
}
// XP2 pending 0x24c35e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::GetTypeName() const {
    /* XP2 assembly
    0x24c35e0: lea    rax,[rip+0x9d5ca0]        # 2e99287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b57>
    0x24c35e7: ret
    */
    throw "TODO: reconstruct 0x24c35e0";
}
// XP2 pending 0x24c35f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c35f0: ret
    */
    throw "TODO: reconstruct 0x24c35f0";
}
// XP2 pending 0x24c3600
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c3600: mov    al,0x1
    0x24c3602: ret
    */
    throw "TODO: reconstruct 0x24c3600";
}
// XP2 pending 0x24c3610
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c3610: push   r15
    0x24c3612: push   r14
    0x24c3614: push   rbx
    0x24c3615: sub    rsp,0x20
    0x24c3619: mov    r14,rdx
    0x24c361c: mov    rbx,rdi
    0x24c361f: lea    r15,[rsp+0x8]
    0x24c3624: mov    rdi,r15
    0x24c3627: call   1e242b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoReductionForDamage>::Allocator()@plt>
    0x24c362c: lea    rdi,[rsp+0x10]
    0x24c3631: mov    rsi,r15
    0x24c3634: call   1f85550 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoReductionForDamage> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoReductionForDamage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoReductionForDamage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoReductionForDamage> const&)@plt>
    0x24c3639: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c363e: test   rdi,rdi
    0x24c3641: je     24c3666
    0x24c3643: mov    rsi,r14
    0x24c3646: call   1e11000 <GameEffects::Effects::AdjustUnitNoReductionForDamage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c364b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c3650: mov    QWORD PTR [rbx],rax
    0x24c3653: mov    rax,QWORD PTR [rsp+0x18]
    0x24c3658: mov    QWORD PTR [rbx+0x8],rax
    0x24c365c: xorps  xmm0,xmm0
    0x24c365f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c3664: jmp    24c366c
    0x24c3666: xorps  xmm0,xmm0
    0x24c3669: movups XMMWORD PTR [rbx],xmm0
    0x24c366c: lea    rdi,[rsp+0x10]
    0x24c3671: call   1eaae80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoReductionForDamage>::~shared_ptr()@plt>
    0x24c3676: lea    rdi,[rsp+0x8]
    0x24c367b: call   1eed250 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoReductionForDamage>::~Allocator()@plt>
    0x24c3680: mov    rax,rbx
    0x24c3683: add    rsp,0x20
    0x24c3687: pop    rbx
    0x24c3688: pop    r14
    0x24c368a: pop    r15
    0x24c368c: ret
    0x24c368d: mov    rbx,rax
    0x24c3690: lea    rdi,[rsp+0x10]
    0x24c3695: call   1eaae80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNoReductionForDamage>::~shared_ptr()@plt>
    0x24c369a: jmp    24c369f
    0x24c369c: mov    rbx,rax
    0x24c369f: lea    rdi,[rsp+0x8]
    0x24c36a4: call   1eed250 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNoReductionForDamage>::~Allocator()@plt>
    0x24c36a9: mov    rdi,rbx
    0x24c36ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c3610";
}
// XP2 pending 0x24c36c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoReductionForDamage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c36c0: xor    eax,eax
    0x24c36c2: cmp    QWORD PTR [rsi],0x0
    0x24c36c6: sete   al
    0x24c36c9: lea    eax,[rax+rax*4]
    0x24c36cc: ret
    */
    throw "TODO: reconstruct 0x24c36c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>
// XP2 pending 0x24c39f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::EffectFactory() {
    /* XP2 assembly
    0x24c39f0: push   r14
    0x24c39f2: push   rbx
    0x24c39f3: push   rax
    0x24c39f4: mov    rbx,rdi
    0x24c39f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c39fc: mov    rax,QWORD PTR [rip+0x165451d]        # 3b17f20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>+0x98038>
    0x24c3a03: add    rax,0x10
    0x24c3a07: mov    QWORD PTR [rbx],rax
    0x24c3a0a: lea    rdi,[rip+0x9d58a9]        # 2e992ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b8a>
    0x24c3a11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c3a16: mov    DWORD PTR [rbx+0x8],eax
    0x24c3a19: add    rsp,0x8
    0x24c3a1d: pop    rbx
    0x24c3a1e: pop    r14
    0x24c3a20: ret
    0x24c3a21: mov    r14,rax
    0x24c3a24: mov    rdi,rbx
    0x24c3a27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c3a2c: mov    rdi,r14
    0x24c3a2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c39f0";
}
// XP2 pending 0x24c3b10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::~EffectFactory() {
    /* XP2 assembly
    0x24c3b10: push   rbx
    0x24c3b11: mov    rbx,rdi
    0x24c3b14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c3b19: mov    rdi,rbx
    0x24c3b1c: pop    rbx
    0x24c3b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c3b10";
}
// XP2 pending 0x24c3b30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::GetTypeId() const {
    /* XP2 assembly
    0x24c3b30: mov    eax,DWORD PTR [rdi+0x8]
    0x24c3b33: ret
    */
    throw "TODO: reconstruct 0x24c3b30";
}
// XP2 pending 0x24c3b40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::GetTypeName() const {
    /* XP2 assembly
    0x24c3b40: lea    rax,[rip+0x9d5773]        # 2e992ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b8a>
    0x24c3b47: ret
    */
    throw "TODO: reconstruct 0x24c3b40";
}
// XP2 pending 0x24c3b50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c3b50: ret
    */
    throw "TODO: reconstruct 0x24c3b50";
}
// XP2 pending 0x24c3b60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c3b60: mov    al,0x1
    0x24c3b62: ret
    */
    throw "TODO: reconstruct 0x24c3b60";
}
// XP2 pending 0x24c3b70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c3b70: push   r15
    0x24c3b72: push   r14
    0x24c3b74: push   rbx
    0x24c3b75: sub    rsp,0x20
    0x24c3b79: mov    r14,rdx
    0x24c3b7c: mov    rbx,rdi
    0x24c3b7f: lea    r15,[rsp+0x8]
    0x24c3b84: mov    rdi,r15
    0x24c3b87: call   1e925d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNumAttacks>::Allocator()@plt>
    0x24c3b8c: lea    rdi,[rsp+0x10]
    0x24c3b91: mov    rsi,r15
    0x24c3b94: call   1fb75a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNumAttacks> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNumAttacks>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNumAttacks>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNumAttacks> const&)@plt>
    0x24c3b99: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c3b9e: test   rdi,rdi
    0x24c3ba1: je     24c3bc6
    0x24c3ba3: mov    rsi,r14
    0x24c3ba6: call   1ec4f00 <GameEffects::Effects::AdjustUnitNumAttacks::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c3bab: mov    rax,QWORD PTR [rsp+0x10]
    0x24c3bb0: mov    QWORD PTR [rbx],rax
    0x24c3bb3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c3bb8: mov    QWORD PTR [rbx+0x8],rax
    0x24c3bbc: xorps  xmm0,xmm0
    0x24c3bbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c3bc4: jmp    24c3bcc
    0x24c3bc6: xorps  xmm0,xmm0
    0x24c3bc9: movups XMMWORD PTR [rbx],xmm0
    0x24c3bcc: lea    rdi,[rsp+0x10]
    0x24c3bd1: call   1ed97c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNumAttacks>::~shared_ptr()@plt>
    0x24c3bd6: lea    rdi,[rsp+0x8]
    0x24c3bdb: call   1e46030 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNumAttacks>::~Allocator()@plt>
    0x24c3be0: mov    rax,rbx
    0x24c3be3: add    rsp,0x20
    0x24c3be7: pop    rbx
    0x24c3be8: pop    r14
    0x24c3bea: pop    r15
    0x24c3bec: ret
    0x24c3bed: mov    rbx,rax
    0x24c3bf0: lea    rdi,[rsp+0x10]
    0x24c3bf5: call   1ed97c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitNumAttacks>::~shared_ptr()@plt>
    0x24c3bfa: jmp    24c3bff
    0x24c3bfc: mov    rbx,rax
    0x24c3bff: lea    rdi,[rsp+0x8]
    0x24c3c04: call   1e46030 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitNumAttacks>::~Allocator()@plt>
    0x24c3c09: mov    rdi,rbx
    0x24c3c0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c3b70";
}
// XP2 pending 0x24c3c20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNumAttacks>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c3c20: xor    eax,eax
    0x24c3c22: cmp    QWORD PTR [rsi],0x0
    0x24c3c26: sete   al
    0x24c3c29: lea    eax,[rax+rax*4]
    0x24c3c2c: ret
    */
    throw "TODO: reconstruct 0x24c3c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>
// XP2 pending 0x24c3f50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::EffectFactory() {
    /* XP2 assembly
    0x24c3f50: push   r14
    0x24c3f52: push   rbx
    0x24c3f53: push   rax
    0x24c3f54: mov    rbx,rdi
    0x24c3f57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c3f5c: mov    rax,QWORD PTR [rip+0x164cf4d]        # 3b10eb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>+0x90f08>
    0x24c3f63: add    rax,0x10
    0x24c3f67: mov    QWORD PTR [rbx],rax
    0x24c3f6a: lea    rdi,[rip+0x9d5368]        # 2e992d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ba9>
    0x24c3f71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c3f76: mov    DWORD PTR [rbx+0x8],eax
    0x24c3f79: add    rsp,0x8
    0x24c3f7d: pop    rbx
    0x24c3f7e: pop    r14
    0x24c3f80: ret
    0x24c3f81: mov    r14,rax
    0x24c3f84: mov    rdi,rbx
    0x24c3f87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c3f8c: mov    rdi,r14
    0x24c3f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c3f50";
}
// XP2 pending 0x24c4070
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::~EffectFactory() {
    /* XP2 assembly
    0x24c4070: push   rbx
    0x24c4071: mov    rbx,rdi
    0x24c4074: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c4079: mov    rdi,rbx
    0x24c407c: pop    rbx
    0x24c407d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c4070";
}
// XP2 pending 0x24c4090
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::GetTypeId() const {
    /* XP2 assembly
    0x24c4090: mov    eax,DWORD PTR [rdi+0x8]
    0x24c4093: ret
    */
    throw "TODO: reconstruct 0x24c4090";
}
// XP2 pending 0x24c40a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::GetTypeName() const {
    /* XP2 assembly
    0x24c40a0: lea    rax,[rip+0x9d5232]        # 2e992d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ba9>
    0x24c40a7: ret
    */
    throw "TODO: reconstruct 0x24c40a0";
}
// XP2 pending 0x24c40b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c40b0: ret
    */
    throw "TODO: reconstruct 0x24c40b0";
}
// XP2 pending 0x24c40c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c40c0: mov    al,0x1
    0x24c40c2: ret
    */
    throw "TODO: reconstruct 0x24c40c0";
}
// XP2 pending 0x24c40d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c40d0: push   r15
    0x24c40d2: push   r14
    0x24c40d4: push   rbx
    0x24c40d5: sub    rsp,0x20
    0x24c40d9: mov    r14,rdx
    0x24c40dc: mov    r15,rdi
    0x24c40df: lea    rbx,[rsp+0x8]
    0x24c40e4: mov    rdi,rbx
    0x24c40e7: call   1f36990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitOwner>::Allocator()@plt>
    0x24c40ec: lea    rdi,[rsp+0x10]
    0x24c40f1: mov    rsi,rbx
    0x24c40f4: call   1f4c890 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitOwner> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitOwner>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitOwner>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitOwner> const&)@plt>
    0x24c40f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c40fe: test   rdi,rdi
    0x24c4101: je     24c412a
    0x24c4103: mov    rsi,r14
    0x24c4106: call   1f23250 <GameEffects::Effects::AdjustUnitOwner::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c410b: test   al,al
    0x24c410d: je     24c412a
    0x24c410f: mov    rax,QWORD PTR [rsp+0x10]
    0x24c4114: mov    QWORD PTR [r15],rax
    0x24c4117: mov    rax,QWORD PTR [rsp+0x18]
    0x24c411c: mov    QWORD PTR [r15+0x8],rax
    0x24c4120: xorps  xmm0,xmm0
    0x24c4123: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c4128: jmp    24c4131
    0x24c412a: xorps  xmm0,xmm0
    0x24c412d: movups XMMWORD PTR [r15],xmm0
    0x24c4131: lea    rdi,[rsp+0x10]
    0x24c4136: call   1e65f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitOwner>::~shared_ptr()@plt>
    0x24c413b: lea    rdi,[rsp+0x8]
    0x24c4140: call   1e7c060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitOwner>::~Allocator()@plt>
    0x24c4145: mov    rax,r15
    0x24c4148: add    rsp,0x20
    0x24c414c: pop    rbx
    0x24c414d: pop    r14
    0x24c414f: pop    r15
    0x24c4151: ret
    0x24c4152: mov    rbx,rax
    0x24c4155: lea    rdi,[rsp+0x10]
    0x24c415a: call   1e65f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitOwner>::~shared_ptr()@plt>
    0x24c415f: jmp    24c4164
    0x24c4161: mov    rbx,rax
    0x24c4164: lea    rdi,[rsp+0x8]
    0x24c4169: call   1e7c060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitOwner>::~Allocator()@plt>
    0x24c416e: mov    rdi,rbx
    0x24c4171: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c40d0";
}
// XP2 pending 0x24c4180
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c4180: xor    eax,eax
    0x24c4182: cmp    QWORD PTR [rsi],0x0
    0x24c4186: sete   al
    0x24c4189: lea    eax,[rax+rax*4]
    0x24c418c: ret
    */
    throw "TODO: reconstruct 0x24c4180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>
// XP2 pending 0x2595410
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::EffectFactory() {
    /* XP2 assembly
    0x2595410: push   r14
    0x2595412: push   rbx
    0x2595413: push   rax
    0x2595414: mov    rbx,rdi
    0x2595417: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259541c: mov    rax,QWORD PTR [rip+0x157541d]        # 3b0a840 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>+0x746d8>
    0x2595423: add    rax,0x10
    0x2595427: mov    QWORD PTR [rbx],rax
    0x259542a: lea    rdi,[rip+0x87e01b]        # 2e1344c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x199c>
    0x2595431: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2595436: mov    DWORD PTR [rbx+0x8],eax
    0x2595439: add    rsp,0x8
    0x259543d: pop    rbx
    0x259543e: pop    r14
    0x2595440: ret
    0x2595441: mov    r14,rax
    0x2595444: mov    rdi,rbx
    0x2595447: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259544c: mov    rdi,r14
    0x259544f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595410";
}
// XP2 pending 0x2595530
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::~EffectFactory() {
    /* XP2 assembly
    0x2595530: push   rbx
    0x2595531: mov    rbx,rdi
    0x2595534: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2595539: mov    rdi,rbx
    0x259553c: pop    rbx
    0x259553d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2595530";
}
// XP2 pending 0x2595550
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::GetTypeId() const {
    /* XP2 assembly
    0x2595550: mov    eax,DWORD PTR [rdi+0x8]
    0x2595553: ret
    */
    throw "TODO: reconstruct 0x2595550";
}
// XP2 pending 0x2595560
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::GetTypeName() const {
    /* XP2 assembly
    0x2595560: lea    rax,[rip+0x87dee5]        # 2e1344c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x199c>
    0x2595567: ret
    */
    throw "TODO: reconstruct 0x2595560";
}
// XP2 pending 0x2595570
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2595570: ret
    */
    throw "TODO: reconstruct 0x2595570";
}
// XP2 pending 0x2595580
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2595580: mov    al,0x1
    0x2595582: ret
    */
    throw "TODO: reconstruct 0x2595580";
}
// XP2 pending 0x2595590
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2595590: push   r15
    0x2595592: push   r14
    0x2595594: push   rbx
    0x2595595: sub    rsp,0x20
    0x2595599: mov    r14,rdx
    0x259559c: mov    rbx,rdi
    0x259559f: lea    r15,[rsp+0x8]
    0x25955a4: mov    rdi,r15
    0x25955a7: call   1e5f860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitParadropAbility>::Allocator()@plt>
    0x25955ac: lea    rdi,[rsp+0x10]
    0x25955b1: mov    rsi,r15
    0x25955b4: call   1ed2190 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitParadropAbility> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitParadropAbility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitParadropAbility>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitParadropAbility> const&)@plt>
    0x25955b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25955be: test   rdi,rdi
    0x25955c1: je     25955e6
    0x25955c3: mov    rsi,r14
    0x25955c6: call   1f5ee80 <GameEffects::Effects::AdjustUnitParadropAbility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25955cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25955d0: mov    QWORD PTR [rbx],rax
    0x25955d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25955d8: mov    QWORD PTR [rbx+0x8],rax
    0x25955dc: xorps  xmm0,xmm0
    0x25955df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25955e4: jmp    25955ec
    0x25955e6: xorps  xmm0,xmm0
    0x25955e9: movups XMMWORD PTR [rbx],xmm0
    0x25955ec: lea    rdi,[rsp+0x10]
    0x25955f1: call   1f11fd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitParadropAbility>::~shared_ptr()@plt>
    0x25955f6: lea    rdi,[rsp+0x8]
    0x25955fb: call   1e917b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitParadropAbility>::~Allocator()@plt>
    0x2595600: mov    rax,rbx
    0x2595603: add    rsp,0x20
    0x2595607: pop    rbx
    0x2595608: pop    r14
    0x259560a: pop    r15
    0x259560c: ret
    0x259560d: mov    rbx,rax
    0x2595610: lea    rdi,[rsp+0x10]
    0x2595615: call   1f11fd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitParadropAbility>::~shared_ptr()@plt>
    0x259561a: jmp    259561f
    0x259561c: mov    rbx,rax
    0x259561f: lea    rdi,[rsp+0x8]
    0x2595624: call   1e917b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitParadropAbility>::~Allocator()@plt>
    0x2595629: mov    rdi,rbx
    0x259562c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595590";
}
// XP2 pending 0x2595640
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2595640: xor    eax,eax
    0x2595642: cmp    QWORD PTR [rsi],0x0
    0x2595646: sete   al
    0x2595649: lea    eax,[rax+rax*4]
    0x259564c: ret
    */
    throw "TODO: reconstruct 0x2595640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>
// XP2 pending 0x24c44b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::EffectFactory() {
    /* XP2 assembly
    0x24c44b0: push   r14
    0x24c44b2: push   rbx
    0x24c44b3: push   rax
    0x24c44b4: mov    rbx,rdi
    0x24c44b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c44bc: mov    rax,QWORD PTR [rip+0x1657f4d]        # 3b1c410 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>+0x9c3a8>
    0x24c44c3: add    rax,0x10
    0x24c44c7: mov    QWORD PTR [rbx],rax
    0x24c44ca: lea    rdi,[rip+0x9d4e21]        # 2e992f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bc2>
    0x24c44d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c44d6: mov    DWORD PTR [rbx+0x8],eax
    0x24c44d9: add    rsp,0x8
    0x24c44dd: pop    rbx
    0x24c44de: pop    r14
    0x24c44e0: ret
    0x24c44e1: mov    r14,rax
    0x24c44e4: mov    rdi,rbx
    0x24c44e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c44ec: mov    rdi,r14
    0x24c44ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c44b0";
}
// XP2 pending 0x24c45d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24c45d0: push   rbx
    0x24c45d1: mov    rbx,rdi
    0x24c45d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c45d9: mov    rdi,rbx
    0x24c45dc: pop    rbx
    0x24c45dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c45d0";
}
// XP2 pending 0x24c45f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24c45f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c45f3: ret
    */
    throw "TODO: reconstruct 0x24c45f0";
}
// XP2 pending 0x24c4600
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24c4600: lea    rax,[rip+0x9d4ceb]        # 2e992f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bc2>
    0x24c4607: ret
    */
    throw "TODO: reconstruct 0x24c4600";
}
// XP2 pending 0x24c4610
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c4610: ret
    */
    throw "TODO: reconstruct 0x24c4610";
}
// XP2 pending 0x24c4620
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c4620: mov    al,0x1
    0x24c4622: ret
    */
    throw "TODO: reconstruct 0x24c4620";
}
// XP2 pending 0x24c4630
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c4630: push   r15
    0x24c4632: push   r14
    0x24c4634: push   rbx
    0x24c4635: sub    rsp,0x20
    0x24c4639: mov    r14,rdx
    0x24c463c: mov    rbx,rdi
    0x24c463f: lea    r15,[rsp+0x8]
    0x24c4644: mov    rdi,r15
    0x24c4647: call   1f20fd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::Allocator()@plt>
    0x24c464c: lea    rdi,[rsp+0x10]
    0x24c4651: mov    rsi,r15
    0x24c4654: call   1e7fbe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier> const&)@plt>
    0x24c4659: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c465e: test   rdi,rdi
    0x24c4661: je     24c4686
    0x24c4663: mov    rsi,r14
    0x24c4666: call   1fb0040 <GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c466b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c4670: mov    QWORD PTR [rbx],rax
    0x24c4673: mov    rax,QWORD PTR [rsp+0x18]
    0x24c4678: mov    QWORD PTR [rbx+0x8],rax
    0x24c467c: xorps  xmm0,xmm0
    0x24c467f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c4684: jmp    24c468c
    0x24c4686: xorps  xmm0,xmm0
    0x24c4689: movups XMMWORD PTR [rbx],xmm0
    0x24c468c: lea    rdi,[rsp+0x10]
    0x24c4691: call   1f258e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::~shared_ptr()@plt>
    0x24c4696: lea    rdi,[rsp+0x8]
    0x24c469b: call   1f73b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::~Allocator()@plt>
    0x24c46a0: mov    rax,rbx
    0x24c46a3: add    rsp,0x20
    0x24c46a7: pop    rbx
    0x24c46a8: pop    r14
    0x24c46aa: pop    r15
    0x24c46ac: ret
    0x24c46ad: mov    rbx,rax
    0x24c46b0: lea    rdi,[rsp+0x10]
    0x24c46b5: call   1f258e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::~shared_ptr()@plt>
    0x24c46ba: jmp    24c46bf
    0x24c46bc: mov    rbx,rax
    0x24c46bf: lea    rdi,[rsp+0x8]
    0x24c46c4: call   1f73b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::~Allocator()@plt>
    0x24c46c9: mov    rdi,rbx
    0x24c46cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c4630";
}
// XP2 pending 0x24c46e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c46e0: xor    eax,eax
    0x24c46e2: cmp    QWORD PTR [rsi],0x0
    0x24c46e6: sete   al
    0x24c46e9: lea    eax,[rax+rax*4]
    0x24c46ec: ret
    */
    throw "TODO: reconstruct 0x24c46e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>
// XP2 pending 0x2614430
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x2614430: push   r14
    0x2614432: push   rbx
    0x2614433: push   rax
    0x2614434: mov    rbx,rdi
    0x2614437: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261443c: mov    rax,QWORD PTR [rip+0x15056a5]        # 3b19ae8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>+0x75870>
    0x2614443: add    rax,0x10
    0x2614447: mov    QWORD PTR [rbx],rax
    0x261444a: lea    rdi,[rip+0x88f987]        # 2ea3dd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6a8>
    0x2614451: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2614456: mov    DWORD PTR [rbx+0x8],eax
    0x2614459: add    rsp,0x8
    0x261445d: pop    rbx
    0x261445e: pop    r14
    0x2614460: ret
    0x2614461: mov    r14,rax
    0x2614464: mov    rdi,rbx
    0x2614467: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261446c: mov    rdi,r14
    0x261446f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2614430";
}
// XP2 pending 0x2614550
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2614550: push   rbx
    0x2614551: mov    rbx,rdi
    0x2614554: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2614559: mov    rdi,rbx
    0x261455c: pop    rbx
    0x261455d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2614550";
}
// XP2 pending 0x2614570
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x2614570: mov    eax,DWORD PTR [rdi+0x8]
    0x2614573: ret
    */
    throw "TODO: reconstruct 0x2614570";
}
// XP2 pending 0x2614580
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x2614580: lea    rax,[rip+0x88f851]        # 2ea3dd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6a8>
    0x2614587: ret
    */
    throw "TODO: reconstruct 0x2614580";
}
// XP2 pending 0x2614590
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2614590: ret
    */
    throw "TODO: reconstruct 0x2614590";
}
// XP2 pending 0x26145a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26145a0: mov    al,0x1
    0x26145a2: ret
    */
    throw "TODO: reconstruct 0x26145a0";
}
// XP2 pending 0x26145b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26145b0: push   r15
    0x26145b2: push   r14
    0x26145b4: push   rbx
    0x26145b5: sub    rsp,0x20
    0x26145b9: mov    r14,rdx
    0x26145bc: mov    rbx,rdi
    0x26145bf: lea    r15,[rsp+0x8]
    0x26145c4: mov    rdi,r15
    0x26145c7: call   1e52610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::Allocator()@plt>
    0x26145cc: lea    rdi,[rsp+0x10]
    0x26145d1: mov    rsi,r15
    0x26145d4: call   1f83810 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus> const&)@plt>
    0x26145d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26145de: test   rdi,rdi
    0x26145e1: je     2614606
    0x26145e3: mov    rsi,r14
    0x26145e6: call   1f11590 <GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26145eb: mov    rax,QWORD PTR [rsp+0x10]
    0x26145f0: mov    QWORD PTR [rbx],rax
    0x26145f3: mov    rax,QWORD PTR [rsp+0x18]
    0x26145f8: mov    QWORD PTR [rbx+0x8],rax
    0x26145fc: xorps  xmm0,xmm0
    0x26145ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2614604: jmp    261460c
    0x2614606: xorps  xmm0,xmm0
    0x2614609: movups XMMWORD PTR [rbx],xmm0
    0x261460c: lea    rdi,[rsp+0x10]
    0x2614611: call   1fa3cf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::~shared_ptr()@plt>
    0x2614616: lea    rdi,[rsp+0x8]
    0x261461b: call   1e2ea40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::~Allocator()@plt>
    0x2614620: mov    rax,rbx
    0x2614623: add    rsp,0x20
    0x2614627: pop    rbx
    0x2614628: pop    r14
    0x261462a: pop    r15
    0x261462c: ret
    0x261462d: mov    rbx,rax
    0x2614630: lea    rdi,[rsp+0x10]
    0x2614635: call   1fa3cf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::~shared_ptr()@plt>
    0x261463a: jmp    261463f
    0x261463c: mov    rbx,rax
    0x261463f: lea    rdi,[rsp+0x8]
    0x2614644: call   1e2ea40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::~Allocator()@plt>
    0x2614649: mov    rdi,rbx
    0x261464c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26145b0";
}
// XP2 pending 0x2614660
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2614660: xor    eax,eax
    0x2614662: cmp    QWORD PTR [rsi],0x0
    0x2614666: sete   al
    0x2614669: lea    eax,[rax+rax*4]
    0x261466c: ret
    */
    throw "TODO: reconstruct 0x2614660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>
// XP2 pending 0x2595970
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::EffectFactory() {
    /* XP2 assembly
    0x2595970: push   r14
    0x2595972: push   rbx
    0x2595973: push   rax
    0x2595974: mov    rbx,rdi
    0x2595977: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259597c: mov    rax,QWORD PTR [rip+0x1579ab5]        # 3b0f438 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>+0x79210>
    0x2595983: add    rax,0x10
    0x2595987: mov    QWORD PTR [rbx],rax
    0x259598a: lea    rdi,[rip+0x87d50e]        # 2e12e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ef>
    0x2595991: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2595996: mov    DWORD PTR [rbx+0x8],eax
    0x2595999: add    rsp,0x8
    0x259599d: pop    rbx
    0x259599e: pop    r14
    0x25959a0: ret
    0x25959a1: mov    r14,rax
    0x25959a4: mov    rdi,rbx
    0x25959a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25959ac: mov    rdi,r14
    0x25959af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595970";
}
// XP2 pending 0x2595a90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2595a90: push   rbx
    0x2595a91: mov    rbx,rdi
    0x2595a94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2595a99: mov    rdi,rbx
    0x2595a9c: pop    rbx
    0x2595a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2595a90";
}
// XP2 pending 0x2595ab0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2595ab0: mov    eax,DWORD PTR [rdi+0x8]
    0x2595ab3: ret
    */
    throw "TODO: reconstruct 0x2595ab0";
}
// XP2 pending 0x2595ac0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2595ac0: lea    rax,[rip+0x87d3d8]        # 2e12e9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13ef>
    0x2595ac7: ret
    */
    throw "TODO: reconstruct 0x2595ac0";
}
// XP2 pending 0x2595ad0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2595ad0: ret
    */
    throw "TODO: reconstruct 0x2595ad0";
}
// XP2 pending 0x2595ae0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2595ae0: mov    al,0x1
    0x2595ae2: ret
    */
    throw "TODO: reconstruct 0x2595ae0";
}
// XP2 pending 0x2595af0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2595af0: push   r15
    0x2595af2: push   r14
    0x2595af4: push   rbx
    0x2595af5: sub    rsp,0x20
    0x2595af9: mov    r14,rdx
    0x2595afc: mov    rbx,rdi
    0x2595aff: lea    r15,[rsp+0x8]
    0x2595b04: mov    rdi,r15
    0x2595b07: call   1e32d80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::Allocator()@plt>
    0x2595b0c: lea    rdi,[rsp+0x10]
    0x2595b11: mov    rsi,r15
    0x2595b14: call   1e65180 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageDistrictModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageDistrictModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageDistrictModifier> const&)@plt>
    0x2595b19: mov    rdi,QWORD PTR [rsp+0x10]
    0x2595b1e: test   rdi,rdi
    0x2595b21: je     2595b46
    0x2595b23: mov    rsi,r14
    0x2595b26: call   1ed40f0 <GameEffects::Effects::AdjustUnitPillageDistrictModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2595b2b: mov    rax,QWORD PTR [rsp+0x10]
    0x2595b30: mov    QWORD PTR [rbx],rax
    0x2595b33: mov    rax,QWORD PTR [rsp+0x18]
    0x2595b38: mov    QWORD PTR [rbx+0x8],rax
    0x2595b3c: xorps  xmm0,xmm0
    0x2595b3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2595b44: jmp    2595b4c
    0x2595b46: xorps  xmm0,xmm0
    0x2595b49: movups XMMWORD PTR [rbx],xmm0
    0x2595b4c: lea    rdi,[rsp+0x10]
    0x2595b51: call   1f48340 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::~shared_ptr()@plt>
    0x2595b56: lea    rdi,[rsp+0x8]
    0x2595b5b: call   1e073e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::~Allocator()@plt>
    0x2595b60: mov    rax,rbx
    0x2595b63: add    rsp,0x20
    0x2595b67: pop    rbx
    0x2595b68: pop    r14
    0x2595b6a: pop    r15
    0x2595b6c: ret
    0x2595b6d: mov    rbx,rax
    0x2595b70: lea    rdi,[rsp+0x10]
    0x2595b75: call   1f48340 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::~shared_ptr()@plt>
    0x2595b7a: jmp    2595b7f
    0x2595b7c: mov    rbx,rax
    0x2595b7f: lea    rdi,[rsp+0x8]
    0x2595b84: call   1e073e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::~Allocator()@plt>
    0x2595b89: mov    rdi,rbx
    0x2595b8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595af0";
}
// XP2 pending 0x2595ba0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageDistrictModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2595ba0: xor    eax,eax
    0x2595ba2: cmp    QWORD PTR [rsi],0x0
    0x2595ba6: sete   al
    0x2595ba9: lea    eax,[rax+rax*4]
    0x2595bac: ret
    */
    throw "TODO: reconstruct 0x2595ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>
// XP2 pending 0x2595ed0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::EffectFactory() {
    /* XP2 assembly
    0x2595ed0: push   r14
    0x2595ed2: push   rbx
    0x2595ed3: push   rax
    0x2595ed4: mov    rbx,rdi
    0x2595ed7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2595edc: mov    rax,QWORD PTR [rip+0x157fc95]        # 3b15b78 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>+0x7f890>
    0x2595ee3: add    rax,0x10
    0x2595ee7: mov    QWORD PTR [rbx],rax
    0x2595eea: lea    rdi,[rip+0x87d414]        # 2e13305 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1855>
    0x2595ef1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2595ef6: mov    DWORD PTR [rbx+0x8],eax
    0x2595ef9: add    rsp,0x8
    0x2595efd: pop    rbx
    0x2595efe: pop    r14
    0x2595f00: ret
    0x2595f01: mov    r14,rax
    0x2595f04: mov    rdi,rbx
    0x2595f07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2595f0c: mov    rdi,r14
    0x2595f0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595ed0";
}
// XP2 pending 0x2595ff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2595ff0: push   rbx
    0x2595ff1: mov    rbx,rdi
    0x2595ff4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2595ff9: mov    rdi,rbx
    0x2595ffc: pop    rbx
    0x2595ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2595ff0";
}
// XP2 pending 0x2596010
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2596010: mov    eax,DWORD PTR [rdi+0x8]
    0x2596013: ret
    */
    throw "TODO: reconstruct 0x2596010";
}
// XP2 pending 0x2596020
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2596020: lea    rax,[rip+0x87d2de]        # 2e13305 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1855>
    0x2596027: ret
    */
    throw "TODO: reconstruct 0x2596020";
}
// XP2 pending 0x2596030
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2596030: ret
    */
    throw "TODO: reconstruct 0x2596030";
}
// XP2 pending 0x2596040
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2596040: mov    al,0x1
    0x2596042: ret
    */
    throw "TODO: reconstruct 0x2596040";
}
// XP2 pending 0x2596050
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2596050: push   r15
    0x2596052: push   r14
    0x2596054: push   rbx
    0x2596055: sub    rsp,0x20
    0x2596059: mov    r14,rdx
    0x259605c: mov    rbx,rdi
    0x259605f: lea    r15,[rsp+0x8]
    0x2596064: mov    rdi,r15
    0x2596067: call   1ee4ba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::Allocator()@plt>
    0x259606c: lea    rdi,[rsp+0x10]
    0x2596071: mov    rsi,r15
    0x2596074: call   1e66930 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageImprovementModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageImprovementModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageImprovementModifier> const&)@plt>
    0x2596079: mov    rdi,QWORD PTR [rsp+0x10]
    0x259607e: test   rdi,rdi
    0x2596081: je     25960a6
    0x2596083: mov    rsi,r14
    0x2596086: call   1f54820 <GameEffects::Effects::AdjustUnitPillageImprovementModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259608b: mov    rax,QWORD PTR [rsp+0x10]
    0x2596090: mov    QWORD PTR [rbx],rax
    0x2596093: mov    rax,QWORD PTR [rsp+0x18]
    0x2596098: mov    QWORD PTR [rbx+0x8],rax
    0x259609c: xorps  xmm0,xmm0
    0x259609f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25960a4: jmp    25960ac
    0x25960a6: xorps  xmm0,xmm0
    0x25960a9: movups XMMWORD PTR [rbx],xmm0
    0x25960ac: lea    rdi,[rsp+0x10]
    0x25960b1: call   1e91370 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::~shared_ptr()@plt>
    0x25960b6: lea    rdi,[rsp+0x8]
    0x25960bb: call   1f3f8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::~Allocator()@plt>
    0x25960c0: mov    rax,rbx
    0x25960c3: add    rsp,0x20
    0x25960c7: pop    rbx
    0x25960c8: pop    r14
    0x25960ca: pop    r15
    0x25960cc: ret
    0x25960cd: mov    rbx,rax
    0x25960d0: lea    rdi,[rsp+0x10]
    0x25960d5: call   1e91370 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::~shared_ptr()@plt>
    0x25960da: jmp    25960df
    0x25960dc: mov    rbx,rax
    0x25960df: lea    rdi,[rsp+0x8]
    0x25960e4: call   1f3f8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::~Allocator()@plt>
    0x25960e9: mov    rdi,rbx
    0x25960ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2596050";
}
// XP2 pending 0x2596100
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPillageImprovementModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2596100: xor    eax,eax
    0x2596102: cmp    QWORD PTR [rsi],0x0
    0x2596106: sete   al
    0x2596109: lea    eax,[rax+rax*4]
    0x259610c: ret
    */
    throw "TODO: reconstruct 0x2596100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>
// XP2 pending 0x24c4a10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::EffectFactory() {
    /* XP2 assembly
    0x24c4a10: push   r14
    0x24c4a12: push   rbx
    0x24c4a13: push   rax
    0x24c4a14: mov    rbx,rdi
    0x24c4a17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c4a1c: mov    rax,QWORD PTR [rip+0x1644f15]        # 3b09938 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>+0x89810>
    0x24c4a23: add    rax,0x10
    0x24c4a27: mov    QWORD PTR [rbx],rax
    0x24c4a2a: lea    rdi,[rip+0x9d48ef]        # 2e99320 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bf0>
    0x24c4a31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c4a36: mov    DWORD PTR [rbx+0x8],eax
    0x24c4a39: add    rsp,0x8
    0x24c4a3d: pop    rbx
    0x24c4a3e: pop    r14
    0x24c4a40: ret
    0x24c4a41: mov    r14,rax
    0x24c4a44: mov    rdi,rbx
    0x24c4a47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c4a4c: mov    rdi,r14
    0x24c4a4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c4a10";
}
// XP2 pending 0x24c4b30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::~EffectFactory() {
    /* XP2 assembly
    0x24c4b30: push   rbx
    0x24c4b31: mov    rbx,rdi
    0x24c4b34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c4b39: mov    rdi,rbx
    0x24c4b3c: pop    rbx
    0x24c4b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c4b30";
}
// XP2 pending 0x24c4b50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::GetTypeId() const {
    /* XP2 assembly
    0x24c4b50: mov    eax,DWORD PTR [rdi+0x8]
    0x24c4b53: ret
    */
    throw "TODO: reconstruct 0x24c4b50";
}
// XP2 pending 0x24c4b60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::GetTypeName() const {
    /* XP2 assembly
    0x24c4b60: lea    rax,[rip+0x9d47b9]        # 2e99320 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bf0>
    0x24c4b67: ret
    */
    throw "TODO: reconstruct 0x24c4b60";
}
// XP2 pending 0x24c4b70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c4b70: ret
    */
    throw "TODO: reconstruct 0x24c4b70";
}
// XP2 pending 0x24c4b80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c4b80: mov    al,0x1
    0x24c4b82: ret
    */
    throw "TODO: reconstruct 0x24c4b80";
}
// XP2 pending 0x24c4b90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c4b90: push   r15
    0x24c4b92: push   r14
    0x24c4b94: push   rbx
    0x24c4b95: sub    rsp,0x20
    0x24c4b99: mov    r14,rdx
    0x24c4b9c: mov    rbx,rdi
    0x24c4b9f: lea    r15,[rsp+0x8]
    0x24c4ba4: mov    rdi,r15
    0x24c4ba7: call   1e80b90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPlunderYields>::Allocator()@plt>
    0x24c4bac: lea    rdi,[rsp+0x10]
    0x24c4bb1: mov    rsi,r15
    0x24c4bb4: call   1f699f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPlunderYields> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPlunderYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPlunderYields>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPlunderYields> const&)@plt>
    0x24c4bb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c4bbe: test   rdi,rdi
    0x24c4bc1: je     24c4be6
    0x24c4bc3: mov    rsi,r14
    0x24c4bc6: call   1dfe2f0 <GameEffects::Effects::AdjustUnitPlunderYields::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c4bcb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c4bd0: mov    QWORD PTR [rbx],rax
    0x24c4bd3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c4bd8: mov    QWORD PTR [rbx+0x8],rax
    0x24c4bdc: xorps  xmm0,xmm0
    0x24c4bdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c4be4: jmp    24c4bec
    0x24c4be6: xorps  xmm0,xmm0
    0x24c4be9: movups XMMWORD PTR [rbx],xmm0
    0x24c4bec: lea    rdi,[rsp+0x10]
    0x24c4bf1: call   1f5d490 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPlunderYields>::~shared_ptr()@plt>
    0x24c4bf6: lea    rdi,[rsp+0x8]
    0x24c4bfb: call   1f11900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPlunderYields>::~Allocator()@plt>
    0x24c4c00: mov    rax,rbx
    0x24c4c03: add    rsp,0x20
    0x24c4c07: pop    rbx
    0x24c4c08: pop    r14
    0x24c4c0a: pop    r15
    0x24c4c0c: ret
    0x24c4c0d: mov    rbx,rax
    0x24c4c10: lea    rdi,[rsp+0x10]
    0x24c4c15: call   1f5d490 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPlunderYields>::~shared_ptr()@plt>
    0x24c4c1a: jmp    24c4c1f
    0x24c4c1c: mov    rbx,rax
    0x24c4c1f: lea    rdi,[rsp+0x8]
    0x24c4c24: call   1f11900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPlunderYields>::~Allocator()@plt>
    0x24c4c29: mov    rdi,rbx
    0x24c4c2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c4b90";
}
// XP2 pending 0x24c4c40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c4c40: xor    eax,eax
    0x24c4c42: cmp    QWORD PTR [rsi],0x0
    0x24c4c46: sete   al
    0x24c4c49: lea    eax,[rax+rax*4]
    0x24c4c4c: ret
    */
    throw "TODO: reconstruct 0x24c4c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>
// XP2 pending 0x24c4f70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::EffectFactory() {
    /* XP2 assembly
    0x24c4f70: push   r14
    0x24c4f72: push   rbx
    0x24c4f73: push   rax
    0x24c4f74: mov    rbx,rdi
    0x24c4f77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c4f7c: mov    rax,QWORD PTR [rip+0x16468cd]        # 3b0b850 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>+0x8b668>
    0x24c4f83: add    rax,0x10
    0x24c4f87: mov    QWORD PTR [rbx],rax
    0x24c4f8a: lea    rdi,[rip+0x9d43b1]        # 2e99342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c12>
    0x24c4f91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c4f96: mov    DWORD PTR [rbx+0x8],eax
    0x24c4f99: add    rsp,0x8
    0x24c4f9d: pop    rbx
    0x24c4f9e: pop    r14
    0x24c4fa0: ret
    0x24c4fa1: mov    r14,rax
    0x24c4fa4: mov    rdi,rbx
    0x24c4fa7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c4fac: mov    rdi,r14
    0x24c4faf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c4f70";
}
// XP2 pending 0x24c5090
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::~EffectFactory() {
    /* XP2 assembly
    0x24c5090: push   rbx
    0x24c5091: mov    rbx,rdi
    0x24c5094: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c5099: mov    rdi,rbx
    0x24c509c: pop    rbx
    0x24c509d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c5090";
}
// XP2 pending 0x24c50b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::GetTypeId() const {
    /* XP2 assembly
    0x24c50b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c50b3: ret
    */
    throw "TODO: reconstruct 0x24c50b0";
}
// XP2 pending 0x24c50c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::GetTypeName() const {
    /* XP2 assembly
    0x24c50c0: lea    rax,[rip+0x9d427b]        # 2e99342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c12>
    0x24c50c7: ret
    */
    throw "TODO: reconstruct 0x24c50c0";
}
// XP2 pending 0x24c50d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c50d0: ret
    */
    throw "TODO: reconstruct 0x24c50d0";
}
// XP2 pending 0x24c50e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c50e0: mov    al,0x1
    0x24c50e2: ret
    */
    throw "TODO: reconstruct 0x24c50e0";
}
// XP2 pending 0x24c50f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c50f0: push   r15
    0x24c50f2: push   r14
    0x24c50f4: push   rbx
    0x24c50f5: sub    rsp,0x20
    0x24c50f9: mov    r14,rdx
    0x24c50fc: mov    rbx,rdi
    0x24c50ff: lea    r15,[rsp+0x8]
    0x24c5104: mov    rdi,r15
    0x24c5107: call   1ed98e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatHeal>::Allocator()@plt>
    0x24c510c: lea    rdi,[rsp+0x10]
    0x24c5111: mov    rsi,r15
    0x24c5114: call   1e16c00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatHeal> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatHeal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatHeal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatHeal> const&)@plt>
    0x24c5119: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c511e: test   rdi,rdi
    0x24c5121: je     24c5146
    0x24c5123: mov    rsi,r14
    0x24c5126: call   1f33b10 <GameEffects::Effects::AdjustUnitPostCombatHeal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c512b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c5130: mov    QWORD PTR [rbx],rax
    0x24c5133: mov    rax,QWORD PTR [rsp+0x18]
    0x24c5138: mov    QWORD PTR [rbx+0x8],rax
    0x24c513c: xorps  xmm0,xmm0
    0x24c513f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c5144: jmp    24c514c
    0x24c5146: xorps  xmm0,xmm0
    0x24c5149: movups XMMWORD PTR [rbx],xmm0
    0x24c514c: lea    rdi,[rsp+0x10]
    0x24c5151: call   1f6ed60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatHeal>::~shared_ptr()@plt>
    0x24c5156: lea    rdi,[rsp+0x8]
    0x24c515b: call   1f5f560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatHeal>::~Allocator()@plt>
    0x24c5160: mov    rax,rbx
    0x24c5163: add    rsp,0x20
    0x24c5167: pop    rbx
    0x24c5168: pop    r14
    0x24c516a: pop    r15
    0x24c516c: ret
    0x24c516d: mov    rbx,rax
    0x24c5170: lea    rdi,[rsp+0x10]
    0x24c5175: call   1f6ed60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatHeal>::~shared_ptr()@plt>
    0x24c517a: jmp    24c517f
    0x24c517c: mov    rbx,rax
    0x24c517f: lea    rdi,[rsp+0x8]
    0x24c5184: call   1f5f560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatHeal>::~Allocator()@plt>
    0x24c5189: mov    rdi,rbx
    0x24c518c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c50f0";
}
// XP2 pending 0x24c51a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatHeal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c51a0: xor    eax,eax
    0x24c51a2: cmp    QWORD PTR [rsi],0x0
    0x24c51a6: sete   al
    0x24c51a9: lea    eax,[rax+rax*4]
    0x24c51ac: ret
    */
    throw "TODO: reconstruct 0x24c51a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>
// XP2 pending 0x2614990
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::EffectFactory() {
    /* XP2 assembly
    0x2614990: push   r14
    0x2614992: push   rbx
    0x2614993: push   rax
    0x2614994: mov    rbx,rdi
    0x2614997: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261499c: mov    rax,QWORD PTR [rip+0x150845d]        # 3b1ce00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>+0x78ac8>
    0x26149a3: add    rax,0x10
    0x26149a7: mov    QWORD PTR [rbx],rax
    0x26149aa: lea    rdi,[rip+0x88f45b]        # 2ea3e0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6dc>
    0x26149b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26149b6: mov    DWORD PTR [rbx+0x8],eax
    0x26149b9: add    rsp,0x8
    0x26149bd: pop    rbx
    0x26149be: pop    r14
    0x26149c0: ret
    0x26149c1: mov    r14,rax
    0x26149c4: mov    rdi,rbx
    0x26149c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26149cc: mov    rdi,r14
    0x26149cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2614990";
}
// XP2 pending 0x2614ab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::~EffectFactory() {
    /* XP2 assembly
    0x2614ab0: push   rbx
    0x2614ab1: mov    rbx,rdi
    0x2614ab4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2614ab9: mov    rdi,rbx
    0x2614abc: pop    rbx
    0x2614abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2614ab0";
}
// XP2 pending 0x2614ad0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::GetTypeId() const {
    /* XP2 assembly
    0x2614ad0: mov    eax,DWORD PTR [rdi+0x8]
    0x2614ad3: ret
    */
    throw "TODO: reconstruct 0x2614ad0";
}
// XP2 pending 0x2614ae0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::GetTypeName() const {
    /* XP2 assembly
    0x2614ae0: lea    rax,[rip+0x88f325]        # 2ea3e0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe6dc>
    0x2614ae7: ret
    */
    throw "TODO: reconstruct 0x2614ae0";
}
// XP2 pending 0x2614af0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2614af0: ret
    */
    throw "TODO: reconstruct 0x2614af0";
}
// XP2 pending 0x2614b00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2614b00: mov    al,0x1
    0x2614b02: ret
    */
    throw "TODO: reconstruct 0x2614b00";
}
// XP2 pending 0x2614b10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2614b10: push   r15
    0x2614b12: push   r14
    0x2614b14: push   rbx
    0x2614b15: sub    rsp,0x20
    0x2614b19: mov    r14,rdx
    0x2614b1c: mov    rbx,rdi
    0x2614b1f: lea    r15,[rsp+0x8]
    0x2614b24: mov    rdi,r15
    0x2614b27: call   1f62e50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatYield>::Allocator()@plt>
    0x2614b2c: lea    rdi,[rsp+0x10]
    0x2614b31: mov    rsi,r15
    0x2614b34: call   1f7d270 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatYield> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatYield> const&)@plt>
    0x2614b39: mov    rdi,QWORD PTR [rsp+0x10]
    0x2614b3e: test   rdi,rdi
    0x2614b41: je     2614b66
    0x2614b43: mov    rsi,r14
    0x2614b46: call   1f7bf20 <GameEffects::Effects::AdjustUnitPostCombatYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2614b4b: mov    rax,QWORD PTR [rsp+0x10]
    0x2614b50: mov    QWORD PTR [rbx],rax
    0x2614b53: mov    rax,QWORD PTR [rsp+0x18]
    0x2614b58: mov    QWORD PTR [rbx+0x8],rax
    0x2614b5c: xorps  xmm0,xmm0
    0x2614b5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2614b64: jmp    2614b6c
    0x2614b66: xorps  xmm0,xmm0
    0x2614b69: movups XMMWORD PTR [rbx],xmm0
    0x2614b6c: lea    rdi,[rsp+0x10]
    0x2614b71: call   1ed8b60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatYield>::~shared_ptr()@plt>
    0x2614b76: lea    rdi,[rsp+0x8]
    0x2614b7b: call   1ea73d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatYield>::~Allocator()@plt>
    0x2614b80: mov    rax,rbx
    0x2614b83: add    rsp,0x20
    0x2614b87: pop    rbx
    0x2614b88: pop    r14
    0x2614b8a: pop    r15
    0x2614b8c: ret
    0x2614b8d: mov    rbx,rax
    0x2614b90: lea    rdi,[rsp+0x10]
    0x2614b95: call   1ed8b60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostCombatYield>::~shared_ptr()@plt>
    0x2614b9a: jmp    2614b9f
    0x2614b9c: mov    rbx,rax
    0x2614b9f: lea    rdi,[rsp+0x8]
    0x2614ba4: call   1ea73d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostCombatYield>::~Allocator()@plt>
    0x2614ba9: mov    rdi,rbx
    0x2614bac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2614b10";
}
// XP2 pending 0x2614bc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2614bc0: xor    eax,eax
    0x2614bc2: cmp    QWORD PTR [rsi],0x0
    0x2614bc6: sete   al
    0x2614bc9: lea    eax,[rax+rax*4]
    0x2614bcc: ret
    */
    throw "TODO: reconstruct 0x2614bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>
// XP2 pending 0x2614f10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::EffectFactory() {
    /* XP2 assembly
    0x2614f10: push   r14
    0x2614f12: push   rbx
    0x2614f13: push   rax
    0x2614f14: mov    rbx,rdi
    0x2614f17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2614f1c: mov    rax,QWORD PTR [rip+0x150168d]        # 3b165b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>+0x721b8>
    0x2614f23: add    rax,0x10
    0x2614f27: mov    QWORD PTR [rbx],rax
    0x2614f2a: lea    rdi,[rip+0x88ef47]        # 2ea3e78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe748>
    0x2614f31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2614f36: mov    DWORD PTR [rbx+0x8],eax
    0x2614f39: add    rsp,0x8
    0x2614f3d: pop    rbx
    0x2614f3e: pop    r14
    0x2614f40: ret
    0x2614f41: mov    r14,rax
    0x2614f44: mov    rdi,rbx
    0x2614f47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2614f4c: mov    rdi,r14
    0x2614f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2614f10";
}
// XP2 pending 0x2615030
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::~EffectFactory() {
    /* XP2 assembly
    0x2615030: push   rbx
    0x2615031: mov    rbx,rdi
    0x2615034: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2615039: mov    rdi,rbx
    0x261503c: pop    rbx
    0x261503d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2615030";
}
// XP2 pending 0x2615050
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::GetTypeId() const {
    /* XP2 assembly
    0x2615050: mov    eax,DWORD PTR [rdi+0x8]
    0x2615053: ret
    */
    throw "TODO: reconstruct 0x2615050";
}
// XP2 pending 0x2615060
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::GetTypeName() const {
    /* XP2 assembly
    0x2615060: lea    rax,[rip+0x88ee11]        # 2ea3e78 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe748>
    0x2615067: ret
    */
    throw "TODO: reconstruct 0x2615060";
}
// XP2 pending 0x2615070
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2615070: ret
    */
    throw "TODO: reconstruct 0x2615070";
}
// XP2 pending 0x2615080
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2615080: mov    al,0x1
    0x2615082: ret
    */
    throw "TODO: reconstruct 0x2615080";
}
// XP2 pending 0x2615090
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2615090: push   r15
    0x2615092: push   r14
    0x2615094: push   rbx
    0x2615095: sub    rsp,0x20
    0x2615099: mov    r14,rdx
    0x261509c: mov    rbx,rdi
    0x261509f: lea    r15,[rsp+0x8]
    0x26150a4: mov    rdi,r15
    0x26150a7: call   1f3c3b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::Allocator()@plt>
    0x26150ac: lea    rdi,[rsp+0x10]
    0x26150b1: mov    rsi,r15
    0x26150b4: call   1f720d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty> const&)@plt>
    0x26150b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26150be: test   rdi,rdi
    0x26150c1: je     26150e6
    0x26150c3: mov    rsi,r14
    0x26150c6: call   1f909c0 <GameEffects::Effects::AdjustUnitPostTourismBombLoyalty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26150cb: mov    rax,QWORD PTR [rsp+0x10]
    0x26150d0: mov    QWORD PTR [rbx],rax
    0x26150d3: mov    rax,QWORD PTR [rsp+0x18]
    0x26150d8: mov    QWORD PTR [rbx+0x8],rax
    0x26150dc: xorps  xmm0,xmm0
    0x26150df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26150e4: jmp    26150ec
    0x26150e6: xorps  xmm0,xmm0
    0x26150e9: movups XMMWORD PTR [rbx],xmm0
    0x26150ec: lea    rdi,[rsp+0x10]
    0x26150f1: call   1fad080 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::~shared_ptr()@plt>
    0x26150f6: lea    rdi,[rsp+0x8]
    0x26150fb: call   1f51eb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::~Allocator()@plt>
    0x2615100: mov    rax,rbx
    0x2615103: add    rsp,0x20
    0x2615107: pop    rbx
    0x2615108: pop    r14
    0x261510a: pop    r15
    0x261510c: ret
    0x261510d: mov    rbx,rax
    0x2615110: lea    rdi,[rsp+0x10]
    0x2615115: call   1fad080 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::~shared_ptr()@plt>
    0x261511a: jmp    261511f
    0x261511c: mov    rbx,rax
    0x261511f: lea    rdi,[rsp+0x8]
    0x2615124: call   1f51eb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::~Allocator()@plt>
    0x2615129: mov    rdi,rbx
    0x261512c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2615090";
}
// XP2 pending 0x2615140
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostTourismBombLoyalty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2615140: xor    eax,eax
    0x2615142: cmp    QWORD PTR [rsi],0x0
    0x2615146: sete   al
    0x2615149: lea    eax,[rax+rax*4]
    0x261514c: ret
    */
    throw "TODO: reconstruct 0x2615140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>
// XP2 pending 0x24c54d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::EffectFactory() {
    /* XP2 assembly
    0x24c54d0: push   r14
    0x24c54d2: push   rbx
    0x24c54d3: push   rax
    0x24c54d4: mov    rbx,rdi
    0x24c54d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c54dc: mov    rax,QWORD PTR [rip+0x164efe5]        # 3b144c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>+0x94220>
    0x24c54e3: add    rax,0x10
    0x24c54e7: mov    QWORD PTR [rbx],rax
    0x24c54ea: lea    rdi,[rip+0x94df7f]        # 2e13470 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19c0>
    0x24c54f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c54f6: mov    DWORD PTR [rbx+0x8],eax
    0x24c54f9: add    rsp,0x8
    0x24c54fd: pop    rbx
    0x24c54fe: pop    r14
    0x24c5500: ret
    0x24c5501: mov    r14,rax
    0x24c5504: mov    rdi,rbx
    0x24c5507: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c550c: mov    rdi,r14
    0x24c550f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c54d0";
}
// XP2 pending 0x24c55f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24c55f0: push   rbx
    0x24c55f1: mov    rbx,rdi
    0x24c55f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c55f9: mov    rdi,rbx
    0x24c55fc: pop    rbx
    0x24c55fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c55f0";
}
// XP2 pending 0x24c5610
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24c5610: mov    eax,DWORD PTR [rdi+0x8]
    0x24c5613: ret
    */
    throw "TODO: reconstruct 0x24c5610";
}
// XP2 pending 0x24c5620
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24c5620: lea    rax,[rip+0x94de49]        # 2e13470 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19c0>
    0x24c5627: ret
    */
    throw "TODO: reconstruct 0x24c5620";
}
// XP2 pending 0x24c5630
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c5630: ret
    */
    throw "TODO: reconstruct 0x24c5630";
}
// XP2 pending 0x24c5640
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c5640: mov    al,0x1
    0x24c5642: ret
    */
    throw "TODO: reconstruct 0x24c5640";
}
// XP2 pending 0x24c5650
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c5650: push   r15
    0x24c5652: push   r14
    0x24c5654: push   rbx
    0x24c5655: sub    rsp,0x20
    0x24c5659: mov    r14,rdx
    0x24c565c: mov    rbx,rdi
    0x24c565f: lea    r15,[rsp+0x8]
    0x24c5664: mov    rdi,r15
    0x24c5667: call   1e2f310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProduction>::Allocator()@plt>
    0x24c566c: lea    rdi,[rsp+0x10]
    0x24c5671: mov    rsi,r15
    0x24c5674: call   1e68f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProduction> const&)@plt>
    0x24c5679: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c567e: test   rdi,rdi
    0x24c5681: je     24c56a6
    0x24c5683: mov    rsi,r14
    0x24c5686: call   1e1a260 <GameEffects::Effects::AdjustUnitProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c568b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c5690: mov    QWORD PTR [rbx],rax
    0x24c5693: mov    rax,QWORD PTR [rsp+0x18]
    0x24c5698: mov    QWORD PTR [rbx+0x8],rax
    0x24c569c: xorps  xmm0,xmm0
    0x24c569f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c56a4: jmp    24c56ac
    0x24c56a6: xorps  xmm0,xmm0
    0x24c56a9: movups XMMWORD PTR [rbx],xmm0
    0x24c56ac: lea    rdi,[rsp+0x10]
    0x24c56b1: call   1eb0370 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProduction>::~shared_ptr()@plt>
    0x24c56b6: lea    rdi,[rsp+0x8]
    0x24c56bb: call   1f98200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProduction>::~Allocator()@plt>
    0x24c56c0: mov    rax,rbx
    0x24c56c3: add    rsp,0x20
    0x24c56c7: pop    rbx
    0x24c56c8: pop    r14
    0x24c56ca: pop    r15
    0x24c56cc: ret
    0x24c56cd: mov    rbx,rax
    0x24c56d0: lea    rdi,[rsp+0x10]
    0x24c56d5: call   1eb0370 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProduction>::~shared_ptr()@plt>
    0x24c56da: jmp    24c56df
    0x24c56dc: mov    rbx,rax
    0x24c56df: lea    rdi,[rsp+0x8]
    0x24c56e4: call   1f98200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProduction>::~Allocator()@plt>
    0x24c56e9: mov    rdi,rbx
    0x24c56ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c5650";
}
// XP2 pending 0x24c5700
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c5700: xor    eax,eax
    0x24c5702: cmp    QWORD PTR [rsi],0x0
    0x24c5706: sete   al
    0x24c5709: lea    eax,[rax+rax*4]
    0x24c570c: ret
    */
    throw "TODO: reconstruct 0x24c5700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>
// XP2 pending 0x24c5ac0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::EffectFactory() {
    /* XP2 assembly
    0x24c5ac0: push   r14
    0x24c5ac2: push   rbx
    0x24c5ac3: push   rax
    0x24c5ac4: mov    rbx,rdi
    0x24c5ac7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c5acc: mov    rax,QWORD PTR [rip+0x1651ec5]        # 3b17998 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>+0x97630>
    0x24c5ad3: add    rax,0x10
    0x24c5ad7: mov    QWORD PTR [rbx],rax
    0x24c5ada: lea    rdi,[rip+0x9d3885]        # 2e99366 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c36>
    0x24c5ae1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c5ae6: mov    DWORD PTR [rbx+0x8],eax
    0x24c5ae9: add    rsp,0x8
    0x24c5aed: pop    rbx
    0x24c5aee: pop    r14
    0x24c5af0: ret
    0x24c5af1: mov    r14,rax
    0x24c5af4: mov    rdi,rbx
    0x24c5af7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c5afc: mov    rdi,r14
    0x24c5aff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c5ac0";
}
// XP2 pending 0x24c5be0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::~EffectFactory() {
    /* XP2 assembly
    0x24c5be0: push   rbx
    0x24c5be1: mov    rbx,rdi
    0x24c5be4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c5be9: mov    rdi,rbx
    0x24c5bec: pop    rbx
    0x24c5bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c5be0";
}
// XP2 pending 0x24c5c00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::GetTypeId() const {
    /* XP2 assembly
    0x24c5c00: mov    eax,DWORD PTR [rdi+0x8]
    0x24c5c03: ret
    */
    throw "TODO: reconstruct 0x24c5c00";
}
// XP2 pending 0x24c5c10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::GetTypeName() const {
    /* XP2 assembly
    0x24c5c10: lea    rax,[rip+0x9d374f]        # 2e99366 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c36>
    0x24c5c17: ret
    */
    throw "TODO: reconstruct 0x24c5c10";
}
// XP2 pending 0x24c5c20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c5c20: ret
    */
    throw "TODO: reconstruct 0x24c5c20";
}
// XP2 pending 0x24c5c30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c5c30: mov    al,0x1
    0x24c5c32: ret
    */
    throw "TODO: reconstruct 0x24c5c30";
}
// XP2 pending 0x24c5c40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c5c40: push   r15
    0x24c5c42: push   r14
    0x24c5c44: push   rbx
    0x24c5c45: sub    rsp,0x20
    0x24c5c49: mov    r14,rdx
    0x24c5c4c: mov    rbx,rdi
    0x24c5c4f: lea    r15,[rsp+0x8]
    0x24c5c54: mov    rdi,r15
    0x24c5c57: call   1eb46e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::Allocator()@plt>
    0x24c5c5c: lea    rdi,[rsp+0x10]
    0x24c5c61: mov    rsi,r15
    0x24c5c64: call   1efdca0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves> const&)@plt>
    0x24c5c69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c5c6e: test   rdi,rdi
    0x24c5c71: je     24c5c96
    0x24c5c73: mov    rsi,r14
    0x24c5c76: call   1e76f90 <GameEffects::Effects::AdjustUnitPromoteNoFinishMoves::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c5c7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c5c80: mov    QWORD PTR [rbx],rax
    0x24c5c83: mov    rax,QWORD PTR [rsp+0x18]
    0x24c5c88: mov    QWORD PTR [rbx+0x8],rax
    0x24c5c8c: xorps  xmm0,xmm0
    0x24c5c8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c5c94: jmp    24c5c9c
    0x24c5c96: xorps  xmm0,xmm0
    0x24c5c99: movups XMMWORD PTR [rbx],xmm0
    0x24c5c9c: lea    rdi,[rsp+0x10]
    0x24c5ca1: call   1fb3af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::~shared_ptr()@plt>
    0x24c5ca6: lea    rdi,[rsp+0x8]
    0x24c5cab: call   1f0adb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::~Allocator()@plt>
    0x24c5cb0: mov    rax,rbx
    0x24c5cb3: add    rsp,0x20
    0x24c5cb7: pop    rbx
    0x24c5cb8: pop    r14
    0x24c5cba: pop    r15
    0x24c5cbc: ret
    0x24c5cbd: mov    rbx,rax
    0x24c5cc0: lea    rdi,[rsp+0x10]
    0x24c5cc5: call   1fb3af0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::~shared_ptr()@plt>
    0x24c5cca: jmp    24c5ccf
    0x24c5ccc: mov    rbx,rax
    0x24c5ccf: lea    rdi,[rsp+0x8]
    0x24c5cd4: call   1f0adb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::~Allocator()@plt>
    0x24c5cd9: mov    rdi,rbx
    0x24c5cdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c5c40";
}
// XP2 pending 0x24c5cf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c5cf0: xor    eax,eax
    0x24c5cf2: cmp    QWORD PTR [rsi],0x0
    0x24c5cf6: sete   al
    0x24c5cf9: lea    eax,[rax+rax*4]
    0x24c5cfc: ret
    */
    throw "TODO: reconstruct 0x24c5cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>
// XP2 pending 0x24c6020
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::EffectFactory() {
    /* XP2 assembly
    0x24c6020: push   r14
    0x24c6022: push   rbx
    0x24c6023: push   rax
    0x24c6024: mov    rbx,rdi
    0x24c6027: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c602c: mov    rax,QWORD PTR [rip+0x164f5e5]        # 3b15618 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>+0x951f0>
    0x24c6033: add    rax,0x10
    0x24c6037: mov    QWORD PTR [rbx],rax
    0x24c603a: lea    rdi,[rip+0x94d473]        # 2e134b4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a04>
    0x24c6041: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c6046: mov    DWORD PTR [rbx+0x8],eax
    0x24c6049: add    rsp,0x8
    0x24c604d: pop    rbx
    0x24c604e: pop    r14
    0x24c6050: ret
    0x24c6051: mov    r14,rax
    0x24c6054: mov    rdi,rbx
    0x24c6057: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c605c: mov    rdi,r14
    0x24c605f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6020";
}
// XP2 pending 0x24c6140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24c6140: push   rbx
    0x24c6141: mov    rbx,rdi
    0x24c6144: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c6149: mov    rdi,rbx
    0x24c614c: pop    rbx
    0x24c614d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c6140";
}
// XP2 pending 0x24c6160
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24c6160: mov    eax,DWORD PTR [rdi+0x8]
    0x24c6163: ret
    */
    throw "TODO: reconstruct 0x24c6160";
}
// XP2 pending 0x24c6170
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24c6170: lea    rax,[rip+0x94d33d]        # 2e134b4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a04>
    0x24c6177: ret
    */
    throw "TODO: reconstruct 0x24c6170";
}
// XP2 pending 0x24c6180
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c6180: ret
    */
    throw "TODO: reconstruct 0x24c6180";
}
// XP2 pending 0x24c6190
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c6190: mov    al,0x1
    0x24c6192: ret
    */
    throw "TODO: reconstruct 0x24c6190";
}
// XP2 pending 0x24c61a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c61a0: push   r15
    0x24c61a2: push   r14
    0x24c61a4: push   rbx
    0x24c61a5: sub    rsp,0x20
    0x24c61a9: mov    r14,rdx
    0x24c61ac: mov    rbx,rdi
    0x24c61af: lea    r15,[rsp+0x8]
    0x24c61b4: mov    rdi,r15
    0x24c61b7: call   1f58f90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProperty>::Allocator()@plt>
    0x24c61bc: lea    rdi,[rsp+0x10]
    0x24c61c1: mov    rsi,r15
    0x24c61c4: call   1e26b20 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProperty> const&)@plt>
    0x24c61c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c61ce: test   rdi,rdi
    0x24c61d1: je     24c61f6
    0x24c61d3: mov    rsi,r14
    0x24c61d6: call   1ede440 <GameEffects::Effects::AdjustUnitProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c61db: mov    rax,QWORD PTR [rsp+0x10]
    0x24c61e0: mov    QWORD PTR [rbx],rax
    0x24c61e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c61e8: mov    QWORD PTR [rbx+0x8],rax
    0x24c61ec: xorps  xmm0,xmm0
    0x24c61ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c61f4: jmp    24c61fc
    0x24c61f6: xorps  xmm0,xmm0
    0x24c61f9: movups XMMWORD PTR [rbx],xmm0
    0x24c61fc: lea    rdi,[rsp+0x10]
    0x24c6201: call   1f394d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProperty>::~shared_ptr()@plt>
    0x24c6206: lea    rdi,[rsp+0x8]
    0x24c620b: call   1f1a990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProperty>::~Allocator()@plt>
    0x24c6210: mov    rax,rbx
    0x24c6213: add    rsp,0x20
    0x24c6217: pop    rbx
    0x24c6218: pop    r14
    0x24c621a: pop    r15
    0x24c621c: ret
    0x24c621d: mov    rbx,rax
    0x24c6220: lea    rdi,[rsp+0x10]
    0x24c6225: call   1f394d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitProperty>::~shared_ptr()@plt>
    0x24c622a: jmp    24c622f
    0x24c622c: mov    rbx,rax
    0x24c622f: lea    rdi,[rsp+0x8]
    0x24c6234: call   1f1a990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitProperty>::~Allocator()@plt>
    0x24c6239: mov    rdi,rbx
    0x24c623c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c61a0";
}
// XP2 pending 0x24c6250
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c6250: xor    eax,eax
    0x24c6252: cmp    QWORD PTR [rsi],0x0
    0x24c6256: sete   al
    0x24c6259: lea    eax,[rax+rax*4]
    0x24c625c: ret
    */
    throw "TODO: reconstruct 0x24c6250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>
// XP2 pending 0x24c6580
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x24c6580: push   r14
    0x24c6582: push   rbx
    0x24c6583: push   rax
    0x24c6584: mov    rbx,rdi
    0x24c6587: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c658c: mov    rax,QWORD PTR [rip+0x1641aed]        # 3b08080 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>+0x87b98>
    0x24c6593: add    rax,0x10
    0x24c6597: mov    QWORD PTR [rbx],rax
    0x24c659a: lea    rdi,[rip+0x9d2dfe]        # 2e9939f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c6f>
    0x24c65a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c65a6: mov    DWORD PTR [rbx+0x8],eax
    0x24c65a9: add    rsp,0x8
    0x24c65ad: pop    rbx
    0x24c65ae: pop    r14
    0x24c65b0: ret
    0x24c65b1: mov    r14,rax
    0x24c65b4: mov    rdi,rbx
    0x24c65b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c65bc: mov    rdi,r14
    0x24c65bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6580";
}
// XP2 pending 0x24c66a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x24c66a0: push   rbx
    0x24c66a1: mov    rbx,rdi
    0x24c66a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c66a9: mov    rdi,rbx
    0x24c66ac: pop    rbx
    0x24c66ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c66a0";
}
// XP2 pending 0x24c66c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x24c66c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c66c3: ret
    */
    throw "TODO: reconstruct 0x24c66c0";
}
// XP2 pending 0x24c66d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x24c66d0: lea    rax,[rip+0x9d2cc8]        # 2e9939f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c6f>
    0x24c66d7: ret
    */
    throw "TODO: reconstruct 0x24c66d0";
}
// XP2 pending 0x24c66e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c66e0: ret
    */
    throw "TODO: reconstruct 0x24c66e0";
}
// XP2 pending 0x24c66f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c66f0: mov    al,0x1
    0x24c66f2: ret
    */
    throw "TODO: reconstruct 0x24c66f0";
}
// XP2 pending 0x24c6700
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c6700: push   r15
    0x24c6702: push   r14
    0x24c6704: push   rbx
    0x24c6705: sub    rsp,0x20
    0x24c6709: mov    r14,rdx
    0x24c670c: mov    rbx,rdi
    0x24c670f: lea    r15,[rsp+0x8]
    0x24c6714: mov    rdi,r15
    0x24c6717: call   1f2c7e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPurchaseCost>::Allocator()@plt>
    0x24c671c: lea    rdi,[rsp+0x10]
    0x24c6721: mov    rsi,r15
    0x24c6724: call   1e8ca80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPurchaseCost> const&)@plt>
    0x24c6729: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c672e: test   rdi,rdi
    0x24c6731: je     24c6756
    0x24c6733: mov    rsi,r14
    0x24c6736: call   1f4cd90 <GameEffects::Effects::AdjustUnitPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c673b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c6740: mov    QWORD PTR [rbx],rax
    0x24c6743: mov    rax,QWORD PTR [rsp+0x18]
    0x24c6748: mov    QWORD PTR [rbx+0x8],rax
    0x24c674c: xorps  xmm0,xmm0
    0x24c674f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c6754: jmp    24c675c
    0x24c6756: xorps  xmm0,xmm0
    0x24c6759: movups XMMWORD PTR [rbx],xmm0
    0x24c675c: lea    rdi,[rsp+0x10]
    0x24c6761: call   1fad950 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPurchaseCost>::~shared_ptr()@plt>
    0x24c6766: lea    rdi,[rsp+0x8]
    0x24c676b: call   1e2be60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPurchaseCost>::~Allocator()@plt>
    0x24c6770: mov    rax,rbx
    0x24c6773: add    rsp,0x20
    0x24c6777: pop    rbx
    0x24c6778: pop    r14
    0x24c677a: pop    r15
    0x24c677c: ret
    0x24c677d: mov    rbx,rax
    0x24c6780: lea    rdi,[rsp+0x10]
    0x24c6785: call   1fad950 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitPurchaseCost>::~shared_ptr()@plt>
    0x24c678a: jmp    24c678f
    0x24c678c: mov    rbx,rax
    0x24c678f: lea    rdi,[rsp+0x8]
    0x24c6794: call   1e2be60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitPurchaseCost>::~Allocator()@plt>
    0x24c6799: mov    rdi,rbx
    0x24c679c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6700";
}
// XP2 pending 0x24c67b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c67b0: xor    eax,eax
    0x24c67b2: cmp    QWORD PTR [rsi],0x0
    0x24c67b6: sete   al
    0x24c67b9: lea    eax,[rax+rax*4]
    0x24c67bc: ret
    */
    throw "TODO: reconstruct 0x24c67b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>
// XP2 pending 0x24c6b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::EffectFactory() {
    /* XP2 assembly
    0x24c6b80: push   r14
    0x24c6b82: push   rbx
    0x24c6b83: push   rax
    0x24c6b84: mov    rbx,rdi
    0x24c6b87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c6b8c: mov    rax,QWORD PTR [rip+0x1653ab5]        # 3b1a648 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>+0x9a0a0>
    0x24c6b93: add    rax,0x10
    0x24c6b97: mov    QWORD PTR [rbx],rax
    0x24c6b9a: lea    rdi,[rip+0x9d281f]        # 2e993c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c90>
    0x24c6ba1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c6ba6: mov    DWORD PTR [rbx+0x8],eax
    0x24c6ba9: add    rsp,0x8
    0x24c6bad: pop    rbx
    0x24c6bae: pop    r14
    0x24c6bb0: ret
    0x24c6bb1: mov    r14,rax
    0x24c6bb4: mov    rdi,rbx
    0x24c6bb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c6bbc: mov    rdi,r14
    0x24c6bbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6b80";
}
// XP2 pending 0x24c6ca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::~EffectFactory() {
    /* XP2 assembly
    0x24c6ca0: push   rbx
    0x24c6ca1: mov    rbx,rdi
    0x24c6ca4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c6ca9: mov    rdi,rbx
    0x24c6cac: pop    rbx
    0x24c6cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c6ca0";
}
// XP2 pending 0x24c6cc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::GetTypeId() const {
    /* XP2 assembly
    0x24c6cc0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c6cc3: ret
    */
    throw "TODO: reconstruct 0x24c6cc0";
}
// XP2 pending 0x24c6cd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::GetTypeName() const {
    /* XP2 assembly
    0x24c6cd0: lea    rax,[rip+0x9d26e9]        # 2e993c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c90>
    0x24c6cd7: ret
    */
    throw "TODO: reconstruct 0x24c6cd0";
}
// XP2 pending 0x24c6ce0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c6ce0: ret
    */
    throw "TODO: reconstruct 0x24c6ce0";
}
// XP2 pending 0x24c6cf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c6cf0: mov    al,0x1
    0x24c6cf2: ret
    */
    throw "TODO: reconstruct 0x24c6cf0";
}
// XP2 pending 0x24c6d00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c6d00: push   r15
    0x24c6d02: push   r14
    0x24c6d04: push   rbx
    0x24c6d05: sub    rsp,0x20
    0x24c6d09: mov    r14,rdx
    0x24c6d0c: mov    rbx,rdi
    0x24c6d0f: lea    r15,[rsp+0x8]
    0x24c6d14: mov    rdi,r15
    0x24c6d17: call   1f54010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRaiding>::Allocator()@plt>
    0x24c6d1c: lea    rdi,[rsp+0x10]
    0x24c6d21: mov    rsi,r15
    0x24c6d24: call   1e67690 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRaiding> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRaiding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRaiding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRaiding> const&)@plt>
    0x24c6d29: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c6d2e: test   rdi,rdi
    0x24c6d31: je     24c6d56
    0x24c6d33: mov    rsi,r14
    0x24c6d36: call   1e65120 <GameEffects::Effects::AdjustUnitRaiding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c6d3b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c6d40: mov    QWORD PTR [rbx],rax
    0x24c6d43: mov    rax,QWORD PTR [rsp+0x18]
    0x24c6d48: mov    QWORD PTR [rbx+0x8],rax
    0x24c6d4c: xorps  xmm0,xmm0
    0x24c6d4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c6d54: jmp    24c6d5c
    0x24c6d56: xorps  xmm0,xmm0
    0x24c6d59: movups XMMWORD PTR [rbx],xmm0
    0x24c6d5c: lea    rdi,[rsp+0x10]
    0x24c6d61: call   1f0dfc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRaiding>::~shared_ptr()@plt>
    0x24c6d66: lea    rdi,[rsp+0x8]
    0x24c6d6b: call   1f9e710 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRaiding>::~Allocator()@plt>
    0x24c6d70: mov    rax,rbx
    0x24c6d73: add    rsp,0x20
    0x24c6d77: pop    rbx
    0x24c6d78: pop    r14
    0x24c6d7a: pop    r15
    0x24c6d7c: ret
    0x24c6d7d: mov    rbx,rax
    0x24c6d80: lea    rdi,[rsp+0x10]
    0x24c6d85: call   1f0dfc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRaiding>::~shared_ptr()@plt>
    0x24c6d8a: jmp    24c6d8f
    0x24c6d8c: mov    rbx,rax
    0x24c6d8f: lea    rdi,[rsp+0x8]
    0x24c6d94: call   1f9e710 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRaiding>::~Allocator()@plt>
    0x24c6d99: mov    rdi,rbx
    0x24c6d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6d00";
}
// XP2 pending 0x24c6db0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRaiding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c6db0: xor    eax,eax
    0x24c6db2: cmp    QWORD PTR [rsi],0x0
    0x24c6db6: sete   al
    0x24c6db9: lea    eax,[rax+rax*4]
    0x24c6dbc: ret
    */
    throw "TODO: reconstruct 0x24c6db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>
// XP2 pending 0x24c70e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::EffectFactory() {
    /* XP2 assembly
    0x24c70e0: push   r14
    0x24c70e2: push   rbx
    0x24c70e3: push   rax
    0x24c70e4: mov    rbx,rdi
    0x24c70e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c70ec: mov    rax,QWORD PTR [rip+0x164b56d]        # 3b12660 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>+0x91ff8>
    0x24c70f3: add    rax,0x10
    0x24c70f7: mov    QWORD PTR [rbx],rax
    0x24c70fa: lea    rdi,[rip+0x9d22e2]        # 2e993e3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3cb3>
    0x24c7101: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c7106: mov    DWORD PTR [rbx+0x8],eax
    0x24c7109: add    rsp,0x8
    0x24c710d: pop    rbx
    0x24c710e: pop    r14
    0x24c7110: ret
    0x24c7111: mov    r14,rax
    0x24c7114: mov    rdi,rbx
    0x24c7117: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c711c: mov    rdi,r14
    0x24c711f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c70e0";
}
// XP2 pending 0x24c7200
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::~EffectFactory() {
    /* XP2 assembly
    0x24c7200: push   rbx
    0x24c7201: mov    rbx,rdi
    0x24c7204: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c7209: mov    rdi,rbx
    0x24c720c: pop    rbx
    0x24c720d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c7200";
}
// XP2 pending 0x24c7220
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::GetTypeId() const {
    /* XP2 assembly
    0x24c7220: mov    eax,DWORD PTR [rdi+0x8]
    0x24c7223: ret
    */
    throw "TODO: reconstruct 0x24c7220";
}
// XP2 pending 0x24c7230
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::GetTypeName() const {
    /* XP2 assembly
    0x24c7230: lea    rax,[rip+0x9d21ac]        # 2e993e3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3cb3>
    0x24c7237: ret
    */
    throw "TODO: reconstruct 0x24c7230";
}
// XP2 pending 0x24c7240
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c7240: ret
    */
    throw "TODO: reconstruct 0x24c7240";
}
// XP2 pending 0x24c7250
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c7250: mov    al,0x1
    0x24c7252: ret
    */
    throw "TODO: reconstruct 0x24c7250";
}
// XP2 pending 0x24c7260
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c7260: push   r15
    0x24c7262: push   r14
    0x24c7264: push   rbx
    0x24c7265: sub    rsp,0x20
    0x24c7269: mov    r14,rdx
    0x24c726c: mov    rbx,rdi
    0x24c726f: lea    r15,[rsp+0x8]
    0x24c7274: mov    rdi,r15
    0x24c7277: call   1f3ef70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRelicUponDeath>::Allocator()@plt>
    0x24c727c: lea    rdi,[rsp+0x10]
    0x24c7281: mov    rsi,r15
    0x24c7284: call   1e2c570 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRelicUponDeath> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRelicUponDeath>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRelicUponDeath>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRelicUponDeath> const&)@plt>
    0x24c7289: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c728e: test   rdi,rdi
    0x24c7291: je     24c72b6
    0x24c7293: mov    rsi,r14
    0x24c7296: call   1f2e2b0 <GameEffects::Effects::AdjustUnitRelicUponDeath::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c729b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c72a0: mov    QWORD PTR [rbx],rax
    0x24c72a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c72a8: mov    QWORD PTR [rbx+0x8],rax
    0x24c72ac: xorps  xmm0,xmm0
    0x24c72af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c72b4: jmp    24c72bc
    0x24c72b6: xorps  xmm0,xmm0
    0x24c72b9: movups XMMWORD PTR [rbx],xmm0
    0x24c72bc: lea    rdi,[rsp+0x10]
    0x24c72c1: call   1faaaf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRelicUponDeath>::~shared_ptr()@plt>
    0x24c72c6: lea    rdi,[rsp+0x8]
    0x24c72cb: call   1e2ecb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRelicUponDeath>::~Allocator()@plt>
    0x24c72d0: mov    rax,rbx
    0x24c72d3: add    rsp,0x20
    0x24c72d7: pop    rbx
    0x24c72d8: pop    r14
    0x24c72da: pop    r15
    0x24c72dc: ret
    0x24c72dd: mov    rbx,rax
    0x24c72e0: lea    rdi,[rsp+0x10]
    0x24c72e5: call   1faaaf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitRelicUponDeath>::~shared_ptr()@plt>
    0x24c72ea: jmp    24c72ef
    0x24c72ec: mov    rbx,rax
    0x24c72ef: lea    rdi,[rsp+0x8]
    0x24c72f4: call   1e2ecb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitRelicUponDeath>::~Allocator()@plt>
    0x24c72f9: mov    rdi,rbx
    0x24c72fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c7260";
}
// XP2 pending 0x24c7310
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitRelicUponDeath>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c7310: xor    eax,eax
    0x24c7312: cmp    QWORD PTR [rsi],0x0
    0x24c7316: sete   al
    0x24c7319: lea    eax,[rax+rax*4]
    0x24c731c: ret
    */
    throw "TODO: reconstruct 0x24c7310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>
// XP2 pending 0x24c7640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::EffectFactory() {
    /* XP2 assembly
    0x24c7640: push   r14
    0x24c7642: push   rbx
    0x24c7643: push   rax
    0x24c7644: mov    rbx,rdi
    0x24c7647: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c764c: mov    rax,QWORD PTR [rip+0x1659265]        # 3b208b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>+0xa0190>
    0x24c7653: add    rax,0x10
    0x24c7657: mov    QWORD PTR [rbx],rax
    0x24c765a: lea    rdi,[rip+0x94bea5]        # 2e13506 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a56>
    0x24c7661: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c7666: mov    DWORD PTR [rbx+0x8],eax
    0x24c7669: add    rsp,0x8
    0x24c766d: pop    rbx
    0x24c766e: pop    r14
    0x24c7670: ret
    0x24c7671: mov    r14,rax
    0x24c7674: mov    rdi,rbx
    0x24c7677: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c767c: mov    rdi,r14
    0x24c767f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c7640";
}
// XP2 pending 0x24c7760
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::~EffectFactory() {
    /* XP2 assembly
    0x24c7760: push   rbx
    0x24c7761: mov    rbx,rdi
    0x24c7764: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c7769: mov    rdi,rbx
    0x24c776c: pop    rbx
    0x24c776d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c7760";
}
// XP2 pending 0x24c7780
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::GetTypeId() const {
    /* XP2 assembly
    0x24c7780: mov    eax,DWORD PTR [rdi+0x8]
    0x24c7783: ret
    */
    throw "TODO: reconstruct 0x24c7780";
}
// XP2 pending 0x24c7790
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::GetTypeName() const {
    /* XP2 assembly
    0x24c7790: lea    rax,[rip+0x94bd6f]        # 2e13506 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a56>
    0x24c7797: ret
    */
    throw "TODO: reconstruct 0x24c7790";
}
// XP2 pending 0x24c77a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c77a0: ret
    */
    throw "TODO: reconstruct 0x24c77a0";
}
// XP2 pending 0x24c77b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c77b0: mov    al,0x1
    0x24c77b2: ret
    */
    throw "TODO: reconstruct 0x24c77b0";
}
// XP2 pending 0x24c77c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c77c0: push   r15
    0x24c77c2: push   r14
    0x24c77c4: push   rbx
    0x24c77c5: sub    rsp,0x20
    0x24c77c9: mov    r14,rdx
    0x24c77cc: mov    rbx,rdi
    0x24c77cf: lea    r15,[rsp+0x8]
    0x24c77d4: mov    rdi,r15
    0x24c77d7: call   1dfe800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeaMovement>::Allocator()@plt>
    0x24c77dc: lea    rdi,[rsp+0x10]
    0x24c77e1: mov    rsi,r15
    0x24c77e4: call   1f52920 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeaMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeaMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeaMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeaMovement> const&)@plt>
    0x24c77e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c77ee: test   rdi,rdi
    0x24c77f1: je     24c7816
    0x24c77f3: mov    rsi,r14
    0x24c77f6: call   1f0c210 <GameEffects::Effects::AdjustUnitSeaMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c77fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c7800: mov    QWORD PTR [rbx],rax
    0x24c7803: mov    rax,QWORD PTR [rsp+0x18]
    0x24c7808: mov    QWORD PTR [rbx+0x8],rax
    0x24c780c: xorps  xmm0,xmm0
    0x24c780f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c7814: jmp    24c781c
    0x24c7816: xorps  xmm0,xmm0
    0x24c7819: movups XMMWORD PTR [rbx],xmm0
    0x24c781c: lea    rdi,[rsp+0x10]
    0x24c7821: call   1f85820 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeaMovement>::~shared_ptr()@plt>
    0x24c7826: lea    rdi,[rsp+0x8]
    0x24c782b: call   1f7afe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeaMovement>::~Allocator()@plt>
    0x24c7830: mov    rax,rbx
    0x24c7833: add    rsp,0x20
    0x24c7837: pop    rbx
    0x24c7838: pop    r14
    0x24c783a: pop    r15
    0x24c783c: ret
    0x24c783d: mov    rbx,rax
    0x24c7840: lea    rdi,[rsp+0x10]
    0x24c7845: call   1f85820 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeaMovement>::~shared_ptr()@plt>
    0x24c784a: jmp    24c784f
    0x24c784c: mov    rbx,rax
    0x24c784f: lea    rdi,[rsp+0x8]
    0x24c7854: call   1f7afe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeaMovement>::~Allocator()@plt>
    0x24c7859: mov    rdi,rbx
    0x24c785c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c77c0";
}
// XP2 pending 0x24c7870
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeaMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c7870: xor    eax,eax
    0x24c7872: cmp    QWORD PTR [rsi],0x0
    0x24c7876: sete   al
    0x24c7879: lea    eax,[rax+rax*4]
    0x24c787c: ret
    */
    throw "TODO: reconstruct 0x24c7870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>
// XP2 pending 0x24c7ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::EffectFactory() {
    /* XP2 assembly
    0x24c7ba0: push   r14
    0x24c7ba2: push   rbx
    0x24c7ba3: push   rax
    0x24c7ba4: mov    rbx,rdi
    0x24c7ba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c7bac: mov    rax,QWORD PTR [rip+0x165774d]        # 3b1f300 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>+0x9eb18>
    0x24c7bb3: add    rax,0x10
    0x24c7bb7: mov    QWORD PTR [rbx],rax
    0x24c7bba: lea    rdi,[rip+0x9d1852]        # 2e99413 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ce3>
    0x24c7bc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c7bc6: mov    DWORD PTR [rbx+0x8],eax
    0x24c7bc9: add    rsp,0x8
    0x24c7bcd: pop    rbx
    0x24c7bce: pop    r14
    0x24c7bd0: ret
    0x24c7bd1: mov    r14,rax
    0x24c7bd4: mov    rdi,rbx
    0x24c7bd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c7bdc: mov    rdi,r14
    0x24c7bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c7ba0";
}
// XP2 pending 0x24c7cc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::~EffectFactory() {
    /* XP2 assembly
    0x24c7cc0: push   rbx
    0x24c7cc1: mov    rbx,rdi
    0x24c7cc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c7cc9: mov    rdi,rbx
    0x24c7ccc: pop    rbx
    0x24c7ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c7cc0";
}
// XP2 pending 0x24c7ce0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::GetTypeId() const {
    /* XP2 assembly
    0x24c7ce0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c7ce3: ret
    */
    throw "TODO: reconstruct 0x24c7ce0";
}
// XP2 pending 0x24c7cf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::GetTypeName() const {
    /* XP2 assembly
    0x24c7cf0: lea    rax,[rip+0x9d171c]        # 2e99413 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ce3>
    0x24c7cf7: ret
    */
    throw "TODO: reconstruct 0x24c7cf0";
}
// XP2 pending 0x24c7d00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c7d00: ret
    */
    throw "TODO: reconstruct 0x24c7d00";
}
// XP2 pending 0x24c7d10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c7d10: mov    al,0x1
    0x24c7d12: ret
    */
    throw "TODO: reconstruct 0x24c7d10";
}
// XP2 pending 0x24c7d20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c7d20: push   r15
    0x24c7d22: push   r14
    0x24c7d24: push   rbx
    0x24c7d25: sub    rsp,0x20
    0x24c7d29: mov    r14,rdx
    0x24c7d2c: mov    rbx,rdi
    0x24c7d2f: lea    r15,[rsp+0x8]
    0x24c7d34: mov    rdi,r15
    0x24c7d37: call   1ecb930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeHidden>::Allocator()@plt>
    0x24c7d3c: lea    rdi,[rsp+0x10]
    0x24c7d41: mov    rsi,r15
    0x24c7d44: call   1f53710 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeHidden> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeHidden>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeHidden>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeHidden> const&)@plt>
    0x24c7d49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c7d4e: test   rdi,rdi
    0x24c7d51: je     24c7d76
    0x24c7d53: mov    rsi,r14
    0x24c7d56: call   1e07e10 <GameEffects::Effects::AdjustUnitSeeHidden::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c7d5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c7d60: mov    QWORD PTR [rbx],rax
    0x24c7d63: mov    rax,QWORD PTR [rsp+0x18]
    0x24c7d68: mov    QWORD PTR [rbx+0x8],rax
    0x24c7d6c: xorps  xmm0,xmm0
    0x24c7d6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c7d74: jmp    24c7d7c
    0x24c7d76: xorps  xmm0,xmm0
    0x24c7d79: movups XMMWORD PTR [rbx],xmm0
    0x24c7d7c: lea    rdi,[rsp+0x10]
    0x24c7d81: call   1ef29b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeHidden>::~shared_ptr()@plt>
    0x24c7d86: lea    rdi,[rsp+0x8]
    0x24c7d8b: call   1ef2000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeHidden>::~Allocator()@plt>
    0x24c7d90: mov    rax,rbx
    0x24c7d93: add    rsp,0x20
    0x24c7d97: pop    rbx
    0x24c7d98: pop    r14
    0x24c7d9a: pop    r15
    0x24c7d9c: ret
    0x24c7d9d: mov    rbx,rax
    0x24c7da0: lea    rdi,[rsp+0x10]
    0x24c7da5: call   1ef29b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeHidden>::~shared_ptr()@plt>
    0x24c7daa: jmp    24c7daf
    0x24c7dac: mov    rbx,rax
    0x24c7daf: lea    rdi,[rsp+0x8]
    0x24c7db4: call   1ef2000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeHidden>::~Allocator()@plt>
    0x24c7db9: mov    rdi,rbx
    0x24c7dbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c7d20";
}
// XP2 pending 0x24c7dd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c7dd0: xor    eax,eax
    0x24c7dd2: cmp    QWORD PTR [rsi],0x0
    0x24c7dd6: sete   al
    0x24c7dd9: lea    eax,[rax+rax*4]
    0x24c7ddc: ret
    */
    throw "TODO: reconstruct 0x24c7dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>
// XP2 pending 0x24c8100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::EffectFactory() {
    /* XP2 assembly
    0x24c8100: push   r14
    0x24c8102: push   rbx
    0x24c8103: push   rax
    0x24c8104: mov    rbx,rdi
    0x24c8107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c810c: mov    rax,QWORD PTR [rip+0x16549cd]        # 3b1cae0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>+0x9c238>
    0x24c8113: add    rax,0x10
    0x24c8117: mov    QWORD PTR [rbx],rax
    0x24c811a: lea    rdi,[rip+0x94b214]        # 2e13335 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1885>
    0x24c8121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c8126: mov    DWORD PTR [rbx+0x8],eax
    0x24c8129: add    rsp,0x8
    0x24c812d: pop    rbx
    0x24c812e: pop    r14
    0x24c8130: ret
    0x24c8131: mov    r14,rax
    0x24c8134: mov    rdi,rbx
    0x24c8137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c813c: mov    rdi,r14
    0x24c813f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c8100";
}
// XP2 pending 0x24c8220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::~EffectFactory() {
    /* XP2 assembly
    0x24c8220: push   rbx
    0x24c8221: mov    rbx,rdi
    0x24c8224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c8229: mov    rdi,rbx
    0x24c822c: pop    rbx
    0x24c822d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c8220";
}
// XP2 pending 0x24c8240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::GetTypeId() const {
    /* XP2 assembly
    0x24c8240: mov    eax,DWORD PTR [rdi+0x8]
    0x24c8243: ret
    */
    throw "TODO: reconstruct 0x24c8240";
}
// XP2 pending 0x24c8250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::GetTypeName() const {
    /* XP2 assembly
    0x24c8250: lea    rax,[rip+0x94b0de]        # 2e13335 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1885>
    0x24c8257: ret
    */
    throw "TODO: reconstruct 0x24c8250";
}
// XP2 pending 0x24c8260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c8260: ret
    */
    throw "TODO: reconstruct 0x24c8260";
}
// XP2 pending 0x24c8270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c8270: mov    al,0x1
    0x24c8272: ret
    */
    throw "TODO: reconstruct 0x24c8270";
}
// XP2 pending 0x24c8280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c8280: push   r15
    0x24c8282: push   r14
    0x24c8284: push   rbx
    0x24c8285: sub    rsp,0x20
    0x24c8289: mov    r14,rdx
    0x24c828c: mov    rbx,rdi
    0x24c828f: lea    r15,[rsp+0x8]
    0x24c8294: mov    rdi,r15
    0x24c8297: call   1e3f650 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::Allocator()@plt>
    0x24c829c: lea    rdi,[rsp+0x10]
    0x24c82a1: mov    rsi,r15
    0x24c82a4: call   1e3b870 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughFeatures> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughFeatures>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughFeatures> const&)@plt>
    0x24c82a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c82ae: test   rdi,rdi
    0x24c82b1: je     24c82d6
    0x24c82b3: mov    rsi,r14
    0x24c82b6: call   1ebb870 <GameEffects::Effects::AdjustUnitSeeThroughFeatures::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c82bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24c82c0: mov    QWORD PTR [rbx],rax
    0x24c82c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c82c8: mov    QWORD PTR [rbx+0x8],rax
    0x24c82cc: xorps  xmm0,xmm0
    0x24c82cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c82d4: jmp    24c82dc
    0x24c82d6: xorps  xmm0,xmm0
    0x24c82d9: movups XMMWORD PTR [rbx],xmm0
    0x24c82dc: lea    rdi,[rsp+0x10]
    0x24c82e1: call   1e29ac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::~shared_ptr()@plt>
    0x24c82e6: lea    rdi,[rsp+0x8]
    0x24c82eb: call   1ef2610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::~Allocator()@plt>
    0x24c82f0: mov    rax,rbx
    0x24c82f3: add    rsp,0x20
    0x24c82f7: pop    rbx
    0x24c82f8: pop    r14
    0x24c82fa: pop    r15
    0x24c82fc: ret
    0x24c82fd: mov    rbx,rax
    0x24c8300: lea    rdi,[rsp+0x10]
    0x24c8305: call   1e29ac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::~shared_ptr()@plt>
    0x24c830a: jmp    24c830f
    0x24c830c: mov    rbx,rax
    0x24c830f: lea    rdi,[rsp+0x8]
    0x24c8314: call   1ef2610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::~Allocator()@plt>
    0x24c8319: mov    rdi,rbx
    0x24c831c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c8280";
}
// XP2 pending 0x24c8330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughFeatures>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c8330: xor    eax,eax
    0x24c8332: cmp    QWORD PTR [rsi],0x0
    0x24c8336: sete   al
    0x24c8339: lea    eax,[rax+rax*4]
    0x24c833c: ret
    */
    throw "TODO: reconstruct 0x24c8330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>
// XP2 pending 0x24c8660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::EffectFactory() {
    /* XP2 assembly
    0x24c8660: push   r14
    0x24c8662: push   rbx
    0x24c8663: push   rax
    0x24c8664: mov    rbx,rdi
    0x24c8667: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c866c: mov    rax,QWORD PTR [rip+0x1645585]        # 3b0dbf8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>+0x8d290>
    0x24c8673: add    rax,0x10
    0x24c8677: mov    QWORD PTR [rbx],rax
    0x24c867a: lea    rdi,[rip+0x9d0dc1]        # 2e99442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d12>
    0x24c8681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c8686: mov    DWORD PTR [rbx+0x8],eax
    0x24c8689: add    rsp,0x8
    0x24c868d: pop    rbx
    0x24c868e: pop    r14
    0x24c8690: ret
    0x24c8691: mov    r14,rax
    0x24c8694: mov    rdi,rbx
    0x24c8697: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c869c: mov    rdi,r14
    0x24c869f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c8660";
}
// XP2 pending 0x24c8780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::~EffectFactory() {
    /* XP2 assembly
    0x24c8780: push   rbx
    0x24c8781: mov    rbx,rdi
    0x24c8784: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c8789: mov    rdi,rbx
    0x24c878c: pop    rbx
    0x24c878d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c8780";
}
// XP2 pending 0x24c87a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::GetTypeId() const {
    /* XP2 assembly
    0x24c87a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c87a3: ret
    */
    throw "TODO: reconstruct 0x24c87a0";
}
// XP2 pending 0x24c87b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::GetTypeName() const {
    /* XP2 assembly
    0x24c87b0: lea    rax,[rip+0x9d0c8b]        # 2e99442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d12>
    0x24c87b7: ret
    */
    throw "TODO: reconstruct 0x24c87b0";
}
// XP2 pending 0x24c87c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c87c0: ret
    */
    throw "TODO: reconstruct 0x24c87c0";
}
// XP2 pending 0x24c87d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c87d0: mov    al,0x1
    0x24c87d2: ret
    */
    throw "TODO: reconstruct 0x24c87d0";
}
// XP2 pending 0x24c87e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c87e0: push   r15
    0x24c87e2: push   r14
    0x24c87e4: push   rbx
    0x24c87e5: sub    rsp,0x20
    0x24c87e9: mov    r14,rdx
    0x24c87ec: mov    rbx,rdi
    0x24c87ef: lea    r15,[rsp+0x8]
    0x24c87f4: mov    rdi,r15
    0x24c87f7: call   1f413e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::Allocator()@plt>
    0x24c87fc: lea    rdi,[rsp+0x10]
    0x24c8801: mov    rsi,r15
    0x24c8804: call   1f1a370 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughTerrain> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughTerrain>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughTerrain> const&)@plt>
    0x24c8809: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c880e: test   rdi,rdi
    0x24c8811: je     24c8836
    0x24c8813: mov    rsi,r14
    0x24c8816: call   1ebf200 <GameEffects::Effects::AdjustUnitSeeThroughTerrain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c881b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c8820: mov    QWORD PTR [rbx],rax
    0x24c8823: mov    rax,QWORD PTR [rsp+0x18]
    0x24c8828: mov    QWORD PTR [rbx+0x8],rax
    0x24c882c: xorps  xmm0,xmm0
    0x24c882f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c8834: jmp    24c883c
    0x24c8836: xorps  xmm0,xmm0
    0x24c8839: movups XMMWORD PTR [rbx],xmm0
    0x24c883c: lea    rdi,[rsp+0x10]
    0x24c8841: call   1e8c420 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::~shared_ptr()@plt>
    0x24c8846: lea    rdi,[rsp+0x8]
    0x24c884b: call   1ee79d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::~Allocator()@plt>
    0x24c8850: mov    rax,rbx
    0x24c8853: add    rsp,0x20
    0x24c8857: pop    rbx
    0x24c8858: pop    r14
    0x24c885a: pop    r15
    0x24c885c: ret
    0x24c885d: mov    rbx,rax
    0x24c8860: lea    rdi,[rsp+0x10]
    0x24c8865: call   1e8c420 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::~shared_ptr()@plt>
    0x24c886a: jmp    24c886f
    0x24c886c: mov    rbx,rax
    0x24c886f: lea    rdi,[rsp+0x8]
    0x24c8874: call   1ee79d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::~Allocator()@plt>
    0x24c8879: mov    rdi,rbx
    0x24c887c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c87e0";
}
// XP2 pending 0x24c8890
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeThroughTerrain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c8890: xor    eax,eax
    0x24c8892: cmp    QWORD PTR [rsi],0x0
    0x24c8896: sete   al
    0x24c8899: lea    eax,[rax+rax*4]
    0x24c889c: ret
    */
    throw "TODO: reconstruct 0x24c8890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>
// XP2 pending 0x24c8bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::EffectFactory() {
    /* XP2 assembly
    0x24c8bc0: push   r14
    0x24c8bc2: push   rbx
    0x24c8bc3: push   rax
    0x24c8bc4: mov    rbx,rdi
    0x24c8bc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c8bcc: mov    rax,QWORD PTR [rip+0x164aa7d]        # 3b13650 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>+0x92c28>
    0x24c8bd3: add    rax,0x10
    0x24c8bd7: mov    QWORD PTR [rbx],rax
    0x24c8bda: lea    rdi,[rip+0x94a945]        # 2e13526 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a76>
    0x24c8be1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c8be6: mov    DWORD PTR [rbx+0x8],eax
    0x24c8be9: add    rsp,0x8
    0x24c8bed: pop    rbx
    0x24c8bee: pop    r14
    0x24c8bf0: ret
    0x24c8bf1: mov    r14,rax
    0x24c8bf4: mov    rdi,rbx
    0x24c8bf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c8bfc: mov    rdi,r14
    0x24c8bff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c8bc0";
}
// XP2 pending 0x24c8ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::~EffectFactory() {
    /* XP2 assembly
    0x24c8ce0: push   rbx
    0x24c8ce1: mov    rbx,rdi
    0x24c8ce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c8ce9: mov    rdi,rbx
    0x24c8cec: pop    rbx
    0x24c8ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c8ce0";
}
// XP2 pending 0x24c8d00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::GetTypeId() const {
    /* XP2 assembly
    0x24c8d00: mov    eax,DWORD PTR [rdi+0x8]
    0x24c8d03: ret
    */
    throw "TODO: reconstruct 0x24c8d00";
}
// XP2 pending 0x24c8d10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::GetTypeName() const {
    /* XP2 assembly
    0x24c8d10: lea    rax,[rip+0x94a80f]        # 2e13526 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a76>
    0x24c8d17: ret
    */
    throw "TODO: reconstruct 0x24c8d10";
}
// XP2 pending 0x24c8d20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c8d20: ret
    */
    throw "TODO: reconstruct 0x24c8d20";
}
// XP2 pending 0x24c8d30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c8d30: mov    al,0x1
    0x24c8d32: ret
    */
    throw "TODO: reconstruct 0x24c8d30";
}
// XP2 pending 0x24c8d40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c8d40: push   r15
    0x24c8d42: push   r14
    0x24c8d44: push   rbx
    0x24c8d45: sub    rsp,0x20
    0x24c8d49: mov    r14,rdx
    0x24c8d4c: mov    rbx,rdi
    0x24c8d4f: lea    r15,[rsp+0x8]
    0x24c8d54: mov    rdi,r15
    0x24c8d57: call   1f01040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSight>::Allocator()@plt>
    0x24c8d5c: lea    rdi,[rsp+0x10]
    0x24c8d61: mov    rsi,r15
    0x24c8d64: call   1e16310 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSight> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSight>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSight>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSight> const&)@plt>
    0x24c8d69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c8d6e: test   rdi,rdi
    0x24c8d71: je     24c8d96
    0x24c8d73: mov    rsi,r14
    0x24c8d76: call   1f99d30 <GameEffects::Effects::AdjustUnitSight::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c8d7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c8d80: mov    QWORD PTR [rbx],rax
    0x24c8d83: mov    rax,QWORD PTR [rsp+0x18]
    0x24c8d88: mov    QWORD PTR [rbx+0x8],rax
    0x24c8d8c: xorps  xmm0,xmm0
    0x24c8d8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c8d94: jmp    24c8d9c
    0x24c8d96: xorps  xmm0,xmm0
    0x24c8d99: movups XMMWORD PTR [rbx],xmm0
    0x24c8d9c: lea    rdi,[rsp+0x10]
    0x24c8da1: call   1f5fa70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSight>::~shared_ptr()@plt>
    0x24c8da6: lea    rdi,[rsp+0x8]
    0x24c8dab: call   1f17240 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSight>::~Allocator()@plt>
    0x24c8db0: mov    rax,rbx
    0x24c8db3: add    rsp,0x20
    0x24c8db7: pop    rbx
    0x24c8db8: pop    r14
    0x24c8dba: pop    r15
    0x24c8dbc: ret
    0x24c8dbd: mov    rbx,rax
    0x24c8dc0: lea    rdi,[rsp+0x10]
    0x24c8dc5: call   1f5fa70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSight>::~shared_ptr()@plt>
    0x24c8dca: jmp    24c8dcf
    0x24c8dcc: mov    rbx,rax
    0x24c8dcf: lea    rdi,[rsp+0x8]
    0x24c8dd4: call   1f17240 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSight>::~Allocator()@plt>
    0x24c8dd9: mov    rdi,rbx
    0x24c8ddc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c8d40";
}
// XP2 pending 0x24c8df0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSight>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c8df0: xor    eax,eax
    0x24c8df2: cmp    QWORD PTR [rsi],0x0
    0x24c8df6: sete   al
    0x24c8df9: lea    eax,[rax+rax*4]
    0x24c8dfc: ret
    */
    throw "TODO: reconstruct 0x24c8df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>
// XP2 pending 0x24c9120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::EffectFactory() {
    /* XP2 assembly
    0x24c9120: push   r14
    0x24c9122: push   rbx
    0x24c9123: push   rax
    0x24c9124: mov    rbx,rdi
    0x24c9127: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c912c: mov    rax,QWORD PTR [rip+0x16495ed]        # 3b12720 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>+0x91c38>
    0x24c9133: add    rax,0x10
    0x24c9137: mov    QWORD PTR [rbx],rax
    0x24c913a: lea    rdi,[rip+0x9d0328]        # 2e99469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d39>
    0x24c9141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c9146: mov    DWORD PTR [rbx+0x8],eax
    0x24c9149: add    rsp,0x8
    0x24c914d: pop    rbx
    0x24c914e: pop    r14
    0x24c9150: ret
    0x24c9151: mov    r14,rax
    0x24c9154: mov    rdi,rbx
    0x24c9157: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c915c: mov    rdi,r14
    0x24c915f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c9120";
}
// XP2 pending 0x24c9240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::~EffectFactory() {
    /* XP2 assembly
    0x24c9240: push   rbx
    0x24c9241: mov    rbx,rdi
    0x24c9244: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c9249: mov    rdi,rbx
    0x24c924c: pop    rbx
    0x24c924d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c9240";
}
// XP2 pending 0x24c9260
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::GetTypeId() const {
    /* XP2 assembly
    0x24c9260: mov    eax,DWORD PTR [rdi+0x8]
    0x24c9263: ret
    */
    throw "TODO: reconstruct 0x24c9260";
}
// XP2 pending 0x24c9270
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::GetTypeName() const {
    /* XP2 assembly
    0x24c9270: lea    rax,[rip+0x9d01f2]        # 2e99469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d39>
    0x24c9277: ret
    */
    throw "TODO: reconstruct 0x24c9270";
}
// XP2 pending 0x24c9280
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c9280: ret
    */
    throw "TODO: reconstruct 0x24c9280";
}
// XP2 pending 0x24c9290
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c9290: mov    al,0x1
    0x24c9292: ret
    */
    throw "TODO: reconstruct 0x24c9290";
}
// XP2 pending 0x24c92a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c92a0: push   r15
    0x24c92a2: push   r14
    0x24c92a4: push   rbx
    0x24c92a5: sub    rsp,0x20
    0x24c92a9: mov    r14,rdx
    0x24c92ac: mov    rbx,rdi
    0x24c92af: lea    r15,[rsp+0x8]
    0x24c92b4: mov    rdi,r15
    0x24c92b7: call   1ed1e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSpreadCharges>::Allocator()@plt>
    0x24c92bc: lea    rdi,[rsp+0x10]
    0x24c92c1: mov    rsi,r15
    0x24c92c4: call   1e4b150 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSpreadCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSpreadCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSpreadCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSpreadCharges> const&)@plt>
    0x24c92c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c92ce: test   rdi,rdi
    0x24c92d1: je     24c92f6
    0x24c92d3: mov    rsi,r14
    0x24c92d6: call   1f14f60 <GameEffects::Effects::AdjustUnitSpreadCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c92db: mov    rax,QWORD PTR [rsp+0x10]
    0x24c92e0: mov    QWORD PTR [rbx],rax
    0x24c92e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c92e8: mov    QWORD PTR [rbx+0x8],rax
    0x24c92ec: xorps  xmm0,xmm0
    0x24c92ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c92f4: jmp    24c92fc
    0x24c92f6: xorps  xmm0,xmm0
    0x24c92f9: movups XMMWORD PTR [rbx],xmm0
    0x24c92fc: lea    rdi,[rsp+0x10]
    0x24c9301: call   1e28c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSpreadCharges>::~shared_ptr()@plt>
    0x24c9306: lea    rdi,[rsp+0x8]
    0x24c930b: call   1ed1bd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSpreadCharges>::~Allocator()@plt>
    0x24c9310: mov    rax,rbx
    0x24c9313: add    rsp,0x20
    0x24c9317: pop    rbx
    0x24c9318: pop    r14
    0x24c931a: pop    r15
    0x24c931c: ret
    0x24c931d: mov    rbx,rax
    0x24c9320: lea    rdi,[rsp+0x10]
    0x24c9325: call   1e28c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSpreadCharges>::~shared_ptr()@plt>
    0x24c932a: jmp    24c932f
    0x24c932c: mov    rbx,rax
    0x24c932f: lea    rdi,[rsp+0x8]
    0x24c9334: call   1ed1bd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSpreadCharges>::~Allocator()@plt>
    0x24c9339: mov    rdi,rbx
    0x24c933c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c92a0";
}
// XP2 pending 0x24c9350
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSpreadCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c9350: xor    eax,eax
    0x24c9352: cmp    QWORD PTR [rsi],0x0
    0x24c9356: sete   al
    0x24c9359: lea    eax,[rax+rax*4]
    0x24c935c: ret
    */
    throw "TODO: reconstruct 0x24c9350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>
// XP2 pending 0x2596430
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::EffectFactory() {
    /* XP2 assembly
    0x2596430: push   r14
    0x2596432: push   rbx
    0x2596433: push   rax
    0x2596434: mov    rbx,rdi
    0x2596437: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259643c: mov    rax,QWORD PTR [rip+0x158b4b5]        # 3b218f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>+0x8b550>
    0x2596443: add    rax,0x10
    0x2596447: mov    QWORD PTR [rbx],rax
    0x259644a: lea    rdi,[rip+0x908a72]        # 2e9eec3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9793>
    0x2596451: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2596456: mov    DWORD PTR [rbx+0x8],eax
    0x2596459: add    rsp,0x8
    0x259645d: pop    rbx
    0x259645e: pop    r14
    0x2596460: ret
    0x2596461: mov    r14,rax
    0x2596464: mov    rdi,rbx
    0x2596467: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259646c: mov    rdi,r14
    0x259646f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2596430";
}
// XP2 pending 0x2596550
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::~EffectFactory() {
    /* XP2 assembly
    0x2596550: push   rbx
    0x2596551: mov    rbx,rdi
    0x2596554: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2596559: mov    rdi,rbx
    0x259655c: pop    rbx
    0x259655d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2596550";
}
// XP2 pending 0x2596570
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::GetTypeId() const {
    /* XP2 assembly
    0x2596570: mov    eax,DWORD PTR [rdi+0x8]
    0x2596573: ret
    */
    throw "TODO: reconstruct 0x2596570";
}
// XP2 pending 0x2596580
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::GetTypeName() const {
    /* XP2 assembly
    0x2596580: lea    rax,[rip+0x90893c]        # 2e9eec3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9793>
    0x2596587: ret
    */
    throw "TODO: reconstruct 0x2596580";
}
// XP2 pending 0x2596590
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2596590: ret
    */
    throw "TODO: reconstruct 0x2596590";
}
// XP2 pending 0x25965a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25965a0: mov    al,0x1
    0x25965a2: ret
    */
    throw "TODO: reconstruct 0x25965a0";
}
// XP2 pending 0x25965b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25965b0: push   r15
    0x25965b2: push   r14
    0x25965b4: push   rbx
    0x25965b5: sub    rsp,0x20
    0x25965b9: mov    r14,rdx
    0x25965bc: mov    rbx,rdi
    0x25965bf: lea    r15,[rsp+0x8]
    0x25965c4: mov    rdi,r15
    0x25965c7: call   1ee20d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::Allocator()@plt>
    0x25965cc: lea    rdi,[rsp+0x10]
    0x25965d1: mov    rsi,r15
    0x25965d4: call   1eee060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity> const&)@plt>
    0x25965d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25965de: test   rdi,rdi
    0x25965e1: je     2596606
    0x25965e3: mov    rsi,r14
    0x25965e6: call   1e50710 <GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25965eb: mov    rax,QWORD PTR [rsp+0x10]
    0x25965f0: mov    QWORD PTR [rbx],rax
    0x25965f3: mov    rax,QWORD PTR [rsp+0x18]
    0x25965f8: mov    QWORD PTR [rbx+0x8],rax
    0x25965fc: xorps  xmm0,xmm0
    0x25965ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2596604: jmp    259660c
    0x2596606: xorps  xmm0,xmm0
    0x2596609: movups XMMWORD PTR [rbx],xmm0
    0x259660c: lea    rdi,[rsp+0x10]
    0x2596611: call   1e1d690 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::~shared_ptr()@plt>
    0x2596616: lea    rdi,[rsp+0x8]
    0x259661b: call   1f7fe70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::~Allocator()@plt>
    0x2596620: mov    rax,rbx
    0x2596623: add    rsp,0x20
    0x2596627: pop    rbx
    0x2596628: pop    r14
    0x259662a: pop    r15
    0x259662c: ret
    0x259662d: mov    rbx,rax
    0x2596630: lea    rdi,[rsp+0x10]
    0x2596635: call   1e1d690 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::~shared_ptr()@plt>
    0x259663a: jmp    259663f
    0x259663c: mov    rbx,rax
    0x259663f: lea    rdi,[rsp+0x8]
    0x2596644: call   1f7fe70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::~Allocator()@plt>
    0x2596649: mov    rdi,rbx
    0x259664c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25965b0";
}
// XP2 pending 0x2596660
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2596660: xor    eax,eax
    0x2596662: cmp    QWORD PTR [rsi],0x0
    0x2596666: sete   al
    0x2596669: lea    eax,[rax+rax*4]
    0x259666c: ret
    */
    throw "TODO: reconstruct 0x2596660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>
// XP2 pending 0x24c9680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::EffectFactory() {
    /* XP2 assembly
    0x24c9680: push   r14
    0x24c9682: push   rbx
    0x24c9683: push   rax
    0x24c9684: mov    rbx,rdi
    0x24c9687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c968c: mov    rax,QWORD PTR [rip+0x164e1f5]        # 3b17888 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>+0x96ce0>
    0x24c9693: add    rax,0x10
    0x24c9697: mov    QWORD PTR [rbx],rax
    0x24c969a: lea    rdi,[rip+0x949ce2]        # 2e13383 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18d3>
    0x24c96a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c96a6: mov    DWORD PTR [rbx+0x8],eax
    0x24c96a9: add    rsp,0x8
    0x24c96ad: pop    rbx
    0x24c96ae: pop    r14
    0x24c96b0: ret
    0x24c96b1: mov    r14,rax
    0x24c96b4: mov    rdi,rbx
    0x24c96b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c96bc: mov    rdi,r14
    0x24c96bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c9680";
}
// XP2 pending 0x24c97a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24c97a0: push   rbx
    0x24c97a1: mov    rbx,rdi
    0x24c97a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c97a9: mov    rdi,rbx
    0x24c97ac: pop    rbx
    0x24c97ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c97a0";
}
// XP2 pending 0x24c97c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24c97c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24c97c3: ret
    */
    throw "TODO: reconstruct 0x24c97c0";
}
// XP2 pending 0x24c97d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24c97d0: lea    rax,[rip+0x949bac]        # 2e13383 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18d3>
    0x24c97d7: ret
    */
    throw "TODO: reconstruct 0x24c97d0";
}
// XP2 pending 0x24c97e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c97e0: ret
    */
    throw "TODO: reconstruct 0x24c97e0";
}
// XP2 pending 0x24c97f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c97f0: mov    al,0x1
    0x24c97f2: ret
    */
    throw "TODO: reconstruct 0x24c97f0";
}
// XP2 pending 0x24c9800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c9800: push   r15
    0x24c9802: push   r14
    0x24c9804: push   rbx
    0x24c9805: sub    rsp,0x20
    0x24c9809: mov    r14,rdx
    0x24c980c: mov    rbx,rdi
    0x24c980f: lea    r15,[rsp+0x8]
    0x24c9814: mov    rdi,r15
    0x24c9817: call   1fb6f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::Allocator()@plt>
    0x24c981c: lea    rdi,[rsp+0x10]
    0x24c9821: mov    rsi,r15
    0x24c9824: call   1f19de0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier> const&)@plt>
    0x24c9829: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c982e: test   rdi,rdi
    0x24c9831: je     24c9856
    0x24c9833: mov    rsi,r14
    0x24c9836: call   1e04e20 <GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c983b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c9840: mov    QWORD PTR [rbx],rax
    0x24c9843: mov    rax,QWORD PTR [rsp+0x18]
    0x24c9848: mov    QWORD PTR [rbx+0x8],rax
    0x24c984c: xorps  xmm0,xmm0
    0x24c984f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c9854: jmp    24c985c
    0x24c9856: xorps  xmm0,xmm0
    0x24c9859: movups XMMWORD PTR [rbx],xmm0
    0x24c985c: lea    rdi,[rsp+0x10]
    0x24c9861: call   1f9bbd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::~shared_ptr()@plt>
    0x24c9866: lea    rdi,[rsp+0x8]
    0x24c986b: call   1ed7f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::~Allocator()@plt>
    0x24c9870: mov    rax,rbx
    0x24c9873: add    rsp,0x20
    0x24c9877: pop    rbx
    0x24c9878: pop    r14
    0x24c987a: pop    r15
    0x24c987c: ret
    0x24c987d: mov    rbx,rax
    0x24c9880: lea    rdi,[rsp+0x10]
    0x24c9885: call   1f9bbd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::~shared_ptr()@plt>
    0x24c988a: jmp    24c988f
    0x24c988c: mov    rbx,rax
    0x24c988f: lea    rdi,[rsp+0x8]
    0x24c9894: call   1ed7f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::~Allocator()@plt>
    0x24c9899: mov    rdi,rbx
    0x24c989c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c9800";
}
// XP2 pending 0x24c98b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c98b0: xor    eax,eax
    0x24c98b2: cmp    QWORD PTR [rsi],0x0
    0x24c98b6: sete   al
    0x24c98b9: lea    eax,[rax+rax*4]
    0x24c98bc: ret
    */
    throw "TODO: reconstruct 0x24c98b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>
// XP2 pending 0x24c9be0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::EffectFactory() {
    /* XP2 assembly
    0x24c9be0: push   r14
    0x24c9be2: push   rbx
    0x24c9be3: push   rax
    0x24c9be4: mov    rbx,rdi
    0x24c9be7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24c9bec: mov    rax,QWORD PTR [rip+0x1652d05]        # 3b1c8f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>+0x9bc90>
    0x24c9bf3: add    rax,0x10
    0x24c9bf7: mov    QWORD PTR [rbx],rax
    0x24c9bfa: lea    rdi,[rip+0x9cf88a]        # 2e9948b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d5b>
    0x24c9c01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24c9c06: mov    DWORD PTR [rbx+0x8],eax
    0x24c9c09: add    rsp,0x8
    0x24c9c0d: pop    rbx
    0x24c9c0e: pop    r14
    0x24c9c10: ret
    0x24c9c11: mov    r14,rax
    0x24c9c14: mov    rdi,rbx
    0x24c9c17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c9c1c: mov    rdi,r14
    0x24c9c1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c9be0";
}
// XP2 pending 0x24c9d00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24c9d00: push   rbx
    0x24c9d01: mov    rbx,rdi
    0x24c9d04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24c9d09: mov    rdi,rbx
    0x24c9d0c: pop    rbx
    0x24c9d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24c9d00";
}
// XP2 pending 0x24c9d20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24c9d20: mov    eax,DWORD PTR [rdi+0x8]
    0x24c9d23: ret
    */
    throw "TODO: reconstruct 0x24c9d20";
}
// XP2 pending 0x24c9d30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24c9d30: lea    rax,[rip+0x9cf754]        # 2e9948b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d5b>
    0x24c9d37: ret
    */
    throw "TODO: reconstruct 0x24c9d30";
}
// XP2 pending 0x24c9d40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24c9d40: ret
    */
    throw "TODO: reconstruct 0x24c9d40";
}
// XP2 pending 0x24c9d50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24c9d50: mov    al,0x1
    0x24c9d52: ret
    */
    throw "TODO: reconstruct 0x24c9d50";
}
// XP2 pending 0x24c9d60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24c9d60: push   r15
    0x24c9d62: push   r14
    0x24c9d64: push   rbx
    0x24c9d65: sub    rsp,0x20
    0x24c9d69: mov    r14,rdx
    0x24c9d6c: mov    rbx,rdi
    0x24c9d6f: lea    r15,[rsp+0x8]
    0x24c9d74: mov    rdi,r15
    0x24c9d77: call   1f8c690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSupportBonusModifier>::Allocator()@plt>
    0x24c9d7c: lea    rdi,[rsp+0x10]
    0x24c9d81: mov    rsi,r15
    0x24c9d84: call   1ed1de0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSupportBonusModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSupportBonusModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSupportBonusModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSupportBonusModifier> const&)@plt>
    0x24c9d89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24c9d8e: test   rdi,rdi
    0x24c9d91: je     24c9db6
    0x24c9d93: mov    rsi,r14
    0x24c9d96: call   1f14ca0 <GameEffects::Effects::AdjustUnitSupportBonusModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24c9d9b: mov    rax,QWORD PTR [rsp+0x10]
    0x24c9da0: mov    QWORD PTR [rbx],rax
    0x24c9da3: mov    rax,QWORD PTR [rsp+0x18]
    0x24c9da8: mov    QWORD PTR [rbx+0x8],rax
    0x24c9dac: xorps  xmm0,xmm0
    0x24c9daf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24c9db4: jmp    24c9dbc
    0x24c9db6: xorps  xmm0,xmm0
    0x24c9db9: movups XMMWORD PTR [rbx],xmm0
    0x24c9dbc: lea    rdi,[rsp+0x10]
    0x24c9dc1: call   1e72180 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSupportBonusModifier>::~shared_ptr()@plt>
    0x24c9dc6: lea    rdi,[rsp+0x8]
    0x24c9dcb: call   1faed20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSupportBonusModifier>::~Allocator()@plt>
    0x24c9dd0: mov    rax,rbx
    0x24c9dd3: add    rsp,0x20
    0x24c9dd7: pop    rbx
    0x24c9dd8: pop    r14
    0x24c9dda: pop    r15
    0x24c9ddc: ret
    0x24c9ddd: mov    rbx,rax
    0x24c9de0: lea    rdi,[rsp+0x10]
    0x24c9de5: call   1e72180 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitSupportBonusModifier>::~shared_ptr()@plt>
    0x24c9dea: jmp    24c9def
    0x24c9dec: mov    rbx,rax
    0x24c9def: lea    rdi,[rsp+0x8]
    0x24c9df4: call   1faed20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitSupportBonusModifier>::~Allocator()@plt>
    0x24c9df9: mov    rdi,rbx
    0x24c9dfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c9d60";
}
// XP2 pending 0x24c9e10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSupportBonusModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24c9e10: xor    eax,eax
    0x24c9e12: cmp    QWORD PTR [rsi],0x0
    0x24c9e16: sete   al
    0x24c9e19: lea    eax,[rax+rax*4]
    0x24c9e1c: ret
    */
    throw "TODO: reconstruct 0x24c9e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>
// XP2 pending 0x24ca140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::EffectFactory() {
    /* XP2 assembly
    0x24ca140: push   r14
    0x24ca142: push   rbx
    0x24ca143: push   rax
    0x24ca144: mov    rbx,rdi
    0x24ca147: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ca14c: mov    rax,QWORD PTR [rip+0x16509c5]        # 3b1ab18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>+0x99df0>
    0x24ca153: add    rax,0x10
    0x24ca157: mov    QWORD PTR [rbx],rax
    0x24ca15a: lea    rdi,[rip+0x94925c]        # 2e133bd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x190d>
    0x24ca161: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ca166: mov    DWORD PTR [rbx+0x8],eax
    0x24ca169: add    rsp,0x8
    0x24ca16d: pop    rbx
    0x24ca16e: pop    r14
    0x24ca170: ret
    0x24ca171: mov    r14,rax
    0x24ca174: mov    rdi,rbx
    0x24ca177: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ca17c: mov    rdi,r14
    0x24ca17f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ca140";
}
// XP2 pending 0x24ca260
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24ca260: push   rbx
    0x24ca261: mov    rbx,rdi
    0x24ca264: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ca269: mov    rdi,rbx
    0x24ca26c: pop    rbx
    0x24ca26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ca260";
}
// XP2 pending 0x24ca280
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24ca280: mov    eax,DWORD PTR [rdi+0x8]
    0x24ca283: ret
    */
    throw "TODO: reconstruct 0x24ca280";
}
// XP2 pending 0x24ca290
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24ca290: lea    rax,[rip+0x949126]        # 2e133bd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x190d>
    0x24ca297: ret
    */
    throw "TODO: reconstruct 0x24ca290";
}
// XP2 pending 0x24ca2a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ca2a0: ret
    */
    throw "TODO: reconstruct 0x24ca2a0";
}
// XP2 pending 0x24ca2b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ca2b0: mov    al,0x1
    0x24ca2b2: ret
    */
    throw "TODO: reconstruct 0x24ca2b0";
}
// XP2 pending 0x24ca2c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ca2c0: push   r15
    0x24ca2c2: push   r14
    0x24ca2c4: push   rbx
    0x24ca2c5: sub    rsp,0x20
    0x24ca2c9: mov    r14,rdx
    0x24ca2cc: mov    rbx,rdi
    0x24ca2cf: lea    r15,[rsp+0x8]
    0x24ca2d4: mov    rdi,r15
    0x24ca2d7: call   1e57580 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTagEraProduction>::Allocator()@plt>
    0x24ca2dc: lea    rdi,[rsp+0x10]
    0x24ca2e1: mov    rsi,r15
    0x24ca2e4: call   1e796e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTagEraProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTagEraProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTagEraProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTagEraProduction> const&)@plt>
    0x24ca2e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ca2ee: test   rdi,rdi
    0x24ca2f1: je     24ca316
    0x24ca2f3: mov    rsi,r14
    0x24ca2f6: call   1e16c70 <GameEffects::Effects::AdjustUnitTagEraProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ca2fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ca300: mov    QWORD PTR [rbx],rax
    0x24ca303: mov    rax,QWORD PTR [rsp+0x18]
    0x24ca308: mov    QWORD PTR [rbx+0x8],rax
    0x24ca30c: xorps  xmm0,xmm0
    0x24ca30f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ca314: jmp    24ca31c
    0x24ca316: xorps  xmm0,xmm0
    0x24ca319: movups XMMWORD PTR [rbx],xmm0
    0x24ca31c: lea    rdi,[rsp+0x10]
    0x24ca321: call   1f79450 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTagEraProduction>::~shared_ptr()@plt>
    0x24ca326: lea    rdi,[rsp+0x8]
    0x24ca32b: call   1e0c870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTagEraProduction>::~Allocator()@plt>
    0x24ca330: mov    rax,rbx
    0x24ca333: add    rsp,0x20
    0x24ca337: pop    rbx
    0x24ca338: pop    r14
    0x24ca33a: pop    r15
    0x24ca33c: ret
    0x24ca33d: mov    rbx,rax
    0x24ca340: lea    rdi,[rsp+0x10]
    0x24ca345: call   1f79450 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTagEraProduction>::~shared_ptr()@plt>
    0x24ca34a: jmp    24ca34f
    0x24ca34c: mov    rbx,rax
    0x24ca34f: lea    rdi,[rsp+0x8]
    0x24ca354: call   1e0c870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTagEraProduction>::~Allocator()@plt>
    0x24ca359: mov    rdi,rbx
    0x24ca35c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ca2c0";
}
// XP2 pending 0x24ca370
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTagEraProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ca370: xor    eax,eax
    0x24ca372: cmp    QWORD PTR [rsi],0x0
    0x24ca376: sete   al
    0x24ca379: lea    eax,[rax+rax*4]
    0x24ca37c: ret
    */
    throw "TODO: reconstruct 0x24ca370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>
// XP2 pending 0x24ca6d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::EffectFactory() {
    /* XP2 assembly
    0x24ca6d0: push   r14
    0x24ca6d2: push   rbx
    0x24ca6d3: push   rax
    0x24ca6d4: mov    rbx,rdi
    0x24ca6d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ca6dc: mov    rax,QWORD PTR [rip+0x164126d]        # 3b0b950 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>+0x8ab68>
    0x24ca6e3: add    rax,0x10
    0x24ca6e7: mov    QWORD PTR [rbx],rax
    0x24ca6ea: lea    rdi,[rip+0x9488d8]        # 2e12fc9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1519>
    0x24ca6f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ca6f6: mov    DWORD PTR [rbx+0x8],eax
    0x24ca6f9: add    rsp,0x8
    0x24ca6fd: pop    rbx
    0x24ca6fe: pop    r14
    0x24ca700: ret
    0x24ca701: mov    r14,rax
    0x24ca704: mov    rdi,rbx
    0x24ca707: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ca70c: mov    rdi,r14
    0x24ca70f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ca6d0";
}
// XP2 pending 0x24ca7f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::~EffectFactory() {
    /* XP2 assembly
    0x24ca7f0: push   rbx
    0x24ca7f1: mov    rbx,rdi
    0x24ca7f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ca7f9: mov    rdi,rbx
    0x24ca7fc: pop    rbx
    0x24ca7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ca7f0";
}
// XP2 pending 0x24ca810
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::GetTypeId() const {
    /* XP2 assembly
    0x24ca810: mov    eax,DWORD PTR [rdi+0x8]
    0x24ca813: ret
    */
    throw "TODO: reconstruct 0x24ca810";
}
// XP2 pending 0x24ca820
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::GetTypeName() const {
    /* XP2 assembly
    0x24ca820: lea    rax,[rip+0x9487a2]        # 2e12fc9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1519>
    0x24ca827: ret
    */
    throw "TODO: reconstruct 0x24ca820";
}
// XP2 pending 0x24ca830
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ca830: ret
    */
    throw "TODO: reconstruct 0x24ca830";
}
// XP2 pending 0x24ca840
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ca840: mov    al,0x1
    0x24ca842: ret
    */
    throw "TODO: reconstruct 0x24ca840";
}
// XP2 pending 0x24ca850
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ca850: push   r15
    0x24ca852: push   r14
    0x24ca854: push   rbx
    0x24ca855: sub    rsp,0x20
    0x24ca859: mov    r14,rdx
    0x24ca85c: mov    rbx,rdi
    0x24ca85f: lea    r15,[rsp+0x8]
    0x24ca864: mov    rdi,r15
    0x24ca867: call   1e91be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::Allocator()@plt>
    0x24ca86c: lea    rdi,[rsp+0x10]
    0x24ca871: mov    rsi,r15
    0x24ca874: call   1e026f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity> const&)@plt>
    0x24ca879: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ca87e: test   rdi,rdi
    0x24ca881: je     24ca8a6
    0x24ca883: mov    rsi,r14
    0x24ca886: call   1ee5c30 <GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ca88b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ca890: mov    QWORD PTR [rbx],rax
    0x24ca893: mov    rax,QWORD PTR [rsp+0x18]
    0x24ca898: mov    QWORD PTR [rbx+0x8],rax
    0x24ca89c: xorps  xmm0,xmm0
    0x24ca89f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ca8a4: jmp    24ca8ac
    0x24ca8a6: xorps  xmm0,xmm0
    0x24ca8a9: movups XMMWORD PTR [rbx],xmm0
    0x24ca8ac: lea    rdi,[rsp+0x10]
    0x24ca8b1: call   1f42800 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::~shared_ptr()@plt>
    0x24ca8b6: lea    rdi,[rsp+0x8]
    0x24ca8bb: call   1e3f190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::~Allocator()@plt>
    0x24ca8c0: mov    rax,rbx
    0x24ca8c3: add    rsp,0x20
    0x24ca8c7: pop    rbx
    0x24ca8c8: pop    r14
    0x24ca8ca: pop    r15
    0x24ca8cc: ret
    0x24ca8cd: mov    rbx,rax
    0x24ca8d0: lea    rdi,[rsp+0x10]
    0x24ca8d5: call   1f42800 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::~shared_ptr()@plt>
    0x24ca8da: jmp    24ca8df
    0x24ca8dc: mov    rbx,rax
    0x24ca8df: lea    rdi,[rsp+0x8]
    0x24ca8e4: call   1e3f190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::~Allocator()@plt>
    0x24ca8e9: mov    rdi,rbx
    0x24ca8ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ca850";
}
// XP2 pending 0x24ca900
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ca900: xor    eax,eax
    0x24ca902: cmp    QWORD PTR [rsi],0x0
    0x24ca906: sete   al
    0x24ca909: lea    eax,[rax+rax*4]
    0x24ca90c: ret
    */
    throw "TODO: reconstruct 0x24ca900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>
// XP2 pending 0x24cac30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::EffectFactory() {
    /* XP2 assembly
    0x24cac30: push   r14
    0x24cac32: push   rbx
    0x24cac33: push   rax
    0x24cac34: mov    rbx,rdi
    0x24cac37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cac3c: mov    rax,QWORD PTR [rip+0x16472cd]        # 3b11f10 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>+0x91068>
    0x24cac43: add    rax,0x10
    0x24cac47: mov    QWORD PTR [rbx],rax
    0x24cac4a: lea    rdi,[rip+0x9ce864]        # 2e994b5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d85>
    0x24cac51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cac56: mov    DWORD PTR [rbx+0x8],eax
    0x24cac59: add    rsp,0x8
    0x24cac5d: pop    rbx
    0x24cac5e: pop    r14
    0x24cac60: ret
    0x24cac61: mov    r14,rax
    0x24cac64: mov    rdi,rbx
    0x24cac67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cac6c: mov    rdi,r14
    0x24cac6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cac30";
}
// XP2 pending 0x24cad50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::~EffectFactory() {
    /* XP2 assembly
    0x24cad50: push   rbx
    0x24cad51: mov    rbx,rdi
    0x24cad54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cad59: mov    rdi,rbx
    0x24cad5c: pop    rbx
    0x24cad5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cad50";
}
// XP2 pending 0x24cad70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::GetTypeId() const {
    /* XP2 assembly
    0x24cad70: mov    eax,DWORD PTR [rdi+0x8]
    0x24cad73: ret
    */
    throw "TODO: reconstruct 0x24cad70";
}
// XP2 pending 0x24cad80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::GetTypeName() const {
    /* XP2 assembly
    0x24cad80: lea    rax,[rip+0x9ce72e]        # 2e994b5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d85>
    0x24cad87: ret
    */
    throw "TODO: reconstruct 0x24cad80";
}
// XP2 pending 0x24cad90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cad90: ret
    */
    throw "TODO: reconstruct 0x24cad90";
}
// XP2 pending 0x24cada0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cada0: mov    al,0x1
    0x24cada2: ret
    */
    throw "TODO: reconstruct 0x24cada0";
}
// XP2 pending 0x24cadb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cadb0: push   r15
    0x24cadb2: push   r14
    0x24cadb4: push   rbx
    0x24cadb5: sub    rsp,0x20
    0x24cadb9: mov    r14,rdx
    0x24cadbc: mov    rbx,rdi
    0x24cadbf: lea    r15,[rsp+0x8]
    0x24cadc4: mov    rdi,r15
    0x24cadc7: call   1e4a4d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::Allocator()@plt>
    0x24cadcc: lea    rdi,[rsp+0x10]
    0x24cadd1: mov    rsi,r15
    0x24cadd4: call   1f71b50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitUpgradeGoodyHut> const&)@plt>
    0x24cadd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cadde: test   rdi,rdi
    0x24cade1: je     24cae06
    0x24cade3: mov    rsi,r14
    0x24cade6: call   1fad070 <GameEffects::Effects::AdjustUnitUpgradeGoodyHut::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cadeb: mov    rax,QWORD PTR [rsp+0x10]
    0x24cadf0: mov    QWORD PTR [rbx],rax
    0x24cadf3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cadf8: mov    QWORD PTR [rbx+0x8],rax
    0x24cadfc: xorps  xmm0,xmm0
    0x24cadff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cae04: jmp    24cae0c
    0x24cae06: xorps  xmm0,xmm0
    0x24cae09: movups XMMWORD PTR [rbx],xmm0
    0x24cae0c: lea    rdi,[rsp+0x10]
    0x24cae11: call   1ea3e30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::~shared_ptr()@plt>
    0x24cae16: lea    rdi,[rsp+0x8]
    0x24cae1b: call   1e534f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::~Allocator()@plt>
    0x24cae20: mov    rax,rbx
    0x24cae23: add    rsp,0x20
    0x24cae27: pop    rbx
    0x24cae28: pop    r14
    0x24cae2a: pop    r15
    0x24cae2c: ret
    0x24cae2d: mov    rbx,rax
    0x24cae30: lea    rdi,[rsp+0x10]
    0x24cae35: call   1ea3e30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::~shared_ptr()@plt>
    0x24cae3a: jmp    24cae3f
    0x24cae3c: mov    rbx,rax
    0x24cae3f: lea    rdi,[rsp+0x8]
    0x24cae44: call   1e534f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::~Allocator()@plt>
    0x24cae49: mov    rdi,rbx
    0x24cae4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cadb0";
}
// XP2 pending 0x24cae60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitUpgradeGoodyHut>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cae60: xor    eax,eax
    0x24cae62: cmp    QWORD PTR [rsi],0x0
    0x24cae66: sete   al
    0x24cae69: lea    eax,[rax+rax*4]
    0x24cae6c: ret
    */
    throw "TODO: reconstruct 0x24cae60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>
// XP2 pending 0x25969c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::EffectFactory() {
    /* XP2 assembly
    0x25969c0: push   r14
    0x25969c2: push   rbx
    0x25969c3: push   rax
    0x25969c4: mov    rbx,rdi
    0x25969c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25969cc: mov    rax,QWORD PTR [rip+0x157266d]        # 3b09040 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>+0x72bd8>
    0x25969d3: add    rax,0x10
    0x25969d7: mov    QWORD PTR [rbx],rax
    0x25969da: lea    rdi,[rip+0x90852b]        # 2e9ef0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97dc>
    0x25969e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25969e6: mov    DWORD PTR [rbx+0x8],eax
    0x25969e9: add    rsp,0x8
    0x25969ed: pop    rbx
    0x25969ee: pop    r14
    0x25969f0: ret
    0x25969f1: mov    r14,rax
    0x25969f4: mov    rdi,rbx
    0x25969f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25969fc: mov    rdi,r14
    0x25969ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25969c0";
}
// XP2 pending 0x2596ae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::~EffectFactory() {
    /* XP2 assembly
    0x2596ae0: push   rbx
    0x2596ae1: mov    rbx,rdi
    0x2596ae4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2596ae9: mov    rdi,rbx
    0x2596aec: pop    rbx
    0x2596aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2596ae0";
}
// XP2 pending 0x2596b00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::GetTypeId() const {
    /* XP2 assembly
    0x2596b00: mov    eax,DWORD PTR [rdi+0x8]
    0x2596b03: ret
    */
    throw "TODO: reconstruct 0x2596b00";
}
// XP2 pending 0x2596b10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::GetTypeName() const {
    /* XP2 assembly
    0x2596b10: lea    rax,[rip+0x9083f5]        # 2e9ef0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x97dc>
    0x2596b17: ret
    */
    throw "TODO: reconstruct 0x2596b10";
}
// XP2 pending 0x2596b20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2596b20: mov    rdi,rsi
    0x2596b23: jmp    1f1e5f0 <GameEffects::Effects::AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2596b20";
}
// XP2 pending 0x2596b30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2596b30: mov    al,0x1
    0x2596b32: ret
    */
    throw "TODO: reconstruct 0x2596b30";
}
// XP2 pending 0x2596b40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2596b40: push   r15
    0x2596b42: push   r14
    0x2596b44: push   rbx
    0x2596b45: sub    rsp,0x20
    0x2596b49: mov    r14,rdx
    0x2596b4c: mov    r15,rdi
    0x2596b4f: lea    rbx,[rsp+0x8]
    0x2596b54: mov    rdi,rbx
    0x2596b57: call   1f700d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitValidTerrain>::Allocator()@plt>
    0x2596b5c: lea    rdi,[rsp+0x10]
    0x2596b61: mov    rsi,rbx
    0x2596b64: call   1f2b300 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitValidTerrain> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitValidTerrain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitValidTerrain>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitValidTerrain> const&)@plt>
    0x2596b69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2596b6e: test   rdi,rdi
    0x2596b71: je     2596b9a
    0x2596b73: mov    rsi,r14
    0x2596b76: call   1f835c0 <GameEffects::Effects::AdjustUnitValidTerrain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2596b7b: test   al,al
    0x2596b7d: je     2596b9a
    0x2596b7f: mov    rax,QWORD PTR [rsp+0x10]
    0x2596b84: mov    QWORD PTR [r15],rax
    0x2596b87: mov    rax,QWORD PTR [rsp+0x18]
    0x2596b8c: mov    QWORD PTR [r15+0x8],rax
    0x2596b90: xorps  xmm0,xmm0
    0x2596b93: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2596b98: jmp    2596ba1
    0x2596b9a: xorps  xmm0,xmm0
    0x2596b9d: movups XMMWORD PTR [r15],xmm0
    0x2596ba1: lea    rdi,[rsp+0x10]
    0x2596ba6: call   1e70410 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitValidTerrain>::~shared_ptr()@plt>
    0x2596bab: lea    rdi,[rsp+0x8]
    0x2596bb0: call   1e3a1f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitValidTerrain>::~Allocator()@plt>
    0x2596bb5: mov    rax,r15
    0x2596bb8: add    rsp,0x20
    0x2596bbc: pop    rbx
    0x2596bbd: pop    r14
    0x2596bbf: pop    r15
    0x2596bc1: ret
    0x2596bc2: mov    rbx,rax
    0x2596bc5: lea    rdi,[rsp+0x10]
    0x2596bca: call   1e70410 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitValidTerrain>::~shared_ptr()@plt>
    0x2596bcf: jmp    2596bd4
    0x2596bd1: mov    rbx,rax
    0x2596bd4: lea    rdi,[rsp+0x8]
    0x2596bd9: call   1e3a1f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitValidTerrain>::~Allocator()@plt>
    0x2596bde: mov    rdi,rbx
    0x2596be1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2596b40";
}
// XP2 pending 0x2596bf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2596bf0: xor    eax,eax
    0x2596bf2: cmp    QWORD PTR [rsi],0x0
    0x2596bf6: sete   al
    0x2596bf9: lea    eax,[rax+rax*4]
    0x2596bfc: ret
    */
    throw "TODO: reconstruct 0x2596bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>
// XP2 pending 0x24cb190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::EffectFactory() {
    /* XP2 assembly
    0x24cb190: push   r14
    0x24cb192: push   rbx
    0x24cb193: push   rax
    0x24cb194: mov    rbx,rdi
    0x24cb197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cb19c: mov    rax,QWORD PTR [rip+0x16432ed]        # 3b0e490 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>+0x8d528>
    0x24cb1a3: add    rax,0x10
    0x24cb1a7: mov    QWORD PTR [rbx],rax
    0x24cb1aa: lea    rdi,[rip+0x9ce329]        # 2e994da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3daa>
    0x24cb1b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cb1b6: mov    DWORD PTR [rbx+0x8],eax
    0x24cb1b9: add    rsp,0x8
    0x24cb1bd: pop    rbx
    0x24cb1be: pop    r14
    0x24cb1c0: ret
    0x24cb1c1: mov    r14,rax
    0x24cb1c4: mov    rdi,rbx
    0x24cb1c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cb1cc: mov    rdi,r14
    0x24cb1cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cb190";
}
// XP2 pending 0x24cb2b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::~EffectFactory() {
    /* XP2 assembly
    0x24cb2b0: push   rbx
    0x24cb2b1: mov    rbx,rdi
    0x24cb2b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cb2b9: mov    rdi,rbx
    0x24cb2bc: pop    rbx
    0x24cb2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cb2b0";
}
// XP2 pending 0x24cb2d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::GetTypeId() const {
    /* XP2 assembly
    0x24cb2d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24cb2d3: ret
    */
    throw "TODO: reconstruct 0x24cb2d0";
}
// XP2 pending 0x24cb2e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::GetTypeName() const {
    /* XP2 assembly
    0x24cb2e0: lea    rax,[rip+0x9ce1f3]        # 2e994da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3daa>
    0x24cb2e7: ret
    */
    throw "TODO: reconstruct 0x24cb2e0";
}
// XP2 pending 0x24cb2f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cb2f0: mov    rdi,rsi
    0x24cb2f3: jmp    1f34820 <GameEffects::Effects::AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24cb2f0";
}
// XP2 pending 0x24cb300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cb300: mov    al,0x1
    0x24cb302: ret
    */
    throw "TODO: reconstruct 0x24cb300";
}
// XP2 pending 0x24cb310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cb310: push   r15
    0x24cb312: push   r14
    0x24cb314: push   rbx
    0x24cb315: sub    rsp,0x20
    0x24cb319: mov    r14,rdx
    0x24cb31c: mov    rbx,rdi
    0x24cb31f: lea    r15,[rsp+0x8]
    0x24cb324: mov    rdi,r15
    0x24cb327: call   1ea4f80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWMDProtection>::Allocator()@plt>
    0x24cb32c: lea    rdi,[rsp+0x10]
    0x24cb331: mov    rsi,r15
    0x24cb334: call   1e63b10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWMDProtection> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWMDProtection>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWMDProtection>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWMDProtection> const&)@plt>
    0x24cb339: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cb33e: test   rdi,rdi
    0x24cb341: je     24cb366
    0x24cb343: mov    rsi,r14
    0x24cb346: call   1e486a0 <GameEffects::Effects::AdjustUnitWMDProtection::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cb34b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cb350: mov    QWORD PTR [rbx],rax
    0x24cb353: mov    rax,QWORD PTR [rsp+0x18]
    0x24cb358: mov    QWORD PTR [rbx+0x8],rax
    0x24cb35c: xorps  xmm0,xmm0
    0x24cb35f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cb364: jmp    24cb36c
    0x24cb366: xorps  xmm0,xmm0
    0x24cb369: movups XMMWORD PTR [rbx],xmm0
    0x24cb36c: lea    rdi,[rsp+0x10]
    0x24cb371: call   1e9c920 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWMDProtection>::~shared_ptr()@plt>
    0x24cb376: lea    rdi,[rsp+0x8]
    0x24cb37b: call   1f5b460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWMDProtection>::~Allocator()@plt>
    0x24cb380: mov    rax,rbx
    0x24cb383: add    rsp,0x20
    0x24cb387: pop    rbx
    0x24cb388: pop    r14
    0x24cb38a: pop    r15
    0x24cb38c: ret
    0x24cb38d: mov    rbx,rax
    0x24cb390: lea    rdi,[rsp+0x10]
    0x24cb395: call   1e9c920 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWMDProtection>::~shared_ptr()@plt>
    0x24cb39a: jmp    24cb39f
    0x24cb39c: mov    rbx,rax
    0x24cb39f: lea    rdi,[rsp+0x8]
    0x24cb3a4: call   1f5b460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWMDProtection>::~Allocator()@plt>
    0x24cb3a9: mov    rdi,rbx
    0x24cb3ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cb310";
}
// XP2 pending 0x24cb3c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cb3c0: xor    eax,eax
    0x24cb3c2: cmp    QWORD PTR [rsi],0x0
    0x24cb3c6: sete   al
    0x24cb3c9: lea    eax,[rax+rax*4]
    0x24cb3cc: ret
    */
    throw "TODO: reconstruct 0x24cb3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>
// XP2 pending 0x24cb6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::EffectFactory() {
    /* XP2 assembly
    0x24cb6f0: push   r14
    0x24cb6f2: push   rbx
    0x24cb6f3: push   rax
    0x24cb6f4: mov    rbx,rdi
    0x24cb6f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cb6fc: mov    rax,QWORD PTR [rip+0x16472c5]        # 3b129c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>+0x919a0>
    0x24cb703: add    rax,0x10
    0x24cb707: mov    QWORD PTR [rbx],rax
    0x24cb70a: lea    rdi,[rip+0x9cdee9]        # 2e995fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3eca>
    0x24cb711: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cb716: mov    DWORD PTR [rbx+0x8],eax
    0x24cb719: add    rsp,0x8
    0x24cb71d: pop    rbx
    0x24cb71e: pop    r14
    0x24cb720: ret
    0x24cb721: mov    r14,rax
    0x24cb724: mov    rdi,rbx
    0x24cb727: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cb72c: mov    rdi,r14
    0x24cb72f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cb6f0";
}
// XP2 pending 0x24cb810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::~EffectFactory() {
    /* XP2 assembly
    0x24cb810: push   rbx
    0x24cb811: mov    rbx,rdi
    0x24cb814: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cb819: mov    rdi,rbx
    0x24cb81c: pop    rbx
    0x24cb81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cb810";
}
// XP2 pending 0x24cb830
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::GetTypeId() const {
    /* XP2 assembly
    0x24cb830: mov    eax,DWORD PTR [rdi+0x8]
    0x24cb833: ret
    */
    throw "TODO: reconstruct 0x24cb830";
}
// XP2 pending 0x24cb840
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::GetTypeName() const {
    /* XP2 assembly
    0x24cb840: lea    rax,[rip+0x9cddb3]        # 2e995fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3eca>
    0x24cb847: ret
    */
    throw "TODO: reconstruct 0x24cb840";
}
// XP2 pending 0x24cb850
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cb850: mov    rdi,rsi
    0x24cb853: jmp    1fa97d0 <GameEffects::Effects::AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24cb850";
}
// XP2 pending 0x24cb860
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cb860: mov    al,0x1
    0x24cb862: ret
    */
    throw "TODO: reconstruct 0x24cb860";
}
// XP2 pending 0x24cb870
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cb870: push   r15
    0x24cb872: push   r14
    0x24cb874: push   rbx
    0x24cb875: sub    rsp,0x20
    0x24cb879: mov    r14,rdx
    0x24cb87c: mov    rbx,rdi
    0x24cb87f: lea    r15,[rsp+0x8]
    0x24cb884: mov    rdi,r15
    0x24cb887: call   1ef9f80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWaterProtection>::Allocator()@plt>
    0x24cb88c: lea    rdi,[rsp+0x10]
    0x24cb891: mov    rsi,r15
    0x24cb894: call   1e37280 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWaterProtection> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWaterProtection>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWaterProtection>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWaterProtection> const&)@plt>
    0x24cb899: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cb89e: test   rdi,rdi
    0x24cb8a1: je     24cb8c6
    0x24cb8a3: mov    rsi,r14
    0x24cb8a6: call   1e16c80 <GameEffects::Effects::AdjustUnitWaterProtection::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cb8ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24cb8b0: mov    QWORD PTR [rbx],rax
    0x24cb8b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cb8b8: mov    QWORD PTR [rbx+0x8],rax
    0x24cb8bc: xorps  xmm0,xmm0
    0x24cb8bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cb8c4: jmp    24cb8cc
    0x24cb8c6: xorps  xmm0,xmm0
    0x24cb8c9: movups XMMWORD PTR [rbx],xmm0
    0x24cb8cc: lea    rdi,[rsp+0x10]
    0x24cb8d1: call   1e5a2b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWaterProtection>::~shared_ptr()@plt>
    0x24cb8d6: lea    rdi,[rsp+0x8]
    0x24cb8db: call   1f18690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWaterProtection>::~Allocator()@plt>
    0x24cb8e0: mov    rax,rbx
    0x24cb8e3: add    rsp,0x20
    0x24cb8e7: pop    rbx
    0x24cb8e8: pop    r14
    0x24cb8ea: pop    r15
    0x24cb8ec: ret
    0x24cb8ed: mov    rbx,rax
    0x24cb8f0: lea    rdi,[rsp+0x10]
    0x24cb8f5: call   1e5a2b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitWaterProtection>::~shared_ptr()@plt>
    0x24cb8fa: jmp    24cb8ff
    0x24cb8fc: mov    rbx,rax
    0x24cb8ff: lea    rdi,[rsp+0x8]
    0x24cb904: call   1f18690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitWaterProtection>::~Allocator()@plt>
    0x24cb909: mov    rdi,rbx
    0x24cb90c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cb870";
}
// XP2 pending 0x24cb920
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cb920: xor    eax,eax
    0x24cb922: cmp    QWORD PTR [rsi],0x0
    0x24cb926: sete   al
    0x24cb929: lea    eax,[rax+rax*4]
    0x24cb92c: ret
    */
    throw "TODO: reconstruct 0x24cb920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>
// XP2 pending 0x2615470
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::EffectFactory() {
    /* XP2 assembly
    0x2615470: push   r14
    0x2615472: push   rbx
    0x2615473: push   rax
    0x2615474: mov    rbx,rdi
    0x2615477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261547c: mov    rax,QWORD PTR [rip+0x15035c5]        # 3b18a48 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>+0x74590>
    0x2615483: add    rax,0x10
    0x2615487: mov    QWORD PTR [rbx],rax
    0x261548a: lea    rdi,[rip+0x88ea14]        # 2ea3ea5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe775>
    0x2615491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2615496: mov    DWORD PTR [rbx+0x8],eax
    0x2615499: add    rsp,0x8
    0x261549d: pop    rbx
    0x261549e: pop    r14
    0x26154a0: ret
    0x26154a1: mov    r14,rax
    0x26154a4: mov    rdi,rbx
    0x26154a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26154ac: mov    rdi,r14
    0x26154af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2615470";
}
// XP2 pending 0x2615590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::~EffectFactory() {
    /* XP2 assembly
    0x2615590: push   rbx
    0x2615591: mov    rbx,rdi
    0x2615594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2615599: mov    rdi,rbx
    0x261559c: pop    rbx
    0x261559d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2615590";
}
// XP2 pending 0x26155b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::GetTypeId() const {
    /* XP2 assembly
    0x26155b0: mov    eax,DWORD PTR [rdi+0x8]
    0x26155b3: ret
    */
    throw "TODO: reconstruct 0x26155b0";
}
// XP2 pending 0x26155c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::GetTypeName() const {
    /* XP2 assembly
    0x26155c0: lea    rax,[rip+0x88e8de]        # 2ea3ea5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe775>
    0x26155c7: ret
    */
    throw "TODO: reconstruct 0x26155c0";
}
// XP2 pending 0x26155d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26155d0: ret
    */
    throw "TODO: reconstruct 0x26155d0";
}
// XP2 pending 0x26155e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26155e0: mov    al,0x1
    0x26155e2: ret
    */
    throw "TODO: reconstruct 0x26155e0";
}
// XP2 pending 0x26155f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26155f0: push   r15
    0x26155f2: push   r14
    0x26155f4: push   rbx
    0x26155f5: sub    rsp,0x20
    0x26155f9: mov    r14,rdx
    0x26155fc: mov    rbx,rdi
    0x26155ff: lea    r15,[rsp+0x8]
    0x2615604: mov    rdi,r15
    0x2615607: call   1ea4570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::Allocator()@plt>
    0x261560c: lea    rdi,[rsp+0x10]
    0x2615611: mov    rsi,r15
    0x2615614: call   1ee16d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType> const&)@plt>
    0x2615619: mov    rdi,QWORD PTR [rsp+0x10]
    0x261561e: test   rdi,rdi
    0x2615621: je     2615646
    0x2615623: mov    rsi,r14
    0x2615626: call   1f16b90 <GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261562b: mov    rax,QWORD PTR [rsp+0x10]
    0x2615630: mov    QWORD PTR [rbx],rax
    0x2615633: mov    rax,QWORD PTR [rsp+0x18]
    0x2615638: mov    QWORD PTR [rbx+0x8],rax
    0x261563c: xorps  xmm0,xmm0
    0x261563f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2615644: jmp    261564c
    0x2615646: xorps  xmm0,xmm0
    0x2615649: movups XMMWORD PTR [rbx],xmm0
    0x261564c: lea    rdi,[rsp+0x10]
    0x2615651: call   1eda060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::~shared_ptr()@plt>
    0x2615656: lea    rdi,[rsp+0x8]
    0x261565b: call   1f44260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::~Allocator()@plt>
    0x2615660: mov    rax,rbx
    0x2615663: add    rsp,0x20
    0x2615667: pop    rbx
    0x2615668: pop    r14
    0x261566a: pop    r15
    0x261566c: ret
    0x261566d: mov    rbx,rax
    0x2615670: lea    rdi,[rsp+0x10]
    0x2615675: call   1eda060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::~shared_ptr()@plt>
    0x261567a: jmp    261567f
    0x261567c: mov    rbx,rax
    0x261567f: lea    rdi,[rsp+0x8]
    0x2615684: call   1f44260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::~Allocator()@plt>
    0x2615689: mov    rdi,rbx
    0x261568c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26155f0";
}
// XP2 pending 0x26156a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26156a0: xor    eax,eax
    0x26156a2: cmp    QWORD PTR [rsi],0x0
    0x26156a6: sete   al
    0x26156a9: lea    eax,[rax+rax*4]
    0x26156ac: ret
    */
    throw "TODO: reconstruct 0x26156a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>
// XP2 pending 0x24cbc50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::EffectFactory() {
    /* XP2 assembly
    0x24cbc50: push   r14
    0x24cbc52: push   rbx
    0x24cbc53: push   rax
    0x24cbc54: mov    rbx,rdi
    0x24cbc57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cbc5c: mov    rax,QWORD PTR [rip+0x163ba65]        # 3b076c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>+0x865e0>
    0x24cbc63: add    rax,0x10
    0x24cbc67: mov    QWORD PTR [rbx],rax
    0x24cbc6a: lea    rdi,[rip+0x9478ed]        # 2e1355e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1aae>
    0x24cbc71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cbc76: mov    DWORD PTR [rbx+0x8],eax
    0x24cbc79: add    rsp,0x8
    0x24cbc7d: pop    rbx
    0x24cbc7e: pop    r14
    0x24cbc80: ret
    0x24cbc81: mov    r14,rax
    0x24cbc84: mov    rdi,rbx
    0x24cbc87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cbc8c: mov    rdi,r14
    0x24cbc8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cbc50";
}
// XP2 pending 0x24cbd70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x24cbd70: push   rbx
    0x24cbd71: mov    rbx,rdi
    0x24cbd74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cbd79: mov    rdi,rbx
    0x24cbd7c: pop    rbx
    0x24cbd7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cbd70";
}
// XP2 pending 0x24cbd90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x24cbd90: mov    eax,DWORD PTR [rdi+0x8]
    0x24cbd93: ret
    */
    throw "TODO: reconstruct 0x24cbd90";
}
// XP2 pending 0x24cbda0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x24cbda0: lea    rax,[rip+0x9477b7]        # 2e1355e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1aae>
    0x24cbda7: ret
    */
    throw "TODO: reconstruct 0x24cbda0";
}
// XP2 pending 0x24cbdb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cbdb0: ret
    */
    throw "TODO: reconstruct 0x24cbdb0";
}
// XP2 pending 0x24cbdc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cbdc0: mov    al,0x1
    0x24cbdc2: ret
    */
    throw "TODO: reconstruct 0x24cbdc0";
}
// XP2 pending 0x24cbdd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cbdd0: push   r15
    0x24cbdd2: push   r14
    0x24cbdd4: push   rbx
    0x24cbdd5: sub    rsp,0x20
    0x24cbdd9: mov    r14,rdx
    0x24cbddc: mov    rbx,rdi
    0x24cbddf: lea    r15,[rsp+0x8]
    0x24cbde4: mov    rdi,r15
    0x24cbde7: call   1efafb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesDistricts>::Allocator()@plt>
    0x24cbdec: lea    rdi,[rsp+0x10]
    0x24cbdf1: mov    rsi,r15
    0x24cbdf4: call   1f14e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesDistricts> std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesDistricts> const&)@plt>
    0x24cbdf9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cbdfe: test   rdi,rdi
    0x24cbe01: je     24cbe26
    0x24cbe03: mov    rsi,r14
    0x24cbe06: call   1e12480 <GameEffects::Effects::AdjustValidFeaturesDistricts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cbe0b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cbe10: mov    QWORD PTR [rbx],rax
    0x24cbe13: mov    rax,QWORD PTR [rsp+0x18]
    0x24cbe18: mov    QWORD PTR [rbx+0x8],rax
    0x24cbe1c: xorps  xmm0,xmm0
    0x24cbe1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cbe24: jmp    24cbe2c
    0x24cbe26: xorps  xmm0,xmm0
    0x24cbe29: movups XMMWORD PTR [rbx],xmm0
    0x24cbe2c: lea    rdi,[rsp+0x10]
    0x24cbe31: call   1e805b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesDistricts>::~shared_ptr()@plt>
    0x24cbe36: lea    rdi,[rsp+0x8]
    0x24cbe3b: call   1f550e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesDistricts>::~Allocator()@plt>
    0x24cbe40: mov    rax,rbx
    0x24cbe43: add    rsp,0x20
    0x24cbe47: pop    rbx
    0x24cbe48: pop    r14
    0x24cbe4a: pop    r15
    0x24cbe4c: ret
    0x24cbe4d: mov    rbx,rax
    0x24cbe50: lea    rdi,[rsp+0x10]
    0x24cbe55: call   1e805b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesDistricts>::~shared_ptr()@plt>
    0x24cbe5a: jmp    24cbe5f
    0x24cbe5c: mov    rbx,rax
    0x24cbe5f: lea    rdi,[rsp+0x8]
    0x24cbe64: call   1f550e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesDistricts>::~Allocator()@plt>
    0x24cbe69: mov    rdi,rbx
    0x24cbe6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cbdd0";
}
// XP2 pending 0x24cbe80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cbe80: xor    eax,eax
    0x24cbe82: cmp    QWORD PTR [rsi],0x0
    0x24cbe86: sete   al
    0x24cbe89: lea    eax,[rax+rax*4]
    0x24cbe8c: ret
    */
    throw "TODO: reconstruct 0x24cbe80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>
// XP2 pending 0x24cc1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::EffectFactory() {
    /* XP2 assembly
    0x24cc1b0: push   r14
    0x24cc1b2: push   rbx
    0x24cc1b3: push   rax
    0x24cc1b4: mov    rbx,rdi
    0x24cc1b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cc1bc: mov    rax,QWORD PTR [rip+0x163f215]        # 3b0b3d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>+0x8a230>
    0x24cc1c3: add    rax,0x10
    0x24cc1c7: mov    QWORD PTR [rbx],rax
    0x24cc1ca: lea    rdi,[rip+0x9473b4]        # 2e13585 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ad5>
    0x24cc1d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cc1d6: mov    DWORD PTR [rbx+0x8],eax
    0x24cc1d9: add    rsp,0x8
    0x24cc1dd: pop    rbx
    0x24cc1de: pop    r14
    0x24cc1e0: ret
    0x24cc1e1: mov    r14,rax
    0x24cc1e4: mov    rdi,rbx
    0x24cc1e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cc1ec: mov    rdi,r14
    0x24cc1ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cc1b0";
}
// XP2 pending 0x24cc2d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::~EffectFactory() {
    /* XP2 assembly
    0x24cc2d0: push   rbx
    0x24cc2d1: mov    rbx,rdi
    0x24cc2d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cc2d9: mov    rdi,rbx
    0x24cc2dc: pop    rbx
    0x24cc2dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cc2d0";
}
// XP2 pending 0x24cc2f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::GetTypeId() const {
    /* XP2 assembly
    0x24cc2f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24cc2f3: ret
    */
    throw "TODO: reconstruct 0x24cc2f0";
}
// XP2 pending 0x24cc300
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::GetTypeName() const {
    /* XP2 assembly
    0x24cc300: lea    rax,[rip+0x94727e]        # 2e13585 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ad5>
    0x24cc307: ret
    */
    throw "TODO: reconstruct 0x24cc300";
}
// XP2 pending 0x24cc310
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cc310: ret
    */
    throw "TODO: reconstruct 0x24cc310";
}
// XP2 pending 0x24cc320
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cc320: mov    al,0x1
    0x24cc322: ret
    */
    throw "TODO: reconstruct 0x24cc320";
}
// XP2 pending 0x24cc330
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cc330: push   r15
    0x24cc332: push   r14
    0x24cc334: push   rbx
    0x24cc335: sub    rsp,0x20
    0x24cc339: mov    r14,rdx
    0x24cc33c: mov    rbx,rdi
    0x24cc33f: lea    r15,[rsp+0x8]
    0x24cc344: mov    rdi,r15
    0x24cc347: call   1e3eac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesWonders>::Allocator()@plt>
    0x24cc34c: lea    rdi,[rsp+0x10]
    0x24cc351: mov    rsi,r15
    0x24cc354: call   1ea3ff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesWonders> std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesWonders>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesWonders>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesWonders> const&)@plt>
    0x24cc359: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cc35e: test   rdi,rdi
    0x24cc361: je     24cc386
    0x24cc363: mov    rsi,r14
    0x24cc366: call   1f68fc0 <GameEffects::Effects::AdjustValidFeaturesWonders::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cc36b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cc370: mov    QWORD PTR [rbx],rax
    0x24cc373: mov    rax,QWORD PTR [rsp+0x18]
    0x24cc378: mov    QWORD PTR [rbx+0x8],rax
    0x24cc37c: xorps  xmm0,xmm0
    0x24cc37f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cc384: jmp    24cc38c
    0x24cc386: xorps  xmm0,xmm0
    0x24cc389: movups XMMWORD PTR [rbx],xmm0
    0x24cc38c: lea    rdi,[rsp+0x10]
    0x24cc391: call   1f962a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesWonders>::~shared_ptr()@plt>
    0x24cc396: lea    rdi,[rsp+0x8]
    0x24cc39b: call   1ec1bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesWonders>::~Allocator()@plt>
    0x24cc3a0: mov    rax,rbx
    0x24cc3a3: add    rsp,0x20
    0x24cc3a7: pop    rbx
    0x24cc3a8: pop    r14
    0x24cc3aa: pop    r15
    0x24cc3ac: ret
    0x24cc3ad: mov    rbx,rax
    0x24cc3b0: lea    rdi,[rsp+0x10]
    0x24cc3b5: call   1f962a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustValidFeaturesWonders>::~shared_ptr()@plt>
    0x24cc3ba: jmp    24cc3bf
    0x24cc3bc: mov    rbx,rax
    0x24cc3bf: lea    rdi,[rsp+0x8]
    0x24cc3c4: call   1ec1bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustValidFeaturesWonders>::~Allocator()@plt>
    0x24cc3c9: mov    rdi,rbx
    0x24cc3cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cc330";
}
// XP2 pending 0x24cc3e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cc3e0: xor    eax,eax
    0x24cc3e2: cmp    QWORD PTR [rsi],0x0
    0x24cc3e6: sete   al
    0x24cc3e9: lea    eax,[rax+rax*4]
    0x24cc3ec: ret
    */
    throw "TODO: reconstruct 0x24cc3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>
// XP2 pending 0x2596f20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::EffectFactory() {
    /* XP2 assembly
    0x2596f20: push   r14
    0x2596f22: push   rbx
    0x2596f23: push   rax
    0x2596f24: mov    rbx,rdi
    0x2596f27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2596f2c: mov    rax,QWORD PTR [rip+0x1587f65]        # 3b1ee98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>+0x88970>
    0x2596f33: add    rax,0x10
    0x2596f37: mov    QWORD PTR [rbx],rax
    0x2596f3a: lea    rdi,[rip+0x908067]        # 2e9efa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9878>
    0x2596f41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2596f46: mov    DWORD PTR [rbx+0x8],eax
    0x2596f49: add    rsp,0x8
    0x2596f4d: pop    rbx
    0x2596f4e: pop    r14
    0x2596f50: ret
    0x2596f51: mov    r14,rax
    0x2596f54: mov    rdi,rbx
    0x2596f57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2596f5c: mov    rdi,r14
    0x2596f5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2596f20";
}
// XP2 pending 0x2597040
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2597040: push   rbx
    0x2597041: mov    rbx,rdi
    0x2597044: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2597049: mov    rdi,rbx
    0x259704c: pop    rbx
    0x259704d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2597040";
}
// XP2 pending 0x2597060
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2597060: mov    eax,DWORD PTR [rdi+0x8]
    0x2597063: ret
    */
    throw "TODO: reconstruct 0x2597060";
}
// XP2 pending 0x2597070
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2597070: lea    rax,[rip+0x907f31]        # 2e9efa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9878>
    0x2597077: ret
    */
    throw "TODO: reconstruct 0x2597070";
}
// XP2 pending 0x2597080
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2597080: ret
    */
    throw "TODO: reconstruct 0x2597080";
}
// XP2 pending 0x2597090
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2597090: mov    al,0x1
    0x2597092: ret
    */
    throw "TODO: reconstruct 0x2597090";
}
// XP2 pending 0x25970a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25970a0: push   r15
    0x25970a2: push   r14
    0x25970a4: push   rbx
    0x25970a5: sub    rsp,0x20
    0x25970a9: mov    r14,rdx
    0x25970ac: mov    rbx,rdi
    0x25970af: lea    r15,[rsp+0x8]
    0x25970b4: mov    rdi,r15
    0x25970b7: call   1eb83b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWMDMaintenanceModifier>::Allocator()@plt>
    0x25970bc: lea    rdi,[rsp+0x10]
    0x25970c1: mov    rsi,r15
    0x25970c4: call   1ee9290 <std::__1::shared_ptr<GameEffects::Effects::AdjustWMDMaintenanceModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustWMDMaintenanceModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWMDMaintenanceModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWMDMaintenanceModifier> const&)@plt>
    0x25970c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25970ce: test   rdi,rdi
    0x25970d1: je     25970f6
    0x25970d3: mov    rsi,r14
    0x25970d6: call   1ecc040 <GameEffects::Effects::AdjustWMDMaintenanceModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25970db: mov    rax,QWORD PTR [rsp+0x10]
    0x25970e0: mov    QWORD PTR [rbx],rax
    0x25970e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25970e8: mov    QWORD PTR [rbx+0x8],rax
    0x25970ec: xorps  xmm0,xmm0
    0x25970ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25970f4: jmp    25970fc
    0x25970f6: xorps  xmm0,xmm0
    0x25970f9: movups XMMWORD PTR [rbx],xmm0
    0x25970fc: lea    rdi,[rsp+0x10]
    0x2597101: call   1ee9160 <std::__1::shared_ptr<GameEffects::Effects::AdjustWMDMaintenanceModifier>::~shared_ptr()@plt>
    0x2597106: lea    rdi,[rsp+0x8]
    0x259710b: call   1f03260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWMDMaintenanceModifier>::~Allocator()@plt>
    0x2597110: mov    rax,rbx
    0x2597113: add    rsp,0x20
    0x2597117: pop    rbx
    0x2597118: pop    r14
    0x259711a: pop    r15
    0x259711c: ret
    0x259711d: mov    rbx,rax
    0x2597120: lea    rdi,[rsp+0x10]
    0x2597125: call   1ee9160 <std::__1::shared_ptr<GameEffects::Effects::AdjustWMDMaintenanceModifier>::~shared_ptr()@plt>
    0x259712a: jmp    259712f
    0x259712c: mov    rbx,rax
    0x259712f: lea    rdi,[rsp+0x8]
    0x2597134: call   1f03260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWMDMaintenanceModifier>::~Allocator()@plt>
    0x2597139: mov    rdi,rbx
    0x259713c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25970a0";
}
// XP2 pending 0x2597150
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2597150: xor    eax,eax
    0x2597152: cmp    QWORD PTR [rsi],0x0
    0x2597156: sete   al
    0x2597159: lea    eax,[rax+rax*4]
    0x259715c: ret
    */
    throw "TODO: reconstruct 0x2597150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>
// XP2 pending 0x24cc710
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::EffectFactory() {
    /* XP2 assembly
    0x24cc710: push   r14
    0x24cc712: push   rbx
    0x24cc713: push   rax
    0x24cc714: mov    rbx,rdi
    0x24cc717: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cc71c: mov    rax,QWORD PTR [rip+0x164b47d]        # 3b17ba0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>+0x96938>
    0x24cc723: add    rax,0x10
    0x24cc727: mov    QWORD PTR [rbx],rax
    0x24cc72a: lea    rdi,[rip+0x946e79]        # 2e135aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1afa>
    0x24cc731: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cc736: mov    DWORD PTR [rbx+0x8],eax
    0x24cc739: add    rsp,0x8
    0x24cc73d: pop    rbx
    0x24cc73e: pop    r14
    0x24cc740: ret
    0x24cc741: mov    r14,rax
    0x24cc744: mov    rdi,rbx
    0x24cc747: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cc74c: mov    rdi,r14
    0x24cc74f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cc710";
}
// XP2 pending 0x24cc830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::~EffectFactory() {
    /* XP2 assembly
    0x24cc830: push   rbx
    0x24cc831: mov    rbx,rdi
    0x24cc834: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cc839: mov    rdi,rbx
    0x24cc83c: pop    rbx
    0x24cc83d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cc830";
}
// XP2 pending 0x24cc850
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::GetTypeId() const {
    /* XP2 assembly
    0x24cc850: mov    eax,DWORD PTR [rdi+0x8]
    0x24cc853: ret
    */
    throw "TODO: reconstruct 0x24cc850";
}
// XP2 pending 0x24cc860
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::GetTypeName() const {
    /* XP2 assembly
    0x24cc860: lea    rax,[rip+0x946d43]        # 2e135aa <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1afa>
    0x24cc867: ret
    */
    throw "TODO: reconstruct 0x24cc860";
}
// XP2 pending 0x24cc870
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cc870: ret
    */
    throw "TODO: reconstruct 0x24cc870";
}
// XP2 pending 0x24cc880
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cc880: mov    al,0x1
    0x24cc882: ret
    */
    throw "TODO: reconstruct 0x24cc880";
}
// XP2 pending 0x24cc890
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cc890: push   r15
    0x24cc892: push   r14
    0x24cc894: push   rbx
    0x24cc895: sub    rsp,0x20
    0x24cc899: mov    r14,rdx
    0x24cc89c: mov    rbx,rdi
    0x24cc89f: lea    r15,[rsp+0x8]
    0x24cc8a4: mov    rdi,r15
    0x24cc8a7: call   1e94be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWarWeariness>::Allocator()@plt>
    0x24cc8ac: lea    rdi,[rsp+0x10]
    0x24cc8b1: mov    rsi,r15
    0x24cc8b4: call   1f47a00 <std::__1::shared_ptr<GameEffects::Effects::AdjustWarWeariness> std::__1::shared_ptr<GameEffects::Effects::AdjustWarWeariness>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWarWeariness>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWarWeariness> const&)@plt>
    0x24cc8b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cc8be: test   rdi,rdi
    0x24cc8c1: je     24cc8e6
    0x24cc8c3: mov    rsi,r14
    0x24cc8c6: call   1f70ab0 <GameEffects::Effects::AdjustWarWeariness::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cc8cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24cc8d0: mov    QWORD PTR [rbx],rax
    0x24cc8d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cc8d8: mov    QWORD PTR [rbx+0x8],rax
    0x24cc8dc: xorps  xmm0,xmm0
    0x24cc8df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cc8e4: jmp    24cc8ec
    0x24cc8e6: xorps  xmm0,xmm0
    0x24cc8e9: movups XMMWORD PTR [rbx],xmm0
    0x24cc8ec: lea    rdi,[rsp+0x10]
    0x24cc8f1: call   1f0f6f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustWarWeariness>::~shared_ptr()@plt>
    0x24cc8f6: lea    rdi,[rsp+0x8]
    0x24cc8fb: call   1fb2110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWarWeariness>::~Allocator()@plt>
    0x24cc900: mov    rax,rbx
    0x24cc903: add    rsp,0x20
    0x24cc907: pop    rbx
    0x24cc908: pop    r14
    0x24cc90a: pop    r15
    0x24cc90c: ret
    0x24cc90d: mov    rbx,rax
    0x24cc910: lea    rdi,[rsp+0x10]
    0x24cc915: call   1f0f6f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustWarWeariness>::~shared_ptr()@plt>
    0x24cc91a: jmp    24cc91f
    0x24cc91c: mov    rbx,rax
    0x24cc91f: lea    rdi,[rsp+0x8]
    0x24cc924: call   1fb2110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWarWeariness>::~Allocator()@plt>
    0x24cc929: mov    rdi,rbx
    0x24cc92c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cc890";
}
// XP2 pending 0x24cc940
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cc940: xor    eax,eax
    0x24cc942: cmp    QWORD PTR [rsi],0x0
    0x24cc946: sete   al
    0x24cc949: lea    eax,[rax+rax*4]
    0x24cc94c: ret
    */
    throw "TODO: reconstruct 0x24cc940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>
// XP2 pending 0x24ccc70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::EffectFactory() {
    /* XP2 assembly
    0x24ccc70: push   r14
    0x24ccc72: push   rbx
    0x24ccc73: push   rax
    0x24ccc74: mov    rbx,rdi
    0x24ccc77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ccc7c: mov    rax,QWORD PTR [rip+0x1643ba5]        # 3b10828 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>+0x8f500>
    0x24ccc83: add    rax,0x10
    0x24ccc87: mov    QWORD PTR [rbx],rax
    0x24ccc8a: lea    rdi,[rip+0x9cc9f7]        # 2e99688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f58>
    0x24ccc91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ccc96: mov    DWORD PTR [rbx+0x8],eax
    0x24ccc99: add    rsp,0x8
    0x24ccc9d: pop    rbx
    0x24ccc9e: pop    r14
    0x24ccca0: ret
    0x24ccca1: mov    r14,rax
    0x24ccca4: mov    rdi,rbx
    0x24ccca7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cccac: mov    rdi,r14
    0x24cccaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ccc70";
}
// XP2 pending 0x24ccd90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::~EffectFactory() {
    /* XP2 assembly
    0x24ccd90: push   rbx
    0x24ccd91: mov    rbx,rdi
    0x24ccd94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ccd99: mov    rdi,rbx
    0x24ccd9c: pop    rbx
    0x24ccd9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ccd90";
}
// XP2 pending 0x24ccdb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::GetTypeId() const {
    /* XP2 assembly
    0x24ccdb0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ccdb3: ret
    */
    throw "TODO: reconstruct 0x24ccdb0";
}
// XP2 pending 0x24ccdc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::GetTypeName() const {
    /* XP2 assembly
    0x24ccdc0: lea    rax,[rip+0x9cc8c1]        # 2e99688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f58>
    0x24ccdc7: ret
    */
    throw "TODO: reconstruct 0x24ccdc0";
}
// XP2 pending 0x24ccdd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ccdd0: ret
    */
    throw "TODO: reconstruct 0x24ccdd0";
}
// XP2 pending 0x24ccde0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ccde0: mov    al,0x1
    0x24ccde2: ret
    */
    throw "TODO: reconstruct 0x24ccde0";
}
// XP2 pending 0x24ccdf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ccdf0: push   r15
    0x24ccdf2: push   r14
    0x24ccdf4: push   rbx
    0x24ccdf5: sub    rsp,0x20
    0x24ccdf9: mov    r14,rdx
    0x24ccdfc: mov    rbx,rdi
    0x24ccdff: lea    r15,[rsp+0x8]
    0x24cce04: mov    rdi,r15
    0x24cce07: call   1f297f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWaterHousing>::Allocator()@plt>
    0x24cce0c: lea    rdi,[rsp+0x10]
    0x24cce11: mov    rsi,r15
    0x24cce14: call   1f50f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustWaterHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustWaterHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWaterHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWaterHousing> const&)@plt>
    0x24cce19: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cce1e: test   rdi,rdi
    0x24cce21: je     24cce46
    0x24cce23: mov    rsi,r14
    0x24cce26: call   1e57880 <GameEffects::Effects::AdjustWaterHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cce2b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cce30: mov    QWORD PTR [rbx],rax
    0x24cce33: mov    rax,QWORD PTR [rsp+0x18]
    0x24cce38: mov    QWORD PTR [rbx+0x8],rax
    0x24cce3c: xorps  xmm0,xmm0
    0x24cce3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cce44: jmp    24cce4c
    0x24cce46: xorps  xmm0,xmm0
    0x24cce49: movups XMMWORD PTR [rbx],xmm0
    0x24cce4c: lea    rdi,[rsp+0x10]
    0x24cce51: call   1eb1110 <std::__1::shared_ptr<GameEffects::Effects::AdjustWaterHousing>::~shared_ptr()@plt>
    0x24cce56: lea    rdi,[rsp+0x8]
    0x24cce5b: call   1f3cbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWaterHousing>::~Allocator()@plt>
    0x24cce60: mov    rax,rbx
    0x24cce63: add    rsp,0x20
    0x24cce67: pop    rbx
    0x24cce68: pop    r14
    0x24cce6a: pop    r15
    0x24cce6c: ret
    0x24cce6d: mov    rbx,rax
    0x24cce70: lea    rdi,[rsp+0x10]
    0x24cce75: call   1eb1110 <std::__1::shared_ptr<GameEffects::Effects::AdjustWaterHousing>::~shared_ptr()@plt>
    0x24cce7a: jmp    24cce7f
    0x24cce7c: mov    rbx,rax
    0x24cce7f: lea    rdi,[rsp+0x8]
    0x24cce84: call   1f3cbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWaterHousing>::~Allocator()@plt>
    0x24cce89: mov    rdi,rbx
    0x24cce8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ccdf0";
}
// XP2 pending 0x24ccea0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ccea0: xor    eax,eax
    0x24ccea2: cmp    QWORD PTR [rsi],0x0
    0x24ccea6: sete   al
    0x24ccea9: lea    eax,[rax+rax*4]
    0x24cceac: ret
    */
    throw "TODO: reconstruct 0x24ccea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>
// XP2 pending 0x26159d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::EffectFactory() {
    /* XP2 assembly
    0x26159d0: push   r14
    0x26159d2: push   rbx
    0x26159d3: push   rax
    0x26159d4: mov    rbx,rdi
    0x26159d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26159dc: mov    rax,QWORD PTR [rip+0x1503a95]        # 3b19478 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>+0x74f00>
    0x26159e3: add    rax,0x10
    0x26159e7: mov    QWORD PTR [rbx],rax
    0x26159ea: lea    rdi,[rip+0x88e4ec]        # 2ea3edd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7ad>
    0x26159f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26159f6: mov    DWORD PTR [rbx+0x8],eax
    0x26159f9: add    rsp,0x8
    0x26159fd: pop    rbx
    0x26159fe: pop    r14
    0x2615a00: ret
    0x2615a01: mov    r14,rax
    0x2615a04: mov    rdi,rbx
    0x2615a07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2615a0c: mov    rdi,r14
    0x2615a0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26159d0";
}
// XP2 pending 0x2615af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::~EffectFactory() {
    /* XP2 assembly
    0x2615af0: push   rbx
    0x2615af1: mov    rbx,rdi
    0x2615af4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2615af9: mov    rdi,rbx
    0x2615afc: pop    rbx
    0x2615afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2615af0";
}
// XP2 pending 0x2615b10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::GetTypeId() const {
    /* XP2 assembly
    0x2615b10: mov    eax,DWORD PTR [rdi+0x8]
    0x2615b13: ret
    */
    throw "TODO: reconstruct 0x2615b10";
}
// XP2 pending 0x2615b20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::GetTypeName() const {
    /* XP2 assembly
    0x2615b20: lea    rax,[rip+0x88e3b6]        # 2ea3edd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7ad>
    0x2615b27: ret
    */
    throw "TODO: reconstruct 0x2615b20";
}
// XP2 pending 0x2615b30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2615b30: ret
    */
    throw "TODO: reconstruct 0x2615b30";
}
// XP2 pending 0x2615b40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2615b40: mov    al,0x1
    0x2615b42: ret
    */
    throw "TODO: reconstruct 0x2615b40";
}
// XP2 pending 0x2615b50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2615b50: push   r15
    0x2615b52: push   r14
    0x2615b54: push   rbx
    0x2615b55: sub    rsp,0x20
    0x2615b59: mov    r14,rdx
    0x2615b5c: mov    rbx,rdi
    0x2615b5f: lea    r15,[rsp+0x8]
    0x2615b64: mov    rdi,r15
    0x2615b67: call   1ebf7d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::Allocator()@plt>
    0x2615b6c: lea    rdi,[rsp+0x10]
    0x2615b71: mov    rsi,r15
    0x2615b74: call   1f207c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction> const&)@plt>
    0x2615b79: mov    rdi,QWORD PTR [rsp+0x10]
    0x2615b7e: test   rdi,rdi
    0x2615b81: je     2615ba6
    0x2615b83: mov    rsi,r14
    0x2615b86: call   1eb7a30 <GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2615b8b: mov    rax,QWORD PTR [rsp+0x10]
    0x2615b90: mov    QWORD PTR [rbx],rax
    0x2615b93: mov    rax,QWORD PTR [rsp+0x18]
    0x2615b98: mov    QWORD PTR [rbx+0x8],rax
    0x2615b9c: xorps  xmm0,xmm0
    0x2615b9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2615ba4: jmp    2615bac
    0x2615ba6: xorps  xmm0,xmm0
    0x2615ba9: movups XMMWORD PTR [rbx],xmm0
    0x2615bac: lea    rdi,[rsp+0x10]
    0x2615bb1: call   1ee1500 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::~shared_ptr()@plt>
    0x2615bb6: lea    rdi,[rsp+0x8]
    0x2615bbb: call   1ee0ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::~Allocator()@plt>
    0x2615bc0: mov    rax,rbx
    0x2615bc3: add    rsp,0x20
    0x2615bc7: pop    rbx
    0x2615bc8: pop    r14
    0x2615bca: pop    r15
    0x2615bcc: ret
    0x2615bcd: mov    rbx,rax
    0x2615bd0: lea    rdi,[rsp+0x10]
    0x2615bd5: call   1ee1500 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::~shared_ptr()@plt>
    0x2615bda: jmp    2615bdf
    0x2615bdc: mov    rbx,rax
    0x2615bdf: lea    rdi,[rsp+0x8]
    0x2615be4: call   1ee0ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::~Allocator()@plt>
    0x2615be9: mov    rdi,rbx
    0x2615bec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2615b50";
}
// XP2 pending 0x2615c00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2615c00: xor    eax,eax
    0x2615c02: cmp    QWORD PTR [rsi],0x0
    0x2615c06: sete   al
    0x2615c09: lea    eax,[rax+rax*4]
    0x2615c0c: ret
    */
    throw "TODO: reconstruct 0x2615c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>
// XP2 pending 0x24cd1d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::EffectFactory() {
    /* XP2 assembly
    0x24cd1d0: push   r14
    0x24cd1d2: push   rbx
    0x24cd1d3: push   rax
    0x24cd1d4: mov    rbx,rdi
    0x24cd1d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cd1dc: mov    rax,QWORD PTR [rip+0x164b185]        # 3b18368 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>+0x96f80>
    0x24cd1e3: add    rax,0x10
    0x24cd1e7: mov    QWORD PTR [rbx],rax
    0x24cd1ea: lea    rdi,[rip+0x9cc4b3]        # 2e996a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f74>
    0x24cd1f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cd1f6: mov    DWORD PTR [rbx+0x8],eax
    0x24cd1f9: add    rsp,0x8
    0x24cd1fd: pop    rbx
    0x24cd1fe: pop    r14
    0x24cd200: ret
    0x24cd201: mov    r14,rax
    0x24cd204: mov    rdi,rbx
    0x24cd207: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cd20c: mov    rdi,r14
    0x24cd20f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cd1d0";
}
// XP2 pending 0x24cd2f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24cd2f0: push   rbx
    0x24cd2f1: mov    rbx,rdi
    0x24cd2f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cd2f9: mov    rdi,rbx
    0x24cd2fc: pop    rbx
    0x24cd2fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cd2f0";
}
// XP2 pending 0x24cd310
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24cd310: mov    eax,DWORD PTR [rdi+0x8]
    0x24cd313: ret
    */
    throw "TODO: reconstruct 0x24cd310";
}
// XP2 pending 0x24cd320
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24cd320: lea    rax,[rip+0x9cc37d]        # 2e996a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f74>
    0x24cd327: ret
    */
    throw "TODO: reconstruct 0x24cd320";
}
// XP2 pending 0x24cd330
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cd330: ret
    */
    throw "TODO: reconstruct 0x24cd330";
}
// XP2 pending 0x24cd340
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cd340: mov    al,0x1
    0x24cd342: ret
    */
    throw "TODO: reconstruct 0x24cd340";
}
// XP2 pending 0x24cd350
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cd350: push   r15
    0x24cd352: push   r14
    0x24cd354: push   rbx
    0x24cd355: sub    rsp,0x20
    0x24cd359: mov    r14,rdx
    0x24cd35c: mov    rbx,rdi
    0x24cd35f: lea    r15,[rsp+0x8]
    0x24cd364: mov    rdi,r15
    0x24cd367: call   1f07590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction>::Allocator()@plt>
    0x24cd36c: lea    rdi,[rsp+0x10]
    0x24cd371: mov    rsi,r15
    0x24cd374: call   1e30b00 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderEraProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustWonderEraProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> const&)@plt>
    0x24cd379: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cd37e: test   rdi,rdi
    0x24cd381: je     24cd3a6
    0x24cd383: mov    rsi,r14
    0x24cd386: call   1f42490 <GameEffects::Effects::AdjustWonderEraProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cd38b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cd390: mov    QWORD PTR [rbx],rax
    0x24cd393: mov    rax,QWORD PTR [rsp+0x18]
    0x24cd398: mov    QWORD PTR [rbx+0x8],rax
    0x24cd39c: xorps  xmm0,xmm0
    0x24cd39f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cd3a4: jmp    24cd3ac
    0x24cd3a6: xorps  xmm0,xmm0
    0x24cd3a9: movups XMMWORD PTR [rbx],xmm0
    0x24cd3ac: lea    rdi,[rsp+0x10]
    0x24cd3b1: call   1e5cb60 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderEraProduction>::~shared_ptr()@plt>
    0x24cd3b6: lea    rdi,[rsp+0x8]
    0x24cd3bb: call   1e3f210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction>::~Allocator()@plt>
    0x24cd3c0: mov    rax,rbx
    0x24cd3c3: add    rsp,0x20
    0x24cd3c7: pop    rbx
    0x24cd3c8: pop    r14
    0x24cd3ca: pop    r15
    0x24cd3cc: ret
    0x24cd3cd: mov    rbx,rax
    0x24cd3d0: lea    rdi,[rsp+0x10]
    0x24cd3d5: call   1e5cb60 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderEraProduction>::~shared_ptr()@plt>
    0x24cd3da: jmp    24cd3df
    0x24cd3dc: mov    rbx,rax
    0x24cd3df: lea    rdi,[rsp+0x8]
    0x24cd3e4: call   1e3f210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction>::~Allocator()@plt>
    0x24cd3e9: mov    rdi,rbx
    0x24cd3ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cd350";
}
// XP2 pending 0x24cd400
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderEraProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cd400: xor    eax,eax
    0x24cd402: cmp    QWORD PTR [rsi],0x0
    0x24cd406: sete   al
    0x24cd409: lea    eax,[rax+rax*4]
    0x24cd40c: ret
    */
    throw "TODO: reconstruct 0x24cd400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>
// XP2 pending 0x24cd730
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::EffectFactory() {
    /* XP2 assembly
    0x24cd730: push   r14
    0x24cd732: push   rbx
    0x24cd733: push   rax
    0x24cd734: mov    rbx,rdi
    0x24cd737: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cd73c: mov    rax,QWORD PTR [rip+0x164979d]        # 3b16ee0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>+0x95a38>
    0x24cd743: add    rax,0x10
    0x24cd747: mov    QWORD PTR [rbx],rax
    0x24cd74a: lea    rdi,[rip+0x9cbf80]        # 2e996d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fa1>
    0x24cd751: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cd756: mov    DWORD PTR [rbx+0x8],eax
    0x24cd759: add    rsp,0x8
    0x24cd75d: pop    rbx
    0x24cd75e: pop    r14
    0x24cd760: ret
    0x24cd761: mov    r14,rax
    0x24cd764: mov    rdi,rbx
    0x24cd767: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cd76c: mov    rdi,r14
    0x24cd76f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cd730";
}
// XP2 pending 0x24cd850
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24cd850: push   rbx
    0x24cd851: mov    rbx,rdi
    0x24cd854: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cd859: mov    rdi,rbx
    0x24cd85c: pop    rbx
    0x24cd85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cd850";
}
// XP2 pending 0x24cd870
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24cd870: mov    eax,DWORD PTR [rdi+0x8]
    0x24cd873: ret
    */
    throw "TODO: reconstruct 0x24cd870";
}
// XP2 pending 0x24cd880
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24cd880: lea    rax,[rip+0x9cbe4a]        # 2e996d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fa1>
    0x24cd887: ret
    */
    throw "TODO: reconstruct 0x24cd880";
}
// XP2 pending 0x24cd890
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cd890: ret
    */
    throw "TODO: reconstruct 0x24cd890";
}
// XP2 pending 0x24cd8a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cd8a0: mov    al,0x1
    0x24cd8a2: ret
    */
    throw "TODO: reconstruct 0x24cd8a0";
}
// XP2 pending 0x24cd8b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cd8b0: push   r15
    0x24cd8b2: push   r14
    0x24cd8b4: push   rbx
    0x24cd8b5: sub    rsp,0x20
    0x24cd8b9: mov    r14,rdx
    0x24cd8bc: mov    rbx,rdi
    0x24cd8bf: lea    r15,[rsp+0x8]
    0x24cd8c4: mov    rdi,r15
    0x24cd8c7: call   1e7f550 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::Allocator()@plt>
    0x24cd8cc: lea    rdi,[rsp+0x10]
    0x24cd8d1: mov    rsi,r15
    0x24cd8d4: call   1f5a120 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustWonderProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> const&)@plt>
    0x24cd8d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cd8de: test   rdi,rdi
    0x24cd8e1: je     24cd906
    0x24cd8e3: mov    rsi,r14
    0x24cd8e6: call   1ed5480 <GameEffects::Effects::AdjustWonderProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cd8eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24cd8f0: mov    QWORD PTR [rbx],rax
    0x24cd8f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cd8f8: mov    QWORD PTR [rbx+0x8],rax
    0x24cd8fc: xorps  xmm0,xmm0
    0x24cd8ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cd904: jmp    24cd90c
    0x24cd906: xorps  xmm0,xmm0
    0x24cd909: movups XMMWORD PTR [rbx],xmm0
    0x24cd90c: lea    rdi,[rsp+0x10]
    0x24cd911: call   1e64d00 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderProduction>::~shared_ptr()@plt>
    0x24cd916: lea    rdi,[rsp+0x8]
    0x24cd91b: call   1e41080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::~Allocator()@plt>
    0x24cd920: mov    rax,rbx
    0x24cd923: add    rsp,0x20
    0x24cd927: pop    rbx
    0x24cd928: pop    r14
    0x24cd92a: pop    r15
    0x24cd92c: ret
    0x24cd92d: mov    rbx,rax
    0x24cd930: lea    rdi,[rsp+0x10]
    0x24cd935: call   1e64d00 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderProduction>::~shared_ptr()@plt>
    0x24cd93a: jmp    24cd93f
    0x24cd93c: mov    rbx,rax
    0x24cd93f: lea    rdi,[rsp+0x8]
    0x24cd944: call   1e41080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::~Allocator()@plt>
    0x24cd949: mov    rdi,rbx
    0x24cd94c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cd8b0";
}
// XP2 pending 0x24cd960
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cd960: xor    eax,eax
    0x24cd962: cmp    QWORD PTR [rsi],0x0
    0x24cd966: sete   al
    0x24cd969: lea    eax,[rax+rax*4]
    0x24cd96c: ret
    */
    throw "TODO: reconstruct 0x24cd960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>
// XP2 pending 0x24cdc90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x24cdc90: push   r14
    0x24cdc92: push   rbx
    0x24cdc93: push   rax
    0x24cdc94: mov    rbx,rdi
    0x24cdc97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cdc9c: mov    rax,QWORD PTR [rip+0x164ead5]        # 3b1c778 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>+0x9b210>
    0x24cdca3: add    rax,0x10
    0x24cdca7: mov    QWORD PTR [rbx],rax
    0x24cdcaa: lea    rdi,[rip+0x9cba40]        # 2e996f1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fc1>
    0x24cdcb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cdcb6: mov    DWORD PTR [rbx+0x8],eax
    0x24cdcb9: add    rsp,0x8
    0x24cdcbd: pop    rbx
    0x24cdcbe: pop    r14
    0x24cdcc0: ret
    0x24cdcc1: mov    r14,rax
    0x24cdcc4: mov    rdi,rbx
    0x24cdcc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cdccc: mov    rdi,r14
    0x24cdccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cdc90";
}
// XP2 pending 0x24cddb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x24cddb0: push   rbx
    0x24cddb1: mov    rbx,rdi
    0x24cddb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cddb9: mov    rdi,rbx
    0x24cddbc: pop    rbx
    0x24cddbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cddb0";
}
// XP2 pending 0x24cddd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x24cddd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24cddd3: ret
    */
    throw "TODO: reconstruct 0x24cddd0";
}
// XP2 pending 0x24cdde0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x24cdde0: lea    rax,[rip+0x9cb90a]        # 2e996f1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fc1>
    0x24cdde7: ret
    */
    throw "TODO: reconstruct 0x24cdde0";
}
// XP2 pending 0x24cddf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cddf0: ret
    */
    throw "TODO: reconstruct 0x24cddf0";
}
// XP2 pending 0x24cde00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cde00: mov    al,0x1
    0x24cde02: ret
    */
    throw "TODO: reconstruct 0x24cde00";
}
// XP2 pending 0x24cde10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cde10: push   r15
    0x24cde12: push   r14
    0x24cde14: push   rbx
    0x24cde15: sub    rsp,0x20
    0x24cde19: mov    r14,rdx
    0x24cde1c: mov    rbx,rdi
    0x24cde1f: lea    r15,[rsp+0x8]
    0x24cde24: mov    rdi,r15
    0x24cde27: call   1e869a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::Allocator()@plt>
    0x24cde2c: lea    rdi,[rsp+0x10]
    0x24cde31: mov    rsi,r15
    0x24cde34: call   1ea2980 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustWonderYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> const&)@plt>
    0x24cde39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cde3e: test   rdi,rdi
    0x24cde41: je     24cde66
    0x24cde43: mov    rsi,r14
    0x24cde46: call   1e03020 <GameEffects::Effects::AdjustWonderYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cde4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cde50: mov    QWORD PTR [rbx],rax
    0x24cde53: mov    rax,QWORD PTR [rsp+0x18]
    0x24cde58: mov    QWORD PTR [rbx+0x8],rax
    0x24cde5c: xorps  xmm0,xmm0
    0x24cde5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cde64: jmp    24cde6c
    0x24cde66: xorps  xmm0,xmm0
    0x24cde69: movups XMMWORD PTR [rbx],xmm0
    0x24cde6c: lea    rdi,[rsp+0x10]
    0x24cde71: call   1e6cb70 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderYieldChange>::~shared_ptr()@plt>
    0x24cde76: lea    rdi,[rsp+0x8]
    0x24cde7b: call   1ea64e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::~Allocator()@plt>
    0x24cde80: mov    rax,rbx
    0x24cde83: add    rsp,0x20
    0x24cde87: pop    rbx
    0x24cde88: pop    r14
    0x24cde8a: pop    r15
    0x24cde8c: ret
    0x24cde8d: mov    rbx,rax
    0x24cde90: lea    rdi,[rsp+0x10]
    0x24cde95: call   1e6cb70 <std::__1::shared_ptr<GameEffects::Effects::AdjustWonderYieldChange>::~shared_ptr()@plt>
    0x24cde9a: jmp    24cde9f
    0x24cde9c: mov    rbx,rax
    0x24cde9f: lea    rdi,[rsp+0x8]
    0x24cdea4: call   1ea64e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::~Allocator()@plt>
    0x24cdea9: mov    rdi,rbx
    0x24cdeac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cde10";
}
// XP2 pending 0x24cdec0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cdec0: xor    eax,eax
    0x24cdec2: cmp    QWORD PTR [rsi],0x0
    0x24cdec6: sete   al
    0x24cdec9: lea    eax,[rax+rax*4]
    0x24cdecc: ret
    */
    throw "TODO: reconstruct 0x24cdec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>
// XP2 pending 0x24ce1f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::EffectFactory() {
    /* XP2 assembly
    0x24ce1f0: push   r14
    0x24ce1f2: push   rbx
    0x24ce1f3: push   rax
    0x24ce1f4: mov    rbx,rdi
    0x24ce1f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ce1fc: mov    rax,QWORD PTR [rip+0x164be45]        # 3b1a048 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>+0x98a20>
    0x24ce203: add    rax,0x10
    0x24ce207: mov    QWORD PTR [rbx],rax
    0x24ce20a: lea    rdi,[rip+0x9cb502]        # 2e99713 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fe3>
    0x24ce211: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ce216: mov    DWORD PTR [rbx+0x8],eax
    0x24ce219: add    rsp,0x8
    0x24ce21d: pop    rbx
    0x24ce21e: pop    r14
    0x24ce220: ret
    0x24ce221: mov    r14,rax
    0x24ce224: mov    rdi,rbx
    0x24ce227: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ce22c: mov    rdi,r14
    0x24ce22f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ce1f0";
}
// XP2 pending 0x24ce310
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::~EffectFactory() {
    /* XP2 assembly
    0x24ce310: push   rbx
    0x24ce311: mov    rbx,rdi
    0x24ce314: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ce319: mov    rdi,rbx
    0x24ce31c: pop    rbx
    0x24ce31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ce310";
}
// XP2 pending 0x24ce330
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::GetTypeId() const {
    /* XP2 assembly
    0x24ce330: mov    eax,DWORD PTR [rdi+0x8]
    0x24ce333: ret
    */
    throw "TODO: reconstruct 0x24ce330";
}
// XP2 pending 0x24ce340
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::GetTypeName() const {
    /* XP2 assembly
    0x24ce340: lea    rax,[rip+0x9cb3cc]        # 2e99713 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fe3>
    0x24ce347: ret
    */
    throw "TODO: reconstruct 0x24ce340";
}
// XP2 pending 0x24ce350
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ce350: ret
    */
    throw "TODO: reconstruct 0x24ce350";
}
// XP2 pending 0x24ce360
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ce360: mov    al,0x1
    0x24ce362: ret
    */
    throw "TODO: reconstruct 0x24ce360";
}
// XP2 pending 0x24ce370
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ce370: push   r15
    0x24ce372: push   r14
    0x24ce374: push   rbx
    0x24ce375: sub    rsp,0x20
    0x24ce379: mov    r14,rdx
    0x24ce37c: mov    rbx,rdi
    0x24ce37f: lea    r15,[rsp+0x8]
    0x24ce384: mov    rdi,r15
    0x24ce387: call   1ed6a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::Allocator()@plt>
    0x24ce38c: lea    rdi,[rsp+0x10]
    0x24ce391: mov    rsi,r15
    0x24ce394: call   1eec650 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldByNumberOfResources> std::__1::shared_ptr<GameEffects::Effects::AdjustYieldByNumberOfResources>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> const&)@plt>
    0x24ce399: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ce39e: test   rdi,rdi
    0x24ce3a1: je     24ce3c6
    0x24ce3a3: mov    rsi,r14
    0x24ce3a6: call   1e23a70 <GameEffects::Effects::AdjustYieldByNumberOfResources::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ce3ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24ce3b0: mov    QWORD PTR [rbx],rax
    0x24ce3b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ce3b8: mov    QWORD PTR [rbx+0x8],rax
    0x24ce3bc: xorps  xmm0,xmm0
    0x24ce3bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ce3c4: jmp    24ce3cc
    0x24ce3c6: xorps  xmm0,xmm0
    0x24ce3c9: movups XMMWORD PTR [rbx],xmm0
    0x24ce3cc: lea    rdi,[rsp+0x10]
    0x24ce3d1: call   1f664e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldByNumberOfResources>::~shared_ptr()@plt>
    0x24ce3d6: lea    rdi,[rsp+0x8]
    0x24ce3db: call   1e0eca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::~Allocator()@plt>
    0x24ce3e0: mov    rax,rbx
    0x24ce3e3: add    rsp,0x20
    0x24ce3e7: pop    rbx
    0x24ce3e8: pop    r14
    0x24ce3ea: pop    r15
    0x24ce3ec: ret
    0x24ce3ed: mov    rbx,rax
    0x24ce3f0: lea    rdi,[rsp+0x10]
    0x24ce3f5: call   1f664e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldByNumberOfResources>::~shared_ptr()@plt>
    0x24ce3fa: jmp    24ce3ff
    0x24ce3fc: mov    rbx,rax
    0x24ce3ff: lea    rdi,[rsp+0x8]
    0x24ce404: call   1e0eca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::~Allocator()@plt>
    0x24ce409: mov    rdi,rbx
    0x24ce40c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ce370";
}
// XP2 pending 0x24ce420
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ce420: xor    eax,eax
    0x24ce422: cmp    QWORD PTR [rsi],0x0
    0x24ce426: sete   al
    0x24ce429: lea    eax,[rax+rax*4]
    0x24ce42c: ret
    */
    throw "TODO: reconstruct 0x24ce420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>
// XP2 pending 0x2615f30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::EffectFactory() {
    /* XP2 assembly
    0x2615f30: push   r14
    0x2615f32: push   rbx
    0x2615f33: push   rax
    0x2615f34: mov    rbx,rdi
    0x2615f37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2615f3c: mov    rax,QWORD PTR [rip+0x1504595]        # 3b1a4d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>+0x75ea0>
    0x2615f43: add    rax,0x10
    0x2615f47: mov    QWORD PTR [rbx],rax
    0x2615f4a: lea    rdi,[rip+0x88dfc4]        # 2ea3f15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7e5>
    0x2615f51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2615f56: mov    DWORD PTR [rbx+0x8],eax
    0x2615f59: add    rsp,0x8
    0x2615f5d: pop    rbx
    0x2615f5e: pop    r14
    0x2615f60: ret
    0x2615f61: mov    r14,rax
    0x2615f64: mov    rdi,rbx
    0x2615f67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2615f6c: mov    rdi,r14
    0x2615f6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2615f30";
}
// XP2 pending 0x2616050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::~EffectFactory() {
    /* XP2 assembly
    0x2616050: push   rbx
    0x2616051: mov    rbx,rdi
    0x2616054: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2616059: mov    rdi,rbx
    0x261605c: pop    rbx
    0x261605d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2616050";
}
// XP2 pending 0x2616070
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::GetTypeId() const {
    /* XP2 assembly
    0x2616070: mov    eax,DWORD PTR [rdi+0x8]
    0x2616073: ret
    */
    throw "TODO: reconstruct 0x2616070";
}
// XP2 pending 0x2616080
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::GetTypeName() const {
    /* XP2 assembly
    0x2616080: lea    rax,[rip+0x88de8e]        # 2ea3f15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7e5>
    0x2616087: ret
    */
    throw "TODO: reconstruct 0x2616080";
}
// XP2 pending 0x2616090
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2616090: ret
    */
    throw "TODO: reconstruct 0x2616090";
}
// XP2 pending 0x26160a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26160a0: mov    al,0x1
    0x26160a2: ret
    */
    throw "TODO: reconstruct 0x26160a0";
}
// XP2 pending 0x26160b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26160b0: push   r15
    0x26160b2: push   r14
    0x26160b4: push   rbx
    0x26160b5: sub    rsp,0x20
    0x26160b9: mov    r14,rdx
    0x26160bc: mov    rbx,rdi
    0x26160bf: lea    r15,[rsp+0x8]
    0x26160c4: mov    rdi,r15
    0x26160c7: call   1f4f350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::Allocator()@plt>
    0x26160cc: lea    rdi,[rsp+0x10]
    0x26160d1: mov    rsi,r15
    0x26160d4: call   1e854b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldPerTourismBomb> std::__1::shared_ptr<GameEffects::Effects::AdjustYieldPerTourismBomb>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> const&)@plt>
    0x26160d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26160de: test   rdi,rdi
    0x26160e1: je     2616106
    0x26160e3: mov    rsi,r14
    0x26160e6: call   1e0aa30 <GameEffects::Effects::AdjustYieldPerTourismBomb::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26160eb: mov    rax,QWORD PTR [rsp+0x10]
    0x26160f0: mov    QWORD PTR [rbx],rax
    0x26160f3: mov    rax,QWORD PTR [rsp+0x18]
    0x26160f8: mov    QWORD PTR [rbx+0x8],rax
    0x26160fc: xorps  xmm0,xmm0
    0x26160ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2616104: jmp    261610c
    0x2616106: xorps  xmm0,xmm0
    0x2616109: movups XMMWORD PTR [rbx],xmm0
    0x261610c: lea    rdi,[rsp+0x10]
    0x2616111: call   1ee4050 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldPerTourismBomb>::~shared_ptr()@plt>
    0x2616116: lea    rdi,[rsp+0x8]
    0x261611b: call   1f514a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::~Allocator()@plt>
    0x2616120: mov    rax,rbx
    0x2616123: add    rsp,0x20
    0x2616127: pop    rbx
    0x2616128: pop    r14
    0x261612a: pop    r15
    0x261612c: ret
    0x261612d: mov    rbx,rax
    0x2616130: lea    rdi,[rsp+0x10]
    0x2616135: call   1ee4050 <std::__1::shared_ptr<GameEffects::Effects::AdjustYieldPerTourismBomb>::~shared_ptr()@plt>
    0x261613a: jmp    261613f
    0x261613c: mov    rbx,rax
    0x261613f: lea    rdi,[rsp+0x8]
    0x2616144: call   1f514a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::~Allocator()@plt>
    0x2616149: mov    rdi,rbx
    0x261614c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26160b0";
}
// XP2 pending 0x2616160
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2616160: xor    eax,eax
    0x2616162: cmp    QWORD PTR [rsi],0x0
    0x2616166: sete   al
    0x2616169: lea    eax,[rax+rax*4]
    0x261616c: ret
    */
    throw "TODO: reconstruct 0x2616160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>
// XP2 pending 0x24ce750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::EffectFactory() {
    /* XP2 assembly
    0x24ce750: push   r14
    0x24ce752: push   rbx
    0x24ce753: push   rax
    0x24ce754: mov    rbx,rdi
    0x24ce757: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ce75c: mov    rax,QWORD PTR [rip+0x163fadd]        # 3b0e240 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>+0x8cb58>
    0x24ce763: add    rax,0x10
    0x24ce767: mov    QWORD PTR [rbx],rax
    0x24ce76a: lea    rdi,[rip+0x9cafcd]        # 2e9973e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x400e>
    0x24ce771: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ce776: mov    DWORD PTR [rbx+0x8],eax
    0x24ce779: add    rsp,0x8
    0x24ce77d: pop    rbx
    0x24ce77e: pop    r14
    0x24ce780: ret
    0x24ce781: mov    r14,rax
    0x24ce784: mov    rdi,rbx
    0x24ce787: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ce78c: mov    rdi,r14
    0x24ce78f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ce750";
}
// XP2 pending 0x24ce870
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::~EffectFactory() {
    /* XP2 assembly
    0x24ce870: push   rbx
    0x24ce871: mov    rbx,rdi
    0x24ce874: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ce879: mov    rdi,rbx
    0x24ce87c: pop    rbx
    0x24ce87d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ce870";
}
// XP2 pending 0x24ce890
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::GetTypeId() const {
    /* XP2 assembly
    0x24ce890: mov    eax,DWORD PTR [rdi+0x8]
    0x24ce893: ret
    */
    throw "TODO: reconstruct 0x24ce890";
}
// XP2 pending 0x24ce8a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::GetTypeName() const {
    /* XP2 assembly
    0x24ce8a0: lea    rax,[rip+0x9cae97]        # 2e9973e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x400e>
    0x24ce8a7: ret
    */
    throw "TODO: reconstruct 0x24ce8a0";
}
// XP2 pending 0x24ce8b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ce8b0: ret
    */
    throw "TODO: reconstruct 0x24ce8b0";
}
// XP2 pending 0x24ce8c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ce8c0: mov    al,0x1
    0x24ce8c2: ret
    */
    throw "TODO: reconstruct 0x24ce8c0";
}
// XP2 pending 0x24ce8d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ce8d0: push   r15
    0x24ce8d2: push   r14
    0x24ce8d4: push   rbx
    0x24ce8d5: sub    rsp,0x20
    0x24ce8d9: mov    r14,rdx
    0x24ce8dc: mov    rbx,rdi
    0x24ce8df: lea    r15,[rsp+0x8]
    0x24ce8e4: mov    rdi,r15
    0x24ce8e7: call   1f66320 <GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::Allocator()@plt>
    0x24ce8ec: lea    rdi,[rsp+0x10]
    0x24ce8f1: mov    rsi,r15
    0x24ce8f4: call   1f26990 <std::__1::shared_ptr<GameEffects::Effects::AdoptAllyFoundedReligions> std::__1::shared_ptr<GameEffects::Effects::AdoptAllyFoundedReligions>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> const&)@plt>
    0x24ce8f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ce8fe: test   rdi,rdi
    0x24ce901: je     24ce926
    0x24ce903: mov    rsi,r14
    0x24ce906: call   1f53980 <GameEffects::Effects::AdoptAllyFoundedReligions::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ce90b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ce910: mov    QWORD PTR [rbx],rax
    0x24ce913: mov    rax,QWORD PTR [rsp+0x18]
    0x24ce918: mov    QWORD PTR [rbx+0x8],rax
    0x24ce91c: xorps  xmm0,xmm0
    0x24ce91f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ce924: jmp    24ce92c
    0x24ce926: xorps  xmm0,xmm0
    0x24ce929: movups XMMWORD PTR [rbx],xmm0
    0x24ce92c: lea    rdi,[rsp+0x10]
    0x24ce931: call   1e3f800 <std::__1::shared_ptr<GameEffects::Effects::AdoptAllyFoundedReligions>::~shared_ptr()@plt>
    0x24ce936: lea    rdi,[rsp+0x8]
    0x24ce93b: call   1ecc380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::~Allocator()@plt>
    0x24ce940: mov    rax,rbx
    0x24ce943: add    rsp,0x20
    0x24ce947: pop    rbx
    0x24ce948: pop    r14
    0x24ce94a: pop    r15
    0x24ce94c: ret
    0x24ce94d: mov    rbx,rax
    0x24ce950: lea    rdi,[rsp+0x10]
    0x24ce955: call   1e3f800 <std::__1::shared_ptr<GameEffects::Effects::AdoptAllyFoundedReligions>::~shared_ptr()@plt>
    0x24ce95a: jmp    24ce95f
    0x24ce95c: mov    rbx,rax
    0x24ce95f: lea    rdi,[rsp+0x8]
    0x24ce964: call   1ecc380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::~Allocator()@plt>
    0x24ce969: mov    rdi,rbx
    0x24ce96c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ce8d0";
}
// XP2 pending 0x24ce980
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdoptAllyFoundedReligions>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ce980: xor    eax,eax
    0x24ce982: cmp    QWORD PTR [rsi],0x0
    0x24ce986: sete   al
    0x24ce989: lea    eax,[rax+rax*4]
    0x24ce98c: ret
    */
    throw "TODO: reconstruct 0x24ce980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>
// XP2 pending 0x24cecb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::EffectFactory() {
    /* XP2 assembly
    0x24cecb0: push   r14
    0x24cecb2: push   rbx
    0x24cecb3: push   rax
    0x24cecb4: mov    rbx,rdi
    0x24cecb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cecbc: mov    rax,QWORD PTR [rip+0x1645ebd]        # 3b14b80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>+0x933d8>
    0x24cecc3: add    rax,0x10
    0x24cecc7: mov    QWORD PTR [rbx],rax
    0x24cecca: lea    rdi,[rip+0x9449eb]        # 2e136bc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c0c>
    0x24cecd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cecd6: mov    DWORD PTR [rbx+0x8],eax
    0x24cecd9: add    rsp,0x8
    0x24cecdd: pop    rbx
    0x24cecde: pop    r14
    0x24cece0: ret
    0x24cece1: mov    r14,rax
    0x24cece4: mov    rdi,rbx
    0x24cece7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cecec: mov    rdi,r14
    0x24cecef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cecb0";
}
// XP2 pending 0x24cedd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24cedd0: push   rbx
    0x24cedd1: mov    rbx,rdi
    0x24cedd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cedd9: mov    rdi,rbx
    0x24ceddc: pop    rbx
    0x24ceddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cedd0";
}
// XP2 pending 0x24cedf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24cedf0: mov    eax,DWORD PTR [rdi+0x8]
    0x24cedf3: ret
    */
    throw "TODO: reconstruct 0x24cedf0";
}
// XP2 pending 0x24cee00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24cee00: lea    rax,[rip+0x9448b5]        # 2e136bc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c0c>
    0x24cee07: ret
    */
    throw "TODO: reconstruct 0x24cee00";
}
// XP2 pending 0x24cee10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cee10: ret
    */
    throw "TODO: reconstruct 0x24cee10";
}
// XP2 pending 0x24cee20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cee20: mov    al,0x1
    0x24cee22: ret
    */
    throw "TODO: reconstruct 0x24cee20";
}
// XP2 pending 0x24cee30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cee30: push   r15
    0x24cee32: push   r14
    0x24cee34: push   rbx
    0x24cee35: sub    rsp,0x20
    0x24cee39: mov    r14,rdx
    0x24cee3c: mov    rbx,rdi
    0x24cee3f: lea    r15,[rsp+0x8]
    0x24cee44: mov    rdi,r15
    0x24cee47: call   1ef31c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::Allocator()@plt>
    0x24cee4c: lea    rdi,[rsp+0x10]
    0x24cee51: mov    rsi,r15
    0x24cee54: call   1ed5770 <std::__1::shared_ptr<GameEffects::Effects::AssignCityProperty> std::__1::shared_ptr<GameEffects::Effects::AssignCityProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> const&)@plt>
    0x24cee59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cee5e: test   rdi,rdi
    0x24cee61: je     24cee86
    0x24cee63: mov    rsi,r14
    0x24cee66: call   1e93ec0 <GameEffects::Effects::AssignCityProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cee6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cee70: mov    QWORD PTR [rbx],rax
    0x24cee73: mov    rax,QWORD PTR [rsp+0x18]
    0x24cee78: mov    QWORD PTR [rbx+0x8],rax
    0x24cee7c: xorps  xmm0,xmm0
    0x24cee7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cee84: jmp    24cee8c
    0x24cee86: xorps  xmm0,xmm0
    0x24cee89: movups XMMWORD PTR [rbx],xmm0
    0x24cee8c: lea    rdi,[rsp+0x10]
    0x24cee91: call   1f45500 <std::__1::shared_ptr<GameEffects::Effects::AssignCityProperty>::~shared_ptr()@plt>
    0x24cee96: lea    rdi,[rsp+0x8]
    0x24cee9b: call   1f84660 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::~Allocator()@plt>
    0x24ceea0: mov    rax,rbx
    0x24ceea3: add    rsp,0x20
    0x24ceea7: pop    rbx
    0x24ceea8: pop    r14
    0x24ceeaa: pop    r15
    0x24ceeac: ret
    0x24ceead: mov    rbx,rax
    0x24ceeb0: lea    rdi,[rsp+0x10]
    0x24ceeb5: call   1f45500 <std::__1::shared_ptr<GameEffects::Effects::AssignCityProperty>::~shared_ptr()@plt>
    0x24ceeba: jmp    24ceebf
    0x24ceebc: mov    rbx,rax
    0x24ceebf: lea    rdi,[rsp+0x8]
    0x24ceec4: call   1f84660 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::~Allocator()@plt>
    0x24ceec9: mov    rdi,rbx
    0x24ceecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cee30";
}
// XP2 pending 0x24ceee0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ceee0: xor    eax,eax
    0x24ceee2: cmp    QWORD PTR [rsi],0x0
    0x24ceee6: sete   al
    0x24ceee9: lea    eax,[rax+rax*4]
    0x24ceeec: ret
    */
    throw "TODO: reconstruct 0x24ceee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>
// XP2 pending 0x24cf230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::EffectFactory() {
    /* XP2 assembly
    0x24cf230: push   r14
    0x24cf232: push   rbx
    0x24cf233: push   rax
    0x24cf234: mov    rbx,rdi
    0x24cf237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cf23c: mov    rax,QWORD PTR [rip+0x164b385]        # 3b1a5c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>+0x98d60>
    0x24cf243: add    rax,0x10
    0x24cf247: mov    QWORD PTR [rbx],rax
    0x24cf24a: lea    rdi,[rip+0x944487]        # 2e136d8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c28>
    0x24cf251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cf256: mov    DWORD PTR [rbx+0x8],eax
    0x24cf259: add    rsp,0x8
    0x24cf25d: pop    rbx
    0x24cf25e: pop    r14
    0x24cf260: ret
    0x24cf261: mov    r14,rax
    0x24cf264: mov    rdi,rbx
    0x24cf267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cf26c: mov    rdi,r14
    0x24cf26f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cf230";
}
// XP2 pending 0x24cf350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24cf350: push   rbx
    0x24cf351: mov    rbx,rdi
    0x24cf354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cf359: mov    rdi,rbx
    0x24cf35c: pop    rbx
    0x24cf35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cf350";
}
// XP2 pending 0x24cf370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24cf370: mov    eax,DWORD PTR [rdi+0x8]
    0x24cf373: ret
    */
    throw "TODO: reconstruct 0x24cf370";
}
// XP2 pending 0x24cf380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24cf380: lea    rax,[rip+0x944351]        # 2e136d8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c28>
    0x24cf387: ret
    */
    throw "TODO: reconstruct 0x24cf380";
}
// XP2 pending 0x24cf390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cf390: ret
    */
    throw "TODO: reconstruct 0x24cf390";
}
// XP2 pending 0x24cf3a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cf3a0: mov    al,0x1
    0x24cf3a2: ret
    */
    throw "TODO: reconstruct 0x24cf3a0";
}
// XP2 pending 0x24cf3b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cf3b0: push   r15
    0x24cf3b2: push   r14
    0x24cf3b4: push   rbx
    0x24cf3b5: sub    rsp,0x20
    0x24cf3b9: mov    r14,rdx
    0x24cf3bc: mov    rbx,rdi
    0x24cf3bf: lea    r15,[rsp+0x8]
    0x24cf3c4: mov    rdi,r15
    0x24cf3c7: call   1fb40c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::Allocator()@plt>
    0x24cf3cc: lea    rdi,[rsp+0x10]
    0x24cf3d1: mov    rsi,r15
    0x24cf3d4: call   1ee8270 <std::__1::shared_ptr<GameEffects::Effects::AssignDistrictProperty> std::__1::shared_ptr<GameEffects::Effects::AssignDistrictProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> const&)@plt>
    0x24cf3d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cf3de: test   rdi,rdi
    0x24cf3e1: je     24cf406
    0x24cf3e3: mov    rsi,r14
    0x24cf3e6: call   1e90970 <GameEffects::Effects::AssignDistrictProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cf3eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24cf3f0: mov    QWORD PTR [rbx],rax
    0x24cf3f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cf3f8: mov    QWORD PTR [rbx+0x8],rax
    0x24cf3fc: xorps  xmm0,xmm0
    0x24cf3ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cf404: jmp    24cf40c
    0x24cf406: xorps  xmm0,xmm0
    0x24cf409: movups XMMWORD PTR [rbx],xmm0
    0x24cf40c: lea    rdi,[rsp+0x10]
    0x24cf411: call   1e29610 <std::__1::shared_ptr<GameEffects::Effects::AssignDistrictProperty>::~shared_ptr()@plt>
    0x24cf416: lea    rdi,[rsp+0x8]
    0x24cf41b: call   1ef34d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::~Allocator()@plt>
    0x24cf420: mov    rax,rbx
    0x24cf423: add    rsp,0x20
    0x24cf427: pop    rbx
    0x24cf428: pop    r14
    0x24cf42a: pop    r15
    0x24cf42c: ret
    0x24cf42d: mov    rbx,rax
    0x24cf430: lea    rdi,[rsp+0x10]
    0x24cf435: call   1e29610 <std::__1::shared_ptr<GameEffects::Effects::AssignDistrictProperty>::~shared_ptr()@plt>
    0x24cf43a: jmp    24cf43f
    0x24cf43c: mov    rbx,rax
    0x24cf43f: lea    rdi,[rsp+0x8]
    0x24cf444: call   1ef34d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::~Allocator()@plt>
    0x24cf449: mov    rdi,rbx
    0x24cf44c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cf3b0";
}
// XP2 pending 0x24cf460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cf460: xor    eax,eax
    0x24cf462: cmp    QWORD PTR [rsi],0x0
    0x24cf466: sete   al
    0x24cf469: lea    eax,[rax+rax*4]
    0x24cf46c: ret
    */
    throw "TODO: reconstruct 0x24cf460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>
// XP2 pending 0x24cf7b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::EffectFactory() {
    /* XP2 assembly
    0x24cf7b0: push   r14
    0x24cf7b2: push   rbx
    0x24cf7b3: push   rax
    0x24cf7b4: mov    rbx,rdi
    0x24cf7b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cf7bc: mov    rax,QWORD PTR [rip+0x164710d]        # 3b168d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>+0x94fa8>
    0x24cf7c3: add    rax,0x10
    0x24cf7c7: mov    QWORD PTR [rbx],rax
    0x24cf7ca: lea    rdi,[rip+0x943f27]        # 2e136f8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c48>
    0x24cf7d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cf7d6: mov    DWORD PTR [rbx+0x8],eax
    0x24cf7d9: add    rsp,0x8
    0x24cf7dd: pop    rbx
    0x24cf7de: pop    r14
    0x24cf7e0: ret
    0x24cf7e1: mov    r14,rax
    0x24cf7e4: mov    rdi,rbx
    0x24cf7e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cf7ec: mov    rdi,r14
    0x24cf7ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cf7b0";
}
// XP2 pending 0x24cf8d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24cf8d0: push   rbx
    0x24cf8d1: mov    rbx,rdi
    0x24cf8d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cf8d9: mov    rdi,rbx
    0x24cf8dc: pop    rbx
    0x24cf8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cf8d0";
}
// XP2 pending 0x24cf8f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24cf8f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24cf8f3: ret
    */
    throw "TODO: reconstruct 0x24cf8f0";
}
// XP2 pending 0x24cf900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24cf900: lea    rax,[rip+0x943df1]        # 2e136f8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c48>
    0x24cf907: ret
    */
    throw "TODO: reconstruct 0x24cf900";
}
// XP2 pending 0x24cf910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cf910: ret
    */
    throw "TODO: reconstruct 0x24cf910";
}
// XP2 pending 0x24cf920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cf920: mov    al,0x1
    0x24cf922: ret
    */
    throw "TODO: reconstruct 0x24cf920";
}
// XP2 pending 0x24cf930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cf930: push   r15
    0x24cf932: push   r14
    0x24cf934: push   rbx
    0x24cf935: sub    rsp,0x20
    0x24cf939: mov    r14,rdx
    0x24cf93c: mov    rbx,rdi
    0x24cf93f: lea    r15,[rsp+0x8]
    0x24cf944: mov    rdi,r15
    0x24cf947: call   1f46ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::Allocator()@plt>
    0x24cf94c: lea    rdi,[rsp+0x10]
    0x24cf951: mov    rsi,r15
    0x24cf954: call   1f35a30 <std::__1::shared_ptr<GameEffects::Effects::AssignGameProperty> std::__1::shared_ptr<GameEffects::Effects::AssignGameProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> const&)@plt>
    0x24cf959: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cf95e: test   rdi,rdi
    0x24cf961: je     24cf986
    0x24cf963: mov    rsi,r14
    0x24cf966: call   1fa0e10 <GameEffects::Effects::AssignGameProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cf96b: mov    rax,QWORD PTR [rsp+0x10]
    0x24cf970: mov    QWORD PTR [rbx],rax
    0x24cf973: mov    rax,QWORD PTR [rsp+0x18]
    0x24cf978: mov    QWORD PTR [rbx+0x8],rax
    0x24cf97c: xorps  xmm0,xmm0
    0x24cf97f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cf984: jmp    24cf98c
    0x24cf986: xorps  xmm0,xmm0
    0x24cf989: movups XMMWORD PTR [rbx],xmm0
    0x24cf98c: lea    rdi,[rsp+0x10]
    0x24cf991: call   1f3a1c0 <std::__1::shared_ptr<GameEffects::Effects::AssignGameProperty>::~shared_ptr()@plt>
    0x24cf996: lea    rdi,[rsp+0x8]
    0x24cf99b: call   1f552f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::~Allocator()@plt>
    0x24cf9a0: mov    rax,rbx
    0x24cf9a3: add    rsp,0x20
    0x24cf9a7: pop    rbx
    0x24cf9a8: pop    r14
    0x24cf9aa: pop    r15
    0x24cf9ac: ret
    0x24cf9ad: mov    rbx,rax
    0x24cf9b0: lea    rdi,[rsp+0x10]
    0x24cf9b5: call   1f3a1c0 <std::__1::shared_ptr<GameEffects::Effects::AssignGameProperty>::~shared_ptr()@plt>
    0x24cf9ba: jmp    24cf9bf
    0x24cf9bc: mov    rbx,rax
    0x24cf9bf: lea    rdi,[rsp+0x8]
    0x24cf9c4: call   1f552f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::~Allocator()@plt>
    0x24cf9c9: mov    rdi,rbx
    0x24cf9cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cf930";
}
// XP2 pending 0x24cf9e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cf9e0: xor    eax,eax
    0x24cf9e2: cmp    QWORD PTR [rsi],0x0
    0x24cf9e6: sete   al
    0x24cf9e9: lea    eax,[rax+rax*4]
    0x24cf9ec: ret
    */
    throw "TODO: reconstruct 0x24cf9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>
// XP2 pending 0x24cfd30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::EffectFactory() {
    /* XP2 assembly
    0x24cfd30: push   r14
    0x24cfd32: push   rbx
    0x24cfd33: push   rax
    0x24cfd34: mov    rbx,rdi
    0x24cfd37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24cfd3c: mov    rax,QWORD PTR [rip+0x163962d]        # 3b09370 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>+0x87988>
    0x24cfd43: add    rax,0x10
    0x24cfd47: mov    QWORD PTR [rbx],rax
    0x24cfd4a: lea    rdi,[rip+0x9439c3]        # 2e13714 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c64>
    0x24cfd51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24cfd56: mov    DWORD PTR [rbx+0x8],eax
    0x24cfd59: add    rsp,0x8
    0x24cfd5d: pop    rbx
    0x24cfd5e: pop    r14
    0x24cfd60: ret
    0x24cfd61: mov    r14,rax
    0x24cfd64: mov    rdi,rbx
    0x24cfd67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cfd6c: mov    rdi,r14
    0x24cfd6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cfd30";
}
// XP2 pending 0x24cfe50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24cfe50: push   rbx
    0x24cfe51: mov    rbx,rdi
    0x24cfe54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24cfe59: mov    rdi,rbx
    0x24cfe5c: pop    rbx
    0x24cfe5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24cfe50";
}
// XP2 pending 0x24cfe70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24cfe70: mov    eax,DWORD PTR [rdi+0x8]
    0x24cfe73: ret
    */
    throw "TODO: reconstruct 0x24cfe70";
}
// XP2 pending 0x24cfe80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24cfe80: lea    rax,[rip+0x94388d]        # 2e13714 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c64>
    0x24cfe87: ret
    */
    throw "TODO: reconstruct 0x24cfe80";
}
// XP2 pending 0x24cfe90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24cfe90: ret
    */
    throw "TODO: reconstruct 0x24cfe90";
}
// XP2 pending 0x24cfea0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24cfea0: mov    al,0x1
    0x24cfea2: ret
    */
    throw "TODO: reconstruct 0x24cfea0";
}
// XP2 pending 0x24cfeb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24cfeb0: push   r15
    0x24cfeb2: push   r14
    0x24cfeb4: push   rbx
    0x24cfeb5: sub    rsp,0x20
    0x24cfeb9: mov    r14,rdx
    0x24cfebc: mov    rbx,rdi
    0x24cfebf: lea    r15,[rsp+0x8]
    0x24cfec4: mov    rdi,r15
    0x24cfec7: call   1ea28f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::Allocator()@plt>
    0x24cfecc: lea    rdi,[rsp+0x10]
    0x24cfed1: mov    rsi,r15
    0x24cfed4: call   1ec2400 <std::__1::shared_ptr<GameEffects::Effects::AssignPlayerProperty> std::__1::shared_ptr<GameEffects::Effects::AssignPlayerProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> const&)@plt>
    0x24cfed9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24cfede: test   rdi,rdi
    0x24cfee1: je     24cff06
    0x24cfee3: mov    rsi,r14
    0x24cfee6: call   1f81940 <GameEffects::Effects::AssignPlayerProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24cfeeb: mov    rax,QWORD PTR [rsp+0x10]
    0x24cfef0: mov    QWORD PTR [rbx],rax
    0x24cfef3: mov    rax,QWORD PTR [rsp+0x18]
    0x24cfef8: mov    QWORD PTR [rbx+0x8],rax
    0x24cfefc: xorps  xmm0,xmm0
    0x24cfeff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24cff04: jmp    24cff0c
    0x24cff06: xorps  xmm0,xmm0
    0x24cff09: movups XMMWORD PTR [rbx],xmm0
    0x24cff0c: lea    rdi,[rsp+0x10]
    0x24cff11: call   1fa7430 <std::__1::shared_ptr<GameEffects::Effects::AssignPlayerProperty>::~shared_ptr()@plt>
    0x24cff16: lea    rdi,[rsp+0x8]
    0x24cff1b: call   1f60300 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::~Allocator()@plt>
    0x24cff20: mov    rax,rbx
    0x24cff23: add    rsp,0x20
    0x24cff27: pop    rbx
    0x24cff28: pop    r14
    0x24cff2a: pop    r15
    0x24cff2c: ret
    0x24cff2d: mov    rbx,rax
    0x24cff30: lea    rdi,[rsp+0x10]
    0x24cff35: call   1fa7430 <std::__1::shared_ptr<GameEffects::Effects::AssignPlayerProperty>::~shared_ptr()@plt>
    0x24cff3a: jmp    24cff3f
    0x24cff3c: mov    rbx,rax
    0x24cff3f: lea    rdi,[rsp+0x8]
    0x24cff44: call   1f60300 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::~Allocator()@plt>
    0x24cff49: mov    rdi,rbx
    0x24cff4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24cfeb0";
}
// XP2 pending 0x24cff60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24cff60: xor    eax,eax
    0x24cff62: cmp    QWORD PTR [rsi],0x0
    0x24cff66: sete   al
    0x24cff69: lea    eax,[rax+rax*4]
    0x24cff6c: ret
    */
    throw "TODO: reconstruct 0x24cff60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>
// XP2 pending 0x24d02b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::EffectFactory() {
    /* XP2 assembly
    0x24d02b0: push   r14
    0x24d02b2: push   rbx
    0x24d02b3: push   rax
    0x24d02b4: mov    rbx,rdi
    0x24d02b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d02bc: mov    rax,QWORD PTR [rip+0x164a0a5]        # 3b1a368 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>+0x988c0>
    0x24d02c3: add    rax,0x10
    0x24d02c7: mov    QWORD PTR [rbx],rax
    0x24d02ca: lea    rdi,[rip+0x943461]        # 2e13732 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c82>
    0x24d02d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d02d6: mov    DWORD PTR [rbx+0x8],eax
    0x24d02d9: add    rsp,0x8
    0x24d02dd: pop    rbx
    0x24d02de: pop    r14
    0x24d02e0: ret
    0x24d02e1: mov    r14,rax
    0x24d02e4: mov    rdi,rbx
    0x24d02e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d02ec: mov    rdi,r14
    0x24d02ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d02b0";
}
// XP2 pending 0x24d03d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::~EffectFactory() {
    /* XP2 assembly
    0x24d03d0: push   rbx
    0x24d03d1: mov    rbx,rdi
    0x24d03d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d03d9: mov    rdi,rbx
    0x24d03dc: pop    rbx
    0x24d03dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d03d0";
}
// XP2 pending 0x24d03f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::GetTypeId() const {
    /* XP2 assembly
    0x24d03f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d03f3: ret
    */
    throw "TODO: reconstruct 0x24d03f0";
}
// XP2 pending 0x24d0400
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::GetTypeName() const {
    /* XP2 assembly
    0x24d0400: lea    rax,[rip+0x94332b]        # 2e13732 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c82>
    0x24d0407: ret
    */
    throw "TODO: reconstruct 0x24d0400";
}
// XP2 pending 0x24d0410
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d0410: ret
    */
    throw "TODO: reconstruct 0x24d0410";
}
// XP2 pending 0x24d0420
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d0420: mov    al,0x1
    0x24d0422: ret
    */
    throw "TODO: reconstruct 0x24d0420";
}
// XP2 pending 0x24d0430
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d0430: push   r15
    0x24d0432: push   r14
    0x24d0434: push   rbx
    0x24d0435: sub    rsp,0x20
    0x24d0439: mov    r14,rdx
    0x24d043c: mov    rbx,rdi
    0x24d043f: lea    r15,[rsp+0x8]
    0x24d0444: mov    rdi,r15
    0x24d0447: call   1ecc970 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::Allocator()@plt>
    0x24d044c: lea    rdi,[rsp+0x10]
    0x24d0451: mov    rsi,r15
    0x24d0454: call   1fab7c0 <std::__1::shared_ptr<GameEffects::Effects::AssignUnitProperty> std::__1::shared_ptr<GameEffects::Effects::AssignUnitProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> const&)@plt>
    0x24d0459: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d045e: test   rdi,rdi
    0x24d0461: je     24d0486
    0x24d0463: mov    rsi,r14
    0x24d0466: call   1e59100 <GameEffects::Effects::AssignUnitProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d046b: mov    rax,QWORD PTR [rsp+0x10]
    0x24d0470: mov    QWORD PTR [rbx],rax
    0x24d0473: mov    rax,QWORD PTR [rsp+0x18]
    0x24d0478: mov    QWORD PTR [rbx+0x8],rax
    0x24d047c: xorps  xmm0,xmm0
    0x24d047f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d0484: jmp    24d048c
    0x24d0486: xorps  xmm0,xmm0
    0x24d0489: movups XMMWORD PTR [rbx],xmm0
    0x24d048c: lea    rdi,[rsp+0x10]
    0x24d0491: call   1e13360 <std::__1::shared_ptr<GameEffects::Effects::AssignUnitProperty>::~shared_ptr()@plt>
    0x24d0496: lea    rdi,[rsp+0x8]
    0x24d049b: call   1e59220 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::~Allocator()@plt>
    0x24d04a0: mov    rax,rbx
    0x24d04a3: add    rsp,0x20
    0x24d04a7: pop    rbx
    0x24d04a8: pop    r14
    0x24d04aa: pop    r15
    0x24d04ac: ret
    0x24d04ad: mov    rbx,rax
    0x24d04b0: lea    rdi,[rsp+0x10]
    0x24d04b5: call   1e13360 <std::__1::shared_ptr<GameEffects::Effects::AssignUnitProperty>::~shared_ptr()@plt>
    0x24d04ba: jmp    24d04bf
    0x24d04bc: mov    rbx,rax
    0x24d04bf: lea    rdi,[rsp+0x8]
    0x24d04c4: call   1e59220 <GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::~Allocator()@plt>
    0x24d04c9: mov    rdi,rbx
    0x24d04cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d0430";
}
// XP2 pending 0x24d04e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d04e0: xor    eax,eax
    0x24d04e2: cmp    QWORD PTR [rsi],0x0
    0x24d04e6: sete   al
    0x24d04e9: lea    eax,[rax+rax*4]
    0x24d04ec: ret
    */
    throw "TODO: reconstruct 0x24d04e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>
// XP2 pending 0x24d0830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::EffectFactory() {
    /* XP2 assembly
    0x24d0830: push   r14
    0x24d0832: push   rbx
    0x24d0833: push   rax
    0x24d0834: mov    rbx,rdi
    0x24d0837: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d083c: mov    rax,QWORD PTR [rip+0x163f02d]        # 3b0f870 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>+0x8dd08>
    0x24d0843: add    rax,0x10
    0x24d0847: mov    QWORD PTR [rbx],rax
    0x24d084a: lea    rdi,[rip+0x941321]        # 2e11b72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc2>
    0x24d0851: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d0856: mov    DWORD PTR [rbx+0x8],eax
    0x24d0859: add    rsp,0x8
    0x24d085d: pop    rbx
    0x24d085e: pop    r14
    0x24d0860: ret
    0x24d0861: mov    r14,rax
    0x24d0864: mov    rdi,rbx
    0x24d0867: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d086c: mov    rdi,r14
    0x24d086f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d0830";
}
// XP2 pending 0x24d0950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::~EffectFactory() {
    /* XP2 assembly
    0x24d0950: push   rbx
    0x24d0951: mov    rbx,rdi
    0x24d0954: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d0959: mov    rdi,rbx
    0x24d095c: pop    rbx
    0x24d095d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d0950";
}
// XP2 pending 0x24d0970
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::GetTypeId() const {
    /* XP2 assembly
    0x24d0970: mov    eax,DWORD PTR [rdi+0x8]
    0x24d0973: ret
    */
    throw "TODO: reconstruct 0x24d0970";
}
// XP2 pending 0x24d0980
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::GetTypeName() const {
    /* XP2 assembly
    0x24d0980: lea    rax,[rip+0x9411eb]        # 2e11b72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc2>
    0x24d0987: ret
    */
    throw "TODO: reconstruct 0x24d0980";
}
// XP2 pending 0x24d0990
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d0990: mov    rdi,rsi
    0x24d0993: jmp    1e3efd0 <GameEffects::Effects::AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24d0990";
}
// XP2 pending 0x24d09a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d09a0: mov    al,0x1
    0x24d09a2: ret
    */
    throw "TODO: reconstruct 0x24d09a0";
}
// XP2 pending 0x24d09b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d09b0: push   r15
    0x24d09b2: push   r14
    0x24d09b4: push   rbx
    0x24d09b5: sub    rsp,0x20
    0x24d09b9: mov    r14,rdx
    0x24d09bc: mov    r15,rdi
    0x24d09bf: lea    rbx,[rsp+0x8]
    0x24d09c4: mov    rdi,rbx
    0x24d09c7: call   1f2f990 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::Allocator()@plt>
    0x24d09cc: lea    rdi,[rsp+0x10]
    0x24d09d1: mov    rsi,rbx
    0x24d09d4: call   1f8ec30 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierEffect> std::__1::shared_ptr<GameEffects::Effects::AttachModifierEffect>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> const&)@plt>
    0x24d09d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d09de: test   rdi,rdi
    0x24d09e1: je     24d0a0a
    0x24d09e3: mov    rsi,r14
    0x24d09e6: call   1e1adc0 <GameEffects::Effects::AttachModifierEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d09eb: test   al,al
    0x24d09ed: je     24d0a0a
    0x24d09ef: mov    rax,QWORD PTR [rsp+0x10]
    0x24d09f4: mov    QWORD PTR [r15],rax
    0x24d09f7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d09fc: mov    QWORD PTR [r15+0x8],rax
    0x24d0a00: xorps  xmm0,xmm0
    0x24d0a03: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d0a08: jmp    24d0a11
    0x24d0a0a: xorps  xmm0,xmm0
    0x24d0a0d: movups XMMWORD PTR [r15],xmm0
    0x24d0a11: lea    rdi,[rsp+0x10]
    0x24d0a16: call   1e4b3e0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierEffect>::~shared_ptr()@plt>
    0x24d0a1b: lea    rdi,[rsp+0x8]
    0x24d0a20: call   1ec6b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::~Allocator()@plt>
    0x24d0a25: mov    rax,r15
    0x24d0a28: add    rsp,0x20
    0x24d0a2c: pop    rbx
    0x24d0a2d: pop    r14
    0x24d0a2f: pop    r15
    0x24d0a31: ret
    0x24d0a32: mov    rbx,rax
    0x24d0a35: lea    rdi,[rsp+0x10]
    0x24d0a3a: call   1e4b3e0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierEffect>::~shared_ptr()@plt>
    0x24d0a3f: jmp    24d0a44
    0x24d0a41: mov    rbx,rax
    0x24d0a44: lea    rdi,[rsp+0x8]
    0x24d0a49: call   1ec6b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::~Allocator()@plt>
    0x24d0a4e: mov    rdi,rbx
    0x24d0a51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d09b0";
}
// XP2 pending 0x24d0a60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d0a60: xor    eax,eax
    0x24d0a62: cmp    QWORD PTR [rsi],0x0
    0x24d0a66: sete   al
    0x24d0a69: lea    eax,[rax+rax*4]
    0x24d0a6c: ret
    */
    throw "TODO: reconstruct 0x24d0a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>
// XP2 pending 0x26169e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::EffectFactory() {
    /* XP2 assembly
    0x26169e0: push   r14
    0x26169e2: push   rbx
    0x26169e3: push   rax
    0x26169e4: mov    rbx,rdi
    0x26169e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26169ec: mov    rax,QWORD PTR [rip+0x1503d25]        # 3b1a718 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>+0x75f60>
    0x26169f3: add    rax,0x10
    0x26169f7: mov    QWORD PTR [rbx],rax
    0x26169fa: lea    rdi,[rip+0x88d567]        # 2ea3f68 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe838>
    0x2616a01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2616a06: mov    DWORD PTR [rbx+0x8],eax
    0x2616a09: add    rsp,0x8
    0x2616a0d: pop    rbx
    0x2616a0e: pop    r14
    0x2616a10: ret
    0x2616a11: mov    r14,rax
    0x2616a14: mov    rdi,rbx
    0x2616a17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2616a1c: mov    rdi,r14
    0x2616a1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26169e0";
}
// XP2 pending 0x2616b00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~EffectFactory() {
    /* XP2 assembly
    0x2616b00: push   rbx
    0x2616b01: mov    rbx,rdi
    0x2616b04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2616b09: mov    rdi,rbx
    0x2616b0c: pop    rbx
    0x2616b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2616b00";
}
// XP2 pending 0x2616b20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::GetTypeId() const {
    /* XP2 assembly
    0x2616b20: mov    eax,DWORD PTR [rdi+0x8]
    0x2616b23: ret
    */
    throw "TODO: reconstruct 0x2616b20";
}
// XP2 pending 0x2616b30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::GetTypeName() const {
    /* XP2 assembly
    0x2616b30: lea    rax,[rip+0x88d431]        # 2ea3f68 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe838>
    0x2616b37: ret
    */
    throw "TODO: reconstruct 0x2616b30";
}
// XP2 pending 0x2616b40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2616b40: mov    rdi,rsi
    0x2616b43: jmp    1e16ea0 <GameEffects::Effects::AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2616b40";
}
// XP2 pending 0x2616b50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2616b50: mov    al,0x1
    0x2616b52: ret
    */
    throw "TODO: reconstruct 0x2616b50";
}
// XP2 pending 0x2616b60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2616b60: push   r15
    0x2616b62: push   r14
    0x2616b64: push   rbx
    0x2616b65: sub    rsp,0x20
    0x2616b69: mov    r14,rdx
    0x2616b6c: mov    rbx,rdi
    0x2616b6f: lea    r15,[rsp+0x8]
    0x2616b74: mov    rdi,r15
    0x2616b77: call   1f89300 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::Allocator()@plt>
    0x2616b7c: lea    rdi,[rsp+0x10]
    0x2616b81: mov    rsi,r15
    0x2616b84: call   1ee8a40 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierIfPromotionClassMatches> std::__1::shared_ptr<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> const&)@plt>
    0x2616b89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2616b8e: test   rdi,rdi
    0x2616b91: je     2616bb6
    0x2616b93: mov    rsi,r14
    0x2616b96: call   1e85e10 <GameEffects::Effects::AttachModifierIfPromotionClassMatches::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2616b9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2616ba0: mov    QWORD PTR [rbx],rax
    0x2616ba3: mov    rax,QWORD PTR [rsp+0x18]
    0x2616ba8: mov    QWORD PTR [rbx+0x8],rax
    0x2616bac: xorps  xmm0,xmm0
    0x2616baf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2616bb4: jmp    2616bbc
    0x2616bb6: xorps  xmm0,xmm0
    0x2616bb9: movups XMMWORD PTR [rbx],xmm0
    0x2616bbc: lea    rdi,[rsp+0x10]
    0x2616bc1: call   1f4aca0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~shared_ptr()@plt>
    0x2616bc6: lea    rdi,[rsp+0x8]
    0x2616bcb: call   1e1e770 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~Allocator()@plt>
    0x2616bd0: mov    rax,rbx
    0x2616bd3: add    rsp,0x20
    0x2616bd7: pop    rbx
    0x2616bd8: pop    r14
    0x2616bda: pop    r15
    0x2616bdc: ret
    0x2616bdd: mov    rbx,rax
    0x2616be0: lea    rdi,[rsp+0x10]
    0x2616be5: call   1f4aca0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~shared_ptr()@plt>
    0x2616bea: jmp    2616bef
    0x2616bec: mov    rbx,rax
    0x2616bef: lea    rdi,[rsp+0x8]
    0x2616bf4: call   1e1e770 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::~Allocator()@plt>
    0x2616bf9: mov    rdi,rbx
    0x2616bfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2616b60";
}
// XP2 pending 0x2616c10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2616c10: xor    eax,eax
    0x2616c12: cmp    QWORD PTR [rsi],0x0
    0x2616c16: sete   al
    0x2616c19: lea    eax,[rax+rax*4]
    0x2616c1c: ret
    */
    throw "TODO: reconstruct 0x2616c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>
// XP2 pending 0x259aab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::EffectFactory() {
    /* XP2 assembly
    0x259aab0: push   r14
    0x259aab2: push   rbx
    0x259aab3: push   rax
    0x259aab4: mov    rbx,rdi
    0x259aab7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259aabc: mov    rax,QWORD PTR [rip+0x1572bc5]        # 3b0d688 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>+0x76920>
    0x259aac3: add    rax,0x10
    0x259aac7: mov    QWORD PTR [rbx],rax
    0x259aaca: lea    rdi,[rip+0x904645]        # 2e9f116 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x99e6>
    0x259aad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259aad6: mov    DWORD PTR [rbx+0x8],eax
    0x259aad9: add    rsp,0x8
    0x259aadd: pop    rbx
    0x259aade: pop    r14
    0x259aae0: ret
    0x259aae1: mov    r14,rax
    0x259aae4: mov    rdi,rbx
    0x259aae7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259aaec: mov    rdi,r14
    0x259aaef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259aab0";
}
// XP2 pending 0x259abd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~EffectFactory() {
    /* XP2 assembly
    0x259abd0: push   rbx
    0x259abd1: mov    rbx,rdi
    0x259abd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259abd9: mov    rdi,rbx
    0x259abdc: pop    rbx
    0x259abdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259abd0";
}
// XP2 pending 0x259abf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::GetTypeId() const {
    /* XP2 assembly
    0x259abf0: mov    eax,DWORD PTR [rdi+0x8]
    0x259abf3: ret
    */
    throw "TODO: reconstruct 0x259abf0";
}
// XP2 pending 0x259ac00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::GetTypeName() const {
    /* XP2 assembly
    0x259ac00: lea    rax,[rip+0x90450f]        # 2e9f116 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x99e6>
    0x259ac07: ret
    */
    throw "TODO: reconstruct 0x259ac00";
}
// XP2 pending 0x259ac10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259ac10: mov    rdi,rsi
    0x259ac13: jmp    1f471a0 <GameEffects::Effects::AttachModifierPlotUnitsEffect::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x259ac10";
}
// XP2 pending 0x259ac20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259ac20: mov    al,0x1
    0x259ac22: ret
    */
    throw "TODO: reconstruct 0x259ac20";
}
// XP2 pending 0x259ac30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259ac30: push   r15
    0x259ac32: push   r14
    0x259ac34: push   rbx
    0x259ac35: sub    rsp,0x20
    0x259ac39: mov    r14,rdx
    0x259ac3c: mov    r15,rdi
    0x259ac3f: lea    rbx,[rsp+0x8]
    0x259ac44: mov    rdi,rbx
    0x259ac47: call   1f0c520 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::Allocator()@plt>
    0x259ac4c: lea    rdi,[rsp+0x10]
    0x259ac51: mov    rsi,rbx
    0x259ac54: call   1e9b610 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierPlotUnitsEffect> std::__1::shared_ptr<GameEffects::Effects::AttachModifierPlotUnitsEffect>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> const&)@plt>
    0x259ac59: mov    rdi,QWORD PTR [rsp+0x10]
    0x259ac5e: test   rdi,rdi
    0x259ac61: je     259ac8a
    0x259ac63: mov    rsi,r14
    0x259ac66: call   1f32040 <GameEffects::Effects::AttachModifierPlotUnitsEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259ac6b: test   al,al
    0x259ac6d: je     259ac8a
    0x259ac6f: mov    rax,QWORD PTR [rsp+0x10]
    0x259ac74: mov    QWORD PTR [r15],rax
    0x259ac77: mov    rax,QWORD PTR [rsp+0x18]
    0x259ac7c: mov    QWORD PTR [r15+0x8],rax
    0x259ac80: xorps  xmm0,xmm0
    0x259ac83: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259ac88: jmp    259ac91
    0x259ac8a: xorps  xmm0,xmm0
    0x259ac8d: movups XMMWORD PTR [r15],xmm0
    0x259ac91: lea    rdi,[rsp+0x10]
    0x259ac96: call   1f17340 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~shared_ptr()@plt>
    0x259ac9b: lea    rdi,[rsp+0x8]
    0x259aca0: call   1f27da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~Allocator()@plt>
    0x259aca5: mov    rax,r15
    0x259aca8: add    rsp,0x20
    0x259acac: pop    rbx
    0x259acad: pop    r14
    0x259acaf: pop    r15
    0x259acb1: ret
    0x259acb2: mov    rbx,rax
    0x259acb5: lea    rdi,[rsp+0x10]
    0x259acba: call   1f17340 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~shared_ptr()@plt>
    0x259acbf: jmp    259acc4
    0x259acc1: mov    rbx,rax
    0x259acc4: lea    rdi,[rsp+0x8]
    0x259acc9: call   1f27da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::~Allocator()@plt>
    0x259acce: mov    rdi,rbx
    0x259acd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259ac30";
}
// XP2 pending 0x259ace0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierPlotUnitsEffect>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259ace0: xor    eax,eax
    0x259ace2: cmp    QWORD PTR [rsi],0x0
    0x259ace6: sete   al
    0x259ace9: lea    eax,[rax+rax*4]
    0x259acec: ret
    */
    throw "TODO: reconstruct 0x259ace0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>
// XP2 pending 0x259a500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::EffectFactory() {
    /* XP2 assembly
    0x259a500: push   r14
    0x259a502: push   rbx
    0x259a503: push   rax
    0x259a504: mov    rbx,rdi
    0x259a507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259a50c: mov    rax,QWORD PTR [rip+0x15760bd]        # 3b105d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>+0x79928>
    0x259a513: add    rax,0x10
    0x259a517: mov    QWORD PTR [rbx],rax
    0x259a51a: lea    rdi,[rip+0x904b44]        # 2e9f065 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9935>
    0x259a521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259a526: mov    DWORD PTR [rbx+0x8],eax
    0x259a529: add    rsp,0x8
    0x259a52d: pop    rbx
    0x259a52e: pop    r14
    0x259a530: ret
    0x259a531: mov    r14,rax
    0x259a534: mov    rdi,rbx
    0x259a537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259a53c: mov    rdi,r14
    0x259a53f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259a500";
}
// XP2 pending 0x259a620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~EffectFactory() {
    /* XP2 assembly
    0x259a620: push   rbx
    0x259a621: mov    rbx,rdi
    0x259a624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259a629: mov    rdi,rbx
    0x259a62c: pop    rbx
    0x259a62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259a620";
}
// XP2 pending 0x259a640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::GetTypeId() const {
    /* XP2 assembly
    0x259a640: mov    eax,DWORD PTR [rdi+0x8]
    0x259a643: ret
    */
    throw "TODO: reconstruct 0x259a640";
}
// XP2 pending 0x259a650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::GetTypeName() const {
    /* XP2 assembly
    0x259a650: lea    rax,[rip+0x904a0e]        # 2e9f065 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9935>
    0x259a657: ret
    */
    throw "TODO: reconstruct 0x259a650";
}
// XP2 pending 0x259a660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259a660: mov    rdi,rsi
    0x259a663: jmp    1f1dc80 <GameEffects::Effects::AttachModifierToAdjacentPlotUnits::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x259a660";
}
// XP2 pending 0x259a670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259a670: mov    al,0x1
    0x259a672: ret
    */
    throw "TODO: reconstruct 0x259a670";
}
// XP2 pending 0x259a680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259a680: push   r15
    0x259a682: push   r14
    0x259a684: push   rbx
    0x259a685: sub    rsp,0x20
    0x259a689: mov    r14,rdx
    0x259a68c: mov    r15,rdi
    0x259a68f: lea    rbx,[rsp+0x8]
    0x259a694: mov    rdi,rbx
    0x259a697: call   1ef5310 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::Allocator()@plt>
    0x259a69c: lea    rdi,[rsp+0x10]
    0x259a6a1: mov    rsi,rbx
    0x259a6a4: call   1f657b0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> std::__1::shared_ptr<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> const&)@plt>
    0x259a6a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x259a6ae: test   rdi,rdi
    0x259a6b1: je     259a6da
    0x259a6b3: mov    rsi,r14
    0x259a6b6: call   1e69d00 <GameEffects::Effects::AttachModifierToAdjacentPlotUnits::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259a6bb: test   al,al
    0x259a6bd: je     259a6da
    0x259a6bf: mov    rax,QWORD PTR [rsp+0x10]
    0x259a6c4: mov    QWORD PTR [r15],rax
    0x259a6c7: mov    rax,QWORD PTR [rsp+0x18]
    0x259a6cc: mov    QWORD PTR [r15+0x8],rax
    0x259a6d0: xorps  xmm0,xmm0
    0x259a6d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259a6d8: jmp    259a6e1
    0x259a6da: xorps  xmm0,xmm0
    0x259a6dd: movups XMMWORD PTR [r15],xmm0
    0x259a6e1: lea    rdi,[rsp+0x10]
    0x259a6e6: call   1e7efe0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~shared_ptr()@plt>
    0x259a6eb: lea    rdi,[rsp+0x8]
    0x259a6f0: call   1ef32c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~Allocator()@plt>
    0x259a6f5: mov    rax,r15
    0x259a6f8: add    rsp,0x20
    0x259a6fc: pop    rbx
    0x259a6fd: pop    r14
    0x259a6ff: pop    r15
    0x259a701: ret
    0x259a702: mov    rbx,rax
    0x259a705: lea    rdi,[rsp+0x10]
    0x259a70a: call   1e7efe0 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~shared_ptr()@plt>
    0x259a70f: jmp    259a714
    0x259a711: mov    rbx,rax
    0x259a714: lea    rdi,[rsp+0x8]
    0x259a719: call   1ef32c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::~Allocator()@plt>
    0x259a71e: mov    rdi,rbx
    0x259a721: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259a680";
}
// XP2 pending 0x259a730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259a730: xor    eax,eax
    0x259a732: cmp    QWORD PTR [rsi],0x0
    0x259a736: sete   al
    0x259a739: lea    eax,[rax+rax*4]
    0x259a73c: ret
    */
    throw "TODO: reconstruct 0x259a730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>
// XP2 pending 0x2616f60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::EffectFactory() {
    /* XP2 assembly
    0x2616f60: push   r14
    0x2616f62: push   rbx
    0x2616f63: push   rax
    0x2616f64: mov    rbx,rdi
    0x2616f67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2616f6c: mov    rax,QWORD PTR [rip+0x14f8395]        # 3b0f308 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>+0x6aa90>
    0x2616f73: add    rax,0x10
    0x2616f77: mov    QWORD PTR [rbx],rax
    0x2616f7a: lea    rdi,[rip+0x88d0b9]        # 2ea403a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe90a>
    0x2616f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2616f86: mov    DWORD PTR [rbx+0x8],eax
    0x2616f89: add    rsp,0x8
    0x2616f8d: pop    rbx
    0x2616f8e: pop    r14
    0x2616f90: ret
    0x2616f91: mov    r14,rax
    0x2616f94: mov    rdi,rbx
    0x2616f97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2616f9c: mov    rdi,r14
    0x2616f9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2616f60";
}
// XP2 pending 0x2617080
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~EffectFactory() {
    /* XP2 assembly
    0x2617080: push   rbx
    0x2617081: mov    rbx,rdi
    0x2617084: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2617089: mov    rdi,rbx
    0x261708c: pop    rbx
    0x261708d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2617080";
}
// XP2 pending 0x26170a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::GetTypeId() const {
    /* XP2 assembly
    0x26170a0: mov    eax,DWORD PTR [rdi+0x8]
    0x26170a3: ret
    */
    throw "TODO: reconstruct 0x26170a0";
}
// XP2 pending 0x26170b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::GetTypeName() const {
    /* XP2 assembly
    0x26170b0: lea    rax,[rip+0x88cf83]        # 2ea403a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe90a>
    0x26170b7: ret
    */
    throw "TODO: reconstruct 0x26170b0";
}
// XP2 pending 0x26170c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26170c0: mov    rdi,rsi
    0x26170c3: jmp    1eddf80 <GameEffects::Effects::AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x26170c0";
}
// XP2 pending 0x26170d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26170d0: mov    al,0x1
    0x26170d2: ret
    */
    throw "TODO: reconstruct 0x26170d0";
}
// XP2 pending 0x26170e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26170e0: push   r15
    0x26170e2: push   r14
    0x26170e4: push   rbx
    0x26170e5: sub    rsp,0x20
    0x26170e9: mov    r14,rdx
    0x26170ec: mov    rbx,rdi
    0x26170ef: lea    r15,[rsp+0x8]
    0x26170f4: mov    rdi,r15
    0x26170f7: call   1ef9dd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::Allocator()@plt>
    0x26170fc: lea    rdi,[rsp+0x10]
    0x2617101: mov    rsi,r15
    0x2617104: call   1e73f90 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToMinorCivBonusType> std::__1::shared_ptr<GameEffects::Effects::AttachModifierToMinorCivBonusType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> const&)@plt>
    0x2617109: mov    rdi,QWORD PTR [rsp+0x10]
    0x261710e: test   rdi,rdi
    0x2617111: je     2617136
    0x2617113: mov    rsi,r14
    0x2617116: call   1f3bfc0 <GameEffects::Effects::AttachModifierToMinorCivBonusType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261711b: mov    rax,QWORD PTR [rsp+0x10]
    0x2617120: mov    QWORD PTR [rbx],rax
    0x2617123: mov    rax,QWORD PTR [rsp+0x18]
    0x2617128: mov    QWORD PTR [rbx+0x8],rax
    0x261712c: xorps  xmm0,xmm0
    0x261712f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2617134: jmp    261713c
    0x2617136: xorps  xmm0,xmm0
    0x2617139: movups XMMWORD PTR [rbx],xmm0
    0x261713c: lea    rdi,[rsp+0x10]
    0x2617141: call   1f59b80 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~shared_ptr()@plt>
    0x2617146: lea    rdi,[rsp+0x8]
    0x261714b: call   1ee43b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~Allocator()@plt>
    0x2617150: mov    rax,rbx
    0x2617153: add    rsp,0x20
    0x2617157: pop    rbx
    0x2617158: pop    r14
    0x261715a: pop    r15
    0x261715c: ret
    0x261715d: mov    rbx,rax
    0x2617160: lea    rdi,[rsp+0x10]
    0x2617165: call   1f59b80 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~shared_ptr()@plt>
    0x261716a: jmp    261716f
    0x261716c: mov    rbx,rax
    0x261716f: lea    rdi,[rsp+0x8]
    0x2617174: call   1ee43b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::~Allocator()@plt>
    0x2617179: mov    rdi,rbx
    0x261717c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26170e0";
}
// XP2 pending 0x2617190
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToMinorCivBonusType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2617190: xor    eax,eax
    0x2617192: cmp    QWORD PTR [rsi],0x0
    0x2617196: sete   al
    0x2617199: lea    eax,[rax+rax*4]
    0x261719c: ret
    */
    throw "TODO: reconstruct 0x2617190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>
// XP2 pending 0x26174e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::EffectFactory() {
    /* XP2 assembly
    0x26174e0: push   r14
    0x26174e2: push   rbx
    0x26174e3: push   rax
    0x26174e4: mov    rbx,rdi
    0x26174e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26174ec: mov    rax,QWORD PTR [rip+0x14fac95]        # 3b12188 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>+0x6d850>
    0x26174f3: add    rax,0x10
    0x26174f7: mov    QWORD PTR [rbx],rax
    0x26174fa: lea    rdi,[rip+0x7fa688]        # 2e11b89 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd9>
    0x2617501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2617506: mov    DWORD PTR [rbx+0x8],eax
    0x2617509: add    rsp,0x8
    0x261750d: pop    rbx
    0x261750e: pop    r14
    0x2617510: ret
    0x2617511: mov    r14,rax
    0x2617514: mov    rdi,rbx
    0x2617517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261751c: mov    rdi,r14
    0x261751f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26174e0";
}
// XP2 pending 0x2617600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::~EffectFactory() {
    /* XP2 assembly
    0x2617600: push   rbx
    0x2617601: mov    rbx,rdi
    0x2617604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2617609: mov    rdi,rbx
    0x261760c: pop    rbx
    0x261760d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2617600";
}
// XP2 pending 0x2617620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::GetTypeId() const {
    /* XP2 assembly
    0x2617620: mov    eax,DWORD PTR [rdi+0x8]
    0x2617623: ret
    */
    throw "TODO: reconstruct 0x2617620";
}
// XP2 pending 0x2617630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::GetTypeName() const {
    /* XP2 assembly
    0x2617630: lea    rax,[rip+0x7fa552]        # 2e11b89 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd9>
    0x2617637: ret
    */
    throw "TODO: reconstruct 0x2617630";
}
// XP2 pending 0x2617640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2617640: mov    rdi,rsi
    0x2617643: jmp    1e59cb0 <GameEffects::Effects::AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2617640";
}
// XP2 pending 0x2617650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2617650: mov    al,0x1
    0x2617652: ret
    */
    throw "TODO: reconstruct 0x2617650";
}
// XP2 pending 0x2617660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2617660: push   r15
    0x2617662: push   r14
    0x2617664: push   rbx
    0x2617665: sub    rsp,0x20
    0x2617669: mov    r14,rdx
    0x261766c: mov    rbx,rdi
    0x261766f: lea    r15,[rsp+0x8]
    0x2617674: mov    rdi,r15
    0x2617677: call   1f02070 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::Allocator()@plt>
    0x261767c: lea    rdi,[rsp+0x10]
    0x2617681: mov    rsi,r15
    0x2617684: call   1e78e20 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToPlayerType> std::__1::shared_ptr<GameEffects::Effects::AttachModifierToPlayerType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> const&)@plt>
    0x2617689: mov    rdi,QWORD PTR [rsp+0x10]
    0x261768e: test   rdi,rdi
    0x2617691: je     26176b6
    0x2617693: mov    rsi,r14
    0x2617696: call   1f9f080 <GameEffects::Effects::AttachModifierToPlayerType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261769b: mov    rax,QWORD PTR [rsp+0x10]
    0x26176a0: mov    QWORD PTR [rbx],rax
    0x26176a3: mov    rax,QWORD PTR [rsp+0x18]
    0x26176a8: mov    QWORD PTR [rbx+0x8],rax
    0x26176ac: xorps  xmm0,xmm0
    0x26176af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26176b4: jmp    26176bc
    0x26176b6: xorps  xmm0,xmm0
    0x26176b9: movups XMMWORD PTR [rbx],xmm0
    0x26176bc: lea    rdi,[rsp+0x10]
    0x26176c1: call   1e40960 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToPlayerType>::~shared_ptr()@plt>
    0x26176c6: lea    rdi,[rsp+0x8]
    0x26176cb: call   1eb6750 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::~Allocator()@plt>
    0x26176d0: mov    rax,rbx
    0x26176d3: add    rsp,0x20
    0x26176d7: pop    rbx
    0x26176d8: pop    r14
    0x26176da: pop    r15
    0x26176dc: ret
    0x26176dd: mov    rbx,rax
    0x26176e0: lea    rdi,[rsp+0x10]
    0x26176e5: call   1e40960 <std::__1::shared_ptr<GameEffects::Effects::AttachModifierToPlayerType>::~shared_ptr()@plt>
    0x26176ea: jmp    26176ef
    0x26176ec: mov    rbx,rax
    0x26176ef: lea    rdi,[rsp+0x8]
    0x26176f4: call   1eb6750 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::~Allocator()@plt>
    0x26176f9: mov    rdi,rbx
    0x26176fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2617660";
}
// XP2 pending 0x2617710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierToPlayerType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2617710: xor    eax,eax
    0x2617712: cmp    QWORD PTR [rsi],0x0
    0x2617716: sete   al
    0x2617719: lea    eax,[rax+rax*4]
    0x261771c: ret
    */
    throw "TODO: reconstruct 0x2617710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>
// XP2 pending 0x259b060
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::EffectFactory() {
    /* XP2 assembly
    0x259b060: push   r14
    0x259b062: push   rbx
    0x259b063: push   rax
    0x259b064: mov    rbx,rdi
    0x259b067: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259b06c: mov    rax,QWORD PTR [rip+0x157d49d]        # 3b18510 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>+0x816e8>
    0x259b073: add    rax,0x10
    0x259b077: mov    QWORD PTR [rbx],rax
    0x259b07a: lea    rdi,[rip+0x904109]        # 2e9f18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a5a>
    0x259b081: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259b086: mov    DWORD PTR [rbx+0x8],eax
    0x259b089: add    rsp,0x8
    0x259b08d: pop    rbx
    0x259b08e: pop    r14
    0x259b090: ret
    0x259b091: mov    r14,rax
    0x259b094: mov    rdi,rbx
    0x259b097: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259b09c: mov    rdi,r14
    0x259b09f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259b060";
}
// XP2 pending 0x259b180
GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::~EffectFactory() {
    /* XP2 assembly
    0x259b180: push   rbx
    0x259b181: mov    rbx,rdi
    0x259b184: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259b189: mov    rdi,rbx
    0x259b18c: pop    rbx
    0x259b18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259b180";
}
// XP2 pending 0x259b1a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::GetTypeId() const {
    /* XP2 assembly
    0x259b1a0: mov    eax,DWORD PTR [rdi+0x8]
    0x259b1a3: ret
    */
    throw "TODO: reconstruct 0x259b1a0";
}
// XP2 pending 0x259b1b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::GetTypeName() const {
    /* XP2 assembly
    0x259b1b0: lea    rax,[rip+0x903fd3]        # 2e9f18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a5a>
    0x259b1b7: ret
    */
    throw "TODO: reconstruct 0x259b1b0";
}
// XP2 pending 0x259b1c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259b1c0: mov    rdi,rsi
    0x259b1c3: jmp    1e05380 <GameEffects::Effects::AttachUnitModifier::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x259b1c0";
}
// XP2 pending 0x259b1d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259b1d0: mov    al,0x1
    0x259b1d2: ret
    */
    throw "TODO: reconstruct 0x259b1d0";
}
// XP2 pending 0x259b1e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259b1e0: push   r15
    0x259b1e2: push   r14
    0x259b1e4: push   rbx
    0x259b1e5: sub    rsp,0x20
    0x259b1e9: mov    r14,rdx
    0x259b1ec: mov    rbx,rdi
    0x259b1ef: lea    r15,[rsp+0x8]
    0x259b1f4: mov    rdi,r15
    0x259b1f7: call   1e94070 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::Allocator()@plt>
    0x259b1fc: lea    rdi,[rsp+0x10]
    0x259b201: mov    rsi,r15
    0x259b204: call   1f10190 <std::__1::shared_ptr<GameEffects::Effects::AttachUnitModifier> std::__1::shared_ptr<GameEffects::Effects::AttachUnitModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> const&)@plt>
    0x259b209: mov    rdi,QWORD PTR [rsp+0x10]
    0x259b20e: test   rdi,rdi
    0x259b211: je     259b236
    0x259b213: mov    rsi,r14
    0x259b216: call   1f55c90 <GameEffects::Effects::AttachUnitModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259b21b: mov    rax,QWORD PTR [rsp+0x10]
    0x259b220: mov    QWORD PTR [rbx],rax
    0x259b223: mov    rax,QWORD PTR [rsp+0x18]
    0x259b228: mov    QWORD PTR [rbx+0x8],rax
    0x259b22c: xorps  xmm0,xmm0
    0x259b22f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259b234: jmp    259b23c
    0x259b236: xorps  xmm0,xmm0
    0x259b239: movups XMMWORD PTR [rbx],xmm0
    0x259b23c: lea    rdi,[rsp+0x10]
    0x259b241: call   1f72840 <std::__1::shared_ptr<GameEffects::Effects::AttachUnitModifier>::~shared_ptr()@plt>
    0x259b246: lea    rdi,[rsp+0x8]
    0x259b24b: call   1eb6490 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::~Allocator()@plt>
    0x259b250: mov    rax,rbx
    0x259b253: add    rsp,0x20
    0x259b257: pop    rbx
    0x259b258: pop    r14
    0x259b25a: pop    r15
    0x259b25c: ret
    0x259b25d: mov    rbx,rax
    0x259b260: lea    rdi,[rsp+0x10]
    0x259b265: call   1f72840 <std::__1::shared_ptr<GameEffects::Effects::AttachUnitModifier>::~shared_ptr()@plt>
    0x259b26a: jmp    259b26f
    0x259b26c: mov    rbx,rax
    0x259b26f: lea    rdi,[rsp+0x8]
    0x259b274: call   1eb6490 <GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::~Allocator()@plt>
    0x259b279: mov    rdi,rbx
    0x259b27c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259b1e0";
}
// XP2 pending 0x259b290
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259b290: xor    eax,eax
    0x259b292: cmp    QWORD PTR [rsi],0x0
    0x259b296: sete   al
    0x259b299: lea    eax,[rax+rax*4]
    0x259b29c: ret
    */
    throw "TODO: reconstruct 0x259b290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>
// XP2 pending 0x24d1040
GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::EffectFactory() {
    /* XP2 assembly
    0x24d1040: push   r14
    0x24d1042: push   rbx
    0x24d1043: push   rax
    0x24d1044: mov    rbx,rdi
    0x24d1047: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d104c: mov    rax,QWORD PTR [rip+0x16414dd]        # 3b12530 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>+0x90908>
    0x24d1053: add    rax,0x10
    0x24d1057: mov    QWORD PTR [rbx],rax
    0x24d105a: lea    rdi,[rip+0x9c874c]        # 2e997ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x407d>
    0x24d1061: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d1066: mov    DWORD PTR [rbx+0x8],eax
    0x24d1069: add    rsp,0x8
    0x24d106d: pop    rbx
    0x24d106e: pop    r14
    0x24d1070: ret
    0x24d1071: mov    r14,rax
    0x24d1074: mov    rdi,rbx
    0x24d1077: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d107c: mov    rdi,r14
    0x24d107f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d1040";
}
// XP2 pending 0x24d1160
GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::~EffectFactory() {
    /* XP2 assembly
    0x24d1160: push   rbx
    0x24d1161: mov    rbx,rdi
    0x24d1164: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d1169: mov    rdi,rbx
    0x24d116c: pop    rbx
    0x24d116d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d1160";
}
// XP2 pending 0x24d1180
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::GetTypeId() const {
    /* XP2 assembly
    0x24d1180: mov    eax,DWORD PTR [rdi+0x8]
    0x24d1183: ret
    */
    throw "TODO: reconstruct 0x24d1180";
}
// XP2 pending 0x24d1190
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::GetTypeName() const {
    /* XP2 assembly
    0x24d1190: lea    rax,[rip+0x9c8616]        # 2e997ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x407d>
    0x24d1197: ret
    */
    throw "TODO: reconstruct 0x24d1190";
}
// XP2 pending 0x24d11a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d11a0: ret
    */
    throw "TODO: reconstruct 0x24d11a0";
}
// XP2 pending 0x24d11b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d11b0: mov    al,0x1
    0x24d11b2: ret
    */
    throw "TODO: reconstruct 0x24d11b0";
}
// XP2 pending 0x24d11c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d11c0: push   r15
    0x24d11c2: push   r14
    0x24d11c4: push   rbx
    0x24d11c5: sub    rsp,0x20
    0x24d11c9: mov    r14,rdx
    0x24d11cc: mov    rbx,rdi
    0x24d11cf: lea    r15,[rsp+0x8]
    0x24d11d4: mov    rdi,r15
    0x24d11d7: call   1eff1e0 <GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::Allocator()@plt>
    0x24d11dc: lea    rdi,[rsp+0x10]
    0x24d11e1: mov    rsi,r15
    0x24d11e4: call   1ed68e0 <std::__1::shared_ptr<GameEffects::Effects::BecomeCitySuzerain> std::__1::shared_ptr<GameEffects::Effects::BecomeCitySuzerain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>>(GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> const&)@plt>
    0x24d11e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d11ee: test   rdi,rdi
    0x24d11f1: je     24d1216
    0x24d11f3: mov    rsi,r14
    0x24d11f6: call   1e1fa60 <GameEffects::Effects::BecomeCitySuzerain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d11fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24d1200: mov    QWORD PTR [rbx],rax
    0x24d1203: mov    rax,QWORD PTR [rsp+0x18]
    0x24d1208: mov    QWORD PTR [rbx+0x8],rax
    0x24d120c: xorps  xmm0,xmm0
    0x24d120f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d1214: jmp    24d121c
    0x24d1216: xorps  xmm0,xmm0
    0x24d1219: movups XMMWORD PTR [rbx],xmm0
    0x24d121c: lea    rdi,[rsp+0x10]
    0x24d1221: call   1e05750 <std::__1::shared_ptr<GameEffects::Effects::BecomeCitySuzerain>::~shared_ptr()@plt>
    0x24d1226: lea    rdi,[rsp+0x8]
    0x24d122b: call   1f668f0 <GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::~Allocator()@plt>
    0x24d1230: mov    rax,rbx
    0x24d1233: add    rsp,0x20
    0x24d1237: pop    rbx
    0x24d1238: pop    r14
    0x24d123a: pop    r15
    0x24d123c: ret
    0x24d123d: mov    rbx,rax
    0x24d1240: lea    rdi,[rsp+0x10]
    0x24d1245: call   1e05750 <std::__1::shared_ptr<GameEffects::Effects::BecomeCitySuzerain>::~shared_ptr()@plt>
    0x24d124a: jmp    24d124f
    0x24d124c: mov    rbx,rax
    0x24d124f: lea    rdi,[rsp+0x8]
    0x24d1254: call   1f668f0 <GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::~Allocator()@plt>
    0x24d1259: mov    rdi,rbx
    0x24d125c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d11c0";
}
// XP2 pending 0x24d1270
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d1270: xor    eax,eax
    0x24d1272: cmp    QWORD PTR [rsi],0x0
    0x24d1276: sete   al
    0x24d1279: lea    eax,[rax+rax*4]
    0x24d127c: ret
    */
    throw "TODO: reconstruct 0x24d1270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>
// XP2 pending 0x2617a60
GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::EffectFactory() {
    /* XP2 assembly
    0x2617a60: push   r14
    0x2617a62: push   rbx
    0x2617a63: push   rax
    0x2617a64: mov    rbx,rdi
    0x2617a67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2617a6c: mov    rax,QWORD PTR [rip+0x14fe155]        # 3b15bc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>+0x711d0>
    0x2617a73: add    rax,0x10
    0x2617a77: mov    QWORD PTR [rbx],rax
    0x2617a7a: lea    rdi,[rip+0x88c6ca]        # 2ea414b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea1b>
    0x2617a81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2617a86: mov    DWORD PTR [rbx+0x8],eax
    0x2617a89: add    rsp,0x8
    0x2617a8d: pop    rbx
    0x2617a8e: pop    r14
    0x2617a90: ret
    0x2617a91: mov    r14,rax
    0x2617a94: mov    rdi,rbx
    0x2617a97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2617a9c: mov    rdi,r14
    0x2617a9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2617a60";
}
// XP2 pending 0x2617b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::~EffectFactory() {
    /* XP2 assembly
    0x2617b80: push   rbx
    0x2617b81: mov    rbx,rdi
    0x2617b84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2617b89: mov    rdi,rbx
    0x2617b8c: pop    rbx
    0x2617b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2617b80";
}
// XP2 pending 0x2617ba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::GetTypeId() const {
    /* XP2 assembly
    0x2617ba0: mov    eax,DWORD PTR [rdi+0x8]
    0x2617ba3: ret
    */
    throw "TODO: reconstruct 0x2617ba0";
}
// XP2 pending 0x2617bb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::GetTypeName() const {
    /* XP2 assembly
    0x2617bb0: lea    rax,[rip+0x88c594]        # 2ea414b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea1b>
    0x2617bb7: ret
    */
    throw "TODO: reconstruct 0x2617bb0";
}
// XP2 pending 0x2617bc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2617bc0: ret
    */
    throw "TODO: reconstruct 0x2617bc0";
}
// XP2 pending 0x2617bd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2617bd0: mov    al,0x1
    0x2617bd2: ret
    */
    throw "TODO: reconstruct 0x2617bd0";
}
// XP2 pending 0x2617be0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2617be0: push   r15
    0x2617be2: push   r14
    0x2617be4: push   rbx
    0x2617be5: sub    rsp,0x20
    0x2617be9: mov    r14,rdx
    0x2617bec: mov    rbx,rdi
    0x2617bef: lea    r15,[rsp+0x8]
    0x2617bf4: mov    rdi,r15
    0x2617bf7: call   1f22070 <GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::Allocator()@plt>
    0x2617bfc: lea    rdi,[rsp+0x10]
    0x2617c01: mov    rsi,r15
    0x2617c04: call   1f7b750 <std::__1::shared_ptr<GameEffects::Effects::ChangeUnitOperationAvailable> std::__1::shared_ptr<GameEffects::Effects::ChangeUnitOperationAvailable>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>>(GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> const&)@plt>
    0x2617c09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2617c0e: test   rdi,rdi
    0x2617c11: je     2617c36
    0x2617c13: mov    rsi,r14
    0x2617c16: call   1f7c5f0 <GameEffects::Effects::ChangeUnitOperationAvailable::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2617c1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2617c20: mov    QWORD PTR [rbx],rax
    0x2617c23: mov    rax,QWORD PTR [rsp+0x18]
    0x2617c28: mov    QWORD PTR [rbx+0x8],rax
    0x2617c2c: xorps  xmm0,xmm0
    0x2617c2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2617c34: jmp    2617c3c
    0x2617c36: xorps  xmm0,xmm0
    0x2617c39: movups XMMWORD PTR [rbx],xmm0
    0x2617c3c: lea    rdi,[rsp+0x10]
    0x2617c41: call   1ea76f0 <std::__1::shared_ptr<GameEffects::Effects::ChangeUnitOperationAvailable>::~shared_ptr()@plt>
    0x2617c46: lea    rdi,[rsp+0x8]
    0x2617c4b: call   1faabe0 <GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::~Allocator()@plt>
    0x2617c50: mov    rax,rbx
    0x2617c53: add    rsp,0x20
    0x2617c57: pop    rbx
    0x2617c58: pop    r14
    0x2617c5a: pop    r15
    0x2617c5c: ret
    0x2617c5d: mov    rbx,rax
    0x2617c60: lea    rdi,[rsp+0x10]
    0x2617c65: call   1ea76f0 <std::__1::shared_ptr<GameEffects::Effects::ChangeUnitOperationAvailable>::~shared_ptr()@plt>
    0x2617c6a: jmp    2617c6f
    0x2617c6c: mov    rbx,rax
    0x2617c6f: lea    rdi,[rsp+0x8]
    0x2617c74: call   1faabe0 <GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::~Allocator()@plt>
    0x2617c79: mov    rdi,rbx
    0x2617c7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2617be0";
}
// XP2 pending 0x2617c90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::ChangeUnitOperationAvailable>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2617c90: xor    eax,eax
    0x2617c92: cmp    QWORD PTR [rsi],0x0
    0x2617c96: sete   al
    0x2617c99: lea    eax,[rax+rax*4]
    0x2617c9c: ret
    */
    throw "TODO: reconstruct 0x2617c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>
// XP2 pending 0x24d15c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x24d15c0: push   r14
    0x24d15c2: push   rbx
    0x24d15c3: push   rax
    0x24d15c4: mov    rbx,rdi
    0x24d15c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d15cc: mov    rax,QWORD PTR [rip+0x163a47d]        # 3b0ba50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>+0x89d68>
    0x24d15d3: add    rax,0x10
    0x24d15d7: mov    QWORD PTR [rbx],rax
    0x24d15da: lea    rdi,[rip+0x9c81f5]        # 2e997d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40a6>
    0x24d15e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d15e6: mov    DWORD PTR [rbx+0x8],eax
    0x24d15e9: add    rsp,0x8
    0x24d15ed: pop    rbx
    0x24d15ee: pop    r14
    0x24d15f0: ret
    0x24d15f1: mov    r14,rax
    0x24d15f4: mov    rdi,rbx
    0x24d15f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d15fc: mov    rdi,r14
    0x24d15ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d15c0";
}
// XP2 pending 0x24d16e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x24d16e0: push   rbx
    0x24d16e1: mov    rbx,rdi
    0x24d16e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d16e9: mov    rdi,rbx
    0x24d16ec: pop    rbx
    0x24d16ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d16e0";
}
// XP2 pending 0x24d1700
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x24d1700: mov    eax,DWORD PTR [rdi+0x8]
    0x24d1703: ret
    */
    throw "TODO: reconstruct 0x24d1700";
}
// XP2 pending 0x24d1710
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x24d1710: lea    rax,[rip+0x9c80bf]        # 2e997d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40a6>
    0x24d1717: ret
    */
    throw "TODO: reconstruct 0x24d1710";
}
// XP2 pending 0x24d1720
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d1720: mov    rdi,rsi
    0x24d1723: jmp    1e081a0 <GameEffects::Effects::CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24d1720";
}
// XP2 pending 0x24d1730
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d1730: mov    al,0x1
    0x24d1732: ret
    */
    throw "TODO: reconstruct 0x24d1730";
}
// XP2 pending 0x24d1740
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d1740: push   r15
    0x24d1742: push   r14
    0x24d1744: push   rbx
    0x24d1745: sub    rsp,0x20
    0x24d1749: mov    r14,rdx
    0x24d174c: mov    rbx,rdi
    0x24d174f: lea    r15,[rsp+0x8]
    0x24d1754: mov    rdi,r15
    0x24d1757: call   1e7a060 <GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::Allocator()@plt>
    0x24d175c: lea    rdi,[rsp+0x10]
    0x24d1761: mov    rsi,r15
    0x24d1764: call   1f4f4c0 <std::__1::shared_ptr<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> std::__1::shared_ptr<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> const&)@plt>
    0x24d1769: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d176e: test   rdi,rdi
    0x24d1771: je     24d1796
    0x24d1773: mov    rsi,r14
    0x24d1776: call   1e60820 <GameEffects::Effects::CityAdjustBuildingFeatureYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d177b: mov    rax,QWORD PTR [rsp+0x10]
    0x24d1780: mov    QWORD PTR [rbx],rax
    0x24d1783: mov    rax,QWORD PTR [rsp+0x18]
    0x24d1788: mov    QWORD PTR [rbx+0x8],rax
    0x24d178c: xorps  xmm0,xmm0
    0x24d178f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d1794: jmp    24d179c
    0x24d1796: xorps  xmm0,xmm0
    0x24d1799: movups XMMWORD PTR [rbx],xmm0
    0x24d179c: lea    rdi,[rsp+0x10]
    0x24d17a1: call   1ee5de0 <std::__1::shared_ptr<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~shared_ptr()@plt>
    0x24d17a6: lea    rdi,[rsp+0x8]
    0x24d17ab: call   1e692e0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~Allocator()@plt>
    0x24d17b0: mov    rax,rbx
    0x24d17b3: add    rsp,0x20
    0x24d17b7: pop    rbx
    0x24d17b8: pop    r14
    0x24d17ba: pop    r15
    0x24d17bc: ret
    0x24d17bd: mov    rbx,rax
    0x24d17c0: lea    rdi,[rsp+0x10]
    0x24d17c5: call   1ee5de0 <std::__1::shared_ptr<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~shared_ptr()@plt>
    0x24d17ca: jmp    24d17cf
    0x24d17cc: mov    rbx,rax
    0x24d17cf: lea    rdi,[rsp+0x8]
    0x24d17d4: call   1e692e0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::~Allocator()@plt>
    0x24d17d9: mov    rdi,rbx
    0x24d17dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d1740";
}
// XP2 pending 0x24d17f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d17f0: xor    eax,eax
    0x24d17f2: cmp    QWORD PTR [rsi],0x0
    0x24d17f6: sete   al
    0x24d17f9: lea    eax,[rax+rax*4]
    0x24d17fc: ret
    */
    throw "TODO: reconstruct 0x24d17f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>
// XP2 pending 0x24d1b20
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::EffectFactory() {
    /* XP2 assembly
    0x24d1b20: push   r14
    0x24d1b22: push   rbx
    0x24d1b23: push   rax
    0x24d1b24: mov    rbx,rdi
    0x24d1b27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d1b2c: mov    rax,QWORD PTR [rip+0x163b4ed]        # 3b0d020 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>+0x8b278>
    0x24d1b33: add    rax,0x10
    0x24d1b37: mov    QWORD PTR [rbx],rax
    0x24d1b3a: lea    rdi,[rip+0x941c0d]        # 2e1374e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c9e>
    0x24d1b41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d1b46: mov    DWORD PTR [rbx+0x8],eax
    0x24d1b49: add    rsp,0x8
    0x24d1b4d: pop    rbx
    0x24d1b4e: pop    r14
    0x24d1b50: ret
    0x24d1b51: mov    r14,rax
    0x24d1b54: mov    rdi,rbx
    0x24d1b57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d1b5c: mov    rdi,r14
    0x24d1b5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d1b20";
}
// XP2 pending 0x24d1c40
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::~EffectFactory() {
    /* XP2 assembly
    0x24d1c40: push   rbx
    0x24d1c41: mov    rbx,rdi
    0x24d1c44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d1c49: mov    rdi,rbx
    0x24d1c4c: pop    rbx
    0x24d1c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d1c40";
}
// XP2 pending 0x24d1c60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::GetTypeId() const {
    /* XP2 assembly
    0x24d1c60: mov    eax,DWORD PTR [rdi+0x8]
    0x24d1c63: ret
    */
    throw "TODO: reconstruct 0x24d1c60";
}
// XP2 pending 0x24d1c70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::GetTypeName() const {
    /* XP2 assembly
    0x24d1c70: lea    rax,[rip+0x941ad7]        # 2e1374e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c9e>
    0x24d1c77: ret
    */
    throw "TODO: reconstruct 0x24d1c70";
}
// XP2 pending 0x24d1c80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d1c80: mov    rdi,rsi
    0x24d1c83: jmp    1e7aa50 <GameEffects::Effects::CityGrantHero::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24d1c80";
}
// XP2 pending 0x24d1c90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d1c90: mov    al,0x1
    0x24d1c92: ret
    */
    throw "TODO: reconstruct 0x24d1c90";
}
// XP2 pending 0x24d1ca0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d1ca0: push   r15
    0x24d1ca2: push   r14
    0x24d1ca4: push   rbx
    0x24d1ca5: sub    rsp,0x20
    0x24d1ca9: mov    r14,rdx
    0x24d1cac: mov    rbx,rdi
    0x24d1caf: lea    r15,[rsp+0x8]
    0x24d1cb4: mov    rdi,r15
    0x24d1cb7: call   1eba940 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>::Allocator()@plt>
    0x24d1cbc: lea    rdi,[rsp+0x10]
    0x24d1cc1: mov    rsi,r15
    0x24d1cc4: call   1e77110 <std::__1::shared_ptr<GameEffects::Effects::CityGrantHero> std::__1::shared_ptr<GameEffects::Effects::CityGrantHero>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> const&)@plt>
    0x24d1cc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d1cce: test   rdi,rdi
    0x24d1cd1: je     24d1cf6
    0x24d1cd3: mov    rsi,r14
    0x24d1cd6: call   1ee8760 <GameEffects::Effects::CityGrantHero::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d1cdb: mov    rax,QWORD PTR [rsp+0x10]
    0x24d1ce0: mov    QWORD PTR [rbx],rax
    0x24d1ce3: mov    rax,QWORD PTR [rsp+0x18]
    0x24d1ce8: mov    QWORD PTR [rbx+0x8],rax
    0x24d1cec: xorps  xmm0,xmm0
    0x24d1cef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d1cf4: jmp    24d1cfc
    0x24d1cf6: xorps  xmm0,xmm0
    0x24d1cf9: movups XMMWORD PTR [rbx],xmm0
    0x24d1cfc: lea    rdi,[rsp+0x10]
    0x24d1d01: call   1e48ff0 <std::__1::shared_ptr<GameEffects::Effects::CityGrantHero>::~shared_ptr()@plt>
    0x24d1d06: lea    rdi,[rsp+0x8]
    0x24d1d0b: call   1f58980 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>::~Allocator()@plt>
    0x24d1d10: mov    rax,rbx
    0x24d1d13: add    rsp,0x20
    0x24d1d17: pop    rbx
    0x24d1d18: pop    r14
    0x24d1d1a: pop    r15
    0x24d1d1c: ret
    0x24d1d1d: mov    rbx,rax
    0x24d1d20: lea    rdi,[rsp+0x10]
    0x24d1d25: call   1e48ff0 <std::__1::shared_ptr<GameEffects::Effects::CityGrantHero>::~shared_ptr()@plt>
    0x24d1d2a: jmp    24d1d2f
    0x24d1d2c: mov    rbx,rax
    0x24d1d2f: lea    rdi,[rsp+0x8]
    0x24d1d34: call   1f58980 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>::~Allocator()@plt>
    0x24d1d39: mov    rdi,rbx
    0x24d1d3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d1ca0";
}
// XP2 pending 0x24d1d50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d1d50: xor    eax,eax
    0x24d1d52: cmp    QWORD PTR [rsi],0x0
    0x24d1d56: sete   al
    0x24d1d59: lea    eax,[rax+rax*4]
    0x24d1d5c: ret
    */
    throw "TODO: reconstruct 0x24d1d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>
// XP2 pending 0x24d2080
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::EffectFactory() {
    /* XP2 assembly
    0x24d2080: push   r14
    0x24d2082: push   rbx
    0x24d2083: push   rax
    0x24d2084: mov    rbx,rdi
    0x24d2087: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d208c: mov    rax,QWORD PTR [rip+0x1649cf5]        # 3b1bd88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>+0x99f20>
    0x24d2093: add    rax,0x10
    0x24d2097: mov    QWORD PTR [rbx],rax
    0x24d209a: lea    rdi,[rip+0x9c77ed]        # 2e9988e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x415e>
    0x24d20a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d20a6: mov    DWORD PTR [rbx+0x8],eax
    0x24d20a9: add    rsp,0x8
    0x24d20ad: pop    rbx
    0x24d20ae: pop    r14
    0x24d20b0: ret
    0x24d20b1: mov    r14,rax
    0x24d20b4: mov    rdi,rbx
    0x24d20b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d20bc: mov    rdi,r14
    0x24d20bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d2080";
}
// XP2 pending 0x24d21a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::~EffectFactory() {
    /* XP2 assembly
    0x24d21a0: push   rbx
    0x24d21a1: mov    rbx,rdi
    0x24d21a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d21a9: mov    rdi,rbx
    0x24d21ac: pop    rbx
    0x24d21ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d21a0";
}
// XP2 pending 0x24d21c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::GetTypeId() const {
    /* XP2 assembly
    0x24d21c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d21c3: ret
    */
    throw "TODO: reconstruct 0x24d21c0";
}
// XP2 pending 0x24d21d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::GetTypeName() const {
    /* XP2 assembly
    0x24d21d0: lea    rax,[rip+0x9c76b7]        # 2e9988e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x415e>
    0x24d21d7: ret
    */
    throw "TODO: reconstruct 0x24d21d0";
}
// XP2 pending 0x24d21e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d21e0: mov    rdi,rsi
    0x24d21e3: jmp    1f910f0 <GameEffects::Effects::CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24d21e0";
}
// XP2 pending 0x24d21f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d21f0: mov    al,0x1
    0x24d21f2: ret
    */
    throw "TODO: reconstruct 0x24d21f0";
}
// XP2 pending 0x24d2200
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d2200: push   r15
    0x24d2202: push   r14
    0x24d2204: push   rbx
    0x24d2205: sub    rsp,0x20
    0x24d2209: mov    r14,rdx
    0x24d220c: mov    rbx,rdi
    0x24d220f: lea    r15,[rsp+0x8]
    0x24d2214: mov    rdi,r15
    0x24d2217: call   1f535b0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::Allocator()@plt>
    0x24d221c: lea    rdi,[rsp+0x10]
    0x24d2221: mov    rsi,r15
    0x24d2224: call   1e65440 <std::__1::shared_ptr<GameEffects::Effects::CityGrantRandomResourceProduct> std::__1::shared_ptr<GameEffects::Effects::CityGrantRandomResourceProduct>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> const&)@plt>
    0x24d2229: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d222e: test   rdi,rdi
    0x24d2231: je     24d2256
    0x24d2233: mov    rsi,r14
    0x24d2236: call   1f2f950 <GameEffects::Effects::CityGrantRandomResourceProduct::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d223b: mov    rax,QWORD PTR [rsp+0x10]
    0x24d2240: mov    QWORD PTR [rbx],rax
    0x24d2243: mov    rax,QWORD PTR [rsp+0x18]
    0x24d2248: mov    QWORD PTR [rbx+0x8],rax
    0x24d224c: xorps  xmm0,xmm0
    0x24d224f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d2254: jmp    24d225c
    0x24d2256: xorps  xmm0,xmm0
    0x24d2259: movups XMMWORD PTR [rbx],xmm0
    0x24d225c: lea    rdi,[rsp+0x10]
    0x24d2261: call   1e9d080 <std::__1::shared_ptr<GameEffects::Effects::CityGrantRandomResourceProduct>::~shared_ptr()@plt>
    0x24d2266: lea    rdi,[rsp+0x8]
    0x24d226b: call   1f809e0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::~Allocator()@plt>
    0x24d2270: mov    rax,rbx
    0x24d2273: add    rsp,0x20
    0x24d2277: pop    rbx
    0x24d2278: pop    r14
    0x24d227a: pop    r15
    0x24d227c: ret
    0x24d227d: mov    rbx,rax
    0x24d2280: lea    rdi,[rsp+0x10]
    0x24d2285: call   1e9d080 <std::__1::shared_ptr<GameEffects::Effects::CityGrantRandomResourceProduct>::~shared_ptr()@plt>
    0x24d228a: jmp    24d228f
    0x24d228c: mov    rbx,rax
    0x24d228f: lea    rdi,[rsp+0x8]
    0x24d2294: call   1f809e0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::~Allocator()@plt>
    0x24d2299: mov    rdi,rbx
    0x24d229c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d2200";
}
// XP2 pending 0x24d22b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d22b0: xor    eax,eax
    0x24d22b2: cmp    QWORD PTR [rsi],0x0
    0x24d22b6: sete   al
    0x24d22b9: lea    eax,[rax+rax*4]
    0x24d22bc: ret
    */
    throw "TODO: reconstruct 0x24d22b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>
// XP2 pending 0x24d25e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::EffectFactory() {
    /* XP2 assembly
    0x24d25e0: push   r14
    0x24d25e2: push   rbx
    0x24d25e3: push   rax
    0x24d25e4: mov    rbx,rdi
    0x24d25e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d25ec: mov    rax,QWORD PTR [rip+0x164493d]        # 3b16f30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>+0x95008>
    0x24d25f3: add    rax,0x10
    0x24d25f7: mov    QWORD PTR [rbx],rax
    0x24d25fa: lea    rdi,[rip+0x9c72e6]        # 2e998e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41b7>
    0x24d2601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d2606: mov    DWORD PTR [rbx+0x8],eax
    0x24d2609: add    rsp,0x8
    0x24d260d: pop    rbx
    0x24d260e: pop    r14
    0x24d2610: ret
    0x24d2611: mov    r14,rax
    0x24d2614: mov    rdi,rbx
    0x24d2617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d261c: mov    rdi,r14
    0x24d261f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d25e0";
}
// XP2 pending 0x24d2700
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::~EffectFactory() {
    /* XP2 assembly
    0x24d2700: push   rbx
    0x24d2701: mov    rbx,rdi
    0x24d2704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d2709: mov    rdi,rbx
    0x24d270c: pop    rbx
    0x24d270d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d2700";
}
// XP2 pending 0x24d2720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::GetTypeId() const {
    /* XP2 assembly
    0x24d2720: mov    eax,DWORD PTR [rdi+0x8]
    0x24d2723: ret
    */
    throw "TODO: reconstruct 0x24d2720";
}
// XP2 pending 0x24d2730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::GetTypeName() const {
    /* XP2 assembly
    0x24d2730: lea    rax,[rip+0x9c71b0]        # 2e998e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41b7>
    0x24d2737: ret
    */
    throw "TODO: reconstruct 0x24d2730";
}
// XP2 pending 0x24d2740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d2740: ret
    */
    throw "TODO: reconstruct 0x24d2740";
}
// XP2 pending 0x24d2750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d2750: mov    al,0x1
    0x24d2752: ret
    */
    throw "TODO: reconstruct 0x24d2750";
}
// XP2 pending 0x24d2760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d2760: push   r15
    0x24d2762: push   r14
    0x24d2764: push   rbx
    0x24d2765: sub    rsp,0x20
    0x24d2769: mov    r14,rdx
    0x24d276c: mov    rbx,rdi
    0x24d276f: lea    r15,[rsp+0x8]
    0x24d2774: mov    rdi,r15
    0x24d2777: call   1f037a0 <GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::Allocator()@plt>
    0x24d277c: lea    rdi,[rsp+0x10]
    0x24d2781: mov    rsi,r15
    0x24d2784: call   1fa8300 <std::__1::shared_ptr<GameEffects::Effects::CityLevyUnitsInTerritory> std::__1::shared_ptr<GameEffects::Effects::CityLevyUnitsInTerritory>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> const&)@plt>
    0x24d2789: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d278e: test   rdi,rdi
    0x24d2791: je     24d27b6
    0x24d2793: mov    rsi,r14
    0x24d2796: call   1e0ecd0 <GameEffects::Effects::CityLevyUnitsInTerritory::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d279b: mov    rax,QWORD PTR [rsp+0x10]
    0x24d27a0: mov    QWORD PTR [rbx],rax
    0x24d27a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24d27a8: mov    QWORD PTR [rbx+0x8],rax
    0x24d27ac: xorps  xmm0,xmm0
    0x24d27af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d27b4: jmp    24d27bc
    0x24d27b6: xorps  xmm0,xmm0
    0x24d27b9: movups XMMWORD PTR [rbx],xmm0
    0x24d27bc: lea    rdi,[rsp+0x10]
    0x24d27c1: call   1e28470 <std::__1::shared_ptr<GameEffects::Effects::CityLevyUnitsInTerritory>::~shared_ptr()@plt>
    0x24d27c6: lea    rdi,[rsp+0x8]
    0x24d27cb: call   1e47890 <GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::~Allocator()@plt>
    0x24d27d0: mov    rax,rbx
    0x24d27d3: add    rsp,0x20
    0x24d27d7: pop    rbx
    0x24d27d8: pop    r14
    0x24d27da: pop    r15
    0x24d27dc: ret
    0x24d27dd: mov    rbx,rax
    0x24d27e0: lea    rdi,[rsp+0x10]
    0x24d27e5: call   1e28470 <std::__1::shared_ptr<GameEffects::Effects::CityLevyUnitsInTerritory>::~shared_ptr()@plt>
    0x24d27ea: jmp    24d27ef
    0x24d27ec: mov    rbx,rax
    0x24d27ef: lea    rdi,[rsp+0x8]
    0x24d27f4: call   1e47890 <GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::~Allocator()@plt>
    0x24d27f9: mov    rdi,rbx
    0x24d27fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d2760";
}
// XP2 pending 0x24d2810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityLevyUnitsInTerritory>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d2810: xor    eax,eax
    0x24d2812: cmp    QWORD PTR [rsi],0x0
    0x24d2816: sete   al
    0x24d2819: lea    eax,[rax+rax*4]
    0x24d281c: ret
    */
    throw "TODO: reconstruct 0x24d2810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>
// XP2 pending 0x2617fc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::EffectFactory() {
    /* XP2 assembly
    0x2617fc0: push   r14
    0x2617fc2: push   rbx
    0x2617fc3: push   rax
    0x2617fc4: mov    rbx,rdi
    0x2617fc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2617fcc: mov    rax,QWORD PTR [rip+0x14f2995]        # 3b0a968 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>+0x65eb0>
    0x2617fd3: add    rax,0x10
    0x2617fd7: mov    QWORD PTR [rbx],rax
    0x2617fda: lea    rdi,[rip+0x7fb784]        # 2e13765 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cb5>
    0x2617fe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2617fe6: mov    DWORD PTR [rbx+0x8],eax
    0x2617fe9: add    rsp,0x8
    0x2617fed: pop    rbx
    0x2617fee: pop    r14
    0x2617ff0: ret
    0x2617ff1: mov    r14,rax
    0x2617ff4: mov    rdi,rbx
    0x2617ff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2617ffc: mov    rdi,r14
    0x2617fff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2617fc0";
}
// XP2 pending 0x26180e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::~EffectFactory() {
    /* XP2 assembly
    0x26180e0: push   rbx
    0x26180e1: mov    rbx,rdi
    0x26180e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26180e9: mov    rdi,rbx
    0x26180ec: pop    rbx
    0x26180ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26180e0";
}
// XP2 pending 0x2618100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::GetTypeId() const {
    /* XP2 assembly
    0x2618100: mov    eax,DWORD PTR [rdi+0x8]
    0x2618103: ret
    */
    throw "TODO: reconstruct 0x2618100";
}
// XP2 pending 0x2618110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::GetTypeName() const {
    /* XP2 assembly
    0x2618110: lea    rax,[rip+0x7fb64e]        # 2e13765 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cb5>
    0x2618117: ret
    */
    throw "TODO: reconstruct 0x2618110";
}
// XP2 pending 0x2618120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2618120: ret
    */
    throw "TODO: reconstruct 0x2618120";
}
// XP2 pending 0x2618130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2618130: mov    al,0x1
    0x2618132: ret
    */
    throw "TODO: reconstruct 0x2618130";
}
// XP2 pending 0x2618140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2618140: push   r14
    0x2618142: push   rbx
    0x2618143: sub    rsp,0x28
    0x2618147: mov    rbx,rdi
    0x261814a: lea    r14,[rsp+0x8]
    0x261814f: mov    rdi,r14
    0x2618152: call   1f81560 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRecommissionReactor>::Allocator()@plt>
    0x2618157: lea    rdi,[rsp+0x10]
    0x261815c: mov    rsi,r14
    0x261815f: call   1fb4bd0 <std::__1::shared_ptr<GameEffects::Effects::CityRecommissionReactor> std::__1::shared_ptr<GameEffects::Effects::CityRecommissionReactor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityRecommissionReactor>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityRecommissionReactor> const&)@plt>
    0x2618164: cmp    QWORD PTR [rsp+0x10],0x0
    0x261816a: je     2618187
    0x261816c: mov    rax,QWORD PTR [rsp+0x10]
    0x2618171: mov    QWORD PTR [rbx],rax
    0x2618174: mov    rax,QWORD PTR [rsp+0x18]
    0x2618179: mov    QWORD PTR [rbx+0x8],rax
    0x261817d: xorps  xmm0,xmm0
    0x2618180: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2618185: jmp    261818d
    0x2618187: xorps  xmm0,xmm0
    0x261818a: movups XMMWORD PTR [rbx],xmm0
    0x261818d: lea    rdi,[rsp+0x10]
    0x2618192: call   1f616e0 <std::__1::shared_ptr<GameEffects::Effects::CityRecommissionReactor>::~shared_ptr()@plt>
    0x2618197: lea    rdi,[rsp+0x8]
    0x261819c: call   1e08590 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRecommissionReactor>::~Allocator()@plt>
    0x26181a1: mov    rax,rbx
    0x26181a4: add    rsp,0x28
    0x26181a8: pop    rbx
    0x26181a9: pop    r14
    0x26181ab: ret
    0x26181ac: mov    rbx,rax
    0x26181af: lea    rdi,[rsp+0x8]
    0x26181b4: call   1e08590 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRecommissionReactor>::~Allocator()@plt>
    0x26181b9: mov    rdi,rbx
    0x26181bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2618140";
}
// XP2 pending 0x26181d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26181d0: xor    eax,eax
    0x26181d2: cmp    QWORD PTR [rsi],0x0
    0x26181d6: sete   al
    0x26181d9: lea    eax,[rax+rax*4]
    0x26181dc: ret
    */
    throw "TODO: reconstruct 0x26181d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>
// XP2 pending 0x24d2f10
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::EffectFactory() {
    /* XP2 assembly
    0x24d2f10: push   r14
    0x24d2f12: push   rbx
    0x24d2f13: push   rax
    0x24d2f14: mov    rbx,rdi
    0x24d2f17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d2f1c: mov    rax,QWORD PTR [rip+0x164222d]        # 3b15150 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>+0x93168>
    0x24d2f23: add    rax,0x10
    0x24d2f27: mov    QWORD PTR [rbx],rax
    0x24d2f2a: lea    rdi,[rip+0x9c69da]        # 2e9990b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41db>
    0x24d2f31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d2f36: mov    DWORD PTR [rbx+0x8],eax
    0x24d2f39: add    rsp,0x8
    0x24d2f3d: pop    rbx
    0x24d2f3e: pop    r14
    0x24d2f40: ret
    0x24d2f41: mov    r14,rax
    0x24d2f44: mov    rdi,rbx
    0x24d2f47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d2f4c: mov    rdi,r14
    0x24d2f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d2f10";
}
// XP2 pending 0x24d3030
GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::~EffectFactory() {
    /* XP2 assembly
    0x24d3030: push   rbx
    0x24d3031: mov    rbx,rdi
    0x24d3034: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d3039: mov    rdi,rbx
    0x24d303c: pop    rbx
    0x24d303d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d3030";
}
// XP2 pending 0x24d3050
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::GetTypeId() const {
    /* XP2 assembly
    0x24d3050: mov    eax,DWORD PTR [rdi+0x8]
    0x24d3053: ret
    */
    throw "TODO: reconstruct 0x24d3050";
}
// XP2 pending 0x24d3060
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::GetTypeName() const {
    /* XP2 assembly
    0x24d3060: lea    rax,[rip+0x9c68a4]        # 2e9990b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41db>
    0x24d3067: ret
    */
    throw "TODO: reconstruct 0x24d3060";
}
// XP2 pending 0x24d3070
void GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d3070: ret
    */
    throw "TODO: reconstruct 0x24d3070";
}
// XP2 pending 0x24d3080
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d3080: mov    al,0x1
    0x24d3082: ret
    */
    throw "TODO: reconstruct 0x24d3080";
}
// XP2 pending 0x24d3090
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d3090: push   r15
    0x24d3092: push   r14
    0x24d3094: push   rbx
    0x24d3095: sub    rsp,0x20
    0x24d3099: mov    r14,rdx
    0x24d309c: mov    rbx,rdi
    0x24d309f: lea    r15,[rsp+0x8]
    0x24d30a4: mov    rdi,r15
    0x24d30a7: call   1e12660 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRemoveOtherReligions>::Allocator()@plt>
    0x24d30ac: lea    rdi,[rsp+0x10]
    0x24d30b1: mov    rsi,r15
    0x24d30b4: call   1e1be80 <std::__1::shared_ptr<GameEffects::Effects::CityRemoveOtherReligions> std::__1::shared_ptr<GameEffects::Effects::CityRemoveOtherReligions>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::CityRemoveOtherReligions>>(GameEffects::Memory::Allocator<GameEffects::Effects::CityRemoveOtherReligions> const&)@plt>
    0x24d30b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d30be: test   rdi,rdi
    0x24d30c1: je     24d30e6
    0x24d30c3: mov    rsi,r14
    0x24d30c6: call   1f99f40 <GameEffects::Effects::CityRemoveOtherReligions::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d30cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24d30d0: mov    QWORD PTR [rbx],rax
    0x24d30d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24d30d8: mov    QWORD PTR [rbx+0x8],rax
    0x24d30dc: xorps  xmm0,xmm0
    0x24d30df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d30e4: jmp    24d30ec
    0x24d30e6: xorps  xmm0,xmm0
    0x24d30e9: movups XMMWORD PTR [rbx],xmm0
    0x24d30ec: lea    rdi,[rsp+0x10]
    0x24d30f1: call   1fa10e0 <std::__1::shared_ptr<GameEffects::Effects::CityRemoveOtherReligions>::~shared_ptr()@plt>
    0x24d30f6: lea    rdi,[rsp+0x8]
    0x24d30fb: call   1fa8480 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRemoveOtherReligions>::~Allocator()@plt>
    0x24d3100: mov    rax,rbx
    0x24d3103: add    rsp,0x20
    0x24d3107: pop    rbx
    0x24d3108: pop    r14
    0x24d310a: pop    r15
    0x24d310c: ret
    0x24d310d: mov    rbx,rax
    0x24d3110: lea    rdi,[rsp+0x10]
    0x24d3115: call   1fa10e0 <std::__1::shared_ptr<GameEffects::Effects::CityRemoveOtherReligions>::~shared_ptr()@plt>
    0x24d311a: jmp    24d311f
    0x24d311c: mov    rbx,rax
    0x24d311f: lea    rdi,[rsp+0x8]
    0x24d3124: call   1fa8480 <GameEffects::Memory::Allocator<GameEffects::Effects::CityRemoveOtherReligions>::~Allocator()@plt>
    0x24d3129: mov    rdi,rbx
    0x24d312c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d3090";
}
// XP2 pending 0x24d3140
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRemoveOtherReligions>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d3140: xor    eax,eax
    0x24d3142: cmp    QWORD PTR [rsi],0x0
    0x24d3146: sete   al
    0x24d3149: lea    eax,[rax+rax*4]
    0x24d314c: ret
    */
    throw "TODO: reconstruct 0x24d3140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>
// XP2 pending 0x24d4010
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::EffectFactory() {
    /* XP2 assembly
    0x24d4010: push   r14
    0x24d4012: push   rbx
    0x24d4013: push   rax
    0x24d4014: mov    rbx,rdi
    0x24d4017: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d401c: mov    rax,QWORD PTR [rip+0x164385d]        # 3b17880 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>+0x95658>
    0x24d4023: add    rax,0x10
    0x24d4027: mov    QWORD PTR [rbx],rax
    0x24d402a: lea    rdi,[rip+0x9c5a89]        # 2e99aba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x438a>
    0x24d4031: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d4036: mov    DWORD PTR [rbx+0x8],eax
    0x24d4039: add    rsp,0x8
    0x24d403d: pop    rbx
    0x24d403e: pop    r14
    0x24d4040: ret
    0x24d4041: mov    r14,rax
    0x24d4044: mov    rdi,rbx
    0x24d4047: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d404c: mov    rdi,r14
    0x24d404f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d4010";
}
// XP2 pending 0x24d4130
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::~EffectFactory() {
    /* XP2 assembly
    0x24d4130: push   rbx
    0x24d4131: mov    rbx,rdi
    0x24d4134: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d4139: mov    rdi,rbx
    0x24d413c: pop    rbx
    0x24d413d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d4130";
}
// XP2 pending 0x24d4150
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::GetTypeId() const {
    /* XP2 assembly
    0x24d4150: mov    eax,DWORD PTR [rdi+0x8]
    0x24d4153: ret
    */
    throw "TODO: reconstruct 0x24d4150";
}
// XP2 pending 0x24d4160
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::GetTypeName() const {
    /* XP2 assembly
    0x24d4160: lea    rax,[rip+0x9c5953]        # 2e99aba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x438a>
    0x24d4167: ret
    */
    throw "TODO: reconstruct 0x24d4160";
}
// XP2 pending 0x24d4170
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d4170: ret
    */
    throw "TODO: reconstruct 0x24d4170";
}
// XP2 pending 0x24d4180
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d4180: mov    al,0x1
    0x24d4182: ret
    */
    throw "TODO: reconstruct 0x24d4180";
}
// XP2 pending 0x24d4190
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d4190: push   r15
    0x24d4192: push   r14
    0x24d4194: push   rbx
    0x24d4195: sub    rsp,0x20
    0x24d4199: mov    r14,rdx
    0x24d419c: mov    r15,rdi
    0x24d419f: lea    rbx,[rsp+0x8]
    0x24d41a4: mov    rdi,rbx
    0x24d41a7: call   1ef5d10 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::Allocator()@plt>
    0x24d41ac: lea    rdi,[rsp+0x10]
    0x24d41b1: mov    rsi,rbx
    0x24d41b4: call   1f9c500 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy> const&)@plt>
    0x24d41b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d41be: test   rdi,rdi
    0x24d41c1: je     24d41ea
    0x24d41c3: mov    rsi,r14
    0x24d41c6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d41cb: test   al,al
    0x24d41cd: je     24d41ea
    0x24d41cf: mov    rax,QWORD PTR [rsp+0x10]
    0x24d41d4: mov    QWORD PTR [r15],rax
    0x24d41d7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d41dc: mov    QWORD PTR [r15+0x8],rax
    0x24d41e0: xorps  xmm0,xmm0
    0x24d41e3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d41e8: jmp    24d41f1
    0x24d41ea: xorps  xmm0,xmm0
    0x24d41ed: movups XMMWORD PTR [r15],xmm0
    0x24d41f1: lea    rdi,[rsp+0x10]
    0x24d41f6: call   1e4e9b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::~shared_ptr()@plt>
    0x24d41fb: lea    rdi,[rsp+0x8]
    0x24d4200: call   1e5b970 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::~Allocator()@plt>
    0x24d4205: mov    rax,r15
    0x24d4208: add    rsp,0x20
    0x24d420c: pop    rbx
    0x24d420d: pop    r14
    0x24d420f: pop    r15
    0x24d4211: ret
    0x24d4212: mov    rbx,rax
    0x24d4215: lea    rdi,[rsp+0x10]
    0x24d421a: call   1e4e9b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::~shared_ptr()@plt>
    0x24d421f: jmp    24d4224
    0x24d4221: mov    rbx,rax
    0x24d4224: lea    rdi,[rsp+0x8]
    0x24d4229: call   1e5b970 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::~Allocator()@plt>
    0x24d422e: mov    rdi,rbx
    0x24d4231: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d4190";
}
// XP2 pending 0x24d4240
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAmbiorixArmy>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d4240: xor    eax,eax
    0x24d4242: cmp    QWORD PTR [rsi],0x0
    0x24d4246: sete   al
    0x24d4249: lea    eax,[rax+rax*4]
    0x24d424c: ret
    */
    throw "TODO: reconstruct 0x24d4240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>
// XP2 pending 0x2618ae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::EffectFactory() {
    /* XP2 assembly
    0x2618ae0: push   r14
    0x2618ae2: push   rbx
    0x2618ae3: push   rax
    0x2618ae4: mov    rbx,rdi
    0x2618ae7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2618aec: mov    rax,QWORD PTR [rip+0x14f2ffd]        # 3b0baf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>+0x66eb8>
    0x2618af3: add    rax,0x10
    0x2618af7: mov    QWORD PTR [rbx],rax
    0x2618afa: lea    rdi,[rip+0x88b6dd]        # 2ea41de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeaae>
    0x2618b01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2618b06: mov    DWORD PTR [rbx+0x8],eax
    0x2618b09: add    rsp,0x8
    0x2618b0d: pop    rbx
    0x2618b0e: pop    r14
    0x2618b10: ret
    0x2618b11: mov    r14,rax
    0x2618b14: mov    rdi,rbx
    0x2618b17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2618b1c: mov    rdi,r14
    0x2618b1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2618ae0";
}
// XP2 pending 0x2618c00
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::~EffectFactory() {
    /* XP2 assembly
    0x2618c00: push   rbx
    0x2618c01: mov    rbx,rdi
    0x2618c04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2618c09: mov    rdi,rbx
    0x2618c0c: pop    rbx
    0x2618c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2618c00";
}
// XP2 pending 0x2618c20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::GetTypeId() const {
    /* XP2 assembly
    0x2618c20: mov    eax,DWORD PTR [rdi+0x8]
    0x2618c23: ret
    */
    throw "TODO: reconstruct 0x2618c20";
}
// XP2 pending 0x2618c30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::GetTypeName() const {
    /* XP2 assembly
    0x2618c30: lea    rax,[rip+0x88b5a7]        # 2ea41de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeaae>
    0x2618c37: ret
    */
    throw "TODO: reconstruct 0x2618c30";
}
// XP2 pending 0x2618c40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2618c40: ret
    */
    throw "TODO: reconstruct 0x2618c40";
}
// XP2 pending 0x2618c50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2618c50: mov    al,0x1
    0x2618c52: ret
    */
    throw "TODO: reconstruct 0x2618c50";
}
// XP2 pending 0x2618c60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2618c60: push   r15
    0x2618c62: push   r14
    0x2618c64: push   rbx
    0x2618c65: sub    rsp,0x20
    0x2618c69: mov    r14,rdx
    0x2618c6c: mov    r15,rdi
    0x2618c6f: lea    rbx,[rsp+0x8]
    0x2618c74: mov    rdi,rbx
    0x2618c77: call   1ecc2b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::Allocator()@plt>
    0x2618c7c: lea    rdi,[rsp+0x10]
    0x2618c81: mov    rsi,rbx
    0x2618c84: call   1e65960 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAngevinEmpire> const&)@plt>
    0x2618c89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2618c8e: test   rdi,rdi
    0x2618c91: je     2618cba
    0x2618c93: mov    rsi,r14
    0x2618c96: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2618c9b: test   al,al
    0x2618c9d: je     2618cba
    0x2618c9f: mov    rax,QWORD PTR [rsp+0x10]
    0x2618ca4: mov    QWORD PTR [r15],rax
    0x2618ca7: mov    rax,QWORD PTR [rsp+0x18]
    0x2618cac: mov    QWORD PTR [r15+0x8],rax
    0x2618cb0: xorps  xmm0,xmm0
    0x2618cb3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2618cb8: jmp    2618cc1
    0x2618cba: xorps  xmm0,xmm0
    0x2618cbd: movups XMMWORD PTR [r15],xmm0
    0x2618cc1: lea    rdi,[rsp+0x10]
    0x2618cc6: call   1e800f0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::~shared_ptr()@plt>
    0x2618ccb: lea    rdi,[rsp+0x8]
    0x2618cd0: call   1e39b00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::~Allocator()@plt>
    0x2618cd5: mov    rax,r15
    0x2618cd8: add    rsp,0x20
    0x2618cdc: pop    rbx
    0x2618cdd: pop    r14
    0x2618cdf: pop    r15
    0x2618ce1: ret
    0x2618ce2: mov    rbx,rax
    0x2618ce5: lea    rdi,[rsp+0x10]
    0x2618cea: call   1e800f0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::~shared_ptr()@plt>
    0x2618cef: jmp    2618cf4
    0x2618cf1: mov    rbx,rax
    0x2618cf4: lea    rdi,[rsp+0x8]
    0x2618cf9: call   1e39b00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::~Allocator()@plt>
    0x2618cfe: mov    rdi,rbx
    0x2618d01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2618c60";
}
// XP2 pending 0x2618d10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAngevinEmpire>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2618d10: xor    eax,eax
    0x2618d12: cmp    QWORD PTR [rsi],0x0
    0x2618d16: sete   al
    0x2618d19: lea    eax,[rax+rax*4]
    0x2618d1c: ret
    */
    throw "TODO: reconstruct 0x2618d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>
// XP2 pending 0x24d45e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::EffectFactory() {
    /* XP2 assembly
    0x24d45e0: push   r14
    0x24d45e2: push   rbx
    0x24d45e3: push   rax
    0x24d45e4: mov    rbx,rdi
    0x24d45e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d45ec: mov    rax,QWORD PTR [rip+0x16482cd]        # 3b1c8c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>+0x9a5d8>
    0x24d45f3: add    rax,0x10
    0x24d45f7: mov    QWORD PTR [rbx],rax
    0x24d45fa: lea    rdi,[rip+0x9c55ae]        # 2e99baf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x447f>
    0x24d4601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d4606: mov    DWORD PTR [rbx+0x8],eax
    0x24d4609: add    rsp,0x8
    0x24d460d: pop    rbx
    0x24d460e: pop    r14
    0x24d4610: ret
    0x24d4611: mov    r14,rax
    0x24d4614: mov    rdi,rbx
    0x24d4617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d461c: mov    rdi,r14
    0x24d461f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d45e0";
}
// XP2 pending 0x24d4700
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::~EffectFactory() {
    /* XP2 assembly
    0x24d4700: push   rbx
    0x24d4701: mov    rbx,rdi
    0x24d4704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d4709: mov    rdi,rbx
    0x24d470c: pop    rbx
    0x24d470d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d4700";
}
// XP2 pending 0x24d4720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::GetTypeId() const {
    /* XP2 assembly
    0x24d4720: mov    eax,DWORD PTR [rdi+0x8]
    0x24d4723: ret
    */
    throw "TODO: reconstruct 0x24d4720";
}
// XP2 pending 0x24d4730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::GetTypeName() const {
    /* XP2 assembly
    0x24d4730: lea    rax,[rip+0x9c5478]        # 2e99baf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x447f>
    0x24d4737: ret
    */
    throw "TODO: reconstruct 0x24d4730";
}
// XP2 pending 0x24d4740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d4740: ret
    */
    throw "TODO: reconstruct 0x24d4740";
}
// XP2 pending 0x24d4750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d4750: mov    al,0x1
    0x24d4752: ret
    */
    throw "TODO: reconstruct 0x24d4750";
}
// XP2 pending 0x24d4760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d4760: push   r15
    0x24d4762: push   r14
    0x24d4764: push   rbx
    0x24d4765: sub    rsp,0x20
    0x24d4769: mov    r14,rdx
    0x24d476c: mov    r15,rdi
    0x24d476f: lea    rbx,[rsp+0x8]
    0x24d4774: mov    rdi,rbx
    0x24d4777: call   1ea7000 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::Allocator()@plt>
    0x24d477c: lea    rdi,[rsp+0x10]
    0x24d4781: mov    rsi,rbx
    0x24d4784: call   1f5b020 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaArchipelagicState> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaArchipelagicState>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaArchipelagicState> const&)@plt>
    0x24d4789: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d478e: test   rdi,rdi
    0x24d4791: je     24d47ba
    0x24d4793: mov    rsi,r14
    0x24d4796: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d479b: test   al,al
    0x24d479d: je     24d47ba
    0x24d479f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d47a4: mov    QWORD PTR [r15],rax
    0x24d47a7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d47ac: mov    QWORD PTR [r15+0x8],rax
    0x24d47b0: xorps  xmm0,xmm0
    0x24d47b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d47b8: jmp    24d47c1
    0x24d47ba: xorps  xmm0,xmm0
    0x24d47bd: movups XMMWORD PTR [r15],xmm0
    0x24d47c1: lea    rdi,[rsp+0x10]
    0x24d47c6: call   1e6cac0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::~shared_ptr()@plt>
    0x24d47cb: lea    rdi,[rsp+0x8]
    0x24d47d0: call   1f574b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::~Allocator()@plt>
    0x24d47d5: mov    rax,r15
    0x24d47d8: add    rsp,0x20
    0x24d47dc: pop    rbx
    0x24d47dd: pop    r14
    0x24d47df: pop    r15
    0x24d47e1: ret
    0x24d47e2: mov    rbx,rax
    0x24d47e5: lea    rdi,[rsp+0x10]
    0x24d47ea: call   1e6cac0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::~shared_ptr()@plt>
    0x24d47ef: jmp    24d47f4
    0x24d47f1: mov    rbx,rax
    0x24d47f4: lea    rdi,[rsp+0x8]
    0x24d47f9: call   1f574b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::~Allocator()@plt>
    0x24d47fe: mov    rdi,rbx
    0x24d4801: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d4760";
}
// XP2 pending 0x24d4810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d4810: xor    eax,eax
    0x24d4812: cmp    QWORD PTR [rsi],0x0
    0x24d4816: sete   al
    0x24d4819: lea    eax,[rax+rax*4]
    0x24d481c: ret
    */
    throw "TODO: reconstruct 0x24d4810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>
// XP2 pending 0x24d4bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::EffectFactory() {
    /* XP2 assembly
    0x24d4bc0: push   r14
    0x24d4bc2: push   rbx
    0x24d4bc3: push   rax
    0x24d4bc4: mov    rbx,rdi
    0x24d4bc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d4bcc: mov    rax,QWORD PTR [rip+0x164a6ed]        # 3b1f2c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>+0x9cf18>
    0x24d4bd3: add    rax,0x10
    0x24d4bd7: mov    QWORD PTR [rbx],rax
    0x24d4bda: lea    rdi,[rip+0x9c5079]        # 2e99c5a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x452a>
    0x24d4be1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d4be6: mov    DWORD PTR [rbx+0x8],eax
    0x24d4be9: add    rsp,0x8
    0x24d4bed: pop    rbx
    0x24d4bee: pop    r14
    0x24d4bf0: ret
    0x24d4bf1: mov    r14,rax
    0x24d4bf4: mov    rdi,rbx
    0x24d4bf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d4bfc: mov    rdi,r14
    0x24d4bff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d4bc0";
}
// XP2 pending 0x24d4ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::~EffectFactory() {
    /* XP2 assembly
    0x24d4ce0: push   rbx
    0x24d4ce1: mov    rbx,rdi
    0x24d4ce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d4ce9: mov    rdi,rbx
    0x24d4cec: pop    rbx
    0x24d4ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d4ce0";
}
// XP2 pending 0x24d4d00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::GetTypeId() const {
    /* XP2 assembly
    0x24d4d00: mov    eax,DWORD PTR [rdi+0x8]
    0x24d4d03: ret
    */
    throw "TODO: reconstruct 0x24d4d00";
}
// XP2 pending 0x24d4d10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::GetTypeName() const {
    /* XP2 assembly
    0x24d4d10: lea    rax,[rip+0x9c4f43]        # 2e99c5a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x452a>
    0x24d4d17: ret
    */
    throw "TODO: reconstruct 0x24d4d10";
}
// XP2 pending 0x24d4d20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d4d20: ret
    */
    throw "TODO: reconstruct 0x24d4d20";
}
// XP2 pending 0x24d4d30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d4d30: mov    al,0x1
    0x24d4d32: ret
    */
    throw "TODO: reconstruct 0x24d4d30";
}
// XP2 pending 0x24d4d40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d4d40: push   r15
    0x24d4d42: push   r14
    0x24d4d44: push   rbx
    0x24d4d45: sub    rsp,0x20
    0x24d4d49: mov    r14,rdx
    0x24d4d4c: mov    r15,rdi
    0x24d4d4f: lea    rbx,[rsp+0x8]
    0x24d4d54: mov    rdi,rbx
    0x24d4d57: call   1e54d00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::Allocator()@plt>
    0x24d4d5c: lea    rdi,[rsp+0x10]
    0x24d4d61: mov    rsi,rbx
    0x24d4d64: call   1f000a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty> const&)@plt>
    0x24d4d69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d4d6e: test   rdi,rdi
    0x24d4d71: je     24d4d9a
    0x24d4d73: mov    rsi,r14
    0x24d4d76: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d4d7b: test   al,al
    0x24d4d7d: je     24d4d9a
    0x24d4d7f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d4d84: mov    QWORD PTR [r15],rax
    0x24d4d87: mov    rax,QWORD PTR [rsp+0x18]
    0x24d4d8c: mov    QWORD PTR [r15+0x8],rax
    0x24d4d90: xorps  xmm0,xmm0
    0x24d4d93: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d4d98: jmp    24d4da1
    0x24d4d9a: xorps  xmm0,xmm0
    0x24d4d9d: movups XMMWORD PTR [r15],xmm0
    0x24d4da1: lea    rdi,[rsp+0x10]
    0x24d4da6: call   1e1d8b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::~shared_ptr()@plt>
    0x24d4dab: lea    rdi,[rsp+0x8]
    0x24d4db0: call   1fab260 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::~Allocator()@plt>
    0x24d4db5: mov    rax,r15
    0x24d4db8: add    rsp,0x20
    0x24d4dbc: pop    rbx
    0x24d4dbd: pop    r14
    0x24d4dbf: pop    r15
    0x24d4dc1: ret
    0x24d4dc2: mov    rbx,rax
    0x24d4dc5: lea    rdi,[rsp+0x10]
    0x24d4dca: call   1e1d8b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::~shared_ptr()@plt>
    0x24d4dcf: jmp    24d4dd4
    0x24d4dd1: mov    rbx,rax
    0x24d4dd4: lea    rdi,[rsp+0x8]
    0x24d4dd9: call   1fab260 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::~Allocator()@plt>
    0x24d4dde: mov    rdi,rbx
    0x24d4de1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d4d40";
}
// XP2 pending 0x24d4df0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaAyyubidDynasty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d4df0: xor    eax,eax
    0x24d4df2: cmp    QWORD PTR [rsi],0x0
    0x24d4df6: sete   al
    0x24d4df9: lea    eax,[rax+rax*4]
    0x24d4dfc: ret
    */
    throw "TODO: reconstruct 0x24d4df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>
// XP2 pending 0x24d5190
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::EffectFactory() {
    /* XP2 assembly
    0x24d5190: push   r14
    0x24d5192: push   rbx
    0x24d5193: push   rax
    0x24d5194: mov    rbx,rdi
    0x24d5197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d519c: mov    rax,QWORD PTR [rip+0x164ad0d]        # 3b1feb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>+0x9da48>
    0x24d51a3: add    rax,0x10
    0x24d51a7: mov    QWORD PTR [rbx],rax
    0x24d51aa: lea    rdi,[rip+0x9c4b19]        # 2e99cca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x459a>
    0x24d51b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d51b6: mov    DWORD PTR [rbx+0x8],eax
    0x24d51b9: add    rsp,0x8
    0x24d51bd: pop    rbx
    0x24d51be: pop    r14
    0x24d51c0: ret
    0x24d51c1: mov    r14,rax
    0x24d51c4: mov    rdi,rbx
    0x24d51c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d51cc: mov    rdi,r14
    0x24d51cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d5190";
}
// XP2 pending 0x24d52b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::~EffectFactory() {
    /* XP2 assembly
    0x24d52b0: push   rbx
    0x24d52b1: mov    rbx,rdi
    0x24d52b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d52b9: mov    rdi,rbx
    0x24d52bc: pop    rbx
    0x24d52bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d52b0";
}
// XP2 pending 0x24d52d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::GetTypeId() const {
    /* XP2 assembly
    0x24d52d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d52d3: ret
    */
    throw "TODO: reconstruct 0x24d52d0";
}
// XP2 pending 0x24d52e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::GetTypeName() const {
    /* XP2 assembly
    0x24d52e0: lea    rax,[rip+0x9c49e3]        # 2e99cca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x459a>
    0x24d52e7: ret
    */
    throw "TODO: reconstruct 0x24d52e0";
}
// XP2 pending 0x24d52f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d52f0: ret
    */
    throw "TODO: reconstruct 0x24d52f0";
}
// XP2 pending 0x24d5300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d5300: mov    al,0x1
    0x24d5302: ret
    */
    throw "TODO: reconstruct 0x24d5300";
}
// XP2 pending 0x24d5310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d5310: push   r15
    0x24d5312: push   r14
    0x24d5314: push   rbx
    0x24d5315: sub    rsp,0x20
    0x24d5319: mov    r14,rdx
    0x24d531c: mov    r15,rdi
    0x24d531f: lea    rbx,[rsp+0x8]
    0x24d5324: mov    rdi,rbx
    0x24d5327: call   1e0bb00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBlackQueen>::Allocator()@plt>
    0x24d532c: lea    rdi,[rsp+0x10]
    0x24d5331: mov    rsi,rbx
    0x24d5334: call   1f5f7c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBlackQueen> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBlackQueen>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBlackQueen>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBlackQueen> const&)@plt>
    0x24d5339: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d533e: test   rdi,rdi
    0x24d5341: je     24d536a
    0x24d5343: mov    rsi,r14
    0x24d5346: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d534b: test   al,al
    0x24d534d: je     24d536a
    0x24d534f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d5354: mov    QWORD PTR [r15],rax
    0x24d5357: mov    rax,QWORD PTR [rsp+0x18]
    0x24d535c: mov    QWORD PTR [r15+0x8],rax
    0x24d5360: xorps  xmm0,xmm0
    0x24d5363: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d5368: jmp    24d5371
    0x24d536a: xorps  xmm0,xmm0
    0x24d536d: movups XMMWORD PTR [r15],xmm0
    0x24d5371: lea    rdi,[rsp+0x10]
    0x24d5376: call   1f0ff70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBlackQueen>::~shared_ptr()@plt>
    0x24d537b: lea    rdi,[rsp+0x8]
    0x24d5380: call   1e08530 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBlackQueen>::~Allocator()@plt>
    0x24d5385: mov    rax,r15
    0x24d5388: add    rsp,0x20
    0x24d538c: pop    rbx
    0x24d538d: pop    r14
    0x24d538f: pop    r15
    0x24d5391: ret
    0x24d5392: mov    rbx,rax
    0x24d5395: lea    rdi,[rsp+0x10]
    0x24d539a: call   1f0ff70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBlackQueen>::~shared_ptr()@plt>
    0x24d539f: jmp    24d53a4
    0x24d53a1: mov    rbx,rax
    0x24d53a4: lea    rdi,[rsp+0x8]
    0x24d53a9: call   1e08530 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBlackQueen>::~Allocator()@plt>
    0x24d53ae: mov    rdi,rbx
    0x24d53b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d5310";
}
// XP2 pending 0x24d53c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d53c0: xor    eax,eax
    0x24d53c2: cmp    QWORD PTR [rsi],0x0
    0x24d53c6: sete   al
    0x24d53c9: lea    eax,[rax+rax*4]
    0x24d53cc: ret
    */
    throw "TODO: reconstruct 0x24d53c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>
// XP2 pending 0x24d3470
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::EffectFactory() {
    /* XP2 assembly
    0x24d3470: push   r14
    0x24d3472: push   rbx
    0x24d3473: push   rax
    0x24d3474: mov    rbx,rdi
    0x24d3477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d347c: mov    rax,QWORD PTR [rip+0x163e935]        # 3b11db8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>+0x8fd10>
    0x24d3483: add    rax,0x10
    0x24d3487: mov    QWORD PTR [rbx],rax
    0x24d348a: lea    rdi,[rip+0x9c649d]        # 2e9992e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41fe>
    0x24d3491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d3496: mov    DWORD PTR [rbx+0x8],eax
    0x24d3499: add    rsp,0x8
    0x24d349d: pop    rbx
    0x24d349e: pop    r14
    0x24d34a0: ret
    0x24d34a1: mov    r14,rax
    0x24d34a4: mov    rdi,rbx
    0x24d34a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d34ac: mov    rdi,r14
    0x24d34af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d3470";
}
// XP2 pending 0x24d3590
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::~EffectFactory() {
    /* XP2 assembly
    0x24d3590: push   rbx
    0x24d3591: mov    rbx,rdi
    0x24d3594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d3599: mov    rdi,rbx
    0x24d359c: pop    rbx
    0x24d359d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d3590";
}
// XP2 pending 0x24d35b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::GetTypeId() const {
    /* XP2 assembly
    0x24d35b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d35b3: ret
    */
    throw "TODO: reconstruct 0x24d35b0";
}
// XP2 pending 0x24d35c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::GetTypeName() const {
    /* XP2 assembly
    0x24d35c0: lea    rax,[rip+0x9c6367]        # 2e9992e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41fe>
    0x24d35c7: ret
    */
    throw "TODO: reconstruct 0x24d35c0";
}
// XP2 pending 0x24d35d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d35d0: ret
    */
    throw "TODO: reconstruct 0x24d35d0";
}
// XP2 pending 0x24d35e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d35e0: mov    al,0x1
    0x24d35e2: ret
    */
    throw "TODO: reconstruct 0x24d35e0";
}
// XP2 pending 0x24d35f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d35f0: push   r15
    0x24d35f2: push   r14
    0x24d35f4: push   rbx
    0x24d35f5: sub    rsp,0x20
    0x24d35f9: mov    r14,rdx
    0x24d35fc: mov    r15,rdi
    0x24d35ff: lea    rbx,[rsp+0x8]
    0x24d3604: mov    rdi,rbx
    0x24d3607: call   1ef4ab0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBullMoose>::Allocator()@plt>
    0x24d360c: lea    rdi,[rsp+0x10]
    0x24d3611: mov    rsi,rbx
    0x24d3614: call   1e71970 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBullMoose> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBullMoose>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBullMoose>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBullMoose> const&)@plt>
    0x24d3619: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d361e: test   rdi,rdi
    0x24d3621: je     24d364a
    0x24d3623: mov    rsi,r14
    0x24d3626: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d362b: test   al,al
    0x24d362d: je     24d364a
    0x24d362f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d3634: mov    QWORD PTR [r15],rax
    0x24d3637: mov    rax,QWORD PTR [rsp+0x18]
    0x24d363c: mov    QWORD PTR [r15+0x8],rax
    0x24d3640: xorps  xmm0,xmm0
    0x24d3643: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d3648: jmp    24d3651
    0x24d364a: xorps  xmm0,xmm0
    0x24d364d: movups XMMWORD PTR [r15],xmm0
    0x24d3651: lea    rdi,[rsp+0x10]
    0x24d3656: call   1e3f4b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBullMoose>::~shared_ptr()@plt>
    0x24d365b: lea    rdi,[rsp+0x8]
    0x24d3660: call   1f63bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBullMoose>::~Allocator()@plt>
    0x24d3665: mov    rax,r15
    0x24d3668: add    rsp,0x20
    0x24d366c: pop    rbx
    0x24d366d: pop    r14
    0x24d366f: pop    r15
    0x24d3671: ret
    0x24d3672: mov    rbx,rax
    0x24d3675: lea    rdi,[rsp+0x10]
    0x24d367a: call   1e3f4b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBullMoose>::~shared_ptr()@plt>
    0x24d367f: jmp    24d3684
    0x24d3681: mov    rbx,rax
    0x24d3684: lea    rdi,[rsp+0x8]
    0x24d3689: call   1f63bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBullMoose>::~Allocator()@plt>
    0x24d368e: mov    rdi,rbx
    0x24d3691: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d35f0";
}
// XP2 pending 0x24d36a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBullMoose>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d36a0: xor    eax,eax
    0x24d36a2: cmp    QWORD PTR [rsi],0x0
    0x24d36a6: sete   al
    0x24d36a9: lea    eax,[rax+rax*4]
    0x24d36ac: ret
    */
    throw "TODO: reconstruct 0x24d36a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>
// XP2 pending 0x24d5760
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::EffectFactory() {
    /* XP2 assembly
    0x24d5760: push   r14
    0x24d5762: push   rbx
    0x24d5763: push   rax
    0x24d5764: mov    rbx,rdi
    0x24d5767: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d576c: mov    rax,QWORD PTR [rip+0x16368f5]        # 3b0c068 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>+0x89b40>
    0x24d5773: add    rax,0x10
    0x24d5777: mov    QWORD PTR [rbx],rax
    0x24d577a: lea    rdi,[rip+0x9c45c0]        # 2e99d41 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4611>
    0x24d5781: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d5786: mov    DWORD PTR [rbx+0x8],eax
    0x24d5789: add    rsp,0x8
    0x24d578d: pop    rbx
    0x24d578e: pop    r14
    0x24d5790: ret
    0x24d5791: mov    r14,rax
    0x24d5794: mov    rdi,rbx
    0x24d5797: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d579c: mov    rdi,r14
    0x24d579f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d5760";
}
// XP2 pending 0x24d5880
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::~EffectFactory() {
    /* XP2 assembly
    0x24d5880: push   rbx
    0x24d5881: mov    rbx,rdi
    0x24d5884: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d5889: mov    rdi,rbx
    0x24d588c: pop    rbx
    0x24d588d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d5880";
}
// XP2 pending 0x24d58a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::GetTypeId() const {
    /* XP2 assembly
    0x24d58a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d58a3: ret
    */
    throw "TODO: reconstruct 0x24d58a0";
}
// XP2 pending 0x24d58b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::GetTypeName() const {
    /* XP2 assembly
    0x24d58b0: lea    rax,[rip+0x9c448a]        # 2e99d41 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4611>
    0x24d58b7: ret
    */
    throw "TODO: reconstruct 0x24d58b0";
}
// XP2 pending 0x24d58c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d58c0: ret
    */
    throw "TODO: reconstruct 0x24d58c0";
}
// XP2 pending 0x24d58d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d58d0: mov    al,0x1
    0x24d58d2: ret
    */
    throw "TODO: reconstruct 0x24d58d0";
}
// XP2 pending 0x24d58e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d58e0: push   r15
    0x24d58e2: push   r14
    0x24d58e4: push   rbx
    0x24d58e5: sub    rsp,0x20
    0x24d58e9: mov    r14,rdx
    0x24d58ec: mov    r15,rdi
    0x24d58ef: lea    rbx,[rsp+0x8]
    0x24d58f4: mov    rdi,rbx
    0x24d58f7: call   1f26960 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBushido>::Allocator()@plt>
    0x24d58fc: lea    rdi,[rsp+0x10]
    0x24d5901: mov    rsi,rbx
    0x24d5904: call   1ea95c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBushido> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBushido>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBushido>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBushido> const&)@plt>
    0x24d5909: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d590e: test   rdi,rdi
    0x24d5911: je     24d593a
    0x24d5913: mov    rsi,r14
    0x24d5916: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d591b: test   al,al
    0x24d591d: je     24d593a
    0x24d591f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d5924: mov    QWORD PTR [r15],rax
    0x24d5927: mov    rax,QWORD PTR [rsp+0x18]
    0x24d592c: mov    QWORD PTR [r15+0x8],rax
    0x24d5930: xorps  xmm0,xmm0
    0x24d5933: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d5938: jmp    24d5941
    0x24d593a: xorps  xmm0,xmm0
    0x24d593d: movups XMMWORD PTR [r15],xmm0
    0x24d5941: lea    rdi,[rsp+0x10]
    0x24d5946: call   1f99fa0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBushido>::~shared_ptr()@plt>
    0x24d594b: lea    rdi,[rsp+0x8]
    0x24d5950: call   1e5ca40 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBushido>::~Allocator()@plt>
    0x24d5955: mov    rax,r15
    0x24d5958: add    rsp,0x20
    0x24d595c: pop    rbx
    0x24d595d: pop    r14
    0x24d595f: pop    r15
    0x24d5961: ret
    0x24d5962: mov    rbx,rax
    0x24d5965: lea    rdi,[rsp+0x10]
    0x24d596a: call   1f99fa0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaBushido>::~shared_ptr()@plt>
    0x24d596f: jmp    24d5974
    0x24d5971: mov    rbx,rax
    0x24d5974: lea    rdi,[rsp+0x8]
    0x24d5979: call   1e5ca40 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaBushido>::~Allocator()@plt>
    0x24d597e: mov    rdi,rbx
    0x24d5981: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d58e0";
}
// XP2 pending 0x24d5990
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d5990: xor    eax,eax
    0x24d5992: cmp    QWORD PTR [rsi],0x0
    0x24d5996: sete   al
    0x24d5999: lea    eax,[rax+rax*4]
    0x24d599c: ret
    */
    throw "TODO: reconstruct 0x24d5990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>
// XP2 pending 0x26190b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::EffectFactory() {
    /* XP2 assembly
    0x26190b0: push   r14
    0x26190b2: push   rbx
    0x26190b3: push   rax
    0x26190b4: mov    rbx,rdi
    0x26190b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26190bc: mov    rax,QWORD PTR [rip+0x1505b75]        # 3b1ec38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>+0x79f40>
    0x26190c3: add    rax,0x10
    0x26190c7: mov    QWORD PTR [rbx],rax
    0x26190ca: lea    rdi,[rip+0x88b163]        # 2ea4234 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb04>
    0x26190d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26190d6: mov    DWORD PTR [rbx+0x8],eax
    0x26190d9: add    rsp,0x8
    0x26190dd: pop    rbx
    0x26190de: pop    r14
    0x26190e0: ret
    0x26190e1: mov    r14,rax
    0x26190e4: mov    rdi,rbx
    0x26190e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26190ec: mov    rdi,r14
    0x26190ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26190b0";
}
// XP2 pending 0x26191d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::~EffectFactory() {
    /* XP2 assembly
    0x26191d0: push   rbx
    0x26191d1: mov    rbx,rdi
    0x26191d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26191d9: mov    rdi,rbx
    0x26191dc: pop    rbx
    0x26191dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26191d0";
}
// XP2 pending 0x26191f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::GetTypeId() const {
    /* XP2 assembly
    0x26191f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26191f3: ret
    */
    throw "TODO: reconstruct 0x26191f0";
}
// XP2 pending 0x2619200
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::GetTypeName() const {
    /* XP2 assembly
    0x2619200: lea    rax,[rip+0x88b02d]        # 2ea4234 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb04>
    0x2619207: ret
    */
    throw "TODO: reconstruct 0x2619200";
}
// XP2 pending 0x2619210
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2619210: ret
    */
    throw "TODO: reconstruct 0x2619210";
}
// XP2 pending 0x2619220
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2619220: mov    al,0x1
    0x2619222: ret
    */
    throw "TODO: reconstruct 0x2619220";
}
// XP2 pending 0x2619230
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2619230: push   r15
    0x2619232: push   r14
    0x2619234: push   rbx
    0x2619235: sub    rsp,0x20
    0x2619239: mov    r14,rdx
    0x261923c: mov    r15,rdi
    0x261923f: lea    rbx,[rsp+0x8]
    0x2619244: mov    rdi,rbx
    0x2619247: call   1fb1350 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::Allocator()@plt>
    0x261924c: lea    rdi,[rsp+0x10]
    0x2619251: mov    rsi,rbx
    0x2619254: call   1f438b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary> const&)@plt>
    0x2619259: mov    rdi,QWORD PTR [rsp+0x10]
    0x261925e: test   rdi,rdi
    0x2619261: je     261928a
    0x2619263: mov    rsi,r14
    0x2619266: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261926b: test   al,al
    0x261926d: je     261928a
    0x261926f: mov    rax,QWORD PTR [rsp+0x10]
    0x2619274: mov    QWORD PTR [r15],rax
    0x2619277: mov    rax,QWORD PTR [rsp+0x18]
    0x261927c: mov    QWORD PTR [r15+0x8],rax
    0x2619280: xorps  xmm0,xmm0
    0x2619283: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2619288: jmp    2619291
    0x261928a: xorps  xmm0,xmm0
    0x261928d: movups XMMWORD PTR [r15],xmm0
    0x2619291: lea    rdi,[rsp+0x10]
    0x2619296: call   1f034a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::~shared_ptr()@plt>
    0x261929b: lea    rdi,[rsp+0x8]
    0x26192a0: call   1ee6590 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::~Allocator()@plt>
    0x26192a5: mov    rax,r15
    0x26192a8: add    rsp,0x20
    0x26192ac: pop    rbx
    0x26192ad: pop    r14
    0x26192af: pop    r15
    0x26192b1: ret
    0x26192b2: mov    rbx,rax
    0x26192b5: lea    rdi,[rsp+0x10]
    0x26192ba: call   1f034a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::~shared_ptr()@plt>
    0x26192bf: jmp    26192c4
    0x26192c1: mov    rbx,rax
    0x26192c4: lea    rdi,[rsp+0x8]
    0x26192c9: call   1ee6590 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::~Allocator()@plt>
    0x26192ce: mov    rdi,rbx
    0x26192d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2619230";
}
// XP2 pending 0x26192e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26192e0: xor    eax,eax
    0x26192e2: cmp    QWORD PTR [rsi],0x0
    0x26192e6: sete   al
    0x26192e9: lea    eax,[rax+rax*4]
    0x26192ec: ret
    */
    throw "TODO: reconstruct 0x26192e0";
}
#endif // XP2 scaffold
