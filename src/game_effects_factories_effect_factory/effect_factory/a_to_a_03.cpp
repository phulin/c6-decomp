
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>
// XP2 pending 0x2489050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::EffectFactory() {
    /* XP2 assembly
    0x2489050: push   r14
    0x2489052: push   rbx
    0x2489053: push   rax
    0x2489054: mov    rbx,rdi
    0x2489057: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248905c: mov    rax,QWORD PTR [rip+0x1682ddd]        # 3b0be40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>+0x94058>
    0x2489063: add    rax,0x10
    0x2489067: mov    QWORD PTR [rbx],rax
    0x248906a: lea    rdi,[rip+0xa0eb01]        # 2e97b72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2442>
    0x2489071: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2489076: mov    DWORD PTR [rbx+0x8],eax
    0x2489079: add    rsp,0x8
    0x248907d: pop    rbx
    0x248907e: pop    r14
    0x2489080: ret
    0x2489081: mov    r14,rax
    0x2489084: mov    rdi,rbx
    0x2489087: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248908c: mov    rdi,r14
    0x248908f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2489050";
}
// XP2 pending 0x2489170
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2489170: push   rbx
    0x2489171: mov    rbx,rdi
    0x2489174: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2489179: mov    rdi,rbx
    0x248917c: pop    rbx
    0x248917d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2489170";
}
// XP2 pending 0x2489190
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2489190: mov    eax,DWORD PTR [rdi+0x8]
    0x2489193: ret
    */
    throw "TODO: reconstruct 0x2489190";
}
// XP2 pending 0x24891a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24891a0: lea    rax,[rip+0xa0e9cb]        # 2e97b72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2442>
    0x24891a7: ret
    */
    throw "TODO: reconstruct 0x24891a0";
}
// XP2 pending 0x24891b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24891b0: ret
    */
    throw "TODO: reconstruct 0x24891b0";
}
// XP2 pending 0x24891c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24891c0: mov    al,0x1
    0x24891c2: ret
    */
    throw "TODO: reconstruct 0x24891c0";
}
// XP2 pending 0x24891d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24891d0: push   r15
    0x24891d2: push   r14
    0x24891d4: push   rbx
    0x24891d5: sub    rsp,0x20
    0x24891d9: mov    r14,rdx
    0x24891dc: mov    rbx,rdi
    0x24891df: lea    r15,[rsp+0x8]
    0x24891e4: mov    rdi,r15
    0x24891e7: call   1f76a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureAppealModifier>::Allocator()@plt>
    0x24891ec: lea    rdi,[rsp+0x10]
    0x24891f1: mov    rsi,r15
    0x24891f4: call   1eb35a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureAppealModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureAppealModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureAppealModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureAppealModifier> const&)@plt>
    0x24891f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24891fe: test   rdi,rdi
    0x2489201: je     2489226
    0x2489203: mov    rsi,r14
    0x2489206: call   1f51690 <GameEffects::Effects::AdjustFeatureAppealModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248920b: mov    rax,QWORD PTR [rsp+0x10]
    0x2489210: mov    QWORD PTR [rbx],rax
    0x2489213: mov    rax,QWORD PTR [rsp+0x18]
    0x2489218: mov    QWORD PTR [rbx+0x8],rax
    0x248921c: xorps  xmm0,xmm0
    0x248921f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2489224: jmp    248922c
    0x2489226: xorps  xmm0,xmm0
    0x2489229: movups XMMWORD PTR [rbx],xmm0
    0x248922c: lea    rdi,[rsp+0x10]
    0x2489231: call   1fa7d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureAppealModifier>::~shared_ptr()@plt>
    0x2489236: lea    rdi,[rsp+0x8]
    0x248923b: call   1f35890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureAppealModifier>::~Allocator()@plt>
    0x2489240: mov    rax,rbx
    0x2489243: add    rsp,0x20
    0x2489247: pop    rbx
    0x2489248: pop    r14
    0x248924a: pop    r15
    0x248924c: ret
    0x248924d: mov    rbx,rax
    0x2489250: lea    rdi,[rsp+0x10]
    0x2489255: call   1fa7d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureAppealModifier>::~shared_ptr()@plt>
    0x248925a: jmp    248925f
    0x248925c: mov    rbx,rax
    0x248925f: lea    rdi,[rsp+0x8]
    0x2489264: call   1f35890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureAppealModifier>::~Allocator()@plt>
    0x2489269: mov    rdi,rbx
    0x248926c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24891d0";
}
// XP2 pending 0x2489280
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2489280: xor    eax,eax
    0x2489282: cmp    QWORD PTR [rsi],0x0
    0x2489286: sete   al
    0x2489289: lea    eax,[rax+rax*4]
    0x248928c: ret
    */
    throw "TODO: reconstruct 0x2489280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>
// XP2 pending 0x25f2110
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::EffectFactory() {
    /* XP2 assembly
    0x25f2110: push   r14
    0x25f2112: push   rbx
    0x25f2113: push   rax
    0x25f2114: mov    rbx,rdi
    0x25f2117: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f211c: mov    rax,QWORD PTR [rip+0x151f0d5]        # 3b111f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>+0x71b40>
    0x25f2123: add    rax,0x10
    0x25f2127: mov    QWORD PTR [rbx],rax
    0x25f212a: lea    rdi,[rip+0x8b0579]        # 2ea26aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf7a>
    0x25f2131: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f2136: mov    DWORD PTR [rbx+0x8],eax
    0x25f2139: add    rsp,0x8
    0x25f213d: pop    rbx
    0x25f213e: pop    r14
    0x25f2140: ret
    0x25f2141: mov    r14,rax
    0x25f2144: mov    rdi,rbx
    0x25f2147: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f214c: mov    rdi,r14
    0x25f214f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f2110";
}
// XP2 pending 0x25f2230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::~EffectFactory() {
    /* XP2 assembly
    0x25f2230: push   rbx
    0x25f2231: mov    rbx,rdi
    0x25f2234: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f2239: mov    rdi,rbx
    0x25f223c: pop    rbx
    0x25f223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f2230";
}
// XP2 pending 0x25f2250
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::GetTypeId() const {
    /* XP2 assembly
    0x25f2250: mov    eax,DWORD PTR [rdi+0x8]
    0x25f2253: ret
    */
    throw "TODO: reconstruct 0x25f2250";
}
// XP2 pending 0x25f2260
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::GetTypeName() const {
    /* XP2 assembly
    0x25f2260: lea    rax,[rip+0x8b0443]        # 2ea26aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf7a>
    0x25f2267: ret
    */
    throw "TODO: reconstruct 0x25f2260";
}
// XP2 pending 0x25f2270
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f2270: ret
    */
    throw "TODO: reconstruct 0x25f2270";
}
// XP2 pending 0x25f2280
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f2280: mov    al,0x1
    0x25f2282: ret
    */
    throw "TODO: reconstruct 0x25f2280";
}
// XP2 pending 0x25f2290
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f2290: push   r15
    0x25f2292: push   r14
    0x25f2294: push   rbx
    0x25f2295: sub    rsp,0x20
    0x25f2299: mov    r14,rdx
    0x25f229c: mov    rbx,rdi
    0x25f229f: lea    r15,[rsp+0x8]
    0x25f22a4: mov    rdi,r15
    0x25f22a7: call   1e3be40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::Allocator()@plt>
    0x25f22ac: lea    rdi,[rsp+0x10]
    0x25f22b1: mov    rsi,r15
    0x25f22b4: call   1eb41e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor> const&)@plt>
    0x25f22b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f22be: test   rdi,rdi
    0x25f22c1: je     25f22e6
    0x25f22c3: mov    rsi,r14
    0x25f22c6: call   1dfec50 <GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f22cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f22d0: mov    QWORD PTR [rbx],rax
    0x25f22d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f22d8: mov    QWORD PTR [rbx+0x8],rax
    0x25f22dc: xorps  xmm0,xmm0
    0x25f22df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f22e4: jmp    25f22ec
    0x25f22e6: xorps  xmm0,xmm0
    0x25f22e9: movups XMMWORD PTR [rbx],xmm0
    0x25f22ec: lea    rdi,[rsp+0x10]
    0x25f22f1: call   1f9f730 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::~shared_ptr()@plt>
    0x25f22f6: lea    rdi,[rsp+0x8]
    0x25f22fb: call   1e40300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::~Allocator()@plt>
    0x25f2300: mov    rax,rbx
    0x25f2303: add    rsp,0x20
    0x25f2307: pop    rbx
    0x25f2308: pop    r14
    0x25f230a: pop    r15
    0x25f230c: ret
    0x25f230d: mov    rbx,rax
    0x25f2310: lea    rdi,[rsp+0x10]
    0x25f2315: call   1f9f730 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::~shared_ptr()@plt>
    0x25f231a: jmp    25f231f
    0x25f231c: mov    rbx,rax
    0x25f231f: lea    rdi,[rsp+0x8]
    0x25f2324: call   1e40300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::~Allocator()@plt>
    0x25f2329: mov    rdi,rbx
    0x25f232c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f2290";
}
// XP2 pending 0x25f2340
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f2340: xor    eax,eax
    0x25f2342: cmp    QWORD PTR [rsi],0x0
    0x25f2346: sete   al
    0x25f2349: lea    eax,[rax+rax*4]
    0x25f234c: ret
    */
    throw "TODO: reconstruct 0x25f2340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>
// XP2 pending 0x24895b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::EffectFactory() {
    /* XP2 assembly
    0x24895b0: push   r14
    0x24895b2: push   rbx
    0x24895b3: push   rax
    0x24895b4: mov    rbx,rdi
    0x24895b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24895bc: mov    rax,QWORD PTR [rip+0x1694875]        # 3b1de38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>+0xa5f90>
    0x24895c3: add    rax,0x10
    0x24895c7: mov    QWORD PTR [rbx],rax
    0x24895ca: lea    rdi,[rip+0xa0e5c7]        # 2e97b98 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2468>
    0x24895d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24895d6: mov    DWORD PTR [rbx+0x8],eax
    0x24895d9: add    rsp,0x8
    0x24895dd: pop    rbx
    0x24895de: pop    r14
    0x24895e0: ret
    0x24895e1: mov    r14,rax
    0x24895e4: mov    rdi,rbx
    0x24895e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24895ec: mov    rdi,r14
    0x24895ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24895b0";
}
// XP2 pending 0x24896d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::~EffectFactory() {
    /* XP2 assembly
    0x24896d0: push   rbx
    0x24896d1: mov    rbx,rdi
    0x24896d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24896d9: mov    rdi,rbx
    0x24896dc: pop    rbx
    0x24896dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24896d0";
}
// XP2 pending 0x24896f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::GetTypeId() const {
    /* XP2 assembly
    0x24896f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24896f3: ret
    */
    throw "TODO: reconstruct 0x24896f0";
}
// XP2 pending 0x2489700
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::GetTypeName() const {
    /* XP2 assembly
    0x2489700: lea    rax,[rip+0xa0e491]        # 2e97b98 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2468>
    0x2489707: ret
    */
    throw "TODO: reconstruct 0x2489700";
}
// XP2 pending 0x2489710
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2489710: ret
    */
    throw "TODO: reconstruct 0x2489710";
}
// XP2 pending 0x2489720
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2489720: mov    al,0x1
    0x2489722: ret
    */
    throw "TODO: reconstruct 0x2489720";
}
// XP2 pending 0x2489730
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2489730: push   r15
    0x2489732: push   r14
    0x2489734: push   rbx
    0x2489735: sub    rsp,0x20
    0x2489739: mov    r14,rdx
    0x248973c: mov    rbx,rdi
    0x248973f: lea    r15,[rsp+0x8]
    0x2489744: mov    rdi,r15
    0x2489747: call   1f8cdb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeaturePrereq>::Allocator()@plt>
    0x248974c: lea    rdi,[rsp+0x10]
    0x2489751: mov    rsi,r15
    0x2489754: call   1ef99c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeaturePrereq> std::__1::shared_ptr<GameEffects::Effects::AdjustFeaturePrereq>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeaturePrereq>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeaturePrereq> const&)@plt>
    0x2489759: mov    rdi,QWORD PTR [rsp+0x10]
    0x248975e: test   rdi,rdi
    0x2489761: je     2489786
    0x2489763: mov    rsi,r14
    0x2489766: call   1e83300 <GameEffects::Effects::AdjustFeaturePrereq::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248976b: mov    rax,QWORD PTR [rsp+0x10]
    0x2489770: mov    QWORD PTR [rbx],rax
    0x2489773: mov    rax,QWORD PTR [rsp+0x18]
    0x2489778: mov    QWORD PTR [rbx+0x8],rax
    0x248977c: xorps  xmm0,xmm0
    0x248977f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2489784: jmp    248978c
    0x2489786: xorps  xmm0,xmm0
    0x2489789: movups XMMWORD PTR [rbx],xmm0
    0x248978c: lea    rdi,[rsp+0x10]
    0x2489791: call   1f563a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeaturePrereq>::~shared_ptr()@plt>
    0x2489796: lea    rdi,[rsp+0x8]
    0x248979b: call   1ea82f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeaturePrereq>::~Allocator()@plt>
    0x24897a0: mov    rax,rbx
    0x24897a3: add    rsp,0x20
    0x24897a7: pop    rbx
    0x24897a8: pop    r14
    0x24897aa: pop    r15
    0x24897ac: ret
    0x24897ad: mov    rbx,rax
    0x24897b0: lea    rdi,[rsp+0x10]
    0x24897b5: call   1f563a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFeaturePrereq>::~shared_ptr()@plt>
    0x24897ba: jmp    24897bf
    0x24897bc: mov    rbx,rax
    0x24897bf: lea    rdi,[rsp+0x8]
    0x24897c4: call   1ea82f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFeaturePrereq>::~Allocator()@plt>
    0x24897c9: mov    rdi,rbx
    0x24897cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2489730";
}
// XP2 pending 0x24897e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeaturePrereq>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24897e0: xor    eax,eax
    0x24897e2: cmp    QWORD PTR [rsi],0x0
    0x24897e6: sete   al
    0x24897e9: lea    eax,[rax+rax*4]
    0x24897ec: ret
    */
    throw "TODO: reconstruct 0x24897e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>
// XP2 pending 0x2489b10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::EffectFactory() {
    /* XP2 assembly
    0x2489b10: push   r14
    0x2489b12: push   rbx
    0x2489b13: push   rax
    0x2489b14: mov    rbx,rdi
    0x2489b17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2489b1c: mov    rax,QWORD PTR [rip+0x1685625]        # 3b0f148 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>+0x971e0>
    0x2489b23: add    rax,0x10
    0x2489b27: mov    QWORD PTR [rbx],rax
    0x2489b2a: lea    rdi,[rip+0x988b0e]        # 2e1263f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb8f>
    0x2489b31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2489b36: mov    DWORD PTR [rbx+0x8],eax
    0x2489b39: add    rsp,0x8
    0x2489b3d: pop    rbx
    0x2489b3e: pop    r14
    0x2489b40: ret
    0x2489b41: mov    r14,rax
    0x2489b44: mov    rdi,rbx
    0x2489b47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2489b4c: mov    rdi,r14
    0x2489b4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2489b10";
}
// XP2 pending 0x2489c30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2489c30: push   rbx
    0x2489c31: mov    rbx,rdi
    0x2489c34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2489c39: mov    rdi,rbx
    0x2489c3c: pop    rbx
    0x2489c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2489c30";
}
// XP2 pending 0x2489c50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x2489c50: mov    eax,DWORD PTR [rdi+0x8]
    0x2489c53: ret
    */
    throw "TODO: reconstruct 0x2489c50";
}
// XP2 pending 0x2489c60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x2489c60: lea    rax,[rip+0x9889d8]        # 2e1263f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb8f>
    0x2489c67: ret
    */
    throw "TODO: reconstruct 0x2489c60";
}
// XP2 pending 0x2489c70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2489c70: ret
    */
    throw "TODO: reconstruct 0x2489c70";
}
// XP2 pending 0x2489c80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2489c80: mov    al,0x1
    0x2489c82: ret
    */
    throw "TODO: reconstruct 0x2489c80";
}
// XP2 pending 0x2489c90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2489c90: push   r15
    0x2489c92: push   r14
    0x2489c94: push   rbx
    0x2489c95: sub    rsp,0x20
    0x2489c99: mov    r14,rdx
    0x2489c9c: mov    rbx,rdi
    0x2489c9f: lea    r15,[rsp+0x8]
    0x2489ca4: mov    rdi,r15
    0x2489ca7: call   1f657a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFlatBonus>::Allocator()@plt>
    0x2489cac: lea    rdi,[rsp+0x10]
    0x2489cb1: mov    rsi,r15
    0x2489cb4: call   1f7d320 <std::__1::shared_ptr<GameEffects::Effects::AdjustFlatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustFlatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFlatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFlatBonus> const&)@plt>
    0x2489cb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2489cbe: test   rdi,rdi
    0x2489cc1: je     2489ce6
    0x2489cc3: mov    rsi,r14
    0x2489cc6: call   1e5b320 <GameEffects::Effects::AdjustFlatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2489ccb: mov    rax,QWORD PTR [rsp+0x10]
    0x2489cd0: mov    QWORD PTR [rbx],rax
    0x2489cd3: mov    rax,QWORD PTR [rsp+0x18]
    0x2489cd8: mov    QWORD PTR [rbx+0x8],rax
    0x2489cdc: xorps  xmm0,xmm0
    0x2489cdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2489ce4: jmp    2489cec
    0x2489ce6: xorps  xmm0,xmm0
    0x2489ce9: movups XMMWORD PTR [rbx],xmm0
    0x2489cec: lea    rdi,[rsp+0x10]
    0x2489cf1: call   1e787d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFlatBonus>::~shared_ptr()@plt>
    0x2489cf6: lea    rdi,[rsp+0x8]
    0x2489cfb: call   1f68360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFlatBonus>::~Allocator()@plt>
    0x2489d00: mov    rax,rbx
    0x2489d03: add    rsp,0x20
    0x2489d07: pop    rbx
    0x2489d08: pop    r14
    0x2489d0a: pop    r15
    0x2489d0c: ret
    0x2489d0d: mov    rbx,rax
    0x2489d10: lea    rdi,[rsp+0x10]
    0x2489d15: call   1e787d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFlatBonus>::~shared_ptr()@plt>
    0x2489d1a: jmp    2489d1f
    0x2489d1c: mov    rbx,rax
    0x2489d1f: lea    rdi,[rsp+0x8]
    0x2489d24: call   1f68360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFlatBonus>::~Allocator()@plt>
    0x2489d29: mov    rdi,rbx
    0x2489d2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2489c90";
}
// XP2 pending 0x2489d40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFlatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2489d40: xor    eax,eax
    0x2489d42: cmp    QWORD PTR [rsi],0x0
    0x2489d46: sete   al
    0x2489d49: lea    eax,[rax+rax*4]
    0x2489d4c: ret
    */
    throw "TODO: reconstruct 0x2489d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>
// XP2 pending 0x248a070
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x248a070: push   r14
    0x248a072: push   rbx
    0x248a073: push   rax
    0x248a074: mov    rbx,rdi
    0x248a077: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248a07c: mov    rax,QWORD PTR [rip+0x167de4d]        # 3b07ed0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>+0x8fea8>
    0x248a083: add    rax,0x10
    0x248a087: mov    QWORD PTR [rbx],rax
    0x248a08a: lea    rdi,[rip+0xa0db24]        # 2e97bb5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2485>
    0x248a091: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248a096: mov    DWORD PTR [rbx+0x8],eax
    0x248a099: add    rsp,0x8
    0x248a09d: pop    rbx
    0x248a09e: pop    r14
    0x248a0a0: ret
    0x248a0a1: mov    r14,rax
    0x248a0a4: mov    rdi,rbx
    0x248a0a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248a0ac: mov    rdi,r14
    0x248a0af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248a070";
}
// XP2 pending 0x248a190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x248a190: push   rbx
    0x248a191: mov    rbx,rdi
    0x248a194: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248a199: mov    rdi,rbx
    0x248a19c: pop    rbx
    0x248a19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248a190";
}
// XP2 pending 0x248a1b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x248a1b0: mov    eax,DWORD PTR [rdi+0x8]
    0x248a1b3: ret
    */
    throw "TODO: reconstruct 0x248a1b0";
}
// XP2 pending 0x248a1c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x248a1c0: lea    rax,[rip+0xa0d9ee]        # 2e97bb5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2485>
    0x248a1c7: ret
    */
    throw "TODO: reconstruct 0x248a1c0";
}
// XP2 pending 0x248a1d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248a1d0: ret
    */
    throw "TODO: reconstruct 0x248a1d0";
}
// XP2 pending 0x248a1e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248a1e0: mov    al,0x1
    0x248a1e2: ret
    */
    throw "TODO: reconstruct 0x248a1e0";
}
// XP2 pending 0x248a1f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248a1f0: push   r15
    0x248a1f2: push   r14
    0x248a1f4: push   rbx
    0x248a1f5: sub    rsp,0x20
    0x248a1f9: mov    r14,rdx
    0x248a1fc: mov    rbx,rdi
    0x248a1ff: lea    r15,[rsp+0x8]
    0x248a204: mov    rdi,r15
    0x248a207: call   1ec2220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFollowerYieldModifier>::Allocator()@plt>
    0x248a20c: lea    rdi,[rsp+0x10]
    0x248a211: mov    rsi,r15
    0x248a214: call   1e564b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFollowerYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustFollowerYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFollowerYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFollowerYieldModifier> const&)@plt>
    0x248a219: mov    rdi,QWORD PTR [rsp+0x10]
    0x248a21e: test   rdi,rdi
    0x248a221: je     248a246
    0x248a223: mov    rsi,r14
    0x248a226: call   1e75120 <GameEffects::Effects::AdjustFollowerYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248a22b: mov    rax,QWORD PTR [rsp+0x10]
    0x248a230: mov    QWORD PTR [rbx],rax
    0x248a233: mov    rax,QWORD PTR [rsp+0x18]
    0x248a238: mov    QWORD PTR [rbx+0x8],rax
    0x248a23c: xorps  xmm0,xmm0
    0x248a23f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248a244: jmp    248a24c
    0x248a246: xorps  xmm0,xmm0
    0x248a249: movups XMMWORD PTR [rbx],xmm0
    0x248a24c: lea    rdi,[rsp+0x10]
    0x248a251: call   1f85e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustFollowerYieldModifier>::~shared_ptr()@plt>
    0x248a256: lea    rdi,[rsp+0x8]
    0x248a25b: call   1e105d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFollowerYieldModifier>::~Allocator()@plt>
    0x248a260: mov    rax,rbx
    0x248a263: add    rsp,0x20
    0x248a267: pop    rbx
    0x248a268: pop    r14
    0x248a26a: pop    r15
    0x248a26c: ret
    0x248a26d: mov    rbx,rax
    0x248a270: lea    rdi,[rsp+0x10]
    0x248a275: call   1f85e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustFollowerYieldModifier>::~shared_ptr()@plt>
    0x248a27a: jmp    248a27f
    0x248a27c: mov    rbx,rax
    0x248a27f: lea    rdi,[rsp+0x8]
    0x248a284: call   1e105d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFollowerYieldModifier>::~Allocator()@plt>
    0x248a289: mov    rdi,rbx
    0x248a28c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248a1f0";
}
// XP2 pending 0x248a2a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248a2a0: xor    eax,eax
    0x248a2a2: cmp    QWORD PTR [rsi],0x0
    0x248a2a6: sete   al
    0x248a2a9: lea    eax,[rax+rax*4]
    0x248a2ac: ret
    */
    throw "TODO: reconstruct 0x248a2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>
// XP2 pending 0x248a5d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::EffectFactory() {
    /* XP2 assembly
    0x248a5d0: push   r14
    0x248a5d2: push   rbx
    0x248a5d3: push   rax
    0x248a5d4: mov    rbx,rdi
    0x248a5d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248a5dc: mov    rax,QWORD PTR [rip+0x168fbe5]        # 3b1a1c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>+0xa20e0>
    0x248a5e3: add    rax,0x10
    0x248a5e7: mov    QWORD PTR [rbx],rax
    0x248a5ea: lea    rdi,[rip+0xa0d5ea]        # 2e97bdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24ab>
    0x248a5f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248a5f6: mov    DWORD PTR [rbx+0x8],eax
    0x248a5f9: add    rsp,0x8
    0x248a5fd: pop    rbx
    0x248a5fe: pop    r14
    0x248a600: ret
    0x248a601: mov    r14,rax
    0x248a604: mov    rdi,rbx
    0x248a607: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248a60c: mov    rdi,r14
    0x248a60f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248a5d0";
}
// XP2 pending 0x248a6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::~EffectFactory() {
    /* XP2 assembly
    0x248a6f0: push   rbx
    0x248a6f1: mov    rbx,rdi
    0x248a6f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248a6f9: mov    rdi,rbx
    0x248a6fc: pop    rbx
    0x248a6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248a6f0";
}
// XP2 pending 0x248a710
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::GetTypeId() const {
    /* XP2 assembly
    0x248a710: mov    eax,DWORD PTR [rdi+0x8]
    0x248a713: ret
    */
    throw "TODO: reconstruct 0x248a710";
}
// XP2 pending 0x248a720
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::GetTypeName() const {
    /* XP2 assembly
    0x248a720: lea    rax,[rip+0xa0d4b4]        # 2e97bdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24ab>
    0x248a727: ret
    */
    throw "TODO: reconstruct 0x248a720";
}
// XP2 pending 0x248a730
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248a730: ret
    */
    throw "TODO: reconstruct 0x248a730";
}
// XP2 pending 0x248a740
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248a740: mov    al,0x1
    0x248a742: ret
    */
    throw "TODO: reconstruct 0x248a740";
}
// XP2 pending 0x248a750
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248a750: push   r15
    0x248a752: push   r14
    0x248a754: push   rbx
    0x248a755: sub    rsp,0x20
    0x248a759: mov    r14,rdx
    0x248a75c: mov    rbx,rdi
    0x248a75f: lea    r15,[rsp+0x8]
    0x248a764: mov    rdi,r15
    0x248a767: call   1e42db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustForbidLandRoute>::Allocator()@plt>
    0x248a76c: lea    rdi,[rsp+0x10]
    0x248a771: mov    rsi,r15
    0x248a774: call   1f7e890 <std::__1::shared_ptr<GameEffects::Effects::AdjustForbidLandRoute> std::__1::shared_ptr<GameEffects::Effects::AdjustForbidLandRoute>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustForbidLandRoute>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustForbidLandRoute> const&)@plt>
    0x248a779: mov    rdi,QWORD PTR [rsp+0x10]
    0x248a77e: test   rdi,rdi
    0x248a781: je     248a7a6
    0x248a783: mov    rsi,r14
    0x248a786: call   1f92100 <GameEffects::Effects::AdjustForbidLandRoute::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248a78b: mov    rax,QWORD PTR [rsp+0x10]
    0x248a790: mov    QWORD PTR [rbx],rax
    0x248a793: mov    rax,QWORD PTR [rsp+0x18]
    0x248a798: mov    QWORD PTR [rbx+0x8],rax
    0x248a79c: xorps  xmm0,xmm0
    0x248a79f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248a7a4: jmp    248a7ac
    0x248a7a6: xorps  xmm0,xmm0
    0x248a7a9: movups XMMWORD PTR [rbx],xmm0
    0x248a7ac: lea    rdi,[rsp+0x10]
    0x248a7b1: call   1e88520 <std::__1::shared_ptr<GameEffects::Effects::AdjustForbidLandRoute>::~shared_ptr()@plt>
    0x248a7b6: lea    rdi,[rsp+0x8]
    0x248a7bb: call   1e71cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustForbidLandRoute>::~Allocator()@plt>
    0x248a7c0: mov    rax,rbx
    0x248a7c3: add    rsp,0x20
    0x248a7c7: pop    rbx
    0x248a7c8: pop    r14
    0x248a7ca: pop    r15
    0x248a7cc: ret
    0x248a7cd: mov    rbx,rax
    0x248a7d0: lea    rdi,[rsp+0x10]
    0x248a7d5: call   1e88520 <std::__1::shared_ptr<GameEffects::Effects::AdjustForbidLandRoute>::~shared_ptr()@plt>
    0x248a7da: jmp    248a7df
    0x248a7dc: mov    rbx,rax
    0x248a7df: lea    rdi,[rsp+0x8]
    0x248a7e4: call   1e71cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustForbidLandRoute>::~Allocator()@plt>
    0x248a7e9: mov    rdi,rbx
    0x248a7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248a750";
}
// XP2 pending 0x248a800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248a800: xor    eax,eax
    0x248a802: cmp    QWORD PTR [rsi],0x0
    0x248a806: sete   al
    0x248a809: lea    eax,[rax+rax*4]
    0x248a80c: ret
    */
    throw "TODO: reconstruct 0x248a800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>
// XP2 pending 0x248ab30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::EffectFactory() {
    /* XP2 assembly
    0x248ab30: push   r14
    0x248ab32: push   rbx
    0x248ab33: push   rax
    0x248ab34: mov    rbx,rdi
    0x248ab37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248ab3c: mov    rax,QWORD PTR [rip+0x1690a25]        # 3b1b568 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>+0xa33c0>
    0x248ab43: add    rax,0x10
    0x248ab47: mov    QWORD PTR [rbx],rax
    0x248ab4a: lea    rdi,[rip+0xa0d0aa]        # 2e97bfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24cb>
    0x248ab51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248ab56: mov    DWORD PTR [rbx+0x8],eax
    0x248ab59: add    rsp,0x8
    0x248ab5d: pop    rbx
    0x248ab5e: pop    r14
    0x248ab60: ret
    0x248ab61: mov    r14,rax
    0x248ab64: mov    rdi,rbx
    0x248ab67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248ab6c: mov    rdi,r14
    0x248ab6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248ab30";
}
// XP2 pending 0x248ac50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::~EffectFactory() {
    /* XP2 assembly
    0x248ac50: push   rbx
    0x248ac51: mov    rbx,rdi
    0x248ac54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248ac59: mov    rdi,rbx
    0x248ac5c: pop    rbx
    0x248ac5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248ac50";
}
// XP2 pending 0x248ac70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::GetTypeId() const {
    /* XP2 assembly
    0x248ac70: mov    eax,DWORD PTR [rdi+0x8]
    0x248ac73: ret
    */
    throw "TODO: reconstruct 0x248ac70";
}
// XP2 pending 0x248ac80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::GetTypeName() const {
    /* XP2 assembly
    0x248ac80: lea    rax,[rip+0xa0cf74]        # 2e97bfb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x24cb>
    0x248ac87: ret
    */
    throw "TODO: reconstruct 0x248ac80";
}
// XP2 pending 0x248ac90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248ac90: ret
    */
    throw "TODO: reconstruct 0x248ac90";
}
// XP2 pending 0x248aca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248aca0: mov    al,0x1
    0x248aca2: ret
    */
    throw "TODO: reconstruct 0x248aca0";
}
// XP2 pending 0x248acb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248acb0: push   r15
    0x248acb2: push   r14
    0x248acb4: push   rbx
    0x248acb5: sub    rsp,0x20
    0x248acb9: mov    r14,rdx
    0x248acbc: mov    rbx,rdi
    0x248acbf: lea    r15,[rsp+0x8]
    0x248acc4: mov    rdi,r15
    0x248acc7: call   1f5a940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::Allocator()@plt>
    0x248accc: lea    rdi,[rsp+0x10]
    0x248acd1: mov    rsi,r15
    0x248acd4: call   1f564b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv> const&)@plt>
    0x248acd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248acde: test   rdi,rdi
    0x248ace1: je     248ad06
    0x248ace3: mov    rsi,r14
    0x248ace6: call   1eb0900 <GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248aceb: mov    rax,QWORD PTR [rsp+0x10]
    0x248acf0: mov    QWORD PTR [rbx],rax
    0x248acf3: mov    rax,QWORD PTR [rsp+0x18]
    0x248acf8: mov    QWORD PTR [rbx+0x8],rax
    0x248acfc: xorps  xmm0,xmm0
    0x248acff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248ad04: jmp    248ad0c
    0x248ad06: xorps  xmm0,xmm0
    0x248ad09: movups XMMWORD PTR [rbx],xmm0
    0x248ad0c: lea    rdi,[rsp+0x10]
    0x248ad11: call   1ee2ef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::~shared_ptr()@plt>
    0x248ad16: lea    rdi,[rsp+0x8]
    0x248ad1b: call   1f96af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::~Allocator()@plt>
    0x248ad20: mov    rax,rbx
    0x248ad23: add    rsp,0x20
    0x248ad27: pop    rbx
    0x248ad28: pop    r14
    0x248ad2a: pop    r15
    0x248ad2c: ret
    0x248ad2d: mov    rbx,rax
    0x248ad30: lea    rdi,[rsp+0x10]
    0x248ad35: call   1ee2ef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::~shared_ptr()@plt>
    0x248ad3a: jmp    248ad3f
    0x248ad3c: mov    rbx,rax
    0x248ad3f: lea    rdi,[rsp+0x8]
    0x248ad44: call   1f96af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::~Allocator()@plt>
    0x248ad49: mov    rdi,rbx
    0x248ad4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248acb0";
}
// XP2 pending 0x248ad60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248ad60: xor    eax,eax
    0x248ad62: cmp    QWORD PTR [rsi],0x0
    0x248ad66: sete   al
    0x248ad69: lea    eax,[rax+rax*4]
    0x248ad6c: ret
    */
    throw "TODO: reconstruct 0x248ad60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>
// XP2 pending 0x248b090
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::EffectFactory() {
    /* XP2 assembly
    0x248b090: push   r14
    0x248b092: push   rbx
    0x248b093: push   rax
    0x248b094: mov    rbx,rdi
    0x248b097: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248b09c: mov    rax,QWORD PTR [rip+0x168585d]        # 3b10900 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>+0x98698>
    0x248b0a3: add    rax,0x10
    0x248b0a7: mov    QWORD PTR [rbx],rax
    0x248b0aa: lea    rdi,[rip+0xa0cb85]        # 2e97c36 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2506>
    0x248b0b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248b0b6: mov    DWORD PTR [rbx+0x8],eax
    0x248b0b9: add    rsp,0x8
    0x248b0bd: pop    rbx
    0x248b0be: pop    r14
    0x248b0c0: ret
    0x248b0c1: mov    r14,rax
    0x248b0c4: mov    rdi,rbx
    0x248b0c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248b0cc: mov    rdi,r14
    0x248b0cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248b090";
}
// XP2 pending 0x248b1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::~EffectFactory() {
    /* XP2 assembly
    0x248b1b0: push   rbx
    0x248b1b1: mov    rbx,rdi
    0x248b1b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248b1b9: mov    rdi,rbx
    0x248b1bc: pop    rbx
    0x248b1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248b1b0";
}
// XP2 pending 0x248b1d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::GetTypeId() const {
    /* XP2 assembly
    0x248b1d0: mov    eax,DWORD PTR [rdi+0x8]
    0x248b1d3: ret
    */
    throw "TODO: reconstruct 0x248b1d0";
}
// XP2 pending 0x248b1e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::GetTypeName() const {
    /* XP2 assembly
    0x248b1e0: lea    rax,[rip+0xa0ca4f]        # 2e97c36 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2506>
    0x248b1e7: ret
    */
    throw "TODO: reconstruct 0x248b1e0";
}
// XP2 pending 0x248b1f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248b1f0: ret
    */
    throw "TODO: reconstruct 0x248b1f0";
}
// XP2 pending 0x248b200
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248b200: mov    al,0x1
    0x248b202: ret
    */
    throw "TODO: reconstruct 0x248b200";
}
// XP2 pending 0x248b210
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248b210: push   r15
    0x248b212: push   r14
    0x248b214: push   rbx
    0x248b215: sub    rsp,0x20
    0x248b219: mov    r14,rdx
    0x248b21c: mov    rbx,rdi
    0x248b21f: lea    r15,[rsp+0x8]
    0x248b224: mov    rdi,r15
    0x248b227: call   1ecfcd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::Allocator()@plt>
    0x248b22c: lea    rdi,[rsp+0x10]
    0x248b231: mov    rsi,r15
    0x248b234: call   1e8bfe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostWonderEra> const&)@plt>
    0x248b239: mov    rdi,QWORD PTR [rsp+0x10]
    0x248b23e: test   rdi,rdi
    0x248b241: je     248b266
    0x248b243: mov    rsi,r14
    0x248b246: call   1e46d90 <GameEffects::Effects::AdjustFreeCivicBoostWonderEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248b24b: mov    rax,QWORD PTR [rsp+0x10]
    0x248b250: mov    QWORD PTR [rbx],rax
    0x248b253: mov    rax,QWORD PTR [rsp+0x18]
    0x248b258: mov    QWORD PTR [rbx+0x8],rax
    0x248b25c: xorps  xmm0,xmm0
    0x248b25f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248b264: jmp    248b26c
    0x248b266: xorps  xmm0,xmm0
    0x248b269: movups XMMWORD PTR [rbx],xmm0
    0x248b26c: lea    rdi,[rsp+0x10]
    0x248b271: call   1e43130 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::~shared_ptr()@plt>
    0x248b276: lea    rdi,[rsp+0x8]
    0x248b27b: call   1e9bbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::~Allocator()@plt>
    0x248b280: mov    rax,rbx
    0x248b283: add    rsp,0x20
    0x248b287: pop    rbx
    0x248b288: pop    r14
    0x248b28a: pop    r15
    0x248b28c: ret
    0x248b28d: mov    rbx,rax
    0x248b290: lea    rdi,[rsp+0x10]
    0x248b295: call   1e43130 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::~shared_ptr()@plt>
    0x248b29a: jmp    248b29f
    0x248b29c: mov    rbx,rax
    0x248b29f: lea    rdi,[rsp+0x8]
    0x248b2a4: call   1e9bbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::~Allocator()@plt>
    0x248b2a9: mov    rdi,rbx
    0x248b2ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248b210";
}
// XP2 pending 0x248b2c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostWonderEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248b2c0: xor    eax,eax
    0x248b2c2: cmp    QWORD PTR [rsi],0x0
    0x248b2c6: sete   al
    0x248b2c9: lea    eax,[rax+rax*4]
    0x248b2cc: ret
    */
    throw "TODO: reconstruct 0x248b2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>
// XP2 pending 0x248b5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::EffectFactory() {
    /* XP2 assembly
    0x248b5f0: push   r14
    0x248b5f2: push   rbx
    0x248b5f3: push   rax
    0x248b5f4: mov    rbx,rdi
    0x248b5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248b5fc: mov    rax,QWORD PTR [rip+0x1695d8d]        # 3b21390 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>+0xa9068>
    0x248b603: add    rax,0x10
    0x248b607: mov    QWORD PTR [rbx],rax
    0x248b60a: lea    rdi,[rip+0xa0c64f]        # 2e97c60 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2530>
    0x248b611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248b616: mov    DWORD PTR [rbx+0x8],eax
    0x248b619: add    rsp,0x8
    0x248b61d: pop    rbx
    0x248b61e: pop    r14
    0x248b620: ret
    0x248b621: mov    r14,rax
    0x248b624: mov    rdi,rbx
    0x248b627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248b62c: mov    rdi,r14
    0x248b62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248b5f0";
}
// XP2 pending 0x248b710
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::~EffectFactory() {
    /* XP2 assembly
    0x248b710: push   rbx
    0x248b711: mov    rbx,rdi
    0x248b714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248b719: mov    rdi,rbx
    0x248b71c: pop    rbx
    0x248b71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248b710";
}
// XP2 pending 0x248b730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::GetTypeId() const {
    /* XP2 assembly
    0x248b730: mov    eax,DWORD PTR [rdi+0x8]
    0x248b733: ret
    */
    throw "TODO: reconstruct 0x248b730";
}
// XP2 pending 0x248b740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::GetTypeName() const {
    /* XP2 assembly
    0x248b740: lea    rax,[rip+0xa0c519]        # 2e97c60 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2530>
    0x248b747: ret
    */
    throw "TODO: reconstruct 0x248b740";
}
// XP2 pending 0x248b750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248b750: ret
    */
    throw "TODO: reconstruct 0x248b750";
}
// XP2 pending 0x248b760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248b760: mov    al,0x1
    0x248b762: ret
    */
    throw "TODO: reconstruct 0x248b760";
}
// XP2 pending 0x248b770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248b770: push   r15
    0x248b772: push   r14
    0x248b774: push   rbx
    0x248b775: sub    rsp,0x20
    0x248b779: mov    r14,rdx
    0x248b77c: mov    rbx,rdi
    0x248b77f: lea    r15,[rsp+0x8]
    0x248b784: mov    rdi,r15
    0x248b787: call   1e3e520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::Allocator()@plt>
    0x248b78c: lea    rdi,[rsp+0x10]
    0x248b791: mov    rsi,r15
    0x248b794: call   1e53570 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv> const&)@plt>
    0x248b799: mov    rdi,QWORD PTR [rsp+0x10]
    0x248b79e: test   rdi,rdi
    0x248b7a1: je     248b7c6
    0x248b7a3: mov    rsi,r14
    0x248b7a6: call   1f02a60 <GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248b7ab: mov    rax,QWORD PTR [rsp+0x10]
    0x248b7b0: mov    QWORD PTR [rbx],rax
    0x248b7b3: mov    rax,QWORD PTR [rsp+0x18]
    0x248b7b8: mov    QWORD PTR [rbx+0x8],rax
    0x248b7bc: xorps  xmm0,xmm0
    0x248b7bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248b7c4: jmp    248b7cc
    0x248b7c6: xorps  xmm0,xmm0
    0x248b7c9: movups XMMWORD PTR [rbx],xmm0
    0x248b7cc: lea    rdi,[rsp+0x10]
    0x248b7d1: call   1e0cb00 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::~shared_ptr()@plt>
    0x248b7d6: lea    rdi,[rsp+0x8]
    0x248b7db: call   1eac7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::~Allocator()@plt>
    0x248b7e0: mov    rax,rbx
    0x248b7e3: add    rsp,0x20
    0x248b7e7: pop    rbx
    0x248b7e8: pop    r14
    0x248b7ea: pop    r15
    0x248b7ec: ret
    0x248b7ed: mov    rbx,rax
    0x248b7f0: lea    rdi,[rsp+0x10]
    0x248b7f5: call   1e0cb00 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::~shared_ptr()@plt>
    0x248b7fa: jmp    248b7ff
    0x248b7fc: mov    rbx,rax
    0x248b7ff: lea    rdi,[rsp+0x8]
    0x248b804: call   1eac7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::~Allocator()@plt>
    0x248b809: mov    rdi,rbx
    0x248b80c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248b770";
}
// XP2 pending 0x248b820
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248b820: xor    eax,eax
    0x248b822: cmp    QWORD PTR [rsi],0x0
    0x248b826: sete   al
    0x248b829: lea    eax,[rax+rax*4]
    0x248b82c: ret
    */
    throw "TODO: reconstruct 0x248b820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>
// XP2 pending 0x248bb50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::EffectFactory() {
    /* XP2 assembly
    0x248bb50: push   r14
    0x248bb52: push   rbx
    0x248bb53: push   rax
    0x248bb54: mov    rbx,rdi
    0x248bb57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248bb5c: mov    rax,QWORD PTR [rip+0x167bdad]        # 3b07910 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>+0x8f528>
    0x248bb63: add    rax,0x10
    0x248bb67: mov    QWORD PTR [rbx],rax
    0x248bb6a: lea    rdi,[rip+0xa0c129]        # 2e97c9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x256a>
    0x248bb71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248bb76: mov    DWORD PTR [rbx+0x8],eax
    0x248bb79: add    rsp,0x8
    0x248bb7d: pop    rbx
    0x248bb7e: pop    r14
    0x248bb80: ret
    0x248bb81: mov    r14,rax
    0x248bb84: mov    rdi,rbx
    0x248bb87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248bb8c: mov    rdi,r14
    0x248bb8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248bb50";
}
// XP2 pending 0x248bc70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::~EffectFactory() {
    /* XP2 assembly
    0x248bc70: push   rbx
    0x248bc71: mov    rbx,rdi
    0x248bc74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248bc79: mov    rdi,rbx
    0x248bc7c: pop    rbx
    0x248bc7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248bc70";
}
// XP2 pending 0x248bc90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::GetTypeId() const {
    /* XP2 assembly
    0x248bc90: mov    eax,DWORD PTR [rdi+0x8]
    0x248bc93: ret
    */
    throw "TODO: reconstruct 0x248bc90";
}
// XP2 pending 0x248bca0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::GetTypeName() const {
    /* XP2 assembly
    0x248bca0: lea    rax,[rip+0xa0bff3]        # 2e97c9a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x256a>
    0x248bca7: ret
    */
    throw "TODO: reconstruct 0x248bca0";
}
// XP2 pending 0x248bcb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248bcb0: ret
    */
    throw "TODO: reconstruct 0x248bcb0";
}
// XP2 pending 0x248bcc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248bcc0: mov    al,0x1
    0x248bcc2: ret
    */
    throw "TODO: reconstruct 0x248bcc0";
}
// XP2 pending 0x248bcd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248bcd0: push   r15
    0x248bcd2: push   r14
    0x248bcd4: push   rbx
    0x248bcd5: sub    rsp,0x20
    0x248bcd9: mov    r14,rdx
    0x248bcdc: mov    rbx,rdi
    0x248bcdf: lea    r15,[rsp+0x8]
    0x248bce4: mov    rdi,r15
    0x248bce7: call   1e21da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::Allocator()@plt>
    0x248bcec: lea    rdi,[rsp+0x10]
    0x248bcf1: mov    rsi,r15
    0x248bcf4: call   1ef3e80 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostWonderEra> std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostWonderEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostWonderEra> const&)@plt>
    0x248bcf9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248bcfe: test   rdi,rdi
    0x248bd01: je     248bd26
    0x248bd03: mov    rsi,r14
    0x248bd06: call   1e2e7d0 <GameEffects::Effects::AdjustFreeTechBoostWonderEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248bd0b: mov    rax,QWORD PTR [rsp+0x10]
    0x248bd10: mov    QWORD PTR [rbx],rax
    0x248bd13: mov    rax,QWORD PTR [rsp+0x18]
    0x248bd18: mov    QWORD PTR [rbx+0x8],rax
    0x248bd1c: xorps  xmm0,xmm0
    0x248bd1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248bd24: jmp    248bd2c
    0x248bd26: xorps  xmm0,xmm0
    0x248bd29: movups XMMWORD PTR [rbx],xmm0
    0x248bd2c: lea    rdi,[rsp+0x10]
    0x248bd31: call   1e74940 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::~shared_ptr()@plt>
    0x248bd36: lea    rdi,[rsp+0x8]
    0x248bd3b: call   1f66550 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::~Allocator()@plt>
    0x248bd40: mov    rax,rbx
    0x248bd43: add    rsp,0x20
    0x248bd47: pop    rbx
    0x248bd48: pop    r14
    0x248bd4a: pop    r15
    0x248bd4c: ret
    0x248bd4d: mov    rbx,rax
    0x248bd50: lea    rdi,[rsp+0x10]
    0x248bd55: call   1e74940 <std::__1::shared_ptr<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::~shared_ptr()@plt>
    0x248bd5a: jmp    248bd5f
    0x248bd5c: mov    rbx,rax
    0x248bd5f: lea    rdi,[rsp+0x8]
    0x248bd64: call   1f66550 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::~Allocator()@plt>
    0x248bd69: mov    rdi,rbx
    0x248bd6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248bcd0";
}
// XP2 pending 0x248bd80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostWonderEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248bd80: xor    eax,eax
    0x248bd82: cmp    QWORD PTR [rsi],0x0
    0x248bd86: sete   al
    0x248bd89: lea    eax,[rax+rax*4]
    0x248bd8c: ret
    */
    throw "TODO: reconstruct 0x248bd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>
// XP2 pending 0x248c0b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::EffectFactory() {
    /* XP2 assembly
    0x248c0b0: push   r14
    0x248c0b2: push   rbx
    0x248c0b3: push   rax
    0x248c0b4: mov    rbx,rdi
    0x248c0b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248c0bc: mov    rax,QWORD PTR [rip+0x16895e5]        # 3b156a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>+0x9d200>
    0x248c0c3: add    rax,0x10
    0x248c0c7: mov    QWORD PTR [rbx],rax
    0x248c0ca: lea    rdi,[rip+0xa0bbf2]        # 2e97cc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2593>
    0x248c0d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248c0d6: mov    DWORD PTR [rbx+0x8],eax
    0x248c0d9: add    rsp,0x8
    0x248c0dd: pop    rbx
    0x248c0de: pop    r14
    0x248c0e0: ret
    0x248c0e1: mov    r14,rax
    0x248c0e4: mov    rdi,rbx
    0x248c0e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248c0ec: mov    rdi,r14
    0x248c0ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248c0b0";
}
// XP2 pending 0x248c1d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::~EffectFactory() {
    /* XP2 assembly
    0x248c1d0: push   rbx
    0x248c1d1: mov    rbx,rdi
    0x248c1d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248c1d9: mov    rdi,rbx
    0x248c1dc: pop    rbx
    0x248c1dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248c1d0";
}
// XP2 pending 0x248c1f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::GetTypeId() const {
    /* XP2 assembly
    0x248c1f0: mov    eax,DWORD PTR [rdi+0x8]
    0x248c1f3: ret
    */
    throw "TODO: reconstruct 0x248c1f0";
}
// XP2 pending 0x248c200
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::GetTypeName() const {
    /* XP2 assembly
    0x248c200: lea    rax,[rip+0xa0babc]        # 2e97cc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2593>
    0x248c207: ret
    */
    throw "TODO: reconstruct 0x248c200";
}
// XP2 pending 0x248c210
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248c210: ret
    */
    throw "TODO: reconstruct 0x248c210";
}
// XP2 pending 0x248c220
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248c220: mov    al,0x1
    0x248c222: ret
    */
    throw "TODO: reconstruct 0x248c220";
}
// XP2 pending 0x248c230
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248c230: push   r15
    0x248c232: push   r14
    0x248c234: push   rbx
    0x248c235: sub    rsp,0x20
    0x248c239: mov    r14,rdx
    0x248c23c: mov    rbx,rdi
    0x248c23f: lea    r15,[rsp+0x8]
    0x248c244: mov    rdi,r15
    0x248c247: call   1f120d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::Allocator()@plt>
    0x248c24c: lea    rdi,[rsp+0x10]
    0x248c251: mov    rsi,r15
    0x248c254: call   1f328c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> std::__1::shared_ptr<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsAllFollowerBeliefs> const&)@plt>
    0x248c259: mov    rdi,QWORD PTR [rsp+0x10]
    0x248c25e: test   rdi,rdi
    0x248c261: je     248c286
    0x248c263: mov    rsi,r14
    0x248c266: call   1eb52c0 <GameEffects::Effects::AdjustGainsAllFollowerBeliefs::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248c26b: mov    rax,QWORD PTR [rsp+0x10]
    0x248c270: mov    QWORD PTR [rbx],rax
    0x248c273: mov    rax,QWORD PTR [rsp+0x18]
    0x248c278: mov    QWORD PTR [rbx+0x8],rax
    0x248c27c: xorps  xmm0,xmm0
    0x248c27f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248c284: jmp    248c28c
    0x248c286: xorps  xmm0,xmm0
    0x248c289: movups XMMWORD PTR [rbx],xmm0
    0x248c28c: lea    rdi,[rsp+0x10]
    0x248c291: call   1ecc820 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::~shared_ptr()@plt>
    0x248c296: lea    rdi,[rsp+0x8]
    0x248c29b: call   1fa1d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::~Allocator()@plt>
    0x248c2a0: mov    rax,rbx
    0x248c2a3: add    rsp,0x20
    0x248c2a7: pop    rbx
    0x248c2a8: pop    r14
    0x248c2aa: pop    r15
    0x248c2ac: ret
    0x248c2ad: mov    rbx,rax
    0x248c2b0: lea    rdi,[rsp+0x10]
    0x248c2b5: call   1ecc820 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::~shared_ptr()@plt>
    0x248c2ba: jmp    248c2bf
    0x248c2bc: mov    rbx,rax
    0x248c2bf: lea    rdi,[rsp+0x8]
    0x248c2c4: call   1fa1d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::~Allocator()@plt>
    0x248c2c9: mov    rdi,rbx
    0x248c2cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248c230";
}
// XP2 pending 0x248c2e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248c2e0: xor    eax,eax
    0x248c2e2: cmp    QWORD PTR [rsi],0x0
    0x248c2e6: sete   al
    0x248c2e9: lea    eax,[rax+rax*4]
    0x248c2ec: ret
    */
    throw "TODO: reconstruct 0x248c2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>
// XP2 pending 0x248c610
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::EffectFactory() {
    /* XP2 assembly
    0x248c610: push   r14
    0x248c612: push   rbx
    0x248c613: push   rax
    0x248c614: mov    rbx,rdi
    0x248c617: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248c61c: mov    rax,QWORD PTR [rip+0x167f185]        # 3b0b7a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>+0x93240>
    0x248c623: add    rax,0x10
    0x248c627: mov    QWORD PTR [rbx],rax
    0x248c62a: lea    rdi,[rip+0xa0b6bb]        # 2e97cec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25bc>
    0x248c631: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248c636: mov    DWORD PTR [rbx+0x8],eax
    0x248c639: add    rsp,0x8
    0x248c63d: pop    rbx
    0x248c63e: pop    r14
    0x248c640: ret
    0x248c641: mov    r14,rax
    0x248c644: mov    rdi,rbx
    0x248c647: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248c64c: mov    rdi,r14
    0x248c64f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248c610";
}
// XP2 pending 0x248c730
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::~EffectFactory() {
    /* XP2 assembly
    0x248c730: push   rbx
    0x248c731: mov    rbx,rdi
    0x248c734: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248c739: mov    rdi,rbx
    0x248c73c: pop    rbx
    0x248c73d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248c730";
}
// XP2 pending 0x248c750
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::GetTypeId() const {
    /* XP2 assembly
    0x248c750: mov    eax,DWORD PTR [rdi+0x8]
    0x248c753: ret
    */
    throw "TODO: reconstruct 0x248c750";
}
// XP2 pending 0x248c760
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::GetTypeName() const {
    /* XP2 assembly
    0x248c760: lea    rax,[rip+0xa0b585]        # 2e97cec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25bc>
    0x248c767: ret
    */
    throw "TODO: reconstruct 0x248c760";
}
// XP2 pending 0x248c770
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248c770: ret
    */
    throw "TODO: reconstruct 0x248c770";
}
// XP2 pending 0x248c780
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248c780: mov    al,0x1
    0x248c782: ret
    */
    throw "TODO: reconstruct 0x248c780";
}
// XP2 pending 0x248c790
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248c790: push   r15
    0x248c792: push   r14
    0x248c794: push   rbx
    0x248c795: sub    rsp,0x20
    0x248c799: mov    r14,rdx
    0x248c79c: mov    rbx,rdi
    0x248c79f: lea    r15,[rsp+0x8]
    0x248c7a4: mov    rdi,r15
    0x248c7a7: call   1ee36b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::Allocator()@plt>
    0x248c7ac: lea    rdi,[rsp+0x10]
    0x248c7b1: mov    rsi,r15
    0x248c7b4: call   1f99820 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> std::__1::shared_ptr<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion> const&)@plt>
    0x248c7b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248c7be: test   rdi,rdi
    0x248c7c1: je     248c7e6
    0x248c7c3: mov    rsi,r14
    0x248c7c6: call   1e71f30 <GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248c7cb: mov    rax,QWORD PTR [rsp+0x10]
    0x248c7d0: mov    QWORD PTR [rbx],rax
    0x248c7d3: mov    rax,QWORD PTR [rsp+0x18]
    0x248c7d8: mov    QWORD PTR [rbx+0x8],rax
    0x248c7dc: xorps  xmm0,xmm0
    0x248c7df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248c7e4: jmp    248c7ec
    0x248c7e6: xorps  xmm0,xmm0
    0x248c7e9: movups XMMWORD PTR [rbx],xmm0
    0x248c7ec: lea    rdi,[rsp+0x10]
    0x248c7f1: call   1e42bc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::~shared_ptr()@plt>
    0x248c7f6: lea    rdi,[rsp+0x8]
    0x248c7fb: call   1f2d890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::~Allocator()@plt>
    0x248c800: mov    rax,rbx
    0x248c803: add    rsp,0x20
    0x248c807: pop    rbx
    0x248c808: pop    r14
    0x248c80a: pop    r15
    0x248c80c: ret
    0x248c80d: mov    rbx,rax
    0x248c810: lea    rdi,[rsp+0x10]
    0x248c815: call   1e42bc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::~shared_ptr()@plt>
    0x248c81a: jmp    248c81f
    0x248c81c: mov    rbx,rax
    0x248c81f: lea    rdi,[rsp+0x8]
    0x248c824: call   1f2d890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::~Allocator()@plt>
    0x248c829: mov    rdi,rbx
    0x248c82c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248c790";
}
// XP2 pending 0x248c840
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248c840: xor    eax,eax
    0x248c842: cmp    QWORD PTR [rsi],0x0
    0x248c846: sete   al
    0x248c849: lea    eax,[rax+rax*4]
    0x248c84c: ret
    */
    throw "TODO: reconstruct 0x248c840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>
// XP2 pending 0x248cb70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::EffectFactory() {
    /* XP2 assembly
    0x248cb70: push   r14
    0x248cb72: push   rbx
    0x248cb73: push   rax
    0x248cb74: mov    rbx,rdi
    0x248cb77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248cb7c: mov    rax,QWORD PTR [rip+0x167b84d]        # 3b083d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>+0x8fda8>
    0x248cb83: add    rax,0x10
    0x248cb87: mov    QWORD PTR [rbx],rax
    0x248cb8a: lea    rdi,[rip+0x985aef]        # 2e12680 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbd0>
    0x248cb91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248cb96: mov    DWORD PTR [rbx+0x8],eax
    0x248cb99: add    rsp,0x8
    0x248cb9d: pop    rbx
    0x248cb9e: pop    r14
    0x248cba0: ret
    0x248cba1: mov    r14,rax
    0x248cba4: mov    rdi,rbx
    0x248cba7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248cbac: mov    rdi,r14
    0x248cbaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248cb70";
}
// XP2 pending 0x248cc90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::~EffectFactory() {
    /* XP2 assembly
    0x248cc90: push   rbx
    0x248cc91: mov    rbx,rdi
    0x248cc94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248cc99: mov    rdi,rbx
    0x248cc9c: pop    rbx
    0x248cc9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248cc90";
}
// XP2 pending 0x248ccb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::GetTypeId() const {
    /* XP2 assembly
    0x248ccb0: mov    eax,DWORD PTR [rdi+0x8]
    0x248ccb3: ret
    */
    throw "TODO: reconstruct 0x248ccb0";
}
// XP2 pending 0x248ccc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::GetTypeName() const {
    /* XP2 assembly
    0x248ccc0: lea    rax,[rip+0x9859b9]        # 2e12680 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbd0>
    0x248ccc7: ret
    */
    throw "TODO: reconstruct 0x248ccc0";
}
// XP2 pending 0x248ccd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248ccd0: ret
    */
    throw "TODO: reconstruct 0x248ccd0";
}
// XP2 pending 0x248cce0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248cce0: mov    al,0x1
    0x248cce2: ret
    */
    throw "TODO: reconstruct 0x248cce0";
}
// XP2 pending 0x248ccf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248ccf0: push   r15
    0x248ccf2: push   r14
    0x248ccf4: push   rbx
    0x248ccf5: sub    rsp,0x20
    0x248ccf9: mov    r14,rdx
    0x248ccfc: mov    rbx,rdi
    0x248ccff: lea    r15,[rsp+0x8]
    0x248cd04: mov    rdi,r15
    0x248cd07: call   1f46560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameProperty>::Allocator()@plt>
    0x248cd0c: lea    rdi,[rsp+0x10]
    0x248cd11: mov    rsi,r15
    0x248cd14: call   1f93760 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustGameProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameProperty> const&)@plt>
    0x248cd19: mov    rdi,QWORD PTR [rsp+0x10]
    0x248cd1e: test   rdi,rdi
    0x248cd21: je     248cd46
    0x248cd23: mov    rsi,r14
    0x248cd26: call   1eebec0 <GameEffects::Effects::AdjustGameProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248cd2b: mov    rax,QWORD PTR [rsp+0x10]
    0x248cd30: mov    QWORD PTR [rbx],rax
    0x248cd33: mov    rax,QWORD PTR [rsp+0x18]
    0x248cd38: mov    QWORD PTR [rbx+0x8],rax
    0x248cd3c: xorps  xmm0,xmm0
    0x248cd3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248cd44: jmp    248cd4c
    0x248cd46: xorps  xmm0,xmm0
    0x248cd49: movups XMMWORD PTR [rbx],xmm0
    0x248cd4c: lea    rdi,[rsp+0x10]
    0x248cd51: call   1ee05c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameProperty>::~shared_ptr()@plt>
    0x248cd56: lea    rdi,[rsp+0x8]
    0x248cd5b: call   1efaa30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameProperty>::~Allocator()@plt>
    0x248cd60: mov    rax,rbx
    0x248cd63: add    rsp,0x20
    0x248cd67: pop    rbx
    0x248cd68: pop    r14
    0x248cd6a: pop    r15
    0x248cd6c: ret
    0x248cd6d: mov    rbx,rax
    0x248cd70: lea    rdi,[rsp+0x10]
    0x248cd75: call   1ee05c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameProperty>::~shared_ptr()@plt>
    0x248cd7a: jmp    248cd7f
    0x248cd7c: mov    rbx,rax
    0x248cd7f: lea    rdi,[rsp+0x8]
    0x248cd84: call   1efaa30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameProperty>::~Allocator()@plt>
    0x248cd89: mov    rdi,rbx
    0x248cd8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248ccf0";
}
// XP2 pending 0x248cda0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248cda0: xor    eax,eax
    0x248cda2: cmp    QWORD PTR [rsi],0x0
    0x248cda6: sete   al
    0x248cda9: lea    eax,[rax+rax*4]
    0x248cdac: ret
    */
    throw "TODO: reconstruct 0x248cda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>
// XP2 pending 0x25f2670
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::EffectFactory() {
    /* XP2 assembly
    0x25f2670: push   r14
    0x25f2672: push   rbx
    0x25f2673: push   rax
    0x25f2674: mov    rbx,rdi
    0x25f2677: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f267c: mov    rax,QWORD PTR [rip+0x1528e8d]        # 3b1b510 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>+0x7bd98>
    0x25f2683: add    rax,0x10
    0x25f2687: mov    QWORD PTR [rbx],rax
    0x25f268a: lea    rdi,[rip+0x8b004e]        # 2ea26df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfaf>
    0x25f2691: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f2696: mov    DWORD PTR [rbx+0x8],eax
    0x25f2699: add    rsp,0x8
    0x25f269d: pop    rbx
    0x25f269e: pop    r14
    0x25f26a0: ret
    0x25f26a1: mov    r14,rax
    0x25f26a4: mov    rdi,rbx
    0x25f26a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f26ac: mov    rdi,r14
    0x25f26af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f2670";
}
// XP2 pending 0x25f2790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::~EffectFactory() {
    /* XP2 assembly
    0x25f2790: push   rbx
    0x25f2791: mov    rbx,rdi
    0x25f2794: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f2799: mov    rdi,rbx
    0x25f279c: pop    rbx
    0x25f279d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f2790";
}
// XP2 pending 0x25f27b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::GetTypeId() const {
    /* XP2 assembly
    0x25f27b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f27b3: ret
    */
    throw "TODO: reconstruct 0x25f27b0";
}
// XP2 pending 0x25f27c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::GetTypeName() const {
    /* XP2 assembly
    0x25f27c0: lea    rax,[rip+0x8aff18]        # 2ea26df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfaf>
    0x25f27c7: ret
    */
    throw "TODO: reconstruct 0x25f27c0";
}
// XP2 pending 0x25f27d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f27d0: ret
    */
    throw "TODO: reconstruct 0x25f27d0";
}
// XP2 pending 0x25f27e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f27e0: mov    al,0x1
    0x25f27e2: ret
    */
    throw "TODO: reconstruct 0x25f27e0";
}
// XP2 pending 0x25f27f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f27f0: push   r15
    0x25f27f2: push   r14
    0x25f27f4: push   rbx
    0x25f27f5: sub    rsp,0x20
    0x25f27f9: mov    r14,rdx
    0x25f27fc: mov    rbx,rdi
    0x25f27ff: lea    r15,[rsp+0x8]
    0x25f2804: mov    rdi,r15
    0x25f2807: call   1e03a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameRealismSetting>::Allocator()@plt>
    0x25f280c: lea    rdi,[rsp+0x10]
    0x25f2811: mov    rsi,r15
    0x25f2814: call   1ee26f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameRealismSetting> std::__1::shared_ptr<GameEffects::Effects::AdjustGameRealismSetting>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameRealismSetting>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameRealismSetting> const&)@plt>
    0x25f2819: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f281e: test   rdi,rdi
    0x25f2821: je     25f2846
    0x25f2823: mov    rsi,r14
    0x25f2826: call   1ef3000 <GameEffects::Effects::AdjustGameRealismSetting::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f282b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f2830: mov    QWORD PTR [rbx],rax
    0x25f2833: mov    rax,QWORD PTR [rsp+0x18]
    0x25f2838: mov    QWORD PTR [rbx+0x8],rax
    0x25f283c: xorps  xmm0,xmm0
    0x25f283f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f2844: jmp    25f284c
    0x25f2846: xorps  xmm0,xmm0
    0x25f2849: movups XMMWORD PTR [rbx],xmm0
    0x25f284c: lea    rdi,[rsp+0x10]
    0x25f2851: call   1e0bce0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameRealismSetting>::~shared_ptr()@plt>
    0x25f2856: lea    rdi,[rsp+0x8]
    0x25f285b: call   1e402c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameRealismSetting>::~Allocator()@plt>
    0x25f2860: mov    rax,rbx
    0x25f2863: add    rsp,0x20
    0x25f2867: pop    rbx
    0x25f2868: pop    r14
    0x25f286a: pop    r15
    0x25f286c: ret
    0x25f286d: mov    rbx,rax
    0x25f2870: lea    rdi,[rsp+0x10]
    0x25f2875: call   1e0bce0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGameRealismSetting>::~shared_ptr()@plt>
    0x25f287a: jmp    25f287f
    0x25f287c: mov    rbx,rax
    0x25f287f: lea    rdi,[rsp+0x8]
    0x25f2884: call   1e402c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGameRealismSetting>::~Allocator()@plt>
    0x25f2889: mov    rdi,rbx
    0x25f288c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f27f0";
}
// XP2 pending 0x25f28a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameRealismSetting>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f28a0: xor    eax,eax
    0x25f28a2: cmp    QWORD PTR [rsi],0x0
    0x25f28a6: sete   al
    0x25f28a9: lea    eax,[rax+rax*4]
    0x25f28ac: ret
    */
    throw "TODO: reconstruct 0x25f28a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>
// XP2 pending 0x25f2bf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::EffectFactory() {
    /* XP2 assembly
    0x25f2bf0: push   r14
    0x25f2bf2: push   rbx
    0x25f2bf3: push   rax
    0x25f2bf4: mov    rbx,rdi
    0x25f2bf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f2bfc: mov    rax,QWORD PTR [rip+0x1523d45]        # 3b16948 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>+0x77110>
    0x25f2c03: add    rax,0x10
    0x25f2c07: mov    QWORD PTR [rbx],rax
    0x25f2c0a: lea    rdi,[rip+0x8afb04]        # 2ea2715 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfe5>
    0x25f2c11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f2c16: mov    DWORD PTR [rbx+0x8],eax
    0x25f2c19: add    rsp,0x8
    0x25f2c1d: pop    rbx
    0x25f2c1e: pop    r14
    0x25f2c20: ret
    0x25f2c21: mov    r14,rax
    0x25f2c24: mov    rdi,rbx
    0x25f2c27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f2c2c: mov    rdi,r14
    0x25f2c2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f2bf0";
}
// XP2 pending 0x25f2d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::~EffectFactory() {
    /* XP2 assembly
    0x25f2d10: push   rbx
    0x25f2d11: mov    rbx,rdi
    0x25f2d14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f2d19: mov    rdi,rbx
    0x25f2d1c: pop    rbx
    0x25f2d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f2d10";
}
// XP2 pending 0x25f2d30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::GetTypeId() const {
    /* XP2 assembly
    0x25f2d30: mov    eax,DWORD PTR [rdi+0x8]
    0x25f2d33: ret
    */
    throw "TODO: reconstruct 0x25f2d30";
}
// XP2 pending 0x25f2d40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::GetTypeName() const {
    /* XP2 assembly
    0x25f2d40: lea    rax,[rip+0x8af9ce]        # 2ea2715 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfe5>
    0x25f2d47: ret
    */
    throw "TODO: reconstruct 0x25f2d40";
}
// XP2 pending 0x25f2d50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f2d50: mov    rdi,rsi
    0x25f2d53: jmp    1f7fc40 <GameEffects::Effects::AdjustGlobalWMDStockpile::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25f2d50";
}
// XP2 pending 0x25f2d60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f2d60: mov    al,0x1
    0x25f2d62: ret
    */
    throw "TODO: reconstruct 0x25f2d60";
}
// XP2 pending 0x25f2d70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f2d70: push   r15
    0x25f2d72: push   r14
    0x25f2d74: push   rbx
    0x25f2d75: sub    rsp,0x20
    0x25f2d79: mov    r14,rdx
    0x25f2d7c: mov    rbx,rdi
    0x25f2d7f: lea    r15,[rsp+0x8]
    0x25f2d84: mov    rdi,r15
    0x25f2d87: call   1e33db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGlobalWMDStockpile>::Allocator()@plt>
    0x25f2d8c: lea    rdi,[rsp+0x10]
    0x25f2d91: mov    rsi,r15
    0x25f2d94: call   1f1cca0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGlobalWMDStockpile> std::__1::shared_ptr<GameEffects::Effects::AdjustGlobalWMDStockpile>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGlobalWMDStockpile>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGlobalWMDStockpile> const&)@plt>
    0x25f2d99: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f2d9e: test   rdi,rdi
    0x25f2da1: je     25f2dc6
    0x25f2da3: mov    rsi,r14
    0x25f2da6: call   1e9dfc0 <GameEffects::Effects::AdjustGlobalWMDStockpile::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f2dab: mov    rax,QWORD PTR [rsp+0x10]
    0x25f2db0: mov    QWORD PTR [rbx],rax
    0x25f2db3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f2db8: mov    QWORD PTR [rbx+0x8],rax
    0x25f2dbc: xorps  xmm0,xmm0
    0x25f2dbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f2dc4: jmp    25f2dcc
    0x25f2dc6: xorps  xmm0,xmm0
    0x25f2dc9: movups XMMWORD PTR [rbx],xmm0
    0x25f2dcc: lea    rdi,[rsp+0x10]
    0x25f2dd1: call   1e3f6a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGlobalWMDStockpile>::~shared_ptr()@plt>
    0x25f2dd6: lea    rdi,[rsp+0x8]
    0x25f2ddb: call   1f34a00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGlobalWMDStockpile>::~Allocator()@plt>
    0x25f2de0: mov    rax,rbx
    0x25f2de3: add    rsp,0x20
    0x25f2de7: pop    rbx
    0x25f2de8: pop    r14
    0x25f2dea: pop    r15
    0x25f2dec: ret
    0x25f2ded: mov    rbx,rax
    0x25f2df0: lea    rdi,[rsp+0x10]
    0x25f2df5: call   1e3f6a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGlobalWMDStockpile>::~shared_ptr()@plt>
    0x25f2dfa: jmp    25f2dff
    0x25f2dfc: mov    rbx,rax
    0x25f2dff: lea    rdi,[rsp+0x8]
    0x25f2e04: call   1f34a00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGlobalWMDStockpile>::~Allocator()@plt>
    0x25f2e09: mov    rdi,rbx
    0x25f2e0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f2d70";
}
// XP2 pending 0x25f2e20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f2e20: xor    eax,eax
    0x25f2e22: cmp    QWORD PTR [rsi],0x0
    0x25f2e26: sete   al
    0x25f2e29: lea    eax,[rax+rax*4]
    0x25f2e2c: ret
    */
    throw "TODO: reconstruct 0x25f2e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>
// XP2 pending 0x248d0f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::EffectFactory() {
    /* XP2 assembly
    0x248d0f0: push   r14
    0x248d0f2: push   rbx
    0x248d0f3: push   rax
    0x248d0f4: mov    rbx,rdi
    0x248d0f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248d0fc: mov    rax,QWORD PTR [rip+0x1679cbd]        # 3b06dc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>+0x8e6d8>
    0x248d103: add    rax,0x10
    0x248d107: mov    QWORD PTR [rbx],rax
    0x248d10a: lea    rdi,[rip+0xa0ac10]        # 2e97d21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25f1>
    0x248d111: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248d116: mov    DWORD PTR [rbx+0x8],eax
    0x248d119: add    rsp,0x8
    0x248d11d: pop    rbx
    0x248d11e: pop    r14
    0x248d120: ret
    0x248d121: mov    r14,rax
    0x248d124: mov    rdi,rbx
    0x248d127: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248d12c: mov    rdi,r14
    0x248d12f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248d0f0";
}
// XP2 pending 0x248d210
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::~EffectFactory() {
    /* XP2 assembly
    0x248d210: push   rbx
    0x248d211: mov    rbx,rdi
    0x248d214: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248d219: mov    rdi,rbx
    0x248d21c: pop    rbx
    0x248d21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248d210";
}
// XP2 pending 0x248d230
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::GetTypeId() const {
    /* XP2 assembly
    0x248d230: mov    eax,DWORD PTR [rdi+0x8]
    0x248d233: ret
    */
    throw "TODO: reconstruct 0x248d230";
}
// XP2 pending 0x248d240
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::GetTypeName() const {
    /* XP2 assembly
    0x248d240: lea    rax,[rip+0xa0aada]        # 2e97d21 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x25f1>
    0x248d247: ret
    */
    throw "TODO: reconstruct 0x248d240";
}
// XP2 pending 0x248d250
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248d250: ret
    */
    throw "TODO: reconstruct 0x248d250";
}
// XP2 pending 0x248d260
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248d260: mov    al,0x1
    0x248d262: ret
    */
    throw "TODO: reconstruct 0x248d260";
}
// XP2 pending 0x248d270
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248d270: push   r15
    0x248d272: push   r14
    0x248d274: push   rbx
    0x248d275: sub    rsp,0x20
    0x248d279: mov    r14,rdx
    0x248d27c: mov    rbx,rdi
    0x248d27f: lea    r15,[rsp+0x8]
    0x248d284: mov    rdi,r15
    0x248d287: call   1f1d4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGoldDispersal>::Allocator()@plt>
    0x248d28c: lea    rdi,[rsp+0x10]
    0x248d291: mov    rsi,r15
    0x248d294: call   1f261c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGoldDispersal> std::__1::shared_ptr<GameEffects::Effects::AdjustGoldDispersal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGoldDispersal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGoldDispersal> const&)@plt>
    0x248d299: mov    rdi,QWORD PTR [rsp+0x10]
    0x248d29e: test   rdi,rdi
    0x248d2a1: je     248d2c6
    0x248d2a3: mov    rsi,r14
    0x248d2a6: call   1f34940 <GameEffects::Effects::AdjustGoldDispersal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248d2ab: mov    rax,QWORD PTR [rsp+0x10]
    0x248d2b0: mov    QWORD PTR [rbx],rax
    0x248d2b3: mov    rax,QWORD PTR [rsp+0x18]
    0x248d2b8: mov    QWORD PTR [rbx+0x8],rax
    0x248d2bc: xorps  xmm0,xmm0
    0x248d2bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248d2c4: jmp    248d2cc
    0x248d2c6: xorps  xmm0,xmm0
    0x248d2c9: movups XMMWORD PTR [rbx],xmm0
    0x248d2cc: lea    rdi,[rsp+0x10]
    0x248d2d1: call   1e08ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGoldDispersal>::~shared_ptr()@plt>
    0x248d2d6: lea    rdi,[rsp+0x8]
    0x248d2db: call   1f1e770 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGoldDispersal>::~Allocator()@plt>
    0x248d2e0: mov    rax,rbx
    0x248d2e3: add    rsp,0x20
    0x248d2e7: pop    rbx
    0x248d2e8: pop    r14
    0x248d2ea: pop    r15
    0x248d2ec: ret
    0x248d2ed: mov    rbx,rax
    0x248d2f0: lea    rdi,[rsp+0x10]
    0x248d2f5: call   1e08ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGoldDispersal>::~shared_ptr()@plt>
    0x248d2fa: jmp    248d2ff
    0x248d2fc: mov    rbx,rax
    0x248d2ff: lea    rdi,[rsp+0x8]
    0x248d304: call   1f1e770 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGoldDispersal>::~Allocator()@plt>
    0x248d309: mov    rdi,rbx
    0x248d30c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248d270";
}
// XP2 pending 0x248d320
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGoldDispersal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248d320: xor    eax,eax
    0x248d322: cmp    QWORD PTR [rsi],0x0
    0x248d326: sete   al
    0x248d329: lea    eax,[rax+rax*4]
    0x248d32c: ret
    */
    throw "TODO: reconstruct 0x248d320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>
// XP2 pending 0x248d650
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::EffectFactory() {
    /* XP2 assembly
    0x248d650: push   r14
    0x248d652: push   rbx
    0x248d653: push   rax
    0x248d654: mov    rbx,rdi
    0x248d657: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248d65c: mov    rax,QWORD PTR [rip+0x168e97d]        # 3b1bfe0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>+0xa3838>
    0x248d663: add    rax,0x10
    0x248d667: mov    QWORD PTR [rbx],rax
    0x248d66a: lea    rdi,[rip+0x985330]        # 2e129a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xef1>
    0x248d671: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248d676: mov    DWORD PTR [rbx+0x8],eax
    0x248d679: add    rsp,0x8
    0x248d67d: pop    rbx
    0x248d67e: pop    r14
    0x248d680: ret
    0x248d681: mov    r14,rax
    0x248d684: mov    rdi,rbx
    0x248d687: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248d68c: mov    rdi,r14
    0x248d68f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248d650";
}
// XP2 pending 0x248d770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::~EffectFactory() {
    /* XP2 assembly
    0x248d770: push   rbx
    0x248d771: mov    rbx,rdi
    0x248d774: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248d779: mov    rdi,rbx
    0x248d77c: pop    rbx
    0x248d77d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248d770";
}
// XP2 pending 0x248d790
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::GetTypeId() const {
    /* XP2 assembly
    0x248d790: mov    eax,DWORD PTR [rdi+0x8]
    0x248d793: ret
    */
    throw "TODO: reconstruct 0x248d790";
}
// XP2 pending 0x248d7a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::GetTypeName() const {
    /* XP2 assembly
    0x248d7a0: lea    rax,[rip+0x9851fa]        # 2e129a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xef1>
    0x248d7a7: ret
    */
    throw "TODO: reconstruct 0x248d7a0";
}
// XP2 pending 0x248d7b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248d7b0: ret
    */
    throw "TODO: reconstruct 0x248d7b0";
}
// XP2 pending 0x248d7c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248d7c0: mov    al,0x1
    0x248d7c2: ret
    */
    throw "TODO: reconstruct 0x248d7c0";
}
// XP2 pending 0x248d7d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248d7d0: push   r15
    0x248d7d2: push   r14
    0x248d7d4: push   rbx
    0x248d7d5: sub    rsp,0x20
    0x248d7d9: mov    r14,rdx
    0x248d7dc: mov    rbx,rdi
    0x248d7df: lea    r15,[rsp+0x8]
    0x248d7e4: mov    rdi,r15
    0x248d7e7: call   1fb0ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotType>::Allocator()@plt>
    0x248d7ec: lea    rdi,[rsp+0x10]
    0x248d7f1: mov    rsi,r15
    0x248d7f4: call   1e22ba0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotType> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotType> const&)@plt>
    0x248d7f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248d7fe: test   rdi,rdi
    0x248d801: je     248d826
    0x248d803: mov    rsi,r14
    0x248d806: call   1f912c0 <GameEffects::Effects::AdjustGovernmentSlotType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248d80b: mov    rax,QWORD PTR [rsp+0x10]
    0x248d810: mov    QWORD PTR [rbx],rax
    0x248d813: mov    rax,QWORD PTR [rsp+0x18]
    0x248d818: mov    QWORD PTR [rbx+0x8],rax
    0x248d81c: xorps  xmm0,xmm0
    0x248d81f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248d824: jmp    248d82c
    0x248d826: xorps  xmm0,xmm0
    0x248d829: movups XMMWORD PTR [rbx],xmm0
    0x248d82c: lea    rdi,[rsp+0x10]
    0x248d831: call   1f0be80 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotType>::~shared_ptr()@plt>
    0x248d836: lea    rdi,[rsp+0x8]
    0x248d83b: call   1e64b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotType>::~Allocator()@plt>
    0x248d840: mov    rax,rbx
    0x248d843: add    rsp,0x20
    0x248d847: pop    rbx
    0x248d848: pop    r14
    0x248d84a: pop    r15
    0x248d84c: ret
    0x248d84d: mov    rbx,rax
    0x248d850: lea    rdi,[rsp+0x10]
    0x248d855: call   1f0be80 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotType>::~shared_ptr()@plt>
    0x248d85a: jmp    248d85f
    0x248d85c: mov    rbx,rax
    0x248d85f: lea    rdi,[rsp+0x8]
    0x248d864: call   1e64b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotType>::~Allocator()@plt>
    0x248d869: mov    rdi,rbx
    0x248d86c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248d7d0";
}
// XP2 pending 0x248d880
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248d880: xor    eax,eax
    0x248d882: cmp    QWORD PTR [rsi],0x0
    0x248d886: sete   al
    0x248d889: lea    eax,[rax+rax*4]
    0x248d88c: ret
    */
    throw "TODO: reconstruct 0x248d880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>
// XP2 pending 0x25f3150
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::EffectFactory() {
    /* XP2 assembly
    0x25f3150: push   r14
    0x25f3152: push   rbx
    0x25f3153: push   rax
    0x25f3154: mov    rbx,rdi
    0x25f3157: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f315c: mov    rax,QWORD PTR [rip+0x1526c4d]        # 3b19db0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>+0x7a4b8>
    0x25f3163: add    rax,0x10
    0x25f3167: mov    QWORD PTR [rbx],rax
    0x25f316a: lea    rdi,[rip+0x8af7ac]        # 2ea291d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd1ed>
    0x25f3171: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f3176: mov    DWORD PTR [rbx+0x8],eax
    0x25f3179: add    rsp,0x8
    0x25f317d: pop    rbx
    0x25f317e: pop    r14
    0x25f3180: ret
    0x25f3181: mov    r14,rax
    0x25f3184: mov    rdi,rbx
    0x25f3187: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f318c: mov    rdi,r14
    0x25f318f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f3150";
}
// XP2 pending 0x25f3270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25f3270: push   rbx
    0x25f3271: mov    rbx,rdi
    0x25f3274: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f3279: mov    rdi,rbx
    0x25f327c: pop    rbx
    0x25f327d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f3270";
}
// XP2 pending 0x25f3290
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25f3290: mov    eax,DWORD PTR [rdi+0x8]
    0x25f3293: ret
    */
    throw "TODO: reconstruct 0x25f3290";
}
// XP2 pending 0x25f32a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25f32a0: lea    rax,[rip+0x8af676]        # 2ea291d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd1ed>
    0x25f32a7: ret
    */
    throw "TODO: reconstruct 0x25f32a0";
}
// XP2 pending 0x25f32b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f32b0: ret
    */
    throw "TODO: reconstruct 0x25f32b0";
}
// XP2 pending 0x25f32c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f32c0: mov    al,0x1
    0x25f32c2: ret
    */
    throw "TODO: reconstruct 0x25f32c0";
}
// XP2 pending 0x25f32d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f32d0: push   r15
    0x25f32d2: push   r14
    0x25f32d4: push   rbx
    0x25f32d5: sub    rsp,0x20
    0x25f32d9: mov    r14,rdx
    0x25f32dc: mov    rbx,rdi
    0x25f32df: lea    r15,[rsp+0x8]
    0x25f32e4: mov    rdi,r15
    0x25f32e7: call   1e26e30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::Allocator()@plt>
    0x25f32ec: lea    rdi,[rsp+0x10]
    0x25f32f1: mov    rsi,r15
    0x25f32f4: call   1e08920 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor> const&)@plt>
    0x25f32f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f32fe: test   rdi,rdi
    0x25f3301: je     25f3326
    0x25f3303: mov    rsi,r14
    0x25f3306: call   1efa6f0 <GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f330b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f3310: mov    QWORD PTR [rbx],rax
    0x25f3313: mov    rax,QWORD PTR [rsp+0x18]
    0x25f3318: mov    QWORD PTR [rbx+0x8],rax
    0x25f331c: xorps  xmm0,xmm0
    0x25f331f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f3324: jmp    25f332c
    0x25f3326: xorps  xmm0,xmm0
    0x25f3329: movups XMMWORD PTR [rbx],xmm0
    0x25f332c: lea    rdi,[rsp+0x10]
    0x25f3331: call   1e5d450 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::~shared_ptr()@plt>
    0x25f3336: lea    rdi,[rsp+0x8]
    0x25f333b: call   1f946d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::~Allocator()@plt>
    0x25f3340: mov    rax,rbx
    0x25f3343: add    rsp,0x20
    0x25f3347: pop    rbx
    0x25f3348: pop    r14
    0x25f334a: pop    r15
    0x25f334c: ret
    0x25f334d: mov    rbx,rax
    0x25f3350: lea    rdi,[rsp+0x10]
    0x25f3355: call   1e5d450 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::~shared_ptr()@plt>
    0x25f335a: jmp    25f335f
    0x25f335c: mov    rbx,rax
    0x25f335f: lea    rdi,[rsp+0x8]
    0x25f3364: call   1f946d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::~Allocator()@plt>
    0x25f3369: mov    rdi,rbx
    0x25f336c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f32d0";
}
// XP2 pending 0x25f3380
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlotTypeGrantFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f3380: xor    eax,eax
    0x25f3382: cmp    QWORD PTR [rsi],0x0
    0x25f3386: sete   al
    0x25f3389: lea    eax,[rax+rax*4]
    0x25f338c: ret
    */
    throw "TODO: reconstruct 0x25f3380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>
// XP2 pending 0x25f36b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::EffectFactory() {
    /* XP2 assembly
    0x25f36b0: push   r14
    0x25f36b2: push   rbx
    0x25f36b3: push   rax
    0x25f36b4: mov    rbx,rdi
    0x25f36b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f36bc: mov    rax,QWORD PTR [rip+0x1529ead]        # 3b1d570 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>+0x7dbb8>
    0x25f36c3: add    rax,0x10
    0x25f36c7: mov    QWORD PTR [rbx],rax
    0x25f36ca: lea    rdi,[rip+0x81f017]        # 2e126e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc38>
    0x25f36d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f36d6: mov    DWORD PTR [rbx+0x8],eax
    0x25f36d9: add    rsp,0x8
    0x25f36dd: pop    rbx
    0x25f36de: pop    r14
    0x25f36e0: ret
    0x25f36e1: mov    r14,rax
    0x25f36e4: mov    rdi,rbx
    0x25f36e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f36ec: mov    rdi,r14
    0x25f36ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f36b0";
}
// XP2 pending 0x25f37d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::~EffectFactory() {
    /* XP2 assembly
    0x25f37d0: push   rbx
    0x25f37d1: mov    rbx,rdi
    0x25f37d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f37d9: mov    rdi,rbx
    0x25f37dc: pop    rbx
    0x25f37dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f37d0";
}
// XP2 pending 0x25f37f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::GetTypeId() const {
    /* XP2 assembly
    0x25f37f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f37f3: ret
    */
    throw "TODO: reconstruct 0x25f37f0";
}
// XP2 pending 0x25f3800
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::GetTypeName() const {
    /* XP2 assembly
    0x25f3800: lea    rax,[rip+0x81eee1]        # 2e126e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc38>
    0x25f3807: ret
    */
    throw "TODO: reconstruct 0x25f3800";
}
// XP2 pending 0x25f3810
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f3810: ret
    */
    throw "TODO: reconstruct 0x25f3810";
}
// XP2 pending 0x25f3820
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f3820: mov    al,0x1
    0x25f3822: ret
    */
    throw "TODO: reconstruct 0x25f3820";
}
// XP2 pending 0x25f3830
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f3830: push   r15
    0x25f3832: push   r14
    0x25f3834: push   rbx
    0x25f3835: sub    rsp,0x20
    0x25f3839: mov    r14,rdx
    0x25f383c: mov    rbx,rdi
    0x25f383f: lea    r15,[rsp+0x8]
    0x25f3844: mov    rdi,r15
    0x25f3847: call   1e9ad90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlots>::Allocator()@plt>
    0x25f384c: lea    rdi,[rsp+0x10]
    0x25f3851: mov    rsi,r15
    0x25f3854: call   1e142b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlots> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlots>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlots>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlots> const&)@plt>
    0x25f3859: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f385e: test   rdi,rdi
    0x25f3861: je     25f3886
    0x25f3863: mov    rsi,r14
    0x25f3866: call   1f41370 <GameEffects::Effects::AdjustGovernmentSlots::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f386b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f3870: mov    QWORD PTR [rbx],rax
    0x25f3873: mov    rax,QWORD PTR [rsp+0x18]
    0x25f3878: mov    QWORD PTR [rbx+0x8],rax
    0x25f387c: xorps  xmm0,xmm0
    0x25f387f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f3884: jmp    25f388c
    0x25f3886: xorps  xmm0,xmm0
    0x25f3889: movups XMMWORD PTR [rbx],xmm0
    0x25f388c: lea    rdi,[rsp+0x10]
    0x25f3891: call   1e3bdd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlots>::~shared_ptr()@plt>
    0x25f3896: lea    rdi,[rsp+0x8]
    0x25f389b: call   1f37ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlots>::~Allocator()@plt>
    0x25f38a0: mov    rax,rbx
    0x25f38a3: add    rsp,0x20
    0x25f38a7: pop    rbx
    0x25f38a8: pop    r14
    0x25f38aa: pop    r15
    0x25f38ac: ret
    0x25f38ad: mov    rbx,rax
    0x25f38b0: lea    rdi,[rsp+0x10]
    0x25f38b5: call   1e3bdd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernmentSlots>::~shared_ptr()@plt>
    0x25f38ba: jmp    25f38bf
    0x25f38bc: mov    rbx,rax
    0x25f38bf: lea    rdi,[rsp+0x8]
    0x25f38c4: call   1f37ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernmentSlots>::~Allocator()@plt>
    0x25f38c9: mov    rdi,rbx
    0x25f38cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f3830";
}
// XP2 pending 0x25f38e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernmentSlots>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f38e0: xor    eax,eax
    0x25f38e2: cmp    QWORD PTR [rsi],0x0
    0x25f38e6: sete   al
    0x25f38e9: lea    eax,[rax+rax*4]
    0x25f38ec: ret
    */
    throw "TODO: reconstruct 0x25f38e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>
// XP2 pending 0x25f3e60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::EffectFactory() {
    /* XP2 assembly
    0x25f3e60: push   r14
    0x25f3e62: push   rbx
    0x25f3e63: push   rax
    0x25f3e64: mov    rbx,rdi
    0x25f3e67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f3e6c: mov    rax,QWORD PTR [rip+0x152bd6d]        # 3b1fbe0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>+0x80168>
    0x25f3e73: add    rax,0x10
    0x25f3e77: mov    QWORD PTR [rbx],rax
    0x25f3e7a: lea    rdi,[rip+0x8aeae1]        # 2ea2962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd232>
    0x25f3e81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f3e86: mov    DWORD PTR [rbx+0x8],eax
    0x25f3e89: add    rsp,0x8
    0x25f3e8d: pop    rbx
    0x25f3e8e: pop    r14
    0x25f3e90: ret
    0x25f3e91: mov    r14,rax
    0x25f3e94: mov    rdi,rbx
    0x25f3e97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f3e9c: mov    rdi,r14
    0x25f3e9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f3e60";
}
// XP2 pending 0x25f3f80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::~EffectFactory() {
    /* XP2 assembly
    0x25f3f80: push   rbx
    0x25f3f81: mov    rbx,rdi
    0x25f3f84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f3f89: mov    rdi,rbx
    0x25f3f8c: pop    rbx
    0x25f3f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f3f80";
}
// XP2 pending 0x25f3fa0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::GetTypeId() const {
    /* XP2 assembly
    0x25f3fa0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f3fa3: ret
    */
    throw "TODO: reconstruct 0x25f3fa0";
}
// XP2 pending 0x25f3fb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::GetTypeName() const {
    /* XP2 assembly
    0x25f3fb0: lea    rax,[rip+0x8ae9ab]        # 2ea2962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd232>
    0x25f3fb7: ret
    */
    throw "TODO: reconstruct 0x25f3fb0";
}
// XP2 pending 0x25f3fc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f3fc0: ret
    */
    throw "TODO: reconstruct 0x25f3fc0";
}
// XP2 pending 0x25f3fd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f3fd0: mov    al,0x1
    0x25f3fd2: ret
    */
    throw "TODO: reconstruct 0x25f3fd0";
}
// XP2 pending 0x25f3fe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f3fe0: push   r15
    0x25f3fe2: push   r14
    0x25f3fe4: push   rbx
    0x25f3fe5: sub    rsp,0x20
    0x25f3fe9: mov    r14,rdx
    0x25f3fec: mov    rbx,rdi
    0x25f3fef: lea    r15,[rsp+0x8]
    0x25f3ff4: mov    rdi,r15
    0x25f3ff7: call   1e027f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorAlliancePoints>::Allocator()@plt>
    0x25f3ffc: lea    rdi,[rsp+0x10]
    0x25f4001: mov    rsi,r15
    0x25f4004: call   1f77850 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorAlliancePoints> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorAlliancePoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorAlliancePoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorAlliancePoints> const&)@plt>
    0x25f4009: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f400e: test   rdi,rdi
    0x25f4011: je     25f4036
    0x25f4013: mov    rsi,r14
    0x25f4016: call   1fa0300 <GameEffects::Effects::AdjustGovernorAlliancePoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f401b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f4020: mov    QWORD PTR [rbx],rax
    0x25f4023: mov    rax,QWORD PTR [rsp+0x18]
    0x25f4028: mov    QWORD PTR [rbx+0x8],rax
    0x25f402c: xorps  xmm0,xmm0
    0x25f402f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f4034: jmp    25f403c
    0x25f4036: xorps  xmm0,xmm0
    0x25f4039: movups XMMWORD PTR [rbx],xmm0
    0x25f403c: lea    rdi,[rsp+0x10]
    0x25f4041: call   1ecf450 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorAlliancePoints>::~shared_ptr()@plt>
    0x25f4046: lea    rdi,[rsp+0x8]
    0x25f404b: call   1e35570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorAlliancePoints>::~Allocator()@plt>
    0x25f4050: mov    rax,rbx
    0x25f4053: add    rsp,0x20
    0x25f4057: pop    rbx
    0x25f4058: pop    r14
    0x25f405a: pop    r15
    0x25f405c: ret
    0x25f405d: mov    rbx,rax
    0x25f4060: lea    rdi,[rsp+0x10]
    0x25f4065: call   1ecf450 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorAlliancePoints>::~shared_ptr()@plt>
    0x25f406a: jmp    25f406f
    0x25f406c: mov    rbx,rax
    0x25f406f: lea    rdi,[rsp+0x8]
    0x25f4074: call   1e35570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorAlliancePoints>::~Allocator()@plt>
    0x25f4079: mov    rdi,rbx
    0x25f407c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f3fe0";
}
// XP2 pending 0x25f4090
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f4090: xor    eax,eax
    0x25f4092: cmp    QWORD PTR [rsi],0x0
    0x25f4096: sete   al
    0x25f4099: lea    eax,[rax+rax*4]
    0x25f409c: ret
    */
    throw "TODO: reconstruct 0x25f4090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>
// XP2 pending 0x25f43c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::EffectFactory() {
    /* XP2 assembly
    0x25f43c0: push   r14
    0x25f43c2: push   rbx
    0x25f43c3: push   rax
    0x25f43c4: mov    rbx,rdi
    0x25f43c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f43cc: mov    rax,QWORD PTR [rip+0x1517885]        # 3b0bc58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>+0x6c120>
    0x25f43d3: add    rax,0x10
    0x25f43d7: mov    QWORD PTR [rbx],rax
    0x25f43da: lea    rdi,[rip+0x8ae5a8]        # 2ea2989 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd259>
    0x25f43e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f43e6: mov    DWORD PTR [rbx+0x8],eax
    0x25f43e9: add    rsp,0x8
    0x25f43ed: pop    rbx
    0x25f43ee: pop    r14
    0x25f43f0: ret
    0x25f43f1: mov    r14,rax
    0x25f43f4: mov    rdi,rbx
    0x25f43f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f43fc: mov    rdi,r14
    0x25f43ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f43c0";
}
// XP2 pending 0x25f44e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::~EffectFactory() {
    /* XP2 assembly
    0x25f44e0: push   rbx
    0x25f44e1: mov    rbx,rdi
    0x25f44e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f44e9: mov    rdi,rbx
    0x25f44ec: pop    rbx
    0x25f44ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f44e0";
}
// XP2 pending 0x25f4500
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::GetTypeId() const {
    /* XP2 assembly
    0x25f4500: mov    eax,DWORD PTR [rdi+0x8]
    0x25f4503: ret
    */
    throw "TODO: reconstruct 0x25f4500";
}
// XP2 pending 0x25f4510
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::GetTypeName() const {
    /* XP2 assembly
    0x25f4510: lea    rax,[rip+0x8ae472]        # 2ea2989 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd259>
    0x25f4517: ret
    */
    throw "TODO: reconstruct 0x25f4510";
}
// XP2 pending 0x25f4520
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f4520: ret
    */
    throw "TODO: reconstruct 0x25f4520";
}
// XP2 pending 0x25f4530
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f4530: mov    al,0x1
    0x25f4532: ret
    */
    throw "TODO: reconstruct 0x25f4530";
}
// XP2 pending 0x25f4540
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f4540: push   r15
    0x25f4542: push   r14
    0x25f4544: push   rbx
    0x25f4545: sub    rsp,0x20
    0x25f4549: mov    r14,rdx
    0x25f454c: mov    rbx,rdi
    0x25f454f: lea    r15,[rsp+0x8]
    0x25f4554: mov    rdi,r15
    0x25f4557: call   1f4e240 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorGrievenceScore>::Allocator()@plt>
    0x25f455c: lea    rdi,[rsp+0x10]
    0x25f4561: mov    rsi,r15
    0x25f4564: call   1f59230 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorGrievenceScore> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorGrievenceScore>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorGrievenceScore>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorGrievenceScore> const&)@plt>
    0x25f4569: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f456e: test   rdi,rdi
    0x25f4571: je     25f4596
    0x25f4573: mov    rsi,r14
    0x25f4576: call   1ef8500 <GameEffects::Effects::AdjustGovernorGrievenceScore::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f457b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f4580: mov    QWORD PTR [rbx],rax
    0x25f4583: mov    rax,QWORD PTR [rsp+0x18]
    0x25f4588: mov    QWORD PTR [rbx+0x8],rax
    0x25f458c: xorps  xmm0,xmm0
    0x25f458f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f4594: jmp    25f459c
    0x25f4596: xorps  xmm0,xmm0
    0x25f4599: movups XMMWORD PTR [rbx],xmm0
    0x25f459c: lea    rdi,[rsp+0x10]
    0x25f45a1: call   1e99ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorGrievenceScore>::~shared_ptr()@plt>
    0x25f45a6: lea    rdi,[rsp+0x8]
    0x25f45ab: call   1ebbd90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorGrievenceScore>::~Allocator()@plt>
    0x25f45b0: mov    rax,rbx
    0x25f45b3: add    rsp,0x20
    0x25f45b7: pop    rbx
    0x25f45b8: pop    r14
    0x25f45ba: pop    r15
    0x25f45bc: ret
    0x25f45bd: mov    rbx,rax
    0x25f45c0: lea    rdi,[rsp+0x10]
    0x25f45c5: call   1e99ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorGrievenceScore>::~shared_ptr()@plt>
    0x25f45ca: jmp    25f45cf
    0x25f45cc: mov    rbx,rax
    0x25f45cf: lea    rdi,[rsp+0x8]
    0x25f45d4: call   1ebbd90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorGrievenceScore>::~Allocator()@plt>
    0x25f45d9: mov    rdi,rbx
    0x25f45dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f4540";
}
// XP2 pending 0x25f45f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f45f0: xor    eax,eax
    0x25f45f2: cmp    QWORD PTR [rsi],0x0
    0x25f45f6: sete   al
    0x25f45f9: lea    eax,[rax+rax*4]
    0x25f45fc: ret
    */
    throw "TODO: reconstruct 0x25f45f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>
// XP2 pending 0x2583040
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::EffectFactory() {
    /* XP2 assembly
    0x2583040: push   r14
    0x2583042: push   rbx
    0x2583043: push   rax
    0x2583044: mov    rbx,rdi
    0x2583047: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258304c: mov    rax,QWORD PTR [rip+0x159152d]        # 3b14580 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>+0x80c98>
    0x2583053: add    rax,0x10
    0x2583057: mov    QWORD PTR [rbx],rax
    0x258305a: lea    rdi,[rip+0x91b165]        # 2e9e1c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a96>
    0x2583061: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2583066: mov    DWORD PTR [rbx+0x8],eax
    0x2583069: add    rsp,0x8
    0x258306d: pop    rbx
    0x258306e: pop    r14
    0x2583070: ret
    0x2583071: mov    r14,rax
    0x2583074: mov    rdi,rbx
    0x2583077: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258307c: mov    rdi,r14
    0x258307f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2583040";
}
// XP2 pending 0x2583160
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::~EffectFactory() {
    /* XP2 assembly
    0x2583160: push   rbx
    0x2583161: mov    rbx,rdi
    0x2583164: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2583169: mov    rdi,rbx
    0x258316c: pop    rbx
    0x258316d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2583160";
}
// XP2 pending 0x2583180
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::GetTypeId() const {
    /* XP2 assembly
    0x2583180: mov    eax,DWORD PTR [rdi+0x8]
    0x2583183: ret
    */
    throw "TODO: reconstruct 0x2583180";
}
// XP2 pending 0x2583190
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::GetTypeName() const {
    /* XP2 assembly
    0x2583190: lea    rax,[rip+0x91b02f]        # 2e9e1c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a96>
    0x2583197: ret
    */
    throw "TODO: reconstruct 0x2583190";
}
// XP2 pending 0x25831a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25831a0: mov    rdi,rsi
    0x25831a3: jmp    1f0a9f0 <GameEffects::Effects::AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25831a0";
}
// XP2 pending 0x25831b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25831b0: mov    al,0x1
    0x25831b2: ret
    */
    throw "TODO: reconstruct 0x25831b0";
}
// XP2 pending 0x25831c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25831c0: push   r15
    0x25831c2: push   r14
    0x25831c4: push   rbx
    0x25831c5: sub    rsp,0x20
    0x25831c9: mov    r14,rdx
    0x25831cc: mov    rbx,rdi
    0x25831cf: lea    r15,[rsp+0x8]
    0x25831d4: mov    rdi,r15
    0x25831d7: call   1e43c60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorIdentityPressure>::Allocator()@plt>
    0x25831dc: lea    rdi,[rsp+0x10]
    0x25831e1: mov    rsi,r15
    0x25831e4: call   1e67180 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorIdentityPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorIdentityPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorIdentityPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorIdentityPressure> const&)@plt>
    0x25831e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25831ee: test   rdi,rdi
    0x25831f1: je     2583216
    0x25831f3: mov    rsi,r14
    0x25831f6: call   1f07130 <GameEffects::Effects::AdjustGovernorIdentityPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25831fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2583200: mov    QWORD PTR [rbx],rax
    0x2583203: mov    rax,QWORD PTR [rsp+0x18]
    0x2583208: mov    QWORD PTR [rbx+0x8],rax
    0x258320c: xorps  xmm0,xmm0
    0x258320f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2583214: jmp    258321c
    0x2583216: xorps  xmm0,xmm0
    0x2583219: movups XMMWORD PTR [rbx],xmm0
    0x258321c: lea    rdi,[rsp+0x10]
    0x2583221: call   1eb6820 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorIdentityPressure>::~shared_ptr()@plt>
    0x2583226: lea    rdi,[rsp+0x8]
    0x258322b: call   1f6e5f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorIdentityPressure>::~Allocator()@plt>
    0x2583230: mov    rax,rbx
    0x2583233: add    rsp,0x20
    0x2583237: pop    rbx
    0x2583238: pop    r14
    0x258323a: pop    r15
    0x258323c: ret
    0x258323d: mov    rbx,rax
    0x2583240: lea    rdi,[rsp+0x10]
    0x2583245: call   1eb6820 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorIdentityPressure>::~shared_ptr()@plt>
    0x258324a: jmp    258324f
    0x258324c: mov    rbx,rax
    0x258324f: lea    rdi,[rsp+0x8]
    0x2583254: call   1f6e5f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorIdentityPressure>::~Allocator()@plt>
    0x2583259: mov    rdi,rbx
    0x258325c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25831c0";
}
// XP2 pending 0x2583270
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2583270: xor    eax,eax
    0x2583272: cmp    QWORD PTR [rsi],0x0
    0x2583276: sete   al
    0x2583279: lea    eax,[rax+rax*4]
    0x258327c: ret
    */
    throw "TODO: reconstruct 0x2583270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>
// XP2 pending 0x25f4920
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::EffectFactory() {
    /* XP2 assembly
    0x25f4920: push   r14
    0x25f4922: push   rbx
    0x25f4923: push   rax
    0x25f4924: mov    rbx,rdi
    0x25f4927: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f492c: mov    rax,QWORD PTR [rip+0x15140f5]        # 3b08a28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>+0x68e30>
    0x25f4933: add    rax,0x10
    0x25f4937: mov    QWORD PTR [rbx],rax
    0x25f493a: lea    rdi,[rip+0x8ae06f]        # 2ea29b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd280>
    0x25f4941: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f4946: mov    DWORD PTR [rbx+0x8],eax
    0x25f4949: add    rsp,0x8
    0x25f494d: pop    rbx
    0x25f494e: pop    r14
    0x25f4950: ret
    0x25f4951: mov    r14,rax
    0x25f4954: mov    rdi,rbx
    0x25f4957: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f495c: mov    rdi,r14
    0x25f495f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f4920";
}
// XP2 pending 0x25f4a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25f4a40: push   rbx
    0x25f4a41: mov    rbx,rdi
    0x25f4a44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f4a49: mov    rdi,rbx
    0x25f4a4c: pop    rbx
    0x25f4a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f4a40";
}
// XP2 pending 0x25f4a60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25f4a60: mov    eax,DWORD PTR [rdi+0x8]
    0x25f4a63: ret
    */
    throw "TODO: reconstruct 0x25f4a60";
}
// XP2 pending 0x25f4a70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25f4a70: lea    rax,[rip+0x8adf39]        # 2ea29b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd280>
    0x25f4a77: ret
    */
    throw "TODO: reconstruct 0x25f4a70";
}
// XP2 pending 0x25f4a80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f4a80: mov    rdi,rsi
    0x25f4a83: jmp    1eee310 <GameEffects::Effects::AdjustGovernorUseFavor::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25f4a80";
}
// XP2 pending 0x25f4a90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f4a90: mov    al,0x1
    0x25f4a92: ret
    */
    throw "TODO: reconstruct 0x25f4a90";
}
// XP2 pending 0x25f4aa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f4aa0: push   r15
    0x25f4aa2: push   r14
    0x25f4aa4: push   rbx
    0x25f4aa5: sub    rsp,0x20
    0x25f4aa9: mov    r14,rdx
    0x25f4aac: mov    rbx,rdi
    0x25f4aaf: lea    r15,[rsp+0x8]
    0x25f4ab4: mov    rdi,r15
    0x25f4ab7: call   1f21980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorUseFavor>::Allocator()@plt>
    0x25f4abc: lea    rdi,[rsp+0x10]
    0x25f4ac1: mov    rsi,r15
    0x25f4ac4: call   1f79c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorUseFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorUseFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorUseFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorUseFavor> const&)@plt>
    0x25f4ac9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f4ace: test   rdi,rdi
    0x25f4ad1: je     25f4af6
    0x25f4ad3: mov    rsi,r14
    0x25f4ad6: call   1f2e910 <GameEffects::Effects::AdjustGovernorUseFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f4adb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f4ae0: mov    QWORD PTR [rbx],rax
    0x25f4ae3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f4ae8: mov    QWORD PTR [rbx+0x8],rax
    0x25f4aec: xorps  xmm0,xmm0
    0x25f4aef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f4af4: jmp    25f4afc
    0x25f4af6: xorps  xmm0,xmm0
    0x25f4af9: movups XMMWORD PTR [rbx],xmm0
    0x25f4afc: lea    rdi,[rsp+0x10]
    0x25f4b01: call   1f86340 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorUseFavor>::~shared_ptr()@plt>
    0x25f4b06: lea    rdi,[rsp+0x8]
    0x25f4b0b: call   1ea05d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorUseFavor>::~Allocator()@plt>
    0x25f4b10: mov    rax,rbx
    0x25f4b13: add    rsp,0x20
    0x25f4b17: pop    rbx
    0x25f4b18: pop    r14
    0x25f4b1a: pop    r15
    0x25f4b1c: ret
    0x25f4b1d: mov    rbx,rax
    0x25f4b20: lea    rdi,[rsp+0x10]
    0x25f4b25: call   1f86340 <std::__1::shared_ptr<GameEffects::Effects::AdjustGovernorUseFavor>::~shared_ptr()@plt>
    0x25f4b2a: jmp    25f4b2f
    0x25f4b2c: mov    rbx,rax
    0x25f4b2f: lea    rdi,[rsp+0x8]
    0x25f4b34: call   1ea05d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGovernorUseFavor>::~Allocator()@plt>
    0x25f4b39: mov    rdi,rbx
    0x25f4b3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f4aa0";
}
// XP2 pending 0x25f4b50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f4b50: xor    eax,eax
    0x25f4b52: cmp    QWORD PTR [rsi],0x0
    0x25f4b56: sete   al
    0x25f4b59: lea    eax,[rax+rax*4]
    0x25f4b5c: ret
    */
    throw "TODO: reconstruct 0x25f4b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>
// XP2 pending 0x248dbb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::EffectFactory() {
    /* XP2 assembly
    0x248dbb0: push   r14
    0x248dbb2: push   rbx
    0x248dbb3: push   rax
    0x248dbb4: mov    rbx,rdi
    0x248dbb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248dbbc: mov    rax,QWORD PTR [rip+0x16826f5]        # 3b102b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>+0x97a50>
    0x248dbc3: add    rax,0x10
    0x248dbc7: mov    QWORD PTR [rbx],rax
    0x248dbca: lea    rdi,[rip+0xa0a16d]        # 2e97d3e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x260e>
    0x248dbd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248dbd6: mov    DWORD PTR [rbx+0x8],eax
    0x248dbd9: add    rsp,0x8
    0x248dbdd: pop    rbx
    0x248dbde: pop    r14
    0x248dbe0: ret
    0x248dbe1: mov    r14,rax
    0x248dbe4: mov    rdi,rbx
    0x248dbe7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248dbec: mov    rdi,r14
    0x248dbef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248dbb0";
}
// XP2 pending 0x248dcd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::~EffectFactory() {
    /* XP2 assembly
    0x248dcd0: push   rbx
    0x248dcd1: mov    rbx,rdi
    0x248dcd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248dcd9: mov    rdi,rbx
    0x248dcdc: pop    rbx
    0x248dcdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248dcd0";
}
// XP2 pending 0x248dcf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::GetTypeId() const {
    /* XP2 assembly
    0x248dcf0: mov    eax,DWORD PTR [rdi+0x8]
    0x248dcf3: ret
    */
    throw "TODO: reconstruct 0x248dcf0";
}
// XP2 pending 0x248dd00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::GetTypeName() const {
    /* XP2 assembly
    0x248dd00: lea    rax,[rip+0xa0a037]        # 2e97d3e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x260e>
    0x248dd07: ret
    */
    throw "TODO: reconstruct 0x248dd00";
}
// XP2 pending 0x248dd10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248dd10: ret
    */
    throw "TODO: reconstruct 0x248dd10";
}
// XP2 pending 0x248dd20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248dd20: mov    al,0x1
    0x248dd22: ret
    */
    throw "TODO: reconstruct 0x248dd20";
}
// XP2 pending 0x248dd30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248dd30: push   r15
    0x248dd32: push   r14
    0x248dd34: push   rbx
    0x248dd35: sub    rsp,0x20
    0x248dd39: mov    r14,rdx
    0x248dd3c: mov    rbx,rdi
    0x248dd3f: lea    r15,[rsp+0x8]
    0x248dd44: mov    rdi,r15
    0x248dd47: call   1f524d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonGuarantee>::Allocator()@plt>
    0x248dd4c: lea    rdi,[rsp+0x10]
    0x248dd51: mov    rsi,r15
    0x248dd54: call   1ee7bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonGuarantee> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonGuarantee>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonGuarantee>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonGuarantee> const&)@plt>
    0x248dd59: mov    rdi,QWORD PTR [rsp+0x10]
    0x248dd5e: test   rdi,rdi
    0x248dd61: je     248dd86
    0x248dd63: mov    rsi,r14
    0x248dd66: call   1e5b530 <GameEffects::Effects::AdjustGreatPersonGuarantee::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248dd6b: mov    rax,QWORD PTR [rsp+0x10]
    0x248dd70: mov    QWORD PTR [rbx],rax
    0x248dd73: mov    rax,QWORD PTR [rsp+0x18]
    0x248dd78: mov    QWORD PTR [rbx+0x8],rax
    0x248dd7c: xorps  xmm0,xmm0
    0x248dd7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248dd84: jmp    248dd8c
    0x248dd86: xorps  xmm0,xmm0
    0x248dd89: movups XMMWORD PTR [rbx],xmm0
    0x248dd8c: lea    rdi,[rsp+0x10]
    0x248dd91: call   1e53eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonGuarantee>::~shared_ptr()@plt>
    0x248dd96: lea    rdi,[rsp+0x8]
    0x248dd9b: call   1e75dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonGuarantee>::~Allocator()@plt>
    0x248dda0: mov    rax,rbx
    0x248dda3: add    rsp,0x20
    0x248dda7: pop    rbx
    0x248dda8: pop    r14
    0x248ddaa: pop    r15
    0x248ddac: ret
    0x248ddad: mov    rbx,rax
    0x248ddb0: lea    rdi,[rsp+0x10]
    0x248ddb5: call   1e53eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonGuarantee>::~shared_ptr()@plt>
    0x248ddba: jmp    248ddbf
    0x248ddbc: mov    rbx,rax
    0x248ddbf: lea    rdi,[rsp+0x8]
    0x248ddc4: call   1e75dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonGuarantee>::~Allocator()@plt>
    0x248ddc9: mov    rdi,rbx
    0x248ddcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248dd30";
}
// XP2 pending 0x248dde0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248dde0: xor    eax,eax
    0x248dde2: cmp    QWORD PTR [rsi],0x0
    0x248dde6: sete   al
    0x248dde9: lea    eax,[rax+rax*4]
    0x248ddec: ret
    */
    throw "TODO: reconstruct 0x248dde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>
// XP2 pending 0x248e110
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::EffectFactory() {
    /* XP2 assembly
    0x248e110: push   r14
    0x248e112: push   rbx
    0x248e113: push   rax
    0x248e114: mov    rbx,rdi
    0x248e117: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248e11c: mov    rax,QWORD PTR [rip+0x167cb0d]        # 3b0ac30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>+0x92308>
    0x248e123: add    rax,0x10
    0x248e127: mov    QWORD PTR [rbx],rax
    0x248e12a: lea    rdi,[rip+0x9843dd]        # 2e1250e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa5e>
    0x248e131: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248e136: mov    DWORD PTR [rbx+0x8],eax
    0x248e139: add    rsp,0x8
    0x248e13d: pop    rbx
    0x248e13e: pop    r14
    0x248e140: ret
    0x248e141: mov    r14,rax
    0x248e144: mov    rdi,rbx
    0x248e147: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248e14c: mov    rdi,r14
    0x248e14f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248e110";
}
// XP2 pending 0x248e230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::~EffectFactory() {
    /* XP2 assembly
    0x248e230: push   rbx
    0x248e231: mov    rbx,rdi
    0x248e234: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248e239: mov    rdi,rbx
    0x248e23c: pop    rbx
    0x248e23d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248e230";
}
// XP2 pending 0x248e250
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::GetTypeId() const {
    /* XP2 assembly
    0x248e250: mov    eax,DWORD PTR [rdi+0x8]
    0x248e253: ret
    */
    throw "TODO: reconstruct 0x248e250";
}
// XP2 pending 0x248e260
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::GetTypeName() const {
    /* XP2 assembly
    0x248e260: lea    rax,[rip+0x9842a7]        # 2e1250e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa5e>
    0x248e267: ret
    */
    throw "TODO: reconstruct 0x248e260";
}
// XP2 pending 0x248e270
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248e270: ret
    */
    throw "TODO: reconstruct 0x248e270";
}
// XP2 pending 0x248e280
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248e280: mov    al,0x1
    0x248e282: ret
    */
    throw "TODO: reconstruct 0x248e280";
}
// XP2 pending 0x248e290
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248e290: push   r15
    0x248e292: push   r14
    0x248e294: push   rbx
    0x248e295: sub    rsp,0x20
    0x248e299: mov    r14,rdx
    0x248e29c: mov    rbx,rdi
    0x248e29f: lea    r15,[rsp+0x8]
    0x248e2a4: mov    rdi,r15
    0x248e2a7: call   1f28560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::Allocator()@plt>
    0x248e2ac: lea    rdi,[rsp+0x10]
    0x248e2b1: mov    rsi,r15
    0x248e2b4: call   1e61e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent> const&)@plt>
    0x248e2b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248e2be: test   rdi,rdi
    0x248e2c1: je     248e2e6
    0x248e2c3: mov    rsi,r14
    0x248e2c6: call   1f5bdc0 <GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248e2cb: mov    rax,QWORD PTR [rsp+0x10]
    0x248e2d0: mov    QWORD PTR [rbx],rax
    0x248e2d3: mov    rax,QWORD PTR [rsp+0x18]
    0x248e2d8: mov    QWORD PTR [rbx+0x8],rax
    0x248e2dc: xorps  xmm0,xmm0
    0x248e2df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248e2e4: jmp    248e2ec
    0x248e2e6: xorps  xmm0,xmm0
    0x248e2e9: movups XMMWORD PTR [rbx],xmm0
    0x248e2ec: lea    rdi,[rsp+0x10]
    0x248e2f1: call   1edd500 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::~shared_ptr()@plt>
    0x248e2f6: lea    rdi,[rsp+0x8]
    0x248e2fb: call   1ef9360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::~Allocator()@plt>
    0x248e300: mov    rax,rbx
    0x248e303: add    rsp,0x20
    0x248e307: pop    rbx
    0x248e308: pop    r14
    0x248e30a: pop    r15
    0x248e30c: ret
    0x248e30d: mov    rbx,rax
    0x248e310: lea    rdi,[rsp+0x10]
    0x248e315: call   1edd500 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::~shared_ptr()@plt>
    0x248e31a: jmp    248e31f
    0x248e31c: mov    rbx,rax
    0x248e31f: lea    rdi,[rsp+0x8]
    0x248e324: call   1ef9360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::~Allocator()@plt>
    0x248e329: mov    rdi,rbx
    0x248e32c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248e290";
}
// XP2 pending 0x248e340
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPatronageDiscountPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248e340: xor    eax,eax
    0x248e342: cmp    QWORD PTR [rsi],0x0
    0x248e346: sete   al
    0x248e349: lea    eax,[rax+rax*4]
    0x248e34c: ret
    */
    throw "TODO: reconstruct 0x248e340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>
// XP2 pending 0x248e670
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::EffectFactory() {
    /* XP2 assembly
    0x248e670: push   r14
    0x248e672: push   rbx
    0x248e673: push   rax
    0x248e674: mov    rbx,rdi
    0x248e677: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248e67c: mov    rax,QWORD PTR [rip+0x167c37d]        # 3b0aa00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>+0x92018>
    0x248e683: add    rax,0x10
    0x248e687: mov    QWORD PTR [rbx],rax
    0x248e68a: lea    rdi,[rip+0x98402d]        # 2e126be <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc0e>
    0x248e691: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248e696: mov    DWORD PTR [rbx+0x8],eax
    0x248e699: add    rsp,0x8
    0x248e69d: pop    rbx
    0x248e69e: pop    r14
    0x248e6a0: ret
    0x248e6a1: mov    r14,rax
    0x248e6a4: mov    rdi,rbx
    0x248e6a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248e6ac: mov    rdi,r14
    0x248e6af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248e670";
}
// XP2 pending 0x248e790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::~EffectFactory() {
    /* XP2 assembly
    0x248e790: push   rbx
    0x248e791: mov    rbx,rdi
    0x248e794: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248e799: mov    rdi,rbx
    0x248e79c: pop    rbx
    0x248e79d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248e790";
}
// XP2 pending 0x248e7b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::GetTypeId() const {
    /* XP2 assembly
    0x248e7b0: mov    eax,DWORD PTR [rdi+0x8]
    0x248e7b3: ret
    */
    throw "TODO: reconstruct 0x248e7b0";
}
// XP2 pending 0x248e7c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::GetTypeName() const {
    /* XP2 assembly
    0x248e7c0: lea    rax,[rip+0x983ef7]        # 2e126be <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc0e>
    0x248e7c7: ret
    */
    throw "TODO: reconstruct 0x248e7c0";
}
// XP2 pending 0x248e7d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248e7d0: ret
    */
    throw "TODO: reconstruct 0x248e7d0";
}
// XP2 pending 0x248e7e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248e7e0: mov    al,0x1
    0x248e7e2: ret
    */
    throw "TODO: reconstruct 0x248e7e0";
}
// XP2 pending 0x248e7f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248e7f0: push   r15
    0x248e7f2: push   r14
    0x248e7f4: push   rbx
    0x248e7f5: sub    rsp,0x20
    0x248e7f9: mov    r14,rdx
    0x248e7fc: mov    rbx,rdi
    0x248e7ff: lea    r15,[rsp+0x8]
    0x248e804: mov    rdi,r15
    0x248e807: call   1e21130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointPercent>::Allocator()@plt>
    0x248e80c: lea    rdi,[rsp+0x10]
    0x248e811: mov    rsi,r15
    0x248e814: call   1f6e8c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointPercent> const&)@plt>
    0x248e819: mov    rdi,QWORD PTR [rsp+0x10]
    0x248e81e: test   rdi,rdi
    0x248e821: je     248e846
    0x248e823: mov    rsi,r14
    0x248e826: call   1e2d760 <GameEffects::Effects::AdjustGreatPersonPointPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248e82b: mov    rax,QWORD PTR [rsp+0x10]
    0x248e830: mov    QWORD PTR [rbx],rax
    0x248e833: mov    rax,QWORD PTR [rsp+0x18]
    0x248e838: mov    QWORD PTR [rbx+0x8],rax
    0x248e83c: xorps  xmm0,xmm0
    0x248e83f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248e844: jmp    248e84c
    0x248e846: xorps  xmm0,xmm0
    0x248e849: movups XMMWORD PTR [rbx],xmm0
    0x248e84c: lea    rdi,[rsp+0x10]
    0x248e851: call   1f606e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointPercent>::~shared_ptr()@plt>
    0x248e856: lea    rdi,[rsp+0x8]
    0x248e85b: call   1e35070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointPercent>::~Allocator()@plt>
    0x248e860: mov    rax,rbx
    0x248e863: add    rsp,0x20
    0x248e867: pop    rbx
    0x248e868: pop    r14
    0x248e86a: pop    r15
    0x248e86c: ret
    0x248e86d: mov    rbx,rax
    0x248e870: lea    rdi,[rsp+0x10]
    0x248e875: call   1f606e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointPercent>::~shared_ptr()@plt>
    0x248e87a: jmp    248e87f
    0x248e87c: mov    rbx,rax
    0x248e87f: lea    rdi,[rsp+0x8]
    0x248e884: call   1e35070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointPercent>::~Allocator()@plt>
    0x248e889: mov    rdi,rbx
    0x248e88c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248e7f0";
}
// XP2 pending 0x248e8a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248e8a0: xor    eax,eax
    0x248e8a2: cmp    QWORD PTR [rsi],0x0
    0x248e8a6: sete   al
    0x248e8a9: lea    eax,[rax+rax*4]
    0x248e8ac: ret
    */
    throw "TODO: reconstruct 0x248e8a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>
// XP2 pending 0x248ebd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::EffectFactory() {
    /* XP2 assembly
    0x248ebd0: push   r14
    0x248ebd2: push   rbx
    0x248ebd3: push   rax
    0x248ebd4: mov    rbx,rdi
    0x248ebd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248ebdc: mov    rax,QWORD PTR [rip+0x1682705]        # 3b112e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>+0x98840>
    0x248ebe3: add    rax,0x10
    0x248ebe7: mov    QWORD PTR [rbx],rax
    0x248ebea: lea    rdi,[rip+0x983aab]        # 2e1269c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbec>
    0x248ebf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248ebf6: mov    DWORD PTR [rbx+0x8],eax
    0x248ebf9: add    rsp,0x8
    0x248ebfd: pop    rbx
    0x248ebfe: pop    r14
    0x248ec00: ret
    0x248ec01: mov    r14,rax
    0x248ec04: mov    rdi,rbx
    0x248ec07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248ec0c: mov    rdi,r14
    0x248ec0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248ebd0";
}
// XP2 pending 0x248ecf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::~EffectFactory() {
    /* XP2 assembly
    0x248ecf0: push   rbx
    0x248ecf1: mov    rbx,rdi
    0x248ecf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248ecf9: mov    rdi,rbx
    0x248ecfc: pop    rbx
    0x248ecfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248ecf0";
}
// XP2 pending 0x248ed10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::GetTypeId() const {
    /* XP2 assembly
    0x248ed10: mov    eax,DWORD PTR [rdi+0x8]
    0x248ed13: ret
    */
    throw "TODO: reconstruct 0x248ed10";
}
// XP2 pending 0x248ed20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::GetTypeName() const {
    /* XP2 assembly
    0x248ed20: lea    rax,[rip+0x983975]        # 2e1269c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xbec>
    0x248ed27: ret
    */
    throw "TODO: reconstruct 0x248ed20";
}
// XP2 pending 0x248ed30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248ed30: ret
    */
    throw "TODO: reconstruct 0x248ed30";
}
// XP2 pending 0x248ed40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248ed40: mov    al,0x1
    0x248ed42: ret
    */
    throw "TODO: reconstruct 0x248ed40";
}
// XP2 pending 0x248ed50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248ed50: push   r15
    0x248ed52: push   r14
    0x248ed54: push   rbx
    0x248ed55: sub    rsp,0x20
    0x248ed59: mov    r14,rdx
    0x248ed5c: mov    rbx,rdi
    0x248ed5f: lea    r15,[rsp+0x8]
    0x248ed64: mov    rdi,r15
    0x248ed67: call   1e45f90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPoints>::Allocator()@plt>
    0x248ed6c: lea    rdi,[rsp+0x10]
    0x248ed71: mov    rsi,r15
    0x248ed74: call   1f9c130 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPoints> const&)@plt>
    0x248ed79: mov    rdi,QWORD PTR [rsp+0x10]
    0x248ed7e: test   rdi,rdi
    0x248ed81: je     248eda6
    0x248ed83: mov    rsi,r14
    0x248ed86: call   1e7f1e0 <GameEffects::Effects::AdjustGreatPersonPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248ed8b: mov    rax,QWORD PTR [rsp+0x10]
    0x248ed90: mov    QWORD PTR [rbx],rax
    0x248ed93: mov    rax,QWORD PTR [rsp+0x18]
    0x248ed98: mov    QWORD PTR [rbx+0x8],rax
    0x248ed9c: xorps  xmm0,xmm0
    0x248ed9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248eda4: jmp    248edac
    0x248eda6: xorps  xmm0,xmm0
    0x248eda9: movups XMMWORD PTR [rbx],xmm0
    0x248edac: lea    rdi,[rsp+0x10]
    0x248edb1: call   1e94680 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPoints>::~shared_ptr()@plt>
    0x248edb6: lea    rdi,[rsp+0x8]
    0x248edbb: call   1e5dca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPoints>::~Allocator()@plt>
    0x248edc0: mov    rax,rbx
    0x248edc3: add    rsp,0x20
    0x248edc7: pop    rbx
    0x248edc8: pop    r14
    0x248edca: pop    r15
    0x248edcc: ret
    0x248edcd: mov    rbx,rax
    0x248edd0: lea    rdi,[rsp+0x10]
    0x248edd5: call   1e94680 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPoints>::~shared_ptr()@plt>
    0x248edda: jmp    248eddf
    0x248eddc: mov    rbx,rax
    0x248eddf: lea    rdi,[rsp+0x8]
    0x248ede4: call   1e5dca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPoints>::~Allocator()@plt>
    0x248ede9: mov    rdi,rbx
    0x248edec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248ed50";
}
// XP2 pending 0x248ee00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248ee00: xor    eax,eax
    0x248ee02: cmp    QWORD PTR [rsi],0x0
    0x248ee06: sete   al
    0x248ee09: lea    eax,[rax+rax*4]
    0x248ee0c: ret
    */
    throw "TODO: reconstruct 0x248ee00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>
// XP2 pending 0x248f170
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::EffectFactory() {
    /* XP2 assembly
    0x248f170: push   r14
    0x248f172: push   rbx
    0x248f173: push   rax
    0x248f174: mov    rbx,rdi
    0x248f177: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248f17c: mov    rax,QWORD PTR [rip+0x167c3c5]        # 3b0b548 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>+0x929e0>
    0x248f183: add    rax,0x10
    0x248f187: mov    QWORD PTR [rbx],rax
    0x248f18a: lea    rdi,[rip+0xa08bd2]        # 2e97d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2633>
    0x248f191: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248f196: mov    DWORD PTR [rbx+0x8],eax
    0x248f199: add    rsp,0x8
    0x248f19d: pop    rbx
    0x248f19e: pop    r14
    0x248f1a0: ret
    0x248f1a1: mov    r14,rax
    0x248f1a4: mov    rdi,rbx
    0x248f1a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248f1ac: mov    rdi,r14
    0x248f1af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248f170";
}
// XP2 pending 0x248f290
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::~EffectFactory() {
    /* XP2 assembly
    0x248f290: push   rbx
    0x248f291: mov    rbx,rdi
    0x248f294: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248f299: mov    rdi,rbx
    0x248f29c: pop    rbx
    0x248f29d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248f290";
}
// XP2 pending 0x248f2b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::GetTypeId() const {
    /* XP2 assembly
    0x248f2b0: mov    eax,DWORD PTR [rdi+0x8]
    0x248f2b3: ret
    */
    throw "TODO: reconstruct 0x248f2b0";
}
// XP2 pending 0x248f2c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::GetTypeName() const {
    /* XP2 assembly
    0x248f2c0: lea    rax,[rip+0xa08a9c]        # 2e97d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2633>
    0x248f2c7: ret
    */
    throw "TODO: reconstruct 0x248f2c0";
}
// XP2 pending 0x248f2d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248f2d0: ret
    */
    throw "TODO: reconstruct 0x248f2d0";
}
// XP2 pending 0x248f2e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248f2e0: mov    al,0x1
    0x248f2e2: ret
    */
    throw "TODO: reconstruct 0x248f2e0";
}
// XP2 pending 0x248f2f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248f2f0: push   r15
    0x248f2f2: push   r14
    0x248f2f4: push   rbx
    0x248f2f5: sub    rsp,0x20
    0x248f2f9: mov    r14,rdx
    0x248f2fc: mov    rbx,rdi
    0x248f2ff: lea    r15,[rsp+0x8]
    0x248f304: mov    rdi,r15
    0x248f307: call   1f3b5f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::Allocator()@plt>
    0x248f30c: lea    rdi,[rsp+0x10]
    0x248f311: mov    rsi,r15
    0x248f314: call   1e93220 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent> const&)@plt>
    0x248f319: mov    rdi,QWORD PTR [rsp+0x10]
    0x248f31e: test   rdi,rdi
    0x248f321: je     248f346
    0x248f323: mov    rsi,r14
    0x248f326: call   1e19970 <GameEffects::Effects::AdjustGreatPersonPointsRefundPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248f32b: mov    rax,QWORD PTR [rsp+0x10]
    0x248f330: mov    QWORD PTR [rbx],rax
    0x248f333: mov    rax,QWORD PTR [rsp+0x18]
    0x248f338: mov    QWORD PTR [rbx+0x8],rax
    0x248f33c: xorps  xmm0,xmm0
    0x248f33f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248f344: jmp    248f34c
    0x248f346: xorps  xmm0,xmm0
    0x248f349: movups XMMWORD PTR [rbx],xmm0
    0x248f34c: lea    rdi,[rsp+0x10]
    0x248f351: call   1f53d10 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::~shared_ptr()@plt>
    0x248f356: lea    rdi,[rsp+0x8]
    0x248f35b: call   1eb75b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::~Allocator()@plt>
    0x248f360: mov    rax,rbx
    0x248f363: add    rsp,0x20
    0x248f367: pop    rbx
    0x248f368: pop    r14
    0x248f36a: pop    r15
    0x248f36c: ret
    0x248f36d: mov    rbx,rax
    0x248f370: lea    rdi,[rsp+0x10]
    0x248f375: call   1f53d10 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::~shared_ptr()@plt>
    0x248f37a: jmp    248f37f
    0x248f37c: mov    rbx,rax
    0x248f37f: lea    rdi,[rsp+0x8]
    0x248f384: call   1eb75b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::~Allocator()@plt>
    0x248f389: mov    rdi,rbx
    0x248f38c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248f2f0";
}
// XP2 pending 0x248f3a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonPointsRefundPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248f3a0: xor    eax,eax
    0x248f3a2: cmp    QWORD PTR [rsi],0x0
    0x248f3a6: sete   al
    0x248f3a9: lea    eax,[rax+rax*4]
    0x248f3ac: ret
    */
    throw "TODO: reconstruct 0x248f3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>
// XP2 pending 0x25f4e80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::EffectFactory() {
    /* XP2 assembly
    0x25f4e80: push   r14
    0x25f4e82: push   rbx
    0x25f4e83: push   rax
    0x25f4e84: mov    rbx,rdi
    0x25f4e87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f4e8c: mov    rax,QWORD PTR [rip+0x152a185]        # 3b1f018 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>+0x7f360>
    0x25f4e93: add    rax,0x10
    0x25f4e97: mov    QWORD PTR [rbx],rax
    0x25f4e9a: lea    rdi,[rip+0x8adce2]        # 2ea2b83 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd453>
    0x25f4ea1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f4ea6: mov    DWORD PTR [rbx+0x8],eax
    0x25f4ea9: add    rsp,0x8
    0x25f4ead: pop    rbx
    0x25f4eae: pop    r14
    0x25f4eb0: ret
    0x25f4eb1: mov    r14,rax
    0x25f4eb4: mov    rdi,rbx
    0x25f4eb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f4ebc: mov    rdi,r14
    0x25f4ebf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f4e80";
}
// XP2 pending 0x25f4fa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::~EffectFactory() {
    /* XP2 assembly
    0x25f4fa0: push   rbx
    0x25f4fa1: mov    rbx,rdi
    0x25f4fa4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f4fa9: mov    rdi,rbx
    0x25f4fac: pop    rbx
    0x25f4fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f4fa0";
}
// XP2 pending 0x25f4fc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::GetTypeId() const {
    /* XP2 assembly
    0x25f4fc0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f4fc3: ret
    */
    throw "TODO: reconstruct 0x25f4fc0";
}
// XP2 pending 0x25f4fd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::GetTypeName() const {
    /* XP2 assembly
    0x25f4fd0: lea    rax,[rip+0x8adbac]        # 2ea2b83 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd453>
    0x25f4fd7: ret
    */
    throw "TODO: reconstruct 0x25f4fd0";
}
// XP2 pending 0x25f4fe0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f4fe0: ret
    */
    throw "TODO: reconstruct 0x25f4fe0";
}
// XP2 pending 0x25f4ff0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f4ff0: mov    al,0x1
    0x25f4ff2: ret
    */
    throw "TODO: reconstruct 0x25f4ff0";
}
// XP2 pending 0x25f5000
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f5000: push   r15
    0x25f5002: push   r14
    0x25f5004: push   rbx
    0x25f5005: sub    rsp,0x20
    0x25f5009: mov    r14,rdx
    0x25f500c: mov    rbx,rdi
    0x25f500f: lea    r15,[rsp+0x8]
    0x25f5014: mov    rdi,r15
    0x25f5017: call   1f00170 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::Allocator()@plt>
    0x25f501c: lea    rdi,[rsp+0x10]
    0x25f5021: mov    rsi,r15
    0x25f5024: call   1faafb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectNoTourism> const&)@plt>
    0x25f5029: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f502e: test   rdi,rdi
    0x25f5031: je     25f5056
    0x25f5033: mov    rsi,r14
    0x25f5036: call   1ef6e50 <GameEffects::Effects::AdjustGreatWorkObjectNoTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f503b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f5040: mov    QWORD PTR [rbx],rax
    0x25f5043: mov    rax,QWORD PTR [rsp+0x18]
    0x25f5048: mov    QWORD PTR [rbx+0x8],rax
    0x25f504c: xorps  xmm0,xmm0
    0x25f504f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f5054: jmp    25f505c
    0x25f5056: xorps  xmm0,xmm0
    0x25f5059: movups XMMWORD PTR [rbx],xmm0
    0x25f505c: lea    rdi,[rsp+0x10]
    0x25f5061: call   1ed1b10 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::~shared_ptr()@plt>
    0x25f5066: lea    rdi,[rsp+0x8]
    0x25f506b: call   1f17330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::~Allocator()@plt>
    0x25f5070: mov    rax,rbx
    0x25f5073: add    rsp,0x20
    0x25f5077: pop    rbx
    0x25f5078: pop    r14
    0x25f507a: pop    r15
    0x25f507c: ret
    0x25f507d: mov    rbx,rax
    0x25f5080: lea    rdi,[rsp+0x10]
    0x25f5085: call   1ed1b10 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::~shared_ptr()@plt>
    0x25f508a: jmp    25f508f
    0x25f508c: mov    rbx,rax
    0x25f508f: lea    rdi,[rsp+0x8]
    0x25f5094: call   1f17330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::~Allocator()@plt>
    0x25f5099: mov    rdi,rbx
    0x25f509c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f5000";
}
// XP2 pending 0x25f50b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f50b0: xor    eax,eax
    0x25f50b2: cmp    QWORD PTR [rsi],0x0
    0x25f50b6: sete   al
    0x25f50b9: lea    eax,[rax+rax*4]
    0x25f50bc: ret
    */
    throw "TODO: reconstruct 0x25f50b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>
// XP2 pending 0x25f53e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::EffectFactory() {
    /* XP2 assembly
    0x25f53e0: push   r14
    0x25f53e2: push   rbx
    0x25f53e3: push   rax
    0x25f53e4: mov    rbx,rdi
    0x25f53e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f53ec: mov    rax,QWORD PTR [rip+0x1527a25]        # 3b1ce18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>+0x7d0a0>
    0x25f53f3: add    rax,0x10
    0x25f53f7: mov    QWORD PTR [rbx],rax
    0x25f53fa: lea    rdi,[rip+0x8ad7b7]        # 2ea2bb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd488>
    0x25f5401: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f5406: mov    DWORD PTR [rbx+0x8],eax
    0x25f5409: add    rsp,0x8
    0x25f540d: pop    rbx
    0x25f540e: pop    r14
    0x25f5410: ret
    0x25f5411: mov    r14,rax
    0x25f5414: mov    rdi,rbx
    0x25f5417: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f541c: mov    rdi,r14
    0x25f541f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f53e0";
}
// XP2 pending 0x25f5500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25f5500: push   rbx
    0x25f5501: mov    rbx,rdi
    0x25f5504: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f5509: mov    rdi,rbx
    0x25f550c: pop    rbx
    0x25f550d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f5500";
}
// XP2 pending 0x25f5520
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25f5520: mov    eax,DWORD PTR [rdi+0x8]
    0x25f5523: ret
    */
    throw "TODO: reconstruct 0x25f5520";
}
// XP2 pending 0x25f5530
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25f5530: lea    rax,[rip+0x8ad681]        # 2ea2bb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd488>
    0x25f5537: ret
    */
    throw "TODO: reconstruct 0x25f5530";
}
// XP2 pending 0x25f5540
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f5540: ret
    */
    throw "TODO: reconstruct 0x25f5540";
}
// XP2 pending 0x25f5550
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f5550: mov    al,0x1
    0x25f5552: ret
    */
    throw "TODO: reconstruct 0x25f5550";
}
// XP2 pending 0x25f5560
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f5560: push   r15
    0x25f5562: push   r14
    0x25f5564: push   rbx
    0x25f5565: sub    rsp,0x20
    0x25f5569: mov    r14,rdx
    0x25f556c: mov    rbx,rdi
    0x25f556f: lea    r15,[rsp+0x8]
    0x25f5574: mov    rdi,r15
    0x25f5577: call   1e90620 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::Allocator()@plt>
    0x25f557c: lea    rdi,[rsp+0x10]
    0x25f5581: mov    rsi,r15
    0x25f5584: call   1f56930 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier> const&)@plt>
    0x25f5589: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f558e: test   rdi,rdi
    0x25f5591: je     25f55b6
    0x25f5593: mov    rsi,r14
    0x25f5596: call   1e3d6a0 <GameEffects::Effects::AdjustGreatWorkObjectTourismModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f559b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f55a0: mov    QWORD PTR [rbx],rax
    0x25f55a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f55a8: mov    QWORD PTR [rbx+0x8],rax
    0x25f55ac: xorps  xmm0,xmm0
    0x25f55af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f55b4: jmp    25f55bc
    0x25f55b6: xorps  xmm0,xmm0
    0x25f55b9: movups XMMWORD PTR [rbx],xmm0
    0x25f55bc: lea    rdi,[rsp+0x10]
    0x25f55c1: call   1f631f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::~shared_ptr()@plt>
    0x25f55c6: lea    rdi,[rsp+0x8]
    0x25f55cb: call   1f17390 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::~Allocator()@plt>
    0x25f55d0: mov    rax,rbx
    0x25f55d3: add    rsp,0x20
    0x25f55d7: pop    rbx
    0x25f55d8: pop    r14
    0x25f55da: pop    r15
    0x25f55dc: ret
    0x25f55dd: mov    rbx,rax
    0x25f55e0: lea    rdi,[rsp+0x10]
    0x25f55e5: call   1f631f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::~shared_ptr()@plt>
    0x25f55ea: jmp    25f55ef
    0x25f55ec: mov    rbx,rax
    0x25f55ef: lea    rdi,[rsp+0x8]
    0x25f55f4: call   1f17390 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::~Allocator()@plt>
    0x25f55f9: mov    rdi,rbx
    0x25f55fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f5560";
}
// XP2 pending 0x25f5610
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f5610: xor    eax,eax
    0x25f5612: cmp    QWORD PTR [rsi],0x0
    0x25f5616: sete   al
    0x25f5619: lea    eax,[rax+rax*4]
    0x25f561c: ret
    */
    throw "TODO: reconstruct 0x25f5610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>
// XP2 pending 0x25f5940
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::EffectFactory() {
    /* XP2 assembly
    0x25f5940: push   r14
    0x25f5942: push   rbx
    0x25f5943: push   rax
    0x25f5944: mov    rbx,rdi
    0x25f5947: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f594c: mov    rax,QWORD PTR [rip+0x1510705]        # 3b06058 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>+0x66220>
    0x25f5953: add    rax,0x10
    0x25f5957: mov    QWORD PTR [rbx],rax
    0x25f595a: lea    rdi,[rip+0x8ad288]        # 2ea2be9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4b9>
    0x25f5961: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f5966: mov    DWORD PTR [rbx+0x8],eax
    0x25f5969: add    rsp,0x8
    0x25f596d: pop    rbx
    0x25f596e: pop    r14
    0x25f5970: ret
    0x25f5971: mov    r14,rax
    0x25f5974: mov    rdi,rbx
    0x25f5977: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f597c: mov    rdi,r14
    0x25f597f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f5940";
}
// XP2 pending 0x25f5a60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::~EffectFactory() {
    /* XP2 assembly
    0x25f5a60: push   rbx
    0x25f5a61: mov    rbx,rdi
    0x25f5a64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f5a69: mov    rdi,rbx
    0x25f5a6c: pop    rbx
    0x25f5a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f5a60";
}
// XP2 pending 0x25f5a80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::GetTypeId() const {
    /* XP2 assembly
    0x25f5a80: mov    eax,DWORD PTR [rdi+0x8]
    0x25f5a83: ret
    */
    throw "TODO: reconstruct 0x25f5a80";
}
// XP2 pending 0x25f5a90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::GetTypeName() const {
    /* XP2 assembly
    0x25f5a90: lea    rax,[rip+0x8ad152]        # 2ea2be9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4b9>
    0x25f5a97: ret
    */
    throw "TODO: reconstruct 0x25f5a90";
}
// XP2 pending 0x25f5aa0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f5aa0: mov    rdi,rsi
    0x25f5aa3: jmp    1f6e480 <GameEffects::Effects::AdjustGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25f5aa0";
}
// XP2 pending 0x25f5ab0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f5ab0: mov    al,0x1
    0x25f5ab2: ret
    */
    throw "TODO: reconstruct 0x25f5ab0";
}
// XP2 pending 0x25f5ac0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f5ac0: push   r15
    0x25f5ac2: push   r14
    0x25f5ac4: push   rbx
    0x25f5ac5: sub    rsp,0x20
    0x25f5ac9: mov    r14,rdx
    0x25f5acc: mov    rbx,rdi
    0x25f5acf: lea    r15,[rsp+0x8]
    0x25f5ad4: mov    rdi,r15
    0x25f5ad7: call   1f0c2f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceDecay>::Allocator()@plt>
    0x25f5adc: lea    rdi,[rsp+0x10]
    0x25f5ae1: mov    rsi,r15
    0x25f5ae4: call   1e97790 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceDecay> std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceDecay>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceDecay>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceDecay> const&)@plt>
    0x25f5ae9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f5aee: test   rdi,rdi
    0x25f5af1: je     25f5b16
    0x25f5af3: mov    rsi,r14
    0x25f5af6: call   1e856f0 <GameEffects::Effects::AdjustGrievanceDecay::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f5afb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f5b00: mov    QWORD PTR [rbx],rax
    0x25f5b03: mov    rax,QWORD PTR [rsp+0x18]
    0x25f5b08: mov    QWORD PTR [rbx+0x8],rax
    0x25f5b0c: xorps  xmm0,xmm0
    0x25f5b0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f5b14: jmp    25f5b1c
    0x25f5b16: xorps  xmm0,xmm0
    0x25f5b19: movups XMMWORD PTR [rbx],xmm0
    0x25f5b1c: lea    rdi,[rsp+0x10]
    0x25f5b21: call   1e84a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceDecay>::~shared_ptr()@plt>
    0x25f5b26: lea    rdi,[rsp+0x8]
    0x25f5b2b: call   1f2ff30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceDecay>::~Allocator()@plt>
    0x25f5b30: mov    rax,rbx
    0x25f5b33: add    rsp,0x20
    0x25f5b37: pop    rbx
    0x25f5b38: pop    r14
    0x25f5b3a: pop    r15
    0x25f5b3c: ret
    0x25f5b3d: mov    rbx,rax
    0x25f5b40: lea    rdi,[rsp+0x10]
    0x25f5b45: call   1e84a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceDecay>::~shared_ptr()@plt>
    0x25f5b4a: jmp    25f5b4f
    0x25f5b4c: mov    rbx,rax
    0x25f5b4f: lea    rdi,[rsp+0x8]
    0x25f5b54: call   1f2ff30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceDecay>::~Allocator()@plt>
    0x25f5b59: mov    rdi,rbx
    0x25f5b5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f5ac0";
}
// XP2 pending 0x25f5b70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceDecay>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f5b70: xor    eax,eax
    0x25f5b72: cmp    QWORD PTR [rsi],0x0
    0x25f5b76: sete   al
    0x25f5b79: lea    eax,[rax+rax*4]
    0x25f5b7c: ret
    */
    throw "TODO: reconstruct 0x25f5b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>
// XP2 pending 0x25f5ea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::EffectFactory() {
    /* XP2 assembly
    0x25f5ea0: push   r14
    0x25f5ea2: push   rbx
    0x25f5ea3: push   rax
    0x25f5ea4: mov    rbx,rdi
    0x25f5ea7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f5eac: mov    rax,QWORD PTR [rip+0x1519215]        # 3b0f0c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>+0x6f1d0>
    0x25f5eb3: add    rax,0x10
    0x25f5eb7: mov    QWORD PTR [rbx],rax
    0x25f5eba: lea    rdi,[rip+0x81cb2f]        # 2e129f0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf40>
    0x25f5ec1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f5ec6: mov    DWORD PTR [rbx+0x8],eax
    0x25f5ec9: add    rsp,0x8
    0x25f5ecd: pop    rbx
    0x25f5ece: pop    r14
    0x25f5ed0: ret
    0x25f5ed1: mov    r14,rax
    0x25f5ed4: mov    rdi,rbx
    0x25f5ed7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f5edc: mov    rdi,r14
    0x25f5edf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f5ea0";
}
// XP2 pending 0x25f5fc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::~EffectFactory() {
    /* XP2 assembly
    0x25f5fc0: push   rbx
    0x25f5fc1: mov    rbx,rdi
    0x25f5fc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f5fc9: mov    rdi,rbx
    0x25f5fcc: pop    rbx
    0x25f5fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f5fc0";
}
// XP2 pending 0x25f5fe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::GetTypeId() const {
    /* XP2 assembly
    0x25f5fe0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f5fe3: ret
    */
    throw "TODO: reconstruct 0x25f5fe0";
}
// XP2 pending 0x25f5ff0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::GetTypeName() const {
    /* XP2 assembly
    0x25f5ff0: lea    rax,[rip+0x81c9f9]        # 2e129f0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf40>
    0x25f5ff7: ret
    */
    throw "TODO: reconstruct 0x25f5ff0";
}
// XP2 pending 0x25f6000
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f6000: mov    rdi,rsi
    0x25f6003: jmp    1fad480 <GameEffects::Effects::AdjustGrievanceGeneration::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25f6000";
}
// XP2 pending 0x25f6010
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f6010: mov    al,0x1
    0x25f6012: ret
    */
    throw "TODO: reconstruct 0x25f6010";
}
// XP2 pending 0x25f6020
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f6020: push   r15
    0x25f6022: push   r14
    0x25f6024: push   rbx
    0x25f6025: sub    rsp,0x20
    0x25f6029: mov    r14,rdx
    0x25f602c: mov    rbx,rdi
    0x25f602f: lea    r15,[rsp+0x8]
    0x25f6034: mov    rdi,r15
    0x25f6037: call   1f14c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceGeneration>::Allocator()@plt>
    0x25f603c: lea    rdi,[rsp+0x10]
    0x25f6041: mov    rsi,r15
    0x25f6044: call   1e843d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceGeneration> std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceGeneration>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceGeneration>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceGeneration> const&)@plt>
    0x25f6049: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f604e: test   rdi,rdi
    0x25f6051: je     25f6076
    0x25f6053: mov    rsi,r14
    0x25f6056: call   1f5dab0 <GameEffects::Effects::AdjustGrievanceGeneration::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f605b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f6060: mov    QWORD PTR [rbx],rax
    0x25f6063: mov    rax,QWORD PTR [rsp+0x18]
    0x25f6068: mov    QWORD PTR [rbx+0x8],rax
    0x25f606c: xorps  xmm0,xmm0
    0x25f606f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f6074: jmp    25f607c
    0x25f6076: xorps  xmm0,xmm0
    0x25f6079: movups XMMWORD PTR [rbx],xmm0
    0x25f607c: lea    rdi,[rsp+0x10]
    0x25f6081: call   1fb10c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceGeneration>::~shared_ptr()@plt>
    0x25f6086: lea    rdi,[rsp+0x8]
    0x25f608b: call   1e52b90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceGeneration>::~Allocator()@plt>
    0x25f6090: mov    rax,rbx
    0x25f6093: add    rsp,0x20
    0x25f6097: pop    rbx
    0x25f6098: pop    r14
    0x25f609a: pop    r15
    0x25f609c: ret
    0x25f609d: mov    rbx,rax
    0x25f60a0: lea    rdi,[rsp+0x10]
    0x25f60a5: call   1fb10c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustGrievanceGeneration>::~shared_ptr()@plt>
    0x25f60aa: jmp    25f60af
    0x25f60ac: mov    rbx,rax
    0x25f60af: lea    rdi,[rsp+0x8]
    0x25f60b4: call   1e52b90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustGrievanceGeneration>::~Allocator()@plt>
    0x25f60b9: mov    rdi,rbx
    0x25f60bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f6020";
}
// XP2 pending 0x25f60d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGrievanceGeneration>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f60d0: xor    eax,eax
    0x25f60d2: cmp    QWORD PTR [rsi],0x0
    0x25f60d6: sete   al
    0x25f60d9: lea    eax,[rax+rax*4]
    0x25f60dc: ret
    */
    throw "TODO: reconstruct 0x25f60d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>
// XP2 pending 0x248f6d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::EffectFactory() {
    /* XP2 assembly
    0x248f6d0: push   r14
    0x248f6d2: push   rbx
    0x248f6d3: push   rax
    0x248f6d4: mov    rbx,rdi
    0x248f6d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248f6dc: mov    rax,QWORD PTR [rip+0x167fa7d]        # 3b0f160 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>+0x96538>
    0x248f6e3: add    rax,0x10
    0x248f6e7: mov    QWORD PTR [rbx],rax
    0x248f6ea: lea    rdi,[rip+0xa086a3]        # 2e97d94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2664>
    0x248f6f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248f6f6: mov    DWORD PTR [rbx+0x8],eax
    0x248f6f9: add    rsp,0x8
    0x248f6fd: pop    rbx
    0x248f6fe: pop    r14
    0x248f700: ret
    0x248f701: mov    r14,rax
    0x248f704: mov    rdi,rbx
    0x248f707: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248f70c: mov    rdi,r14
    0x248f70f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248f6d0";
}
// XP2 pending 0x248f7f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::~EffectFactory() {
    /* XP2 assembly
    0x248f7f0: push   rbx
    0x248f7f1: mov    rbx,rdi
    0x248f7f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248f7f9: mov    rdi,rbx
    0x248f7fc: pop    rbx
    0x248f7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248f7f0";
}
// XP2 pending 0x248f810
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::GetTypeId() const {
    /* XP2 assembly
    0x248f810: mov    eax,DWORD PTR [rdi+0x8]
    0x248f813: ret
    */
    throw "TODO: reconstruct 0x248f810";
}
// XP2 pending 0x248f820
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::GetTypeName() const {
    /* XP2 assembly
    0x248f820: lea    rax,[rip+0xa0856d]        # 2e97d94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2664>
    0x248f827: ret
    */
    throw "TODO: reconstruct 0x248f820";
}
// XP2 pending 0x248f830
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248f830: ret
    */
    throw "TODO: reconstruct 0x248f830";
}
// XP2 pending 0x248f840
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248f840: mov    al,0x1
    0x248f842: ret
    */
    throw "TODO: reconstruct 0x248f840";
}
// XP2 pending 0x248f850
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248f850: push   r15
    0x248f852: push   r14
    0x248f854: push   rbx
    0x248f855: sub    rsp,0x20
    0x248f859: mov    r14,rdx
    0x248f85c: mov    rbx,rdi
    0x248f85f: lea    r15,[rsp+0x8]
    0x248f864: mov    rdi,r15
    0x248f867: call   1e7edc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustHealCharges>::Allocator()@plt>
    0x248f86c: lea    rdi,[rsp+0x10]
    0x248f871: mov    rsi,r15
    0x248f874: call   1f501a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustHealCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustHealCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustHealCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustHealCharges> const&)@plt>
    0x248f879: mov    rdi,QWORD PTR [rsp+0x10]
    0x248f87e: test   rdi,rdi
    0x248f881: je     248f8a6
    0x248f883: mov    rsi,r14
    0x248f886: call   1fb6290 <GameEffects::Effects::AdjustHealCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248f88b: mov    rax,QWORD PTR [rsp+0x10]
    0x248f890: mov    QWORD PTR [rbx],rax
    0x248f893: mov    rax,QWORD PTR [rsp+0x18]
    0x248f898: mov    QWORD PTR [rbx+0x8],rax
    0x248f89c: xorps  xmm0,xmm0
    0x248f89f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248f8a4: jmp    248f8ac
    0x248f8a6: xorps  xmm0,xmm0
    0x248f8a9: movups XMMWORD PTR [rbx],xmm0
    0x248f8ac: lea    rdi,[rsp+0x10]
    0x248f8b1: call   1eadd60 <std::__1::shared_ptr<GameEffects::Effects::AdjustHealCharges>::~shared_ptr()@plt>
    0x248f8b6: lea    rdi,[rsp+0x8]
    0x248f8bb: call   1e6b080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustHealCharges>::~Allocator()@plt>
    0x248f8c0: mov    rax,rbx
    0x248f8c3: add    rsp,0x20
    0x248f8c7: pop    rbx
    0x248f8c8: pop    r14
    0x248f8ca: pop    r15
    0x248f8cc: ret
    0x248f8cd: mov    rbx,rax
    0x248f8d0: lea    rdi,[rsp+0x10]
    0x248f8d5: call   1eadd60 <std::__1::shared_ptr<GameEffects::Effects::AdjustHealCharges>::~shared_ptr()@plt>
    0x248f8da: jmp    248f8df
    0x248f8dc: mov    rbx,rax
    0x248f8df: lea    rdi,[rsp+0x8]
    0x248f8e4: call   1e6b080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustHealCharges>::~Allocator()@plt>
    0x248f8e9: mov    rdi,rbx
    0x248f8ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248f850";
}
// XP2 pending 0x248f900
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248f900: xor    eax,eax
    0x248f902: cmp    QWORD PTR [rsi],0x0
    0x248f906: sete   al
    0x248f909: lea    eax,[rax+rax*4]
    0x248f90c: ret
    */
    throw "TODO: reconstruct 0x248f900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>
// XP2 pending 0x25f6400
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::EffectFactory() {
    /* XP2 assembly
    0x25f6400: push   r14
    0x25f6402: push   rbx
    0x25f6403: push   rax
    0x25f6404: mov    rbx,rdi
    0x25f6407: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f640c: mov    rax,QWORD PTR [rip+0x1515a0d]        # 3b0be20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>+0x6be68>
    0x25f6413: add    rax,0x10
    0x25f6417: mov    QWORD PTR [rbx],rax
    0x25f641a: lea    rdi,[rip+0x8ac7ed]        # 2ea2c0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4de>
    0x25f6421: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f6426: mov    DWORD PTR [rbx+0x8],eax
    0x25f6429: add    rsp,0x8
    0x25f642d: pop    rbx
    0x25f642e: pop    r14
    0x25f6430: ret
    0x25f6431: mov    r14,rax
    0x25f6434: mov    rdi,rbx
    0x25f6437: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f643c: mov    rdi,r14
    0x25f643f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f6400";
}
// XP2 pending 0x25f6520
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::~EffectFactory() {
    /* XP2 assembly
    0x25f6520: push   rbx
    0x25f6521: mov    rbx,rdi
    0x25f6524: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f6529: mov    rdi,rbx
    0x25f652c: pop    rbx
    0x25f652d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f6520";
}
// XP2 pending 0x25f6540
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::GetTypeId() const {
    /* XP2 assembly
    0x25f6540: mov    eax,DWORD PTR [rdi+0x8]
    0x25f6543: ret
    */
    throw "TODO: reconstruct 0x25f6540";
}
// XP2 pending 0x25f6550
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::GetTypeName() const {
    /* XP2 assembly
    0x25f6550: lea    rax,[rip+0x8ac6b7]        # 2ea2c0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd4de>
    0x25f6557: ret
    */
    throw "TODO: reconstruct 0x25f6550";
}
// XP2 pending 0x25f6560
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f6560: ret
    */
    throw "TODO: reconstruct 0x25f6560";
}
// XP2 pending 0x25f6570
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f6570: mov    al,0x1
    0x25f6572: ret
    */
    throw "TODO: reconstruct 0x25f6570";
}
// XP2 pending 0x25f6580
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f6580: push   r15
    0x25f6582: push   r14
    0x25f6584: push   rbx
    0x25f6585: sub    rsp,0x20
    0x25f6589: mov    r14,rdx
    0x25f658c: mov    rbx,rdi
    0x25f658f: lea    r15,[rsp+0x8]
    0x25f6594: mov    rdi,r15
    0x25f6597: call   1fb1910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::Allocator()@plt>
    0x25f659c: lea    rdi,[rsp+0x10]
    0x25f65a1: mov    rsi,r15
    0x25f65a4: call   1f09090 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks> const&)@plt>
    0x25f65a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f65ae: test   rdi,rdi
    0x25f65b1: je     25f65d6
    0x25f65b3: mov    rsi,r14
    0x25f65b6: call   1ef1010 <GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f65bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f65c0: mov    QWORD PTR [rbx],rax
    0x25f65c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f65c8: mov    QWORD PTR [rbx+0x8],rax
    0x25f65cc: xorps  xmm0,xmm0
    0x25f65cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f65d4: jmp    25f65dc
    0x25f65d6: xorps  xmm0,xmm0
    0x25f65d9: movups XMMWORD PTR [rbx],xmm0
    0x25f65dc: lea    rdi,[rsp+0x10]
    0x25f65e1: call   1ecd3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::~shared_ptr()@plt>
    0x25f65e6: lea    rdi,[rsp+0x8]
    0x25f65eb: call   1e0b010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::~Allocator()@plt>
    0x25f65f0: mov    rax,rbx
    0x25f65f3: add    rsp,0x20
    0x25f65f7: pop    rbx
    0x25f65f8: pop    r14
    0x25f65fa: pop    r15
    0x25f65fc: ret
    0x25f65fd: mov    rbx,rax
    0x25f6600: lea    rdi,[rsp+0x10]
    0x25f6605: call   1ecd3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::~shared_ptr()@plt>
    0x25f660a: jmp    25f660f
    0x25f660c: mov    rbx,rax
    0x25f660f: lea    rdi,[rsp+0x8]
    0x25f6614: call   1e0b010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::~Allocator()@plt>
    0x25f6619: mov    rdi,rbx
    0x25f661c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f6580";
}
// XP2 pending 0x25f6630
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyGreatWorks>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f6630: xor    eax,eax
    0x25f6632: cmp    QWORD PTR [rsi],0x0
    0x25f6636: sete   al
    0x25f6639: lea    eax,[rax+rax*4]
    0x25f663c: ret
    */
    throw "TODO: reconstruct 0x25f6630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>
// XP2 pending 0x25f69a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::EffectFactory() {
    /* XP2 assembly
    0x25f69a0: push   r14
    0x25f69a2: push   rbx
    0x25f69a3: push   rax
    0x25f69a4: mov    rbx,rdi
    0x25f69a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f69ac: mov    rax,QWORD PTR [rip+0x1529add]        # 3b20490 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>+0x80418>
    0x25f69b3: add    rax,0x10
    0x25f69b7: mov    QWORD PTR [rbx],rax
    0x25f69ba: lea    rdi,[rip+0x8ac285]        # 2ea2c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd516>
    0x25f69c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f69c6: mov    DWORD PTR [rbx+0x8],eax
    0x25f69c9: add    rsp,0x8
    0x25f69cd: pop    rbx
    0x25f69ce: pop    r14
    0x25f69d0: ret
    0x25f69d1: mov    r14,rax
    0x25f69d4: mov    rdi,rbx
    0x25f69d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f69dc: mov    rdi,r14
    0x25f69df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f69a0";
}
// XP2 pending 0x25f6ac0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::~EffectFactory() {
    /* XP2 assembly
    0x25f6ac0: push   rbx
    0x25f6ac1: mov    rbx,rdi
    0x25f6ac4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f6ac9: mov    rdi,rbx
    0x25f6acc: pop    rbx
    0x25f6acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f6ac0";
}
// XP2 pending 0x25f6ae0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::GetTypeId() const {
    /* XP2 assembly
    0x25f6ae0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f6ae3: ret
    */
    throw "TODO: reconstruct 0x25f6ae0";
}
// XP2 pending 0x25f6af0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::GetTypeName() const {
    /* XP2 assembly
    0x25f6af0: lea    rax,[rip+0x8ac14f]        # 2ea2c46 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd516>
    0x25f6af7: ret
    */
    throw "TODO: reconstruct 0x25f6af0";
}
// XP2 pending 0x25f6b00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f6b00: ret
    */
    throw "TODO: reconstruct 0x25f6b00";
}
// XP2 pending 0x25f6b10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f6b10: mov    al,0x1
    0x25f6b12: ret
    */
    throw "TODO: reconstruct 0x25f6b10";
}
// XP2 pending 0x25f6b20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f6b20: push   r15
    0x25f6b22: push   r14
    0x25f6b24: push   rbx
    0x25f6b25: sub    rsp,0x20
    0x25f6b29: mov    r14,rdx
    0x25f6b2c: mov    rbx,rdi
    0x25f6b2f: lea    r15,[rsp+0x8]
    0x25f6b34: mov    rdi,r15
    0x25f6b37: call   1f91ac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::Allocator()@plt>
    0x25f6b3c: lea    rdi,[rsp+0x10]
    0x25f6b41: mov    rsi,r15
    0x25f6b44: call   1f994e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders> const&)@plt>
    0x25f6b49: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f6b4e: test   rdi,rdi
    0x25f6b51: je     25f6b76
    0x25f6b53: mov    rsi,r14
    0x25f6b56: call   1ea8060 <GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f6b5b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f6b60: mov    QWORD PTR [rbx],rax
    0x25f6b63: mov    rax,QWORD PTR [rsp+0x18]
    0x25f6b68: mov    QWORD PTR [rbx+0x8],rax
    0x25f6b6c: xorps  xmm0,xmm0
    0x25f6b6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f6b74: jmp    25f6b7c
    0x25f6b76: xorps  xmm0,xmm0
    0x25f6b79: movups XMMWORD PTR [rbx],xmm0
    0x25f6b7c: lea    rdi,[rsp+0x10]
    0x25f6b81: call   1ed7c50 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::~shared_ptr()@plt>
    0x25f6b86: lea    rdi,[rsp+0x8]
    0x25f6b8b: call   1ec6d10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::~Allocator()@plt>
    0x25f6b90: mov    rax,rbx
    0x25f6b93: add    rsp,0x20
    0x25f6b97: pop    rbx
    0x25f6b98: pop    r14
    0x25f6b9a: pop    r15
    0x25f6b9c: ret
    0x25f6b9d: mov    rbx,rax
    0x25f6ba0: lea    rdi,[rsp+0x10]
    0x25f6ba5: call   1ed7c50 <std::__1::shared_ptr<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::~shared_ptr()@plt>
    0x25f6baa: jmp    25f6baf
    0x25f6bac: mov    rbx,rax
    0x25f6baf: lea    rdi,[rsp+0x8]
    0x25f6bb4: call   1ec6d10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::~Allocator()@plt>
    0x25f6bb9: mov    rdi,rbx
    0x25f6bbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f6b20";
}
// XP2 pending 0x25f6bd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIdentityPerTurnFromNearbyWonders>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f6bd0: xor    eax,eax
    0x25f6bd2: cmp    QWORD PTR [rsi],0x0
    0x25f6bd6: sete   al
    0x25f6bd9: lea    eax,[rax+rax*4]
    0x25f6bdc: ret
    */
    throw "TODO: reconstruct 0x25f6bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>
// XP2 pending 0x25f6f40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::EffectFactory() {
    /* XP2 assembly
    0x25f6f40: push   r14
    0x25f6f42: push   rbx
    0x25f6f43: push   rax
    0x25f6f44: mov    rbx,rdi
    0x25f6f47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f6f4c: mov    rax,QWORD PTR [rip+0x151583d]        # 3b0c790 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>+0x6c658>
    0x25f6f53: add    rax,0x10
    0x25f6f57: mov    QWORD PTR [rbx],rax
    0x25f6f5a: lea    rdi,[rip+0x8abd19]        # 2ea2c7a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd54a>
    0x25f6f61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f6f66: mov    DWORD PTR [rbx+0x8],eax
    0x25f6f69: add    rsp,0x8
    0x25f6f6d: pop    rbx
    0x25f6f6e: pop    r14
    0x25f6f70: ret
    0x25f6f71: mov    r14,rax
    0x25f6f74: mov    rdi,rbx
    0x25f6f77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f6f7c: mov    rdi,r14
    0x25f6f7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f6f40";
}
// XP2 pending 0x25f7060
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::~EffectFactory() {
    /* XP2 assembly
    0x25f7060: push   rbx
    0x25f7061: mov    rbx,rdi
    0x25f7064: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f7069: mov    rdi,rbx
    0x25f706c: pop    rbx
    0x25f706d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f7060";
}
// XP2 pending 0x25f7080
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::GetTypeId() const {
    /* XP2 assembly
    0x25f7080: mov    eax,DWORD PTR [rdi+0x8]
    0x25f7083: ret
    */
    throw "TODO: reconstruct 0x25f7080";
}
// XP2 pending 0x25f7090
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::GetTypeName() const {
    /* XP2 assembly
    0x25f7090: lea    rax,[rip+0x8abbe3]        # 2ea2c7a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd54a>
    0x25f7097: ret
    */
    throw "TODO: reconstruct 0x25f7090";
}
// XP2 pending 0x25f70a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f70a0: ret
    */
    throw "TODO: reconstruct 0x25f70a0";
}
// XP2 pending 0x25f70b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f70b0: mov    al,0x1
    0x25f70b2: ret
    */
    throw "TODO: reconstruct 0x25f70b0";
}
// XP2 pending 0x25f70c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f70c0: push   r15
    0x25f70c2: push   r14
    0x25f70c4: push   rbx
    0x25f70c5: sub    rsp,0x20
    0x25f70c9: mov    r14,rdx
    0x25f70cc: mov    rbx,rdi
    0x25f70cf: lea    r15,[rsp+0x8]
    0x25f70d4: mov    rdi,r15
    0x25f70d7: call   1f37f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIgnoreIdentityPressure>::Allocator()@plt>
    0x25f70dc: lea    rdi,[rsp+0x10]
    0x25f70e1: mov    rsi,r15
    0x25f70e4: call   1e28ff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIgnoreIdentityPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustIgnoreIdentityPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIgnoreIdentityPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIgnoreIdentityPressure> const&)@plt>
    0x25f70e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f70ee: test   rdi,rdi
    0x25f70f1: je     25f7116
    0x25f70f3: mov    rsi,r14
    0x25f70f6: call   1eec160 <GameEffects::Effects::AdjustIgnoreIdentityPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f70fb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f7100: mov    QWORD PTR [rbx],rax
    0x25f7103: mov    rax,QWORD PTR [rsp+0x18]
    0x25f7108: mov    QWORD PTR [rbx+0x8],rax
    0x25f710c: xorps  xmm0,xmm0
    0x25f710f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f7114: jmp    25f711c
    0x25f7116: xorps  xmm0,xmm0
    0x25f7119: movups XMMWORD PTR [rbx],xmm0
    0x25f711c: lea    rdi,[rsp+0x10]
    0x25f7121: call   1e5ccc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIgnoreIdentityPressure>::~shared_ptr()@plt>
    0x25f7126: lea    rdi,[rsp+0x8]
    0x25f712b: call   1e02db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIgnoreIdentityPressure>::~Allocator()@plt>
    0x25f7130: mov    rax,rbx
    0x25f7133: add    rsp,0x20
    0x25f7137: pop    rbx
    0x25f7138: pop    r14
    0x25f713a: pop    r15
    0x25f713c: ret
    0x25f713d: mov    rbx,rax
    0x25f7140: lea    rdi,[rsp+0x10]
    0x25f7145: call   1e5ccc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustIgnoreIdentityPressure>::~shared_ptr()@plt>
    0x25f714a: jmp    25f714f
    0x25f714c: mov    rbx,rax
    0x25f714f: lea    rdi,[rsp+0x8]
    0x25f7154: call   1e02db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustIgnoreIdentityPressure>::~Allocator()@plt>
    0x25f7159: mov    rdi,rbx
    0x25f715c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f70c0";
}
// XP2 pending 0x25f7170
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f7170: xor    eax,eax
    0x25f7172: cmp    QWORD PTR [rsi],0x0
    0x25f7176: sete   al
    0x25f7179: lea    eax,[rax+rax*4]
    0x25f717c: ret
    */
    throw "TODO: reconstruct 0x25f7170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>
// XP2 pending 0x25835e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::EffectFactory() {
    /* XP2 assembly
    0x25835e0: push   r14
    0x25835e2: push   rbx
    0x25835e3: push   rax
    0x25835e4: mov    rbx,rdi
    0x25835e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25835ec: mov    rax,QWORD PTR [rip+0x158c8bd]        # 3b0feb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>+0x7c508>
    0x25835f3: add    rax,0x10
    0x25835f7: mov    QWORD PTR [rbx],rax
    0x25835fa: lea    rdi,[rip+0x88f106]        # 2e12707 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc57>
    0x2583601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2583606: mov    DWORD PTR [rbx+0x8],eax
    0x2583609: add    rsp,0x8
    0x258360d: pop    rbx
    0x258360e: pop    r14
    0x2583610: ret
    0x2583611: mov    r14,rax
    0x2583614: mov    rdi,rbx
    0x2583617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258361c: mov    rdi,r14
    0x258361f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25835e0";
}
// XP2 pending 0x2583700
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::~EffectFactory() {
    /* XP2 assembly
    0x2583700: push   rbx
    0x2583701: mov    rbx,rdi
    0x2583704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2583709: mov    rdi,rbx
    0x258370c: pop    rbx
    0x258370d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2583700";
}
// XP2 pending 0x2583720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::GetTypeId() const {
    /* XP2 assembly
    0x2583720: mov    eax,DWORD PTR [rdi+0x8]
    0x2583723: ret
    */
    throw "TODO: reconstruct 0x2583720";
}
// XP2 pending 0x2583730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::GetTypeName() const {
    /* XP2 assembly
    0x2583730: lea    rax,[rip+0x88efd0]        # 2e12707 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc57>
    0x2583737: ret
    */
    throw "TODO: reconstruct 0x2583730";
}
// XP2 pending 0x2583740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2583740: ret
    */
    throw "TODO: reconstruct 0x2583740";
}
// XP2 pending 0x2583750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2583750: mov    al,0x1
    0x2583752: ret
    */
    throw "TODO: reconstruct 0x2583750";
}
// XP2 pending 0x2583760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2583760: push   r15
    0x2583762: push   r14
    0x2583764: push   rbx
    0x2583765: sub    rsp,0x20
    0x2583769: mov    r14,rdx
    0x258376c: mov    rbx,rdi
    0x258376f: lea    r15,[rsp+0x8]
    0x2583774: mov    rdi,r15
    0x2583777: call   1f0bf60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementAmenity>::Allocator()@plt>
    0x258377c: lea    rdi,[rsp+0x10]
    0x2583781: mov    rsi,r15
    0x2583784: call   1ea4330 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementAmenity> std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementAmenity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementAmenity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementAmenity> const&)@plt>
    0x2583789: mov    rdi,QWORD PTR [rsp+0x10]
    0x258378e: test   rdi,rdi
    0x2583791: je     25837b6
    0x2583793: mov    rsi,r14
    0x2583796: call   1f38ff0 <GameEffects::Effects::AdjustImprovementAmenity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258379b: mov    rax,QWORD PTR [rsp+0x10]
    0x25837a0: mov    QWORD PTR [rbx],rax
    0x25837a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25837a8: mov    QWORD PTR [rbx+0x8],rax
    0x25837ac: xorps  xmm0,xmm0
    0x25837af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25837b4: jmp    25837bc
    0x25837b6: xorps  xmm0,xmm0
    0x25837b9: movups XMMWORD PTR [rbx],xmm0
    0x25837bc: lea    rdi,[rsp+0x10]
    0x25837c1: call   1e784c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementAmenity>::~shared_ptr()@plt>
    0x25837c6: lea    rdi,[rsp+0x8]
    0x25837cb: call   1eb16a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementAmenity>::~Allocator()@plt>
    0x25837d0: mov    rax,rbx
    0x25837d3: add    rsp,0x20
    0x25837d7: pop    rbx
    0x25837d8: pop    r14
    0x25837da: pop    r15
    0x25837dc: ret
    0x25837dd: mov    rbx,rax
    0x25837e0: lea    rdi,[rsp+0x10]
    0x25837e5: call   1e784c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementAmenity>::~shared_ptr()@plt>
    0x25837ea: jmp    25837ef
    0x25837ec: mov    rbx,rax
    0x25837ef: lea    rdi,[rsp+0x8]
    0x25837f4: call   1eb16a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementAmenity>::~Allocator()@plt>
    0x25837f9: mov    rdi,rbx
    0x25837fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2583760";
}
// XP2 pending 0x2583810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementAmenity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2583810: xor    eax,eax
    0x2583812: cmp    QWORD PTR [rsi],0x0
    0x2583816: sete   al
    0x2583819: lea    eax,[rax+rax*4]
    0x258381c: ret
    */
    throw "TODO: reconstruct 0x2583810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>
// XP2 pending 0x248fc30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::EffectFactory() {
    /* XP2 assembly
    0x248fc30: push   r14
    0x248fc32: push   rbx
    0x248fc33: push   rax
    0x248fc34: mov    rbx,rdi
    0x248fc37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248fc3c: mov    rax,QWORD PTR [rip+0x168a345]        # 3b19f88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>+0xa12a0>
    0x248fc43: add    rax,0x10
    0x248fc47: mov    QWORD PTR [rbx],rax
    0x248fc4a: lea    rdi,[rip+0xa0815e]        # 2e97daf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x267f>
    0x248fc51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x248fc56: mov    DWORD PTR [rbx+0x8],eax
    0x248fc59: add    rsp,0x8
    0x248fc5d: pop    rbx
    0x248fc5e: pop    r14
    0x248fc60: ret
    0x248fc61: mov    r14,rax
    0x248fc64: mov    rdi,rbx
    0x248fc67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248fc6c: mov    rdi,r14
    0x248fc6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248fc30";
}
// XP2 pending 0x248fd50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::~EffectFactory() {
    /* XP2 assembly
    0x248fd50: push   rbx
    0x248fd51: mov    rbx,rdi
    0x248fd54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248fd59: mov    rdi,rbx
    0x248fd5c: pop    rbx
    0x248fd5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x248fd50";
}
// XP2 pending 0x248fd70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::GetTypeId() const {
    /* XP2 assembly
    0x248fd70: mov    eax,DWORD PTR [rdi+0x8]
    0x248fd73: ret
    */
    throw "TODO: reconstruct 0x248fd70";
}
// XP2 pending 0x248fd80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::GetTypeName() const {
    /* XP2 assembly
    0x248fd80: lea    rax,[rip+0xa08028]        # 2e97daf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x267f>
    0x248fd87: ret
    */
    throw "TODO: reconstruct 0x248fd80";
}
// XP2 pending 0x248fd90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x248fd90: ret
    */
    throw "TODO: reconstruct 0x248fd90";
}
// XP2 pending 0x248fda0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::GetSupportsRemove() const {
    /* XP2 assembly
    0x248fda0: mov    al,0x1
    0x248fda2: ret
    */
    throw "TODO: reconstruct 0x248fda0";
}
// XP2 pending 0x248fdb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x248fdb0: push   r15
    0x248fdb2: push   r14
    0x248fdb4: push   rbx
    0x248fdb5: sub    rsp,0x20
    0x248fdb9: mov    r14,rdx
    0x248fdbc: mov    rbx,rdi
    0x248fdbf: lea    r15,[rsp+0x8]
    0x248fdc4: mov    rdi,r15
    0x248fdc7: call   1e1f340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementGoodyHut>::Allocator()@plt>
    0x248fdcc: lea    rdi,[rsp+0x10]
    0x248fdd1: mov    rsi,r15
    0x248fdd4: call   1fa8b80 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementGoodyHut> std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementGoodyHut>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementGoodyHut>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementGoodyHut> const&)@plt>
    0x248fdd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x248fdde: test   rdi,rdi
    0x248fde1: je     248fe06
    0x248fde3: mov    rsi,r14
    0x248fde6: call   1e66eb0 <GameEffects::Effects::AdjustImprovementGoodyHut::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248fdeb: mov    rax,QWORD PTR [rsp+0x10]
    0x248fdf0: mov    QWORD PTR [rbx],rax
    0x248fdf3: mov    rax,QWORD PTR [rsp+0x18]
    0x248fdf8: mov    QWORD PTR [rbx+0x8],rax
    0x248fdfc: xorps  xmm0,xmm0
    0x248fdff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x248fe04: jmp    248fe0c
    0x248fe06: xorps  xmm0,xmm0
    0x248fe09: movups XMMWORD PTR [rbx],xmm0
    0x248fe0c: lea    rdi,[rsp+0x10]
    0x248fe11: call   1eea370 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementGoodyHut>::~shared_ptr()@plt>
    0x248fe16: lea    rdi,[rsp+0x8]
    0x248fe1b: call   1f6a010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementGoodyHut>::~Allocator()@plt>
    0x248fe20: mov    rax,rbx
    0x248fe23: add    rsp,0x20
    0x248fe27: pop    rbx
    0x248fe28: pop    r14
    0x248fe2a: pop    r15
    0x248fe2c: ret
    0x248fe2d: mov    rbx,rax
    0x248fe30: lea    rdi,[rsp+0x10]
    0x248fe35: call   1eea370 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementGoodyHut>::~shared_ptr()@plt>
    0x248fe3a: jmp    248fe3f
    0x248fe3c: mov    rbx,rax
    0x248fe3f: lea    rdi,[rsp+0x8]
    0x248fe44: call   1f6a010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementGoodyHut>::~Allocator()@plt>
    0x248fe49: mov    rdi,rbx
    0x248fe4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x248fdb0";
}
// XP2 pending 0x248fe60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x248fe60: xor    eax,eax
    0x248fe62: cmp    QWORD PTR [rsi],0x0
    0x248fe66: sete   al
    0x248fe69: lea    eax,[rax+rax*4]
    0x248fe6c: ret
    */
    throw "TODO: reconstruct 0x248fe60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>
// XP2 pending 0x2490190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::EffectFactory() {
    /* XP2 assembly
    0x2490190: push   r14
    0x2490192: push   rbx
    0x2490193: push   rax
    0x2490194: mov    rbx,rdi
    0x2490197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249019c: mov    rax,QWORD PTR [rip+0x167635d]        # 3b06500 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>+0x8d758>
    0x24901a3: add    rax,0x10
    0x24901a7: mov    QWORD PTR [rbx],rax
    0x24901aa: lea    rdi,[rip+0x98259b]        # 2e1274c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc9c>
    0x24901b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24901b6: mov    DWORD PTR [rbx+0x8],eax
    0x24901b9: add    rsp,0x8
    0x24901bd: pop    rbx
    0x24901be: pop    r14
    0x24901c0: ret
    0x24901c1: mov    r14,rax
    0x24901c4: mov    rdi,rbx
    0x24901c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24901cc: mov    rdi,r14
    0x24901cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2490190";
}
// XP2 pending 0x24902b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::~EffectFactory() {
    /* XP2 assembly
    0x24902b0: push   rbx
    0x24902b1: mov    rbx,rdi
    0x24902b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24902b9: mov    rdi,rbx
    0x24902bc: pop    rbx
    0x24902bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24902b0";
}
// XP2 pending 0x24902d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::GetTypeId() const {
    /* XP2 assembly
    0x24902d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24902d3: ret
    */
    throw "TODO: reconstruct 0x24902d0";
}
// XP2 pending 0x24902e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::GetTypeName() const {
    /* XP2 assembly
    0x24902e0: lea    rax,[rip+0x982465]        # 2e1274c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc9c>
    0x24902e7: ret
    */
    throw "TODO: reconstruct 0x24902e0";
}
// XP2 pending 0x24902f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24902f0: ret
    */
    throw "TODO: reconstruct 0x24902f0";
}
// XP2 pending 0x2490300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2490300: mov    al,0x1
    0x2490302: ret
    */
    throw "TODO: reconstruct 0x2490300";
}
// XP2 pending 0x2490310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2490310: push   r15
    0x2490312: push   r14
    0x2490314: push   rbx
    0x2490315: sub    rsp,0x20
    0x2490319: mov    r14,rdx
    0x249031c: mov    rbx,rdi
    0x249031f: lea    r15,[rsp+0x8]
    0x2490324: mov    rdi,r15
    0x2490327: call   1e7f640 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementHousing>::Allocator()@plt>
    0x249032c: lea    rdi,[rsp+0x10]
    0x2490331: mov    rsi,r15
    0x2490334: call   1e821f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementHousing> const&)@plt>
    0x2490339: mov    rdi,QWORD PTR [rsp+0x10]
    0x249033e: test   rdi,rdi
    0x2490341: je     2490366
    0x2490343: mov    rsi,r14
    0x2490346: call   1f88890 <GameEffects::Effects::AdjustImprovementHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249034b: mov    rax,QWORD PTR [rsp+0x10]
    0x2490350: mov    QWORD PTR [rbx],rax
    0x2490353: mov    rax,QWORD PTR [rsp+0x18]
    0x2490358: mov    QWORD PTR [rbx+0x8],rax
    0x249035c: xorps  xmm0,xmm0
    0x249035f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2490364: jmp    249036c
    0x2490366: xorps  xmm0,xmm0
    0x2490369: movups XMMWORD PTR [rbx],xmm0
    0x249036c: lea    rdi,[rsp+0x10]
    0x2490371: call   1e35d70 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementHousing>::~shared_ptr()@plt>
    0x2490376: lea    rdi,[rsp+0x8]
    0x249037b: call   1f8de10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementHousing>::~Allocator()@plt>
    0x2490380: mov    rax,rbx
    0x2490383: add    rsp,0x20
    0x2490387: pop    rbx
    0x2490388: pop    r14
    0x249038a: pop    r15
    0x249038c: ret
    0x249038d: mov    rbx,rax
    0x2490390: lea    rdi,[rsp+0x10]
    0x2490395: call   1e35d70 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementHousing>::~shared_ptr()@plt>
    0x249039a: jmp    249039f
    0x249039c: mov    rbx,rax
    0x249039f: lea    rdi,[rsp+0x8]
    0x24903a4: call   1f8de10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementHousing>::~Allocator()@plt>
    0x24903a9: mov    rdi,rbx
    0x24903ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2490310";
}
// XP2 pending 0x24903c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24903c0: xor    eax,eax
    0x24903c2: cmp    QWORD PTR [rsi],0x0
    0x24903c6: sete   al
    0x24903c9: lea    eax,[rax+rax*4]
    0x24903cc: ret
    */
    throw "TODO: reconstruct 0x24903c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>
// XP2 pending 0x24906f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::EffectFactory() {
    /* XP2 assembly
    0x24906f0: push   r14
    0x24906f2: push   rbx
    0x24906f3: push   rax
    0x24906f4: mov    rbx,rdi
    0x24906f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24906fc: mov    rax,QWORD PTR [rip+0x167841d]        # 3b08b20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>+0x8fcb8>
    0x2490703: add    rax,0x10
    0x2490707: mov    QWORD PTR [rbx],rax
    0x249070a: lea    rdi,[rip+0x982018]        # 2e12729 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc79>
    0x2490711: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2490716: mov    DWORD PTR [rbx+0x8],eax
    0x2490719: add    rsp,0x8
    0x249071d: pop    rbx
    0x249071e: pop    r14
    0x2490720: ret
    0x2490721: mov    r14,rax
    0x2490724: mov    rdi,rbx
    0x2490727: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249072c: mov    rdi,r14
    0x249072f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24906f0";
}
// XP2 pending 0x2490810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::~EffectFactory() {
    /* XP2 assembly
    0x2490810: push   rbx
    0x2490811: mov    rbx,rdi
    0x2490814: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2490819: mov    rdi,rbx
    0x249081c: pop    rbx
    0x249081d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2490810";
}
// XP2 pending 0x2490830
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::GetTypeId() const {
    /* XP2 assembly
    0x2490830: mov    eax,DWORD PTR [rdi+0x8]
    0x2490833: ret
    */
    throw "TODO: reconstruct 0x2490830";
}
// XP2 pending 0x2490840
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::GetTypeName() const {
    /* XP2 assembly
    0x2490840: lea    rax,[rip+0x981ee2]        # 2e12729 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc79>
    0x2490847: ret
    */
    throw "TODO: reconstruct 0x2490840";
}
// XP2 pending 0x2490850
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2490850: ret
    */
    throw "TODO: reconstruct 0x2490850";
}
// XP2 pending 0x2490860
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2490860: mov    al,0x1
    0x2490862: ret
    */
    throw "TODO: reconstruct 0x2490860";
}
// XP2 pending 0x2490870
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2490870: push   r15
    0x2490872: push   r14
    0x2490874: push   rbx
    0x2490875: sub    rsp,0x20
    0x2490879: mov    r14,rdx
    0x249087c: mov    rbx,rdi
    0x249087f: lea    r15,[rsp+0x8]
    0x2490884: mov    rdi,r15
    0x2490887: call   1f79f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementProperty>::Allocator()@plt>
    0x249088c: lea    rdi,[rsp+0x10]
    0x2490891: mov    rsi,r15
    0x2490894: call   1eca0c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementProperty> const&)@plt>
    0x2490899: mov    rdi,QWORD PTR [rsp+0x10]
    0x249089e: test   rdi,rdi
    0x24908a1: je     24908c6
    0x24908a3: mov    rsi,r14
    0x24908a6: call   1e61520 <GameEffects::Effects::AdjustImprovementProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24908ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24908b0: mov    QWORD PTR [rbx],rax
    0x24908b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24908b8: mov    QWORD PTR [rbx+0x8],rax
    0x24908bc: xorps  xmm0,xmm0
    0x24908bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24908c4: jmp    24908cc
    0x24908c6: xorps  xmm0,xmm0
    0x24908c9: movups XMMWORD PTR [rbx],xmm0
    0x24908cc: lea    rdi,[rsp+0x10]
    0x24908d1: call   1e87dc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementProperty>::~shared_ptr()@plt>
    0x24908d6: lea    rdi,[rsp+0x8]
    0x24908db: call   1efbdd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementProperty>::~Allocator()@plt>
    0x24908e0: mov    rax,rbx
    0x24908e3: add    rsp,0x20
    0x24908e7: pop    rbx
    0x24908e8: pop    r14
    0x24908ea: pop    r15
    0x24908ec: ret
    0x24908ed: mov    rbx,rax
    0x24908f0: lea    rdi,[rsp+0x10]
    0x24908f5: call   1e87dc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementProperty>::~shared_ptr()@plt>
    0x24908fa: jmp    24908ff
    0x24908fc: mov    rbx,rax
    0x24908ff: lea    rdi,[rsp+0x8]
    0x2490904: call   1efbdd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementProperty>::~Allocator()@plt>
    0x2490909: mov    rdi,rbx
    0x249090c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2490870";
}
// XP2 pending 0x2490920
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2490920: xor    eax,eax
    0x2490922: cmp    QWORD PTR [rsi],0x0
    0x2490926: sete   al
    0x2490929: lea    eax,[rax+rax*4]
    0x249092c: ret
    */
    throw "TODO: reconstruct 0x2490920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>
// XP2 pending 0x25f74a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::EffectFactory() {
    /* XP2 assembly
    0x25f74a0: push   r14
    0x25f74a2: push   rbx
    0x25f74a3: push   rax
    0x25f74a4: mov    rbx,rdi
    0x25f74a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f74ac: mov    rax,QWORD PTR [rip+0x152333d]        # 3b1a7f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>+0x7a5f8>
    0x25f74b3: add    rax,0x10
    0x25f74b7: mov    QWORD PTR [rbx],rax
    0x25f74ba: lea    rdi,[rip+0x8ab7e0]        # 2ea2ca1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd571>
    0x25f74c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f74c6: mov    DWORD PTR [rbx+0x8],eax
    0x25f74c9: add    rsp,0x8
    0x25f74cd: pop    rbx
    0x25f74ce: pop    r14
    0x25f74d0: ret
    0x25f74d1: mov    r14,rax
    0x25f74d4: mov    rdi,rbx
    0x25f74d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f74dc: mov    rdi,r14
    0x25f74df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f74a0";
}
// XP2 pending 0x25f75c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::~EffectFactory() {
    /* XP2 assembly
    0x25f75c0: push   rbx
    0x25f75c1: mov    rbx,rdi
    0x25f75c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f75c9: mov    rdi,rbx
    0x25f75cc: pop    rbx
    0x25f75cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f75c0";
}
// XP2 pending 0x25f75e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::GetTypeId() const {
    /* XP2 assembly
    0x25f75e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f75e3: ret
    */
    throw "TODO: reconstruct 0x25f75e0";
}
// XP2 pending 0x25f75f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::GetTypeName() const {
    /* XP2 assembly
    0x25f75f0: lea    rax,[rip+0x8ab6aa]        # 2ea2ca1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd571>
    0x25f75f7: ret
    */
    throw "TODO: reconstruct 0x25f75f0";
}
// XP2 pending 0x25f7600
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f7600: ret
    */
    throw "TODO: reconstruct 0x25f7600";
}
// XP2 pending 0x25f7610
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f7610: mov    al,0x1
    0x25f7612: ret
    */
    throw "TODO: reconstruct 0x25f7610";
}
// XP2 pending 0x25f7620
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f7620: push   r15
    0x25f7622: push   r14
    0x25f7624: push   rbx
    0x25f7625: sub    rsp,0x20
    0x25f7629: mov    r14,rdx
    0x25f762c: mov    rbx,rdi
    0x25f762f: lea    r15,[rsp+0x8]
    0x25f7634: mov    rdi,r15
    0x25f7637: call   1e606a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementValidTerrain>::Allocator()@plt>
    0x25f763c: lea    rdi,[rsp+0x10]
    0x25f7641: mov    rsi,r15
    0x25f7644: call   1e88750 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementValidTerrain> std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementValidTerrain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementValidTerrain>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementValidTerrain> const&)@plt>
    0x25f7649: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f764e: test   rdi,rdi
    0x25f7651: je     25f7676
    0x25f7653: mov    rsi,r14
    0x25f7656: call   1f626d0 <GameEffects::Effects::AdjustImprovementValidTerrain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f765b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f7660: mov    QWORD PTR [rbx],rax
    0x25f7663: mov    rax,QWORD PTR [rsp+0x18]
    0x25f7668: mov    QWORD PTR [rbx+0x8],rax
    0x25f766c: xorps  xmm0,xmm0
    0x25f766f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f7674: jmp    25f767c
    0x25f7676: xorps  xmm0,xmm0
    0x25f7679: movups XMMWORD PTR [rbx],xmm0
    0x25f767c: lea    rdi,[rsp+0x10]
    0x25f7681: call   1ef6590 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementValidTerrain>::~shared_ptr()@plt>
    0x25f7686: lea    rdi,[rsp+0x8]
    0x25f768b: call   1fa9e60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementValidTerrain>::~Allocator()@plt>
    0x25f7690: mov    rax,rbx
    0x25f7693: add    rsp,0x20
    0x25f7697: pop    rbx
    0x25f7698: pop    r14
    0x25f769a: pop    r15
    0x25f769c: ret
    0x25f769d: mov    rbx,rax
    0x25f76a0: lea    rdi,[rsp+0x10]
    0x25f76a5: call   1ef6590 <std::__1::shared_ptr<GameEffects::Effects::AdjustImprovementValidTerrain>::~shared_ptr()@plt>
    0x25f76aa: jmp    25f76af
    0x25f76ac: mov    rbx,rax
    0x25f76af: lea    rdi,[rsp+0x8]
    0x25f76b4: call   1fa9e60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustImprovementValidTerrain>::~Allocator()@plt>
    0x25f76b9: mov    rdi,rbx
    0x25f76bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f7620";
}
// XP2 pending 0x25f76d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f76d0: xor    eax,eax
    0x25f76d2: cmp    QWORD PTR [rsi],0x0
    0x25f76d6: sete   al
    0x25f76d9: lea    eax,[rax+rax*4]
    0x25f76dc: ret
    */
    throw "TODO: reconstruct 0x25f76d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>
// XP2 pending 0x2490c50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::EffectFactory() {
    /* XP2 assembly
    0x2490c50: push   r14
    0x2490c52: push   rbx
    0x2490c53: push   rax
    0x2490c54: mov    rbx,rdi
    0x2490c57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2490c5c: mov    rax,QWORD PTR [rip+0x168b175]        # 3b1bdd8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>+0xa2eb0>
    0x2490c63: add    rax,0x10
    0x2490c67: mov    QWORD PTR [rbx],rax
    0x2490c6a: lea    rdi,[rip+0x981afd]        # 2e1276e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xcbe>
    0x2490c71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2490c76: mov    DWORD PTR [rbx+0x8],eax
    0x2490c79: add    rsp,0x8
    0x2490c7d: pop    rbx
    0x2490c7e: pop    r14
    0x2490c80: ret
    0x2490c81: mov    r14,rax
    0x2490c84: mov    rdi,rbx
    0x2490c87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2490c8c: mov    rdi,r14
    0x2490c8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2490c50";
}
// XP2 pending 0x2490d70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::~EffectFactory() {
    /* XP2 assembly
    0x2490d70: push   rbx
    0x2490d71: mov    rbx,rdi
    0x2490d74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2490d79: mov    rdi,rbx
    0x2490d7c: pop    rbx
    0x2490d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2490d70";
}
// XP2 pending 0x2490d90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::GetTypeId() const {
    /* XP2 assembly
    0x2490d90: mov    eax,DWORD PTR [rdi+0x8]
    0x2490d93: ret
    */
    throw "TODO: reconstruct 0x2490d90";
}
// XP2 pending 0x2490da0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::GetTypeName() const {
    /* XP2 assembly
    0x2490da0: lea    rax,[rip+0x9819c7]        # 2e1276e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xcbe>
    0x2490da7: ret
    */
    throw "TODO: reconstruct 0x2490da0";
}
// XP2 pending 0x2490db0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2490db0: ret
    */
    throw "TODO: reconstruct 0x2490db0";
}
// XP2 pending 0x2490dc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2490dc0: mov    al,0x1
    0x2490dc2: ret
    */
    throw "TODO: reconstruct 0x2490dc0";
}
// XP2 pending 0x2490dd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2490dd0: push   r15
    0x2490dd2: push   r14
    0x2490dd4: push   rbx
    0x2490dd5: sub    rsp,0x20
    0x2490dd9: mov    r14,rdx
    0x2490ddc: mov    rbx,rdi
    0x2490ddf: lea    r15,[rsp+0x8]
    0x2490de4: mov    rdi,r15
    0x2490de7: call   1eeb580 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInfluencePointsPerTurn>::Allocator()@plt>
    0x2490dec: lea    rdi,[rsp+0x10]
    0x2490df1: mov    rsi,r15
    0x2490df4: call   1e719e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustInfluencePointsPerTurn> std::__1::shared_ptr<GameEffects::Effects::AdjustInfluencePointsPerTurn>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInfluencePointsPerTurn>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInfluencePointsPerTurn> const&)@plt>
    0x2490df9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2490dfe: test   rdi,rdi
    0x2490e01: je     2490e26
    0x2490e03: mov    rsi,r14
    0x2490e06: call   1e9ea60 <GameEffects::Effects::AdjustInfluencePointsPerTurn::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2490e0b: mov    rax,QWORD PTR [rsp+0x10]
    0x2490e10: mov    QWORD PTR [rbx],rax
    0x2490e13: mov    rax,QWORD PTR [rsp+0x18]
    0x2490e18: mov    QWORD PTR [rbx+0x8],rax
    0x2490e1c: xorps  xmm0,xmm0
    0x2490e1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2490e24: jmp    2490e2c
    0x2490e26: xorps  xmm0,xmm0
    0x2490e29: movups XMMWORD PTR [rbx],xmm0
    0x2490e2c: lea    rdi,[rsp+0x10]
    0x2490e31: call   1e85e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustInfluencePointsPerTurn>::~shared_ptr()@plt>
    0x2490e36: lea    rdi,[rsp+0x8]
    0x2490e3b: call   1ed5f00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInfluencePointsPerTurn>::~Allocator()@plt>
    0x2490e40: mov    rax,rbx
    0x2490e43: add    rsp,0x20
    0x2490e47: pop    rbx
    0x2490e48: pop    r14
    0x2490e4a: pop    r15
    0x2490e4c: ret
    0x2490e4d: mov    rbx,rax
    0x2490e50: lea    rdi,[rsp+0x10]
    0x2490e55: call   1e85e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustInfluencePointsPerTurn>::~shared_ptr()@plt>
    0x2490e5a: jmp    2490e5f
    0x2490e5c: mov    rbx,rax
    0x2490e5f: lea    rdi,[rsp+0x8]
    0x2490e64: call   1ed5f00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInfluencePointsPerTurn>::~Allocator()@plt>
    0x2490e69: mov    rdi,rbx
    0x2490e6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2490dd0";
}
// XP2 pending 0x2490e80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInfluencePointsPerTurn>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2490e80: xor    eax,eax
    0x2490e82: cmp    QWORD PTR [rsi],0x0
    0x2490e86: sete   al
    0x2490e89: lea    eax,[rax+rax*4]
    0x2490e8c: ret
    */
    throw "TODO: reconstruct 0x2490e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>
// XP2 pending 0x2583b40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::EffectFactory() {
    /* XP2 assembly
    0x2583b40: push   r14
    0x2583b42: push   rbx
    0x2583b43: push   rax
    0x2583b44: mov    rbx,rdi
    0x2583b47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2583b4c: mov    rax,QWORD PTR [rip+0x1583aed]        # 3b07640 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>+0x73bd8>
    0x2583b53: add    rax,0x10
    0x2583b57: mov    QWORD PTR [rbx],rax
    0x2583b5a: lea    rdi,[rip+0x91a84c]        # 2e9e3ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c7d>
    0x2583b61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2583b66: mov    DWORD PTR [rbx+0x8],eax
    0x2583b69: add    rsp,0x8
    0x2583b6d: pop    rbx
    0x2583b6e: pop    r14
    0x2583b70: ret
    0x2583b71: mov    r14,rax
    0x2583b74: mov    rdi,rbx
    0x2583b77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2583b7c: mov    rdi,r14
    0x2583b7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2583b40";
}
// XP2 pending 0x2583c60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::~EffectFactory() {
    /* XP2 assembly
    0x2583c60: push   rbx
    0x2583c61: mov    rbx,rdi
    0x2583c64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2583c69: mov    rdi,rbx
    0x2583c6c: pop    rbx
    0x2583c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2583c60";
}
// XP2 pending 0x2583c80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::GetTypeId() const {
    /* XP2 assembly
    0x2583c80: mov    eax,DWORD PTR [rdi+0x8]
    0x2583c83: ret
    */
    throw "TODO: reconstruct 0x2583c80";
}
// XP2 pending 0x2583c90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::GetTypeName() const {
    /* XP2 assembly
    0x2583c90: lea    rax,[rip+0x91a716]        # 2e9e3ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c7d>
    0x2583c97: ret
    */
    throw "TODO: reconstruct 0x2583c90";
}
// XP2 pending 0x2583ca0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2583ca0: ret
    */
    throw "TODO: reconstruct 0x2583ca0";
}
// XP2 pending 0x2583cb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2583cb0: mov    al,0x1
    0x2583cb2: ret
    */
    throw "TODO: reconstruct 0x2583cb0";
}
// XP2 pending 0x2583cc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2583cc0: push   r15
    0x2583cc2: push   r14
    0x2583cc4: push   rbx
    0x2583cc5: sub    rsp,0x20
    0x2583cc9: mov    r14,rdx
    0x2583ccc: mov    rbx,rdi
    0x2583ccf: lea    r15,[rsp+0x8]
    0x2583cd4: mov    rdi,r15
    0x2583cd7: call   1f4b0c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInquisitionStartCharges>::Allocator()@plt>
    0x2583cdc: lea    rdi,[rsp+0x10]
    0x2583ce1: mov    rsi,r15
    0x2583ce4: call   1fab1c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustInquisitionStartCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustInquisitionStartCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInquisitionStartCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInquisitionStartCharges> const&)@plt>
    0x2583ce9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2583cee: test   rdi,rdi
    0x2583cf1: je     2583d16
    0x2583cf3: mov    rsi,r14
    0x2583cf6: call   1efe780 <GameEffects::Effects::AdjustInquisitionStartCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2583cfb: mov    rax,QWORD PTR [rsp+0x10]
    0x2583d00: mov    QWORD PTR [rbx],rax
    0x2583d03: mov    rax,QWORD PTR [rsp+0x18]
    0x2583d08: mov    QWORD PTR [rbx+0x8],rax
    0x2583d0c: xorps  xmm0,xmm0
    0x2583d0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2583d14: jmp    2583d1c
    0x2583d16: xorps  xmm0,xmm0
    0x2583d19: movups XMMWORD PTR [rbx],xmm0
    0x2583d1c: lea    rdi,[rsp+0x10]
    0x2583d21: call   1f87bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustInquisitionStartCharges>::~shared_ptr()@plt>
    0x2583d26: lea    rdi,[rsp+0x8]
    0x2583d2b: call   1e2ff10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInquisitionStartCharges>::~Allocator()@plt>
    0x2583d30: mov    rax,rbx
    0x2583d33: add    rsp,0x20
    0x2583d37: pop    rbx
    0x2583d38: pop    r14
    0x2583d3a: pop    r15
    0x2583d3c: ret
    0x2583d3d: mov    rbx,rax
    0x2583d40: lea    rdi,[rsp+0x10]
    0x2583d45: call   1f87bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustInquisitionStartCharges>::~shared_ptr()@plt>
    0x2583d4a: jmp    2583d4f
    0x2583d4c: mov    rbx,rax
    0x2583d4f: lea    rdi,[rsp+0x8]
    0x2583d54: call   1e2ff10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustInquisitionStartCharges>::~Allocator()@plt>
    0x2583d59: mov    rdi,rbx
    0x2583d5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2583cc0";
}
// XP2 pending 0x2583d70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2583d70: xor    eax,eax
    0x2583d72: cmp    QWORD PTR [rsi],0x0
    0x2583d76: sete   al
    0x2583d79: lea    eax,[rax+rax*4]
    0x2583d7c: ret
    */
    throw "TODO: reconstruct 0x2583d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>
// XP2 pending 0x25f7a00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::EffectFactory() {
    /* XP2 assembly
    0x25f7a00: push   r14
    0x25f7a02: push   rbx
    0x25f7a03: push   rax
    0x25f7a04: mov    rbx,rdi
    0x25f7a07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f7a0c: mov    rax,QWORD PTR [rip+0x1511a65]        # 3b09478 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>+0x691c0>
    0x25f7a13: add    rax,0x10
    0x25f7a17: mov    QWORD PTR [rbx],rax
    0x25f7a1a: lea    rdi,[rip+0x8ab2a8]        # 2ea2cc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd599>
    0x25f7a21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f7a26: mov    DWORD PTR [rbx+0x8],eax
    0x25f7a29: add    rsp,0x8
    0x25f7a2d: pop    rbx
    0x25f7a2e: pop    r14
    0x25f7a30: ret
    0x25f7a31: mov    r14,rax
    0x25f7a34: mov    rdi,rbx
    0x25f7a37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f7a3c: mov    rdi,r14
    0x25f7a3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f7a00";
}
// XP2 pending 0x25f7b20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25f7b20: push   rbx
    0x25f7b21: mov    rbx,rdi
    0x25f7b24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f7b29: mov    rdi,rbx
    0x25f7b2c: pop    rbx
    0x25f7b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f7b20";
}
// XP2 pending 0x25f7b40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25f7b40: mov    eax,DWORD PTR [rdi+0x8]
    0x25f7b43: ret
    */
    throw "TODO: reconstruct 0x25f7b40";
}
// XP2 pending 0x25f7b50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25f7b50: lea    rax,[rip+0x8ab172]        # 2ea2cc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd599>
    0x25f7b57: ret
    */
    throw "TODO: reconstruct 0x25f7b50";
}
// XP2 pending 0x25f7b60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f7b60: ret
    */
    throw "TODO: reconstruct 0x25f7b60";
}
// XP2 pending 0x25f7b70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f7b70: mov    al,0x1
    0x25f7b72: ret
    */
    throw "TODO: reconstruct 0x25f7b70";
}
// XP2 pending 0x25f7b80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f7b80: push   r15
    0x25f7b82: push   r14
    0x25f7b84: push   rbx
    0x25f7b85: sub    rsp,0x20
    0x25f7b89: mov    r14,rdx
    0x25f7b8c: mov    rbx,rdi
    0x25f7b8f: lea    r15,[rsp+0x8]
    0x25f7b94: mov    rdi,r15
    0x25f7b97: call   1f976d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::Allocator()@plt>
    0x25f7b9c: lea    rdi,[rsp+0x10]
    0x25f7ba1: mov    rsi,r15
    0x25f7ba4: call   1e81e00 <std::__1::shared_ptr<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier> const&)@plt>
    0x25f7ba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f7bae: test   rdi,rdi
    0x25f7bb1: je     25f7bd6
    0x25f7bb3: mov    rsi,r14
    0x25f7bb6: call   1f1f080 <GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f7bbb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f7bc0: mov    QWORD PTR [rbx],rax
    0x25f7bc3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f7bc8: mov    QWORD PTR [rbx+0x8],rax
    0x25f7bcc: xorps  xmm0,xmm0
    0x25f7bcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f7bd4: jmp    25f7bdc
    0x25f7bd6: xorps  xmm0,xmm0
    0x25f7bd9: movups XMMWORD PTR [rbx],xmm0
    0x25f7bdc: lea    rdi,[rsp+0x10]
    0x25f7be1: call   1efca50 <std::__1::shared_ptr<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::~shared_ptr()@plt>
    0x25f7be6: lea    rdi,[rsp+0x8]
    0x25f7beb: call   1f7c7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::~Allocator()@plt>
    0x25f7bf0: mov    rax,rbx
    0x25f7bf3: add    rsp,0x20
    0x25f7bf7: pop    rbx
    0x25f7bf8: pop    r14
    0x25f7bfa: pop    r15
    0x25f7bfc: ret
    0x25f7bfd: mov    rbx,rax
    0x25f7c00: lea    rdi,[rsp+0x10]
    0x25f7c05: call   1efca50 <std::__1::shared_ptr<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::~shared_ptr()@plt>
    0x25f7c0a: jmp    25f7c0f
    0x25f7c0c: mov    rbx,rax
    0x25f7c0f: lea    rdi,[rsp+0x8]
    0x25f7c14: call   1f7c7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::~Allocator()@plt>
    0x25f7c19: mov    rdi,rbx
    0x25f7c1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f7b80";
}
// XP2 pending 0x25f7c30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustLoyaltyFromGreatWorksCitizenModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f7c30: xor    eax,eax
    0x25f7c32: cmp    QWORD PTR [rsi],0x0
    0x25f7c36: sete   al
    0x25f7c39: lea    eax,[rax+rax*4]
    0x25f7c3c: ret
    */
    throw "TODO: reconstruct 0x25f7c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>
// XP2 pending 0x25f7f60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::EffectFactory() {
    /* XP2 assembly
    0x25f7f60: push   r14
    0x25f7f62: push   rbx
    0x25f7f63: push   rax
    0x25f7f64: mov    rbx,rdi
    0x25f7f67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f7f6c: mov    rax,QWORD PTR [rip+0x151ea3d]        # 3b169b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>+0x76638>
    0x25f7f73: add    rax,0x10
    0x25f7f77: mov    QWORD PTR [rbx],rax
    0x25f7f7a: lea    rdi,[rip+0x8aad78]        # 2ea2cf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5c9>
    0x25f7f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f7f86: mov    DWORD PTR [rbx+0x8],eax
    0x25f7f89: add    rsp,0x8
    0x25f7f8d: pop    rbx
    0x25f7f8e: pop    r14
    0x25f7f90: ret
    0x25f7f91: mov    r14,rax
    0x25f7f94: mov    rdi,rbx
    0x25f7f97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f7f9c: mov    rdi,r14
    0x25f7f9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f7f60";
}
// XP2 pending 0x25f8080
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::~EffectFactory() {
    /* XP2 assembly
    0x25f8080: push   rbx
    0x25f8081: mov    rbx,rdi
    0x25f8084: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f8089: mov    rdi,rbx
    0x25f808c: pop    rbx
    0x25f808d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f8080";
}
// XP2 pending 0x25f80a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::GetTypeId() const {
    /* XP2 assembly
    0x25f80a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f80a3: ret
    */
    throw "TODO: reconstruct 0x25f80a0";
}
// XP2 pending 0x25f80b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::GetTypeName() const {
    /* XP2 assembly
    0x25f80b0: lea    rax,[rip+0x8aac42]        # 2ea2cf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5c9>
    0x25f80b7: ret
    */
    throw "TODO: reconstruct 0x25f80b0";
}
// XP2 pending 0x25f80c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f80c0: ret
    */
    throw "TODO: reconstruct 0x25f80c0";
}
// XP2 pending 0x25f80d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f80d0: mov    al,0x1
    0x25f80d2: ret
    */
    throw "TODO: reconstruct 0x25f80d0";
}
// XP2 pending 0x25f80e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f80e0: push   r15
    0x25f80e2: push   r14
    0x25f80e4: push   rbx
    0x25f80e5: sub    rsp,0x20
    0x25f80e9: mov    r14,rdx
    0x25f80ec: mov    rbx,rdi
    0x25f80ef: lea    r15,[rsp+0x8]
    0x25f80f4: mov    rdi,r15
    0x25f80f7: call   1ec6880 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustModifiedFreePowerInCity>::Allocator()@plt>
    0x25f80fc: lea    rdi,[rsp+0x10]
    0x25f8101: mov    rsi,r15
    0x25f8104: call   1eb80d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustModifiedFreePowerInCity> std::__1::shared_ptr<GameEffects::Effects::AdjustModifiedFreePowerInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustModifiedFreePowerInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustModifiedFreePowerInCity> const&)@plt>
    0x25f8109: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f810e: test   rdi,rdi
    0x25f8111: je     25f8136
    0x25f8113: mov    rsi,r14
    0x25f8116: call   1f16640 <GameEffects::Effects::AdjustModifiedFreePowerInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f811b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f8120: mov    QWORD PTR [rbx],rax
    0x25f8123: mov    rax,QWORD PTR [rsp+0x18]
    0x25f8128: mov    QWORD PTR [rbx+0x8],rax
    0x25f812c: xorps  xmm0,xmm0
    0x25f812f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f8134: jmp    25f813c
    0x25f8136: xorps  xmm0,xmm0
    0x25f8139: movups XMMWORD PTR [rbx],xmm0
    0x25f813c: lea    rdi,[rsp+0x10]
    0x25f8141: call   1f2ba00 <std::__1::shared_ptr<GameEffects::Effects::AdjustModifiedFreePowerInCity>::~shared_ptr()@plt>
    0x25f8146: lea    rdi,[rsp+0x8]
    0x25f814b: call   1eef0a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustModifiedFreePowerInCity>::~Allocator()@plt>
    0x25f8150: mov    rax,rbx
    0x25f8153: add    rsp,0x20
    0x25f8157: pop    rbx
    0x25f8158: pop    r14
    0x25f815a: pop    r15
    0x25f815c: ret
    0x25f815d: mov    rbx,rax
    0x25f8160: lea    rdi,[rsp+0x10]
    0x25f8165: call   1f2ba00 <std::__1::shared_ptr<GameEffects::Effects::AdjustModifiedFreePowerInCity>::~shared_ptr()@plt>
    0x25f816a: jmp    25f816f
    0x25f816c: mov    rbx,rax
    0x25f816f: lea    rdi,[rsp+0x8]
    0x25f8174: call   1eef0a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustModifiedFreePowerInCity>::~Allocator()@plt>
    0x25f8179: mov    rdi,rbx
    0x25f817c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f80e0";
}
// XP2 pending 0x25f8190
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustModifiedFreePowerInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f8190: xor    eax,eax
    0x25f8192: cmp    QWORD PTR [rsi],0x0
    0x25f8196: sete   al
    0x25f8199: lea    eax,[rax+rax*4]
    0x25f819c: ret
    */
    throw "TODO: reconstruct 0x25f8190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>
// XP2 pending 0x25f84c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::EffectFactory() {
    /* XP2 assembly
    0x25f84c0: push   r14
    0x25f84c2: push   rbx
    0x25f84c3: push   rax
    0x25f84c4: mov    rbx,rdi
    0x25f84c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f84cc: mov    rax,QWORD PTR [rip+0x152961d]        # 3b21af0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>+0x816b8>
    0x25f84d3: add    rax,0x10
    0x25f84d7: mov    QWORD PTR [rbx],rax
    0x25f84da: lea    rdi,[rip+0x8aa842]        # 2ea2d23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5f3>
    0x25f84e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f84e6: mov    DWORD PTR [rbx+0x8],eax
    0x25f84e9: add    rsp,0x8
    0x25f84ed: pop    rbx
    0x25f84ee: pop    r14
    0x25f84f0: ret
    0x25f84f1: mov    r14,rax
    0x25f84f4: mov    rdi,rbx
    0x25f84f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f84fc: mov    rdi,r14
    0x25f84ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f84c0";
}
// XP2 pending 0x25f85e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::~EffectFactory() {
    /* XP2 assembly
    0x25f85e0: push   rbx
    0x25f85e1: mov    rbx,rdi
    0x25f85e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f85e9: mov    rdi,rbx
    0x25f85ec: pop    rbx
    0x25f85ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f85e0";
}
// XP2 pending 0x25f8600
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::GetTypeId() const {
    /* XP2 assembly
    0x25f8600: mov    eax,DWORD PTR [rdi+0x8]
    0x25f8603: ret
    */
    throw "TODO: reconstruct 0x25f8600";
}
// XP2 pending 0x25f8610
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::GetTypeName() const {
    /* XP2 assembly
    0x25f8610: lea    rax,[rip+0x8aa70c]        # 2ea2d23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5f3>
    0x25f8617: ret
    */
    throw "TODO: reconstruct 0x25f8610";
}
// XP2 pending 0x25f8620
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f8620: ret
    */
    throw "TODO: reconstruct 0x25f8620";
}
// XP2 pending 0x25f8630
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f8630: mov    al,0x1
    0x25f8632: ret
    */
    throw "TODO: reconstruct 0x25f8630";
}
// XP2 pending 0x25f8640
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f8640: push   r15
    0x25f8642: push   r14
    0x25f8644: push   rbx
    0x25f8645: sub    rsp,0x20
    0x25f8649: mov    r14,rdx
    0x25f864c: mov    rbx,rdi
    0x25f864f: lea    r15,[rsp+0x8]
    0x25f8654: mov    rdi,r15
    0x25f8657: call   1e696e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::Allocator()@plt>
    0x25f865c: lea    rdi,[rsp+0x10]
    0x25f8661: mov    rsi,r15
    0x25f8664: call   1efa410 <std::__1::shared_ptr<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> std::__1::shared_ptr<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount> const&)@plt>
    0x25f8669: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f866e: test   rdi,rdi
    0x25f8671: je     25f8696
    0x25f8673: mov    rsi,r14
    0x25f8676: call   1f13470 <GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f867b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f8680: mov    QWORD PTR [rbx],rax
    0x25f8683: mov    rax,QWORD PTR [rsp+0x18]
    0x25f8688: mov    QWORD PTR [rbx+0x8],rax
    0x25f868c: xorps  xmm0,xmm0
    0x25f868f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f8694: jmp    25f869c
    0x25f8696: xorps  xmm0,xmm0
    0x25f8699: movups XMMWORD PTR [rbx],xmm0
    0x25f869c: lea    rdi,[rsp+0x10]
    0x25f86a1: call   1e861b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::~shared_ptr()@plt>
    0x25f86a6: lea    rdi,[rsp+0x8]
    0x25f86ab: call   1ec03c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::~Allocator()@plt>
    0x25f86b0: mov    rax,rbx
    0x25f86b3: add    rsp,0x20
    0x25f86b7: pop    rbx
    0x25f86b8: pop    r14
    0x25f86ba: pop    r15
    0x25f86bc: ret
    0x25f86bd: mov    rbx,rax
    0x25f86c0: lea    rdi,[rsp+0x10]
    0x25f86c5: call   1e861b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::~shared_ptr()@plt>
    0x25f86ca: jmp    25f86cf
    0x25f86cc: mov    rbx,rax
    0x25f86cf: lea    rdi,[rsp+0x8]
    0x25f86d4: call   1ec03c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::~Allocator()@plt>
    0x25f86d9: mov    rdi,rbx
    0x25f86dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f8640";
}
// XP2 pending 0x25f86f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f86f0: xor    eax,eax
    0x25f86f2: cmp    QWORD PTR [rsi],0x0
    0x25f86f6: sete   al
    0x25f86f9: lea    eax,[rax+rax*4]
    0x25f86fc: ret
    */
    throw "TODO: reconstruct 0x25f86f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>
// XP2 pending 0x24911b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::EffectFactory() {
    /* XP2 assembly
    0x24911b0: push   r14
    0x24911b2: push   rbx
    0x24911b3: push   rax
    0x24911b4: mov    rbx,rdi
    0x24911b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24911bc: mov    rax,QWORD PTR [rip+0x1675f65]        # 3b07128 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>+0x8e140>
    0x24911c3: add    rax,0x10
    0x24911c7: mov    QWORD PTR [rbx],rax
    0x24911ca: lea    rdi,[rip+0xa06c1a]        # 2e97deb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26bb>
    0x24911d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24911d6: mov    DWORD PTR [rbx+0x8],eax
    0x24911d9: add    rsp,0x8
    0x24911dd: pop    rbx
    0x24911de: pop    r14
    0x24911e0: ret
    0x24911e1: mov    r14,rax
    0x24911e4: mov    rdi,rbx
    0x24911e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24911ec: mov    rdi,r14
    0x24911ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24911b0";
}
// XP2 pending 0x24912d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::~EffectFactory() {
    /* XP2 assembly
    0x24912d0: push   rbx
    0x24912d1: mov    rbx,rdi
    0x24912d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24912d9: mov    rdi,rbx
    0x24912dc: pop    rbx
    0x24912dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24912d0";
}
// XP2 pending 0x24912f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::GetTypeId() const {
    /* XP2 assembly
    0x24912f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24912f3: ret
    */
    throw "TODO: reconstruct 0x24912f0";
}
// XP2 pending 0x2491300
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::GetTypeName() const {
    /* XP2 assembly
    0x2491300: lea    rax,[rip+0xa06ae4]        # 2e97deb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26bb>
    0x2491307: ret
    */
    throw "TODO: reconstruct 0x2491300";
}
// XP2 pending 0x2491310
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2491310: ret
    */
    throw "TODO: reconstruct 0x2491310";
}
// XP2 pending 0x2491320
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2491320: mov    al,0x1
    0x2491322: ret
    */
    throw "TODO: reconstruct 0x2491320";
}
// XP2 pending 0x2491330
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2491330: push   r15
    0x2491332: push   r14
    0x2491334: push   rbx
    0x2491335: sub    rsp,0x20
    0x2491339: mov    r14,rdx
    0x249133c: mov    rbx,rdi
    0x249133f: lea    r15,[rsp+0x8]
    0x2491344: mov    rdi,r15
    0x2491347: call   1efe930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMultiplyTreasury>::Allocator()@plt>
    0x249134c: lea    rdi,[rsp+0x10]
    0x2491351: mov    rsi,r15
    0x2491354: call   1e72cc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustMultiplyTreasury> std::__1::shared_ptr<GameEffects::Effects::AdjustMultiplyTreasury>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMultiplyTreasury>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMultiplyTreasury> const&)@plt>
    0x2491359: mov    rdi,QWORD PTR [rsp+0x10]
    0x249135e: test   rdi,rdi
    0x2491361: je     2491386
    0x2491363: mov    rsi,r14
    0x2491366: call   1eadc90 <GameEffects::Effects::AdjustMultiplyTreasury::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249136b: mov    rax,QWORD PTR [rsp+0x10]
    0x2491370: mov    QWORD PTR [rbx],rax
    0x2491373: mov    rax,QWORD PTR [rsp+0x18]
    0x2491378: mov    QWORD PTR [rbx+0x8],rax
    0x249137c: xorps  xmm0,xmm0
    0x249137f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2491384: jmp    249138c
    0x2491386: xorps  xmm0,xmm0
    0x2491389: movups XMMWORD PTR [rbx],xmm0
    0x249138c: lea    rdi,[rsp+0x10]
    0x2491391: call   1eaf4a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustMultiplyTreasury>::~shared_ptr()@plt>
    0x2491396: lea    rdi,[rsp+0x8]
    0x249139b: call   1f01000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMultiplyTreasury>::~Allocator()@plt>
    0x24913a0: mov    rax,rbx
    0x24913a3: add    rsp,0x20
    0x24913a7: pop    rbx
    0x24913a8: pop    r14
    0x24913aa: pop    r15
    0x24913ac: ret
    0x24913ad: mov    rbx,rax
    0x24913b0: lea    rdi,[rsp+0x10]
    0x24913b5: call   1eaf4a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustMultiplyTreasury>::~shared_ptr()@plt>
    0x24913ba: jmp    24913bf
    0x24913bc: mov    rbx,rax
    0x24913bf: lea    rdi,[rsp+0x8]
    0x24913c4: call   1f01000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustMultiplyTreasury>::~Allocator()@plt>
    0x24913c9: mov    rdi,rbx
    0x24913cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2491330";
}
// XP2 pending 0x24913e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMultiplyTreasury>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24913e0: xor    eax,eax
    0x24913e2: cmp    QWORD PTR [rsi],0x0
    0x24913e6: sete   al
    0x24913e9: lea    eax,[rax+rax*4]
    0x24913ec: ret
    */
    throw "TODO: reconstruct 0x24913e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>
// XP2 pending 0x25f8a20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::EffectFactory() {
    /* XP2 assembly
    0x25f8a20: push   r14
    0x25f8a22: push   rbx
    0x25f8a23: push   rax
    0x25f8a24: mov    rbx,rdi
    0x25f8a27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f8a2c: mov    rax,QWORD PTR [rip+0x1528075]        # 3b20aa8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>+0x805b0>
    0x25f8a33: add    rax,0x10
    0x25f8a37: mov    QWORD PTR [rbx],rax
    0x25f8a3a: lea    rdi,[rip+0x8aa317]        # 2ea2d58 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd628>
    0x25f8a41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f8a46: mov    DWORD PTR [rbx+0x8],eax
    0x25f8a49: add    rsp,0x8
    0x25f8a4d: pop    rbx
    0x25f8a4e: pop    r14
    0x25f8a50: ret
    0x25f8a51: mov    r14,rax
    0x25f8a54: mov    rdi,rbx
    0x25f8a57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f8a5c: mov    rdi,r14
    0x25f8a5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f8a20";
}
// XP2 pending 0x25f8b40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::~EffectFactory() {
    /* XP2 assembly
    0x25f8b40: push   rbx
    0x25f8b41: mov    rbx,rdi
    0x25f8b44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f8b49: mov    rdi,rbx
    0x25f8b4c: pop    rbx
    0x25f8b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f8b40";
}
// XP2 pending 0x25f8b60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::GetTypeId() const {
    /* XP2 assembly
    0x25f8b60: mov    eax,DWORD PTR [rdi+0x8]
    0x25f8b63: ret
    */
    throw "TODO: reconstruct 0x25f8b60";
}
// XP2 pending 0x25f8b70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::GetTypeName() const {
    /* XP2 assembly
    0x25f8b70: lea    rax,[rip+0x8aa1e1]        # 2ea2d58 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd628>
    0x25f8b77: ret
    */
    throw "TODO: reconstruct 0x25f8b70";
}
// XP2 pending 0x25f8b80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f8b80: ret
    */
    throw "TODO: reconstruct 0x25f8b80";
}
// XP2 pending 0x25f8b90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f8b90: mov    al,0x1
    0x25f8b92: ret
    */
    throw "TODO: reconstruct 0x25f8b90";
}
// XP2 pending 0x25f8ba0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f8ba0: push   r15
    0x25f8ba2: push   r14
    0x25f8ba4: push   rbx
    0x25f8ba5: sub    rsp,0x20
    0x25f8ba9: mov    r14,rdx
    0x25f8bac: mov    rbx,rdi
    0x25f8baf: lea    r15,[rsp+0x8]
    0x25f8bb4: mov    rdi,r15
    0x25f8bb7: call   1f6a350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNaturalWonderAmenity>::Allocator()@plt>
    0x25f8bbc: lea    rdi,[rsp+0x10]
    0x25f8bc1: mov    rsi,r15
    0x25f8bc4: call   1eaaff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNaturalWonderAmenity> std::__1::shared_ptr<GameEffects::Effects::AdjustNaturalWonderAmenity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNaturalWonderAmenity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNaturalWonderAmenity> const&)@plt>
    0x25f8bc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f8bce: test   rdi,rdi
    0x25f8bd1: je     25f8bf6
    0x25f8bd3: mov    rsi,r14
    0x25f8bd6: call   1f23b80 <GameEffects::Effects::AdjustNaturalWonderAmenity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f8bdb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f8be0: mov    QWORD PTR [rbx],rax
    0x25f8be3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f8be8: mov    QWORD PTR [rbx+0x8],rax
    0x25f8bec: xorps  xmm0,xmm0
    0x25f8bef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f8bf4: jmp    25f8bfc
    0x25f8bf6: xorps  xmm0,xmm0
    0x25f8bf9: movups XMMWORD PTR [rbx],xmm0
    0x25f8bfc: lea    rdi,[rsp+0x10]
    0x25f8c01: call   1e1de70 <std::__1::shared_ptr<GameEffects::Effects::AdjustNaturalWonderAmenity>::~shared_ptr()@plt>
    0x25f8c06: lea    rdi,[rsp+0x8]
    0x25f8c0b: call   1f80120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNaturalWonderAmenity>::~Allocator()@plt>
    0x25f8c10: mov    rax,rbx
    0x25f8c13: add    rsp,0x20
    0x25f8c17: pop    rbx
    0x25f8c18: pop    r14
    0x25f8c1a: pop    r15
    0x25f8c1c: ret
    0x25f8c1d: mov    rbx,rax
    0x25f8c20: lea    rdi,[rsp+0x10]
    0x25f8c25: call   1e1de70 <std::__1::shared_ptr<GameEffects::Effects::AdjustNaturalWonderAmenity>::~shared_ptr()@plt>
    0x25f8c2a: jmp    25f8c2f
    0x25f8c2c: mov    rbx,rax
    0x25f8c2f: lea    rdi,[rsp+0x8]
    0x25f8c34: call   1f80120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNaturalWonderAmenity>::~Allocator()@plt>
    0x25f8c39: mov    rdi,rbx
    0x25f8c3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f8ba0";
}
// XP2 pending 0x25f8c50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNaturalWonderAmenity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f8c50: xor    eax,eax
    0x25f8c52: cmp    QWORD PTR [rsi],0x0
    0x25f8c56: sete   al
    0x25f8c59: lea    eax,[rax+rax*4]
    0x25f8c5c: ret
    */
    throw "TODO: reconstruct 0x25f8c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>
// XP2 pending 0x25840a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::EffectFactory() {
    /* XP2 assembly
    0x25840a0: push   r14
    0x25840a2: push   rbx
    0x25840a3: push   rax
    0x25840a4: mov    rbx,rdi
    0x25840a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25840ac: mov    rax,QWORD PTR [rip+0x1585f15]        # 3b09fc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>+0x764a0>
    0x25840b3: add    rax,0x10
    0x25840b7: mov    QWORD PTR [rbx],rax
    0x25840ba: lea    rdi,[rip+0x91a314]        # 2e9e3d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ca5>
    0x25840c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25840c6: mov    DWORD PTR [rbx+0x8],eax
    0x25840c9: add    rsp,0x8
    0x25840cd: pop    rbx
    0x25840ce: pop    r14
    0x25840d0: ret
    0x25840d1: mov    r14,rax
    0x25840d4: mov    rdi,rbx
    0x25840d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25840dc: mov    rdi,r14
    0x25840df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25840a0";
}
// XP2 pending 0x25841c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::~EffectFactory() {
    /* XP2 assembly
    0x25841c0: push   rbx
    0x25841c1: mov    rbx,rdi
    0x25841c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25841c9: mov    rdi,rbx
    0x25841cc: pop    rbx
    0x25841cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25841c0";
}
// XP2 pending 0x25841e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::GetTypeId() const {
    /* XP2 assembly
    0x25841e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25841e3: ret
    */
    throw "TODO: reconstruct 0x25841e0";
}
// XP2 pending 0x25841f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::GetTypeName() const {
    /* XP2 assembly
    0x25841f0: lea    rax,[rip+0x91a1de]        # 2e9e3d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ca5>
    0x25841f7: ret
    */
    throw "TODO: reconstruct 0x25841f0";
}
// XP2 pending 0x2584200
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2584200: ret
    */
    throw "TODO: reconstruct 0x2584200";
}
// XP2 pending 0x2584210
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2584210: mov    al,0x1
    0x2584212: ret
    */
    throw "TODO: reconstruct 0x2584210";
}
// XP2 pending 0x2584220
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2584220: push   r15
    0x2584222: push   r14
    0x2584224: push   rbx
    0x2584225: sub    rsp,0x20
    0x2584229: mov    r14,rdx
    0x258422c: mov    rbx,rdi
    0x258422f: lea    r15,[rsp+0x8]
    0x2584234: mov    rdi,r15
    0x2584237: call   1e6b330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNeutralizeIndefinitely>::Allocator()@plt>
    0x258423c: lea    rdi,[rsp+0x10]
    0x2584241: mov    rsi,r15
    0x2584244: call   1e7bfb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNeutralizeIndefinitely> std::__1::shared_ptr<GameEffects::Effects::AdjustNeutralizeIndefinitely>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNeutralizeIndefinitely>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNeutralizeIndefinitely> const&)@plt>
    0x2584249: mov    rdi,QWORD PTR [rsp+0x10]
    0x258424e: test   rdi,rdi
    0x2584251: je     2584276
    0x2584253: mov    rsi,r14
    0x2584256: call   1fb02e0 <GameEffects::Effects::AdjustNeutralizeIndefinitely::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258425b: mov    rax,QWORD PTR [rsp+0x10]
    0x2584260: mov    QWORD PTR [rbx],rax
    0x2584263: mov    rax,QWORD PTR [rsp+0x18]
    0x2584268: mov    QWORD PTR [rbx+0x8],rax
    0x258426c: xorps  xmm0,xmm0
    0x258426f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2584274: jmp    258427c
    0x2584276: xorps  xmm0,xmm0
    0x2584279: movups XMMWORD PTR [rbx],xmm0
    0x258427c: lea    rdi,[rsp+0x10]
    0x2584281: call   1f7e2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNeutralizeIndefinitely>::~shared_ptr()@plt>
    0x2584286: lea    rdi,[rsp+0x8]
    0x258428b: call   1fafa90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNeutralizeIndefinitely>::~Allocator()@plt>
    0x2584290: mov    rax,rbx
    0x2584293: add    rsp,0x20
    0x2584297: pop    rbx
    0x2584298: pop    r14
    0x258429a: pop    r15
    0x258429c: ret
    0x258429d: mov    rbx,rax
    0x25842a0: lea    rdi,[rsp+0x10]
    0x25842a5: call   1f7e2e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNeutralizeIndefinitely>::~shared_ptr()@plt>
    0x25842aa: jmp    25842af
    0x25842ac: mov    rbx,rax
    0x25842af: lea    rdi,[rsp+0x8]
    0x25842b4: call   1fafa90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNeutralizeIndefinitely>::~Allocator()@plt>
    0x25842b9: mov    rdi,rbx
    0x25842bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2584220";
}
// XP2 pending 0x25842d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNeutralizeIndefinitely>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25842d0: xor    eax,eax
    0x25842d2: cmp    QWORD PTR [rsi],0x0
    0x25842d6: sete   al
    0x25842d9: lea    eax,[rax+rax*4]
    0x25842dc: ret
    */
    throw "TODO: reconstruct 0x25842d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>
// XP2 pending 0x2491750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::EffectFactory() {
    /* XP2 assembly
    0x2491750: push   r14
    0x2491752: push   rbx
    0x2491753: push   rax
    0x2491754: mov    rbx,rdi
    0x2491757: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249175c: mov    rax,QWORD PTR [rip+0x16854cd]        # 3b16c30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>+0x9db88>
    0x2491763: add    rax,0x10
    0x2491767: mov    QWORD PTR [rbx],rax
    0x249176a: lea    rdi,[rip+0xa0669a]        # 2e97e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26db>
    0x2491771: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2491776: mov    DWORD PTR [rbx+0x8],eax
    0x2491779: add    rsp,0x8
    0x249177d: pop    rbx
    0x249177e: pop    r14
    0x2491780: ret
    0x2491781: mov    r14,rax
    0x2491784: mov    rdi,rbx
    0x2491787: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249178c: mov    rdi,r14
    0x249178f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2491750";
}
// XP2 pending 0x2491870
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::~EffectFactory() {
    /* XP2 assembly
    0x2491870: push   rbx
    0x2491871: mov    rbx,rdi
    0x2491874: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2491879: mov    rdi,rbx
    0x249187c: pop    rbx
    0x249187d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2491870";
}
// XP2 pending 0x2491890
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::GetTypeId() const {
    /* XP2 assembly
    0x2491890: mov    eax,DWORD PTR [rdi+0x8]
    0x2491893: ret
    */
    throw "TODO: reconstruct 0x2491890";
}
// XP2 pending 0x24918a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::GetTypeName() const {
    /* XP2 assembly
    0x24918a0: lea    rax,[rip+0xa06564]        # 2e97e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26db>
    0x24918a7: ret
    */
    throw "TODO: reconstruct 0x24918a0";
}
// XP2 pending 0x24918b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24918b0: ret
    */
    throw "TODO: reconstruct 0x24918b0";
}
// XP2 pending 0x24918c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24918c0: mov    al,0x1
    0x24918c2: ret
    */
    throw "TODO: reconstruct 0x24918c0";
}
// XP2 pending 0x24918d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24918d0: push   r15
    0x24918d2: push   r14
    0x24918d4: push   rbx
    0x24918d5: sub    rsp,0x20
    0x24918d9: mov    r14,rdx
    0x24918dc: mov    rbx,rdi
    0x24918df: lea    r15,[rsp+0x8]
    0x24918e4: mov    rdi,r15
    0x24918e7: call   1fabf70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoFreshWaterHousing>::Allocator()@plt>
    0x24918ec: lea    rdi,[rsp+0x10]
    0x24918f1: mov    rsi,r15
    0x24918f4: call   1e317f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoFreshWaterHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustNoFreshWaterHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoFreshWaterHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoFreshWaterHousing> const&)@plt>
    0x24918f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24918fe: test   rdi,rdi
    0x2491901: je     2491926
    0x2491903: mov    rsi,r14
    0x2491906: call   1e3be10 <GameEffects::Effects::AdjustNoFreshWaterHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249190b: mov    rax,QWORD PTR [rsp+0x10]
    0x2491910: mov    QWORD PTR [rbx],rax
    0x2491913: mov    rax,QWORD PTR [rsp+0x18]
    0x2491918: mov    QWORD PTR [rbx+0x8],rax
    0x249191c: xorps  xmm0,xmm0
    0x249191f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2491924: jmp    249192c
    0x2491926: xorps  xmm0,xmm0
    0x2491929: movups XMMWORD PTR [rbx],xmm0
    0x249192c: lea    rdi,[rsp+0x10]
    0x2491931: call   1e9d4e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoFreshWaterHousing>::~shared_ptr()@plt>
    0x2491936: lea    rdi,[rsp+0x8]
    0x249193b: call   1e0fde0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoFreshWaterHousing>::~Allocator()@plt>
    0x2491940: mov    rax,rbx
    0x2491943: add    rsp,0x20
    0x2491947: pop    rbx
    0x2491948: pop    r14
    0x249194a: pop    r15
    0x249194c: ret
    0x249194d: mov    rbx,rax
    0x2491950: lea    rdi,[rsp+0x10]
    0x2491955: call   1e9d4e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoFreshWaterHousing>::~shared_ptr()@plt>
    0x249195a: jmp    249195f
    0x249195c: mov    rbx,rax
    0x249195f: lea    rdi,[rsp+0x8]
    0x2491964: call   1e0fde0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoFreshWaterHousing>::~Allocator()@plt>
    0x2491969: mov    rdi,rbx
    0x249196c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24918d0";
}
// XP2 pending 0x2491980
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoFreshWaterHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2491980: xor    eax,eax
    0x2491982: cmp    QWORD PTR [rsi],0x0
    0x2491986: sete   al
    0x2491989: lea    eax,[rax+rax*4]
    0x249198c: ret
    */
    throw "TODO: reconstruct 0x2491980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>
// XP2 pending 0x25f8f80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::EffectFactory() {
    /* XP2 assembly
    0x25f8f80: push   r14
    0x25f8f82: push   rbx
    0x25f8f83: push   rax
    0x25f8f84: mov    rbx,rdi
    0x25f8f87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f8f8c: mov    rax,QWORD PTR [rip+0x1526bad]        # 3b1fb40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>+0x7f588>
    0x25f8f93: add    rax,0x10
    0x25f8f97: mov    QWORD PTR [rbx],rax
    0x25f8f9a: lea    rdi,[rip+0x8197f5]        # 2e12796 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xce6>
    0x25f8fa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f8fa6: mov    DWORD PTR [rbx+0x8],eax
    0x25f8fa9: add    rsp,0x8
    0x25f8fad: pop    rbx
    0x25f8fae: pop    r14
    0x25f8fb0: ret
    0x25f8fb1: mov    r14,rax
    0x25f8fb4: mov    rdi,rbx
    0x25f8fb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f8fbc: mov    rdi,r14
    0x25f8fbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f8f80";
}
// XP2 pending 0x25f90a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::~EffectFactory() {
    /* XP2 assembly
    0x25f90a0: push   rbx
    0x25f90a1: mov    rbx,rdi
    0x25f90a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f90a9: mov    rdi,rbx
    0x25f90ac: pop    rbx
    0x25f90ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f90a0";
}
// XP2 pending 0x25f90c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::GetTypeId() const {
    /* XP2 assembly
    0x25f90c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f90c3: ret
    */
    throw "TODO: reconstruct 0x25f90c0";
}
// XP2 pending 0x25f90d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::GetTypeName() const {
    /* XP2 assembly
    0x25f90d0: lea    rax,[rip+0x8196bf]        # 2e12796 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xce6>
    0x25f90d7: ret
    */
    throw "TODO: reconstruct 0x25f90d0";
}
// XP2 pending 0x25f90e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f90e0: ret
    */
    throw "TODO: reconstruct 0x25f90e0";
}
// XP2 pending 0x25f90f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f90f0: mov    al,0x1
    0x25f90f2: ret
    */
    throw "TODO: reconstruct 0x25f90f0";
}
// XP2 pending 0x25f9100
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f9100: push   r15
    0x25f9102: push   r14
    0x25f9104: push   rbx
    0x25f9105: sub    rsp,0x20
    0x25f9109: mov    r14,rdx
    0x25f910c: mov    rbx,rdi
    0x25f910f: lea    r15,[rsp+0x8]
    0x25f9114: mov    rdi,r15
    0x25f9117: call   1f47da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoGreatPersonPoints>::Allocator()@plt>
    0x25f911c: lea    rdi,[rsp+0x10]
    0x25f9121: mov    rsi,r15
    0x25f9124: call   1eeeb90 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoGreatPersonPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustNoGreatPersonPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoGreatPersonPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoGreatPersonPoints> const&)@plt>
    0x25f9129: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f912e: test   rdi,rdi
    0x25f9131: je     25f9156
    0x25f9133: mov    rsi,r14
    0x25f9136: call   1f00270 <GameEffects::Effects::AdjustNoGreatPersonPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f913b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f9140: mov    QWORD PTR [rbx],rax
    0x25f9143: mov    rax,QWORD PTR [rsp+0x18]
    0x25f9148: mov    QWORD PTR [rbx+0x8],rax
    0x25f914c: xorps  xmm0,xmm0
    0x25f914f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f9154: jmp    25f915c
    0x25f9156: xorps  xmm0,xmm0
    0x25f9159: movups XMMWORD PTR [rbx],xmm0
    0x25f915c: lea    rdi,[rsp+0x10]
    0x25f9161: call   1e3cb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoGreatPersonPoints>::~shared_ptr()@plt>
    0x25f9166: lea    rdi,[rsp+0x8]
    0x25f916b: call   1f5bc40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoGreatPersonPoints>::~Allocator()@plt>
    0x25f9170: mov    rax,rbx
    0x25f9173: add    rsp,0x20
    0x25f9177: pop    rbx
    0x25f9178: pop    r14
    0x25f917a: pop    r15
    0x25f917c: ret
    0x25f917d: mov    rbx,rax
    0x25f9180: lea    rdi,[rsp+0x10]
    0x25f9185: call   1e3cb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustNoGreatPersonPoints>::~shared_ptr()@plt>
    0x25f918a: jmp    25f918f
    0x25f918c: mov    rbx,rax
    0x25f918f: lea    rdi,[rsp+0x8]
    0x25f9194: call   1f5bc40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNoGreatPersonPoints>::~Allocator()@plt>
    0x25f9199: mov    rdi,rbx
    0x25f919c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f9100";
}
// XP2 pending 0x25f91b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNoGreatPersonPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f91b0: xor    eax,eax
    0x25f91b2: cmp    QWORD PTR [rsi],0x0
    0x25f91b6: sete   al
    0x25f91b9: lea    eax,[rax+rax*4]
    0x25f91bc: ret
    */
    throw "TODO: reconstruct 0x25f91b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>
// XP2 pending 0x2491cb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::EffectFactory() {
    /* XP2 assembly
    0x2491cb0: push   r14
    0x2491cb2: push   rbx
    0x2491cb3: push   rax
    0x2491cb4: mov    rbx,rdi
    0x2491cb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2491cbc: mov    rax,QWORD PTR [rip+0x167d935]        # 3b0f5f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>+0x96490>
    0x2491cc3: add    rax,0x10
    0x2491cc7: mov    QWORD PTR [rbx],rax
    0x2491cca: lea    rdi,[rip+0xa06169]        # 2e97e3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x270a>
    0x2491cd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2491cd6: mov    DWORD PTR [rbx+0x8],eax
    0x2491cd9: add    rsp,0x8
    0x2491cdd: pop    rbx
    0x2491cde: pop    r14
    0x2491ce0: ret
    0x2491ce1: mov    r14,rax
    0x2491ce4: mov    rdi,rbx
    0x2491ce7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2491cec: mov    rdi,r14
    0x2491cef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2491cb0";
}
// XP2 pending 0x2491dd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::~EffectFactory() {
    /* XP2 assembly
    0x2491dd0: push   rbx
    0x2491dd1: mov    rbx,rdi
    0x2491dd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2491dd9: mov    rdi,rbx
    0x2491ddc: pop    rbx
    0x2491ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2491dd0";
}
// XP2 pending 0x2491df0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::GetTypeId() const {
    /* XP2 assembly
    0x2491df0: mov    eax,DWORD PTR [rdi+0x8]
    0x2491df3: ret
    */
    throw "TODO: reconstruct 0x2491df0";
}
// XP2 pending 0x2491e00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::GetTypeName() const {
    /* XP2 assembly
    0x2491e00: lea    rax,[rip+0xa06033]        # 2e97e3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x270a>
    0x2491e07: ret
    */
    throw "TODO: reconstruct 0x2491e00";
}
// XP2 pending 0x2491e10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2491e10: ret
    */
    throw "TODO: reconstruct 0x2491e10";
}
// XP2 pending 0x2491e20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2491e20: mov    al,0x1
    0x2491e22: ret
    */
    throw "TODO: reconstruct 0x2491e20";
}
// XP2 pending 0x2491e30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2491e30: push   r15
    0x2491e32: push   r14
    0x2491e34: push   rbx
    0x2491e35: sub    rsp,0x20
    0x2491e39: mov    r14,rdx
    0x2491e3c: mov    rbx,rdi
    0x2491e3f: lea    r15,[rsp+0x8]
    0x2491e44: mov    rdi,r15
    0x2491e47: call   1ebfd50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumUnitsSupported>::Allocator()@plt>
    0x2491e4c: lea    rdi,[rsp+0x10]
    0x2491e51: mov    rsi,r15
    0x2491e54: call   1e3f710 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumUnitsSupported> std::__1::shared_ptr<GameEffects::Effects::AdjustNumUnitsSupported>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumUnitsSupported>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumUnitsSupported> const&)@plt>
    0x2491e59: mov    rdi,QWORD PTR [rsp+0x10]
    0x2491e5e: test   rdi,rdi
    0x2491e61: je     2491e86
    0x2491e63: mov    rsi,r14
    0x2491e66: call   1ebbfd0 <GameEffects::Effects::AdjustNumUnitsSupported::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2491e6b: mov    rax,QWORD PTR [rsp+0x10]
    0x2491e70: mov    QWORD PTR [rbx],rax
    0x2491e73: mov    rax,QWORD PTR [rsp+0x18]
    0x2491e78: mov    QWORD PTR [rbx+0x8],rax
    0x2491e7c: xorps  xmm0,xmm0
    0x2491e7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2491e84: jmp    2491e8c
    0x2491e86: xorps  xmm0,xmm0
    0x2491e89: movups XMMWORD PTR [rbx],xmm0
    0x2491e8c: lea    rdi,[rsp+0x10]
    0x2491e91: call   1ebbf40 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumUnitsSupported>::~shared_ptr()@plt>
    0x2491e96: lea    rdi,[rsp+0x8]
    0x2491e9b: call   1e9d1c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumUnitsSupported>::~Allocator()@plt>
    0x2491ea0: mov    rax,rbx
    0x2491ea3: add    rsp,0x20
    0x2491ea7: pop    rbx
    0x2491ea8: pop    r14
    0x2491eaa: pop    r15
    0x2491eac: ret
    0x2491ead: mov    rbx,rax
    0x2491eb0: lea    rdi,[rsp+0x10]
    0x2491eb5: call   1ebbf40 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumUnitsSupported>::~shared_ptr()@plt>
    0x2491eba: jmp    2491ebf
    0x2491ebc: mov    rbx,rax
    0x2491ebf: lea    rdi,[rsp+0x8]
    0x2491ec4: call   1e9d1c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumUnitsSupported>::~Allocator()@plt>
    0x2491ec9: mov    rdi,rbx
    0x2491ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2491e30";
}
// XP2 pending 0x2491ee0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumUnitsSupported>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2491ee0: xor    eax,eax
    0x2491ee2: cmp    QWORD PTR [rsi],0x0
    0x2491ee6: sete   al
    0x2491ee9: lea    eax,[rax+rax*4]
    0x2491eec: ret
    */
    throw "TODO: reconstruct 0x2491ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>
// XP2 pending 0x25f94e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x25f94e0: push   r14
    0x25f94e2: push   rbx
    0x25f94e3: push   rax
    0x25f94e4: mov    rbx,rdi
    0x25f94e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f94ec: mov    rax,QWORD PTR [rip+0x150f0ed]        # 3b085e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>+0x67f68>
    0x25f94f3: add    rax,0x10
    0x25f94f7: mov    QWORD PTR [rbx],rax
    0x25f94fa: lea    rdi,[rip+0x8a987c]        # 2ea2d7d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd64d>
    0x25f9501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f9506: mov    DWORD PTR [rbx+0x8],eax
    0x25f9509: add    rsp,0x8
    0x25f950d: pop    rbx
    0x25f950e: pop    r14
    0x25f9510: ret
    0x25f9511: mov    r14,rax
    0x25f9514: mov    rdi,rbx
    0x25f9517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f951c: mov    rdi,r14
    0x25f951f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f94e0";
}
// XP2 pending 0x25f9600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x25f9600: push   rbx
    0x25f9601: mov    rbx,rdi
    0x25f9604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f9609: mov    rdi,rbx
    0x25f960c: pop    rbx
    0x25f960d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f9600";
}
// XP2 pending 0x25f9620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x25f9620: mov    eax,DWORD PTR [rdi+0x8]
    0x25f9623: ret
    */
    throw "TODO: reconstruct 0x25f9620";
}
// XP2 pending 0x25f9630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x25f9630: lea    rax,[rip+0x8a9746]        # 2ea2d7d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd64d>
    0x25f9637: ret
    */
    throw "TODO: reconstruct 0x25f9630";
}
// XP2 pending 0x25f9640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f9640: ret
    */
    throw "TODO: reconstruct 0x25f9640";
}
// XP2 pending 0x25f9650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f9650: mov    al,0x1
    0x25f9652: ret
    */
    throw "TODO: reconstruct 0x25f9650";
}
// XP2 pending 0x25f9660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f9660: push   r15
    0x25f9662: push   r14
    0x25f9664: push   rbx
    0x25f9665: sub    rsp,0x20
    0x25f9669: mov    r14,rdx
    0x25f966c: mov    rbx,rdi
    0x25f966f: lea    r15,[rsp+0x8]
    0x25f9674: mov    rdi,r15
    0x25f9677: call   1e32560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::Allocator()@plt>
    0x25f967c: lea    rdi,[rsp+0x10]
    0x25f9681: mov    rsi,r15
    0x25f9684: call   1eb2aa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumberAlliesCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumberAlliesCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumberAlliesCombatBonus> const&)@plt>
    0x25f9689: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f968e: test   rdi,rdi
    0x25f9691: je     25f96b6
    0x25f9693: mov    rsi,r14
    0x25f9696: call   1ef4990 <GameEffects::Effects::AdjustNumberAlliesCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f969b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f96a0: mov    QWORD PTR [rbx],rax
    0x25f96a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f96a8: mov    QWORD PTR [rbx+0x8],rax
    0x25f96ac: xorps  xmm0,xmm0
    0x25f96af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f96b4: jmp    25f96bc
    0x25f96b6: xorps  xmm0,xmm0
    0x25f96b9: movups XMMWORD PTR [rbx],xmm0
    0x25f96bc: lea    rdi,[rsp+0x10]
    0x25f96c1: call   1f8e460 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::~shared_ptr()@plt>
    0x25f96c6: lea    rdi,[rsp+0x8]
    0x25f96cb: call   1e55a10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::~Allocator()@plt>
    0x25f96d0: mov    rax,rbx
    0x25f96d3: add    rsp,0x20
    0x25f96d7: pop    rbx
    0x25f96d8: pop    r14
    0x25f96da: pop    r15
    0x25f96dc: ret
    0x25f96dd: mov    rbx,rax
    0x25f96e0: lea    rdi,[rsp+0x10]
    0x25f96e5: call   1f8e460 <std::__1::shared_ptr<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::~shared_ptr()@plt>
    0x25f96ea: jmp    25f96ef
    0x25f96ec: mov    rbx,rax
    0x25f96ef: lea    rdi,[rsp+0x8]
    0x25f96f4: call   1e55a10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::~Allocator()@plt>
    0x25f96f9: mov    rdi,rbx
    0x25f96fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f9660";
}
// XP2 pending 0x25f9710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustNumberAlliesCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f9710: xor    eax,eax
    0x25f9712: cmp    QWORD PTR [rsi],0x0
    0x25f9716: sete   al
    0x25f9719: lea    eax,[rax+rax*4]
    0x25f971c: ret
    */
    throw "TODO: reconstruct 0x25f9710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>
// XP2 pending 0x25f9a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::EffectFactory() {
    /* XP2 assembly
    0x25f9a40: push   r14
    0x25f9a42: push   rbx
    0x25f9a43: push   rax
    0x25f9a44: mov    rbx,rdi
    0x25f9a47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f9a4c: mov    rax,QWORD PTR [rip+0x1517f35]        # 3b11988 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>+0x71250>
    0x25f9a53: add    rax,0x10
    0x25f9a57: mov    QWORD PTR [rbx],rax
    0x25f9a5a: lea    rdi,[rip+0x8a934a]        # 2ea2dab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd67b>
    0x25f9a61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f9a66: mov    DWORD PTR [rbx+0x8],eax
    0x25f9a69: add    rsp,0x8
    0x25f9a6d: pop    rbx
    0x25f9a6e: pop    r14
    0x25f9a70: ret
    0x25f9a71: mov    r14,rax
    0x25f9a74: mov    rdi,rbx
    0x25f9a77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f9a7c: mov    rdi,r14
    0x25f9a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f9a40";
}
// XP2 pending 0x25f9b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::~EffectFactory() {
    /* XP2 assembly
    0x25f9b60: push   rbx
    0x25f9b61: mov    rbx,rdi
    0x25f9b64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f9b69: mov    rdi,rbx
    0x25f9b6c: pop    rbx
    0x25f9b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f9b60";
}
// XP2 pending 0x25f9b80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::GetTypeId() const {
    /* XP2 assembly
    0x25f9b80: mov    eax,DWORD PTR [rdi+0x8]
    0x25f9b83: ret
    */
    throw "TODO: reconstruct 0x25f9b80";
}
// XP2 pending 0x25f9b90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::GetTypeName() const {
    /* XP2 assembly
    0x25f9b90: lea    rax,[rip+0x8a9214]        # 2ea2dab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd67b>
    0x25f9b97: ret
    */
    throw "TODO: reconstruct 0x25f9b90";
}
// XP2 pending 0x25f9ba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f9ba0: ret
    */
    throw "TODO: reconstruct 0x25f9ba0";
}
// XP2 pending 0x25f9bb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f9bb0: mov    al,0x1
    0x25f9bb2: ret
    */
    throw "TODO: reconstruct 0x25f9bb0";
}
// XP2 pending 0x25f9bc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f9bc0: push   r15
    0x25f9bc2: push   r14
    0x25f9bc4: push   rbx
    0x25f9bc5: sub    rsp,0x20
    0x25f9bc9: mov    r14,rdx
    0x25f9bcc: mov    rbx,rdi
    0x25f9bcf: lea    r15,[rsp+0x8]
    0x25f9bd4: mov    rdi,r15
    0x25f9bd7: call   1f80690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAddChopYield>::Allocator()@plt>
    0x25f9bdc: lea    rdi,[rsp+0x10]
    0x25f9be1: mov    rsi,r15
    0x25f9be4: call   1f2cf20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAddChopYield> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAddChopYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAddChopYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAddChopYield> const&)@plt>
    0x25f9be9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f9bee: test   rdi,rdi
    0x25f9bf1: je     25f9c16
    0x25f9bf3: mov    rsi,r14
    0x25f9bf6: call   1e023d0 <GameEffects::Effects::AdjustPlayerAddChopYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f9bfb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f9c00: mov    QWORD PTR [rbx],rax
    0x25f9c03: mov    rax,QWORD PTR [rsp+0x18]
    0x25f9c08: mov    QWORD PTR [rbx+0x8],rax
    0x25f9c0c: xorps  xmm0,xmm0
    0x25f9c0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f9c14: jmp    25f9c1c
    0x25f9c16: xorps  xmm0,xmm0
    0x25f9c19: movups XMMWORD PTR [rbx],xmm0
    0x25f9c1c: lea    rdi,[rsp+0x10]
    0x25f9c21: call   1e6ad30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAddChopYield>::~shared_ptr()@plt>
    0x25f9c26: lea    rdi,[rsp+0x8]
    0x25f9c2b: call   1eb6c50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAddChopYield>::~Allocator()@plt>
    0x25f9c30: mov    rax,rbx
    0x25f9c33: add    rsp,0x20
    0x25f9c37: pop    rbx
    0x25f9c38: pop    r14
    0x25f9c3a: pop    r15
    0x25f9c3c: ret
    0x25f9c3d: mov    rbx,rax
    0x25f9c40: lea    rdi,[rsp+0x10]
    0x25f9c45: call   1e6ad30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAddChopYield>::~shared_ptr()@plt>
    0x25f9c4a: jmp    25f9c4f
    0x25f9c4c: mov    rbx,rax
    0x25f9c4f: lea    rdi,[rsp+0x8]
    0x25f9c54: call   1eb6c50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAddChopYield>::~Allocator()@plt>
    0x25f9c59: mov    rdi,rbx
    0x25f9c5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f9bc0";
}
// XP2 pending 0x25f9c70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f9c70: xor    eax,eax
    0x25f9c72: cmp    QWORD PTR [rsi],0x0
    0x25f9c76: sete   al
    0x25f9c79: lea    eax,[rax+rax*4]
    0x25f9c7c: ret
    */
    throw "TODO: reconstruct 0x25f9c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>
// XP2 pending 0x2585620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::EffectFactory() {
    /* XP2 assembly
    0x2585620: push   r14
    0x2585622: push   rbx
    0x2585623: push   rax
    0x2585624: mov    rbx,rdi
    0x2585627: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258562c: mov    rax,QWORD PTR [rip+0x15993fd]        # 3b1ea30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>+0x8ac08>
    0x2585633: add    rax,0x10
    0x2585637: mov    QWORD PTR [rbx],rax
    0x258563a: lea    rdi,[rip+0x918e59]        # 2e9e49a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d6a>
    0x2585641: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2585646: mov    DWORD PTR [rbx+0x8],eax
    0x2585649: add    rsp,0x8
    0x258564d: pop    rbx
    0x258564e: pop    r14
    0x2585650: ret
    0x2585651: mov    r14,rax
    0x2585654: mov    rdi,rbx
    0x2585657: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258565c: mov    rdi,r14
    0x258565f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2585620";
}
// XP2 pending 0x2585740
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::~EffectFactory() {
    /* XP2 assembly
    0x2585740: push   rbx
    0x2585741: mov    rbx,rdi
    0x2585744: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2585749: mov    rdi,rbx
    0x258574c: pop    rbx
    0x258574d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2585740";
}
// XP2 pending 0x2585760
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::GetTypeId() const {
    /* XP2 assembly
    0x2585760: mov    eax,DWORD PTR [rdi+0x8]
    0x2585763: ret
    */
    throw "TODO: reconstruct 0x2585760";
}
// XP2 pending 0x2585770
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::GetTypeName() const {
    /* XP2 assembly
    0x2585770: lea    rax,[rip+0x918d23]        # 2e9e49a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d6a>
    0x2585777: ret
    */
    throw "TODO: reconstruct 0x2585770";
}
// XP2 pending 0x2585780
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2585780: ret
    */
    throw "TODO: reconstruct 0x2585780";
}
// XP2 pending 0x2585790
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2585790: mov    al,0x1
    0x2585792: ret
    */
    throw "TODO: reconstruct 0x2585790";
}
// XP2 pending 0x25857a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25857a0: push   r15
    0x25857a2: push   r14
    0x25857a4: push   rbx
    0x25857a5: sub    rsp,0x20
    0x25857a9: mov    r14,rdx
    0x25857ac: mov    rbx,rdi
    0x25857af: lea    r15,[rsp+0x8]
    0x25857b4: mov    rdi,r15
    0x25857b7: call   1ef2420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::Allocator()@plt>
    0x25857bc: lea    rdi,[rsp+0x10]
    0x25857c1: mov    rsi,r15
    0x25857c4: call   1e6c960 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis> const&)@plt>
    0x25857c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25857ce: test   rdi,rdi
    0x25857d1: je     25857f6
    0x25857d3: mov    rsi,r14
    0x25857d6: call   1f84e70 <GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25857db: mov    rax,QWORD PTR [rsp+0x10]
    0x25857e0: mov    QWORD PTR [rbx],rax
    0x25857e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25857e8: mov    QWORD PTR [rbx+0x8],rax
    0x25857ec: xorps  xmm0,xmm0
    0x25857ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25857f4: jmp    25857fc
    0x25857f6: xorps  xmm0,xmm0
    0x25857f9: movups XMMWORD PTR [rbx],xmm0
    0x25857fc: lea    rdi,[rsp+0x10]
    0x2585801: call   1f5fe30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::~shared_ptr()@plt>
    0x2585806: lea    rdi,[rsp+0x8]
    0x258580b: call   1e3fd70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::~Allocator()@plt>
    0x2585810: mov    rax,rbx
    0x2585813: add    rsp,0x20
    0x2585817: pop    rbx
    0x2585818: pop    r14
    0x258581a: pop    r15
    0x258581c: ret
    0x258581d: mov    rbx,rax
    0x2585820: lea    rdi,[rsp+0x10]
    0x2585825: call   1f5fe30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::~shared_ptr()@plt>
    0x258582a: jmp    258582f
    0x258582c: mov    rbx,rax
    0x258582f: lea    rdi,[rsp+0x8]
    0x2585834: call   1e3fd70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::~Allocator()@plt>
    0x2585839: mov    rdi,rbx
    0x258583c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25857a0";
}
// XP2 pending 0x2585850
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2585850: xor    eax,eax
    0x2585852: cmp    QWORD PTR [rsi],0x0
    0x2585856: sete   al
    0x2585859: lea    eax,[rax+rax*4]
    0x258585c: ret
    */
    throw "TODO: reconstruct 0x2585850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>
// XP2 pending 0x25f9fa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::EffectFactory() {
    /* XP2 assembly
    0x25f9fa0: push   r14
    0x25f9fa2: push   rbx
    0x25f9fa3: push   rax
    0x25f9fa4: mov    rbx,rdi
    0x25f9fa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f9fac: mov    rax,QWORD PTR [rip+0x15158ed]        # 3b0f8a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>+0x6f0a8>
    0x25f9fb3: add    rax,0x10
    0x25f9fb7: mov    QWORD PTR [rbx],rax
    0x25f9fba: lea    rdi,[rip+0x8a8e0e]        # 2ea2dcf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd69f>
    0x25f9fc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f9fc6: mov    DWORD PTR [rbx+0x8],eax
    0x25f9fc9: add    rsp,0x8
    0x25f9fcd: pop    rbx
    0x25f9fce: pop    r14
    0x25f9fd0: ret
    0x25f9fd1: mov    r14,rax
    0x25f9fd4: mov    rdi,rbx
    0x25f9fd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f9fdc: mov    rdi,r14
    0x25f9fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f9fa0";
}
// XP2 pending 0x25fa0c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::~EffectFactory() {
    /* XP2 assembly
    0x25fa0c0: push   rbx
    0x25fa0c1: mov    rbx,rdi
    0x25fa0c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fa0c9: mov    rdi,rbx
    0x25fa0cc: pop    rbx
    0x25fa0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fa0c0";
}
// XP2 pending 0x25fa0e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::GetTypeId() const {
    /* XP2 assembly
    0x25fa0e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fa0e3: ret
    */
    throw "TODO: reconstruct 0x25fa0e0";
}
// XP2 pending 0x25fa0f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::GetTypeName() const {
    /* XP2 assembly
    0x25fa0f0: lea    rax,[rip+0x8a8cd8]        # 2ea2dcf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd69f>
    0x25fa0f7: ret
    */
    throw "TODO: reconstruct 0x25fa0f0";
}
// XP2 pending 0x25fa100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fa100: ret
    */
    throw "TODO: reconstruct 0x25fa100";
}
// XP2 pending 0x25fa110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fa110: mov    al,0x1
    0x25fa112: ret
    */
    throw "TODO: reconstruct 0x25fa110";
}
// XP2 pending 0x25fa120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fa120: push   r15
    0x25fa122: push   r14
    0x25fa124: push   rbx
    0x25fa125: sub    rsp,0x20
    0x25fa129: mov    r14,rdx
    0x25fa12c: mov    rbx,rdi
    0x25fa12f: lea    r15,[rsp+0x8]
    0x25fa134: mov    rdi,r15
    0x25fa137: call   1f95740 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::Allocator()@plt>
    0x25fa13c: lea    rdi,[rsp+0x10]
    0x25fa141: mov    rsi,r15
    0x25fa144: call   1e733b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier> const&)@plt>
    0x25fa149: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fa14e: test   rdi,rdi
    0x25fa151: je     25fa176
    0x25fa153: mov    rsi,r14
    0x25fa156: call   1f748d0 <GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fa15b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fa160: mov    QWORD PTR [rbx],rax
    0x25fa163: mov    rax,QWORD PTR [rsp+0x18]
    0x25fa168: mov    QWORD PTR [rbx+0x8],rax
    0x25fa16c: xorps  xmm0,xmm0
    0x25fa16f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fa174: jmp    25fa17c
    0x25fa176: xorps  xmm0,xmm0
    0x25fa179: movups XMMWORD PTR [rbx],xmm0
    0x25fa17c: lea    rdi,[rsp+0x10]
    0x25fa181: call   1f4b4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::~shared_ptr()@plt>
    0x25fa186: lea    rdi,[rsp+0x8]
    0x25fa18b: call   1f49320 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::~Allocator()@plt>
    0x25fa190: mov    rax,rbx
    0x25fa193: add    rsp,0x20
    0x25fa197: pop    rbx
    0x25fa198: pop    r14
    0x25fa19a: pop    r15
    0x25fa19c: ret
    0x25fa19d: mov    rbx,rax
    0x25fa1a0: lea    rdi,[rsp+0x10]
    0x25fa1a5: call   1f4b4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::~shared_ptr()@plt>
    0x25fa1aa: jmp    25fa1af
    0x25fa1ac: mov    rbx,rax
    0x25fa1af: lea    rdi,[rsp+0x8]
    0x25fa1b4: call   1f49320 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::~Allocator()@plt>
    0x25fa1b9: mov    rdi,rbx
    0x25fa1bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fa120";
}
// XP2 pending 0x25fa1d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fa1d0: xor    eax,eax
    0x25fa1d2: cmp    QWORD PTR [rsi],0x0
    0x25fa1d6: sete   al
    0x25fa1d9: lea    eax,[rax+rax*4]
    0x25fa1dc: ret
    */
    throw "TODO: reconstruct 0x25fa1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>
// XP2 pending 0x2584600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::EffectFactory() {
    /* XP2 assembly
    0x2584600: push   r14
    0x2584602: push   rbx
    0x2584603: push   rax
    0x2584604: mov    rbx,rdi
    0x2584607: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258460c: mov    rax,QWORD PTR [rip+0x1591fc5]        # 3b165d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>+0x829f0>
    0x2584613: add    rax,0x10
    0x2584617: mov    QWORD PTR [rbx],rax
    0x258461a: lea    rdi,[rip+0x919de5]        # 2e9e406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8cd6>
    0x2584621: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2584626: mov    DWORD PTR [rbx+0x8],eax
    0x2584629: add    rsp,0x8
    0x258462d: pop    rbx
    0x258462e: pop    r14
    0x2584630: ret
    0x2584631: mov    r14,rax
    0x2584634: mov    rdi,rbx
    0x2584637: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258463c: mov    rdi,r14
    0x258463f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2584600";
}
// XP2 pending 0x2584720
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2584720: push   rbx
    0x2584721: mov    rbx,rdi
    0x2584724: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2584729: mov    rdi,rbx
    0x258472c: pop    rbx
    0x258472d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2584720";
}
// XP2 pending 0x2584740
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2584740: mov    eax,DWORD PTR [rdi+0x8]
    0x2584743: ret
    */
    throw "TODO: reconstruct 0x2584740";
}
// XP2 pending 0x2584750
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2584750: lea    rax,[rip+0x919caf]        # 2e9e406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8cd6>
    0x2584757: ret
    */
    throw "TODO: reconstruct 0x2584750";
}
// XP2 pending 0x2584760
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2584760: ret
    */
    throw "TODO: reconstruct 0x2584760";
}
// XP2 pending 0x2584770
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2584770: mov    al,0x1
    0x2584772: ret
    */
    throw "TODO: reconstruct 0x2584770";
}
// XP2 pending 0x2584780
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2584780: push   r15
    0x2584782: push   r14
    0x2584784: push   rbx
    0x2584785: sub    rsp,0x20
    0x2584789: mov    r14,rdx
    0x258478c: mov    rbx,rdi
    0x258478f: lea    r15,[rsp+0x8]
    0x2584794: mov    rdi,r15
    0x2584797: call   1f55990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::Allocator()@plt>
    0x258479c: lea    rdi,[rsp+0x10]
    0x25847a1: mov    rsi,r15
    0x25847a4: call   1faaf30 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier> const&)@plt>
    0x25847a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25847ae: test   rdi,rdi
    0x25847b1: je     25847d6
    0x25847b3: mov    rsi,r14
    0x25847b6: call   1f01f10 <GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25847bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25847c0: mov    QWORD PTR [rbx],rax
    0x25847c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25847c8: mov    QWORD PTR [rbx+0x8],rax
    0x25847cc: xorps  xmm0,xmm0
    0x25847cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25847d4: jmp    25847dc
    0x25847d6: xorps  xmm0,xmm0
    0x25847d9: movups XMMWORD PTR [rbx],xmm0
    0x25847dc: lea    rdi,[rsp+0x10]
    0x25847e1: call   1f6a7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::~shared_ptr()@plt>
    0x25847e6: lea    rdi,[rsp+0x8]
    0x25847eb: call   1f0fef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::~Allocator()@plt>
    0x25847f0: mov    rax,rbx
    0x25847f3: add    rsp,0x20
    0x25847f7: pop    rbx
    0x25847f8: pop    r14
    0x25847fa: pop    r15
    0x25847fc: ret
    0x25847fd: mov    rbx,rax
    0x2584800: lea    rdi,[rsp+0x10]
    0x2584805: call   1f6a7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::~shared_ptr()@plt>
    0x258480a: jmp    258480f
    0x258480c: mov    rbx,rax
    0x258480f: lea    rdi,[rsp+0x8]
    0x2584814: call   1f0fef0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::~Allocator()@plt>
    0x2584819: mov    rdi,rbx
    0x258481c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2584780";
}
// XP2 pending 0x2584830
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2584830: xor    eax,eax
    0x2584832: cmp    QWORD PTR [rsi],0x0
    0x2584836: sete   al
    0x2584839: lea    eax,[rax+rax*4]
    0x258483c: ret
    */
    throw "TODO: reconstruct 0x2584830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>
// XP2 pending 0x2584b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::EffectFactory() {
    /* XP2 assembly
    0x2584b60: push   r14
    0x2584b62: push   rbx
    0x2584b63: push   rax
    0x2584b64: mov    rbx,rdi
    0x2584b67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2584b6c: mov    rax,QWORD PTR [rip+0x159594d]        # 3b1a4c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>+0x86818>
    0x2584b73: add    rax,0x10
    0x2584b77: mov    QWORD PTR [rbx],rax
    0x2584b7a: lea    rdi,[rip+0x9198bd]        # 2e9e43e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d0e>
    0x2584b81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2584b86: mov    DWORD PTR [rbx+0x8],eax
    0x2584b89: add    rsp,0x8
    0x2584b8d: pop    rbx
    0x2584b8e: pop    r14
    0x2584b90: ret
    0x2584b91: mov    r14,rax
    0x2584b94: mov    rdi,rbx
    0x2584b97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2584b9c: mov    rdi,r14
    0x2584b9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2584b60";
}
// XP2 pending 0x2584c80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2584c80: push   rbx
    0x2584c81: mov    rbx,rdi
    0x2584c84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2584c89: mov    rdi,rbx
    0x2584c8c: pop    rbx
    0x2584c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2584c80";
}
// XP2 pending 0x2584ca0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2584ca0: mov    eax,DWORD PTR [rdi+0x8]
    0x2584ca3: ret
    */
    throw "TODO: reconstruct 0x2584ca0";
}
// XP2 pending 0x2584cb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2584cb0: lea    rax,[rip+0x919787]        # 2e9e43e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d0e>
    0x2584cb7: ret
    */
    throw "TODO: reconstruct 0x2584cb0";
}
// XP2 pending 0x2584cc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2584cc0: ret
    */
    throw "TODO: reconstruct 0x2584cc0";
}
// XP2 pending 0x2584cd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2584cd0: mov    al,0x1
    0x2584cd2: ret
    */
    throw "TODO: reconstruct 0x2584cd0";
}
// XP2 pending 0x2584ce0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2584ce0: push   r15
    0x2584ce2: push   r14
    0x2584ce4: push   rbx
    0x2584ce5: sub    rsp,0x20
    0x2584ce9: mov    r14,rdx
    0x2584cec: mov    rbx,rdi
    0x2584cef: lea    r15,[rsp+0x8]
    0x2584cf4: mov    rdi,r15
    0x2584cf7: call   1ebcbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::Allocator()@plt>
    0x2584cfc: lea    rdi,[rsp+0x10]
    0x2584d01: mov    rsi,r15
    0x2584d04: call   1f48490 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier> const&)@plt>
    0x2584d09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2584d0e: test   rdi,rdi
    0x2584d11: je     2584d36
    0x2584d13: mov    rsi,r14
    0x2584d16: call   1f337c0 <GameEffects::Effects::AdjustPlayerAlliancePointsForModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2584d1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2584d20: mov    QWORD PTR [rbx],rax
    0x2584d23: mov    rax,QWORD PTR [rsp+0x18]
    0x2584d28: mov    QWORD PTR [rbx+0x8],rax
    0x2584d2c: xorps  xmm0,xmm0
    0x2584d2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2584d34: jmp    2584d3c
    0x2584d36: xorps  xmm0,xmm0
    0x2584d39: movups XMMWORD PTR [rbx],xmm0
    0x2584d3c: lea    rdi,[rsp+0x10]
    0x2584d41: call   1e75d40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::~shared_ptr()@plt>
    0x2584d46: lea    rdi,[rsp+0x8]
    0x2584d4b: call   1ee96a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::~Allocator()@plt>
    0x2584d50: mov    rax,rbx
    0x2584d53: add    rsp,0x20
    0x2584d57: pop    rbx
    0x2584d58: pop    r14
    0x2584d5a: pop    r15
    0x2584d5c: ret
    0x2584d5d: mov    rbx,rax
    0x2584d60: lea    rdi,[rsp+0x10]
    0x2584d65: call   1e75d40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::~shared_ptr()@plt>
    0x2584d6a: jmp    2584d6f
    0x2584d6c: mov    rbx,rax
    0x2584d6f: lea    rdi,[rsp+0x8]
    0x2584d74: call   1ee96a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::~Allocator()@plt>
    0x2584d79: mov    rdi,rbx
    0x2584d7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2584ce0";
}
// XP2 pending 0x2584d90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2584d90: xor    eax,eax
    0x2584d92: cmp    QWORD PTR [rsi],0x0
    0x2584d96: sete   al
    0x2584d99: lea    eax,[rax+rax*4]
    0x2584d9c: ret
    */
    throw "TODO: reconstruct 0x2584d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>
// XP2 pending 0x25850c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::EffectFactory() {
    /* XP2 assembly
    0x25850c0: push   r14
    0x25850c2: push   rbx
    0x25850c3: push   rax
    0x25850c4: mov    rbx,rdi
    0x25850c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25850cc: mov    rax,QWORD PTR [rip+0x158cb5d]        # 3b11c30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>+0x7dec8>
    0x25850d3: add    rax,0x10
    0x25850d7: mov    QWORD PTR [rbx],rax
    0x25850da: lea    rdi,[rip+0x919388]        # 2e9e469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d39>
    0x25850e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25850e6: mov    DWORD PTR [rbx+0x8],eax
    0x25850e9: add    rsp,0x8
    0x25850ed: pop    rbx
    0x25850ee: pop    r14
    0x25850f0: ret
    0x25850f1: mov    r14,rax
    0x25850f4: mov    rdi,rbx
    0x25850f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25850fc: mov    rdi,r14
    0x25850ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25850c0";
}
// XP2 pending 0x25851e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25851e0: push   rbx
    0x25851e1: mov    rbx,rdi
    0x25851e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25851e9: mov    rdi,rbx
    0x25851ec: pop    rbx
    0x25851ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25851e0";
}
// XP2 pending 0x2585200
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2585200: mov    eax,DWORD PTR [rdi+0x8]
    0x2585203: ret
    */
    throw "TODO: reconstruct 0x2585200";
}
// XP2 pending 0x2585210
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2585210: lea    rax,[rip+0x919252]        # 2e9e469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8d39>
    0x2585217: ret
    */
    throw "TODO: reconstruct 0x2585210";
}
// XP2 pending 0x2585220
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2585220: ret
    */
    throw "TODO: reconstruct 0x2585220";
}
// XP2 pending 0x2585230
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2585230: mov    al,0x1
    0x2585232: ret
    */
    throw "TODO: reconstruct 0x2585230";
}
// XP2 pending 0x2585240
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2585240: push   r15
    0x2585242: push   r14
    0x2585244: push   rbx
    0x2585245: sub    rsp,0x20
    0x2585249: mov    r14,rdx
    0x258524c: mov    rbx,rdi
    0x258524f: lea    r15,[rsp+0x8]
    0x2585254: mov    rdi,r15
    0x2585257: call   1e53f20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::Allocator()@plt>
    0x258525c: lea    rdi,[rsp+0x10]
    0x2585261: mov    rsi,r15
    0x2585264: call   1e81060 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier> const&)@plt>
    0x2585269: mov    rdi,QWORD PTR [rsp+0x10]
    0x258526e: test   rdi,rdi
    0x2585271: je     2585296
    0x2585273: mov    rsi,r14
    0x2585276: call   1f112a0 <GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258527b: mov    rax,QWORD PTR [rsp+0x10]
    0x2585280: mov    QWORD PTR [rbx],rax
    0x2585283: mov    rax,QWORD PTR [rsp+0x18]
    0x2585288: mov    QWORD PTR [rbx+0x8],rax
    0x258528c: xorps  xmm0,xmm0
    0x258528f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2585294: jmp    258529c
    0x2585296: xorps  xmm0,xmm0
    0x2585299: movups XMMWORD PTR [rbx],xmm0
    0x258529c: lea    rdi,[rsp+0x10]
    0x25852a1: call   1ed9a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::~shared_ptr()@plt>
    0x25852a6: lea    rdi,[rsp+0x8]
    0x25852ab: call   1f8b760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::~Allocator()@plt>
    0x25852b0: mov    rax,rbx
    0x25852b3: add    rsp,0x20
    0x25852b7: pop    rbx
    0x25852b8: pop    r14
    0x25852ba: pop    r15
    0x25852bc: ret
    0x25852bd: mov    rbx,rax
    0x25852c0: lea    rdi,[rsp+0x10]
    0x25852c5: call   1ed9a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::~shared_ptr()@plt>
    0x25852ca: jmp    25852cf
    0x25852cc: mov    rbx,rax
    0x25852cf: lea    rdi,[rsp+0x8]
    0x25852d4: call   1f8b760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::~Allocator()@plt>
    0x25852d9: mov    rdi,rbx
    0x25852dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2585240";
}
// XP2 pending 0x25852f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25852f0: xor    eax,eax
    0x25852f2: cmp    QWORD PTR [rsi],0x0
    0x25852f6: sete   al
    0x25852f9: lea    eax,[rax+rax*4]
    0x25852fc: ret
    */
    throw "TODO: reconstruct 0x25852f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>
// XP2 pending 0x2492210
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::EffectFactory() {
    /* XP2 assembly
    0x2492210: push   r14
    0x2492212: push   rbx
    0x2492213: push   rax
    0x2492214: mov    rbx,rdi
    0x2492217: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249221c: mov    rax,QWORD PTR [rip+0x16771cd]        # 3b093f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>+0x901c8>
    0x2492223: add    rax,0x10
    0x2492227: mov    QWORD PTR [rbx],rax
    0x249222a: lea    rdi,[rip+0xa05c2b]        # 2e97e5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x272c>
    0x2492231: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2492236: mov    DWORD PTR [rbx+0x8],eax
    0x2492239: add    rsp,0x8
    0x249223d: pop    rbx
    0x249223e: pop    r14
    0x2492240: ret
    0x2492241: mov    r14,rax
    0x2492244: mov    rdi,rbx
    0x2492247: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249224c: mov    rdi,r14
    0x249224f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2492210";
}
// XP2 pending 0x2492330
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::~EffectFactory() {
    /* XP2 assembly
    0x2492330: push   rbx
    0x2492331: mov    rbx,rdi
    0x2492334: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2492339: mov    rdi,rbx
    0x249233c: pop    rbx
    0x249233d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2492330";
}
// XP2 pending 0x2492350
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::GetTypeId() const {
    /* XP2 assembly
    0x2492350: mov    eax,DWORD PTR [rdi+0x8]
    0x2492353: ret
    */
    throw "TODO: reconstruct 0x2492350";
}
// XP2 pending 0x2492360
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::GetTypeName() const {
    /* XP2 assembly
    0x2492360: lea    rax,[rip+0xa05af5]        # 2e97e5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x272c>
    0x2492367: ret
    */
    throw "TODO: reconstruct 0x2492360";
}
// XP2 pending 0x2492370
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2492370: ret
    */
    throw "TODO: reconstruct 0x2492370";
}
// XP2 pending 0x2492380
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2492380: mov    al,0x1
    0x2492382: ret
    */
    throw "TODO: reconstruct 0x2492380";
}
// XP2 pending 0x2492390
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2492390: push   r15
    0x2492392: push   r14
    0x2492394: push   rbx
    0x2492395: sub    rsp,0x20
    0x2492399: mov    r14,rdx
    0x249239c: mov    rbx,rdi
    0x249239f: lea    r15,[rsp+0x8]
    0x24923a4: mov    rdi,r15
    0x24923a7: call   1e6fbf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::Allocator()@plt>
    0x24923ac: lea    rdi,[rsp+0x10]
    0x24923b1: mov    rsi,r15
    0x24923b4: call   1ee68e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount> const&)@plt>
    0x24923b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24923be: test   rdi,rdi
    0x24923c1: je     24923e6
    0x24923c3: mov    rsi,r14
    0x24923c6: call   1e997b0 <GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24923cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24923d0: mov    QWORD PTR [rbx],rax
    0x24923d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24923d8: mov    QWORD PTR [rbx+0x8],rax
    0x24923dc: xorps  xmm0,xmm0
    0x24923df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24923e4: jmp    24923ec
    0x24923e6: xorps  xmm0,xmm0
    0x24923e9: movups XMMWORD PTR [rbx],xmm0
    0x24923ec: lea    rdi,[rsp+0x10]
    0x24923f1: call   1f89ec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::~shared_ptr()@plt>
    0x24923f6: lea    rdi,[rsp+0x8]
    0x24923fb: call   1e4e0e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::~Allocator()@plt>
    0x2492400: mov    rax,rbx
    0x2492403: add    rsp,0x20
    0x2492407: pop    rbx
    0x2492408: pop    r14
    0x249240a: pop    r15
    0x249240c: ret
    0x249240d: mov    rbx,rax
    0x2492410: lea    rdi,[rsp+0x10]
    0x2492415: call   1f89ec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::~shared_ptr()@plt>
    0x249241a: jmp    249241f
    0x249241c: mov    rbx,rax
    0x249241f: lea    rdi,[rsp+0x8]
    0x2492424: call   1e4e0e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::~Allocator()@plt>
    0x2492429: mov    rdi,rbx
    0x249242c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2492390";
}
// XP2 pending 0x2492440
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2492440: xor    eax,eax
    0x2492442: cmp    QWORD PTR [rsi],0x0
    0x2492446: sete   al
    0x2492449: lea    eax,[rax+rax*4]
    0x249244c: ret
    */
    throw "TODO: reconstruct 0x2492440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>
// XP2 pending 0x2585b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::EffectFactory() {
    /* XP2 assembly
    0x2585b80: push   r14
    0x2585b82: push   rbx
    0x2585b83: push   rax
    0x2585b84: mov    rbx,rdi
    0x2585b87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2585b8c: mov    rax,QWORD PTR [rip+0x15856a5]        # 3b0b238 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>+0x77350>
    0x2585b93: add    rax,0x10
    0x2585b97: mov    QWORD PTR [rbx],rax
    0x2585b9a: lea    rdi,[rip+0x91892f]        # 2e9e4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8da0>
    0x2585ba1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2585ba6: mov    DWORD PTR [rbx+0x8],eax
    0x2585ba9: add    rsp,0x8
    0x2585bad: pop    rbx
    0x2585bae: pop    r14
    0x2585bb0: ret
    0x2585bb1: mov    r14,rax
    0x2585bb4: mov    rdi,rbx
    0x2585bb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2585bbc: mov    rdi,r14
    0x2585bbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2585b80";
}
// XP2 pending 0x2585ca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::~EffectFactory() {
    /* XP2 assembly
    0x2585ca0: push   rbx
    0x2585ca1: mov    rbx,rdi
    0x2585ca4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2585ca9: mov    rdi,rbx
    0x2585cac: pop    rbx
    0x2585cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2585ca0";
}
// XP2 pending 0x2585cc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::GetTypeId() const {
    /* XP2 assembly
    0x2585cc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2585cc3: ret
    */
    throw "TODO: reconstruct 0x2585cc0";
}
// XP2 pending 0x2585cd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::GetTypeName() const {
    /* XP2 assembly
    0x2585cd0: lea    rax,[rip+0x9187f9]        # 2e9e4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8da0>
    0x2585cd7: ret
    */
    throw "TODO: reconstruct 0x2585cd0";
}
// XP2 pending 0x2585ce0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2585ce0: ret
    */
    throw "TODO: reconstruct 0x2585ce0";
}
// XP2 pending 0x2585cf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2585cf0: mov    al,0x1
    0x2585cf2: ret
    */
    throw "TODO: reconstruct 0x2585cf0";
}
// XP2 pending 0x2585d00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2585d00: push   r15
    0x2585d02: push   r14
    0x2585d04: push   rbx
    0x2585d05: sub    rsp,0x20
    0x2585d09: mov    r14,rdx
    0x2585d0c: mov    rbx,rdi
    0x2585d0f: lea    r15,[rsp+0x8]
    0x2585d14: mov    rdi,r15
    0x2585d17: call   1f55f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::Allocator()@plt>
    0x2585d1c: lea    rdi,[rsp+0x10]
    0x2585d21: mov    rsi,r15
    0x2585d24: call   1f86210 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> const&)@plt>
    0x2585d29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2585d2e: test   rdi,rdi
    0x2585d31: je     2585d56
    0x2585d33: mov    rsi,r14
    0x2585d36: call   1e04950 <GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2585d3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2585d40: mov    QWORD PTR [rbx],rax
    0x2585d43: mov    rax,QWORD PTR [rsp+0x18]
    0x2585d48: mov    QWORD PTR [rbx+0x8],rax
    0x2585d4c: xorps  xmm0,xmm0
    0x2585d4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2585d54: jmp    2585d5c
    0x2585d56: xorps  xmm0,xmm0
    0x2585d59: movups XMMWORD PTR [rbx],xmm0
    0x2585d5c: lea    rdi,[rsp+0x10]
    0x2585d61: call   1f146c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::~shared_ptr()@plt>
    0x2585d66: lea    rdi,[rsp+0x8]
    0x2585d6b: call   1f574d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::~Allocator()@plt>
    0x2585d70: mov    rax,rbx
    0x2585d73: add    rsp,0x20
    0x2585d77: pop    rbx
    0x2585d78: pop    r14
    0x2585d7a: pop    r15
    0x2585d7c: ret
    0x2585d7d: mov    rbx,rax
    0x2585d80: lea    rdi,[rsp+0x10]
    0x2585d85: call   1f146c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::~shared_ptr()@plt>
    0x2585d8a: jmp    2585d8f
    0x2585d8c: mov    rbx,rax
    0x2585d8f: lea    rdi,[rsp+0x8]
    0x2585d94: call   1f574d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::~Allocator()@plt>
    0x2585d99: mov    rdi,rbx
    0x2585d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2585d00";
}
// XP2 pending 0x2585db0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2585db0: xor    eax,eax
    0x2585db2: cmp    QWORD PTR [rsi],0x0
    0x2585db6: sete   al
    0x2585db9: lea    eax,[rax+rax*4]
    0x2585dbc: ret
    */
    throw "TODO: reconstruct 0x2585db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>
// XP2 pending 0x2492770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::EffectFactory() {
    /* XP2 assembly
    0x2492770: push   r14
    0x2492772: push   rbx
    0x2492773: push   rax
    0x2492774: mov    rbx,rdi
    0x2492777: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249277c: mov    rax,QWORD PTR [rip+0x16826f5]        # 3b14e78 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>+0x9bb90>
    0x2492783: add    rax,0x10
    0x2492787: mov    QWORD PTR [rbx],rax
    0x249278a: lea    rdi,[rip+0x98002a]        # 2e127bb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd0b>
    0x2492791: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2492796: mov    DWORD PTR [rbx+0x8],eax
    0x2492799: add    rsp,0x8
    0x249279d: pop    rbx
    0x249279e: pop    r14
    0x24927a0: ret
    0x24927a1: mov    r14,rax
    0x24927a4: mov    rdi,rbx
    0x24927a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24927ac: mov    rdi,r14
    0x24927af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2492770";
}
// XP2 pending 0x2492890
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::~EffectFactory() {
    /* XP2 assembly
    0x2492890: push   rbx
    0x2492891: mov    rbx,rdi
    0x2492894: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2492899: mov    rdi,rbx
    0x249289c: pop    rbx
    0x249289d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2492890";
}
// XP2 pending 0x24928b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::GetTypeId() const {
    /* XP2 assembly
    0x24928b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24928b3: ret
    */
    throw "TODO: reconstruct 0x24928b0";
}
// XP2 pending 0x24928c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::GetTypeName() const {
    /* XP2 assembly
    0x24928c0: lea    rax,[rip+0x97fef4]        # 2e127bb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd0b>
    0x24928c7: ret
    */
    throw "TODO: reconstruct 0x24928c0";
}
// XP2 pending 0x24928d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24928d0: ret
    */
    throw "TODO: reconstruct 0x24928d0";
}
// XP2 pending 0x24928e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24928e0: mov    al,0x1
    0x24928e2: ret
    */
    throw "TODO: reconstruct 0x24928e0";
}
// XP2 pending 0x24928f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24928f0: push   r15
    0x24928f2: push   r14
    0x24928f4: push   rbx
    0x24928f5: sub    rsp,0x20
    0x24928f9: mov    r14,rdx
    0x24928fc: mov    rbx,rdi
    0x24928ff: lea    r15,[rsp+0x8]
    0x2492904: mov    rdi,r15
    0x2492907: call   1e36890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::Allocator()@plt>
    0x249290c: lea    rdi,[rsp+0x10]
    0x2492911: mov    rsi,r15
    0x2492914: call   1e02aa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism> const&)@plt>
    0x2492919: mov    rdi,QWORD PTR [rsp+0x10]
    0x249291e: test   rdi,rdi
    0x2492921: je     2492946
    0x2492923: mov    rsi,r14
    0x2492926: call   1e5e610 <GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249292b: mov    rax,QWORD PTR [rsp+0x10]
    0x2492930: mov    QWORD PTR [rbx],rax
    0x2492933: mov    rax,QWORD PTR [rsp+0x18]
    0x2492938: mov    QWORD PTR [rbx+0x8],rax
    0x249293c: xorps  xmm0,xmm0
    0x249293f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2492944: jmp    249294c
    0x2492946: xorps  xmm0,xmm0
    0x2492949: movups XMMWORD PTR [rbx],xmm0
    0x249294c: lea    rdi,[rsp+0x10]
    0x2492951: call   1ebc8e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::~shared_ptr()@plt>
    0x2492956: lea    rdi,[rsp+0x8]
    0x249295b: call   1f6bb00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::~Allocator()@plt>
    0x2492960: mov    rax,rbx
    0x2492963: add    rsp,0x20
    0x2492967: pop    rbx
    0x2492968: pop    r14
    0x249296a: pop    r15
    0x249296c: ret
    0x249296d: mov    rbx,rax
    0x2492970: lea    rdi,[rsp+0x10]
    0x2492975: call   1ebc8e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::~shared_ptr()@plt>
    0x249297a: jmp    249297f
    0x249297c: mov    rbx,rax
    0x249297f: lea    rdi,[rsp+0x8]
    0x2492984: call   1f6bb00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::~Allocator()@plt>
    0x2492989: mov    rdi,rbx
    0x249298c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24928f0";
}
// XP2 pending 0x24929a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24929a0: xor    eax,eax
    0x24929a2: cmp    QWORD PTR [rsi],0x0
    0x24929a6: sete   al
    0x24929a9: lea    eax,[rax+rax*4]
    0x24929ac: ret
    */
    throw "TODO: reconstruct 0x24929a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>
// XP2 pending 0x25fa500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::EffectFactory() {
    /* XP2 assembly
    0x25fa500: push   r14
    0x25fa502: push   rbx
    0x25fa503: push   rax
    0x25fa504: mov    rbx,rdi
    0x25fa507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fa50c: mov    rax,QWORD PTR [rip+0x15257a5]        # 3b1fcb8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>+0x7f400>
    0x25fa513: add    rax,0x10
    0x25fa517: mov    QWORD PTR [rbx],rax
    0x25fa51a: lea    rdi,[rip+0x8a88dd]        # 2ea2dfe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd6ce>
    0x25fa521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fa526: mov    DWORD PTR [rbx+0x8],eax
    0x25fa529: add    rsp,0x8
    0x25fa52d: pop    rbx
    0x25fa52e: pop    r14
    0x25fa530: ret
    0x25fa531: mov    r14,rax
    0x25fa534: mov    rdi,rbx
    0x25fa537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fa53c: mov    rdi,r14
    0x25fa53f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fa500";
}
// XP2 pending 0x25fa620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::~EffectFactory() {
    /* XP2 assembly
    0x25fa620: push   rbx
    0x25fa621: mov    rbx,rdi
    0x25fa624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fa629: mov    rdi,rbx
    0x25fa62c: pop    rbx
    0x25fa62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fa620";
}
// XP2 pending 0x25fa640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::GetTypeId() const {
    /* XP2 assembly
    0x25fa640: mov    eax,DWORD PTR [rdi+0x8]
    0x25fa643: ret
    */
    throw "TODO: reconstruct 0x25fa640";
}
// XP2 pending 0x25fa650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::GetTypeName() const {
    /* XP2 assembly
    0x25fa650: lea    rax,[rip+0x8a87a7]        # 2ea2dfe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd6ce>
    0x25fa657: ret
    */
    throw "TODO: reconstruct 0x25fa650";
}
// XP2 pending 0x25fa660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fa660: ret
    */
    throw "TODO: reconstruct 0x25fa660";
}
// XP2 pending 0x25fa670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fa670: mov    al,0x1
    0x25fa672: ret
    */
    throw "TODO: reconstruct 0x25fa670";
}
// XP2 pending 0x25fa680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fa680: push   r14
    0x25fa682: push   rbx
    0x25fa683: sub    rsp,0x28
    0x25fa687: mov    rbx,rdi
    0x25fa68a: lea    r14,[rsp+0x8]
    0x25fa68f: mov    rdi,r14
    0x25fa692: call   1f90060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::Allocator()@plt>
    0x25fa697: lea    rdi,[rsp+0x10]
    0x25fa69c: mov    rsi,r14
    0x25fa69f: call   1ecbed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent> const&)@plt>
    0x25fa6a4: cmp    QWORD PTR [rsp+0x10],0x0
    0x25fa6aa: je     25fa6c7
    0x25fa6ac: mov    rax,QWORD PTR [rsp+0x10]
    0x25fa6b1: mov    QWORD PTR [rbx],rax
    0x25fa6b4: mov    rax,QWORD PTR [rsp+0x18]
    0x25fa6b9: mov    QWORD PTR [rbx+0x8],rax
    0x25fa6bd: xorps  xmm0,xmm0
    0x25fa6c0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fa6c5: jmp    25fa6cd
    0x25fa6c7: xorps  xmm0,xmm0
    0x25fa6ca: movups XMMWORD PTR [rbx],xmm0
    0x25fa6cd: lea    rdi,[rsp+0x10]
    0x25fa6d2: call   1ec98b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::~shared_ptr()@plt>
    0x25fa6d7: lea    rdi,[rsp+0x8]
    0x25fa6dc: call   1f646a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::~Allocator()@plt>
    0x25fa6e1: mov    rax,rbx
    0x25fa6e4: add    rsp,0x28
    0x25fa6e8: pop    rbx
    0x25fa6e9: pop    r14
    0x25fa6eb: ret
    0x25fa6ec: mov    rbx,rax
    0x25fa6ef: lea    rdi,[rsp+0x8]
    0x25fa6f4: call   1f646a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::~Allocator()@plt>
    0x25fa6f9: mov    rdi,rbx
    0x25fa6fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fa680";
}
// XP2 pending 0x25fa710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysLoyalCoastalHomeContinent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fa710: xor    eax,eax
    0x25fa712: cmp    QWORD PTR [rsi],0x0
    0x25fa716: sete   al
    0x25fa719: lea    eax,[rax+rax*4]
    0x25fa71c: ret
    */
    throw "TODO: reconstruct 0x25fa710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>
// XP2 pending 0x2492cd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::EffectFactory() {
    /* XP2 assembly
    0x2492cd0: push   r14
    0x2492cd2: push   rbx
    0x2492cd3: push   rax
    0x2492cd4: mov    rbx,rdi
    0x2492cd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2492cdc: mov    rax,QWORD PTR [rip+0x167d9ad]        # 3b10690 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>+0x972e8>
    0x2492ce3: add    rax,0x10
    0x2492ce7: mov    QWORD PTR [rbx],rax
    0x2492cea: lea    rdi,[rip+0xa05194]        # 2e97e85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2755>
    0x2492cf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2492cf6: mov    DWORD PTR [rbx+0x8],eax
    0x2492cf9: add    rsp,0x8
    0x2492cfd: pop    rbx
    0x2492cfe: pop    r14
    0x2492d00: ret
    0x2492d01: mov    r14,rax
    0x2492d04: mov    rdi,rbx
    0x2492d07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2492d0c: mov    rdi,r14
    0x2492d0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2492cd0";
}
// XP2 pending 0x2492df0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x2492df0: push   rbx
    0x2492df1: mov    rbx,rdi
    0x2492df4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2492df9: mov    rdi,rbx
    0x2492dfc: pop    rbx
    0x2492dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2492df0";
}
// XP2 pending 0x2492e10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x2492e10: mov    eax,DWORD PTR [rdi+0x8]
    0x2492e13: ret
    */
    throw "TODO: reconstruct 0x2492e10";
}
// XP2 pending 0x2492e20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x2492e20: lea    rax,[rip+0xa0505e]        # 2e97e85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2755>
    0x2492e27: ret
    */
    throw "TODO: reconstruct 0x2492e20";
}
// XP2 pending 0x2492e30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2492e30: ret
    */
    throw "TODO: reconstruct 0x2492e30";
}
// XP2 pending 0x2492e40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2492e40: mov    al,0x1
    0x2492e42: ret
    */
    throw "TODO: reconstruct 0x2492e40";
}
// XP2 pending 0x2492e50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2492e50: push   r15
    0x2492e52: push   r14
    0x2492e54: push   rbx
    0x2492e55: sub    rsp,0x20
    0x2492e59: mov    r14,rdx
    0x2492e5c: mov    rbx,rdi
    0x2492e5f: lea    r15,[rsp+0x8]
    0x2492e64: mov    rdi,r15
    0x2492e67: call   1ef8230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::Allocator()@plt>
    0x2492e6c: lea    rdi,[rsp+0x10]
    0x2492e71: mov    rsi,r15
    0x2492e74: call   1ec6cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAutoThemedBuilding> const&)@plt>
    0x2492e79: mov    rdi,QWORD PTR [rsp+0x10]
    0x2492e7e: test   rdi,rdi
    0x2492e81: je     2492ea6
    0x2492e83: mov    rsi,r14
    0x2492e86: call   1e4aec0 <GameEffects::Effects::AdjustPlayerAutoThemedBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2492e8b: mov    rax,QWORD PTR [rsp+0x10]
    0x2492e90: mov    QWORD PTR [rbx],rax
    0x2492e93: mov    rax,QWORD PTR [rsp+0x18]
    0x2492e98: mov    QWORD PTR [rbx+0x8],rax
    0x2492e9c: xorps  xmm0,xmm0
    0x2492e9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2492ea4: jmp    2492eac
    0x2492ea6: xorps  xmm0,xmm0
    0x2492ea9: movups XMMWORD PTR [rbx],xmm0
    0x2492eac: lea    rdi,[rsp+0x10]
    0x2492eb1: call   1e87240 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::~shared_ptr()@plt>
    0x2492eb6: lea    rdi,[rsp+0x8]
    0x2492ebb: call   1e23140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::~Allocator()@plt>
    0x2492ec0: mov    rax,rbx
    0x2492ec3: add    rsp,0x20
    0x2492ec7: pop    rbx
    0x2492ec8: pop    r14
    0x2492eca: pop    r15
    0x2492ecc: ret
    0x2492ecd: mov    rbx,rax
    0x2492ed0: lea    rdi,[rsp+0x10]
    0x2492ed5: call   1e87240 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::~shared_ptr()@plt>
    0x2492eda: jmp    2492edf
    0x2492edc: mov    rbx,rax
    0x2492edf: lea    rdi,[rsp+0x8]
    0x2492ee4: call   1e23140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::~Allocator()@plt>
    0x2492ee9: mov    rdi,rbx
    0x2492eec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2492e50";
}
// XP2 pending 0x2492f00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2492f00: xor    eax,eax
    0x2492f02: cmp    QWORD PTR [rsi],0x0
    0x2492f06: sete   al
    0x2492f09: lea    eax,[rax+rax*4]
    0x2492f0c: ret
    */
    throw "TODO: reconstruct 0x2492f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>
// XP2 pending 0x25faa40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::EffectFactory() {
    /* XP2 assembly
    0x25faa40: push   r14
    0x25faa42: push   rbx
    0x25faa43: push   rax
    0x25faa44: mov    rbx,rdi
    0x25faa47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25faa4c: mov    rax,QWORD PTR [rip+0x151f80d]        # 3b1a260 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>+0x798e8>
    0x25faa53: add    rax,0x10
    0x25faa57: mov    QWORD PTR [rbx],rax
    0x25faa5a: lea    rdi,[rip+0x8a83d6]        # 2ea2e37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd707>
    0x25faa61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25faa66: mov    DWORD PTR [rbx+0x8],eax
    0x25faa69: add    rsp,0x8
    0x25faa6d: pop    rbx
    0x25faa6e: pop    r14
    0x25faa70: ret
    0x25faa71: mov    r14,rax
    0x25faa74: mov    rdi,rbx
    0x25faa77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25faa7c: mov    rdi,r14
    0x25faa7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25faa40";
}
// XP2 pending 0x25fab60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::~EffectFactory() {
    /* XP2 assembly
    0x25fab60: push   rbx
    0x25fab61: mov    rbx,rdi
    0x25fab64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fab69: mov    rdi,rbx
    0x25fab6c: pop    rbx
    0x25fab6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fab60";
}
// XP2 pending 0x25fab80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::GetTypeId() const {
    /* XP2 assembly
    0x25fab80: mov    eax,DWORD PTR [rdi+0x8]
    0x25fab83: ret
    */
    throw "TODO: reconstruct 0x25fab80";
}
// XP2 pending 0x25fab90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::GetTypeName() const {
    /* XP2 assembly
    0x25fab90: lea    rax,[rip+0x8a82a0]        # 2ea2e37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd707>
    0x25fab97: ret
    */
    throw "TODO: reconstruct 0x25fab90";
}
// XP2 pending 0x25faba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25faba0: ret
    */
    throw "TODO: reconstruct 0x25faba0";
}
// XP2 pending 0x25fabb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fabb0: mov    al,0x1
    0x25fabb2: ret
    */
    throw "TODO: reconstruct 0x25fabb0";
}
// XP2 pending 0x25fabc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fabc0: push   r15
    0x25fabc2: push   r14
    0x25fabc4: push   rbx
    0x25fabc5: sub    rsp,0x20
    0x25fabc9: mov    r14,rdx
    0x25fabcc: mov    rbx,rdi
    0x25fabcf: lea    r15,[rsp+0x8]
    0x25fabd4: mov    rdi,r15
    0x25fabd7: call   1f87d40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanChop>::Allocator()@plt>
    0x25fabdc: lea    rdi,[rsp+0x10]
    0x25fabe1: mov    rsi,r15
    0x25fabe4: call   1f98680 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanChop> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanChop>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanChop>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanChop> const&)@plt>
    0x25fabe9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fabee: test   rdi,rdi
    0x25fabf1: je     25fac16
    0x25fabf3: mov    rsi,r14
    0x25fabf6: call   1e6f940 <GameEffects::Effects::AdjustPlayerBanChop::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fabfb: mov    rax,QWORD PTR [rsp+0x10]
    0x25fac00: mov    QWORD PTR [rbx],rax
    0x25fac03: mov    rax,QWORD PTR [rsp+0x18]
    0x25fac08: mov    QWORD PTR [rbx+0x8],rax
    0x25fac0c: xorps  xmm0,xmm0
    0x25fac0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fac14: jmp    25fac1c
    0x25fac16: xorps  xmm0,xmm0
    0x25fac19: movups XMMWORD PTR [rbx],xmm0
    0x25fac1c: lea    rdi,[rsp+0x10]
    0x25fac21: call   1f415f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanChop>::~shared_ptr()@plt>
    0x25fac26: lea    rdi,[rsp+0x8]
    0x25fac2b: call   1f3aec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanChop>::~Allocator()@plt>
    0x25fac30: mov    rax,rbx
    0x25fac33: add    rsp,0x20
    0x25fac37: pop    rbx
    0x25fac38: pop    r14
    0x25fac3a: pop    r15
    0x25fac3c: ret
    0x25fac3d: mov    rbx,rax
    0x25fac40: lea    rdi,[rsp+0x10]
    0x25fac45: call   1f415f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanChop>::~shared_ptr()@plt>
    0x25fac4a: jmp    25fac4f
    0x25fac4c: mov    rbx,rax
    0x25fac4f: lea    rdi,[rsp+0x8]
    0x25fac54: call   1f3aec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanChop>::~Allocator()@plt>
    0x25fac59: mov    rdi,rbx
    0x25fac5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fabc0";
}
// XP2 pending 0x25fac70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanChop>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fac70: xor    eax,eax
    0x25fac72: cmp    QWORD PTR [rsi],0x0
    0x25fac76: sete   al
    0x25fac79: lea    eax,[rax+rax*4]
    0x25fac7c: ret
    */
    throw "TODO: reconstruct 0x25fac70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>
// XP2 pending 0x25fafa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::EffectFactory() {
    /* XP2 assembly
    0x25fafa0: push   r14
    0x25fafa2: push   rbx
    0x25fafa3: push   rax
    0x25fafa4: mov    rbx,rdi
    0x25fafa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fafac: mov    rax,QWORD PTR [rip+0x1521ead]        # 3b1ce60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>+0x7c428>
    0x25fafb3: add    rax,0x10
    0x25fafb7: mov    QWORD PTR [rbx],rax
    0x25fafba: lea    rdi,[rip+0x817885]        # 2e12846 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd96>
    0x25fafc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fafc6: mov    DWORD PTR [rbx+0x8],eax
    0x25fafc9: add    rsp,0x8
    0x25fafcd: pop    rbx
    0x25fafce: pop    r14
    0x25fafd0: ret
    0x25fafd1: mov    r14,rax
    0x25fafd4: mov    rdi,rbx
    0x25fafd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fafdc: mov    rdi,r14
    0x25fafdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fafa0";
}
// XP2 pending 0x25fb0c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25fb0c0: push   rbx
    0x25fb0c1: mov    rbx,rdi
    0x25fb0c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fb0c9: mov    rdi,rbx
    0x25fb0cc: pop    rbx
    0x25fb0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fb0c0";
}
// XP2 pending 0x25fb0e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::GetTypeId() const {
    /* XP2 assembly
    0x25fb0e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fb0e3: ret
    */
    throw "TODO: reconstruct 0x25fb0e0";
}
// XP2 pending 0x25fb0f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::GetTypeName() const {
    /* XP2 assembly
    0x25fb0f0: lea    rax,[rip+0x81774f]        # 2e12846 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd96>
    0x25fb0f7: ret
    */
    throw "TODO: reconstruct 0x25fb0f0";
}
// XP2 pending 0x25fb100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fb100: ret
    */
    throw "TODO: reconstruct 0x25fb100";
}
// XP2 pending 0x25fb110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fb110: mov    al,0x1
    0x25fb112: ret
    */
    throw "TODO: reconstruct 0x25fb110";
}
// XP2 pending 0x25fb120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fb120: push   r15
    0x25fb122: push   r14
    0x25fb124: push   rbx
    0x25fb125: sub    rsp,0x20
    0x25fb129: mov    r14,rdx
    0x25fb12c: mov    rbx,rdi
    0x25fb12f: lea    r15,[rsp+0x8]
    0x25fb134: mov    rdi,r15
    0x25fb137: call   1f36830 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanCityProduction>::Allocator()@plt>
    0x25fb13c: lea    rdi,[rsp+0x10]
    0x25fb141: mov    rsi,r15
    0x25fb144: call   1efdf80 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanCityProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanCityProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanCityProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanCityProduction> const&)@plt>
    0x25fb149: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fb14e: test   rdi,rdi
    0x25fb151: je     25fb176
    0x25fb153: mov    rsi,r14
    0x25fb156: call   1f48730 <GameEffects::Effects::AdjustPlayerBanCityProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fb15b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fb160: mov    QWORD PTR [rbx],rax
    0x25fb163: mov    rax,QWORD PTR [rsp+0x18]
    0x25fb168: mov    QWORD PTR [rbx+0x8],rax
    0x25fb16c: xorps  xmm0,xmm0
    0x25fb16f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fb174: jmp    25fb17c
    0x25fb176: xorps  xmm0,xmm0
    0x25fb179: movups XMMWORD PTR [rbx],xmm0
    0x25fb17c: lea    rdi,[rsp+0x10]
    0x25fb181: call   1e50df0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanCityProduction>::~shared_ptr()@plt>
    0x25fb186: lea    rdi,[rsp+0x8]
    0x25fb18b: call   1f57060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanCityProduction>::~Allocator()@plt>
    0x25fb190: mov    rax,rbx
    0x25fb193: add    rsp,0x20
    0x25fb197: pop    rbx
    0x25fb198: pop    r14
    0x25fb19a: pop    r15
    0x25fb19c: ret
    0x25fb19d: mov    rbx,rax
    0x25fb1a0: lea    rdi,[rsp+0x10]
    0x25fb1a5: call   1e50df0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanCityProduction>::~shared_ptr()@plt>
    0x25fb1aa: jmp    25fb1af
    0x25fb1ac: mov    rbx,rax
    0x25fb1af: lea    rdi,[rsp+0x8]
    0x25fb1b4: call   1f57060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanCityProduction>::~Allocator()@plt>
    0x25fb1b9: mov    rdi,rbx
    0x25fb1bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fb120";
}
// XP2 pending 0x25fb1d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanCityProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fb1d0: xor    eax,eax
    0x25fb1d2: cmp    QWORD PTR [rsi],0x0
    0x25fb1d6: sete   al
    0x25fb1d9: lea    eax,[rax+rax*4]
    0x25fb1dc: ret
    */
    throw "TODO: reconstruct 0x25fb1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>
// XP2 pending 0x25fb500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::EffectFactory() {
    /* XP2 assembly
    0x25fb500: push   r14
    0x25fb502: push   rbx
    0x25fb503: push   rax
    0x25fb504: mov    rbx,rdi
    0x25fb507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fb50c: mov    rax,QWORD PTR [rip+0x151b765]        # 3b16c78 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>+0x76180>
    0x25fb513: add    rax,0x10
    0x25fb517: mov    QWORD PTR [rbx],rax
    0x25fb51a: lea    rdi,[rip+0x8a7934]        # 2ea2e55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd725>
    0x25fb521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fb526: mov    DWORD PTR [rbx+0x8],eax
    0x25fb529: add    rsp,0x8
    0x25fb52d: pop    rbx
    0x25fb52e: pop    r14
    0x25fb530: ret
    0x25fb531: mov    r14,rax
    0x25fb534: mov    rdi,rbx
    0x25fb537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fb53c: mov    rdi,r14
    0x25fb53f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fb500";
}
// XP2 pending 0x25fb620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::~EffectFactory() {
    /* XP2 assembly
    0x25fb620: push   rbx
    0x25fb621: mov    rbx,rdi
    0x25fb624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fb629: mov    rdi,rbx
    0x25fb62c: pop    rbx
    0x25fb62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fb620";
}
// XP2 pending 0x25fb640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::GetTypeId() const {
    /* XP2 assembly
    0x25fb640: mov    eax,DWORD PTR [rdi+0x8]
    0x25fb643: ret
    */
    throw "TODO: reconstruct 0x25fb640";
}
// XP2 pending 0x25fb650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::GetTypeName() const {
    /* XP2 assembly
    0x25fb650: lea    rax,[rip+0x8a77fe]        # 2ea2e55 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd725>
    0x25fb657: ret
    */
    throw "TODO: reconstruct 0x25fb650";
}
// XP2 pending 0x25fb660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fb660: ret
    */
    throw "TODO: reconstruct 0x25fb660";
}
// XP2 pending 0x25fb670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fb670: mov    al,0x1
    0x25fb672: ret
    */
    throw "TODO: reconstruct 0x25fb670";
}
// XP2 pending 0x25fb680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fb680: push   r15
    0x25fb682: push   r14
    0x25fb684: push   rbx
    0x25fb685: sub    rsp,0x20
    0x25fb689: mov    r14,rdx
    0x25fb68c: mov    rbx,rdi
    0x25fb68f: lea    r15,[rsp+0x8]
    0x25fb694: mov    rdi,r15
    0x25fb697: call   1e78b40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanPolicy>::Allocator()@plt>
    0x25fb69c: lea    rdi,[rsp+0x10]
    0x25fb6a1: mov    rsi,r15
    0x25fb6a4: call   1ed9ea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanPolicy> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanPolicy>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanPolicy>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanPolicy> const&)@plt>
    0x25fb6a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fb6ae: test   rdi,rdi
    0x25fb6b1: je     25fb6d6
    0x25fb6b3: mov    rsi,r14
    0x25fb6b6: call   1f48ab0 <GameEffects::Effects::AdjustPlayerBanPolicy::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fb6bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25fb6c0: mov    QWORD PTR [rbx],rax
    0x25fb6c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25fb6c8: mov    QWORD PTR [rbx+0x8],rax
    0x25fb6cc: xorps  xmm0,xmm0
    0x25fb6cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fb6d4: jmp    25fb6dc
    0x25fb6d6: xorps  xmm0,xmm0
    0x25fb6d9: movups XMMWORD PTR [rbx],xmm0
    0x25fb6dc: lea    rdi,[rsp+0x10]
    0x25fb6e1: call   1f21c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanPolicy>::~shared_ptr()@plt>
    0x25fb6e6: lea    rdi,[rsp+0x8]
    0x25fb6eb: call   1e0cc50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanPolicy>::~Allocator()@plt>
    0x25fb6f0: mov    rax,rbx
    0x25fb6f3: add    rsp,0x20
    0x25fb6f7: pop    rbx
    0x25fb6f8: pop    r14
    0x25fb6fa: pop    r15
    0x25fb6fc: ret
    0x25fb6fd: mov    rbx,rax
    0x25fb700: lea    rdi,[rsp+0x10]
    0x25fb705: call   1f21c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanPolicy>::~shared_ptr()@plt>
    0x25fb70a: jmp    25fb70f
    0x25fb70c: mov    rbx,rax
    0x25fb70f: lea    rdi,[rsp+0x8]
    0x25fb714: call   1e0cc50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanPolicy>::~Allocator()@plt>
    0x25fb719: mov    rdi,rbx
    0x25fb71c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fb680";
}
// XP2 pending 0x25fb730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanPolicy>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fb730: xor    eax,eax
    0x25fb732: cmp    QWORD PTR [rsi],0x0
    0x25fb736: sete   al
    0x25fb739: lea    eax,[rax+rax*4]
    0x25fb73c: ret
    */
    throw "TODO: reconstruct 0x25fb730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>
// XP2 pending 0x25fba60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::EffectFactory() {
    /* XP2 assembly
    0x25fba60: push   r14
    0x25fba62: push   rbx
    0x25fba63: push   rax
    0x25fba64: mov    rbx,rdi
    0x25fba67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fba6c: mov    rax,QWORD PTR [rip+0x1513185]        # 3b0ebf8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>+0x6e040>
    0x25fba73: add    rax,0x10
    0x25fba77: mov    QWORD PTR [rbx],rax
    0x25fba7a: lea    rdi,[rip+0x816dee]        # 2e1286f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xdbf>
    0x25fba81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fba86: mov    DWORD PTR [rbx+0x8],eax
    0x25fba89: add    rsp,0x8
    0x25fba8d: pop    rbx
    0x25fba8e: pop    r14
    0x25fba90: ret
    0x25fba91: mov    r14,rax
    0x25fba94: mov    rdi,rbx
    0x25fba97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fba9c: mov    rdi,r14
    0x25fba9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fba60";
}
// XP2 pending 0x25fbb80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::~EffectFactory() {
    /* XP2 assembly
    0x25fbb80: push   rbx
    0x25fbb81: mov    rbx,rdi
    0x25fbb84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fbb89: mov    rdi,rbx
    0x25fbb8c: pop    rbx
    0x25fbb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fbb80";
}
// XP2 pending 0x25fbba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::GetTypeId() const {
    /* XP2 assembly
    0x25fbba0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fbba3: ret
    */
    throw "TODO: reconstruct 0x25fbba0";
}
// XP2 pending 0x25fbbb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::GetTypeName() const {
    /* XP2 assembly
    0x25fbbb0: lea    rax,[rip+0x816cb8]        # 2e1286f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xdbf>
    0x25fbbb7: ret
    */
    throw "TODO: reconstruct 0x25fbbb0";
}
// XP2 pending 0x25fbbc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fbbc0: ret
    */
    throw "TODO: reconstruct 0x25fbbc0";
}
// XP2 pending 0x25fbbd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fbbd0: mov    al,0x1
    0x25fbbd2: ret
    */
    throw "TODO: reconstruct 0x25fbbd0";
}
// XP2 pending 0x25fbbe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fbbe0: push   r15
    0x25fbbe2: push   r14
    0x25fbbe4: push   rbx
    0x25fbbe5: sub    rsp,0x20
    0x25fbbe9: mov    r14,rdx
    0x25fbbec: mov    rbx,rdi
    0x25fbbef: lea    r15,[rsp+0x8]
    0x25fbbf4: mov    rdi,r15
    0x25fbbf7: call   1e6b370 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanResource>::Allocator()@plt>
    0x25fbbfc: lea    rdi,[rsp+0x10]
    0x25fbc01: mov    rsi,r15
    0x25fbc04: call   1ea28e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanResource> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanResource>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanResource>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanResource> const&)@plt>
    0x25fbc09: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fbc0e: test   rdi,rdi
    0x25fbc11: je     25fbc36
    0x25fbc13: mov    rsi,r14
    0x25fbc16: call   1e20780 <GameEffects::Effects::AdjustPlayerBanResource::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fbc1b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fbc20: mov    QWORD PTR [rbx],rax
    0x25fbc23: mov    rax,QWORD PTR [rsp+0x18]
    0x25fbc28: mov    QWORD PTR [rbx+0x8],rax
    0x25fbc2c: xorps  xmm0,xmm0
    0x25fbc2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fbc34: jmp    25fbc3c
    0x25fbc36: xorps  xmm0,xmm0
    0x25fbc39: movups XMMWORD PTR [rbx],xmm0
    0x25fbc3c: lea    rdi,[rsp+0x10]
    0x25fbc41: call   1f828e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanResource>::~shared_ptr()@plt>
    0x25fbc46: lea    rdi,[rsp+0x8]
    0x25fbc4b: call   1fa39b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanResource>::~Allocator()@plt>
    0x25fbc50: mov    rax,rbx
    0x25fbc53: add    rsp,0x20
    0x25fbc57: pop    rbx
    0x25fbc58: pop    r14
    0x25fbc5a: pop    r15
    0x25fbc5c: ret
    0x25fbc5d: mov    rbx,rax
    0x25fbc60: lea    rdi,[rsp+0x10]
    0x25fbc65: call   1f828e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanResource>::~shared_ptr()@plt>
    0x25fbc6a: jmp    25fbc6f
    0x25fbc6c: mov    rbx,rax
    0x25fbc6f: lea    rdi,[rsp+0x8]
    0x25fbc74: call   1fa39b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanResource>::~Allocator()@plt>
    0x25fbc79: mov    rdi,rbx
    0x25fbc7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fbbe0";
}
// XP2 pending 0x25fbc90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanResource>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fbc90: xor    eax,eax
    0x25fbc92: cmp    QWORD PTR [rsi],0x0
    0x25fbc96: sete   al
    0x25fbc99: lea    eax,[rax+rax*4]
    0x25fbc9c: ret
    */
    throw "TODO: reconstruct 0x25fbc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>
// XP2 pending 0x25fbfc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::EffectFactory() {
    /* XP2 assembly
    0x25fbfc0: push   r14
    0x25fbfc2: push   rbx
    0x25fbfc3: push   rax
    0x25fbfc4: mov    rbx,rdi
    0x25fbfc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fbfcc: mov    rax,QWORD PTR [rip+0x15108bd]        # 3b0c890 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>+0x6bc18>
    0x25fbfd3: add    rax,0x10
    0x25fbfd7: mov    QWORD PTR [rbx],rax
    0x25fbfda: lea    rdi,[rip+0x8a6e94]        # 2ea2e75 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd745>
    0x25fbfe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fbfe6: mov    DWORD PTR [rbx+0x8],eax
    0x25fbfe9: add    rsp,0x8
    0x25fbfed: pop    rbx
    0x25fbfee: pop    r14
    0x25fbff0: ret
    0x25fbff1: mov    r14,rax
    0x25fbff4: mov    rdi,rbx
    0x25fbff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fbffc: mov    rdi,r14
    0x25fbfff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fbfc0";
}
// XP2 pending 0x25fc0e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::~EffectFactory() {
    /* XP2 assembly
    0x25fc0e0: push   rbx
    0x25fc0e1: mov    rbx,rdi
    0x25fc0e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fc0e9: mov    rdi,rbx
    0x25fc0ec: pop    rbx
    0x25fc0ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fc0e0";
}
// XP2 pending 0x25fc100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::GetTypeId() const {
    /* XP2 assembly
    0x25fc100: mov    eax,DWORD PTR [rdi+0x8]
    0x25fc103: ret
    */
    throw "TODO: reconstruct 0x25fc100";
}
// XP2 pending 0x25fc110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::GetTypeName() const {
    /* XP2 assembly
    0x25fc110: lea    rax,[rip+0x8a6d5e]        # 2ea2e75 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd745>
    0x25fc117: ret
    */
    throw "TODO: reconstruct 0x25fc110";
}
// XP2 pending 0x25fc120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fc120: mov    rdi,rsi
    0x25fc123: jmp    1e7d110 <GameEffects::Effects::AdjustPlayerBanUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25fc120";
}
// XP2 pending 0x25fc130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fc130: mov    al,0x1
    0x25fc132: ret
    */
    throw "TODO: reconstruct 0x25fc130";
}
// XP2 pending 0x25fc140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fc140: push   r15
    0x25fc142: push   r14
    0x25fc144: push   rbx
    0x25fc145: sub    rsp,0x20
    0x25fc149: mov    r14,rdx
    0x25fc14c: mov    rbx,rdi
    0x25fc14f: lea    r15,[rsp+0x8]
    0x25fc154: mov    rdi,r15
    0x25fc157: call   1e30860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::Allocator()@plt>
    0x25fc15c: lea    rdi,[rsp+0x10]
    0x25fc161: mov    rsi,r15
    0x25fc164: call   1e05290 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanUnitProductionYield> const&)@plt>
    0x25fc169: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fc16e: test   rdi,rdi
    0x25fc171: je     25fc196
    0x25fc173: mov    rsi,r14
    0x25fc176: call   1e35460 <GameEffects::Effects::AdjustPlayerBanUnitProductionYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fc17b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fc180: mov    QWORD PTR [rbx],rax
    0x25fc183: mov    rax,QWORD PTR [rsp+0x18]
    0x25fc188: mov    QWORD PTR [rbx+0x8],rax
    0x25fc18c: xorps  xmm0,xmm0
    0x25fc18f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fc194: jmp    25fc19c
    0x25fc196: xorps  xmm0,xmm0
    0x25fc199: movups XMMWORD PTR [rbx],xmm0
    0x25fc19c: lea    rdi,[rsp+0x10]
    0x25fc1a1: call   1e086e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::~shared_ptr()@plt>
    0x25fc1a6: lea    rdi,[rsp+0x8]
    0x25fc1ab: call   1f309f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::~Allocator()@plt>
    0x25fc1b0: mov    rax,rbx
    0x25fc1b3: add    rsp,0x20
    0x25fc1b7: pop    rbx
    0x25fc1b8: pop    r14
    0x25fc1ba: pop    r15
    0x25fc1bc: ret
    0x25fc1bd: mov    rbx,rax
    0x25fc1c0: lea    rdi,[rsp+0x10]
    0x25fc1c5: call   1e086e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::~shared_ptr()@plt>
    0x25fc1ca: jmp    25fc1cf
    0x25fc1cc: mov    rbx,rax
    0x25fc1cf: lea    rdi,[rsp+0x8]
    0x25fc1d4: call   1f309f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::~Allocator()@plt>
    0x25fc1d9: mov    rdi,rbx
    0x25fc1dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fc140";
}
// XP2 pending 0x25fc1f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fc1f0: xor    eax,eax
    0x25fc1f2: cmp    QWORD PTR [rsi],0x0
    0x25fc1f6: sete   al
    0x25fc1f9: lea    eax,[rax+rax*4]
    0x25fc1fc: ret
    */
    throw "TODO: reconstruct 0x25fc1f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>
// XP2 pending 0x25fc520
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::EffectFactory() {
    /* XP2 assembly
    0x25fc520: push   r14
    0x25fc522: push   rbx
    0x25fc523: push   rax
    0x25fc524: mov    rbx,rdi
    0x25fc527: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fc52c: mov    rax,QWORD PTR [rip+0x152234d]        # 3b1e880 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>+0x7db48>
    0x25fc533: add    rax,0x10
    0x25fc537: mov    QWORD PTR [rbx],rax
    0x25fc53a: lea    rdi,[rip+0x8a6a2f]        # 2ea2f70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd840>
    0x25fc541: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fc546: mov    DWORD PTR [rbx+0x8],eax
    0x25fc549: add    rsp,0x8
    0x25fc54d: pop    rbx
    0x25fc54e: pop    r14
    0x25fc550: ret
    0x25fc551: mov    r14,rax
    0x25fc554: mov    rdi,rbx
    0x25fc557: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fc55c: mov    rdi,r14
    0x25fc55f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fc520";
}
// XP2 pending 0x25fc640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25fc640: push   rbx
    0x25fc641: mov    rbx,rdi
    0x25fc644: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fc649: mov    rdi,rbx
    0x25fc64c: pop    rbx
    0x25fc64d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fc640";
}
// XP2 pending 0x25fc660
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25fc660: mov    eax,DWORD PTR [rdi+0x8]
    0x25fc663: ret
    */
    throw "TODO: reconstruct 0x25fc660";
}
// XP2 pending 0x25fc670
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25fc670: lea    rax,[rip+0x8a68f9]        # 2ea2f70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd840>
    0x25fc677: ret
    */
    throw "TODO: reconstruct 0x25fc670";
}
// XP2 pending 0x25fc680
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fc680: ret
    */
    throw "TODO: reconstruct 0x25fc680";
}
// XP2 pending 0x25fc690
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fc690: mov    al,0x1
    0x25fc692: ret
    */
    throw "TODO: reconstruct 0x25fc690";
}
// XP2 pending 0x25fc6a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fc6a0: push   r15
    0x25fc6a2: push   r14
    0x25fc6a4: push   rbx
    0x25fc6a5: sub    rsp,0x20
    0x25fc6a9: mov    r14,rdx
    0x25fc6ac: mov    rbx,rdi
    0x25fc6af: lea    r15,[rsp+0x8]
    0x25fc6b4: mov    rdi,r15
    0x25fc6b7: call   1f41990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBidCostModifier>::Allocator()@plt>
    0x25fc6bc: lea    rdi,[rsp+0x10]
    0x25fc6c1: mov    rsi,r15
    0x25fc6c4: call   1eb5910 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBidCostModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBidCostModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBidCostModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBidCostModifier> const&)@plt>
    0x25fc6c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fc6ce: test   rdi,rdi
    0x25fc6d1: je     25fc6f6
    0x25fc6d3: mov    rsi,r14
    0x25fc6d6: call   1f2ac90 <GameEffects::Effects::AdjustPlayerBidCostModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fc6db: mov    rax,QWORD PTR [rsp+0x10]
    0x25fc6e0: mov    QWORD PTR [rbx],rax
    0x25fc6e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25fc6e8: mov    QWORD PTR [rbx+0x8],rax
    0x25fc6ec: xorps  xmm0,xmm0
    0x25fc6ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fc6f4: jmp    25fc6fc
    0x25fc6f6: xorps  xmm0,xmm0
    0x25fc6f9: movups XMMWORD PTR [rbx],xmm0
    0x25fc6fc: lea    rdi,[rsp+0x10]
    0x25fc701: call   1f93e00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBidCostModifier>::~shared_ptr()@plt>
    0x25fc706: lea    rdi,[rsp+0x8]
    0x25fc70b: call   1e13140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBidCostModifier>::~Allocator()@plt>
    0x25fc710: mov    rax,rbx
    0x25fc713: add    rsp,0x20
    0x25fc717: pop    rbx
    0x25fc718: pop    r14
    0x25fc71a: pop    r15
    0x25fc71c: ret
    0x25fc71d: mov    rbx,rax
    0x25fc720: lea    rdi,[rsp+0x10]
    0x25fc725: call   1f93e00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBidCostModifier>::~shared_ptr()@plt>
    0x25fc72a: jmp    25fc72f
    0x25fc72c: mov    rbx,rax
    0x25fc72f: lea    rdi,[rsp+0x8]
    0x25fc734: call   1e13140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBidCostModifier>::~Allocator()@plt>
    0x25fc739: mov    rdi,rbx
    0x25fc73c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fc6a0";
}
// XP2 pending 0x25fc750
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBidCostModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fc750: xor    eax,eax
    0x25fc752: cmp    QWORD PTR [rsi],0x0
    0x25fc756: sete   al
    0x25fc759: lea    eax,[rax+rax*4]
    0x25fc75c: ret
    */
    throw "TODO: reconstruct 0x25fc750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>
// XP2 pending 0x25fca80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::EffectFactory() {
    /* XP2 assembly
    0x25fca80: push   r14
    0x25fca82: push   rbx
    0x25fca83: push   rax
    0x25fca84: mov    rbx,rdi
    0x25fca87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fca8c: mov    rax,QWORD PTR [rip+0x151d3a5]        # 3b19e38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>+0x79040>
    0x25fca93: add    rax,0x10
    0x25fca97: mov    QWORD PTR [rbx],rax
    0x25fca9a: lea    rdi,[rip+0x815aa3]        # 2e12544 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa94>
    0x25fcaa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fcaa6: mov    DWORD PTR [rbx+0x8],eax
    0x25fcaa9: add    rsp,0x8
    0x25fcaad: pop    rbx
    0x25fcaae: pop    r14
    0x25fcab0: ret
    0x25fcab1: mov    r14,rax
    0x25fcab4: mov    rdi,rbx
    0x25fcab7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fcabc: mov    rdi,r14
    0x25fcabf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fca80";
}
// XP2 pending 0x25fcba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::~EffectFactory() {
    /* XP2 assembly
    0x25fcba0: push   rbx
    0x25fcba1: mov    rbx,rdi
    0x25fcba4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fcba9: mov    rdi,rbx
    0x25fcbac: pop    rbx
    0x25fcbad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fcba0";
}
// XP2 pending 0x25fcbc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::GetTypeId() const {
    /* XP2 assembly
    0x25fcbc0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fcbc3: ret
    */
    throw "TODO: reconstruct 0x25fcbc0";
}
// XP2 pending 0x25fcbd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::GetTypeName() const {
    /* XP2 assembly
    0x25fcbd0: lea    rax,[rip+0x81596d]        # 2e12544 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa94>
    0x25fcbd7: ret
    */
    throw "TODO: reconstruct 0x25fcbd0";
}
// XP2 pending 0x25fcbe0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fcbe0: mov    rdi,rsi
    0x25fcbe3: jmp    1e67780 <GameEffects::Effects::AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25fcbe0";
}
// XP2 pending 0x25fcbf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fcbf0: mov    al,0x1
    0x25fcbf2: ret
    */
    throw "TODO: reconstruct 0x25fcbf0";
}
// XP2 pending 0x25fcc00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fcc00: push   r15
    0x25fcc02: push   r14
    0x25fcc04: push   rbx
    0x25fcc05: sub    rsp,0x20
    0x25fcc09: mov    r14,rdx
    0x25fcc0c: mov    rbx,rdi
    0x25fcc0f: lea    r15,[rsp+0x8]
    0x25fcc14: mov    rdi,r15
    0x25fcc17: call   1ee2110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::Allocator()@plt>
    0x25fcc1c: lea    rdi,[rsp+0x10]
    0x25fcc21: mov    rsi,r15
    0x25fcc24: call   1e8b180 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield> const&)@plt>
    0x25fcc29: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fcc2e: test   rdi,rdi
    0x25fcc31: je     25fcc56
    0x25fcc33: mov    rsi,r14
    0x25fcc36: call   1e2f130 <GameEffects::Effects::AdjustPlayerBuffUnitProductionYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fcc3b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fcc40: mov    QWORD PTR [rbx],rax
    0x25fcc43: mov    rax,QWORD PTR [rsp+0x18]
    0x25fcc48: mov    QWORD PTR [rbx+0x8],rax
    0x25fcc4c: xorps  xmm0,xmm0
    0x25fcc4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fcc54: jmp    25fcc5c
    0x25fcc56: xorps  xmm0,xmm0
    0x25fcc59: movups XMMWORD PTR [rbx],xmm0
    0x25fcc5c: lea    rdi,[rsp+0x10]
    0x25fcc61: call   1e43820 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::~shared_ptr()@plt>
    0x25fcc66: lea    rdi,[rsp+0x8]
    0x25fcc6b: call   1e60280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::~Allocator()@plt>
    0x25fcc70: mov    rax,rbx
    0x25fcc73: add    rsp,0x20
    0x25fcc77: pop    rbx
    0x25fcc78: pop    r14
    0x25fcc7a: pop    r15
    0x25fcc7c: ret
    0x25fcc7d: mov    rbx,rax
    0x25fcc80: lea    rdi,[rsp+0x10]
    0x25fcc85: call   1e43820 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::~shared_ptr()@plt>
    0x25fcc8a: jmp    25fcc8f
    0x25fcc8c: mov    rbx,rax
    0x25fcc8f: lea    rdi,[rsp+0x8]
    0x25fcc94: call   1e60280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::~Allocator()@plt>
    0x25fcc99: mov    rdi,rbx
    0x25fcc9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fcc00";
}
// XP2 pending 0x25fccb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuffUnitProductionYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fccb0: xor    eax,eax
    0x25fccb2: cmp    QWORD PTR [rsi],0x0
    0x25fccb6: sete   al
    0x25fccb9: lea    eax,[rax+rax*4]
    0x25fccbc: ret
    */
    throw "TODO: reconstruct 0x25fccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>
// XP2 pending 0x25fcfe0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::EffectFactory() {
    /* XP2 assembly
    0x25fcfe0: push   r14
    0x25fcfe2: push   rbx
    0x25fcfe3: push   rax
    0x25fcfe4: mov    rbx,rdi
    0x25fcfe7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fcfec: mov    rax,QWORD PTR [rip+0x150c5bd]        # 3b095b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>+0x686f8>
    0x25fcff3: add    rax,0x10
    0x25fcff7: mov    QWORD PTR [rbx],rax
    0x25fcffa: lea    rdi,[rip+0x8158b6]        # 2e128b7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe07>
    0x25fd001: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fd006: mov    DWORD PTR [rbx+0x8],eax
    0x25fd009: add    rsp,0x8
    0x25fd00d: pop    rbx
    0x25fd00e: pop    r14
    0x25fd010: ret
    0x25fd011: mov    r14,rax
    0x25fd014: mov    rdi,rbx
    0x25fd017: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fd01c: mov    rdi,r14
    0x25fd01f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fcfe0";
}
// XP2 pending 0x25fd100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25fd100: push   rbx
    0x25fd101: mov    rbx,rdi
    0x25fd104: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fd109: mov    rdi,rbx
    0x25fd10c: pop    rbx
    0x25fd10d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fd100";
}
// XP2 pending 0x25fd120
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25fd120: mov    eax,DWORD PTR [rdi+0x8]
    0x25fd123: ret
    */
    throw "TODO: reconstruct 0x25fd120";
}
// XP2 pending 0x25fd130
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25fd130: lea    rax,[rip+0x815780]        # 2e128b7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe07>
    0x25fd137: ret
    */
    throw "TODO: reconstruct 0x25fd130";
}
// XP2 pending 0x25fd140
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fd140: ret
    */
    throw "TODO: reconstruct 0x25fd140";
}
// XP2 pending 0x25fd150
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fd150: mov    al,0x1
    0x25fd152: ret
    */
    throw "TODO: reconstruct 0x25fd150";
}
// XP2 pending 0x25fd160
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fd160: push   r15
    0x25fd162: push   r14
    0x25fd164: push   rbx
    0x25fd165: sub    rsp,0x20
    0x25fd169: mov    r14,rdx
    0x25fd16c: mov    rbx,rdi
    0x25fd16f: lea    r15,[rsp+0x8]
    0x25fd174: mov    rdi,r15
    0x25fd177: call   1e897c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuildingFavor>::Allocator()@plt>
    0x25fd17c: lea    rdi,[rsp+0x10]
    0x25fd181: mov    rsi,r15
    0x25fd184: call   1e463b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuildingFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuildingFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuildingFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuildingFavor> const&)@plt>
    0x25fd189: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fd18e: test   rdi,rdi
    0x25fd191: je     25fd1b6
    0x25fd193: mov    rsi,r14
    0x25fd196: call   1ef2db0 <GameEffects::Effects::AdjustPlayerBuildingFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fd19b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fd1a0: mov    QWORD PTR [rbx],rax
    0x25fd1a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25fd1a8: mov    QWORD PTR [rbx+0x8],rax
    0x25fd1ac: xorps  xmm0,xmm0
    0x25fd1af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fd1b4: jmp    25fd1bc
    0x25fd1b6: xorps  xmm0,xmm0
    0x25fd1b9: movups XMMWORD PTR [rbx],xmm0
    0x25fd1bc: lea    rdi,[rsp+0x10]
    0x25fd1c1: call   1fb3360 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuildingFavor>::~shared_ptr()@plt>
    0x25fd1c6: lea    rdi,[rsp+0x8]
    0x25fd1cb: call   1ee2e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuildingFavor>::~Allocator()@plt>
    0x25fd1d0: mov    rax,rbx
    0x25fd1d3: add    rsp,0x20
    0x25fd1d7: pop    rbx
    0x25fd1d8: pop    r14
    0x25fd1da: pop    r15
    0x25fd1dc: ret
    0x25fd1dd: mov    rbx,rax
    0x25fd1e0: lea    rdi,[rsp+0x10]
    0x25fd1e5: call   1fb3360 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerBuildingFavor>::~shared_ptr()@plt>
    0x25fd1ea: jmp    25fd1ef
    0x25fd1ec: mov    rbx,rax
    0x25fd1ef: lea    rdi,[rsp+0x8]
    0x25fd1f4: call   1ee2e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerBuildingFavor>::~Allocator()@plt>
    0x25fd1f9: mov    rdi,rbx
    0x25fd1fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fd160";
}
// XP2 pending 0x25fd210
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerBuildingFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fd210: xor    eax,eax
    0x25fd212: cmp    QWORD PTR [rsi],0x0
    0x25fd216: sete   al
    0x25fd219: lea    eax,[rax+rax*4]
    0x25fd21c: ret
    */
    throw "TODO: reconstruct 0x25fd210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>
// XP2 pending 0x25fd540
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::EffectFactory() {
    /* XP2 assembly
    0x25fd540: push   r14
    0x25fd542: push   rbx
    0x25fd543: push   rax
    0x25fd544: mov    rbx,rdi
    0x25fd547: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fd54c: mov    rax,QWORD PTR [rip+0x150ce9d]        # 3b0a3f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>+0x69478>
    0x25fd553: add    rax,0x10
    0x25fd557: mov    QWORD PTR [rbx],rax
    0x25fd55a: lea    rdi,[rip+0x8a5b23]        # 2ea3084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd954>
    0x25fd561: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fd566: mov    DWORD PTR [rbx+0x8],eax
    0x25fd569: add    rsp,0x8
    0x25fd56d: pop    rbx
    0x25fd56e: pop    r14
    0x25fd570: ret
    0x25fd571: mov    r14,rax
    0x25fd574: mov    rdi,rbx
    0x25fd577: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fd57c: mov    rdi,r14
    0x25fd57f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fd540";
}
// XP2 pending 0x25fd660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::~EffectFactory() {
    /* XP2 assembly
    0x25fd660: push   rbx
    0x25fd661: mov    rbx,rdi
    0x25fd664: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fd669: mov    rdi,rbx
    0x25fd66c: pop    rbx
    0x25fd66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fd660";
}
// XP2 pending 0x25fd680
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::GetTypeId() const {
    /* XP2 assembly
    0x25fd680: mov    eax,DWORD PTR [rdi+0x8]
    0x25fd683: ret
    */
    throw "TODO: reconstruct 0x25fd680";
}
// XP2 pending 0x25fd690
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::GetTypeName() const {
    /* XP2 assembly
    0x25fd690: lea    rax,[rip+0x8a59ed]        # 2ea3084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd954>
    0x25fd697: ret
    */
    throw "TODO: reconstruct 0x25fd690";
}
// XP2 pending 0x25fd6a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fd6a0: ret
    */
    throw "TODO: reconstruct 0x25fd6a0";
}
// XP2 pending 0x25fd6b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fd6b0: mov    al,0x1
    0x25fd6b2: ret
    */
    throw "TODO: reconstruct 0x25fd6b0";
}
// XP2 pending 0x25fd6c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fd6c0: push   r15
    0x25fd6c2: push   r14
    0x25fd6c4: push   rbx
    0x25fd6c5: sub    rsp,0x20
    0x25fd6c9: mov    r14,rdx
    0x25fd6cc: mov    rbx,rdi
    0x25fd6cf: lea    r15,[rsp+0x8]
    0x25fd6d4: mov    rdi,r15
    0x25fd6d7: call   1eeb510 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCapital>::Allocator()@plt>
    0x25fd6dc: lea    rdi,[rsp+0x10]
    0x25fd6e1: mov    rsi,r15
    0x25fd6e4: call   1f0bf90 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCapital> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCapital>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCapital>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCapital> const&)@plt>
    0x25fd6e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fd6ee: test   rdi,rdi
    0x25fd6f1: je     25fd716
    0x25fd6f3: mov    rsi,r14
    0x25fd6f6: call   1f12570 <GameEffects::Effects::AdjustPlayerCapital::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fd6fb: mov    rax,QWORD PTR [rsp+0x10]
    0x25fd700: mov    QWORD PTR [rbx],rax
    0x25fd703: mov    rax,QWORD PTR [rsp+0x18]
    0x25fd708: mov    QWORD PTR [rbx+0x8],rax
    0x25fd70c: xorps  xmm0,xmm0
    0x25fd70f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fd714: jmp    25fd71c
    0x25fd716: xorps  xmm0,xmm0
    0x25fd719: movups XMMWORD PTR [rbx],xmm0
    0x25fd71c: lea    rdi,[rsp+0x10]
    0x25fd721: call   1ebaba0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCapital>::~shared_ptr()@plt>
    0x25fd726: lea    rdi,[rsp+0x8]
    0x25fd72b: call   1f0bee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCapital>::~Allocator()@plt>
    0x25fd730: mov    rax,rbx
    0x25fd733: add    rsp,0x20
    0x25fd737: pop    rbx
    0x25fd738: pop    r14
    0x25fd73a: pop    r15
    0x25fd73c: ret
    0x25fd73d: mov    rbx,rax
    0x25fd740: lea    rdi,[rsp+0x10]
    0x25fd745: call   1ebaba0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCapital>::~shared_ptr()@plt>
    0x25fd74a: jmp    25fd74f
    0x25fd74c: mov    rbx,rax
    0x25fd74f: lea    rdi,[rsp+0x8]
    0x25fd754: call   1f0bee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCapital>::~Allocator()@plt>
    0x25fd759: mov    rdi,rbx
    0x25fd75c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fd6c0";
}
// XP2 pending 0x25fd770
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fd770: xor    eax,eax
    0x25fd772: cmp    QWORD PTR [rsi],0x0
    0x25fd776: sete   al
    0x25fd779: lea    eax,[rax+rax*4]
    0x25fd77c: ret
    */
    throw "TODO: reconstruct 0x25fd770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>
// XP2 pending 0x2493230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::EffectFactory() {
    /* XP2 assembly
    0x2493230: push   r14
    0x2493232: push   rbx
    0x2493233: push   rax
    0x2493234: mov    rbx,rdi
    0x2493237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249323c: mov    rax,QWORD PTR [rip+0x16856b5]        # 3b188f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>+0x9f490>
    0x2493243: add    rax,0x10
    0x2493247: mov    QWORD PTR [rbx],rax
    0x249324a: lea    rdi,[rip+0xa04c5e]        # 2e97eaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x277f>
    0x2493251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2493256: mov    DWORD PTR [rbx+0x8],eax
    0x2493259: add    rsp,0x8
    0x249325d: pop    rbx
    0x249325e: pop    r14
    0x2493260: ret
    0x2493261: mov    r14,rax
    0x2493264: mov    rdi,rbx
    0x2493267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249326c: mov    rdi,r14
    0x249326f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2493230";
}
// XP2 pending 0x2493350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::~EffectFactory() {
    /* XP2 assembly
    0x2493350: push   rbx
    0x2493351: mov    rbx,rdi
    0x2493354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2493359: mov    rdi,rbx
    0x249335c: pop    rbx
    0x249335d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2493350";
}
// XP2 pending 0x2493370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::GetTypeId() const {
    /* XP2 assembly
    0x2493370: mov    eax,DWORD PTR [rdi+0x8]
    0x2493373: ret
    */
    throw "TODO: reconstruct 0x2493370";
}
// XP2 pending 0x2493380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::GetTypeName() const {
    /* XP2 assembly
    0x2493380: lea    rax,[rip+0xa04b28]        # 2e97eaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x277f>
    0x2493387: ret
    */
    throw "TODO: reconstruct 0x2493380";
}
// XP2 pending 0x2493390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2493390: ret
    */
    throw "TODO: reconstruct 0x2493390";
}
// XP2 pending 0x24933a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24933a0: mov    al,0x1
    0x24933a2: ret
    */
    throw "TODO: reconstruct 0x24933a0";
}
// XP2 pending 0x24933b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24933b0: push   r15
    0x24933b2: push   r14
    0x24933b4: push   rbx
    0x24933b5: sub    rsp,0x20
    0x24933b9: mov    r14,rdx
    0x24933bc: mov    rbx,rdi
    0x24933bf: lea    r15,[rsp+0x8]
    0x24933c4: mov    rdi,r15
    0x24933c7: call   1e41ba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCityTiles>::Allocator()@plt>
    0x24933cc: lea    rdi,[rsp+0x10]
    0x24933d1: mov    rsi,r15
    0x24933d4: call   1f2fcf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCityTiles> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCityTiles>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCityTiles>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCityTiles> const&)@plt>
    0x24933d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24933de: test   rdi,rdi
    0x24933e1: je     2493406
    0x24933e3: mov    rsi,r14
    0x24933e6: call   1e20250 <GameEffects::Effects::AdjustPlayerCityTiles::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24933eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24933f0: mov    QWORD PTR [rbx],rax
    0x24933f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24933f8: mov    QWORD PTR [rbx+0x8],rax
    0x24933fc: xorps  xmm0,xmm0
    0x24933ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2493404: jmp    249340c
    0x2493406: xorps  xmm0,xmm0
    0x2493409: movups XMMWORD PTR [rbx],xmm0
    0x249340c: lea    rdi,[rsp+0x10]
    0x2493411: call   1ee2dd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCityTiles>::~shared_ptr()@plt>
    0x2493416: lea    rdi,[rsp+0x8]
    0x249341b: call   1e0ba70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCityTiles>::~Allocator()@plt>
    0x2493420: mov    rax,rbx
    0x2493423: add    rsp,0x20
    0x2493427: pop    rbx
    0x2493428: pop    r14
    0x249342a: pop    r15
    0x249342c: ret
    0x249342d: mov    rbx,rax
    0x2493430: lea    rdi,[rsp+0x10]
    0x2493435: call   1ee2dd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCityTiles>::~shared_ptr()@plt>
    0x249343a: jmp    249343f
    0x249343c: mov    rbx,rax
    0x249343f: lea    rdi,[rsp+0x8]
    0x2493444: call   1e0ba70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCityTiles>::~Allocator()@plt>
    0x2493449: mov    rdi,rbx
    0x249344c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24933b0";
}
// XP2 pending 0x2493460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCityTiles>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2493460: xor    eax,eax
    0x2493462: cmp    QWORD PTR [rsi],0x0
    0x2493466: sete   al
    0x2493469: lea    eax,[rax+rax*4]
    0x249346c: ret
    */
    throw "TODO: reconstruct 0x2493460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>
// XP2 pending 0x2493790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::EffectFactory() {
    /* XP2 assembly
    0x2493790: push   r14
    0x2493792: push   rbx
    0x2493793: push   rax
    0x2493794: mov    rbx,rdi
    0x2493797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249379c: mov    rax,QWORD PTR [rip+0x168701d]        # 3b1a7c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>+0xa1298>
    0x24937a3: add    rax,0x10
    0x24937a7: mov    QWORD PTR [rbx],rax
    0x24937aa: lea    rdi,[rip+0xa0471e]        # 2e97ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x279f>
    0x24937b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24937b6: mov    DWORD PTR [rbx+0x8],eax
    0x24937b9: add    rsp,0x8
    0x24937bd: pop    rbx
    0x24937be: pop    r14
    0x24937c0: ret
    0x24937c1: mov    r14,rax
    0x24937c4: mov    rdi,rbx
    0x24937c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24937cc: mov    rdi,r14
    0x24937cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2493790";
}
// XP2 pending 0x24938b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::~EffectFactory() {
    /* XP2 assembly
    0x24938b0: push   rbx
    0x24938b1: mov    rbx,rdi
    0x24938b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24938b9: mov    rdi,rbx
    0x24938bc: pop    rbx
    0x24938bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24938b0";
}
// XP2 pending 0x24938d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::GetTypeId() const {
    /* XP2 assembly
    0x24938d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24938d3: ret
    */
    throw "TODO: reconstruct 0x24938d0";
}
// XP2 pending 0x24938e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::GetTypeName() const {
    /* XP2 assembly
    0x24938e0: lea    rax,[rip+0xa045e8]        # 2e97ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x279f>
    0x24938e7: ret
    */
    throw "TODO: reconstruct 0x24938e0";
}
// XP2 pending 0x24938f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24938f0: ret
    */
    throw "TODO: reconstruct 0x24938f0";
}
// XP2 pending 0x2493900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2493900: mov    al,0x1
    0x2493902: ret
    */
    throw "TODO: reconstruct 0x2493900";
}
// XP2 pending 0x2493910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2493910: push   r15
    0x2493912: push   r14
    0x2493914: push   rbx
    0x2493915: sub    rsp,0x20
    0x2493919: mov    r14,rdx
    0x249391c: mov    rbx,rdi
    0x249391f: lea    r15,[rsp+0x8]
    0x2493924: mov    rdi,r15
    0x2493927: call   1e42b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::Allocator()@plt>
    0x249392c: lea    rdi,[rsp+0x10]
    0x2493931: mov    rsi,r15
    0x2493934: call   1f62870 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel> const&)@plt>
    0x2493939: mov    rdi,QWORD PTR [rsp+0x10]
    0x249393e: test   rdi,rdi
    0x2493941: je     2493966
    0x2493943: mov    rsi,r14
    0x2493946: call   1e7eeb0 <GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249394b: mov    rax,QWORD PTR [rsp+0x10]
    0x2493950: mov    QWORD PTR [rbx],rax
    0x2493953: mov    rax,QWORD PTR [rsp+0x18]
    0x2493958: mov    QWORD PTR [rbx+0x8],rax
    0x249395c: xorps  xmm0,xmm0
    0x249395f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2493964: jmp    249396c
    0x2493966: xorps  xmm0,xmm0
    0x2493969: movups XMMWORD PTR [rbx],xmm0
    0x249396c: lea    rdi,[rsp+0x10]
    0x2493971: call   1f372d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::~shared_ptr()@plt>
    0x2493976: lea    rdi,[rsp+0x8]
    0x249397b: call   1f6f5e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::~Allocator()@plt>
    0x2493980: mov    rax,rbx
    0x2493983: add    rsp,0x20
    0x2493987: pop    rbx
    0x2493988: pop    r14
    0x249398a: pop    r15
    0x249398c: ret
    0x249398d: mov    rbx,rax
    0x2493990: lea    rdi,[rsp+0x10]
    0x2493995: call   1f372d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::~shared_ptr()@plt>
    0x249399a: jmp    249399f
    0x249399c: mov    rbx,rax
    0x249399f: lea    rdi,[rsp+0x8]
    0x24939a4: call   1f6f5e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::~Allocator()@plt>
    0x24939a9: mov    rdi,rbx
    0x24939ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2493910";
}
// XP2 pending 0x24939c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24939c0: xor    eax,eax
    0x24939c2: cmp    QWORD PTR [rsi],0x0
    0x24939c6: sete   al
    0x24939c9: lea    eax,[rax+rax*4]
    0x24939cc: ret
    */
    throw "TODO: reconstruct 0x24939c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>
// XP2 pending 0x25860e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::EffectFactory() {
    /* XP2 assembly
    0x25860e0: push   r14
    0x25860e2: push   rbx
    0x25860e3: push   rax
    0x25860e4: mov    rbx,rdi
    0x25860e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25860ec: mov    rax,QWORD PTR [rip+0x158ad35]        # 3b10e28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>+0x7ce80>
    0x25860f3: add    rax,0x10
    0x25860f7: mov    QWORD PTR [rbx],rax
    0x25860fa: lea    rdi,[rip+0x91840b]        # 2e9e50c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ddc>
    0x2586101: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2586106: mov    DWORD PTR [rbx+0x8],eax
    0x2586109: add    rsp,0x8
    0x258610d: pop    rbx
    0x258610e: pop    r14
    0x2586110: ret
    0x2586111: mov    r14,rax
    0x2586114: mov    rdi,rbx
    0x2586117: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258611c: mov    rdi,r14
    0x258611f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25860e0";
}
// XP2 pending 0x2586200
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::~EffectFactory() {
    /* XP2 assembly
    0x2586200: push   rbx
    0x2586201: mov    rbx,rdi
    0x2586204: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2586209: mov    rdi,rbx
    0x258620c: pop    rbx
    0x258620d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2586200";
}
// XP2 pending 0x2586220
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::GetTypeId() const {
    /* XP2 assembly
    0x2586220: mov    eax,DWORD PTR [rdi+0x8]
    0x2586223: ret
    */
    throw "TODO: reconstruct 0x2586220";
}
// XP2 pending 0x2586230
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::GetTypeName() const {
    /* XP2 assembly
    0x2586230: lea    rax,[rip+0x9182d5]        # 2e9e50c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ddc>
    0x2586237: ret
    */
    throw "TODO: reconstruct 0x2586230";
}
// XP2 pending 0x2586240
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2586240: ret
    */
    throw "TODO: reconstruct 0x2586240";
}
// XP2 pending 0x2586250
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2586250: mov    al,0x1
    0x2586252: ret
    */
    throw "TODO: reconstruct 0x2586250";
}
// XP2 pending 0x2586260
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2586260: push   r15
    0x2586262: push   r14
    0x2586264: push   rbx
    0x2586265: sub    rsp,0x20
    0x2586269: mov    r14,rdx
    0x258626c: mov    rbx,rdi
    0x258626f: lea    r15,[rsp+0x8]
    0x2586274: mov    rdi,r15
    0x2586277: call   1f97c30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::Allocator()@plt>
    0x258627c: lea    rdi,[rsp+0x10]
    0x2586281: mov    rsi,r15
    0x2586284: call   1e07cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital> const&)@plt>
    0x2586289: mov    rdi,QWORD PTR [rsp+0x10]
    0x258628e: test   rdi,rdi
    0x2586291: je     25862b6
    0x2586293: mov    rsi,r14
    0x2586296: call   1ee2fa0 <GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258629b: mov    rax,QWORD PTR [rsp+0x10]
    0x25862a0: mov    QWORD PTR [rbx],rax
    0x25862a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25862a8: mov    QWORD PTR [rbx+0x8],rax
    0x25862ac: xorps  xmm0,xmm0
    0x25862af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25862b4: jmp    25862bc
    0x25862b6: xorps  xmm0,xmm0
    0x25862b9: movups XMMWORD PTR [rbx],xmm0
    0x25862bc: lea    rdi,[rsp+0x10]
    0x25862c1: call   1e36830 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::~shared_ptr()@plt>
    0x25862c6: lea    rdi,[rsp+0x8]
    0x25862cb: call   1ebd1b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::~Allocator()@plt>
    0x25862d0: mov    rax,rbx
    0x25862d3: add    rsp,0x20
    0x25862d7: pop    rbx
    0x25862d8: pop    r14
    0x25862da: pop    r15
    0x25862dc: ret
    0x25862dd: mov    rbx,rax
    0x25862e0: lea    rdi,[rsp+0x10]
    0x25862e5: call   1e36830 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::~shared_ptr()@plt>
    0x25862ea: jmp    25862ef
    0x25862ec: mov    rbx,rax
    0x25862ef: lea    rdi,[rsp+0x8]
    0x25862f4: call   1ebd1b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::~Allocator()@plt>
    0x25862f9: mov    rdi,rbx
    0x25862fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2586260";
}
// XP2 pending 0x2586310
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCulturalIdentityPressureRadiusFromCapital>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2586310: xor    eax,eax
    0x2586312: cmp    QWORD PTR [rsi],0x0
    0x2586316: sete   al
    0x2586319: lea    eax,[rax+rax*4]
    0x258631c: ret
    */
    throw "TODO: reconstruct 0x2586310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>
// XP2 pending 0x25fdaa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::EffectFactory() {
    /* XP2 assembly
    0x25fdaa0: push   r14
    0x25fdaa2: push   rbx
    0x25fdaa3: push   rax
    0x25fdaa4: mov    rbx,rdi
    0x25fdaa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fdaac: mov    rax,QWORD PTR [rip+0x1516b2d]        # 3b145e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>+0x735a8>
    0x25fdab3: add    rax,0x10
    0x25fdab7: mov    QWORD PTR [rbx],rax
    0x25fdaba: lea    rdi,[rip+0x814e45]        # 2e12906 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe56>
    0x25fdac1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fdac6: mov    DWORD PTR [rbx+0x8],eax
    0x25fdac9: add    rsp,0x8
    0x25fdacd: pop    rbx
    0x25fdace: pop    r14
    0x25fdad0: ret
    0x25fdad1: mov    r14,rax
    0x25fdad4: mov    rdi,rbx
    0x25fdad7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fdadc: mov    rdi,r14
    0x25fdadf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fdaa0";
}
// XP2 pending 0x25fdbc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::~EffectFactory() {
    /* XP2 assembly
    0x25fdbc0: push   rbx
    0x25fdbc1: mov    rbx,rdi
    0x25fdbc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fdbc9: mov    rdi,rbx
    0x25fdbcc: pop    rbx
    0x25fdbcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fdbc0";
}
// XP2 pending 0x25fdbe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::GetTypeId() const {
    /* XP2 assembly
    0x25fdbe0: mov    eax,DWORD PTR [rdi+0x8]
    0x25fdbe3: ret
    */
    throw "TODO: reconstruct 0x25fdbe0";
}
// XP2 pending 0x25fdbf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::GetTypeName() const {
    /* XP2 assembly
    0x25fdbf0: lea    rax,[rip+0x814d0f]        # 2e12906 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe56>
    0x25fdbf7: ret
    */
    throw "TODO: reconstruct 0x25fdbf0";
}
// XP2 pending 0x25fdc00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fdc00: ret
    */
    throw "TODO: reconstruct 0x25fdc00";
}
// XP2 pending 0x25fdc10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fdc10: mov    al,0x1
    0x25fdc12: ret
    */
    throw "TODO: reconstruct 0x25fdc10";
}
// XP2 pending 0x25fdc20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fdc20: push   r15
    0x25fdc22: push   r14
    0x25fdc24: push   rbx
    0x25fdc25: sub    rsp,0x20
    0x25fdc29: mov    r14,rdx
    0x25fdc2c: mov    rbx,rdi
    0x25fdc2f: lea    r15,[rsp+0x8]
    0x25fdc34: mov    rdi,r15
    0x25fdc37: call   1e78740 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerDiplomaticVP>::Allocator()@plt>
    0x25fdc3c: lea    rdi,[rsp+0x10]
    0x25fdc41: mov    rsi,r15
    0x25fdc44: call   1e7f890 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerDiplomaticVP> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerDiplomaticVP>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerDiplomaticVP>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerDiplomaticVP> const&)@plt>
    0x25fdc49: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fdc4e: test   rdi,rdi
    0x25fdc51: je     25fdc76
    0x25fdc53: mov    rsi,r14
    0x25fdc56: call   1e843b0 <GameEffects::Effects::AdjustPlayerDiplomaticVP::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fdc5b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fdc60: mov    QWORD PTR [rbx],rax
    0x25fdc63: mov    rax,QWORD PTR [rsp+0x18]
    0x25fdc68: mov    QWORD PTR [rbx+0x8],rax
    0x25fdc6c: xorps  xmm0,xmm0
    0x25fdc6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fdc74: jmp    25fdc7c
    0x25fdc76: xorps  xmm0,xmm0
    0x25fdc79: movups XMMWORD PTR [rbx],xmm0
    0x25fdc7c: lea    rdi,[rsp+0x10]
    0x25fdc81: call   1f12600 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerDiplomaticVP>::~shared_ptr()@plt>
    0x25fdc86: lea    rdi,[rsp+0x8]
    0x25fdc8b: call   1e4cf90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerDiplomaticVP>::~Allocator()@plt>
    0x25fdc90: mov    rax,rbx
    0x25fdc93: add    rsp,0x20
    0x25fdc97: pop    rbx
    0x25fdc98: pop    r14
    0x25fdc9a: pop    r15
    0x25fdc9c: ret
    0x25fdc9d: mov    rbx,rax
    0x25fdca0: lea    rdi,[rsp+0x10]
    0x25fdca5: call   1f12600 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerDiplomaticVP>::~shared_ptr()@plt>
    0x25fdcaa: jmp    25fdcaf
    0x25fdcac: mov    rbx,rax
    0x25fdcaf: lea    rdi,[rsp+0x8]
    0x25fdcb4: call   1e4cf90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerDiplomaticVP>::~Allocator()@plt>
    0x25fdcb9: mov    rdi,rbx
    0x25fdcbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fdc20";
}
// XP2 pending 0x25fdcd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fdcd0: xor    eax,eax
    0x25fdcd2: cmp    QWORD PTR [rsi],0x0
    0x25fdcd6: sete   al
    0x25fdcd9: lea    eax,[rax+rax*4]
    0x25fdcdc: ret
    */
    throw "TODO: reconstruct 0x25fdcd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>
// XP2 pending 0x2493cf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::EffectFactory() {
    /* XP2 assembly
    0x2493cf0: push   r14
    0x2493cf2: push   rbx
    0x2493cf3: push   rax
    0x2493cf4: mov    rbx,rdi
    0x2493cf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2493cfc: mov    rax,QWORD PTR [rip+0x168c52d]        # 3b20230 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>+0xa6c48>
    0x2493d03: add    rax,0x10
    0x2493d07: mov    QWORD PTR [rbx],rax
    0x2493d0a: lea    rdi,[rip+0xa04200]        # 2e97f11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x27e1>
    0x2493d11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2493d16: mov    DWORD PTR [rbx+0x8],eax
    0x2493d19: add    rsp,0x8
    0x2493d1d: pop    rbx
    0x2493d1e: pop    r14
    0x2493d20: ret
    0x2493d21: mov    r14,rax
    0x2493d24: mov    rdi,rbx
    0x2493d27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2493d2c: mov    rdi,r14
    0x2493d2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2493cf0";
}
// XP2 pending 0x2493e10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::~EffectFactory() {
    /* XP2 assembly
    0x2493e10: push   rbx
    0x2493e11: mov    rbx,rdi
    0x2493e14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2493e19: mov    rdi,rbx
    0x2493e1c: pop    rbx
    0x2493e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2493e10";
}
// XP2 pending 0x2493e30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::GetTypeId() const {
    /* XP2 assembly
    0x2493e30: mov    eax,DWORD PTR [rdi+0x8]
    0x2493e33: ret
    */
    throw "TODO: reconstruct 0x2493e30";
}
// XP2 pending 0x2493e40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::GetTypeName() const {
    /* XP2 assembly
    0x2493e40: lea    rax,[rip+0xa040ca]        # 2e97f11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x27e1>
    0x2493e47: ret
    */
    throw "TODO: reconstruct 0x2493e40";
}
// XP2 pending 0x2493e50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2493e50: ret
    */
    throw "TODO: reconstruct 0x2493e50";
}
// XP2 pending 0x2493e60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2493e60: mov    al,0x1
    0x2493e62: ret
    */
    throw "TODO: reconstruct 0x2493e60";
}
// XP2 pending 0x2493e70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2493e70: push   r15
    0x2493e72: push   r14
    0x2493e74: push   rbx
    0x2493e75: sub    rsp,0x20
    0x2493e79: mov    r14,rdx
    0x2493e7c: mov    rbx,rdi
    0x2493e7f: lea    r15,[rsp+0x8]
    0x2493e84: mov    rdi,r15
    0x2493e87: call   1ea1ab0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::Allocator()@plt>
    0x2493e8c: lea    rdi,[rsp+0x10]
    0x2493e91: mov    rsi,r15
    0x2493e94: call   1e9b6a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmbarkUnitPass> const&)@plt>
    0x2493e99: mov    rdi,QWORD PTR [rsp+0x10]
    0x2493e9e: test   rdi,rdi
    0x2493ea1: je     2493ec6
    0x2493ea3: mov    rsi,r14
    0x2493ea6: call   1e9dda0 <GameEffects::Effects::AdjustPlayerEmbarkUnitPass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2493eab: mov    rax,QWORD PTR [rsp+0x10]
    0x2493eb0: mov    QWORD PTR [rbx],rax
    0x2493eb3: mov    rax,QWORD PTR [rsp+0x18]
    0x2493eb8: mov    QWORD PTR [rbx+0x8],rax
    0x2493ebc: xorps  xmm0,xmm0
    0x2493ebf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2493ec4: jmp    2493ecc
    0x2493ec6: xorps  xmm0,xmm0
    0x2493ec9: movups XMMWORD PTR [rbx],xmm0
    0x2493ecc: lea    rdi,[rsp+0x10]
    0x2493ed1: call   1f4c5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::~shared_ptr()@plt>
    0x2493ed6: lea    rdi,[rsp+0x8]
    0x2493edb: call   1f90780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::~Allocator()@plt>
    0x2493ee0: mov    rax,rbx
    0x2493ee3: add    rsp,0x20
    0x2493ee7: pop    rbx
    0x2493ee8: pop    r14
    0x2493eea: pop    r15
    0x2493eec: ret
    0x2493eed: mov    rbx,rax
    0x2493ef0: lea    rdi,[rsp+0x10]
    0x2493ef5: call   1f4c5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::~shared_ptr()@plt>
    0x2493efa: jmp    2493eff
    0x2493efc: mov    rbx,rax
    0x2493eff: lea    rdi,[rsp+0x8]
    0x2493f04: call   1f90780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::~Allocator()@plt>
    0x2493f09: mov    rdi,rbx
    0x2493f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2493e70";
}
// XP2 pending 0x2493f20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmbarkUnitPass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2493f20: xor    eax,eax
    0x2493f22: cmp    QWORD PTR [rsi],0x0
    0x2493f26: sete   al
    0x2493f29: lea    eax,[rax+rax*4]
    0x2493f2c: ret
    */
    throw "TODO: reconstruct 0x2493f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>
// XP2 pending 0x25fe0c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::EffectFactory() {
    /* XP2 assembly
    0x25fe0c0: push   r14
    0x25fe0c2: push   rbx
    0x25fe0c3: push   rax
    0x25fe0c4: mov    rbx,rdi
    0x25fe0c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fe0cc: mov    rax,QWORD PTR [rip+0x1512fd5]        # 3b110a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>+0x6ffb0>
    0x25fe0d3: add    rax,0x10
    0x25fe0d7: mov    QWORD PTR [rbx],rax
    0x25fe0da: lea    rdi,[rip+0x8a4fd2]        # 2ea30b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd983>
    0x25fe0e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fe0e6: mov    DWORD PTR [rbx+0x8],eax
    0x25fe0e9: add    rsp,0x8
    0x25fe0ed: pop    rbx
    0x25fe0ee: pop    r14
    0x25fe0f0: ret
    0x25fe0f1: mov    r14,rax
    0x25fe0f4: mov    rdi,rbx
    0x25fe0f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fe0fc: mov    rdi,r14
    0x25fe0ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fe0c0";
}
// XP2 pending 0x25fe1e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25fe1e0: push   rbx
    0x25fe1e1: mov    rbx,rdi
    0x25fe1e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fe1e9: mov    rdi,rbx
    0x25fe1ec: pop    rbx
    0x25fe1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fe1e0";
}
// XP2 pending 0x25fe200
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25fe200: mov    eax,DWORD PTR [rdi+0x8]
    0x25fe203: ret
    */
    throw "TODO: reconstruct 0x25fe200";
}
// XP2 pending 0x25fe210
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25fe210: lea    rax,[rip+0x8a4e9c]        # 2ea30b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd983>
    0x25fe217: ret
    */
    throw "TODO: reconstruct 0x25fe210";
}
// XP2 pending 0x25fe220
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fe220: ret
    */
    throw "TODO: reconstruct 0x25fe220";
}
// XP2 pending 0x25fe230
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fe230: mov    al,0x1
    0x25fe232: ret
    */
    throw "TODO: reconstruct 0x25fe230";
}
// XP2 pending 0x25fe240
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fe240: push   r15
    0x25fe242: push   r14
    0x25fe244: push   rbx
    0x25fe245: sub    rsp,0x20
    0x25fe249: mov    r14,rdx
    0x25fe24c: mov    rbx,rdi
    0x25fe24f: lea    r15,[rsp+0x8]
    0x25fe254: mov    rdi,r15
    0x25fe257: call   1ebc7d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::Allocator()@plt>
    0x25fe25c: lea    rdi,[rsp+0x10]
    0x25fe261: mov    rsi,r15
    0x25fe264: call   1e458e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier> const&)@plt>
    0x25fe269: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fe26e: test   rdi,rdi
    0x25fe271: je     25fe296
    0x25fe273: mov    rsi,r14
    0x25fe276: call   1eb1810 <GameEffects::Effects::AdjustPlayerEmergencyFavorModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fe27b: mov    rax,QWORD PTR [rsp+0x10]
    0x25fe280: mov    QWORD PTR [rbx],rax
    0x25fe283: mov    rax,QWORD PTR [rsp+0x18]
    0x25fe288: mov    QWORD PTR [rbx+0x8],rax
    0x25fe28c: xorps  xmm0,xmm0
    0x25fe28f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fe294: jmp    25fe29c
    0x25fe296: xorps  xmm0,xmm0
    0x25fe299: movups XMMWORD PTR [rbx],xmm0
    0x25fe29c: lea    rdi,[rsp+0x10]
    0x25fe2a1: call   1e7d200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::~shared_ptr()@plt>
    0x25fe2a6: lea    rdi,[rsp+0x8]
    0x25fe2ab: call   1e1de10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::~Allocator()@plt>
    0x25fe2b0: mov    rax,rbx
    0x25fe2b3: add    rsp,0x20
    0x25fe2b7: pop    rbx
    0x25fe2b8: pop    r14
    0x25fe2ba: pop    r15
    0x25fe2bc: ret
    0x25fe2bd: mov    rbx,rax
    0x25fe2c0: lea    rdi,[rsp+0x10]
    0x25fe2c5: call   1e7d200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::~shared_ptr()@plt>
    0x25fe2ca: jmp    25fe2cf
    0x25fe2cc: mov    rbx,rax
    0x25fe2cf: lea    rdi,[rsp+0x8]
    0x25fe2d4: call   1e1de10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::~Allocator()@plt>
    0x25fe2d9: mov    rdi,rbx
    0x25fe2dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fe240";
}
// XP2 pending 0x25fe2f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fe2f0: xor    eax,eax
    0x25fe2f2: cmp    QWORD PTR [rsi],0x0
    0x25fe2f6: sete   al
    0x25fe2f9: lea    eax,[rax+rax*4]
    0x25fe2fc: ret
    */
    throw "TODO: reconstruct 0x25fe2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>
// XP2 pending 0x2494250
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::EffectFactory() {
    /* XP2 assembly
    0x2494250: push   r14
    0x2494252: push   rbx
    0x2494253: push   rax
    0x2494254: mov    rbx,rdi
    0x2494257: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x249425c: mov    rax,QWORD PTR [rip+0x168136d]        # 3b155d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>+0x9bf28>
    0x2494263: add    rax,0x10
    0x2494267: mov    QWORD PTR [rbx],rax
    0x249426a: lea    rdi,[rip+0xa03cc6]        # 2e97f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2807>
    0x2494271: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2494276: mov    DWORD PTR [rbx+0x8],eax
    0x2494279: add    rsp,0x8
    0x249427d: pop    rbx
    0x249427e: pop    r14
    0x2494280: ret
    0x2494281: mov    r14,rax
    0x2494284: mov    rdi,rbx
    0x2494287: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x249428c: mov    rdi,r14
    0x249428f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2494250";
}
// XP2 pending 0x2494370
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::~EffectFactory() {
    /* XP2 assembly
    0x2494370: push   rbx
    0x2494371: mov    rbx,rdi
    0x2494374: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2494379: mov    rdi,rbx
    0x249437c: pop    rbx
    0x249437d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2494370";
}
// XP2 pending 0x2494390
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::GetTypeId() const {
    /* XP2 assembly
    0x2494390: mov    eax,DWORD PTR [rdi+0x8]
    0x2494393: ret
    */
    throw "TODO: reconstruct 0x2494390";
}
// XP2 pending 0x24943a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::GetTypeName() const {
    /* XP2 assembly
    0x24943a0: lea    rax,[rip+0xa03b90]        # 2e97f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2807>
    0x24943a7: ret
    */
    throw "TODO: reconstruct 0x24943a0";
}
// XP2 pending 0x24943b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24943b0: ret
    */
    throw "TODO: reconstruct 0x24943b0";
}
// XP2 pending 0x24943c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24943c0: mov    al,0x1
    0x24943c2: ret
    */
    throw "TODO: reconstruct 0x24943c0";
}
// XP2 pending 0x24943d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24943d0: push   r15
    0x24943d2: push   r14
    0x24943d4: push   rbx
    0x24943d5: sub    rsp,0x20
    0x24943d9: mov    r14,rdx
    0x24943dc: mov    rbx,rdi
    0x24943df: lea    r15,[rsp+0x8]
    0x24943e4: mov    rdi,r15
    0x24943e7: call   1ef2930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEnforceBorders>::Allocator()@plt>
    0x24943ec: lea    rdi,[rsp+0x10]
    0x24943f1: mov    rsi,r15
    0x24943f4: call   1e81ff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEnforceBorders> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEnforceBorders>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEnforceBorders>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEnforceBorders> const&)@plt>
    0x24943f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24943fe: test   rdi,rdi
    0x2494401: je     2494426
    0x2494403: mov    rsi,r14
    0x2494406: call   1f11840 <GameEffects::Effects::AdjustPlayerEnforceBorders::Initialize(GameEffects::EffectParameters const&)@plt>
    0x249440b: mov    rax,QWORD PTR [rsp+0x10]
    0x2494410: mov    QWORD PTR [rbx],rax
    0x2494413: mov    rax,QWORD PTR [rsp+0x18]
    0x2494418: mov    QWORD PTR [rbx+0x8],rax
    0x249441c: xorps  xmm0,xmm0
    0x249441f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2494424: jmp    249442c
    0x2494426: xorps  xmm0,xmm0
    0x2494429: movups XMMWORD PTR [rbx],xmm0
    0x249442c: lea    rdi,[rsp+0x10]
    0x2494431: call   1e92a50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEnforceBorders>::~shared_ptr()@plt>
    0x2494436: lea    rdi,[rsp+0x8]
    0x249443b: call   1e70980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEnforceBorders>::~Allocator()@plt>
    0x2494440: mov    rax,rbx
    0x2494443: add    rsp,0x20
    0x2494447: pop    rbx
    0x2494448: pop    r14
    0x249444a: pop    r15
    0x249444c: ret
    0x249444d: mov    rbx,rax
    0x2494450: lea    rdi,[rsp+0x10]
    0x2494455: call   1e92a50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEnforceBorders>::~shared_ptr()@plt>
    0x249445a: jmp    249445f
    0x249445c: mov    rbx,rax
    0x249445f: lea    rdi,[rsp+0x8]
    0x2494464: call   1e70980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEnforceBorders>::~Allocator()@plt>
    0x2494469: mov    rdi,rbx
    0x249446c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24943d0";
}
// XP2 pending 0x2494480
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2494480: xor    eax,eax
    0x2494482: cmp    QWORD PTR [rsi],0x0
    0x2494486: sete   al
    0x2494489: lea    eax,[rax+rax*4]
    0x249448c: ret
    */
    throw "TODO: reconstruct 0x2494480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>
// XP2 pending 0x2586640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::EffectFactory() {
    /* XP2 assembly
    0x2586640: push   r14
    0x2586642: push   rbx
    0x2586643: push   rax
    0x2586644: mov    rbx,rdi
    0x2586647: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258664c: mov    rax,QWORD PTR [rip+0x1588d05]        # 3b0f358 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>+0x7b2f0>
    0x2586653: add    rax,0x10
    0x2586657: mov    QWORD PTR [rbx],rax
    0x258665a: lea    rdi,[rip+0x917eef]        # 2e9e550 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e20>
    0x2586661: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2586666: mov    DWORD PTR [rbx+0x8],eax
    0x2586669: add    rsp,0x8
    0x258666d: pop    rbx
    0x258666e: pop    r14
    0x2586670: ret
    0x2586671: mov    r14,rax
    0x2586674: mov    rdi,rbx
    0x2586677: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258667c: mov    rdi,r14
    0x258667f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2586640";
}
// XP2 pending 0x2586760
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::~EffectFactory() {
    /* XP2 assembly
    0x2586760: push   rbx
    0x2586761: mov    rbx,rdi
    0x2586764: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2586769: mov    rdi,rbx
    0x258676c: pop    rbx
    0x258676d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2586760";
}
// XP2 pending 0x2586780
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::GetTypeId() const {
    /* XP2 assembly
    0x2586780: mov    eax,DWORD PTR [rdi+0x8]
    0x2586783: ret
    */
    throw "TODO: reconstruct 0x2586780";
}
// XP2 pending 0x2586790
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::GetTypeName() const {
    /* XP2 assembly
    0x2586790: lea    rax,[rip+0x917db9]        # 2e9e550 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e20>
    0x2586797: ret
    */
    throw "TODO: reconstruct 0x2586790";
}
// XP2 pending 0x25867a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25867a0: ret
    */
    throw "TODO: reconstruct 0x25867a0";
}
// XP2 pending 0x25867b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25867b0: mov    al,0x1
    0x25867b2: ret
    */
    throw "TODO: reconstruct 0x25867b0";
}
// XP2 pending 0x25867c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25867c0: push   r15
    0x25867c2: push   r14
    0x25867c4: push   rbx
    0x25867c5: sub    rsp,0x20
    0x25867c9: mov    r14,rdx
    0x25867cc: mov    rbx,rdi
    0x25867cf: lea    r15,[rsp+0x8]
    0x25867d4: mov    rdi,r15
    0x25867d7: call   1f4c9e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScore>::Allocator()@plt>
    0x25867dc: lea    rdi,[rsp+0x10]
    0x25867e1: mov    rsi,r15
    0x25867e4: call   1f849f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScore> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScore>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScore>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScore> const&)@plt>
    0x25867e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25867ee: test   rdi,rdi
    0x25867f1: je     2586816
    0x25867f3: mov    rsi,r14
    0x25867f6: call   1e741e0 <GameEffects::Effects::AdjustPlayerEraScore::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25867fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2586800: mov    QWORD PTR [rbx],rax
    0x2586803: mov    rax,QWORD PTR [rsp+0x18]
    0x2586808: mov    QWORD PTR [rbx+0x8],rax
    0x258680c: xorps  xmm0,xmm0
    0x258680f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2586814: jmp    258681c
    0x2586816: xorps  xmm0,xmm0
    0x2586819: movups XMMWORD PTR [rbx],xmm0
    0x258681c: lea    rdi,[rsp+0x10]
    0x2586821: call   1e20320 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScore>::~shared_ptr()@plt>
    0x2586826: lea    rdi,[rsp+0x8]
    0x258682b: call   1e5b280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScore>::~Allocator()@plt>
    0x2586830: mov    rax,rbx
    0x2586833: add    rsp,0x20
    0x2586837: pop    rbx
    0x2586838: pop    r14
    0x258683a: pop    r15
    0x258683c: ret
    0x258683d: mov    rbx,rax
    0x2586840: lea    rdi,[rsp+0x10]
    0x2586845: call   1e20320 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScore>::~shared_ptr()@plt>
    0x258684a: jmp    258684f
    0x258684c: mov    rbx,rax
    0x258684f: lea    rdi,[rsp+0x8]
    0x2586854: call   1e5b280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScore>::~Allocator()@plt>
    0x2586859: mov    rdi,rbx
    0x258685c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25867c0";
}
// XP2 pending 0x2586870
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScore>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2586870: xor    eax,eax
    0x2586872: cmp    QWORD PTR [rsi],0x0
    0x2586876: sete   al
    0x2586879: lea    eax,[rax+rax*4]
    0x258687c: ret
    */
    throw "TODO: reconstruct 0x2586870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>
// XP2 pending 0x2586ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::EffectFactory() {
    /* XP2 assembly
    0x2586ba0: push   r14
    0x2586ba2: push   rbx
    0x2586ba3: push   rax
    0x2586ba4: mov    rbx,rdi
    0x2586ba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2586bac: mov    rax,QWORD PTR [rip+0x1580fbd]        # 3b07b70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>+0x73a48>
    0x2586bb3: add    rax,0x10
    0x2586bb7: mov    QWORD PTR [rbx],rax
    0x2586bba: lea    rdi,[rip+0x9179c8]        # 2e9e589 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e59>
    0x2586bc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2586bc6: mov    DWORD PTR [rbx+0x8],eax
    0x2586bc9: add    rsp,0x8
    0x2586bcd: pop    rbx
    0x2586bce: pop    r14
    0x2586bd0: ret
    0x2586bd1: mov    r14,rax
    0x2586bd4: mov    rdi,rbx
    0x2586bd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2586bdc: mov    rdi,r14
    0x2586bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2586ba0";
}
// XP2 pending 0x2586cc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x2586cc0: push   rbx
    0x2586cc1: mov    rbx,rdi
    0x2586cc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2586cc9: mov    rdi,rbx
    0x2586ccc: pop    rbx
    0x2586ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2586cc0";
}
// XP2 pending 0x2586ce0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x2586ce0: mov    eax,DWORD PTR [rdi+0x8]
    0x2586ce3: ret
    */
    throw "TODO: reconstruct 0x2586ce0";
}
// XP2 pending 0x2586cf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x2586cf0: lea    rax,[rip+0x917892]        # 2e9e589 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e59>
    0x2586cf7: ret
    */
    throw "TODO: reconstruct 0x2586cf0";
}
// XP2 pending 0x2586d00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2586d00: ret
    */
    throw "TODO: reconstruct 0x2586d00";
}
// XP2 pending 0x2586d10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2586d10: mov    al,0x1
    0x2586d12: ret
    */
    throw "TODO: reconstruct 0x2586d10";
}
// XP2 pending 0x2586d20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2586d20: push   r15
    0x2586d22: push   r14
    0x2586d24: push   rbx
    0x2586d25: sub    rsp,0x20
    0x2586d29: mov    r14,rdx
    0x2586d2c: mov    rbx,rdi
    0x2586d2f: lea    r15,[rsp+0x8]
    0x2586d34: mov    rdi,r15
    0x2586d37: call   1f62a10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::Allocator()@plt>
    0x2586d3c: lea    rdi,[rsp+0x10]
    0x2586d41: mov    rsi,r15
    0x2586d44: call   1ee3110 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed> const&)@plt>
    0x2586d49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2586d4e: test   rdi,rdi
    0x2586d51: je     2586d76
    0x2586d53: mov    rsi,r14
    0x2586d56: call   1f87530 <GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2586d5b: mov    rax,QWORD PTR [rsp+0x10]
    0x2586d60: mov    QWORD PTR [rbx],rax
    0x2586d63: mov    rax,QWORD PTR [rsp+0x18]
    0x2586d68: mov    QWORD PTR [rbx+0x8],rax
    0x2586d6c: xorps  xmm0,xmm0
    0x2586d6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2586d74: jmp    2586d7c
    0x2586d76: xorps  xmm0,xmm0
    0x2586d79: movups XMMWORD PTR [rbx],xmm0
    0x2586d7c: lea    rdi,[rsp+0x10]
    0x2586d81: call   1f3bca0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::~shared_ptr()@plt>
    0x2586d86: lea    rdi,[rsp+0x8]
    0x2586d8b: call   1f4f360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::~Allocator()@plt>
    0x2586d90: mov    rax,rbx
    0x2586d93: add    rsp,0x20
    0x2586d97: pop    rbx
    0x2586d98: pop    r14
    0x2586d9a: pop    r15
    0x2586d9c: ret
    0x2586d9d: mov    rbx,rax
    0x2586da0: lea    rdi,[rsp+0x10]
    0x2586da5: call   1f3bca0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::~shared_ptr()@plt>
    0x2586daa: jmp    2586daf
    0x2586dac: mov    rbx,rax
    0x2586daf: lea    rdi,[rsp+0x8]
    0x2586db4: call   1f4f360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::~Allocator()@plt>
    0x2586db9: mov    rdi,rbx
    0x2586dbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2586d20";
}
// XP2 pending 0x2586dd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2586dd0: xor    eax,eax
    0x2586dd2: cmp    QWORD PTR [rsi],0x0
    0x2586dd6: sete   al
    0x2586dd9: lea    eax,[rax+rax*4]
    0x2586ddc: ret
    */
    throw "TODO: reconstruct 0x2586dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>
// XP2 pending 0x2587100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::EffectFactory() {
    /* XP2 assembly
    0x2587100: push   r14
    0x2587102: push   rbx
    0x2587103: push   rax
    0x2587104: mov    rbx,rdi
    0x2587107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258710c: mov    rax,QWORD PTR [rip+0x1594295]        # 3b1b3a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>+0x871c0>
    0x2587113: add    rax,0x10
    0x2587117: mov    QWORD PTR [rbx],rax
    0x258711a: lea    rdi,[rip+0x9174aa]        # 2e9e5cb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e9b>
    0x2587121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2587126: mov    DWORD PTR [rbx+0x8],eax
    0x2587129: add    rsp,0x8
    0x258712d: pop    rbx
    0x258712e: pop    r14
    0x2587130: ret
    0x2587131: mov    r14,rax
    0x2587134: mov    rdi,rbx
    0x2587137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258713c: mov    rdi,r14
    0x258713f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2587100";
}
// XP2 pending 0x2587220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::~EffectFactory() {
    /* XP2 assembly
    0x2587220: push   rbx
    0x2587221: mov    rbx,rdi
    0x2587224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2587229: mov    rdi,rbx
    0x258722c: pop    rbx
    0x258722d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2587220";
}
// XP2 pending 0x2587240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::GetTypeId() const {
    /* XP2 assembly
    0x2587240: mov    eax,DWORD PTR [rdi+0x8]
    0x2587243: ret
    */
    throw "TODO: reconstruct 0x2587240";
}
// XP2 pending 0x2587250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::GetTypeName() const {
    /* XP2 assembly
    0x2587250: lea    rax,[rip+0x917374]        # 2e9e5cb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8e9b>
    0x2587257: ret
    */
    throw "TODO: reconstruct 0x2587250";
}
// XP2 pending 0x2587260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2587260: ret
    */
    throw "TODO: reconstruct 0x2587260";
}
// XP2 pending 0x2587270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2587270: mov    al,0x1
    0x2587272: ret
    */
    throw "TODO: reconstruct 0x2587270";
}
// XP2 pending 0x2587280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2587280: push   r15
    0x2587282: push   r14
    0x2587284: push   rbx
    0x2587285: sub    rsp,0x20
    0x2587289: mov    r14,rdx
    0x258728c: mov    rbx,rdi
    0x258728f: lea    r15,[rsp+0x8]
    0x2587294: mov    rdi,r15
    0x2587297: call   1ee20c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::Allocator()@plt>
    0x258729c: lea    rdi,[rsp+0x10]
    0x25872a1: mov    rsi,r15
    0x25872a4: call   1f495a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled> const&)@plt>
    0x25872a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25872ae: test   rdi,rdi
    0x25872b1: je     25872d6
    0x25872b3: mov    rsi,r14
    0x25872b6: call   1eb4810 <GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25872bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25872c0: mov    QWORD PTR [rbx],rax
    0x25872c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25872c8: mov    QWORD PTR [rbx+0x8],rax
    0x25872cc: xorps  xmm0,xmm0
    0x25872cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25872d4: jmp    25872dc
    0x25872d6: xorps  xmm0,xmm0
    0x25872d9: movups XMMWORD PTR [rbx],xmm0
    0x25872dc: lea    rdi,[rsp+0x10]
    0x25872e1: call   1f52880 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::~shared_ptr()@plt>
    0x25872e6: lea    rdi,[rsp+0x8]
    0x25872eb: call   1f31b80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::~Allocator()@plt>
    0x25872f0: mov    rax,rbx
    0x25872f3: add    rsp,0x20
    0x25872f7: pop    rbx
    0x25872f8: pop    r14
    0x25872fa: pop    r15
    0x25872fc: ret
    0x25872fd: mov    rbx,rax
    0x2587300: lea    rdi,[rsp+0x10]
    0x2587305: call   1f52880 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::~shared_ptr()@plt>
    0x258730a: jmp    258730f
    0x258730c: mov    rbx,rax
    0x258730f: lea    rdi,[rsp+0x8]
    0x2587314: call   1f31b80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::~Allocator()@plt>
    0x2587319: mov    rdi,rbx
    0x258731c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2587280";
}
// XP2 pending 0x2587330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2587330: xor    eax,eax
    0x2587332: cmp    QWORD PTR [rsi],0x0
    0x2587336: sete   al
    0x2587339: lea    eax,[rax+rax*4]
    0x258733c: ret
    */
    throw "TODO: reconstruct 0x2587330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>
// XP2 pending 0x2587660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::EffectFactory() {
    /* XP2 assembly
    0x2587660: push   r14
    0x2587662: push   rbx
    0x2587663: push   rax
    0x2587664: mov    rbx,rdi
    0x2587667: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258766c: mov    rax,QWORD PTR [rip+0x158832d]        # 3b0f9a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>+0x7b6f8>
    0x2587673: add    rax,0x10
    0x2587677: mov    QWORD PTR [rbx],rax
    0x258767a: lea    rdi,[rip+0x916f79]        # 2e9e5fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8eca>
    0x2587681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2587686: mov    DWORD PTR [rbx+0x8],eax
    0x2587689: add    rsp,0x8
    0x258768d: pop    rbx
    0x258768e: pop    r14
    0x2587690: ret
    0x2587691: mov    r14,rax
    0x2587694: mov    rdi,rbx
    0x2587697: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258769c: mov    rdi,r14
    0x258769f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2587660";
}
// XP2 pending 0x2587780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::~EffectFactory() {
    /* XP2 assembly
    0x2587780: push   rbx
    0x2587781: mov    rbx,rdi
    0x2587784: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2587789: mov    rdi,rbx
    0x258778c: pop    rbx
    0x258778d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2587780";
}
// XP2 pending 0x25877a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::GetTypeId() const {
    /* XP2 assembly
    0x25877a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25877a3: ret
    */
    throw "TODO: reconstruct 0x25877a0";
}
// XP2 pending 0x25877b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::GetTypeName() const {
    /* XP2 assembly
    0x25877b0: lea    rax,[rip+0x916e43]        # 2e9e5fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8eca>
    0x25877b7: ret
    */
    throw "TODO: reconstruct 0x25877b0";
}
// XP2 pending 0x25877c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25877c0: ret
    */
    throw "TODO: reconstruct 0x25877c0";
}
// XP2 pending 0x25877d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25877d0: mov    al,0x1
    0x25877d2: ret
    */
    throw "TODO: reconstruct 0x25877d0";
}
// XP2 pending 0x25877e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25877e0: push   r15
    0x25877e2: push   r14
    0x25877e4: push   rbx
    0x25877e5: sub    rsp,0x20
    0x25877e9: mov    r14,rdx
    0x25877ec: mov    rbx,rdi
    0x25877ef: lea    r15,[rsp+0x8]
    0x25877f4: mov    rdi,r15
    0x25877f7: call   1ebfdf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::Allocator()@plt>
    0x25877fc: lea    rdi,[rsp+0x10]
    0x2587801: mov    rsi,r15
    0x2587804: call   1edc2c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted> const&)@plt>
    0x2587809: mov    rdi,QWORD PTR [rsp+0x10]
    0x258780e: test   rdi,rdi
    0x2587811: je     2587836
    0x2587813: mov    rsi,r14
    0x2587816: call   1f91190 <GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258781b: mov    rax,QWORD PTR [rsp+0x10]
    0x2587820: mov    QWORD PTR [rbx],rax
    0x2587823: mov    rax,QWORD PTR [rsp+0x18]
    0x2587828: mov    QWORD PTR [rbx+0x8],rax
    0x258782c: xorps  xmm0,xmm0
    0x258782f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2587834: jmp    258783c
    0x2587836: xorps  xmm0,xmm0
    0x2587839: movups XMMWORD PTR [rbx],xmm0
    0x258783c: lea    rdi,[rsp+0x10]
    0x2587841: call   1f25450 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::~shared_ptr()@plt>
    0x2587846: lea    rdi,[rsp+0x8]
    0x258784b: call   1fa26b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::~Allocator()@plt>
    0x2587850: mov    rax,rbx
    0x2587853: add    rsp,0x20
    0x2587857: pop    rbx
    0x2587858: pop    r14
    0x258785a: pop    r15
    0x258785c: ret
    0x258785d: mov    rbx,rax
    0x2587860: lea    rdi,[rsp+0x10]
    0x2587865: call   1f25450 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::~shared_ptr()@plt>
    0x258786a: jmp    258786f
    0x258786c: mov    rbx,rax
    0x258786f: lea    rdi,[rsp+0x8]
    0x2587874: call   1fa26b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::~Allocator()@plt>
    0x2587879: mov    rdi,rbx
    0x258787c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25877e0";
}
// XP2 pending 0x2587890
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2587890: xor    eax,eax
    0x2587892: cmp    QWORD PTR [rsi],0x0
    0x2587896: sete   al
    0x2587899: lea    eax,[rax+rax*4]
    0x258789c: ret
    */
    throw "TODO: reconstruct 0x2587890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>
// XP2 pending 0x2587bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::EffectFactory() {
    /* XP2 assembly
    0x2587bc0: push   r14
    0x2587bc2: push   rbx
    0x2587bc3: push   rax
    0x2587bc4: mov    rbx,rdi
    0x2587bc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2587bcc: mov    rax,QWORD PTR [rip+0x1597c15]        # 3b1f7e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>+0x8b480>
    0x2587bd3: add    rax,0x10
    0x2587bd7: mov    QWORD PTR [rbx],rax
    0x2587bda: lea    rdi,[rip+0x916a4f]        # 2e9e630 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f00>
    0x2587be1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2587be6: mov    DWORD PTR [rbx+0x8],eax
    0x2587be9: add    rsp,0x8
    0x2587bed: pop    rbx
    0x2587bee: pop    r14
    0x2587bf0: ret
    0x2587bf1: mov    r14,rax
    0x2587bf4: mov    rdi,rbx
    0x2587bf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2587bfc: mov    rdi,r14
    0x2587bff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2587bc0";
}
// XP2 pending 0x2587ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::~EffectFactory() {
    /* XP2 assembly
    0x2587ce0: push   rbx
    0x2587ce1: mov    rbx,rdi
    0x2587ce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2587ce9: mov    rdi,rbx
    0x2587cec: pop    rbx
    0x2587ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2587ce0";
}
// XP2 pending 0x2587d00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::GetTypeId() const {
    /* XP2 assembly
    0x2587d00: mov    eax,DWORD PTR [rdi+0x8]
    0x2587d03: ret
    */
    throw "TODO: reconstruct 0x2587d00";
}
// XP2 pending 0x2587d10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::GetTypeName() const {
    /* XP2 assembly
    0x2587d10: lea    rax,[rip+0x916919]        # 2e9e630 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f00>
    0x2587d17: ret
    */
    throw "TODO: reconstruct 0x2587d10";
}
// XP2 pending 0x2587d20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2587d20: ret
    */
    throw "TODO: reconstruct 0x2587d20";
}
// XP2 pending 0x2587d30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2587d30: mov    al,0x1
    0x2587d32: ret
    */
    throw "TODO: reconstruct 0x2587d30";
}
// XP2 pending 0x2587d40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2587d40: push   r15
    0x2587d42: push   r14
    0x2587d44: push   rbx
    0x2587d45: sub    rsp,0x20
    0x2587d49: mov    r14,rdx
    0x2587d4c: mov    rbx,rdi
    0x2587d4f: lea    r15,[rsp+0x8]
    0x2587d54: mov    rdi,r15
    0x2587d57: call   1ed6400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::Allocator()@plt>
    0x2587d5c: lea    rdi,[rsp+0x10]
    0x2587d61: mov    rsi,r15
    0x2587d64: call   1f3c200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion> const&)@plt>
    0x2587d69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2587d6e: test   rdi,rdi
    0x2587d71: je     2587d96
    0x2587d73: mov    rsi,r14
    0x2587d76: call   1e2ec70 <GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2587d7b: mov    rax,QWORD PTR [rsp+0x10]
    0x2587d80: mov    QWORD PTR [rbx],rax
    0x2587d83: mov    rax,QWORD PTR [rsp+0x18]
    0x2587d88: mov    QWORD PTR [rbx+0x8],rax
    0x2587d8c: xorps  xmm0,xmm0
    0x2587d8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2587d94: jmp    2587d9c
    0x2587d96: xorps  xmm0,xmm0
    0x2587d99: movups XMMWORD PTR [rbx],xmm0
    0x2587d9c: lea    rdi,[rsp+0x10]
    0x2587da1: call   1e8cc50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::~shared_ptr()@plt>
    0x2587da6: lea    rdi,[rsp+0x8]
    0x2587dab: call   1eb6580 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::~Allocator()@plt>
    0x2587db0: mov    rax,rbx
    0x2587db3: add    rsp,0x20
    0x2587db7: pop    rbx
    0x2587db8: pop    r14
    0x2587dba: pop    r15
    0x2587dbc: ret
    0x2587dbd: mov    rbx,rax
    0x2587dc0: lea    rdi,[rsp+0x10]
    0x2587dc5: call   1e8cc50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::~shared_ptr()@plt>
    0x2587dca: jmp    2587dcf
    0x2587dcc: mov    rbx,rax
    0x2587dcf: lea    rdi,[rsp+0x8]
    0x2587dd4: call   1eb6580 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::~Allocator()@plt>
    0x2587dd9: mov    rdi,rbx
    0x2587ddc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2587d40";
}
// XP2 pending 0x2587df0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2587df0: xor    eax,eax
    0x2587df2: cmp    QWORD PTR [rsi],0x0
    0x2587df6: sete   al
    0x2587df9: lea    eax,[rax+rax*4]
    0x2587dfc: ret
    */
    throw "TODO: reconstruct 0x2587df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>
// XP2 pending 0x2588120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::EffectFactory() {
    /* XP2 assembly
    0x2588120: push   r14
    0x2588122: push   rbx
    0x2588123: push   rax
    0x2588124: mov    rbx,rdi
    0x2588127: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258812c: mov    rax,QWORD PTR [rip+0x1584e6d]        # 3b0cfa0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>+0x78b78>
    0x2588133: add    rax,0x10
    0x2588137: mov    QWORD PTR [rbx],rax
    0x258813a: lea    rdi,[rip+0x88a433]        # 2e12574 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xac4>
    0x2588141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2588146: mov    DWORD PTR [rbx+0x8],eax
    0x2588149: add    rsp,0x8
    0x258814d: pop    rbx
    0x258814e: pop    r14
    0x2588150: ret
    0x2588151: mov    r14,rax
    0x2588154: mov    rdi,rbx
    0x2588157: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258815c: mov    rdi,r14
    0x258815f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2588120";
}
// XP2 pending 0x2588240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::~EffectFactory() {
    /* XP2 assembly
    0x2588240: push   rbx
    0x2588241: mov    rbx,rdi
    0x2588244: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2588249: mov    rdi,rbx
    0x258824c: pop    rbx
    0x258824d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2588240";
}
// XP2 pending 0x2588260
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::GetTypeId() const {
    /* XP2 assembly
    0x2588260: mov    eax,DWORD PTR [rdi+0x8]
    0x2588263: ret
    */
    throw "TODO: reconstruct 0x2588260";
}
// XP2 pending 0x2588270
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::GetTypeName() const {
    /* XP2 assembly
    0x2588270: lea    rax,[rip+0x88a2fd]        # 2e12574 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xac4>
    0x2588277: ret
    */
    throw "TODO: reconstruct 0x2588270";
}
// XP2 pending 0x2588280
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2588280: ret
    */
    throw "TODO: reconstruct 0x2588280";
}
// XP2 pending 0x2588290
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2588290: mov    al,0x1
    0x2588292: ret
    */
    throw "TODO: reconstruct 0x2588290";
}
// XP2 pending 0x25882a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25882a0: push   r15
    0x25882a2: push   r14
    0x25882a4: push   rbx
    0x25882a5: sub    rsp,0x20
    0x25882a9: mov    r14,rdx
    0x25882ac: mov    rbx,rdi
    0x25882af: lea    r15,[rsp+0x8]
    0x25882b4: mov    rdi,r15
    0x25882b7: call   1e55030 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::Allocator()@plt>
    0x25882bc: lea    rdi,[rsp+0x10]
    0x25882c1: mov    rsi,r15
    0x25882c4: call   1e5bb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost> const&)@plt>
    0x25882c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25882ce: test   rdi,rdi
    0x25882d1: je     25882f6
    0x25882d3: mov    rsi,r14
    0x25882d6: call   1eebda0 <GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25882db: mov    rax,QWORD PTR [rsp+0x10]
    0x25882e0: mov    QWORD PTR [rbx],rax
    0x25882e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25882e8: mov    QWORD PTR [rbx+0x8],rax
    0x25882ec: xorps  xmm0,xmm0
    0x25882ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25882f4: jmp    25882fc
    0x25882f6: xorps  xmm0,xmm0
    0x25882f9: movups XMMWORD PTR [rbx],xmm0
    0x25882fc: lea    rdi,[rsp+0x10]
    0x2588301: call   1fa3700 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::~shared_ptr()@plt>
    0x2588306: lea    rdi,[rsp+0x8]
    0x258830b: call   1f7aa00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::~Allocator()@plt>
    0x2588310: mov    rax,rbx
    0x2588313: add    rsp,0x20
    0x2588317: pop    rbx
    0x2588318: pop    r14
    0x258831a: pop    r15
    0x258831c: ret
    0x258831d: mov    rbx,rax
    0x2588320: lea    rdi,[rsp+0x10]
    0x2588325: call   1fa3700 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::~shared_ptr()@plt>
    0x258832a: jmp    258832f
    0x258832c: mov    rbx,rax
    0x258832f: lea    rdi,[rsp+0x8]
    0x2588334: call   1f7aa00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::~Allocator()@plt>
    0x2588339: mov    rdi,rbx
    0x258833c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25882a0";
}
// XP2 pending 0x2588350
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2588350: xor    eax,eax
    0x2588352: cmp    QWORD PTR [rsi],0x0
    0x2588356: sete   al
    0x2588359: lea    eax,[rax+rax*4]
    0x258835c: ret
    */
    throw "TODO: reconstruct 0x2588350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>
// XP2 pending 0x2588680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::EffectFactory() {
    /* XP2 assembly
    0x2588680: push   r14
    0x2588682: push   rbx
    0x2588683: push   rax
    0x2588684: mov    rbx,rdi
    0x2588687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258868c: mov    rax,QWORD PTR [rip+0x158288d]        # 3b0af20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>+0x76a38>
    0x2588693: add    rax,0x10
    0x2588697: mov    QWORD PTR [rbx],rax
    0x258869a: lea    rdi,[rip+0x915fcb]        # 2e9e66c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f3c>
    0x25886a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25886a6: mov    DWORD PTR [rbx+0x8],eax
    0x25886a9: add    rsp,0x8
    0x25886ad: pop    rbx
    0x25886ae: pop    r14
    0x25886b0: ret
    0x25886b1: mov    r14,rax
    0x25886b4: mov    rdi,rbx
    0x25886b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25886bc: mov    rdi,r14
    0x25886bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2588680";
}
// XP2 pending 0x25887a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::~EffectFactory() {
    /* XP2 assembly
    0x25887a0: push   rbx
    0x25887a1: mov    rbx,rdi
    0x25887a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25887a9: mov    rdi,rbx
    0x25887ac: pop    rbx
    0x25887ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25887a0";
}
// XP2 pending 0x25887c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::GetTypeId() const {
    /* XP2 assembly
    0x25887c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25887c3: ret
    */
    throw "TODO: reconstruct 0x25887c0";
}
// XP2 pending 0x25887d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::GetTypeName() const {
    /* XP2 assembly
    0x25887d0: lea    rax,[rip+0x915e95]        # 2e9e66c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f3c>
    0x25887d7: ret
    */
    throw "TODO: reconstruct 0x25887d0";
}
// XP2 pending 0x25887e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25887e0: ret
    */
    throw "TODO: reconstruct 0x25887e0";
}
// XP2 pending 0x25887f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25887f0: mov    al,0x1
    0x25887f2: ret
    */
    throw "TODO: reconstruct 0x25887f0";
}
// XP2 pending 0x2588800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2588800: push   r15
    0x2588802: push   r14
    0x2588804: push   rbx
    0x2588805: sub    rsp,0x20
    0x2588809: mov    r14,rdx
    0x258880c: mov    rbx,rdi
    0x258880f: lea    r15,[rsp+0x8]
    0x2588814: mov    rdi,r15
    0x2588817: call   1f84da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::Allocator()@plt>
    0x258881c: lea    rdi,[rsp+0x10]
    0x2588821: mov    rsi,r15
    0x2588824: call   1ee8220 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered> const&)@plt>
    0x2588829: mov    rdi,QWORD PTR [rsp+0x10]
    0x258882e: test   rdi,rdi
    0x2588831: je     2588856
    0x2588833: mov    rsi,r14
    0x2588836: call   1f81970 <GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258883b: mov    rax,QWORD PTR [rsp+0x10]
    0x2588840: mov    QWORD PTR [rbx],rax
    0x2588843: mov    rax,QWORD PTR [rsp+0x18]
    0x2588848: mov    QWORD PTR [rbx+0x8],rax
    0x258884c: xorps  xmm0,xmm0
    0x258884f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2588854: jmp    258885c
    0x2588856: xorps  xmm0,xmm0
    0x2588859: movups XMMWORD PTR [rbx],xmm0
    0x258885c: lea    rdi,[rsp+0x10]
    0x2588861: call   1e2e3c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::~shared_ptr()@plt>
    0x2588866: lea    rdi,[rsp+0x8]
    0x258886b: call   1e097d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::~Allocator()@plt>
    0x2588870: mov    rax,rbx
    0x2588873: add    rsp,0x20
    0x2588877: pop    rbx
    0x2588878: pop    r14
    0x258887a: pop    r15
    0x258887c: ret
    0x258887d: mov    rbx,rax
    0x2588880: lea    rdi,[rsp+0x10]
    0x2588885: call   1e2e3c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::~shared_ptr()@plt>
    0x258888a: jmp    258888f
    0x258888c: mov    rbx,rax
    0x258888f: lea    rdi,[rsp+0x8]
    0x2588894: call   1e097d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::~Allocator()@plt>
    0x2588899: mov    rdi,rbx
    0x258889c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2588800";
}
// XP2 pending 0x25888b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25888b0: xor    eax,eax
    0x25888b2: cmp    QWORD PTR [rsi],0x0
    0x25888b6: sete   al
    0x25888b9: lea    eax,[rax+rax*4]
    0x25888bc: ret
    */
    throw "TODO: reconstruct 0x25888b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>
// XP2 pending 0x2588be0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::EffectFactory() {
    /* XP2 assembly
    0x2588be0: push   r14
    0x2588be2: push   rbx
    0x2588be3: push   rax
    0x2588be4: mov    rbx,rdi
    0x2588be7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2588bec: mov    rax,QWORD PTR [rip+0x159304d]        # 3b1bc40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>+0x87698>
    0x2588bf3: add    rax,0x10
    0x2588bf7: mov    QWORD PTR [rbx],rax
    0x2588bfa: lea    rdi,[rip+0x915aa3]        # 2e9e6a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f74>
    0x2588c01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2588c06: mov    DWORD PTR [rbx+0x8],eax
    0x2588c09: add    rsp,0x8
    0x2588c0d: pop    rbx
    0x2588c0e: pop    r14
    0x2588c10: ret
    0x2588c11: mov    r14,rax
    0x2588c14: mov    rdi,rbx
    0x2588c17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2588c1c: mov    rdi,r14
    0x2588c1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2588be0";
}
// XP2 pending 0x2588d00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::~EffectFactory() {
    /* XP2 assembly
    0x2588d00: push   rbx
    0x2588d01: mov    rbx,rdi
    0x2588d04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2588d09: mov    rdi,rbx
    0x2588d0c: pop    rbx
    0x2588d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2588d00";
}
// XP2 pending 0x2588d20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::GetTypeId() const {
    /* XP2 assembly
    0x2588d20: mov    eax,DWORD PTR [rdi+0x8]
    0x2588d23: ret
    */
    throw "TODO: reconstruct 0x2588d20";
}
// XP2 pending 0x2588d30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::GetTypeName() const {
    /* XP2 assembly
    0x2588d30: lea    rax,[rip+0x91596d]        # 2e9e6a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8f74>
    0x2588d37: ret
    */
    throw "TODO: reconstruct 0x2588d30";
}
// XP2 pending 0x2588d40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2588d40: ret
    */
    throw "TODO: reconstruct 0x2588d40";
}
// XP2 pending 0x2588d50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2588d50: mov    al,0x1
    0x2588d52: ret
    */
    throw "TODO: reconstruct 0x2588d50";
}
// XP2 pending 0x2588d60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2588d60: push   r15
    0x2588d62: push   r14
    0x2588d64: push   rbx
    0x2588d65: sub    rsp,0x20
    0x2588d69: mov    r14,rdx
    0x2588d6c: mov    rbx,rdi
    0x2588d6f: lea    r15,[rsp+0x8]
    0x2588d74: mov    rdi,r15
    0x2588d77: call   1e75f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::Allocator()@plt>
    0x2588d7c: lea    rdi,[rsp+0x10]
    0x2588d81: mov    rsi,r15
    0x2588d84: call   1e0de70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled> const&)@plt>
    0x2588d89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2588d8e: test   rdi,rdi
    0x2588d91: je     2588db6
    0x2588d93: mov    rsi,r14
    0x2588d96: call   1e12690 <GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2588d9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2588da0: mov    QWORD PTR [rbx],rax
    0x2588da3: mov    rax,QWORD PTR [rsp+0x18]
    0x2588da8: mov    QWORD PTR [rbx+0x8],rax
    0x2588dac: xorps  xmm0,xmm0
    0x2588daf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2588db4: jmp    2588dbc
    0x2588db6: xorps  xmm0,xmm0
    0x2588db9: movups XMMWORD PTR [rbx],xmm0
    0x2588dbc: lea    rdi,[rsp+0x10]
    0x2588dc1: call   1e85cd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::~shared_ptr()@plt>
    0x2588dc6: lea    rdi,[rsp+0x8]
    0x2588dcb: call   1e5f700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::~Allocator()@plt>
    0x2588dd0: mov    rax,rbx
    0x2588dd3: add    rsp,0x20
    0x2588dd7: pop    rbx
    0x2588dd8: pop    r14
    0x2588dda: pop    r15
    0x2588ddc: ret
    0x2588ddd: mov    rbx,rax
    0x2588de0: lea    rdi,[rsp+0x10]
    0x2588de5: call   1e85cd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::~shared_ptr()@plt>
    0x2588dea: jmp    2588def
    0x2588dec: mov    rbx,rax
    0x2588def: lea    rdi,[rsp+0x8]
    0x2588df4: call   1e5f700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::~Allocator()@plt>
    0x2588df9: mov    rdi,rbx
    0x2588dfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2588d60";
}
// XP2 pending 0x2588e10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2588e10: xor    eax,eax
    0x2588e12: cmp    QWORD PTR [rsi],0x0
    0x2588e16: sete   al
    0x2588e19: lea    eax,[rax+rax*4]
    0x2588e1c: ret
    */
    throw "TODO: reconstruct 0x2588e10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>
// XP2 pending 0x2589140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::EffectFactory() {
    /* XP2 assembly
    0x2589140: push   r14
    0x2589142: push   rbx
    0x2589143: push   rax
    0x2589144: mov    rbx,rdi
    0x2589147: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258914c: mov    rax,QWORD PTR [rip+0x158a83d]        # 3b13990 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>+0x7f328>
    0x2589153: add    rax,0x10
    0x2589157: mov    QWORD PTR [rbx],rax
    0x258915a: lea    rdi,[rip+0x915573]        # 2e9e6d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fa4>
    0x2589161: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2589166: mov    DWORD PTR [rbx+0x8],eax
    0x2589169: add    rsp,0x8
    0x258916d: pop    rbx
    0x258916e: pop    r14
    0x2589170: ret
    0x2589171: mov    r14,rax
    0x2589174: mov    rdi,rbx
    0x2589177: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258917c: mov    rdi,r14
    0x258917f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2589140";
}
// XP2 pending 0x2589260
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x2589260: push   rbx
    0x2589261: mov    rbx,rdi
    0x2589264: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2589269: mov    rdi,rbx
    0x258926c: pop    rbx
    0x258926d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2589260";
}
// XP2 pending 0x2589280
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x2589280: mov    eax,DWORD PTR [rdi+0x8]
    0x2589283: ret
    */
    throw "TODO: reconstruct 0x2589280";
}
// XP2 pending 0x2589290
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x2589290: lea    rax,[rip+0x91543d]        # 2e9e6d4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fa4>
    0x2589297: ret
    */
    throw "TODO: reconstruct 0x2589290";
}
// XP2 pending 0x25892a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25892a0: ret
    */
    throw "TODO: reconstruct 0x25892a0";
}
// XP2 pending 0x25892b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25892b0: mov    al,0x1
    0x25892b2: ret
    */
    throw "TODO: reconstruct 0x25892b0";
}
// XP2 pending 0x25892c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25892c0: push   r15
    0x25892c2: push   r14
    0x25892c4: push   rbx
    0x25892c5: sub    rsp,0x20
    0x25892c9: mov    r14,rdx
    0x25892cc: mov    rbx,rdi
    0x25892cf: lea    r15,[rsp+0x8]
    0x25892d4: mov    rdi,r15
    0x25892d7: call   1f47630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::Allocator()@plt>
    0x25892dc: lea    rdi,[rsp+0x10]
    0x25892e1: mov    rsi,r15
    0x25892e4: call   1ebe5a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed> const&)@plt>
    0x25892e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25892ee: test   rdi,rdi
    0x25892f1: je     2589316
    0x25892f3: mov    rsi,r14
    0x25892f6: call   1f31ff0 <GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25892fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2589300: mov    QWORD PTR [rbx],rax
    0x2589303: mov    rax,QWORD PTR [rsp+0x18]
    0x2589308: mov    QWORD PTR [rbx+0x8],rax
    0x258930c: xorps  xmm0,xmm0
    0x258930f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2589314: jmp    258931c
    0x2589316: xorps  xmm0,xmm0
    0x2589319: movups XMMWORD PTR [rbx],xmm0
    0x258931c: lea    rdi,[rsp+0x10]
    0x2589321: call   1edff00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::~shared_ptr()@plt>
    0x2589326: lea    rdi,[rsp+0x8]
    0x258932b: call   1fa2040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::~Allocator()@plt>
    0x2589330: mov    rax,rbx
    0x2589333: add    rsp,0x20
    0x2589337: pop    rbx
    0x2589338: pop    r14
    0x258933a: pop    r15
    0x258933c: ret
    0x258933d: mov    rbx,rax
    0x2589340: lea    rdi,[rsp+0x10]
    0x2589345: call   1edff00 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::~shared_ptr()@plt>
    0x258934a: jmp    258934f
    0x258934c: mov    rbx,rax
    0x258934f: lea    rdi,[rsp+0x8]
    0x2589354: call   1fa2040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::~Allocator()@plt>
    0x2589359: mov    rdi,rbx
    0x258935c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25892c0";
}
// XP2 pending 0x2589370
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2589370: xor    eax,eax
    0x2589372: cmp    QWORD PTR [rsi],0x0
    0x2589376: sete   al
    0x2589379: lea    eax,[rax+rax*4]
    0x258937c: ret
    */
    throw "TODO: reconstruct 0x2589370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>
// XP2 pending 0x25896a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::EffectFactory() {
    /* XP2 assembly
    0x25896a0: push   r14
    0x25896a2: push   rbx
    0x25896a3: push   rax
    0x25896a4: mov    rbx,rdi
    0x25896a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25896ac: mov    rax,QWORD PTR [rip+0x158232d]        # 3b0b9e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>+0x772b8>
    0x25896b3: add    rax,0x10
    0x25896b7: mov    QWORD PTR [rbx],rax
    0x25896ba: lea    rdi,[rip+0x915053]        # 2e9e714 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fe4>
    0x25896c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25896c6: mov    DWORD PTR [rbx+0x8],eax
    0x25896c9: add    rsp,0x8
    0x25896cd: pop    rbx
    0x25896ce: pop    r14
    0x25896d0: ret
    0x25896d1: mov    r14,rax
    0x25896d4: mov    rdi,rbx
    0x25896d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25896dc: mov    rdi,r14
    0x25896df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25896a0";
}
// XP2 pending 0x25897c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::~EffectFactory() {
    /* XP2 assembly
    0x25897c0: push   rbx
    0x25897c1: mov    rbx,rdi
    0x25897c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25897c9: mov    rdi,rbx
    0x25897cc: pop    rbx
    0x25897cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25897c0";
}
// XP2 pending 0x25897e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::GetTypeId() const {
    /* XP2 assembly
    0x25897e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25897e3: ret
    */
    throw "TODO: reconstruct 0x25897e0";
}
// XP2 pending 0x25897f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::GetTypeName() const {
    /* XP2 assembly
    0x25897f0: lea    rax,[rip+0x914f1d]        # 2e9e714 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8fe4>
    0x25897f7: ret
    */
    throw "TODO: reconstruct 0x25897f0";
}
// XP2 pending 0x2589800
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2589800: ret
    */
    throw "TODO: reconstruct 0x2589800";
}
// XP2 pending 0x2589810
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2589810: mov    al,0x1
    0x2589812: ret
    */
    throw "TODO: reconstruct 0x2589810";
}
// XP2 pending 0x2589820
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2589820: push   r15
    0x2589822: push   r14
    0x2589824: push   rbx
    0x2589825: sub    rsp,0x20
    0x2589829: mov    r14,rdx
    0x258982c: mov    rbx,rdi
    0x258982f: lea    r15,[rsp+0x8]
    0x2589834: mov    rdi,r15
    0x2589837: call   1ee4fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::Allocator()@plt>
    0x258983c: lea    rdi,[rsp+0x10]
    0x2589841: mov    rsi,r15
    0x2589844: call   1e7bc20 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic> const&)@plt>
    0x2589849: mov    rdi,QWORD PTR [rsp+0x10]
    0x258984e: test   rdi,rdi
    0x2589851: je     2589876
    0x2589853: mov    rsi,r14
    0x2589856: call   1f690e0 <GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258985b: mov    rax,QWORD PTR [rsp+0x10]
    0x2589860: mov    QWORD PTR [rbx],rax
    0x2589863: mov    rax,QWORD PTR [rsp+0x18]
    0x2589868: mov    QWORD PTR [rbx+0x8],rax
    0x258986c: xorps  xmm0,xmm0
    0x258986f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2589874: jmp    258987c
    0x2589876: xorps  xmm0,xmm0
    0x2589879: movups XMMWORD PTR [rbx],xmm0
    0x258987c: lea    rdi,[rsp+0x10]
    0x2589881: call   1e6c520 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::~shared_ptr()@plt>
    0x2589886: lea    rdi,[rsp+0x8]
    0x258988b: call   1e2af20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::~Allocator()@plt>
    0x2589890: mov    rax,rbx
    0x2589893: add    rsp,0x20
    0x2589897: pop    rbx
    0x2589898: pop    r14
    0x258989a: pop    r15
    0x258989c: ret
    0x258989d: mov    rbx,rax
    0x25898a0: lea    rdi,[rsp+0x10]
    0x25898a5: call   1e6c520 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::~shared_ptr()@plt>
    0x25898aa: jmp    25898af
    0x25898ac: mov    rbx,rax
    0x25898af: lea    rdi,[rsp+0x8]
    0x25898b4: call   1e2af20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::~Allocator()@plt>
    0x25898b9: mov    rdi,rbx
    0x25898bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2589820";
}
// XP2 pending 0x25898d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25898d0: xor    eax,eax
    0x25898d2: cmp    QWORD PTR [rsi],0x0
    0x25898d6: sete   al
    0x25898d9: lea    eax,[rax+rax*4]
    0x25898dc: ret
    */
    throw "TODO: reconstruct 0x25898d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>
// XP2 pending 0x2589c00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::EffectFactory() {
    /* XP2 assembly
    0x2589c00: push   r14
    0x2589c02: push   rbx
    0x2589c03: push   rax
    0x2589c04: mov    rbx,rdi
    0x2589c07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2589c0c: mov    rax,QWORD PTR [rip+0x1590d35]        # 3b1a948 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>+0x86160>
    0x2589c13: add    rax,0x10
    0x2589c17: mov    QWORD PTR [rbx],rax
    0x2589c1a: lea    rdi,[rip+0x914b24]        # 2e9e745 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9015>
    0x2589c21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2589c26: mov    DWORD PTR [rbx+0x8],eax
    0x2589c29: add    rsp,0x8
    0x2589c2d: pop    rbx
    0x2589c2e: pop    r14
    0x2589c30: ret
    0x2589c31: mov    r14,rax
    0x2589c34: mov    rdi,rbx
    0x2589c37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2589c3c: mov    rdi,r14
    0x2589c3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2589c00";
}
// XP2 pending 0x2589d20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::~EffectFactory() {
    /* XP2 assembly
    0x2589d20: push   rbx
    0x2589d21: mov    rbx,rdi
    0x2589d24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2589d29: mov    rdi,rbx
    0x2589d2c: pop    rbx
    0x2589d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2589d20";
}
// XP2 pending 0x2589d40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::GetTypeId() const {
    /* XP2 assembly
    0x2589d40: mov    eax,DWORD PTR [rdi+0x8]
    0x2589d43: ret
    */
    throw "TODO: reconstruct 0x2589d40";
}
// XP2 pending 0x2589d50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::GetTypeName() const {
    /* XP2 assembly
    0x2589d50: lea    rax,[rip+0x9149ee]        # 2e9e745 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9015>
    0x2589d57: ret
    */
    throw "TODO: reconstruct 0x2589d50";
}
// XP2 pending 0x2589d60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2589d60: ret
    */
    throw "TODO: reconstruct 0x2589d60";
}
// XP2 pending 0x2589d70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2589d70: mov    al,0x1
    0x2589d72: ret
    */
    throw "TODO: reconstruct 0x2589d70";
}
// XP2 pending 0x2589d80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2589d80: push   r15
    0x2589d82: push   r14
    0x2589d84: push   rbx
    0x2589d85: sub    rsp,0x20
    0x2589d89: mov    r14,rdx
    0x2589d8c: mov    rbx,rdi
    0x2589d8f: lea    r15,[rsp+0x8]
    0x2589d94: mov    rdi,r15
    0x2589d97: call   1ef3bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::Allocator()@plt>
    0x2589d9c: lea    rdi,[rsp+0x10]
    0x2589da1: mov    rsi,r15
    0x2589da4: call   1e7b7b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech> const&)@plt>
    0x2589da9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2589dae: test   rdi,rdi
    0x2589db1: je     2589dd6
    0x2589db3: mov    rsi,r14
    0x2589db6: call   1f08400 <GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2589dbb: mov    rax,QWORD PTR [rsp+0x10]
    0x2589dc0: mov    QWORD PTR [rbx],rax
    0x2589dc3: mov    rax,QWORD PTR [rsp+0x18]
    0x2589dc8: mov    QWORD PTR [rbx+0x8],rax
    0x2589dcc: xorps  xmm0,xmm0
    0x2589dcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2589dd4: jmp    2589ddc
    0x2589dd6: xorps  xmm0,xmm0
    0x2589dd9: movups XMMWORD PTR [rbx],xmm0
    0x2589ddc: lea    rdi,[rsp+0x10]
    0x2589de1: call   1e01c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::~shared_ptr()@plt>
    0x2589de6: lea    rdi,[rsp+0x8]
    0x2589deb: call   1e8a110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::~Allocator()@plt>
    0x2589df0: mov    rax,rbx
    0x2589df3: add    rsp,0x20
    0x2589df7: pop    rbx
    0x2589df8: pop    r14
    0x2589dfa: pop    r15
    0x2589dfc: ret
    0x2589dfd: mov    rbx,rax
    0x2589e00: lea    rdi,[rsp+0x10]
    0x2589e05: call   1e01c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::~shared_ptr()@plt>
    0x2589e0a: jmp    2589e0f
    0x2589e0c: mov    rbx,rax
    0x2589e0f: lea    rdi,[rsp+0x8]
    0x2589e14: call   1e8a110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::~Allocator()@plt>
    0x2589e19: mov    rdi,rbx
    0x2589e1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2589d80";
}
// XP2 pending 0x2589e30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2589e30: xor    eax,eax
    0x2589e32: cmp    QWORD PTR [rsi],0x0
    0x2589e36: sete   al
    0x2589e39: lea    eax,[rax+rax*4]
    0x2589e3c: ret
    */
    throw "TODO: reconstruct 0x2589e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>
// XP2 pending 0x258a160
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::EffectFactory() {
    /* XP2 assembly
    0x258a160: push   r14
    0x258a162: push   rbx
    0x258a163: push   rax
    0x258a164: mov    rbx,rdi
    0x258a167: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258a16c: mov    rax,QWORD PTR [rip+0x157e56d]        # 3b086e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>+0x73e38>
    0x258a173: add    rax,0x10
    0x258a177: mov    QWORD PTR [rbx],rax
    0x258a17a: lea    rdi,[rip+0x9145f4]        # 2e9e775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9045>
    0x258a181: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258a186: mov    DWORD PTR [rbx+0x8],eax
    0x258a189: add    rsp,0x8
    0x258a18d: pop    rbx
    0x258a18e: pop    r14
    0x258a190: ret
    0x258a191: mov    r14,rax
    0x258a194: mov    rdi,rbx
    0x258a197: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258a19c: mov    rdi,r14
    0x258a19f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258a160";
}
// XP2 pending 0x258a280
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x258a280: push   rbx
    0x258a281: mov    rbx,rdi
    0x258a284: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258a289: mov    rdi,rbx
    0x258a28c: pop    rbx
    0x258a28d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258a280";
}
// XP2 pending 0x258a2a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x258a2a0: mov    eax,DWORD PTR [rdi+0x8]
    0x258a2a3: ret
    */
    throw "TODO: reconstruct 0x258a2a0";
}
// XP2 pending 0x258a2b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x258a2b0: lea    rax,[rip+0x9144be]        # 2e9e775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9045>
    0x258a2b7: ret
    */
    throw "TODO: reconstruct 0x258a2b0";
}
// XP2 pending 0x258a2c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258a2c0: ret
    */
    throw "TODO: reconstruct 0x258a2c0";
}
// XP2 pending 0x258a2d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258a2d0: mov    al,0x1
    0x258a2d2: ret
    */
    throw "TODO: reconstruct 0x258a2d0";
}
// XP2 pending 0x258a2e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258a2e0: push   r15
    0x258a2e2: push   r14
    0x258a2e4: push   rbx
    0x258a2e5: sub    rsp,0x20
    0x258a2e9: mov    r14,rdx
    0x258a2ec: mov    rbx,rdi
    0x258a2ef: lea    r15,[rsp+0x8]
    0x258a2f4: mov    rdi,r15
    0x258a2f7: call   1e0d960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::Allocator()@plt>
    0x258a2fc: lea    rdi,[rsp+0x10]
    0x258a301: mov    rsi,r15
    0x258a304: call   1e18a60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed> const&)@plt>
    0x258a309: mov    rdi,QWORD PTR [rsp+0x10]
    0x258a30e: test   rdi,rdi
    0x258a311: je     258a336
    0x258a313: mov    rsi,r14
    0x258a316: call   1f0f350 <GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258a31b: mov    rax,QWORD PTR [rsp+0x10]
    0x258a320: mov    QWORD PTR [rbx],rax
    0x258a323: mov    rax,QWORD PTR [rsp+0x18]
    0x258a328: mov    QWORD PTR [rbx+0x8],rax
    0x258a32c: xorps  xmm0,xmm0
    0x258a32f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258a334: jmp    258a33c
    0x258a336: xorps  xmm0,xmm0
    0x258a339: movups XMMWORD PTR [rbx],xmm0
    0x258a33c: lea    rdi,[rsp+0x10]
    0x258a341: call   1f84510 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::~shared_ptr()@plt>
    0x258a346: lea    rdi,[rsp+0x8]
    0x258a34b: call   1eb2c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::~Allocator()@plt>
    0x258a350: mov    rax,rbx
    0x258a353: add    rsp,0x20
    0x258a357: pop    rbx
    0x258a358: pop    r14
    0x258a35a: pop    r15
    0x258a35c: ret
    0x258a35d: mov    rbx,rax
    0x258a360: lea    rdi,[rsp+0x10]
    0x258a365: call   1f84510 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::~shared_ptr()@plt>
    0x258a36a: jmp    258a36f
    0x258a36c: mov    rbx,rax
    0x258a36f: lea    rdi,[rsp+0x8]
    0x258a374: call   1eb2c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::~Allocator()@plt>
    0x258a379: mov    rdi,rbx
    0x258a37c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258a2e0";
}
// XP2 pending 0x258a390
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258a390: xor    eax,eax
    0x258a392: cmp    QWORD PTR [rsi],0x0
    0x258a396: sete   al
    0x258a399: lea    eax,[rax+rax*4]
    0x258a39c: ret
    */
    throw "TODO: reconstruct 0x258a390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>
// XP2 pending 0x258a6c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::EffectFactory() {
    /* XP2 assembly
    0x258a6c0: push   r14
    0x258a6c2: push   rbx
    0x258a6c3: push   rax
    0x258a6c4: mov    rbx,rdi
    0x258a6c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258a6cc: mov    rax,QWORD PTR [rip+0x1592edd]        # 3b1d5b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>+0x88c48>
    0x258a6d3: add    rax,0x10
    0x258a6d7: mov    QWORD PTR [rbx],rax
    0x258a6da: lea    rdi,[rip+0x9140cc]        # 2e9e7ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x907d>
    0x258a6e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258a6e6: mov    DWORD PTR [rbx+0x8],eax
    0x258a6e9: add    rsp,0x8
    0x258a6ed: pop    rbx
    0x258a6ee: pop    r14
    0x258a6f0: ret
    0x258a6f1: mov    r14,rax
    0x258a6f4: mov    rdi,rbx
    0x258a6f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258a6fc: mov    rdi,r14
    0x258a6ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258a6c0";
}
// XP2 pending 0x258a7e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::~EffectFactory() {
    /* XP2 assembly
    0x258a7e0: push   rbx
    0x258a7e1: mov    rbx,rdi
    0x258a7e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258a7e9: mov    rdi,rbx
    0x258a7ec: pop    rbx
    0x258a7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258a7e0";
}
// XP2 pending 0x258a800
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::GetTypeId() const {
    /* XP2 assembly
    0x258a800: mov    eax,DWORD PTR [rdi+0x8]
    0x258a803: ret
    */
    throw "TODO: reconstruct 0x258a800";
}
// XP2 pending 0x258a810
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::GetTypeName() const {
    /* XP2 assembly
    0x258a810: lea    rax,[rip+0x913f96]        # 2e9e7ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x907d>
    0x258a817: ret
    */
    throw "TODO: reconstruct 0x258a810";
}
// XP2 pending 0x258a820
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258a820: ret
    */
    throw "TODO: reconstruct 0x258a820";
}
// XP2 pending 0x258a830
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258a830: mov    al,0x1
    0x258a832: ret
    */
    throw "TODO: reconstruct 0x258a830";
}
// XP2 pending 0x258a840
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258a840: push   r15
    0x258a842: push   r14
    0x258a844: push   rbx
    0x258a845: sub    rsp,0x20
    0x258a849: mov    r14,rdx
    0x258a84c: mov    rbx,rdi
    0x258a84f: lea    r15,[rsp+0x8]
    0x258a854: mov    rdi,r15
    0x258a857: call   1f998b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::Allocator()@plt>
    0x258a85c: lea    rdi,[rsp+0x10]
    0x258a861: mov    rsi,r15
    0x258a864: call   1ee1100 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned> const&)@plt>
    0x258a869: mov    rdi,QWORD PTR [rsp+0x10]
    0x258a86e: test   rdi,rdi
    0x258a871: je     258a896
    0x258a873: mov    rsi,r14
    0x258a876: call   1e3dbc0 <GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258a87b: mov    rax,QWORD PTR [rsp+0x10]
    0x258a880: mov    QWORD PTR [rbx],rax
    0x258a883: mov    rax,QWORD PTR [rsp+0x18]
    0x258a888: mov    QWORD PTR [rbx+0x8],rax
    0x258a88c: xorps  xmm0,xmm0
    0x258a88f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258a894: jmp    258a89c
    0x258a896: xorps  xmm0,xmm0
    0x258a899: movups XMMWORD PTR [rbx],xmm0
    0x258a89c: lea    rdi,[rsp+0x10]
    0x258a8a1: call   1efbb10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::~shared_ptr()@plt>
    0x258a8a6: lea    rdi,[rsp+0x8]
    0x258a8ab: call   1e1d420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::~Allocator()@plt>
    0x258a8b0: mov    rax,rbx
    0x258a8b3: add    rsp,0x20
    0x258a8b7: pop    rbx
    0x258a8b8: pop    r14
    0x258a8ba: pop    r15
    0x258a8bc: ret
    0x258a8bd: mov    rbx,rax
    0x258a8c0: lea    rdi,[rsp+0x10]
    0x258a8c5: call   1efbb10 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::~shared_ptr()@plt>
    0x258a8ca: jmp    258a8cf
    0x258a8cc: mov    rbx,rax
    0x258a8cf: lea    rdi,[rsp+0x8]
    0x258a8d4: call   1e1d420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::~Allocator()@plt>
    0x258a8d9: mov    rdi,rbx
    0x258a8dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258a840";
}
// XP2 pending 0x258a8f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258a8f0: xor    eax,eax
    0x258a8f2: cmp    QWORD PTR [rsi],0x0
    0x258a8f6: sete   al
    0x258a8f9: lea    eax,[rax+rax*4]
    0x258a8fc: ret
    */
    throw "TODO: reconstruct 0x258a8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>
// XP2 pending 0x258ac20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::EffectFactory() {
    /* XP2 assembly
    0x258ac20: push   r14
    0x258ac22: push   rbx
    0x258ac23: push   rax
    0x258ac24: mov    rbx,rdi
    0x258ac27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258ac2c: mov    rax,QWORD PTR [rip+0x158a42d]        # 3b15060 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>+0x80638>
    0x258ac33: add    rax,0x10
    0x258ac37: mov    QWORD PTR [rbx],rax
    0x258ac3a: lea    rdi,[rip+0x913ba3]        # 2e9e7e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90b4>
    0x258ac41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258ac46: mov    DWORD PTR [rbx+0x8],eax
    0x258ac49: add    rsp,0x8
    0x258ac4d: pop    rbx
    0x258ac4e: pop    r14
    0x258ac50: ret
    0x258ac51: mov    r14,rax
    0x258ac54: mov    rdi,rbx
    0x258ac57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258ac5c: mov    rdi,r14
    0x258ac5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258ac20";
}
// XP2 pending 0x258ad40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x258ad40: push   rbx
    0x258ad41: mov    rbx,rdi
    0x258ad44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258ad49: mov    rdi,rbx
    0x258ad4c: pop    rbx
    0x258ad4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258ad40";
}
// XP2 pending 0x258ad60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x258ad60: mov    eax,DWORD PTR [rdi+0x8]
    0x258ad63: ret
    */
    throw "TODO: reconstruct 0x258ad60";
}
// XP2 pending 0x258ad70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x258ad70: lea    rax,[rip+0x913a6d]        # 2e9e7e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90b4>
    0x258ad77: ret
    */
    throw "TODO: reconstruct 0x258ad70";
}
// XP2 pending 0x258ad80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258ad80: ret
    */
    throw "TODO: reconstruct 0x258ad80";
}
// XP2 pending 0x258ad90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258ad90: mov    al,0x1
    0x258ad92: ret
    */
    throw "TODO: reconstruct 0x258ad90";
}
// XP2 pending 0x258ada0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258ada0: push   r15
    0x258ada2: push   r14
    0x258ada4: push   rbx
    0x258ada5: sub    rsp,0x20
    0x258ada9: mov    r14,rdx
    0x258adac: mov    rbx,rdi
    0x258adaf: lea    r15,[rsp+0x8]
    0x258adb4: mov    rdi,r15
    0x258adb7: call   1ed9700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::Allocator()@plt>
    0x258adbc: lea    rdi,[rsp+0x10]
    0x258adc1: mov    rsi,r15
    0x258adc4: call   1f0b4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed> const&)@plt>
    0x258adc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258adce: test   rdi,rdi
    0x258add1: je     258adf6
    0x258add3: mov    rsi,r14
    0x258add6: call   1e15200 <GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258addb: mov    rax,QWORD PTR [rsp+0x10]
    0x258ade0: mov    QWORD PTR [rbx],rax
    0x258ade3: mov    rax,QWORD PTR [rsp+0x18]
    0x258ade8: mov    QWORD PTR [rbx+0x8],rax
    0x258adec: xorps  xmm0,xmm0
    0x258adef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258adf4: jmp    258adfc
    0x258adf6: xorps  xmm0,xmm0
    0x258adf9: movups XMMWORD PTR [rbx],xmm0
    0x258adfc: lea    rdi,[rsp+0x10]
    0x258ae01: call   1f9a530 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::~shared_ptr()@plt>
    0x258ae06: lea    rdi,[rsp+0x8]
    0x258ae0b: call   1fa4f90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::~Allocator()@plt>
    0x258ae10: mov    rax,rbx
    0x258ae13: add    rsp,0x20
    0x258ae17: pop    rbx
    0x258ae18: pop    r14
    0x258ae1a: pop    r15
    0x258ae1c: ret
    0x258ae1d: mov    rbx,rax
    0x258ae20: lea    rdi,[rsp+0x10]
    0x258ae25: call   1f9a530 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::~shared_ptr()@plt>
    0x258ae2a: jmp    258ae2f
    0x258ae2c: mov    rbx,rax
    0x258ae2f: lea    rdi,[rsp+0x8]
    0x258ae34: call   1fa4f90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::~Allocator()@plt>
    0x258ae39: mov    rdi,rbx
    0x258ae3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258ada0";
}
// XP2 pending 0x258ae50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258ae50: xor    eax,eax
    0x258ae52: cmp    QWORD PTR [rsi],0x0
    0x258ae56: sete   al
    0x258ae59: lea    eax,[rax+rax*4]
    0x258ae5c: ret
    */
    throw "TODO: reconstruct 0x258ae50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>
// XP2 pending 0x258b180
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::EffectFactory() {
    /* XP2 assembly
    0x258b180: push   r14
    0x258b182: push   rbx
    0x258b183: push   rax
    0x258b184: mov    rbx,rdi
    0x258b187: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258b18c: mov    rax,QWORD PTR [rip+0x1582555]        # 3b0d6e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>+0x78c00>
    0x258b193: add    rax,0x10
    0x258b197: mov    QWORD PTR [rbx],rax
    0x258b19a: lea    rdi,[rip+0x913686]        # 2e9e827 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90f7>
    0x258b1a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258b1a6: mov    DWORD PTR [rbx+0x8],eax
    0x258b1a9: add    rsp,0x8
    0x258b1ad: pop    rbx
    0x258b1ae: pop    r14
    0x258b1b0: ret
    0x258b1b1: mov    r14,rax
    0x258b1b4: mov    rdi,rbx
    0x258b1b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258b1bc: mov    rdi,r14
    0x258b1bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258b180";
}
// XP2 pending 0x258b2a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::~EffectFactory() {
    /* XP2 assembly
    0x258b2a0: push   rbx
    0x258b2a1: mov    rbx,rdi
    0x258b2a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258b2a9: mov    rdi,rbx
    0x258b2ac: pop    rbx
    0x258b2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258b2a0";
}
// XP2 pending 0x258b2c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::GetTypeId() const {
    /* XP2 assembly
    0x258b2c0: mov    eax,DWORD PTR [rdi+0x8]
    0x258b2c3: ret
    */
    throw "TODO: reconstruct 0x258b2c0";
}
// XP2 pending 0x258b2d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::GetTypeName() const {
    /* XP2 assembly
    0x258b2d0: lea    rax,[rip+0x913550]        # 2e9e827 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x90f7>
    0x258b2d7: ret
    */
    throw "TODO: reconstruct 0x258b2d0";
}
// XP2 pending 0x258b2e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258b2e0: ret
    */
    throw "TODO: reconstruct 0x258b2e0";
}
// XP2 pending 0x258b2f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258b2f0: mov    al,0x1
    0x258b2f2: ret
    */
    throw "TODO: reconstruct 0x258b2f0";
}
// XP2 pending 0x258b300
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258b300: push   r15
    0x258b302: push   r14
    0x258b304: push   rbx
    0x258b305: sub    rsp,0x20
    0x258b309: mov    r14,rdx
    0x258b30c: mov    rbx,rdi
    0x258b30f: lea    r15,[rsp+0x8]
    0x258b314: mov    rdi,r15
    0x258b317: call   1e6b570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::Allocator()@plt>
    0x258b31c: lea    rdi,[rsp+0x10]
    0x258b321: mov    rsi,r15
    0x258b324: call   1e8dfa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered> const&)@plt>
    0x258b329: mov    rdi,QWORD PTR [rsp+0x10]
    0x258b32e: test   rdi,rdi
    0x258b331: je     258b356
    0x258b333: mov    rsi,r14
    0x258b336: call   1e3e820 <GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258b33b: mov    rax,QWORD PTR [rsp+0x10]
    0x258b340: mov    QWORD PTR [rbx],rax
    0x258b343: mov    rax,QWORD PTR [rsp+0x18]
    0x258b348: mov    QWORD PTR [rbx+0x8],rax
    0x258b34c: xorps  xmm0,xmm0
    0x258b34f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258b354: jmp    258b35c
    0x258b356: xorps  xmm0,xmm0
    0x258b359: movups XMMWORD PTR [rbx],xmm0
    0x258b35c: lea    rdi,[rsp+0x10]
    0x258b361: call   1e04d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::~shared_ptr()@plt>
    0x258b366: lea    rdi,[rsp+0x8]
    0x258b36b: call   1eb63d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::~Allocator()@plt>
    0x258b370: mov    rax,rbx
    0x258b373: add    rsp,0x20
    0x258b377: pop    rbx
    0x258b378: pop    r14
    0x258b37a: pop    r15
    0x258b37c: ret
    0x258b37d: mov    rbx,rax
    0x258b380: lea    rdi,[rsp+0x10]
    0x258b385: call   1e04d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::~shared_ptr()@plt>
    0x258b38a: jmp    258b38f
    0x258b38c: mov    rbx,rax
    0x258b38f: lea    rdi,[rsp+0x8]
    0x258b394: call   1eb63d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::~Allocator()@plt>
    0x258b399: mov    rdi,rbx
    0x258b39c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258b300";
}
// XP2 pending 0x258b3b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258b3b0: xor    eax,eax
    0x258b3b2: cmp    QWORD PTR [rsi],0x0
    0x258b3b6: sete   al
    0x258b3b9: lea    eax,[rax+rax*4]
    0x258b3bc: ret
    */
    throw "TODO: reconstruct 0x258b3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>
// XP2 pending 0x25fe620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::EffectFactory() {
    /* XP2 assembly
    0x25fe620: push   r14
    0x25fe622: push   rbx
    0x25fe623: push   rax
    0x25fe624: mov    rbx,rdi
    0x25fe627: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25fe62c: mov    rax,QWORD PTR [rip+0x151abbd]        # 3b191f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>+0x78038>
    0x25fe633: add    rax,0x10
    0x25fe637: mov    QWORD PTR [rbx],rax
    0x25fe63a: lea    rdi,[rip+0x8a4aa7]        # 2ea30e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9b8>
    0x25fe641: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25fe646: mov    DWORD PTR [rbx+0x8],eax
    0x25fe649: add    rsp,0x8
    0x25fe64d: pop    rbx
    0x25fe64e: pop    r14
    0x25fe650: ret
    0x25fe651: mov    r14,rax
    0x25fe654: mov    rdi,rbx
    0x25fe657: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fe65c: mov    rdi,r14
    0x25fe65f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fe620";
}
// XP2 pending 0x25fe740
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::~EffectFactory() {
    /* XP2 assembly
    0x25fe740: push   rbx
    0x25fe741: mov    rbx,rdi
    0x25fe744: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25fe749: mov    rdi,rbx
    0x25fe74c: pop    rbx
    0x25fe74d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25fe740";
}
// XP2 pending 0x25fe760
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::GetTypeId() const {
    /* XP2 assembly
    0x25fe760: mov    eax,DWORD PTR [rdi+0x8]
    0x25fe763: ret
    */
    throw "TODO: reconstruct 0x25fe760";
}
// XP2 pending 0x25fe770
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::GetTypeName() const {
    /* XP2 assembly
    0x25fe770: lea    rax,[rip+0x8a4971]        # 2ea30e8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd9b8>
    0x25fe777: ret
    */
    throw "TODO: reconstruct 0x25fe770";
}
// XP2 pending 0x25fe780
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25fe780: ret
    */
    throw "TODO: reconstruct 0x25fe780";
}
// XP2 pending 0x25fe790
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25fe790: mov    al,0x1
    0x25fe792: ret
    */
    throw "TODO: reconstruct 0x25fe790";
}
// XP2 pending 0x25fe7a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25fe7a0: push   r15
    0x25fe7a2: push   r14
    0x25fe7a4: push   rbx
    0x25fe7a5: sub    rsp,0x20
    0x25fe7a9: mov    r14,rdx
    0x25fe7ac: mov    rbx,rdi
    0x25fe7af: lea    r15,[rsp+0x8]
    0x25fe7b4: mov    rdi,r15
    0x25fe7b7: call   1e8f790 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::Allocator()@plt>
    0x25fe7bc: lea    rdi,[rsp+0x10]
    0x25fe7c1: mov    rsi,r15
    0x25fe7c4: call   1f3c050 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR> const&)@plt>
    0x25fe7c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25fe7ce: test   rdi,rdi
    0x25fe7d1: je     25fe7f6
    0x25fe7d3: mov    rsi,r14
    0x25fe7d6: call   1f58c90 <GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25fe7db: mov    rax,QWORD PTR [rsp+0x10]
    0x25fe7e0: mov    QWORD PTR [rbx],rax
    0x25fe7e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25fe7e8: mov    QWORD PTR [rbx+0x8],rax
    0x25fe7ec: xorps  xmm0,xmm0
    0x25fe7ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25fe7f4: jmp    25fe7fc
    0x25fe7f6: xorps  xmm0,xmm0
    0x25fe7f9: movups XMMWORD PTR [rbx],xmm0
    0x25fe7fc: lea    rdi,[rsp+0x10]
    0x25fe801: call   1f53410 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::~shared_ptr()@plt>
    0x25fe806: lea    rdi,[rsp+0x8]
    0x25fe80b: call   1e3bbe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::~Allocator()@plt>
    0x25fe810: mov    rax,rbx
    0x25fe813: add    rsp,0x20
    0x25fe817: pop    rbx
    0x25fe818: pop    r14
    0x25fe81a: pop    r15
    0x25fe81c: ret
    0x25fe81d: mov    rbx,rax
    0x25fe820: lea    rdi,[rsp+0x10]
    0x25fe825: call   1f53410 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::~shared_ptr()@plt>
    0x25fe82a: jmp    25fe82f
    0x25fe82c: mov    rbx,rax
    0x25fe82f: lea    rdi,[rsp+0x8]
    0x25fe834: call   1e3bbe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::~Allocator()@plt>
    0x25fe839: mov    rdi,rbx
    0x25fe83c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25fe7a0";
}
// XP2 pending 0x25fe850
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25fe850: xor    eax,eax
    0x25fe852: cmp    QWORD PTR [rsi],0x0
    0x25fe856: sete   al
    0x25fe859: lea    eax,[rax+rax*4]
    0x25fe85c: ret
    */
    throw "TODO: reconstruct 0x25fe850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>
// XP2 pending 0x258b6e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::EffectFactory() {
    /* XP2 assembly
    0x258b6e0: push   r14
    0x258b6e2: push   rbx
    0x258b6e3: push   rax
    0x258b6e4: mov    rbx,rdi
    0x258b6e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258b6ec: mov    rax,QWORD PTR [rip+0x1588955]        # 3b14048 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>+0x7f4a0>
    0x258b6f3: add    rax,0x10
    0x258b6f7: mov    QWORD PTR [rbx],rax
    0x258b6fa: lea    rdi,[rip+0x913163]        # 2e9e864 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9134>
    0x258b701: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258b706: mov    DWORD PTR [rbx+0x8],eax
    0x258b709: add    rsp,0x8
    0x258b70d: pop    rbx
    0x258b70e: pop    r14
    0x258b710: ret
    0x258b711: mov    r14,rax
    0x258b714: mov    rdi,rbx
    0x258b717: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258b71c: mov    rdi,r14
    0x258b71f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258b6e0";
}
// XP2 pending 0x258b800
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::~EffectFactory() {
    /* XP2 assembly
    0x258b800: push   rbx
    0x258b801: mov    rbx,rdi
    0x258b804: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258b809: mov    rdi,rbx
    0x258b80c: pop    rbx
    0x258b80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258b800";
}
// XP2 pending 0x258b820
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::GetTypeId() const {
    /* XP2 assembly
    0x258b820: mov    eax,DWORD PTR [rdi+0x8]
    0x258b823: ret
    */
    throw "TODO: reconstruct 0x258b820";
}
// XP2 pending 0x258b830
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::GetTypeName() const {
    /* XP2 assembly
    0x258b830: lea    rax,[rip+0x91302d]        # 2e9e864 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9134>
    0x258b837: ret
    */
    throw "TODO: reconstruct 0x258b830";
}
// XP2 pending 0x258b840
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258b840: ret
    */
    throw "TODO: reconstruct 0x258b840";
}
// XP2 pending 0x258b850
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258b850: mov    al,0x1
    0x258b852: ret
    */
    throw "TODO: reconstruct 0x258b850";
}
// XP2 pending 0x258b860
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258b860: push   r15
    0x258b862: push   r14
    0x258b864: push   rbx
    0x258b865: sub    rsp,0x20
    0x258b869: mov    r14,rdx
    0x258b86c: mov    rbx,rdi
    0x258b86f: lea    r15,[rsp+0x8]
    0x258b874: mov    rdi,r15
    0x258b877: call   1fb73e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::Allocator()@plt>
    0x258b87c: lea    rdi,[rsp+0x10]
    0x258b881: mov    rsi,r15
    0x258b884: call   1f1c730 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled> const&)@plt>
    0x258b889: mov    rdi,QWORD PTR [rsp+0x10]
    0x258b88e: test   rdi,rdi
    0x258b891: je     258b8b6
    0x258b893: mov    rsi,r14
    0x258b896: call   1e9d0b0 <GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258b89b: mov    rax,QWORD PTR [rsp+0x10]
    0x258b8a0: mov    QWORD PTR [rbx],rax
    0x258b8a3: mov    rax,QWORD PTR [rsp+0x18]
    0x258b8a8: mov    QWORD PTR [rbx+0x8],rax
    0x258b8ac: xorps  xmm0,xmm0
    0x258b8af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258b8b4: jmp    258b8bc
    0x258b8b6: xorps  xmm0,xmm0
    0x258b8b9: movups XMMWORD PTR [rbx],xmm0
    0x258b8bc: lea    rdi,[rsp+0x10]
    0x258b8c1: call   1e668c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::~shared_ptr()@plt>
    0x258b8c6: lea    rdi,[rsp+0x8]
    0x258b8cb: call   1f35da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::~Allocator()@plt>
    0x258b8d0: mov    rax,rbx
    0x258b8d3: add    rsp,0x20
    0x258b8d7: pop    rbx
    0x258b8d8: pop    r14
    0x258b8da: pop    r15
    0x258b8dc: ret
    0x258b8dd: mov    rbx,rax
    0x258b8e0: lea    rdi,[rsp+0x10]
    0x258b8e5: call   1e668c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::~shared_ptr()@plt>
    0x258b8ea: jmp    258b8ef
    0x258b8ec: mov    rbx,rax
    0x258b8ef: lea    rdi,[rsp+0x8]
    0x258b8f4: call   1f35da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::~Allocator()@plt>
    0x258b8f9: mov    rdi,rbx
    0x258b8fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258b860";
}
// XP2 pending 0x258b910
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258b910: xor    eax,eax
    0x258b912: cmp    QWORD PTR [rsi],0x0
    0x258b916: sete   al
    0x258b919: lea    eax,[rax+rax*4]
    0x258b91c: ret
    */
    throw "TODO: reconstruct 0x258b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>
// XP2 pending 0x258bc40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::EffectFactory() {
    /* XP2 assembly
    0x258bc40: push   r14
    0x258bc42: push   rbx
    0x258bc43: push   rax
    0x258bc44: mov    rbx,rdi
    0x258bc47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258bc4c: mov    rax,QWORD PTR [rip+0x157d1b5]        # 3b08e08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>+0x741a0>
    0x258bc53: add    rax,0x10
    0x258bc57: mov    QWORD PTR [rbx],rax
    0x258bc5a: lea    rdi,[rip+0x912c44]        # 2e9e8a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9175>
    0x258bc61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258bc66: mov    DWORD PTR [rbx+0x8],eax
    0x258bc69: add    rsp,0x8
    0x258bc6d: pop    rbx
    0x258bc6e: pop    r14
    0x258bc70: ret
    0x258bc71: mov    r14,rax
    0x258bc74: mov    rdi,rbx
    0x258bc77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258bc7c: mov    rdi,r14
    0x258bc7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258bc40";
}
// XP2 pending 0x258bd60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x258bd60: push   rbx
    0x258bd61: mov    rbx,rdi
    0x258bd64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258bd69: mov    rdi,rbx
    0x258bd6c: pop    rbx
    0x258bd6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258bd60";
}
// XP2 pending 0x258bd80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x258bd80: mov    eax,DWORD PTR [rdi+0x8]
    0x258bd83: ret
    */
    throw "TODO: reconstruct 0x258bd80";
}
// XP2 pending 0x258bd90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x258bd90: lea    rax,[rip+0x912b0e]        # 2e9e8a5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9175>
    0x258bd97: ret
    */
    throw "TODO: reconstruct 0x258bd90";
}
// XP2 pending 0x258bda0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258bda0: ret
    */
    throw "TODO: reconstruct 0x258bda0";
}
// XP2 pending 0x258bdb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258bdb0: mov    al,0x1
    0x258bdb2: ret
    */
    throw "TODO: reconstruct 0x258bdb0";
}
// XP2 pending 0x258bdc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258bdc0: push   r15
    0x258bdc2: push   r14
    0x258bdc4: push   rbx
    0x258bdc5: sub    rsp,0x20
    0x258bdc9: mov    r14,rdx
    0x258bdcc: mov    rbx,rdi
    0x258bdcf: lea    r15,[rsp+0x8]
    0x258bdd4: mov    rdi,r15
    0x258bdd7: call   1e7b130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::Allocator()@plt>
    0x258bddc: lea    rdi,[rsp+0x10]
    0x258bde1: mov    rsi,r15
    0x258bde4: call   1f3b060 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed> const&)@plt>
    0x258bde9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258bdee: test   rdi,rdi
    0x258bdf1: je     258be16
    0x258bdf3: mov    rsi,r14
    0x258bdf6: call   1eda030 <GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258bdfb: mov    rax,QWORD PTR [rsp+0x10]
    0x258be00: mov    QWORD PTR [rbx],rax
    0x258be03: mov    rax,QWORD PTR [rsp+0x18]
    0x258be08: mov    QWORD PTR [rbx+0x8],rax
    0x258be0c: xorps  xmm0,xmm0
    0x258be0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258be14: jmp    258be1c
    0x258be16: xorps  xmm0,xmm0
    0x258be19: movups XMMWORD PTR [rbx],xmm0
    0x258be1c: lea    rdi,[rsp+0x10]
    0x258be21: call   1f6bd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::~shared_ptr()@plt>
    0x258be26: lea    rdi,[rsp+0x8]
    0x258be2b: call   1e2cea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::~Allocator()@plt>
    0x258be30: mov    rax,rbx
    0x258be33: add    rsp,0x20
    0x258be37: pop    rbx
    0x258be38: pop    r14
    0x258be3a: pop    r15
    0x258be3c: ret
    0x258be3d: mov    rbx,rax
    0x258be40: lea    rdi,[rsp+0x10]
    0x258be45: call   1f6bd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::~shared_ptr()@plt>
    0x258be4a: jmp    258be4f
    0x258be4c: mov    rbx,rax
    0x258be4f: lea    rdi,[rsp+0x8]
    0x258be54: call   1e2cea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::~Allocator()@plt>
    0x258be59: mov    rdi,rbx
    0x258be5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258bdc0";
}
// XP2 pending 0x258be70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258be70: xor    eax,eax
    0x258be72: cmp    QWORD PTR [rsi],0x0
    0x258be76: sete   al
    0x258be79: lea    eax,[rax+rax*4]
    0x258be7c: ret
    */
    throw "TODO: reconstruct 0x258be70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>
// XP2 pending 0x258c1a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::EffectFactory() {
    /* XP2 assembly
    0x258c1a0: push   r14
    0x258c1a2: push   rbx
    0x258c1a3: push   rax
    0x258c1a4: mov    rbx,rdi
    0x258c1a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258c1ac: mov    rax,QWORD PTR [rip+0x1582175]        # 3b0e328 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>+0x79600>
    0x258c1b3: add    rax,0x10
    0x258c1b7: mov    QWORD PTR [rbx],rax
    0x258c1ba: lea    rdi,[rip+0x912724]        # 2e9e8e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91b5>
    0x258c1c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258c1c6: mov    DWORD PTR [rbx+0x8],eax
    0x258c1c9: add    rsp,0x8
    0x258c1cd: pop    rbx
    0x258c1ce: pop    r14
    0x258c1d0: ret
    0x258c1d1: mov    r14,rax
    0x258c1d4: mov    rdi,rbx
    0x258c1d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258c1dc: mov    rdi,r14
    0x258c1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258c1a0";
}
// XP2 pending 0x258c2c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::~EffectFactory() {
    /* XP2 assembly
    0x258c2c0: push   rbx
    0x258c2c1: mov    rbx,rdi
    0x258c2c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258c2c9: mov    rdi,rbx
    0x258c2cc: pop    rbx
    0x258c2cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258c2c0";
}
// XP2 pending 0x258c2e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::GetTypeId() const {
    /* XP2 assembly
    0x258c2e0: mov    eax,DWORD PTR [rdi+0x8]
    0x258c2e3: ret
    */
    throw "TODO: reconstruct 0x258c2e0";
}
// XP2 pending 0x258c2f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::GetTypeName() const {
    /* XP2 assembly
    0x258c2f0: lea    rax,[rip+0x9125ee]        # 2e9e8e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91b5>
    0x258c2f7: ret
    */
    throw "TODO: reconstruct 0x258c2f0";
}
// XP2 pending 0x258c300
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258c300: ret
    */
    throw "TODO: reconstruct 0x258c300";
}
// XP2 pending 0x258c310
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258c310: mov    al,0x1
    0x258c312: ret
    */
    throw "TODO: reconstruct 0x258c310";
}
// XP2 pending 0x258c320
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258c320: push   r15
    0x258c322: push   r14
    0x258c324: push   rbx
    0x258c325: sub    rsp,0x20
    0x258c329: mov    r14,rdx
    0x258c32c: mov    rbx,rdi
    0x258c32f: lea    r15,[rsp+0x8]
    0x258c334: mov    rdi,r15
    0x258c337: call   1e9a040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::Allocator()@plt>
    0x258c33c: lea    rdi,[rsp+0x10]
    0x258c341: mov    rsi,r15
    0x258c344: call   1f70d70 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission> const&)@plt>
    0x258c349: mov    rdi,QWORD PTR [rsp+0x10]
    0x258c34e: test   rdi,rdi
    0x258c351: je     258c376
    0x258c353: mov    rsi,r14
    0x258c356: call   1e1ee10 <GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258c35b: mov    rax,QWORD PTR [rsp+0x10]
    0x258c360: mov    QWORD PTR [rbx],rax
    0x258c363: mov    rax,QWORD PTR [rsp+0x18]
    0x258c368: mov    QWORD PTR [rbx+0x8],rax
    0x258c36c: xorps  xmm0,xmm0
    0x258c36f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258c374: jmp    258c37c
    0x258c376: xorps  xmm0,xmm0
    0x258c379: movups XMMWORD PTR [rbx],xmm0
    0x258c37c: lea    rdi,[rsp+0x10]
    0x258c381: call   1e79200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::~shared_ptr()@plt>
    0x258c386: lea    rdi,[rsp+0x8]
    0x258c38b: call   1eddb00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::~Allocator()@plt>
    0x258c390: mov    rax,rbx
    0x258c393: add    rsp,0x20
    0x258c397: pop    rbx
    0x258c398: pop    r14
    0x258c39a: pop    r15
    0x258c39c: ret
    0x258c39d: mov    rbx,rax
    0x258c3a0: lea    rdi,[rsp+0x10]
    0x258c3a5: call   1e79200 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::~shared_ptr()@plt>
    0x258c3aa: jmp    258c3af
    0x258c3ac: mov    rbx,rax
    0x258c3af: lea    rdi,[rsp+0x8]
    0x258c3b4: call   1eddb00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::~Allocator()@plt>
    0x258c3b9: mov    rdi,rbx
    0x258c3bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258c320";
}
// XP2 pending 0x258c3d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258c3d0: xor    eax,eax
    0x258c3d2: cmp    QWORD PTR [rsi],0x0
    0x258c3d6: sete   al
    0x258c3d9: lea    eax,[rax+rax*4]
    0x258c3dc: ret
    */
    throw "TODO: reconstruct 0x258c3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>
// XP2 pending 0x258c700
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::EffectFactory() {
    /* XP2 assembly
    0x258c700: push   r14
    0x258c702: push   rbx
    0x258c703: push   rax
    0x258c704: mov    rbx,rdi
    0x258c707: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258c70c: mov    rax,QWORD PTR [rip+0x157b465]        # 3b07b78 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>+0x72d90>
    0x258c713: add    rax,0x10
    0x258c717: mov    QWORD PTR [rbx],rax
    0x258c71a: lea    rdi,[rip+0x885e82]        # 2e125a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xaf3>
    0x258c721: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x258c726: mov    DWORD PTR [rbx+0x8],eax
    0x258c729: add    rsp,0x8
    0x258c72d: pop    rbx
    0x258c72e: pop    r14
    0x258c730: ret
    0x258c731: mov    r14,rax
    0x258c734: mov    rdi,rbx
    0x258c737: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258c73c: mov    rdi,r14
    0x258c73f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258c700";
}
// XP2 pending 0x258c820
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::~EffectFactory() {
    /* XP2 assembly
    0x258c820: push   rbx
    0x258c821: mov    rbx,rdi
    0x258c824: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x258c829: mov    rdi,rbx
    0x258c82c: pop    rbx
    0x258c82d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x258c820";
}
// XP2 pending 0x258c840
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::GetTypeId() const {
    /* XP2 assembly
    0x258c840: mov    eax,DWORD PTR [rdi+0x8]
    0x258c843: ret
    */
    throw "TODO: reconstruct 0x258c840";
}
// XP2 pending 0x258c850
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::GetTypeName() const {
    /* XP2 assembly
    0x258c850: lea    rax,[rip+0x885d4c]        # 2e125a3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xaf3>
    0x258c857: ret
    */
    throw "TODO: reconstruct 0x258c850";
}
// XP2 pending 0x258c860
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x258c860: ret
    */
    throw "TODO: reconstruct 0x258c860";
}
// XP2 pending 0x258c870
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x258c870: mov    al,0x1
    0x258c872: ret
    */
    throw "TODO: reconstruct 0x258c870";
}
// XP2 pending 0x258c880
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x258c880: push   r15
    0x258c882: push   r14
    0x258c884: push   rbx
    0x258c885: sub    rsp,0x20
    0x258c889: mov    r14,rdx
    0x258c88c: mov    rbx,rdi
    0x258c88f: lea    r15,[rsp+0x8]
    0x258c894: mov    rdi,r15
    0x258c897: call   1f3fa70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::Allocator()@plt>
    0x258c89c: lea    rdi,[rsp+0x10]
    0x258c8a1: mov    rsi,r15
    0x258c8a4: call   1f03d40 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost> const&)@plt>
    0x258c8a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x258c8ae: test   rdi,rdi
    0x258c8b1: je     258c8d6
    0x258c8b3: mov    rsi,r14
    0x258c8b6: call   1ec8060 <GameEffects::Effects::AdjustPlayerEraScorePerTechBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258c8bb: mov    rax,QWORD PTR [rsp+0x10]
    0x258c8c0: mov    QWORD PTR [rbx],rax
    0x258c8c3: mov    rax,QWORD PTR [rsp+0x18]
    0x258c8c8: mov    QWORD PTR [rbx+0x8],rax
    0x258c8cc: xorps  xmm0,xmm0
    0x258c8cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x258c8d4: jmp    258c8dc
    0x258c8d6: xorps  xmm0,xmm0
    0x258c8d9: movups XMMWORD PTR [rbx],xmm0
    0x258c8dc: lea    rdi,[rsp+0x10]
    0x258c8e1: call   1ea57f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::~shared_ptr()@plt>
    0x258c8e6: lea    rdi,[rsp+0x8]
    0x258c8eb: call   1f000c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::~Allocator()@plt>
    0x258c8f0: mov    rax,rbx
    0x258c8f3: add    rsp,0x20
    0x258c8f7: pop    rbx
    0x258c8f8: pop    r14
    0x258c8fa: pop    r15
    0x258c8fc: ret
    0x258c8fd: mov    rbx,rax
    0x258c900: lea    rdi,[rsp+0x10]
    0x258c905: call   1ea57f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::~shared_ptr()@plt>
    0x258c90a: jmp    258c90f
    0x258c90c: mov    rbx,rax
    0x258c90f: lea    rdi,[rsp+0x8]
    0x258c914: call   1f000c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::~Allocator()@plt>
    0x258c919: mov    rdi,rbx
    0x258c91c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x258c880";
}
// XP2 pending 0x258c930
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerTechBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x258c930: xor    eax,eax
    0x258c932: cmp    QWORD PTR [rsi],0x0
    0x258c936: sete   al
    0x258c939: lea    eax,[rax+rax*4]
    0x258c93c: ret
    */
    throw "TODO: reconstruct 0x258c930";
}
#endif // XP2 scaffold
