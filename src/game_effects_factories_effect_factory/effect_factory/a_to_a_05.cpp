
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>
// XP2 pending 0x24a7f90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::EffectFactory() {
    /* XP2 assembly
    0x24a7f90: push   r14
    0x24a7f92: push   rbx
    0x24a7f93: push   rax
    0x24a7f94: mov    rbx,rdi
    0x24a7f97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a7f9c: mov    rax,QWORD PTR [rip+0x165fa8d]        # 3b07a30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>+0x8b8c8>
    0x24a7fa3: add    rax,0x10
    0x24a7fa7: mov    QWORD PTR [rbx],rax
    0x24a7faa: lea    rdi,[rip+0x9f07a1]        # 2e98752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3022>
    0x24a7fb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a7fb6: mov    DWORD PTR [rbx+0x8],eax
    0x24a7fb9: add    rsp,0x8
    0x24a7fbd: pop    rbx
    0x24a7fbe: pop    r14
    0x24a7fc0: ret
    0x24a7fc1: mov    r14,rax
    0x24a7fc4: mov    rdi,rbx
    0x24a7fc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a7fcc: mov    rdi,r14
    0x24a7fcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a7f90";
}
// XP2 pending 0x24a80b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::~EffectFactory() {
    /* XP2 assembly
    0x24a80b0: push   rbx
    0x24a80b1: mov    rbx,rdi
    0x24a80b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a80b9: mov    rdi,rbx
    0x24a80bc: pop    rbx
    0x24a80bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a80b0";
}
// XP2 pending 0x24a80d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::GetTypeId() const {
    /* XP2 assembly
    0x24a80d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a80d3: ret
    */
    throw "TODO: reconstruct 0x24a80d0";
}
// XP2 pending 0x24a80e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::GetTypeName() const {
    /* XP2 assembly
    0x24a80e0: lea    rax,[rip+0x9f066b]        # 2e98752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3022>
    0x24a80e7: ret
    */
    throw "TODO: reconstruct 0x24a80e0";
}
// XP2 pending 0x24a80f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a80f0: ret
    */
    throw "TODO: reconstruct 0x24a80f0";
}
// XP2 pending 0x24a8100
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a8100: mov    al,0x1
    0x24a8102: ret
    */
    throw "TODO: reconstruct 0x24a8100";
}
// XP2 pending 0x24a8110
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a8110: push   r15
    0x24a8112: push   r14
    0x24a8114: push   rbx
    0x24a8115: sub    rsp,0x20
    0x24a8119: mov    r14,rdx
    0x24a811c: mov    rbx,rdi
    0x24a811f: lea    r15,[rsp+0x8]
    0x24a8124: mov    rdi,r15
    0x24a8127: call   1e3ed10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationFromPlot>::Allocator()@plt>
    0x24a812c: lea    rdi,[rsp+0x10]
    0x24a8131: mov    rsi,r15
    0x24a8134: call   1e2f590 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationFromPlot> std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationFromPlot>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationFromPlot>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationFromPlot> const&)@plt>
    0x24a8139: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a813e: test   rdi,rdi
    0x24a8141: je     24a8166
    0x24a8143: mov    rsi,r14
    0x24a8146: call   1f376e0 <GameEffects::Effects::AdjustPopulationFromPlot::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a814b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a8150: mov    QWORD PTR [rbx],rax
    0x24a8153: mov    rax,QWORD PTR [rsp+0x18]
    0x24a8158: mov    QWORD PTR [rbx+0x8],rax
    0x24a815c: xorps  xmm0,xmm0
    0x24a815f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a8164: jmp    24a816c
    0x24a8166: xorps  xmm0,xmm0
    0x24a8169: movups XMMWORD PTR [rbx],xmm0
    0x24a816c: lea    rdi,[rsp+0x10]
    0x24a8171: call   1f0f660 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationFromPlot>::~shared_ptr()@plt>
    0x24a8176: lea    rdi,[rsp+0x8]
    0x24a817b: call   1e97480 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationFromPlot>::~Allocator()@plt>
    0x24a8180: mov    rax,rbx
    0x24a8183: add    rsp,0x20
    0x24a8187: pop    rbx
    0x24a8188: pop    r14
    0x24a818a: pop    r15
    0x24a818c: ret
    0x24a818d: mov    rbx,rax
    0x24a8190: lea    rdi,[rsp+0x10]
    0x24a8195: call   1f0f660 <std::__1::shared_ptr<GameEffects::Effects::AdjustPopulationFromPlot>::~shared_ptr()@plt>
    0x24a819a: jmp    24a819f
    0x24a819c: mov    rbx,rax
    0x24a819f: lea    rdi,[rsp+0x8]
    0x24a81a4: call   1e97480 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPopulationFromPlot>::~Allocator()@plt>
    0x24a81a9: mov    rdi,rbx
    0x24a81ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a8110";
}
// XP2 pending 0x24a81c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationFromPlot>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a81c0: xor    eax,eax
    0x24a81c2: cmp    QWORD PTR [rsi],0x0
    0x24a81c6: sete   al
    0x24a81c9: lea    eax,[rax+rax*4]
    0x24a81cc: ret
    */
    throw "TODO: reconstruct 0x24a81c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>
// XP2 pending 0x26092d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::EffectFactory() {
    /* XP2 assembly
    0x26092d0: push   r14
    0x26092d2: push   rbx
    0x26092d3: push   rax
    0x26092d4: mov    rbx,rdi
    0x26092d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26092dc: mov    rax,QWORD PTR [rip+0x14ff175]        # 3b08458 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>+0x65aa0>
    0x26092e3: add    rax,0x10
    0x26092e7: mov    QWORD PTR [rbx],rax
    0x26092ea: lea    rdi,[rip+0x89a510]        # 2ea3801 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0d1>
    0x26092f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26092f6: mov    DWORD PTR [rbx+0x8],eax
    0x26092f9: add    rsp,0x8
    0x26092fd: pop    rbx
    0x26092fe: pop    r14
    0x2609300: ret
    0x2609301: mov    r14,rax
    0x2609304: mov    rdi,rbx
    0x2609307: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260930c: mov    rdi,r14
    0x260930f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26092d0";
}
// XP2 pending 0x26093f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::~EffectFactory() {
    /* XP2 assembly
    0x26093f0: push   rbx
    0x26093f1: mov    rbx,rdi
    0x26093f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26093f9: mov    rdi,rbx
    0x26093fc: pop    rbx
    0x26093fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26093f0";
}
// XP2 pending 0x2609410
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::GetTypeId() const {
    /* XP2 assembly
    0x2609410: mov    eax,DWORD PTR [rdi+0x8]
    0x2609413: ret
    */
    throw "TODO: reconstruct 0x2609410";
}
// XP2 pending 0x2609420
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::GetTypeName() const {
    /* XP2 assembly
    0x2609420: lea    rax,[rip+0x89a3da]        # 2ea3801 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0d1>
    0x2609427: ret
    */
    throw "TODO: reconstruct 0x2609420";
}
// XP2 pending 0x2609430
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2609430: ret
    */
    throw "TODO: reconstruct 0x2609430";
}
// XP2 pending 0x2609440
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2609440: mov    al,0x1
    0x2609442: ret
    */
    throw "TODO: reconstruct 0x2609440";
}
// XP2 pending 0x2609450
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2609450: push   r15
    0x2609452: push   r14
    0x2609454: push   rbx
    0x2609455: sub    rsp,0x20
    0x2609459: mov    r14,rdx
    0x260945c: mov    rbx,rdi
    0x260945f: lea    r15,[rsp+0x8]
    0x2609464: mov    rdi,r15
    0x2609467: call   1e9f5b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPreventStructuralDamage>::Allocator()@plt>
    0x260946c: lea    rdi,[rsp+0x10]
    0x2609471: mov    rsi,r15
    0x2609474: call   1ed36e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPreventStructuralDamage> std::__1::shared_ptr<GameEffects::Effects::AdjustPreventStructuralDamage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPreventStructuralDamage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPreventStructuralDamage> const&)@plt>
    0x2609479: mov    rdi,QWORD PTR [rsp+0x10]
    0x260947e: test   rdi,rdi
    0x2609481: je     26094a6
    0x2609483: mov    rsi,r14
    0x2609486: call   1e54ec0 <GameEffects::Effects::AdjustPreventStructuralDamage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260948b: mov    rax,QWORD PTR [rsp+0x10]
    0x2609490: mov    QWORD PTR [rbx],rax
    0x2609493: mov    rax,QWORD PTR [rsp+0x18]
    0x2609498: mov    QWORD PTR [rbx+0x8],rax
    0x260949c: xorps  xmm0,xmm0
    0x260949f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26094a4: jmp    26094ac
    0x26094a6: xorps  xmm0,xmm0
    0x26094a9: movups XMMWORD PTR [rbx],xmm0
    0x26094ac: lea    rdi,[rsp+0x10]
    0x26094b1: call   1e6fad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPreventStructuralDamage>::~shared_ptr()@plt>
    0x26094b6: lea    rdi,[rsp+0x8]
    0x26094bb: call   1f9e310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPreventStructuralDamage>::~Allocator()@plt>
    0x26094c0: mov    rax,rbx
    0x26094c3: add    rsp,0x20
    0x26094c7: pop    rbx
    0x26094c8: pop    r14
    0x26094ca: pop    r15
    0x26094cc: ret
    0x26094cd: mov    rbx,rax
    0x26094d0: lea    rdi,[rsp+0x10]
    0x26094d5: call   1e6fad0 <std::__1::shared_ptr<GameEffects::Effects::AdjustPreventStructuralDamage>::~shared_ptr()@plt>
    0x26094da: jmp    26094df
    0x26094dc: mov    rbx,rax
    0x26094df: lea    rdi,[rsp+0x8]
    0x26094e4: call   1f9e310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustPreventStructuralDamage>::~Allocator()@plt>
    0x26094e9: mov    rdi,rbx
    0x26094ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2609450";
}
// XP2 pending 0x2609500
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2609500: xor    eax,eax
    0x2609502: cmp    QWORD PTR [rsi],0x0
    0x2609506: sete   al
    0x2609509: lea    eax,[rax+rax*4]
    0x260950c: ret
    */
    throw "TODO: reconstruct 0x2609500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>
// XP2 pending 0x25912c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::EffectFactory() {
    /* XP2 assembly
    0x25912c0: push   r14
    0x25912c2: push   rbx
    0x25912c3: push   rax
    0x25912c4: mov    rbx,rdi
    0x25912c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25912cc: mov    rax,QWORD PTR [rip+0x159004d]        # 3b21320 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>+0x8bab8>
    0x25912d3: add    rax,0x10
    0x25912d7: mov    QWORD PTR [rbx],rax
    0x25912da: lea    rdi,[rip+0x881b6e]        # 2e12e4f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x139f>
    0x25912e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25912e6: mov    DWORD PTR [rbx+0x8],eax
    0x25912e9: add    rsp,0x8
    0x25912ed: pop    rbx
    0x25912ee: pop    r14
    0x25912f0: ret
    0x25912f1: mov    r14,rax
    0x25912f4: mov    rdi,rbx
    0x25912f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25912fc: mov    rdi,r14
    0x25912ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25912c0";
}
// XP2 pending 0x25913e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25913e0: push   rbx
    0x25913e1: mov    rbx,rdi
    0x25913e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25913e9: mov    rdi,rbx
    0x25913ec: pop    rbx
    0x25913ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25913e0";
}
// XP2 pending 0x2591400
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::GetTypeId() const {
    /* XP2 assembly
    0x2591400: mov    eax,DWORD PTR [rdi+0x8]
    0x2591403: ret
    */
    throw "TODO: reconstruct 0x2591400";
}
// XP2 pending 0x2591410
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::GetTypeName() const {
    /* XP2 assembly
    0x2591410: lea    rax,[rip+0x881a38]        # 2e12e4f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x139f>
    0x2591417: ret
    */
    throw "TODO: reconstruct 0x2591410";
}
// XP2 pending 0x2591420
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2591420: ret
    */
    throw "TODO: reconstruct 0x2591420";
}
// XP2 pending 0x2591430
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2591430: mov    al,0x1
    0x2591432: ret
    */
    throw "TODO: reconstruct 0x2591430";
}
// XP2 pending 0x2591440
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2591440: push   r15
    0x2591442: push   r14
    0x2591444: push   rbx
    0x2591445: sub    rsp,0x20
    0x2591449: mov    r14,rdx
    0x259144c: mov    rbx,rdi
    0x259144f: lea    r15,[rsp+0x8]
    0x2591454: mov    rdi,r15
    0x2591457: call   1e39b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustProjectProduction>::Allocator()@plt>
    0x259145c: lea    rdi,[rsp+0x10]
    0x2591461: mov    rsi,r15
    0x2591464: call   1e843e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustProjectProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustProjectProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustProjectProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustProjectProduction> const&)@plt>
    0x2591469: mov    rdi,QWORD PTR [rsp+0x10]
    0x259146e: test   rdi,rdi
    0x2591471: je     2591496
    0x2591473: mov    rsi,r14
    0x2591476: call   1e73350 <GameEffects::Effects::AdjustProjectProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259147b: mov    rax,QWORD PTR [rsp+0x10]
    0x2591480: mov    QWORD PTR [rbx],rax
    0x2591483: mov    rax,QWORD PTR [rsp+0x18]
    0x2591488: mov    QWORD PTR [rbx+0x8],rax
    0x259148c: xorps  xmm0,xmm0
    0x259148f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2591494: jmp    259149c
    0x2591496: xorps  xmm0,xmm0
    0x2591499: movups XMMWORD PTR [rbx],xmm0
    0x259149c: lea    rdi,[rsp+0x10]
    0x25914a1: call   1ee8940 <std::__1::shared_ptr<GameEffects::Effects::AdjustProjectProduction>::~shared_ptr()@plt>
    0x25914a6: lea    rdi,[rsp+0x8]
    0x25914ab: call   1f6a4c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustProjectProduction>::~Allocator()@plt>
    0x25914b0: mov    rax,rbx
    0x25914b3: add    rsp,0x20
    0x25914b7: pop    rbx
    0x25914b8: pop    r14
    0x25914ba: pop    r15
    0x25914bc: ret
    0x25914bd: mov    rbx,rax
    0x25914c0: lea    rdi,[rsp+0x10]
    0x25914c5: call   1ee8940 <std::__1::shared_ptr<GameEffects::Effects::AdjustProjectProduction>::~shared_ptr()@plt>
    0x25914ca: jmp    25914cf
    0x25914cc: mov    rbx,rax
    0x25914cf: lea    rdi,[rsp+0x8]
    0x25914d4: call   1f6a4c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustProjectProduction>::~Allocator()@plt>
    0x25914d9: mov    rdi,rbx
    0x25914dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2591440";
}
// XP2 pending 0x25914f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustProjectProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25914f0: xor    eax,eax
    0x25914f2: cmp    QWORD PTR [rsi],0x0
    0x25914f6: sete   al
    0x25914f9: lea    eax,[rax+rax*4]
    0x25914fc: ret
    */
    throw "TODO: reconstruct 0x25914f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>
// XP2 pending 0x2609830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::EffectFactory() {
    /* XP2 assembly
    0x2609830: push   r14
    0x2609832: push   rbx
    0x2609833: push   rax
    0x2609834: mov    rbx,rdi
    0x2609837: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260983c: mov    rax,QWORD PTR [rip+0x1505945]        # 3b0f188 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>+0x6c710>
    0x2609843: add    rax,0x10
    0x2609847: mov    QWORD PTR [rbx],rax
    0x260984a: lea    rdi,[rip+0x899fe0]        # 2ea3831 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe101>
    0x2609851: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2609856: mov    DWORD PTR [rbx+0x8],eax
    0x2609859: add    rsp,0x8
    0x260985d: pop    rbx
    0x260985e: pop    r14
    0x2609860: ret
    0x2609861: mov    r14,rax
    0x2609864: mov    rdi,rbx
    0x2609867: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260986c: mov    rdi,r14
    0x260986f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2609830";
}
// XP2 pending 0x2609950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::~EffectFactory() {
    /* XP2 assembly
    0x2609950: push   rbx
    0x2609951: mov    rbx,rdi
    0x2609954: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2609959: mov    rdi,rbx
    0x260995c: pop    rbx
    0x260995d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2609950";
}
// XP2 pending 0x2609970
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::GetTypeId() const {
    /* XP2 assembly
    0x2609970: mov    eax,DWORD PTR [rdi+0x8]
    0x2609973: ret
    */
    throw "TODO: reconstruct 0x2609970";
}
// XP2 pending 0x2609980
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::GetTypeName() const {
    /* XP2 assembly
    0x2609980: lea    rax,[rip+0x899eaa]        # 2ea3831 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe101>
    0x2609987: ret
    */
    throw "TODO: reconstruct 0x2609980";
}
// XP2 pending 0x2609990
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2609990: ret
    */
    throw "TODO: reconstruct 0x2609990";
}
// XP2 pending 0x26099a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26099a0: mov    al,0x1
    0x26099a2: ret
    */
    throw "TODO: reconstruct 0x26099a0";
}
// XP2 pending 0x26099b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26099b0: push   r15
    0x26099b2: push   r14
    0x26099b4: push   rbx
    0x26099b5: sub    rsp,0x20
    0x26099b9: mov    r14,rdx
    0x26099bc: mov    rbx,rdi
    0x26099bf: lea    r15,[rsp+0x8]
    0x26099c4: mov    rdi,r15
    0x26099c7: call   1e1f2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::Allocator()@plt>
    0x26099cc: lea    rdi,[rsp+0x10]
    0x26099d1: mov    rsi,r15
    0x26099d4: call   1e06b20 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer> const&)@plt>
    0x26099d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26099de: test   rdi,rdi
    0x26099e1: je     2609a06
    0x26099e3: mov    rsi,r14
    0x26099e6: call   1f04ef0 <GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26099eb: mov    rax,QWORD PTR [rsp+0x10]
    0x26099f0: mov    QWORD PTR [rbx],rax
    0x26099f3: mov    rax,QWORD PTR [rsp+0x18]
    0x26099f8: mov    QWORD PTR [rbx+0x8],rax
    0x26099fc: xorps  xmm0,xmm0
    0x26099ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2609a04: jmp    2609a0c
    0x2609a06: xorps  xmm0,xmm0
    0x2609a09: movups XMMWORD PTR [rbx],xmm0
    0x2609a0c: lea    rdi,[rsp+0x10]
    0x2609a11: call   1eb4590 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::~shared_ptr()@plt>
    0x2609a16: lea    rdi,[rsp+0x8]
    0x2609a1b: call   1ed78c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::~Allocator()@plt>
    0x2609a20: mov    rax,rbx
    0x2609a23: add    rsp,0x20
    0x2609a27: pop    rbx
    0x2609a28: pop    r14
    0x2609a2a: pop    r15
    0x2609a2c: ret
    0x2609a2d: mov    rbx,rax
    0x2609a30: lea    rdi,[rsp+0x10]
    0x2609a35: call   1eb4590 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::~shared_ptr()@plt>
    0x2609a3a: jmp    2609a3f
    0x2609a3c: mov    rbx,rax
    0x2609a3f: lea    rdi,[rsp+0x8]
    0x2609a44: call   1ed78c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::~Allocator()@plt>
    0x2609a49: mov    rdi,rbx
    0x2609a4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26099b0";
}
// XP2 pending 0x2609a60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2609a60: xor    eax,eax
    0x2609a62: cmp    QWORD PTR [rsi],0x0
    0x2609a66: sete   al
    0x2609a69: lea    eax,[rax+rax*4]
    0x2609a6c: ret
    */
    throw "TODO: reconstruct 0x2609a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>
// XP2 pending 0x2609d90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::EffectFactory() {
    /* XP2 assembly
    0x2609d90: push   r14
    0x2609d92: push   rbx
    0x2609d93: push   rax
    0x2609d94: mov    rbx,rdi
    0x2609d97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2609d9c: mov    rax,QWORD PTR [rip+0x14fea8d]        # 3b08830 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>+0x65cf8>
    0x2609da3: add    rax,0x10
    0x2609da7: mov    QWORD PTR [rbx],rax
    0x2609daa: lea    rdi,[rip+0x899abb]        # 2ea386c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe13c>
    0x2609db1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2609db6: mov    DWORD PTR [rbx+0x8],eax
    0x2609db9: add    rsp,0x8
    0x2609dbd: pop    rbx
    0x2609dbe: pop    r14
    0x2609dc0: ret
    0x2609dc1: mov    r14,rax
    0x2609dc4: mov    rdi,rbx
    0x2609dc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2609dcc: mov    rdi,r14
    0x2609dcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2609d90";
}
// XP2 pending 0x2609eb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::~EffectFactory() {
    /* XP2 assembly
    0x2609eb0: push   rbx
    0x2609eb1: mov    rbx,rdi
    0x2609eb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2609eb9: mov    rdi,rbx
    0x2609ebc: pop    rbx
    0x2609ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2609eb0";
}
// XP2 pending 0x2609ed0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::GetTypeId() const {
    /* XP2 assembly
    0x2609ed0: mov    eax,DWORD PTR [rdi+0x8]
    0x2609ed3: ret
    */
    throw "TODO: reconstruct 0x2609ed0";
}
// XP2 pending 0x2609ee0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::GetTypeName() const {
    /* XP2 assembly
    0x2609ee0: lea    rax,[rip+0x899985]        # 2ea386c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe13c>
    0x2609ee7: ret
    */
    throw "TODO: reconstruct 0x2609ee0";
}
// XP2 pending 0x2609ef0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2609ef0: ret
    */
    throw "TODO: reconstruct 0x2609ef0";
}
// XP2 pending 0x2609f00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2609f00: mov    al,0x1
    0x2609f02: ret
    */
    throw "TODO: reconstruct 0x2609f00";
}
// XP2 pending 0x2609f10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2609f10: push   r15
    0x2609f12: push   r14
    0x2609f14: push   rbx
    0x2609f15: sub    rsp,0x20
    0x2609f19: mov    r14,rdx
    0x2609f1c: mov    rbx,rdi
    0x2609f1f: lea    r15,[rsp+0x8]
    0x2609f24: mov    rdi,r15
    0x2609f27: call   1e3e9a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::Allocator()@plt>
    0x2609f2c: lea    rdi,[rsp+0x10]
    0x2609f31: mov    rsi,r15
    0x2609f34: call   1ede3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventNoUnitDamage> std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventNoUnitDamage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventNoUnitDamage> const&)@plt>
    0x2609f39: mov    rdi,QWORD PTR [rsp+0x10]
    0x2609f3e: test   rdi,rdi
    0x2609f41: je     2609f66
    0x2609f43: mov    rsi,r14
    0x2609f46: call   1e585c0 <GameEffects::Effects::AdjustRandomEventNoUnitDamage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2609f4b: mov    rax,QWORD PTR [rsp+0x10]
    0x2609f50: mov    QWORD PTR [rbx],rax
    0x2609f53: mov    rax,QWORD PTR [rsp+0x18]
    0x2609f58: mov    QWORD PTR [rbx+0x8],rax
    0x2609f5c: xorps  xmm0,xmm0
    0x2609f5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2609f64: jmp    2609f6c
    0x2609f66: xorps  xmm0,xmm0
    0x2609f69: movups XMMWORD PTR [rbx],xmm0
    0x2609f6c: lea    rdi,[rsp+0x10]
    0x2609f71: call   1f76440 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::~shared_ptr()@plt>
    0x2609f76: lea    rdi,[rsp+0x8]
    0x2609f7b: call   1e70200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::~Allocator()@plt>
    0x2609f80: mov    rax,rbx
    0x2609f83: add    rsp,0x20
    0x2609f87: pop    rbx
    0x2609f88: pop    r14
    0x2609f8a: pop    r15
    0x2609f8c: ret
    0x2609f8d: mov    rbx,rax
    0x2609f90: lea    rdi,[rsp+0x10]
    0x2609f95: call   1f76440 <std::__1::shared_ptr<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::~shared_ptr()@plt>
    0x2609f9a: jmp    2609f9f
    0x2609f9c: mov    rbx,rax
    0x2609f9f: lea    rdi,[rsp+0x8]
    0x2609fa4: call   1e70200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::~Allocator()@plt>
    0x2609fa9: mov    rdi,rbx
    0x2609fac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2609f10";
}
// XP2 pending 0x2609fc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventNoUnitDamage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2609fc0: xor    eax,eax
    0x2609fc2: cmp    QWORD PTR [rsi],0x0
    0x2609fc6: sete   al
    0x2609fc9: lea    eax,[rax+rax*4]
    0x2609fcc: ret
    */
    throw "TODO: reconstruct 0x2609fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>
// XP2 pending 0x260a2f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::EffectFactory() {
    /* XP2 assembly
    0x260a2f0: push   r14
    0x260a2f2: push   rbx
    0x260a2f3: push   rax
    0x260a2f4: mov    rbx,rdi
    0x260a2f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260a2fc: mov    rax,QWORD PTR [rip+0x150e5b5]        # 3b188b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>+0x75cc0>
    0x260a303: add    rax,0x10
    0x260a307: mov    QWORD PTR [rbx],rax
    0x260a30a: lea    rdi,[rip+0x89958e]        # 2ea389f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe16f>
    0x260a311: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260a316: mov    DWORD PTR [rbx+0x8],eax
    0x260a319: add    rsp,0x8
    0x260a31d: pop    rbx
    0x260a31e: pop    r14
    0x260a320: ret
    0x260a321: mov    r14,rax
    0x260a324: mov    rdi,rbx
    0x260a327: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260a32c: mov    rdi,r14
    0x260a32f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260a2f0";
}
// XP2 pending 0x260a410
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::~EffectFactory() {
    /* XP2 assembly
    0x260a410: push   rbx
    0x260a411: mov    rbx,rdi
    0x260a414: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260a419: mov    rdi,rbx
    0x260a41c: pop    rbx
    0x260a41d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260a410";
}
// XP2 pending 0x260a430
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::GetTypeId() const {
    /* XP2 assembly
    0x260a430: mov    eax,DWORD PTR [rdi+0x8]
    0x260a433: ret
    */
    throw "TODO: reconstruct 0x260a430";
}
// XP2 pending 0x260a440
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::GetTypeName() const {
    /* XP2 assembly
    0x260a440: lea    rax,[rip+0x899458]        # 2ea389f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe16f>
    0x260a447: ret
    */
    throw "TODO: reconstruct 0x260a440";
}
// XP2 pending 0x260a450
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260a450: ret
    */
    throw "TODO: reconstruct 0x260a450";
}
// XP2 pending 0x260a460
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260a460: mov    al,0x1
    0x260a462: ret
    */
    throw "TODO: reconstruct 0x260a460";
}
// XP2 pending 0x260a470
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260a470: push   r15
    0x260a472: push   r14
    0x260a474: push   rbx
    0x260a475: sub    rsp,0x20
    0x260a479: mov    r14,rdx
    0x260a47c: mov    rbx,rdi
    0x260a47f: lea    r15,[rsp+0x8]
    0x260a484: mov    rdi,r15
    0x260a487: call   1f3a6a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::Allocator()@plt>
    0x260a48c: lea    rdi,[rsp+0x10]
    0x260a491: mov    rsi,r15
    0x260a494: call   1effbd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers> const&)@plt>
    0x260a499: mov    rdi,QWORD PTR [rsp+0x10]
    0x260a49e: test   rdi,rdi
    0x260a4a1: je     260a4c6
    0x260a4a3: mov    rsi,r14
    0x260a4a6: call   1e453e0 <GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260a4ab: mov    rax,QWORD PTR [rsp+0x10]
    0x260a4b0: mov    QWORD PTR [rbx],rax
    0x260a4b3: mov    rax,QWORD PTR [rsp+0x18]
    0x260a4b8: mov    QWORD PTR [rbx+0x8],rax
    0x260a4bc: xorps  xmm0,xmm0
    0x260a4bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260a4c4: jmp    260a4cc
    0x260a4c6: xorps  xmm0,xmm0
    0x260a4c9: movups XMMWORD PTR [rbx],xmm0
    0x260a4cc: lea    rdi,[rsp+0x10]
    0x260a4d1: call   1e11860 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::~shared_ptr()@plt>
    0x260a4d6: lea    rdi,[rsp+0x8]
    0x260a4db: call   1ed2240 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::~Allocator()@plt>
    0x260a4e0: mov    rax,rbx
    0x260a4e3: add    rsp,0x20
    0x260a4e7: pop    rbx
    0x260a4e8: pop    r14
    0x260a4ea: pop    r15
    0x260a4ec: ret
    0x260a4ed: mov    rbx,rax
    0x260a4f0: lea    rdi,[rsp+0x10]
    0x260a4f5: call   1e11860 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::~shared_ptr()@plt>
    0x260a4fa: jmp    260a4ff
    0x260a4fc: mov    rbx,rax
    0x260a4ff: lea    rdi,[rsp+0x8]
    0x260a504: call   1ed2240 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::~Allocator()@plt>
    0x260a509: mov    rdi,rbx
    0x260a50c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260a470";
}
// XP2 pending 0x260a520
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260a520: xor    eax,eax
    0x260a522: cmp    QWORD PTR [rsi],0x0
    0x260a526: sete   al
    0x260a529: lea    eax,[rax+rax*4]
    0x260a52c: ret
    */
    throw "TODO: reconstruct 0x260a520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>
// XP2 pending 0x24a84f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::EffectFactory() {
    /* XP2 assembly
    0x24a84f0: push   r14
    0x24a84f2: push   rbx
    0x24a84f3: push   rax
    0x24a84f4: mov    rbx,rdi
    0x24a84f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a84fc: mov    rax,QWORD PTR [rip+0x1673a95]        # 3b1bf98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>+0x9fd70>
    0x24a8503: add    rax,0x10
    0x24a8507: mov    QWORD PTR [rbx],rax
    0x24a850a: lea    rdi,[rip+0x9f0264]        # 2e98775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3045>
    0x24a8511: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a8516: mov    DWORD PTR [rbx+0x8],eax
    0x24a8519: add    rsp,0x8
    0x24a851d: pop    rbx
    0x24a851e: pop    r14
    0x24a8520: ret
    0x24a8521: mov    r14,rax
    0x24a8524: mov    rdi,rbx
    0x24a8527: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a852c: mov    rdi,r14
    0x24a852f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a84f0";
}
// XP2 pending 0x24a8610
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::~EffectFactory() {
    /* XP2 assembly
    0x24a8610: push   rbx
    0x24a8611: mov    rbx,rdi
    0x24a8614: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a8619: mov    rdi,rbx
    0x24a861c: pop    rbx
    0x24a861d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a8610";
}
// XP2 pending 0x24a8630
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::GetTypeId() const {
    /* XP2 assembly
    0x24a8630: mov    eax,DWORD PTR [rdi+0x8]
    0x24a8633: ret
    */
    throw "TODO: reconstruct 0x24a8630";
}
// XP2 pending 0x24a8640
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::GetTypeName() const {
    /* XP2 assembly
    0x24a8640: lea    rax,[rip+0x9f012e]        # 2e98775 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3045>
    0x24a8647: ret
    */
    throw "TODO: reconstruct 0x24a8640";
}
// XP2 pending 0x24a8650
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a8650: ret
    */
    throw "TODO: reconstruct 0x24a8650";
}
// XP2 pending 0x24a8660
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a8660: mov    al,0x1
    0x24a8662: ret
    */
    throw "TODO: reconstruct 0x24a8660";
}
// XP2 pending 0x24a8670
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a8670: push   r15
    0x24a8672: push   r14
    0x24a8674: push   rbx
    0x24a8675: sub    rsp,0x20
    0x24a8679: mov    r14,rdx
    0x24a867c: mov    rbx,rdi
    0x24a867f: lea    r15,[rsp+0x8]
    0x24a8684: mov    rdi,r15
    0x24a8687: call   1e6a570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoy>::Allocator()@plt>
    0x24a868c: lea    rdi,[rsp+0x10]
    0x24a8691: mov    rsi,r15
    0x24a8694: call   1f18600 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoy> std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoy>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoy>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoy> const&)@plt>
    0x24a8699: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a869e: test   rdi,rdi
    0x24a86a1: je     24a86c6
    0x24a86a3: mov    rsi,r14
    0x24a86a6: call   1ead5c0 <GameEffects::Effects::AdjustReligionAwardsEnvoy::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a86ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24a86b0: mov    QWORD PTR [rbx],rax
    0x24a86b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a86b8: mov    QWORD PTR [rbx+0x8],rax
    0x24a86bc: xorps  xmm0,xmm0
    0x24a86bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a86c4: jmp    24a86cc
    0x24a86c6: xorps  xmm0,xmm0
    0x24a86c9: movups XMMWORD PTR [rbx],xmm0
    0x24a86cc: lea    rdi,[rsp+0x10]
    0x24a86d1: call   1fa2b30 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoy>::~shared_ptr()@plt>
    0x24a86d6: lea    rdi,[rsp+0x8]
    0x24a86db: call   1e551f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoy>::~Allocator()@plt>
    0x24a86e0: mov    rax,rbx
    0x24a86e3: add    rsp,0x20
    0x24a86e7: pop    rbx
    0x24a86e8: pop    r14
    0x24a86ea: pop    r15
    0x24a86ec: ret
    0x24a86ed: mov    rbx,rax
    0x24a86f0: lea    rdi,[rsp+0x10]
    0x24a86f5: call   1fa2b30 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoy>::~shared_ptr()@plt>
    0x24a86fa: jmp    24a86ff
    0x24a86fc: mov    rbx,rax
    0x24a86ff: lea    rdi,[rsp+0x8]
    0x24a8704: call   1e551f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoy>::~Allocator()@plt>
    0x24a8709: mov    rdi,rbx
    0x24a870c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a8670";
}
// XP2 pending 0x24a8720
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a8720: xor    eax,eax
    0x24a8722: cmp    QWORD PTR [rsi],0x0
    0x24a8726: sete   al
    0x24a8729: lea    eax,[rax+rax*4]
    0x24a872c: ret
    */
    throw "TODO: reconstruct 0x24a8720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>
// XP2 pending 0x2591820
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::EffectFactory() {
    /* XP2 assembly
    0x2591820: push   r14
    0x2591822: push   rbx
    0x2591823: push   rax
    0x2591824: mov    rbx,rdi
    0x2591827: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259182c: mov    rax,QWORD PTR [rip+0x158748d]        # 3b18cc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>+0x83398>
    0x2591833: add    rax,0x10
    0x2591837: mov    QWORD PTR [rbx],rax
    0x259183a: lea    rdi,[rip+0x90d4ec]        # 2e9ed2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95fd>
    0x2591841: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2591846: mov    DWORD PTR [rbx+0x8],eax
    0x2591849: add    rsp,0x8
    0x259184d: pop    rbx
    0x259184e: pop    r14
    0x2591850: ret
    0x2591851: mov    r14,rax
    0x2591854: mov    rdi,rbx
    0x2591857: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259185c: mov    rdi,r14
    0x259185f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2591820";
}
// XP2 pending 0x2591940
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::~EffectFactory() {
    /* XP2 assembly
    0x2591940: push   rbx
    0x2591941: mov    rbx,rdi
    0x2591944: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2591949: mov    rdi,rbx
    0x259194c: pop    rbx
    0x259194d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2591940";
}
// XP2 pending 0x2591960
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::GetTypeId() const {
    /* XP2 assembly
    0x2591960: mov    eax,DWORD PTR [rdi+0x8]
    0x2591963: ret
    */
    throw "TODO: reconstruct 0x2591960";
}
// XP2 pending 0x2591970
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::GetTypeName() const {
    /* XP2 assembly
    0x2591970: lea    rax,[rip+0x90d3b6]        # 2e9ed2d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95fd>
    0x2591977: ret
    */
    throw "TODO: reconstruct 0x2591970";
}
// XP2 pending 0x2591980
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2591980: ret
    */
    throw "TODO: reconstruct 0x2591980";
}
// XP2 pending 0x2591990
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2591990: mov    al,0x1
    0x2591992: ret
    */
    throw "TODO: reconstruct 0x2591990";
}
// XP2 pending 0x25919a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25919a0: push   r15
    0x25919a2: push   r14
    0x25919a4: push   rbx
    0x25919a5: sub    rsp,0x20
    0x25919a9: mov    r14,rdx
    0x25919ac: mov    rbx,rdi
    0x25919af: lea    r15,[rsp+0x8]
    0x25919b4: mov    rdi,r15
    0x25919b7: call   1f846c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::Allocator()@plt>
    0x25919bc: lea    rdi,[rsp+0x10]
    0x25919c1: mov    rsi,r15
    0x25919c4: call   1ea1a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure> const&)@plt>
    0x25919c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25919ce: test   rdi,rdi
    0x25919d1: je     25919f6
    0x25919d3: mov    rsi,r14
    0x25919d6: call   1ef73b0 <GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25919db: mov    rax,QWORD PTR [rsp+0x10]
    0x25919e0: mov    QWORD PTR [rbx],rax
    0x25919e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25919e8: mov    QWORD PTR [rbx+0x8],rax
    0x25919ec: xorps  xmm0,xmm0
    0x25919ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25919f4: jmp    25919fc
    0x25919f6: xorps  xmm0,xmm0
    0x25919f9: movups XMMWORD PTR [rbx],xmm0
    0x25919fc: lea    rdi,[rsp+0x10]
    0x2591a01: call   1e4e8f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::~shared_ptr()@plt>
    0x2591a06: lea    rdi,[rsp+0x8]
    0x2591a0b: call   1ef37a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::~Allocator()@plt>
    0x2591a10: mov    rax,rbx
    0x2591a13: add    rsp,0x20
    0x2591a17: pop    rbx
    0x2591a18: pop    r14
    0x2591a1a: pop    r15
    0x2591a1c: ret
    0x2591a1d: mov    rbx,rax
    0x2591a20: lea    rdi,[rsp+0x10]
    0x2591a25: call   1e4e8f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::~shared_ptr()@plt>
    0x2591a2a: jmp    2591a2f
    0x2591a2c: mov    rbx,rax
    0x2591a2f: lea    rdi,[rsp+0x8]
    0x2591a34: call   1ef37a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::~Allocator()@plt>
    0x2591a39: mov    rdi,rbx
    0x2591a3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25919a0";
}
// XP2 pending 0x2591a50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2591a50: xor    eax,eax
    0x2591a52: cmp    QWORD PTR [rsi],0x0
    0x2591a56: sete   al
    0x2591a59: lea    eax,[rax+rax*4]
    0x2591a5c: ret
    */
    throw "TODO: reconstruct 0x2591a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>
// XP2 pending 0x24a8a50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::EffectFactory() {
    /* XP2 assembly
    0x24a8a50: push   r14
    0x24a8a52: push   rbx
    0x24a8a53: push   rax
    0x24a8a54: mov    rbx,rdi
    0x24a8a57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a8a5c: mov    rax,QWORD PTR [rip+0x1672825]        # 3b1b288 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>+0x9efa0>
    0x24a8a63: add    rax,0x10
    0x24a8a67: mov    QWORD PTR [rbx],rax
    0x24a8a6a: lea    rdi,[rip+0x9efd28]        # 2e98799 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3069>
    0x24a8a71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a8a76: mov    DWORD PTR [rbx+0x8],eax
    0x24a8a79: add    rsp,0x8
    0x24a8a7d: pop    rbx
    0x24a8a7e: pop    r14
    0x24a8a80: ret
    0x24a8a81: mov    r14,rax
    0x24a8a84: mov    rdi,rbx
    0x24a8a87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a8a8c: mov    rdi,r14
    0x24a8a8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a8a50";
}
// XP2 pending 0x24a8b70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::~EffectFactory() {
    /* XP2 assembly
    0x24a8b70: push   rbx
    0x24a8b71: mov    rbx,rdi
    0x24a8b74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a8b79: mov    rdi,rbx
    0x24a8b7c: pop    rbx
    0x24a8b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a8b70";
}
// XP2 pending 0x24a8b90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::GetTypeId() const {
    /* XP2 assembly
    0x24a8b90: mov    eax,DWORD PTR [rdi+0x8]
    0x24a8b93: ret
    */
    throw "TODO: reconstruct 0x24a8b90";
}
// XP2 pending 0x24a8ba0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::GetTypeName() const {
    /* XP2 assembly
    0x24a8ba0: lea    rax,[rip+0x9efbf2]        # 2e98799 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3069>
    0x24a8ba7: ret
    */
    throw "TODO: reconstruct 0x24a8ba0";
}
// XP2 pending 0x24a8bb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a8bb0: ret
    */
    throw "TODO: reconstruct 0x24a8bb0";
}
// XP2 pending 0x24a8bc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a8bc0: mov    al,0x1
    0x24a8bc2: ret
    */
    throw "TODO: reconstruct 0x24a8bc0";
}
// XP2 pending 0x24a8bd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a8bd0: push   r15
    0x24a8bd2: push   r14
    0x24a8bd4: push   rbx
    0x24a8bd5: sub    rsp,0x20
    0x24a8bd9: mov    r14,rdx
    0x24a8bdc: mov    rbx,rdi
    0x24a8bdf: lea    r15,[rsp+0x8]
    0x24a8be4: mov    rdi,r15
    0x24a8be7: call   1e92430 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionBuildingDiscount>::Allocator()@plt>
    0x24a8bec: lea    rdi,[rsp+0x10]
    0x24a8bf1: mov    rsi,r15
    0x24a8bf4: call   1f86320 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionBuildingDiscount> std::__1::shared_ptr<GameEffects::Effects::AdjustReligionBuildingDiscount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionBuildingDiscount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionBuildingDiscount> const&)@plt>
    0x24a8bf9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a8bfe: test   rdi,rdi
    0x24a8c01: je     24a8c26
    0x24a8c03: mov    rsi,r14
    0x24a8c06: call   1e89a00 <GameEffects::Effects::AdjustReligionBuildingDiscount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a8c0b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a8c10: mov    QWORD PTR [rbx],rax
    0x24a8c13: mov    rax,QWORD PTR [rsp+0x18]
    0x24a8c18: mov    QWORD PTR [rbx+0x8],rax
    0x24a8c1c: xorps  xmm0,xmm0
    0x24a8c1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a8c24: jmp    24a8c2c
    0x24a8c26: xorps  xmm0,xmm0
    0x24a8c29: movups XMMWORD PTR [rbx],xmm0
    0x24a8c2c: lea    rdi,[rsp+0x10]
    0x24a8c31: call   1e8d1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionBuildingDiscount>::~shared_ptr()@plt>
    0x24a8c36: lea    rdi,[rsp+0x8]
    0x24a8c3b: call   1f1b7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionBuildingDiscount>::~Allocator()@plt>
    0x24a8c40: mov    rax,rbx
    0x24a8c43: add    rsp,0x20
    0x24a8c47: pop    rbx
    0x24a8c48: pop    r14
    0x24a8c4a: pop    r15
    0x24a8c4c: ret
    0x24a8c4d: mov    rbx,rax
    0x24a8c50: lea    rdi,[rsp+0x10]
    0x24a8c55: call   1e8d1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionBuildingDiscount>::~shared_ptr()@plt>
    0x24a8c5a: jmp    24a8c5f
    0x24a8c5c: mov    rbx,rax
    0x24a8c5f: lea    rdi,[rsp+0x8]
    0x24a8c64: call   1f1b7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionBuildingDiscount>::~Allocator()@plt>
    0x24a8c69: mov    rdi,rbx
    0x24a8c6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a8bd0";
}
// XP2 pending 0x24a8c80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionBuildingDiscount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a8c80: xor    eax,eax
    0x24a8c82: cmp    QWORD PTR [rsi],0x0
    0x24a8c86: sete   al
    0x24a8c89: lea    eax,[rax+rax*4]
    0x24a8c8c: ret
    */
    throw "TODO: reconstruct 0x24a8c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>
// XP2 pending 0x24a8fb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::EffectFactory() {
    /* XP2 assembly
    0x24a8fb0: push   r14
    0x24a8fb2: push   rbx
    0x24a8fb3: push   rax
    0x24a8fb4: mov    rbx,rdi
    0x24a8fb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a8fbc: mov    rax,QWORD PTR [rip+0x1674795]        # 3b1d758 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>+0xa13b0>
    0x24a8fc3: add    rax,0x10
    0x24a8fc7: mov    QWORD PTR [rbx],rax
    0x24a8fca: lea    rdi,[rip+0x9ef7f1]        # 2e987c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3092>
    0x24a8fd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a8fd6: mov    DWORD PTR [rbx+0x8],eax
    0x24a8fd9: add    rsp,0x8
    0x24a8fdd: pop    rbx
    0x24a8fde: pop    r14
    0x24a8fe0: ret
    0x24a8fe1: mov    r14,rax
    0x24a8fe4: mov    rdi,rbx
    0x24a8fe7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a8fec: mov    rdi,r14
    0x24a8fef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a8fb0";
}
// XP2 pending 0x24a90d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::~EffectFactory() {
    /* XP2 assembly
    0x24a90d0: push   rbx
    0x24a90d1: mov    rbx,rdi
    0x24a90d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a90d9: mov    rdi,rbx
    0x24a90dc: pop    rbx
    0x24a90dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a90d0";
}
// XP2 pending 0x24a90f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::GetTypeId() const {
    /* XP2 assembly
    0x24a90f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a90f3: ret
    */
    throw "TODO: reconstruct 0x24a90f0";
}
// XP2 pending 0x24a9100
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::GetTypeName() const {
    /* XP2 assembly
    0x24a9100: lea    rax,[rip+0x9ef6bb]        # 2e987c2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3092>
    0x24a9107: ret
    */
    throw "TODO: reconstruct 0x24a9100";
}
// XP2 pending 0x24a9110
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a9110: ret
    */
    throw "TODO: reconstruct 0x24a9110";
}
// XP2 pending 0x24a9120
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a9120: mov    al,0x1
    0x24a9122: ret
    */
    throw "TODO: reconstruct 0x24a9120";
}
// XP2 pending 0x24a9130
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a9130: push   r15
    0x24a9132: push   r14
    0x24a9134: push   rbx
    0x24a9135: sub    rsp,0x20
    0x24a9139: mov    r14,rdx
    0x24a913c: mov    rbx,rdi
    0x24a913f: lea    r15,[rsp+0x8]
    0x24a9144: mov    rdi,r15
    0x24a9147: call   1e7f130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionEnableAutoSpread>::Allocator()@plt>
    0x24a914c: lea    rdi,[rsp+0x10]
    0x24a9151: mov    rsi,r15
    0x24a9154: call   1f8a8e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionEnableAutoSpread> std::__1::shared_ptr<GameEffects::Effects::AdjustReligionEnableAutoSpread>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionEnableAutoSpread>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionEnableAutoSpread> const&)@plt>
    0x24a9159: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a915e: test   rdi,rdi
    0x24a9161: je     24a9186
    0x24a9163: mov    rsi,r14
    0x24a9166: call   1f796d0 <GameEffects::Effects::AdjustReligionEnableAutoSpread::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a916b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a9170: mov    QWORD PTR [rbx],rax
    0x24a9173: mov    rax,QWORD PTR [rsp+0x18]
    0x24a9178: mov    QWORD PTR [rbx+0x8],rax
    0x24a917c: xorps  xmm0,xmm0
    0x24a917f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a9184: jmp    24a918c
    0x24a9186: xorps  xmm0,xmm0
    0x24a9189: movups XMMWORD PTR [rbx],xmm0
    0x24a918c: lea    rdi,[rsp+0x10]
    0x24a9191: call   1e20190 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionEnableAutoSpread>::~shared_ptr()@plt>
    0x24a9196: lea    rdi,[rsp+0x8]
    0x24a919b: call   1f8e1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionEnableAutoSpread>::~Allocator()@plt>
    0x24a91a0: mov    rax,rbx
    0x24a91a3: add    rsp,0x20
    0x24a91a7: pop    rbx
    0x24a91a8: pop    r14
    0x24a91aa: pop    r15
    0x24a91ac: ret
    0x24a91ad: mov    rbx,rax
    0x24a91b0: lea    rdi,[rsp+0x10]
    0x24a91b5: call   1e20190 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligionEnableAutoSpread>::~shared_ptr()@plt>
    0x24a91ba: jmp    24a91bf
    0x24a91bc: mov    rbx,rax
    0x24a91bf: lea    rdi,[rsp+0x8]
    0x24a91c4: call   1f8e1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligionEnableAutoSpread>::~Allocator()@plt>
    0x24a91c9: mov    rdi,rbx
    0x24a91cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9130";
}
// XP2 pending 0x24a91e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a91e0: xor    eax,eax
    0x24a91e2: cmp    QWORD PTR [rsi],0x0
    0x24a91e6: sete   al
    0x24a91e9: lea    eax,[rax+rax*4]
    0x24a91ec: ret
    */
    throw "TODO: reconstruct 0x24a91e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>
// XP2 pending 0x24a9510
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::EffectFactory() {
    /* XP2 assembly
    0x24a9510: push   r14
    0x24a9512: push   rbx
    0x24a9513: push   rax
    0x24a9514: mov    rbx,rdi
    0x24a9517: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a951c: mov    rax,QWORD PTR [rip+0x16630fd]        # 3b0c620 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>+0x901b8>
    0x24a9523: add    rax,0x10
    0x24a9527: mov    QWORD PTR [rbx],rax
    0x24a952a: lea    rdi,[rip+0x9ef2b4]        # 2e987e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30b5>
    0x24a9531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a9536: mov    DWORD PTR [rbx+0x8],eax
    0x24a9539: add    rsp,0x8
    0x24a953d: pop    rbx
    0x24a953e: pop    r14
    0x24a9540: ret
    0x24a9541: mov    r14,rax
    0x24a9544: mov    rdi,rbx
    0x24a9547: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a954c: mov    rdi,r14
    0x24a954f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9510";
}
// XP2 pending 0x24a9630
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::~EffectFactory() {
    /* XP2 assembly
    0x24a9630: push   rbx
    0x24a9631: mov    rbx,rdi
    0x24a9634: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a9639: mov    rdi,rbx
    0x24a963c: pop    rbx
    0x24a963d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a9630";
}
// XP2 pending 0x24a9650
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::GetTypeId() const {
    /* XP2 assembly
    0x24a9650: mov    eax,DWORD PTR [rdi+0x8]
    0x24a9653: ret
    */
    throw "TODO: reconstruct 0x24a9650";
}
// XP2 pending 0x24a9660
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::GetTypeName() const {
    /* XP2 assembly
    0x24a9660: lea    rax,[rip+0x9ef17e]        # 2e987e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30b5>
    0x24a9667: ret
    */
    throw "TODO: reconstruct 0x24a9660";
}
// XP2 pending 0x24a9670
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a9670: ret
    */
    throw "TODO: reconstruct 0x24a9670";
}
// XP2 pending 0x24a9680
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a9680: mov    al,0x1
    0x24a9682: ret
    */
    throw "TODO: reconstruct 0x24a9680";
}
// XP2 pending 0x24a9690
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a9690: push   r15
    0x24a9692: push   r14
    0x24a9694: push   rbx
    0x24a9695: sub    rsp,0x20
    0x24a9699: mov    r14,rdx
    0x24a969c: mov    rbx,rdi
    0x24a969f: lea    r15,[rsp+0x8]
    0x24a96a4: mov    rdi,r15
    0x24a96a7: call   1f15b00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousCombatLoss>::Allocator()@plt>
    0x24a96ac: lea    rdi,[rsp+0x10]
    0x24a96b1: mov    rsi,r15
    0x24a96b4: call   1f7c120 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousCombatLoss> std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousCombatLoss>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousCombatLoss>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousCombatLoss> const&)@plt>
    0x24a96b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a96be: test   rdi,rdi
    0x24a96c1: je     24a96e6
    0x24a96c3: mov    rsi,r14
    0x24a96c6: call   1f8a490 <GameEffects::Effects::AdjustReligiousCombatLoss::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a96cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24a96d0: mov    QWORD PTR [rbx],rax
    0x24a96d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24a96d8: mov    QWORD PTR [rbx+0x8],rax
    0x24a96dc: xorps  xmm0,xmm0
    0x24a96df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a96e4: jmp    24a96ec
    0x24a96e6: xorps  xmm0,xmm0
    0x24a96e9: movups XMMWORD PTR [rbx],xmm0
    0x24a96ec: lea    rdi,[rsp+0x10]
    0x24a96f1: call   1ef7050 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousCombatLoss>::~shared_ptr()@plt>
    0x24a96f6: lea    rdi,[rsp+0x8]
    0x24a96fb: call   1f1f550 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousCombatLoss>::~Allocator()@plt>
    0x24a9700: mov    rax,rbx
    0x24a9703: add    rsp,0x20
    0x24a9707: pop    rbx
    0x24a9708: pop    r14
    0x24a970a: pop    r15
    0x24a970c: ret
    0x24a970d: mov    rbx,rax
    0x24a9710: lea    rdi,[rsp+0x10]
    0x24a9715: call   1ef7050 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousCombatLoss>::~shared_ptr()@plt>
    0x24a971a: jmp    24a971f
    0x24a971c: mov    rbx,rax
    0x24a971f: lea    rdi,[rsp+0x8]
    0x24a9724: call   1f1f550 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousCombatLoss>::~Allocator()@plt>
    0x24a9729: mov    rdi,rbx
    0x24a972c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9690";
}
// XP2 pending 0x24a9740
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousCombatLoss>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a9740: xor    eax,eax
    0x24a9742: cmp    QWORD PTR [rsi],0x0
    0x24a9746: sete   al
    0x24a9749: lea    eax,[rax+rax*4]
    0x24a974c: ret
    */
    throw "TODO: reconstruct 0x24a9740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>
// XP2 pending 0x24a9a70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::EffectFactory() {
    /* XP2 assembly
    0x24a9a70: push   r14
    0x24a9a72: push   rbx
    0x24a9a73: push   rax
    0x24a9a74: mov    rbx,rdi
    0x24a9a77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a9a7c: mov    rax,QWORD PTR [rip+0x1677255]        # 3b20cd8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>+0xa47b0>
    0x24a9a83: add    rax,0x10
    0x24a9a87: mov    QWORD PTR [rbx],rax
    0x24a9a8a: lea    rdi,[rip+0x9eed89]        # 2e9881a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30ea>
    0x24a9a91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a9a96: mov    DWORD PTR [rbx+0x8],eax
    0x24a9a99: add    rsp,0x8
    0x24a9a9d: pop    rbx
    0x24a9a9e: pop    r14
    0x24a9aa0: ret
    0x24a9aa1: mov    r14,rax
    0x24a9aa4: mov    rdi,rbx
    0x24a9aa7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a9aac: mov    rdi,r14
    0x24a9aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9a70";
}
// XP2 pending 0x24a9b90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::~EffectFactory() {
    /* XP2 assembly
    0x24a9b90: push   rbx
    0x24a9b91: mov    rbx,rdi
    0x24a9b94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24a9b99: mov    rdi,rbx
    0x24a9b9c: pop    rbx
    0x24a9b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24a9b90";
}
// XP2 pending 0x24a9bb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::GetTypeId() const {
    /* XP2 assembly
    0x24a9bb0: mov    eax,DWORD PTR [rdi+0x8]
    0x24a9bb3: ret
    */
    throw "TODO: reconstruct 0x24a9bb0";
}
// XP2 pending 0x24a9bc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::GetTypeName() const {
    /* XP2 assembly
    0x24a9bc0: lea    rax,[rip+0x9eec53]        # 2e9881a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x30ea>
    0x24a9bc7: ret
    */
    throw "TODO: reconstruct 0x24a9bc0";
}
// XP2 pending 0x24a9bd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24a9bd0: ret
    */
    throw "TODO: reconstruct 0x24a9bd0";
}
// XP2 pending 0x24a9be0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24a9be0: mov    al,0x1
    0x24a9be2: ret
    */
    throw "TODO: reconstruct 0x24a9be0";
}
// XP2 pending 0x24a9bf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24a9bf0: push   r15
    0x24a9bf2: push   r14
    0x24a9bf4: push   rbx
    0x24a9bf5: sub    rsp,0x20
    0x24a9bf9: mov    r14,rdx
    0x24a9bfc: mov    rbx,rdi
    0x24a9bff: lea    r15,[rsp+0x8]
    0x24a9c04: mov    rdi,r15
    0x24a9c07: call   1ea0f70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadDistance>::Allocator()@plt>
    0x24a9c0c: lea    rdi,[rsp+0x10]
    0x24a9c11: mov    rsi,r15
    0x24a9c14: call   1f02f00 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadDistance> std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadDistance>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadDistance>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadDistance> const&)@plt>
    0x24a9c19: mov    rdi,QWORD PTR [rsp+0x10]
    0x24a9c1e: test   rdi,rdi
    0x24a9c21: je     24a9c46
    0x24a9c23: mov    rsi,r14
    0x24a9c26: call   1eba2e0 <GameEffects::Effects::AdjustReligiousSpreadDistance::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24a9c2b: mov    rax,QWORD PTR [rsp+0x10]
    0x24a9c30: mov    QWORD PTR [rbx],rax
    0x24a9c33: mov    rax,QWORD PTR [rsp+0x18]
    0x24a9c38: mov    QWORD PTR [rbx+0x8],rax
    0x24a9c3c: xorps  xmm0,xmm0
    0x24a9c3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24a9c44: jmp    24a9c4c
    0x24a9c46: xorps  xmm0,xmm0
    0x24a9c49: movups XMMWORD PTR [rbx],xmm0
    0x24a9c4c: lea    rdi,[rsp+0x10]
    0x24a9c51: call   1f88430 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadDistance>::~shared_ptr()@plt>
    0x24a9c56: lea    rdi,[rsp+0x8]
    0x24a9c5b: call   1f42220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadDistance>::~Allocator()@plt>
    0x24a9c60: mov    rax,rbx
    0x24a9c63: add    rsp,0x20
    0x24a9c67: pop    rbx
    0x24a9c68: pop    r14
    0x24a9c6a: pop    r15
    0x24a9c6c: ret
    0x24a9c6d: mov    rbx,rax
    0x24a9c70: lea    rdi,[rsp+0x10]
    0x24a9c75: call   1f88430 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadDistance>::~shared_ptr()@plt>
    0x24a9c7a: jmp    24a9c7f
    0x24a9c7c: mov    rbx,rax
    0x24a9c7f: lea    rdi,[rsp+0x8]
    0x24a9c84: call   1f42220 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadDistance>::~Allocator()@plt>
    0x24a9c89: mov    rdi,rbx
    0x24a9c8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9bf0";
}
// XP2 pending 0x24a9ca0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadDistance>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24a9ca0: xor    eax,eax
    0x24a9ca2: cmp    QWORD PTR [rsi],0x0
    0x24a9ca6: sete   al
    0x24a9ca9: lea    eax,[rax+rax*4]
    0x24a9cac: ret
    */
    throw "TODO: reconstruct 0x24a9ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>
// XP2 pending 0x24a9fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::EffectFactory() {
    /* XP2 assembly
    0x24a9fd0: push   r14
    0x24a9fd2: push   rbx
    0x24a9fd3: push   rax
    0x24a9fd4: mov    rbx,rdi
    0x24a9fd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24a9fdc: mov    rax,QWORD PTR [rip+0x165da6d]        # 3b07a50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>+0x8b468>
    0x24a9fe3: add    rax,0x10
    0x24a9fe7: mov    QWORD PTR [rbx],rax
    0x24a9fea: lea    rdi,[rip+0x9ee860]        # 2e98851 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3121>
    0x24a9ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24a9ff6: mov    DWORD PTR [rbx+0x8],eax
    0x24a9ff9: add    rsp,0x8
    0x24a9ffd: pop    rbx
    0x24a9ffe: pop    r14
    0x24aa000: ret
    0x24aa001: mov    r14,rax
    0x24aa004: mov    rdi,rbx
    0x24aa007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aa00c: mov    rdi,r14
    0x24aa00f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a9fd0";
}
// XP2 pending 0x24aa0f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::~EffectFactory() {
    /* XP2 assembly
    0x24aa0f0: push   rbx
    0x24aa0f1: mov    rbx,rdi
    0x24aa0f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aa0f9: mov    rdi,rbx
    0x24aa0fc: pop    rbx
    0x24aa0fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24aa0f0";
}
// XP2 pending 0x24aa110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::GetTypeId() const {
    /* XP2 assembly
    0x24aa110: mov    eax,DWORD PTR [rdi+0x8]
    0x24aa113: ret
    */
    throw "TODO: reconstruct 0x24aa110";
}
// XP2 pending 0x24aa120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::GetTypeName() const {
    /* XP2 assembly
    0x24aa120: lea    rax,[rip+0x9ee72a]        # 2e98851 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3121>
    0x24aa127: ret
    */
    throw "TODO: reconstruct 0x24aa120";
}
// XP2 pending 0x24aa130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24aa130: ret
    */
    throw "TODO: reconstruct 0x24aa130";
}
// XP2 pending 0x24aa140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24aa140: mov    al,0x1
    0x24aa142: ret
    */
    throw "TODO: reconstruct 0x24aa140";
}
// XP2 pending 0x24aa150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24aa150: push   r15
    0x24aa152: push   r14
    0x24aa154: push   rbx
    0x24aa155: sub    rsp,0x20
    0x24aa159: mov    r14,rdx
    0x24aa15c: mov    rbx,rdi
    0x24aa15f: lea    r15,[rsp+0x8]
    0x24aa164: mov    rdi,r15
    0x24aa167: call   1e630c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadStrength>::Allocator()@plt>
    0x24aa16c: lea    rdi,[rsp+0x10]
    0x24aa171: mov    rsi,r15
    0x24aa174: call   1fa1230 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadStrength> std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadStrength>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadStrength>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadStrength> const&)@plt>
    0x24aa179: mov    rdi,QWORD PTR [rsp+0x10]
    0x24aa17e: test   rdi,rdi
    0x24aa181: je     24aa1a6
    0x24aa183: mov    rsi,r14
    0x24aa186: call   1f66fa0 <GameEffects::Effects::AdjustReligiousSpreadStrength::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24aa18b: mov    rax,QWORD PTR [rsp+0x10]
    0x24aa190: mov    QWORD PTR [rbx],rax
    0x24aa193: mov    rax,QWORD PTR [rsp+0x18]
    0x24aa198: mov    QWORD PTR [rbx+0x8],rax
    0x24aa19c: xorps  xmm0,xmm0
    0x24aa19f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24aa1a4: jmp    24aa1ac
    0x24aa1a6: xorps  xmm0,xmm0
    0x24aa1a9: movups XMMWORD PTR [rbx],xmm0
    0x24aa1ac: lea    rdi,[rsp+0x10]
    0x24aa1b1: call   1eb56c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadStrength>::~shared_ptr()@plt>
    0x24aa1b6: lea    rdi,[rsp+0x8]
    0x24aa1bb: call   1e841c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadStrength>::~Allocator()@plt>
    0x24aa1c0: mov    rax,rbx
    0x24aa1c3: add    rsp,0x20
    0x24aa1c7: pop    rbx
    0x24aa1c8: pop    r14
    0x24aa1ca: pop    r15
    0x24aa1cc: ret
    0x24aa1cd: mov    rbx,rax
    0x24aa1d0: lea    rdi,[rsp+0x10]
    0x24aa1d5: call   1eb56c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustReligiousSpreadStrength>::~shared_ptr()@plt>
    0x24aa1da: jmp    24aa1df
    0x24aa1dc: mov    rbx,rax
    0x24aa1df: lea    rdi,[rsp+0x8]
    0x24aa1e4: call   1e841c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustReligiousSpreadStrength>::~Allocator()@plt>
    0x24aa1e9: mov    rdi,rbx
    0x24aa1ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aa150";
}
// XP2 pending 0x24aa200
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24aa200: xor    eax,eax
    0x24aa202: cmp    QWORD PTR [rsi],0x0
    0x24aa206: sete   al
    0x24aa209: lea    eax,[rax+rax*4]
    0x24aa20c: ret
    */
    throw "TODO: reconstruct 0x24aa200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>
// XP2 pending 0x24aa530
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::EffectFactory() {
    /* XP2 assembly
    0x24aa530: push   r14
    0x24aa532: push   rbx
    0x24aa533: push   rax
    0x24aa534: mov    rbx,rdi
    0x24aa537: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24aa53c: mov    rax,QWORD PTR [rip+0x166e61d]        # 3b18b60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>+0x9c4b8>
    0x24aa543: add    rax,0x10
    0x24aa547: mov    QWORD PTR [rbx],rax
    0x24aa54a: lea    rdi,[rip+0x9ee33a]        # 2e9888b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x315b>
    0x24aa551: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24aa556: mov    DWORD PTR [rbx+0x8],eax
    0x24aa559: add    rsp,0x8
    0x24aa55d: pop    rbx
    0x24aa55e: pop    r14
    0x24aa560: ret
    0x24aa561: mov    r14,rax
    0x24aa564: mov    rdi,rbx
    0x24aa567: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aa56c: mov    rdi,r14
    0x24aa56f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aa530";
}
// XP2 pending 0x24aa650
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::~EffectFactory() {
    /* XP2 assembly
    0x24aa650: push   rbx
    0x24aa651: mov    rbx,rdi
    0x24aa654: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aa659: mov    rdi,rbx
    0x24aa65c: pop    rbx
    0x24aa65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24aa650";
}
// XP2 pending 0x24aa670
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::GetTypeId() const {
    /* XP2 assembly
    0x24aa670: mov    eax,DWORD PTR [rdi+0x8]
    0x24aa673: ret
    */
    throw "TODO: reconstruct 0x24aa670";
}
// XP2 pending 0x24aa680
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::GetTypeName() const {
    /* XP2 assembly
    0x24aa680: lea    rax,[rip+0x9ee204]        # 2e9888b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x315b>
    0x24aa687: ret
    */
    throw "TODO: reconstruct 0x24aa680";
}
// XP2 pending 0x24aa690
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24aa690: ret
    */
    throw "TODO: reconstruct 0x24aa690";
}
// XP2 pending 0x24aa6a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24aa6a0: mov    al,0x1
    0x24aa6a2: ret
    */
    throw "TODO: reconstruct 0x24aa6a0";
}
// XP2 pending 0x24aa6b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24aa6b0: push   r15
    0x24aa6b2: push   r14
    0x24aa6b4: push   rbx
    0x24aa6b5: sub    rsp,0x20
    0x24aa6b9: mov    r14,rdx
    0x24aa6bc: mov    rbx,rdi
    0x24aa6bf: lea    r15,[rsp+0x8]
    0x24aa6c4: mov    rdi,r15
    0x24aa6c7: call   1e9bfe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustResourceYieldByCount>::Allocator()@plt>
    0x24aa6cc: lea    rdi,[rsp+0x10]
    0x24aa6d1: mov    rsi,r15
    0x24aa6d4: call   1e9c350 <std::__1::shared_ptr<GameEffects::Effects::AdjustResourceYieldByCount> std::__1::shared_ptr<GameEffects::Effects::AdjustResourceYieldByCount>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustResourceYieldByCount>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustResourceYieldByCount> const&)@plt>
    0x24aa6d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24aa6de: test   rdi,rdi
    0x24aa6e1: je     24aa706
    0x24aa6e3: mov    rsi,r14
    0x24aa6e6: call   1e18890 <GameEffects::Effects::AdjustResourceYieldByCount::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24aa6eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24aa6f0: mov    QWORD PTR [rbx],rax
    0x24aa6f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24aa6f8: mov    QWORD PTR [rbx+0x8],rax
    0x24aa6fc: xorps  xmm0,xmm0
    0x24aa6ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24aa704: jmp    24aa70c
    0x24aa706: xorps  xmm0,xmm0
    0x24aa709: movups XMMWORD PTR [rbx],xmm0
    0x24aa70c: lea    rdi,[rsp+0x10]
    0x24aa711: call   1f24ac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustResourceYieldByCount>::~shared_ptr()@plt>
    0x24aa716: lea    rdi,[rsp+0x8]
    0x24aa71b: call   1e0d460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustResourceYieldByCount>::~Allocator()@plt>
    0x24aa720: mov    rax,rbx
    0x24aa723: add    rsp,0x20
    0x24aa727: pop    rbx
    0x24aa728: pop    r14
    0x24aa72a: pop    r15
    0x24aa72c: ret
    0x24aa72d: mov    rbx,rax
    0x24aa730: lea    rdi,[rsp+0x10]
    0x24aa735: call   1f24ac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustResourceYieldByCount>::~shared_ptr()@plt>
    0x24aa73a: jmp    24aa73f
    0x24aa73c: mov    rbx,rax
    0x24aa73f: lea    rdi,[rsp+0x8]
    0x24aa744: call   1e0d460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustResourceYieldByCount>::~Allocator()@plt>
    0x24aa749: mov    rdi,rbx
    0x24aa74c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aa6b0";
}
// XP2 pending 0x24aa760
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustResourceYieldByCount>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24aa760: xor    eax,eax
    0x24aa762: cmp    QWORD PTR [rsi],0x0
    0x24aa766: sete   al
    0x24aa769: lea    eax,[rax+rax*4]
    0x24aa76c: ret
    */
    throw "TODO: reconstruct 0x24aa760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>
// XP2 pending 0x24aaa90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::EffectFactory() {
    /* XP2 assembly
    0x24aaa90: push   r14
    0x24aaa92: push   rbx
    0x24aaa93: push   rax
    0x24aaa94: mov    rbx,rdi
    0x24aaa97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24aaa9c: mov    rax,QWORD PTR [rip+0x1676f5d]        # 3b21a00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>+0xa5298>
    0x24aaaa3: add    rax,0x10
    0x24aaaa7: mov    QWORD PTR [rbx],rax
    0x24aaaaa: lea    rdi,[rip+0x96847a]        # 2e12f2b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x147b>
    0x24aaab1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24aaab6: mov    DWORD PTR [rbx+0x8],eax
    0x24aaab9: add    rsp,0x8
    0x24aaabd: pop    rbx
    0x24aaabe: pop    r14
    0x24aaac0: ret
    0x24aaac1: mov    r14,rax
    0x24aaac4: mov    rdi,rbx
    0x24aaac7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aaacc: mov    rdi,r14
    0x24aaacf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aaa90";
}
// XP2 pending 0x24aabb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24aabb0: push   rbx
    0x24aabb1: mov    rbx,rdi
    0x24aabb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aabb9: mov    rdi,rbx
    0x24aabbc: pop    rbx
    0x24aabbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24aabb0";
}
// XP2 pending 0x24aabd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24aabd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24aabd3: ret
    */
    throw "TODO: reconstruct 0x24aabd0";
}
// XP2 pending 0x24aabe0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24aabe0: lea    rax,[rip+0x968344]        # 2e12f2b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x147b>
    0x24aabe7: ret
    */
    throw "TODO: reconstruct 0x24aabe0";
}
// XP2 pending 0x24aabf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24aabf0: ret
    */
    throw "TODO: reconstruct 0x24aabf0";
}
// XP2 pending 0x24aac00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24aac00: mov    al,0x1
    0x24aac02: ret
    */
    throw "TODO: reconstruct 0x24aac00";
}
// XP2 pending 0x24aac10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24aac10: push   r15
    0x24aac12: push   r14
    0x24aac14: push   rbx
    0x24aac15: sub    rsp,0x20
    0x24aac19: mov    r14,rdx
    0x24aac1c: mov    rbx,rdi
    0x24aac1f: lea    r15,[rsp+0x8]
    0x24aac24: mov    rdi,r15
    0x24aac27: call   1fa79d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverDistrictProduction>::Allocator()@plt>
    0x24aac2c: lea    rdi,[rsp+0x10]
    0x24aac31: mov    rsi,r15
    0x24aac34: call   1fa7d10 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverDistrictProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustRiverDistrictProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverDistrictProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverDistrictProduction> const&)@plt>
    0x24aac39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24aac3e: test   rdi,rdi
    0x24aac41: je     24aac66
    0x24aac43: mov    rsi,r14
    0x24aac46: call   1ece200 <GameEffects::Effects::AdjustRiverDistrictProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24aac4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24aac50: mov    QWORD PTR [rbx],rax
    0x24aac53: mov    rax,QWORD PTR [rsp+0x18]
    0x24aac58: mov    QWORD PTR [rbx+0x8],rax
    0x24aac5c: xorps  xmm0,xmm0
    0x24aac5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24aac64: jmp    24aac6c
    0x24aac66: xorps  xmm0,xmm0
    0x24aac69: movups XMMWORD PTR [rbx],xmm0
    0x24aac6c: lea    rdi,[rsp+0x10]
    0x24aac71: call   1f12640 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverDistrictProduction>::~shared_ptr()@plt>
    0x24aac76: lea    rdi,[rsp+0x8]
    0x24aac7b: call   1e2e150 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverDistrictProduction>::~Allocator()@plt>
    0x24aac80: mov    rax,rbx
    0x24aac83: add    rsp,0x20
    0x24aac87: pop    rbx
    0x24aac88: pop    r14
    0x24aac8a: pop    r15
    0x24aac8c: ret
    0x24aac8d: mov    rbx,rax
    0x24aac90: lea    rdi,[rsp+0x10]
    0x24aac95: call   1f12640 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverDistrictProduction>::~shared_ptr()@plt>
    0x24aac9a: jmp    24aac9f
    0x24aac9c: mov    rbx,rax
    0x24aac9f: lea    rdi,[rsp+0x8]
    0x24aaca4: call   1e2e150 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverDistrictProduction>::~Allocator()@plt>
    0x24aaca9: mov    rdi,rbx
    0x24aacac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aac10";
}
// XP2 pending 0x24aacc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverDistrictProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24aacc0: xor    eax,eax
    0x24aacc2: cmp    QWORD PTR [rsi],0x0
    0x24aacc6: sete   al
    0x24aacc9: lea    eax,[rax+rax*4]
    0x24aaccc: ret
    */
    throw "TODO: reconstruct 0x24aacc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>
// XP2 pending 0x24aaff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::EffectFactory() {
    /* XP2 assembly
    0x24aaff0: push   r14
    0x24aaff2: push   rbx
    0x24aaff3: push   rax
    0x24aaff4: mov    rbx,rdi
    0x24aaff7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24aaffc: mov    rax,QWORD PTR [rip+0x166f625]        # 3b1a628 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>+0x9de00>
    0x24ab003: add    rax,0x10
    0x24ab007: mov    QWORD PTR [rbx],rax
    0x24ab00a: lea    rdi,[rip+0x967f42]        # 2e12f53 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14a3>
    0x24ab011: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ab016: mov    DWORD PTR [rbx+0x8],eax
    0x24ab019: add    rsp,0x8
    0x24ab01d: pop    rbx
    0x24ab01e: pop    r14
    0x24ab020: ret
    0x24ab021: mov    r14,rax
    0x24ab024: mov    rdi,rbx
    0x24ab027: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ab02c: mov    rdi,r14
    0x24ab02f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aaff0";
}
// XP2 pending 0x24ab110
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24ab110: push   rbx
    0x24ab111: mov    rbx,rdi
    0x24ab114: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ab119: mov    rdi,rbx
    0x24ab11c: pop    rbx
    0x24ab11d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ab110";
}
// XP2 pending 0x24ab130
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24ab130: mov    eax,DWORD PTR [rdi+0x8]
    0x24ab133: ret
    */
    throw "TODO: reconstruct 0x24ab130";
}
// XP2 pending 0x24ab140
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24ab140: lea    rax,[rip+0x967e0c]        # 2e12f53 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14a3>
    0x24ab147: ret
    */
    throw "TODO: reconstruct 0x24ab140";
}
// XP2 pending 0x24ab150
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ab150: ret
    */
    throw "TODO: reconstruct 0x24ab150";
}
// XP2 pending 0x24ab160
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ab160: mov    al,0x1
    0x24ab162: ret
    */
    throw "TODO: reconstruct 0x24ab160";
}
// XP2 pending 0x24ab170
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ab170: push   r15
    0x24ab172: push   r14
    0x24ab174: push   rbx
    0x24ab175: sub    rsp,0x20
    0x24ab179: mov    r14,rdx
    0x24ab17c: mov    rbx,rdi
    0x24ab17f: lea    r15,[rsp+0x8]
    0x24ab184: mov    rdi,r15
    0x24ab187: call   1e33b40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverWonderProduction>::Allocator()@plt>
    0x24ab18c: lea    rdi,[rsp+0x10]
    0x24ab191: mov    rsi,r15
    0x24ab194: call   1edb8c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverWonderProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustRiverWonderProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverWonderProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverWonderProduction> const&)@plt>
    0x24ab199: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ab19e: test   rdi,rdi
    0x24ab1a1: je     24ab1c6
    0x24ab1a3: mov    rsi,r14
    0x24ab1a6: call   1f90cc0 <GameEffects::Effects::AdjustRiverWonderProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ab1ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24ab1b0: mov    QWORD PTR [rbx],rax
    0x24ab1b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ab1b8: mov    QWORD PTR [rbx+0x8],rax
    0x24ab1bc: xorps  xmm0,xmm0
    0x24ab1bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ab1c4: jmp    24ab1cc
    0x24ab1c6: xorps  xmm0,xmm0
    0x24ab1c9: movups XMMWORD PTR [rbx],xmm0
    0x24ab1cc: lea    rdi,[rsp+0x10]
    0x24ab1d1: call   1e47f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverWonderProduction>::~shared_ptr()@plt>
    0x24ab1d6: lea    rdi,[rsp+0x8]
    0x24ab1db: call   1efccf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverWonderProduction>::~Allocator()@plt>
    0x24ab1e0: mov    rax,rbx
    0x24ab1e3: add    rsp,0x20
    0x24ab1e7: pop    rbx
    0x24ab1e8: pop    r14
    0x24ab1ea: pop    r15
    0x24ab1ec: ret
    0x24ab1ed: mov    rbx,rax
    0x24ab1f0: lea    rdi,[rsp+0x10]
    0x24ab1f5: call   1e47f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustRiverWonderProduction>::~shared_ptr()@plt>
    0x24ab1fa: jmp    24ab1ff
    0x24ab1fc: mov    rbx,rax
    0x24ab1ff: lea    rdi,[rsp+0x8]
    0x24ab204: call   1efccf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRiverWonderProduction>::~Allocator()@plt>
    0x24ab209: mov    rdi,rbx
    0x24ab20c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ab170";
}
// XP2 pending 0x24ab220
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRiverWonderProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ab220: xor    eax,eax
    0x24ab222: cmp    QWORD PTR [rsi],0x0
    0x24ab226: sete   al
    0x24ab229: lea    eax,[rax+rax*4]
    0x24ab22c: ret
    */
    throw "TODO: reconstruct 0x24ab220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>
// XP2 pending 0x260a850
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::EffectFactory() {
    /* XP2 assembly
    0x260a850: push   r14
    0x260a852: push   rbx
    0x260a853: push   rax
    0x260a854: mov    rbx,rdi
    0x260a857: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260a85c: mov    rax,QWORD PTR [rip+0x1503745]        # 3b0dfa8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>+0x6b2f0>
    0x260a863: add    rax,0x10
    0x260a867: mov    QWORD PTR [rbx],rax
    0x260a86a: lea    rdi,[rip+0x899065]        # 2ea38d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1a6>
    0x260a871: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260a876: mov    DWORD PTR [rbx+0x8],eax
    0x260a879: add    rsp,0x8
    0x260a87d: pop    rbx
    0x260a87e: pop    r14
    0x260a880: ret
    0x260a881: mov    r14,rax
    0x260a884: mov    rdi,rbx
    0x260a887: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260a88c: mov    rdi,r14
    0x260a88f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260a850";
}
// XP2 pending 0x260a970
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x260a970: push   rbx
    0x260a971: mov    rbx,rdi
    0x260a974: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260a979: mov    rdi,rbx
    0x260a97c: pop    rbx
    0x260a97d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260a970";
}
// XP2 pending 0x260a990
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x260a990: mov    eax,DWORD PTR [rdi+0x8]
    0x260a993: ret
    */
    throw "TODO: reconstruct 0x260a990";
}
// XP2 pending 0x260a9a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x260a9a0: lea    rax,[rip+0x898f2f]        # 2ea38d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1a6>
    0x260a9a7: ret
    */
    throw "TODO: reconstruct 0x260a9a0";
}
// XP2 pending 0x260a9b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260a9b0: ret
    */
    throw "TODO: reconstruct 0x260a9b0";
}
// XP2 pending 0x260a9c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260a9c0: mov    al,0x1
    0x260a9c2: ret
    */
    throw "TODO: reconstruct 0x260a9c0";
}
// XP2 pending 0x260a9d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260a9d0: push   r15
    0x260a9d2: push   r14
    0x260a9d4: push   rbx
    0x260a9d5: sub    rsp,0x20
    0x260a9d9: mov    r14,rdx
    0x260a9dc: mov    rbx,rdi
    0x260a9df: lea    r15,[rsp+0x8]
    0x260a9e4: mov    rdi,r15
    0x260a9e7: call   1ef52c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelDistrict>::Allocator()@plt>
    0x260a9ec: lea    rdi,[rsp+0x10]
    0x260a9f1: mov    rsi,r15
    0x260a9f4: call   1e35370 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelDistrict> const&)@plt>
    0x260a9f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260a9fe: test   rdi,rdi
    0x260aa01: je     260aa26
    0x260aa03: mov    rsi,r14
    0x260aa06: call   1e40fb0 <GameEffects::Effects::AdjustRockBandLevelDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260aa0b: mov    rax,QWORD PTR [rsp+0x10]
    0x260aa10: mov    QWORD PTR [rbx],rax
    0x260aa13: mov    rax,QWORD PTR [rsp+0x18]
    0x260aa18: mov    QWORD PTR [rbx+0x8],rax
    0x260aa1c: xorps  xmm0,xmm0
    0x260aa1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260aa24: jmp    260aa2c
    0x260aa26: xorps  xmm0,xmm0
    0x260aa29: movups XMMWORD PTR [rbx],xmm0
    0x260aa2c: lea    rdi,[rsp+0x10]
    0x260aa31: call   1f18870 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelDistrict>::~shared_ptr()@plt>
    0x260aa36: lea    rdi,[rsp+0x8]
    0x260aa3b: call   1ea86e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelDistrict>::~Allocator()@plt>
    0x260aa40: mov    rax,rbx
    0x260aa43: add    rsp,0x20
    0x260aa47: pop    rbx
    0x260aa48: pop    r14
    0x260aa4a: pop    r15
    0x260aa4c: ret
    0x260aa4d: mov    rbx,rax
    0x260aa50: lea    rdi,[rsp+0x10]
    0x260aa55: call   1f18870 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelDistrict>::~shared_ptr()@plt>
    0x260aa5a: jmp    260aa5f
    0x260aa5c: mov    rbx,rax
    0x260aa5f: lea    rdi,[rsp+0x8]
    0x260aa64: call   1ea86e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelDistrict>::~Allocator()@plt>
    0x260aa69: mov    rdi,rbx
    0x260aa6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260a9d0";
}
// XP2 pending 0x260aa80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260aa80: xor    eax,eax
    0x260aa82: cmp    QWORD PTR [rsi],0x0
    0x260aa86: sete   al
    0x260aa89: lea    eax,[rax+rax*4]
    0x260aa8c: ret
    */
    throw "TODO: reconstruct 0x260aa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>
// XP2 pending 0x260adb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::EffectFactory() {
    /* XP2 assembly
    0x260adb0: push   r14
    0x260adb2: push   rbx
    0x260adb3: push   rax
    0x260adb4: mov    rbx,rdi
    0x260adb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260adbc: mov    rax,QWORD PTR [rip+0x1511455]        # 3b1c218 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>+0x794a0>
    0x260adc3: add    rax,0x10
    0x260adc7: mov    QWORD PTR [rbx],rax
    0x260adca: lea    rdi,[rip+0x898b31]        # 2ea3902 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1d2>
    0x260add1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260add6: mov    DWORD PTR [rbx+0x8],eax
    0x260add9: add    rsp,0x8
    0x260addd: pop    rbx
    0x260adde: pop    r14
    0x260ade0: ret
    0x260ade1: mov    r14,rax
    0x260ade4: mov    rdi,rbx
    0x260ade7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260adec: mov    rdi,r14
    0x260adef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260adb0";
}
// XP2 pending 0x260aed0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::~EffectFactory() {
    /* XP2 assembly
    0x260aed0: push   rbx
    0x260aed1: mov    rbx,rdi
    0x260aed4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260aed9: mov    rdi,rbx
    0x260aedc: pop    rbx
    0x260aedd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260aed0";
}
// XP2 pending 0x260aef0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::GetTypeId() const {
    /* XP2 assembly
    0x260aef0: mov    eax,DWORD PTR [rdi+0x8]
    0x260aef3: ret
    */
    throw "TODO: reconstruct 0x260aef0";
}
// XP2 pending 0x260af00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::GetTypeName() const {
    /* XP2 assembly
    0x260af00: lea    rax,[rip+0x8989fb]        # 2ea3902 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe1d2>
    0x260af07: ret
    */
    throw "TODO: reconstruct 0x260af00";
}
// XP2 pending 0x260af10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260af10: ret
    */
    throw "TODO: reconstruct 0x260af10";
}
// XP2 pending 0x260af20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260af20: mov    al,0x1
    0x260af22: ret
    */
    throw "TODO: reconstruct 0x260af20";
}
// XP2 pending 0x260af30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260af30: push   r15
    0x260af32: push   r14
    0x260af34: push   rbx
    0x260af35: sub    rsp,0x20
    0x260af39: mov    r14,rdx
    0x260af3c: mov    rbx,rdi
    0x260af3f: lea    r15,[rsp+0x8]
    0x260af44: mov    rdi,r15
    0x260af47: call   1f7ee90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelImprovement>::Allocator()@plt>
    0x260af4c: lea    rdi,[rsp+0x10]
    0x260af51: mov    rsi,r15
    0x260af54: call   1e3b0f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelImprovement> std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelImprovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelImprovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelImprovement> const&)@plt>
    0x260af59: mov    rdi,QWORD PTR [rsp+0x10]
    0x260af5e: test   rdi,rdi
    0x260af61: je     260af86
    0x260af63: mov    rsi,r14
    0x260af66: call   1f85330 <GameEffects::Effects::AdjustRockBandLevelImprovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260af6b: mov    rax,QWORD PTR [rsp+0x10]
    0x260af70: mov    QWORD PTR [rbx],rax
    0x260af73: mov    rax,QWORD PTR [rsp+0x18]
    0x260af78: mov    QWORD PTR [rbx+0x8],rax
    0x260af7c: xorps  xmm0,xmm0
    0x260af7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260af84: jmp    260af8c
    0x260af86: xorps  xmm0,xmm0
    0x260af89: movups XMMWORD PTR [rbx],xmm0
    0x260af8c: lea    rdi,[rsp+0x10]
    0x260af91: call   1f2d680 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelImprovement>::~shared_ptr()@plt>
    0x260af96: lea    rdi,[rsp+0x8]
    0x260af9b: call   1e388f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelImprovement>::~Allocator()@plt>
    0x260afa0: mov    rax,rbx
    0x260afa3: add    rsp,0x20
    0x260afa7: pop    rbx
    0x260afa8: pop    r14
    0x260afaa: pop    r15
    0x260afac: ret
    0x260afad: mov    rbx,rax
    0x260afb0: lea    rdi,[rsp+0x10]
    0x260afb5: call   1f2d680 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelImprovement>::~shared_ptr()@plt>
    0x260afba: jmp    260afbf
    0x260afbc: mov    rbx,rax
    0x260afbf: lea    rdi,[rsp+0x8]
    0x260afc4: call   1e388f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelImprovement>::~Allocator()@plt>
    0x260afc9: mov    rdi,rbx
    0x260afcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260af30";
}
// XP2 pending 0x260afe0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260afe0: xor    eax,eax
    0x260afe2: cmp    QWORD PTR [rsi],0x0
    0x260afe6: sete   al
    0x260afe9: lea    eax,[rax+rax*4]
    0x260afec: ret
    */
    throw "TODO: reconstruct 0x260afe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>
// XP2 pending 0x260b310
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::EffectFactory() {
    /* XP2 assembly
    0x260b310: push   r14
    0x260b312: push   rbx
    0x260b313: push   rax
    0x260b314: mov    rbx,rdi
    0x260b317: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260b31c: mov    rax,QWORD PTR [rip+0x1505a5d]        # 3b10d80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>+0x6df48>
    0x260b323: add    rax,0x10
    0x260b327: mov    QWORD PTR [rbx],rax
    0x260b32a: lea    rdi,[rip+0x898600]        # 2ea3931 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe201>
    0x260b331: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260b336: mov    DWORD PTR [rbx+0x8],eax
    0x260b339: add    rsp,0x8
    0x260b33d: pop    rbx
    0x260b33e: pop    r14
    0x260b340: ret
    0x260b341: mov    r14,rax
    0x260b344: mov    rdi,rbx
    0x260b347: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260b34c: mov    rdi,r14
    0x260b34f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260b310";
}
// XP2 pending 0x260b430
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::~EffectFactory() {
    /* XP2 assembly
    0x260b430: push   rbx
    0x260b431: mov    rbx,rdi
    0x260b434: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260b439: mov    rdi,rbx
    0x260b43c: pop    rbx
    0x260b43d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260b430";
}
// XP2 pending 0x260b450
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::GetTypeId() const {
    /* XP2 assembly
    0x260b450: mov    eax,DWORD PTR [rdi+0x8]
    0x260b453: ret
    */
    throw "TODO: reconstruct 0x260b450";
}
// XP2 pending 0x260b460
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::GetTypeName() const {
    /* XP2 assembly
    0x260b460: lea    rax,[rip+0x8984ca]        # 2ea3931 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe201>
    0x260b467: ret
    */
    throw "TODO: reconstruct 0x260b460";
}
// XP2 pending 0x260b470
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260b470: ret
    */
    throw "TODO: reconstruct 0x260b470";
}
// XP2 pending 0x260b480
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260b480: mov    al,0x1
    0x260b482: ret
    */
    throw "TODO: reconstruct 0x260b480";
}
// XP2 pending 0x260b490
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260b490: push   r15
    0x260b492: push   r14
    0x260b494: push   rbx
    0x260b495: sub    rsp,0x20
    0x260b499: mov    r14,rdx
    0x260b49c: mov    rbx,rdi
    0x260b49f: lea    r15,[rsp+0x8]
    0x260b4a4: mov    rdi,r15
    0x260b4a7: call   1e2fdb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNationalPark>::Allocator()@plt>
    0x260b4ac: lea    rdi,[rsp+0x10]
    0x260b4b1: mov    rsi,r15
    0x260b4b4: call   1ece500 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNationalPark> std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNationalPark>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNationalPark>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNationalPark> const&)@plt>
    0x260b4b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260b4be: test   rdi,rdi
    0x260b4c1: je     260b4e6
    0x260b4c3: mov    rsi,r14
    0x260b4c6: call   1e9a260 <GameEffects::Effects::AdjustRockBandLevelNationalPark::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260b4cb: mov    rax,QWORD PTR [rsp+0x10]
    0x260b4d0: mov    QWORD PTR [rbx],rax
    0x260b4d3: mov    rax,QWORD PTR [rsp+0x18]
    0x260b4d8: mov    QWORD PTR [rbx+0x8],rax
    0x260b4dc: xorps  xmm0,xmm0
    0x260b4df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260b4e4: jmp    260b4ec
    0x260b4e6: xorps  xmm0,xmm0
    0x260b4e9: movups XMMWORD PTR [rbx],xmm0
    0x260b4ec: lea    rdi,[rsp+0x10]
    0x260b4f1: call   1e41f60 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNationalPark>::~shared_ptr()@plt>
    0x260b4f6: lea    rdi,[rsp+0x8]
    0x260b4fb: call   1f686e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNationalPark>::~Allocator()@plt>
    0x260b500: mov    rax,rbx
    0x260b503: add    rsp,0x20
    0x260b507: pop    rbx
    0x260b508: pop    r14
    0x260b50a: pop    r15
    0x260b50c: ret
    0x260b50d: mov    rbx,rax
    0x260b510: lea    rdi,[rsp+0x10]
    0x260b515: call   1e41f60 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNationalPark>::~shared_ptr()@plt>
    0x260b51a: jmp    260b51f
    0x260b51c: mov    rbx,rax
    0x260b51f: lea    rdi,[rsp+0x8]
    0x260b524: call   1f686e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNationalPark>::~Allocator()@plt>
    0x260b529: mov    rdi,rbx
    0x260b52c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260b490";
}
// XP2 pending 0x260b540
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNationalPark>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260b540: xor    eax,eax
    0x260b542: cmp    QWORD PTR [rsi],0x0
    0x260b546: sete   al
    0x260b549: lea    eax,[rax+rax*4]
    0x260b54c: ret
    */
    throw "TODO: reconstruct 0x260b540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>
// XP2 pending 0x260b870
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::EffectFactory() {
    /* XP2 assembly
    0x260b870: push   r14
    0x260b872: push   rbx
    0x260b873: push   rax
    0x260b874: mov    rbx,rdi
    0x260b877: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260b87c: mov    rax,QWORD PTR [rip+0x15090ad]        # 3b14930 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>+0x71a38>
    0x260b883: add    rax,0x10
    0x260b887: mov    QWORD PTR [rbx],rax
    0x260b88a: lea    rdi,[rip+0x8980d1]        # 2ea3962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe232>
    0x260b891: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260b896: mov    DWORD PTR [rbx+0x8],eax
    0x260b899: add    rsp,0x8
    0x260b89d: pop    rbx
    0x260b89e: pop    r14
    0x260b8a0: ret
    0x260b8a1: mov    r14,rax
    0x260b8a4: mov    rdi,rbx
    0x260b8a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260b8ac: mov    rdi,r14
    0x260b8af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260b870";
}
// XP2 pending 0x260b990
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::~EffectFactory() {
    /* XP2 assembly
    0x260b990: push   rbx
    0x260b991: mov    rbx,rdi
    0x260b994: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260b999: mov    rdi,rbx
    0x260b99c: pop    rbx
    0x260b99d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260b990";
}
// XP2 pending 0x260b9b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::GetTypeId() const {
    /* XP2 assembly
    0x260b9b0: mov    eax,DWORD PTR [rdi+0x8]
    0x260b9b3: ret
    */
    throw "TODO: reconstruct 0x260b9b0";
}
// XP2 pending 0x260b9c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::GetTypeName() const {
    /* XP2 assembly
    0x260b9c0: lea    rax,[rip+0x897f9b]        # 2ea3962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe232>
    0x260b9c7: ret
    */
    throw "TODO: reconstruct 0x260b9c0";
}
// XP2 pending 0x260b9d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260b9d0: ret
    */
    throw "TODO: reconstruct 0x260b9d0";
}
// XP2 pending 0x260b9e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260b9e0: mov    al,0x1
    0x260b9e2: ret
    */
    throw "TODO: reconstruct 0x260b9e0";
}
// XP2 pending 0x260b9f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260b9f0: push   r15
    0x260b9f2: push   r14
    0x260b9f4: push   rbx
    0x260b9f5: sub    rsp,0x20
    0x260b9f9: mov    r14,rdx
    0x260b9fc: mov    rbx,rdi
    0x260b9ff: lea    r15,[rsp+0x8]
    0x260ba04: mov    rdi,r15
    0x260ba07: call   1f68870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::Allocator()@plt>
    0x260ba0c: lea    rdi,[rsp+0x10]
    0x260ba11: mov    rsi,r15
    0x260ba14: call   1e0f740 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNaturalWonder> const&)@plt>
    0x260ba19: mov    rdi,QWORD PTR [rsp+0x10]
    0x260ba1e: test   rdi,rdi
    0x260ba21: je     260ba46
    0x260ba23: mov    rsi,r14
    0x260ba26: call   1f45540 <GameEffects::Effects::AdjustRockBandLevelNaturalWonder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260ba2b: mov    rax,QWORD PTR [rsp+0x10]
    0x260ba30: mov    QWORD PTR [rbx],rax
    0x260ba33: mov    rax,QWORD PTR [rsp+0x18]
    0x260ba38: mov    QWORD PTR [rbx+0x8],rax
    0x260ba3c: xorps  xmm0,xmm0
    0x260ba3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260ba44: jmp    260ba4c
    0x260ba46: xorps  xmm0,xmm0
    0x260ba49: movups XMMWORD PTR [rbx],xmm0
    0x260ba4c: lea    rdi,[rsp+0x10]
    0x260ba51: call   1f60d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::~shared_ptr()@plt>
    0x260ba56: lea    rdi,[rsp+0x8]
    0x260ba5b: call   1e56680 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::~Allocator()@plt>
    0x260ba60: mov    rax,rbx
    0x260ba63: add    rsp,0x20
    0x260ba67: pop    rbx
    0x260ba68: pop    r14
    0x260ba6a: pop    r15
    0x260ba6c: ret
    0x260ba6d: mov    rbx,rax
    0x260ba70: lea    rdi,[rsp+0x10]
    0x260ba75: call   1f60d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::~shared_ptr()@plt>
    0x260ba7a: jmp    260ba7f
    0x260ba7c: mov    rbx,rax
    0x260ba7f: lea    rdi,[rsp+0x8]
    0x260ba84: call   1e56680 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::~Allocator()@plt>
    0x260ba89: mov    rdi,rbx
    0x260ba8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260b9f0";
}
// XP2 pending 0x260baa0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelNaturalWonder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260baa0: xor    eax,eax
    0x260baa2: cmp    QWORD PTR [rsi],0x0
    0x260baa6: sete   al
    0x260baa9: lea    eax,[rax+rax*4]
    0x260baac: ret
    */
    throw "TODO: reconstruct 0x260baa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>
// XP2 pending 0x260bdd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::EffectFactory() {
    /* XP2 assembly
    0x260bdd0: push   r14
    0x260bdd2: push   rbx
    0x260bdd3: push   rax
    0x260bdd4: mov    rbx,rdi
    0x260bdd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260bddc: mov    rax,QWORD PTR [rip+0x150fabd]        # 3b1b8a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>+0x788e8>
    0x260bde3: add    rax,0x10
    0x260bde7: mov    QWORD PTR [rbx],rax
    0x260bdea: lea    rdi,[rip+0x8076df]        # 2e134d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a20>
    0x260bdf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260bdf6: mov    DWORD PTR [rbx+0x8],eax
    0x260bdf9: add    rsp,0x8
    0x260bdfd: pop    rbx
    0x260bdfe: pop    r14
    0x260be00: ret
    0x260be01: mov    r14,rax
    0x260be04: mov    rdi,rbx
    0x260be07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260be0c: mov    rdi,r14
    0x260be0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260bdd0";
}
// XP2 pending 0x260bef0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::~EffectFactory() {
    /* XP2 assembly
    0x260bef0: push   rbx
    0x260bef1: mov    rbx,rdi
    0x260bef4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260bef9: mov    rdi,rbx
    0x260befc: pop    rbx
    0x260befd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260bef0";
}
// XP2 pending 0x260bf10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::GetTypeId() const {
    /* XP2 assembly
    0x260bf10: mov    eax,DWORD PTR [rdi+0x8]
    0x260bf13: ret
    */
    throw "TODO: reconstruct 0x260bf10";
}
// XP2 pending 0x260bf20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::GetTypeName() const {
    /* XP2 assembly
    0x260bf20: lea    rax,[rip+0x8075a9]        # 2e134d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a20>
    0x260bf27: ret
    */
    throw "TODO: reconstruct 0x260bf20";
}
// XP2 pending 0x260bf30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260bf30: ret
    */
    throw "TODO: reconstruct 0x260bf30";
}
// XP2 pending 0x260bf40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260bf40: mov    al,0x1
    0x260bf42: ret
    */
    throw "TODO: reconstruct 0x260bf40";
}
// XP2 pending 0x260bf50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260bf50: push   r15
    0x260bf52: push   r14
    0x260bf54: push   rbx
    0x260bf55: sub    rsp,0x20
    0x260bf59: mov    r14,rdx
    0x260bf5c: mov    rbx,rdi
    0x260bf5f: lea    r15,[rsp+0x8]
    0x260bf64: mov    rdi,r15
    0x260bf67: call   1e45ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::Allocator()@plt>
    0x260bf6c: lea    rdi,[rsp+0x10]
    0x260bf71: mov    rsi,r15
    0x260bf74: call   1ea7420 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace> const&)@plt>
    0x260bf79: mov    rdi,QWORD PTR [rsp+0x10]
    0x260bf7e: test   rdi,rdi
    0x260bf81: je     260bfa6
    0x260bf83: mov    rsi,r14
    0x260bf86: call   1f9c7d0 <GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260bf8b: mov    rax,QWORD PTR [rsp+0x10]
    0x260bf90: mov    QWORD PTR [rbx],rax
    0x260bf93: mov    rax,QWORD PTR [rsp+0x18]
    0x260bf98: mov    QWORD PTR [rbx+0x8],rax
    0x260bf9c: xorps  xmm0,xmm0
    0x260bf9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260bfa4: jmp    260bfac
    0x260bfa6: xorps  xmm0,xmm0
    0x260bfa9: movups XMMWORD PTR [rbx],xmm0
    0x260bfac: lea    rdi,[rsp+0x10]
    0x260bfb1: call   1f25580 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::~shared_ptr()@plt>
    0x260bfb6: lea    rdi,[rsp+0x8]
    0x260bfbb: call   1e6aa10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::~Allocator()@plt>
    0x260bfc0: mov    rax,rbx
    0x260bfc3: add    rsp,0x20
    0x260bfc7: pop    rbx
    0x260bfc8: pop    r14
    0x260bfca: pop    r15
    0x260bfcc: ret
    0x260bfcd: mov    rbx,rax
    0x260bfd0: lea    rdi,[rsp+0x10]
    0x260bfd5: call   1f25580 <std::__1::shared_ptr<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::~shared_ptr()@plt>
    0x260bfda: jmp    260bfdf
    0x260bfdc: mov    rbx,rax
    0x260bfdf: lea    rdi,[rsp+0x8]
    0x260bfe4: call   1e6aa10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::~Allocator()@plt>
    0x260bfe9: mov    rdi,rbx
    0x260bfec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260bf50";
}
// XP2 pending 0x260c000
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandTourismBombValueTargetPeace>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260c000: xor    eax,eax
    0x260c002: cmp    QWORD PTR [rsi],0x0
    0x260c006: sete   al
    0x260c009: lea    eax,[rax+rax*4]
    0x260c00c: ret
    */
    throw "TODO: reconstruct 0x260c000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>
// XP2 pending 0x260c330
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::EffectFactory() {
    /* XP2 assembly
    0x260c330: push   r14
    0x260c332: push   rbx
    0x260c333: push   rax
    0x260c334: mov    rbx,rdi
    0x260c337: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260c33c: mov    rax,QWORD PTR [rip+0x1504715]        # 3b10a58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>+0x6d9e0>
    0x260c343: add    rax,0x10
    0x260c347: mov    QWORD PTR [rbx],rax
    0x260c34a: lea    rdi,[rip+0x897643]        # 2ea3994 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe264>
    0x260c351: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260c356: mov    DWORD PTR [rbx+0x8],eax
    0x260c359: add    rsp,0x8
    0x260c35d: pop    rbx
    0x260c35e: pop    r14
    0x260c360: ret
    0x260c361: mov    r14,rax
    0x260c364: mov    rdi,rbx
    0x260c367: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260c36c: mov    rdi,r14
    0x260c36f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260c330";
}
// XP2 pending 0x260c450
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::~EffectFactory() {
    /* XP2 assembly
    0x260c450: push   rbx
    0x260c451: mov    rbx,rdi
    0x260c454: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260c459: mov    rdi,rbx
    0x260c45c: pop    rbx
    0x260c45d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260c450";
}
// XP2 pending 0x260c470
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::GetTypeId() const {
    /* XP2 assembly
    0x260c470: mov    eax,DWORD PTR [rdi+0x8]
    0x260c473: ret
    */
    throw "TODO: reconstruct 0x260c470";
}
// XP2 pending 0x260c480
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::GetTypeName() const {
    /* XP2 assembly
    0x260c480: lea    rax,[rip+0x89750d]        # 2ea3994 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe264>
    0x260c487: ret
    */
    throw "TODO: reconstruct 0x260c480";
}
// XP2 pending 0x260c490
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260c490: ret
    */
    throw "TODO: reconstruct 0x260c490";
}
// XP2 pending 0x260c4a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260c4a0: mov    al,0x1
    0x260c4a2: ret
    */
    throw "TODO: reconstruct 0x260c4a0";
}
// XP2 pending 0x260c4b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260c4b0: push   r15
    0x260c4b2: push   r14
    0x260c4b4: push   rbx
    0x260c4b5: sub    rsp,0x20
    0x260c4b9: mov    r14,rdx
    0x260c4bc: mov    rbx,rdi
    0x260c4bf: lea    r15,[rsp+0x8]
    0x260c4c4: mov    rdi,r15
    0x260c4c7: call   1f20930 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::Allocator()@plt>
    0x260c4cc: lea    rdi,[rsp+0x10]
    0x260c4d1: mov    rsi,r15
    0x260c4d4: call   1eab400 <std::__1::shared_ptr<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> std::__1::shared_ptr<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSettledForeignContinentUnitClass> const&)@plt>
    0x260c4d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260c4de: test   rdi,rdi
    0x260c4e1: je     260c506
    0x260c4e3: mov    rsi,r14
    0x260c4e6: call   1f8f6a0 <GameEffects::Effects::AdjustSettledForeignContinentUnitClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260c4eb: mov    rax,QWORD PTR [rsp+0x10]
    0x260c4f0: mov    QWORD PTR [rbx],rax
    0x260c4f3: mov    rax,QWORD PTR [rsp+0x18]
    0x260c4f8: mov    QWORD PTR [rbx+0x8],rax
    0x260c4fc: xorps  xmm0,xmm0
    0x260c4ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260c504: jmp    260c50c
    0x260c506: xorps  xmm0,xmm0
    0x260c509: movups XMMWORD PTR [rbx],xmm0
    0x260c50c: lea    rdi,[rsp+0x10]
    0x260c511: call   1f2aea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::~shared_ptr()@plt>
    0x260c516: lea    rdi,[rsp+0x8]
    0x260c51b: call   1ec5ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::~Allocator()@plt>
    0x260c520: mov    rax,rbx
    0x260c523: add    rsp,0x20
    0x260c527: pop    rbx
    0x260c528: pop    r14
    0x260c52a: pop    r15
    0x260c52c: ret
    0x260c52d: mov    rbx,rax
    0x260c530: lea    rdi,[rsp+0x10]
    0x260c535: call   1f2aea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::~shared_ptr()@plt>
    0x260c53a: jmp    260c53f
    0x260c53c: mov    rbx,rax
    0x260c53f: lea    rdi,[rsp+0x8]
    0x260c544: call   1ec5ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::~Allocator()@plt>
    0x260c549: mov    rdi,rbx
    0x260c54c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260c4b0";
}
// XP2 pending 0x260c560
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSettledForeignContinentUnitClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260c560: xor    eax,eax
    0x260c562: cmp    QWORD PTR [rsi],0x0
    0x260c566: sete   al
    0x260c569: lea    eax,[rax+rax*4]
    0x260c56c: ret
    */
    throw "TODO: reconstruct 0x260c560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>
// XP2 pending 0x24ab550
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::EffectFactory() {
    /* XP2 assembly
    0x24ab550: push   r14
    0x24ab552: push   rbx
    0x24ab553: push   rax
    0x24ab554: mov    rbx,rdi
    0x24ab557: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ab55c: mov    rax,QWORD PTR [rip+0x1661805]        # 3b0cd68 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>+0x90480>
    0x24ab563: add    rax,0x10
    0x24ab567: mov    QWORD PTR [rbx],rax
    0x24ab56a: lea    rdi,[rip+0x967a08]        # 2e12f79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14c9>
    0x24ab571: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ab576: mov    DWORD PTR [rbx+0x8],eax
    0x24ab579: add    rsp,0x8
    0x24ab57d: pop    rbx
    0x24ab57e: pop    r14
    0x24ab580: ret
    0x24ab581: mov    r14,rax
    0x24ab584: mov    rdi,rbx
    0x24ab587: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ab58c: mov    rdi,r14
    0x24ab58f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ab550";
}
// XP2 pending 0x24ab670
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24ab670: push   rbx
    0x24ab671: mov    rbx,rdi
    0x24ab674: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ab679: mov    rdi,rbx
    0x24ab67c: pop    rbx
    0x24ab67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ab670";
}
// XP2 pending 0x24ab690
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24ab690: mov    eax,DWORD PTR [rdi+0x8]
    0x24ab693: ret
    */
    throw "TODO: reconstruct 0x24ab690";
}
// XP2 pending 0x24ab6a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24ab6a0: lea    rax,[rip+0x9678d2]        # 2e12f79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14c9>
    0x24ab6a7: ret
    */
    throw "TODO: reconstruct 0x24ab6a0";
}
// XP2 pending 0x24ab6b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ab6b0: ret
    */
    throw "TODO: reconstruct 0x24ab6b0";
}
// XP2 pending 0x24ab6c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ab6c0: mov    al,0x1
    0x24ab6c2: ret
    */
    throw "TODO: reconstruct 0x24ab6c0";
}
// XP2 pending 0x24ab6d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ab6d0: push   r15
    0x24ab6d2: push   r14
    0x24ab6d4: push   rbx
    0x24ab6d5: sub    rsp,0x20
    0x24ab6d9: mov    r14,rdx
    0x24ab6dc: mov    rbx,rdi
    0x24ab6df: lea    r15,[rsp+0x8]
    0x24ab6e4: mov    rdi,r15
    0x24ab6e7: call   1f18a70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::Allocator()@plt>
    0x24ab6ec: lea    rdi,[rsp+0x10]
    0x24ab6f1: mov    rsi,r15
    0x24ab6f4: call   1ee7740 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpaceRaceProjectsProduction> const&)@plt>
    0x24ab6f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ab6fe: test   rdi,rdi
    0x24ab701: je     24ab726
    0x24ab703: mov    rsi,r14
    0x24ab706: call   1f88f10 <GameEffects::Effects::AdjustSpaceRaceProjectsProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ab70b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ab710: mov    QWORD PTR [rbx],rax
    0x24ab713: mov    rax,QWORD PTR [rsp+0x18]
    0x24ab718: mov    QWORD PTR [rbx+0x8],rax
    0x24ab71c: xorps  xmm0,xmm0
    0x24ab71f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ab724: jmp    24ab72c
    0x24ab726: xorps  xmm0,xmm0
    0x24ab729: movups XMMWORD PTR [rbx],xmm0
    0x24ab72c: lea    rdi,[rsp+0x10]
    0x24ab731: call   1e09290 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::~shared_ptr()@plt>
    0x24ab736: lea    rdi,[rsp+0x8]
    0x24ab73b: call   1e65c50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::~Allocator()@plt>
    0x24ab740: mov    rax,rbx
    0x24ab743: add    rsp,0x20
    0x24ab747: pop    rbx
    0x24ab748: pop    r14
    0x24ab74a: pop    r15
    0x24ab74c: ret
    0x24ab74d: mov    rbx,rax
    0x24ab750: lea    rdi,[rsp+0x10]
    0x24ab755: call   1e09290 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::~shared_ptr()@plt>
    0x24ab75a: jmp    24ab75f
    0x24ab75c: mov    rbx,rax
    0x24ab75f: lea    rdi,[rsp+0x8]
    0x24ab764: call   1e65c50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::~Allocator()@plt>
    0x24ab769: mov    rdi,rbx
    0x24ab76c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ab6d0";
}
// XP2 pending 0x24ab780
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpaceRaceProjectsProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ab780: xor    eax,eax
    0x24ab782: cmp    QWORD PTR [rsi],0x0
    0x24ab786: sete   al
    0x24ab789: lea    eax,[rax+rax*4]
    0x24ab78c: ret
    */
    throw "TODO: reconstruct 0x24ab780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>
// XP2 pending 0x260c890
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::EffectFactory() {
    /* XP2 assembly
    0x260c890: push   r14
    0x260c892: push   rbx
    0x260c893: push   rax
    0x260c894: mov    rbx,rdi
    0x260c897: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260c89c: mov    rax,QWORD PTR [rip+0x14fcc25]        # 3b094c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>+0x66390>
    0x260c8a3: add    rax,0x10
    0x260c8a7: mov    QWORD PTR [rbx],rax
    0x260c8aa: lea    rdi,[rip+0x89710f]        # 2ea39c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe290>
    0x260c8b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260c8b6: mov    DWORD PTR [rbx+0x8],eax
    0x260c8b9: add    rsp,0x8
    0x260c8bd: pop    rbx
    0x260c8be: pop    r14
    0x260c8c0: ret
    0x260c8c1: mov    r14,rax
    0x260c8c4: mov    rdi,rbx
    0x260c8c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260c8cc: mov    rdi,r14
    0x260c8cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260c890";
}
// XP2 pending 0x260c9b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::~EffectFactory() {
    /* XP2 assembly
    0x260c9b0: push   rbx
    0x260c9b1: mov    rbx,rdi
    0x260c9b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260c9b9: mov    rdi,rbx
    0x260c9bc: pop    rbx
    0x260c9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260c9b0";
}
// XP2 pending 0x260c9d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::GetTypeId() const {
    /* XP2 assembly
    0x260c9d0: mov    eax,DWORD PTR [rdi+0x8]
    0x260c9d3: ret
    */
    throw "TODO: reconstruct 0x260c9d0";
}
// XP2 pending 0x260c9e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::GetTypeName() const {
    /* XP2 assembly
    0x260c9e0: lea    rax,[rip+0x896fd9]        # 2ea39c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe290>
    0x260c9e7: ret
    */
    throw "TODO: reconstruct 0x260c9e0";
}
// XP2 pending 0x260c9f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260c9f0: ret
    */
    throw "TODO: reconstruct 0x260c9f0";
}
// XP2 pending 0x260ca00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260ca00: mov    al,0x1
    0x260ca02: ret
    */
    throw "TODO: reconstruct 0x260ca00";
}
// XP2 pending 0x260ca10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260ca10: push   r15
    0x260ca12: push   r14
    0x260ca14: push   rbx
    0x260ca15: sub    rsp,0x20
    0x260ca19: mov    r14,rdx
    0x260ca1c: mov    rbx,rdi
    0x260ca1f: lea    r15,[rsp+0x8]
    0x260ca24: mov    rdi,r15
    0x260ca27: call   1e14000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::Allocator()@plt>
    0x260ca2c: lea    rdi,[rsp+0x10]
    0x260ca31: mov    rsi,r15
    0x260ca34: call   1ec30f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost> const&)@plt>
    0x260ca39: mov    rdi,QWORD PTR [rsp+0x10]
    0x260ca3e: test   rdi,rdi
    0x260ca41: je     260ca66
    0x260ca43: mov    rsi,r14
    0x260ca46: call   1ef7950 <GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260ca4b: mov    rax,QWORD PTR [rsp+0x10]
    0x260ca50: mov    QWORD PTR [rbx],rax
    0x260ca53: mov    rax,QWORD PTR [rsp+0x18]
    0x260ca58: mov    QWORD PTR [rbx+0x8],rax
    0x260ca5c: xorps  xmm0,xmm0
    0x260ca5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260ca64: jmp    260ca6c
    0x260ca66: xorps  xmm0,xmm0
    0x260ca69: movups XMMWORD PTR [rbx],xmm0
    0x260ca6c: lea    rdi,[rsp+0x10]
    0x260ca71: call   1e74890 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::~shared_ptr()@plt>
    0x260ca76: lea    rdi,[rsp+0x8]
    0x260ca7b: call   1fb13f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::~Allocator()@plt>
    0x260ca80: mov    rax,rbx
    0x260ca83: add    rsp,0x20
    0x260ca87: pop    rbx
    0x260ca88: pop    r14
    0x260ca8a: pop    r15
    0x260ca8c: ret
    0x260ca8d: mov    rbx,rax
    0x260ca90: lea    rdi,[rsp+0x10]
    0x260ca95: call   1e74890 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::~shared_ptr()@plt>
    0x260ca9a: jmp    260ca9f
    0x260ca9c: mov    rbx,rax
    0x260ca9f: lea    rdi,[rsp+0x8]
    0x260caa4: call   1fb13f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::~Allocator()@plt>
    0x260caa9: mov    rdi,rbx
    0x260caac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260ca10";
}
// XP2 pending 0x260cac0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260cac0: xor    eax,eax
    0x260cac2: cmp    QWORD PTR [rsi],0x0
    0x260cac6: sete   al
    0x260cac9: lea    eax,[rax+rax*4]
    0x260cacc: ret
    */
    throw "TODO: reconstruct 0x260cac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>
// XP2 pending 0x260cdf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::EffectFactory() {
    /* XP2 assembly
    0x260cdf0: push   r14
    0x260cdf2: push   rbx
    0x260cdf3: push   rax
    0x260cdf4: mov    rbx,rdi
    0x260cdf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260cdfc: mov    rax,QWORD PTR [rip+0x150540d]        # 3b12210 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>+0x6f018>
    0x260ce03: add    rax,0x10
    0x260ce07: mov    QWORD PTR [rbx],rax
    0x260ce0a: lea    rdi,[rip+0x896be6]        # 2ea39f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe2c7>
    0x260ce11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260ce16: mov    DWORD PTR [rbx+0x8],eax
    0x260ce19: add    rsp,0x8
    0x260ce1d: pop    rbx
    0x260ce1e: pop    r14
    0x260ce20: ret
    0x260ce21: mov    r14,rax
    0x260ce24: mov    rdi,rbx
    0x260ce27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260ce2c: mov    rdi,r14
    0x260ce2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260cdf0";
}
// XP2 pending 0x260cf10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::~EffectFactory() {
    /* XP2 assembly
    0x260cf10: push   rbx
    0x260cf11: mov    rbx,rdi
    0x260cf14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260cf19: mov    rdi,rbx
    0x260cf1c: pop    rbx
    0x260cf1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260cf10";
}
// XP2 pending 0x260cf30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::GetTypeId() const {
    /* XP2 assembly
    0x260cf30: mov    eax,DWORD PTR [rdi+0x8]
    0x260cf33: ret
    */
    throw "TODO: reconstruct 0x260cf30";
}
// XP2 pending 0x260cf40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::GetTypeName() const {
    /* XP2 assembly
    0x260cf40: lea    rax,[rip+0x896ab0]        # 2ea39f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe2c7>
    0x260cf47: ret
    */
    throw "TODO: reconstruct 0x260cf40";
}
// XP2 pending 0x260cf50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260cf50: ret
    */
    throw "TODO: reconstruct 0x260cf50";
}
// XP2 pending 0x260cf60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260cf60: mov    al,0x1
    0x260cf62: ret
    */
    throw "TODO: reconstruct 0x260cf60";
}
// XP2 pending 0x260cf70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260cf70: push   r15
    0x260cf72: push   r14
    0x260cf74: push   rbx
    0x260cf75: sub    rsp,0x20
    0x260cf79: mov    r14,rdx
    0x260cf7c: mov    rbx,rdi
    0x260cf7f: lea    r15,[rsp+0x8]
    0x260cf84: mov    rdi,r15
    0x260cf87: call   1e3a5e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::Allocator()@plt>
    0x260cf8c: lea    rdi,[rsp+0x10]
    0x260cf91: mov    rsi,r15
    0x260cf94: call   1e5baa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyEntireCity> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyEntireCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyEntireCity> const&)@plt>
    0x260cf99: mov    rdi,QWORD PTR [rsp+0x10]
    0x260cf9e: test   rdi,rdi
    0x260cfa1: je     260cfc6
    0x260cfa3: mov    rsi,r14
    0x260cfa6: call   1e641a0 <GameEffects::Effects::AdjustSpyCounterspyEntireCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260cfab: mov    rax,QWORD PTR [rsp+0x10]
    0x260cfb0: mov    QWORD PTR [rbx],rax
    0x260cfb3: mov    rax,QWORD PTR [rsp+0x18]
    0x260cfb8: mov    QWORD PTR [rbx+0x8],rax
    0x260cfbc: xorps  xmm0,xmm0
    0x260cfbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260cfc4: jmp    260cfcc
    0x260cfc6: xorps  xmm0,xmm0
    0x260cfc9: movups XMMWORD PTR [rbx],xmm0
    0x260cfcc: lea    rdi,[rsp+0x10]
    0x260cfd1: call   1f16280 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::~shared_ptr()@plt>
    0x260cfd6: lea    rdi,[rsp+0x8]
    0x260cfdb: call   1fb8600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::~Allocator()@plt>
    0x260cfe0: mov    rax,rbx
    0x260cfe3: add    rsp,0x20
    0x260cfe7: pop    rbx
    0x260cfe8: pop    r14
    0x260cfea: pop    r15
    0x260cfec: ret
    0x260cfed: mov    rbx,rax
    0x260cff0: lea    rdi,[rsp+0x10]
    0x260cff5: call   1f16280 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::~shared_ptr()@plt>
    0x260cffa: jmp    260cfff
    0x260cffc: mov    rbx,rax
    0x260cfff: lea    rdi,[rsp+0x8]
    0x260d004: call   1fb8600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::~Allocator()@plt>
    0x260d009: mov    rdi,rbx
    0x260d00c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260cf70";
}
// XP2 pending 0x260d020
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260d020: xor    eax,eax
    0x260d022: cmp    QWORD PTR [rsi],0x0
    0x260d026: sete   al
    0x260d029: lea    eax,[rax+rax*4]
    0x260d02c: ret
    */
    throw "TODO: reconstruct 0x260d020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>
// XP2 pending 0x24abab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::EffectFactory() {
    /* XP2 assembly
    0x24abab0: push   r14
    0x24abab2: push   rbx
    0x24abab3: push   rax
    0x24abab4: mov    rbx,rdi
    0x24abab7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ababc: mov    rax,QWORD PTR [rip+0x166e0ad]        # 3b19b70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>+0x9d1c8>
    0x24abac3: add    rax,0x10
    0x24abac7: mov    QWORD PTR [rbx],rax
    0x24abaca: lea    rdi,[rip+0x9ecde0]        # 2e988b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3181>
    0x24abad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24abad6: mov    DWORD PTR [rbx+0x8],eax
    0x24abad9: add    rsp,0x8
    0x24abadd: pop    rbx
    0x24abade: pop    r14
    0x24abae0: ret
    0x24abae1: mov    r14,rax
    0x24abae4: mov    rdi,rbx
    0x24abae7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24abaec: mov    rdi,r14
    0x24abaef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24abab0";
}
// XP2 pending 0x24abbd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::~EffectFactory() {
    /* XP2 assembly
    0x24abbd0: push   rbx
    0x24abbd1: mov    rbx,rdi
    0x24abbd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24abbd9: mov    rdi,rbx
    0x24abbdc: pop    rbx
    0x24abbdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24abbd0";
}
// XP2 pending 0x24abbf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::GetTypeId() const {
    /* XP2 assembly
    0x24abbf0: mov    eax,DWORD PTR [rdi+0x8]
    0x24abbf3: ret
    */
    throw "TODO: reconstruct 0x24abbf0";
}
// XP2 pending 0x24abc00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::GetTypeName() const {
    /* XP2 assembly
    0x24abc00: lea    rax,[rip+0x9eccaa]        # 2e988b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3181>
    0x24abc07: ret
    */
    throw "TODO: reconstruct 0x24abc00";
}
// XP2 pending 0x24abc10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24abc10: ret
    */
    throw "TODO: reconstruct 0x24abc10";
}
// XP2 pending 0x24abc20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24abc20: mov    al,0x1
    0x24abc22: ret
    */
    throw "TODO: reconstruct 0x24abc20";
}
// XP2 pending 0x24abc30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24abc30: push   r15
    0x24abc32: push   r14
    0x24abc34: push   rbx
    0x24abc35: sub    rsp,0x20
    0x24abc39: mov    r14,rdx
    0x24abc3c: mov    rbx,rdi
    0x24abc3f: lea    r15,[rsp+0x8]
    0x24abc44: mov    rdi,r15
    0x24abc47: call   1f502e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyEstablishTime>::Allocator()@plt>
    0x24abc4c: lea    rdi,[rsp+0x10]
    0x24abc51: mov    rsi,r15
    0x24abc54: call   1f66fc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyEstablishTime> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyEstablishTime>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyEstablishTime>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyEstablishTime> const&)@plt>
    0x24abc59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24abc5e: test   rdi,rdi
    0x24abc61: je     24abc86
    0x24abc63: mov    rsi,r14
    0x24abc66: call   1f75bd0 <GameEffects::Effects::AdjustSpyEstablishTime::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24abc6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24abc70: mov    QWORD PTR [rbx],rax
    0x24abc73: mov    rax,QWORD PTR [rsp+0x18]
    0x24abc78: mov    QWORD PTR [rbx+0x8],rax
    0x24abc7c: xorps  xmm0,xmm0
    0x24abc7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24abc84: jmp    24abc8c
    0x24abc86: xorps  xmm0,xmm0
    0x24abc89: movups XMMWORD PTR [rbx],xmm0
    0x24abc8c: lea    rdi,[rsp+0x10]
    0x24abc91: call   1f9f5d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyEstablishTime>::~shared_ptr()@plt>
    0x24abc96: lea    rdi,[rsp+0x8]
    0x24abc9b: call   1ef6f20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyEstablishTime>::~Allocator()@plt>
    0x24abca0: mov    rax,rbx
    0x24abca3: add    rsp,0x20
    0x24abca7: pop    rbx
    0x24abca8: pop    r14
    0x24abcaa: pop    r15
    0x24abcac: ret
    0x24abcad: mov    rbx,rax
    0x24abcb0: lea    rdi,[rsp+0x10]
    0x24abcb5: call   1f9f5d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyEstablishTime>::~shared_ptr()@plt>
    0x24abcba: jmp    24abcbf
    0x24abcbc: mov    rbx,rax
    0x24abcbf: lea    rdi,[rsp+0x8]
    0x24abcc4: call   1ef6f20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyEstablishTime>::~Allocator()@plt>
    0x24abcc9: mov    rdi,rbx
    0x24abccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24abc30";
}
// XP2 pending 0x24abce0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24abce0: xor    eax,eax
    0x24abce2: cmp    QWORD PTR [rsi],0x0
    0x24abce6: sete   al
    0x24abce9: lea    eax,[rax+rax*4]
    0x24abcec: ret
    */
    throw "TODO: reconstruct 0x24abce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>
// XP2 pending 0x2591d80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::EffectFactory() {
    /* XP2 assembly
    0x2591d80: push   r14
    0x2591d82: push   rbx
    0x2591d83: push   rax
    0x2591d84: mov    rbx,rdi
    0x2591d87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2591d8c: mov    rax,QWORD PTR [rip+0x15856fd]        # 3b17490 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>+0x81aa8>
    0x2591d93: add    rax,0x10
    0x2591d97: mov    QWORD PTR [rbx],rax
    0x2591d9a: lea    rdi,[rip+0x90cfc3]        # 2e9ed64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9634>
    0x2591da1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2591da6: mov    DWORD PTR [rbx+0x8],eax
    0x2591da9: add    rsp,0x8
    0x2591dad: pop    rbx
    0x2591dae: pop    r14
    0x2591db0: ret
    0x2591db1: mov    r14,rax
    0x2591db4: mov    rdi,rbx
    0x2591db7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2591dbc: mov    rdi,r14
    0x2591dbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2591d80";
}
// XP2 pending 0x2591ea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::~EffectFactory() {
    /* XP2 assembly
    0x2591ea0: push   rbx
    0x2591ea1: mov    rbx,rdi
    0x2591ea4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2591ea9: mov    rdi,rbx
    0x2591eac: pop    rbx
    0x2591ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2591ea0";
}
// XP2 pending 0x2591ec0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::GetTypeId() const {
    /* XP2 assembly
    0x2591ec0: mov    eax,DWORD PTR [rdi+0x8]
    0x2591ec3: ret
    */
    throw "TODO: reconstruct 0x2591ec0";
}
// XP2 pending 0x2591ed0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::GetTypeName() const {
    /* XP2 assembly
    0x2591ed0: lea    rax,[rip+0x90ce8d]        # 2e9ed64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9634>
    0x2591ed7: ret
    */
    throw "TODO: reconstruct 0x2591ed0";
}
// XP2 pending 0x2591ee0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2591ee0: ret
    */
    throw "TODO: reconstruct 0x2591ee0";
}
// XP2 pending 0x2591ef0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2591ef0: mov    al,0x1
    0x2591ef2: ret
    */
    throw "TODO: reconstruct 0x2591ef0";
}
// XP2 pending 0x2591f00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2591f00: push   r15
    0x2591f02: push   r14
    0x2591f04: push   rbx
    0x2591f05: sub    rsp,0x20
    0x2591f09: mov    r14,rdx
    0x2591f0c: mov    rbx,rdi
    0x2591f0f: lea    r15,[rsp+0x8]
    0x2591f14: mov    rdi,r15
    0x2591f17: call   1f8dcc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::Allocator()@plt>
    0x2591f1c: lea    rdi,[rsp+0x10]
    0x2591f21: mov    rsi,r15
    0x2591f24: call   1ef58a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOffensiveOperationTime> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOffensiveOperationTime>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOffensiveOperationTime> const&)@plt>
    0x2591f29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2591f2e: test   rdi,rdi
    0x2591f31: je     2591f56
    0x2591f33: mov    rsi,r14
    0x2591f36: call   1e33b70 <GameEffects::Effects::AdjustSpyOffensiveOperationTime::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2591f3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2591f40: mov    QWORD PTR [rbx],rax
    0x2591f43: mov    rax,QWORD PTR [rsp+0x18]
    0x2591f48: mov    QWORD PTR [rbx+0x8],rax
    0x2591f4c: xorps  xmm0,xmm0
    0x2591f4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2591f54: jmp    2591f5c
    0x2591f56: xorps  xmm0,xmm0
    0x2591f59: movups XMMWORD PTR [rbx],xmm0
    0x2591f5c: lea    rdi,[rsp+0x10]
    0x2591f61: call   1e64f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::~shared_ptr()@plt>
    0x2591f66: lea    rdi,[rsp+0x8]
    0x2591f6b: call   1f6a650 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::~Allocator()@plt>
    0x2591f70: mov    rax,rbx
    0x2591f73: add    rsp,0x20
    0x2591f77: pop    rbx
    0x2591f78: pop    r14
    0x2591f7a: pop    r15
    0x2591f7c: ret
    0x2591f7d: mov    rbx,rax
    0x2591f80: lea    rdi,[rsp+0x10]
    0x2591f85: call   1e64f80 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::~shared_ptr()@plt>
    0x2591f8a: jmp    2591f8f
    0x2591f8c: mov    rbx,rax
    0x2591f8f: lea    rdi,[rsp+0x8]
    0x2591f94: call   1f6a650 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::~Allocator()@plt>
    0x2591f99: mov    rdi,rbx
    0x2591f9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2591f00";
}
// XP2 pending 0x2591fb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2591fb0: xor    eax,eax
    0x2591fb2: cmp    QWORD PTR [rsi],0x0
    0x2591fb6: sete   al
    0x2591fb9: lea    eax,[rax+rax*4]
    0x2591fbc: ret
    */
    throw "TODO: reconstruct 0x2591fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>
// XP2 pending 0x24ac010
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::EffectFactory() {
    /* XP2 assembly
    0x24ac010: push   r14
    0x24ac012: push   rbx
    0x24ac013: push   rax
    0x24ac014: mov    rbx,rdi
    0x24ac017: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ac01c: mov    rax,QWORD PTR [rip+0x1660a6d]        # 3b0ca90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>+0x90028>
    0x24ac023: add    rax,0x10
    0x24ac027: mov    QWORD PTR [rbx],rax
    0x24ac02a: lea    rdi,[rip+0x9ec8a6]        # 2e988d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31a7>
    0x24ac031: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ac036: mov    DWORD PTR [rbx+0x8],eax
    0x24ac039: add    rsp,0x8
    0x24ac03d: pop    rbx
    0x24ac03e: pop    r14
    0x24ac040: ret
    0x24ac041: mov    r14,rax
    0x24ac044: mov    rdi,rbx
    0x24ac047: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ac04c: mov    rdi,r14
    0x24ac04f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ac010";
}
// XP2 pending 0x24ac130
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::~EffectFactory() {
    /* XP2 assembly
    0x24ac130: push   rbx
    0x24ac131: mov    rbx,rdi
    0x24ac134: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ac139: mov    rdi,rbx
    0x24ac13c: pop    rbx
    0x24ac13d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ac130";
}
// XP2 pending 0x24ac150
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::GetTypeId() const {
    /* XP2 assembly
    0x24ac150: mov    eax,DWORD PTR [rdi+0x8]
    0x24ac153: ret
    */
    throw "TODO: reconstruct 0x24ac150";
}
// XP2 pending 0x24ac160
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::GetTypeName() const {
    /* XP2 assembly
    0x24ac160: lea    rax,[rip+0x9ec770]        # 2e988d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31a7>
    0x24ac167: ret
    */
    throw "TODO: reconstruct 0x24ac160";
}
// XP2 pending 0x24ac170
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ac170: ret
    */
    throw "TODO: reconstruct 0x24ac170";
}
// XP2 pending 0x24ac180
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ac180: mov    al,0x1
    0x24ac182: ret
    */
    throw "TODO: reconstruct 0x24ac180";
}
// XP2 pending 0x24ac190
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ac190: push   r15
    0x24ac192: push   r14
    0x24ac194: push   rbx
    0x24ac195: sub    rsp,0x20
    0x24ac199: mov    r14,rdx
    0x24ac19c: mov    rbx,rdi
    0x24ac19f: lea    r15,[rsp+0x8]
    0x24ac1a4: mov    rdi,r15
    0x24ac1a7: call   1eb11b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationChance>::Allocator()@plt>
    0x24ac1ac: lea    rdi,[rsp+0x10]
    0x24ac1b1: mov    rsi,r15
    0x24ac1b4: call   1e30b70 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationChance> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationChance>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationChance>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationChance> const&)@plt>
    0x24ac1b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ac1be: test   rdi,rdi
    0x24ac1c1: je     24ac1e6
    0x24ac1c3: mov    rsi,r14
    0x24ac1c6: call   1ebb260 <GameEffects::Effects::AdjustSpyOperationChance::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ac1cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ac1d0: mov    QWORD PTR [rbx],rax
    0x24ac1d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ac1d8: mov    QWORD PTR [rbx+0x8],rax
    0x24ac1dc: xorps  xmm0,xmm0
    0x24ac1df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ac1e4: jmp    24ac1ec
    0x24ac1e6: xorps  xmm0,xmm0
    0x24ac1e9: movups XMMWORD PTR [rbx],xmm0
    0x24ac1ec: lea    rdi,[rsp+0x10]
    0x24ac1f1: call   1ee3760 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationChance>::~shared_ptr()@plt>
    0x24ac1f6: lea    rdi,[rsp+0x8]
    0x24ac1fb: call   1f1e350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationChance>::~Allocator()@plt>
    0x24ac200: mov    rax,rbx
    0x24ac203: add    rsp,0x20
    0x24ac207: pop    rbx
    0x24ac208: pop    r14
    0x24ac20a: pop    r15
    0x24ac20c: ret
    0x24ac20d: mov    rbx,rax
    0x24ac210: lea    rdi,[rsp+0x10]
    0x24ac215: call   1ee3760 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationChance>::~shared_ptr()@plt>
    0x24ac21a: jmp    24ac21f
    0x24ac21c: mov    rbx,rax
    0x24ac21f: lea    rdi,[rsp+0x8]
    0x24ac224: call   1f1e350 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationChance>::~Allocator()@plt>
    0x24ac229: mov    rdi,rbx
    0x24ac22c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ac190";
}
// XP2 pending 0x24ac240
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ac240: xor    eax,eax
    0x24ac242: cmp    QWORD PTR [rsi],0x0
    0x24ac246: sete   al
    0x24ac249: lea    eax,[rax+rax*4]
    0x24ac24c: ret
    */
    throw "TODO: reconstruct 0x24ac240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>
// XP2 pending 0x24ac570
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::EffectFactory() {
    /* XP2 assembly
    0x24ac570: push   r14
    0x24ac572: push   rbx
    0x24ac573: push   rax
    0x24ac574: mov    rbx,rdi
    0x24ac577: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ac57c: mov    rax,QWORD PTR [rip+0x165e29d]        # 3b0a820 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>+0x8dcf8>
    0x24ac583: add    rax,0x10
    0x24ac587: mov    QWORD PTR [rbx],rax
    0x24ac58a: lea    rdi,[rip+0x966dcc]        # 2e1335d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18ad>
    0x24ac591: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ac596: mov    DWORD PTR [rbx+0x8],eax
    0x24ac599: add    rsp,0x8
    0x24ac59d: pop    rbx
    0x24ac59e: pop    r14
    0x24ac5a0: ret
    0x24ac5a1: mov    r14,rax
    0x24ac5a4: mov    rdi,rbx
    0x24ac5a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ac5ac: mov    rdi,r14
    0x24ac5af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ac570";
}
// XP2 pending 0x24ac690
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::~EffectFactory() {
    /* XP2 assembly
    0x24ac690: push   rbx
    0x24ac691: mov    rbx,rdi
    0x24ac694: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ac699: mov    rdi,rbx
    0x24ac69c: pop    rbx
    0x24ac69d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ac690";
}
// XP2 pending 0x24ac6b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::GetTypeId() const {
    /* XP2 assembly
    0x24ac6b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ac6b3: ret
    */
    throw "TODO: reconstruct 0x24ac6b0";
}
// XP2 pending 0x24ac6c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::GetTypeName() const {
    /* XP2 assembly
    0x24ac6c0: lea    rax,[rip+0x966c96]        # 2e1335d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18ad>
    0x24ac6c7: ret
    */
    throw "TODO: reconstruct 0x24ac6c0";
}
// XP2 pending 0x24ac6d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ac6d0: ret
    */
    throw "TODO: reconstruct 0x24ac6d0";
}
// XP2 pending 0x24ac6e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ac6e0: mov    al,0x1
    0x24ac6e2: ret
    */
    throw "TODO: reconstruct 0x24ac6e0";
}
// XP2 pending 0x24ac6f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ac6f0: push   r15
    0x24ac6f2: push   r14
    0x24ac6f4: push   rbx
    0x24ac6f5: sub    rsp,0x20
    0x24ac6f9: mov    r14,rdx
    0x24ac6fc: mov    rbx,rdi
    0x24ac6ff: lea    r15,[rsp+0x8]
    0x24ac704: mov    rdi,r15
    0x24ac707: call   1e3dcd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationTime>::Allocator()@plt>
    0x24ac70c: lea    rdi,[rsp+0x10]
    0x24ac711: mov    rsi,r15
    0x24ac714: call   1eb85b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationTime> std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationTime>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationTime>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationTime> const&)@plt>
    0x24ac719: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ac71e: test   rdi,rdi
    0x24ac721: je     24ac746
    0x24ac723: mov    rsi,r14
    0x24ac726: call   1ec6bf0 <GameEffects::Effects::AdjustSpyOperationTime::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ac72b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ac730: mov    QWORD PTR [rbx],rax
    0x24ac733: mov    rax,QWORD PTR [rsp+0x18]
    0x24ac738: mov    QWORD PTR [rbx+0x8],rax
    0x24ac73c: xorps  xmm0,xmm0
    0x24ac73f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ac744: jmp    24ac74c
    0x24ac746: xorps  xmm0,xmm0
    0x24ac749: movups XMMWORD PTR [rbx],xmm0
    0x24ac74c: lea    rdi,[rsp+0x10]
    0x24ac751: call   1f69980 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationTime>::~shared_ptr()@plt>
    0x24ac756: lea    rdi,[rsp+0x8]
    0x24ac75b: call   1edb970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationTime>::~Allocator()@plt>
    0x24ac760: mov    rax,rbx
    0x24ac763: add    rsp,0x20
    0x24ac767: pop    rbx
    0x24ac768: pop    r14
    0x24ac76a: pop    r15
    0x24ac76c: ret
    0x24ac76d: mov    rbx,rax
    0x24ac770: lea    rdi,[rsp+0x10]
    0x24ac775: call   1f69980 <std::__1::shared_ptr<GameEffects::Effects::AdjustSpyOperationTime>::~shared_ptr()@plt>
    0x24ac77a: jmp    24ac77f
    0x24ac77c: mov    rbx,rax
    0x24ac77f: lea    rdi,[rsp+0x8]
    0x24ac784: call   1edb970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustSpyOperationTime>::~Allocator()@plt>
    0x24ac789: mov    rdi,rbx
    0x24ac78c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ac6f0";
}
// XP2 pending 0x24ac7a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ac7a0: xor    eax,eax
    0x24ac7a2: cmp    QWORD PTR [rsi],0x0
    0x24ac7a6: sete   al
    0x24ac7a9: lea    eax,[rax+rax*4]
    0x24ac7ac: ret
    */
    throw "TODO: reconstruct 0x24ac7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>
// XP2 pending 0x24acad0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::EffectFactory() {
    /* XP2 assembly
    0x24acad0: push   r14
    0x24acad2: push   rbx
    0x24acad3: push   rax
    0x24acad4: mov    rbx,rdi
    0x24acad7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24acadc: mov    rax,QWORD PTR [rip+0x165cdad]        # 3b09890 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>+0x8cca8>
    0x24acae3: add    rax,0x10
    0x24acae7: mov    QWORD PTR [rbx],rax
    0x24acaea: lea    rdi,[rip+0x965828]        # 2e12319 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x869>
    0x24acaf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24acaf6: mov    DWORD PTR [rbx+0x8],eax
    0x24acaf9: add    rsp,0x8
    0x24acafd: pop    rbx
    0x24acafe: pop    r14
    0x24acb00: ret
    0x24acb01: mov    r14,rax
    0x24acb04: mov    rdi,rbx
    0x24acb07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24acb0c: mov    rdi,r14
    0x24acb0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24acad0";
}
// XP2 pending 0x24acbf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::~EffectFactory() {
    /* XP2 assembly
    0x24acbf0: push   rbx
    0x24acbf1: mov    rbx,rdi
    0x24acbf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24acbf9: mov    rdi,rbx
    0x24acbfc: pop    rbx
    0x24acbfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24acbf0";
}
// XP2 pending 0x24acc10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::GetTypeId() const {
    /* XP2 assembly
    0x24acc10: mov    eax,DWORD PTR [rdi+0x8]
    0x24acc13: ret
    */
    throw "TODO: reconstruct 0x24acc10";
}
// XP2 pending 0x24acc20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::GetTypeName() const {
    /* XP2 assembly
    0x24acc20: lea    rax,[rip+0x9656f2]        # 2e12319 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x869>
    0x24acc27: ret
    */
    throw "TODO: reconstruct 0x24acc20";
}
// XP2 pending 0x24acc30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24acc30: ret
    */
    throw "TODO: reconstruct 0x24acc30";
}
// XP2 pending 0x24acc40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24acc40: mov    al,0x1
    0x24acc42: ret
    */
    throw "TODO: reconstruct 0x24acc40";
}
// XP2 pending 0x24acc50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24acc50: push   r15
    0x24acc52: push   r14
    0x24acc54: push   rbx
    0x24acc55: sub    rsp,0x20
    0x24acc59: mov    r14,rdx
    0x24acc5c: mov    rbx,rdi
    0x24acc5f: lea    r15,[rsp+0x8]
    0x24acc64: mov    rdi,r15
    0x24acc67: call   1e4df80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTechnologyBoost>::Allocator()@plt>
    0x24acc6c: lea    rdi,[rsp+0x10]
    0x24acc71: mov    rsi,r15
    0x24acc74: call   1eb5f60 <std::__1::shared_ptr<GameEffects::Effects::AdjustTechnologyBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustTechnologyBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTechnologyBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTechnologyBoost> const&)@plt>
    0x24acc79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24acc7e: test   rdi,rdi
    0x24acc81: je     24acca6
    0x24acc83: mov    rsi,r14
    0x24acc86: call   1f4d210 <GameEffects::Effects::AdjustTechnologyBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24acc8b: mov    rax,QWORD PTR [rsp+0x10]
    0x24acc90: mov    QWORD PTR [rbx],rax
    0x24acc93: mov    rax,QWORD PTR [rsp+0x18]
    0x24acc98: mov    QWORD PTR [rbx+0x8],rax
    0x24acc9c: xorps  xmm0,xmm0
    0x24acc9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24acca4: jmp    24accac
    0x24acca6: xorps  xmm0,xmm0
    0x24acca9: movups XMMWORD PTR [rbx],xmm0
    0x24accac: lea    rdi,[rsp+0x10]
    0x24accb1: call   1ed9ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTechnologyBoost>::~shared_ptr()@plt>
    0x24accb6: lea    rdi,[rsp+0x8]
    0x24accbb: call   1e978a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTechnologyBoost>::~Allocator()@plt>
    0x24accc0: mov    rax,rbx
    0x24accc3: add    rsp,0x20
    0x24accc7: pop    rbx
    0x24accc8: pop    r14
    0x24accca: pop    r15
    0x24acccc: ret
    0x24acccd: mov    rbx,rax
    0x24accd0: lea    rdi,[rsp+0x10]
    0x24accd5: call   1ed9ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTechnologyBoost>::~shared_ptr()@plt>
    0x24accda: jmp    24accdf
    0x24accdc: mov    rbx,rax
    0x24accdf: lea    rdi,[rsp+0x8]
    0x24acce4: call   1e978a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTechnologyBoost>::~Allocator()@plt>
    0x24acce9: mov    rdi,rbx
    0x24accec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24acc50";
}
// XP2 pending 0x24acd00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24acd00: xor    eax,eax
    0x24acd02: cmp    QWORD PTR [rsi],0x0
    0x24acd06: sete   al
    0x24acd09: lea    eax,[rax+rax*4]
    0x24acd0c: ret
    */
    throw "TODO: reconstruct 0x24acd00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>
// XP2 pending 0x260d350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::EffectFactory() {
    /* XP2 assembly
    0x260d350: push   r14
    0x260d352: push   rbx
    0x260d353: push   rax
    0x260d354: mov    rbx,rdi
    0x260d357: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260d35c: mov    rax,QWORD PTR [rip+0x1503125]        # 3b10488 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>+0x6d1d0>
    0x260d363: add    rax,0x10
    0x260d367: mov    QWORD PTR [rbx],rax
    0x260d36a: lea    rdi,[rip+0x8966bf]        # 2ea3a30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe300>
    0x260d371: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260d376: mov    DWORD PTR [rbx+0x8],eax
    0x260d379: add    rsp,0x8
    0x260d37d: pop    rbx
    0x260d37e: pop    r14
    0x260d380: ret
    0x260d381: mov    r14,rax
    0x260d384: mov    rdi,rbx
    0x260d387: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260d38c: mov    rdi,r14
    0x260d38f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260d350";
}
// XP2 pending 0x260d470
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::~EffectFactory() {
    /* XP2 assembly
    0x260d470: push   rbx
    0x260d471: mov    rbx,rdi
    0x260d474: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260d479: mov    rdi,rbx
    0x260d47c: pop    rbx
    0x260d47d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260d470";
}
// XP2 pending 0x260d490
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::GetTypeId() const {
    /* XP2 assembly
    0x260d490: mov    eax,DWORD PTR [rdi+0x8]
    0x260d493: ret
    */
    throw "TODO: reconstruct 0x260d490";
}
// XP2 pending 0x260d4a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::GetTypeName() const {
    /* XP2 assembly
    0x260d4a0: lea    rax,[rip+0x896589]        # 2ea3a30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe300>
    0x260d4a7: ret
    */
    throw "TODO: reconstruct 0x260d4a0";
}
// XP2 pending 0x260d4b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260d4b0: ret
    */
    throw "TODO: reconstruct 0x260d4b0";
}
// XP2 pending 0x260d4c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260d4c0: mov    al,0x1
    0x260d4c2: ret
    */
    throw "TODO: reconstruct 0x260d4c0";
}
// XP2 pending 0x260d4d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260d4d0: push   r15
    0x260d4d2: push   r14
    0x260d4d4: push   rbx
    0x260d4d5: sub    rsp,0x20
    0x260d4d9: mov    r14,rdx
    0x260d4dc: mov    rbx,rdi
    0x260d4df: lea    r15,[rsp+0x8]
    0x260d4e4: mov    rdi,r15
    0x260d4e7: call   1e43110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::Allocator()@plt>
    0x260d4ec: lea    rdi,[rsp+0x10]
    0x260d4f1: mov    rsi,r15
    0x260d4f4: call   1e84120 <std::__1::shared_ptr<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> std::__1::shared_ptr<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements> const&)@plt>
    0x260d4f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260d4fe: test   rdi,rdi
    0x260d501: je     260d526
    0x260d503: mov    rsi,r14
    0x260d506: call   1f90d90 <GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260d50b: mov    rax,QWORD PTR [rsp+0x10]
    0x260d510: mov    QWORD PTR [rbx],rax
    0x260d513: mov    rax,QWORD PTR [rsp+0x18]
    0x260d518: mov    QWORD PTR [rbx+0x8],rax
    0x260d51c: xorps  xmm0,xmm0
    0x260d51f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260d524: jmp    260d52c
    0x260d526: xorps  xmm0,xmm0
    0x260d529: movups XMMWORD PTR [rbx],xmm0
    0x260d52c: lea    rdi,[rsp+0x10]
    0x260d531: call   1fadb30 <std::__1::shared_ptr<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::~shared_ptr()@plt>
    0x260d536: lea    rdi,[rsp+0x8]
    0x260d53b: call   1e1eba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::~Allocator()@plt>
    0x260d540: mov    rax,rbx
    0x260d543: add    rsp,0x20
    0x260d547: pop    rbx
    0x260d548: pop    r14
    0x260d54a: pop    r15
    0x260d54c: ret
    0x260d54d: mov    rbx,rax
    0x260d550: lea    rdi,[rsp+0x10]
    0x260d555: call   1fadb30 <std::__1::shared_ptr<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::~shared_ptr()@plt>
    0x260d55a: jmp    260d55f
    0x260d55c: mov    rbx,rax
    0x260d55f: lea    rdi,[rsp+0x8]
    0x260d564: call   1e1eba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::~Allocator()@plt>
    0x260d569: mov    rdi,rbx
    0x260d56c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260d4d0";
}
// XP2 pending 0x260d580
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260d580: xor    eax,eax
    0x260d582: cmp    QWORD PTR [rsi],0x0
    0x260d586: sete   al
    0x260d589: lea    eax,[rax+rax*4]
    0x260d58c: ret
    */
    throw "TODO: reconstruct 0x260d580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>
// XP2 pending 0x260d8b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::EffectFactory() {
    /* XP2 assembly
    0x260d8b0: push   r14
    0x260d8b2: push   rbx
    0x260d8b3: push   rax
    0x260d8b4: mov    rbx,rdi
    0x260d8b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260d8bc: mov    rax,QWORD PTR [rip+0x1501f9d]        # 3b0f860 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>+0x6c4e8>
    0x260d8c3: add    rax,0x10
    0x260d8c7: mov    QWORD PTR [rbx],rax
    0x260d8ca: lea    rdi,[rip+0x896196]        # 2ea3a67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe337>
    0x260d8d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260d8d6: mov    DWORD PTR [rbx+0x8],eax
    0x260d8d9: add    rsp,0x8
    0x260d8dd: pop    rbx
    0x260d8de: pop    r14
    0x260d8e0: ret
    0x260d8e1: mov    r14,rax
    0x260d8e4: mov    rdi,rbx
    0x260d8e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260d8ec: mov    rdi,r14
    0x260d8ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260d8b0";
}
// XP2 pending 0x260d9d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::~EffectFactory() {
    /* XP2 assembly
    0x260d9d0: push   rbx
    0x260d9d1: mov    rbx,rdi
    0x260d9d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260d9d9: mov    rdi,rbx
    0x260d9dc: pop    rbx
    0x260d9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260d9d0";
}
// XP2 pending 0x260d9f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::GetTypeId() const {
    /* XP2 assembly
    0x260d9f0: mov    eax,DWORD PTR [rdi+0x8]
    0x260d9f3: ret
    */
    throw "TODO: reconstruct 0x260d9f0";
}
// XP2 pending 0x260da00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::GetTypeName() const {
    /* XP2 assembly
    0x260da00: lea    rax,[rip+0x896060]        # 2ea3a67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe337>
    0x260da07: ret
    */
    throw "TODO: reconstruct 0x260da00";
}
// XP2 pending 0x260da10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260da10: ret
    */
    throw "TODO: reconstruct 0x260da10";
}
// XP2 pending 0x260da20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260da20: mov    al,0x1
    0x260da22: ret
    */
    throw "TODO: reconstruct 0x260da20";
}
// XP2 pending 0x260da30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260da30: push   r15
    0x260da32: push   r14
    0x260da34: push   rbx
    0x260da35: sub    rsp,0x20
    0x260da39: mov    r14,rdx
    0x260da3c: mov    rbx,rdi
    0x260da3f: lea    r15,[rsp+0x8]
    0x260da44: mov    rdi,r15
    0x260da47: call   1f7f710 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombConvertCity>::Allocator()@plt>
    0x260da4c: lea    rdi,[rsp+0x10]
    0x260da51: mov    rsi,r15
    0x260da54: call   1efcc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombConvertCity> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombConvertCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombConvertCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombConvertCity> const&)@plt>
    0x260da59: mov    rdi,QWORD PTR [rsp+0x10]
    0x260da5e: test   rdi,rdi
    0x260da61: je     260da86
    0x260da63: mov    rsi,r14
    0x260da66: call   1fabe60 <GameEffects::Effects::AdjustTourismBombConvertCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260da6b: mov    rax,QWORD PTR [rsp+0x10]
    0x260da70: mov    QWORD PTR [rbx],rax
    0x260da73: mov    rax,QWORD PTR [rsp+0x18]
    0x260da78: mov    QWORD PTR [rbx+0x8],rax
    0x260da7c: xorps  xmm0,xmm0
    0x260da7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260da84: jmp    260da8c
    0x260da86: xorps  xmm0,xmm0
    0x260da89: movups XMMWORD PTR [rbx],xmm0
    0x260da8c: lea    rdi,[rsp+0x10]
    0x260da91: call   1e24e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombConvertCity>::~shared_ptr()@plt>
    0x260da96: lea    rdi,[rsp+0x8]
    0x260da9b: call   1fa7aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombConvertCity>::~Allocator()@plt>
    0x260daa0: mov    rax,rbx
    0x260daa3: add    rsp,0x20
    0x260daa7: pop    rbx
    0x260daa8: pop    r14
    0x260daaa: pop    r15
    0x260daac: ret
    0x260daad: mov    rbx,rax
    0x260dab0: lea    rdi,[rsp+0x10]
    0x260dab5: call   1e24e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombConvertCity>::~shared_ptr()@plt>
    0x260daba: jmp    260dabf
    0x260dabc: mov    rbx,rax
    0x260dabf: lea    rdi,[rsp+0x8]
    0x260dac4: call   1fa7aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombConvertCity>::~Allocator()@plt>
    0x260dac9: mov    rdi,rbx
    0x260dacc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260da30";
}
// XP2 pending 0x260dae0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260dae0: xor    eax,eax
    0x260dae2: cmp    QWORD PTR [rsi],0x0
    0x260dae6: sete   al
    0x260dae9: lea    eax,[rax+rax*4]
    0x260daec: ret
    */
    throw "TODO: reconstruct 0x260dae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>
// XP2 pending 0x260de10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::EffectFactory() {
    /* XP2 assembly
    0x260de10: push   r14
    0x260de12: push   rbx
    0x260de13: push   rax
    0x260de14: mov    rbx,rdi
    0x260de17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260de1c: mov    rax,QWORD PTR [rip+0x150bb95]        # 3b199b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>+0x76580>
    0x260de23: add    rax,0x10
    0x260de27: mov    QWORD PTR [rbx],rax
    0x260de2a: lea    rdi,[rip+0x895c63]        # 2ea3a94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe364>
    0x260de31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260de36: mov    DWORD PTR [rbx+0x8],eax
    0x260de39: add    rsp,0x8
    0x260de3d: pop    rbx
    0x260de3e: pop    r14
    0x260de40: ret
    0x260de41: mov    r14,rax
    0x260de44: mov    rdi,rbx
    0x260de47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260de4c: mov    rdi,r14
    0x260de4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260de10";
}
// XP2 pending 0x260df30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x260df30: push   rbx
    0x260df31: mov    rbx,rdi
    0x260df34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260df39: mov    rdi,rbx
    0x260df3c: pop    rbx
    0x260df3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260df30";
}
// XP2 pending 0x260df50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x260df50: mov    eax,DWORD PTR [rdi+0x8]
    0x260df53: ret
    */
    throw "TODO: reconstruct 0x260df50";
}
// XP2 pending 0x260df60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x260df60: lea    rax,[rip+0x895b2d]        # 2ea3a94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe364>
    0x260df67: ret
    */
    throw "TODO: reconstruct 0x260df60";
}
// XP2 pending 0x260df70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260df70: ret
    */
    throw "TODO: reconstruct 0x260df70";
}
// XP2 pending 0x260df80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260df80: mov    al,0x1
    0x260df82: ret
    */
    throw "TODO: reconstruct 0x260df80";
}
// XP2 pending 0x260df90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260df90: push   r15
    0x260df92: push   r14
    0x260df94: push   rbx
    0x260df95: sub    rsp,0x20
    0x260df99: mov    r14,rdx
    0x260df9c: mov    rbx,rdi
    0x260df9f: lea    r15,[rsp+0x8]
    0x260dfa4: mov    rdi,r15
    0x260dfa7: call   1e0c830 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombDistrict>::Allocator()@plt>
    0x260dfac: lea    rdi,[rsp+0x10]
    0x260dfb1: mov    rsi,r15
    0x260dfb4: call   1e48570 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombDistrict> const&)@plt>
    0x260dfb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260dfbe: test   rdi,rdi
    0x260dfc1: je     260dfe6
    0x260dfc3: mov    rsi,r14
    0x260dfc6: call   1e02f80 <GameEffects::Effects::AdjustTourismBombDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260dfcb: mov    rax,QWORD PTR [rsp+0x10]
    0x260dfd0: mov    QWORD PTR [rbx],rax
    0x260dfd3: mov    rax,QWORD PTR [rsp+0x18]
    0x260dfd8: mov    QWORD PTR [rbx+0x8],rax
    0x260dfdc: xorps  xmm0,xmm0
    0x260dfdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260dfe4: jmp    260dfec
    0x260dfe6: xorps  xmm0,xmm0
    0x260dfe9: movups XMMWORD PTR [rbx],xmm0
    0x260dfec: lea    rdi,[rsp+0x10]
    0x260dff1: call   1e794a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombDistrict>::~shared_ptr()@plt>
    0x260dff6: lea    rdi,[rsp+0x8]
    0x260dffb: call   1f10270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombDistrict>::~Allocator()@plt>
    0x260e000: mov    rax,rbx
    0x260e003: add    rsp,0x20
    0x260e007: pop    rbx
    0x260e008: pop    r14
    0x260e00a: pop    r15
    0x260e00c: ret
    0x260e00d: mov    rbx,rax
    0x260e010: lea    rdi,[rsp+0x10]
    0x260e015: call   1e794a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombDistrict>::~shared_ptr()@plt>
    0x260e01a: jmp    260e01f
    0x260e01c: mov    rbx,rax
    0x260e01f: lea    rdi,[rsp+0x8]
    0x260e024: call   1f10270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombDistrict>::~Allocator()@plt>
    0x260e029: mov    rdi,rbx
    0x260e02c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260df90";
}
// XP2 pending 0x260e040
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260e040: xor    eax,eax
    0x260e042: cmp    QWORD PTR [rsi],0x0
    0x260e046: sete   al
    0x260e049: lea    eax,[rax+rax*4]
    0x260e04c: ret
    */
    throw "TODO: reconstruct 0x260e040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>
// XP2 pending 0x260e370
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::EffectFactory() {
    /* XP2 assembly
    0x260e370: push   r14
    0x260e372: push   rbx
    0x260e373: push   rax
    0x260e374: mov    rbx,rdi
    0x260e377: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260e37c: mov    rax,QWORD PTR [rip+0x15016b5]        # 3b0fa38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>+0x6c540>
    0x260e383: add    rax,0x10
    0x260e387: mov    QWORD PTR [rbx],rax
    0x260e38a: lea    rdi,[rip+0x89572c]        # 2ea3abd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe38d>
    0x260e391: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260e396: mov    DWORD PTR [rbx+0x8],eax
    0x260e399: add    rsp,0x8
    0x260e39d: pop    rbx
    0x260e39e: pop    r14
    0x260e3a0: ret
    0x260e3a1: mov    r14,rax
    0x260e3a4: mov    rdi,rbx
    0x260e3a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260e3ac: mov    rdi,r14
    0x260e3af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260e370";
}
// XP2 pending 0x260e490
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::~EffectFactory() {
    /* XP2 assembly
    0x260e490: push   rbx
    0x260e491: mov    rbx,rdi
    0x260e494: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260e499: mov    rdi,rbx
    0x260e49c: pop    rbx
    0x260e49d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260e490";
}
// XP2 pending 0x260e4b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::GetTypeId() const {
    /* XP2 assembly
    0x260e4b0: mov    eax,DWORD PTR [rdi+0x8]
    0x260e4b3: ret
    */
    throw "TODO: reconstruct 0x260e4b0";
}
// XP2 pending 0x260e4c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::GetTypeName() const {
    /* XP2 assembly
    0x260e4c0: lea    rax,[rip+0x8955f6]        # 2ea3abd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe38d>
    0x260e4c7: ret
    */
    throw "TODO: reconstruct 0x260e4c0";
}
// XP2 pending 0x260e4d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260e4d0: ret
    */
    throw "TODO: reconstruct 0x260e4d0";
}
// XP2 pending 0x260e4e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260e4e0: mov    al,0x1
    0x260e4e2: ret
    */
    throw "TODO: reconstruct 0x260e4e0";
}
// XP2 pending 0x260e4f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260e4f0: push   r15
    0x260e4f2: push   r14
    0x260e4f4: push   rbx
    0x260e4f5: sub    rsp,0x20
    0x260e4f9: mov    r14,rdx
    0x260e4fc: mov    rbx,rdi
    0x260e4ff: lea    r15,[rsp+0x8]
    0x260e504: mov    rdi,r15
    0x260e507: call   1f97bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNationalPark>::Allocator()@plt>
    0x260e50c: lea    rdi,[rsp+0x10]
    0x260e511: mov    rsi,r15
    0x260e514: call   1eb7eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNationalPark> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNationalPark>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNationalPark>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNationalPark> const&)@plt>
    0x260e519: mov    rdi,QWORD PTR [rsp+0x10]
    0x260e51e: test   rdi,rdi
    0x260e521: je     260e546
    0x260e523: mov    rsi,r14
    0x260e526: call   1e916f0 <GameEffects::Effects::AdjustTourismBombNationalPark::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260e52b: mov    rax,QWORD PTR [rsp+0x10]
    0x260e530: mov    QWORD PTR [rbx],rax
    0x260e533: mov    rax,QWORD PTR [rsp+0x18]
    0x260e538: mov    QWORD PTR [rbx+0x8],rax
    0x260e53c: xorps  xmm0,xmm0
    0x260e53f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260e544: jmp    260e54c
    0x260e546: xorps  xmm0,xmm0
    0x260e549: movups XMMWORD PTR [rbx],xmm0
    0x260e54c: lea    rdi,[rsp+0x10]
    0x260e551: call   1e29550 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNationalPark>::~shared_ptr()@plt>
    0x260e556: lea    rdi,[rsp+0x8]
    0x260e55b: call   1e997f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNationalPark>::~Allocator()@plt>
    0x260e560: mov    rax,rbx
    0x260e563: add    rsp,0x20
    0x260e567: pop    rbx
    0x260e568: pop    r14
    0x260e56a: pop    r15
    0x260e56c: ret
    0x260e56d: mov    rbx,rax
    0x260e570: lea    rdi,[rsp+0x10]
    0x260e575: call   1e29550 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNationalPark>::~shared_ptr()@plt>
    0x260e57a: jmp    260e57f
    0x260e57c: mov    rbx,rax
    0x260e57f: lea    rdi,[rsp+0x8]
    0x260e584: call   1e997f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNationalPark>::~Allocator()@plt>
    0x260e589: mov    rdi,rbx
    0x260e58c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260e4f0";
}
// XP2 pending 0x260e5a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNationalPark>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260e5a0: xor    eax,eax
    0x260e5a2: cmp    QWORD PTR [rsi],0x0
    0x260e5a6: sete   al
    0x260e5a9: lea    eax,[rax+rax*4]
    0x260e5ac: ret
    */
    throw "TODO: reconstruct 0x260e5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>
// XP2 pending 0x260e8d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::EffectFactory() {
    /* XP2 assembly
    0x260e8d0: push   r14
    0x260e8d2: push   rbx
    0x260e8d3: push   rax
    0x260e8d4: mov    rbx,rdi
    0x260e8d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260e8dc: mov    rax,QWORD PTR [rip+0x150babd]        # 3b1a3a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>+0x76de8>
    0x260e8e3: add    rax,0x10
    0x260e8e7: mov    QWORD PTR [rbx],rax
    0x260e8ea: lea    rdi,[rip+0x8951fa]        # 2ea3aeb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3bb>
    0x260e8f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260e8f6: mov    DWORD PTR [rbx+0x8],eax
    0x260e8f9: add    rsp,0x8
    0x260e8fd: pop    rbx
    0x260e8fe: pop    r14
    0x260e900: ret
    0x260e901: mov    r14,rax
    0x260e904: mov    rdi,rbx
    0x260e907: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260e90c: mov    rdi,r14
    0x260e90f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260e8d0";
}
// XP2 pending 0x260e9f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::~EffectFactory() {
    /* XP2 assembly
    0x260e9f0: push   rbx
    0x260e9f1: mov    rbx,rdi
    0x260e9f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260e9f9: mov    rdi,rbx
    0x260e9fc: pop    rbx
    0x260e9fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260e9f0";
}
// XP2 pending 0x260ea10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::GetTypeId() const {
    /* XP2 assembly
    0x260ea10: mov    eax,DWORD PTR [rdi+0x8]
    0x260ea13: ret
    */
    throw "TODO: reconstruct 0x260ea10";
}
// XP2 pending 0x260ea20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::GetTypeName() const {
    /* XP2 assembly
    0x260ea20: lea    rax,[rip+0x8950c4]        # 2ea3aeb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3bb>
    0x260ea27: ret
    */
    throw "TODO: reconstruct 0x260ea20";
}
// XP2 pending 0x260ea30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260ea30: ret
    */
    throw "TODO: reconstruct 0x260ea30";
}
// XP2 pending 0x260ea40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260ea40: mov    al,0x1
    0x260ea42: ret
    */
    throw "TODO: reconstruct 0x260ea40";
}
// XP2 pending 0x260ea50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260ea50: push   r15
    0x260ea52: push   r14
    0x260ea54: push   rbx
    0x260ea55: sub    rsp,0x20
    0x260ea59: mov    r14,rdx
    0x260ea5c: mov    rbx,rdi
    0x260ea5f: lea    r15,[rsp+0x8]
    0x260ea64: mov    rdi,r15
    0x260ea67: call   1e82e90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNaturalWonder>::Allocator()@plt>
    0x260ea6c: lea    rdi,[rsp+0x10]
    0x260ea71: mov    rsi,r15
    0x260ea74: call   1f71560 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNaturalWonder> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNaturalWonder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNaturalWonder>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNaturalWonder> const&)@plt>
    0x260ea79: mov    rdi,QWORD PTR [rsp+0x10]
    0x260ea7e: test   rdi,rdi
    0x260ea81: je     260eaa6
    0x260ea83: mov    rsi,r14
    0x260ea86: call   1fa7b00 <GameEffects::Effects::AdjustTourismBombNaturalWonder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260ea8b: mov    rax,QWORD PTR [rsp+0x10]
    0x260ea90: mov    QWORD PTR [rbx],rax
    0x260ea93: mov    rax,QWORD PTR [rsp+0x18]
    0x260ea98: mov    QWORD PTR [rbx+0x8],rax
    0x260ea9c: xorps  xmm0,xmm0
    0x260ea9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260eaa4: jmp    260eaac
    0x260eaa6: xorps  xmm0,xmm0
    0x260eaa9: movups XMMWORD PTR [rbx],xmm0
    0x260eaac: lea    rdi,[rsp+0x10]
    0x260eab1: call   1ebd110 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNaturalWonder>::~shared_ptr()@plt>
    0x260eab6: lea    rdi,[rsp+0x8]
    0x260eabb: call   1fae120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNaturalWonder>::~Allocator()@plt>
    0x260eac0: mov    rax,rbx
    0x260eac3: add    rsp,0x20
    0x260eac7: pop    rbx
    0x260eac8: pop    r14
    0x260eaca: pop    r15
    0x260eacc: ret
    0x260eacd: mov    rbx,rax
    0x260ead0: lea    rdi,[rsp+0x10]
    0x260ead5: call   1ebd110 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombNaturalWonder>::~shared_ptr()@plt>
    0x260eada: jmp    260eadf
    0x260eadc: mov    rbx,rax
    0x260eadf: lea    rdi,[rsp+0x8]
    0x260eae4: call   1fae120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombNaturalWonder>::~Allocator()@plt>
    0x260eae9: mov    rdi,rbx
    0x260eaec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260ea50";
}
// XP2 pending 0x260eb00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombNaturalWonder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260eb00: xor    eax,eax
    0x260eb02: cmp    QWORD PTR [rsi],0x0
    0x260eb06: sete   al
    0x260eb09: lea    eax,[rax+rax*4]
    0x260eb0c: ret
    */
    throw "TODO: reconstruct 0x260eb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>
// XP2 pending 0x260ee30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::EffectFactory() {
    /* XP2 assembly
    0x260ee30: push   r14
    0x260ee32: push   rbx
    0x260ee33: push   rax
    0x260ee34: mov    rbx,rdi
    0x260ee37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260ee3c: mov    rax,QWORD PTR [rip+0x150a62d]        # 3b19470 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>+0x75df8>
    0x260ee43: add    rax,0x10
    0x260ee47: mov    QWORD PTR [rbx],rax
    0x260ee4a: lea    rdi,[rip+0x894cc9]        # 2ea3b1a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3ea>
    0x260ee51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260ee56: mov    DWORD PTR [rbx+0x8],eax
    0x260ee59: add    rsp,0x8
    0x260ee5d: pop    rbx
    0x260ee5e: pop    r14
    0x260ee60: ret
    0x260ee61: mov    r14,rax
    0x260ee64: mov    rdi,rbx
    0x260ee67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260ee6c: mov    rdi,r14
    0x260ee6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260ee30";
}
// XP2 pending 0x260ef50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::~EffectFactory() {
    /* XP2 assembly
    0x260ef50: push   rbx
    0x260ef51: mov    rbx,rdi
    0x260ef54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260ef59: mov    rdi,rbx
    0x260ef5c: pop    rbx
    0x260ef5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260ef50";
}
// XP2 pending 0x260ef70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::GetTypeId() const {
    /* XP2 assembly
    0x260ef70: mov    eax,DWORD PTR [rdi+0x8]
    0x260ef73: ret
    */
    throw "TODO: reconstruct 0x260ef70";
}
// XP2 pending 0x260ef80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::GetTypeName() const {
    /* XP2 assembly
    0x260ef80: lea    rax,[rip+0x894b93]        # 2ea3b1a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe3ea>
    0x260ef87: ret
    */
    throw "TODO: reconstruct 0x260ef80";
}
// XP2 pending 0x260ef90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260ef90: ret
    */
    throw "TODO: reconstruct 0x260ef90";
}
// XP2 pending 0x260efa0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260efa0: mov    al,0x1
    0x260efa2: ret
    */
    throw "TODO: reconstruct 0x260efa0";
}
// XP2 pending 0x260efb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260efb0: push   r15
    0x260efb2: push   r14
    0x260efb4: push   rbx
    0x260efb5: sub    rsp,0x20
    0x260efb9: mov    r14,rdx
    0x260efbc: mov    rbx,rdi
    0x260efbf: lea    r15,[rsp+0x8]
    0x260efc4: mov    rdi,r15
    0x260efc7: call   1f53fc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombRange>::Allocator()@plt>
    0x260efcc: lea    rdi,[rsp+0x10]
    0x260efd1: mov    rsi,r15
    0x260efd4: call   1f44790 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombRange> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombRange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombRange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombRange> const&)@plt>
    0x260efd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260efde: test   rdi,rdi
    0x260efe1: je     260f006
    0x260efe3: mov    rsi,r14
    0x260efe6: call   1e08f00 <GameEffects::Effects::AdjustTourismBombRange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260efeb: mov    rax,QWORD PTR [rsp+0x10]
    0x260eff0: mov    QWORD PTR [rbx],rax
    0x260eff3: mov    rax,QWORD PTR [rsp+0x18]
    0x260eff8: mov    QWORD PTR [rbx+0x8],rax
    0x260effc: xorps  xmm0,xmm0
    0x260efff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260f004: jmp    260f00c
    0x260f006: xorps  xmm0,xmm0
    0x260f009: movups XMMWORD PTR [rbx],xmm0
    0x260f00c: lea    rdi,[rsp+0x10]
    0x260f011: call   1e27a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombRange>::~shared_ptr()@plt>
    0x260f016: lea    rdi,[rsp+0x8]
    0x260f01b: call   1faa7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombRange>::~Allocator()@plt>
    0x260f020: mov    rax,rbx
    0x260f023: add    rsp,0x20
    0x260f027: pop    rbx
    0x260f028: pop    r14
    0x260f02a: pop    r15
    0x260f02c: ret
    0x260f02d: mov    rbx,rax
    0x260f030: lea    rdi,[rsp+0x10]
    0x260f035: call   1e27a80 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombRange>::~shared_ptr()@plt>
    0x260f03a: jmp    260f03f
    0x260f03c: mov    rbx,rax
    0x260f03f: lea    rdi,[rsp+0x8]
    0x260f044: call   1faa7b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombRange>::~Allocator()@plt>
    0x260f049: mov    rdi,rbx
    0x260f04c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260efb0";
}
// XP2 pending 0x260f060
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260f060: xor    eax,eax
    0x260f062: cmp    QWORD PTR [rsi],0x0
    0x260f066: sete   al
    0x260f069: lea    eax,[rax+rax*4]
    0x260f06c: ret
    */
    throw "TODO: reconstruct 0x260f060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>
// XP2 pending 0x260f390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::EffectFactory() {
    /* XP2 assembly
    0x260f390: push   r14
    0x260f392: push   rbx
    0x260f393: push   rax
    0x260f394: mov    rbx,rdi
    0x260f397: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260f39c: mov    rax,QWORD PTR [rip+0x150a53d]        # 3b198e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>+0x761a8>
    0x260f3a3: add    rax,0x10
    0x260f3a7: mov    QWORD PTR [rbx],rax
    0x260f3aa: lea    rdi,[rip+0x89478f]        # 2ea3b40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe410>
    0x260f3b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260f3b6: mov    DWORD PTR [rbx+0x8],eax
    0x260f3b9: add    rsp,0x8
    0x260f3bd: pop    rbx
    0x260f3be: pop    r14
    0x260f3c0: ret
    0x260f3c1: mov    r14,rax
    0x260f3c4: mov    rdi,rbx
    0x260f3c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260f3cc: mov    rdi,r14
    0x260f3cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260f390";
}
// XP2 pending 0x260f4b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::~EffectFactory() {
    /* XP2 assembly
    0x260f4b0: push   rbx
    0x260f4b1: mov    rbx,rdi
    0x260f4b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260f4b9: mov    rdi,rbx
    0x260f4bc: pop    rbx
    0x260f4bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260f4b0";
}
// XP2 pending 0x260f4d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::GetTypeId() const {
    /* XP2 assembly
    0x260f4d0: mov    eax,DWORD PTR [rdi+0x8]
    0x260f4d3: ret
    */
    throw "TODO: reconstruct 0x260f4d0";
}
// XP2 pending 0x260f4e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::GetTypeName() const {
    /* XP2 assembly
    0x260f4e0: lea    rax,[rip+0x894659]        # 2ea3b40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe410>
    0x260f4e7: ret
    */
    throw "TODO: reconstruct 0x260f4e0";
}
// XP2 pending 0x260f4f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260f4f0: ret
    */
    throw "TODO: reconstruct 0x260f4f0";
}
// XP2 pending 0x260f500
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260f500: mov    al,0x1
    0x260f502: ret
    */
    throw "TODO: reconstruct 0x260f500";
}
// XP2 pending 0x260f510
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260f510: push   r15
    0x260f512: push   r14
    0x260f514: push   rbx
    0x260f515: sub    rsp,0x20
    0x260f519: mov    r14,rdx
    0x260f51c: mov    rbx,rdi
    0x260f51f: lea    r15,[rsp+0x8]
    0x260f524: mov    rdi,r15
    0x260f527: call   1e88f60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombValueImprovement>::Allocator()@plt>
    0x260f52c: lea    rdi,[rsp+0x10]
    0x260f531: mov    rsi,r15
    0x260f534: call   1f670f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombValueImprovement> std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombValueImprovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombValueImprovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombValueImprovement> const&)@plt>
    0x260f539: mov    rdi,QWORD PTR [rsp+0x10]
    0x260f53e: test   rdi,rdi
    0x260f541: je     260f566
    0x260f543: mov    rsi,r14
    0x260f546: call   1f26ab0 <GameEffects::Effects::AdjustTourismBombValueImprovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260f54b: mov    rax,QWORD PTR [rsp+0x10]
    0x260f550: mov    QWORD PTR [rbx],rax
    0x260f553: mov    rax,QWORD PTR [rsp+0x18]
    0x260f558: mov    QWORD PTR [rbx+0x8],rax
    0x260f55c: xorps  xmm0,xmm0
    0x260f55f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260f564: jmp    260f56c
    0x260f566: xorps  xmm0,xmm0
    0x260f569: movups XMMWORD PTR [rbx],xmm0
    0x260f56c: lea    rdi,[rsp+0x10]
    0x260f571: call   1e64a20 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombValueImprovement>::~shared_ptr()@plt>
    0x260f576: lea    rdi,[rsp+0x8]
    0x260f57b: call   1ed4a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombValueImprovement>::~Allocator()@plt>
    0x260f580: mov    rax,rbx
    0x260f583: add    rsp,0x20
    0x260f587: pop    rbx
    0x260f588: pop    r14
    0x260f58a: pop    r15
    0x260f58c: ret
    0x260f58d: mov    rbx,rax
    0x260f590: lea    rdi,[rsp+0x10]
    0x260f595: call   1e64a20 <std::__1::shared_ptr<GameEffects::Effects::AdjustTourismBombValueImprovement>::~shared_ptr()@plt>
    0x260f59a: jmp    260f59f
    0x260f59c: mov    rbx,rax
    0x260f59f: lea    rdi,[rsp+0x8]
    0x260f5a4: call   1ed4a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTourismBombValueImprovement>::~Allocator()@plt>
    0x260f5a9: mov    rdi,rbx
    0x260f5ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260f510";
}
// XP2 pending 0x260f5c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260f5c0: xor    eax,eax
    0x260f5c2: cmp    QWORD PTR [rsi],0x0
    0x260f5c6: sete   al
    0x260f5c9: lea    eax,[rax+rax*4]
    0x260f5cc: ret
    */
    throw "TODO: reconstruct 0x260f5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>
// XP2 pending 0x24ad030
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::EffectFactory() {
    /* XP2 assembly
    0x24ad030: push   r14
    0x24ad032: push   rbx
    0x24ad033: push   rax
    0x24ad034: mov    rbx,rdi
    0x24ad037: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ad03c: mov    rax,QWORD PTR [rip+0x165b695]        # 3b086d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>+0x8ba30>
    0x24ad043: add    rax,0x10
    0x24ad047: mov    QWORD PTR [rbx],rax
    0x24ad04a: lea    rdi,[rip+0x965f55]        # 2e12fa6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14f6>
    0x24ad051: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ad056: mov    DWORD PTR [rbx+0x8],eax
    0x24ad059: add    rsp,0x8
    0x24ad05d: pop    rbx
    0x24ad05e: pop    r14
    0x24ad060: ret
    0x24ad061: mov    r14,rax
    0x24ad064: mov    rdi,rbx
    0x24ad067: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ad06c: mov    rdi,r14
    0x24ad06f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ad030";
}
// XP2 pending 0x24ad150
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::~EffectFactory() {
    /* XP2 assembly
    0x24ad150: push   rbx
    0x24ad151: mov    rbx,rdi
    0x24ad154: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ad159: mov    rdi,rbx
    0x24ad15c: pop    rbx
    0x24ad15d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ad150";
}
// XP2 pending 0x24ad170
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::GetTypeId() const {
    /* XP2 assembly
    0x24ad170: mov    eax,DWORD PTR [rdi+0x8]
    0x24ad173: ret
    */
    throw "TODO: reconstruct 0x24ad170";
}
// XP2 pending 0x24ad180
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::GetTypeName() const {
    /* XP2 assembly
    0x24ad180: lea    rax,[rip+0x965e1f]        # 2e12fa6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14f6>
    0x24ad187: ret
    */
    throw "TODO: reconstruct 0x24ad180";
}
// XP2 pending 0x24ad190
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ad190: ret
    */
    throw "TODO: reconstruct 0x24ad190";
}
// XP2 pending 0x24ad1a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ad1a0: mov    al,0x1
    0x24ad1a2: ret
    */
    throw "TODO: reconstruct 0x24ad1a0";
}
// XP2 pending 0x24ad1b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ad1b0: push   r15
    0x24ad1b2: push   r14
    0x24ad1b4: push   rbx
    0x24ad1b5: sub    rsp,0x20
    0x24ad1b9: mov    r14,rdx
    0x24ad1bc: mov    rbx,rdi
    0x24ad1bf: lea    r15,[rsp+0x8]
    0x24ad1c4: mov    rdi,r15
    0x24ad1c7: call   1f487a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacity>::Allocator()@plt>
    0x24ad1cc: lea    rdi,[rsp+0x10]
    0x24ad1d1: mov    rsi,r15
    0x24ad1d4: call   1f6afa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacity> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacity> const&)@plt>
    0x24ad1d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ad1de: test   rdi,rdi
    0x24ad1e1: je     24ad206
    0x24ad1e3: mov    rsi,r14
    0x24ad1e6: call   1e806f0 <GameEffects::Effects::AdjustTradeRouteCapacity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ad1eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ad1f0: mov    QWORD PTR [rbx],rax
    0x24ad1f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ad1f8: mov    QWORD PTR [rbx+0x8],rax
    0x24ad1fc: xorps  xmm0,xmm0
    0x24ad1ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ad204: jmp    24ad20c
    0x24ad206: xorps  xmm0,xmm0
    0x24ad209: movups XMMWORD PTR [rbx],xmm0
    0x24ad20c: lea    rdi,[rsp+0x10]
    0x24ad211: call   1f045d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacity>::~shared_ptr()@plt>
    0x24ad216: lea    rdi,[rsp+0x8]
    0x24ad21b: call   1e8e700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacity>::~Allocator()@plt>
    0x24ad220: mov    rax,rbx
    0x24ad223: add    rsp,0x20
    0x24ad227: pop    rbx
    0x24ad228: pop    r14
    0x24ad22a: pop    r15
    0x24ad22c: ret
    0x24ad22d: mov    rbx,rax
    0x24ad230: lea    rdi,[rsp+0x10]
    0x24ad235: call   1f045d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacity>::~shared_ptr()@plt>
    0x24ad23a: jmp    24ad23f
    0x24ad23c: mov    rbx,rax
    0x24ad23f: lea    rdi,[rsp+0x8]
    0x24ad244: call   1e8e700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacity>::~Allocator()@plt>
    0x24ad249: mov    rdi,rbx
    0x24ad24c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ad1b0";
}
// XP2 pending 0x24ad260
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ad260: xor    eax,eax
    0x24ad262: cmp    QWORD PTR [rsi],0x0
    0x24ad266: sete   al
    0x24ad269: lea    eax,[rax+rax*4]
    0x24ad26c: ret
    */
    throw "TODO: reconstruct 0x24ad260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>
// XP2 pending 0x24ad590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::EffectFactory() {
    /* XP2 assembly
    0x24ad590: push   r14
    0x24ad592: push   rbx
    0x24ad593: push   rax
    0x24ad594: mov    rbx,rdi
    0x24ad597: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ad59c: mov    rax,QWORD PTR [rip+0x165e875]        # 3b0be18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>+0x8f0b0>
    0x24ad5a3: add    rax,0x10
    0x24ad5a7: mov    QWORD PTR [rbx],rax
    0x24ad5aa: lea    rdi,[rip+0x9eb358]        # 2e98909 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31d9>
    0x24ad5b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ad5b6: mov    DWORD PTR [rbx+0x8],eax
    0x24ad5b9: add    rsp,0x8
    0x24ad5bd: pop    rbx
    0x24ad5be: pop    r14
    0x24ad5c0: ret
    0x24ad5c1: mov    r14,rax
    0x24ad5c4: mov    rdi,rbx
    0x24ad5c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ad5cc: mov    rdi,r14
    0x24ad5cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ad590";
}
// XP2 pending 0x24ad6b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::~EffectFactory() {
    /* XP2 assembly
    0x24ad6b0: push   rbx
    0x24ad6b1: mov    rbx,rdi
    0x24ad6b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ad6b9: mov    rdi,rbx
    0x24ad6bc: pop    rbx
    0x24ad6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ad6b0";
}
// XP2 pending 0x24ad6d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::GetTypeId() const {
    /* XP2 assembly
    0x24ad6d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ad6d3: ret
    */
    throw "TODO: reconstruct 0x24ad6d0";
}
// XP2 pending 0x24ad6e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::GetTypeName() const {
    /* XP2 assembly
    0x24ad6e0: lea    rax,[rip+0x9eb222]        # 2e98909 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x31d9>
    0x24ad6e7: ret
    */
    throw "TODO: reconstruct 0x24ad6e0";
}
// XP2 pending 0x24ad6f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ad6f0: ret
    */
    throw "TODO: reconstruct 0x24ad6f0";
}
// XP2 pending 0x24ad700
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ad700: mov    al,0x1
    0x24ad702: ret
    */
    throw "TODO: reconstruct 0x24ad700";
}
// XP2 pending 0x24ad710
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ad710: push   r15
    0x24ad712: push   r14
    0x24ad714: push   rbx
    0x24ad715: sub    rsp,0x20
    0x24ad719: mov    r14,rdx
    0x24ad71c: mov    rbx,rdi
    0x24ad71f: lea    r15,[rsp+0x8]
    0x24ad724: mov    rdi,r15
    0x24ad727: call   1e76670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::Allocator()@plt>
    0x24ad72c: lea    rdi,[rsp+0x10]
    0x24ad731: mov    rsi,r15
    0x24ad734: call   1f757c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting> const&)@plt>
    0x24ad739: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ad73e: test   rdi,rdi
    0x24ad741: je     24ad766
    0x24ad743: mov    rsi,r14
    0x24ad746: call   1f4b270 <GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ad74b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ad750: mov    QWORD PTR [rbx],rax
    0x24ad753: mov    rax,QWORD PTR [rsp+0x18]
    0x24ad758: mov    QWORD PTR [rbx+0x8],rax
    0x24ad75c: xorps  xmm0,xmm0
    0x24ad75f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ad764: jmp    24ad76c
    0x24ad766: xorps  xmm0,xmm0
    0x24ad769: movups XMMWORD PTR [rbx],xmm0
    0x24ad76c: lea    rdi,[rsp+0x10]
    0x24ad771: call   1e2dd80 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::~shared_ptr()@plt>
    0x24ad776: lea    rdi,[rsp+0x8]
    0x24ad77b: call   1e74c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::~Allocator()@plt>
    0x24ad780: mov    rax,rbx
    0x24ad783: add    rsp,0x20
    0x24ad787: pop    rbx
    0x24ad788: pop    r14
    0x24ad78a: pop    r15
    0x24ad78c: ret
    0x24ad78d: mov    rbx,rax
    0x24ad790: lea    rdi,[rsp+0x10]
    0x24ad795: call   1e2dd80 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::~shared_ptr()@plt>
    0x24ad79a: jmp    24ad79f
    0x24ad79c: mov    rbx,rax
    0x24ad79f: lea    rdi,[rsp+0x8]
    0x24ad7a4: call   1e74c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::~Allocator()@plt>
    0x24ad7a9: mov    rdi,rbx
    0x24ad7ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ad710";
}
// XP2 pending 0x24ad7c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ad7c0: xor    eax,eax
    0x24ad7c2: cmp    QWORD PTR [rsi],0x0
    0x24ad7c6: sete   al
    0x24ad7c9: lea    eax,[rax+rax*4]
    0x24ad7cc: ret
    */
    throw "TODO: reconstruct 0x24ad7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>
// XP2 pending 0x24adaf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::EffectFactory() {
    /* XP2 assembly
    0x24adaf0: push   r14
    0x24adaf2: push   rbx
    0x24adaf3: push   rax
    0x24adaf4: mov    rbx,rdi
    0x24adaf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24adafc: mov    rax,QWORD PTR [rip+0x16737b5]        # 3b212b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>+0xa4490>
    0x24adb03: add    rax,0x10
    0x24adb07: mov    QWORD PTR [rbx],rax
    0x24adb0a: lea    rdi,[rip+0x9eae2d]        # 2e9893e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x320e>
    0x24adb11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24adb16: mov    DWORD PTR [rbx+0x8],eax
    0x24adb19: add    rsp,0x8
    0x24adb1d: pop    rbx
    0x24adb1e: pop    r14
    0x24adb20: ret
    0x24adb21: mov    r14,rax
    0x24adb24: mov    rdi,rbx
    0x24adb27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24adb2c: mov    rdi,r14
    0x24adb2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24adaf0";
}
// XP2 pending 0x24adc10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::~EffectFactory() {
    /* XP2 assembly
    0x24adc10: push   rbx
    0x24adc11: mov    rbx,rdi
    0x24adc14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24adc19: mov    rdi,rbx
    0x24adc1c: pop    rbx
    0x24adc1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24adc10";
}
// XP2 pending 0x24adc30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::GetTypeId() const {
    /* XP2 assembly
    0x24adc30: mov    eax,DWORD PTR [rdi+0x8]
    0x24adc33: ret
    */
    throw "TODO: reconstruct 0x24adc30";
}
// XP2 pending 0x24adc40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::GetTypeName() const {
    /* XP2 assembly
    0x24adc40: lea    rax,[rip+0x9eacf7]        # 2e9893e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x320e>
    0x24adc47: ret
    */
    throw "TODO: reconstruct 0x24adc40";
}
// XP2 pending 0x24adc50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24adc50: ret
    */
    throw "TODO: reconstruct 0x24adc50";
}
// XP2 pending 0x24adc60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24adc60: mov    al,0x1
    0x24adc62: ret
    */
    throw "TODO: reconstruct 0x24adc60";
}
// XP2 pending 0x24adc70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24adc70: push   r15
    0x24adc72: push   r14
    0x24adc74: push   rbx
    0x24adc75: sub    rsp,0x20
    0x24adc79: mov    r14,rdx
    0x24adc7c: mov    rbx,rdi
    0x24adc7f: lea    r15,[rsp+0x8]
    0x24adc84: mov    rdi,r15
    0x24adc87: call   1f1e060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteWaterRange>::Allocator()@plt>
    0x24adc8c: lea    rdi,[rsp+0x10]
    0x24adc91: mov    rsi,r15
    0x24adc94: call   1f08790 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteWaterRange> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteWaterRange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteWaterRange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteWaterRange> const&)@plt>
    0x24adc99: mov    rdi,QWORD PTR [rsp+0x10]
    0x24adc9e: test   rdi,rdi
    0x24adca1: je     24adcc6
    0x24adca3: mov    rsi,r14
    0x24adca6: call   1e93410 <GameEffects::Effects::AdjustTradeRouteWaterRange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24adcab: mov    rax,QWORD PTR [rsp+0x10]
    0x24adcb0: mov    QWORD PTR [rbx],rax
    0x24adcb3: mov    rax,QWORD PTR [rsp+0x18]
    0x24adcb8: mov    QWORD PTR [rbx+0x8],rax
    0x24adcbc: xorps  xmm0,xmm0
    0x24adcbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24adcc4: jmp    24adccc
    0x24adcc6: xorps  xmm0,xmm0
    0x24adcc9: movups XMMWORD PTR [rbx],xmm0
    0x24adccc: lea    rdi,[rsp+0x10]
    0x24adcd1: call   1e35100 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteWaterRange>::~shared_ptr()@plt>
    0x24adcd6: lea    rdi,[rsp+0x8]
    0x24adcdb: call   1f767f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteWaterRange>::~Allocator()@plt>
    0x24adce0: mov    rax,rbx
    0x24adce3: add    rsp,0x20
    0x24adce7: pop    rbx
    0x24adce8: pop    r14
    0x24adcea: pop    r15
    0x24adcec: ret
    0x24adced: mov    rbx,rax
    0x24adcf0: lea    rdi,[rsp+0x10]
    0x24adcf5: call   1e35100 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteWaterRange>::~shared_ptr()@plt>
    0x24adcfa: jmp    24adcff
    0x24adcfc: mov    rbx,rax
    0x24adcff: lea    rdi,[rsp+0x8]
    0x24add04: call   1f767f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteWaterRange>::~Allocator()@plt>
    0x24add09: mov    rdi,rbx
    0x24add0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24adc70";
}
// XP2 pending 0x24add20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteWaterRange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24add20: xor    eax,eax
    0x24add22: cmp    QWORD PTR [rsi],0x0
    0x24add26: sete   al
    0x24add29: lea    eax,[rax+rax*4]
    0x24add2c: ret
    */
    throw "TODO: reconstruct 0x24add20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>
// XP2 pending 0x24ae050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::EffectFactory() {
    /* XP2 assembly
    0x24ae050: push   r14
    0x24ae052: push   rbx
    0x24ae053: push   rax
    0x24ae054: mov    rbx,rdi
    0x24ae057: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ae05c: mov    rax,QWORD PTR [rip+0x1665f8d]        # 3b13ff0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>+0x97108>
    0x24ae063: add    rax,0x10
    0x24ae067: mov    QWORD PTR [rbx],rax
    0x24ae06a: lea    rdi,[rip+0x964f88]        # 2e12ff9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1549>
    0x24ae071: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ae076: mov    DWORD PTR [rbx+0x8],eax
    0x24ae079: add    rsp,0x8
    0x24ae07d: pop    rbx
    0x24ae07e: pop    r14
    0x24ae080: ret
    0x24ae081: mov    r14,rax
    0x24ae084: mov    rdi,rbx
    0x24ae087: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ae08c: mov    rdi,r14
    0x24ae08f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ae050";
}
// XP2 pending 0x24ae170
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::~EffectFactory() {
    /* XP2 assembly
    0x24ae170: push   rbx
    0x24ae171: mov    rbx,rdi
    0x24ae174: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ae179: mov    rdi,rbx
    0x24ae17c: pop    rbx
    0x24ae17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ae170";
}
// XP2 pending 0x24ae190
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::GetTypeId() const {
    /* XP2 assembly
    0x24ae190: mov    eax,DWORD PTR [rdi+0x8]
    0x24ae193: ret
    */
    throw "TODO: reconstruct 0x24ae190";
}
// XP2 pending 0x24ae1a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::GetTypeName() const {
    /* XP2 assembly
    0x24ae1a0: lea    rax,[rip+0x964e52]        # 2e12ff9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1549>
    0x24ae1a7: ret
    */
    throw "TODO: reconstruct 0x24ae1a0";
}
// XP2 pending 0x24ae1b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ae1b0: ret
    */
    throw "TODO: reconstruct 0x24ae1b0";
}
// XP2 pending 0x24ae1c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ae1c0: mov    al,0x1
    0x24ae1c2: ret
    */
    throw "TODO: reconstruct 0x24ae1c0";
}
// XP2 pending 0x24ae1d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ae1d0: push   r15
    0x24ae1d2: push   r14
    0x24ae1d4: push   rbx
    0x24ae1d5: sub    rsp,0x20
    0x24ae1d9: mov    r14,rdx
    0x24ae1dc: mov    rbx,rdi
    0x24ae1df: lea    r15,[rsp+0x8]
    0x24ae1e4: mov    rdi,r15
    0x24ae1e7: call   1ee9520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYield>::Allocator()@plt>
    0x24ae1ec: lea    rdi,[rsp+0x10]
    0x24ae1f1: mov    rsi,r15
    0x24ae1f4: call   1f88020 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYield> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYield> const&)@plt>
    0x24ae1f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ae1fe: test   rdi,rdi
    0x24ae201: je     24ae226
    0x24ae203: mov    rsi,r14
    0x24ae206: call   1e39a40 <GameEffects::Effects::AdjustTradeRouteYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ae20b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ae210: mov    QWORD PTR [rbx],rax
    0x24ae213: mov    rax,QWORD PTR [rsp+0x18]
    0x24ae218: mov    QWORD PTR [rbx+0x8],rax
    0x24ae21c: xorps  xmm0,xmm0
    0x24ae21f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ae224: jmp    24ae22c
    0x24ae226: xorps  xmm0,xmm0
    0x24ae229: movups XMMWORD PTR [rbx],xmm0
    0x24ae22c: lea    rdi,[rsp+0x10]
    0x24ae231: call   1f9f9b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYield>::~shared_ptr()@plt>
    0x24ae236: lea    rdi,[rsp+0x8]
    0x24ae23b: call   1e5d510 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYield>::~Allocator()@plt>
    0x24ae240: mov    rax,rbx
    0x24ae243: add    rsp,0x20
    0x24ae247: pop    rbx
    0x24ae248: pop    r14
    0x24ae24a: pop    r15
    0x24ae24c: ret
    0x24ae24d: mov    rbx,rax
    0x24ae250: lea    rdi,[rsp+0x10]
    0x24ae255: call   1f9f9b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYield>::~shared_ptr()@plt>
    0x24ae25a: jmp    24ae25f
    0x24ae25c: mov    rbx,rax
    0x24ae25f: lea    rdi,[rsp+0x8]
    0x24ae264: call   1e5d510 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYield>::~Allocator()@plt>
    0x24ae269: mov    rdi,rbx
    0x24ae26c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ae1d0";
}
// XP2 pending 0x24ae280
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ae280: xor    eax,eax
    0x24ae282: cmp    QWORD PTR [rsi],0x0
    0x24ae286: sete   al
    0x24ae289: lea    eax,[rax+rax*4]
    0x24ae28c: ret
    */
    throw "TODO: reconstruct 0x24ae280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>
// XP2 pending 0x25922e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x25922e0: push   r14
    0x25922e2: push   rbx
    0x25922e3: push   rax
    0x25922e4: mov    rbx,rdi
    0x25922e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25922ec: mov    rax,QWORD PTR [rip+0x157544d]        # 3b07740 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>+0x71c98>
    0x25922f3: add    rax,0x10
    0x25922f7: mov    QWORD PTR [rbx],rax
    0x25922fa: lea    rdi,[rip+0x880d18]        # 2e13019 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1569>
    0x2592301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2592306: mov    DWORD PTR [rbx+0x8],eax
    0x2592309: add    rsp,0x8
    0x259230d: pop    rbx
    0x259230e: pop    r14
    0x2592310: ret
    0x2592311: mov    r14,rax
    0x2592314: mov    rdi,rbx
    0x2592317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259231c: mov    rdi,r14
    0x259231f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25922e0";
}
// XP2 pending 0x2592400
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x2592400: push   rbx
    0x2592401: mov    rbx,rdi
    0x2592404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2592409: mov    rdi,rbx
    0x259240c: pop    rbx
    0x259240d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2592400";
}
// XP2 pending 0x2592420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x2592420: mov    eax,DWORD PTR [rdi+0x8]
    0x2592423: ret
    */
    throw "TODO: reconstruct 0x2592420";
}
// XP2 pending 0x2592430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x2592430: lea    rax,[rip+0x880be2]        # 2e13019 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1569>
    0x2592437: ret
    */
    throw "TODO: reconstruct 0x2592430";
}
// XP2 pending 0x2592440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2592440: mov    rdi,rsi
    0x2592443: jmp    1e2ab40 <GameEffects::Effects::AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2592440";
}
// XP2 pending 0x2592450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2592450: mov    al,0x1
    0x2592452: ret
    */
    throw "TODO: reconstruct 0x2592450";
}
// XP2 pending 0x2592460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2592460: push   r15
    0x2592462: push   r14
    0x2592464: push   rbx
    0x2592465: sub    rsp,0x20
    0x2592469: mov    r14,rdx
    0x259246c: mov    r15,rdi
    0x259246f: lea    rbx,[rsp+0x8]
    0x2592474: mov    rdi,rbx
    0x2592477: call   1edaff0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldChange>::Allocator()@plt>
    0x259247c: lea    rdi,[rsp+0x10]
    0x2592481: mov    rsi,rbx
    0x2592484: call   1f02540 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldChange> const&)@plt>
    0x2592489: mov    rdi,QWORD PTR [rsp+0x10]
    0x259248e: test   rdi,rdi
    0x2592491: je     25924ba
    0x2592493: mov    rsi,r14
    0x2592496: call   1f1ba60 <GameEffects::Effects::AdjustTradeRouteYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259249b: test   al,al
    0x259249d: je     25924ba
    0x259249f: mov    rax,QWORD PTR [rsp+0x10]
    0x25924a4: mov    QWORD PTR [r15],rax
    0x25924a7: mov    rax,QWORD PTR [rsp+0x18]
    0x25924ac: mov    QWORD PTR [r15+0x8],rax
    0x25924b0: xorps  xmm0,xmm0
    0x25924b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25924b8: jmp    25924c1
    0x25924ba: xorps  xmm0,xmm0
    0x25924bd: movups XMMWORD PTR [r15],xmm0
    0x25924c1: lea    rdi,[rsp+0x10]
    0x25924c6: call   1e7aa40 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldChange>::~shared_ptr()@plt>
    0x25924cb: lea    rdi,[rsp+0x8]
    0x25924d0: call   1e3b4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldChange>::~Allocator()@plt>
    0x25924d5: mov    rax,r15
    0x25924d8: add    rsp,0x20
    0x25924dc: pop    rbx
    0x25924dd: pop    r14
    0x25924df: pop    r15
    0x25924e1: ret
    0x25924e2: mov    rbx,rax
    0x25924e5: lea    rdi,[rsp+0x10]
    0x25924ea: call   1e7aa40 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldChange>::~shared_ptr()@plt>
    0x25924ef: jmp    25924f4
    0x25924f1: mov    rbx,rax
    0x25924f4: lea    rdi,[rsp+0x8]
    0x25924f9: call   1e3b4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldChange>::~Allocator()@plt>
    0x25924fe: mov    rdi,rbx
    0x2592501: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2592460";
}
// XP2 pending 0x2592510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2592510: xor    eax,eax
    0x2592512: cmp    QWORD PTR [rsi],0x0
    0x2592516: sete   al
    0x2592519: lea    eax,[rax+rax*4]
    0x259251c: ret
    */
    throw "TODO: reconstruct 0x2592510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>
// XP2 pending 0x24ae5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x24ae5f0: push   r14
    0x24ae5f2: push   rbx
    0x24ae5f3: push   rax
    0x24ae5f4: mov    rbx,rdi
    0x24ae5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ae5fc: mov    rax,QWORD PTR [rip+0x165eedd]        # 3b0d4e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>+0x90538>
    0x24ae603: add    rax,0x10
    0x24ae607: mov    QWORD PTR [rbx],rax
    0x24ae60a: lea    rdi,[rip+0x964a2f]        # 2e13040 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1590>
    0x24ae611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ae616: mov    DWORD PTR [rbx+0x8],eax
    0x24ae619: add    rsp,0x8
    0x24ae61d: pop    rbx
    0x24ae61e: pop    r14
    0x24ae620: ret
    0x24ae621: mov    r14,rax
    0x24ae624: mov    rdi,rbx
    0x24ae627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ae62c: mov    rdi,r14
    0x24ae62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ae5f0";
}
// XP2 pending 0x24ae710
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x24ae710: push   rbx
    0x24ae711: mov    rbx,rdi
    0x24ae714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ae719: mov    rdi,rbx
    0x24ae71c: pop    rbx
    0x24ae71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ae710";
}
// XP2 pending 0x24ae730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x24ae730: mov    eax,DWORD PTR [rdi+0x8]
    0x24ae733: ret
    */
    throw "TODO: reconstruct 0x24ae730";
}
// XP2 pending 0x24ae740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x24ae740: lea    rax,[rip+0x9648f9]        # 2e13040 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1590>
    0x24ae747: ret
    */
    throw "TODO: reconstruct 0x24ae740";
}
// XP2 pending 0x24ae750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ae750: ret
    */
    throw "TODO: reconstruct 0x24ae750";
}
// XP2 pending 0x24ae760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ae760: mov    al,0x1
    0x24ae762: ret
    */
    throw "TODO: reconstruct 0x24ae760";
}
// XP2 pending 0x24ae770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ae770: push   r15
    0x24ae772: push   r14
    0x24ae774: push   rbx
    0x24ae775: sub    rsp,0x20
    0x24ae779: mov    r14,rdx
    0x24ae77c: mov    rbx,rdi
    0x24ae77f: lea    r15,[rsp+0x8]
    0x24ae784: mov    rdi,r15
    0x24ae787: call   1ef5e10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::Allocator()@plt>
    0x24ae78c: lea    rdi,[rsp+0x10]
    0x24ae791: mov    rsi,r15
    0x24ae794: call   1fabb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForDomestic> const&)@plt>
    0x24ae799: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ae79e: test   rdi,rdi
    0x24ae7a1: je     24ae7c6
    0x24ae7a3: mov    rsi,r14
    0x24ae7a6: call   1f330e0 <GameEffects::Effects::AdjustTradeRouteYieldForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ae7ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24ae7b0: mov    QWORD PTR [rbx],rax
    0x24ae7b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ae7b8: mov    QWORD PTR [rbx+0x8],rax
    0x24ae7bc: xorps  xmm0,xmm0
    0x24ae7bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ae7c4: jmp    24ae7cc
    0x24ae7c6: xorps  xmm0,xmm0
    0x24ae7c9: movups XMMWORD PTR [rbx],xmm0
    0x24ae7cc: lea    rdi,[rsp+0x10]
    0x24ae7d1: call   1ea1870 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::~shared_ptr()@plt>
    0x24ae7d6: lea    rdi,[rsp+0x8]
    0x24ae7db: call   1f1bf90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::~Allocator()@plt>
    0x24ae7e0: mov    rax,rbx
    0x24ae7e3: add    rsp,0x20
    0x24ae7e7: pop    rbx
    0x24ae7e8: pop    r14
    0x24ae7ea: pop    r15
    0x24ae7ec: ret
    0x24ae7ed: mov    rbx,rax
    0x24ae7f0: lea    rdi,[rsp+0x10]
    0x24ae7f5: call   1ea1870 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::~shared_ptr()@plt>
    0x24ae7fa: jmp    24ae7ff
    0x24ae7fc: mov    rbx,rax
    0x24ae7ff: lea    rdi,[rsp+0x8]
    0x24ae804: call   1f1bf90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::~Allocator()@plt>
    0x24ae809: mov    rdi,rbx
    0x24ae80c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ae770";
}
// XP2 pending 0x24ae820
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ae820: xor    eax,eax
    0x24ae822: cmp    QWORD PTR [rsi],0x0
    0x24ae826: sete   al
    0x24ae829: lea    eax,[rax+rax*4]
    0x24ae82c: ret
    */
    throw "TODO: reconstruct 0x24ae820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>
// XP2 pending 0x24aeba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::EffectFactory() {
    /* XP2 assembly
    0x24aeba0: push   r14
    0x24aeba2: push   rbx
    0x24aeba3: push   rax
    0x24aeba4: mov    rbx,rdi
    0x24aeba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24aebac: mov    rax,QWORD PTR [rip+0x167228d]        # 3b20e40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>+0xa3dd8>
    0x24aebb3: add    rax,0x10
    0x24aebb7: mov    QWORD PTR [rbx],rax
    0x24aebba: lea    rdi,[rip+0x9644ac]        # 2e1306d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15bd>
    0x24aebc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24aebc6: mov    DWORD PTR [rbx+0x8],eax
    0x24aebc9: add    rsp,0x8
    0x24aebcd: pop    rbx
    0x24aebce: pop    r14
    0x24aebd0: ret
    0x24aebd1: mov    r14,rax
    0x24aebd4: mov    rdi,rbx
    0x24aebd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aebdc: mov    rdi,r14
    0x24aebdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aeba0";
}
// XP2 pending 0x24aecc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x24aecc0: push   rbx
    0x24aecc1: mov    rbx,rdi
    0x24aecc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24aecc9: mov    rdi,rbx
    0x24aeccc: pop    rbx
    0x24aeccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24aecc0";
}
// XP2 pending 0x24aece0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x24aece0: mov    eax,DWORD PTR [rdi+0x8]
    0x24aece3: ret
    */
    throw "TODO: reconstruct 0x24aece0";
}
// XP2 pending 0x24aecf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x24aecf0: lea    rax,[rip+0x964376]        # 2e1306d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15bd>
    0x24aecf7: ret
    */
    throw "TODO: reconstruct 0x24aecf0";
}
// XP2 pending 0x24aed00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24aed00: ret
    */
    throw "TODO: reconstruct 0x24aed00";
}
// XP2 pending 0x24aed10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24aed10: mov    al,0x1
    0x24aed12: ret
    */
    throw "TODO: reconstruct 0x24aed10";
}
// XP2 pending 0x24aed20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24aed20: push   r15
    0x24aed22: push   r14
    0x24aed24: push   rbx
    0x24aed25: sub    rsp,0x20
    0x24aed29: mov    r14,rdx
    0x24aed2c: mov    rbx,rdi
    0x24aed2f: lea    r15,[rsp+0x8]
    0x24aed34: mov    rdi,r15
    0x24aed37: call   1fa7780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::Allocator()@plt>
    0x24aed3c: lea    rdi,[rsp+0x10]
    0x24aed41: mov    rsi,r15
    0x24aed44: call   1f772a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForInternational> const&)@plt>
    0x24aed49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24aed4e: test   rdi,rdi
    0x24aed51: je     24aed76
    0x24aed53: mov    rsi,r14
    0x24aed56: call   1e9be50 <GameEffects::Effects::AdjustTradeRouteYieldForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24aed5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24aed60: mov    QWORD PTR [rbx],rax
    0x24aed63: mov    rax,QWORD PTR [rsp+0x18]
    0x24aed68: mov    QWORD PTR [rbx+0x8],rax
    0x24aed6c: xorps  xmm0,xmm0
    0x24aed6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24aed74: jmp    24aed7c
    0x24aed76: xorps  xmm0,xmm0
    0x24aed79: movups XMMWORD PTR [rbx],xmm0
    0x24aed7c: lea    rdi,[rsp+0x10]
    0x24aed81: call   1f292d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::~shared_ptr()@plt>
    0x24aed86: lea    rdi,[rsp+0x8]
    0x24aed8b: call   1f91ec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::~Allocator()@plt>
    0x24aed90: mov    rax,rbx
    0x24aed93: add    rsp,0x20
    0x24aed97: pop    rbx
    0x24aed98: pop    r14
    0x24aed9a: pop    r15
    0x24aed9c: ret
    0x24aed9d: mov    rbx,rax
    0x24aeda0: lea    rdi,[rsp+0x10]
    0x24aeda5: call   1f292d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::~shared_ptr()@plt>
    0x24aedaa: jmp    24aedaf
    0x24aedac: mov    rbx,rax
    0x24aedaf: lea    rdi,[rsp+0x8]
    0x24aedb4: call   1f91ec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::~Allocator()@plt>
    0x24aedb9: mov    rdi,rbx
    0x24aedbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24aed20";
}
// XP2 pending 0x24aedd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24aedd0: xor    eax,eax
    0x24aedd2: cmp    QWORD PTR [rsi],0x0
    0x24aedd6: sete   al
    0x24aedd9: lea    eax,[rax+rax*4]
    0x24aeddc: ret
    */
    throw "TODO: reconstruct 0x24aedd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>
// XP2 pending 0x24af150
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::EffectFactory() {
    /* XP2 assembly
    0x24af150: push   r14
    0x24af152: push   rbx
    0x24af153: push   rax
    0x24af154: mov    rbx,rdi
    0x24af157: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24af15c: mov    rax,QWORD PTR [rip+0x166276d]        # 3b118d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>+0x947a8>
    0x24af163: add    rax,0x10
    0x24af167: mov    QWORD PTR [rbx],rax
    0x24af16a: lea    rdi,[rip+0x9e9804]        # 2e98975 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3245>
    0x24af171: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24af176: mov    DWORD PTR [rbx+0x8],eax
    0x24af179: add    rsp,0x8
    0x24af17d: pop    rbx
    0x24af17e: pop    r14
    0x24af180: ret
    0x24af181: mov    r14,rax
    0x24af184: mov    rdi,rbx
    0x24af187: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24af18c: mov    rdi,r14
    0x24af18f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24af150";
}
// XP2 pending 0x24af270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::~EffectFactory() {
    /* XP2 assembly
    0x24af270: push   rbx
    0x24af271: mov    rbx,rdi
    0x24af274: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24af279: mov    rdi,rbx
    0x24af27c: pop    rbx
    0x24af27d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24af270";
}
// XP2 pending 0x24af290
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::GetTypeId() const {
    /* XP2 assembly
    0x24af290: mov    eax,DWORD PTR [rdi+0x8]
    0x24af293: ret
    */
    throw "TODO: reconstruct 0x24af290";
}
// XP2 pending 0x24af2a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::GetTypeName() const {
    /* XP2 assembly
    0x24af2a0: lea    rax,[rip+0x9e96ce]        # 2e98975 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3245>
    0x24af2a7: ret
    */
    throw "TODO: reconstruct 0x24af2a0";
}
// XP2 pending 0x24af2b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24af2b0: ret
    */
    throw "TODO: reconstruct 0x24af2b0";
}
// XP2 pending 0x24af2c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24af2c0: mov    al,0x1
    0x24af2c2: ret
    */
    throw "TODO: reconstruct 0x24af2c0";
}
// XP2 pending 0x24af2d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24af2d0: push   r15
    0x24af2d2: push   r14
    0x24af2d4: push   rbx
    0x24af2d5: sub    rsp,0x20
    0x24af2d9: mov    r14,rdx
    0x24af2dc: mov    rbx,rdi
    0x24af2df: lea    r15,[rsp+0x8]
    0x24af2e4: mov    rdi,r15
    0x24af2e7: call   1fb2440 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::Allocator()@plt>
    0x24af2ec: lea    rdi,[rsp+0x10]
    0x24af2f1: mov    rsi,r15
    0x24af2f4: call   1f76e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldFromOthers> const&)@plt>
    0x24af2f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24af2fe: test   rdi,rdi
    0x24af301: je     24af326
    0x24af303: mov    rsi,r14
    0x24af306: call   1ead980 <GameEffects::Effects::AdjustTradeRouteYieldFromOthers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24af30b: mov    rax,QWORD PTR [rsp+0x10]
    0x24af310: mov    QWORD PTR [rbx],rax
    0x24af313: mov    rax,QWORD PTR [rsp+0x18]
    0x24af318: mov    QWORD PTR [rbx+0x8],rax
    0x24af31c: xorps  xmm0,xmm0
    0x24af31f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24af324: jmp    24af32c
    0x24af326: xorps  xmm0,xmm0
    0x24af329: movups XMMWORD PTR [rbx],xmm0
    0x24af32c: lea    rdi,[rsp+0x10]
    0x24af331: call   1e6c600 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::~shared_ptr()@plt>
    0x24af336: lea    rdi,[rsp+0x8]
    0x24af33b: call   1f425c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::~Allocator()@plt>
    0x24af340: mov    rax,rbx
    0x24af343: add    rsp,0x20
    0x24af347: pop    rbx
    0x24af348: pop    r14
    0x24af34a: pop    r15
    0x24af34c: ret
    0x24af34d: mov    rbx,rax
    0x24af350: lea    rdi,[rsp+0x10]
    0x24af355: call   1e6c600 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::~shared_ptr()@plt>
    0x24af35a: jmp    24af35f
    0x24af35c: mov    rbx,rax
    0x24af35f: lea    rdi,[rsp+0x8]
    0x24af364: call   1f425c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::~Allocator()@plt>
    0x24af369: mov    rdi,rbx
    0x24af36c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24af2d0";
}
// XP2 pending 0x24af380
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldFromOthers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24af380: xor    eax,eax
    0x24af382: cmp    QWORD PTR [rsi],0x0
    0x24af386: sete   al
    0x24af389: lea    eax,[rax+rax*4]
    0x24af38c: ret
    */
    throw "TODO: reconstruct 0x24af380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>
// XP2 pending 0x24af6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x24af6f0: push   r14
    0x24af6f2: push   rbx
    0x24af6f3: push   rax
    0x24af6f4: mov    rbx,rdi
    0x24af6f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24af6fc: mov    rax,QWORD PTR [rip+0x165d7fd]        # 3b0cf00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>+0x8fd18>
    0x24af703: add    rax,0x10
    0x24af707: mov    QWORD PTR [rbx],rax
    0x24af70a: lea    rdi,[rip+0x9e9290]        # 2e989a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3271>
    0x24af711: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24af716: mov    DWORD PTR [rbx+0x8],eax
    0x24af719: add    rsp,0x8
    0x24af71d: pop    rbx
    0x24af71e: pop    r14
    0x24af720: ret
    0x24af721: mov    r14,rax
    0x24af724: mov    rdi,rbx
    0x24af727: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24af72c: mov    rdi,r14
    0x24af72f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24af6f0";
}
// XP2 pending 0x24af810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x24af810: push   rbx
    0x24af811: mov    rbx,rdi
    0x24af814: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24af819: mov    rdi,rbx
    0x24af81c: pop    rbx
    0x24af81d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24af810";
}
// XP2 pending 0x24af830
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x24af830: mov    eax,DWORD PTR [rdi+0x8]
    0x24af833: ret
    */
    throw "TODO: reconstruct 0x24af830";
}
// XP2 pending 0x24af840
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x24af840: lea    rax,[rip+0x9e915a]        # 2e989a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3271>
    0x24af847: ret
    */
    throw "TODO: reconstruct 0x24af840";
}
// XP2 pending 0x24af850
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24af850: ret
    */
    throw "TODO: reconstruct 0x24af850";
}
// XP2 pending 0x24af860
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24af860: mov    al,0x1
    0x24af862: ret
    */
    throw "TODO: reconstruct 0x24af860";
}
// XP2 pending 0x24af870
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24af870: push   r15
    0x24af872: push   r14
    0x24af874: push   rbx
    0x24af875: sub    rsp,0x20
    0x24af879: mov    r14,rdx
    0x24af87c: mov    rbx,rdi
    0x24af87f: lea    r15,[rsp+0x8]
    0x24af884: mov    rdi,r15
    0x24af887: call   1e20f60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::Allocator()@plt>
    0x24af88c: lea    rdi,[rsp+0x10]
    0x24af891: mov    rsi,r15
    0x24af894: call   1f4b6f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic> const&)@plt>
    0x24af899: mov    rdi,QWORD PTR [rsp+0x10]
    0x24af89e: test   rdi,rdi
    0x24af8a1: je     24af8c6
    0x24af8a3: mov    rsi,r14
    0x24af8a6: call   1f59f80 <GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24af8ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24af8b0: mov    QWORD PTR [rbx],rax
    0x24af8b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24af8b8: mov    QWORD PTR [rbx+0x8],rax
    0x24af8bc: xorps  xmm0,xmm0
    0x24af8bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24af8c4: jmp    24af8cc
    0x24af8c6: xorps  xmm0,xmm0
    0x24af8c9: movups XMMWORD PTR [rbx],xmm0
    0x24af8cc: lea    rdi,[rsp+0x10]
    0x24af8d1: call   1f397a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::~shared_ptr()@plt>
    0x24af8d6: lea    rdi,[rsp+0x8]
    0x24af8db: call   1f4a500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::~Allocator()@plt>
    0x24af8e0: mov    rax,rbx
    0x24af8e3: add    rsp,0x20
    0x24af8e7: pop    rbx
    0x24af8e8: pop    r14
    0x24af8ea: pop    r15
    0x24af8ec: ret
    0x24af8ed: mov    rbx,rax
    0x24af8f0: lea    rdi,[rsp+0x10]
    0x24af8f5: call   1f397a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::~shared_ptr()@plt>
    0x24af8fa: jmp    24af8ff
    0x24af8fc: mov    rbx,rax
    0x24af8ff: lea    rdi,[rsp+0x8]
    0x24af904: call   1f4a500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::~Allocator()@plt>
    0x24af909: mov    rdi,rbx
    0x24af90c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24af870";
}
// XP2 pending 0x24af920
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24af920: xor    eax,eax
    0x24af922: cmp    QWORD PTR [rsi],0x0
    0x24af926: sete   al
    0x24af929: lea    eax,[rax+rax*4]
    0x24af92c: ret
    */
    throw "TODO: reconstruct 0x24af920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>
// XP2 pending 0x2592860
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::EffectFactory() {
    /* XP2 assembly
    0x2592860: push   r14
    0x2592862: push   rbx
    0x2592863: push   rax
    0x2592864: mov    rbx,rdi
    0x2592867: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259286c: mov    rax,QWORD PTR [rip+0x1584565]        # 3b16dd8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>+0x81270>
    0x2592873: add    rax,0x10
    0x2592877: mov    QWORD PTR [rbx],rax
    0x259287a: lea    rdi,[rip+0x90c513]        # 2e9ed94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9664>
    0x2592881: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2592886: mov    DWORD PTR [rbx+0x8],eax
    0x2592889: add    rsp,0x8
    0x259288d: pop    rbx
    0x259288e: pop    r14
    0x2592890: ret
    0x2592891: mov    r14,rax
    0x2592894: mov    rdi,rbx
    0x2592897: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259289c: mov    rdi,r14
    0x259289f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2592860";
}
// XP2 pending 0x2592980
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x2592980: push   rbx
    0x2592981: mov    rbx,rdi
    0x2592984: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2592989: mov    rdi,rbx
    0x259298c: pop    rbx
    0x259298d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2592980";
}
// XP2 pending 0x25929a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x25929a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25929a3: ret
    */
    throw "TODO: reconstruct 0x25929a0";
}
// XP2 pending 0x25929b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x25929b0: lea    rax,[rip+0x90c3dd]        # 2e9ed94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9664>
    0x25929b7: ret
    */
    throw "TODO: reconstruct 0x25929b0";
}
// XP2 pending 0x25929c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25929c0: ret
    */
    throw "TODO: reconstruct 0x25929c0";
}
// XP2 pending 0x25929d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25929d0: mov    al,0x1
    0x25929d2: ret
    */
    throw "TODO: reconstruct 0x25929d0";
}
// XP2 pending 0x25929e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25929e0: push   r15
    0x25929e2: push   r14
    0x25929e4: push   rbx
    0x25929e5: sub    rsp,0x20
    0x25929e9: mov    r14,rdx
    0x25929ec: mov    rbx,rdi
    0x25929ef: lea    r15,[rsp+0x8]
    0x25929f4: mov    rdi,r15
    0x25929f7: call   1f38270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::Allocator()@plt>
    0x25929fc: lea    rdi,[rsp+0x10]
    0x2592a01: mov    rsi,r15
    0x2592a04: call   1f21f60 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational> const&)@plt>
    0x2592a09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2592a0e: test   rdi,rdi
    0x2592a11: je     2592a36
    0x2592a13: mov    rsi,r14
    0x2592a16: call   1ef7e70 <GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2592a1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2592a20: mov    QWORD PTR [rbx],rax
    0x2592a23: mov    rax,QWORD PTR [rsp+0x18]
    0x2592a28: mov    QWORD PTR [rbx+0x8],rax
    0x2592a2c: xorps  xmm0,xmm0
    0x2592a2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2592a34: jmp    2592a3c
    0x2592a36: xorps  xmm0,xmm0
    0x2592a39: movups XMMWORD PTR [rbx],xmm0
    0x2592a3c: lea    rdi,[rsp+0x10]
    0x2592a41: call   1f681d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::~shared_ptr()@plt>
    0x2592a46: lea    rdi,[rsp+0x8]
    0x2592a4b: call   1f59f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::~Allocator()@plt>
    0x2592a50: mov    rax,rbx
    0x2592a53: add    rsp,0x20
    0x2592a57: pop    rbx
    0x2592a58: pop    r14
    0x2592a5a: pop    r15
    0x2592a5c: ret
    0x2592a5d: mov    rbx,rax
    0x2592a60: lea    rdi,[rsp+0x10]
    0x2592a65: call   1f681d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::~shared_ptr()@plt>
    0x2592a6a: jmp    2592a6f
    0x2592a6c: mov    rbx,rax
    0x2592a6f: lea    rdi,[rsp+0x8]
    0x2592a74: call   1f59f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::~Allocator()@plt>
    0x2592a79: mov    rdi,rbx
    0x2592a7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25929e0";
}
// XP2 pending 0x2592a90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2592a90: xor    eax,eax
    0x2592a92: cmp    QWORD PTR [rsi],0x0
    0x2592a96: sete   al
    0x2592a99: lea    eax,[rax+rax*4]
    0x2592a9c: ret
    */
    throw "TODO: reconstruct 0x2592a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>
// XP2 pending 0x2592e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::EffectFactory() {
    /* XP2 assembly
    0x2592e00: push   r14
    0x2592e02: push   rbx
    0x2592e03: push   rax
    0x2592e04: mov    rbx,rdi
    0x2592e07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2592e0c: mov    rax,QWORD PTR [rip+0x1574c75]        # 3b07a88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>+0x71e60>
    0x2592e13: add    rax,0x10
    0x2592e17: mov    QWORD PTR [rbx],rax
    0x2592e1a: lea    rdi,[rip+0x88027e]        # 2e1309f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15ef>
    0x2592e21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2592e26: mov    DWORD PTR [rbx+0x8],eax
    0x2592e29: add    rsp,0x8
    0x2592e2d: pop    rbx
    0x2592e2e: pop    r14
    0x2592e30: ret
    0x2592e31: mov    r14,rax
    0x2592e34: mov    rdi,rbx
    0x2592e37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2592e3c: mov    rdi,r14
    0x2592e3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2592e00";
}
// XP2 pending 0x2592f20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::~EffectFactory() {
    /* XP2 assembly
    0x2592f20: push   rbx
    0x2592f21: mov    rbx,rdi
    0x2592f24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2592f29: mov    rdi,rbx
    0x2592f2c: pop    rbx
    0x2592f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2592f20";
}
// XP2 pending 0x2592f40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::GetTypeId() const {
    /* XP2 assembly
    0x2592f40: mov    eax,DWORD PTR [rdi+0x8]
    0x2592f43: ret
    */
    throw "TODO: reconstruct 0x2592f40";
}
// XP2 pending 0x2592f50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::GetTypeName() const {
    /* XP2 assembly
    0x2592f50: lea    rax,[rip+0x880148]        # 2e1309f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15ef>
    0x2592f57: ret
    */
    throw "TODO: reconstruct 0x2592f50";
}
// XP2 pending 0x2592f60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2592f60: ret
    */
    throw "TODO: reconstruct 0x2592f60";
}
// XP2 pending 0x2592f70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2592f70: mov    al,0x1
    0x2592f72: ret
    */
    throw "TODO: reconstruct 0x2592f70";
}
// XP2 pending 0x2592f80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2592f80: push   r15
    0x2592f82: push   r14
    0x2592f84: push   rbx
    0x2592f85: sub    rsp,0x20
    0x2592f89: mov    r14,rdx
    0x2592f8c: mov    rbx,rdi
    0x2592f8f: lea    r15,[rsp+0x8]
    0x2592f94: mov    rdi,r15
    0x2592f97: call   1e6cd90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::Allocator()@plt>
    0x2592f9c: lea    rdi,[rsp+0x10]
    0x2592fa1: mov    rsi,r15
    0x2592fa4: call   1e0cb10 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldToOthers> std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldToOthers>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldToOthers> const&)@plt>
    0x2592fa9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2592fae: test   rdi,rdi
    0x2592fb1: je     2592fd6
    0x2592fb3: mov    rsi,r14
    0x2592fb6: call   1e1f190 <GameEffects::Effects::AdjustTradeRouteYieldToOthers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2592fbb: mov    rax,QWORD PTR [rsp+0x10]
    0x2592fc0: mov    QWORD PTR [rbx],rax
    0x2592fc3: mov    rax,QWORD PTR [rsp+0x18]
    0x2592fc8: mov    QWORD PTR [rbx+0x8],rax
    0x2592fcc: xorps  xmm0,xmm0
    0x2592fcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2592fd4: jmp    2592fdc
    0x2592fd6: xorps  xmm0,xmm0
    0x2592fd9: movups XMMWORD PTR [rbx],xmm0
    0x2592fdc: lea    rdi,[rsp+0x10]
    0x2592fe1: call   1e3d4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::~shared_ptr()@plt>
    0x2592fe6: lea    rdi,[rsp+0x8]
    0x2592feb: call   1e5d140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::~Allocator()@plt>
    0x2592ff0: mov    rax,rbx
    0x2592ff3: add    rsp,0x20
    0x2592ff7: pop    rbx
    0x2592ff8: pop    r14
    0x2592ffa: pop    r15
    0x2592ffc: ret
    0x2592ffd: mov    rbx,rax
    0x2593000: lea    rdi,[rsp+0x10]
    0x2593005: call   1e3d4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::~shared_ptr()@plt>
    0x259300a: jmp    259300f
    0x259300c: mov    rbx,rax
    0x259300f: lea    rdi,[rsp+0x8]
    0x2593014: call   1e5d140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::~Allocator()@plt>
    0x2593019: mov    rdi,rbx
    0x259301c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2592f80";
}
// XP2 pending 0x2593030
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldToOthers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2593030: xor    eax,eax
    0x2593032: cmp    QWORD PTR [rsi],0x0
    0x2593036: sete   al
    0x2593039: lea    eax,[rax+rax*4]
    0x259303c: ret
    */
    throw "TODO: reconstruct 0x2593030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>
// XP2 pending 0x25933b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::EffectFactory() {
    /* XP2 assembly
    0x25933b0: push   r14
    0x25933b2: push   rbx
    0x25933b3: push   rax
    0x25933b4: mov    rbx,rdi
    0x25933b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25933bc: mov    rax,QWORD PTR [rip+0x1575b15]        # 3b08ed8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>+0x731f0>
    0x25933c3: add    rax,0x10
    0x25933c7: mov    QWORD PTR [rbx],rax
    0x25933ca: lea    rdi,[rip+0x90ba0c]        # 2e9eddd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96ad>
    0x25933d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25933d6: mov    DWORD PTR [rbx+0x8],eax
    0x25933d9: add    rsp,0x8
    0x25933dd: pop    rbx
    0x25933de: pop    r14
    0x25933e0: ret
    0x25933e1: mov    r14,rax
    0x25933e4: mov    rdi,rbx
    0x25933e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25933ec: mov    rdi,r14
    0x25933ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25933b0";
}
// XP2 pending 0x25934d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::~EffectFactory() {
    /* XP2 assembly
    0x25934d0: push   rbx
    0x25934d1: mov    rbx,rdi
    0x25934d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25934d9: mov    rdi,rbx
    0x25934dc: pop    rbx
    0x25934dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25934d0";
}
// XP2 pending 0x25934f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::GetTypeId() const {
    /* XP2 assembly
    0x25934f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25934f3: ret
    */
    throw "TODO: reconstruct 0x25934f0";
}
// XP2 pending 0x2593500
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::GetTypeName() const {
    /* XP2 assembly
    0x2593500: lea    rax,[rip+0x90b8d6]        # 2e9eddd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96ad>
    0x2593507: ret
    */
    throw "TODO: reconstruct 0x2593500";
}
// XP2 pending 0x2593510
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2593510: ret
    */
    throw "TODO: reconstruct 0x2593510";
}
// XP2 pending 0x2593520
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2593520: mov    al,0x1
    0x2593522: ret
    */
    throw "TODO: reconstruct 0x2593520";
}
// XP2 pending 0x2593530
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2593530: push   r15
    0x2593532: push   r14
    0x2593534: push   rbx
    0x2593535: sub    rsp,0x20
    0x2593539: mov    r14,rdx
    0x259353c: mov    rbx,rdi
    0x259353f: lea    r15,[rsp+0x8]
    0x2593544: mov    rdi,r15
    0x2593547: call   1fa7ff0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTraitAmenity>::Allocator()@plt>
    0x259354c: lea    rdi,[rsp+0x10]
    0x2593551: mov    rsi,r15
    0x2593554: call   1e79e20 <std::__1::shared_ptr<GameEffects::Effects::AdjustTraitAmenity> std::__1::shared_ptr<GameEffects::Effects::AdjustTraitAmenity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTraitAmenity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTraitAmenity> const&)@plt>
    0x2593559: mov    rdi,QWORD PTR [rsp+0x10]
    0x259355e: test   rdi,rdi
    0x2593561: je     2593586
    0x2593563: mov    rsi,r14
    0x2593566: call   1f3c0d0 <GameEffects::Effects::AdjustTraitAmenity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259356b: mov    rax,QWORD PTR [rsp+0x10]
    0x2593570: mov    QWORD PTR [rbx],rax
    0x2593573: mov    rax,QWORD PTR [rsp+0x18]
    0x2593578: mov    QWORD PTR [rbx+0x8],rax
    0x259357c: xorps  xmm0,xmm0
    0x259357f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2593584: jmp    259358c
    0x2593586: xorps  xmm0,xmm0
    0x2593589: movups XMMWORD PTR [rbx],xmm0
    0x259358c: lea    rdi,[rsp+0x10]
    0x2593591: call   1f7d200 <std::__1::shared_ptr<GameEffects::Effects::AdjustTraitAmenity>::~shared_ptr()@plt>
    0x2593596: lea    rdi,[rsp+0x8]
    0x259359b: call   1f5d060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTraitAmenity>::~Allocator()@plt>
    0x25935a0: mov    rax,rbx
    0x25935a3: add    rsp,0x20
    0x25935a7: pop    rbx
    0x25935a8: pop    r14
    0x25935aa: pop    r15
    0x25935ac: ret
    0x25935ad: mov    rbx,rax
    0x25935b0: lea    rdi,[rsp+0x10]
    0x25935b5: call   1f7d200 <std::__1::shared_ptr<GameEffects::Effects::AdjustTraitAmenity>::~shared_ptr()@plt>
    0x25935ba: jmp    25935bf
    0x25935bc: mov    rbx,rax
    0x25935bf: lea    rdi,[rsp+0x8]
    0x25935c4: call   1f5d060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustTraitAmenity>::~Allocator()@plt>
    0x25935c9: mov    rdi,rbx
    0x25935cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2593530";
}
// XP2 pending 0x25935e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTraitAmenity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25935e0: xor    eax,eax
    0x25935e2: cmp    QWORD PTR [rsi],0x0
    0x25935e6: sete   al
    0x25935e9: lea    eax,[rax+rax*4]
    0x25935ec: ret
    */
    throw "TODO: reconstruct 0x25935e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>
// XP2 pending 0x260f8f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::EffectFactory() {
    /* XP2 assembly
    0x260f8f0: push   r14
    0x260f8f2: push   rbx
    0x260f8f3: push   rax
    0x260f8f4: mov    rbx,rdi
    0x260f8f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260f8fc: mov    rax,QWORD PTR [rip+0x150c4e5]        # 3b1bde8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>+0x785f0>
    0x260f903: add    rax,0x10
    0x260f907: mov    QWORD PTR [rbx],rax
    0x260f90a: lea    rdi,[rip+0x89425b]        # 2ea3b6c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe43c>
    0x260f911: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260f916: mov    DWORD PTR [rbx+0x8],eax
    0x260f919: add    rsp,0x8
    0x260f91d: pop    rbx
    0x260f91e: pop    r14
    0x260f920: ret
    0x260f921: mov    r14,rax
    0x260f924: mov    rdi,rbx
    0x260f927: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260f92c: mov    rdi,r14
    0x260f92f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260f8f0";
}
// XP2 pending 0x260fa10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::~EffectFactory() {
    /* XP2 assembly
    0x260fa10: push   rbx
    0x260fa11: mov    rbx,rdi
    0x260fa14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260fa19: mov    rdi,rbx
    0x260fa1c: pop    rbx
    0x260fa1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260fa10";
}
// XP2 pending 0x260fa30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::GetTypeId() const {
    /* XP2 assembly
    0x260fa30: mov    eax,DWORD PTR [rdi+0x8]
    0x260fa33: ret
    */
    throw "TODO: reconstruct 0x260fa30";
}
// XP2 pending 0x260fa40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::GetTypeName() const {
    /* XP2 assembly
    0x260fa40: lea    rax,[rip+0x894125]        # 2ea3b6c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe43c>
    0x260fa47: ret
    */
    throw "TODO: reconstruct 0x260fa40";
}
// XP2 pending 0x260fa50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260fa50: ret
    */
    throw "TODO: reconstruct 0x260fa50";
}
// XP2 pending 0x260fa60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260fa60: mov    al,0x1
    0x260fa62: ret
    */
    throw "TODO: reconstruct 0x260fa60";
}
// XP2 pending 0x260fa70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260fa70: push   r15
    0x260fa72: push   r14
    0x260fa74: push   rbx
    0x260fa75: sub    rsp,0x20
    0x260fa79: mov    r14,rdx
    0x260fa7c: mov    rbx,rdi
    0x260fa7f: lea    r15,[rsp+0x8]
    0x260fa84: mov    rdi,r15
    0x260fa87: call   1ea0b00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::Allocator()@plt>
    0x260fa8c: lea    rdi,[rsp+0x10]
    0x260fa91: mov    rsi,r15
    0x260fa94: call   1f5a890 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid> const&)@plt>
    0x260fa99: mov    rdi,QWORD PTR [rsp+0x10]
    0x260fa9e: test   rdi,rdi
    0x260faa1: je     260fac6
    0x260faa3: mov    rsi,r14
    0x260faa6: call   1fa29d0 <GameEffects::Effects::AdjustUnitAdvancedCoastalRaid::Initialize(GameEffects::EffectParameters const&)@plt>
    0x260faab: mov    rax,QWORD PTR [rsp+0x10]
    0x260fab0: mov    QWORD PTR [rbx],rax
    0x260fab3: mov    rax,QWORD PTR [rsp+0x18]
    0x260fab8: mov    QWORD PTR [rbx+0x8],rax
    0x260fabc: xorps  xmm0,xmm0
    0x260fabf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x260fac4: jmp    260facc
    0x260fac6: xorps  xmm0,xmm0
    0x260fac9: movups XMMWORD PTR [rbx],xmm0
    0x260facc: lea    rdi,[rsp+0x10]
    0x260fad1: call   1eb9c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::~shared_ptr()@plt>
    0x260fad6: lea    rdi,[rsp+0x8]
    0x260fadb: call   1e60da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::~Allocator()@plt>
    0x260fae0: mov    rax,rbx
    0x260fae3: add    rsp,0x20
    0x260fae7: pop    rbx
    0x260fae8: pop    r14
    0x260faea: pop    r15
    0x260faec: ret
    0x260faed: mov    rbx,rax
    0x260faf0: lea    rdi,[rsp+0x10]
    0x260faf5: call   1eb9c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::~shared_ptr()@plt>
    0x260fafa: jmp    260faff
    0x260fafc: mov    rbx,rax
    0x260faff: lea    rdi,[rsp+0x8]
    0x260fb04: call   1e60da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::~Allocator()@plt>
    0x260fb09: mov    rdi,rbx
    0x260fb0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260fa70";
}
// XP2 pending 0x260fb20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedCoastalRaid>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x260fb20: xor    eax,eax
    0x260fb22: cmp    QWORD PTR [rsi],0x0
    0x260fb26: sete   al
    0x260fb29: lea    eax,[rax+rax*4]
    0x260fb2c: ret
    */
    throw "TODO: reconstruct 0x260fb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>
// XP2 pending 0x24afc90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::EffectFactory() {
    /* XP2 assembly
    0x24afc90: push   r14
    0x24afc92: push   rbx
    0x24afc93: push   rax
    0x24afc94: mov    rbx,rdi
    0x24afc97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24afc9c: mov    rax,QWORD PTR [rip+0x1670a05]        # 3b206a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>+0xa3400>
    0x24afca3: add    rax,0x10
    0x24afca7: mov    QWORD PTR [rbx],rax
    0x24afcaa: lea    rdi,[rip+0x9e8d34]        # 2e989e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32b5>
    0x24afcb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24afcb6: mov    DWORD PTR [rbx+0x8],eax
    0x24afcb9: add    rsp,0x8
    0x24afcbd: pop    rbx
    0x24afcbe: pop    r14
    0x24afcc0: ret
    0x24afcc1: mov    r14,rax
    0x24afcc4: mov    rdi,rbx
    0x24afcc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24afccc: mov    rdi,r14
    0x24afccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24afc90";
}
// XP2 pending 0x24afdb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::~EffectFactory() {
    /* XP2 assembly
    0x24afdb0: push   rbx
    0x24afdb1: mov    rbx,rdi
    0x24afdb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24afdb9: mov    rdi,rbx
    0x24afdbc: pop    rbx
    0x24afdbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24afdb0";
}
// XP2 pending 0x24afdd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::GetTypeId() const {
    /* XP2 assembly
    0x24afdd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24afdd3: ret
    */
    throw "TODO: reconstruct 0x24afdd0";
}
// XP2 pending 0x24afde0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::GetTypeName() const {
    /* XP2 assembly
    0x24afde0: lea    rax,[rip+0x9e8bfe]        # 2e989e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32b5>
    0x24afde7: ret
    */
    throw "TODO: reconstruct 0x24afde0";
}
// XP2 pending 0x24afdf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24afdf0: ret
    */
    throw "TODO: reconstruct 0x24afdf0";
}
// XP2 pending 0x24afe00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24afe00: mov    al,0x1
    0x24afe02: ret
    */
    throw "TODO: reconstruct 0x24afe00";
}
// XP2 pending 0x24afe10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24afe10: push   r15
    0x24afe12: push   r14
    0x24afe14: push   rbx
    0x24afe15: sub    rsp,0x20
    0x24afe19: mov    r14,rdx
    0x24afe1c: mov    rbx,rdi
    0x24afe1f: lea    r15,[rsp+0x8]
    0x24afe24: mov    rdi,r15
    0x24afe27: call   1f0ef80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedPillaging>::Allocator()@plt>
    0x24afe2c: lea    rdi,[rsp+0x10]
    0x24afe31: mov    rsi,r15
    0x24afe34: call   1eebaa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedPillaging> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedPillaging>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedPillaging>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedPillaging> const&)@plt>
    0x24afe39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24afe3e: test   rdi,rdi
    0x24afe41: je     24afe66
    0x24afe43: mov    rsi,r14
    0x24afe46: call   1f63670 <GameEffects::Effects::AdjustUnitAdvancedPillaging::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24afe4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24afe50: mov    QWORD PTR [rbx],rax
    0x24afe53: mov    rax,QWORD PTR [rsp+0x18]
    0x24afe58: mov    QWORD PTR [rbx+0x8],rax
    0x24afe5c: xorps  xmm0,xmm0
    0x24afe5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24afe64: jmp    24afe6c
    0x24afe66: xorps  xmm0,xmm0
    0x24afe69: movups XMMWORD PTR [rbx],xmm0
    0x24afe6c: lea    rdi,[rsp+0x10]
    0x24afe71: call   1f1be10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedPillaging>::~shared_ptr()@plt>
    0x24afe76: lea    rdi,[rsp+0x8]
    0x24afe7b: call   1e3d3f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedPillaging>::~Allocator()@plt>
    0x24afe80: mov    rax,rbx
    0x24afe83: add    rsp,0x20
    0x24afe87: pop    rbx
    0x24afe88: pop    r14
    0x24afe8a: pop    r15
    0x24afe8c: ret
    0x24afe8d: mov    rbx,rax
    0x24afe90: lea    rdi,[rsp+0x10]
    0x24afe95: call   1f1be10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAdvancedPillaging>::~shared_ptr()@plt>
    0x24afe9a: jmp    24afe9f
    0x24afe9c: mov    rbx,rax
    0x24afe9f: lea    rdi,[rsp+0x8]
    0x24afea4: call   1e3d3f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAdvancedPillaging>::~Allocator()@plt>
    0x24afea9: mov    rdi,rbx
    0x24afeac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24afe10";
}
// XP2 pending 0x24afec0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24afec0: xor    eax,eax
    0x24afec2: cmp    QWORD PTR [rsi],0x0
    0x24afec6: sete   al
    0x24afec9: lea    eax,[rax+rax*4]
    0x24afecc: ret
    */
    throw "TODO: reconstruct 0x24afec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>
// XP2 pending 0x260fe50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x260fe50: push   r14
    0x260fe52: push   rbx
    0x260fe53: push   rax
    0x260fe54: mov    rbx,rdi
    0x260fe57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x260fe5c: mov    rax,QWORD PTR [rip+0x14ff725]        # 3b0f588 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>+0x6bcd0>
    0x260fe63: add    rax,0x10
    0x260fe67: mov    QWORD PTR [rbx],rax
    0x260fe6a: lea    rdi,[rip+0x893d3b]        # 2ea3bac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe47c>
    0x260fe71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x260fe76: mov    DWORD PTR [rbx+0x8],eax
    0x260fe79: add    rsp,0x8
    0x260fe7d: pop    rbx
    0x260fe7e: pop    r14
    0x260fe80: ret
    0x260fe81: mov    r14,rax
    0x260fe84: mov    rdi,rbx
    0x260fe87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260fe8c: mov    rdi,r14
    0x260fe8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260fe50";
}
// XP2 pending 0x260ff70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x260ff70: push   rbx
    0x260ff71: mov    rbx,rdi
    0x260ff74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x260ff79: mov    rdi,rbx
    0x260ff7c: pop    rbx
    0x260ff7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x260ff70";
}
// XP2 pending 0x260ff90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x260ff90: mov    eax,DWORD PTR [rdi+0x8]
    0x260ff93: ret
    */
    throw "TODO: reconstruct 0x260ff90";
}
// XP2 pending 0x260ffa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x260ffa0: lea    rax,[rip+0x893c05]        # 2ea3bac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe47c>
    0x260ffa7: ret
    */
    throw "TODO: reconstruct 0x260ffa0";
}
// XP2 pending 0x260ffb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x260ffb0: ret
    */
    throw "TODO: reconstruct 0x260ffb0";
}
// XP2 pending 0x260ffc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x260ffc0: mov    al,0x1
    0x260ffc2: ret
    */
    throw "TODO: reconstruct 0x260ffc0";
}
// XP2 pending 0x260ffd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x260ffd0: push   r15
    0x260ffd2: push   r14
    0x260ffd4: push   rbx
    0x260ffd5: sub    rsp,0x20
    0x260ffd9: mov    r14,rdx
    0x260ffdc: mov    rbx,rdi
    0x260ffdf: lea    r15,[rsp+0x8]
    0x260ffe4: mov    rdi,r15
    0x260ffe7: call   1e72430 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::Allocator()@plt>
    0x260ffec: lea    rdi,[rsp+0x10]
    0x260fff1: mov    rsi,r15
    0x260fff4: call   1e140d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus> const&)@plt>
    0x260fff9: mov    rdi,QWORD PTR [rsp+0x10]
    0x260fffe: test   rdi,rdi
    0x2610001: je     2610026
    0x2610003: mov    rsi,r14
    0x2610006: call   1e01040 <GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261000b: mov    rax,QWORD PTR [rsp+0x10]
    0x2610010: mov    QWORD PTR [rbx],rax
    0x2610013: mov    rax,QWORD PTR [rsp+0x18]
    0x2610018: mov    QWORD PTR [rbx+0x8],rax
    0x261001c: xorps  xmm0,xmm0
    0x261001f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2610024: jmp    261002c
    0x2610026: xorps  xmm0,xmm0
    0x2610029: movups XMMWORD PTR [rbx],xmm0
    0x261002c: lea    rdi,[rsp+0x10]
    0x2610031: call   1e0ecf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::~shared_ptr()@plt>
    0x2610036: lea    rdi,[rsp+0x8]
    0x261003b: call   1f9a3b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::~Allocator()@plt>
    0x2610040: mov    rax,rbx
    0x2610043: add    rsp,0x20
    0x2610047: pop    rbx
    0x2610048: pop    r14
    0x261004a: pop    r15
    0x261004c: ret
    0x261004d: mov    rbx,rax
    0x2610050: lea    rdi,[rsp+0x10]
    0x2610055: call   1e0ecf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::~shared_ptr()@plt>
    0x261005a: jmp    261005f
    0x261005c: mov    rbx,rax
    0x261005f: lea    rdi,[rsp+0x8]
    0x2610064: call   1f9a3b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::~Allocator()@plt>
    0x2610069: mov    rdi,rbx
    0x261006c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x260ffd0";
}
// XP2 pending 0x2610080
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2610080: xor    eax,eax
    0x2610082: cmp    QWORD PTR [rsi],0x0
    0x2610086: sete   al
    0x2610089: lea    eax,[rax+rax*4]
    0x261008c: ret
    */
    throw "TODO: reconstruct 0x2610080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>
// XP2 pending 0x26103b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::EffectFactory() {
    /* XP2 assembly
    0x26103b0: push   r14
    0x26103b2: push   rbx
    0x26103b3: push   rax
    0x26103b4: mov    rbx,rdi
    0x26103b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26103bc: mov    rax,QWORD PTR [rip+0x150676d]        # 3b16b30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>+0x731b8>
    0x26103c3: add    rax,0x10
    0x26103c7: mov    QWORD PTR [rbx],rax
    0x26103ca: lea    rdi,[rip+0x89380c]        # 2ea3bdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4ad>
    0x26103d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26103d6: mov    DWORD PTR [rbx+0x8],eax
    0x26103d9: add    rsp,0x8
    0x26103dd: pop    rbx
    0x26103de: pop    r14
    0x26103e0: ret
    0x26103e1: mov    r14,rax
    0x26103e4: mov    rdi,rbx
    0x26103e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26103ec: mov    rdi,r14
    0x26103ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26103b0";
}
// XP2 pending 0x26104d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::~EffectFactory() {
    /* XP2 assembly
    0x26104d0: push   rbx
    0x26104d1: mov    rbx,rdi
    0x26104d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26104d9: mov    rdi,rbx
    0x26104dc: pop    rbx
    0x26104dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26104d0";
}
// XP2 pending 0x26104f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::GetTypeId() const {
    /* XP2 assembly
    0x26104f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26104f3: ret
    */
    throw "TODO: reconstruct 0x26104f0";
}
// XP2 pending 0x2610500
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::GetTypeName() const {
    /* XP2 assembly
    0x2610500: lea    rax,[rip+0x8936d6]        # 2ea3bdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4ad>
    0x2610507: ret
    */
    throw "TODO: reconstruct 0x2610500";
}
// XP2 pending 0x2610510
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2610510: ret
    */
    throw "TODO: reconstruct 0x2610510";
}
// XP2 pending 0x2610520
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2610520: mov    al,0x1
    0x2610522: ret
    */
    throw "TODO: reconstruct 0x2610520";
}
// XP2 pending 0x2610530
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2610530: push   r15
    0x2610532: push   r14
    0x2610534: push   rbx
    0x2610535: sub    rsp,0x20
    0x2610539: mov    r14,rdx
    0x261053c: mov    rbx,rdi
    0x261053f: lea    r15,[rsp+0x8]
    0x2610544: mov    rdi,r15
    0x2610547: call   1f91450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAntiAirStrength>::Allocator()@plt>
    0x261054c: lea    rdi,[rsp+0x10]
    0x2610551: mov    rsi,r15
    0x2610554: call   1f006f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAntiAirStrength> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAntiAirStrength>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAntiAirStrength>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAntiAirStrength> const&)@plt>
    0x2610559: mov    rdi,QWORD PTR [rsp+0x10]
    0x261055e: test   rdi,rdi
    0x2610561: je     2610586
    0x2610563: mov    rsi,r14
    0x2610566: call   1e75ae0 <GameEffects::Effects::AdjustUnitAntiAirStrength::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261056b: mov    rax,QWORD PTR [rsp+0x10]
    0x2610570: mov    QWORD PTR [rbx],rax
    0x2610573: mov    rax,QWORD PTR [rsp+0x18]
    0x2610578: mov    QWORD PTR [rbx+0x8],rax
    0x261057c: xorps  xmm0,xmm0
    0x261057f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2610584: jmp    261058c
    0x2610586: xorps  xmm0,xmm0
    0x2610589: movups XMMWORD PTR [rbx],xmm0
    0x261058c: lea    rdi,[rsp+0x10]
    0x2610591: call   1f80fb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAntiAirStrength>::~shared_ptr()@plt>
    0x2610596: lea    rdi,[rsp+0x8]
    0x261059b: call   1f31120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAntiAirStrength>::~Allocator()@plt>
    0x26105a0: mov    rax,rbx
    0x26105a3: add    rsp,0x20
    0x26105a7: pop    rbx
    0x26105a8: pop    r14
    0x26105aa: pop    r15
    0x26105ac: ret
    0x26105ad: mov    rbx,rax
    0x26105b0: lea    rdi,[rsp+0x10]
    0x26105b5: call   1f80fb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAntiAirStrength>::~shared_ptr()@plt>
    0x26105ba: jmp    26105bf
    0x26105bc: mov    rbx,rax
    0x26105bf: lea    rdi,[rsp+0x8]
    0x26105c4: call   1f31120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAntiAirStrength>::~Allocator()@plt>
    0x26105c9: mov    rdi,rbx
    0x26105cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2610530";
}
// XP2 pending 0x26105e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26105e0: xor    eax,eax
    0x26105e2: cmp    QWORD PTR [rsi],0x0
    0x26105e6: sete   al
    0x26105e9: lea    eax,[rax+rax*4]
    0x26105ec: ret
    */
    throw "TODO: reconstruct 0x26105e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>
// XP2 pending 0x24b01f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::EffectFactory() {
    /* XP2 assembly
    0x24b01f0: push   r14
    0x24b01f2: push   rbx
    0x24b01f3: push   rax
    0x24b01f4: mov    rbx,rdi
    0x24b01f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b01fc: mov    rax,QWORD PTR [rip+0x16691c5]        # 3b193c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>+0x9c060>
    0x24b0203: add    rax,0x10
    0x24b0207: mov    QWORD PTR [rbx],rax
    0x24b020a: lea    rdi,[rip+0x9e880f]        # 2e98a20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32f0>
    0x24b0211: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b0216: mov    DWORD PTR [rbx+0x8],eax
    0x24b0219: add    rsp,0x8
    0x24b021d: pop    rbx
    0x24b021e: pop    r14
    0x24b0220: ret
    0x24b0221: mov    r14,rax
    0x24b0224: mov    rdi,rbx
    0x24b0227: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b022c: mov    rdi,r14
    0x24b022f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b01f0";
}
// XP2 pending 0x24b0310
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::~EffectFactory() {
    /* XP2 assembly
    0x24b0310: push   rbx
    0x24b0311: mov    rbx,rdi
    0x24b0314: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b0319: mov    rdi,rbx
    0x24b031c: pop    rbx
    0x24b031d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b0310";
}
// XP2 pending 0x24b0330
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::GetTypeId() const {
    /* XP2 assembly
    0x24b0330: mov    eax,DWORD PTR [rdi+0x8]
    0x24b0333: ret
    */
    throw "TODO: reconstruct 0x24b0330";
}
// XP2 pending 0x24b0340
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::GetTypeName() const {
    /* XP2 assembly
    0x24b0340: lea    rax,[rip+0x9e86d9]        # 2e98a20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x32f0>
    0x24b0347: ret
    */
    throw "TODO: reconstruct 0x24b0340";
}
// XP2 pending 0x24b0350
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b0350: ret
    */
    throw "TODO: reconstruct 0x24b0350";
}
// XP2 pending 0x24b0360
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b0360: mov    al,0x1
    0x24b0362: ret
    */
    throw "TODO: reconstruct 0x24b0360";
}
// XP2 pending 0x24b0370
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b0370: push   r15
    0x24b0372: push   r14
    0x24b0374: push   rbx
    0x24b0375: sub    rsp,0x20
    0x24b0379: mov    r14,rdx
    0x24b037c: mov    rbx,rdi
    0x24b037f: lea    r15,[rsp+0x8]
    0x24b0384: mov    rdi,r15
    0x24b0387: call   1e51e00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackAndMove>::Allocator()@plt>
    0x24b038c: lea    rdi,[rsp+0x10]
    0x24b0391: mov    rsi,r15
    0x24b0394: call   1e8ef40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackAndMove> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackAndMove>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackAndMove>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackAndMove> const&)@plt>
    0x24b0399: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b039e: test   rdi,rdi
    0x24b03a1: je     24b03c6
    0x24b03a3: mov    rsi,r14
    0x24b03a6: call   1e35670 <GameEffects::Effects::AdjustUnitAttackAndMove::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b03ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24b03b0: mov    QWORD PTR [rbx],rax
    0x24b03b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b03b8: mov    QWORD PTR [rbx+0x8],rax
    0x24b03bc: xorps  xmm0,xmm0
    0x24b03bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b03c4: jmp    24b03cc
    0x24b03c6: xorps  xmm0,xmm0
    0x24b03c9: movups XMMWORD PTR [rbx],xmm0
    0x24b03cc: lea    rdi,[rsp+0x10]
    0x24b03d1: call   1e55c30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackAndMove>::~shared_ptr()@plt>
    0x24b03d6: lea    rdi,[rsp+0x8]
    0x24b03db: call   1e38030 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackAndMove>::~Allocator()@plt>
    0x24b03e0: mov    rax,rbx
    0x24b03e3: add    rsp,0x20
    0x24b03e7: pop    rbx
    0x24b03e8: pop    r14
    0x24b03ea: pop    r15
    0x24b03ec: ret
    0x24b03ed: mov    rbx,rax
    0x24b03f0: lea    rdi,[rsp+0x10]
    0x24b03f5: call   1e55c30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackAndMove>::~shared_ptr()@plt>
    0x24b03fa: jmp    24b03ff
    0x24b03fc: mov    rbx,rax
    0x24b03ff: lea    rdi,[rsp+0x8]
    0x24b0404: call   1e38030 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackAndMove>::~Allocator()@plt>
    0x24b0409: mov    rdi,rbx
    0x24b040c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b0370";
}
// XP2 pending 0x24b0420
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackAndMove>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b0420: xor    eax,eax
    0x24b0422: cmp    QWORD PTR [rsi],0x0
    0x24b0426: sete   al
    0x24b0429: lea    eax,[rax+rax*4]
    0x24b042c: ret
    */
    throw "TODO: reconstruct 0x24b0420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>
// XP2 pending 0x24b0750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::EffectFactory() {
    /* XP2 assembly
    0x24b0750: push   r14
    0x24b0752: push   rbx
    0x24b0753: push   rax
    0x24b0754: mov    rbx,rdi
    0x24b0757: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b075c: mov    rax,QWORD PTR [rip+0x16710ed]        # 3b21850 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>+0xa4428>
    0x24b0763: add    rax,0x10
    0x24b0767: mov    QWORD PTR [rbx],rax
    0x24b076a: lea    rdi,[rip+0x9e82da]        # 2e98a4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x331b>
    0x24b0771: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b0776: mov    DWORD PTR [rbx+0x8],eax
    0x24b0779: add    rsp,0x8
    0x24b077d: pop    rbx
    0x24b077e: pop    r14
    0x24b0780: ret
    0x24b0781: mov    r14,rax
    0x24b0784: mov    rdi,rbx
    0x24b0787: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b078c: mov    rdi,r14
    0x24b078f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b0750";
}
// XP2 pending 0x24b0870
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24b0870: push   rbx
    0x24b0871: mov    rbx,rdi
    0x24b0874: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b0879: mov    rdi,rbx
    0x24b087c: pop    rbx
    0x24b087d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b0870";
}
// XP2 pending 0x24b0890
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24b0890: mov    eax,DWORD PTR [rdi+0x8]
    0x24b0893: ret
    */
    throw "TODO: reconstruct 0x24b0890";
}
// XP2 pending 0x24b08a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24b08a0: lea    rax,[rip+0x9e81a4]        # 2e98a4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x331b>
    0x24b08a7: ret
    */
    throw "TODO: reconstruct 0x24b08a0";
}
// XP2 pending 0x24b08b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b08b0: ret
    */
    throw "TODO: reconstruct 0x24b08b0";
}
// XP2 pending 0x24b08c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b08c0: mov    al,0x1
    0x24b08c2: ret
    */
    throw "TODO: reconstruct 0x24b08c0";
}
// XP2 pending 0x24b08d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b08d0: push   r15
    0x24b08d2: push   r14
    0x24b08d4: push   rbx
    0x24b08d5: sub    rsp,0x20
    0x24b08d9: mov    r14,rdx
    0x24b08dc: mov    rbx,rdi
    0x24b08df: lea    r15,[rsp+0x8]
    0x24b08e4: mov    rdi,r15
    0x24b08e7: call   1ec3050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::Allocator()@plt>
    0x24b08ec: lea    rdi,[rsp+0x10]
    0x24b08f1: mov    rsi,r15
    0x24b08f4: call   1efdcd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackExperienceModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackExperienceModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackExperienceModifier> const&)@plt>
    0x24b08f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b08fe: test   rdi,rdi
    0x24b0901: je     24b0926
    0x24b0903: mov    rsi,r14
    0x24b0906: call   1ee3df0 <GameEffects::Effects::AdjustUnitAttackExperienceModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b090b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b0910: mov    QWORD PTR [rbx],rax
    0x24b0913: mov    rax,QWORD PTR [rsp+0x18]
    0x24b0918: mov    QWORD PTR [rbx+0x8],rax
    0x24b091c: xorps  xmm0,xmm0
    0x24b091f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b0924: jmp    24b092c
    0x24b0926: xorps  xmm0,xmm0
    0x24b0929: movups XMMWORD PTR [rbx],xmm0
    0x24b092c: lea    rdi,[rsp+0x10]
    0x24b0931: call   1e27680 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::~shared_ptr()@plt>
    0x24b0936: lea    rdi,[rsp+0x8]
    0x24b093b: call   1f6e630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::~Allocator()@plt>
    0x24b0940: mov    rax,rbx
    0x24b0943: add    rsp,0x20
    0x24b0947: pop    rbx
    0x24b0948: pop    r14
    0x24b094a: pop    r15
    0x24b094c: ret
    0x24b094d: mov    rbx,rax
    0x24b0950: lea    rdi,[rsp+0x10]
    0x24b0955: call   1e27680 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::~shared_ptr()@plt>
    0x24b095a: jmp    24b095f
    0x24b095c: mov    rbx,rax
    0x24b095f: lea    rdi,[rsp+0x8]
    0x24b0964: call   1f6e630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::~Allocator()@plt>
    0x24b0969: mov    rdi,rbx
    0x24b096c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b08d0";
}
// XP2 pending 0x24b0980
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackExperienceModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b0980: xor    eax,eax
    0x24b0982: cmp    QWORD PTR [rsi],0x0
    0x24b0986: sete   al
    0x24b0989: lea    eax,[rax+rax*4]
    0x24b098c: ret
    */
    throw "TODO: reconstruct 0x24b0980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>
// XP2 pending 0x24b0cb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::EffectFactory() {
    /* XP2 assembly
    0x24b0cb0: push   r14
    0x24b0cb2: push   rbx
    0x24b0cb3: push   rax
    0x24b0cb4: mov    rbx,rdi
    0x24b0cb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b0cbc: mov    rax,QWORD PTR [rip+0x16706dd]        # 3b213a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>+0xa3eb8>
    0x24b0cc3: add    rax,0x10
    0x24b0cc7: mov    QWORD PTR [rbx],rax
    0x24b0cca: lea    rdi,[rip+0x9e7da8]        # 2e98a79 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3349>
    0x24b0cd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b0cd6: mov    DWORD PTR [rbx+0x8],eax
    0x24b0cd9: add    rsp,0x8
    0x24b0cdd: pop    rbx
    0x24b0cde: pop    r14
    0x24b0ce0: ret
    0x24b0ce1: mov    r14,rax
    0x24b0ce4: mov    rdi,rbx
    0x24b0ce7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b0cec: mov    rdi,r14
    0x24b0cef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b0cb0";
}
// XP2 pending 0x24b0dd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::~EffectFactory() {
    /* XP2 assembly
    0x24b0dd0: push   rbx
    0x24b0dd1: mov    rbx,rdi
    0x24b0dd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b0dd9: mov    rdi,rbx
    0x24b0ddc: pop    rbx
    0x24b0ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b0dd0";
}
// XP2 pending 0x24b0df0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::GetTypeId() const {
    /* XP2 assembly
    0x24b0df0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b0df3: ret
    */
    throw "TODO: reconstruct 0x24b0df0";
}
// XP2 pending 0x24b0e00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::GetTypeName() const {
    /* XP2 assembly
    0x24b0e00: lea    rax,[rip+0x9e7c72]        # 2e98a79 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3349>
    0x24b0e07: ret
    */
    throw "TODO: reconstruct 0x24b0e00";
}
// XP2 pending 0x24b0e10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b0e10: ret
    */
    throw "TODO: reconstruct 0x24b0e10";
}
// XP2 pending 0x24b0e20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b0e20: mov    al,0x1
    0x24b0e22: ret
    */
    throw "TODO: reconstruct 0x24b0e20";
}
// XP2 pending 0x24b0e30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b0e30: push   r15
    0x24b0e32: push   r14
    0x24b0e34: push   rbx
    0x24b0e35: sub    rsp,0x20
    0x24b0e39: mov    r14,rdx
    0x24b0e3c: mov    rbx,rdi
    0x24b0e3f: lea    r15,[rsp+0x8]
    0x24b0e44: mov    rdi,r15
    0x24b0e47: call   1ec3210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackRange>::Allocator()@plt>
    0x24b0e4c: lea    rdi,[rsp+0x10]
    0x24b0e51: mov    rsi,r15
    0x24b0e54: call   1f016c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackRange> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackRange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackRange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackRange> const&)@plt>
    0x24b0e59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b0e5e: test   rdi,rdi
    0x24b0e61: je     24b0e86
    0x24b0e63: mov    rsi,r14
    0x24b0e66: call   1e97ee0 <GameEffects::Effects::AdjustUnitAttackRange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b0e6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b0e70: mov    QWORD PTR [rbx],rax
    0x24b0e73: mov    rax,QWORD PTR [rsp+0x18]
    0x24b0e78: mov    QWORD PTR [rbx+0x8],rax
    0x24b0e7c: xorps  xmm0,xmm0
    0x24b0e7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b0e84: jmp    24b0e8c
    0x24b0e86: xorps  xmm0,xmm0
    0x24b0e89: movups XMMWORD PTR [rbx],xmm0
    0x24b0e8c: lea    rdi,[rsp+0x10]
    0x24b0e91: call   1eb61c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackRange>::~shared_ptr()@plt>
    0x24b0e96: lea    rdi,[rsp+0x8]
    0x24b0e9b: call   1f91880 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackRange>::~Allocator()@plt>
    0x24b0ea0: mov    rax,rbx
    0x24b0ea3: add    rsp,0x20
    0x24b0ea7: pop    rbx
    0x24b0ea8: pop    r14
    0x24b0eaa: pop    r15
    0x24b0eac: ret
    0x24b0ead: mov    rbx,rax
    0x24b0eb0: lea    rdi,[rsp+0x10]
    0x24b0eb5: call   1eb61c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitAttackRange>::~shared_ptr()@plt>
    0x24b0eba: jmp    24b0ebf
    0x24b0ebc: mov    rbx,rax
    0x24b0ebf: lea    rdi,[rsp+0x8]
    0x24b0ec4: call   1f91880 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitAttackRange>::~Allocator()@plt>
    0x24b0ec9: mov    rdi,rbx
    0x24b0ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b0e30";
}
// XP2 pending 0x24b0ee0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b0ee0: xor    eax,eax
    0x24b0ee2: cmp    QWORD PTR [rsi],0x0
    0x24b0ee6: sete   al
    0x24b0ee9: lea    eax,[rax+rax*4]
    0x24b0eec: ret
    */
    throw "TODO: reconstruct 0x24b0ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>
// XP2 pending 0x24b1210
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::EffectFactory() {
    /* XP2 assembly
    0x24b1210: push   r14
    0x24b1212: push   rbx
    0x24b1213: push   rax
    0x24b1214: mov    rbx,rdi
    0x24b1217: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b121c: mov    rax,QWORD PTR [rip+0x165c05d]        # 3b0d280 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>+0x8fcd8>
    0x24b1223: add    rax,0x10
    0x24b1227: mov    QWORD PTR [rbx],rax
    0x24b122a: lea    rdi,[rip+0x961e98]        # 2e130c9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1619>
    0x24b1231: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b1236: mov    DWORD PTR [rbx+0x8],eax
    0x24b1239: add    rsp,0x8
    0x24b123d: pop    rbx
    0x24b123e: pop    r14
    0x24b1240: ret
    0x24b1241: mov    r14,rax
    0x24b1244: mov    rdi,rbx
    0x24b1247: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b124c: mov    rdi,r14
    0x24b124f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b1210";
}
// XP2 pending 0x24b1330
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::~EffectFactory() {
    /* XP2 assembly
    0x24b1330: push   rbx
    0x24b1331: mov    rbx,rdi
    0x24b1334: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b1339: mov    rdi,rbx
    0x24b133c: pop    rbx
    0x24b133d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b1330";
}
// XP2 pending 0x24b1350
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::GetTypeId() const {
    /* XP2 assembly
    0x24b1350: mov    eax,DWORD PTR [rdi+0x8]
    0x24b1353: ret
    */
    throw "TODO: reconstruct 0x24b1350";
}
// XP2 pending 0x24b1360
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::GetTypeName() const {
    /* XP2 assembly
    0x24b1360: lea    rax,[rip+0x961d62]        # 2e130c9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1619>
    0x24b1367: ret
    */
    throw "TODO: reconstruct 0x24b1360";
}
// XP2 pending 0x24b1370
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b1370: ret
    */
    throw "TODO: reconstruct 0x24b1370";
}
// XP2 pending 0x24b1380
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b1380: mov    al,0x1
    0x24b1382: ret
    */
    throw "TODO: reconstruct 0x24b1380";
}
// XP2 pending 0x24b1390
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b1390: push   r15
    0x24b1392: push   r14
    0x24b1394: push   rbx
    0x24b1395: sub    rsp,0x20
    0x24b1399: mov    r14,rdx
    0x24b139c: mov    rbx,rdi
    0x24b139f: lea    r15,[rsp+0x8]
    0x24b13a4: mov    rdi,r15
    0x24b13a7: call   1ef27f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBarbarianCombat>::Allocator()@plt>
    0x24b13ac: lea    rdi,[rsp+0x10]
    0x24b13b1: mov    rsi,r15
    0x24b13b4: call   1eb8700 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBarbarianCombat> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBarbarianCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBarbarianCombat>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBarbarianCombat> const&)@plt>
    0x24b13b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b13be: test   rdi,rdi
    0x24b13c1: je     24b13e6
    0x24b13c3: mov    rsi,r14
    0x24b13c6: call   1ee04a0 <GameEffects::Effects::AdjustUnitBarbarianCombat::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b13cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b13d0: mov    QWORD PTR [rbx],rax
    0x24b13d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b13d8: mov    QWORD PTR [rbx+0x8],rax
    0x24b13dc: xorps  xmm0,xmm0
    0x24b13df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b13e4: jmp    24b13ec
    0x24b13e6: xorps  xmm0,xmm0
    0x24b13e9: movups XMMWORD PTR [rbx],xmm0
    0x24b13ec: lea    rdi,[rsp+0x10]
    0x24b13f1: call   1e97600 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBarbarianCombat>::~shared_ptr()@plt>
    0x24b13f6: lea    rdi,[rsp+0x8]
    0x24b13fb: call   1eed300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBarbarianCombat>::~Allocator()@plt>
    0x24b1400: mov    rax,rbx
    0x24b1403: add    rsp,0x20
    0x24b1407: pop    rbx
    0x24b1408: pop    r14
    0x24b140a: pop    r15
    0x24b140c: ret
    0x24b140d: mov    rbx,rax
    0x24b1410: lea    rdi,[rsp+0x10]
    0x24b1415: call   1e97600 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBarbarianCombat>::~shared_ptr()@plt>
    0x24b141a: jmp    24b141f
    0x24b141c: mov    rbx,rax
    0x24b141f: lea    rdi,[rsp+0x8]
    0x24b1424: call   1eed300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBarbarianCombat>::~Allocator()@plt>
    0x24b1429: mov    rdi,rbx
    0x24b142c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b1390";
}
// XP2 pending 0x24b1440
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBarbarianCombat>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b1440: xor    eax,eax
    0x24b1442: cmp    QWORD PTR [rsi],0x0
    0x24b1446: sete   al
    0x24b1449: lea    eax,[rax+rax*4]
    0x24b144c: ret
    */
    throw "TODO: reconstruct 0x24b1440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>
// XP2 pending 0x24b1770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::EffectFactory() {
    /* XP2 assembly
    0x24b1770: push   r14
    0x24b1772: push   rbx
    0x24b1773: push   rax
    0x24b1774: mov    rbx,rdi
    0x24b1777: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b177c: mov    rax,QWORD PTR [rip+0x166c185]        # 3b1d908 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>+0xa02a0>
    0x24b1783: add    rax,0x10
    0x24b1787: mov    QWORD PTR [rbx],rax
    0x24b178a: lea    rdi,[rip+0x961983]        # 2e13114 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1664>
    0x24b1791: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b1796: mov    DWORD PTR [rbx+0x8],eax
    0x24b1799: add    rsp,0x8
    0x24b179d: pop    rbx
    0x24b179e: pop    r14
    0x24b17a0: ret
    0x24b17a1: mov    r14,rax
    0x24b17a4: mov    rdi,rbx
    0x24b17a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b17ac: mov    rdi,r14
    0x24b17af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b1770";
}
// XP2 pending 0x24b1890
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::~EffectFactory() {
    /* XP2 assembly
    0x24b1890: push   rbx
    0x24b1891: mov    rbx,rdi
    0x24b1894: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b1899: mov    rdi,rbx
    0x24b189c: pop    rbx
    0x24b189d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b1890";
}
// XP2 pending 0x24b18b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::GetTypeId() const {
    /* XP2 assembly
    0x24b18b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b18b3: ret
    */
    throw "TODO: reconstruct 0x24b18b0";
}
// XP2 pending 0x24b18c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::GetTypeName() const {
    /* XP2 assembly
    0x24b18c0: lea    rax,[rip+0x96184d]        # 2e13114 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1664>
    0x24b18c7: ret
    */
    throw "TODO: reconstruct 0x24b18c0";
}
// XP2 pending 0x24b18d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b18d0: ret
    */
    throw "TODO: reconstruct 0x24b18d0";
}
// XP2 pending 0x24b18e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b18e0: mov    al,0x1
    0x24b18e2: ret
    */
    throw "TODO: reconstruct 0x24b18e0";
}
// XP2 pending 0x24b18f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b18f0: push   r15
    0x24b18f2: push   r14
    0x24b18f4: push   rbx
    0x24b18f5: sub    rsp,0x20
    0x24b18f9: mov    r14,rdx
    0x24b18fc: mov    rbx,rdi
    0x24b18ff: lea    r15,[rsp+0x8]
    0x24b1904: mov    rdi,r15
    0x24b1907: call   1f77660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBuildCharges>::Allocator()@plt>
    0x24b190c: lea    rdi,[rsp+0x10]
    0x24b1911: mov    rsi,r15
    0x24b1914: call   1f47830 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBuildCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBuildCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBuildCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBuildCharges> const&)@plt>
    0x24b1919: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b191e: test   rdi,rdi
    0x24b1921: je     24b1946
    0x24b1923: mov    rsi,r14
    0x24b1926: call   1dfe6c0 <GameEffects::Effects::AdjustUnitBuildCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b192b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b1930: mov    QWORD PTR [rbx],rax
    0x24b1933: mov    rax,QWORD PTR [rsp+0x18]
    0x24b1938: mov    QWORD PTR [rbx+0x8],rax
    0x24b193c: xorps  xmm0,xmm0
    0x24b193f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b1944: jmp    24b194c
    0x24b1946: xorps  xmm0,xmm0
    0x24b1949: movups XMMWORD PTR [rbx],xmm0
    0x24b194c: lea    rdi,[rsp+0x10]
    0x24b1951: call   1ef9750 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBuildCharges>::~shared_ptr()@plt>
    0x24b1956: lea    rdi,[rsp+0x8]
    0x24b195b: call   1f630f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBuildCharges>::~Allocator()@plt>
    0x24b1960: mov    rax,rbx
    0x24b1963: add    rsp,0x20
    0x24b1967: pop    rbx
    0x24b1968: pop    r14
    0x24b196a: pop    r15
    0x24b196c: ret
    0x24b196d: mov    rbx,rax
    0x24b1970: lea    rdi,[rsp+0x10]
    0x24b1975: call   1ef9750 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBuildCharges>::~shared_ptr()@plt>
    0x24b197a: jmp    24b197f
    0x24b197c: mov    rbx,rax
    0x24b197f: lea    rdi,[rsp+0x8]
    0x24b1984: call   1f630f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBuildCharges>::~Allocator()@plt>
    0x24b1989: mov    rdi,rbx
    0x24b198c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b18f0";
}
// XP2 pending 0x24b19a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBuildCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b19a0: xor    eax,eax
    0x24b19a2: cmp    QWORD PTR [rsi],0x0
    0x24b19a6: sete   al
    0x24b19a9: lea    eax,[rax+rax*4]
    0x24b19ac: ret
    */
    throw "TODO: reconstruct 0x24b19a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>
// XP2 pending 0x24b1cd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::EffectFactory() {
    /* XP2 assembly
    0x24b1cd0: push   r14
    0x24b1cd2: push   rbx
    0x24b1cd3: push   rax
    0x24b1cd4: mov    rbx,rdi
    0x24b1cd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b1cdc: mov    rax,QWORD PTR [rip+0x16552a5]        # 3b06f88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>+0x89860>
    0x24b1ce3: add    rax,0x10
    0x24b1ce7: mov    QWORD PTR [rbx],rax
    0x24b1cea: lea    rdi,[rip+0x9e6da8]        # 2e98a99 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3369>
    0x24b1cf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b1cf6: mov    DWORD PTR [rbx+0x8],eax
    0x24b1cf9: add    rsp,0x8
    0x24b1cfd: pop    rbx
    0x24b1cfe: pop    r14
    0x24b1d00: ret
    0x24b1d01: mov    r14,rax
    0x24b1d04: mov    rdi,rbx
    0x24b1d07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b1d0c: mov    rdi,r14
    0x24b1d0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b1cd0";
}
// XP2 pending 0x24b1df0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::~EffectFactory() {
    /* XP2 assembly
    0x24b1df0: push   rbx
    0x24b1df1: mov    rbx,rdi
    0x24b1df4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b1df9: mov    rdi,rbx
    0x24b1dfc: pop    rbx
    0x24b1dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b1df0";
}
// XP2 pending 0x24b1e10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::GetTypeId() const {
    /* XP2 assembly
    0x24b1e10: mov    eax,DWORD PTR [rdi+0x8]
    0x24b1e13: ret
    */
    throw "TODO: reconstruct 0x24b1e10";
}
// XP2 pending 0x24b1e20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::GetTypeName() const {
    /* XP2 assembly
    0x24b1e20: lea    rax,[rip+0x9e6c72]        # 2e98a99 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3369>
    0x24b1e27: ret
    */
    throw "TODO: reconstruct 0x24b1e20";
}
// XP2 pending 0x24b1e30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b1e30: ret
    */
    throw "TODO: reconstruct 0x24b1e30";
}
// XP2 pending 0x24b1e40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b1e40: mov    al,0x1
    0x24b1e42: ret
    */
    throw "TODO: reconstruct 0x24b1e40";
}
// XP2 pending 0x24b1e50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b1e50: push   r15
    0x24b1e52: push   r14
    0x24b1e54: push   rbx
    0x24b1e55: sub    rsp,0x20
    0x24b1e59: mov    r14,rdx
    0x24b1e5c: mov    rbx,rdi
    0x24b1e5f: lea    r15,[rsp+0x8]
    0x24b1e64: mov    rdi,r15
    0x24b1e67: call   1f12890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassCombatUnit>::Allocator()@plt>
    0x24b1e6c: lea    rdi,[rsp+0x10]
    0x24b1e71: mov    rsi,r15
    0x24b1e74: call   1f7ed50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassCombatUnit> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassCombatUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassCombatUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassCombatUnit> const&)@plt>
    0x24b1e79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b1e7e: test   rdi,rdi
    0x24b1e81: je     24b1ea6
    0x24b1e83: mov    rsi,r14
    0x24b1e86: call   1f94d70 <GameEffects::Effects::AdjustUnitBypassCombatUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b1e8b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b1e90: mov    QWORD PTR [rbx],rax
    0x24b1e93: mov    rax,QWORD PTR [rsp+0x18]
    0x24b1e98: mov    QWORD PTR [rbx+0x8],rax
    0x24b1e9c: xorps  xmm0,xmm0
    0x24b1e9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b1ea4: jmp    24b1eac
    0x24b1ea6: xorps  xmm0,xmm0
    0x24b1ea9: movups XMMWORD PTR [rbx],xmm0
    0x24b1eac: lea    rdi,[rsp+0x10]
    0x24b1eb1: call   1e1d6c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassCombatUnit>::~shared_ptr()@plt>
    0x24b1eb6: lea    rdi,[rsp+0x8]
    0x24b1ebb: call   1eb7420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassCombatUnit>::~Allocator()@plt>
    0x24b1ec0: mov    rax,rbx
    0x24b1ec3: add    rsp,0x20
    0x24b1ec7: pop    rbx
    0x24b1ec8: pop    r14
    0x24b1eca: pop    r15
    0x24b1ecc: ret
    0x24b1ecd: mov    rbx,rax
    0x24b1ed0: lea    rdi,[rsp+0x10]
    0x24b1ed5: call   1e1d6c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassCombatUnit>::~shared_ptr()@plt>
    0x24b1eda: jmp    24b1edf
    0x24b1edc: mov    rbx,rax
    0x24b1edf: lea    rdi,[rsp+0x8]
    0x24b1ee4: call   1eb7420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassCombatUnit>::~Allocator()@plt>
    0x24b1ee9: mov    rdi,rbx
    0x24b1eec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b1e50";
}
// XP2 pending 0x24b1f00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b1f00: xor    eax,eax
    0x24b1f02: cmp    QWORD PTR [rsi],0x0
    0x24b1f06: sete   al
    0x24b1f09: lea    eax,[rax+rax*4]
    0x24b1f0c: ret
    */
    throw "TODO: reconstruct 0x24b1f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>
// XP2 pending 0x24b2230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::EffectFactory() {
    /* XP2 assembly
    0x24b2230: push   r14
    0x24b2232: push   rbx
    0x24b2233: push   rax
    0x24b2234: mov    rbx,rdi
    0x24b2237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b223c: mov    rax,QWORD PTR [rip+0x166fb9d]        # 3b21de0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>+0xa45f8>
    0x24b2243: add    rax,0x10
    0x24b2247: mov    QWORD PTR [rbx],rax
    0x24b224a: lea    rdi,[rip+0x960ee4]        # 2e13135 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1685>
    0x24b2251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b2256: mov    DWORD PTR [rbx+0x8],eax
    0x24b2259: add    rsp,0x8
    0x24b225d: pop    rbx
    0x24b225e: pop    r14
    0x24b2260: ret
    0x24b2261: mov    r14,rax
    0x24b2264: mov    rdi,rbx
    0x24b2267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b226c: mov    rdi,r14
    0x24b226f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b2230";
}
// XP2 pending 0x24b2350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::~EffectFactory() {
    /* XP2 assembly
    0x24b2350: push   rbx
    0x24b2351: mov    rbx,rdi
    0x24b2354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b2359: mov    rdi,rbx
    0x24b235c: pop    rbx
    0x24b235d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b2350";
}
// XP2 pending 0x24b2370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::GetTypeId() const {
    /* XP2 assembly
    0x24b2370: mov    eax,DWORD PTR [rdi+0x8]
    0x24b2373: ret
    */
    throw "TODO: reconstruct 0x24b2370";
}
// XP2 pending 0x24b2380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::GetTypeName() const {
    /* XP2 assembly
    0x24b2380: lea    rax,[rip+0x960dae]        # 2e13135 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1685>
    0x24b2387: ret
    */
    throw "TODO: reconstruct 0x24b2380";
}
// XP2 pending 0x24b2390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b2390: ret
    */
    throw "TODO: reconstruct 0x24b2390";
}
// XP2 pending 0x24b23a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b23a0: mov    al,0x1
    0x24b23a2: ret
    */
    throw "TODO: reconstruct 0x24b23a0";
}
// XP2 pending 0x24b23b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b23b0: push   r15
    0x24b23b2: push   r14
    0x24b23b4: push   rbx
    0x24b23b5: sub    rsp,0x20
    0x24b23b9: mov    r14,rdx
    0x24b23bc: mov    rbx,rdi
    0x24b23bf: lea    r15,[rsp+0x8]
    0x24b23c4: mov    rdi,r15
    0x24b23c7: call   1f2aa20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWalls>::Allocator()@plt>
    0x24b23cc: lea    rdi,[rsp+0x10]
    0x24b23d1: mov    rsi,r15
    0x24b23d4: call   1fb0d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWalls> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWalls>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWalls>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWalls> const&)@plt>
    0x24b23d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b23de: test   rdi,rdi
    0x24b23e1: je     24b2406
    0x24b23e3: mov    rsi,r14
    0x24b23e6: call   1e7b860 <GameEffects::Effects::AdjustUnitBypassWalls::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b23eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b23f0: mov    QWORD PTR [rbx],rax
    0x24b23f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b23f8: mov    QWORD PTR [rbx+0x8],rax
    0x24b23fc: xorps  xmm0,xmm0
    0x24b23ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b2404: jmp    24b240c
    0x24b2406: xorps  xmm0,xmm0
    0x24b2409: movups XMMWORD PTR [rbx],xmm0
    0x24b240c: lea    rdi,[rsp+0x10]
    0x24b2411: call   1f73200 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWalls>::~shared_ptr()@plt>
    0x24b2416: lea    rdi,[rsp+0x8]
    0x24b241b: call   1eee280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWalls>::~Allocator()@plt>
    0x24b2420: mov    rax,rbx
    0x24b2423: add    rsp,0x20
    0x24b2427: pop    rbx
    0x24b2428: pop    r14
    0x24b242a: pop    r15
    0x24b242c: ret
    0x24b242d: mov    rbx,rax
    0x24b2430: lea    rdi,[rsp+0x10]
    0x24b2435: call   1f73200 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWalls>::~shared_ptr()@plt>
    0x24b243a: jmp    24b243f
    0x24b243c: mov    rbx,rax
    0x24b243f: lea    rdi,[rsp+0x8]
    0x24b2444: call   1eee280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWalls>::~Allocator()@plt>
    0x24b2449: mov    rdi,rbx
    0x24b244c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b23b0";
}
// XP2 pending 0x24b2460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b2460: xor    eax,eax
    0x24b2462: cmp    QWORD PTR [rsi],0x0
    0x24b2466: sete   al
    0x24b2469: lea    eax,[rax+rax*4]
    0x24b246c: ret
    */
    throw "TODO: reconstruct 0x24b2460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>
// XP2 pending 0x2610910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::EffectFactory() {
    /* XP2 assembly
    0x2610910: push   r14
    0x2610912: push   rbx
    0x2610913: push   rax
    0x2610914: mov    rbx,rdi
    0x2610917: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261091c: mov    rax,QWORD PTR [rip+0x14fabcd]        # 3b0b4f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>+0x67ab8>
    0x2610923: add    rax,0x10
    0x2610927: mov    QWORD PTR [rbx],rax
    0x261092a: lea    rdi,[rip+0x8932d1]        # 2ea3c02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4d2>
    0x2610931: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2610936: mov    DWORD PTR [rbx+0x8],eax
    0x2610939: add    rsp,0x8
    0x261093d: pop    rbx
    0x261093e: pop    r14
    0x2610940: ret
    0x2610941: mov    r14,rax
    0x2610944: mov    rdi,rbx
    0x2610947: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261094c: mov    rdi,r14
    0x261094f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2610910";
}
// XP2 pending 0x2610a30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::~EffectFactory() {
    /* XP2 assembly
    0x2610a30: push   rbx
    0x2610a31: mov    rbx,rdi
    0x2610a34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2610a39: mov    rdi,rbx
    0x2610a3c: pop    rbx
    0x2610a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2610a30";
}
// XP2 pending 0x2610a50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::GetTypeId() const {
    /* XP2 assembly
    0x2610a50: mov    eax,DWORD PTR [rdi+0x8]
    0x2610a53: ret
    */
    throw "TODO: reconstruct 0x2610a50";
}
// XP2 pending 0x2610a60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::GetTypeName() const {
    /* XP2 assembly
    0x2610a60: lea    rax,[rip+0x89319b]        # 2ea3c02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4d2>
    0x2610a67: ret
    */
    throw "TODO: reconstruct 0x2610a60";
}
// XP2 pending 0x2610a70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2610a70: ret
    */
    throw "TODO: reconstruct 0x2610a70";
}
// XP2 pending 0x2610a80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2610a80: mov    al,0x1
    0x2610a82: ret
    */
    throw "TODO: reconstruct 0x2610a80";
}
// XP2 pending 0x2610a90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2610a90: push   r15
    0x2610a92: push   r14
    0x2610a94: push   rbx
    0x2610a95: sub    rsp,0x20
    0x2610a99: mov    r14,rdx
    0x2610a9c: mov    rbx,rdi
    0x2610a9f: lea    r15,[rsp+0x8]
    0x2610aa4: mov    rdi,r15
    0x2610aa7: call   1f680e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::Allocator()@plt>
    0x2610aac: lea    rdi,[rsp+0x10]
    0x2610ab1: mov    rsi,r15
    0x2610ab4: call   1f3ae10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass> const&)@plt>
    0x2610ab9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2610abe: test   rdi,rdi
    0x2610ac1: je     2610ae6
    0x2610ac3: mov    rsi,r14
    0x2610ac6: call   1f15b30 <GameEffects::Effects::AdjustUnitBypassWallsPromotionClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2610acb: mov    rax,QWORD PTR [rsp+0x10]
    0x2610ad0: mov    QWORD PTR [rbx],rax
    0x2610ad3: mov    rax,QWORD PTR [rsp+0x18]
    0x2610ad8: mov    QWORD PTR [rbx+0x8],rax
    0x2610adc: xorps  xmm0,xmm0
    0x2610adf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2610ae4: jmp    2610aec
    0x2610ae6: xorps  xmm0,xmm0
    0x2610ae9: movups XMMWORD PTR [rbx],xmm0
    0x2610aec: lea    rdi,[rsp+0x10]
    0x2610af1: call   1f0ac70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::~shared_ptr()@plt>
    0x2610af6: lea    rdi,[rsp+0x8]
    0x2610afb: call   1f77680 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::~Allocator()@plt>
    0x2610b00: mov    rax,rbx
    0x2610b03: add    rsp,0x20
    0x2610b07: pop    rbx
    0x2610b08: pop    r14
    0x2610b0a: pop    r15
    0x2610b0c: ret
    0x2610b0d: mov    rbx,rax
    0x2610b10: lea    rdi,[rsp+0x10]
    0x2610b15: call   1f0ac70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::~shared_ptr()@plt>
    0x2610b1a: jmp    2610b1f
    0x2610b1c: mov    rbx,rax
    0x2610b1f: lea    rdi,[rsp+0x8]
    0x2610b24: call   1f77680 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::~Allocator()@plt>
    0x2610b29: mov    rdi,rbx
    0x2610b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2610a90";
}
// XP2 pending 0x2610b40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWallsPromotionClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2610b40: xor    eax,eax
    0x2610b42: cmp    QWORD PTR [rsi],0x0
    0x2610b46: sete   al
    0x2610b49: lea    eax,[rax+rax*4]
    0x2610b4c: ret
    */
    throw "TODO: reconstruct 0x2610b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>
// XP2 pending 0x24b2790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::EffectFactory() {
    /* XP2 assembly
    0x24b2790: push   r14
    0x24b2792: push   rbx
    0x24b2793: push   rax
    0x24b2794: mov    rbx,rdi
    0x24b2797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b279c: mov    rax,QWORD PTR [rip+0x1661e55]        # 3b145f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>+0x96d50>
    0x24b27a3: add    rax,0x10
    0x24b27a7: mov    QWORD PTR [rbx],rax
    0x24b27aa: lea    rdi,[rip+0x9609a4]        # 2e13155 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16a5>
    0x24b27b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b27b6: mov    DWORD PTR [rbx+0x8],eax
    0x24b27b9: add    rsp,0x8
    0x24b27bd: pop    rbx
    0x24b27be: pop    r14
    0x24b27c0: ret
    0x24b27c1: mov    r14,rax
    0x24b27c4: mov    rdi,rbx
    0x24b27c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b27cc: mov    rdi,r14
    0x24b27cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b2790";
}
// XP2 pending 0x24b28b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::~EffectFactory() {
    /* XP2 assembly
    0x24b28b0: push   rbx
    0x24b28b1: mov    rbx,rdi
    0x24b28b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b28b9: mov    rdi,rbx
    0x24b28bc: pop    rbx
    0x24b28bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b28b0";
}
// XP2 pending 0x24b28d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::GetTypeId() const {
    /* XP2 assembly
    0x24b28d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b28d3: ret
    */
    throw "TODO: reconstruct 0x24b28d0";
}
// XP2 pending 0x24b28e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::GetTypeName() const {
    /* XP2 assembly
    0x24b28e0: lea    rax,[rip+0x96086e]        # 2e13155 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16a5>
    0x24b28e7: ret
    */
    throw "TODO: reconstruct 0x24b28e0";
}
// XP2 pending 0x24b28f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b28f0: ret
    */
    throw "TODO: reconstruct 0x24b28f0";
}
// XP2 pending 0x24b2900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b2900: mov    al,0x1
    0x24b2902: ret
    */
    throw "TODO: reconstruct 0x24b2900";
}
// XP2 pending 0x24b2910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b2910: push   r15
    0x24b2912: push   r14
    0x24b2914: push   rbx
    0x24b2915: sub    rsp,0x20
    0x24b2919: mov    r14,rdx
    0x24b291c: mov    rbx,rdi
    0x24b291f: lea    r15,[rsp+0x8]
    0x24b2924: mov    rdi,r15
    0x24b2927: call   1f1f4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCannotAttack>::Allocator()@plt>
    0x24b292c: lea    rdi,[rsp+0x10]
    0x24b2931: mov    rsi,r15
    0x24b2934: call   1f58400 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCannotAttack> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCannotAttack>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCannotAttack>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCannotAttack> const&)@plt>
    0x24b2939: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b293e: test   rdi,rdi
    0x24b2941: je     24b2966
    0x24b2943: mov    rsi,r14
    0x24b2946: call   1f4b9e0 <GameEffects::Effects::AdjustUnitCannotAttack::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b294b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b2950: mov    QWORD PTR [rbx],rax
    0x24b2953: mov    rax,QWORD PTR [rsp+0x18]
    0x24b2958: mov    QWORD PTR [rbx+0x8],rax
    0x24b295c: xorps  xmm0,xmm0
    0x24b295f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b2964: jmp    24b296c
    0x24b2966: xorps  xmm0,xmm0
    0x24b2969: movups XMMWORD PTR [rbx],xmm0
    0x24b296c: lea    rdi,[rsp+0x10]
    0x24b2971: call   1f80000 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCannotAttack>::~shared_ptr()@plt>
    0x24b2976: lea    rdi,[rsp+0x8]
    0x24b297b: call   1e10ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCannotAttack>::~Allocator()@plt>
    0x24b2980: mov    rax,rbx
    0x24b2983: add    rsp,0x20
    0x24b2987: pop    rbx
    0x24b2988: pop    r14
    0x24b298a: pop    r15
    0x24b298c: ret
    0x24b298d: mov    rbx,rax
    0x24b2990: lea    rdi,[rsp+0x10]
    0x24b2995: call   1f80000 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCannotAttack>::~shared_ptr()@plt>
    0x24b299a: jmp    24b299f
    0x24b299c: mov    rbx,rax
    0x24b299f: lea    rdi,[rsp+0x8]
    0x24b29a4: call   1e10ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCannotAttack>::~Allocator()@plt>
    0x24b29a9: mov    rdi,rbx
    0x24b29ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b2910";
}
// XP2 pending 0x24b29c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCannotAttack>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b29c0: xor    eax,eax
    0x24b29c2: cmp    QWORD PTR [rsi],0x0
    0x24b29c6: sete   al
    0x24b29c9: lea    eax,[rax+rax*4]
    0x24b29cc: ret
    */
    throw "TODO: reconstruct 0x24b29c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>
// XP2 pending 0x24b2cf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::EffectFactory() {
    /* XP2 assembly
    0x24b2cf0: push   r14
    0x24b2cf2: push   rbx
    0x24b2cf3: push   rax
    0x24b2cf4: mov    rbx,rdi
    0x24b2cf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b2cfc: mov    rax,QWORD PTR [rip+0x165921d]        # 3b0bf20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>+0x8e5b8>
    0x24b2d03: add    rax,0x10
    0x24b2d07: mov    QWORD PTR [rbx],rax
    0x24b2d0a: lea    rdi,[rip+0x960465]        # 2e13176 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16c6>
    0x24b2d11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b2d16: mov    DWORD PTR [rbx+0x8],eax
    0x24b2d19: add    rsp,0x8
    0x24b2d1d: pop    rbx
    0x24b2d1e: pop    r14
    0x24b2d20: ret
    0x24b2d21: mov    r14,rax
    0x24b2d24: mov    rdi,rbx
    0x24b2d27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b2d2c: mov    rdi,r14
    0x24b2d2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b2cf0";
}
// XP2 pending 0x24b2e10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::~EffectFactory() {
    /* XP2 assembly
    0x24b2e10: push   rbx
    0x24b2e11: mov    rbx,rdi
    0x24b2e14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b2e19: mov    rdi,rbx
    0x24b2e1c: pop    rbx
    0x24b2e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b2e10";
}
// XP2 pending 0x24b2e30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::GetTypeId() const {
    /* XP2 assembly
    0x24b2e30: mov    eax,DWORD PTR [rdi+0x8]
    0x24b2e33: ret
    */
    throw "TODO: reconstruct 0x24b2e30";
}
// XP2 pending 0x24b2e40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::GetTypeName() const {
    /* XP2 assembly
    0x24b2e40: lea    rax,[rip+0x96032f]        # 2e13176 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16c6>
    0x24b2e47: ret
    */
    throw "TODO: reconstruct 0x24b2e40";
}
// XP2 pending 0x24b2e50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b2e50: ret
    */
    throw "TODO: reconstruct 0x24b2e50";
}
// XP2 pending 0x24b2e60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b2e60: mov    al,0x1
    0x24b2e62: ret
    */
    throw "TODO: reconstruct 0x24b2e60";
}
// XP2 pending 0x24b2e70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b2e70: push   r15
    0x24b2e72: push   r14
    0x24b2e74: push   rbx
    0x24b2e75: sub    rsp,0x20
    0x24b2e79: mov    r14,rdx
    0x24b2e7c: mov    rbx,rdi
    0x24b2e7f: lea    r15,[rsp+0x8]
    0x24b2e84: mov    rdi,r15
    0x24b2e87: call   1e07b40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::Allocator()@plt>
    0x24b2e8c: lea    rdi,[rsp+0x10]
    0x24b2e91: mov    rsi,r15
    0x24b2e94: call   1f80910 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitClearTerrainStartMovement> const&)@plt>
    0x24b2e99: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b2e9e: test   rdi,rdi
    0x24b2ea1: je     24b2ec6
    0x24b2ea3: mov    rsi,r14
    0x24b2ea6: call   1ec2590 <GameEffects::Effects::AdjustUnitClearTerrainStartMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b2eab: mov    rax,QWORD PTR [rsp+0x10]
    0x24b2eb0: mov    QWORD PTR [rbx],rax
    0x24b2eb3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b2eb8: mov    QWORD PTR [rbx+0x8],rax
    0x24b2ebc: xorps  xmm0,xmm0
    0x24b2ebf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b2ec4: jmp    24b2ecc
    0x24b2ec6: xorps  xmm0,xmm0
    0x24b2ec9: movups XMMWORD PTR [rbx],xmm0
    0x24b2ecc: lea    rdi,[rsp+0x10]
    0x24b2ed1: call   1ebbdc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::~shared_ptr()@plt>
    0x24b2ed6: lea    rdi,[rsp+0x8]
    0x24b2edb: call   1f04b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::~Allocator()@plt>
    0x24b2ee0: mov    rax,rbx
    0x24b2ee3: add    rsp,0x20
    0x24b2ee7: pop    rbx
    0x24b2ee8: pop    r14
    0x24b2eea: pop    r15
    0x24b2eec: ret
    0x24b2eed: mov    rbx,rax
    0x24b2ef0: lea    rdi,[rsp+0x10]
    0x24b2ef5: call   1ebbdc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::~shared_ptr()@plt>
    0x24b2efa: jmp    24b2eff
    0x24b2efc: mov    rbx,rax
    0x24b2eff: lea    rdi,[rsp+0x8]
    0x24b2f04: call   1f04b30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::~Allocator()@plt>
    0x24b2f09: mov    rdi,rbx
    0x24b2f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b2e70";
}
// XP2 pending 0x24b2f20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b2f20: xor    eax,eax
    0x24b2f22: cmp    QWORD PTR [rsi],0x0
    0x24b2f26: sete   al
    0x24b2f29: lea    eax,[rax+rax*4]
    0x24b2f2c: ret
    */
    throw "TODO: reconstruct 0x24b2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>
// XP2 pending 0x24b3250
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::EffectFactory() {
    /* XP2 assembly
    0x24b3250: push   r14
    0x24b3252: push   rbx
    0x24b3253: push   rax
    0x24b3254: mov    rbx,rdi
    0x24b3257: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b325c: mov    rax,QWORD PTR [rip+0x1652f05]        # 3b06168 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>+0x88740>
    0x24b3263: add    rax,0x10
    0x24b3267: mov    QWORD PTR [rbx],rax
    0x24b326a: lea    rdi,[rip+0x9e5855]        # 2e98ac6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3396>
    0x24b3271: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b3276: mov    DWORD PTR [rbx+0x8],eax
    0x24b3279: add    rsp,0x8
    0x24b327d: pop    rbx
    0x24b327e: pop    r14
    0x24b3280: ret
    0x24b3281: mov    r14,rax
    0x24b3284: mov    rdi,rbx
    0x24b3287: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b328c: mov    rdi,r14
    0x24b328f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b3250";
}
// XP2 pending 0x24b3370
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::~EffectFactory() {
    /* XP2 assembly
    0x24b3370: push   rbx
    0x24b3371: mov    rbx,rdi
    0x24b3374: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b3379: mov    rdi,rbx
    0x24b337c: pop    rbx
    0x24b337d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b3370";
}
// XP2 pending 0x24b3390
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::GetTypeId() const {
    /* XP2 assembly
    0x24b3390: mov    eax,DWORD PTR [rdi+0x8]
    0x24b3393: ret
    */
    throw "TODO: reconstruct 0x24b3390";
}
// XP2 pending 0x24b33a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::GetTypeName() const {
    /* XP2 assembly
    0x24b33a0: lea    rax,[rip+0x9e571f]        # 2e98ac6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3396>
    0x24b33a7: ret
    */
    throw "TODO: reconstruct 0x24b33a0";
}
// XP2 pending 0x24b33b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b33b0: ret
    */
    throw "TODO: reconstruct 0x24b33b0";
}
// XP2 pending 0x24b33c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b33c0: mov    al,0x1
    0x24b33c2: ret
    */
    throw "TODO: reconstruct 0x24b33c0";
}
// XP2 pending 0x24b33d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b33d0: push   r15
    0x24b33d2: push   r14
    0x24b33d4: push   rbx
    0x24b33d5: sub    rsp,0x20
    0x24b33d9: mov    r14,rdx
    0x24b33dc: mov    rbx,rdi
    0x24b33df: lea    r15,[rsp+0x8]
    0x24b33e4: mov    rdi,r15
    0x24b33e7: call   1edabe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatCapture>::Allocator()@plt>
    0x24b33ec: lea    rdi,[rsp+0x10]
    0x24b33f1: mov    rsi,r15
    0x24b33f4: call   1e6b510 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatCapture> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatCapture>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatCapture>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatCapture> const&)@plt>
    0x24b33f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b33fe: test   rdi,rdi
    0x24b3401: je     24b3426
    0x24b3403: mov    rsi,r14
    0x24b3406: call   1f6eaa0 <GameEffects::Effects::AdjustUnitCombatCapture::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b340b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b3410: mov    QWORD PTR [rbx],rax
    0x24b3413: mov    rax,QWORD PTR [rsp+0x18]
    0x24b3418: mov    QWORD PTR [rbx+0x8],rax
    0x24b341c: xorps  xmm0,xmm0
    0x24b341f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b3424: jmp    24b342c
    0x24b3426: xorps  xmm0,xmm0
    0x24b3429: movups XMMWORD PTR [rbx],xmm0
    0x24b342c: lea    rdi,[rsp+0x10]
    0x24b3431: call   1e95c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatCapture>::~shared_ptr()@plt>
    0x24b3436: lea    rdi,[rsp+0x8]
    0x24b343b: call   1ec7750 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatCapture>::~Allocator()@plt>
    0x24b3440: mov    rax,rbx
    0x24b3443: add    rsp,0x20
    0x24b3447: pop    rbx
    0x24b3448: pop    r14
    0x24b344a: pop    r15
    0x24b344c: ret
    0x24b344d: mov    rbx,rax
    0x24b3450: lea    rdi,[rsp+0x10]
    0x24b3455: call   1e95c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatCapture>::~shared_ptr()@plt>
    0x24b345a: jmp    24b345f
    0x24b345c: mov    rbx,rax
    0x24b345f: lea    rdi,[rsp+0x8]
    0x24b3464: call   1ec7750 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatCapture>::~Allocator()@plt>
    0x24b3469: mov    rdi,rbx
    0x24b346c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b33d0";
}
// XP2 pending 0x24b3480
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b3480: xor    eax,eax
    0x24b3482: cmp    QWORD PTR [rsi],0x0
    0x24b3486: sete   al
    0x24b3489: lea    eax,[rax+rax*4]
    0x24b348c: ret
    */
    throw "TODO: reconstruct 0x24b3480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>
// XP2 pending 0x24b37b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::EffectFactory() {
    /* XP2 assembly
    0x24b37b0: push   r14
    0x24b37b2: push   rbx
    0x24b37b3: push   rax
    0x24b37b4: mov    rbx,rdi
    0x24b37b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b37bc: mov    rax,QWORD PTR [rip+0x1659c7d]        # 3b0d440 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>+0x8f958>
    0x24b37c3: add    rax,0x10
    0x24b37c7: mov    QWORD PTR [rbx],rax
    0x24b37ca: lea    rdi,[rip+0x9e5317]        # 2e98ae8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33b8>
    0x24b37d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b37d6: mov    DWORD PTR [rbx+0x8],eax
    0x24b37d9: add    rsp,0x8
    0x24b37dd: pop    rbx
    0x24b37de: pop    r14
    0x24b37e0: ret
    0x24b37e1: mov    r14,rax
    0x24b37e4: mov    rdi,rbx
    0x24b37e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b37ec: mov    rdi,r14
    0x24b37ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b37b0";
}
// XP2 pending 0x24b38d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::~EffectFactory() {
    /* XP2 assembly
    0x24b38d0: push   rbx
    0x24b38d1: mov    rbx,rdi
    0x24b38d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b38d9: mov    rdi,rbx
    0x24b38dc: pop    rbx
    0x24b38dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b38d0";
}
// XP2 pending 0x24b38f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::GetTypeId() const {
    /* XP2 assembly
    0x24b38f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b38f3: ret
    */
    throw "TODO: reconstruct 0x24b38f0";
}
// XP2 pending 0x24b3900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::GetTypeName() const {
    /* XP2 assembly
    0x24b3900: lea    rax,[rip+0x9e51e1]        # 2e98ae8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33b8>
    0x24b3907: ret
    */
    throw "TODO: reconstruct 0x24b3900";
}
// XP2 pending 0x24b3910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b3910: ret
    */
    throw "TODO: reconstruct 0x24b3910";
}
// XP2 pending 0x24b3920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b3920: mov    al,0x1
    0x24b3922: ret
    */
    throw "TODO: reconstruct 0x24b3920";
}
// XP2 pending 0x24b3930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b3930: push   r15
    0x24b3932: push   r14
    0x24b3934: push   rbx
    0x24b3935: sub    rsp,0x20
    0x24b3939: mov    r14,rdx
    0x24b393c: mov    rbx,rdi
    0x24b393f: lea    r15,[rsp+0x8]
    0x24b3944: mov    rdi,r15
    0x24b3947: call   1e7b7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrength>::Allocator()@plt>
    0x24b394c: lea    rdi,[rsp+0x10]
    0x24b3951: mov    rsi,r15
    0x24b3954: call   1f71ab0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrength> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrength>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrength>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrength> const&)@plt>
    0x24b3959: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b395e: test   rdi,rdi
    0x24b3961: je     24b3986
    0x24b3963: mov    rsi,r14
    0x24b3966: call   1e35eb0 <GameEffects::Effects::AdjustUnitCombatStrength::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b396b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b3970: mov    QWORD PTR [rbx],rax
    0x24b3973: mov    rax,QWORD PTR [rsp+0x18]
    0x24b3978: mov    QWORD PTR [rbx+0x8],rax
    0x24b397c: xorps  xmm0,xmm0
    0x24b397f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b3984: jmp    24b398c
    0x24b3986: xorps  xmm0,xmm0
    0x24b3989: movups XMMWORD PTR [rbx],xmm0
    0x24b398c: lea    rdi,[rsp+0x10]
    0x24b3991: call   1f12a50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrength>::~shared_ptr()@plt>
    0x24b3996: lea    rdi,[rsp+0x8]
    0x24b399b: call   1e93010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrength>::~Allocator()@plt>
    0x24b39a0: mov    rax,rbx
    0x24b39a3: add    rsp,0x20
    0x24b39a7: pop    rbx
    0x24b39a8: pop    r14
    0x24b39aa: pop    r15
    0x24b39ac: ret
    0x24b39ad: mov    rbx,rax
    0x24b39b0: lea    rdi,[rsp+0x10]
    0x24b39b5: call   1f12a50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrength>::~shared_ptr()@plt>
    0x24b39ba: jmp    24b39bf
    0x24b39bc: mov    rbx,rax
    0x24b39bf: lea    rdi,[rsp+0x8]
    0x24b39c4: call   1e93010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrength>::~Allocator()@plt>
    0x24b39c9: mov    rdi,rbx
    0x24b39cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b3930";
}
// XP2 pending 0x24b39e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrength>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b39e0: xor    eax,eax
    0x24b39e2: cmp    QWORD PTR [rsi],0x0
    0x24b39e6: sete   al
    0x24b39e9: lea    eax,[rax+rax*4]
    0x24b39ec: ret
    */
    throw "TODO: reconstruct 0x24b39e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>
// XP2 pending 0x24b3d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::EffectFactory() {
    /* XP2 assembly
    0x24b3d10: push   r14
    0x24b3d12: push   rbx
    0x24b3d13: push   rax
    0x24b3d14: mov    rbx,rdi
    0x24b3d17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b3d1c: mov    rax,QWORD PTR [rip+0x165acfd]        # 3b0ea20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>+0x90e78>
    0x24b3d23: add    rax,0x10
    0x24b3d27: mov    QWORD PTR [rbx],rax
    0x24b3d2a: lea    rdi,[rip+0x9e4de2]        # 2e98b13 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33e3>
    0x24b3d31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b3d36: mov    DWORD PTR [rbx+0x8],eax
    0x24b3d39: add    rsp,0x8
    0x24b3d3d: pop    rbx
    0x24b3d3e: pop    r14
    0x24b3d40: ret
    0x24b3d41: mov    r14,rax
    0x24b3d44: mov    rdi,rbx
    0x24b3d47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b3d4c: mov    rdi,r14
    0x24b3d4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b3d10";
}
// XP2 pending 0x24b3e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::~EffectFactory() {
    /* XP2 assembly
    0x24b3e30: push   rbx
    0x24b3e31: mov    rbx,rdi
    0x24b3e34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b3e39: mov    rdi,rbx
    0x24b3e3c: pop    rbx
    0x24b3e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b3e30";
}
// XP2 pending 0x24b3e50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::GetTypeId() const {
    /* XP2 assembly
    0x24b3e50: mov    eax,DWORD PTR [rdi+0x8]
    0x24b3e53: ret
    */
    throw "TODO: reconstruct 0x24b3e50";
}
// XP2 pending 0x24b3e60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::GetTypeName() const {
    /* XP2 assembly
    0x24b3e60: lea    rax,[rip+0x9e4cac]        # 2e98b13 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33e3>
    0x24b3e67: ret
    */
    throw "TODO: reconstruct 0x24b3e60";
}
// XP2 pending 0x24b3e70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b3e70: ret
    */
    throw "TODO: reconstruct 0x24b3e70";
}
// XP2 pending 0x24b3e80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b3e80: mov    al,0x1
    0x24b3e82: ret
    */
    throw "TODO: reconstruct 0x24b3e80";
}
// XP2 pending 0x24b3e90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b3e90: push   r15
    0x24b3e92: push   r14
    0x24b3e94: push   rbx
    0x24b3e95: sub    rsp,0x20
    0x24b3e99: mov    r14,rdx
    0x24b3e9c: mov    rbx,rdi
    0x24b3e9f: lea    r15,[rsp+0x8]
    0x24b3ea4: mov    rdi,r15
    0x24b3ea7: call   1fb50d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::Allocator()@plt>
    0x24b3eac: lea    rdi,[rsp+0x10]
    0x24b3eb1: mov    rsi,r15
    0x24b3eb4: call   1e25090 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrengthForEra> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrengthForEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrengthForEra> const&)@plt>
    0x24b3eb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b3ebe: test   rdi,rdi
    0x24b3ec1: je     24b3ee6
    0x24b3ec3: mov    rsi,r14
    0x24b3ec6: call   1e91bd0 <GameEffects::Effects::AdjustUnitCombatStrengthForEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b3ecb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b3ed0: mov    QWORD PTR [rbx],rax
    0x24b3ed3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b3ed8: mov    QWORD PTR [rbx+0x8],rax
    0x24b3edc: xorps  xmm0,xmm0
    0x24b3edf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b3ee4: jmp    24b3eec
    0x24b3ee6: xorps  xmm0,xmm0
    0x24b3ee9: movups XMMWORD PTR [rbx],xmm0
    0x24b3eec: lea    rdi,[rsp+0x10]
    0x24b3ef1: call   1ea5d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::~shared_ptr()@plt>
    0x24b3ef6: lea    rdi,[rsp+0x8]
    0x24b3efb: call   1f68890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::~Allocator()@plt>
    0x24b3f00: mov    rax,rbx
    0x24b3f03: add    rsp,0x20
    0x24b3f07: pop    rbx
    0x24b3f08: pop    r14
    0x24b3f0a: pop    r15
    0x24b3f0c: ret
    0x24b3f0d: mov    rbx,rax
    0x24b3f10: lea    rdi,[rsp+0x10]
    0x24b3f15: call   1ea5d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::~shared_ptr()@plt>
    0x24b3f1a: jmp    24b3f1f
    0x24b3f1c: mov    rbx,rax
    0x24b3f1f: lea    rdi,[rsp+0x8]
    0x24b3f24: call   1f68890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::~Allocator()@plt>
    0x24b3f29: mov    rdi,rbx
    0x24b3f2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b3e90";
}
// XP2 pending 0x24b3f40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b3f40: xor    eax,eax
    0x24b3f42: cmp    QWORD PTR [rsi],0x0
    0x24b3f46: sete   al
    0x24b3f49: lea    eax,[rax+rax*4]
    0x24b3f4c: ret
    */
    throw "TODO: reconstruct 0x24b3f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>
// XP2 pending 0x2593910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::EffectFactory() {
    /* XP2 assembly
    0x2593910: push   r14
    0x2593912: push   rbx
    0x2593913: push   rax
    0x2593914: mov    rbx,rdi
    0x2593917: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259391c: mov    rax,QWORD PTR [rip+0x157ad55]        # 3b0e678 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>+0x788d0>
    0x2593923: add    rax,0x10
    0x2593927: mov    QWORD PTR [rbx],rax
    0x259392a: lea    rdi,[rip+0x90b4c8]        # 2e9edf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96c9>
    0x2593931: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2593936: mov    DWORD PTR [rbx+0x8],eax
    0x2593939: add    rsp,0x8
    0x259393d: pop    rbx
    0x259393e: pop    r14
    0x2593940: ret
    0x2593941: mov    r14,rax
    0x2593944: mov    rdi,rbx
    0x2593947: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259394c: mov    rdi,r14
    0x259394f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2593910";
}
// XP2 pending 0x2593a30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::~EffectFactory() {
    /* XP2 assembly
    0x2593a30: push   rbx
    0x2593a31: mov    rbx,rdi
    0x2593a34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2593a39: mov    rdi,rbx
    0x2593a3c: pop    rbx
    0x2593a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2593a30";
}
// XP2 pending 0x2593a50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::GetTypeId() const {
    /* XP2 assembly
    0x2593a50: mov    eax,DWORD PTR [rdi+0x8]
    0x2593a53: ret
    */
    throw "TODO: reconstruct 0x2593a50";
}
// XP2 pending 0x2593a60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::GetTypeName() const {
    /* XP2 assembly
    0x2593a60: lea    rax,[rip+0x90b392]        # 2e9edf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96c9>
    0x2593a67: ret
    */
    throw "TODO: reconstruct 0x2593a60";
}
// XP2 pending 0x2593a70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2593a70: ret
    */
    throw "TODO: reconstruct 0x2593a70";
}
// XP2 pending 0x2593a80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2593a80: mov    al,0x1
    0x2593a82: ret
    */
    throw "TODO: reconstruct 0x2593a80";
}
// XP2 pending 0x2593a90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2593a90: push   r15
    0x2593a92: push   r14
    0x2593a94: push   rbx
    0x2593a95: sub    rsp,0x20
    0x2593a99: mov    r14,rdx
    0x2593a9c: mov    rbx,rdi
    0x2593a9f: lea    r15,[rsp+0x8]
    0x2593aa4: mov    rdi,r15
    0x2593aa7: call   1f64540 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatUnitCapture>::Allocator()@plt>
    0x2593aac: lea    rdi,[rsp+0x10]
    0x2593ab1: mov    rsi,r15
    0x2593ab4: call   1f87230 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatUnitCapture> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatUnitCapture>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatUnitCapture>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatUnitCapture> const&)@plt>
    0x2593ab9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2593abe: test   rdi,rdi
    0x2593ac1: je     2593ae6
    0x2593ac3: mov    rsi,r14
    0x2593ac6: call   1e7a0d0 <GameEffects::Effects::AdjustUnitCombatUnitCapture::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2593acb: mov    rax,QWORD PTR [rsp+0x10]
    0x2593ad0: mov    QWORD PTR [rbx],rax
    0x2593ad3: mov    rax,QWORD PTR [rsp+0x18]
    0x2593ad8: mov    QWORD PTR [rbx+0x8],rax
    0x2593adc: xorps  xmm0,xmm0
    0x2593adf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2593ae4: jmp    2593aec
    0x2593ae6: xorps  xmm0,xmm0
    0x2593ae9: movups XMMWORD PTR [rbx],xmm0
    0x2593aec: lea    rdi,[rsp+0x10]
    0x2593af1: call   1ecee00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatUnitCapture>::~shared_ptr()@plt>
    0x2593af6: lea    rdi,[rsp+0x8]
    0x2593afb: call   1f97f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatUnitCapture>::~Allocator()@plt>
    0x2593b00: mov    rax,rbx
    0x2593b03: add    rsp,0x20
    0x2593b07: pop    rbx
    0x2593b08: pop    r14
    0x2593b0a: pop    r15
    0x2593b0c: ret
    0x2593b0d: mov    rbx,rax
    0x2593b10: lea    rdi,[rsp+0x10]
    0x2593b15: call   1ecee00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitCombatUnitCapture>::~shared_ptr()@plt>
    0x2593b1a: jmp    2593b1f
    0x2593b1c: mov    rbx,rax
    0x2593b1f: lea    rdi,[rsp+0x8]
    0x2593b24: call   1f97f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitCombatUnitCapture>::~Allocator()@plt>
    0x2593b29: mov    rdi,rbx
    0x2593b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2593a90";
}
// XP2 pending 0x2593b40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatUnitCapture>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2593b40: xor    eax,eax
    0x2593b42: cmp    QWORD PTR [rsi],0x0
    0x2593b46: sete   al
    0x2593b49: lea    eax,[rax+rax*4]
    0x2593b4c: ret
    */
    throw "TODO: reconstruct 0x2593b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>
// XP2 pending 0x24b4270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::EffectFactory() {
    /* XP2 assembly
    0x24b4270: push   r14
    0x24b4272: push   rbx
    0x24b4273: push   rax
    0x24b4274: mov    rbx,rdi
    0x24b4277: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b427c: mov    rax,QWORD PTR [rip+0x1665f85]        # 3b1a208 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>+0x9c5a0>
    0x24b4283: add    rax,0x10
    0x24b4287: mov    QWORD PTR [rbx],rax
    0x24b428a: lea    rdi,[rip+0x9e4951]        # 2e98be2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34b2>
    0x24b4291: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b4296: mov    DWORD PTR [rbx+0x8],eax
    0x24b4299: add    rsp,0x8
    0x24b429d: pop    rbx
    0x24b429e: pop    r14
    0x24b42a0: ret
    0x24b42a1: mov    r14,rax
    0x24b42a4: mov    rdi,rbx
    0x24b42a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b42ac: mov    rdi,r14
    0x24b42af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b4270";
}
// XP2 pending 0x24b43a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::~EffectFactory() {
    /* XP2 assembly
    0x24b43a0: push   rbx
    0x24b43a1: mov    rbx,rdi
    0x24b43a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b43a9: mov    rdi,rbx
    0x24b43ac: pop    rbx
    0x24b43ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b43a0";
}
// XP2 pending 0x24b43c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::GetTypeId() const {
    /* XP2 assembly
    0x24b43c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b43c3: ret
    */
    throw "TODO: reconstruct 0x24b43c0";
}
// XP2 pending 0x24b43d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::GetTypeName() const {
    /* XP2 assembly
    0x24b43d0: lea    rax,[rip+0x9e480b]        # 2e98be2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34b2>
    0x24b43d7: ret
    */
    throw "TODO: reconstruct 0x24b43d0";
}
// XP2 pending 0x24b43e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b43e0: ret
    */
    throw "TODO: reconstruct 0x24b43e0";
}
// XP2 pending 0x24b43f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b43f0: mov    al,0x1
    0x24b43f2: ret
    */
    throw "TODO: reconstruct 0x24b43f0";
}
// XP2 pending 0x24b4400
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b4400: push   r15
    0x24b4402: push   r14
    0x24b4404: push   rbx
    0x24b4405: sub    rsp,0x20
    0x24b4409: mov    r14,rdx
    0x24b440c: mov    rbx,rdi
    0x24b440f: lea    r15,[rsp+0x8]
    0x24b4414: mov    rdi,r15
    0x24b4417: call   1f323e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitConvertsBarbarians>::Allocator()@plt>
    0x24b441c: lea    rdi,[rsp+0x10]
    0x24b4421: mov    rsi,r15
    0x24b4424: call   1f46740 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitConvertsBarbarians> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitConvertsBarbarians>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitConvertsBarbarians>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitConvertsBarbarians> const&)@plt>
    0x24b4429: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b442e: test   rdi,rdi
    0x24b4431: je     24b4456
    0x24b4433: mov    rsi,r14
    0x24b4436: call   1f10350 <GameEffects::Effects::AdjustUnitConvertsBarbarians::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b443b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b4440: mov    QWORD PTR [rbx],rax
    0x24b4443: mov    rax,QWORD PTR [rsp+0x18]
    0x24b4448: mov    QWORD PTR [rbx+0x8],rax
    0x24b444c: xorps  xmm0,xmm0
    0x24b444f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b4454: jmp    24b445c
    0x24b4456: xorps  xmm0,xmm0
    0x24b4459: movups XMMWORD PTR [rbx],xmm0
    0x24b445c: lea    rdi,[rsp+0x10]
    0x24b4461: call   1f020c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitConvertsBarbarians>::~shared_ptr()@plt>
    0x24b4466: lea    rdi,[rsp+0x8]
    0x24b446b: call   1f92db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitConvertsBarbarians>::~Allocator()@plt>
    0x24b4470: mov    rax,rbx
    0x24b4473: add    rsp,0x20
    0x24b4477: pop    rbx
    0x24b4478: pop    r14
    0x24b447a: pop    r15
    0x24b447c: ret
    0x24b447d: mov    rbx,rax
    0x24b4480: lea    rdi,[rsp+0x10]
    0x24b4485: call   1f020c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitConvertsBarbarians>::~shared_ptr()@plt>
    0x24b448a: jmp    24b448f
    0x24b448c: mov    rbx,rax
    0x24b448f: lea    rdi,[rsp+0x8]
    0x24b4494: call   1f92db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitConvertsBarbarians>::~Allocator()@plt>
    0x24b4499: mov    rdi,rbx
    0x24b449c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b4400";
}
// XP2 pending 0x24b44b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b44b0: xor    eax,eax
    0x24b44b2: cmp    QWORD PTR [rsi],0x0
    0x24b44b6: sete   al
    0x24b44b9: lea    eax,[rax+rax*4]
    0x24b44bc: ret
    */
    throw "TODO: reconstruct 0x24b44b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>
// XP2 pending 0x24b47e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::EffectFactory() {
    /* XP2 assembly
    0x24b47e0: push   r14
    0x24b47e2: push   rbx
    0x24b47e3: push   rax
    0x24b47e4: mov    rbx,rdi
    0x24b47e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b47ec: mov    rax,QWORD PTR [rip+0x165bc25]        # 3b10418 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>+0x926f0>
    0x24b47f3: add    rax,0x10
    0x24b47f7: mov    QWORD PTR [rbx],rax
    0x24b47fa: lea    rdi,[rip+0x9e4411]        # 2e98c12 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34e2>
    0x24b4801: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b4806: mov    DWORD PTR [rbx+0x8],eax
    0x24b4809: add    rsp,0x8
    0x24b480d: pop    rbx
    0x24b480e: pop    r14
    0x24b4810: ret
    0x24b4811: mov    r14,rax
    0x24b4814: mov    rdi,rbx
    0x24b4817: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b481c: mov    rdi,r14
    0x24b481f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b47e0";
}
// XP2 pending 0x24b4900
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::~EffectFactory() {
    /* XP2 assembly
    0x24b4900: push   rbx
    0x24b4901: mov    rbx,rdi
    0x24b4904: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b4909: mov    rdi,rbx
    0x24b490c: pop    rbx
    0x24b490d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b4900";
}
// XP2 pending 0x24b4920
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::GetTypeId() const {
    /* XP2 assembly
    0x24b4920: mov    eax,DWORD PTR [rdi+0x8]
    0x24b4923: ret
    */
    throw "TODO: reconstruct 0x24b4920";
}
// XP2 pending 0x24b4930
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::GetTypeName() const {
    /* XP2 assembly
    0x24b4930: lea    rax,[rip+0x9e42db]        # 2e98c12 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34e2>
    0x24b4937: ret
    */
    throw "TODO: reconstruct 0x24b4930";
}
// XP2 pending 0x24b4940
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b4940: ret
    */
    throw "TODO: reconstruct 0x24b4940";
}
// XP2 pending 0x24b4950
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b4950: mov    al,0x1
    0x24b4952: ret
    */
    throw "TODO: reconstruct 0x24b4950";
}
// XP2 pending 0x24b4960
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b4960: push   r15
    0x24b4962: push   r14
    0x24b4964: push   rbx
    0x24b4965: sub    rsp,0x20
    0x24b4969: mov    r14,rdx
    0x24b496c: mov    rbx,rdi
    0x24b496f: lea    r15,[rsp+0x8]
    0x24b4974: mov    rdi,r15
    0x24b4977: call   1f5ca40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDamage>::Allocator()@plt>
    0x24b497c: lea    rdi,[rsp+0x10]
    0x24b4981: mov    rsi,r15
    0x24b4984: call   1f70470 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDamage> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDamage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDamage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDamage> const&)@plt>
    0x24b4989: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b498e: test   rdi,rdi
    0x24b4991: je     24b49b6
    0x24b4993: mov    rsi,r14
    0x24b4996: call   1e97e60 <GameEffects::Effects::AdjustUnitDamage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b499b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b49a0: mov    QWORD PTR [rbx],rax
    0x24b49a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b49a8: mov    QWORD PTR [rbx+0x8],rax
    0x24b49ac: xorps  xmm0,xmm0
    0x24b49af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b49b4: jmp    24b49bc
    0x24b49b6: xorps  xmm0,xmm0
    0x24b49b9: movups XMMWORD PTR [rbx],xmm0
    0x24b49bc: lea    rdi,[rsp+0x10]
    0x24b49c1: call   1eb5500 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDamage>::~shared_ptr()@plt>
    0x24b49c6: lea    rdi,[rsp+0x8]
    0x24b49cb: call   1e4f060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDamage>::~Allocator()@plt>
    0x24b49d0: mov    rax,rbx
    0x24b49d3: add    rsp,0x20
    0x24b49d7: pop    rbx
    0x24b49d8: pop    r14
    0x24b49da: pop    r15
    0x24b49dc: ret
    0x24b49dd: mov    rbx,rax
    0x24b49e0: lea    rdi,[rsp+0x10]
    0x24b49e5: call   1eb5500 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDamage>::~shared_ptr()@plt>
    0x24b49ea: jmp    24b49ef
    0x24b49ec: mov    rbx,rax
    0x24b49ef: lea    rdi,[rsp+0x8]
    0x24b49f4: call   1e4f060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDamage>::~Allocator()@plt>
    0x24b49f9: mov    rdi,rbx
    0x24b49fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b4960";
}
// XP2 pending 0x24b4a10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b4a10: xor    eax,eax
    0x24b4a12: cmp    QWORD PTR [rsi],0x0
    0x24b4a16: sete   al
    0x24b4a19: lea    eax,[rax+rax*4]
    0x24b4a1c: ret
    */
    throw "TODO: reconstruct 0x24b4a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>
// XP2 pending 0x2593e90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::EffectFactory() {
    /* XP2 assembly
    0x2593e90: push   r14
    0x2593e92: push   rbx
    0x2593e93: push   rax
    0x2593e94: mov    rbx,rdi
    0x2593e97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2593e9c: mov    rax,QWORD PTR [rip+0x158889d]        # 3b1c740 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>+0x868d8>
    0x2593ea3: add    rax,0x10
    0x2593ea7: mov    QWORD PTR [rbx],rax
    0x2593eaa: lea    rdi,[rip+0x90af6f]        # 2e9ee20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96f0>
    0x2593eb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2593eb6: mov    DWORD PTR [rbx+0x8],eax
    0x2593eb9: add    rsp,0x8
    0x2593ebd: pop    rbx
    0x2593ebe: pop    r14
    0x2593ec0: ret
    0x2593ec1: mov    r14,rax
    0x2593ec4: mov    rdi,rbx
    0x2593ec7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2593ecc: mov    rdi,r14
    0x2593ecf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2593e90";
}
// XP2 pending 0x2593fb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2593fb0: push   rbx
    0x2593fb1: mov    rbx,rdi
    0x2593fb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2593fb9: mov    rdi,rbx
    0x2593fbc: pop    rbx
    0x2593fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2593fb0";
}
// XP2 pending 0x2593fd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2593fd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2593fd3: ret
    */
    throw "TODO: reconstruct 0x2593fd0";
}
// XP2 pending 0x2593fe0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2593fe0: lea    rax,[rip+0x90ae39]        # 2e9ee20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96f0>
    0x2593fe7: ret
    */
    throw "TODO: reconstruct 0x2593fe0";
}
// XP2 pending 0x2593ff0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2593ff0: ret
    */
    throw "TODO: reconstruct 0x2593ff0";
}
// XP2 pending 0x2594000
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2594000: mov    al,0x1
    0x2594002: ret
    */
    throw "TODO: reconstruct 0x2594000";
}
// XP2 pending 0x2594010
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2594010: push   r15
    0x2594012: push   r14
    0x2594014: push   rbx
    0x2594015: sub    rsp,0x20
    0x2594019: mov    r14,rdx
    0x259401c: mov    rbx,rdi
    0x259401f: lea    r15,[rsp+0x8]
    0x2594024: mov    rdi,r15
    0x2594027: call   1e94a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::Allocator()@plt>
    0x259402c: lea    rdi,[rsp+0x10]
    0x2594031: mov    rsi,r15
    0x2594034: call   1f27460 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDiploVizCombatModifier> const&)@plt>
    0x2594039: mov    rdi,QWORD PTR [rsp+0x10]
    0x259403e: test   rdi,rdi
    0x2594041: je     2594066
    0x2594043: mov    rsi,r14
    0x2594046: call   1f907f0 <GameEffects::Effects::AdjustUnitDiploVizCombatModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259404b: mov    rax,QWORD PTR [rsp+0x10]
    0x2594050: mov    QWORD PTR [rbx],rax
    0x2594053: mov    rax,QWORD PTR [rsp+0x18]
    0x2594058: mov    QWORD PTR [rbx+0x8],rax
    0x259405c: xorps  xmm0,xmm0
    0x259405f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2594064: jmp    259406c
    0x2594066: xorps  xmm0,xmm0
    0x2594069: movups XMMWORD PTR [rbx],xmm0
    0x259406c: lea    rdi,[rsp+0x10]
    0x2594071: call   1fa7650 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::~shared_ptr()@plt>
    0x2594076: lea    rdi,[rsp+0x8]
    0x259407b: call   1e21de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::~Allocator()@plt>
    0x2594080: mov    rax,rbx
    0x2594083: add    rsp,0x20
    0x2594087: pop    rbx
    0x2594088: pop    r14
    0x259408a: pop    r15
    0x259408c: ret
    0x259408d: mov    rbx,rax
    0x2594090: lea    rdi,[rsp+0x10]
    0x2594095: call   1fa7650 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::~shared_ptr()@plt>
    0x259409a: jmp    259409f
    0x259409c: mov    rbx,rax
    0x259409f: lea    rdi,[rsp+0x8]
    0x25940a4: call   1e21de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::~Allocator()@plt>
    0x25940a9: mov    rdi,rbx
    0x25940ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2594010";
}
// XP2 pending 0x25940c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDiploVizCombatModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25940c0: xor    eax,eax
    0x25940c2: cmp    QWORD PTR [rsi],0x0
    0x25940c6: sete   al
    0x25940c9: lea    eax,[rax+rax*4]
    0x25940cc: ret
    */
    throw "TODO: reconstruct 0x25940c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>
// XP2 pending 0x25943f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::EffectFactory() {
    /* XP2 assembly
    0x25943f0: push   r14
    0x25943f2: push   rbx
    0x25943f3: push   rax
    0x25943f4: mov    rbx,rdi
    0x25943f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25943fc: mov    rax,QWORD PTR [rip+0x157197d]        # 3b05d80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>+0x6fe58>
    0x2594403: add    rax,0x10
    0x2594407: mov    QWORD PTR [rbx],rax
    0x259440a: lea    rdi,[rip+0x87ed95]        # 2e131a6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16f6>
    0x2594411: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2594416: mov    DWORD PTR [rbx+0x8],eax
    0x2594419: add    rsp,0x8
    0x259441d: pop    rbx
    0x259441e: pop    r14
    0x2594420: ret
    0x2594421: mov    r14,rax
    0x2594424: mov    rdi,rbx
    0x2594427: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259442c: mov    rdi,r14
    0x259442f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25943f0";
}
// XP2 pending 0x2594510
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::~EffectFactory() {
    /* XP2 assembly
    0x2594510: push   rbx
    0x2594511: mov    rbx,rdi
    0x2594514: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2594519: mov    rdi,rbx
    0x259451c: pop    rbx
    0x259451d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2594510";
}
// XP2 pending 0x2594530
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::GetTypeId() const {
    /* XP2 assembly
    0x2594530: mov    eax,DWORD PTR [rdi+0x8]
    0x2594533: ret
    */
    throw "TODO: reconstruct 0x2594530";
}
// XP2 pending 0x2594540
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::GetTypeName() const {
    /* XP2 assembly
    0x2594540: lea    rax,[rip+0x87ec5f]        # 2e131a6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x16f6>
    0x2594547: ret
    */
    throw "TODO: reconstruct 0x2594540";
}
// XP2 pending 0x2594550
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2594550: ret
    */
    throw "TODO: reconstruct 0x2594550";
}
// XP2 pending 0x2594560
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2594560: mov    al,0x1
    0x2594562: ret
    */
    throw "TODO: reconstruct 0x2594560";
}
// XP2 pending 0x2594570
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2594570: push   r15
    0x2594572: push   r14
    0x2594574: push   rbx
    0x2594575: sub    rsp,0x20
    0x2594579: mov    r14,rdx
    0x259457c: mov    rbx,rdi
    0x259457f: lea    r15,[rsp+0x8]
    0x2594584: mov    rdi,r15
    0x2594587: call   1e9bdc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::Allocator()@plt>
    0x259458c: lea    rdi,[rsp+0x10]
    0x2594591: mov    rsi,r15
    0x2594594: call   1f4aa80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage> const&)@plt>
    0x2594599: mov    rdi,QWORD PTR [rsp+0x10]
    0x259459e: test   rdi,rdi
    0x25945a1: je     25945c6
    0x25945a3: mov    rsi,r14
    0x25945a6: call   1f9c3f0 <GameEffects::Effects::AdjustUnitDirectLoyaltyDamage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25945ab: mov    rax,QWORD PTR [rsp+0x10]
    0x25945b0: mov    QWORD PTR [rbx],rax
    0x25945b3: mov    rax,QWORD PTR [rsp+0x18]
    0x25945b8: mov    QWORD PTR [rbx+0x8],rax
    0x25945bc: xorps  xmm0,xmm0
    0x25945bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25945c4: jmp    25945cc
    0x25945c6: xorps  xmm0,xmm0
    0x25945c9: movups XMMWORD PTR [rbx],xmm0
    0x25945cc: lea    rdi,[rsp+0x10]
    0x25945d1: call   1f528b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::~shared_ptr()@plt>
    0x25945d6: lea    rdi,[rsp+0x8]
    0x25945db: call   1f51a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::~Allocator()@plt>
    0x25945e0: mov    rax,rbx
    0x25945e3: add    rsp,0x20
    0x25945e7: pop    rbx
    0x25945e8: pop    r14
    0x25945ea: pop    r15
    0x25945ec: ret
    0x25945ed: mov    rbx,rax
    0x25945f0: lea    rdi,[rsp+0x10]
    0x25945f5: call   1f528b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::~shared_ptr()@plt>
    0x25945fa: jmp    25945ff
    0x25945fc: mov    rbx,rax
    0x25945ff: lea    rdi,[rsp+0x8]
    0x2594604: call   1f51a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::~Allocator()@plt>
    0x2594609: mov    rdi,rbx
    0x259460c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2594570";
}
// XP2 pending 0x2594620
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2594620: xor    eax,eax
    0x2594622: cmp    QWORD PTR [rsi],0x0
    0x2594626: sete   al
    0x2594629: lea    eax,[rax+rax*4]
    0x259462c: ret
    */
    throw "TODO: reconstruct 0x2594620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>
// XP2 pending 0x2610e70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::EffectFactory() {
    /* XP2 assembly
    0x2610e70: push   r14
    0x2610e72: push   rbx
    0x2610e73: push   rax
    0x2610e74: mov    rbx,rdi
    0x2610e77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2610e7c: mov    rax,QWORD PTR [rip+0x14fa3ad]        # 3b0b230 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>+0x67738>
    0x2610e83: add    rax,0x10
    0x2610e87: mov    QWORD PTR [rbx],rax
    0x2610e8a: lea    rdi,[rip+0x892da1]        # 2ea3c32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe502>
    0x2610e91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2610e96: mov    DWORD PTR [rbx+0x8],eax
    0x2610e99: add    rsp,0x8
    0x2610e9d: pop    rbx
    0x2610e9e: pop    r14
    0x2610ea0: ret
    0x2610ea1: mov    r14,rax
    0x2610ea4: mov    rdi,rbx
    0x2610ea7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2610eac: mov    rdi,r14
    0x2610eaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2610e70";
}
// XP2 pending 0x2610f90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::~EffectFactory() {
    /* XP2 assembly
    0x2610f90: push   rbx
    0x2610f91: mov    rbx,rdi
    0x2610f94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2610f99: mov    rdi,rbx
    0x2610f9c: pop    rbx
    0x2610f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2610f90";
}
// XP2 pending 0x2610fb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::GetTypeId() const {
    /* XP2 assembly
    0x2610fb0: mov    eax,DWORD PTR [rdi+0x8]
    0x2610fb3: ret
    */
    throw "TODO: reconstruct 0x2610fb0";
}
// XP2 pending 0x2610fc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::GetTypeName() const {
    /* XP2 assembly
    0x2610fc0: lea    rax,[rip+0x892c6b]        # 2ea3c32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe502>
    0x2610fc7: ret
    */
    throw "TODO: reconstruct 0x2610fc0";
}
// XP2 pending 0x2610fd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2610fd0: ret
    */
    throw "TODO: reconstruct 0x2610fd0";
}
// XP2 pending 0x2610fe0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2610fe0: mov    al,0x1
    0x2610fe2: ret
    */
    throw "TODO: reconstruct 0x2610fe0";
}
// XP2 pending 0x2610ff0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2610ff0: push   r15
    0x2610ff2: push   r14
    0x2610ff4: push   rbx
    0x2610ff5: sub    rsp,0x20
    0x2610ff9: mov    r14,rdx
    0x2610ffc: mov    rbx,rdi
    0x2610fff: lea    r15,[rsp+0x8]
    0x2611004: mov    rdi,r15
    0x2611007: call   1f44c10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDisasterCharges>::Allocator()@plt>
    0x261100c: lea    rdi,[rsp+0x10]
    0x2611011: mov    rsi,r15
    0x2611014: call   1f6dd90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDisasterCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDisasterCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDisasterCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDisasterCharges> const&)@plt>
    0x2611019: mov    rdi,QWORD PTR [rsp+0x10]
    0x261101e: test   rdi,rdi
    0x2611021: je     2611046
    0x2611023: mov    rsi,r14
    0x2611026: call   1e11de0 <GameEffects::Effects::AdjustUnitDisasterCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261102b: mov    rax,QWORD PTR [rsp+0x10]
    0x2611030: mov    QWORD PTR [rbx],rax
    0x2611033: mov    rax,QWORD PTR [rsp+0x18]
    0x2611038: mov    QWORD PTR [rbx+0x8],rax
    0x261103c: xorps  xmm0,xmm0
    0x261103f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2611044: jmp    261104c
    0x2611046: xorps  xmm0,xmm0
    0x2611049: movups XMMWORD PTR [rbx],xmm0
    0x261104c: lea    rdi,[rsp+0x10]
    0x2611051: call   1e897d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDisasterCharges>::~shared_ptr()@plt>
    0x2611056: lea    rdi,[rsp+0x8]
    0x261105b: call   1f30980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDisasterCharges>::~Allocator()@plt>
    0x2611060: mov    rax,rbx
    0x2611063: add    rsp,0x20
    0x2611067: pop    rbx
    0x2611068: pop    r14
    0x261106a: pop    r15
    0x261106c: ret
    0x261106d: mov    rbx,rax
    0x2611070: lea    rdi,[rsp+0x10]
    0x2611075: call   1e897d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDisasterCharges>::~shared_ptr()@plt>
    0x261107a: jmp    261107f
    0x261107c: mov    rbx,rax
    0x261107f: lea    rdi,[rsp+0x8]
    0x2611084: call   1f30980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDisasterCharges>::~Allocator()@plt>
    0x2611089: mov    rdi,rbx
    0x261108c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2610ff0";
}
// XP2 pending 0x26110a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDisasterCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26110a0: xor    eax,eax
    0x26110a2: cmp    QWORD PTR [rsi],0x0
    0x26110a6: sete   al
    0x26110a9: lea    eax,[rax+rax*4]
    0x26110ac: ret
    */
    throw "TODO: reconstruct 0x26110a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>
// XP2 pending 0x24b4d40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::EffectFactory() {
    /* XP2 assembly
    0x24b4d40: push   r14
    0x24b4d42: push   rbx
    0x24b4d43: push   rax
    0x24b4d44: mov    rbx,rdi
    0x24b4d47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b4d4c: mov    rax,QWORD PTR [rip+0x1652ed5]        # 3b07c28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>+0x89e40>
    0x24b4d53: add    rax,0x10
    0x24b4d57: mov    QWORD PTR [rbx],rax
    0x24b4d5a: lea    rdi,[rip+0x95cfc3]        # 2e11d24 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x274>
    0x24b4d61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b4d66: mov    DWORD PTR [rbx+0x8],eax
    0x24b4d69: add    rsp,0x8
    0x24b4d6d: pop    rbx
    0x24b4d6e: pop    r14
    0x24b4d70: ret
    0x24b4d71: mov    r14,rax
    0x24b4d74: mov    rdi,rbx
    0x24b4d77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b4d7c: mov    rdi,r14
    0x24b4d7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b4d40";
}
// XP2 pending 0x24b4e60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24b4e60: push   rbx
    0x24b4e61: mov    rbx,rdi
    0x24b4e64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b4e69: mov    rdi,rbx
    0x24b4e6c: pop    rbx
    0x24b4e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b4e60";
}
// XP2 pending 0x24b4e80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24b4e80: mov    eax,DWORD PTR [rdi+0x8]
    0x24b4e83: ret
    */
    throw "TODO: reconstruct 0x24b4e80";
}
// XP2 pending 0x24b4e90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24b4e90: lea    rax,[rip+0x95ce8d]        # 2e11d24 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x274>
    0x24b4e97: ret
    */
    throw "TODO: reconstruct 0x24b4e90";
}
// XP2 pending 0x24b4ea0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b4ea0: ret
    */
    throw "TODO: reconstruct 0x24b4ea0";
}
// XP2 pending 0x24b4eb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b4eb0: mov    al,0x1
    0x24b4eb2: ret
    */
    throw "TODO: reconstruct 0x24b4eb0";
}
// XP2 pending 0x24b4ec0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b4ec0: push   r15
    0x24b4ec2: push   r14
    0x24b4ec4: push   rbx
    0x24b4ec5: sub    rsp,0x20
    0x24b4ec9: mov    r14,rdx
    0x24b4ecc: mov    rbx,rdi
    0x24b4ecf: lea    r15,[rsp+0x8]
    0x24b4ed4: mov    rdi,r15
    0x24b4ed7: call   1e4f5f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDomainProduction>::Allocator()@plt>
    0x24b4edc: lea    rdi,[rsp+0x10]
    0x24b4ee1: mov    rsi,r15
    0x24b4ee4: call   1e142f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDomainProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDomainProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDomainProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDomainProduction> const&)@plt>
    0x24b4ee9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b4eee: test   rdi,rdi
    0x24b4ef1: je     24b4f16
    0x24b4ef3: mov    rsi,r14
    0x24b4ef6: call   1f8b630 <GameEffects::Effects::AdjustUnitDomainProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b4efb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b4f00: mov    QWORD PTR [rbx],rax
    0x24b4f03: mov    rax,QWORD PTR [rsp+0x18]
    0x24b4f08: mov    QWORD PTR [rbx+0x8],rax
    0x24b4f0c: xorps  xmm0,xmm0
    0x24b4f0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b4f14: jmp    24b4f1c
    0x24b4f16: xorps  xmm0,xmm0
    0x24b4f19: movups XMMWORD PTR [rbx],xmm0
    0x24b4f1c: lea    rdi,[rsp+0x10]
    0x24b4f21: call   1ec9220 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDomainProduction>::~shared_ptr()@plt>
    0x24b4f26: lea    rdi,[rsp+0x8]
    0x24b4f2b: call   1ee8920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDomainProduction>::~Allocator()@plt>
    0x24b4f30: mov    rax,rbx
    0x24b4f33: add    rsp,0x20
    0x24b4f37: pop    rbx
    0x24b4f38: pop    r14
    0x24b4f3a: pop    r15
    0x24b4f3c: ret
    0x24b4f3d: mov    rbx,rax
    0x24b4f40: lea    rdi,[rsp+0x10]
    0x24b4f45: call   1ec9220 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitDomainProduction>::~shared_ptr()@plt>
    0x24b4f4a: jmp    24b4f4f
    0x24b4f4c: mov    rbx,rax
    0x24b4f4f: lea    rdi,[rsp+0x8]
    0x24b4f54: call   1ee8920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitDomainProduction>::~Allocator()@plt>
    0x24b4f59: mov    rdi,rbx
    0x24b4f5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b4ec0";
}
// XP2 pending 0x24b4f70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDomainProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b4f70: xor    eax,eax
    0x24b4f72: cmp    QWORD PTR [rsi],0x0
    0x24b4f76: sete   al
    0x24b4f79: lea    eax,[rax+rax*4]
    0x24b4f7c: ret
    */
    throw "TODO: reconstruct 0x24b4f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>
// XP2 pending 0x24b52d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::EffectFactory() {
    /* XP2 assembly
    0x24b52d0: push   r14
    0x24b52d2: push   rbx
    0x24b52d3: push   rax
    0x24b52d4: mov    rbx,rdi
    0x24b52d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b52dc: mov    rax,QWORD PTR [rip+0x165e8bd]        # 3b13ba0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>+0x95cf8>
    0x24b52e3: add    rax,0x10
    0x24b52e7: mov    QWORD PTR [rbx],rax
    0x24b52ea: lea    rdi,[rip+0x95dede]        # 2e131cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x171f>
    0x24b52f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b52f6: mov    DWORD PTR [rbx+0x8],eax
    0x24b52f9: add    rsp,0x8
    0x24b52fd: pop    rbx
    0x24b52fe: pop    r14
    0x24b5300: ret
    0x24b5301: mov    r14,rax
    0x24b5304: mov    rdi,rbx
    0x24b5307: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b530c: mov    rdi,r14
    0x24b530f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b52d0";
}
// XP2 pending 0x24b53f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::~EffectFactory() {
    /* XP2 assembly
    0x24b53f0: push   rbx
    0x24b53f1: mov    rbx,rdi
    0x24b53f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b53f9: mov    rdi,rbx
    0x24b53fc: pop    rbx
    0x24b53fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b53f0";
}
// XP2 pending 0x24b5410
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::GetTypeId() const {
    /* XP2 assembly
    0x24b5410: mov    eax,DWORD PTR [rdi+0x8]
    0x24b5413: ret
    */
    throw "TODO: reconstruct 0x24b5410";
}
// XP2 pending 0x24b5420
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::GetTypeName() const {
    /* XP2 assembly
    0x24b5420: lea    rax,[rip+0x95dda8]        # 2e131cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x171f>
    0x24b5427: ret
    */
    throw "TODO: reconstruct 0x24b5420";
}
// XP2 pending 0x24b5430
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b5430: ret
    */
    throw "TODO: reconstruct 0x24b5430";
}
// XP2 pending 0x24b5440
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b5440: mov    al,0x1
    0x24b5442: ret
    */
    throw "TODO: reconstruct 0x24b5440";
}
// XP2 pending 0x24b5450
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b5450: push   r15
    0x24b5452: push   r14
    0x24b5454: push   rbx
    0x24b5455: sub    rsp,0x20
    0x24b5459: mov    r14,rdx
    0x24b545c: mov    rbx,rdi
    0x24b545f: lea    r15,[rsp+0x8]
    0x24b5464: mov    rdi,r15
    0x24b5467: call   1ebd5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttack>::Allocator()@plt>
    0x24b546c: lea    rdi,[rsp+0x10]
    0x24b5471: mov    rsi,r15
    0x24b5474: call   1eec180 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttack> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttack>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttack>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttack> const&)@plt>
    0x24b5479: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b547e: test   rdi,rdi
    0x24b5481: je     24b54a6
    0x24b5483: mov    rsi,r14
    0x24b5486: call   1ee8020 <GameEffects::Effects::AdjustUnitEnableWallAttack::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b548b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b5490: mov    QWORD PTR [rbx],rax
    0x24b5493: mov    rax,QWORD PTR [rsp+0x18]
    0x24b5498: mov    QWORD PTR [rbx+0x8],rax
    0x24b549c: xorps  xmm0,xmm0
    0x24b549f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b54a4: jmp    24b54ac
    0x24b54a6: xorps  xmm0,xmm0
    0x24b54a9: movups XMMWORD PTR [rbx],xmm0
    0x24b54ac: lea    rdi,[rsp+0x10]
    0x24b54b1: call   1f1e5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttack>::~shared_ptr()@plt>
    0x24b54b6: lea    rdi,[rsp+0x8]
    0x24b54bb: call   1f40370 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttack>::~Allocator()@plt>
    0x24b54c0: mov    rax,rbx
    0x24b54c3: add    rsp,0x20
    0x24b54c7: pop    rbx
    0x24b54c8: pop    r14
    0x24b54ca: pop    r15
    0x24b54cc: ret
    0x24b54cd: mov    rbx,rax
    0x24b54d0: lea    rdi,[rsp+0x10]
    0x24b54d5: call   1f1e5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttack>::~shared_ptr()@plt>
    0x24b54da: jmp    24b54df
    0x24b54dc: mov    rbx,rax
    0x24b54df: lea    rdi,[rsp+0x8]
    0x24b54e4: call   1f40370 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttack>::~Allocator()@plt>
    0x24b54e9: mov    rdi,rbx
    0x24b54ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b5450";
}
// XP2 pending 0x24b5500
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b5500: xor    eax,eax
    0x24b5502: cmp    QWORD PTR [rsi],0x0
    0x24b5506: sete   al
    0x24b5509: lea    eax,[rax+rax*4]
    0x24b550c: ret
    */
    throw "TODO: reconstruct 0x24b5500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>
// XP2 pending 0x26113d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::EffectFactory() {
    /* XP2 assembly
    0x26113d0: push   r14
    0x26113d2: push   rbx
    0x26113d3: push   rax
    0x26113d4: mov    rbx,rdi
    0x26113d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26113dc: mov    rax,QWORD PTR [rip+0x14fee9d]        # 3b10280 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>+0x6c6c8>
    0x26113e3: add    rax,0x10
    0x26113e7: mov    QWORD PTR [rbx],rax
    0x26113ea: lea    rdi,[rip+0x892865]        # 2ea3c56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe526>
    0x26113f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26113f6: mov    DWORD PTR [rbx+0x8],eax
    0x26113f9: add    rsp,0x8
    0x26113fd: pop    rbx
    0x26113fe: pop    r14
    0x2611400: ret
    0x2611401: mov    r14,rax
    0x2611404: mov    rdi,rbx
    0x2611407: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261140c: mov    rdi,r14
    0x261140f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26113d0";
}
// XP2 pending 0x26114f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::~EffectFactory() {
    /* XP2 assembly
    0x26114f0: push   rbx
    0x26114f1: mov    rbx,rdi
    0x26114f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26114f9: mov    rdi,rbx
    0x26114fc: pop    rbx
    0x26114fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26114f0";
}
// XP2 pending 0x2611510
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::GetTypeId() const {
    /* XP2 assembly
    0x2611510: mov    eax,DWORD PTR [rdi+0x8]
    0x2611513: ret
    */
    throw "TODO: reconstruct 0x2611510";
}
// XP2 pending 0x2611520
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::GetTypeName() const {
    /* XP2 assembly
    0x2611520: lea    rax,[rip+0x89272f]        # 2ea3c56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe526>
    0x2611527: ret
    */
    throw "TODO: reconstruct 0x2611520";
}
// XP2 pending 0x2611530
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2611530: ret
    */
    throw "TODO: reconstruct 0x2611530";
}
// XP2 pending 0x2611540
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2611540: mov    al,0x1
    0x2611542: ret
    */
    throw "TODO: reconstruct 0x2611540";
}
// XP2 pending 0x2611550
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2611550: push   r15
    0x2611552: push   r14
    0x2611554: push   rbx
    0x2611555: sub    rsp,0x20
    0x2611559: mov    r14,rdx
    0x261155c: mov    rbx,rdi
    0x261155f: lea    r15,[rsp+0x8]
    0x2611564: mov    rdi,r15
    0x2611567: call   1f467e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::Allocator()@plt>
    0x261156c: lea    rdi,[rsp+0x10]
    0x2611571: mov    rsi,r15
    0x2611574: call   1e107e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass> const&)@plt>
    0x2611579: mov    rdi,QWORD PTR [rsp+0x10]
    0x261157e: test   rdi,rdi
    0x2611581: je     26115a6
    0x2611583: mov    rsi,r14
    0x2611586: call   1eb48f0 <GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261158b: mov    rax,QWORD PTR [rsp+0x10]
    0x2611590: mov    QWORD PTR [rbx],rax
    0x2611593: mov    rax,QWORD PTR [rsp+0x18]
    0x2611598: mov    QWORD PTR [rbx+0x8],rax
    0x261159c: xorps  xmm0,xmm0
    0x261159f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26115a4: jmp    26115ac
    0x26115a6: xorps  xmm0,xmm0
    0x26115a9: movups XMMWORD PTR [rbx],xmm0
    0x26115ac: lea    rdi,[rsp+0x10]
    0x26115b1: call   1f50fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::~shared_ptr()@plt>
    0x26115b6: lea    rdi,[rsp+0x8]
    0x26115bb: call   1e8bf50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::~Allocator()@plt>
    0x26115c0: mov    rax,rbx
    0x26115c3: add    rsp,0x20
    0x26115c7: pop    rbx
    0x26115c8: pop    r14
    0x26115ca: pop    r15
    0x26115cc: ret
    0x26115cd: mov    rbx,rax
    0x26115d0: lea    rdi,[rsp+0x10]
    0x26115d5: call   1f50fe0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::~shared_ptr()@plt>
    0x26115da: jmp    26115df
    0x26115dc: mov    rbx,rax
    0x26115df: lea    rdi,[rsp+0x8]
    0x26115e4: call   1e8bf50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::~Allocator()@plt>
    0x26115e9: mov    rdi,rbx
    0x26115ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2611550";
}
// XP2 pending 0x2611600
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2611600: xor    eax,eax
    0x2611602: cmp    QWORD PTR [rsi],0x0
    0x2611606: sete   al
    0x2611609: lea    eax,[rax+rax*4]
    0x261160c: ret
    */
    throw "TODO: reconstruct 0x2611600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>
// XP2 pending 0x2611930
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::EffectFactory() {
    /* XP2 assembly
    0x2611930: push   r14
    0x2611932: push   rbx
    0x2611933: push   rax
    0x2611934: mov    rbx,rdi
    0x2611937: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261193c: mov    rax,QWORD PTR [rip+0x14f51f5]        # 3b06b38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>+0x62ec0>
    0x2611943: add    rax,0x10
    0x2611947: mov    QWORD PTR [rbx],rax
    0x261194a: lea    rdi,[rip+0x89233b]        # 2ea3c8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe55c>
    0x2611951: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2611956: mov    DWORD PTR [rbx+0x8],eax
    0x2611959: add    rsp,0x8
    0x261195d: pop    rbx
    0x261195e: pop    r14
    0x2611960: ret
    0x2611961: mov    r14,rax
    0x2611964: mov    rdi,rbx
    0x2611967: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261196c: mov    rdi,r14
    0x261196f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2611930";
}
// XP2 pending 0x2611a50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::~EffectFactory() {
    /* XP2 assembly
    0x2611a50: push   rbx
    0x2611a51: mov    rbx,rdi
    0x2611a54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2611a59: mov    rdi,rbx
    0x2611a5c: pop    rbx
    0x2611a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2611a50";
}
// XP2 pending 0x2611a70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::GetTypeId() const {
    /* XP2 assembly
    0x2611a70: mov    eax,DWORD PTR [rdi+0x8]
    0x2611a73: ret
    */
    throw "TODO: reconstruct 0x2611a70";
}
// XP2 pending 0x2611a80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::GetTypeName() const {
    /* XP2 assembly
    0x2611a80: lea    rax,[rip+0x892205]        # 2ea3c8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe55c>
    0x2611a87: ret
    */
    throw "TODO: reconstruct 0x2611a80";
}
// XP2 pending 0x2611a90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2611a90: ret
    */
    throw "TODO: reconstruct 0x2611a90";
}
// XP2 pending 0x2611aa0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2611aa0: mov    al,0x1
    0x2611aa2: ret
    */
    throw "TODO: reconstruct 0x2611aa0";
}
// XP2 pending 0x2611ab0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2611ab0: push   r15
    0x2611ab2: push   r14
    0x2611ab4: push   rbx
    0x2611ab5: sub    rsp,0x20
    0x2611ab9: mov    r14,rdx
    0x2611abc: mov    rbx,rdi
    0x2611abf: lea    r15,[rsp+0x8]
    0x2611ac4: mov    rdi,r15
    0x2611ac7: call   1f52190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::Allocator()@plt>
    0x2611acc: lea    rdi,[rsp+0x10]
    0x2611ad1: mov    rsi,r15
    0x2611ad4: call   1f58bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> const&)@plt>
    0x2611ad9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2611ade: test   rdi,rdi
    0x2611ae1: je     2611b06
    0x2611ae3: mov    rsi,r14
    0x2611ae6: call   1f70720 <GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2611aeb: mov    rax,QWORD PTR [rsp+0x10]
    0x2611af0: mov    QWORD PTR [rbx],rax
    0x2611af3: mov    rax,QWORD PTR [rsp+0x18]
    0x2611af8: mov    QWORD PTR [rbx+0x8],rax
    0x2611afc: xorps  xmm0,xmm0
    0x2611aff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2611b04: jmp    2611b0c
    0x2611b06: xorps  xmm0,xmm0
    0x2611b09: movups XMMWORD PTR [rbx],xmm0
    0x2611b0c: lea    rdi,[rsp+0x10]
    0x2611b11: call   1efe1a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::~shared_ptr()@plt>
    0x2611b16: lea    rdi,[rsp+0x8]
    0x2611b1b: call   1e19f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::~Allocator()@plt>
    0x2611b20: mov    rax,rbx
    0x2611b23: add    rsp,0x20
    0x2611b27: pop    rbx
    0x2611b28: pop    r14
    0x2611b2a: pop    r15
    0x2611b2c: ret
    0x2611b2d: mov    rbx,rax
    0x2611b30: lea    rdi,[rsp+0x10]
    0x2611b35: call   1efe1a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::~shared_ptr()@plt>
    0x2611b3a: jmp    2611b3f
    0x2611b3c: mov    rbx,rax
    0x2611b3f: lea    rdi,[rsp+0x8]
    0x2611b44: call   1e19f30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::~Allocator()@plt>
    0x2611b49: mov    rdi,rbx
    0x2611b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2611ab0";
}
// XP2 pending 0x2611b60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2611b60: xor    eax,eax
    0x2611b62: cmp    QWORD PTR [rsi],0x0
    0x2611b66: sete   al
    0x2611b69: lea    eax,[rax+rax*4]
    0x2611b6c: ret
    */
    throw "TODO: reconstruct 0x2611b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>
// XP2 pending 0x2611e90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::EffectFactory() {
    /* XP2 assembly
    0x2611e90: push   r14
    0x2611e92: push   rbx
    0x2611e93: push   rax
    0x2611e94: mov    rbx,rdi
    0x2611e97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2611e9c: mov    rax,QWORD PTR [rip+0x150e8cd]        # 3b20770 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>+0x7ca38>
    0x2611ea3: add    rax,0x10
    0x2611ea7: mov    QWORD PTR [rbx],rax
    0x2611eaa: lea    rdi,[rip+0x801344]        # 2e131f5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1745>
    0x2611eb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2611eb6: mov    DWORD PTR [rbx+0x8],eax
    0x2611eb9: add    rsp,0x8
    0x2611ebd: pop    rbx
    0x2611ebe: pop    r14
    0x2611ec0: ret
    0x2611ec1: mov    r14,rax
    0x2611ec4: mov    rdi,rbx
    0x2611ec7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2611ecc: mov    rdi,r14
    0x2611ecf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2611e90";
}
// XP2 pending 0x2611fb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::~EffectFactory() {
    /* XP2 assembly
    0x2611fb0: push   rbx
    0x2611fb1: mov    rbx,rdi
    0x2611fb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2611fb9: mov    rdi,rbx
    0x2611fbc: pop    rbx
    0x2611fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2611fb0";
}
// XP2 pending 0x2611fd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::GetTypeId() const {
    /* XP2 assembly
    0x2611fd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2611fd3: ret
    */
    throw "TODO: reconstruct 0x2611fd0";
}
// XP2 pending 0x2611fe0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::GetTypeName() const {
    /* XP2 assembly
    0x2611fe0: lea    rax,[rip+0x80120e]        # 2e131f5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1745>
    0x2611fe7: ret
    */
    throw "TODO: reconstruct 0x2611fe0";
}
// XP2 pending 0x2611ff0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2611ff0: ret
    */
    throw "TODO: reconstruct 0x2611ff0";
}
// XP2 pending 0x2612000
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2612000: mov    al,0x1
    0x2612002: ret
    */
    throw "TODO: reconstruct 0x2612000";
}
// XP2 pending 0x2612010
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2612010: push   r15
    0x2612012: push   r14
    0x2612014: push   rbx
    0x2612015: sub    rsp,0x20
    0x2612019: mov    r14,rdx
    0x261201c: mov    rbx,rdi
    0x261201f: lea    r15,[rsp+0x8]
    0x2612024: mov    rdi,r15
    0x2612027: call   1f3f6f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::Allocator()@plt>
    0x261202c: lea    rdi,[rsp+0x10]
    0x2612031: mov    rsi,r15
    0x2612034: call   1efd430 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass> const&)@plt>
    0x2612039: mov    rdi,QWORD PTR [rsp+0x10]
    0x261203e: test   rdi,rdi
    0x2612041: je     2612066
    0x2612043: mov    rsi,r14
    0x2612046: call   1f6cd40 <GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261204b: mov    rax,QWORD PTR [rsp+0x10]
    0x2612050: mov    QWORD PTR [rbx],rax
    0x2612053: mov    rax,QWORD PTR [rsp+0x18]
    0x2612058: mov    QWORD PTR [rbx+0x8],rax
    0x261205c: xorps  xmm0,xmm0
    0x261205f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2612064: jmp    261206c
    0x2612066: xorps  xmm0,xmm0
    0x2612069: movups XMMWORD PTR [rbx],xmm0
    0x261206c: lea    rdi,[rsp+0x10]
    0x2612071: call   1fb3f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::~shared_ptr()@plt>
    0x2612076: lea    rdi,[rsp+0x8]
    0x261207b: call   1eacee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::~Allocator()@plt>
    0x2612080: mov    rax,rbx
    0x2612083: add    rsp,0x20
    0x2612087: pop    rbx
    0x2612088: pop    r14
    0x261208a: pop    r15
    0x261208c: ret
    0x261208d: mov    rbx,rax
    0x2612090: lea    rdi,[rsp+0x10]
    0x2612095: call   1fb3f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::~shared_ptr()@plt>
    0x261209a: jmp    261209f
    0x261209c: mov    rbx,rax
    0x261209f: lea    rdi,[rsp+0x8]
    0x26120a4: call   1eacee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::~Allocator()@plt>
    0x26120a9: mov    rdi,rbx
    0x26120ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2612010";
}
// XP2 pending 0x26120c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26120c0: xor    eax,eax
    0x26120c2: cmp    QWORD PTR [rsi],0x0
    0x26120c6: sete   al
    0x26120c9: lea    eax,[rax+rax*4]
    0x26120cc: ret
    */
    throw "TODO: reconstruct 0x26120c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>
// XP2 pending 0x24b5830
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::EffectFactory() {
    /* XP2 assembly
    0x24b5830: push   r14
    0x24b5832: push   rbx
    0x24b5833: push   rax
    0x24b5834: mov    rbx,rdi
    0x24b5837: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b583c: mov    rax,QWORD PTR [rip+0x1666a85]        # 3b1c2c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>+0x9e360>
    0x24b5843: add    rax,0x10
    0x24b5847: mov    QWORD PTR [rbx],rax
    0x24b584a: lea    rdi,[rip+0x9e33db]        # 2e98c2c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34fc>
    0x24b5851: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b5856: mov    DWORD PTR [rbx+0x8],eax
    0x24b5859: add    rsp,0x8
    0x24b585d: pop    rbx
    0x24b585e: pop    r14
    0x24b5860: ret
    0x24b5861: mov    r14,rax
    0x24b5864: mov    rdi,rbx
    0x24b5867: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b586c: mov    rdi,r14
    0x24b586f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b5830";
}
// XP2 pending 0x24b5950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::~EffectFactory() {
    /* XP2 assembly
    0x24b5950: push   rbx
    0x24b5951: mov    rbx,rdi
    0x24b5954: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b5959: mov    rdi,rbx
    0x24b595c: pop    rbx
    0x24b595d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b5950";
}
// XP2 pending 0x24b5970
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::GetTypeId() const {
    /* XP2 assembly
    0x24b5970: mov    eax,DWORD PTR [rdi+0x8]
    0x24b5973: ret
    */
    throw "TODO: reconstruct 0x24b5970";
}
// XP2 pending 0x24b5980
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::GetTypeName() const {
    /* XP2 assembly
    0x24b5980: lea    rax,[rip+0x9e32a5]        # 2e98c2c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34fc>
    0x24b5987: ret
    */
    throw "TODO: reconstruct 0x24b5980";
}
// XP2 pending 0x24b5990
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b5990: ret
    */
    throw "TODO: reconstruct 0x24b5990";
}
// XP2 pending 0x24b59a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b59a0: mov    al,0x1
    0x24b59a2: ret
    */
    throw "TODO: reconstruct 0x24b59a0";
}
// XP2 pending 0x24b59b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b59b0: push   r15
    0x24b59b2: push   r14
    0x24b59b4: push   rbx
    0x24b59b5: sub    rsp,0x20
    0x24b59b9: mov    r14,rdx
    0x24b59bc: mov    rbx,rdi
    0x24b59bf: lea    r15,[rsp+0x8]
    0x24b59c4: mov    rdi,r15
    0x24b59c7: call   1e5b6d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::Allocator()@plt>
    0x24b59cc: lea    rdi,[rsp+0x10]
    0x24b59d1: mov    rsi,r15
    0x24b59d4: call   1faa220 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion> const&)@plt>
    0x24b59d9: cmp    QWORD PTR [rsp+0x10],0x0
    0x24b59df: je     24b5a04
    0x24b59e1: mov    rsi,r14
    0x24b59e4: call   1e18660 <GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b59e9: mov    rax,QWORD PTR [rsp+0x10]
    0x24b59ee: mov    QWORD PTR [rbx],rax
    0x24b59f1: mov    rax,QWORD PTR [rsp+0x18]
    0x24b59f6: mov    QWORD PTR [rbx+0x8],rax
    0x24b59fa: xorps  xmm0,xmm0
    0x24b59fd: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b5a02: jmp    24b5a0a
    0x24b5a04: xorps  xmm0,xmm0
    0x24b5a07: movups XMMWORD PTR [rbx],xmm0
    0x24b5a0a: lea    rdi,[rsp+0x10]
    0x24b5a0f: call   1e55cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::~shared_ptr()@plt>
    0x24b5a14: lea    rdi,[rsp+0x8]
    0x24b5a19: call   1e598a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::~Allocator()@plt>
    0x24b5a1e: mov    rax,rbx
    0x24b5a21: add    rsp,0x20
    0x24b5a25: pop    rbx
    0x24b5a26: pop    r14
    0x24b5a28: pop    r15
    0x24b5a2a: ret
    0x24b5a2b: mov    rbx,rax
    0x24b5a2e: lea    rdi,[rsp+0x10]
    0x24b5a33: call   1e55cb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::~shared_ptr()@plt>
    0x24b5a38: jmp    24b5a3d
    0x24b5a3a: mov    rbx,rax
    0x24b5a3d: lea    rdi,[rsp+0x8]
    0x24b5a42: call   1e598a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::~Allocator()@plt>
    0x24b5a47: mov    rdi,rbx
    0x24b5a4a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b59b0";
}
// XP2 pending 0x24b5a50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b5a50: xor    eax,eax
    0x24b5a52: cmp    QWORD PTR [rsi],0x0
    0x24b5a56: sete   al
    0x24b5a59: lea    eax,[rax+rax*4]
    0x24b5a5c: ret
    */
    throw "TODO: reconstruct 0x24b5a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>
// XP2 pending 0x24b5d80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::EffectFactory() {
    /* XP2 assembly
    0x24b5d80: push   r14
    0x24b5d82: push   rbx
    0x24b5d83: push   rax
    0x24b5d84: mov    rbx,rdi
    0x24b5d87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b5d8c: mov    rax,QWORD PTR [rip+0x165c1ed]        # 3b11f80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>+0x93f58>
    0x24b5d93: add    rax,0x10
    0x24b5d97: mov    QWORD PTR [rbx],rax
    0x24b5d9a: lea    rdi,[rip+0x9e2eca]        # 2e98c6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x353b>
    0x24b5da1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b5da6: mov    DWORD PTR [rbx+0x8],eax
    0x24b5da9: add    rsp,0x8
    0x24b5dad: pop    rbx
    0x24b5dae: pop    r14
    0x24b5db0: ret
    0x24b5db1: mov    r14,rax
    0x24b5db4: mov    rdi,rbx
    0x24b5db7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b5dbc: mov    rdi,r14
    0x24b5dbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b5d80";
}
// XP2 pending 0x24b5ea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::~EffectFactory() {
    /* XP2 assembly
    0x24b5ea0: push   rbx
    0x24b5ea1: mov    rbx,rdi
    0x24b5ea4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b5ea9: mov    rdi,rbx
    0x24b5eac: pop    rbx
    0x24b5ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b5ea0";
}
// XP2 pending 0x24b5ec0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::GetTypeId() const {
    /* XP2 assembly
    0x24b5ec0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b5ec3: ret
    */
    throw "TODO: reconstruct 0x24b5ec0";
}
// XP2 pending 0x24b5ed0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::GetTypeName() const {
    /* XP2 assembly
    0x24b5ed0: lea    rax,[rip+0x9e2d94]        # 2e98c6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x353b>
    0x24b5ed7: ret
    */
    throw "TODO: reconstruct 0x24b5ed0";
}
// XP2 pending 0x24b5ee0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b5ee0: ret
    */
    throw "TODO: reconstruct 0x24b5ee0";
}
// XP2 pending 0x24b5ef0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b5ef0: mov    al,0x1
    0x24b5ef2: ret
    */
    throw "TODO: reconstruct 0x24b5ef0";
}
// XP2 pending 0x24b5f00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b5f00: push   r15
    0x24b5f02: push   r14
    0x24b5f04: push   rbx
    0x24b5f05: sub    rsp,0x20
    0x24b5f09: mov    r14,rdx
    0x24b5f0c: mov    rbx,rdi
    0x24b5f0f: lea    r15,[rsp+0x8]
    0x24b5f14: mov    rdi,r15
    0x24b5f17: call   1e16b80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::Allocator()@plt>
    0x24b5f1c: lea    rdi,[rsp+0x10]
    0x24b5f21: mov    rsi,r15
    0x24b5f24: call   1ee9180 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass> const&)@plt>
    0x24b5f29: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b5f2e: test   rdi,rdi
    0x24b5f31: je     24b5f56
    0x24b5f33: mov    rsi,r14
    0x24b5f36: call   1f98e90 <GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b5f3b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b5f40: mov    QWORD PTR [rbx],rax
    0x24b5f43: mov    rax,QWORD PTR [rsp+0x18]
    0x24b5f48: mov    QWORD PTR [rbx+0x8],rax
    0x24b5f4c: xorps  xmm0,xmm0
    0x24b5f4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b5f54: jmp    24b5f5c
    0x24b5f56: xorps  xmm0,xmm0
    0x24b5f59: movups XMMWORD PTR [rbx],xmm0
    0x24b5f5c: lea    rdi,[rsp+0x10]
    0x24b5f61: call   1ea33d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::~shared_ptr()@plt>
    0x24b5f66: lea    rdi,[rsp+0x8]
    0x24b5f6b: call   1e00290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::~Allocator()@plt>
    0x24b5f70: mov    rax,rbx
    0x24b5f73: add    rsp,0x20
    0x24b5f77: pop    rbx
    0x24b5f78: pop    r14
    0x24b5f7a: pop    r15
    0x24b5f7c: ret
    0x24b5f7d: mov    rbx,rax
    0x24b5f80: lea    rdi,[rsp+0x10]
    0x24b5f85: call   1ea33d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::~shared_ptr()@plt>
    0x24b5f8a: jmp    24b5f8f
    0x24b5f8c: mov    rbx,rax
    0x24b5f8f: lea    rdi,[rsp+0x8]
    0x24b5f94: call   1e00290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::~Allocator()@plt>
    0x24b5f99: mov    rdi,rbx
    0x24b5f9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b5f00";
}
// XP2 pending 0x24b5fb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b5fb0: xor    eax,eax
    0x24b5fb2: cmp    QWORD PTR [rsi],0x0
    0x24b5fb6: sete   al
    0x24b5fb9: lea    eax,[rax+rax*4]
    0x24b5fbc: ret
    */
    throw "TODO: reconstruct 0x24b5fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>
// XP2 pending 0x26123f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::EffectFactory() {
    /* XP2 assembly
    0x26123f0: push   r14
    0x26123f2: push   rbx
    0x26123f3: push   rax
    0x26123f4: mov    rbx,rdi
    0x26123f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26123fc: mov    rax,QWORD PTR [rip+0x150a735]        # 3b1cb38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>+0x78d40>
    0x2612403: add    rax,0x10
    0x2612407: mov    QWORD PTR [rbx],rax
    0x261240a: lea    rdi,[rip+0x8918ac]        # 2ea3cbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe58d>
    0x2612411: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2612416: mov    DWORD PTR [rbx+0x8],eax
    0x2612419: add    rsp,0x8
    0x261241d: pop    rbx
    0x261241e: pop    r14
    0x2612420: ret
    0x2612421: mov    r14,rax
    0x2612424: mov    rdi,rbx
    0x2612427: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261242c: mov    rdi,r14
    0x261242f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26123f0";
}
// XP2 pending 0x2612510
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::~EffectFactory() {
    /* XP2 assembly
    0x2612510: push   rbx
    0x2612511: mov    rbx,rdi
    0x2612514: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2612519: mov    rdi,rbx
    0x261251c: pop    rbx
    0x261251d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2612510";
}
// XP2 pending 0x2612530
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::GetTypeId() const {
    /* XP2 assembly
    0x2612530: mov    eax,DWORD PTR [rdi+0x8]
    0x2612533: ret
    */
    throw "TODO: reconstruct 0x2612530";
}
// XP2 pending 0x2612540
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::GetTypeName() const {
    /* XP2 assembly
    0x2612540: lea    rax,[rip+0x891776]        # 2ea3cbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe58d>
    0x2612547: ret
    */
    throw "TODO: reconstruct 0x2612540";
}
// XP2 pending 0x2612550
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2612550: ret
    */
    throw "TODO: reconstruct 0x2612550";
}
// XP2 pending 0x2612560
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2612560: mov    al,0x1
    0x2612562: ret
    */
    throw "TODO: reconstruct 0x2612560";
}
// XP2 pending 0x2612570
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2612570: push   r15
    0x2612572: push   r14
    0x2612574: push   rbx
    0x2612575: sub    rsp,0x20
    0x2612579: mov    r14,rdx
    0x261257c: mov    rbx,rdi
    0x261257f: lea    r15,[rsp+0x8]
    0x2612584: mov    rdi,r15
    0x2612587: call   1e8c4e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::Allocator()@plt>
    0x261258c: lea    rdi,[rsp+0x10]
    0x2612591: mov    rsi,r15
    0x2612594: call   1e67910 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement> const&)@plt>
    0x2612599: mov    rdi,QWORD PTR [rsp+0x10]
    0x261259e: test   rdi,rdi
    0x26125a1: je     26125c6
    0x26125a3: mov    rsi,r14
    0x26125a6: call   1eef8c0 <GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26125ab: mov    rax,QWORD PTR [rsp+0x10]
    0x26125b0: mov    QWORD PTR [rbx],rax
    0x26125b3: mov    rax,QWORD PTR [rsp+0x18]
    0x26125b8: mov    QWORD PTR [rbx+0x8],rax
    0x26125bc: xorps  xmm0,xmm0
    0x26125bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26125c4: jmp    26125cc
    0x26125c6: xorps  xmm0,xmm0
    0x26125c9: movups XMMWORD PTR [rbx],xmm0
    0x26125cc: lea    rdi,[rsp+0x10]
    0x26125d1: call   1e0caa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::~shared_ptr()@plt>
    0x26125d6: lea    rdi,[rsp+0x8]
    0x26125db: call   1f8c4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::~Allocator()@plt>
    0x26125e0: mov    rax,rbx
    0x26125e3: add    rsp,0x20
    0x26125e7: pop    rbx
    0x26125e8: pop    r14
    0x26125ea: pop    r15
    0x26125ec: ret
    0x26125ed: mov    rbx,rax
    0x26125f0: lea    rdi,[rsp+0x10]
    0x26125f5: call   1e0caa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::~shared_ptr()@plt>
    0x26125fa: jmp    26125ff
    0x26125fc: mov    rbx,rax
    0x26125ff: lea    rdi,[rsp+0x8]
    0x2612604: call   1f8c4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::~Allocator()@plt>
    0x2612609: mov    rdi,rbx
    0x261260c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2612570";
}
// XP2 pending 0x2612620
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2612620: xor    eax,eax
    0x2612622: cmp    QWORD PTR [rsi],0x0
    0x2612626: sete   al
    0x2612629: lea    eax,[rax+rax*4]
    0x261262c: ret
    */
    throw "TODO: reconstruct 0x2612620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>
// XP2 pending 0x24b62e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::EffectFactory() {
    /* XP2 assembly
    0x24b62e0: push   r14
    0x24b62e2: push   rbx
    0x24b62e3: push   rax
    0x24b62e4: mov    rbx,rdi
    0x24b62e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b62ec: mov    rax,QWORD PTR [rip+0x1660035]        # 3b16328 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>+0x98240>
    0x24b62f3: add    rax,0x10
    0x24b62f7: mov    QWORD PTR [rbx],rax
    0x24b62fa: lea    rdi,[rip+0x9e29b9]        # 2e98cba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x358a>
    0x24b6301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b6306: mov    DWORD PTR [rbx+0x8],eax
    0x24b6309: add    rsp,0x8
    0x24b630d: pop    rbx
    0x24b630e: pop    r14
    0x24b6310: ret
    0x24b6311: mov    r14,rax
    0x24b6314: mov    rdi,rbx
    0x24b6317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b631c: mov    rdi,r14
    0x24b631f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b62e0";
}
// XP2 pending 0x24b6400
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::~EffectFactory() {
    /* XP2 assembly
    0x24b6400: push   rbx
    0x24b6401: mov    rbx,rdi
    0x24b6404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b6409: mov    rdi,rbx
    0x24b640c: pop    rbx
    0x24b640d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b6400";
}
// XP2 pending 0x24b6420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::GetTypeId() const {
    /* XP2 assembly
    0x24b6420: mov    eax,DWORD PTR [rdi+0x8]
    0x24b6423: ret
    */
    throw "TODO: reconstruct 0x24b6420";
}
// XP2 pending 0x24b6430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::GetTypeName() const {
    /* XP2 assembly
    0x24b6430: lea    rax,[rip+0x9e2883]        # 2e98cba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x358a>
    0x24b6437: ret
    */
    throw "TODO: reconstruct 0x24b6430";
}
// XP2 pending 0x24b6440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b6440: ret
    */
    throw "TODO: reconstruct 0x24b6440";
}
// XP2 pending 0x24b6450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b6450: mov    al,0x1
    0x24b6452: ret
    */
    throw "TODO: reconstruct 0x24b6450";
}
// XP2 pending 0x24b6460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b6460: push   r15
    0x24b6462: push   r14
    0x24b6464: push   rbx
    0x24b6465: sub    rsp,0x20
    0x24b6469: mov    r14,rdx
    0x24b646c: mov    rbx,rdi
    0x24b646f: lea    r15,[rsp+0x8]
    0x24b6474: mov    rdi,r15
    0x24b6477: call   1e73540 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnterForeignLands>::Allocator()@plt>
    0x24b647c: lea    rdi,[rsp+0x10]
    0x24b6481: mov    rsi,r15
    0x24b6484: call   1e0d700 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnterForeignLands> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnterForeignLands>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnterForeignLands>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnterForeignLands> const&)@plt>
    0x24b6489: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b648e: test   rdi,rdi
    0x24b6491: je     24b64b6
    0x24b6493: mov    rsi,r14
    0x24b6496: call   1e3e0d0 <GameEffects::Effects::AdjustUnitEnterForeignLands::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b649b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b64a0: mov    QWORD PTR [rbx],rax
    0x24b64a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b64a8: mov    QWORD PTR [rbx+0x8],rax
    0x24b64ac: xorps  xmm0,xmm0
    0x24b64af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b64b4: jmp    24b64bc
    0x24b64b6: xorps  xmm0,xmm0
    0x24b64b9: movups XMMWORD PTR [rbx],xmm0
    0x24b64bc: lea    rdi,[rsp+0x10]
    0x24b64c1: call   1faeda0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnterForeignLands>::~shared_ptr()@plt>
    0x24b64c6: lea    rdi,[rsp+0x8]
    0x24b64cb: call   1f87d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnterForeignLands>::~Allocator()@plt>
    0x24b64d0: mov    rax,rbx
    0x24b64d3: add    rsp,0x20
    0x24b64d7: pop    rbx
    0x24b64d8: pop    r14
    0x24b64da: pop    r15
    0x24b64dc: ret
    0x24b64dd: mov    rbx,rax
    0x24b64e0: lea    rdi,[rsp+0x10]
    0x24b64e5: call   1faeda0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEnterForeignLands>::~shared_ptr()@plt>
    0x24b64ea: jmp    24b64ef
    0x24b64ec: mov    rbx,rax
    0x24b64ef: lea    rdi,[rsp+0x8]
    0x24b64f4: call   1f87d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEnterForeignLands>::~Allocator()@plt>
    0x24b64f9: mov    rdi,rbx
    0x24b64fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b6460";
}
// XP2 pending 0x24b6510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b6510: xor    eax,eax
    0x24b6512: cmp    QWORD PTR [rsi],0x0
    0x24b6516: sete   al
    0x24b6519: lea    eax,[rax+rax*4]
    0x24b651c: ret
    */
    throw "TODO: reconstruct 0x24b6510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>
// XP2 pending 0x24b6840
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::EffectFactory() {
    /* XP2 assembly
    0x24b6840: push   r14
    0x24b6842: push   rbx
    0x24b6843: push   rax
    0x24b6844: mov    rbx,rdi
    0x24b6847: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b684c: mov    rax,QWORD PTR [rip+0x166243d]        # 3b18c90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>+0x9aae8>
    0x24b6853: add    rax,0x10
    0x24b6857: mov    QWORD PTR [rbx],rax
    0x24b685a: lea    rdi,[rip+0x9e2486]        # 2e98ce7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35b7>
    0x24b6861: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b6866: mov    DWORD PTR [rbx+0x8],eax
    0x24b6869: add    rsp,0x8
    0x24b686d: pop    rbx
    0x24b686e: pop    r14
    0x24b6870: ret
    0x24b6871: mov    r14,rax
    0x24b6874: mov    rdi,rbx
    0x24b6877: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b687c: mov    rdi,r14
    0x24b687f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b6840";
}
// XP2 pending 0x24b6960
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24b6960: push   rbx
    0x24b6961: mov    rbx,rdi
    0x24b6964: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b6969: mov    rdi,rbx
    0x24b696c: pop    rbx
    0x24b696d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b6960";
}
// XP2 pending 0x24b6980
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24b6980: mov    eax,DWORD PTR [rdi+0x8]
    0x24b6983: ret
    */
    throw "TODO: reconstruct 0x24b6980";
}
// XP2 pending 0x24b6990
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24b6990: lea    rax,[rip+0x9e2350]        # 2e98ce7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35b7>
    0x24b6997: ret
    */
    throw "TODO: reconstruct 0x24b6990";
}
// XP2 pending 0x24b69a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b69a0: ret
    */
    throw "TODO: reconstruct 0x24b69a0";
}
// XP2 pending 0x24b69b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b69b0: mov    al,0x1
    0x24b69b2: ret
    */
    throw "TODO: reconstruct 0x24b69b0";
}
// XP2 pending 0x24b69c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b69c0: push   r15
    0x24b69c2: push   r14
    0x24b69c4: push   rbx
    0x24b69c5: sub    rsp,0x20
    0x24b69c9: mov    r14,rdx
    0x24b69cc: mov    rbx,rdi
    0x24b69cf: lea    r15,[rsp+0x8]
    0x24b69d4: mov    rdi,r15
    0x24b69d7: call   1ef7cd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEraStrengthModifier>::Allocator()@plt>
    0x24b69dc: lea    rdi,[rsp+0x10]
    0x24b69e1: mov    rsi,r15
    0x24b69e4: call   1e13d10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEraStrengthModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEraStrengthModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEraStrengthModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEraStrengthModifier> const&)@plt>
    0x24b69e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b69ee: test   rdi,rdi
    0x24b69f1: je     24b6a16
    0x24b69f3: mov    rsi,r14
    0x24b69f6: call   1f17840 <GameEffects::Effects::AdjustUnitEraStrengthModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b69fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b6a00: mov    QWORD PTR [rbx],rax
    0x24b6a03: mov    rax,QWORD PTR [rsp+0x18]
    0x24b6a08: mov    QWORD PTR [rbx+0x8],rax
    0x24b6a0c: xorps  xmm0,xmm0
    0x24b6a0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b6a14: jmp    24b6a1c
    0x24b6a16: xorps  xmm0,xmm0
    0x24b6a19: movups XMMWORD PTR [rbx],xmm0
    0x24b6a1c: lea    rdi,[rsp+0x10]
    0x24b6a21: call   1e61400 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEraStrengthModifier>::~shared_ptr()@plt>
    0x24b6a26: lea    rdi,[rsp+0x8]
    0x24b6a2b: call   1f1daa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEraStrengthModifier>::~Allocator()@plt>
    0x24b6a30: mov    rax,rbx
    0x24b6a33: add    rsp,0x20
    0x24b6a37: pop    rbx
    0x24b6a38: pop    r14
    0x24b6a3a: pop    r15
    0x24b6a3c: ret
    0x24b6a3d: mov    rbx,rax
    0x24b6a40: lea    rdi,[rsp+0x10]
    0x24b6a45: call   1e61400 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEraStrengthModifier>::~shared_ptr()@plt>
    0x24b6a4a: jmp    24b6a4f
    0x24b6a4c: mov    rbx,rax
    0x24b6a4f: lea    rdi,[rsp+0x8]
    0x24b6a54: call   1f1daa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEraStrengthModifier>::~Allocator()@plt>
    0x24b6a59: mov    rdi,rbx
    0x24b6a5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b69c0";
}
// XP2 pending 0x24b6a70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEraStrengthModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b6a70: xor    eax,eax
    0x24b6a72: cmp    QWORD PTR [rsi],0x0
    0x24b6a76: sete   al
    0x24b6a79: lea    eax,[rax+rax*4]
    0x24b6a7c: ret
    */
    throw "TODO: reconstruct 0x24b6a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>
// XP2 pending 0x24b6da0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::EffectFactory() {
    /* XP2 assembly
    0x24b6da0: push   r14
    0x24b6da2: push   rbx
    0x24b6da3: push   rax
    0x24b6da4: mov    rbx,rdi
    0x24b6da7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b6dac: mov    rax,QWORD PTR [rip+0x16538e5]        # 3b0a698 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>+0x8c430>
    0x24b6db3: add    rax,0x10
    0x24b6db7: mov    QWORD PTR [rbx],rax
    0x24b6dba: lea    rdi,[rip+0x9e1f4f]        # 2e98d10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35e0>
    0x24b6dc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b6dc6: mov    DWORD PTR [rbx+0x8],eax
    0x24b6dc9: add    rsp,0x8
    0x24b6dcd: pop    rbx
    0x24b6dce: pop    r14
    0x24b6dd0: ret
    0x24b6dd1: mov    r14,rax
    0x24b6dd4: mov    rdi,rbx
    0x24b6dd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b6ddc: mov    rdi,r14
    0x24b6ddf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b6da0";
}
// XP2 pending 0x24b6ec0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::~EffectFactory() {
    /* XP2 assembly
    0x24b6ec0: push   rbx
    0x24b6ec1: mov    rbx,rdi
    0x24b6ec4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b6ec9: mov    rdi,rbx
    0x24b6ecc: pop    rbx
    0x24b6ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b6ec0";
}
// XP2 pending 0x24b6ee0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::GetTypeId() const {
    /* XP2 assembly
    0x24b6ee0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b6ee3: ret
    */
    throw "TODO: reconstruct 0x24b6ee0";
}
// XP2 pending 0x24b6ef0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::GetTypeName() const {
    /* XP2 assembly
    0x24b6ef0: lea    rax,[rip+0x9e1e19]        # 2e98d10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x35e0>
    0x24b6ef7: ret
    */
    throw "TODO: reconstruct 0x24b6ef0";
}
// XP2 pending 0x24b6f00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b6f00: ret
    */
    throw "TODO: reconstruct 0x24b6f00";
}
// XP2 pending 0x24b6f10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b6f10: mov    al,0x1
    0x24b6f12: ret
    */
    throw "TODO: reconstruct 0x24b6f10";
}
// XP2 pending 0x24b6f20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b6f20: push   r15
    0x24b6f22: push   r14
    0x24b6f24: push   rbx
    0x24b6f25: sub    rsp,0x20
    0x24b6f29: mov    r14,rdx
    0x24b6f2c: mov    rbx,rdi
    0x24b6f2f: lea    r15,[rsp+0x8]
    0x24b6f34: mov    rdi,r15
    0x24b6f37: call   1e4e450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEscortMobility>::Allocator()@plt>
    0x24b6f3c: lea    rdi,[rsp+0x10]
    0x24b6f41: mov    rsi,r15
    0x24b6f44: call   1f1e790 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEscortMobility> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEscortMobility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEscortMobility>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEscortMobility> const&)@plt>
    0x24b6f49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b6f4e: test   rdi,rdi
    0x24b6f51: je     24b6f76
    0x24b6f53: mov    rsi,r14
    0x24b6f56: call   1f1c8c0 <GameEffects::Effects::AdjustUnitEscortMobility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b6f5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b6f60: mov    QWORD PTR [rbx],rax
    0x24b6f63: mov    rax,QWORD PTR [rsp+0x18]
    0x24b6f68: mov    QWORD PTR [rbx+0x8],rax
    0x24b6f6c: xorps  xmm0,xmm0
    0x24b6f6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b6f74: jmp    24b6f7c
    0x24b6f76: xorps  xmm0,xmm0
    0x24b6f79: movups XMMWORD PTR [rbx],xmm0
    0x24b6f7c: lea    rdi,[rsp+0x10]
    0x24b6f81: call   1fae9e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEscortMobility>::~shared_ptr()@plt>
    0x24b6f86: lea    rdi,[rsp+0x8]
    0x24b6f8b: call   1ed0ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEscortMobility>::~Allocator()@plt>
    0x24b6f90: mov    rax,rbx
    0x24b6f93: add    rsp,0x20
    0x24b6f97: pop    rbx
    0x24b6f98: pop    r14
    0x24b6f9a: pop    r15
    0x24b6f9c: ret
    0x24b6f9d: mov    rbx,rax
    0x24b6fa0: lea    rdi,[rsp+0x10]
    0x24b6fa5: call   1fae9e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEscortMobility>::~shared_ptr()@plt>
    0x24b6faa: jmp    24b6faf
    0x24b6fac: mov    rbx,rax
    0x24b6faf: lea    rdi,[rsp+0x8]
    0x24b6fb4: call   1ed0ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEscortMobility>::~Allocator()@plt>
    0x24b6fb9: mov    rdi,rbx
    0x24b6fbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b6f20";
}
// XP2 pending 0x24b6fd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEscortMobility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b6fd0: xor    eax,eax
    0x24b6fd2: cmp    QWORD PTR [rsi],0x0
    0x24b6fd6: sete   al
    0x24b6fd9: lea    eax,[rax+rax*4]
    0x24b6fdc: ret
    */
    throw "TODO: reconstruct 0x24b6fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>
// XP2 pending 0x24b7300
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::EffectFactory() {
    /* XP2 assembly
    0x24b7300: push   r14
    0x24b7302: push   rbx
    0x24b7303: push   rax
    0x24b7304: mov    rbx,rdi
    0x24b7307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b730c: mov    rax,QWORD PTR [rip+0x166acad]        # 3b21fc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>+0xa3c98>
    0x24b7313: add    rax,0x10
    0x24b7317: mov    QWORD PTR [rbx],rax
    0x24b731a: lea    rdi,[rip+0x9e1a21]        # 2e98d42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3612>
    0x24b7321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b7326: mov    DWORD PTR [rbx+0x8],eax
    0x24b7329: add    rsp,0x8
    0x24b732d: pop    rbx
    0x24b732e: pop    r14
    0x24b7330: ret
    0x24b7331: mov    r14,rax
    0x24b7334: mov    rdi,rbx
    0x24b7337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b733c: mov    rdi,r14
    0x24b733f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b7300";
}
// XP2 pending 0x24b7420
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::~EffectFactory() {
    /* XP2 assembly
    0x24b7420: push   rbx
    0x24b7421: mov    rbx,rdi
    0x24b7424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b7429: mov    rdi,rbx
    0x24b742c: pop    rbx
    0x24b742d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b7420";
}
// XP2 pending 0x24b7440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::GetTypeId() const {
    /* XP2 assembly
    0x24b7440: mov    eax,DWORD PTR [rdi+0x8]
    0x24b7443: ret
    */
    throw "TODO: reconstruct 0x24b7440";
}
// XP2 pending 0x24b7450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::GetTypeName() const {
    /* XP2 assembly
    0x24b7450: lea    rax,[rip+0x9e18eb]        # 2e98d42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3612>
    0x24b7457: ret
    */
    throw "TODO: reconstruct 0x24b7450";
}
// XP2 pending 0x24b7460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b7460: ret
    */
    throw "TODO: reconstruct 0x24b7460";
}
// XP2 pending 0x24b7470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b7470: mov    al,0x1
    0x24b7472: ret
    */
    throw "TODO: reconstruct 0x24b7470";
}
// XP2 pending 0x24b7480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b7480: push   r15
    0x24b7482: push   r14
    0x24b7484: push   rbx
    0x24b7485: sub    rsp,0x20
    0x24b7489: mov    r14,rdx
    0x24b748c: mov    rbx,rdi
    0x24b748f: lea    r15,[rsp+0x8]
    0x24b7494: mov    rdi,r15
    0x24b7497: call   1f91010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEvictPercent>::Allocator()@plt>
    0x24b749c: lea    rdi,[rsp+0x10]
    0x24b74a1: mov    rsi,r15
    0x24b74a4: call   1fb7da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEvictPercent> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEvictPercent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEvictPercent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEvictPercent> const&)@plt>
    0x24b74a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b74ae: test   rdi,rdi
    0x24b74b1: je     24b74d6
    0x24b74b3: mov    rsi,r14
    0x24b74b6: call   1e97130 <GameEffects::Effects::AdjustUnitEvictPercent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b74bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b74c0: mov    QWORD PTR [rbx],rax
    0x24b74c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b74c8: mov    QWORD PTR [rbx+0x8],rax
    0x24b74cc: xorps  xmm0,xmm0
    0x24b74cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b74d4: jmp    24b74dc
    0x24b74d6: xorps  xmm0,xmm0
    0x24b74d9: movups XMMWORD PTR [rbx],xmm0
    0x24b74dc: lea    rdi,[rsp+0x10]
    0x24b74e1: call   1e82950 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEvictPercent>::~shared_ptr()@plt>
    0x24b74e6: lea    rdi,[rsp+0x8]
    0x24b74eb: call   1e4de80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEvictPercent>::~Allocator()@plt>
    0x24b74f0: mov    rax,rbx
    0x24b74f3: add    rsp,0x20
    0x24b74f7: pop    rbx
    0x24b74f8: pop    r14
    0x24b74fa: pop    r15
    0x24b74fc: ret
    0x24b74fd: mov    rbx,rax
    0x24b7500: lea    rdi,[rsp+0x10]
    0x24b7505: call   1e82950 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitEvictPercent>::~shared_ptr()@plt>
    0x24b750a: jmp    24b750f
    0x24b750c: mov    rbx,rax
    0x24b750f: lea    rdi,[rsp+0x8]
    0x24b7514: call   1e4de80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitEvictPercent>::~Allocator()@plt>
    0x24b7519: mov    rdi,rbx
    0x24b751c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b7480";
}
// XP2 pending 0x24b7530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEvictPercent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b7530: xor    eax,eax
    0x24b7532: cmp    QWORD PTR [rsi],0x0
    0x24b7536: sete   al
    0x24b7539: lea    eax,[rax+rax*4]
    0x24b753c: ret
    */
    throw "TODO: reconstruct 0x24b7530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>
// XP2 pending 0x24b7860
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::EffectFactory() {
    /* XP2 assembly
    0x24b7860: push   r14
    0x24b7862: push   rbx
    0x24b7863: push   rax
    0x24b7864: mov    rbx,rdi
    0x24b7867: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b786c: mov    rax,QWORD PTR [rip+0x1666555]        # 3b1ddc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>+0x9f9e0>
    0x24b7873: add    rax,0x10
    0x24b7877: mov    QWORD PTR [rbx],rax
    0x24b787a: lea    rdi,[rip+0x9e14e2]        # 2e98d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3633>
    0x24b7881: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b7886: mov    DWORD PTR [rbx+0x8],eax
    0x24b7889: add    rsp,0x8
    0x24b788d: pop    rbx
    0x24b788e: pop    r14
    0x24b7890: ret
    0x24b7891: mov    r14,rax
    0x24b7894: mov    rdi,rbx
    0x24b7897: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b789c: mov    rdi,r14
    0x24b789f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b7860";
}
// XP2 pending 0x24b7980
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::~EffectFactory() {
    /* XP2 assembly
    0x24b7980: push   rbx
    0x24b7981: mov    rbx,rdi
    0x24b7984: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b7989: mov    rdi,rbx
    0x24b798c: pop    rbx
    0x24b798d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b7980";
}
// XP2 pending 0x24b79a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::GetTypeId() const {
    /* XP2 assembly
    0x24b79a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b79a3: ret
    */
    throw "TODO: reconstruct 0x24b79a0";
}
// XP2 pending 0x24b79b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::GetTypeName() const {
    /* XP2 assembly
    0x24b79b0: lea    rax,[rip+0x9e13ac]        # 2e98d63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3633>
    0x24b79b7: ret
    */
    throw "TODO: reconstruct 0x24b79b0";
}
// XP2 pending 0x24b79c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b79c0: ret
    */
    throw "TODO: reconstruct 0x24b79c0";
}
// XP2 pending 0x24b79d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b79d0: mov    al,0x1
    0x24b79d2: ret
    */
    throw "TODO: reconstruct 0x24b79d0";
}
// XP2 pending 0x24b79e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b79e0: push   r15
    0x24b79e2: push   r14
    0x24b79e4: push   rbx
    0x24b79e5: sub    rsp,0x20
    0x24b79e9: mov    r14,rdx
    0x24b79ec: mov    rbx,rdi
    0x24b79ef: lea    r15,[rsp+0x8]
    0x24b79f4: mov    rdi,r15
    0x24b79f7: call   1e070e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExertZoc>::Allocator()@plt>
    0x24b79fc: lea    rdi,[rsp+0x10]
    0x24b7a01: mov    rsi,r15
    0x24b7a04: call   1eeab00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExertZoc> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExertZoc>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExertZoc>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExertZoc> const&)@plt>
    0x24b7a09: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b7a0e: test   rdi,rdi
    0x24b7a11: je     24b7a36
    0x24b7a13: mov    rsi,r14
    0x24b7a16: call   1e60780 <GameEffects::Effects::AdjustUnitExertZoc::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b7a1b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b7a20: mov    QWORD PTR [rbx],rax
    0x24b7a23: mov    rax,QWORD PTR [rsp+0x18]
    0x24b7a28: mov    QWORD PTR [rbx+0x8],rax
    0x24b7a2c: xorps  xmm0,xmm0
    0x24b7a2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b7a34: jmp    24b7a3c
    0x24b7a36: xorps  xmm0,xmm0
    0x24b7a39: movups XMMWORD PTR [rbx],xmm0
    0x24b7a3c: lea    rdi,[rsp+0x10]
    0x24b7a41: call   1f25f90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExertZoc>::~shared_ptr()@plt>
    0x24b7a46: lea    rdi,[rsp+0x8]
    0x24b7a4b: call   1f92ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExertZoc>::~Allocator()@plt>
    0x24b7a50: mov    rax,rbx
    0x24b7a53: add    rsp,0x20
    0x24b7a57: pop    rbx
    0x24b7a58: pop    r14
    0x24b7a5a: pop    r15
    0x24b7a5c: ret
    0x24b7a5d: mov    rbx,rax
    0x24b7a60: lea    rdi,[rsp+0x10]
    0x24b7a65: call   1f25f90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExertZoc>::~shared_ptr()@plt>
    0x24b7a6a: jmp    24b7a6f
    0x24b7a6c: mov    rbx,rax
    0x24b7a6f: lea    rdi,[rsp+0x8]
    0x24b7a74: call   1f92ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExertZoc>::~Allocator()@plt>
    0x24b7a79: mov    rdi,rbx
    0x24b7a7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b79e0";
}
// XP2 pending 0x24b7a90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExertZoc>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b7a90: xor    eax,eax
    0x24b7a92: cmp    QWORD PTR [rsi],0x0
    0x24b7a96: sete   al
    0x24b7a99: lea    eax,[rax+rax*4]
    0x24b7a9c: ret
    */
    throw "TODO: reconstruct 0x24b7a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>
// XP2 pending 0x24b7dc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::EffectFactory() {
    /* XP2 assembly
    0x24b7dc0: push   r14
    0x24b7dc2: push   rbx
    0x24b7dc3: push   rax
    0x24b7dc4: mov    rbx,rdi
    0x24b7dc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b7dcc: mov    rax,QWORD PTR [rip+0x1653b85]        # 3b0b958 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>+0x8d4b0>
    0x24b7dd3: add    rax,0x10
    0x24b7dd7: mov    QWORD PTR [rbx],rax
    0x24b7dda: lea    rdi,[rip+0x9e0fa5]        # 2e98d86 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3656>
    0x24b7de1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b7de6: mov    DWORD PTR [rbx+0x8],eax
    0x24b7de9: add    rsp,0x8
    0x24b7ded: pop    rbx
    0x24b7dee: pop    r14
    0x24b7df0: ret
    0x24b7df1: mov    r14,rax
    0x24b7df4: mov    rdi,rbx
    0x24b7df7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b7dfc: mov    rdi,r14
    0x24b7dff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b7dc0";
}
// XP2 pending 0x24b7ee0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::~EffectFactory() {
    /* XP2 assembly
    0x24b7ee0: push   rbx
    0x24b7ee1: mov    rbx,rdi
    0x24b7ee4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b7ee9: mov    rdi,rbx
    0x24b7eec: pop    rbx
    0x24b7eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b7ee0";
}
// XP2 pending 0x24b7f00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::GetTypeId() const {
    /* XP2 assembly
    0x24b7f00: mov    eax,DWORD PTR [rdi+0x8]
    0x24b7f03: ret
    */
    throw "TODO: reconstruct 0x24b7f00";
}
// XP2 pending 0x24b7f10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::GetTypeName() const {
    /* XP2 assembly
    0x24b7f10: lea    rax,[rip+0x9e0e6f]        # 2e98d86 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3656>
    0x24b7f17: ret
    */
    throw "TODO: reconstruct 0x24b7f10";
}
// XP2 pending 0x24b7f20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b7f20: ret
    */
    throw "TODO: reconstruct 0x24b7f20";
}
// XP2 pending 0x24b7f30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b7f30: mov    al,0x1
    0x24b7f32: ret
    */
    throw "TODO: reconstruct 0x24b7f30";
}
// XP2 pending 0x24b7f40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b7f40: push   r15
    0x24b7f42: push   r14
    0x24b7f44: push   rbx
    0x24b7f45: sub    rsp,0x20
    0x24b7f49: mov    r14,rdx
    0x24b7f4c: mov    rbx,rdi
    0x24b7f4f: lea    r15,[rsp+0x8]
    0x24b7f54: mov    rdi,r15
    0x24b7f57: call   1e91cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceLevel>::Allocator()@plt>
    0x24b7f5c: lea    rdi,[rsp+0x10]
    0x24b7f61: mov    rsi,r15
    0x24b7f64: call   1e74800 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceLevel> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceLevel>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceLevel>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceLevel> const&)@plt>
    0x24b7f69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b7f6e: test   rdi,rdi
    0x24b7f71: je     24b7f96
    0x24b7f73: mov    rsi,r14
    0x24b7f76: call   1e08680 <GameEffects::Effects::AdjustUnitExperienceLevel::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b7f7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b7f80: mov    QWORD PTR [rbx],rax
    0x24b7f83: mov    rax,QWORD PTR [rsp+0x18]
    0x24b7f88: mov    QWORD PTR [rbx+0x8],rax
    0x24b7f8c: xorps  xmm0,xmm0
    0x24b7f8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b7f94: jmp    24b7f9c
    0x24b7f96: xorps  xmm0,xmm0
    0x24b7f99: movups XMMWORD PTR [rbx],xmm0
    0x24b7f9c: lea    rdi,[rsp+0x10]
    0x24b7fa1: call   1e50c60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceLevel>::~shared_ptr()@plt>
    0x24b7fa6: lea    rdi,[rsp+0x8]
    0x24b7fab: call   1e39c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceLevel>::~Allocator()@plt>
    0x24b7fb0: mov    rax,rbx
    0x24b7fb3: add    rsp,0x20
    0x24b7fb7: pop    rbx
    0x24b7fb8: pop    r14
    0x24b7fba: pop    r15
    0x24b7fbc: ret
    0x24b7fbd: mov    rbx,rax
    0x24b7fc0: lea    rdi,[rsp+0x10]
    0x24b7fc5: call   1e50c60 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceLevel>::~shared_ptr()@plt>
    0x24b7fca: jmp    24b7fcf
    0x24b7fcc: mov    rbx,rax
    0x24b7fcf: lea    rdi,[rsp+0x8]
    0x24b7fd4: call   1e39c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceLevel>::~Allocator()@plt>
    0x24b7fd9: mov    rdi,rbx
    0x24b7fdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b7f40";
}
// XP2 pending 0x24b7ff0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceLevel>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b7ff0: xor    eax,eax
    0x24b7ff2: cmp    QWORD PTR [rsi],0x0
    0x24b7ff6: sete   al
    0x24b7ff9: lea    eax,[rax+rax*4]
    0x24b7ffc: ret
    */
    throw "TODO: reconstruct 0x24b7ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>
// XP2 pending 0x24b8320
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::EffectFactory() {
    /* XP2 assembly
    0x24b8320: push   r14
    0x24b8322: push   rbx
    0x24b8323: push   rax
    0x24b8324: mov    rbx,rdi
    0x24b8327: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b832c: mov    rax,QWORD PTR [rip+0x164f4d5]        # 3b07808 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>+0x892a0>
    0x24b8333: add    rax,0x10
    0x24b8337: mov    QWORD PTR [rbx],rax
    0x24b833a: lea    rdi,[rip+0x95adac]        # 2e130ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x163d>
    0x24b8341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b8346: mov    DWORD PTR [rbx+0x8],eax
    0x24b8349: add    rsp,0x8
    0x24b834d: pop    rbx
    0x24b834e: pop    r14
    0x24b8350: ret
    0x24b8351: mov    r14,rax
    0x24b8354: mov    rdi,rbx
    0x24b8357: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b835c: mov    rdi,r14
    0x24b835f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b8320";
}
// XP2 pending 0x24b8440
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24b8440: push   rbx
    0x24b8441: mov    rbx,rdi
    0x24b8444: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b8449: mov    rdi,rbx
    0x24b844c: pop    rbx
    0x24b844d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b8440";
}
// XP2 pending 0x24b8460
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24b8460: mov    eax,DWORD PTR [rdi+0x8]
    0x24b8463: ret
    */
    throw "TODO: reconstruct 0x24b8460";
}
// XP2 pending 0x24b8470
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24b8470: lea    rax,[rip+0x95ac76]        # 2e130ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x163d>
    0x24b8477: ret
    */
    throw "TODO: reconstruct 0x24b8470";
}
// XP2 pending 0x24b8480
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b8480: ret
    */
    throw "TODO: reconstruct 0x24b8480";
}
// XP2 pending 0x24b8490
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b8490: mov    al,0x1
    0x24b8492: ret
    */
    throw "TODO: reconstruct 0x24b8490";
}
// XP2 pending 0x24b84a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b84a0: push   r15
    0x24b84a2: push   r14
    0x24b84a4: push   rbx
    0x24b84a5: sub    rsp,0x20
    0x24b84a9: mov    r14,rdx
    0x24b84ac: mov    rbx,rdi
    0x24b84af: lea    r15,[rsp+0x8]
    0x24b84b4: mov    rdi,r15
    0x24b84b7: call   1f328f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceModifier>::Allocator()@plt>
    0x24b84bc: lea    rdi,[rsp+0x10]
    0x24b84c1: mov    rsi,r15
    0x24b84c4: call   1e1df90 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceModifier> const&)@plt>
    0x24b84c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b84ce: test   rdi,rdi
    0x24b84d1: je     24b84f6
    0x24b84d3: mov    rsi,r14
    0x24b84d6: call   1eec610 <GameEffects::Effects::AdjustUnitExperienceModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b84db: mov    rax,QWORD PTR [rsp+0x10]
    0x24b84e0: mov    QWORD PTR [rbx],rax
    0x24b84e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b84e8: mov    QWORD PTR [rbx+0x8],rax
    0x24b84ec: xorps  xmm0,xmm0
    0x24b84ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b84f4: jmp    24b84fc
    0x24b84f6: xorps  xmm0,xmm0
    0x24b84f9: movups XMMWORD PTR [rbx],xmm0
    0x24b84fc: lea    rdi,[rsp+0x10]
    0x24b8501: call   1f762f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceModifier>::~shared_ptr()@plt>
    0x24b8506: lea    rdi,[rsp+0x8]
    0x24b850b: call   1e832c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceModifier>::~Allocator()@plt>
    0x24b8510: mov    rax,rbx
    0x24b8513: add    rsp,0x20
    0x24b8517: pop    rbx
    0x24b8518: pop    r14
    0x24b851a: pop    r15
    0x24b851c: ret
    0x24b851d: mov    rbx,rax
    0x24b8520: lea    rdi,[rsp+0x10]
    0x24b8525: call   1f762f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExperienceModifier>::~shared_ptr()@plt>
    0x24b852a: jmp    24b852f
    0x24b852c: mov    rbx,rax
    0x24b852f: lea    rdi,[rsp+0x8]
    0x24b8534: call   1e832c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExperienceModifier>::~Allocator()@plt>
    0x24b8539: mov    rdi,rbx
    0x24b853c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b84a0";
}
// XP2 pending 0x24b8550
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExperienceModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b8550: xor    eax,eax
    0x24b8552: cmp    QWORD PTR [rsi],0x0
    0x24b8556: sete   al
    0x24b8559: lea    eax,[rax+rax*4]
    0x24b855c: ret
    */
    throw "TODO: reconstruct 0x24b8550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>
// XP2 pending 0x24b8880
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::EffectFactory() {
    /* XP2 assembly
    0x24b8880: push   r14
    0x24b8882: push   rbx
    0x24b8883: push   rax
    0x24b8884: mov    rbx,rdi
    0x24b8887: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b888c: mov    rax,QWORD PTR [rip+0x1664c4d]        # 3b1d4e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>+0x9eeb8>
    0x24b8893: add    rax,0x10
    0x24b8897: mov    QWORD PTR [rbx],rax
    0x24b889a: lea    rdi,[rip+0x9e0509]        # 2e98daa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x367a>
    0x24b88a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b88a6: mov    DWORD PTR [rbx+0x8],eax
    0x24b88a9: add    rsp,0x8
    0x24b88ad: pop    rbx
    0x24b88ae: pop    r14
    0x24b88b0: ret
    0x24b88b1: mov    r14,rax
    0x24b88b4: mov    rdi,rbx
    0x24b88b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b88bc: mov    rdi,r14
    0x24b88bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b8880";
}
// XP2 pending 0x24b89a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::~EffectFactory() {
    /* XP2 assembly
    0x24b89a0: push   rbx
    0x24b89a1: mov    rbx,rdi
    0x24b89a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b89a9: mov    rdi,rbx
    0x24b89ac: pop    rbx
    0x24b89ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b89a0";
}
// XP2 pending 0x24b89c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::GetTypeId() const {
    /* XP2 assembly
    0x24b89c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b89c3: ret
    */
    throw "TODO: reconstruct 0x24b89c0";
}
// XP2 pending 0x24b89d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::GetTypeName() const {
    /* XP2 assembly
    0x24b89d0: lea    rax,[rip+0x9e03d3]        # 2e98daa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x367a>
    0x24b89d7: ret
    */
    throw "TODO: reconstruct 0x24b89d0";
}
// XP2 pending 0x24b89e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b89e0: ret
    */
    throw "TODO: reconstruct 0x24b89e0";
}
// XP2 pending 0x24b89f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b89f0: mov    al,0x1
    0x24b89f2: ret
    */
    throw "TODO: reconstruct 0x24b89f0";
}
// XP2 pending 0x24b8a00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b8a00: push   r15
    0x24b8a02: push   r14
    0x24b8a04: push   rbx
    0x24b8a05: sub    rsp,0x20
    0x24b8a09: mov    r14,rdx
    0x24b8a0c: mov    rbx,rdi
    0x24b8a0f: lea    r15,[rsp+0x8]
    0x24b8a14: mov    rdi,r15
    0x24b8a17: call   1f8a7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::Allocator()@plt>
    0x24b8a1c: lea    rdi,[rsp+0x10]
    0x24b8a21: mov    rsi,r15
    0x24b8a24: call   1e67570 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExtractSeaArtifacts> const&)@plt>
    0x24b8a29: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b8a2e: test   rdi,rdi
    0x24b8a31: je     24b8a56
    0x24b8a33: mov    rsi,r14
    0x24b8a36: call   1ecf1d0 <GameEffects::Effects::AdjustUnitExtractSeaArtifacts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b8a3b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b8a40: mov    QWORD PTR [rbx],rax
    0x24b8a43: mov    rax,QWORD PTR [rsp+0x18]
    0x24b8a48: mov    QWORD PTR [rbx+0x8],rax
    0x24b8a4c: xorps  xmm0,xmm0
    0x24b8a4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b8a54: jmp    24b8a5c
    0x24b8a56: xorps  xmm0,xmm0
    0x24b8a59: movups XMMWORD PTR [rbx],xmm0
    0x24b8a5c: lea    rdi,[rsp+0x10]
    0x24b8a61: call   1efbc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::~shared_ptr()@plt>
    0x24b8a66: lea    rdi,[rsp+0x8]
    0x24b8a6b: call   1f9ef80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::~Allocator()@plt>
    0x24b8a70: mov    rax,rbx
    0x24b8a73: add    rsp,0x20
    0x24b8a77: pop    rbx
    0x24b8a78: pop    r14
    0x24b8a7a: pop    r15
    0x24b8a7c: ret
    0x24b8a7d: mov    rbx,rax
    0x24b8a80: lea    rdi,[rsp+0x10]
    0x24b8a85: call   1efbc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::~shared_ptr()@plt>
    0x24b8a8a: jmp    24b8a8f
    0x24b8a8c: mov    rbx,rax
    0x24b8a8f: lea    rdi,[rsp+0x8]
    0x24b8a94: call   1f9ef80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::~Allocator()@plt>
    0x24b8a99: mov    rdi,rbx
    0x24b8a9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b8a00";
}
// XP2 pending 0x24b8ab0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b8ab0: xor    eax,eax
    0x24b8ab2: cmp    QWORD PTR [rsi],0x0
    0x24b8ab6: sete   al
    0x24b8ab9: lea    eax,[rax+rax*4]
    0x24b8abc: ret
    */
    throw "TODO: reconstruct 0x24b8ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>
// XP2 pending 0x2594950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::EffectFactory() {
    /* XP2 assembly
    0x2594950: push   r14
    0x2594952: push   rbx
    0x2594953: push   rax
    0x2594954: mov    rbx,rdi
    0x2594957: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259495c: mov    rax,QWORD PTR [rip+0x158b9b5]        # 3b20318 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>+0x8a330>
    0x2594963: add    rax,0x10
    0x2594967: mov    QWORD PTR [rbx],rax
    0x259496a: lea    rdi,[rip+0x90a4f5]        # 2e9ee66 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9736>
    0x2594971: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2594976: mov    DWORD PTR [rbx+0x8],eax
    0x2594979: add    rsp,0x8
    0x259497d: pop    rbx
    0x259497e: pop    r14
    0x2594980: ret
    0x2594981: mov    r14,rax
    0x2594984: mov    rdi,rbx
    0x2594987: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259498c: mov    rdi,r14
    0x259498f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2594950";
}
// XP2 pending 0x2594a70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::~EffectFactory() {
    /* XP2 assembly
    0x2594a70: push   rbx
    0x2594a71: mov    rbx,rdi
    0x2594a74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2594a79: mov    rdi,rbx
    0x2594a7c: pop    rbx
    0x2594a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2594a70";
}
// XP2 pending 0x2594a90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::GetTypeId() const {
    /* XP2 assembly
    0x2594a90: mov    eax,DWORD PTR [rdi+0x8]
    0x2594a93: ret
    */
    throw "TODO: reconstruct 0x2594a90";
}
// XP2 pending 0x2594aa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::GetTypeName() const {
    /* XP2 assembly
    0x2594aa0: lea    rax,[rip+0x90a3bf]        # 2e9ee66 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9736>
    0x2594aa7: ret
    */
    throw "TODO: reconstruct 0x2594aa0";
}
// XP2 pending 0x2594ab0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2594ab0: ret
    */
    throw "TODO: reconstruct 0x2594ab0";
}
// XP2 pending 0x2594ac0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2594ac0: mov    al,0x1
    0x2594ac2: ret
    */
    throw "TODO: reconstruct 0x2594ac0";
}
// XP2 pending 0x2594ad0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2594ad0: push   r15
    0x2594ad2: push   r14
    0x2594ad4: push   rbx
    0x2594ad5: sub    rsp,0x20
    0x2594ad9: mov    r14,rdx
    0x2594adc: mov    rbx,rdi
    0x2594adf: lea    r15,[rsp+0x8]
    0x2594ae4: mov    rdi,r15
    0x2594ae7: call   1e7e050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::Allocator()@plt>
    0x2594aec: lea    rdi,[rsp+0x10]
    0x2594af1: mov    rsi,r15
    0x2594af4: call   1f1bb20 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder> const&)@plt>
    0x2594af9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2594afe: test   rdi,rdi
    0x2594b01: je     2594b26
    0x2594b03: mov    rsi,r14
    0x2594b06: call   1f36ed0 <GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2594b0b: mov    rax,QWORD PTR [rsp+0x10]
    0x2594b10: mov    QWORD PTR [rbx],rax
    0x2594b13: mov    rax,QWORD PTR [rsp+0x18]
    0x2594b18: mov    QWORD PTR [rbx+0x8],rax
    0x2594b1c: xorps  xmm0,xmm0
    0x2594b1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2594b24: jmp    2594b2c
    0x2594b26: xorps  xmm0,xmm0
    0x2594b29: movups XMMWORD PTR [rbx],xmm0
    0x2594b2c: lea    rdi,[rsp+0x10]
    0x2594b31: call   1f453a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::~shared_ptr()@plt>
    0x2594b36: lea    rdi,[rsp+0x8]
    0x2594b3b: call   1e13a20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::~Allocator()@plt>
    0x2594b40: mov    rax,rbx
    0x2594b43: add    rsp,0x20
    0x2594b47: pop    rbx
    0x2594b48: pop    r14
    0x2594b4a: pop    r15
    0x2594b4c: ret
    0x2594b4d: mov    rbx,rax
    0x2594b50: lea    rdi,[rsp+0x10]
    0x2594b55: call   1f453a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::~shared_ptr()@plt>
    0x2594b5a: jmp    2594b5f
    0x2594b5c: mov    rbx,rax
    0x2594b5f: lea    rdi,[rsp+0x8]
    0x2594b64: call   1e13a20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::~Allocator()@plt>
    0x2594b69: mov    rdi,rbx
    0x2594b6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2594ad0";
}
// XP2 pending 0x2594b80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnDistrictPlunder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2594b80: xor    eax,eax
    0x2594b82: cmp    QWORD PTR [rsi],0x0
    0x2594b86: sete   al
    0x2594b89: lea    eax,[rax+rax*4]
    0x2594b8c: ret
    */
    throw "TODO: reconstruct 0x2594b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>
// XP2 pending 0x2594eb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::EffectFactory() {
    /* XP2 assembly
    0x2594eb0: push   r14
    0x2594eb2: push   rbx
    0x2594eb3: push   rax
    0x2594eb4: mov    rbx,rdi
    0x2594eb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2594ebc: mov    rax,QWORD PTR [rip+0x157506d]        # 3b09f30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>+0x73e88>
    0x2594ec3: add    rax,0x10
    0x2594ec7: mov    QWORD PTR [rbx],rax
    0x2594eca: lea    rdi,[rip+0x909fc2]        # 2e9ee93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9763>
    0x2594ed1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2594ed6: mov    DWORD PTR [rbx+0x8],eax
    0x2594ed9: add    rsp,0x8
    0x2594edd: pop    rbx
    0x2594ede: pop    r14
    0x2594ee0: ret
    0x2594ee1: mov    r14,rax
    0x2594ee4: mov    rdi,rbx
    0x2594ee7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2594eec: mov    rdi,r14
    0x2594eef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2594eb0";
}
// XP2 pending 0x2594fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::~EffectFactory() {
    /* XP2 assembly
    0x2594fd0: push   rbx
    0x2594fd1: mov    rbx,rdi
    0x2594fd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2594fd9: mov    rdi,rbx
    0x2594fdc: pop    rbx
    0x2594fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2594fd0";
}
// XP2 pending 0x2594ff0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::GetTypeId() const {
    /* XP2 assembly
    0x2594ff0: mov    eax,DWORD PTR [rdi+0x8]
    0x2594ff3: ret
    */
    throw "TODO: reconstruct 0x2594ff0";
}
// XP2 pending 0x2595000
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::GetTypeName() const {
    /* XP2 assembly
    0x2595000: lea    rax,[rip+0x909e8c]        # 2e9ee93 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9763>
    0x2595007: ret
    */
    throw "TODO: reconstruct 0x2595000";
}
// XP2 pending 0x2595010
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2595010: ret
    */
    throw "TODO: reconstruct 0x2595010";
}
// XP2 pending 0x2595020
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2595020: mov    al,0x1
    0x2595022: ret
    */
    throw "TODO: reconstruct 0x2595020";
}
// XP2 pending 0x2595030
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2595030: push   r15
    0x2595032: push   r14
    0x2595034: push   rbx
    0x2595035: sub    rsp,0x20
    0x2595039: mov    r14,rdx
    0x259503c: mov    rbx,rdi
    0x259503f: lea    r15,[rsp+0x8]
    0x2595044: mov    rdi,r15
    0x2595047: call   1e38920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::Allocator()@plt>
    0x259504c: lea    rdi,[rsp+0x10]
    0x2595051: mov    rsi,r15
    0x2595054: call   1f57cf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder> const&)@plt>
    0x2595059: mov    rdi,QWORD PTR [rsp+0x10]
    0x259505e: test   rdi,rdi
    0x2595061: je     2595086
    0x2595063: mov    rsi,r14
    0x2595066: call   1f82560 <GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259506b: mov    rax,QWORD PTR [rsp+0x10]
    0x2595070: mov    QWORD PTR [rbx],rax
    0x2595073: mov    rax,QWORD PTR [rsp+0x18]
    0x2595078: mov    QWORD PTR [rbx+0x8],rax
    0x259507c: xorps  xmm0,xmm0
    0x259507f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2595084: jmp    259508c
    0x2595086: xorps  xmm0,xmm0
    0x2595089: movups XMMWORD PTR [rbx],xmm0
    0x259508c: lea    rdi,[rsp+0x10]
    0x2595091: call   1eeadb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::~shared_ptr()@plt>
    0x2595096: lea    rdi,[rsp+0x8]
    0x259509b: call   1f2bd20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::~Allocator()@plt>
    0x25950a0: mov    rax,rbx
    0x25950a3: add    rsp,0x20
    0x25950a7: pop    rbx
    0x25950a8: pop    r14
    0x25950aa: pop    r15
    0x25950ac: ret
    0x25950ad: mov    rbx,rax
    0x25950b0: lea    rdi,[rsp+0x10]
    0x25950b5: call   1eeadb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::~shared_ptr()@plt>
    0x25950ba: jmp    25950bf
    0x25950bc: mov    rbx,rax
    0x25950bf: lea    rdi,[rsp+0x8]
    0x25950c4: call   1f2bd20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::~Allocator()@plt>
    0x25950c9: mov    rdi,rbx
    0x25950cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2595030";
}
// XP2 pending 0x25950e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFaithOnImprovementPlunder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25950e0: xor    eax,eax
    0x25950e2: cmp    QWORD PTR [rsi],0x0
    0x25950e6: sete   al
    0x25950e9: lea    eax,[rax+rax*4]
    0x25950ec: ret
    */
    throw "TODO: reconstruct 0x25950e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>
// XP2 pending 0x2612950
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::EffectFactory() {
    /* XP2 assembly
    0x2612950: push   r14
    0x2612952: push   rbx
    0x2612953: push   rax
    0x2612954: mov    rbx,rdi
    0x2612957: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261295c: mov    rax,QWORD PTR [rip+0x150343d]        # 3b15da0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>+0x71ee8>
    0x2612963: add    rax,0x10
    0x2612967: mov    QWORD PTR [rbx],rax
    0x261296a: lea    rdi,[rip+0x89137e]        # 2ea3cef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5bf>
    0x2612971: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2612976: mov    DWORD PTR [rbx+0x8],eax
    0x2612979: add    rsp,0x8
    0x261297d: pop    rbx
    0x261297e: pop    r14
    0x2612980: ret
    0x2612981: mov    r14,rax
    0x2612984: mov    rdi,rbx
    0x2612987: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261298c: mov    rdi,r14
    0x261298f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2612950";
}
// XP2 pending 0x2612a70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::~EffectFactory() {
    /* XP2 assembly
    0x2612a70: push   rbx
    0x2612a71: mov    rbx,rdi
    0x2612a74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2612a79: mov    rdi,rbx
    0x2612a7c: pop    rbx
    0x2612a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2612a70";
}
// XP2 pending 0x2612a90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::GetTypeId() const {
    /* XP2 assembly
    0x2612a90: mov    eax,DWORD PTR [rdi+0x8]
    0x2612a93: ret
    */
    throw "TODO: reconstruct 0x2612a90";
}
// XP2 pending 0x2612aa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::GetTypeName() const {
    /* XP2 assembly
    0x2612aa0: lea    rax,[rip+0x891248]        # 2ea3cef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5bf>
    0x2612aa7: ret
    */
    throw "TODO: reconstruct 0x2612aa0";
}
// XP2 pending 0x2612ab0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2612ab0: ret
    */
    throw "TODO: reconstruct 0x2612ab0";
}
// XP2 pending 0x2612ac0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2612ac0: mov    al,0x1
    0x2612ac2: ret
    */
    throw "TODO: reconstruct 0x2612ac0";
}
// XP2 pending 0x2612ad0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2612ad0: push   r15
    0x2612ad2: push   r14
    0x2612ad4: push   rbx
    0x2612ad5: sub    rsp,0x20
    0x2612ad9: mov    r14,rdx
    0x2612adc: mov    rbx,rdi
    0x2612adf: lea    r15,[rsp+0x8]
    0x2612ae4: mov    rdi,r15
    0x2612ae7: call   1f0fc20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::Allocator()@plt>
    0x2612aec: lea    rdi,[rsp+0x10]
    0x2612af1: mov    rsi,r15
    0x2612af4: call   1e53320 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFightWhileEmbarked> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFightWhileEmbarked>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFightWhileEmbarked> const&)@plt>
    0x2612af9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2612afe: test   rdi,rdi
    0x2612b01: je     2612b26
    0x2612b03: mov    rsi,r14
    0x2612b06: call   1e67a30 <GameEffects::Effects::AdjustUnitFightWhileEmbarked::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2612b0b: mov    rax,QWORD PTR [rsp+0x10]
    0x2612b10: mov    QWORD PTR [rbx],rax
    0x2612b13: mov    rax,QWORD PTR [rsp+0x18]
    0x2612b18: mov    QWORD PTR [rbx+0x8],rax
    0x2612b1c: xorps  xmm0,xmm0
    0x2612b1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2612b24: jmp    2612b2c
    0x2612b26: xorps  xmm0,xmm0
    0x2612b29: movups XMMWORD PTR [rbx],xmm0
    0x2612b2c: lea    rdi,[rsp+0x10]
    0x2612b31: call   1f0f060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::~shared_ptr()@plt>
    0x2612b36: lea    rdi,[rsp+0x8]
    0x2612b3b: call   1ec2980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::~Allocator()@plt>
    0x2612b40: mov    rax,rbx
    0x2612b43: add    rsp,0x20
    0x2612b47: pop    rbx
    0x2612b48: pop    r14
    0x2612b4a: pop    r15
    0x2612b4c: ret
    0x2612b4d: mov    rbx,rax
    0x2612b50: lea    rdi,[rsp+0x10]
    0x2612b55: call   1f0f060 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::~shared_ptr()@plt>
    0x2612b5a: jmp    2612b5f
    0x2612b5c: mov    rbx,rax
    0x2612b5f: lea    rdi,[rsp+0x8]
    0x2612b64: call   1ec2980 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::~Allocator()@plt>
    0x2612b69: mov    rdi,rbx
    0x2612b6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2612ad0";
}
// XP2 pending 0x2612b80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFightWhileEmbarked>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2612b80: xor    eax,eax
    0x2612b82: cmp    QWORD PTR [rsi],0x0
    0x2612b86: sete   al
    0x2612b89: lea    eax,[rax+rax*4]
    0x2612b8c: ret
    */
    throw "TODO: reconstruct 0x2612b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>
// XP2 pending 0x24b8de0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::EffectFactory() {
    /* XP2 assembly
    0x24b8de0: push   r14
    0x24b8de2: push   rbx
    0x24b8de3: push   rax
    0x24b8de4: mov    rbx,rdi
    0x24b8de7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b8dec: mov    rax,QWORD PTR [rip+0x164e95d]        # 3b07750 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>+0x89068>
    0x24b8df3: add    rax,0x10
    0x24b8df7: mov    QWORD PTR [rbx],rax
    0x24b8dfa: lea    rdi,[rip+0x9dffda]        # 2e98ddb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36ab>
    0x24b8e01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b8e06: mov    DWORD PTR [rbx+0x8],eax
    0x24b8e09: add    rsp,0x8
    0x24b8e0d: pop    rbx
    0x24b8e0e: pop    r14
    0x24b8e10: ret
    0x24b8e11: mov    r14,rax
    0x24b8e14: mov    rdi,rbx
    0x24b8e17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b8e1c: mov    rdi,r14
    0x24b8e1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b8de0";
}
// XP2 pending 0x24b8f00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24b8f00: push   rbx
    0x24b8f01: mov    rbx,rdi
    0x24b8f04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b8f09: mov    rdi,rbx
    0x24b8f0c: pop    rbx
    0x24b8f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b8f00";
}
// XP2 pending 0x24b8f20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24b8f20: mov    eax,DWORD PTR [rdi+0x8]
    0x24b8f23: ret
    */
    throw "TODO: reconstruct 0x24b8f20";
}
// XP2 pending 0x24b8f30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24b8f30: lea    rax,[rip+0x9dfea4]        # 2e98ddb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36ab>
    0x24b8f37: ret
    */
    throw "TODO: reconstruct 0x24b8f30";
}
// XP2 pending 0x24b8f40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b8f40: ret
    */
    throw "TODO: reconstruct 0x24b8f40";
}
// XP2 pending 0x24b8f50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b8f50: mov    al,0x1
    0x24b8f52: ret
    */
    throw "TODO: reconstruct 0x24b8f50";
}
// XP2 pending 0x24b8f60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b8f60: push   r15
    0x24b8f62: push   r14
    0x24b8f64: push   rbx
    0x24b8f65: sub    rsp,0x20
    0x24b8f69: mov    r14,rdx
    0x24b8f6c: mov    rbx,rdi
    0x24b8f6f: lea    r15,[rsp+0x8]
    0x24b8f74: mov    rdi,r15
    0x24b8f77: call   1f3c420 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::Allocator()@plt>
    0x24b8f7c: lea    rdi,[rsp+0x10]
    0x24b8f81: mov    rsi,r15
    0x24b8f84: call   1f94c10 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFlankingBonusModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFlankingBonusModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFlankingBonusModifier> const&)@plt>
    0x24b8f89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b8f8e: test   rdi,rdi
    0x24b8f91: je     24b8fb6
    0x24b8f93: mov    rsi,r14
    0x24b8f96: call   1e0fc20 <GameEffects::Effects::AdjustUnitFlankingBonusModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b8f9b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b8fa0: mov    QWORD PTR [rbx],rax
    0x24b8fa3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b8fa8: mov    QWORD PTR [rbx+0x8],rax
    0x24b8fac: xorps  xmm0,xmm0
    0x24b8faf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b8fb4: jmp    24b8fbc
    0x24b8fb6: xorps  xmm0,xmm0
    0x24b8fb9: movups XMMWORD PTR [rbx],xmm0
    0x24b8fbc: lea    rdi,[rsp+0x10]
    0x24b8fc1: call   1e9c9e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::~shared_ptr()@plt>
    0x24b8fc6: lea    rdi,[rsp+0x8]
    0x24b8fcb: call   1eb7be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::~Allocator()@plt>
    0x24b8fd0: mov    rax,rbx
    0x24b8fd3: add    rsp,0x20
    0x24b8fd7: pop    rbx
    0x24b8fd8: pop    r14
    0x24b8fda: pop    r15
    0x24b8fdc: ret
    0x24b8fdd: mov    rbx,rax
    0x24b8fe0: lea    rdi,[rsp+0x10]
    0x24b8fe5: call   1e9c9e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::~shared_ptr()@plt>
    0x24b8fea: jmp    24b8fef
    0x24b8fec: mov    rbx,rax
    0x24b8fef: lea    rdi,[rsp+0x8]
    0x24b8ff4: call   1eb7be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::~Allocator()@plt>
    0x24b8ff9: mov    rdi,rbx
    0x24b8ffc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b8f60";
}
// XP2 pending 0x24b9010
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFlankingBonusModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b9010: xor    eax,eax
    0x24b9012: cmp    QWORD PTR [rsi],0x0
    0x24b9016: sete   al
    0x24b9019: lea    eax,[rax+rax*4]
    0x24b901c: ret
    */
    throw "TODO: reconstruct 0x24b9010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>
// XP2 pending 0x24b9340
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::EffectFactory() {
    /* XP2 assembly
    0x24b9340: push   r14
    0x24b9342: push   rbx
    0x24b9343: push   rax
    0x24b9344: mov    rbx,rdi
    0x24b9347: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b934c: mov    rax,QWORD PTR [rip+0x1652bc5]        # 3b0bf18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>+0x8d770>
    0x24b9353: add    rax,0x10
    0x24b9357: mov    QWORD PTR [rbx],rax
    0x24b935a: lea    rdi,[rip+0x9dfaa5]        # 2e98e06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36d6>
    0x24b9361: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b9366: mov    DWORD PTR [rbx+0x8],eax
    0x24b9369: add    rsp,0x8
    0x24b936d: pop    rbx
    0x24b936e: pop    r14
    0x24b9370: ret
    0x24b9371: mov    r14,rax
    0x24b9374: mov    rdi,rbx
    0x24b9377: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b937c: mov    rdi,r14
    0x24b937f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b9340";
}
// XP2 pending 0x24b9460
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::~EffectFactory() {
    /* XP2 assembly
    0x24b9460: push   rbx
    0x24b9461: mov    rbx,rdi
    0x24b9464: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b9469: mov    rdi,rbx
    0x24b946c: pop    rbx
    0x24b946d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b9460";
}
// XP2 pending 0x24b9480
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::GetTypeId() const {
    /* XP2 assembly
    0x24b9480: mov    eax,DWORD PTR [rdi+0x8]
    0x24b9483: ret
    */
    throw "TODO: reconstruct 0x24b9480";
}
// XP2 pending 0x24b9490
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::GetTypeName() const {
    /* XP2 assembly
    0x24b9490: lea    rax,[rip+0x9df96f]        # 2e98e06 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x36d6>
    0x24b9497: ret
    */
    throw "TODO: reconstruct 0x24b9490";
}
// XP2 pending 0x24b94a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b94a0: ret
    */
    throw "TODO: reconstruct 0x24b94a0";
}
// XP2 pending 0x24b94b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b94b0: mov    al,0x1
    0x24b94b2: ret
    */
    throw "TODO: reconstruct 0x24b94b0";
}
// XP2 pending 0x24b94c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b94c0: push   r15
    0x24b94c2: push   r14
    0x24b94c4: push   rbx
    0x24b94c5: sub    rsp,0x20
    0x24b94c9: mov    r14,rdx
    0x24b94cc: mov    rbx,rdi
    0x24b94cf: lea    r15,[rsp+0x8]
    0x24b94d4: mov    rdi,r15
    0x24b94d7: call   1e81660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForceRetreat>::Allocator()@plt>
    0x24b94dc: lea    rdi,[rsp+0x10]
    0x24b94e1: mov    rsi,r15
    0x24b94e4: call   1f72360 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForceRetreat> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForceRetreat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForceRetreat>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForceRetreat> const&)@plt>
    0x24b94e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b94ee: test   rdi,rdi
    0x24b94f1: je     24b9516
    0x24b94f3: mov    rsi,r14
    0x24b94f6: call   1e2b5e0 <GameEffects::Effects::AdjustUnitForceRetreat::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b94fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b9500: mov    QWORD PTR [rbx],rax
    0x24b9503: mov    rax,QWORD PTR [rsp+0x18]
    0x24b9508: mov    QWORD PTR [rbx+0x8],rax
    0x24b950c: xorps  xmm0,xmm0
    0x24b950f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b9514: jmp    24b951c
    0x24b9516: xorps  xmm0,xmm0
    0x24b9519: movups XMMWORD PTR [rbx],xmm0
    0x24b951c: lea    rdi,[rsp+0x10]
    0x24b9521: call   1f99da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForceRetreat>::~shared_ptr()@plt>
    0x24b9526: lea    rdi,[rsp+0x8]
    0x24b952b: call   1f41e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForceRetreat>::~Allocator()@plt>
    0x24b9530: mov    rax,rbx
    0x24b9533: add    rsp,0x20
    0x24b9537: pop    rbx
    0x24b9538: pop    r14
    0x24b953a: pop    r15
    0x24b953c: ret
    0x24b953d: mov    rbx,rax
    0x24b9540: lea    rdi,[rsp+0x10]
    0x24b9545: call   1f99da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForceRetreat>::~shared_ptr()@plt>
    0x24b954a: jmp    24b954f
    0x24b954c: mov    rbx,rax
    0x24b954f: lea    rdi,[rsp+0x8]
    0x24b9554: call   1f41e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForceRetreat>::~Allocator()@plt>
    0x24b9559: mov    rdi,rbx
    0x24b955c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b94c0";
}
// XP2 pending 0x24b9570
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForceRetreat>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b9570: xor    eax,eax
    0x24b9572: cmp    QWORD PTR [rsi],0x0
    0x24b9576: sete   al
    0x24b9579: lea    eax,[rax+rax*4]
    0x24b957c: ret
    */
    throw "TODO: reconstruct 0x24b9570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>
// XP2 pending 0x24b98a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::EffectFactory() {
    /* XP2 assembly
    0x24b98a0: push   r14
    0x24b98a2: push   rbx
    0x24b98a3: push   rax
    0x24b98a4: mov    rbx,rdi
    0x24b98a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b98ac: mov    rax,QWORD PTR [rip+0x164fc45]        # 3b094f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>+0x8ac90>
    0x24b98b3: add    rax,0x10
    0x24b98b7: mov    QWORD PTR [rbx],rax
    0x24b98ba: lea    rdi,[rip+0x9df573]        # 2e98e34 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3704>
    0x24b98c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b98c6: mov    DWORD PTR [rbx+0x8],eax
    0x24b98c9: add    rsp,0x8
    0x24b98cd: pop    rbx
    0x24b98ce: pop    r14
    0x24b98d0: ret
    0x24b98d1: mov    r14,rax
    0x24b98d4: mov    rdi,rbx
    0x24b98d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b98dc: mov    rdi,r14
    0x24b98df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b98a0";
}
// XP2 pending 0x24b99c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::~EffectFactory() {
    /* XP2 assembly
    0x24b99c0: push   rbx
    0x24b99c1: mov    rbx,rdi
    0x24b99c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b99c9: mov    rdi,rbx
    0x24b99cc: pop    rbx
    0x24b99cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b99c0";
}
// XP2 pending 0x24b99e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::GetTypeId() const {
    /* XP2 assembly
    0x24b99e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24b99e3: ret
    */
    throw "TODO: reconstruct 0x24b99e0";
}
// XP2 pending 0x24b99f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::GetTypeName() const {
    /* XP2 assembly
    0x24b99f0: lea    rax,[rip+0x9df43d]        # 2e98e34 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3704>
    0x24b99f7: ret
    */
    throw "TODO: reconstruct 0x24b99f0";
}
// XP2 pending 0x24b9a00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b9a00: ret
    */
    throw "TODO: reconstruct 0x24b9a00";
}
// XP2 pending 0x24b9a10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b9a10: mov    al,0x1
    0x24b9a12: ret
    */
    throw "TODO: reconstruct 0x24b9a10";
}
// XP2 pending 0x24b9a20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b9a20: push   r15
    0x24b9a22: push   r14
    0x24b9a24: push   rbx
    0x24b9a25: sub    rsp,0x20
    0x24b9a29: mov    r14,rdx
    0x24b9a2c: mov    rbx,rdi
    0x24b9a2f: lea    r15,[rsp+0x8]
    0x24b9a34: mov    rdi,r15
    0x24b9a37: call   1e23da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForeignSpread>::Allocator()@plt>
    0x24b9a3c: lea    rdi,[rsp+0x10]
    0x24b9a41: mov    rsi,r15
    0x24b9a44: call   1f02a70 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForeignSpread> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForeignSpread>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForeignSpread>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForeignSpread> const&)@plt>
    0x24b9a49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b9a4e: test   rdi,rdi
    0x24b9a51: je     24b9a76
    0x24b9a53: mov    rsi,r14
    0x24b9a56: call   1f78350 <GameEffects::Effects::AdjustUnitForeignSpread::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b9a5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24b9a60: mov    QWORD PTR [rbx],rax
    0x24b9a63: mov    rax,QWORD PTR [rsp+0x18]
    0x24b9a68: mov    QWORD PTR [rbx+0x8],rax
    0x24b9a6c: xorps  xmm0,xmm0
    0x24b9a6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b9a74: jmp    24b9a7c
    0x24b9a76: xorps  xmm0,xmm0
    0x24b9a79: movups XMMWORD PTR [rbx],xmm0
    0x24b9a7c: lea    rdi,[rsp+0x10]
    0x24b9a81: call   1e85780 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForeignSpread>::~shared_ptr()@plt>
    0x24b9a86: lea    rdi,[rsp+0x8]
    0x24b9a8b: call   1e1a4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForeignSpread>::~Allocator()@plt>
    0x24b9a90: mov    rax,rbx
    0x24b9a93: add    rsp,0x20
    0x24b9a97: pop    rbx
    0x24b9a98: pop    r14
    0x24b9a9a: pop    r15
    0x24b9a9c: ret
    0x24b9a9d: mov    rbx,rax
    0x24b9aa0: lea    rdi,[rsp+0x10]
    0x24b9aa5: call   1e85780 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitForeignSpread>::~shared_ptr()@plt>
    0x24b9aaa: jmp    24b9aaf
    0x24b9aac: mov    rbx,rax
    0x24b9aaf: lea    rdi,[rsp+0x8]
    0x24b9ab4: call   1e1a4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitForeignSpread>::~Allocator()@plt>
    0x24b9ab9: mov    rdi,rbx
    0x24b9abc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b9a20";
}
// XP2 pending 0x24b9ad0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitForeignSpread>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24b9ad0: xor    eax,eax
    0x24b9ad2: cmp    QWORD PTR [rsi],0x0
    0x24b9ad6: sete   al
    0x24b9ad9: lea    eax,[rax+rax*4]
    0x24b9adc: ret
    */
    throw "TODO: reconstruct 0x24b9ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>
// XP2 pending 0x24b9e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::EffectFactory() {
    /* XP2 assembly
    0x24b9e00: push   r14
    0x24b9e02: push   rbx
    0x24b9e03: push   rax
    0x24b9e04: mov    rbx,rdi
    0x24b9e07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24b9e0c: mov    rax,QWORD PTR [rip+0x16647c5]        # 3b1e5d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>+0x9fcb0>
    0x24b9e13: add    rax,0x10
    0x24b9e17: mov    QWORD PTR [rbx],rax
    0x24b9e1a: lea    rdi,[rip+0x9df03e]        # 2e98e5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x372f>
    0x24b9e21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24b9e26: mov    DWORD PTR [rbx+0x8],eax
    0x24b9e29: add    rsp,0x8
    0x24b9e2d: pop    rbx
    0x24b9e2e: pop    r14
    0x24b9e30: ret
    0x24b9e31: mov    r14,rax
    0x24b9e34: mov    rdi,rbx
    0x24b9e37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b9e3c: mov    rdi,r14
    0x24b9e3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b9e00";
}
// XP2 pending 0x24b9f20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::~EffectFactory() {
    /* XP2 assembly
    0x24b9f20: push   rbx
    0x24b9f21: mov    rbx,rdi
    0x24b9f24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24b9f29: mov    rdi,rbx
    0x24b9f2c: pop    rbx
    0x24b9f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24b9f20";
}
// XP2 pending 0x24b9f40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::GetTypeId() const {
    /* XP2 assembly
    0x24b9f40: mov    eax,DWORD PTR [rdi+0x8]
    0x24b9f43: ret
    */
    throw "TODO: reconstruct 0x24b9f40";
}
// XP2 pending 0x24b9f50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::GetTypeName() const {
    /* XP2 assembly
    0x24b9f50: lea    rax,[rip+0x9def08]        # 2e98e5f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x372f>
    0x24b9f57: ret
    */
    throw "TODO: reconstruct 0x24b9f50";
}
// XP2 pending 0x24b9f60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24b9f60: ret
    */
    throw "TODO: reconstruct 0x24b9f60";
}
// XP2 pending 0x24b9f70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24b9f70: mov    al,0x1
    0x24b9f72: ret
    */
    throw "TODO: reconstruct 0x24b9f70";
}
// XP2 pending 0x24b9f80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24b9f80: push   r15
    0x24b9f82: push   r14
    0x24b9f84: push   rbx
    0x24b9f85: sub    rsp,0x20
    0x24b9f89: mov    r14,rdx
    0x24b9f8c: mov    rbx,rdi
    0x24b9f8f: lea    r15,[rsp+0x8]
    0x24b9f94: mov    rdi,r15
    0x24b9f97: call   1e00a60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::Allocator()@plt>
    0x24b9f9c: lea    rdi,[rsp+0x10]
    0x24b9fa1: mov    rsi,r15
    0x24b9fa4: call   1e3dba0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat> const&)@plt>
    0x24b9fa9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24b9fae: test   rdi,rdi
    0x24b9fb1: je     24b9fd6
    0x24b9fb3: mov    rsi,r14
    0x24b9fb6: call   1e0a8f0 <GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24b9fbb: mov    rax,QWORD PTR [rsp+0x10]
    0x24b9fc0: mov    QWORD PTR [rbx],rax
    0x24b9fc3: mov    rax,QWORD PTR [rsp+0x18]
    0x24b9fc8: mov    QWORD PTR [rbx+0x8],rax
    0x24b9fcc: xorps  xmm0,xmm0
    0x24b9fcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24b9fd4: jmp    24b9fdc
    0x24b9fd6: xorps  xmm0,xmm0
    0x24b9fd9: movups XMMWORD PTR [rbx],xmm0
    0x24b9fdc: lea    rdi,[rsp+0x10]
    0x24b9fe1: call   1e07130 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::~shared_ptr()@plt>
    0x24b9fe6: lea    rdi,[rsp+0x8]
    0x24b9feb: call   1eae1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::~Allocator()@plt>
    0x24b9ff0: mov    rax,rbx
    0x24b9ff3: add    rsp,0x20
    0x24b9ff7: pop    rbx
    0x24b9ff8: pop    r14
    0x24b9ffa: pop    r15
    0x24b9ffc: ret
    0x24b9ffd: mov    rbx,rax
    0x24ba000: lea    rdi,[rsp+0x10]
    0x24ba005: call   1e07130 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::~shared_ptr()@plt>
    0x24ba00a: jmp    24ba00f
    0x24ba00c: mov    rbx,rax
    0x24ba00f: lea    rdi,[rsp+0x8]
    0x24ba014: call   1eae1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::~Allocator()@plt>
    0x24ba019: mov    rdi,rbx
    0x24ba01c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24b9f80";
}
// XP2 pending 0x24ba030
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ba030: xor    eax,eax
    0x24ba032: cmp    QWORD PTR [rsi],0x0
    0x24ba036: sete   al
    0x24ba039: lea    eax,[rax+rax*4]
    0x24ba03c: ret
    */
    throw "TODO: reconstruct 0x24ba030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>
// XP2 pending 0x24ba360
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::EffectFactory() {
    /* XP2 assembly
    0x24ba360: push   r14
    0x24ba362: push   rbx
    0x24ba363: push   rax
    0x24ba364: mov    rbx,rdi
    0x24ba367: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ba36c: mov    rax,QWORD PTR [rip+0x1652985]        # 3b0ccf8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>+0x8e310>
    0x24ba373: add    rax,0x10
    0x24ba377: mov    QWORD PTR [rbx],rax
    0x24ba37a: lea    rdi,[rip+0x958eb5]        # 2e13236 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1786>
    0x24ba381: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ba386: mov    DWORD PTR [rbx+0x8],eax
    0x24ba389: add    rsp,0x8
    0x24ba38d: pop    rbx
    0x24ba38e: pop    r14
    0x24ba390: ret
    0x24ba391: mov    r14,rax
    0x24ba394: mov    rdi,rbx
    0x24ba397: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ba39c: mov    rdi,r14
    0x24ba39f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ba360";
}
// XP2 pending 0x24ba480
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::~EffectFactory() {
    /* XP2 assembly
    0x24ba480: push   rbx
    0x24ba481: mov    rbx,rdi
    0x24ba484: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ba489: mov    rdi,rbx
    0x24ba48c: pop    rbx
    0x24ba48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ba480";
}
// XP2 pending 0x24ba4a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::GetTypeId() const {
    /* XP2 assembly
    0x24ba4a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ba4a3: ret
    */
    throw "TODO: reconstruct 0x24ba4a0";
}
// XP2 pending 0x24ba4b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::GetTypeName() const {
    /* XP2 assembly
    0x24ba4b0: lea    rax,[rip+0x958d7f]        # 2e13236 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1786>
    0x24ba4b7: ret
    */
    throw "TODO: reconstruct 0x24ba4b0";
}
// XP2 pending 0x24ba4c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ba4c0: ret
    */
    throw "TODO: reconstruct 0x24ba4c0";
}
// XP2 pending 0x24ba4d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ba4d0: mov    al,0x1
    0x24ba4d2: ret
    */
    throw "TODO: reconstruct 0x24ba4d0";
}
// XP2 pending 0x24ba4e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ba4e0: push   r15
    0x24ba4e2: push   r14
    0x24ba4e4: push   rbx
    0x24ba4e5: sub    rsp,0x20
    0x24ba4e9: mov    r14,rdx
    0x24ba4ec: mov    rbx,rdi
    0x24ba4ef: lea    r15,[rsp+0x8]
    0x24ba4f4: mov    rdi,r15
    0x24ba4f7: call   1f5d4d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::Allocator()@plt>
    0x24ba4fc: lea    rdi,[rsp+0x10]
    0x24ba501: mov    rsi,r15
    0x24ba504: call   1e63e80 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement> const&)@plt>
    0x24ba509: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ba50e: test   rdi,rdi
    0x24ba511: je     24ba536
    0x24ba513: mov    rsi,r14
    0x24ba516: call   1ec51b0 <GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ba51b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ba520: mov    QWORD PTR [rbx],rax
    0x24ba523: mov    rax,QWORD PTR [rsp+0x18]
    0x24ba528: mov    QWORD PTR [rbx+0x8],rax
    0x24ba52c: xorps  xmm0,xmm0
    0x24ba52f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ba534: jmp    24ba53c
    0x24ba536: xorps  xmm0,xmm0
    0x24ba539: movups XMMWORD PTR [rbx],xmm0
    0x24ba53c: lea    rdi,[rsp+0x10]
    0x24ba541: call   1ecf4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::~shared_ptr()@plt>
    0x24ba546: lea    rdi,[rsp+0x8]
    0x24ba54b: call   1e4fdc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::~Allocator()@plt>
    0x24ba550: mov    rax,rbx
    0x24ba553: add    rsp,0x20
    0x24ba557: pop    rbx
    0x24ba558: pop    r14
    0x24ba55a: pop    r15
    0x24ba55c: ret
    0x24ba55d: mov    rbx,rax
    0x24ba560: lea    rdi,[rsp+0x10]
    0x24ba565: call   1ecf4d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::~shared_ptr()@plt>
    0x24ba56a: jmp    24ba56f
    0x24ba56c: mov    rbx,rax
    0x24ba56f: lea    rdi,[rsp+0x8]
    0x24ba574: call   1e4fdc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::~Allocator()@plt>
    0x24ba579: mov    rdi,rbx
    0x24ba57c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ba4e0";
}
// XP2 pending 0x24ba590
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ba590: xor    eax,eax
    0x24ba592: cmp    QWORD PTR [rsi],0x0
    0x24ba596: sete   al
    0x24ba599: lea    eax,[rax+rax*4]
    0x24ba59c: ret
    */
    throw "TODO: reconstruct 0x24ba590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>
// XP2 pending 0x24ba8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::EffectFactory() {
    /* XP2 assembly
    0x24ba8c0: push   r14
    0x24ba8c2: push   rbx
    0x24ba8c3: push   rax
    0x24ba8c4: mov    rbx,rdi
    0x24ba8c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ba8cc: mov    rax,QWORD PTR [rip+0x1660f8d]        # 3b1b860 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>+0x9cdb8>
    0x24ba8d3: add    rax,0x10
    0x24ba8d7: mov    QWORD PTR [rbx],rax
    0x24ba8da: lea    rdi,[rip+0x95898a]        # 2e1326b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17bb>
    0x24ba8e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ba8e6: mov    DWORD PTR [rbx+0x8],eax
    0x24ba8e9: add    rsp,0x8
    0x24ba8ed: pop    rbx
    0x24ba8ee: pop    r14
    0x24ba8f0: ret
    0x24ba8f1: mov    r14,rax
    0x24ba8f4: mov    rdi,rbx
    0x24ba8f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ba8fc: mov    rdi,r14
    0x24ba8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ba8c0";
}
// XP2 pending 0x24ba9e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::~EffectFactory() {
    /* XP2 assembly
    0x24ba9e0: push   rbx
    0x24ba9e1: mov    rbx,rdi
    0x24ba9e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ba9e9: mov    rdi,rbx
    0x24ba9ec: pop    rbx
    0x24ba9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ba9e0";
}
// XP2 pending 0x24baa00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::GetTypeId() const {
    /* XP2 assembly
    0x24baa00: mov    eax,DWORD PTR [rdi+0x8]
    0x24baa03: ret
    */
    throw "TODO: reconstruct 0x24baa00";
}
// XP2 pending 0x24baa10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::GetTypeName() const {
    /* XP2 assembly
    0x24baa10: lea    rax,[rip+0x958854]        # 2e1326b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17bb>
    0x24baa17: ret
    */
    throw "TODO: reconstruct 0x24baa10";
}
// XP2 pending 0x24baa20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24baa20: ret
    */
    throw "TODO: reconstruct 0x24baa20";
}
// XP2 pending 0x24baa30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24baa30: mov    al,0x1
    0x24baa32: ret
    */
    throw "TODO: reconstruct 0x24baa30";
}
// XP2 pending 0x24baa40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24baa40: push   r15
    0x24baa42: push   r14
    0x24baa44: push   rbx
    0x24baa45: sub    rsp,0x20
    0x24baa49: mov    r14,rdx
    0x24baa4c: mov    rbx,rdi
    0x24baa4f: lea    r15,[rsp+0x8]
    0x24baa54: mov    rdi,r15
    0x24baa57: call   1f92850 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGrantExperience>::Allocator()@plt>
    0x24baa5c: lea    rdi,[rsp+0x10]
    0x24baa61: mov    rsi,r15
    0x24baa64: call   1f41950 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGrantExperience> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGrantExperience>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGrantExperience>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGrantExperience> const&)@plt>
    0x24baa69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24baa6e: test   rdi,rdi
    0x24baa71: je     24baa96
    0x24baa73: mov    rsi,r14
    0x24baa76: call   1ee9640 <GameEffects::Effects::AdjustUnitGrantExperience::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24baa7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24baa80: mov    QWORD PTR [rbx],rax
    0x24baa83: mov    rax,QWORD PTR [rsp+0x18]
    0x24baa88: mov    QWORD PTR [rbx+0x8],rax
    0x24baa8c: xorps  xmm0,xmm0
    0x24baa8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24baa94: jmp    24baa9c
    0x24baa96: xorps  xmm0,xmm0
    0x24baa99: movups XMMWORD PTR [rbx],xmm0
    0x24baa9c: lea    rdi,[rsp+0x10]
    0x24baaa1: call   1f299d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGrantExperience>::~shared_ptr()@plt>
    0x24baaa6: lea    rdi,[rsp+0x8]
    0x24baaab: call   1fa8ab0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGrantExperience>::~Allocator()@plt>
    0x24baab0: mov    rax,rbx
    0x24baab3: add    rsp,0x20
    0x24baab7: pop    rbx
    0x24baab8: pop    r14
    0x24baaba: pop    r15
    0x24baabc: ret
    0x24baabd: mov    rbx,rax
    0x24baac0: lea    rdi,[rsp+0x10]
    0x24baac5: call   1f299d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGrantExperience>::~shared_ptr()@plt>
    0x24baaca: jmp    24baacf
    0x24baacc: mov    rbx,rax
    0x24baacf: lea    rdi,[rsp+0x8]
    0x24baad4: call   1fa8ab0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGrantExperience>::~Allocator()@plt>
    0x24baad9: mov    rdi,rbx
    0x24baadc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24baa40";
}
// XP2 pending 0x24baaf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGrantExperience>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24baaf0: xor    eax,eax
    0x24baaf2: cmp    QWORD PTR [rsi],0x0
    0x24baaf6: sete   al
    0x24baaf9: lea    eax,[rax+rax*4]
    0x24baafc: ret
    */
    throw "TODO: reconstruct 0x24baaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>
// XP2 pending 0x24bae20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::EffectFactory() {
    /* XP2 assembly
    0x24bae20: push   r14
    0x24bae22: push   rbx
    0x24bae23: push   rax
    0x24bae24: mov    rbx,rdi
    0x24bae27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bae2c: mov    rax,QWORD PTR [rip+0x164dd1d]        # 3b08b50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>+0x89fe8>
    0x24bae33: add    rax,0x10
    0x24bae37: mov    QWORD PTR [rbx],rax
    0x24bae3a: lea    rdi,[rip+0x9de04b]        # 2e98e8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x375c>
    0x24bae41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bae46: mov    DWORD PTR [rbx+0x8],eax
    0x24bae49: add    rsp,0x8
    0x24bae4d: pop    rbx
    0x24bae4e: pop    r14
    0x24bae50: ret
    0x24bae51: mov    r14,rax
    0x24bae54: mov    rdi,rbx
    0x24bae57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bae5c: mov    rdi,r14
    0x24bae5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bae20";
}
// XP2 pending 0x24baf40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::~EffectFactory() {
    /* XP2 assembly
    0x24baf40: push   rbx
    0x24baf41: mov    rbx,rdi
    0x24baf44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24baf49: mov    rdi,rbx
    0x24baf4c: pop    rbx
    0x24baf4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24baf40";
}
// XP2 pending 0x24baf60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::GetTypeId() const {
    /* XP2 assembly
    0x24baf60: mov    eax,DWORD PTR [rdi+0x8]
    0x24baf63: ret
    */
    throw "TODO: reconstruct 0x24baf60";
}
// XP2 pending 0x24baf70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::GetTypeName() const {
    /* XP2 assembly
    0x24baf70: lea    rax,[rip+0x9ddf15]        # 2e98e8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x375c>
    0x24baf77: ret
    */
    throw "TODO: reconstruct 0x24baf70";
}
// XP2 pending 0x24baf80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24baf80: mov    rdi,rsi
    0x24baf83: jmp    1f03cc0 <GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24baf80";
}
// XP2 pending 0x24baf90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24baf90: mov    al,0x1
    0x24baf92: ret
    */
    throw "TODO: reconstruct 0x24baf90";
}
// XP2 pending 0x24bafa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bafa0: push   r15
    0x24bafa2: push   r14
    0x24bafa4: push   rbx
    0x24bafa5: sub    rsp,0x20
    0x24bafa9: mov    r14,rdx
    0x24bafac: mov    r15,rdi
    0x24bafaf: lea    rbx,[rsp+0x8]
    0x24bafb4: mov    rdi,rbx
    0x24bafb7: call   1e58620 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::Allocator()@plt>
    0x24bafbc: lea    rdi,[rsp+0x10]
    0x24bafc1: mov    rsi,rbx
    0x24bafc4: call   1f0c250 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill> const&)@plt>
    0x24bafc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bafce: test   rdi,rdi
    0x24bafd1: je     24baffa
    0x24bafd3: mov    rsi,r14
    0x24bafd6: call   1e6d320 <GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bafdb: test   al,al
    0x24bafdd: je     24baffa
    0x24bafdf: mov    rax,QWORD PTR [rsp+0x10]
    0x24bafe4: mov    QWORD PTR [r15],rax
    0x24bafe7: mov    rax,QWORD PTR [rsp+0x18]
    0x24bafec: mov    QWORD PTR [r15+0x8],rax
    0x24baff0: xorps  xmm0,xmm0
    0x24baff3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24baff8: jmp    24bb001
    0x24baffa: xorps  xmm0,xmm0
    0x24baffd: movups XMMWORD PTR [r15],xmm0
    0x24bb001: lea    rdi,[rsp+0x10]
    0x24bb006: call   1e638e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::~shared_ptr()@plt>
    0x24bb00b: lea    rdi,[rsp+0x8]
    0x24bb010: call   1f4aea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::~Allocator()@plt>
    0x24bb015: mov    rax,r15
    0x24bb018: add    rsp,0x20
    0x24bb01c: pop    rbx
    0x24bb01d: pop    r14
    0x24bb01f: pop    r15
    0x24bb021: ret
    0x24bb022: mov    rbx,rax
    0x24bb025: lea    rdi,[rsp+0x10]
    0x24bb02a: call   1e638e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::~shared_ptr()@plt>
    0x24bb02f: jmp    24bb034
    0x24bb031: mov    rbx,rax
    0x24bb034: lea    rdi,[rsp+0x8]
    0x24bb039: call   1f4aea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::~Allocator()@plt>
    0x24bb03e: mov    rdi,rbx
    0x24bb041: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bafa0";
}
// XP2 pending 0x24bb050
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKill>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bb050: xor    eax,eax
    0x24bb052: cmp    QWORD PTR [rsi],0x0
    0x24bb056: sete   al
    0x24bb059: lea    eax,[rax+rax*4]
    0x24bb05c: ret
    */
    throw "TODO: reconstruct 0x24bb050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>
// XP2 pending 0x24bb380
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::EffectFactory() {
    /* XP2 assembly
    0x24bb380: push   r14
    0x24bb382: push   rbx
    0x24bb383: push   rax
    0x24bb384: mov    rbx,rdi
    0x24bb387: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bb38c: mov    rax,QWORD PTR [rip+0x164e425]        # 3b097b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>+0x8ab90>
    0x24bb393: add    rax,0x10
    0x24bb397: mov    QWORD PTR [rbx],rax
    0x24bb39a: lea    rdi,[rip+0x9ddb2e]        # 2e98ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x379f>
    0x24bb3a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bb3a6: mov    DWORD PTR [rbx+0x8],eax
    0x24bb3a9: add    rsp,0x8
    0x24bb3ad: pop    rbx
    0x24bb3ae: pop    r14
    0x24bb3b0: ret
    0x24bb3b1: mov    r14,rax
    0x24bb3b4: mov    rdi,rbx
    0x24bb3b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bb3bc: mov    rdi,r14
    0x24bb3bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bb380";
}
// XP2 pending 0x24bb4a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::~EffectFactory() {
    /* XP2 assembly
    0x24bb4a0: push   rbx
    0x24bb4a1: mov    rbx,rdi
    0x24bb4a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bb4a9: mov    rdi,rbx
    0x24bb4ac: pop    rbx
    0x24bb4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bb4a0";
}
// XP2 pending 0x24bb4c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::GetTypeId() const {
    /* XP2 assembly
    0x24bb4c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24bb4c3: ret
    */
    throw "TODO: reconstruct 0x24bb4c0";
}
// XP2 pending 0x24bb4d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::GetTypeName() const {
    /* XP2 assembly
    0x24bb4d0: lea    rax,[rip+0x9dd9f8]        # 2e98ecf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x379f>
    0x24bb4d7: ret
    */
    throw "TODO: reconstruct 0x24bb4d0";
}
// XP2 pending 0x24bb4e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bb4e0: ret
    */
    throw "TODO: reconstruct 0x24bb4e0";
}
// XP2 pending 0x24bb4f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bb4f0: mov    al,0x1
    0x24bb4f2: ret
    */
    throw "TODO: reconstruct 0x24bb4f0";
}
// XP2 pending 0x24bb500
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bb500: push   r15
    0x24bb502: push   r14
    0x24bb504: push   rbx
    0x24bb505: sub    rsp,0x20
    0x24bb509: mov    r14,rdx
    0x24bb50c: mov    r15,rdi
    0x24bb50f: lea    rbx,[rsp+0x8]
    0x24bb514: mov    rdi,rbx
    0x24bb517: call   1ed4290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::Allocator()@plt>
    0x24bb51c: lea    rdi,[rsp+0x10]
    0x24bb521: mov    rsi,rbx
    0x24bb524: call   1e81a40 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength> const&)@plt>
    0x24bb529: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bb52e: test   rdi,rdi
    0x24bb531: je     24bb55a
    0x24bb533: mov    rsi,r14
    0x24bb536: call   1e06520 <GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bb53b: test   al,al
    0x24bb53d: je     24bb55a
    0x24bb53f: mov    rax,QWORD PTR [rsp+0x10]
    0x24bb544: mov    QWORD PTR [r15],rax
    0x24bb547: mov    rax,QWORD PTR [rsp+0x18]
    0x24bb54c: mov    QWORD PTR [r15+0x8],rax
    0x24bb550: xorps  xmm0,xmm0
    0x24bb553: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bb558: jmp    24bb561
    0x24bb55a: xorps  xmm0,xmm0
    0x24bb55d: movups XMMWORD PTR [r15],xmm0
    0x24bb561: lea    rdi,[rsp+0x10]
    0x24bb566: call   1dfe810 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::~shared_ptr()@plt>
    0x24bb56b: lea    rdi,[rsp+0x8]
    0x24bb570: call   1e61a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::~Allocator()@plt>
    0x24bb575: mov    rax,r15
    0x24bb578: add    rsp,0x20
    0x24bb57c: pop    rbx
    0x24bb57d: pop    r14
    0x24bb57f: pop    r15
    0x24bb581: ret
    0x24bb582: mov    rbx,rax
    0x24bb585: lea    rdi,[rsp+0x10]
    0x24bb58a: call   1dfe810 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::~shared_ptr()@plt>
    0x24bb58f: jmp    24bb594
    0x24bb591: mov    rbx,rax
    0x24bb594: lea    rdi,[rsp+0x8]
    0x24bb599: call   1e61a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::~Allocator()@plt>
    0x24bb59e: mov    rdi,rbx
    0x24bb5a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bb500";
}
// XP2 pending 0x24bb5b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPeoplePointsPerKillStrength>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bb5b0: xor    eax,eax
    0x24bb5b2: cmp    QWORD PTR [rsi],0x0
    0x24bb5b6: sete   al
    0x24bb5b9: lea    eax,[rax+rax*4]
    0x24bb5bc: ret
    */
    throw "TODO: reconstruct 0x24bb5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>
// XP2 pending 0x24bb8e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::EffectFactory() {
    /* XP2 assembly
    0x24bb8e0: push   r14
    0x24bb8e2: push   rbx
    0x24bb8e3: push   rax
    0x24bb8e4: mov    rbx,rdi
    0x24bb8e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24bb8ec: mov    rax,QWORD PTR [rip+0x1665b6d]        # 3b21460 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>+0xa2778>
    0x24bb8f3: add    rax,0x10
    0x24bb8f7: mov    QWORD PTR [rbx],rax
    0x24bb8fa: lea    rdi,[rip+0x9dd60e]        # 2e98f0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x37df>
    0x24bb901: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24bb906: mov    DWORD PTR [rbx+0x8],eax
    0x24bb909: add    rsp,0x8
    0x24bb90d: pop    rbx
    0x24bb90e: pop    r14
    0x24bb910: ret
    0x24bb911: mov    r14,rax
    0x24bb914: mov    rdi,rbx
    0x24bb917: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bb91c: mov    rdi,r14
    0x24bb91f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bb8e0";
}
// XP2 pending 0x24bba00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::~EffectFactory() {
    /* XP2 assembly
    0x24bba00: push   rbx
    0x24bba01: mov    rbx,rdi
    0x24bba04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24bba09: mov    rdi,rbx
    0x24bba0c: pop    rbx
    0x24bba0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24bba00";
}
// XP2 pending 0x24bba20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::GetTypeId() const {
    /* XP2 assembly
    0x24bba20: mov    eax,DWORD PTR [rdi+0x8]
    0x24bba23: ret
    */
    throw "TODO: reconstruct 0x24bba20";
}
// XP2 pending 0x24bba30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::GetTypeName() const {
    /* XP2 assembly
    0x24bba30: lea    rax,[rip+0x9dd4d8]        # 2e98f0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x37df>
    0x24bba37: ret
    */
    throw "TODO: reconstruct 0x24bba30";
}
// XP2 pending 0x24bba40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24bba40: ret
    */
    throw "TODO: reconstruct 0x24bba40";
}
// XP2 pending 0x24bba50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24bba50: mov    al,0x1
    0x24bba52: ret
    */
    throw "TODO: reconstruct 0x24bba50";
}
// XP2 pending 0x24bba60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24bba60: push   r15
    0x24bba62: push   r14
    0x24bba64: push   rbx
    0x24bba65: sub    rsp,0x20
    0x24bba69: mov    r14,rdx
    0x24bba6c: mov    rbx,rdi
    0x24bba6f: lea    r15,[rsp+0x8]
    0x24bba74: mov    rdi,r15
    0x24bba77: call   1e0f9c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPersonCharges>::Allocator()@plt>
    0x24bba7c: lea    rdi,[rsp+0x10]
    0x24bba81: mov    rsi,r15
    0x24bba84: call   1ee6080 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPersonCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPersonCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPersonCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPersonCharges> const&)@plt>
    0x24bba89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24bba8e: test   rdi,rdi
    0x24bba91: je     24bbab6
    0x24bba93: mov    rsi,r14
    0x24bba96: call   1ea75d0 <GameEffects::Effects::AdjustUnitGreatPersonCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24bba9b: mov    rax,QWORD PTR [rsp+0x10]
    0x24bbaa0: mov    QWORD PTR [rbx],rax
    0x24bbaa3: mov    rax,QWORD PTR [rsp+0x18]
    0x24bbaa8: mov    QWORD PTR [rbx+0x8],rax
    0x24bbaac: xorps  xmm0,xmm0
    0x24bbaaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24bbab4: jmp    24bbabc
    0x24bbab6: xorps  xmm0,xmm0
    0x24bbab9: movups XMMWORD PTR [rbx],xmm0
    0x24bbabc: lea    rdi,[rsp+0x10]
    0x24bbac1: call   1e30a20 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPersonCharges>::~shared_ptr()@plt>
    0x24bbac6: lea    rdi,[rsp+0x8]
    0x24bbacb: call   1f88500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPersonCharges>::~Allocator()@plt>
    0x24bbad0: mov    rax,rbx
    0x24bbad3: add    rsp,0x20
    0x24bbad7: pop    rbx
    0x24bbad8: pop    r14
    0x24bbada: pop    r15
    0x24bbadc: ret
    0x24bbadd: mov    rbx,rax
    0x24bbae0: lea    rdi,[rsp+0x10]
    0x24bbae5: call   1e30a20 <std::__1::shared_ptr<GameEffects::Effects::AdjustUnitGreatPersonCharges>::~shared_ptr()@plt>
    0x24bbaea: jmp    24bbaef
    0x24bbaec: mov    rbx,rax
    0x24bbaef: lea    rdi,[rsp+0x8]
    0x24bbaf4: call   1f88500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustUnitGreatPersonCharges>::~Allocator()@plt>
    0x24bbaf9: mov    rdi,rbx
    0x24bbafc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24bba60";
}
// XP2 pending 0x24bbb10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitGreatPersonCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24bbb10: xor    eax,eax
    0x24bbb12: cmp    QWORD PTR [rsi],0x0
    0x24bbb16: sete   al
    0x24bbb19: lea    eax,[rax+rax*4]
    0x24bbb1c: ret
    */
    throw "TODO: reconstruct 0x24bbb10";
}
#endif // XP2 scaffold
