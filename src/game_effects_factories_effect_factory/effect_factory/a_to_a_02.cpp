
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>
// XP2 pending 0x25e7ab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::EffectFactory() {
    /* XP2 assembly
    0x25e7ab0: push   r14
    0x25e7ab2: push   rbx
    0x25e7ab3: push   rax
    0x25e7ab4: mov    rbx,rdi
    0x25e7ab7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e7abc: mov    rax,QWORD PTR [rip+0x1533d35]        # 3b1b7f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>+0x7d880>
    0x25e7ac3: add    rax,0x10
    0x25e7ac7: mov    QWORD PTR [rbx],rax
    0x25e7aca: lea    rdi,[rip+0x8ba6f9]        # 2ea21ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca9a>
    0x25e7ad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e7ad6: mov    DWORD PTR [rbx+0x8],eax
    0x25e7ad9: add    rsp,0x8
    0x25e7add: pop    rbx
    0x25e7ade: pop    r14
    0x25e7ae0: ret
    0x25e7ae1: mov    r14,rax
    0x25e7ae4: mov    rdi,rbx
    0x25e7ae7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e7aec: mov    rdi,r14
    0x25e7aef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e7ab0";
}
// XP2 pending 0x25e7bd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::~EffectFactory() {
    /* XP2 assembly
    0x25e7bd0: push   rbx
    0x25e7bd1: mov    rbx,rdi
    0x25e7bd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e7bd9: mov    rdi,rbx
    0x25e7bdc: pop    rbx
    0x25e7bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e7bd0";
}
// XP2 pending 0x25e7bf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::GetTypeId() const {
    /* XP2 assembly
    0x25e7bf0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e7bf3: ret
    */
    throw "TODO: reconstruct 0x25e7bf0";
}
// XP2 pending 0x25e7c00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::GetTypeName() const {
    /* XP2 assembly
    0x25e7c00: lea    rax,[rip+0x8ba5c3]        # 2ea21ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca9a>
    0x25e7c07: ret
    */
    throw "TODO: reconstruct 0x25e7c00";
}
// XP2 pending 0x25e7c10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e7c10: ret
    */
    throw "TODO: reconstruct 0x25e7c10";
}
// XP2 pending 0x25e7c20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e7c20: mov    al,0x1
    0x25e7c22: ret
    */
    throw "TODO: reconstruct 0x25e7c20";
}
// XP2 pending 0x25e7c30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e7c30: push   r15
    0x25e7c32: push   r14
    0x25e7c34: push   rbx
    0x25e7c35: sub    rsp,0x20
    0x25e7c39: mov    r14,rdx
    0x25e7c3c: mov    rbx,rdi
    0x25e7c3f: lea    r15,[rsp+0x8]
    0x25e7c44: mov    rdi,r15
    0x25e7c47: call   1ea2e30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCO2GenerationReduction>::Allocator()@plt>
    0x25e7c4c: lea    rdi,[rsp+0x10]
    0x25e7c51: mov    rsi,r15
    0x25e7c54: call   1f91650 <std::__1::shared_ptr<GameEffects::Effects::AdjustCO2GenerationReduction> std::__1::shared_ptr<GameEffects::Effects::AdjustCO2GenerationReduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCO2GenerationReduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCO2GenerationReduction> const&)@plt>
    0x25e7c59: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e7c5e: test   rdi,rdi
    0x25e7c61: je     25e7c86
    0x25e7c63: mov    rsi,r14
    0x25e7c66: call   1ebf010 <GameEffects::Effects::AdjustCO2GenerationReduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e7c6b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e7c70: mov    QWORD PTR [rbx],rax
    0x25e7c73: mov    rax,QWORD PTR [rsp+0x18]
    0x25e7c78: mov    QWORD PTR [rbx+0x8],rax
    0x25e7c7c: xorps  xmm0,xmm0
    0x25e7c7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e7c84: jmp    25e7c8c
    0x25e7c86: xorps  xmm0,xmm0
    0x25e7c89: movups XMMWORD PTR [rbx],xmm0
    0x25e7c8c: lea    rdi,[rsp+0x10]
    0x25e7c91: call   1e87d40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCO2GenerationReduction>::~shared_ptr()@plt>
    0x25e7c96: lea    rdi,[rsp+0x8]
    0x25e7c9b: call   1ee82a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCO2GenerationReduction>::~Allocator()@plt>
    0x25e7ca0: mov    rax,rbx
    0x25e7ca3: add    rsp,0x20
    0x25e7ca7: pop    rbx
    0x25e7ca8: pop    r14
    0x25e7caa: pop    r15
    0x25e7cac: ret
    0x25e7cad: mov    rbx,rax
    0x25e7cb0: lea    rdi,[rsp+0x10]
    0x25e7cb5: call   1e87d40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCO2GenerationReduction>::~shared_ptr()@plt>
    0x25e7cba: jmp    25e7cbf
    0x25e7cbc: mov    rbx,rax
    0x25e7cbf: lea    rdi,[rsp+0x8]
    0x25e7cc4: call   1ee82a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCO2GenerationReduction>::~Allocator()@plt>
    0x25e7cc9: mov    rdi,rbx
    0x25e7ccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e7c30";
}
// XP2 pending 0x25e7ce0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e7ce0: xor    eax,eax
    0x25e7ce2: cmp    QWORD PTR [rsi],0x0
    0x25e7ce6: sete   al
    0x25e7ce9: lea    eax,[rax+rax*4]
    0x25e7cec: ret
    */
    throw "TODO: reconstruct 0x25e7ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>
// XP2 pending 0x2474e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::EffectFactory() {
    /* XP2 assembly
    0x2474e30: push   r14
    0x2474e32: push   rbx
    0x2474e33: push   rax
    0x2474e34: mov    rbx,rdi
    0x2474e37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2474e3c: mov    rax,QWORD PTR [rip+0x169b405]        # 3b10248 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>+0x9b0a0>
    0x2474e43: add    rax,0x10
    0x2474e47: mov    QWORD PTR [rbx],rax
    0x2474e4a: lea    rdi,[rip+0x99d12d]        # 2e11f7e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ce>
    0x2474e51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2474e56: mov    DWORD PTR [rbx+0x8],eax
    0x2474e59: add    rsp,0x8
    0x2474e5d: pop    rbx
    0x2474e5e: pop    r14
    0x2474e60: ret
    0x2474e61: mov    r14,rax
    0x2474e64: mov    rdi,rbx
    0x2474e67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2474e6c: mov    rdi,r14
    0x2474e6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2474e30";
}
// XP2 pending 0x2474f50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::~EffectFactory() {
    /* XP2 assembly
    0x2474f50: push   rbx
    0x2474f51: mov    rbx,rdi
    0x2474f54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2474f59: mov    rdi,rbx
    0x2474f5c: pop    rbx
    0x2474f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2474f50";
}
// XP2 pending 0x2474f70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::GetTypeId() const {
    /* XP2 assembly
    0x2474f70: mov    eax,DWORD PTR [rdi+0x8]
    0x2474f73: ret
    */
    throw "TODO: reconstruct 0x2474f70";
}
// XP2 pending 0x2474f80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::GetTypeName() const {
    /* XP2 assembly
    0x2474f80: lea    rax,[rip+0x99cff7]        # 2e11f7e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ce>
    0x2474f87: ret
    */
    throw "TODO: reconstruct 0x2474f80";
}
// XP2 pending 0x2474f90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2474f90: ret
    */
    throw "TODO: reconstruct 0x2474f90";
}
// XP2 pending 0x2474fa0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2474fa0: mov    al,0x1
    0x2474fa2: ret
    */
    throw "TODO: reconstruct 0x2474fa0";
}
// XP2 pending 0x2474fb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2474fb0: push   r15
    0x2474fb2: push   r14
    0x2474fb4: push   rbx
    0x2474fb5: sub    rsp,0x20
    0x2474fb9: mov    r14,rdx
    0x2474fbc: mov    rbx,rdi
    0x2474fbf: lea    r15,[rsp+0x8]
    0x2474fc4: mov    rdi,r15
    0x2474fc7: call   1f764c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>::Allocator()@plt>
    0x2474fcc: lea    rdi,[rsp+0x10]
    0x2474fd1: mov    rsi,r15
    0x2474fd4: call   1e3c310 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityInnerDefense> std::__1::shared_ptr<GameEffects::Effects::AdjustCityInnerDefense>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> const&)@plt>
    0x2474fd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2474fde: test   rdi,rdi
    0x2474fe1: je     2475006
    0x2474fe3: mov    rsi,r14
    0x2474fe6: call   1eee970 <GameEffects::Effects::AdjustCityInnerDefense::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2474feb: mov    rax,QWORD PTR [rsp+0x10]
    0x2474ff0: mov    QWORD PTR [rbx],rax
    0x2474ff3: mov    rax,QWORD PTR [rsp+0x18]
    0x2474ff8: mov    QWORD PTR [rbx+0x8],rax
    0x2474ffc: xorps  xmm0,xmm0
    0x2474fff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2475004: jmp    247500c
    0x2475006: xorps  xmm0,xmm0
    0x2475009: movups XMMWORD PTR [rbx],xmm0
    0x247500c: lea    rdi,[rsp+0x10]
    0x2475011: call   1f169e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityInnerDefense>::~shared_ptr()@plt>
    0x2475016: lea    rdi,[rsp+0x8]
    0x247501b: call   1f25300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>::~Allocator()@plt>
    0x2475020: mov    rax,rbx
    0x2475023: add    rsp,0x20
    0x2475027: pop    rbx
    0x2475028: pop    r14
    0x247502a: pop    r15
    0x247502c: ret
    0x247502d: mov    rbx,rax
    0x2475030: lea    rdi,[rsp+0x10]
    0x2475035: call   1f169e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityInnerDefense>::~shared_ptr()@plt>
    0x247503a: jmp    247503f
    0x247503c: mov    rbx,rax
    0x247503f: lea    rdi,[rsp+0x8]
    0x2475044: call   1f25300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>::~Allocator()@plt>
    0x2475049: mov    rdi,rbx
    0x247504c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2474fb0";
}
// XP2 pending 0x2475060
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2475060: xor    eax,eax
    0x2475062: cmp    QWORD PTR [rsi],0x0
    0x2475066: sete   al
    0x2475069: lea    eax,[rax+rax*4]
    0x247506c: ret
    */
    throw "TODO: reconstruct 0x2475060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>
// XP2 pending 0x25ebb30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::EffectFactory() {
    /* XP2 assembly
    0x25ebb30: push   r14
    0x25ebb32: push   rbx
    0x25ebb33: push   rax
    0x25ebb34: mov    rbx,rdi
    0x25ebb37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ebb3c: mov    rax,QWORD PTR [rip+0x151c2b5]        # 3b07df8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>+0x69580>
    0x25ebb43: add    rax,0x10
    0x25ebb47: mov    QWORD PTR [rbx],rax
    0x25ebb4a: lea    rdi,[rip+0x8b67a4]        # 2ea22f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbc5>
    0x25ebb51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ebb56: mov    DWORD PTR [rbx+0x8],eax
    0x25ebb59: add    rsp,0x8
    0x25ebb5d: pop    rbx
    0x25ebb5e: pop    r14
    0x25ebb60: ret
    0x25ebb61: mov    r14,rax
    0x25ebb64: mov    rdi,rbx
    0x25ebb67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ebb6c: mov    rdi,r14
    0x25ebb6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ebb30";
}
// XP2 pending 0x25ebc50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::~EffectFactory() {
    /* XP2 assembly
    0x25ebc50: push   rbx
    0x25ebc51: mov    rbx,rdi
    0x25ebc54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ebc59: mov    rdi,rbx
    0x25ebc5c: pop    rbx
    0x25ebc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ebc50";
}
// XP2 pending 0x25ebc70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::GetTypeId() const {
    /* XP2 assembly
    0x25ebc70: mov    eax,DWORD PTR [rdi+0x8]
    0x25ebc73: ret
    */
    throw "TODO: reconstruct 0x25ebc70";
}
// XP2 pending 0x25ebc80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::GetTypeName() const {
    /* XP2 assembly
    0x25ebc80: lea    rax,[rip+0x8b666e]        # 2ea22f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbc5>
    0x25ebc87: ret
    */
    throw "TODO: reconstruct 0x25ebc80";
}
// XP2 pending 0x25ebc90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ebc90: ret
    */
    throw "TODO: reconstruct 0x25ebc90";
}
// XP2 pending 0x25ebca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ebca0: mov    al,0x1
    0x25ebca2: ret
    */
    throw "TODO: reconstruct 0x25ebca0";
}
// XP2 pending 0x25ebcb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ebcb0: push   r15
    0x25ebcb2: push   r14
    0x25ebcb4: push   rbx
    0x25ebcb5: sub    rsp,0x20
    0x25ebcb9: mov    r14,rdx
    0x25ebcbc: mov    rbx,rdi
    0x25ebcbf: lea    r15,[rsp+0x8]
    0x25ebcc4: mov    rdi,r15
    0x25ebcc7: call   1eceba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::Allocator()@plt>
    0x25ebccc: lea    rdi,[rsp+0x10]
    0x25ebcd1: mov    rsi,r15
    0x25ebcd4: call   1e88da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityNationalParkTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustCityNationalParkTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> const&)@plt>
    0x25ebcd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ebcde: test   rdi,rdi
    0x25ebce1: je     25ebd06
    0x25ebce3: mov    rsi,r14
    0x25ebce6: call   1eefca0 <GameEffects::Effects::AdjustCityNationalParkTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ebceb: mov    rax,QWORD PTR [rsp+0x10]
    0x25ebcf0: mov    QWORD PTR [rbx],rax
    0x25ebcf3: mov    rax,QWORD PTR [rsp+0x18]
    0x25ebcf8: mov    QWORD PTR [rbx+0x8],rax
    0x25ebcfc: xorps  xmm0,xmm0
    0x25ebcff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ebd04: jmp    25ebd0c
    0x25ebd06: xorps  xmm0,xmm0
    0x25ebd09: movups XMMWORD PTR [rbx],xmm0
    0x25ebd0c: lea    rdi,[rsp+0x10]
    0x25ebd11: call   1f6ca80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityNationalParkTourism>::~shared_ptr()@plt>
    0x25ebd16: lea    rdi,[rsp+0x8]
    0x25ebd1b: call   1e131a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::~Allocator()@plt>
    0x25ebd20: mov    rax,rbx
    0x25ebd23: add    rsp,0x20
    0x25ebd27: pop    rbx
    0x25ebd28: pop    r14
    0x25ebd2a: pop    r15
    0x25ebd2c: ret
    0x25ebd2d: mov    rbx,rax
    0x25ebd30: lea    rdi,[rsp+0x10]
    0x25ebd35: call   1f6ca80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityNationalParkTourism>::~shared_ptr()@plt>
    0x25ebd3a: jmp    25ebd3f
    0x25ebd3c: mov    rbx,rax
    0x25ebd3f: lea    rdi,[rsp+0x8]
    0x25ebd44: call   1e131a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::~Allocator()@plt>
    0x25ebd49: mov    rdi,rbx
    0x25ebd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ebcb0";
}
// XP2 pending 0x25ebd60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityNationalParkTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ebd60: xor    eax,eax
    0x25ebd62: cmp    QWORD PTR [rsi],0x0
    0x25ebd66: sete   al
    0x25ebd69: lea    eax,[rax+rax*4]
    0x25ebd6c: ret
    */
    throw "TODO: reconstruct 0x25ebd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>
// XP2 pending 0x2475390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::EffectFactory() {
    /* XP2 assembly
    0x2475390: push   r14
    0x2475392: push   rbx
    0x2475393: push   rax
    0x2475394: mov    rbx,rdi
    0x2475397: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247539c: mov    rax,QWORD PTR [rip+0x16946b5]        # 3b09a58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>+0x947f0>
    0x24753a3: add    rax,0x10
    0x24753a7: mov    QWORD PTR [rbx],rax
    0x24753aa: lea    rdi,[rip+0x99cbee]        # 2e11f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ef>
    0x24753b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24753b6: mov    DWORD PTR [rbx+0x8],eax
    0x24753b9: add    rsp,0x8
    0x24753bd: pop    rbx
    0x24753be: pop    r14
    0x24753c0: ret
    0x24753c1: mov    r14,rax
    0x24753c4: mov    rdi,rbx
    0x24753c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24753cc: mov    rdi,r14
    0x24753cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2475390";
}
// XP2 pending 0x24754b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::~EffectFactory() {
    /* XP2 assembly
    0x24754b0: push   rbx
    0x24754b1: mov    rbx,rdi
    0x24754b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24754b9: mov    rdi,rbx
    0x24754bc: pop    rbx
    0x24754bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24754b0";
}
// XP2 pending 0x24754d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::GetTypeId() const {
    /* XP2 assembly
    0x24754d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24754d3: ret
    */
    throw "TODO: reconstruct 0x24754d0";
}
// XP2 pending 0x24754e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::GetTypeName() const {
    /* XP2 assembly
    0x24754e0: lea    rax,[rip+0x99cab8]        # 2e11f9f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x4ef>
    0x24754e7: ret
    */
    throw "TODO: reconstruct 0x24754e0";
}
// XP2 pending 0x24754f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24754f0: ret
    */
    throw "TODO: reconstruct 0x24754f0";
}
// XP2 pending 0x2475500
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2475500: mov    al,0x1
    0x2475502: ret
    */
    throw "TODO: reconstruct 0x2475500";
}
// XP2 pending 0x2475510
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2475510: push   r15
    0x2475512: push   r14
    0x2475514: push   rbx
    0x2475515: sub    rsp,0x20
    0x2475519: mov    r14,rdx
    0x247551c: mov    rbx,rdi
    0x247551f: lea    r15,[rsp+0x8]
    0x2475524: mov    rdi,r15
    0x2475527: call   1dffd20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>::Allocator()@plt>
    0x247552c: lea    rdi,[rsp+0x10]
    0x2475531: mov    rsi,r15
    0x2475534: call   1e6d720 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityOuterDefense> std::__1::shared_ptr<GameEffects::Effects::AdjustCityOuterDefense>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> const&)@plt>
    0x2475539: mov    rdi,QWORD PTR [rsp+0x10]
    0x247553e: test   rdi,rdi
    0x2475541: je     2475566
    0x2475543: mov    rsi,r14
    0x2475546: call   1dff2e0 <GameEffects::Effects::AdjustCityOuterDefense::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247554b: mov    rax,QWORD PTR [rsp+0x10]
    0x2475550: mov    QWORD PTR [rbx],rax
    0x2475553: mov    rax,QWORD PTR [rsp+0x18]
    0x2475558: mov    QWORD PTR [rbx+0x8],rax
    0x247555c: xorps  xmm0,xmm0
    0x247555f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2475564: jmp    247556c
    0x2475566: xorps  xmm0,xmm0
    0x2475569: movups XMMWORD PTR [rbx],xmm0
    0x247556c: lea    rdi,[rsp+0x10]
    0x2475571: call   1ed2ab0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityOuterDefense>::~shared_ptr()@plt>
    0x2475576: lea    rdi,[rsp+0x8]
    0x247557b: call   1f7afc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>::~Allocator()@plt>
    0x2475580: mov    rax,rbx
    0x2475583: add    rsp,0x20
    0x2475587: pop    rbx
    0x2475588: pop    r14
    0x247558a: pop    r15
    0x247558c: ret
    0x247558d: mov    rbx,rax
    0x2475590: lea    rdi,[rsp+0x10]
    0x2475595: call   1ed2ab0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityOuterDefense>::~shared_ptr()@plt>
    0x247559a: jmp    247559f
    0x247559c: mov    rbx,rax
    0x247559f: lea    rdi,[rsp+0x8]
    0x24755a4: call   1f7afc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>::~Allocator()@plt>
    0x24755a9: mov    rdi,rbx
    0x24755ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2475510";
}
// XP2 pending 0x24755c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24755c0: xor    eax,eax
    0x24755c2: cmp    QWORD PTR [rsi],0x0
    0x24755c6: sete   al
    0x24755c9: lea    eax,[rax+rax*4]
    0x24755cc: ret
    */
    throw "TODO: reconstruct 0x24755c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>
// XP2 pending 0x24758f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::EffectFactory() {
    /* XP2 assembly
    0x24758f0: push   r14
    0x24758f2: push   rbx
    0x24758f3: push   rax
    0x24758f4: mov    rbx,rdi
    0x24758f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24758fc: mov    rax,QWORD PTR [rip+0x16a5efd]        # 3b1b800 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>+0xa64d8>
    0x2475903: add    rax,0x10
    0x2475907: mov    QWORD PTR [rbx],rax
    0x247590a: lea    rdi,[rip+0x99c6af]        # 2e11fc0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x510>
    0x2475911: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2475916: mov    DWORD PTR [rbx+0x8],eax
    0x2475919: add    rsp,0x8
    0x247591d: pop    rbx
    0x247591e: pop    r14
    0x2475920: ret
    0x2475921: mov    r14,rax
    0x2475924: mov    rdi,rbx
    0x2475927: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247592c: mov    rdi,r14
    0x247592f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24758f0";
}
// XP2 pending 0x2475a10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::~EffectFactory() {
    /* XP2 assembly
    0x2475a10: push   rbx
    0x2475a11: mov    rbx,rdi
    0x2475a14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2475a19: mov    rdi,rbx
    0x2475a1c: pop    rbx
    0x2475a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2475a10";
}
// XP2 pending 0x2475a30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::GetTypeId() const {
    /* XP2 assembly
    0x2475a30: mov    eax,DWORD PTR [rdi+0x8]
    0x2475a33: ret
    */
    throw "TODO: reconstruct 0x2475a30";
}
// XP2 pending 0x2475a40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::GetTypeName() const {
    /* XP2 assembly
    0x2475a40: lea    rax,[rip+0x99c579]        # 2e11fc0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x510>
    0x2475a47: ret
    */
    throw "TODO: reconstruct 0x2475a40";
}
// XP2 pending 0x2475a50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2475a50: ret
    */
    throw "TODO: reconstruct 0x2475a50";
}
// XP2 pending 0x2475a60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2475a60: mov    al,0x1
    0x2475a62: ret
    */
    throw "TODO: reconstruct 0x2475a60";
}
// XP2 pending 0x2475a70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2475a70: push   r15
    0x2475a72: push   r14
    0x2475a74: push   rbx
    0x2475a75: sub    rsp,0x20
    0x2475a79: mov    r14,rdx
    0x2475a7c: mov    rbx,rdi
    0x2475a7f: lea    r15,[rsp+0x8]
    0x2475a84: mov    rdi,r15
    0x2475a87: call   1ec04a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>::Allocator()@plt>
    0x2475a8c: lea    rdi,[rsp+0x10]
    0x2475a91: mov    rsi,r15
    0x2475a94: call   1e8cf70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulation> std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulation>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> const&)@plt>
    0x2475a99: mov    rdi,QWORD PTR [rsp+0x10]
    0x2475a9e: test   rdi,rdi
    0x2475aa1: je     2475ac6
    0x2475aa3: mov    rsi,r14
    0x2475aa6: call   1e58e10 <GameEffects::Effects::AdjustCityPopulation::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2475aab: mov    rax,QWORD PTR [rsp+0x10]
    0x2475ab0: mov    QWORD PTR [rbx],rax
    0x2475ab3: mov    rax,QWORD PTR [rsp+0x18]
    0x2475ab8: mov    QWORD PTR [rbx+0x8],rax
    0x2475abc: xorps  xmm0,xmm0
    0x2475abf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2475ac4: jmp    2475acc
    0x2475ac6: xorps  xmm0,xmm0
    0x2475ac9: movups XMMWORD PTR [rbx],xmm0
    0x2475acc: lea    rdi,[rsp+0x10]
    0x2475ad1: call   1f4b530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulation>::~shared_ptr()@plt>
    0x2475ad6: lea    rdi,[rsp+0x8]
    0x2475adb: call   1e8f5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>::~Allocator()@plt>
    0x2475ae0: mov    rax,rbx
    0x2475ae3: add    rsp,0x20
    0x2475ae7: pop    rbx
    0x2475ae8: pop    r14
    0x2475aea: pop    r15
    0x2475aec: ret
    0x2475aed: mov    rbx,rax
    0x2475af0: lea    rdi,[rsp+0x10]
    0x2475af5: call   1f4b530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulation>::~shared_ptr()@plt>
    0x2475afa: jmp    2475aff
    0x2475afc: mov    rbx,rax
    0x2475aff: lea    rdi,[rsp+0x8]
    0x2475b04: call   1e8f5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>::~Allocator()@plt>
    0x2475b09: mov    rdi,rbx
    0x2475b0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2475a70";
}
// XP2 pending 0x2475b20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulation>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2475b20: xor    eax,eax
    0x2475b22: cmp    QWORD PTR [rsi],0x0
    0x2475b26: sete   al
    0x2475b29: lea    eax,[rax+rax*4]
    0x2475b2c: ret
    */
    throw "TODO: reconstruct 0x2475b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>
// XP2 pending 0x25ec090
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::EffectFactory() {
    /* XP2 assembly
    0x25ec090: push   r14
    0x25ec092: push   rbx
    0x25ec093: push   rax
    0x25ec094: mov    rbx,rdi
    0x25ec097: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ec09c: mov    rax,QWORD PTR [rip+0x152722d]        # 3b132d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>+0x74998>
    0x25ec0a3: add    rax,0x10
    0x25ec0a7: mov    QWORD PTR [rbx],rax
    0x25ec0aa: lea    rdi,[rip+0x8b626d]        # 2ea231e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbee>
    0x25ec0b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ec0b6: mov    DWORD PTR [rbx+0x8],eax
    0x25ec0b9: add    rsp,0x8
    0x25ec0bd: pop    rbx
    0x25ec0be: pop    r14
    0x25ec0c0: ret
    0x25ec0c1: mov    r14,rax
    0x25ec0c4: mov    rdi,rbx
    0x25ec0c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ec0cc: mov    rdi,r14
    0x25ec0cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ec090";
}
// XP2 pending 0x25ec1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::~EffectFactory() {
    /* XP2 assembly
    0x25ec1b0: push   rbx
    0x25ec1b1: mov    rbx,rdi
    0x25ec1b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ec1b9: mov    rdi,rbx
    0x25ec1bc: pop    rbx
    0x25ec1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ec1b0";
}
// XP2 pending 0x25ec1d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::GetTypeId() const {
    /* XP2 assembly
    0x25ec1d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ec1d3: ret
    */
    throw "TODO: reconstruct 0x25ec1d0";
}
// XP2 pending 0x25ec1e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::GetTypeName() const {
    /* XP2 assembly
    0x25ec1e0: lea    rax,[rip+0x8b6137]        # 2ea231e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbee>
    0x25ec1e7: ret
    */
    throw "TODO: reconstruct 0x25ec1e0";
}
// XP2 pending 0x25ec1f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ec1f0: ret
    */
    throw "TODO: reconstruct 0x25ec1f0";
}
// XP2 pending 0x25ec200
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ec200: mov    al,0x1
    0x25ec202: ret
    */
    throw "TODO: reconstruct 0x25ec200";
}
// XP2 pending 0x25ec210
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ec210: push   r15
    0x25ec212: push   r14
    0x25ec214: push   rbx
    0x25ec215: sub    rsp,0x20
    0x25ec219: mov    r14,rdx
    0x25ec21c: mov    rbx,rdi
    0x25ec21f: lea    r15,[rsp+0x8]
    0x25ec224: mov    rdi,r15
    0x25ec227: call   1f97950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::Allocator()@plt>
    0x25ec22c: lea    rdi,[rsp+0x10]
    0x25ec231: mov    rsi,r15
    0x25ec234: call   1e6cb50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulationCreateUnit> std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulationCreateUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> const&)@plt>
    0x25ec239: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ec23e: test   rdi,rdi
    0x25ec241: je     25ec266
    0x25ec243: mov    rsi,r14
    0x25ec246: call   1f37950 <GameEffects::Effects::AdjustCityPopulationCreateUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ec24b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ec250: mov    QWORD PTR [rbx],rax
    0x25ec253: mov    rax,QWORD PTR [rsp+0x18]
    0x25ec258: mov    QWORD PTR [rbx+0x8],rax
    0x25ec25c: xorps  xmm0,xmm0
    0x25ec25f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ec264: jmp    25ec26c
    0x25ec266: xorps  xmm0,xmm0
    0x25ec269: movups XMMWORD PTR [rbx],xmm0
    0x25ec26c: lea    rdi,[rsp+0x10]
    0x25ec271: call   1f8e510 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulationCreateUnit>::~shared_ptr()@plt>
    0x25ec276: lea    rdi,[rsp+0x8]
    0x25ec27b: call   1f07820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::~Allocator()@plt>
    0x25ec280: mov    rax,rbx
    0x25ec283: add    rsp,0x20
    0x25ec287: pop    rbx
    0x25ec288: pop    r14
    0x25ec28a: pop    r15
    0x25ec28c: ret
    0x25ec28d: mov    rbx,rax
    0x25ec290: lea    rdi,[rsp+0x10]
    0x25ec295: call   1f8e510 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPopulationCreateUnit>::~shared_ptr()@plt>
    0x25ec29a: jmp    25ec29f
    0x25ec29c: mov    rbx,rax
    0x25ec29f: lea    rdi,[rsp+0x8]
    0x25ec2a4: call   1f07820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::~Allocator()@plt>
    0x25ec2a9: mov    rdi,rbx
    0x25ec2ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ec210";
}
// XP2 pending 0x25ec2c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ec2c0: xor    eax,eax
    0x25ec2c2: cmp    QWORD PTR [rsi],0x0
    0x25ec2c6: sete   al
    0x25ec2c9: lea    eax,[rax+rax*4]
    0x25ec2cc: ret
    */
    throw "TODO: reconstruct 0x25ec2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>
// XP2 pending 0x25ec5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::EffectFactory() {
    /* XP2 assembly
    0x25ec5f0: push   r14
    0x25ec5f2: push   rbx
    0x25ec5f3: push   rax
    0x25ec5f4: mov    rbx,rdi
    0x25ec5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ec5fc: mov    rax,QWORD PTR [rip+0x1527185]        # 3b13788 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>+0x74d90>
    0x25ec603: add    rax,0x10
    0x25ec607: mov    QWORD PTR [rbx],rax
    0x25ec60a: lea    rdi,[rip+0x8b5d38]        # 2ea2349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc19>
    0x25ec611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ec616: mov    DWORD PTR [rbx+0x8],eax
    0x25ec619: add    rsp,0x8
    0x25ec61d: pop    rbx
    0x25ec61e: pop    r14
    0x25ec620: ret
    0x25ec621: mov    r14,rax
    0x25ec624: mov    rdi,rbx
    0x25ec627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ec62c: mov    rdi,r14
    0x25ec62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ec5f0";
}
// XP2 pending 0x25ec710
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::~EffectFactory() {
    /* XP2 assembly
    0x25ec710: push   rbx
    0x25ec711: mov    rbx,rdi
    0x25ec714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ec719: mov    rdi,rbx
    0x25ec71c: pop    rbx
    0x25ec71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ec710";
}
// XP2 pending 0x25ec730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::GetTypeId() const {
    /* XP2 assembly
    0x25ec730: mov    eax,DWORD PTR [rdi+0x8]
    0x25ec733: ret
    */
    throw "TODO: reconstruct 0x25ec730";
}
// XP2 pending 0x25ec740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::GetTypeName() const {
    /* XP2 assembly
    0x25ec740: lea    rax,[rip+0x8b5c02]        # 2ea2349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc19>
    0x25ec747: ret
    */
    throw "TODO: reconstruct 0x25ec740";
}
// XP2 pending 0x25ec750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ec750: ret
    */
    throw "TODO: reconstruct 0x25ec750";
}
// XP2 pending 0x25ec760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ec760: mov    al,0x1
    0x25ec762: ret
    */
    throw "TODO: reconstruct 0x25ec760";
}
// XP2 pending 0x25ec770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ec770: push   r14
    0x25ec772: push   rbx
    0x25ec773: sub    rsp,0x28
    0x25ec777: mov    rbx,rdi
    0x25ec77a: lea    r14,[rsp+0x8]
    0x25ec77f: mov    rdi,r14
    0x25ec782: call   1ee2770 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::Allocator()@plt>
    0x25ec787: lea    rdi,[rsp+0x10]
    0x25ec78c: mov    rsi,r14
    0x25ec78f: call   1e4c1b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> const&)@plt>
    0x25ec794: cmp    QWORD PTR [rsp+0x10],0x0
    0x25ec79a: je     25ec7b7
    0x25ec79c: mov    rax,QWORD PTR [rsp+0x10]
    0x25ec7a1: mov    QWORD PTR [rbx],rax
    0x25ec7a4: mov    rax,QWORD PTR [rsp+0x18]
    0x25ec7a9: mov    QWORD PTR [rbx+0x8],rax
    0x25ec7ad: xorps  xmm0,xmm0
    0x25ec7b0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ec7b5: jmp    25ec7bd
    0x25ec7b7: xorps  xmm0,xmm0
    0x25ec7ba: movups XMMWORD PTR [rbx],xmm0
    0x25ec7bd: lea    rdi,[rsp+0x10]
    0x25ec7c2: call   1e14870 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::~shared_ptr()@plt>
    0x25ec7c7: lea    rdi,[rsp+0x8]
    0x25ec7cc: call   1eb57a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::~Allocator()@plt>
    0x25ec7d1: mov    rax,rbx
    0x25ec7d4: add    rsp,0x28
    0x25ec7d8: pop    rbx
    0x25ec7d9: pop    r14
    0x25ec7db: ret
    0x25ec7dc: mov    rbx,rax
    0x25ec7df: lea    rdi,[rsp+0x8]
    0x25ec7e4: call   1eb57a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::~Allocator()@plt>
    0x25ec7e9: mov    rdi,rbx
    0x25ec7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ec770";
}
// XP2 pending 0x25ec800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ec800: xor    eax,eax
    0x25ec802: cmp    QWORD PTR [rsi],0x0
    0x25ec806: sete   al
    0x25ec809: lea    eax,[rax+rax*4]
    0x25ec80c: ret
    */
    throw "TODO: reconstruct 0x25ec800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>
// XP2 pending 0x25ecb30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::EffectFactory() {
    /* XP2 assembly
    0x25ecb30: push   r14
    0x25ecb32: push   rbx
    0x25ecb33: push   rax
    0x25ecb34: mov    rbx,rdi
    0x25ecb37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ecb3c: mov    rax,QWORD PTR [rip+0x15301fd]        # 3b1cd40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>+0x7e288>
    0x25ecb43: add    rax,0x10
    0x25ecb47: mov    QWORD PTR [rbx],rax
    0x25ecb4a: lea    rdi,[rip+0x8b5829]        # 2ea237a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc4a>
    0x25ecb51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ecb56: mov    DWORD PTR [rbx+0x8],eax
    0x25ecb59: add    rsp,0x8
    0x25ecb5d: pop    rbx
    0x25ecb5e: pop    r14
    0x25ecb60: ret
    0x25ecb61: mov    r14,rax
    0x25ecb64: mov    rdi,rbx
    0x25ecb67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ecb6c: mov    rdi,r14
    0x25ecb6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ecb30";
}
// XP2 pending 0x25ecc50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::~EffectFactory() {
    /* XP2 assembly
    0x25ecc50: push   rbx
    0x25ecc51: mov    rbx,rdi
    0x25ecc54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ecc59: mov    rdi,rbx
    0x25ecc5c: pop    rbx
    0x25ecc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ecc50";
}
// XP2 pending 0x25ecc70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::GetTypeId() const {
    /* XP2 assembly
    0x25ecc70: mov    eax,DWORD PTR [rdi+0x8]
    0x25ecc73: ret
    */
    throw "TODO: reconstruct 0x25ecc70";
}
// XP2 pending 0x25ecc80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::GetTypeName() const {
    /* XP2 assembly
    0x25ecc80: lea    rax,[rip+0x8b56f3]        # 2ea237a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc4a>
    0x25ecc87: ret
    */
    throw "TODO: reconstruct 0x25ecc80";
}
// XP2 pending 0x25ecc90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ecc90: ret
    */
    throw "TODO: reconstruct 0x25ecc90";
}
// XP2 pending 0x25ecca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ecca0: mov    al,0x1
    0x25ecca2: ret
    */
    throw "TODO: reconstruct 0x25ecca0";
}
// XP2 pending 0x25eccb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25eccb0: push   r14
    0x25eccb2: push   rbx
    0x25eccb3: sub    rsp,0x28
    0x25eccb7: mov    rbx,rdi
    0x25eccba: lea    r14,[rsp+0x8]
    0x25eccbf: mov    rdi,r14
    0x25eccc2: call   1e5df50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::Allocator()@plt>
    0x25eccc7: lea    rdi,[rsp+0x10]
    0x25ecccc: mov    rsi,r14
    0x25ecccf: call   1f559b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> const&)@plt>
    0x25eccd4: cmp    QWORD PTR [rsp+0x10],0x0
    0x25eccda: je     25eccf7
    0x25eccdc: mov    rax,QWORD PTR [rsp+0x10]
    0x25ecce1: mov    QWORD PTR [rbx],rax
    0x25ecce4: mov    rax,QWORD PTR [rsp+0x18]
    0x25ecce9: mov    QWORD PTR [rbx+0x8],rax
    0x25ecced: xorps  xmm0,xmm0
    0x25eccf0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25eccf5: jmp    25eccfd
    0x25eccf7: xorps  xmm0,xmm0
    0x25eccfa: movups XMMWORD PTR [rbx],xmm0
    0x25eccfd: lea    rdi,[rsp+0x10]
    0x25ecd02: call   1e22f10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::~shared_ptr()@plt>
    0x25ecd07: lea    rdi,[rsp+0x8]
    0x25ecd0c: call   1e737d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::~Allocator()@plt>
    0x25ecd11: mov    rax,rbx
    0x25ecd14: add    rsp,0x28
    0x25ecd18: pop    rbx
    0x25ecd19: pop    r14
    0x25ecd1b: ret
    0x25ecd1c: mov    rbx,rax
    0x25ecd1f: lea    rdi,[rsp+0x8]
    0x25ecd24: call   1e737d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::~Allocator()@plt>
    0x25ecd29: mov    rdi,rbx
    0x25ecd2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eccb0";
}
// XP2 pending 0x25ecd40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ecd40: xor    eax,eax
    0x25ecd42: cmp    QWORD PTR [rsi],0x0
    0x25ecd46: sete   al
    0x25ecd49: lea    eax,[rax+rax*4]
    0x25ecd4c: ret
    */
    throw "TODO: reconstruct 0x25ecd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>
// XP2 pending 0x2475e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::EffectFactory() {
    /* XP2 assembly
    0x2475e50: push   r14
    0x2475e52: push   rbx
    0x2475e53: push   rax
    0x2475e54: mov    rbx,rdi
    0x2475e57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2475e5c: mov    rax,QWORD PTR [rip+0x16a20d5]        # 3b17f38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>+0xa2b50>
    0x2475e63: add    rax,0x10
    0x2475e67: mov    QWORD PTR [rbx],rax
    0x2475e6a: lea    rdi,[rip+0x99c16d]        # 2e11fde <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52e>
    0x2475e71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2475e76: mov    DWORD PTR [rbx+0x8],eax
    0x2475e79: add    rsp,0x8
    0x2475e7d: pop    rbx
    0x2475e7e: pop    r14
    0x2475e80: ret
    0x2475e81: mov    r14,rax
    0x2475e84: mov    rdi,rbx
    0x2475e87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2475e8c: mov    rdi,r14
    0x2475e8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2475e50";
}
// XP2 pending 0x2475f70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x2475f70: push   rbx
    0x2475f71: mov    rbx,rdi
    0x2475f74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2475f79: mov    rdi,rbx
    0x2475f7c: pop    rbx
    0x2475f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2475f70";
}
// XP2 pending 0x2475f90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x2475f90: mov    eax,DWORD PTR [rdi+0x8]
    0x2475f93: ret
    */
    throw "TODO: reconstruct 0x2475f90";
}
// XP2 pending 0x2475fa0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x2475fa0: lea    rax,[rip+0x99c037]        # 2e11fde <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52e>
    0x2475fa7: ret
    */
    throw "TODO: reconstruct 0x2475fa0";
}
// XP2 pending 0x2475fb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2475fb0: ret
    */
    throw "TODO: reconstruct 0x2475fb0";
}
// XP2 pending 0x2475fc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2475fc0: mov    al,0x1
    0x2475fc2: ret
    */
    throw "TODO: reconstruct 0x2475fc0";
}
// XP2 pending 0x2475fd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2475fd0: push   r15
    0x2475fd2: push   r14
    0x2475fd4: push   rbx
    0x2475fd5: sub    rsp,0x20
    0x2475fd9: mov    r14,rdx
    0x2475fdc: mov    rbx,rdi
    0x2475fdf: lea    r15,[rsp+0x8]
    0x2475fe4: mov    rdi,r15
    0x2475fe7: call   1e4f830 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::Allocator()@plt>
    0x2475fec: lea    rdi,[rsp+0x10]
    0x2475ff1: mov    rsi,r15
    0x2475ff4: call   1e792c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionBuilding> std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> const&)@plt>
    0x2475ff9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2475ffe: test   rdi,rdi
    0x2476001: je     2476026
    0x2476003: mov    rsi,r14
    0x2476006: call   1ef6cd0 <GameEffects::Effects::AdjustCityProductionBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247600b: mov    rax,QWORD PTR [rsp+0x10]
    0x2476010: mov    QWORD PTR [rbx],rax
    0x2476013: mov    rax,QWORD PTR [rsp+0x18]
    0x2476018: mov    QWORD PTR [rbx+0x8],rax
    0x247601c: xorps  xmm0,xmm0
    0x247601f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2476024: jmp    247602c
    0x2476026: xorps  xmm0,xmm0
    0x2476029: movups XMMWORD PTR [rbx],xmm0
    0x247602c: lea    rdi,[rsp+0x10]
    0x2476031: call   1e8c010 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionBuilding>::~shared_ptr()@plt>
    0x2476036: lea    rdi,[rsp+0x8]
    0x247603b: call   1f99060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::~Allocator()@plt>
    0x2476040: mov    rax,rbx
    0x2476043: add    rsp,0x20
    0x2476047: pop    rbx
    0x2476048: pop    r14
    0x247604a: pop    r15
    0x247604c: ret
    0x247604d: mov    rbx,rax
    0x2476050: lea    rdi,[rsp+0x10]
    0x2476055: call   1e8c010 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionBuilding>::~shared_ptr()@plt>
    0x247605a: jmp    247605f
    0x247605c: mov    rbx,rax
    0x247605f: lea    rdi,[rsp+0x8]
    0x2476064: call   1f99060 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::~Allocator()@plt>
    0x2476069: mov    rdi,rbx
    0x247606c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2475fd0";
}
// XP2 pending 0x2476080
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2476080: xor    eax,eax
    0x2476082: cmp    QWORD PTR [rsi],0x0
    0x2476086: sete   al
    0x2476089: lea    eax,[rax+rax*4]
    0x247608c: ret
    */
    throw "TODO: reconstruct 0x2476080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>
// XP2 pending 0x24763b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::EffectFactory() {
    /* XP2 assembly
    0x24763b0: push   r14
    0x24763b2: push   rbx
    0x24763b3: push   rax
    0x24763b4: mov    rbx,rdi
    0x24763b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24763bc: mov    rax,QWORD PTR [rip+0x16a81e5]        # 3b1e5a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>+0xa9100>
    0x24763c3: add    rax,0x10
    0x24763c7: mov    QWORD PTR [rbx],rax
    0x24763ca: lea    rdi,[rip+0x99bc34]        # 2e12005 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x555>
    0x24763d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24763d6: mov    DWORD PTR [rbx+0x8],eax
    0x24763d9: add    rsp,0x8
    0x24763dd: pop    rbx
    0x24763de: pop    r14
    0x24763e0: ret
    0x24763e1: mov    r14,rax
    0x24763e4: mov    rdi,rbx
    0x24763e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24763ec: mov    rdi,r14
    0x24763ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24763b0";
}
// XP2 pending 0x24764d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x24764d0: push   rbx
    0x24764d1: mov    rbx,rdi
    0x24764d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24764d9: mov    rdi,rbx
    0x24764dc: pop    rbx
    0x24764dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24764d0";
}
// XP2 pending 0x24764f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x24764f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24764f3: ret
    */
    throw "TODO: reconstruct 0x24764f0";
}
// XP2 pending 0x2476500
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x2476500: lea    rax,[rip+0x99bafe]        # 2e12005 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x555>
    0x2476507: ret
    */
    throw "TODO: reconstruct 0x2476500";
}
// XP2 pending 0x2476510
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2476510: ret
    */
    throw "TODO: reconstruct 0x2476510";
}
// XP2 pending 0x2476520
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2476520: mov    al,0x1
    0x2476522: ret
    */
    throw "TODO: reconstruct 0x2476520";
}
// XP2 pending 0x2476530
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2476530: push   r15
    0x2476532: push   r14
    0x2476534: push   rbx
    0x2476535: sub    rsp,0x20
    0x2476539: mov    r14,rdx
    0x247653c: mov    rbx,rdi
    0x247653f: lea    r15,[rsp+0x8]
    0x2476544: mov    rdi,r15
    0x2476547: call   1f1eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::Allocator()@plt>
    0x247654c: lea    rdi,[rsp+0x10]
    0x2476551: mov    rsi,r15
    0x2476554: call   1fb1e50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> const&)@plt>
    0x2476559: mov    rdi,QWORD PTR [rsp+0x10]
    0x247655e: test   rdi,rdi
    0x2476561: je     2476586
    0x2476563: mov    rsi,r14
    0x2476566: call   1f81390 <GameEffects::Effects::AdjustCityProductionDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247656b: mov    rax,QWORD PTR [rsp+0x10]
    0x2476570: mov    QWORD PTR [rbx],rax
    0x2476573: mov    rax,QWORD PTR [rsp+0x18]
    0x2476578: mov    QWORD PTR [rbx+0x8],rax
    0x247657c: xorps  xmm0,xmm0
    0x247657f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2476584: jmp    247658c
    0x2476586: xorps  xmm0,xmm0
    0x2476589: movups XMMWORD PTR [rbx],xmm0
    0x247658c: lea    rdi,[rsp+0x10]
    0x2476591: call   1e262c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionDistrict>::~shared_ptr()@plt>
    0x2476596: lea    rdi,[rsp+0x8]
    0x247659b: call   1efd8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::~Allocator()@plt>
    0x24765a0: mov    rax,rbx
    0x24765a3: add    rsp,0x20
    0x24765a7: pop    rbx
    0x24765a8: pop    r14
    0x24765aa: pop    r15
    0x24765ac: ret
    0x24765ad: mov    rbx,rax
    0x24765b0: lea    rdi,[rsp+0x10]
    0x24765b5: call   1e262c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionDistrict>::~shared_ptr()@plt>
    0x24765ba: jmp    24765bf
    0x24765bc: mov    rbx,rax
    0x24765bf: lea    rdi,[rsp+0x8]
    0x24765c4: call   1efd8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::~Allocator()@plt>
    0x24765c9: mov    rdi,rbx
    0x24765cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2476530";
}
// XP2 pending 0x24765e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24765e0: xor    eax,eax
    0x24765e2: cmp    QWORD PTR [rsi],0x0
    0x24765e6: sete   al
    0x24765e9: lea    eax,[rax+rax*4]
    0x24765ec: ret
    */
    throw "TODO: reconstruct 0x24765e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>
// XP2 pending 0x2476910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::EffectFactory() {
    /* XP2 assembly
    0x2476910: push   r14
    0x2476912: push   rbx
    0x2476913: push   rax
    0x2476914: mov    rbx,rdi
    0x2476917: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247691c: mov    rax,QWORD PTR [rip+0x1696de5]        # 3b0d708 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>+0x981a0>
    0x2476923: add    rax,0x10
    0x2476927: mov    QWORD PTR [rbx],rax
    0x247692a: lea    rdi,[rip+0x99b6fb]        # 2e1202c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x57c>
    0x2476931: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2476936: mov    DWORD PTR [rbx+0x8],eax
    0x2476939: add    rsp,0x8
    0x247693d: pop    rbx
    0x247693e: pop    r14
    0x2476940: ret
    0x2476941: mov    r14,rax
    0x2476944: mov    rdi,rbx
    0x2476947: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247694c: mov    rdi,r14
    0x247694f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2476910";
}
// XP2 pending 0x2476a30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::~EffectFactory() {
    /* XP2 assembly
    0x2476a30: push   rbx
    0x2476a31: mov    rbx,rdi
    0x2476a34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2476a39: mov    rdi,rbx
    0x2476a3c: pop    rbx
    0x2476a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2476a30";
}
// XP2 pending 0x2476a50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::GetTypeId() const {
    /* XP2 assembly
    0x2476a50: mov    eax,DWORD PTR [rdi+0x8]
    0x2476a53: ret
    */
    throw "TODO: reconstruct 0x2476a50";
}
// XP2 pending 0x2476a60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::GetTypeName() const {
    /* XP2 assembly
    0x2476a60: lea    rax,[rip+0x99b5c5]        # 2e1202c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x57c>
    0x2476a67: ret
    */
    throw "TODO: reconstruct 0x2476a60";
}
// XP2 pending 0x2476a70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2476a70: ret
    */
    throw "TODO: reconstruct 0x2476a70";
}
// XP2 pending 0x2476a80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2476a80: mov    al,0x1
    0x2476a82: ret
    */
    throw "TODO: reconstruct 0x2476a80";
}
// XP2 pending 0x2476a90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2476a90: push   r15
    0x2476a92: push   r14
    0x2476a94: push   rbx
    0x2476a95: sub    rsp,0x20
    0x2476a99: mov    r14,rdx
    0x2476a9c: mov    rbx,rdi
    0x2476a9f: lea    r15,[rsp+0x8]
    0x2476aa4: mov    rdi,r15
    0x2476aa7: call   1f8b1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>::Allocator()@plt>
    0x2476aac: lea    rdi,[rsp+0x10]
    0x2476ab1: mov    rsi,r15
    0x2476ab4: call   1ea8fa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionUnit> std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> const&)@plt>
    0x2476ab9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2476abe: test   rdi,rdi
    0x2476ac1: je     2476ae6
    0x2476ac3: mov    rsi,r14
    0x2476ac6: call   1f016d0 <GameEffects::Effects::AdjustCityProductionUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2476acb: mov    rax,QWORD PTR [rsp+0x10]
    0x2476ad0: mov    QWORD PTR [rbx],rax
    0x2476ad3: mov    rax,QWORD PTR [rsp+0x18]
    0x2476ad8: mov    QWORD PTR [rbx+0x8],rax
    0x2476adc: xorps  xmm0,xmm0
    0x2476adf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2476ae4: jmp    2476aec
    0x2476ae6: xorps  xmm0,xmm0
    0x2476ae9: movups XMMWORD PTR [rbx],xmm0
    0x2476aec: lea    rdi,[rsp+0x10]
    0x2476af1: call   1f0dc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionUnit>::~shared_ptr()@plt>
    0x2476af6: lea    rdi,[rsp+0x8]
    0x2476afb: call   1f397f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>::~Allocator()@plt>
    0x2476b00: mov    rax,rbx
    0x2476b03: add    rsp,0x20
    0x2476b07: pop    rbx
    0x2476b08: pop    r14
    0x2476b0a: pop    r15
    0x2476b0c: ret
    0x2476b0d: mov    rbx,rax
    0x2476b10: lea    rdi,[rsp+0x10]
    0x2476b15: call   1f0dc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProductionUnit>::~shared_ptr()@plt>
    0x2476b1a: jmp    2476b1f
    0x2476b1c: mov    rbx,rax
    0x2476b1f: lea    rdi,[rsp+0x8]
    0x2476b24: call   1f397f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>::~Allocator()@plt>
    0x2476b29: mov    rdi,rbx
    0x2476b2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2476a90";
}
// XP2 pending 0x2476b40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2476b40: xor    eax,eax
    0x2476b42: cmp    QWORD PTR [rsi],0x0
    0x2476b46: sete   al
    0x2476b49: lea    eax,[rax+rax*4]
    0x2476b4c: ret
    */
    throw "TODO: reconstruct 0x2476b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>
// XP2 pending 0x2476e70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::EffectFactory() {
    /* XP2 assembly
    0x2476e70: push   r14
    0x2476e72: push   rbx
    0x2476e73: push   rax
    0x2476e74: mov    rbx,rdi
    0x2476e77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2476e7c: mov    rax,QWORD PTR [rip+0x169f8e5]        # 3b16768 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>+0xa1140>
    0x2476e83: add    rax,0x10
    0x2476e87: mov    QWORD PTR [rbx],rax
    0x2476e8a: lea    rdi,[rip+0x99b1be]        # 2e1204f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x59f>
    0x2476e91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2476e96: mov    DWORD PTR [rbx+0x8],eax
    0x2476e99: add    rsp,0x8
    0x2476e9d: pop    rbx
    0x2476e9e: pop    r14
    0x2476ea0: ret
    0x2476ea1: mov    r14,rax
    0x2476ea4: mov    rdi,rbx
    0x2476ea7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2476eac: mov    rdi,r14
    0x2476eaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2476e70";
}
// XP2 pending 0x2476f90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::~EffectFactory() {
    /* XP2 assembly
    0x2476f90: push   rbx
    0x2476f91: mov    rbx,rdi
    0x2476f94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2476f99: mov    rdi,rbx
    0x2476f9c: pop    rbx
    0x2476f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2476f90";
}
// XP2 pending 0x2476fb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::GetTypeId() const {
    /* XP2 assembly
    0x2476fb0: mov    eax,DWORD PTR [rdi+0x8]
    0x2476fb3: ret
    */
    throw "TODO: reconstruct 0x2476fb0";
}
// XP2 pending 0x2476fc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::GetTypeName() const {
    /* XP2 assembly
    0x2476fc0: lea    rax,[rip+0x99b088]        # 2e1204f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x59f>
    0x2476fc7: ret
    */
    throw "TODO: reconstruct 0x2476fc0";
}
// XP2 pending 0x2476fd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2476fd0: ret
    */
    throw "TODO: reconstruct 0x2476fd0";
}
// XP2 pending 0x2476fe0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2476fe0: mov    al,0x1
    0x2476fe2: ret
    */
    throw "TODO: reconstruct 0x2476fe0";
}
// XP2 pending 0x2476ff0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2476ff0: push   r15
    0x2476ff2: push   r14
    0x2476ff4: push   rbx
    0x2476ff5: sub    rsp,0x20
    0x2476ff9: mov    r14,rdx
    0x2476ffc: mov    rbx,rdi
    0x2476fff: lea    r15,[rsp+0x8]
    0x2477004: mov    rdi,r15
    0x2477007: call   1ed13d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>::Allocator()@plt>
    0x247700c: lea    rdi,[rsp+0x10]
    0x2477011: mov    rsi,r15
    0x2477014: call   1ec5490 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustCityProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> const&)@plt>
    0x2477019: mov    rdi,QWORD PTR [rsp+0x10]
    0x247701e: test   rdi,rdi
    0x2477021: je     2477046
    0x2477023: mov    rsi,r14
    0x2477026: call   1eff630 <GameEffects::Effects::AdjustCityProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247702b: mov    rax,QWORD PTR [rsp+0x10]
    0x2477030: mov    QWORD PTR [rbx],rax
    0x2477033: mov    rax,QWORD PTR [rsp+0x18]
    0x2477038: mov    QWORD PTR [rbx+0x8],rax
    0x247703c: xorps  xmm0,xmm0
    0x247703f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2477044: jmp    247704c
    0x2477046: xorps  xmm0,xmm0
    0x2477049: movups XMMWORD PTR [rbx],xmm0
    0x247704c: lea    rdi,[rsp+0x10]
    0x2477051: call   1efce20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProperty>::~shared_ptr()@plt>
    0x2477056: lea    rdi,[rsp+0x8]
    0x247705b: call   1e16dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>::~Allocator()@plt>
    0x2477060: mov    rax,rbx
    0x2477063: add    rsp,0x20
    0x2477067: pop    rbx
    0x2477068: pop    r14
    0x247706a: pop    r15
    0x247706c: ret
    0x247706d: mov    rbx,rax
    0x2477070: lea    rdi,[rsp+0x10]
    0x2477075: call   1efce20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityProperty>::~shared_ptr()@plt>
    0x247707a: jmp    247707f
    0x247707c: mov    rbx,rax
    0x247707f: lea    rdi,[rsp+0x8]
    0x2477084: call   1e16dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>::~Allocator()@plt>
    0x2477089: mov    rdi,rbx
    0x247708c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2476ff0";
}
// XP2 pending 0x24770a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24770a0: xor    eax,eax
    0x24770a2: cmp    QWORD PTR [rsi],0x0
    0x24770a6: sete   al
    0x24770a9: lea    eax,[rax+rax*4]
    0x24770ac: ret
    */
    throw "TODO: reconstruct 0x24770a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>
// XP2 pending 0x2477540
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::EffectFactory() {
    /* XP2 assembly
    0x2477540: push   r14
    0x2477542: push   rbx
    0x2477543: push   rax
    0x2477544: mov    rbx,rdi
    0x2477547: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247754c: mov    rax,QWORD PTR [rip+0x169e49d]        # 3b159f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>+0xa0308>
    0x2477553: add    rax,0x10
    0x2477557: mov    QWORD PTR [rbx],rax
    0x247755a: lea    rdi,[rip+0x99ab0a]        # 2e1206b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5bb>
    0x2477561: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2477566: mov    DWORD PTR [rbx+0x8],eax
    0x2477569: add    rsp,0x8
    0x247756d: pop    rbx
    0x247756e: pop    r14
    0x2477570: ret
    0x2477571: mov    r14,rax
    0x2477574: mov    rdi,rbx
    0x2477577: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247757c: mov    rdi,r14
    0x247757f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2477540";
}
// XP2 pending 0x2477660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::~EffectFactory() {
    /* XP2 assembly
    0x2477660: push   rbx
    0x2477661: mov    rbx,rdi
    0x2477664: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2477669: mov    rdi,rbx
    0x247766c: pop    rbx
    0x247766d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2477660";
}
// XP2 pending 0x2477680
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::GetTypeId() const {
    /* XP2 assembly
    0x2477680: mov    eax,DWORD PTR [rdi+0x8]
    0x2477683: ret
    */
    throw "TODO: reconstruct 0x2477680";
}
// XP2 pending 0x2477690
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::GetTypeName() const {
    /* XP2 assembly
    0x2477690: lea    rax,[rip+0x99a9d4]        # 2e1206b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5bb>
    0x2477697: ret
    */
    throw "TODO: reconstruct 0x2477690";
}
// XP2 pending 0x24776a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24776a0: ret
    */
    throw "TODO: reconstruct 0x24776a0";
}
// XP2 pending 0x24776b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24776b0: mov    al,0x1
    0x24776b2: ret
    */
    throw "TODO: reconstruct 0x24776b0";
}
// XP2 pending 0x24776c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24776c0: push   r15
    0x24776c2: push   r14
    0x24776c4: push   rbx
    0x24776c5: sub    rsp,0x20
    0x24776c9: mov    r14,rdx
    0x24776cc: mov    rbx,rdi
    0x24776cf: lea    r15,[rsp+0x8]
    0x24776d4: mov    rdi,r15
    0x24776d7: call   1f4aa50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>::Allocator()@plt>
    0x24776dc: lea    rdi,[rsp+0x10]
    0x24776e1: mov    rsi,r15
    0x24776e4: call   1f4bb90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRangedStrike> std::__1::shared_ptr<GameEffects::Effects::AdjustCityRangedStrike>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> const&)@plt>
    0x24776e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24776ee: test   rdi,rdi
    0x24776f1: je     2477716
    0x24776f3: mov    rsi,r14
    0x24776f6: call   1ea7a80 <GameEffects::Effects::AdjustCityRangedStrike::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24776fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2477700: mov    QWORD PTR [rbx],rax
    0x2477703: mov    rax,QWORD PTR [rsp+0x18]
    0x2477708: mov    QWORD PTR [rbx+0x8],rax
    0x247770c: xorps  xmm0,xmm0
    0x247770f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2477714: jmp    247771c
    0x2477716: xorps  xmm0,xmm0
    0x2477719: movups XMMWORD PTR [rbx],xmm0
    0x247771c: lea    rdi,[rsp+0x10]
    0x2477721: call   1f5e1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRangedStrike>::~shared_ptr()@plt>
    0x2477726: lea    rdi,[rsp+0x8]
    0x247772b: call   1e9fd50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>::~Allocator()@plt>
    0x2477730: mov    rax,rbx
    0x2477733: add    rsp,0x20
    0x2477737: pop    rbx
    0x2477738: pop    r14
    0x247773a: pop    r15
    0x247773c: ret
    0x247773d: mov    rbx,rax
    0x2477740: lea    rdi,[rsp+0x10]
    0x2477745: call   1f5e1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRangedStrike>::~shared_ptr()@plt>
    0x247774a: jmp    247774f
    0x247774c: mov    rbx,rax
    0x247774f: lea    rdi,[rsp+0x8]
    0x2477754: call   1e9fd50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>::~Allocator()@plt>
    0x2477759: mov    rdi,rbx
    0x247775c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24776c0";
}
// XP2 pending 0x2477770
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2477770: xor    eax,eax
    0x2477772: cmp    QWORD PTR [rsi],0x0
    0x2477776: sete   al
    0x2477779: lea    eax,[rax+rax*4]
    0x247777c: ret
    */
    throw "TODO: reconstruct 0x2477770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>
// XP2 pending 0x2477aa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::EffectFactory() {
    /* XP2 assembly
    0x2477aa0: push   r14
    0x2477aa2: push   rbx
    0x2477aa3: push   rax
    0x2477aa4: mov    rbx,rdi
    0x2477aa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2477aac: mov    rax,QWORD PTR [rip+0x16a075d]        # 3b18210 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>+0xa2a68>
    0x2477ab3: add    rax,0x10
    0x2477ab7: mov    QWORD PTR [rbx],rax
    0x2477aba: lea    rdi,[rip+0xa1f9da]        # 2e9749b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d6b>
    0x2477ac1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2477ac6: mov    DWORD PTR [rbx+0x8],eax
    0x2477ac9: add    rsp,0x8
    0x2477acd: pop    rbx
    0x2477ace: pop    r14
    0x2477ad0: ret
    0x2477ad1: mov    r14,rax
    0x2477ad4: mov    rdi,rbx
    0x2477ad7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2477adc: mov    rdi,r14
    0x2477adf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2477aa0";
}
// XP2 pending 0x2477bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::~EffectFactory() {
    /* XP2 assembly
    0x2477bc0: push   rbx
    0x2477bc1: mov    rbx,rdi
    0x2477bc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2477bc9: mov    rdi,rbx
    0x2477bcc: pop    rbx
    0x2477bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2477bc0";
}
// XP2 pending 0x2477be0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::GetTypeId() const {
    /* XP2 assembly
    0x2477be0: mov    eax,DWORD PTR [rdi+0x8]
    0x2477be3: ret
    */
    throw "TODO: reconstruct 0x2477be0";
}
// XP2 pending 0x2477bf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::GetTypeName() const {
    /* XP2 assembly
    0x2477bf0: lea    rax,[rip+0xa1f8a4]        # 2e9749b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d6b>
    0x2477bf7: ret
    */
    throw "TODO: reconstruct 0x2477bf0";
}
// XP2 pending 0x2477c00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2477c00: ret
    */
    throw "TODO: reconstruct 0x2477c00";
}
// XP2 pending 0x2477c10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2477c10: mov    al,0x1
    0x2477c12: ret
    */
    throw "TODO: reconstruct 0x2477c10";
}
// XP2 pending 0x2477c20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2477c20: push   r15
    0x2477c22: push   r14
    0x2477c24: push   rbx
    0x2477c25: sub    rsp,0x20
    0x2477c29: mov    r14,rdx
    0x2477c2c: mov    rbx,rdi
    0x2477c2f: lea    r15,[rsp+0x8]
    0x2477c34: mov    rdi,r15
    0x2477c37: call   1e502b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::Allocator()@plt>
    0x2477c3c: lea    rdi,[rsp+0x10]
    0x2477c41: mov    rsi,r15
    0x2477c44: call   1e55b80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionExtraPromotions> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionExtraPromotions>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> const&)@plt>
    0x2477c49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2477c4e: test   rdi,rdi
    0x2477c51: je     2477c76
    0x2477c53: mov    rsi,r14
    0x2477c56: call   1ee9de0 <GameEffects::Effects::AdjustCityReligionExtraPromotions::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2477c5b: mov    rax,QWORD PTR [rsp+0x10]
    0x2477c60: mov    QWORD PTR [rbx],rax
    0x2477c63: mov    rax,QWORD PTR [rsp+0x18]
    0x2477c68: mov    QWORD PTR [rbx+0x8],rax
    0x2477c6c: xorps  xmm0,xmm0
    0x2477c6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2477c74: jmp    2477c7c
    0x2477c76: xorps  xmm0,xmm0
    0x2477c79: movups XMMWORD PTR [rbx],xmm0
    0x2477c7c: lea    rdi,[rsp+0x10]
    0x2477c81: call   1efd9a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionExtraPromotions>::~shared_ptr()@plt>
    0x2477c86: lea    rdi,[rsp+0x8]
    0x2477c8b: call   1f80f80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::~Allocator()@plt>
    0x2477c90: mov    rax,rbx
    0x2477c93: add    rsp,0x20
    0x2477c97: pop    rbx
    0x2477c98: pop    r14
    0x2477c9a: pop    r15
    0x2477c9c: ret
    0x2477c9d: mov    rbx,rax
    0x2477ca0: lea    rdi,[rsp+0x10]
    0x2477ca5: call   1efd9a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionExtraPromotions>::~shared_ptr()@plt>
    0x2477caa: jmp    2477caf
    0x2477cac: mov    rbx,rax
    0x2477caf: lea    rdi,[rsp+0x8]
    0x2477cb4: call   1f80f80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::~Allocator()@plt>
    0x2477cb9: mov    rdi,rbx
    0x2477cbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2477c20";
}
// XP2 pending 0x2477cd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2477cd0: xor    eax,eax
    0x2477cd2: cmp    QWORD PTR [rsi],0x0
    0x2477cd6: sete   al
    0x2477cd9: lea    eax,[rax+rax*4]
    0x2477cdc: ret
    */
    throw "TODO: reconstruct 0x2477cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>
// XP2 pending 0x257be40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::EffectFactory() {
    /* XP2 assembly
    0x257be40: push   r14
    0x257be42: push   rbx
    0x257be43: push   rax
    0x257be44: mov    rbx,rdi
    0x257be47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257be4c: mov    rax,QWORD PTR [rip+0x1591025]        # 3b0ce78 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>+0x7a550>
    0x257be53: add    rax,0x10
    0x257be57: mov    QWORD PTR [rbx],rax
    0x257be5a: lea    rdi,[rip+0x9220e7]        # 2e9df48 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8818>
    0x257be61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257be66: mov    DWORD PTR [rbx+0x8],eax
    0x257be69: add    rsp,0x8
    0x257be6d: pop    rbx
    0x257be6e: pop    r14
    0x257be70: ret
    0x257be71: mov    r14,rax
    0x257be74: mov    rdi,rbx
    0x257be77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257be7c: mov    rdi,r14
    0x257be7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257be40";
}
// XP2 pending 0x257bf60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::~EffectFactory() {
    /* XP2 assembly
    0x257bf60: push   rbx
    0x257bf61: mov    rbx,rdi
    0x257bf64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257bf69: mov    rdi,rbx
    0x257bf6c: pop    rbx
    0x257bf6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257bf60";
}
// XP2 pending 0x257bf80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::GetTypeId() const {
    /* XP2 assembly
    0x257bf80: mov    eax,DWORD PTR [rdi+0x8]
    0x257bf83: ret
    */
    throw "TODO: reconstruct 0x257bf80";
}
// XP2 pending 0x257bf90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::GetTypeName() const {
    /* XP2 assembly
    0x257bf90: lea    rax,[rip+0x921fb1]        # 2e9df48 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8818>
    0x257bf97: ret
    */
    throw "TODO: reconstruct 0x257bf90";
}
// XP2 pending 0x257bfa0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257bfa0: ret
    */
    throw "TODO: reconstruct 0x257bfa0";
}
// XP2 pending 0x257bfb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257bfb0: mov    al,0x1
    0x257bfb2: ret
    */
    throw "TODO: reconstruct 0x257bfb0";
}
// XP2 pending 0x257bfc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257bfc0: push   r15
    0x257bfc2: push   r14
    0x257bfc4: push   rbx
    0x257bfc5: sub    rsp,0x20
    0x257bfc9: mov    r14,rdx
    0x257bfcc: mov    rbx,rdi
    0x257bfcf: lea    r15,[rsp+0x8]
    0x257bfd4: mov    rdi,r15
    0x257bfd7: call   1e28f70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::Allocator()@plt>
    0x257bfdc: lea    rdi,[rsp+0x10]
    0x257bfe1: mov    rsi,r15
    0x257bfe4: call   1e40a60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnoreCombat> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> const&)@plt>
    0x257bfe9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257bfee: test   rdi,rdi
    0x257bff1: je     257c016
    0x257bff3: mov    rsi,r14
    0x257bff6: call   1e01dd0 <GameEffects::Effects::AdjustCityReligionIgnoreCombat::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257bffb: mov    rax,QWORD PTR [rsp+0x10]
    0x257c000: mov    QWORD PTR [rbx],rax
    0x257c003: mov    rax,QWORD PTR [rsp+0x18]
    0x257c008: mov    QWORD PTR [rbx+0x8],rax
    0x257c00c: xorps  xmm0,xmm0
    0x257c00f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257c014: jmp    257c01c
    0x257c016: xorps  xmm0,xmm0
    0x257c019: movups XMMWORD PTR [rbx],xmm0
    0x257c01c: lea    rdi,[rsp+0x10]
    0x257c021: call   1e723e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::~shared_ptr()@plt>
    0x257c026: lea    rdi,[rsp+0x8]
    0x257c02b: call   1eade70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::~Allocator()@plt>
    0x257c030: mov    rax,rbx
    0x257c033: add    rsp,0x20
    0x257c037: pop    rbx
    0x257c038: pop    r14
    0x257c03a: pop    r15
    0x257c03c: ret
    0x257c03d: mov    rbx,rax
    0x257c040: lea    rdi,[rsp+0x10]
    0x257c045: call   1e723e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::~shared_ptr()@plt>
    0x257c04a: jmp    257c04f
    0x257c04c: mov    rbx,rax
    0x257c04f: lea    rdi,[rsp+0x8]
    0x257c054: call   1eade70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::~Allocator()@plt>
    0x257c059: mov    rdi,rbx
    0x257c05c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257bfc0";
}
// XP2 pending 0x257c070
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257c070: xor    eax,eax
    0x257c072: cmp    QWORD PTR [rsi],0x0
    0x257c076: sete   al
    0x257c079: lea    eax,[rax+rax*4]
    0x257c07c: ret
    */
    throw "TODO: reconstruct 0x257c070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>
// XP2 pending 0x257c3a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::EffectFactory() {
    /* XP2 assembly
    0x257c3a0: push   r14
    0x257c3a2: push   rbx
    0x257c3a3: push   rax
    0x257c3a4: mov    rbx,rdi
    0x257c3a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257c3ac: mov    rax,QWORD PTR [rip+0x159f35d]        # 3b1b710 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>+0x88d28>
    0x257c3b3: add    rax,0x10
    0x257c3b7: mov    QWORD PTR [rbx],rax
    0x257c3ba: lea    rdi,[rip+0x921bb1]        # 2e9df72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8842>
    0x257c3c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257c3c6: mov    DWORD PTR [rbx+0x8],eax
    0x257c3c9: add    rsp,0x8
    0x257c3cd: pop    rbx
    0x257c3ce: pop    r14
    0x257c3d0: ret
    0x257c3d1: mov    r14,rax
    0x257c3d4: mov    rdi,rbx
    0x257c3d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257c3dc: mov    rdi,r14
    0x257c3df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257c3a0";
}
// XP2 pending 0x257c4c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::~EffectFactory() {
    /* XP2 assembly
    0x257c4c0: push   rbx
    0x257c4c1: mov    rbx,rdi
    0x257c4c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257c4c9: mov    rdi,rbx
    0x257c4cc: pop    rbx
    0x257c4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257c4c0";
}
// XP2 pending 0x257c4e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::GetTypeId() const {
    /* XP2 assembly
    0x257c4e0: mov    eax,DWORD PTR [rdi+0x8]
    0x257c4e3: ret
    */
    throw "TODO: reconstruct 0x257c4e0";
}
// XP2 pending 0x257c4f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::GetTypeName() const {
    /* XP2 assembly
    0x257c4f0: lea    rax,[rip+0x921a7b]        # 2e9df72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8842>
    0x257c4f7: ret
    */
    throw "TODO: reconstruct 0x257c4f0";
}
// XP2 pending 0x257c500
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257c500: ret
    */
    throw "TODO: reconstruct 0x257c500";
}
// XP2 pending 0x257c510
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257c510: mov    al,0x1
    0x257c512: ret
    */
    throw "TODO: reconstruct 0x257c510";
}
// XP2 pending 0x257c520
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257c520: push   r15
    0x257c522: push   r14
    0x257c524: push   rbx
    0x257c525: sub    rsp,0x20
    0x257c529: mov    r14,rdx
    0x257c52c: mov    rbx,rdi
    0x257c52f: lea    r15,[rsp+0x8]
    0x257c534: mov    rdi,r15
    0x257c537: call   1f68da0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::Allocator()@plt>
    0x257c53c: lea    rdi,[rsp+0x10]
    0x257c541: mov    rsi,r15
    0x257c544: call   1e42e40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnorePressure> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnorePressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> const&)@plt>
    0x257c549: mov    rdi,QWORD PTR [rsp+0x10]
    0x257c54e: test   rdi,rdi
    0x257c551: je     257c576
    0x257c553: mov    rsi,r14
    0x257c556: call   1f9a340 <GameEffects::Effects::AdjustCityReligionIgnorePressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257c55b: mov    rax,QWORD PTR [rsp+0x10]
    0x257c560: mov    QWORD PTR [rbx],rax
    0x257c563: mov    rax,QWORD PTR [rsp+0x18]
    0x257c568: mov    QWORD PTR [rbx+0x8],rax
    0x257c56c: xorps  xmm0,xmm0
    0x257c56f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257c574: jmp    257c57c
    0x257c576: xorps  xmm0,xmm0
    0x257c579: movups XMMWORD PTR [rbx],xmm0
    0x257c57c: lea    rdi,[rsp+0x10]
    0x257c581: call   1f1fa80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnorePressure>::~shared_ptr()@plt>
    0x257c586: lea    rdi,[rsp+0x8]
    0x257c58b: call   1f39190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::~Allocator()@plt>
    0x257c590: mov    rax,rbx
    0x257c593: add    rsp,0x20
    0x257c597: pop    rbx
    0x257c598: pop    r14
    0x257c59a: pop    r15
    0x257c59c: ret
    0x257c59d: mov    rbx,rax
    0x257c5a0: lea    rdi,[rsp+0x10]
    0x257c5a5: call   1f1fa80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionIgnorePressure>::~shared_ptr()@plt>
    0x257c5aa: jmp    257c5af
    0x257c5ac: mov    rbx,rax
    0x257c5af: lea    rdi,[rsp+0x8]
    0x257c5b4: call   1f39190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::~Allocator()@plt>
    0x257c5b9: mov    rdi,rbx
    0x257c5bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257c520";
}
// XP2 pending 0x257c5d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257c5d0: xor    eax,eax
    0x257c5d2: cmp    QWORD PTR [rsi],0x0
    0x257c5d6: sete   al
    0x257c5d9: lea    eax,[rax+rax*4]
    0x257c5dc: ret
    */
    throw "TODO: reconstruct 0x257c5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>
// XP2 pending 0x2478000
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::EffectFactory() {
    /* XP2 assembly
    0x2478000: push   r14
    0x2478002: push   rbx
    0x2478003: push   rax
    0x2478004: mov    rbx,rdi
    0x2478007: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247800c: mov    rax,QWORD PTR [rip+0x16a404d]        # 3b1c060 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>+0xa67f8>
    0x2478013: add    rax,0x10
    0x2478017: mov    QWORD PTR [rbx],rax
    0x247801a: lea    rdi,[rip+0xa1f4a7]        # 2e974c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d98>
    0x2478021: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2478026: mov    DWORD PTR [rbx+0x8],eax
    0x2478029: add    rsp,0x8
    0x247802d: pop    rbx
    0x247802e: pop    r14
    0x2478030: ret
    0x2478031: mov    r14,rax
    0x2478034: mov    rdi,rbx
    0x2478037: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247803c: mov    rdi,r14
    0x247803f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2478000";
}
// XP2 pending 0x2478120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::~EffectFactory() {
    /* XP2 assembly
    0x2478120: push   rbx
    0x2478121: mov    rbx,rdi
    0x2478124: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2478129: mov    rdi,rbx
    0x247812c: pop    rbx
    0x247812d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2478120";
}
// XP2 pending 0x2478140
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::GetTypeId() const {
    /* XP2 assembly
    0x2478140: mov    eax,DWORD PTR [rdi+0x8]
    0x2478143: ret
    */
    throw "TODO: reconstruct 0x2478140";
}
// XP2 pending 0x2478150
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::GetTypeName() const {
    /* XP2 assembly
    0x2478150: lea    rax,[rip+0xa1f371]        # 2e974c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d98>
    0x2478157: ret
    */
    throw "TODO: reconstruct 0x2478150";
}
// XP2 pending 0x2478160
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2478160: ret
    */
    throw "TODO: reconstruct 0x2478160";
}
// XP2 pending 0x2478170
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2478170: mov    al,0x1
    0x2478172: ret
    */
    throw "TODO: reconstruct 0x2478170";
}
// XP2 pending 0x2478180
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2478180: push   r15
    0x2478182: push   r14
    0x2478184: push   rbx
    0x2478185: sub    rsp,0x20
    0x2478189: mov    r14,rdx
    0x247818c: mov    rbx,rdi
    0x247818f: lea    r15,[rsp+0x8]
    0x2478194: mov    rdi,r15
    0x2478197: call   1ec1cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::Allocator()@plt>
    0x247819c: lea    rdi,[rsp+0x10]
    0x24781a1: mov    rsi,r15
    0x24781a4: call   1eacc60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionOnCapture> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionOnCapture>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> const&)@plt>
    0x24781a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24781ae: test   rdi,rdi
    0x24781b1: je     24781d6
    0x24781b3: mov    rsi,r14
    0x24781b6: call   1efbe70 <GameEffects::Effects::AdjustCityReligionOnCapture::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24781bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24781c0: mov    QWORD PTR [rbx],rax
    0x24781c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24781c8: mov    QWORD PTR [rbx+0x8],rax
    0x24781cc: xorps  xmm0,xmm0
    0x24781cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24781d4: jmp    24781dc
    0x24781d6: xorps  xmm0,xmm0
    0x24781d9: movups XMMWORD PTR [rbx],xmm0
    0x24781dc: lea    rdi,[rsp+0x10]
    0x24781e1: call   1f7c820 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionOnCapture>::~shared_ptr()@plt>
    0x24781e6: lea    rdi,[rsp+0x8]
    0x24781eb: call   1e2c760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::~Allocator()@plt>
    0x24781f0: mov    rax,rbx
    0x24781f3: add    rsp,0x20
    0x24781f7: pop    rbx
    0x24781f8: pop    r14
    0x24781fa: pop    r15
    0x24781fc: ret
    0x24781fd: mov    rbx,rax
    0x2478200: lea    rdi,[rsp+0x10]
    0x2478205: call   1f7c820 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionOnCapture>::~shared_ptr()@plt>
    0x247820a: jmp    247820f
    0x247820c: mov    rbx,rax
    0x247820f: lea    rdi,[rsp+0x8]
    0x2478214: call   1e2c760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::~Allocator()@plt>
    0x2478219: mov    rdi,rbx
    0x247821c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2478180";
}
// XP2 pending 0x2478230
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2478230: xor    eax,eax
    0x2478232: cmp    QWORD PTR [rsi],0x0
    0x2478236: sete   al
    0x2478239: lea    eax,[rax+rax*4]
    0x247823c: ret
    */
    throw "TODO: reconstruct 0x2478230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>
// XP2 pending 0x257c900
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::EffectFactory() {
    /* XP2 assembly
    0x257c900: push   r14
    0x257c902: push   rbx
    0x257c903: push   rax
    0x257c904: mov    rbx,rdi
    0x257c907: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257c90c: mov    rax,QWORD PTR [rip+0x158bfcd]        # 3b088e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>+0x75e38>
    0x257c913: add    rax,0x10
    0x257c917: mov    QWORD PTR [rbx],rax
    0x257c91a: lea    rdi,[rip+0x89576b]        # 2e1208c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5dc>
    0x257c921: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257c926: mov    DWORD PTR [rbx+0x8],eax
    0x257c929: add    rsp,0x8
    0x257c92d: pop    rbx
    0x257c92e: pop    r14
    0x257c930: ret
    0x257c931: mov    r14,rax
    0x257c934: mov    rdi,rbx
    0x257c937: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257c93c: mov    rdi,r14
    0x257c93f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257c900";
}
// XP2 pending 0x257ca20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::~EffectFactory() {
    /* XP2 assembly
    0x257ca20: push   rbx
    0x257ca21: mov    rbx,rdi
    0x257ca24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ca29: mov    rdi,rbx
    0x257ca2c: pop    rbx
    0x257ca2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257ca20";
}
// XP2 pending 0x257ca40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::GetTypeId() const {
    /* XP2 assembly
    0x257ca40: mov    eax,DWORD PTR [rdi+0x8]
    0x257ca43: ret
    */
    throw "TODO: reconstruct 0x257ca40";
}
// XP2 pending 0x257ca50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::GetTypeName() const {
    /* XP2 assembly
    0x257ca50: lea    rax,[rip+0x895635]        # 2e1208c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x5dc>
    0x257ca57: ret
    */
    throw "TODO: reconstruct 0x257ca50";
}
// XP2 pending 0x257ca60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257ca60: ret
    */
    throw "TODO: reconstruct 0x257ca60";
}
// XP2 pending 0x257ca70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257ca70: mov    al,0x1
    0x257ca72: ret
    */
    throw "TODO: reconstruct 0x257ca70";
}
// XP2 pending 0x257ca80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257ca80: push   r15
    0x257ca82: push   r14
    0x257ca84: push   rbx
    0x257ca85: sub    rsp,0x20
    0x257ca89: mov    r14,rdx
    0x257ca8c: mov    rbx,rdi
    0x257ca8f: lea    r15,[rsp+0x8]
    0x257ca94: mov    rdi,r15
    0x257ca97: call   1e11960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>::Allocator()@plt>
    0x257ca9c: lea    rdi,[rsp+0x10]
    0x257caa1: mov    rsi,r15
    0x257caa4: call   1e90a70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> const&)@plt>
    0x257caa9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257caae: test   rdi,rdi
    0x257cab1: je     257cad6
    0x257cab3: mov    rsi,r14
    0x257cab6: call   1f927e0 <GameEffects::Effects::AdjustCityReligionPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257cabb: mov    rax,QWORD PTR [rsp+0x10]
    0x257cac0: mov    QWORD PTR [rbx],rax
    0x257cac3: mov    rax,QWORD PTR [rsp+0x18]
    0x257cac8: mov    QWORD PTR [rbx+0x8],rax
    0x257cacc: xorps  xmm0,xmm0
    0x257cacf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257cad4: jmp    257cadc
    0x257cad6: xorps  xmm0,xmm0
    0x257cad9: movups XMMWORD PTR [rbx],xmm0
    0x257cadc: lea    rdi,[rsp+0x10]
    0x257cae1: call   1e03830 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionPressure>::~shared_ptr()@plt>
    0x257cae6: lea    rdi,[rsp+0x8]
    0x257caeb: call   1f043a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>::~Allocator()@plt>
    0x257caf0: mov    rax,rbx
    0x257caf3: add    rsp,0x20
    0x257caf7: pop    rbx
    0x257caf8: pop    r14
    0x257cafa: pop    r15
    0x257cafc: ret
    0x257cafd: mov    rbx,rax
    0x257cb00: lea    rdi,[rsp+0x10]
    0x257cb05: call   1e03830 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligionPressure>::~shared_ptr()@plt>
    0x257cb0a: jmp    257cb0f
    0x257cb0c: mov    rbx,rax
    0x257cb0f: lea    rdi,[rsp+0x8]
    0x257cb14: call   1f043a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>::~Allocator()@plt>
    0x257cb19: mov    rdi,rbx
    0x257cb1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257ca80";
}
// XP2 pending 0x257cb30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257cb30: xor    eax,eax
    0x257cb32: cmp    QWORD PTR [rsi],0x0
    0x257cb36: sete   al
    0x257cb39: lea    eax,[rax+rax*4]
    0x257cb3c: ret
    */
    throw "TODO: reconstruct 0x257cb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>
// XP2 pending 0x257ce60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x257ce60: push   r14
    0x257ce62: push   rbx
    0x257ce63: push   rax
    0x257ce64: mov    rbx,rdi
    0x257ce67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257ce6c: mov    rax,QWORD PTR [rip+0x15a1135]        # 3b1dfa8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>+0x8b440>
    0x257ce73: add    rax,0x10
    0x257ce77: mov    QWORD PTR [rbx],rax
    0x257ce7a: lea    rdi,[rip+0x92111d]        # 2e9df9e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x886e>
    0x257ce81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257ce86: mov    DWORD PTR [rbx+0x8],eax
    0x257ce89: add    rsp,0x8
    0x257ce8d: pop    rbx
    0x257ce8e: pop    r14
    0x257ce90: ret
    0x257ce91: mov    r14,rax
    0x257ce94: mov    rdi,rbx
    0x257ce97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ce9c: mov    rdi,r14
    0x257ce9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257ce60";
}
// XP2 pending 0x257cf80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x257cf80: push   rbx
    0x257cf81: mov    rbx,rdi
    0x257cf84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257cf89: mov    rdi,rbx
    0x257cf8c: pop    rbx
    0x257cf8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257cf80";
}
// XP2 pending 0x257cfa0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x257cfa0: mov    eax,DWORD PTR [rdi+0x8]
    0x257cfa3: ret
    */
    throw "TODO: reconstruct 0x257cfa0";
}
// XP2 pending 0x257cfb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x257cfb0: lea    rax,[rip+0x920fe7]        # 2e9df9e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x886e>
    0x257cfb7: ret
    */
    throw "TODO: reconstruct 0x257cfb0";
}
// XP2 pending 0x257cfc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257cfc0: ret
    */
    throw "TODO: reconstruct 0x257cfc0";
}
// XP2 pending 0x257cfd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257cfd0: mov    al,0x1
    0x257cfd2: ret
    */
    throw "TODO: reconstruct 0x257cfd0";
}
// XP2 pending 0x257cfe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257cfe0: push   r15
    0x257cfe2: push   r14
    0x257cfe4: push   rbx
    0x257cfe5: sub    rsp,0x20
    0x257cfe9: mov    r14,rdx
    0x257cfec: mov    rbx,rdi
    0x257cfef: lea    r15,[rsp+0x8]
    0x257cff4: mov    rdi,r15
    0x257cff7: call   1eebb50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::Allocator()@plt>
    0x257cffc: lea    rdi,[rsp+0x10]
    0x257d001: mov    rsi,r15
    0x257d004: call   1e4c2c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> const&)@plt>
    0x257d009: mov    rdi,QWORD PTR [rsp+0x10]
    0x257d00e: test   rdi,rdi
    0x257d011: je     257d036
    0x257d013: mov    rsi,r14
    0x257d016: call   1e7e2b0 <GameEffects::Effects::AdjustCityReligiousCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257d01b: mov    rax,QWORD PTR [rsp+0x10]
    0x257d020: mov    QWORD PTR [rbx],rax
    0x257d023: mov    rax,QWORD PTR [rsp+0x18]
    0x257d028: mov    QWORD PTR [rbx+0x8],rax
    0x257d02c: xorps  xmm0,xmm0
    0x257d02f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257d034: jmp    257d03c
    0x257d036: xorps  xmm0,xmm0
    0x257d039: movups XMMWORD PTR [rbx],xmm0
    0x257d03c: lea    rdi,[rsp+0x10]
    0x257d041: call   1f01940 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousCombatBonus>::~shared_ptr()@plt>
    0x257d046: lea    rdi,[rsp+0x8]
    0x257d04b: call   1ec9080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::~Allocator()@plt>
    0x257d050: mov    rax,rbx
    0x257d053: add    rsp,0x20
    0x257d057: pop    rbx
    0x257d058: pop    r14
    0x257d05a: pop    r15
    0x257d05c: ret
    0x257d05d: mov    rbx,rax
    0x257d060: lea    rdi,[rsp+0x10]
    0x257d065: call   1f01940 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousCombatBonus>::~shared_ptr()@plt>
    0x257d06a: jmp    257d06f
    0x257d06c: mov    rbx,rax
    0x257d06f: lea    rdi,[rsp+0x8]
    0x257d074: call   1ec9080 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::~Allocator()@plt>
    0x257d079: mov    rdi,rbx
    0x257d07c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257cfe0";
}
// XP2 pending 0x257d090
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257d090: xor    eax,eax
    0x257d092: cmp    QWORD PTR [rsi],0x0
    0x257d096: sete   al
    0x257d099: lea    eax,[rax+rax*4]
    0x257d09c: ret
    */
    throw "TODO: reconstruct 0x257d090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>
// XP2 pending 0x257d3c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::EffectFactory() {
    /* XP2 assembly
    0x257d3c0: push   r14
    0x257d3c2: push   rbx
    0x257d3c3: push   rax
    0x257d3c4: mov    rbx,rdi
    0x257d3c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257d3cc: mov    rax,QWORD PTR [rip+0x1593415]        # 3b107e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>+0x7dbc0>
    0x257d3d3: add    rax,0x10
    0x257d3d7: mov    QWORD PTR [rbx],rax
    0x257d3da: lea    rdi,[rip+0x920be7]        # 2e9dfc8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8898>
    0x257d3e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257d3e6: mov    DWORD PTR [rbx+0x8],eax
    0x257d3e9: add    rsp,0x8
    0x257d3ed: pop    rbx
    0x257d3ee: pop    r14
    0x257d3f0: ret
    0x257d3f1: mov    r14,rax
    0x257d3f4: mov    rdi,rbx
    0x257d3f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257d3fc: mov    rdi,r14
    0x257d3ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257d3c0";
}
// XP2 pending 0x257d4e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::~EffectFactory() {
    /* XP2 assembly
    0x257d4e0: push   rbx
    0x257d4e1: mov    rbx,rdi
    0x257d4e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257d4e9: mov    rdi,rbx
    0x257d4ec: pop    rbx
    0x257d4ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257d4e0";
}
// XP2 pending 0x257d500
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::GetTypeId() const {
    /* XP2 assembly
    0x257d500: mov    eax,DWORD PTR [rdi+0x8]
    0x257d503: ret
    */
    throw "TODO: reconstruct 0x257d500";
}
// XP2 pending 0x257d510
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::GetTypeName() const {
    /* XP2 assembly
    0x257d510: lea    rax,[rip+0x920ab1]        # 2e9dfc8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8898>
    0x257d517: ret
    */
    throw "TODO: reconstruct 0x257d510";
}
// XP2 pending 0x257d520
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257d520: ret
    */
    throw "TODO: reconstruct 0x257d520";
}
// XP2 pending 0x257d530
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257d530: mov    al,0x1
    0x257d532: ret
    */
    throw "TODO: reconstruct 0x257d530";
}
// XP2 pending 0x257d540
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257d540: push   r15
    0x257d542: push   r14
    0x257d544: push   rbx
    0x257d545: sub    rsp,0x20
    0x257d549: mov    r14,rdx
    0x257d54c: mov    rbx,rdi
    0x257d54f: lea    r15,[rsp+0x8]
    0x257d554: mov    rdi,r15
    0x257d557: call   1faed70 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::Allocator()@plt>
    0x257d55c: lea    rdi,[rsp+0x10]
    0x257d561: mov    rsi,r15
    0x257d564: call   1f43b00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousHeal> std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousHeal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> const&)@plt>
    0x257d569: mov    rdi,QWORD PTR [rsp+0x10]
    0x257d56e: test   rdi,rdi
    0x257d571: je     257d596
    0x257d573: mov    rsi,r14
    0x257d576: call   1e16950 <GameEffects::Effects::AdjustCityReligiousHeal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257d57b: mov    rax,QWORD PTR [rsp+0x10]
    0x257d580: mov    QWORD PTR [rbx],rax
    0x257d583: mov    rax,QWORD PTR [rsp+0x18]
    0x257d588: mov    QWORD PTR [rbx+0x8],rax
    0x257d58c: xorps  xmm0,xmm0
    0x257d58f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257d594: jmp    257d59c
    0x257d596: xorps  xmm0,xmm0
    0x257d599: movups XMMWORD PTR [rbx],xmm0
    0x257d59c: lea    rdi,[rsp+0x10]
    0x257d5a1: call   1f4b030 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousHeal>::~shared_ptr()@plt>
    0x257d5a6: lea    rdi,[rsp+0x8]
    0x257d5ab: call   1e482b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::~Allocator()@plt>
    0x257d5b0: mov    rax,rbx
    0x257d5b3: add    rsp,0x20
    0x257d5b7: pop    rbx
    0x257d5b8: pop    r14
    0x257d5ba: pop    r15
    0x257d5bc: ret
    0x257d5bd: mov    rbx,rax
    0x257d5c0: lea    rdi,[rsp+0x10]
    0x257d5c5: call   1f4b030 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityReligiousHeal>::~shared_ptr()@plt>
    0x257d5ca: jmp    257d5cf
    0x257d5cc: mov    rbx,rax
    0x257d5cf: lea    rdi,[rsp+0x8]
    0x257d5d4: call   1e482b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::~Allocator()@plt>
    0x257d5d9: mov    rdi,rbx
    0x257d5dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257d540";
}
// XP2 pending 0x257d5f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257d5f0: xor    eax,eax
    0x257d5f2: cmp    QWORD PTR [rsi],0x0
    0x257d5f6: sete   al
    0x257d5f9: lea    eax,[rax+rax*4]
    0x257d5fc: ret
    */
    throw "TODO: reconstruct 0x257d5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>
// XP2 pending 0x25ed070
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::EffectFactory() {
    /* XP2 assembly
    0x25ed070: push   r14
    0x25ed072: push   rbx
    0x25ed073: push   rax
    0x25ed074: mov    rbx,rdi
    0x25ed077: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ed07c: mov    rax,QWORD PTR [rip+0x151f125]        # 3b0c1a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>+0x6d630>
    0x25ed083: add    rax,0x10
    0x25ed087: mov    QWORD PTR [rbx],rax
    0x25ed08a: lea    rdi,[rip+0x8b5320]        # 2ea23b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc81>
    0x25ed091: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ed096: mov    DWORD PTR [rbx+0x8],eax
    0x25ed099: add    rsp,0x8
    0x25ed09d: pop    rbx
    0x25ed09e: pop    r14
    0x25ed0a0: ret
    0x25ed0a1: mov    r14,rax
    0x25ed0a4: mov    rdi,rbx
    0x25ed0a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ed0ac: mov    rdi,r14
    0x25ed0af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ed070";
}
// XP2 pending 0x25ed190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::~EffectFactory() {
    /* XP2 assembly
    0x25ed190: push   rbx
    0x25ed191: mov    rbx,rdi
    0x25ed194: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ed199: mov    rdi,rbx
    0x25ed19c: pop    rbx
    0x25ed19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ed190";
}
// XP2 pending 0x25ed1b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::GetTypeId() const {
    /* XP2 assembly
    0x25ed1b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ed1b3: ret
    */
    throw "TODO: reconstruct 0x25ed1b0";
}
// XP2 pending 0x25ed1c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::GetTypeName() const {
    /* XP2 assembly
    0x25ed1c0: lea    rax,[rip+0x8b51ea]        # 2ea23b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc81>
    0x25ed1c7: ret
    */
    throw "TODO: reconstruct 0x25ed1c0";
}
// XP2 pending 0x25ed1d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ed1d0: ret
    */
    throw "TODO: reconstruct 0x25ed1d0";
}
// XP2 pending 0x25ed1e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ed1e0: mov    al,0x1
    0x25ed1e2: ret
    */
    throw "TODO: reconstruct 0x25ed1e0";
}
// XP2 pending 0x25ed1f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ed1f0: push   r15
    0x25ed1f2: push   r14
    0x25ed1f4: push   rbx
    0x25ed1f5: sub    rsp,0x20
    0x25ed1f9: mov    r14,rdx
    0x25ed1fc: mov    rbx,rdi
    0x25ed1ff: lea    r15,[rsp+0x8]
    0x25ed204: mov    rdi,r15
    0x25ed207: call   1f9c900 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>::Allocator()@plt>
    0x25ed20c: lea    rdi,[rsp+0x10]
    0x25ed211: mov    rsi,r15
    0x25ed214: call   1f00c40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRequiredPower> std::__1::shared_ptr<GameEffects::Effects::AdjustCityRequiredPower>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> const&)@plt>
    0x25ed219: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ed21e: test   rdi,rdi
    0x25ed221: je     25ed246
    0x25ed223: mov    rsi,r14
    0x25ed226: call   1ec40a0 <GameEffects::Effects::AdjustCityRequiredPower::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ed22b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ed230: mov    QWORD PTR [rbx],rax
    0x25ed233: mov    rax,QWORD PTR [rsp+0x18]
    0x25ed238: mov    QWORD PTR [rbx+0x8],rax
    0x25ed23c: xorps  xmm0,xmm0
    0x25ed23f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ed244: jmp    25ed24c
    0x25ed246: xorps  xmm0,xmm0
    0x25ed249: movups XMMWORD PTR [rbx],xmm0
    0x25ed24c: lea    rdi,[rsp+0x10]
    0x25ed251: call   1e7a3f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRequiredPower>::~shared_ptr()@plt>
    0x25ed256: lea    rdi,[rsp+0x8]
    0x25ed25b: call   1e72ac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>::~Allocator()@plt>
    0x25ed260: mov    rax,rbx
    0x25ed263: add    rsp,0x20
    0x25ed267: pop    rbx
    0x25ed268: pop    r14
    0x25ed26a: pop    r15
    0x25ed26c: ret
    0x25ed26d: mov    rbx,rax
    0x25ed270: lea    rdi,[rsp+0x10]
    0x25ed275: call   1e7a3f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityRequiredPower>::~shared_ptr()@plt>
    0x25ed27a: jmp    25ed27f
    0x25ed27c: mov    rbx,rax
    0x25ed27f: lea    rdi,[rsp+0x8]
    0x25ed284: call   1e72ac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>::~Allocator()@plt>
    0x25ed289: mov    rdi,rbx
    0x25ed28c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ed1f0";
}
// XP2 pending 0x25ed2a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRequiredPower>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ed2a0: xor    eax,eax
    0x25ed2a2: cmp    QWORD PTR [rsi],0x0
    0x25ed2a6: sete   al
    0x25ed2a9: lea    eax,[rax+rax*4]
    0x25ed2ac: ret
    */
    throw "TODO: reconstruct 0x25ed2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>
// XP2 pending 0x257d920
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::EffectFactory() {
    /* XP2 assembly
    0x257d920: push   r14
    0x257d922: push   rbx
    0x257d923: push   rax
    0x257d924: mov    rbx,rdi
    0x257d927: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257d92c: mov    rax,QWORD PTR [rip+0x159072d]        # 3b0e060 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>+0x7b378>
    0x257d933: add    rax,0x10
    0x257d937: mov    QWORD PTR [rbx],rax
    0x257d93a: lea    rdi,[rip+0x9206a9]        # 2e9dfea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88ba>
    0x257d941: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257d946: mov    DWORD PTR [rbx+0x8],eax
    0x257d949: add    rsp,0x8
    0x257d94d: pop    rbx
    0x257d94e: pop    r14
    0x257d950: ret
    0x257d951: mov    r14,rax
    0x257d954: mov    rdi,rbx
    0x257d957: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257d95c: mov    rdi,r14
    0x257d95f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257d920";
}
// XP2 pending 0x257da40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::~EffectFactory() {
    /* XP2 assembly
    0x257da40: push   rbx
    0x257da41: mov    rbx,rdi
    0x257da44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257da49: mov    rdi,rbx
    0x257da4c: pop    rbx
    0x257da4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257da40";
}
// XP2 pending 0x257da60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::GetTypeId() const {
    /* XP2 assembly
    0x257da60: mov    eax,DWORD PTR [rdi+0x8]
    0x257da63: ret
    */
    throw "TODO: reconstruct 0x257da60";
}
// XP2 pending 0x257da70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::GetTypeName() const {
    /* XP2 assembly
    0x257da70: lea    rax,[rip+0x920573]        # 2e9dfea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88ba>
    0x257da77: ret
    */
    throw "TODO: reconstruct 0x257da70";
}
// XP2 pending 0x257da80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257da80: ret
    */
    throw "TODO: reconstruct 0x257da80";
}
// XP2 pending 0x257da90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257da90: mov    al,0x1
    0x257da92: ret
    */
    throw "TODO: reconstruct 0x257da90";
}
// XP2 pending 0x257daa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257daa0: push   r15
    0x257daa2: push   r14
    0x257daa4: push   rbx
    0x257daa5: sub    rsp,0x20
    0x257daa9: mov    r14,rdx
    0x257daac: mov    rbx,rdi
    0x257daaf: lea    r15,[rsp+0x8]
    0x257dab4: mov    rdi,r15
    0x257dab7: call   1fa6530 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::Allocator()@plt>
    0x257dabc: lea    rdi,[rsp+0x10]
    0x257dac1: mov    rsi,r15
    0x257dac4: call   1e88220 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityResourceHarvestBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCityResourceHarvestBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> const&)@plt>
    0x257dac9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257dace: test   rdi,rdi
    0x257dad1: je     257daf6
    0x257dad3: mov    rsi,r14
    0x257dad6: call   1ee7da0 <GameEffects::Effects::AdjustCityResourceHarvestBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257dadb: mov    rax,QWORD PTR [rsp+0x10]
    0x257dae0: mov    QWORD PTR [rbx],rax
    0x257dae3: mov    rax,QWORD PTR [rsp+0x18]
    0x257dae8: mov    QWORD PTR [rbx+0x8],rax
    0x257daec: xorps  xmm0,xmm0
    0x257daef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257daf4: jmp    257dafc
    0x257daf6: xorps  xmm0,xmm0
    0x257daf9: movups XMMWORD PTR [rbx],xmm0
    0x257dafc: lea    rdi,[rsp+0x10]
    0x257db01: call   1e04220 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityResourceHarvestBonus>::~shared_ptr()@plt>
    0x257db06: lea    rdi,[rsp+0x8]
    0x257db0b: call   1e730b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::~Allocator()@plt>
    0x257db10: mov    rax,rbx
    0x257db13: add    rsp,0x20
    0x257db17: pop    rbx
    0x257db18: pop    r14
    0x257db1a: pop    r15
    0x257db1c: ret
    0x257db1d: mov    rbx,rax
    0x257db20: lea    rdi,[rsp+0x10]
    0x257db25: call   1e04220 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityResourceHarvestBonus>::~shared_ptr()@plt>
    0x257db2a: jmp    257db2f
    0x257db2c: mov    rbx,rax
    0x257db2f: lea    rdi,[rsp+0x8]
    0x257db34: call   1e730b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::~Allocator()@plt>
    0x257db39: mov    rdi,rbx
    0x257db3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257daa0";
}
// XP2 pending 0x257db50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257db50: xor    eax,eax
    0x257db52: cmp    QWORD PTR [rsi],0x0
    0x257db56: sete   al
    0x257db59: lea    eax,[rax+rax*4]
    0x257db5c: ret
    */
    throw "TODO: reconstruct 0x257db50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>
// XP2 pending 0x257de80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::EffectFactory() {
    /* XP2 assembly
    0x257de80: push   r14
    0x257de82: push   rbx
    0x257de83: push   rax
    0x257de84: mov    rbx,rdi
    0x257de87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257de8c: mov    rax,QWORD PTR [rip+0x15a06bd]        # 3b1e550 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>+0x8b7a8>
    0x257de93: add    rax,0x10
    0x257de97: mov    QWORD PTR [rbx],rax
    0x257de9a: lea    rdi,[rip+0x920173]        # 2e9e014 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88e4>
    0x257dea1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257dea6: mov    DWORD PTR [rbx+0x8],eax
    0x257dea9: add    rsp,0x8
    0x257dead: pop    rbx
    0x257deae: pop    r14
    0x257deb0: ret
    0x257deb1: mov    r14,rax
    0x257deb4: mov    rdi,rbx
    0x257deb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257debc: mov    rdi,r14
    0x257debf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257de80";
}
// XP2 pending 0x257dfa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::~EffectFactory() {
    /* XP2 assembly
    0x257dfa0: push   rbx
    0x257dfa1: mov    rbx,rdi
    0x257dfa4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257dfa9: mov    rdi,rbx
    0x257dfac: pop    rbx
    0x257dfad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257dfa0";
}
// XP2 pending 0x257dfc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::GetTypeId() const {
    /* XP2 assembly
    0x257dfc0: mov    eax,DWORD PTR [rdi+0x8]
    0x257dfc3: ret
    */
    throw "TODO: reconstruct 0x257dfc0";
}
// XP2 pending 0x257dfd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::GetTypeName() const {
    /* XP2 assembly
    0x257dfd0: lea    rax,[rip+0x92003d]        # 2e9e014 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88e4>
    0x257dfd7: ret
    */
    throw "TODO: reconstruct 0x257dfd0";
}
// XP2 pending 0x257dfe0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257dfe0: ret
    */
    throw "TODO: reconstruct 0x257dfe0";
}
// XP2 pending 0x257dff0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257dff0: mov    al,0x1
    0x257dff2: ret
    */
    throw "TODO: reconstruct 0x257dff0";
}
// XP2 pending 0x257e000
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257e000: push   r15
    0x257e002: push   r14
    0x257e004: push   rbx
    0x257e005: sub    rsp,0x20
    0x257e009: mov    r14,rdx
    0x257e00c: mov    rbx,rdi
    0x257e00f: lea    r15,[rsp+0x8]
    0x257e014: mov    rdi,r15
    0x257e017: call   1e63a60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::Allocator()@plt>
    0x257e01c: lea    rdi,[rsp+0x10]
    0x257e021: mov    rsi,r15
    0x257e024: call   1ed11a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySettlerConsumePop> std::__1::shared_ptr<GameEffects::Effects::AdjustCitySettlerConsumePop>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> const&)@plt>
    0x257e029: mov    rdi,QWORD PTR [rsp+0x10]
    0x257e02e: test   rdi,rdi
    0x257e031: je     257e056
    0x257e033: mov    rsi,r14
    0x257e036: call   1f8c3b0 <GameEffects::Effects::AdjustCitySettlerConsumePop::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257e03b: mov    rax,QWORD PTR [rsp+0x10]
    0x257e040: mov    QWORD PTR [rbx],rax
    0x257e043: mov    rax,QWORD PTR [rsp+0x18]
    0x257e048: mov    QWORD PTR [rbx+0x8],rax
    0x257e04c: xorps  xmm0,xmm0
    0x257e04f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257e054: jmp    257e05c
    0x257e056: xorps  xmm0,xmm0
    0x257e059: movups XMMWORD PTR [rbx],xmm0
    0x257e05c: lea    rdi,[rsp+0x10]
    0x257e061: call   1e8fe90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySettlerConsumePop>::~shared_ptr()@plt>
    0x257e066: lea    rdi,[rsp+0x8]
    0x257e06b: call   1f62190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::~Allocator()@plt>
    0x257e070: mov    rax,rbx
    0x257e073: add    rsp,0x20
    0x257e077: pop    rbx
    0x257e078: pop    r14
    0x257e07a: pop    r15
    0x257e07c: ret
    0x257e07d: mov    rbx,rax
    0x257e080: lea    rdi,[rsp+0x10]
    0x257e085: call   1e8fe90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySettlerConsumePop>::~shared_ptr()@plt>
    0x257e08a: jmp    257e08f
    0x257e08c: mov    rbx,rax
    0x257e08f: lea    rdi,[rsp+0x8]
    0x257e094: call   1f62190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::~Allocator()@plt>
    0x257e099: mov    rdi,rbx
    0x257e09c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257e000";
}
// XP2 pending 0x257e0b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257e0b0: xor    eax,eax
    0x257e0b2: cmp    QWORD PTR [rsi],0x0
    0x257e0b6: sete   al
    0x257e0b9: lea    eax,[rax+rax*4]
    0x257e0bc: ret
    */
    throw "TODO: reconstruct 0x257e0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>
// XP2 pending 0x257e3e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::EffectFactory() {
    /* XP2 assembly
    0x257e3e0: push   r14
    0x257e3e2: push   rbx
    0x257e3e3: push   rax
    0x257e3e4: mov    rbx,rdi
    0x257e3e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257e3ec: mov    rax,QWORD PTR [rip+0x158ffad]        # 3b0e3a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>+0x7b538>
    0x257e3f3: add    rax,0x10
    0x257e3f7: mov    QWORD PTR [rbx],rax
    0x257e3fa: lea    rdi,[rip+0x893cb0]        # 2e120b1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x601>
    0x257e401: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257e406: mov    DWORD PTR [rbx+0x8],eax
    0x257e409: add    rsp,0x8
    0x257e40d: pop    rbx
    0x257e40e: pop    r14
    0x257e410: ret
    0x257e411: mov    r14,rax
    0x257e414: mov    rdi,rbx
    0x257e417: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257e41c: mov    rdi,r14
    0x257e41f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257e3e0";
}
// XP2 pending 0x257e500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::~EffectFactory() {
    /* XP2 assembly
    0x257e500: push   rbx
    0x257e501: mov    rbx,rdi
    0x257e504: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257e509: mov    rdi,rbx
    0x257e50c: pop    rbx
    0x257e50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257e500";
}
// XP2 pending 0x257e520
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::GetTypeId() const {
    /* XP2 assembly
    0x257e520: mov    eax,DWORD PTR [rdi+0x8]
    0x257e523: ret
    */
    throw "TODO: reconstruct 0x257e520";
}
// XP2 pending 0x257e530
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::GetTypeName() const {
    /* XP2 assembly
    0x257e530: lea    rax,[rip+0x893b7a]        # 2e120b1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x601>
    0x257e537: ret
    */
    throw "TODO: reconstruct 0x257e530";
}
// XP2 pending 0x257e540
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257e540: ret
    */
    throw "TODO: reconstruct 0x257e540";
}
// XP2 pending 0x257e550
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257e550: mov    al,0x1
    0x257e552: ret
    */
    throw "TODO: reconstruct 0x257e550";
}
// XP2 pending 0x257e560
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257e560: push   r15
    0x257e562: push   r14
    0x257e564: push   rbx
    0x257e565: sub    rsp,0x20
    0x257e569: mov    r14,rdx
    0x257e56c: mov    rbx,rdi
    0x257e56f: lea    r15,[rsp+0x8]
    0x257e574: mov    rdi,r15
    0x257e577: call   1f7d050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::Allocator()@plt>
    0x257e57c: lea    rdi,[rsp+0x10]
    0x257e581: mov    rsi,r15
    0x257e584: call   1e76870 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySiegeProtection> std::__1::shared_ptr<GameEffects::Effects::AdjustCitySiegeProtection>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> const&)@plt>
    0x257e589: mov    rdi,QWORD PTR [rsp+0x10]
    0x257e58e: test   rdi,rdi
    0x257e591: je     257e5b6
    0x257e593: mov    rsi,r14
    0x257e596: call   1f56580 <GameEffects::Effects::AdjustCitySiegeProtection::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257e59b: mov    rax,QWORD PTR [rsp+0x10]
    0x257e5a0: mov    QWORD PTR [rbx],rax
    0x257e5a3: mov    rax,QWORD PTR [rsp+0x18]
    0x257e5a8: mov    QWORD PTR [rbx+0x8],rax
    0x257e5ac: xorps  xmm0,xmm0
    0x257e5af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257e5b4: jmp    257e5bc
    0x257e5b6: xorps  xmm0,xmm0
    0x257e5b9: movups XMMWORD PTR [rbx],xmm0
    0x257e5bc: lea    rdi,[rsp+0x10]
    0x257e5c1: call   1eac700 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySiegeProtection>::~shared_ptr()@plt>
    0x257e5c6: lea    rdi,[rsp+0x8]
    0x257e5cb: call   1e6f190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::~Allocator()@plt>
    0x257e5d0: mov    rax,rbx
    0x257e5d3: add    rsp,0x20
    0x257e5d7: pop    rbx
    0x257e5d8: pop    r14
    0x257e5da: pop    r15
    0x257e5dc: ret
    0x257e5dd: mov    rbx,rax
    0x257e5e0: lea    rdi,[rsp+0x10]
    0x257e5e5: call   1eac700 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySiegeProtection>::~shared_ptr()@plt>
    0x257e5ea: jmp    257e5ef
    0x257e5ec: mov    rbx,rax
    0x257e5ef: lea    rdi,[rsp+0x8]
    0x257e5f4: call   1e6f190 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::~Allocator()@plt>
    0x257e5f9: mov    rdi,rbx
    0x257e5fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257e560";
}
// XP2 pending 0x257e610
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySiegeProtection>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257e610: xor    eax,eax
    0x257e612: cmp    QWORD PTR [rsi],0x0
    0x257e616: sete   al
    0x257e619: lea    eax,[rax+rax*4]
    0x257e61c: ret
    */
    throw "TODO: reconstruct 0x257e610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>
// XP2 pending 0x2478560
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::EffectFactory() {
    /* XP2 assembly
    0x2478560: push   r14
    0x2478562: push   rbx
    0x2478563: push   rax
    0x2478564: mov    rbx,rdi
    0x2478567: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247856c: mov    rax,QWORD PTR [rip+0x16a5c6d]        # 3b1e1e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>+0xa88b8>
    0x2478573: add    rax,0x10
    0x2478577: mov    QWORD PTR [rbx],rax
    0x247857a: lea    rdi,[rip+0x999b54]        # 2e120d5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x625>
    0x2478581: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2478586: mov    DWORD PTR [rbx+0x8],eax
    0x2478589: add    rsp,0x8
    0x247858d: pop    rbx
    0x247858e: pop    r14
    0x2478590: ret
    0x2478591: mov    r14,rax
    0x2478594: mov    rdi,rbx
    0x2478597: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247859c: mov    rdi,r14
    0x247859f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2478560";
}
// XP2 pending 0x2478680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2478680: push   rbx
    0x2478681: mov    rbx,rdi
    0x2478684: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2478689: mov    rdi,rbx
    0x247868c: pop    rbx
    0x247868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2478680";
}
// XP2 pending 0x24786a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::GetTypeId() const {
    /* XP2 assembly
    0x24786a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24786a3: ret
    */
    throw "TODO: reconstruct 0x24786a0";
}
// XP2 pending 0x24786b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::GetTypeName() const {
    /* XP2 assembly
    0x24786b0: lea    rax,[rip+0x999a1e]        # 2e120d5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x625>
    0x24786b7: ret
    */
    throw "TODO: reconstruct 0x24786b0";
}
// XP2 pending 0x24786c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24786c0: ret
    */
    throw "TODO: reconstruct 0x24786c0";
}
// XP2 pending 0x24786d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24786d0: mov    al,0x1
    0x24786d2: ret
    */
    throw "TODO: reconstruct 0x24786d0";
}
// XP2 pending 0x24786e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24786e0: push   r15
    0x24786e2: push   r14
    0x24786e4: push   rbx
    0x24786e5: sub    rsp,0x20
    0x24786e9: mov    r14,rdx
    0x24786ec: mov    rbx,rdi
    0x24786ef: lea    r15,[rsp+0x8]
    0x24786f4: mov    rdi,r15
    0x24786f7: call   1f6f140 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>::Allocator()@plt>
    0x24786fc: lea    rdi,[rsp+0x10]
    0x2478701: mov    rsi,r15
    0x2478704: call   1f339d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySpyBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCitySpyBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> const&)@plt>
    0x2478709: mov    rdi,QWORD PTR [rsp+0x10]
    0x247870e: test   rdi,rdi
    0x2478711: je     2478736
    0x2478713: mov    rsi,r14
    0x2478716: call   1efe820 <GameEffects::Effects::AdjustCitySpyBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247871b: mov    rax,QWORD PTR [rsp+0x10]
    0x2478720: mov    QWORD PTR [rbx],rax
    0x2478723: mov    rax,QWORD PTR [rsp+0x18]
    0x2478728: mov    QWORD PTR [rbx+0x8],rax
    0x247872c: xorps  xmm0,xmm0
    0x247872f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2478734: jmp    247873c
    0x2478736: xorps  xmm0,xmm0
    0x2478739: movups XMMWORD PTR [rbx],xmm0
    0x247873c: lea    rdi,[rsp+0x10]
    0x2478741: call   1e75f00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySpyBonus>::~shared_ptr()@plt>
    0x2478746: lea    rdi,[rsp+0x8]
    0x247874b: call   1e368b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>::~Allocator()@plt>
    0x2478750: mov    rax,rbx
    0x2478753: add    rsp,0x20
    0x2478757: pop    rbx
    0x2478758: pop    r14
    0x247875a: pop    r15
    0x247875c: ret
    0x247875d: mov    rbx,rax
    0x2478760: lea    rdi,[rsp+0x10]
    0x2478765: call   1e75f00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitySpyBonus>::~shared_ptr()@plt>
    0x247876a: jmp    247876f
    0x247876c: mov    rbx,rax
    0x247876f: lea    rdi,[rsp+0x8]
    0x2478774: call   1e368b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>::~Allocator()@plt>
    0x2478779: mov    rdi,rbx
    0x247877c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24786e0";
}
// XP2 pending 0x2478790
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2478790: xor    eax,eax
    0x2478792: cmp    QWORD PTR [rsi],0x0
    0x2478796: sete   al
    0x2478799: lea    eax,[rax+rax*4]
    0x247879c: ret
    */
    throw "TODO: reconstruct 0x2478790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>
// XP2 pending 0x2478ac0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::EffectFactory() {
    /* XP2 assembly
    0x2478ac0: push   r14
    0x2478ac2: push   rbx
    0x2478ac3: push   rax
    0x2478ac4: mov    rbx,rdi
    0x2478ac7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2478acc: mov    rax,QWORD PTR [rip+0x1696895]        # 3b0f368 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>+0x99980>
    0x2478ad3: add    rax,0x10
    0x2478ad7: mov    QWORD PTR [rbx],rax
    0x2478ada: lea    rdi,[rip+0xa1ea0e]        # 2e974ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1dbf>
    0x2478ae1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2478ae6: mov    DWORD PTR [rbx+0x8],eax
    0x2478ae9: add    rsp,0x8
    0x2478aed: pop    rbx
    0x2478aee: pop    r14
    0x2478af0: ret
    0x2478af1: mov    r14,rax
    0x2478af4: mov    rdi,rbx
    0x2478af7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2478afc: mov    rdi,r14
    0x2478aff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2478ac0";
}
// XP2 pending 0x2478be0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::~EffectFactory() {
    /* XP2 assembly
    0x2478be0: push   rbx
    0x2478be1: mov    rbx,rdi
    0x2478be4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2478be9: mov    rdi,rbx
    0x2478bec: pop    rbx
    0x2478bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2478be0";
}
// XP2 pending 0x2478c00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::GetTypeId() const {
    /* XP2 assembly
    0x2478c00: mov    eax,DWORD PTR [rdi+0x8]
    0x2478c03: ret
    */
    throw "TODO: reconstruct 0x2478c00";
}
// XP2 pending 0x2478c10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::GetTypeName() const {
    /* XP2 assembly
    0x2478c10: lea    rax,[rip+0xa1e8d8]        # 2e974ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1dbf>
    0x2478c17: ret
    */
    throw "TODO: reconstruct 0x2478c10";
}
// XP2 pending 0x2478c20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2478c20: ret
    */
    throw "TODO: reconstruct 0x2478c20";
}
// XP2 pending 0x2478c30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2478c30: mov    al,0x1
    0x2478c32: ret
    */
    throw "TODO: reconstruct 0x2478c30";
}
// XP2 pending 0x2478c40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2478c40: push   r15
    0x2478c42: push   r14
    0x2478c44: push   rbx
    0x2478c45: sub    rsp,0x20
    0x2478c49: mov    r14,rdx
    0x2478c4c: mov    rbx,rdi
    0x2478c4f: lea    r15,[rsp+0x8]
    0x2478c54: mov    rdi,r15
    0x2478c57: call   1e00520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::Allocator()@plt>
    0x2478c5c: lea    rdi,[rsp+0x10]
    0x2478c61: mov    rsi,r15
    0x2478c64: call   1ea4740 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> const&)@plt>
    0x2478c69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2478c6e: test   rdi,rdi
    0x2478c71: je     2478c96
    0x2478c73: mov    rsi,r14
    0x2478c76: call   1f3ca00 <GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2478c7b: mov    rax,QWORD PTR [rsp+0x10]
    0x2478c80: mov    QWORD PTR [rbx],rax
    0x2478c83: mov    rax,QWORD PTR [rsp+0x18]
    0x2478c88: mov    QWORD PTR [rbx+0x8],rax
    0x2478c8c: xorps  xmm0,xmm0
    0x2478c8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2478c94: jmp    2478c9c
    0x2478c96: xorps  xmm0,xmm0
    0x2478c99: movups XMMWORD PTR [rbx],xmm0
    0x2478c9c: lea    rdi,[rsp+0x10]
    0x2478ca1: call   1ebbeb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::~shared_ptr()@plt>
    0x2478ca6: lea    rdi,[rsp+0x8]
    0x2478cab: call   1f8a310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::~Allocator()@plt>
    0x2478cb0: mov    rax,rbx
    0x2478cb3: add    rsp,0x20
    0x2478cb7: pop    rbx
    0x2478cb8: pop    r14
    0x2478cba: pop    r15
    0x2478cbc: ret
    0x2478cbd: mov    rbx,rax
    0x2478cc0: lea    rdi,[rsp+0x10]
    0x2478cc5: call   1ebbeb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::~shared_ptr()@plt>
    0x2478cca: jmp    2478ccf
    0x2478ccc: mov    rbx,rax
    0x2478ccf: lea    rdi,[rsp+0x8]
    0x2478cd4: call   1f8a310 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::~Allocator()@plt>
    0x2478cd9: mov    rdi,rbx
    0x2478cdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2478c40";
}
// XP2 pending 0x2478cf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2478cf0: xor    eax,eax
    0x2478cf2: cmp    QWORD PTR [rsi],0x0
    0x2478cf6: sete   al
    0x2478cf9: lea    eax,[rax+rax*4]
    0x2478cfc: ret
    */
    throw "TODO: reconstruct 0x2478cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>
// XP2 pending 0x2479020
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::EffectFactory() {
    /* XP2 assembly
    0x2479020: push   r14
    0x2479022: push   rbx
    0x2479023: push   rax
    0x2479024: mov    rbx,rdi
    0x2479027: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247902c: mov    rax,QWORD PTR [rip+0x168e45d]        # 3b07490 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>+0x919e8>
    0x2479033: add    rax,0x10
    0x2479037: mov    QWORD PTR [rbx],rax
    0x247903a: lea    rdi,[rip+0xa1e4e2]        # 2e97523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1df3>
    0x2479041: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2479046: mov    DWORD PTR [rbx+0x8],eax
    0x2479049: add    rsp,0x8
    0x247904d: pop    rbx
    0x247904e: pop    r14
    0x2479050: ret
    0x2479051: mov    r14,rax
    0x2479054: mov    rdi,rbx
    0x2479057: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247905c: mov    rdi,r14
    0x247905f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2479020";
}
// XP2 pending 0x2479140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::~EffectFactory() {
    /* XP2 assembly
    0x2479140: push   rbx
    0x2479141: mov    rbx,rdi
    0x2479144: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2479149: mov    rdi,rbx
    0x247914c: pop    rbx
    0x247914d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2479140";
}
// XP2 pending 0x2479160
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::GetTypeId() const {
    /* XP2 assembly
    0x2479160: mov    eax,DWORD PTR [rdi+0x8]
    0x2479163: ret
    */
    throw "TODO: reconstruct 0x2479160";
}
// XP2 pending 0x2479170
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::GetTypeName() const {
    /* XP2 assembly
    0x2479170: lea    rax,[rip+0xa1e3ac]        # 2e97523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1df3>
    0x2479177: ret
    */
    throw "TODO: reconstruct 0x2479170";
}
// XP2 pending 0x2479180
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2479180: ret
    */
    throw "TODO: reconstruct 0x2479180";
}
// XP2 pending 0x2479190
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2479190: mov    al,0x1
    0x2479192: ret
    */
    throw "TODO: reconstruct 0x2479190";
}
// XP2 pending 0x24791a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24791a0: push   r15
    0x24791a2: push   r14
    0x24791a4: push   rbx
    0x24791a5: sub    rsp,0x20
    0x24791a9: mov    r14,rdx
    0x24791ac: mov    rbx,rdi
    0x24791af: lea    r15,[rsp+0x8]
    0x24791b4: mov    rdi,r15
    0x24791b7: call   1ea6860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::Allocator()@plt>
    0x24791bc: lea    rdi,[rsp+0x10]
    0x24791c1: mov    rsi,r15
    0x24791c4: call   1f38970 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> const&)@plt>
    0x24791c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24791ce: test   rdi,rdi
    0x24791d1: je     24791f6
    0x24791d3: mov    rsi,r14
    0x24791d6: call   1e7cfa0 <GameEffects::Effects::AdjustCityStateTradeRouteFlatYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24791db: mov    rax,QWORD PTR [rsp+0x10]
    0x24791e0: mov    QWORD PTR [rbx],rax
    0x24791e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24791e8: mov    QWORD PTR [rbx+0x8],rax
    0x24791ec: xorps  xmm0,xmm0
    0x24791ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24791f4: jmp    24791fc
    0x24791f6: xorps  xmm0,xmm0
    0x24791f9: movups XMMWORD PTR [rbx],xmm0
    0x24791fc: lea    rdi,[rsp+0x10]
    0x2479201: call   1faba10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::~shared_ptr()@plt>
    0x2479206: lea    rdi,[rsp+0x8]
    0x247920b: call   1e22f50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::~Allocator()@plt>
    0x2479210: mov    rax,rbx
    0x2479213: add    rsp,0x20
    0x2479217: pop    rbx
    0x2479218: pop    r14
    0x247921a: pop    r15
    0x247921c: ret
    0x247921d: mov    rbx,rax
    0x2479220: lea    rdi,[rsp+0x10]
    0x2479225: call   1faba10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::~shared_ptr()@plt>
    0x247922a: jmp    247922f
    0x247922c: mov    rbx,rax
    0x247922f: lea    rdi,[rsp+0x8]
    0x2479234: call   1e22f50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::~Allocator()@plt>
    0x2479239: mov    rdi,rbx
    0x247923c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24791a0";
}
// XP2 pending 0x2479250
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2479250: xor    eax,eax
    0x2479252: cmp    QWORD PTR [rsi],0x0
    0x2479256: sete   al
    0x2479259: lea    eax,[rax+rax*4]
    0x247925c: ret
    */
    throw "TODO: reconstruct 0x2479250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>
// XP2 pending 0x25ed5d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::EffectFactory() {
    /* XP2 assembly
    0x25ed5d0: push   r14
    0x25ed5d2: push   rbx
    0x25ed5d3: push   rax
    0x25ed5d4: mov    rbx,rdi
    0x25ed5d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ed5dc: mov    rax,QWORD PTR [rip+0x1519dd5]        # 3b073b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>+0x68780>
    0x25ed5e3: add    rax,0x10
    0x25ed5e7: mov    QWORD PTR [rbx],rax
    0x25ed5ea: lea    rdi,[rip+0x8b4de2]        # 2ea23d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcca3>
    0x25ed5f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ed5f6: mov    DWORD PTR [rbx+0x8],eax
    0x25ed5f9: add    rsp,0x8
    0x25ed5fd: pop    rbx
    0x25ed5fe: pop    r14
    0x25ed600: ret
    0x25ed601: mov    r14,rax
    0x25ed604: mov    rdi,rbx
    0x25ed607: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ed60c: mov    rdi,r14
    0x25ed60f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ed5d0";
}
// XP2 pending 0x25ed6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25ed6f0: push   rbx
    0x25ed6f1: mov    rbx,rdi
    0x25ed6f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ed6f9: mov    rdi,rbx
    0x25ed6fc: pop    rbx
    0x25ed6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ed6f0";
}
// XP2 pending 0x25ed710
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25ed710: mov    eax,DWORD PTR [rdi+0x8]
    0x25ed713: ret
    */
    throw "TODO: reconstruct 0x25ed710";
}
// XP2 pending 0x25ed720
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25ed720: lea    rax,[rip+0x8b4cac]        # 2ea23d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcca3>
    0x25ed727: ret
    */
    throw "TODO: reconstruct 0x25ed720";
}
// XP2 pending 0x25ed730
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ed730: mov    rdi,rsi
    0x25ed733: jmp    1f79370 <GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25ed730";
}
// XP2 pending 0x25ed740
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ed740: mov    al,0x1
    0x25ed742: ret
    */
    throw "TODO: reconstruct 0x25ed740";
}
// XP2 pending 0x25ed750
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ed750: push   r15
    0x25ed752: push   r14
    0x25ed754: push   rbx
    0x25ed755: sub    rsp,0x20
    0x25ed759: mov    r14,rdx
    0x25ed75c: mov    rbx,rdi
    0x25ed75f: lea    r15,[rsp+0x8]
    0x25ed764: mov    rdi,r15
    0x25ed767: call   1f88720 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::Allocator()@plt>
    0x25ed76c: lea    rdi,[rsp+0x10]
    0x25ed771: mov    rsi,r15
    0x25ed774: call   1e61500 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> const&)@plt>
    0x25ed779: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ed77e: test   rdi,rdi
    0x25ed781: je     25ed7a6
    0x25ed783: mov    rsi,r14
    0x25ed786: call   1e31530 <GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ed78b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ed790: mov    QWORD PTR [rbx],rax
    0x25ed793: mov    rax,QWORD PTR [rsp+0x18]
    0x25ed798: mov    QWORD PTR [rbx+0x8],rax
    0x25ed79c: xorps  xmm0,xmm0
    0x25ed79f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ed7a4: jmp    25ed7ac
    0x25ed7a6: xorps  xmm0,xmm0
    0x25ed7a9: movups XMMWORD PTR [rbx],xmm0
    0x25ed7ac: lea    rdi,[rsp+0x10]
    0x25ed7b1: call   1e4fc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::~shared_ptr()@plt>
    0x25ed7b6: lea    rdi,[rsp+0x8]
    0x25ed7bb: call   1e5eb10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::~Allocator()@plt>
    0x25ed7c0: mov    rax,rbx
    0x25ed7c3: add    rsp,0x20
    0x25ed7c7: pop    rbx
    0x25ed7c8: pop    r14
    0x25ed7ca: pop    r15
    0x25ed7cc: ret
    0x25ed7cd: mov    rbx,rax
    0x25ed7d0: lea    rdi,[rsp+0x10]
    0x25ed7d5: call   1e4fc00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::~shared_ptr()@plt>
    0x25ed7da: jmp    25ed7df
    0x25ed7dc: mov    rbx,rax
    0x25ed7df: lea    rdi,[rsp+0x8]
    0x25ed7e4: call   1e5eb10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::~Allocator()@plt>
    0x25ed7e9: mov    rdi,rbx
    0x25ed7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ed750";
}
// XP2 pending 0x25ed800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ed800: xor    eax,eax
    0x25ed802: cmp    QWORD PTR [rsi],0x0
    0x25ed806: sete   al
    0x25ed809: lea    eax,[rax+rax*4]
    0x25ed80c: ret
    */
    throw "TODO: reconstruct 0x25ed800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>
// XP2 pending 0x257e940
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::EffectFactory() {
    /* XP2 assembly
    0x257e940: push   r14
    0x257e942: push   rbx
    0x257e943: push   rax
    0x257e944: mov    rbx,rdi
    0x257e947: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257e94c: mov    rax,QWORD PTR [rip+0x159099d]        # 3b0f2f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>+0x7c3c8>
    0x257e953: add    rax,0x10
    0x257e957: mov    QWORD PTR [rbx],rax
    0x257e95a: lea    rdi,[rip+0x893791]        # 2e120f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x642>
    0x257e961: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257e966: mov    DWORD PTR [rbx+0x8],eax
    0x257e969: add    rsp,0x8
    0x257e96d: pop    rbx
    0x257e96e: pop    r14
    0x257e970: ret
    0x257e971: mov    r14,rax
    0x257e974: mov    rdi,rbx
    0x257e977: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257e97c: mov    rdi,r14
    0x257e97f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257e940";
}
// XP2 pending 0x257ea60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::~EffectFactory() {
    /* XP2 assembly
    0x257ea60: push   rbx
    0x257ea61: mov    rbx,rdi
    0x257ea64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ea69: mov    rdi,rbx
    0x257ea6c: pop    rbx
    0x257ea6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257ea60";
}
// XP2 pending 0x257ea80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::GetTypeId() const {
    /* XP2 assembly
    0x257ea80: mov    eax,DWORD PTR [rdi+0x8]
    0x257ea83: ret
    */
    throw "TODO: reconstruct 0x257ea80";
}
// XP2 pending 0x257ea90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::GetTypeName() const {
    /* XP2 assembly
    0x257ea90: lea    rax,[rip+0x89365b]        # 2e120f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x642>
    0x257ea97: ret
    */
    throw "TODO: reconstruct 0x257ea90";
}
// XP2 pending 0x257eaa0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257eaa0: ret
    */
    throw "TODO: reconstruct 0x257eaa0";
}
// XP2 pending 0x257eab0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257eab0: mov    al,0x1
    0x257eab2: ret
    */
    throw "TODO: reconstruct 0x257eab0";
}
// XP2 pending 0x257eac0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257eac0: push   r15
    0x257eac2: push   r14
    0x257eac4: push   rbx
    0x257eac5: sub    rsp,0x20
    0x257eac9: mov    r14,rdx
    0x257eacc: mov    rbx,rdi
    0x257eacf: lea    r15,[rsp+0x8]
    0x257ead4: mov    rdi,r15
    0x257ead7: call   1f3c270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>::Allocator()@plt>
    0x257eadc: lea    rdi,[rsp+0x10]
    0x257eae1: mov    rsi,r15
    0x257eae4: call   1ed4e40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> const&)@plt>
    0x257eae9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257eaee: test   rdi,rdi
    0x257eaf1: je     257eb16
    0x257eaf3: mov    rsi,r14
    0x257eaf6: call   1ea9690 <GameEffects::Effects::AdjustCityTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257eafb: mov    rax,QWORD PTR [rsp+0x10]
    0x257eb00: mov    QWORD PTR [rbx],rax
    0x257eb03: mov    rax,QWORD PTR [rsp+0x18]
    0x257eb08: mov    QWORD PTR [rbx+0x8],rax
    0x257eb0c: xorps  xmm0,xmm0
    0x257eb0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257eb14: jmp    257eb1c
    0x257eb16: xorps  xmm0,xmm0
    0x257eb19: movups XMMWORD PTR [rbx],xmm0
    0x257eb1c: lea    rdi,[rsp+0x10]
    0x257eb21: call   1f98d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourism>::~shared_ptr()@plt>
    0x257eb26: lea    rdi,[rsp+0x8]
    0x257eb2b: call   1f5dbf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>::~Allocator()@plt>
    0x257eb30: mov    rax,rbx
    0x257eb33: add    rsp,0x20
    0x257eb37: pop    rbx
    0x257eb38: pop    r14
    0x257eb3a: pop    r15
    0x257eb3c: ret
    0x257eb3d: mov    rbx,rax
    0x257eb40: lea    rdi,[rsp+0x10]
    0x257eb45: call   1f98d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourism>::~shared_ptr()@plt>
    0x257eb4a: jmp    257eb4f
    0x257eb4c: mov    rbx,rax
    0x257eb4f: lea    rdi,[rsp+0x8]
    0x257eb54: call   1f5dbf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>::~Allocator()@plt>
    0x257eb59: mov    rdi,rbx
    0x257eb5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257eac0";
}
// XP2 pending 0x257eb70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257eb70: xor    eax,eax
    0x257eb72: cmp    QWORD PTR [rsi],0x0
    0x257eb76: sete   al
    0x257eb79: lea    eax,[rax+rax*4]
    0x257eb7c: ret
    */
    throw "TODO: reconstruct 0x257eb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>
// XP2 pending 0x2479580
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::EffectFactory() {
    /* XP2 assembly
    0x2479580: push   r14
    0x2479582: push   rbx
    0x2479583: push   rax
    0x2479584: mov    rbx,rdi
    0x2479587: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247958c: mov    rax,QWORD PTR [rip+0x16a7bad]        # 3b21140 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>+0xab5d8>
    0x2479593: add    rax,0x10
    0x2479597: mov    QWORD PTR [rbx],rax
    0x247959a: lea    rdi,[rip+0x998b93]        # 2e12134 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x684>
    0x24795a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24795a6: mov    DWORD PTR [rbx+0x8],eax
    0x24795a9: add    rsp,0x8
    0x24795ad: pop    rbx
    0x24795ae: pop    r14
    0x24795b0: ret
    0x24795b1: mov    r14,rax
    0x24795b4: mov    rdi,rbx
    0x24795b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24795bc: mov    rdi,r14
    0x24795bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2479580";
}
// XP2 pending 0x24796a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::~EffectFactory() {
    /* XP2 assembly
    0x24796a0: push   rbx
    0x24796a1: mov    rbx,rdi
    0x24796a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24796a9: mov    rdi,rbx
    0x24796ac: pop    rbx
    0x24796ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24796a0";
}
// XP2 pending 0x24796c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::GetTypeId() const {
    /* XP2 assembly
    0x24796c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24796c3: ret
    */
    throw "TODO: reconstruct 0x24796c0";
}
// XP2 pending 0x24796d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::GetTypeName() const {
    /* XP2 assembly
    0x24796d0: lea    rax,[rip+0x998a5d]        # 2e12134 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x684>
    0x24796d7: ret
    */
    throw "TODO: reconstruct 0x24796d0";
}
// XP2 pending 0x24796e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24796e0: ret
    */
    throw "TODO: reconstruct 0x24796e0";
}
// XP2 pending 0x24796f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24796f0: mov    al,0x1
    0x24796f2: ret
    */
    throw "TODO: reconstruct 0x24796f0";
}
// XP2 pending 0x2479700
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2479700: push   r15
    0x2479702: push   r14
    0x2479704: push   rbx
    0x2479705: sub    rsp,0x20
    0x2479709: mov    r14,rdx
    0x247970c: mov    rbx,rdi
    0x247970f: lea    r15,[rsp+0x8]
    0x2479714: mov    rdi,r15
    0x2479717: call   1fab720 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::Allocator()@plt>
    0x247971c: lea    rdi,[rsp+0x10]
    0x2479721: mov    rsi,r15
    0x2479724: call   1e37eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismLateEras> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismLateEras>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> const&)@plt>
    0x2479729: mov    rdi,QWORD PTR [rsp+0x10]
    0x247972e: test   rdi,rdi
    0x2479731: je     2479756
    0x2479733: mov    rsi,r14
    0x2479736: call   1e50100 <GameEffects::Effects::AdjustCityTourismLateEras::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247973b: mov    rax,QWORD PTR [rsp+0x10]
    0x2479740: mov    QWORD PTR [rbx],rax
    0x2479743: mov    rax,QWORD PTR [rsp+0x18]
    0x2479748: mov    QWORD PTR [rbx+0x8],rax
    0x247974c: xorps  xmm0,xmm0
    0x247974f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2479754: jmp    247975c
    0x2479756: xorps  xmm0,xmm0
    0x2479759: movups XMMWORD PTR [rbx],xmm0
    0x247975c: lea    rdi,[rsp+0x10]
    0x2479761: call   1ef4bc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismLateEras>::~shared_ptr()@plt>
    0x2479766: lea    rdi,[rsp+0x8]
    0x247976b: call   1f61ed0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::~Allocator()@plt>
    0x2479770: mov    rax,rbx
    0x2479773: add    rsp,0x20
    0x2479777: pop    rbx
    0x2479778: pop    r14
    0x247977a: pop    r15
    0x247977c: ret
    0x247977d: mov    rbx,rax
    0x2479780: lea    rdi,[rsp+0x10]
    0x2479785: call   1ef4bc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismLateEras>::~shared_ptr()@plt>
    0x247978a: jmp    247978f
    0x247978c: mov    rbx,rax
    0x247978f: lea    rdi,[rsp+0x8]
    0x2479794: call   1f61ed0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::~Allocator()@plt>
    0x2479799: mov    rdi,rbx
    0x247979c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2479700";
}
// XP2 pending 0x24797b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24797b0: xor    eax,eax
    0x24797b2: cmp    QWORD PTR [rsi],0x0
    0x24797b6: sete   al
    0x24797b9: lea    eax,[rax+rax*4]
    0x24797bc: ret
    */
    throw "TODO: reconstruct 0x24797b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>
// XP2 pending 0x25edb30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::EffectFactory() {
    /* XP2 assembly
    0x25edb30: push   r14
    0x25edb32: push   rbx
    0x25edb33: push   rax
    0x25edb34: mov    rbx,rdi
    0x25edb37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25edb3c: mov    rax,QWORD PTR [rip+0x15336ed]        # 3b21230 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>+0x82538>
    0x25edb43: add    rax,0x10
    0x25edb47: mov    QWORD PTR [rbx],rax
    0x25edb4a: lea    rdi,[rip+0x824608]        # 2e12159 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a9>
    0x25edb51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25edb56: mov    DWORD PTR [rbx+0x8],eax
    0x25edb59: add    rsp,0x8
    0x25edb5d: pop    rbx
    0x25edb5e: pop    r14
    0x25edb60: ret
    0x25edb61: mov    r14,rax
    0x25edb64: mov    rdi,rbx
    0x25edb67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25edb6c: mov    rdi,r14
    0x25edb6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25edb30";
}
// XP2 pending 0x25edc50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::~EffectFactory() {
    /* XP2 assembly
    0x25edc50: push   rbx
    0x25edc51: mov    rbx,rdi
    0x25edc54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25edc59: mov    rdi,rbx
    0x25edc5c: pop    rbx
    0x25edc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25edc50";
}
// XP2 pending 0x25edc70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::GetTypeId() const {
    /* XP2 assembly
    0x25edc70: mov    eax,DWORD PTR [rdi+0x8]
    0x25edc73: ret
    */
    throw "TODO: reconstruct 0x25edc70";
}
// XP2 pending 0x25edc80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::GetTypeName() const {
    /* XP2 assembly
    0x25edc80: lea    rax,[rip+0x8244d2]        # 2e12159 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6a9>
    0x25edc87: ret
    */
    throw "TODO: reconstruct 0x25edc80";
}
// XP2 pending 0x25edc90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25edc90: ret
    */
    throw "TODO: reconstruct 0x25edc90";
}
// XP2 pending 0x25edca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25edca0: mov    al,0x1
    0x25edca2: ret
    */
    throw "TODO: reconstruct 0x25edca0";
}
// XP2 pending 0x25edcb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25edcb0: push   r15
    0x25edcb2: push   r14
    0x25edcb4: push   rbx
    0x25edcb5: sub    rsp,0x20
    0x25edcb9: mov    r14,rdx
    0x25edcbc: mov    rbx,rdi
    0x25edcbf: lea    r15,[rsp+0x8]
    0x25edcc4: mov    rdi,r15
    0x25edcc7: call   1e73500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::Allocator()@plt>
    0x25edccc: lea    rdi,[rsp+0x10]
    0x25edcd1: mov    rsi,r15
    0x25edcd4: call   1f81180 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismPerFeature> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismPerFeature>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> const&)@plt>
    0x25edcd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25edcde: test   rdi,rdi
    0x25edce1: je     25edd06
    0x25edce3: mov    rsi,r14
    0x25edce6: call   1eae8d0 <GameEffects::Effects::AdjustCityTourismPerFeature::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25edceb: mov    rax,QWORD PTR [rsp+0x10]
    0x25edcf0: mov    QWORD PTR [rbx],rax
    0x25edcf3: mov    rax,QWORD PTR [rsp+0x18]
    0x25edcf8: mov    QWORD PTR [rbx+0x8],rax
    0x25edcfc: xorps  xmm0,xmm0
    0x25edcff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25edd04: jmp    25edd0c
    0x25edd06: xorps  xmm0,xmm0
    0x25edd09: movups XMMWORD PTR [rbx],xmm0
    0x25edd0c: lea    rdi,[rsp+0x10]
    0x25edd11: call   1fafc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismPerFeature>::~shared_ptr()@plt>
    0x25edd16: lea    rdi,[rsp+0x8]
    0x25edd1b: call   1f52670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::~Allocator()@plt>
    0x25edd20: mov    rax,rbx
    0x25edd23: add    rsp,0x20
    0x25edd27: pop    rbx
    0x25edd28: pop    r14
    0x25edd2a: pop    r15
    0x25edd2c: ret
    0x25edd2d: mov    rbx,rax
    0x25edd30: lea    rdi,[rsp+0x10]
    0x25edd35: call   1fafc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTourismPerFeature>::~shared_ptr()@plt>
    0x25edd3a: jmp    25edd3f
    0x25edd3c: mov    rbx,rax
    0x25edd3f: lea    rdi,[rsp+0x8]
    0x25edd44: call   1f52670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::~Allocator()@plt>
    0x25edd49: mov    rdi,rbx
    0x25edd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25edcb0";
}
// XP2 pending 0x25edd60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismPerFeature>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25edd60: xor    eax,eax
    0x25edd62: cmp    QWORD PTR [rsi],0x0
    0x25edd66: sete   al
    0x25edd69: lea    eax,[rax+rax*4]
    0x25edd6c: ret
    */
    throw "TODO: reconstruct 0x25edd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>
// XP2 pending 0x2479ae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x2479ae0: push   r14
    0x2479ae2: push   rbx
    0x2479ae3: push   rax
    0x2479ae4: mov    rbx,rdi
    0x2479ae7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2479aec: mov    rax,QWORD PTR [rip+0x16a526d]        # 3b1ed60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>+0xa9138>
    0x2479af3: add    rax,0x10
    0x2479af7: mov    QWORD PTR [rbx],rax
    0x2479afa: lea    rdi,[rip+0xa1da52]        # 2e97553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e23>
    0x2479b01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2479b06: mov    DWORD PTR [rbx+0x8],eax
    0x2479b09: add    rsp,0x8
    0x2479b0d: pop    rbx
    0x2479b0e: pop    r14
    0x2479b10: ret
    0x2479b11: mov    r14,rax
    0x2479b14: mov    rdi,rbx
    0x2479b17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2479b1c: mov    rdi,r14
    0x2479b1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2479ae0";
}
// XP2 pending 0x2479c00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x2479c00: push   rbx
    0x2479c01: mov    rbx,rdi
    0x2479c04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2479c09: mov    rdi,rbx
    0x2479c0c: pop    rbx
    0x2479c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2479c00";
}
// XP2 pending 0x2479c20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x2479c20: mov    eax,DWORD PTR [rdi+0x8]
    0x2479c23: ret
    */
    throw "TODO: reconstruct 0x2479c20";
}
// XP2 pending 0x2479c30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x2479c30: lea    rax,[rip+0xa1d91c]        # 2e97553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e23>
    0x2479c37: ret
    */
    throw "TODO: reconstruct 0x2479c30";
}
// XP2 pending 0x2479c40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2479c40: ret
    */
    throw "TODO: reconstruct 0x2479c40";
}
// XP2 pending 0x2479c50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2479c50: mov    al,0x1
    0x2479c52: ret
    */
    throw "TODO: reconstruct 0x2479c50";
}
// XP2 pending 0x2479c60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2479c60: push   r15
    0x2479c62: push   r14
    0x2479c64: push   rbx
    0x2479c65: sub    rsp,0x20
    0x2479c69: mov    r14,rdx
    0x2479c6c: mov    rbx,rdi
    0x2479c6f: lea    r15,[rsp+0x8]
    0x2479c74: mov    rdi,r15
    0x2479c77: call   1e8c460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::Allocator()@plt>
    0x2479c7c: lea    rdi,[rsp+0x10]
    0x2479c81: mov    rsi,r15
    0x2479c84: call   1f9c280 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> const&)@plt>
    0x2479c89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2479c8e: test   rdi,rdi
    0x2479c91: je     2479cb6
    0x2479c93: mov    rsi,r14
    0x2479c96: call   1ea2550 <GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2479c9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2479ca0: mov    QWORD PTR [rbx],rax
    0x2479ca3: mov    rax,QWORD PTR [rsp+0x18]
    0x2479ca8: mov    QWORD PTR [rbx+0x8],rax
    0x2479cac: xorps  xmm0,xmm0
    0x2479caf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2479cb4: jmp    2479cbc
    0x2479cb6: xorps  xmm0,xmm0
    0x2479cb9: movups XMMWORD PTR [rbx],xmm0
    0x2479cbc: lea    rdi,[rsp+0x10]
    0x2479cc1: call   1e768b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::~shared_ptr()@plt>
    0x2479cc6: lea    rdi,[rsp+0x8]
    0x2479ccb: call   1ebd230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::~Allocator()@plt>
    0x2479cd0: mov    rax,rbx
    0x2479cd3: add    rsp,0x20
    0x2479cd7: pop    rbx
    0x2479cd8: pop    r14
    0x2479cda: pop    r15
    0x2479cdc: ret
    0x2479cdd: mov    rbx,rax
    0x2479ce0: lea    rdi,[rsp+0x10]
    0x2479ce5: call   1e768b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::~shared_ptr()@plt>
    0x2479cea: jmp    2479cef
    0x2479cec: mov    rbx,rax
    0x2479cef: lea    rdi,[rsp+0x8]
    0x2479cf4: call   1ebd230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::~Allocator()@plt>
    0x2479cf9: mov    rdi,rbx
    0x2479cfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2479c60";
}
// XP2 pending 0x2479d10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2479d10: xor    eax,eax
    0x2479d12: cmp    QWORD PTR [rsi],0x0
    0x2479d16: sete   al
    0x2479d19: lea    eax,[rax+rax*4]
    0x2479d1c: ret
    */
    throw "TODO: reconstruct 0x2479d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>
// XP2 pending 0x247a040
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247a040: push   r14
    0x247a042: push   rbx
    0x247a043: push   rax
    0x247a044: mov    rbx,rdi
    0x247a047: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247a04c: mov    rax,QWORD PTR [rip+0x16a297d]        # 3b1c9d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>+0xa6ce8>
    0x247a053: add    rax,0x10
    0x247a057: mov    QWORD PTR [rbx],rax
    0x247a05a: lea    rdi,[rip+0xa1d524]        # 2e97585 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e55>
    0x247a061: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247a066: mov    DWORD PTR [rbx+0x8],eax
    0x247a069: add    rsp,0x8
    0x247a06d: pop    rbx
    0x247a06e: pop    r14
    0x247a070: ret
    0x247a071: mov    r14,rax
    0x247a074: mov    rdi,rbx
    0x247a077: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247a07c: mov    rdi,r14
    0x247a07f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247a040";
}
// XP2 pending 0x247a160
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247a160: push   rbx
    0x247a161: mov    rbx,rdi
    0x247a164: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247a169: mov    rdi,rbx
    0x247a16c: pop    rbx
    0x247a16d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247a160";
}
// XP2 pending 0x247a180
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247a180: mov    eax,DWORD PTR [rdi+0x8]
    0x247a183: ret
    */
    throw "TODO: reconstruct 0x247a180";
}
// XP2 pending 0x247a190
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247a190: lea    rax,[rip+0xa1d3ee]        # 2e97585 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e55>
    0x247a197: ret
    */
    throw "TODO: reconstruct 0x247a190";
}
// XP2 pending 0x247a1a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247a1a0: ret
    */
    throw "TODO: reconstruct 0x247a1a0";
}
// XP2 pending 0x247a1b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247a1b0: mov    al,0x1
    0x247a1b2: ret
    */
    throw "TODO: reconstruct 0x247a1b0";
}
// XP2 pending 0x247a1c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247a1c0: push   r15
    0x247a1c2: push   r14
    0x247a1c4: push   rbx
    0x247a1c5: sub    rsp,0x20
    0x247a1c9: mov    r14,rdx
    0x247a1cc: mov    rbx,rdi
    0x247a1cf: lea    r15,[rsp+0x8]
    0x247a1d4: mov    rdi,r15
    0x247a1d7: call   1e628c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::Allocator()@plt>
    0x247a1dc: lea    rdi,[rsp+0x10]
    0x247a1e1: mov    rsi,r15
    0x247a1e4: call   1e273e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> const&)@plt>
    0x247a1e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247a1ee: test   rdi,rdi
    0x247a1f1: je     247a216
    0x247a1f3: mov    rsi,r14
    0x247a1f6: call   1f7da80 <GameEffects::Effects::AdjustCityTradeRouteYieldForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247a1fb: mov    rax,QWORD PTR [rsp+0x10]
    0x247a200: mov    QWORD PTR [rbx],rax
    0x247a203: mov    rax,QWORD PTR [rsp+0x18]
    0x247a208: mov    QWORD PTR [rbx+0x8],rax
    0x247a20c: xorps  xmm0,xmm0
    0x247a20f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247a214: jmp    247a21c
    0x247a216: xorps  xmm0,xmm0
    0x247a219: movups XMMWORD PTR [rbx],xmm0
    0x247a21c: lea    rdi,[rsp+0x10]
    0x247a221: call   1f797d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::~shared_ptr()@plt>
    0x247a226: lea    rdi,[rsp+0x8]
    0x247a22b: call   1e76970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::~Allocator()@plt>
    0x247a230: mov    rax,rbx
    0x247a233: add    rsp,0x20
    0x247a237: pop    rbx
    0x247a238: pop    r14
    0x247a23a: pop    r15
    0x247a23c: ret
    0x247a23d: mov    rbx,rax
    0x247a240: lea    rdi,[rsp+0x10]
    0x247a245: call   1f797d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::~shared_ptr()@plt>
    0x247a24a: jmp    247a24f
    0x247a24c: mov    rbx,rax
    0x247a24f: lea    rdi,[rsp+0x8]
    0x247a254: call   1e76970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::~Allocator()@plt>
    0x247a259: mov    rdi,rbx
    0x247a25c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247a1c0";
}
// XP2 pending 0x247a270
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247a270: xor    eax,eax
    0x247a272: cmp    QWORD PTR [rsi],0x0
    0x247a276: sete   al
    0x247a279: lea    eax,[rax+rax*4]
    0x247a27c: ret
    */
    throw "TODO: reconstruct 0x247a270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>
// XP2 pending 0x247a5a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247a5a0: push   r14
    0x247a5a2: push   rbx
    0x247a5a3: push   rax
    0x247a5a4: mov    rbx,rdi
    0x247a5a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247a5ac: mov    rax,QWORD PTR [rip+0x16a5165]        # 3b1f718 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>+0xa9970>
    0x247a5b3: add    rax,0x10
    0x247a5b7: mov    QWORD PTR [rbx],rax
    0x247a5ba: lea    rdi,[rip+0x997bbf]        # 2e12180 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6d0>
    0x247a5c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247a5c6: mov    DWORD PTR [rbx+0x8],eax
    0x247a5c9: add    rsp,0x8
    0x247a5cd: pop    rbx
    0x247a5ce: pop    r14
    0x247a5d0: ret
    0x247a5d1: mov    r14,rax
    0x247a5d4: mov    rdi,rbx
    0x247a5d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247a5dc: mov    rdi,r14
    0x247a5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247a5a0";
}
// XP2 pending 0x247a6c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247a6c0: push   rbx
    0x247a6c1: mov    rbx,rdi
    0x247a6c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247a6c9: mov    rdi,rbx
    0x247a6cc: pop    rbx
    0x247a6cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247a6c0";
}
// XP2 pending 0x247a6e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247a6e0: mov    eax,DWORD PTR [rdi+0x8]
    0x247a6e3: ret
    */
    throw "TODO: reconstruct 0x247a6e0";
}
// XP2 pending 0x247a6f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247a6f0: lea    rax,[rip+0x997a89]        # 2e12180 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6d0>
    0x247a6f7: ret
    */
    throw "TODO: reconstruct 0x247a6f0";
}
// XP2 pending 0x247a700
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247a700: ret
    */
    throw "TODO: reconstruct 0x247a700";
}
// XP2 pending 0x247a710
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247a710: mov    al,0x1
    0x247a712: ret
    */
    throw "TODO: reconstruct 0x247a710";
}
// XP2 pending 0x247a720
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247a720: push   r15
    0x247a722: push   r14
    0x247a724: push   rbx
    0x247a725: sub    rsp,0x20
    0x247a729: mov    r14,rdx
    0x247a72c: mov    rbx,rdi
    0x247a72f: lea    r15,[rsp+0x8]
    0x247a734: mov    rdi,r15
    0x247a737: call   1f91130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::Allocator()@plt>
    0x247a73c: lea    rdi,[rsp+0x10]
    0x247a741: mov    rsi,r15
    0x247a744: call   1ec5630 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> const&)@plt>
    0x247a749: mov    rdi,QWORD PTR [rsp+0x10]
    0x247a74e: test   rdi,rdi
    0x247a751: je     247a776
    0x247a753: mov    rsi,r14
    0x247a756: call   1faac90 <GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247a75b: mov    rax,QWORD PTR [rsp+0x10]
    0x247a760: mov    QWORD PTR [rbx],rax
    0x247a763: mov    rax,QWORD PTR [rsp+0x18]
    0x247a768: mov    QWORD PTR [rbx+0x8],rax
    0x247a76c: xorps  xmm0,xmm0
    0x247a76f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247a774: jmp    247a77c
    0x247a776: xorps  xmm0,xmm0
    0x247a779: movups XMMWORD PTR [rbx],xmm0
    0x247a77c: lea    rdi,[rsp+0x10]
    0x247a781: call   1eeea60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::~shared_ptr()@plt>
    0x247a786: lea    rdi,[rsp+0x8]
    0x247a78b: call   1e1a770 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::~Allocator()@plt>
    0x247a790: mov    rax,rbx
    0x247a793: add    rsp,0x20
    0x247a797: pop    rbx
    0x247a798: pop    r14
    0x247a79a: pop    r15
    0x247a79c: ret
    0x247a79d: mov    rbx,rax
    0x247a7a0: lea    rdi,[rsp+0x10]
    0x247a7a5: call   1eeea60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::~shared_ptr()@plt>
    0x247a7aa: jmp    247a7af
    0x247a7ac: mov    rbx,rax
    0x247a7af: lea    rdi,[rsp+0x8]
    0x247a7b4: call   1e1a770 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::~Allocator()@plt>
    0x247a7b9: mov    rdi,rbx
    0x247a7bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247a720";
}
// XP2 pending 0x247a7d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247a7d0: xor    eax,eax
    0x247a7d2: cmp    QWORD PTR [rsi],0x0
    0x247a7d6: sete   al
    0x247a7d9: lea    eax,[rax+rax*4]
    0x247a7dc: ret
    */
    throw "TODO: reconstruct 0x247a7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>
// XP2 pending 0x247ab40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x247ab40: push   r14
    0x247ab42: push   rbx
    0x247ab43: push   rax
    0x247ab44: mov    rbx,rdi
    0x247ab47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247ab4c: mov    rax,QWORD PTR [rip+0x1690aed]        # 3b0b640 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>+0x957d8>
    0x247ab53: add    rax,0x10
    0x247ab57: mov    QWORD PTR [rbx],rax
    0x247ab5a: lea    rdi,[rip+0xa1ca5b]        # 2e975bc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e8c>
    0x247ab61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247ab66: mov    DWORD PTR [rbx+0x8],eax
    0x247ab69: add    rsp,0x8
    0x247ab6d: pop    rbx
    0x247ab6e: pop    r14
    0x247ab70: ret
    0x247ab71: mov    r14,rax
    0x247ab74: mov    rdi,rbx
    0x247ab77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247ab7c: mov    rdi,r14
    0x247ab7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247ab40";
}
// XP2 pending 0x247ac60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x247ac60: push   rbx
    0x247ac61: mov    rbx,rdi
    0x247ac64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247ac69: mov    rdi,rbx
    0x247ac6c: pop    rbx
    0x247ac6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247ac60";
}
// XP2 pending 0x247ac80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x247ac80: mov    eax,DWORD PTR [rdi+0x8]
    0x247ac83: ret
    */
    throw "TODO: reconstruct 0x247ac80";
}
// XP2 pending 0x247ac90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x247ac90: lea    rax,[rip+0xa1c925]        # 2e975bc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e8c>
    0x247ac97: ret
    */
    throw "TODO: reconstruct 0x247ac90";
}
// XP2 pending 0x247aca0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247aca0: ret
    */
    throw "TODO: reconstruct 0x247aca0";
}
// XP2 pending 0x247acb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247acb0: mov    al,0x1
    0x247acb2: ret
    */
    throw "TODO: reconstruct 0x247acb0";
}
// XP2 pending 0x247acc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247acc0: push   r15
    0x247acc2: push   r14
    0x247acc4: push   rbx
    0x247acc5: sub    rsp,0x20
    0x247acc9: mov    r14,rdx
    0x247accc: mov    rbx,rdi
    0x247accf: lea    r15,[rsp+0x8]
    0x247acd4: mov    rdi,r15
    0x247acd7: call   1f75970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::Allocator()@plt>
    0x247acdc: lea    rdi,[rsp+0x10]
    0x247ace1: mov    rsi,r15
    0x247ace4: call   1e29b20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> const&)@plt>
    0x247ace9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247acee: test   rdi,rdi
    0x247acf1: je     247ad16
    0x247acf3: mov    rsi,r14
    0x247acf6: call   1f61800 <GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247acfb: mov    rax,QWORD PTR [rsp+0x10]
    0x247ad00: mov    QWORD PTR [rbx],rax
    0x247ad03: mov    rax,QWORD PTR [rsp+0x18]
    0x247ad08: mov    QWORD PTR [rbx+0x8],rax
    0x247ad0c: xorps  xmm0,xmm0
    0x247ad0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247ad14: jmp    247ad1c
    0x247ad16: xorps  xmm0,xmm0
    0x247ad19: movups XMMWORD PTR [rbx],xmm0
    0x247ad1c: lea    rdi,[rsp+0x10]
    0x247ad21: call   1f1bda0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::~shared_ptr()@plt>
    0x247ad26: lea    rdi,[rsp+0x8]
    0x247ad2b: call   1fb2270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::~Allocator()@plt>
    0x247ad30: mov    rax,rbx
    0x247ad33: add    rsp,0x20
    0x247ad37: pop    rbx
    0x247ad38: pop    r14
    0x247ad3a: pop    r15
    0x247ad3c: ret
    0x247ad3d: mov    rbx,rax
    0x247ad40: lea    rdi,[rsp+0x10]
    0x247ad45: call   1f1bda0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::~shared_ptr()@plt>
    0x247ad4a: jmp    247ad4f
    0x247ad4c: mov    rbx,rax
    0x247ad4f: lea    rdi,[rsp+0x8]
    0x247ad54: call   1fb2270 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::~Allocator()@plt>
    0x247ad59: mov    rdi,rbx
    0x247ad5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247acc0";
}
// XP2 pending 0x247ad70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247ad70: xor    eax,eax
    0x247ad72: cmp    QWORD PTR [rsi],0x0
    0x247ad76: sete   al
    0x247ad79: lea    eax,[rax+rax*4]
    0x247ad7c: ret
    */
    throw "TODO: reconstruct 0x247ad70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>
// XP2 pending 0x247b0a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247b0a0: push   r14
    0x247b0a2: push   rbx
    0x247b0a3: push   rax
    0x247b0a4: mov    rbx,rdi
    0x247b0a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247b0ac: mov    rax,QWORD PTR [rip+0x16a1255]        # 3b1c308 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>+0xa63e0>
    0x247b0b3: add    rax,0x10
    0x247b0b7: mov    QWORD PTR [rbx],rax
    0x247b0ba: lea    rdi,[rip+0x997116]        # 2e121d7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x727>
    0x247b0c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247b0c6: mov    DWORD PTR [rbx+0x8],eax
    0x247b0c9: add    rsp,0x8
    0x247b0cd: pop    rbx
    0x247b0ce: pop    r14
    0x247b0d0: ret
    0x247b0d1: mov    r14,rax
    0x247b0d4: mov    rdi,rbx
    0x247b0d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247b0dc: mov    rdi,r14
    0x247b0df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247b0a0";
}
// XP2 pending 0x247b1c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247b1c0: push   rbx
    0x247b1c1: mov    rbx,rdi
    0x247b1c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247b1c9: mov    rdi,rbx
    0x247b1cc: pop    rbx
    0x247b1cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247b1c0";
}
// XP2 pending 0x247b1e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247b1e0: mov    eax,DWORD PTR [rdi+0x8]
    0x247b1e3: ret
    */
    throw "TODO: reconstruct 0x247b1e0";
}
// XP2 pending 0x247b1f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247b1f0: lea    rax,[rip+0x996fe0]        # 2e121d7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x727>
    0x247b1f7: ret
    */
    throw "TODO: reconstruct 0x247b1f0";
}
// XP2 pending 0x247b200
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247b200: ret
    */
    throw "TODO: reconstruct 0x247b200";
}
// XP2 pending 0x247b210
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247b210: mov    al,0x1
    0x247b212: ret
    */
    throw "TODO: reconstruct 0x247b210";
}
// XP2 pending 0x247b220
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247b220: push   r15
    0x247b222: push   r14
    0x247b224: push   rbx
    0x247b225: sub    rsp,0x20
    0x247b229: mov    r14,rdx
    0x247b22c: mov    rbx,rdi
    0x247b22f: lea    r15,[rsp+0x8]
    0x247b234: mov    rdi,r15
    0x247b237: call   1e0cb40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::Allocator()@plt>
    0x247b23c: lea    rdi,[rsp+0x10]
    0x247b241: mov    rsi,r15
    0x247b244: call   1f35e90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational> const&)@plt>
    0x247b249: mov    rdi,QWORD PTR [rsp+0x10]
    0x247b24e: test   rdi,rdi
    0x247b251: je     247b276
    0x247b253: mov    rsi,r14
    0x247b256: call   1ece490 <GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247b25b: mov    rax,QWORD PTR [rsp+0x10]
    0x247b260: mov    QWORD PTR [rbx],rax
    0x247b263: mov    rax,QWORD PTR [rsp+0x18]
    0x247b268: mov    QWORD PTR [rbx+0x8],rax
    0x247b26c: xorps  xmm0,xmm0
    0x247b26f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247b274: jmp    247b27c
    0x247b276: xorps  xmm0,xmm0
    0x247b279: movups XMMWORD PTR [rbx],xmm0
    0x247b27c: lea    rdi,[rsp+0x10]
    0x247b281: call   1e788d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::~shared_ptr()@plt>
    0x247b286: lea    rdi,[rsp+0x8]
    0x247b28b: call   1faa8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::~Allocator()@plt>
    0x247b290: mov    rax,rbx
    0x247b293: add    rsp,0x20
    0x247b297: pop    rbx
    0x247b298: pop    r14
    0x247b29a: pop    r15
    0x247b29c: ret
    0x247b29d: mov    rbx,rax
    0x247b2a0: lea    rdi,[rsp+0x10]
    0x247b2a5: call   1e788d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::~shared_ptr()@plt>
    0x247b2aa: jmp    247b2af
    0x247b2ac: mov    rbx,rax
    0x247b2af: lea    rdi,[rsp+0x8]
    0x247b2b4: call   1faa8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::~Allocator()@plt>
    0x247b2b9: mov    rdi,rbx
    0x247b2bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247b220";
}
// XP2 pending 0x247b2d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247b2d0: xor    eax,eax
    0x247b2d2: cmp    QWORD PTR [rsi],0x0
    0x247b2d6: sete   al
    0x247b2d9: lea    eax,[rax+rax*4]
    0x247b2dc: ret
    */
    throw "TODO: reconstruct 0x247b2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>
// XP2 pending 0x247b600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::EffectFactory() {
    /* XP2 assembly
    0x247b600: push   r14
    0x247b602: push   rbx
    0x247b603: push   rax
    0x247b604: mov    rbx,rdi
    0x247b607: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247b60c: mov    rax,QWORD PTR [rip+0x168c8dd]        # 3b07ef0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>+0x91f08>
    0x247b613: add    rax,0x10
    0x247b617: mov    QWORD PTR [rbx],rax
    0x247b61a: lea    rdi,[rip+0xa1bff0]        # 2e97611 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1ee1>
    0x247b621: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247b626: mov    DWORD PTR [rbx+0x8],eax
    0x247b629: add    rsp,0x8
    0x247b62d: pop    rbx
    0x247b62e: pop    r14
    0x247b630: ret
    0x247b631: mov    r14,rax
    0x247b634: mov    rdi,rbx
    0x247b637: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247b63c: mov    rdi,r14
    0x247b63f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247b600";
}
// XP2 pending 0x247b720
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::~EffectFactory() {
    /* XP2 assembly
    0x247b720: push   rbx
    0x247b721: mov    rbx,rdi
    0x247b724: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247b729: mov    rdi,rbx
    0x247b72c: pop    rbx
    0x247b72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247b720";
}
// XP2 pending 0x247b740
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::GetTypeId() const {
    /* XP2 assembly
    0x247b740: mov    eax,DWORD PTR [rdi+0x8]
    0x247b743: ret
    */
    throw "TODO: reconstruct 0x247b740";
}
// XP2 pending 0x247b750
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::GetTypeName() const {
    /* XP2 assembly
    0x247b750: lea    rax,[rip+0xa1beba]        # 2e97611 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1ee1>
    0x247b757: ret
    */
    throw "TODO: reconstruct 0x247b750";
}
// XP2 pending 0x247b760
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247b760: ret
    */
    throw "TODO: reconstruct 0x247b760";
}
// XP2 pending 0x247b770
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247b770: mov    al,0x1
    0x247b772: ret
    */
    throw "TODO: reconstruct 0x247b770";
}
// XP2 pending 0x247b780
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247b780: push   r15
    0x247b782: push   r14
    0x247b784: push   rbx
    0x247b785: sub    rsp,0x20
    0x247b789: mov    r14,rdx
    0x247b78c: mov    rbx,rdi
    0x247b78f: lea    r15,[rsp+0x8]
    0x247b794: mov    rdi,r15
    0x247b797: call   1e59830 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::Allocator()@plt>
    0x247b79c: lea    rdi,[rsp+0x10]
    0x247b7a1: mov    rsi,r15
    0x247b7a4: call   1e9c0c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic> const&)@plt>
    0x247b7a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247b7ae: test   rdi,rdi
    0x247b7b1: je     247b7d6
    0x247b7b3: mov    rsi,r14
    0x247b7b6: call   1efb810 <GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247b7bb: mov    rax,QWORD PTR [rsp+0x10]
    0x247b7c0: mov    QWORD PTR [rbx],rax
    0x247b7c3: mov    rax,QWORD PTR [rsp+0x18]
    0x247b7c8: mov    QWORD PTR [rbx+0x8],rax
    0x247b7cc: xorps  xmm0,xmm0
    0x247b7cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247b7d4: jmp    247b7dc
    0x247b7d6: xorps  xmm0,xmm0
    0x247b7d9: movups XMMWORD PTR [rbx],xmm0
    0x247b7dc: lea    rdi,[rsp+0x10]
    0x247b7e1: call   1ed1ef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::~shared_ptr()@plt>
    0x247b7e6: lea    rdi,[rsp+0x8]
    0x247b7eb: call   1ea6560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::~Allocator()@plt>
    0x247b7f0: mov    rax,rbx
    0x247b7f3: add    rsp,0x20
    0x247b7f7: pop    rbx
    0x247b7f8: pop    r14
    0x247b7fa: pop    r15
    0x247b7fc: ret
    0x247b7fd: mov    rbx,rax
    0x247b800: lea    rdi,[rsp+0x10]
    0x247b805: call   1ed1ef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::~shared_ptr()@plt>
    0x247b80a: jmp    247b80f
    0x247b80c: mov    rbx,rax
    0x247b80f: lea    rdi,[rsp+0x8]
    0x247b814: call   1ea6560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::~Allocator()@plt>
    0x247b819: mov    rdi,rbx
    0x247b81c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247b780";
}
// XP2 pending 0x247b830
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247b830: xor    eax,eax
    0x247b832: cmp    QWORD PTR [rsi],0x0
    0x247b836: sete   al
    0x247b839: lea    eax,[rax+rax*4]
    0x247b83c: ret
    */
    throw "TODO: reconstruct 0x247b830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>
// XP2 pending 0x247bb60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247bb60: push   r14
    0x247bb62: push   rbx
    0x247bb63: push   rax
    0x247bb64: mov    rbx,rdi
    0x247bb67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247bb6c: mov    rax,QWORD PTR [rip+0x168c90d]        # 3b08480 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>+0x923d8>
    0x247bb73: add    rax,0x10
    0x247bb77: mov    QWORD PTR [rbx],rax
    0x247bb7a: lea    rdi,[rip+0xa1badb]        # 2e9765c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f2c>
    0x247bb81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247bb86: mov    DWORD PTR [rbx+0x8],eax
    0x247bb89: add    rsp,0x8
    0x247bb8d: pop    rbx
    0x247bb8e: pop    r14
    0x247bb90: ret
    0x247bb91: mov    r14,rax
    0x247bb94: mov    rdi,rbx
    0x247bb97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247bb9c: mov    rdi,r14
    0x247bb9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247bb60";
}
// XP2 pending 0x247bc80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247bc80: push   rbx
    0x247bc81: mov    rbx,rdi
    0x247bc84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247bc89: mov    rdi,rbx
    0x247bc8c: pop    rbx
    0x247bc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247bc80";
}
// XP2 pending 0x247bca0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247bca0: mov    eax,DWORD PTR [rdi+0x8]
    0x247bca3: ret
    */
    throw "TODO: reconstruct 0x247bca0";
}
// XP2 pending 0x247bcb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247bcb0: lea    rax,[rip+0xa1b9a5]        # 2e9765c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f2c>
    0x247bcb7: ret
    */
    throw "TODO: reconstruct 0x247bcb0";
}
// XP2 pending 0x247bcc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247bcc0: ret
    */
    throw "TODO: reconstruct 0x247bcc0";
}
// XP2 pending 0x247bcd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247bcd0: mov    al,0x1
    0x247bcd2: ret
    */
    throw "TODO: reconstruct 0x247bcd0";
}
// XP2 pending 0x247bce0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247bce0: push   r15
    0x247bce2: push   r14
    0x247bce4: push   rbx
    0x247bce5: sub    rsp,0x20
    0x247bce9: mov    r14,rdx
    0x247bcec: mov    rbx,rdi
    0x247bcef: lea    r15,[rsp+0x8]
    0x247bcf4: mov    rdi,r15
    0x247bcf7: call   1e179f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::Allocator()@plt>
    0x247bcfc: lea    rdi,[rsp+0x10]
    0x247bd01: mov    rsi,r15
    0x247bd04: call   1e28bd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational> const&)@plt>
    0x247bd09: mov    rdi,QWORD PTR [rsp+0x10]
    0x247bd0e: test   rdi,rdi
    0x247bd11: je     247bd36
    0x247bd13: mov    rsi,r14
    0x247bd16: call   1f75c10 <GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247bd1b: mov    rax,QWORD PTR [rsp+0x10]
    0x247bd20: mov    QWORD PTR [rbx],rax
    0x247bd23: mov    rax,QWORD PTR [rsp+0x18]
    0x247bd28: mov    QWORD PTR [rbx+0x8],rax
    0x247bd2c: xorps  xmm0,xmm0
    0x247bd2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247bd34: jmp    247bd3c
    0x247bd36: xorps  xmm0,xmm0
    0x247bd39: movups XMMWORD PTR [rbx],xmm0
    0x247bd3c: lea    rdi,[rsp+0x10]
    0x247bd41: call   1f990f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::~shared_ptr()@plt>
    0x247bd46: lea    rdi,[rsp+0x8]
    0x247bd4b: call   1e389b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::~Allocator()@plt>
    0x247bd50: mov    rax,rbx
    0x247bd53: add    rsp,0x20
    0x247bd57: pop    rbx
    0x247bd58: pop    r14
    0x247bd5a: pop    r15
    0x247bd5c: ret
    0x247bd5d: mov    rbx,rax
    0x247bd60: lea    rdi,[rsp+0x10]
    0x247bd65: call   1f990f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::~shared_ptr()@plt>
    0x247bd6a: jmp    247bd6f
    0x247bd6c: mov    rbx,rax
    0x247bd6f: lea    rdi,[rsp+0x8]
    0x247bd74: call   1e389b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::~Allocator()@plt>
    0x247bd79: mov    rdi,rbx
    0x247bd7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247bce0";
}
// XP2 pending 0x247bd90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247bd90: xor    eax,eax
    0x247bd92: cmp    QWORD PTR [rsi],0x0
    0x247bd96: sete   al
    0x247bd99: lea    eax,[rax+rax*4]
    0x247bd9c: ret
    */
    throw "TODO: reconstruct 0x247bd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>
// XP2 pending 0x247c100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247c100: push   r14
    0x247c102: push   rbx
    0x247c103: push   rax
    0x247c104: mov    rbx,rdi
    0x247c107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247c10c: mov    rax,QWORD PTR [rip+0x16975f5]        # 3b13708 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>+0x9d5a0>
    0x247c113: add    rax,0x10
    0x247c117: mov    QWORD PTR [rbx],rax
    0x247c11a: lea    rdi,[rip+0xa1b58b]        # 2e976ac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f7c>
    0x247c121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247c126: mov    DWORD PTR [rbx+0x8],eax
    0x247c129: add    rsp,0x8
    0x247c12d: pop    rbx
    0x247c12e: pop    r14
    0x247c130: ret
    0x247c131: mov    r14,rax
    0x247c134: mov    rdi,rbx
    0x247c137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247c13c: mov    rdi,r14
    0x247c13f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247c100";
}
// XP2 pending 0x247c220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247c220: push   rbx
    0x247c221: mov    rbx,rdi
    0x247c224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247c229: mov    rdi,rbx
    0x247c22c: pop    rbx
    0x247c22d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247c220";
}
// XP2 pending 0x247c240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247c240: mov    eax,DWORD PTR [rdi+0x8]
    0x247c243: ret
    */
    throw "TODO: reconstruct 0x247c240";
}
// XP2 pending 0x247c250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247c250: lea    rax,[rip+0xa1b455]        # 2e976ac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f7c>
    0x247c257: ret
    */
    throw "TODO: reconstruct 0x247c250";
}
// XP2 pending 0x247c260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247c260: ret
    */
    throw "TODO: reconstruct 0x247c260";
}
// XP2 pending 0x247c270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247c270: mov    al,0x1
    0x247c272: ret
    */
    throw "TODO: reconstruct 0x247c270";
}
// XP2 pending 0x247c280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247c280: push   r15
    0x247c282: push   r14
    0x247c284: push   rbx
    0x247c285: sub    rsp,0x20
    0x247c289: mov    r14,rdx
    0x247c28c: mov    rbx,rdi
    0x247c28f: lea    r15,[rsp+0x8]
    0x247c294: mov    rdi,r15
    0x247c297: call   1f0bbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::Allocator()@plt>
    0x247c29c: lea    rdi,[rsp+0x10]
    0x247c2a1: mov    rsi,r15
    0x247c2a4: call   1ec9760 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational> const&)@plt>
    0x247c2a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247c2ae: test   rdi,rdi
    0x247c2b1: je     247c2d6
    0x247c2b3: mov    rsi,r14
    0x247c2b6: call   1e98a50 <GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247c2bb: mov    rax,QWORD PTR [rsp+0x10]
    0x247c2c0: mov    QWORD PTR [rbx],rax
    0x247c2c3: mov    rax,QWORD PTR [rsp+0x18]
    0x247c2c8: mov    QWORD PTR [rbx+0x8],rax
    0x247c2cc: xorps  xmm0,xmm0
    0x247c2cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247c2d4: jmp    247c2dc
    0x247c2d6: xorps  xmm0,xmm0
    0x247c2d9: movups XMMWORD PTR [rbx],xmm0
    0x247c2dc: lea    rdi,[rsp+0x10]
    0x247c2e1: call   1e39d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::~shared_ptr()@plt>
    0x247c2e6: lea    rdi,[rsp+0x8]
    0x247c2eb: call   1e39780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::~Allocator()@plt>
    0x247c2f0: mov    rax,rbx
    0x247c2f3: add    rsp,0x20
    0x247c2f7: pop    rbx
    0x247c2f8: pop    r14
    0x247c2fa: pop    r15
    0x247c2fc: ret
    0x247c2fd: mov    rbx,rax
    0x247c300: lea    rdi,[rsp+0x10]
    0x247c305: call   1e39d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::~shared_ptr()@plt>
    0x247c30a: jmp    247c30f
    0x247c30c: mov    rbx,rax
    0x247c30f: lea    rdi,[rsp+0x8]
    0x247c314: call   1e39780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::~Allocator()@plt>
    0x247c319: mov    rdi,rbx
    0x247c31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247c280";
}
// XP2 pending 0x247c330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247c330: xor    eax,eax
    0x247c332: cmp    QWORD PTR [rsi],0x0
    0x247c336: sete   al
    0x247c339: lea    eax,[rax+rax*4]
    0x247c33c: ret
    */
    throw "TODO: reconstruct 0x247c330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>
// XP2 pending 0x247c6a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::EffectFactory() {
    /* XP2 assembly
    0x247c6a0: push   r14
    0x247c6a2: push   rbx
    0x247c6a3: push   rax
    0x247c6a4: mov    rbx,rdi
    0x247c6a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247c6ac: mov    rax,QWORD PTR [rip+0x1689f7d]        # 3b06630 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>+0x90408>
    0x247c6b3: add    rax,0x10
    0x247c6b7: mov    QWORD PTR [rbx],rax
    0x247c6ba: lea    rdi,[rip+0xa1b03c]        # 2e976fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1fcd>
    0x247c6c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247c6c6: mov    DWORD PTR [rbx+0x8],eax
    0x247c6c9: add    rsp,0x8
    0x247c6cd: pop    rbx
    0x247c6ce: pop    r14
    0x247c6d0: ret
    0x247c6d1: mov    r14,rax
    0x247c6d4: mov    rdi,rbx
    0x247c6d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247c6dc: mov    rdi,r14
    0x247c6df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247c6a0";
}
// XP2 pending 0x247c7c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::~EffectFactory() {
    /* XP2 assembly
    0x247c7c0: push   rbx
    0x247c7c1: mov    rbx,rdi
    0x247c7c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247c7c9: mov    rdi,rbx
    0x247c7cc: pop    rbx
    0x247c7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247c7c0";
}
// XP2 pending 0x247c7e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::GetTypeId() const {
    /* XP2 assembly
    0x247c7e0: mov    eax,DWORD PTR [rdi+0x8]
    0x247c7e3: ret
    */
    throw "TODO: reconstruct 0x247c7e0";
}
// XP2 pending 0x247c7f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::GetTypeName() const {
    /* XP2 assembly
    0x247c7f0: lea    rax,[rip+0xa1af06]        # 2e976fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1fcd>
    0x247c7f7: ret
    */
    throw "TODO: reconstruct 0x247c7f0";
}
// XP2 pending 0x247c800
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247c800: ret
    */
    throw "TODO: reconstruct 0x247c800";
}
// XP2 pending 0x247c810
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247c810: mov    al,0x1
    0x247c812: ret
    */
    throw "TODO: reconstruct 0x247c810";
}
// XP2 pending 0x247c820
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247c820: push   r15
    0x247c822: push   r14
    0x247c824: push   rbx
    0x247c825: sub    rsp,0x20
    0x247c829: mov    r14,rdx
    0x247c82c: mov    rbx,rdi
    0x247c82f: lea    r15,[rsp+0x8]
    0x247c834: mov    rdi,r15
    0x247c837: call   1f9db90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::Allocator()@plt>
    0x247c83c: lea    rdi,[rsp+0x10]
    0x247c841: mov    rsi,r15
    0x247c844: call   1f6b0e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational> const&)@plt>
    0x247c849: mov    rdi,QWORD PTR [rsp+0x10]
    0x247c84e: test   rdi,rdi
    0x247c851: je     247c876
    0x247c853: mov    rsi,r14
    0x247c856: call   1efb800 <GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247c85b: mov    rax,QWORD PTR [rsp+0x10]
    0x247c860: mov    QWORD PTR [rbx],rax
    0x247c863: mov    rax,QWORD PTR [rsp+0x18]
    0x247c868: mov    QWORD PTR [rbx+0x8],rax
    0x247c86c: xorps  xmm0,xmm0
    0x247c86f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247c874: jmp    247c87c
    0x247c876: xorps  xmm0,xmm0
    0x247c879: movups XMMWORD PTR [rbx],xmm0
    0x247c87c: lea    rdi,[rsp+0x10]
    0x247c881: call   1e23ea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::~shared_ptr()@plt>
    0x247c886: lea    rdi,[rsp+0x8]
    0x247c88b: call   1f6ab60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::~Allocator()@plt>
    0x247c890: mov    rax,rbx
    0x247c893: add    rsp,0x20
    0x247c897: pop    rbx
    0x247c898: pop    r14
    0x247c89a: pop    r15
    0x247c89c: ret
    0x247c89d: mov    rbx,rax
    0x247c8a0: lea    rdi,[rsp+0x10]
    0x247c8a5: call   1e23ea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::~shared_ptr()@plt>
    0x247c8aa: jmp    247c8af
    0x247c8ac: mov    rbx,rax
    0x247c8af: lea    rdi,[rsp+0x8]
    0x247c8b4: call   1f6ab60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::~Allocator()@plt>
    0x247c8b9: mov    rdi,rbx
    0x247c8bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247c820";
}
// XP2 pending 0x247c8d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247c8d0: xor    eax,eax
    0x247c8d2: cmp    QWORD PTR [rsi],0x0
    0x247c8d6: sete   al
    0x247c8d9: lea    eax,[rax+rax*4]
    0x247c8dc: ret
    */
    throw "TODO: reconstruct 0x247c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>
// XP2 pending 0x247cc40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x247cc40: push   r14
    0x247cc42: push   rbx
    0x247cc43: push   rax
    0x247cc44: mov    rbx,rdi
    0x247cc47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247cc4c: mov    rax,QWORD PTR [rip+0x168a0dd]        # 3b06d30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>+0x90a48>
    0x247cc53: add    rax,0x10
    0x247cc57: mov    QWORD PTR [rbx],rax
    0x247cc5a: lea    rdi,[rip+0x9955d0]        # 2e12231 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x781>
    0x247cc61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247cc66: mov    DWORD PTR [rbx+0x8],eax
    0x247cc69: add    rsp,0x8
    0x247cc6d: pop    rbx
    0x247cc6e: pop    r14
    0x247cc70: ret
    0x247cc71: mov    r14,rax
    0x247cc74: mov    rdi,rbx
    0x247cc77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247cc7c: mov    rdi,r14
    0x247cc7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247cc40";
}
// XP2 pending 0x247cd60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x247cd60: push   rbx
    0x247cd61: mov    rbx,rdi
    0x247cd64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247cd69: mov    rdi,rbx
    0x247cd6c: pop    rbx
    0x247cd6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247cd60";
}
// XP2 pending 0x247cd80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x247cd80: mov    eax,DWORD PTR [rdi+0x8]
    0x247cd83: ret
    */
    throw "TODO: reconstruct 0x247cd80";
}
// XP2 pending 0x247cd90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x247cd90: lea    rax,[rip+0x99549a]        # 2e12231 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x781>
    0x247cd97: ret
    */
    throw "TODO: reconstruct 0x247cd90";
}
// XP2 pending 0x247cda0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247cda0: ret
    */
    throw "TODO: reconstruct 0x247cda0";
}
// XP2 pending 0x247cdb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247cdb0: mov    al,0x1
    0x247cdb2: ret
    */
    throw "TODO: reconstruct 0x247cdb0";
}
// XP2 pending 0x247cdc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247cdc0: push   r15
    0x247cdc2: push   r14
    0x247cdc4: push   rbx
    0x247cdc5: sub    rsp,0x20
    0x247cdc9: mov    r14,rdx
    0x247cdcc: mov    rbx,rdi
    0x247cdcf: lea    r15,[rsp+0x8]
    0x247cdd4: mov    rdi,r15
    0x247cdd7: call   1effa50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldChange>::Allocator()@plt>
    0x247cddc: lea    rdi,[rsp+0x10]
    0x247cde1: mov    rsi,r15
    0x247cde4: call   1ef13d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldChange> const&)@plt>
    0x247cde9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247cdee: test   rdi,rdi
    0x247cdf1: je     247ce16
    0x247cdf3: mov    rsi,r14
    0x247cdf6: call   1f75c40 <GameEffects::Effects::AdjustCityYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247cdfb: mov    rax,QWORD PTR [rsp+0x10]
    0x247ce00: mov    QWORD PTR [rbx],rax
    0x247ce03: mov    rax,QWORD PTR [rsp+0x18]
    0x247ce08: mov    QWORD PTR [rbx+0x8],rax
    0x247ce0c: xorps  xmm0,xmm0
    0x247ce0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247ce14: jmp    247ce1c
    0x247ce16: xorps  xmm0,xmm0
    0x247ce19: movups XMMWORD PTR [rbx],xmm0
    0x247ce1c: lea    rdi,[rsp+0x10]
    0x247ce21: call   1edd8c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldChange>::~shared_ptr()@plt>
    0x247ce26: lea    rdi,[rsp+0x8]
    0x247ce2b: call   1f51b60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldChange>::~Allocator()@plt>
    0x247ce30: mov    rax,rbx
    0x247ce33: add    rsp,0x20
    0x247ce37: pop    rbx
    0x247ce38: pop    r14
    0x247ce3a: pop    r15
    0x247ce3c: ret
    0x247ce3d: mov    rbx,rax
    0x247ce40: lea    rdi,[rsp+0x10]
    0x247ce45: call   1edd8c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldChange>::~shared_ptr()@plt>
    0x247ce4a: jmp    247ce4f
    0x247ce4c: mov    rbx,rax
    0x247ce4f: lea    rdi,[rsp+0x8]
    0x247ce54: call   1f51b60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldChange>::~Allocator()@plt>
    0x247ce59: mov    rdi,rbx
    0x247ce5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247cdc0";
}
// XP2 pending 0x247ce70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247ce70: xor    eax,eax
    0x247ce72: cmp    QWORD PTR [rsi],0x0
    0x247ce76: sete   al
    0x247ce79: lea    eax,[rax+rax*4]
    0x247ce7c: ret
    */
    throw "TODO: reconstruct 0x247ce70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>
// XP2 pending 0x247d240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::EffectFactory() {
    /* XP2 assembly
    0x247d240: push   r14
    0x247d242: push   rbx
    0x247d243: push   rax
    0x247d244: mov    rbx,rdi
    0x247d247: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247d24c: mov    rax,QWORD PTR [rip+0x169cee5]        # 3b1a138 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>+0xa3d90>
    0x247d253: add    rax,0x10
    0x247d257: mov    QWORD PTR [rbx],rax
    0x247d25a: lea    rdi,[rip+0xa1a4f0]        # 2e97751 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2021>
    0x247d261: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247d266: mov    DWORD PTR [rbx+0x8],eax
    0x247d269: add    rsp,0x8
    0x247d26d: pop    rbx
    0x247d26e: pop    r14
    0x247d270: ret
    0x247d271: mov    r14,rax
    0x247d274: mov    rdi,rbx
    0x247d277: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247d27c: mov    rdi,r14
    0x247d27f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247d240";
}
// XP2 pending 0x247d360
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::~EffectFactory() {
    /* XP2 assembly
    0x247d360: push   rbx
    0x247d361: mov    rbx,rdi
    0x247d364: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247d369: mov    rdi,rbx
    0x247d36c: pop    rbx
    0x247d36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247d360";
}
// XP2 pending 0x247d380
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::GetTypeId() const {
    /* XP2 assembly
    0x247d380: mov    eax,DWORD PTR [rdi+0x8]
    0x247d383: ret
    */
    throw "TODO: reconstruct 0x247d380";
}
// XP2 pending 0x247d390
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::GetTypeName() const {
    /* XP2 assembly
    0x247d390: lea    rax,[rip+0xa1a3ba]        # 2e97751 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2021>
    0x247d397: ret
    */
    throw "TODO: reconstruct 0x247d390";
}
// XP2 pending 0x247d3a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247d3a0: ret
    */
    throw "TODO: reconstruct 0x247d3a0";
}
// XP2 pending 0x247d3b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247d3b0: mov    al,0x1
    0x247d3b2: ret
    */
    throw "TODO: reconstruct 0x247d3b0";
}
// XP2 pending 0x247d3c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247d3c0: push   r15
    0x247d3c2: push   r14
    0x247d3c4: push   rbx
    0x247d3c5: sub    rsp,0x20
    0x247d3c9: mov    r14,rdx
    0x247d3cc: mov    rbx,rdi
    0x247d3cf: lea    r15,[rsp+0x8]
    0x247d3d4: mov    rdi,r15
    0x247d3d7: call   1f0bd40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::Allocator()@plt>
    0x247d3dc: lea    rdi,[rsp+0x10]
    0x247d3e1: mov    rsi,r15
    0x247d3e4: call   1f1ef50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough> const&)@plt>
    0x247d3e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247d3ee: test   rdi,rdi
    0x247d3f1: je     247d416
    0x247d3f3: mov    rsi,r14
    0x247d3f6: call   1f18b60 <GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247d3fb: mov    rax,QWORD PTR [rsp+0x10]
    0x247d400: mov    QWORD PTR [rbx],rax
    0x247d403: mov    rax,QWORD PTR [rsp+0x18]
    0x247d408: mov    QWORD PTR [rbx+0x8],rax
    0x247d40c: xorps  xmm0,xmm0
    0x247d40f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247d414: jmp    247d41c
    0x247d416: xorps  xmm0,xmm0
    0x247d419: movups XMMWORD PTR [rbx],xmm0
    0x247d41c: lea    rdi,[rsp+0x10]
    0x247d421: call   1fa4a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::~shared_ptr()@plt>
    0x247d426: lea    rdi,[rsp+0x8]
    0x247d42b: call   1ecd810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::~Allocator()@plt>
    0x247d430: mov    rax,rbx
    0x247d433: add    rsp,0x20
    0x247d437: pop    rbx
    0x247d438: pop    r14
    0x247d43a: pop    r15
    0x247d43c: ret
    0x247d43d: mov    rbx,rax
    0x247d440: lea    rdi,[rsp+0x10]
    0x247d445: call   1fa4a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::~shared_ptr()@plt>
    0x247d44a: jmp    247d44f
    0x247d44c: mov    rbx,rax
    0x247d44f: lea    rdi,[rsp+0x8]
    0x247d454: call   1ecd810 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::~Allocator()@plt>
    0x247d459: mov    rdi,rbx
    0x247d45c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247d3c0";
}
// XP2 pending 0x247d470
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247d470: xor    eax,eax
    0x247d472: cmp    QWORD PTR [rsi],0x0
    0x247d476: sete   al
    0x247d479: lea    eax,[rax+rax*4]
    0x247d47c: ret
    */
    throw "TODO: reconstruct 0x247d470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>
// XP2 pending 0x25ee090
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::EffectFactory() {
    /* XP2 assembly
    0x25ee090: push   r14
    0x25ee092: push   rbx
    0x25ee093: push   rax
    0x25ee094: mov    rbx,rdi
    0x25ee097: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ee09c: mov    rax,QWORD PTR [rip+0x152c92d]        # 3b1a9d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>+0x7bc18>
    0x25ee0a3: add    rax,0x10
    0x25ee0a7: mov    QWORD PTR [rbx],rax
    0x25ee0aa: lea    rdi,[rip+0x8b442f]        # 2ea24e0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcdb0>
    0x25ee0b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ee0b6: mov    DWORD PTR [rbx+0x8],eax
    0x25ee0b9: add    rsp,0x8
    0x25ee0bd: pop    rbx
    0x25ee0be: pop    r14
    0x25ee0c0: ret
    0x25ee0c1: mov    r14,rax
    0x25ee0c4: mov    rdi,rbx
    0x25ee0c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ee0cc: mov    rdi,r14
    0x25ee0cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ee090";
}
// XP2 pending 0x25ee1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x25ee1b0: push   rbx
    0x25ee1b1: mov    rbx,rdi
    0x25ee1b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ee1b9: mov    rdi,rbx
    0x25ee1bc: pop    rbx
    0x25ee1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ee1b0";
}
// XP2 pending 0x25ee1d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x25ee1d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ee1d3: ret
    */
    throw "TODO: reconstruct 0x25ee1d0";
}
// XP2 pending 0x25ee1e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x25ee1e0: lea    rax,[rip+0x8b42f9]        # 2ea24e0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcdb0>
    0x25ee1e7: ret
    */
    throw "TODO: reconstruct 0x25ee1e0";
}
// XP2 pending 0x25ee1f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ee1f0: ret
    */
    throw "TODO: reconstruct 0x25ee1f0";
}
// XP2 pending 0x25ee200
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ee200: mov    al,0x1
    0x25ee202: ret
    */
    throw "TODO: reconstruct 0x25ee200";
}
// XP2 pending 0x25ee210
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ee210: push   r15
    0x25ee212: push   r14
    0x25ee214: push   rbx
    0x25ee215: sub    rsp,0x20
    0x25ee219: mov    r14,rdx
    0x25ee21c: mov    rbx,rdi
    0x25ee21f: lea    r15,[rsp+0x8]
    0x25ee224: mov    rdi,r15
    0x25ee227: call   1e293e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::Allocator()@plt>
    0x25ee22c: lea    rdi,[rsp+0x10]
    0x25ee231: mov    rsi,r15
    0x25ee234: call   1f1dd90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding> const&)@plt>
    0x25ee239: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ee23e: test   rdi,rdi
    0x25ee241: je     25ee266
    0x25ee243: mov    rsi,r14
    0x25ee246: call   1f21960 <GameEffects::Effects::AdjustCityYieldFromPoweredBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ee24b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ee250: mov    QWORD PTR [rbx],rax
    0x25ee253: mov    rax,QWORD PTR [rsp+0x18]
    0x25ee258: mov    QWORD PTR [rbx+0x8],rax
    0x25ee25c: xorps  xmm0,xmm0
    0x25ee25f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ee264: jmp    25ee26c
    0x25ee266: xorps  xmm0,xmm0
    0x25ee269: movups XMMWORD PTR [rbx],xmm0
    0x25ee26c: lea    rdi,[rsp+0x10]
    0x25ee271: call   1f77750 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::~shared_ptr()@plt>
    0x25ee276: lea    rdi,[rsp+0x8]
    0x25ee27b: call   1f55840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::~Allocator()@plt>
    0x25ee280: mov    rax,rbx
    0x25ee283: add    rsp,0x20
    0x25ee287: pop    rbx
    0x25ee288: pop    r14
    0x25ee28a: pop    r15
    0x25ee28c: ret
    0x25ee28d: mov    rbx,rax
    0x25ee290: lea    rdi,[rsp+0x10]
    0x25ee295: call   1f77750 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::~shared_ptr()@plt>
    0x25ee29a: jmp    25ee29f
    0x25ee29c: mov    rbx,rax
    0x25ee29f: lea    rdi,[rsp+0x8]
    0x25ee2a4: call   1f55840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::~Allocator()@plt>
    0x25ee2a9: mov    rdi,rbx
    0x25ee2ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ee210";
}
// XP2 pending 0x25ee2c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldFromPoweredBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ee2c0: xor    eax,eax
    0x25ee2c2: cmp    QWORD PTR [rsi],0x0
    0x25ee2c6: sete   al
    0x25ee2c9: lea    eax,[rax+rax*4]
    0x25ee2cc: ret
    */
    throw "TODO: reconstruct 0x25ee2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>
// XP2 pending 0x247d7a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x247d7a0: push   r14
    0x247d7a2: push   rbx
    0x247d7a3: push   rax
    0x247d7a4: mov    rbx,rdi
    0x247d7a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247d7ac: mov    rax,QWORD PTR [rip+0x1697a0d]        # 3b151c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>+0x9ed58>
    0x247d7b3: add    rax,0x10
    0x247d7b7: mov    QWORD PTR [rbx],rax
    0x247d7ba: lea    rdi,[rip+0x994a90]        # 2e12251 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7a1>
    0x247d7c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247d7c6: mov    DWORD PTR [rbx+0x8],eax
    0x247d7c9: add    rsp,0x8
    0x247d7cd: pop    rbx
    0x247d7ce: pop    r14
    0x247d7d0: ret
    0x247d7d1: mov    r14,rax
    0x247d7d4: mov    rdi,rbx
    0x247d7d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247d7dc: mov    rdi,r14
    0x247d7df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247d7a0";
}
// XP2 pending 0x247d8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x247d8c0: push   rbx
    0x247d8c1: mov    rbx,rdi
    0x247d8c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247d8c9: mov    rdi,rbx
    0x247d8cc: pop    rbx
    0x247d8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247d8c0";
}
// XP2 pending 0x247d8e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x247d8e0: mov    eax,DWORD PTR [rdi+0x8]
    0x247d8e3: ret
    */
    throw "TODO: reconstruct 0x247d8e0";
}
// XP2 pending 0x247d8f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x247d8f0: lea    rax,[rip+0x99495a]        # 2e12251 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7a1>
    0x247d8f7: ret
    */
    throw "TODO: reconstruct 0x247d8f0";
}
// XP2 pending 0x247d900
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247d900: ret
    */
    throw "TODO: reconstruct 0x247d900";
}
// XP2 pending 0x247d910
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247d910: mov    al,0x1
    0x247d912: ret
    */
    throw "TODO: reconstruct 0x247d910";
}
// XP2 pending 0x247d920
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247d920: push   r15
    0x247d922: push   r14
    0x247d924: push   rbx
    0x247d925: sub    rsp,0x20
    0x247d929: mov    r14,rdx
    0x247d92c: mov    rbx,rdi
    0x247d92f: lea    r15,[rsp+0x8]
    0x247d934: mov    rdi,r15
    0x247d937: call   1f526d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifier>::Allocator()@plt>
    0x247d93c: lea    rdi,[rsp+0x10]
    0x247d941: mov    rsi,r15
    0x247d944: call   1e96110 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifier> const&)@plt>
    0x247d949: mov    rdi,QWORD PTR [rsp+0x10]
    0x247d94e: test   rdi,rdi
    0x247d951: je     247d976
    0x247d953: mov    rsi,r14
    0x247d956: call   1f86260 <GameEffects::Effects::AdjustCityYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247d95b: mov    rax,QWORD PTR [rsp+0x10]
    0x247d960: mov    QWORD PTR [rbx],rax
    0x247d963: mov    rax,QWORD PTR [rsp+0x18]
    0x247d968: mov    QWORD PTR [rbx+0x8],rax
    0x247d96c: xorps  xmm0,xmm0
    0x247d96f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247d974: jmp    247d97c
    0x247d976: xorps  xmm0,xmm0
    0x247d979: movups XMMWORD PTR [rbx],xmm0
    0x247d97c: lea    rdi,[rsp+0x10]
    0x247d981: call   1f266a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifier>::~shared_ptr()@plt>
    0x247d986: lea    rdi,[rsp+0x8]
    0x247d98b: call   1ec0a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifier>::~Allocator()@plt>
    0x247d990: mov    rax,rbx
    0x247d993: add    rsp,0x20
    0x247d997: pop    rbx
    0x247d998: pop    r14
    0x247d99a: pop    r15
    0x247d99c: ret
    0x247d99d: mov    rbx,rax
    0x247d9a0: lea    rdi,[rsp+0x10]
    0x247d9a5: call   1f266a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifier>::~shared_ptr()@plt>
    0x247d9aa: jmp    247d9af
    0x247d9ac: mov    rbx,rax
    0x247d9af: lea    rdi,[rsp+0x8]
    0x247d9b4: call   1ec0a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifier>::~Allocator()@plt>
    0x247d9b9: mov    rdi,rbx
    0x247d9bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247d920";
}
// XP2 pending 0x247d9d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247d9d0: xor    eax,eax
    0x247d9d2: cmp    QWORD PTR [rsi],0x0
    0x247d9d6: sete   al
    0x247d9d9: lea    eax,[rax+rax*4]
    0x247d9dc: ret
    */
    throw "TODO: reconstruct 0x247d9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>
// XP2 pending 0x247dda0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::EffectFactory() {
    /* XP2 assembly
    0x247dda0: push   r14
    0x247dda2: push   rbx
    0x247dda3: push   rax
    0x247dda4: mov    rbx,rdi
    0x247dda7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247ddac: mov    rax,QWORD PTR [rip+0x168e1d5]        # 3b0bf88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>+0x95a60>
    0x247ddb3: add    rax,0x10
    0x247ddb7: mov    QWORD PTR [rbx],rax
    0x247ddba: lea    rdi,[rip+0xa199d3]        # 2e97794 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2064>
    0x247ddc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247ddc6: mov    DWORD PTR [rbx+0x8],eax
    0x247ddc9: add    rsp,0x8
    0x247ddcd: pop    rbx
    0x247ddce: pop    r14
    0x247ddd0: ret
    0x247ddd1: mov    r14,rax
    0x247ddd4: mov    rdi,rbx
    0x247ddd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247dddc: mov    rdi,r14
    0x247dddf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247dda0";
}
// XP2 pending 0x247dec0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::~EffectFactory() {
    /* XP2 assembly
    0x247dec0: push   rbx
    0x247dec1: mov    rbx,rdi
    0x247dec4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247dec9: mov    rdi,rbx
    0x247decc: pop    rbx
    0x247decd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247dec0";
}
// XP2 pending 0x247dee0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::GetTypeId() const {
    /* XP2 assembly
    0x247dee0: mov    eax,DWORD PTR [rdi+0x8]
    0x247dee3: ret
    */
    throw "TODO: reconstruct 0x247dee0";
}
// XP2 pending 0x247def0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::GetTypeName() const {
    /* XP2 assembly
    0x247def0: lea    rax,[rip+0xa1989d]        # 2e97794 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2064>
    0x247def7: ret
    */
    throw "TODO: reconstruct 0x247def0";
}
// XP2 pending 0x247df00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247df00: ret
    */
    throw "TODO: reconstruct 0x247df00";
}
// XP2 pending 0x247df10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247df10: mov    al,0x1
    0x247df12: ret
    */
    throw "TODO: reconstruct 0x247df10";
}
// XP2 pending 0x247df20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247df20: push   r15
    0x247df22: push   r14
    0x247df24: push   rbx
    0x247df25: sub    rsp,0x20
    0x247df29: mov    r14,rdx
    0x247df2c: mov    rbx,rdi
    0x247df2f: lea    r15,[rsp+0x8]
    0x247df34: mov    rdi,r15
    0x247df37: call   1f23b10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::Allocator()@plt>
    0x247df3c: lea    rdi,[rsp+0x10]
    0x247df41: mov    rsi,r15
    0x247df44: call   1ec6a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierFromFaith> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierFromFaith>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierFromFaith> const&)@plt>
    0x247df49: mov    rdi,QWORD PTR [rsp+0x10]
    0x247df4e: test   rdi,rdi
    0x247df51: je     247df76
    0x247df53: mov    rsi,r14
    0x247df56: call   1f33490 <GameEffects::Effects::AdjustCityYieldModifierFromFaith::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247df5b: mov    rax,QWORD PTR [rsp+0x10]
    0x247df60: mov    QWORD PTR [rbx],rax
    0x247df63: mov    rax,QWORD PTR [rsp+0x18]
    0x247df68: mov    QWORD PTR [rbx+0x8],rax
    0x247df6c: xorps  xmm0,xmm0
    0x247df6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247df74: jmp    247df7c
    0x247df76: xorps  xmm0,xmm0
    0x247df79: movups XMMWORD PTR [rbx],xmm0
    0x247df7c: lea    rdi,[rsp+0x10]
    0x247df81: call   1e3a610 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::~shared_ptr()@plt>
    0x247df86: lea    rdi,[rsp+0x8]
    0x247df8b: call   1f45000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::~Allocator()@plt>
    0x247df90: mov    rax,rbx
    0x247df93: add    rsp,0x20
    0x247df97: pop    rbx
    0x247df98: pop    r14
    0x247df9a: pop    r15
    0x247df9c: ret
    0x247df9d: mov    rbx,rax
    0x247dfa0: lea    rdi,[rsp+0x10]
    0x247dfa5: call   1e3a610 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::~shared_ptr()@plt>
    0x247dfaa: jmp    247dfaf
    0x247dfac: mov    rbx,rax
    0x247dfaf: lea    rdi,[rsp+0x8]
    0x247dfb4: call   1f45000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::~Allocator()@plt>
    0x247dfb9: mov    rdi,rbx
    0x247dfbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247df20";
}
// XP2 pending 0x247dfd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierFromFaith>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247dfd0: xor    eax,eax
    0x247dfd2: cmp    QWORD PTR [rsi],0x0
    0x247dfd6: sete   al
    0x247dfd9: lea    eax,[rax+rax*4]
    0x247dfdc: ret
    */
    throw "TODO: reconstruct 0x247dfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>
// XP2 pending 0x257eea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::EffectFactory() {
    /* XP2 assembly
    0x257eea0: push   r14
    0x257eea2: push   rbx
    0x257eea3: push   rax
    0x257eea4: mov    rbx,rdi
    0x257eea7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257eeac: mov    rax,QWORD PTR [rip+0x1587ce5]        # 3b06b98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>+0x73bb0>
    0x257eeb3: add    rax,0x10
    0x257eeb7: mov    QWORD PTR [rbx],rax
    0x257eeba: lea    rdi,[rip+0x91f17a]        # 2e9e03b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x890b>
    0x257eec1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257eec6: mov    DWORD PTR [rbx+0x8],eax
    0x257eec9: add    rsp,0x8
    0x257eecd: pop    rbx
    0x257eece: pop    r14
    0x257eed0: ret
    0x257eed1: mov    r14,rax
    0x257eed4: mov    rdi,rbx
    0x257eed7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257eedc: mov    rdi,r14
    0x257eedf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257eea0";
}
// XP2 pending 0x257efc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::~EffectFactory() {
    /* XP2 assembly
    0x257efc0: push   rbx
    0x257efc1: mov    rbx,rdi
    0x257efc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257efc9: mov    rdi,rbx
    0x257efcc: pop    rbx
    0x257efcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257efc0";
}
// XP2 pending 0x257efe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::GetTypeId() const {
    /* XP2 assembly
    0x257efe0: mov    eax,DWORD PTR [rdi+0x8]
    0x257efe3: ret
    */
    throw "TODO: reconstruct 0x257efe0";
}
// XP2 pending 0x257eff0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::GetTypeName() const {
    /* XP2 assembly
    0x257eff0: lea    rax,[rip+0x91f044]        # 2e9e03b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x890b>
    0x257eff7: ret
    */
    throw "TODO: reconstruct 0x257eff0";
}
// XP2 pending 0x257f000
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257f000: ret
    */
    throw "TODO: reconstruct 0x257f000";
}
// XP2 pending 0x257f010
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257f010: mov    al,0x1
    0x257f012: ret
    */
    throw "TODO: reconstruct 0x257f010";
}
// XP2 pending 0x257f020
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257f020: push   r15
    0x257f022: push   r14
    0x257f024: push   rbx
    0x257f025: sub    rsp,0x20
    0x257f029: mov    r14,rdx
    0x257f02c: mov    rbx,rdi
    0x257f02f: lea    r15,[rsp+0x8]
    0x257f034: mov    rdi,r15
    0x257f037: call   1e6bf10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::Allocator()@plt>
    0x257f03c: lea    rdi,[rsp+0x10]
    0x257f041: mov    rsi,r15
    0x257f044: call   1f98920 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle> const&)@plt>
    0x257f049: mov    rdi,QWORD PTR [rsp+0x10]
    0x257f04e: test   rdi,rdi
    0x257f051: je     257f076
    0x257f053: mov    rsi,r14
    0x257f056: call   1f75770 <GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257f05b: mov    rax,QWORD PTR [rsp+0x10]
    0x257f060: mov    QWORD PTR [rbx],rax
    0x257f063: mov    rax,QWORD PTR [rsp+0x18]
    0x257f068: mov    QWORD PTR [rbx+0x8],rax
    0x257f06c: xorps  xmm0,xmm0
    0x257f06f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257f074: jmp    257f07c
    0x257f076: xorps  xmm0,xmm0
    0x257f079: movups XMMWORD PTR [rbx],xmm0
    0x257f07c: lea    rdi,[rsp+0x10]
    0x257f081: call   1e20da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::~shared_ptr()@plt>
    0x257f086: lea    rdi,[rsp+0x8]
    0x257f08b: call   1f5cc50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::~Allocator()@plt>
    0x257f090: mov    rax,rbx
    0x257f093: add    rsp,0x20
    0x257f097: pop    rbx
    0x257f098: pop    r14
    0x257f09a: pop    r15
    0x257f09c: ret
    0x257f09d: mov    rbx,rax
    0x257f0a0: lea    rdi,[rsp+0x10]
    0x257f0a5: call   1e20da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::~shared_ptr()@plt>
    0x257f0aa: jmp    257f0af
    0x257f0ac: mov    rbx,rax
    0x257f0af: lea    rdi,[rsp+0x8]
    0x257f0b4: call   1f5cc50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::~Allocator()@plt>
    0x257f0b9: mov    rdi,rbx
    0x257f0bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257f020";
}
// XP2 pending 0x257f0d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257f0d0: xor    eax,eax
    0x257f0d2: cmp    QWORD PTR [rsi],0x0
    0x257f0d6: sete   al
    0x257f0d9: lea    eax,[rax+rax*4]
    0x257f0dc: ret
    */
    throw "TODO: reconstruct 0x257f0d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>
// XP2 pending 0x247e300
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::EffectFactory() {
    /* XP2 assembly
    0x247e300: push   r14
    0x247e302: push   rbx
    0x247e303: push   rax
    0x247e304: mov    rbx,rdi
    0x247e307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247e30c: mov    rax,QWORD PTR [rip+0x169246d]        # 3b10780 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>+0x9a198>
    0x247e313: add    rax,0x10
    0x247e317: mov    QWORD PTR [rbx],rax
    0x247e31a: lea    rdi,[rip+0x993f52]        # 2e12273 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7c3>
    0x247e321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247e326: mov    DWORD PTR [rbx+0x8],eax
    0x247e329: add    rsp,0x8
    0x247e32d: pop    rbx
    0x247e32e: pop    r14
    0x247e330: ret
    0x247e331: mov    r14,rax
    0x247e334: mov    rdi,rbx
    0x247e337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247e33c: mov    rdi,r14
    0x247e33f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247e300";
}
// XP2 pending 0x247e420
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x247e420: push   rbx
    0x247e421: mov    rbx,rdi
    0x247e424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247e429: mov    rdi,rbx
    0x247e42c: pop    rbx
    0x247e42d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247e420";
}
// XP2 pending 0x247e440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x247e440: mov    eax,DWORD PTR [rdi+0x8]
    0x247e443: ret
    */
    throw "TODO: reconstruct 0x247e440";
}
// XP2 pending 0x247e450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x247e450: lea    rax,[rip+0x993e1c]        # 2e12273 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7c3>
    0x247e457: ret
    */
    throw "TODO: reconstruct 0x247e450";
}
// XP2 pending 0x247e460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247e460: ret
    */
    throw "TODO: reconstruct 0x247e460";
}
// XP2 pending 0x247e470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247e470: mov    al,0x1
    0x247e472: ret
    */
    throw "TODO: reconstruct 0x247e470";
}
// XP2 pending 0x247e480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247e480: push   r15
    0x247e482: push   r14
    0x247e484: push   rbx
    0x247e485: sub    rsp,0x20
    0x247e489: mov    r14,rdx
    0x247e48c: mov    rbx,rdi
    0x247e48f: lea    r15,[rsp+0x8]
    0x247e494: mov    rdi,r15
    0x247e497: call   1f104c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerDistrict>::Allocator()@plt>
    0x247e49c: lea    rdi,[rsp+0x10]
    0x247e4a1: mov    rsi,r15
    0x247e4a4: call   1f2dea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerDistrict> const&)@plt>
    0x247e4a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247e4ae: test   rdi,rdi
    0x247e4b1: je     247e4d6
    0x247e4b3: mov    rsi,r14
    0x247e4b6: call   1f489b0 <GameEffects::Effects::AdjustCityYieldPerDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247e4bb: mov    rax,QWORD PTR [rsp+0x10]
    0x247e4c0: mov    QWORD PTR [rbx],rax
    0x247e4c3: mov    rax,QWORD PTR [rsp+0x18]
    0x247e4c8: mov    QWORD PTR [rbx+0x8],rax
    0x247e4cc: xorps  xmm0,xmm0
    0x247e4cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247e4d4: jmp    247e4dc
    0x247e4d6: xorps  xmm0,xmm0
    0x247e4d9: movups XMMWORD PTR [rbx],xmm0
    0x247e4dc: lea    rdi,[rsp+0x10]
    0x247e4e1: call   1e6d7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerDistrict>::~shared_ptr()@plt>
    0x247e4e6: lea    rdi,[rsp+0x8]
    0x247e4eb: call   1f7d7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerDistrict>::~Allocator()@plt>
    0x247e4f0: mov    rax,rbx
    0x247e4f3: add    rsp,0x20
    0x247e4f7: pop    rbx
    0x247e4f8: pop    r14
    0x247e4fa: pop    r15
    0x247e4fc: ret
    0x247e4fd: mov    rbx,rax
    0x247e500: lea    rdi,[rsp+0x10]
    0x247e505: call   1e6d7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerDistrict>::~shared_ptr()@plt>
    0x247e50a: jmp    247e50f
    0x247e50c: mov    rbx,rax
    0x247e50f: lea    rdi,[rsp+0x8]
    0x247e514: call   1f7d7a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerDistrict>::~Allocator()@plt>
    0x247e519: mov    rdi,rbx
    0x247e51c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247e480";
}
// XP2 pending 0x247e530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247e530: xor    eax,eax
    0x247e532: cmp    QWORD PTR [rsi],0x0
    0x247e536: sete   al
    0x247e539: lea    eax,[rax+rax*4]
    0x247e53c: ret
    */
    throw "TODO: reconstruct 0x247e530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>
// XP2 pending 0x25ee5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::EffectFactory() {
    /* XP2 assembly
    0x25ee5f0: push   r14
    0x25ee5f2: push   rbx
    0x25ee5f3: push   rax
    0x25ee5f4: mov    rbx,rdi
    0x25ee5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ee5fc: mov    rax,QWORD PTR [rip+0x152c22d]        # 3b1a830 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>+0x7b9b8>
    0x25ee603: add    rax,0x10
    0x25ee607: mov    QWORD PTR [rbx],rax
    0x25ee60a: lea    rdi,[rip+0x8b3efe]        # 2ea250f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcddf>
    0x25ee611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ee616: mov    DWORD PTR [rbx+0x8],eax
    0x25ee619: add    rsp,0x8
    0x25ee61d: pop    rbx
    0x25ee61e: pop    r14
    0x25ee620: ret
    0x25ee621: mov    r14,rax
    0x25ee624: mov    rdi,rbx
    0x25ee627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ee62c: mov    rdi,r14
    0x25ee62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ee5f0";
}
// XP2 pending 0x25ee710
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::~EffectFactory() {
    /* XP2 assembly
    0x25ee710: push   rbx
    0x25ee711: mov    rbx,rdi
    0x25ee714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ee719: mov    rdi,rbx
    0x25ee71c: pop    rbx
    0x25ee71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ee710";
}
// XP2 pending 0x25ee730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::GetTypeId() const {
    /* XP2 assembly
    0x25ee730: mov    eax,DWORD PTR [rdi+0x8]
    0x25ee733: ret
    */
    throw "TODO: reconstruct 0x25ee730";
}
// XP2 pending 0x25ee740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::GetTypeName() const {
    /* XP2 assembly
    0x25ee740: lea    rax,[rip+0x8b3dc8]        # 2ea250f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcddf>
    0x25ee747: ret
    */
    throw "TODO: reconstruct 0x25ee740";
}
// XP2 pending 0x25ee750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ee750: ret
    */
    throw "TODO: reconstruct 0x25ee750";
}
// XP2 pending 0x25ee760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ee760: mov    al,0x1
    0x25ee762: ret
    */
    throw "TODO: reconstruct 0x25ee760";
}
// XP2 pending 0x25ee770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ee770: push   r15
    0x25ee772: push   r14
    0x25ee774: push   rbx
    0x25ee775: sub    rsp,0x20
    0x25ee779: mov    r14,rdx
    0x25ee77c: mov    rbx,rdi
    0x25ee77f: lea    r15,[rsp+0x8]
    0x25ee784: mov    rdi,r15
    0x25ee787: call   1e00790 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerFlood>::Allocator()@plt>
    0x25ee78c: lea    rdi,[rsp+0x10]
    0x25ee791: mov    rsi,r15
    0x25ee794: call   1f6f3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerFlood> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerFlood>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerFlood>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerFlood> const&)@plt>
    0x25ee799: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ee79e: test   rdi,rdi
    0x25ee7a1: je     25ee7c6
    0x25ee7a3: mov    rsi,r14
    0x25ee7a6: call   1e66a50 <GameEffects::Effects::AdjustCityYieldPerFlood::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ee7ab: mov    rax,QWORD PTR [rsp+0x10]
    0x25ee7b0: mov    QWORD PTR [rbx],rax
    0x25ee7b3: mov    rax,QWORD PTR [rsp+0x18]
    0x25ee7b8: mov    QWORD PTR [rbx+0x8],rax
    0x25ee7bc: xorps  xmm0,xmm0
    0x25ee7bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ee7c4: jmp    25ee7cc
    0x25ee7c6: xorps  xmm0,xmm0
    0x25ee7c9: movups XMMWORD PTR [rbx],xmm0
    0x25ee7cc: lea    rdi,[rsp+0x10]
    0x25ee7d1: call   1eb48c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerFlood>::~shared_ptr()@plt>
    0x25ee7d6: lea    rdi,[rsp+0x8]
    0x25ee7db: call   1fa8f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerFlood>::~Allocator()@plt>
    0x25ee7e0: mov    rax,rbx
    0x25ee7e3: add    rsp,0x20
    0x25ee7e7: pop    rbx
    0x25ee7e8: pop    r14
    0x25ee7ea: pop    r15
    0x25ee7ec: ret
    0x25ee7ed: mov    rbx,rax
    0x25ee7f0: lea    rdi,[rsp+0x10]
    0x25ee7f5: call   1eb48c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerFlood>::~shared_ptr()@plt>
    0x25ee7fa: jmp    25ee7ff
    0x25ee7fc: mov    rbx,rax
    0x25ee7ff: lea    rdi,[rsp+0x8]
    0x25ee804: call   1fa8f40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerFlood>::~Allocator()@plt>
    0x25ee809: mov    rdi,rbx
    0x25ee80c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ee770";
}
// XP2 pending 0x25ee820
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerFlood>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ee820: xor    eax,eax
    0x25ee822: cmp    QWORD PTR [rsi],0x0
    0x25ee826: sete   al
    0x25ee829: lea    eax,[rax+rax*4]
    0x25ee82c: ret
    */
    throw "TODO: reconstruct 0x25ee820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>
// XP2 pending 0x247e860
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::EffectFactory() {
    /* XP2 assembly
    0x247e860: push   r14
    0x247e862: push   rbx
    0x247e863: push   rax
    0x247e864: mov    rbx,rdi
    0x247e867: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247e86c: mov    rax,QWORD PTR [rip+0x16918ad]        # 3b10120 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>+0x99a78>
    0x247e873: add    rax,0x10
    0x247e877: mov    QWORD PTR [rbx],rax
    0x247e87a: lea    rdi,[rip+0xa18f40]        # 2e977c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2091>
    0x247e881: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247e886: mov    DWORD PTR [rbx+0x8],eax
    0x247e889: add    rsp,0x8
    0x247e88d: pop    rbx
    0x247e88e: pop    r14
    0x247e890: ret
    0x247e891: mov    r14,rax
    0x247e894: mov    rdi,rbx
    0x247e897: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247e89c: mov    rdi,r14
    0x247e89f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247e860";
}
// XP2 pending 0x247e980
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::~EffectFactory() {
    /* XP2 assembly
    0x247e980: push   rbx
    0x247e981: mov    rbx,rdi
    0x247e984: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247e989: mov    rdi,rbx
    0x247e98c: pop    rbx
    0x247e98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247e980";
}
// XP2 pending 0x247e9a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::GetTypeId() const {
    /* XP2 assembly
    0x247e9a0: mov    eax,DWORD PTR [rdi+0x8]
    0x247e9a3: ret
    */
    throw "TODO: reconstruct 0x247e9a0";
}
// XP2 pending 0x247e9b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::GetTypeName() const {
    /* XP2 assembly
    0x247e9b0: lea    rax,[rip+0xa18e0a]        # 2e977c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2091>
    0x247e9b7: ret
    */
    throw "TODO: reconstruct 0x247e9b0";
}
// XP2 pending 0x247e9c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247e9c0: ret
    */
    throw "TODO: reconstruct 0x247e9c0";
}
// XP2 pending 0x247e9d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247e9d0: mov    al,0x1
    0x247e9d2: ret
    */
    throw "TODO: reconstruct 0x247e9d0";
}
// XP2 pending 0x247e9e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247e9e0: push   r15
    0x247e9e2: push   r14
    0x247e9e4: push   rbx
    0x247e9e5: sub    rsp,0x20
    0x247e9e9: mov    r14,rdx
    0x247e9ec: mov    rbx,rdi
    0x247e9ef: lea    r15,[rsp+0x8]
    0x247e9f4: mov    rdi,r15
    0x247e9f7: call   1f4f750 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::Allocator()@plt>
    0x247e9fc: lea    rdi,[rsp+0x10]
    0x247ea01: mov    rsi,r15
    0x247ea04: call   1f308f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner> const&)@plt>
    0x247ea09: mov    rdi,QWORD PTR [rsp+0x10]
    0x247ea0e: test   rdi,rdi
    0x247ea11: je     247ea36
    0x247ea13: mov    rsi,r14
    0x247ea16: call   1e61c10 <GameEffects::Effects::AdjustCityYieldPerMajorTradePartner::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247ea1b: mov    rax,QWORD PTR [rsp+0x10]
    0x247ea20: mov    QWORD PTR [rbx],rax
    0x247ea23: mov    rax,QWORD PTR [rsp+0x18]
    0x247ea28: mov    QWORD PTR [rbx+0x8],rax
    0x247ea2c: xorps  xmm0,xmm0
    0x247ea2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247ea34: jmp    247ea3c
    0x247ea36: xorps  xmm0,xmm0
    0x247ea39: movups XMMWORD PTR [rbx],xmm0
    0x247ea3c: lea    rdi,[rsp+0x10]
    0x247ea41: call   1f1d580 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::~shared_ptr()@plt>
    0x247ea46: lea    rdi,[rsp+0x8]
    0x247ea4b: call   1f4d4d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::~Allocator()@plt>
    0x247ea50: mov    rax,rbx
    0x247ea53: add    rsp,0x20
    0x247ea57: pop    rbx
    0x247ea58: pop    r14
    0x247ea5a: pop    r15
    0x247ea5c: ret
    0x247ea5d: mov    rbx,rax
    0x247ea60: lea    rdi,[rsp+0x10]
    0x247ea65: call   1f1d580 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::~shared_ptr()@plt>
    0x247ea6a: jmp    247ea6f
    0x247ea6c: mov    rbx,rax
    0x247ea6f: lea    rdi,[rsp+0x8]
    0x247ea74: call   1f4d4d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::~Allocator()@plt>
    0x247ea79: mov    rdi,rbx
    0x247ea7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247e9e0";
}
// XP2 pending 0x247ea90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247ea90: xor    eax,eax
    0x247ea92: cmp    QWORD PTR [rsi],0x0
    0x247ea96: sete   al
    0x247ea99: lea    eax,[rax+rax*4]
    0x247ea9c: ret
    */
    throw "TODO: reconstruct 0x247ea90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>
// XP2 pending 0x257f440
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::EffectFactory() {
    /* XP2 assembly
    0x257f440: push   r14
    0x257f442: push   rbx
    0x257f443: push   rax
    0x257f444: mov    rbx,rdi
    0x257f447: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257f44c: mov    rax,QWORD PTR [rip+0x158a04d]        # 3b094a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>+0x763f8>
    0x257f453: add    rax,0x10
    0x257f457: mov    QWORD PTR [rbx],rax
    0x257f45a: lea    rdi,[rip+0x892e38]        # 2e12299 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7e9>
    0x257f461: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257f466: mov    DWORD PTR [rbx+0x8],eax
    0x257f469: add    rsp,0x8
    0x257f46d: pop    rbx
    0x257f46e: pop    r14
    0x257f470: ret
    0x257f471: mov    r14,rax
    0x257f474: mov    rdi,rbx
    0x257f477: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257f47c: mov    rdi,r14
    0x257f47f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257f440";
}
// XP2 pending 0x257f560
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::~EffectFactory() {
    /* XP2 assembly
    0x257f560: push   rbx
    0x257f561: mov    rbx,rdi
    0x257f564: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257f569: mov    rdi,rbx
    0x257f56c: pop    rbx
    0x257f56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257f560";
}
// XP2 pending 0x257f580
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::GetTypeId() const {
    /* XP2 assembly
    0x257f580: mov    eax,DWORD PTR [rdi+0x8]
    0x257f583: ret
    */
    throw "TODO: reconstruct 0x257f580";
}
// XP2 pending 0x257f590
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::GetTypeName() const {
    /* XP2 assembly
    0x257f590: lea    rax,[rip+0x892d02]        # 2e12299 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7e9>
    0x257f597: ret
    */
    throw "TODO: reconstruct 0x257f590";
}
// XP2 pending 0x257f5a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257f5a0: ret
    */
    throw "TODO: reconstruct 0x257f5a0";
}
// XP2 pending 0x257f5b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257f5b0: mov    al,0x1
    0x257f5b2: ret
    */
    throw "TODO: reconstruct 0x257f5b0";
}
// XP2 pending 0x257f5c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257f5c0: push   r15
    0x257f5c2: push   r14
    0x257f5c4: push   rbx
    0x257f5c5: sub    rsp,0x20
    0x257f5c9: mov    r14,rdx
    0x257f5cc: mov    rbx,rdi
    0x257f5cf: lea    r15,[rsp+0x8]
    0x257f5d4: mov    rdi,r15
    0x257f5d7: call   1f82c80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerPopulation>::Allocator()@plt>
    0x257f5dc: lea    rdi,[rsp+0x10]
    0x257f5e1: mov    rsi,r15
    0x257f5e4: call   1f32da0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerPopulation> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerPopulation>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerPopulation>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerPopulation> const&)@plt>
    0x257f5e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257f5ee: test   rdi,rdi
    0x257f5f1: je     257f616
    0x257f5f3: mov    rsi,r14
    0x257f5f6: call   1f116d0 <GameEffects::Effects::AdjustCityYieldPerPopulation::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257f5fb: mov    rax,QWORD PTR [rsp+0x10]
    0x257f600: mov    QWORD PTR [rbx],rax
    0x257f603: mov    rax,QWORD PTR [rsp+0x18]
    0x257f608: mov    QWORD PTR [rbx+0x8],rax
    0x257f60c: xorps  xmm0,xmm0
    0x257f60f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257f614: jmp    257f61c
    0x257f616: xorps  xmm0,xmm0
    0x257f619: movups XMMWORD PTR [rbx],xmm0
    0x257f61c: lea    rdi,[rsp+0x10]
    0x257f621: call   1f44870 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerPopulation>::~shared_ptr()@plt>
    0x257f626: lea    rdi,[rsp+0x8]
    0x257f62b: call   1e35ec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerPopulation>::~Allocator()@plt>
    0x257f630: mov    rax,rbx
    0x257f633: add    rsp,0x20
    0x257f637: pop    rbx
    0x257f638: pop    r14
    0x257f63a: pop    r15
    0x257f63c: ret
    0x257f63d: mov    rbx,rax
    0x257f640: lea    rdi,[rsp+0x10]
    0x257f645: call   1f44870 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerPopulation>::~shared_ptr()@plt>
    0x257f64a: jmp    257f64f
    0x257f64c: mov    rbx,rax
    0x257f64f: lea    rdi,[rsp+0x8]
    0x257f654: call   1e35ec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerPopulation>::~Allocator()@plt>
    0x257f659: mov    rdi,rbx
    0x257f65c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257f5c0";
}
// XP2 pending 0x257f670
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257f670: xor    eax,eax
    0x257f672: cmp    QWORD PTR [rsi],0x0
    0x257f676: sete   al
    0x257f679: lea    eax,[rax+rax*4]
    0x257f67c: ret
    */
    throw "TODO: reconstruct 0x257f670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>
// XP2 pending 0x25eeb50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::EffectFactory() {
    /* XP2 assembly
    0x25eeb50: push   r14
    0x25eeb52: push   rbx
    0x25eeb53: push   rax
    0x25eeb54: mov    rbx,rdi
    0x25eeb57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25eeb5c: mov    rax,QWORD PTR [rip+0x1526225]        # 3b14d88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>+0x75e50>
    0x25eeb63: add    rax,0x10
    0x25eeb67: mov    QWORD PTR [rbx],rax
    0x25eeb6a: lea    rdi,[rip+0x8b39c1]        # 2ea2532 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce02>
    0x25eeb71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25eeb76: mov    DWORD PTR [rbx+0x8],eax
    0x25eeb79: add    rsp,0x8
    0x25eeb7d: pop    rbx
    0x25eeb7e: pop    r14
    0x25eeb80: ret
    0x25eeb81: mov    r14,rax
    0x25eeb84: mov    rdi,rbx
    0x25eeb87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eeb8c: mov    rdi,r14
    0x25eeb8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eeb50";
}
// XP2 pending 0x25eec70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::~EffectFactory() {
    /* XP2 assembly
    0x25eec70: push   rbx
    0x25eec71: mov    rbx,rdi
    0x25eec74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eec79: mov    rdi,rbx
    0x25eec7c: pop    rbx
    0x25eec7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25eec70";
}
// XP2 pending 0x25eec90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::GetTypeId() const {
    /* XP2 assembly
    0x25eec90: mov    eax,DWORD PTR [rdi+0x8]
    0x25eec93: ret
    */
    throw "TODO: reconstruct 0x25eec90";
}
// XP2 pending 0x25eeca0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::GetTypeName() const {
    /* XP2 assembly
    0x25eeca0: lea    rax,[rip+0x8b388b]        # 2ea2532 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce02>
    0x25eeca7: ret
    */
    throw "TODO: reconstruct 0x25eeca0";
}
// XP2 pending 0x25eecb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25eecb0: ret
    */
    throw "TODO: reconstruct 0x25eecb0";
}
// XP2 pending 0x25eecc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25eecc0: mov    al,0x1
    0x25eecc2: ret
    */
    throw "TODO: reconstruct 0x25eecc0";
}
// XP2 pending 0x25eecd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25eecd0: push   r15
    0x25eecd2: push   r14
    0x25eecd4: push   rbx
    0x25eecd5: sub    rsp,0x20
    0x25eecd9: mov    r14,rdx
    0x25eecdc: mov    rbx,rdi
    0x25eecdf: lea    r15,[rsp+0x8]
    0x25eece4: mov    rdi,r15
    0x25eece7: call   1f33660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::Allocator()@plt>
    0x25eecec: lea    rdi,[rsp+0x10]
    0x25eecf1: mov    rsi,r15
    0x25eecf4: call   1f6f580 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities> const&)@plt>
    0x25eecf9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25eecfe: test   rdi,rdi
    0x25eed01: je     25eed26
    0x25eed03: mov    rsi,r14
    0x25eed06: call   1f80480 <GameEffects::Effects::AdjustCityYieldPerTerrainClassCities::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25eed0b: mov    rax,QWORD PTR [rsp+0x10]
    0x25eed10: mov    QWORD PTR [rbx],rax
    0x25eed13: mov    rax,QWORD PTR [rsp+0x18]
    0x25eed18: mov    QWORD PTR [rbx+0x8],rax
    0x25eed1c: xorps  xmm0,xmm0
    0x25eed1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25eed24: jmp    25eed2c
    0x25eed26: xorps  xmm0,xmm0
    0x25eed29: movups XMMWORD PTR [rbx],xmm0
    0x25eed2c: lea    rdi,[rsp+0x10]
    0x25eed31: call   1ee7eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::~shared_ptr()@plt>
    0x25eed36: lea    rdi,[rsp+0x8]
    0x25eed3b: call   1f2ce40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::~Allocator()@plt>
    0x25eed40: mov    rax,rbx
    0x25eed43: add    rsp,0x20
    0x25eed47: pop    rbx
    0x25eed48: pop    r14
    0x25eed4a: pop    r15
    0x25eed4c: ret
    0x25eed4d: mov    rbx,rax
    0x25eed50: lea    rdi,[rsp+0x10]
    0x25eed55: call   1ee7eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::~shared_ptr()@plt>
    0x25eed5a: jmp    25eed5f
    0x25eed5c: mov    rbx,rax
    0x25eed5f: lea    rdi,[rsp+0x8]
    0x25eed64: call   1f2ce40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::~Allocator()@plt>
    0x25eed69: mov    rdi,rbx
    0x25eed6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eecd0";
}
// XP2 pending 0x25eed80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25eed80: xor    eax,eax
    0x25eed82: cmp    QWORD PTR [rsi],0x0
    0x25eed86: sete   al
    0x25eed89: lea    eax,[rax+rax*4]
    0x25eed8c: ret
    */
    throw "TODO: reconstruct 0x25eed80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>
// XP2 pending 0x25ef0b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::EffectFactory() {
    /* XP2 assembly
    0x25ef0b0: push   r14
    0x25ef0b2: push   rbx
    0x25ef0b3: push   rax
    0x25ef0b4: mov    rbx,rdi
    0x25ef0b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ef0bc: mov    rax,QWORD PTR [rip+0x151e56d]        # 3b0d630 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>+0x6e638>
    0x25ef0c3: add    rax,0x10
    0x25ef0c7: mov    QWORD PTR [rbx],rax
    0x25ef0ca: lea    rdi,[rip+0x8231f0]        # 2e122c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x811>
    0x25ef0d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ef0d6: mov    DWORD PTR [rbx+0x8],eax
    0x25ef0d9: add    rsp,0x8
    0x25ef0dd: pop    rbx
    0x25ef0de: pop    r14
    0x25ef0e0: ret
    0x25ef0e1: mov    r14,rax
    0x25ef0e4: mov    rdi,rbx
    0x25ef0e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ef0ec: mov    rdi,r14
    0x25ef0ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ef0b0";
}
// XP2 pending 0x25ef1d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::~EffectFactory() {
    /* XP2 assembly
    0x25ef1d0: push   rbx
    0x25ef1d1: mov    rbx,rdi
    0x25ef1d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ef1d9: mov    rdi,rbx
    0x25ef1dc: pop    rbx
    0x25ef1dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ef1d0";
}
// XP2 pending 0x25ef1f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::GetTypeId() const {
    /* XP2 assembly
    0x25ef1f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ef1f3: ret
    */
    throw "TODO: reconstruct 0x25ef1f0";
}
// XP2 pending 0x25ef200
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::GetTypeName() const {
    /* XP2 assembly
    0x25ef200: lea    rax,[rip+0x8230ba]        # 2e122c1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x811>
    0x25ef207: ret
    */
    throw "TODO: reconstruct 0x25ef200";
}
// XP2 pending 0x25ef210
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ef210: ret
    */
    throw "TODO: reconstruct 0x25ef210";
}
// XP2 pending 0x25ef220
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ef220: mov    al,0x1
    0x25ef222: ret
    */
    throw "TODO: reconstruct 0x25ef220";
}
// XP2 pending 0x25ef230
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ef230: push   r15
    0x25ef232: push   r14
    0x25ef234: push   rbx
    0x25ef235: sub    rsp,0x20
    0x25ef239: mov    r14,rdx
    0x25ef23c: mov    rbx,rdi
    0x25ef23f: lea    r15,[rsp+0x8]
    0x25ef244: mov    rdi,r15
    0x25ef247: call   1eefcf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::Allocator()@plt>
    0x25ef24c: lea    rdi,[rsp+0x10]
    0x25ef251: mov    rsi,r15
    0x25ef254: call   1f9ae40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement> const&)@plt>
    0x25ef259: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ef25e: test   rdi,rdi
    0x25ef261: je     25ef286
    0x25ef263: mov    rsi,r14
    0x25ef266: call   1e2d7f0 <GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ef26b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ef270: mov    QWORD PTR [rbx],rax
    0x25ef273: mov    rax,QWORD PTR [rsp+0x18]
    0x25ef278: mov    QWORD PTR [rbx+0x8],rax
    0x25ef27c: xorps  xmm0,xmm0
    0x25ef27f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ef284: jmp    25ef28c
    0x25ef286: xorps  xmm0,xmm0
    0x25ef289: movups XMMWORD PTR [rbx],xmm0
    0x25ef28c: lea    rdi,[rsp+0x10]
    0x25ef291: call   1e99780 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::~shared_ptr()@plt>
    0x25ef296: lea    rdi,[rsp+0x8]
    0x25ef29b: call   1f4b5a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::~Allocator()@plt>
    0x25ef2a0: mov    rax,rbx
    0x25ef2a3: add    rsp,0x20
    0x25ef2a7: pop    rbx
    0x25ef2a8: pop    r14
    0x25ef2aa: pop    r15
    0x25ef2ac: ret
    0x25ef2ad: mov    rbx,rax
    0x25ef2b0: lea    rdi,[rsp+0x10]
    0x25ef2b5: call   1e99780 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::~shared_ptr()@plt>
    0x25ef2ba: jmp    25ef2bf
    0x25ef2bc: mov    rbx,rax
    0x25ef2bf: lea    rdi,[rsp+0x8]
    0x25ef2c4: call   1f4b5a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::~Allocator()@plt>
    0x25ef2c9: mov    rdi,rbx
    0x25ef2cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ef230";
}
// XP2 pending 0x25ef2e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ef2e0: xor    eax,eax
    0x25ef2e2: cmp    QWORD PTR [rsi],0x0
    0x25ef2e6: sete   al
    0x25ef2e9: lea    eax,[rax+rax*4]
    0x25ef2ec: ret
    */
    throw "TODO: reconstruct 0x25ef2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>
// XP2 pending 0x247ee00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::EffectFactory() {
    /* XP2 assembly
    0x247ee00: push   r14
    0x247ee02: push   rbx
    0x247ee03: push   rax
    0x247ee04: mov    rbx,rdi
    0x247ee07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247ee0c: mov    rax,QWORD PTR [rip+0x169d935]        # 3b1c748 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>+0xa5fe0>
    0x247ee13: add    rax,0x10
    0x247ee17: mov    QWORD PTR [rbx],rax
    0x247ee1a: lea    rdi,[rip+0xa189d1]        # 2e977f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20c2>
    0x247ee21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247ee26: mov    DWORD PTR [rbx+0x8],eax
    0x247ee29: add    rsp,0x8
    0x247ee2d: pop    rbx
    0x247ee2e: pop    r14
    0x247ee30: ret
    0x247ee31: mov    r14,rax
    0x247ee34: mov    rdi,rbx
    0x247ee37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247ee3c: mov    rdi,r14
    0x247ee3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247ee00";
}
// XP2 pending 0x247ef20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::~EffectFactory() {
    /* XP2 assembly
    0x247ef20: push   rbx
    0x247ef21: mov    rbx,rdi
    0x247ef24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247ef29: mov    rdi,rbx
    0x247ef2c: pop    rbx
    0x247ef2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247ef20";
}
// XP2 pending 0x247ef40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::GetTypeId() const {
    /* XP2 assembly
    0x247ef40: mov    eax,DWORD PTR [rdi+0x8]
    0x247ef43: ret
    */
    throw "TODO: reconstruct 0x247ef40";
}
// XP2 pending 0x247ef50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::GetTypeName() const {
    /* XP2 assembly
    0x247ef50: lea    rax,[rip+0xa1889b]        # 2e977f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20c2>
    0x247ef57: ret
    */
    throw "TODO: reconstruct 0x247ef50";
}
// XP2 pending 0x247ef60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247ef60: ret
    */
    throw "TODO: reconstruct 0x247ef60";
}
// XP2 pending 0x247ef70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247ef70: mov    al,0x1
    0x247ef72: ret
    */
    throw "TODO: reconstruct 0x247ef70";
}
// XP2 pending 0x247ef80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247ef80: push   r15
    0x247ef82: push   r14
    0x247ef84: push   rbx
    0x247ef85: sub    rsp,0x20
    0x247ef89: mov    r14,rdx
    0x247ef8c: mov    rbx,rdi
    0x247ef8f: lea    r15,[rsp+0x8]
    0x247ef94: mov    rdi,r15
    0x247ef97: call   1e134a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainType>::Allocator()@plt>
    0x247ef9c: lea    rdi,[rsp+0x10]
    0x247efa1: mov    rsi,r15
    0x247efa4: call   1f1dff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainType> std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainType> const&)@plt>
    0x247efa9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247efae: test   rdi,rdi
    0x247efb1: je     247efd6
    0x247efb3: mov    rsi,r14
    0x247efb6: call   1ee2560 <GameEffects::Effects::AdjustCityYieldPerTerrainType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247efbb: mov    rax,QWORD PTR [rsp+0x10]
    0x247efc0: mov    QWORD PTR [rbx],rax
    0x247efc3: mov    rax,QWORD PTR [rsp+0x18]
    0x247efc8: mov    QWORD PTR [rbx+0x8],rax
    0x247efcc: xorps  xmm0,xmm0
    0x247efcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247efd4: jmp    247efdc
    0x247efd6: xorps  xmm0,xmm0
    0x247efd9: movups XMMWORD PTR [rbx],xmm0
    0x247efdc: lea    rdi,[rsp+0x10]
    0x247efe1: call   1ee8f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainType>::~shared_ptr()@plt>
    0x247efe6: lea    rdi,[rsp+0x8]
    0x247efeb: call   1f8e8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainType>::~Allocator()@plt>
    0x247eff0: mov    rax,rbx
    0x247eff3: add    rsp,0x20
    0x247eff7: pop    rbx
    0x247eff8: pop    r14
    0x247effa: pop    r15
    0x247effc: ret
    0x247effd: mov    rbx,rax
    0x247f000: lea    rdi,[rsp+0x10]
    0x247f005: call   1ee8f20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityYieldPerTerrainType>::~shared_ptr()@plt>
    0x247f00a: jmp    247f00f
    0x247f00c: mov    rbx,rax
    0x247f00f: lea    rdi,[rsp+0x8]
    0x247f014: call   1f8e8e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityYieldPerTerrainType>::~Allocator()@plt>
    0x247f019: mov    rdi,rbx
    0x247f01c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247ef80";
}
// XP2 pending 0x247f030
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247f030: xor    eax,eax
    0x247f032: cmp    QWORD PTR [rsi],0x0
    0x247f036: sete   al
    0x247f039: lea    eax,[rax+rax*4]
    0x247f03c: ret
    */
    throw "TODO: reconstruct 0x247f030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>
// XP2 pending 0x247f3b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::EffectFactory() {
    /* XP2 assembly
    0x247f3b0: push   r14
    0x247f3b2: push   rbx
    0x247f3b3: push   rax
    0x247f3b4: mov    rbx,rdi
    0x247f3b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247f3bc: mov    rax,QWORD PTR [rip+0x1692a1d]        # 3b11de0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>+0x9b5b8>
    0x247f3c3: add    rax,0x10
    0x247f3c7: mov    QWORD PTR [rbx],rax
    0x247f3ca: lea    rdi,[rip+0x992f2e]        # 2e122ff <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x84f>
    0x247f3d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247f3d6: mov    DWORD PTR [rbx+0x8],eax
    0x247f3d9: add    rsp,0x8
    0x247f3dd: pop    rbx
    0x247f3de: pop    r14
    0x247f3e0: ret
    0x247f3e1: mov    r14,rax
    0x247f3e4: mov    rdi,rbx
    0x247f3e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247f3ec: mov    rdi,r14
    0x247f3ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247f3b0";
}
// XP2 pending 0x247f4d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::~EffectFactory() {
    /* XP2 assembly
    0x247f4d0: push   rbx
    0x247f4d1: mov    rbx,rdi
    0x247f4d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247f4d9: mov    rdi,rbx
    0x247f4dc: pop    rbx
    0x247f4dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247f4d0";
}
// XP2 pending 0x247f4f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::GetTypeId() const {
    /* XP2 assembly
    0x247f4f0: mov    eax,DWORD PTR [rdi+0x8]
    0x247f4f3: ret
    */
    throw "TODO: reconstruct 0x247f4f0";
}
// XP2 pending 0x247f500
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::GetTypeName() const {
    /* XP2 assembly
    0x247f500: lea    rax,[rip+0x992df8]        # 2e122ff <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x84f>
    0x247f507: ret
    */
    throw "TODO: reconstruct 0x247f500";
}
// XP2 pending 0x247f510
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247f510: ret
    */
    throw "TODO: reconstruct 0x247f510";
}
// XP2 pending 0x247f520
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247f520: mov    al,0x1
    0x247f522: ret
    */
    throw "TODO: reconstruct 0x247f520";
}
// XP2 pending 0x247f530
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247f530: push   r15
    0x247f532: push   r14
    0x247f534: push   rbx
    0x247f535: sub    rsp,0x20
    0x247f539: mov    r14,rdx
    0x247f53c: mov    rbx,rdi
    0x247f53f: lea    r15,[rsp+0x8]
    0x247f544: mov    rdi,r15
    0x247f547: call   1f6fb10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCivicBoost>::Allocator()@plt>
    0x247f54c: lea    rdi,[rsp+0x10]
    0x247f551: mov    rsi,r15
    0x247f554: call   1e7d610 <std::__1::shared_ptr<GameEffects::Effects::AdjustCivicBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustCivicBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCivicBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCivicBoost> const&)@plt>
    0x247f559: mov    rdi,QWORD PTR [rsp+0x10]
    0x247f55e: test   rdi,rdi
    0x247f561: je     247f586
    0x247f563: mov    rsi,r14
    0x247f566: call   1f61d50 <GameEffects::Effects::AdjustCivicBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247f56b: mov    rax,QWORD PTR [rsp+0x10]
    0x247f570: mov    QWORD PTR [rbx],rax
    0x247f573: mov    rax,QWORD PTR [rsp+0x18]
    0x247f578: mov    QWORD PTR [rbx+0x8],rax
    0x247f57c: xorps  xmm0,xmm0
    0x247f57f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247f584: jmp    247f58c
    0x247f586: xorps  xmm0,xmm0
    0x247f589: movups XMMWORD PTR [rbx],xmm0
    0x247f58c: lea    rdi,[rsp+0x10]
    0x247f591: call   1f3ef40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCivicBoost>::~shared_ptr()@plt>
    0x247f596: lea    rdi,[rsp+0x8]
    0x247f59b: call   1e89300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCivicBoost>::~Allocator()@plt>
    0x247f5a0: mov    rax,rbx
    0x247f5a3: add    rsp,0x20
    0x247f5a7: pop    rbx
    0x247f5a8: pop    r14
    0x247f5aa: pop    r15
    0x247f5ac: ret
    0x247f5ad: mov    rbx,rax
    0x247f5b0: lea    rdi,[rsp+0x10]
    0x247f5b5: call   1f3ef40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCivicBoost>::~shared_ptr()@plt>
    0x247f5ba: jmp    247f5bf
    0x247f5bc: mov    rbx,rax
    0x247f5bf: lea    rdi,[rsp+0x8]
    0x247f5c4: call   1e89300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCivicBoost>::~Allocator()@plt>
    0x247f5c9: mov    rdi,rbx
    0x247f5cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247f530";
}
// XP2 pending 0x247f5e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247f5e0: xor    eax,eax
    0x247f5e2: cmp    QWORD PTR [rsi],0x0
    0x247f5e6: sete   al
    0x247f5e9: lea    eax,[rax+rax*4]
    0x247f5ec: ret
    */
    throw "TODO: reconstruct 0x247f5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>
// XP2 pending 0x25ef610
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::EffectFactory() {
    /* XP2 assembly
    0x25ef610: push   r14
    0x25ef612: push   rbx
    0x25ef613: push   rax
    0x25ef614: mov    rbx,rdi
    0x25ef617: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ef61c: mov    rax,QWORD PTR [rip+0x152cd85]        # 3b1c3a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>+0x7d2f0>
    0x25ef623: add    rax,0x10
    0x25ef627: mov    QWORD PTR [rbx],rax
    0x25ef62a: lea    rdi,[rip+0x8b2f33]        # 2ea2564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce34>
    0x25ef631: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ef636: mov    DWORD PTR [rbx+0x8],eax
    0x25ef639: add    rsp,0x8
    0x25ef63d: pop    rbx
    0x25ef63e: pop    r14
    0x25ef640: ret
    0x25ef641: mov    r14,rax
    0x25ef644: mov    rdi,rbx
    0x25ef647: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ef64c: mov    rdi,r14
    0x25ef64f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ef610";
}
// XP2 pending 0x25ef730
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::~EffectFactory() {
    /* XP2 assembly
    0x25ef730: push   rbx
    0x25ef731: mov    rbx,rdi
    0x25ef734: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ef739: mov    rdi,rbx
    0x25ef73c: pop    rbx
    0x25ef73d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ef730";
}
// XP2 pending 0x25ef750
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::GetTypeId() const {
    /* XP2 assembly
    0x25ef750: mov    eax,DWORD PTR [rdi+0x8]
    0x25ef753: ret
    */
    throw "TODO: reconstruct 0x25ef750";
}
// XP2 pending 0x25ef760
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::GetTypeName() const {
    /* XP2 assembly
    0x25ef760: lea    rax,[rip+0x8b2dfd]        # 2ea2564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce34>
    0x25ef767: ret
    */
    throw "TODO: reconstruct 0x25ef760";
}
// XP2 pending 0x25ef770
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ef770: ret
    */
    throw "TODO: reconstruct 0x25ef770";
}
// XP2 pending 0x25ef780
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ef780: mov    al,0x1
    0x25ef782: ret
    */
    throw "TODO: reconstruct 0x25ef780";
}
// XP2 pending 0x25ef790
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ef790: push   r15
    0x25ef792: push   r14
    0x25ef794: push   rbx
    0x25ef795: sub    rsp,0x20
    0x25ef799: mov    r14,rdx
    0x25ef79c: mov    rbx,rdi
    0x25ef79f: lea    r15,[rsp+0x8]
    0x25ef7a4: mov    rdi,r15
    0x25ef7a7: call   1fb4410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCondemnProhibited>::Allocator()@plt>
    0x25ef7ac: lea    rdi,[rsp+0x10]
    0x25ef7b1: mov    rsi,r15
    0x25ef7b4: call   1e08c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCondemnProhibited> std::__1::shared_ptr<GameEffects::Effects::AdjustCondemnProhibited>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCondemnProhibited>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCondemnProhibited> const&)@plt>
    0x25ef7b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ef7be: test   rdi,rdi
    0x25ef7c1: je     25ef7e6
    0x25ef7c3: mov    rsi,r14
    0x25ef7c6: call   1f89eb0 <GameEffects::Effects::AdjustCondemnProhibited::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ef7cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25ef7d0: mov    QWORD PTR [rbx],rax
    0x25ef7d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25ef7d8: mov    QWORD PTR [rbx+0x8],rax
    0x25ef7dc: xorps  xmm0,xmm0
    0x25ef7df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ef7e4: jmp    25ef7ec
    0x25ef7e6: xorps  xmm0,xmm0
    0x25ef7e9: movups XMMWORD PTR [rbx],xmm0
    0x25ef7ec: lea    rdi,[rsp+0x10]
    0x25ef7f1: call   1f29230 <std::__1::shared_ptr<GameEffects::Effects::AdjustCondemnProhibited>::~shared_ptr()@plt>
    0x25ef7f6: lea    rdi,[rsp+0x8]
    0x25ef7fb: call   1e7b3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCondemnProhibited>::~Allocator()@plt>
    0x25ef800: mov    rax,rbx
    0x25ef803: add    rsp,0x20
    0x25ef807: pop    rbx
    0x25ef808: pop    r14
    0x25ef80a: pop    r15
    0x25ef80c: ret
    0x25ef80d: mov    rbx,rax
    0x25ef810: lea    rdi,[rsp+0x10]
    0x25ef815: call   1f29230 <std::__1::shared_ptr<GameEffects::Effects::AdjustCondemnProhibited>::~shared_ptr()@plt>
    0x25ef81a: jmp    25ef81f
    0x25ef81c: mov    rbx,rax
    0x25ef81f: lea    rdi,[rsp+0x8]
    0x25ef824: call   1e7b3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCondemnProhibited>::~Allocator()@plt>
    0x25ef829: mov    rdi,rbx
    0x25ef82c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ef790";
}
// XP2 pending 0x25ef840
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ef840: xor    eax,eax
    0x25ef842: cmp    QWORD PTR [rsi],0x0
    0x25ef846: sete   al
    0x25ef849: lea    eax,[rax+rax*4]
    0x25ef84c: ret
    */
    throw "TODO: reconstruct 0x25ef840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>
// XP2 pending 0x257f9a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::EffectFactory() {
    /* XP2 assembly
    0x257f9a0: push   r14
    0x257f9a2: push   rbx
    0x257f9a3: push   rax
    0x257f9a4: mov    rbx,rdi
    0x257f9a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257f9ac: mov    rax,QWORD PTR [rip+0x15935b5]        # 3b12f68 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>+0x7fe00>
    0x257f9b3: add    rax,0x10
    0x257f9b7: mov    QWORD PTR [rbx],rax
    0x257f9ba: lea    rdi,[rip+0x91e6af]        # 2e9e070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8940>
    0x257f9c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257f9c6: mov    DWORD PTR [rbx+0x8],eax
    0x257f9c9: add    rsp,0x8
    0x257f9cd: pop    rbx
    0x257f9ce: pop    r14
    0x257f9d0: ret
    0x257f9d1: mov    r14,rax
    0x257f9d4: mov    rdi,rbx
    0x257f9d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257f9dc: mov    rdi,r14
    0x257f9df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257f9a0";
}
// XP2 pending 0x257fac0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::~EffectFactory() {
    /* XP2 assembly
    0x257fac0: push   rbx
    0x257fac1: mov    rbx,rdi
    0x257fac4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257fac9: mov    rdi,rbx
    0x257facc: pop    rbx
    0x257facd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257fac0";
}
// XP2 pending 0x257fae0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::GetTypeId() const {
    /* XP2 assembly
    0x257fae0: mov    eax,DWORD PTR [rdi+0x8]
    0x257fae3: ret
    */
    throw "TODO: reconstruct 0x257fae0";
}
// XP2 pending 0x257faf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::GetTypeName() const {
    /* XP2 assembly
    0x257faf0: lea    rax,[rip+0x91e579]        # 2e9e070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8940>
    0x257faf7: ret
    */
    throw "TODO: reconstruct 0x257faf0";
}
// XP2 pending 0x257fb00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257fb00: ret
    */
    throw "TODO: reconstruct 0x257fb00";
}
// XP2 pending 0x257fb10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257fb10: mov    al,0x1
    0x257fb12: ret
    */
    throw "TODO: reconstruct 0x257fb10";
}
// XP2 pending 0x257fb20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257fb20: push   r15
    0x257fb22: push   r14
    0x257fb24: push   rbx
    0x257fb25: sub    rsp,0x20
    0x257fb29: mov    r14,rdx
    0x257fb2c: mov    rbx,rdi
    0x257fb2f: lea    r15,[rsp+0x8]
    0x257fb34: mov    rdi,r15
    0x257fb37: call   1f82910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::Allocator()@plt>
    0x257fb3c: lea    rdi,[rsp+0x10]
    0x257fb41: mov    rsi,r15
    0x257fb44: call   1f995a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyModifiedStrength> const&)@plt>
    0x257fb49: mov    rdi,QWORD PTR [rsp+0x10]
    0x257fb4e: test   rdi,rdi
    0x257fb51: je     257fb76
    0x257fb53: mov    rsi,r14
    0x257fb56: call   1ec59b0 <GameEffects::Effects::AdjustCorpsArmyModifiedStrength::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257fb5b: mov    rax,QWORD PTR [rsp+0x10]
    0x257fb60: mov    QWORD PTR [rbx],rax
    0x257fb63: mov    rax,QWORD PTR [rsp+0x18]
    0x257fb68: mov    QWORD PTR [rbx+0x8],rax
    0x257fb6c: xorps  xmm0,xmm0
    0x257fb6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257fb74: jmp    257fb7c
    0x257fb76: xorps  xmm0,xmm0
    0x257fb79: movups XMMWORD PTR [rbx],xmm0
    0x257fb7c: lea    rdi,[rsp+0x10]
    0x257fb81: call   1f46bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::~shared_ptr()@plt>
    0x257fb86: lea    rdi,[rsp+0x8]
    0x257fb8b: call   1e348d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::~Allocator()@plt>
    0x257fb90: mov    rax,rbx
    0x257fb93: add    rsp,0x20
    0x257fb97: pop    rbx
    0x257fb98: pop    r14
    0x257fb9a: pop    r15
    0x257fb9c: ret
    0x257fb9d: mov    rbx,rax
    0x257fba0: lea    rdi,[rsp+0x10]
    0x257fba5: call   1f46bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::~shared_ptr()@plt>
    0x257fbaa: jmp    257fbaf
    0x257fbac: mov    rbx,rax
    0x257fbaf: lea    rdi,[rsp+0x8]
    0x257fbb4: call   1e348d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::~Allocator()@plt>
    0x257fbb9: mov    rdi,rbx
    0x257fbbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257fb20";
}
// XP2 pending 0x257fbd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257fbd0: xor    eax,eax
    0x257fbd2: cmp    QWORD PTR [rsi],0x0
    0x257fbd6: sete   al
    0x257fbd9: lea    eax,[rax+rax*4]
    0x257fbdc: ret
    */
    throw "TODO: reconstruct 0x257fbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>
// XP2 pending 0x247f910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::EffectFactory() {
    /* XP2 assembly
    0x247f910: push   r14
    0x247f912: push   rbx
    0x247f913: push   rax
    0x247f914: mov    rbx,rdi
    0x247f917: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247f91c: mov    rax,QWORD PTR [rip+0x169be9d]        # 3b1b7c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>+0xa4ed8>
    0x247f923: add    rax,0x10
    0x247f927: mov    QWORD PTR [rbx],rax
    0x247f92a: lea    rdi,[rip+0xa17eeb]        # 2e9781c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20ec>
    0x247f931: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247f936: mov    DWORD PTR [rbx+0x8],eax
    0x247f939: add    rsp,0x8
    0x247f93d: pop    rbx
    0x247f93e: pop    r14
    0x247f940: ret
    0x247f941: mov    r14,rax
    0x247f944: mov    rdi,rbx
    0x247f947: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247f94c: mov    rdi,r14
    0x247f94f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247f910";
}
// XP2 pending 0x247fa30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::~EffectFactory() {
    /* XP2 assembly
    0x247fa30: push   rbx
    0x247fa31: mov    rbx,rdi
    0x247fa34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247fa39: mov    rdi,rbx
    0x247fa3c: pop    rbx
    0x247fa3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247fa30";
}
// XP2 pending 0x247fa50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::GetTypeId() const {
    /* XP2 assembly
    0x247fa50: mov    eax,DWORD PTR [rdi+0x8]
    0x247fa53: ret
    */
    throw "TODO: reconstruct 0x247fa50";
}
// XP2 pending 0x247fa60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::GetTypeName() const {
    /* XP2 assembly
    0x247fa60: lea    rax,[rip+0xa17db5]        # 2e9781c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20ec>
    0x247fa67: ret
    */
    throw "TODO: reconstruct 0x247fa60";
}
// XP2 pending 0x247fa70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247fa70: ret
    */
    throw "TODO: reconstruct 0x247fa70";
}
// XP2 pending 0x247fa80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247fa80: mov    al,0x1
    0x247fa82: ret
    */
    throw "TODO: reconstruct 0x247fa80";
}
// XP2 pending 0x247fa90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247fa90: push   r15
    0x247fa92: push   r14
    0x247fa94: push   rbx
    0x247fa95: sub    rsp,0x20
    0x247fa99: mov    r14,rdx
    0x247fa9c: mov    rbx,rdi
    0x247fa9f: lea    r15,[rsp+0x8]
    0x247faa4: mov    rdi,r15
    0x247faa7: call   1e76ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyPrereq>::Allocator()@plt>
    0x247faac: lea    rdi,[rsp+0x10]
    0x247fab1: mov    rsi,r15
    0x247fab4: call   1e9a960 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyPrereq> std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyPrereq>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyPrereq>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyPrereq> const&)@plt>
    0x247fab9: mov    rdi,QWORD PTR [rsp+0x10]
    0x247fabe: test   rdi,rdi
    0x247fac1: je     247fae6
    0x247fac3: mov    rsi,r14
    0x247fac6: call   1ef4f50 <GameEffects::Effects::AdjustCorpsArmyPrereq::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247facb: mov    rax,QWORD PTR [rsp+0x10]
    0x247fad0: mov    QWORD PTR [rbx],rax
    0x247fad3: mov    rax,QWORD PTR [rsp+0x18]
    0x247fad8: mov    QWORD PTR [rbx+0x8],rax
    0x247fadc: xorps  xmm0,xmm0
    0x247fadf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x247fae4: jmp    247faec
    0x247fae6: xorps  xmm0,xmm0
    0x247fae9: movups XMMWORD PTR [rbx],xmm0
    0x247faec: lea    rdi,[rsp+0x10]
    0x247faf1: call   1e49700 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyPrereq>::~shared_ptr()@plt>
    0x247faf6: lea    rdi,[rsp+0x8]
    0x247fafb: call   1f40570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyPrereq>::~Allocator()@plt>
    0x247fb00: mov    rax,rbx
    0x247fb03: add    rsp,0x20
    0x247fb07: pop    rbx
    0x247fb08: pop    r14
    0x247fb0a: pop    r15
    0x247fb0c: ret
    0x247fb0d: mov    rbx,rax
    0x247fb10: lea    rdi,[rsp+0x10]
    0x247fb15: call   1e49700 <std::__1::shared_ptr<GameEffects::Effects::AdjustCorpsArmyPrereq>::~shared_ptr()@plt>
    0x247fb1a: jmp    247fb1f
    0x247fb1c: mov    rbx,rax
    0x247fb1f: lea    rdi,[rsp+0x8]
    0x247fb24: call   1f40570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCorpsArmyPrereq>::~Allocator()@plt>
    0x247fb29: mov    rdi,rbx
    0x247fb2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247fa90";
}
// XP2 pending 0x247fb40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyPrereq>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x247fb40: xor    eax,eax
    0x247fb42: cmp    QWORD PTR [rsi],0x0
    0x247fb46: sete   al
    0x247fb49: lea    eax,[rax+rax*4]
    0x247fb4c: ret
    */
    throw "TODO: reconstruct 0x247fb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>
// XP2 pending 0x247fe70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::EffectFactory() {
    /* XP2 assembly
    0x247fe70: push   r14
    0x247fe72: push   rbx
    0x247fe73: push   rax
    0x247fe74: mov    rbx,rdi
    0x247fe77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247fe7c: mov    rax,QWORD PTR [rip+0x169b70d]        # 3b1b590 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>+0xa4be8>
    0x247fe83: add    rax,0x10
    0x247fe87: mov    QWORD PTR [rbx],rax
    0x247fe8a: lea    rdi,[rip+0xa179bd]        # 2e9784e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x211e>
    0x247fe91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x247fe96: mov    DWORD PTR [rbx+0x8],eax
    0x247fe99: add    rsp,0x8
    0x247fe9d: pop    rbx
    0x247fe9e: pop    r14
    0x247fea0: ret
    0x247fea1: mov    r14,rax
    0x247fea4: mov    rdi,rbx
    0x247fea7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247feac: mov    rdi,r14
    0x247feaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247fe70";
}
// XP2 pending 0x247ff90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::~EffectFactory() {
    /* XP2 assembly
    0x247ff90: push   rbx
    0x247ff91: mov    rbx,rdi
    0x247ff94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247ff99: mov    rdi,rbx
    0x247ff9c: pop    rbx
    0x247ff9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x247ff90";
}
// XP2 pending 0x247ffb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::GetTypeId() const {
    /* XP2 assembly
    0x247ffb0: mov    eax,DWORD PTR [rdi+0x8]
    0x247ffb3: ret
    */
    throw "TODO: reconstruct 0x247ffb0";
}
// XP2 pending 0x247ffc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::GetTypeName() const {
    /* XP2 assembly
    0x247ffc0: lea    rax,[rip+0xa17887]        # 2e9784e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x211e>
    0x247ffc7: ret
    */
    throw "TODO: reconstruct 0x247ffc0";
}
// XP2 pending 0x247ffd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x247ffd0: ret
    */
    throw "TODO: reconstruct 0x247ffd0";
}
// XP2 pending 0x247ffe0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x247ffe0: mov    al,0x1
    0x247ffe2: ret
    */
    throw "TODO: reconstruct 0x247ffe0";
}
// XP2 pending 0x247fff0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x247fff0: push   r15
    0x247fff2: push   r14
    0x247fff4: push   rbx
    0x247fff5: sub    rsp,0x20
    0x247fff9: mov    r14,rdx
    0x247fffc: mov    rbx,rdi
    0x247ffff: lea    r15,[rsp+0x8]
    0x2480004: mov    rdi,r15
    0x2480007: call   1e35470 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCultureBombConvertsCity>::Allocator()@plt>
    0x248000c: lea    rdi,[rsp+0x10]
    0x2480011: mov    rsi,r15
    0x2480014: call   1f146b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCultureBombConvertsCity> std::__1::shared_ptr<GameEffects::Effects::AdjustCultureBombConvertsCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCultureBombConvertsCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCultureBombConvertsCity> const&)@plt>
    0x2480019: mov    rdi,QWORD PTR [rsp+0x10]
    0x248001e: test   rdi,rdi
    0x2480021: je     2480046
    0x2480023: mov    rsi,r14
    0x2480026: call   1e64f20 <GameEffects::Effects::AdjustCultureBombConvertsCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248002b: mov    rax,QWORD PTR [rsp+0x10]
    0x2480030: mov    QWORD PTR [rbx],rax
    0x2480033: mov    rax,QWORD PTR [rsp+0x18]
    0x2480038: mov    QWORD PTR [rbx+0x8],rax
    0x248003c: xorps  xmm0,xmm0
    0x248003f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2480044: jmp    248004c
    0x2480046: xorps  xmm0,xmm0
    0x2480049: movups XMMWORD PTR [rbx],xmm0
    0x248004c: lea    rdi,[rsp+0x10]
    0x2480051: call   1ea5830 <std::__1::shared_ptr<GameEffects::Effects::AdjustCultureBombConvertsCity>::~shared_ptr()@plt>
    0x2480056: lea    rdi,[rsp+0x8]
    0x248005b: call   1e1af60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCultureBombConvertsCity>::~Allocator()@plt>
    0x2480060: mov    rax,rbx
    0x2480063: add    rsp,0x20
    0x2480067: pop    rbx
    0x2480068: pop    r14
    0x248006a: pop    r15
    0x248006c: ret
    0x248006d: mov    rbx,rax
    0x2480070: lea    rdi,[rsp+0x10]
    0x2480075: call   1ea5830 <std::__1::shared_ptr<GameEffects::Effects::AdjustCultureBombConvertsCity>::~shared_ptr()@plt>
    0x248007a: jmp    248007f
    0x248007c: mov    rbx,rax
    0x248007f: lea    rdi,[rsp+0x8]
    0x2480084: call   1e1af60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCultureBombConvertsCity>::~Allocator()@plt>
    0x2480089: mov    rdi,rbx
    0x248008c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247fff0";
}
// XP2 pending 0x24800a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCultureBombConvertsCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24800a0: xor    eax,eax
    0x24800a2: cmp    QWORD PTR [rsi],0x0
    0x24800a6: sete   al
    0x24800a9: lea    eax,[rax+rax*4]
    0x24800ac: ret
    */
    throw "TODO: reconstruct 0x24800a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>
// XP2 pending 0x257ff00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::EffectFactory() {
    /* XP2 assembly
    0x257ff00: push   r14
    0x257ff02: push   rbx
    0x257ff03: push   rax
    0x257ff04: mov    rbx,rdi
    0x257ff07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257ff0c: mov    rax,QWORD PTR [rip+0x15a02ed]        # 3b20200 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>+0x8cfd8>
    0x257ff13: add    rax,0x10
    0x257ff17: mov    QWORD PTR [rbx],rax
    0x257ff1a: lea    rdi,[rip+0x91e17a]        # 2e9e09b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x896b>
    0x257ff21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257ff26: mov    DWORD PTR [rbx+0x8],eax
    0x257ff29: add    rsp,0x8
    0x257ff2d: pop    rbx
    0x257ff2e: pop    r14
    0x257ff30: ret
    0x257ff31: mov    r14,rax
    0x257ff34: mov    rdi,rbx
    0x257ff37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ff3c: mov    rdi,r14
    0x257ff3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257ff00";
}
// XP2 pending 0x2580020
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2580020: push   rbx
    0x2580021: mov    rbx,rdi
    0x2580024: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2580029: mov    rdi,rbx
    0x258002c: pop    rbx
    0x258002d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2580020";
}
// XP2 pending 0x2580040
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2580040: mov    eax,DWORD PTR [rdi+0x8]
    0x2580043: ret
    */
    throw "TODO: reconstruct 0x2580040";
}
// XP2 pending 0x2580050
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2580050: lea    rax,[rip+0x91e044]        # 2e9e09b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x896b>
    0x2580057: ret
    */
    throw "TODO: reconstruct 0x2580050";
}
// XP2 pending 0x2580060
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2580060: ret
    */
    throw "TODO: reconstruct 0x2580060";
}
// XP2 pending 0x2580070
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2580070: mov    al,0x1
    0x2580072: ret
    */
    throw "TODO: reconstruct 0x2580070";
}
// XP2 pending 0x2580080
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2580080: push   r15
    0x2580082: push   r14
    0x2580084: push   rbx
    0x2580085: sub    rsp,0x20
    0x2580089: mov    r14,rdx
    0x258008c: mov    rbx,rdi
    0x258008f: lea    r15,[rsp+0x8]
    0x2580094: mov    rdi,r15
    0x2580097: call   1f48150 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDefenderStrengthModifier>::Allocator()@plt>
    0x258009c: lea    rdi,[rsp+0x10]
    0x25800a1: mov    rsi,r15
    0x25800a4: call   1e59670 <std::__1::shared_ptr<GameEffects::Effects::AdjustDefenderStrengthModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustDefenderStrengthModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDefenderStrengthModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDefenderStrengthModifier> const&)@plt>
    0x25800a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25800ae: test   rdi,rdi
    0x25800b1: je     25800d6
    0x25800b3: mov    rsi,r14
    0x25800b6: call   1f65b20 <GameEffects::Effects::AdjustDefenderStrengthModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25800bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25800c0: mov    QWORD PTR [rbx],rax
    0x25800c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25800c8: mov    QWORD PTR [rbx+0x8],rax
    0x25800cc: xorps  xmm0,xmm0
    0x25800cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25800d4: jmp    25800dc
    0x25800d6: xorps  xmm0,xmm0
    0x25800d9: movups XMMWORD PTR [rbx],xmm0
    0x25800dc: lea    rdi,[rsp+0x10]
    0x25800e1: call   1e92e30 <std::__1::shared_ptr<GameEffects::Effects::AdjustDefenderStrengthModifier>::~shared_ptr()@plt>
    0x25800e6: lea    rdi,[rsp+0x8]
    0x25800eb: call   1e26440 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDefenderStrengthModifier>::~Allocator()@plt>
    0x25800f0: mov    rax,rbx
    0x25800f3: add    rsp,0x20
    0x25800f7: pop    rbx
    0x25800f8: pop    r14
    0x25800fa: pop    r15
    0x25800fc: ret
    0x25800fd: mov    rbx,rax
    0x2580100: lea    rdi,[rsp+0x10]
    0x2580105: call   1e92e30 <std::__1::shared_ptr<GameEffects::Effects::AdjustDefenderStrengthModifier>::~shared_ptr()@plt>
    0x258010a: jmp    258010f
    0x258010c: mov    rbx,rax
    0x258010f: lea    rdi,[rsp+0x8]
    0x2580114: call   1e26440 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDefenderStrengthModifier>::~Allocator()@plt>
    0x2580119: mov    rdi,rbx
    0x258011c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2580080";
}
// XP2 pending 0x2580130
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDefenderStrengthModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2580130: xor    eax,eax
    0x2580132: cmp    QWORD PTR [rsi],0x0
    0x2580136: sete   al
    0x2580139: lea    eax,[rax+rax*4]
    0x258013c: ret
    */
    throw "TODO: reconstruct 0x2580130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>
// XP2 pending 0x24803d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::EffectFactory() {
    /* XP2 assembly
    0x24803d0: push   r14
    0x24803d2: push   rbx
    0x24803d3: push   rax
    0x24803d4: mov    rbx,rdi
    0x24803d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24803dc: mov    rax,QWORD PTR [rip+0x16972cd]        # 3b176b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>+0xa0c48>
    0x24803e3: add    rax,0x10
    0x24803e7: mov    QWORD PTR [rbx],rax
    0x24803ea: lea    rdi,[rip+0xa17486]        # 2e97877 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2147>
    0x24803f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24803f6: mov    DWORD PTR [rbx+0x8],eax
    0x24803f9: add    rsp,0x8
    0x24803fd: pop    rbx
    0x24803fe: pop    r14
    0x2480400: ret
    0x2480401: mov    r14,rax
    0x2480404: mov    rdi,rbx
    0x2480407: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248040c: mov    rdi,r14
    0x248040f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24803d0";
}
// XP2 pending 0x24804f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::~EffectFactory() {
    /* XP2 assembly
    0x24804f0: push   rbx
    0x24804f1: mov    rbx,rdi
    0x24804f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24804f9: mov    rdi,rbx
    0x24804fc: pop    rbx
    0x24804fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24804f0";
}
// XP2 pending 0x2480510
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::GetTypeId() const {
    /* XP2 assembly
    0x2480510: mov    eax,DWORD PTR [rdi+0x8]
    0x2480513: ret
    */
    throw "TODO: reconstruct 0x2480510";
}
// XP2 pending 0x2480520
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::GetTypeName() const {
    /* XP2 assembly
    0x2480520: lea    rax,[rip+0xa17350]        # 2e97877 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2147>
    0x2480527: ret
    */
    throw "TODO: reconstruct 0x2480520";
}
// XP2 pending 0x2480530
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2480530: ret
    */
    throw "TODO: reconstruct 0x2480530";
}
// XP2 pending 0x2480540
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2480540: mov    al,0x1
    0x2480542: ret
    */
    throw "TODO: reconstruct 0x2480540";
}
// XP2 pending 0x2480550
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2480550: push   r15
    0x2480552: push   r14
    0x2480554: push   rbx
    0x2480555: sub    rsp,0x20
    0x2480559: mov    r14,rdx
    0x248055c: mov    rbx,rdi
    0x248055f: lea    r15,[rsp+0x8]
    0x2480564: mov    rdi,r15
    0x2480567: call   1ee2ce0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDiplomaticActionPreference>::Allocator()@plt>
    0x248056c: lea    rdi,[rsp+0x10]
    0x2480571: mov    rsi,r15
    0x2480574: call   1f81ea0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDiplomaticActionPreference> std::__1::shared_ptr<GameEffects::Effects::AdjustDiplomaticActionPreference>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDiplomaticActionPreference>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDiplomaticActionPreference> const&)@plt>
    0x2480579: mov    rdi,QWORD PTR [rsp+0x10]
    0x248057e: test   rdi,rdi
    0x2480581: je     24805a6
    0x2480583: mov    rsi,r14
    0x2480586: call   1ea7a20 <GameEffects::Effects::AdjustDiplomaticActionPreference::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248058b: mov    rax,QWORD PTR [rsp+0x10]
    0x2480590: mov    QWORD PTR [rbx],rax
    0x2480593: mov    rax,QWORD PTR [rsp+0x18]
    0x2480598: mov    QWORD PTR [rbx+0x8],rax
    0x248059c: xorps  xmm0,xmm0
    0x248059f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24805a4: jmp    24805ac
    0x24805a6: xorps  xmm0,xmm0
    0x24805a9: movups XMMWORD PTR [rbx],xmm0
    0x24805ac: lea    rdi,[rsp+0x10]
    0x24805b1: call   1f60ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDiplomaticActionPreference>::~shared_ptr()@plt>
    0x24805b6: lea    rdi,[rsp+0x8]
    0x24805bb: call   1f7c5c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDiplomaticActionPreference>::~Allocator()@plt>
    0x24805c0: mov    rax,rbx
    0x24805c3: add    rsp,0x20
    0x24805c7: pop    rbx
    0x24805c8: pop    r14
    0x24805ca: pop    r15
    0x24805cc: ret
    0x24805cd: mov    rbx,rax
    0x24805d0: lea    rdi,[rsp+0x10]
    0x24805d5: call   1f60ed0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDiplomaticActionPreference>::~shared_ptr()@plt>
    0x24805da: jmp    24805df
    0x24805dc: mov    rbx,rax
    0x24805df: lea    rdi,[rsp+0x8]
    0x24805e4: call   1f7c5c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDiplomaticActionPreference>::~Allocator()@plt>
    0x24805e9: mov    rdi,rbx
    0x24805ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2480550";
}
// XP2 pending 0x2480600
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2480600: xor    eax,eax
    0x2480602: cmp    QWORD PTR [rsi],0x0
    0x2480606: sete   al
    0x2480609: lea    eax,[rax+rax*4]
    0x248060c: ret
    */
    throw "TODO: reconstruct 0x2480600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>
// XP2 pending 0x2580480
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::EffectFactory() {
    /* XP2 assembly
    0x2580480: push   r14
    0x2580482: push   rbx
    0x2580483: push   rax
    0x2580484: mov    rbx,rdi
    0x2580487: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258048c: mov    rax,QWORD PTR [rip+0x158f005]        # 3b0f498 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>+0x7c1b0>
    0x2580493: add    rax,0x10
    0x2580497: mov    QWORD PTR [rbx],rax
    0x258049a: lea    rdi,[rip+0x91dc23]        # 2e9e0c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8994>
    0x25804a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25804a6: mov    DWORD PTR [rbx+0x8],eax
    0x25804a9: add    rsp,0x8
    0x25804ad: pop    rbx
    0x25804ae: pop    r14
    0x25804b0: ret
    0x25804b1: mov    r14,rax
    0x25804b4: mov    rdi,rbx
    0x25804b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25804bc: mov    rdi,r14
    0x25804bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2580480";
}
// XP2 pending 0x25805a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::~EffectFactory() {
    /* XP2 assembly
    0x25805a0: push   rbx
    0x25805a1: mov    rbx,rdi
    0x25805a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25805a9: mov    rdi,rbx
    0x25805ac: pop    rbx
    0x25805ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25805a0";
}
// XP2 pending 0x25805c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::GetTypeId() const {
    /* XP2 assembly
    0x25805c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25805c3: ret
    */
    throw "TODO: reconstruct 0x25805c0";
}
// XP2 pending 0x25805d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::GetTypeName() const {
    /* XP2 assembly
    0x25805d0: lea    rax,[rip+0x91daed]        # 2e9e0c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8994>
    0x25805d7: ret
    */
    throw "TODO: reconstruct 0x25805d0";
}
// XP2 pending 0x25805e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25805e0: ret
    */
    throw "TODO: reconstruct 0x25805e0";
}
// XP2 pending 0x25805f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25805f0: mov    al,0x1
    0x25805f2: ret
    */
    throw "TODO: reconstruct 0x25805f0";
}
// XP2 pending 0x2580600
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2580600: push   r15
    0x2580602: push   r14
    0x2580604: push   rbx
    0x2580605: sub    rsp,0x20
    0x2580609: mov    r14,rdx
    0x258060c: mov    rbx,rdi
    0x258060f: lea    r15,[rsp+0x8]
    0x2580614: mov    rdi,r15
    0x2580617: call   1ed8c90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableHealing>::Allocator()@plt>
    0x258061c: lea    rdi,[rsp+0x10]
    0x2580621: mov    rsi,r15
    0x2580624: call   1f51b10 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableHealing> std::__1::shared_ptr<GameEffects::Effects::AdjustDisableHealing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableHealing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableHealing> const&)@plt>
    0x2580629: mov    rdi,QWORD PTR [rsp+0x10]
    0x258062e: test   rdi,rdi
    0x2580631: je     2580656
    0x2580633: mov    rsi,r14
    0x2580636: call   1ea6120 <GameEffects::Effects::AdjustDisableHealing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258063b: mov    rax,QWORD PTR [rsp+0x10]
    0x2580640: mov    QWORD PTR [rbx],rax
    0x2580643: mov    rax,QWORD PTR [rsp+0x18]
    0x2580648: mov    QWORD PTR [rbx+0x8],rax
    0x258064c: xorps  xmm0,xmm0
    0x258064f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2580654: jmp    258065c
    0x2580656: xorps  xmm0,xmm0
    0x2580659: movups XMMWORD PTR [rbx],xmm0
    0x258065c: lea    rdi,[rsp+0x10]
    0x2580661: call   1f9e3f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableHealing>::~shared_ptr()@plt>
    0x2580666: lea    rdi,[rsp+0x8]
    0x258066b: call   1e9e110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableHealing>::~Allocator()@plt>
    0x2580670: mov    rax,rbx
    0x2580673: add    rsp,0x20
    0x2580677: pop    rbx
    0x2580678: pop    r14
    0x258067a: pop    r15
    0x258067c: ret
    0x258067d: mov    rbx,rax
    0x2580680: lea    rdi,[rsp+0x10]
    0x2580685: call   1f9e3f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableHealing>::~shared_ptr()@plt>
    0x258068a: jmp    258068f
    0x258068c: mov    rbx,rax
    0x258068f: lea    rdi,[rsp+0x8]
    0x2580694: call   1e9e110 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableHealing>::~Allocator()@plt>
    0x2580699: mov    rdi,rbx
    0x258069c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2580600";
}
// XP2 pending 0x25806b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableHealing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25806b0: xor    eax,eax
    0x25806b2: cmp    QWORD PTR [rsi],0x0
    0x25806b6: sete   al
    0x25806b9: lea    eax,[rax+rax*4]
    0x25806bc: ret
    */
    throw "TODO: reconstruct 0x25806b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>
// XP2 pending 0x25809e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::EffectFactory() {
    /* XP2 assembly
    0x25809e0: push   r14
    0x25809e2: push   rbx
    0x25809e3: push   rax
    0x25809e4: mov    rbx,rdi
    0x25809e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25809ec: mov    rax,QWORD PTR [rip+0x1586265]        # 3b06c58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>+0x738b0>
    0x25809f3: add    rax,0x10
    0x25809f7: mov    QWORD PTR [rbx],rax
    0x25809fa: lea    rdi,[rip+0x91d6e1]        # 2e9e0e2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89b2>
    0x2580a01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2580a06: mov    DWORD PTR [rbx+0x8],eax
    0x2580a09: add    rsp,0x8
    0x2580a0d: pop    rbx
    0x2580a0e: pop    r14
    0x2580a10: ret
    0x2580a11: mov    r14,rax
    0x2580a14: mov    rdi,rbx
    0x2580a17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2580a1c: mov    rdi,r14
    0x2580a1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25809e0";
}
// XP2 pending 0x2580b00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::~EffectFactory() {
    /* XP2 assembly
    0x2580b00: push   rbx
    0x2580b01: mov    rbx,rdi
    0x2580b04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2580b09: mov    rdi,rbx
    0x2580b0c: pop    rbx
    0x2580b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2580b00";
}
// XP2 pending 0x2580b20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::GetTypeId() const {
    /* XP2 assembly
    0x2580b20: mov    eax,DWORD PTR [rdi+0x8]
    0x2580b23: ret
    */
    throw "TODO: reconstruct 0x2580b20";
}
// XP2 pending 0x2580b30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::GetTypeName() const {
    /* XP2 assembly
    0x2580b30: lea    rax,[rip+0x91d5ab]        # 2e9e0e2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89b2>
    0x2580b37: ret
    */
    throw "TODO: reconstruct 0x2580b30";
}
// XP2 pending 0x2580b40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2580b40: ret
    */
    throw "TODO: reconstruct 0x2580b40";
}
// XP2 pending 0x2580b50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2580b50: mov    al,0x1
    0x2580b52: ret
    */
    throw "TODO: reconstruct 0x2580b50";
}
// XP2 pending 0x2580b60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2580b60: push   r15
    0x2580b62: push   r14
    0x2580b64: push   rbx
    0x2580b65: sub    rsp,0x20
    0x2580b69: mov    r14,rdx
    0x2580b6c: mov    rbx,rdi
    0x2580b6f: lea    r15,[rsp+0x8]
    0x2580b74: mov    rdi,r15
    0x2580b77: call   1ebf0b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableInfluence>::Allocator()@plt>
    0x2580b7c: lea    rdi,[rsp+0x10]
    0x2580b81: mov    rsi,r15
    0x2580b84: call   1f490e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableInfluence> std::__1::shared_ptr<GameEffects::Effects::AdjustDisableInfluence>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableInfluence>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableInfluence> const&)@plt>
    0x2580b89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2580b8e: test   rdi,rdi
    0x2580b91: je     2580bb6
    0x2580b93: mov    rsi,r14
    0x2580b96: call   1e75e90 <GameEffects::Effects::AdjustDisableInfluence::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2580b9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2580ba0: mov    QWORD PTR [rbx],rax
    0x2580ba3: mov    rax,QWORD PTR [rsp+0x18]
    0x2580ba8: mov    QWORD PTR [rbx+0x8],rax
    0x2580bac: xorps  xmm0,xmm0
    0x2580baf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2580bb4: jmp    2580bbc
    0x2580bb6: xorps  xmm0,xmm0
    0x2580bb9: movups XMMWORD PTR [rbx],xmm0
    0x2580bbc: lea    rdi,[rsp+0x10]
    0x2580bc1: call   1f056f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableInfluence>::~shared_ptr()@plt>
    0x2580bc6: lea    rdi,[rsp+0x8]
    0x2580bcb: call   1ea9130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableInfluence>::~Allocator()@plt>
    0x2580bd0: mov    rax,rbx
    0x2580bd3: add    rsp,0x20
    0x2580bd7: pop    rbx
    0x2580bd8: pop    r14
    0x2580bda: pop    r15
    0x2580bdc: ret
    0x2580bdd: mov    rbx,rax
    0x2580be0: lea    rdi,[rsp+0x10]
    0x2580be5: call   1f056f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableInfluence>::~shared_ptr()@plt>
    0x2580bea: jmp    2580bef
    0x2580bec: mov    rbx,rax
    0x2580bef: lea    rdi,[rsp+0x8]
    0x2580bf4: call   1ea9130 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableInfluence>::~Allocator()@plt>
    0x2580bf9: mov    rdi,rbx
    0x2580bfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2580b60";
}
// XP2 pending 0x2580c10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2580c10: xor    eax,eax
    0x2580c12: cmp    QWORD PTR [rsi],0x0
    0x2580c16: sete   al
    0x2580c19: lea    eax,[rax+rax*4]
    0x2580c1c: ret
    */
    throw "TODO: reconstruct 0x2580c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>
// XP2 pending 0x2580f40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::EffectFactory() {
    /* XP2 assembly
    0x2580f40: push   r14
    0x2580f42: push   rbx
    0x2580f43: push   rax
    0x2580f44: mov    rbx,rdi
    0x2580f47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2580f4c: mov    rax,QWORD PTR [rip+0x15a0efd]        # 3b21e50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>+0x8e9e8>
    0x2580f53: add    rax,0x10
    0x2580f57: mov    QWORD PTR [rbx],rax
    0x2580f5a: lea    rdi,[rip+0x91d1a1]        # 2e9e102 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89d2>
    0x2580f61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2580f66: mov    DWORD PTR [rbx+0x8],eax
    0x2580f69: add    rsp,0x8
    0x2580f6d: pop    rbx
    0x2580f6e: pop    r14
    0x2580f70: ret
    0x2580f71: mov    r14,rax
    0x2580f74: mov    rdi,rbx
    0x2580f77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2580f7c: mov    rdi,r14
    0x2580f7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2580f40";
}
// XP2 pending 0x2581060
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::~EffectFactory() {
    /* XP2 assembly
    0x2581060: push   rbx
    0x2581061: mov    rbx,rdi
    0x2581064: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2581069: mov    rdi,rbx
    0x258106c: pop    rbx
    0x258106d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2581060";
}
// XP2 pending 0x2581080
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::GetTypeId() const {
    /* XP2 assembly
    0x2581080: mov    eax,DWORD PTR [rdi+0x8]
    0x2581083: ret
    */
    throw "TODO: reconstruct 0x2581080";
}
// XP2 pending 0x2581090
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::GetTypeName() const {
    /* XP2 assembly
    0x2581090: lea    rax,[rip+0x91d06b]        # 2e9e102 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89d2>
    0x2581097: ret
    */
    throw "TODO: reconstruct 0x2581090";
}
// XP2 pending 0x25810a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25810a0: ret
    */
    throw "TODO: reconstruct 0x25810a0";
}
// XP2 pending 0x25810b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25810b0: mov    al,0x1
    0x25810b2: ret
    */
    throw "TODO: reconstruct 0x25810b0";
}
// XP2 pending 0x25810c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25810c0: push   r15
    0x25810c2: push   r14
    0x25810c4: push   rbx
    0x25810c5: sub    rsp,0x20
    0x25810c9: mov    r14,rdx
    0x25810cc: mov    rbx,rdi
    0x25810cf: lea    r15,[rsp+0x8]
    0x25810d4: mov    rdi,r15
    0x25810d7: call   1f563d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisablePatronage>::Allocator()@plt>
    0x25810dc: lea    rdi,[rsp+0x10]
    0x25810e1: mov    rsi,r15
    0x25810e4: call   1ead1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisablePatronage> std::__1::shared_ptr<GameEffects::Effects::AdjustDisablePatronage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisablePatronage>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisablePatronage> const&)@plt>
    0x25810e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25810ee: test   rdi,rdi
    0x25810f1: je     2581116
    0x25810f3: mov    rsi,r14
    0x25810f6: call   1f94e10 <GameEffects::Effects::AdjustDisablePatronage::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25810fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2581100: mov    QWORD PTR [rbx],rax
    0x2581103: mov    rax,QWORD PTR [rsp+0x18]
    0x2581108: mov    QWORD PTR [rbx+0x8],rax
    0x258110c: xorps  xmm0,xmm0
    0x258110f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2581114: jmp    258111c
    0x2581116: xorps  xmm0,xmm0
    0x2581119: movups XMMWORD PTR [rbx],xmm0
    0x258111c: lea    rdi,[rsp+0x10]
    0x2581121: call   1eb4b80 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisablePatronage>::~shared_ptr()@plt>
    0x2581126: lea    rdi,[rsp+0x8]
    0x258112b: call   1f32600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisablePatronage>::~Allocator()@plt>
    0x2581130: mov    rax,rbx
    0x2581133: add    rsp,0x20
    0x2581137: pop    rbx
    0x2581138: pop    r14
    0x258113a: pop    r15
    0x258113c: ret
    0x258113d: mov    rbx,rax
    0x2581140: lea    rdi,[rsp+0x10]
    0x2581145: call   1eb4b80 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisablePatronage>::~shared_ptr()@plt>
    0x258114a: jmp    258114f
    0x258114c: mov    rbx,rax
    0x258114f: lea    rdi,[rsp+0x8]
    0x2581154: call   1f32600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisablePatronage>::~Allocator()@plt>
    0x2581159: mov    rdi,rbx
    0x258115c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25810c0";
}
// XP2 pending 0x2581170
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2581170: xor    eax,eax
    0x2581172: cmp    QWORD PTR [rsi],0x0
    0x2581176: sete   al
    0x2581179: lea    eax,[rax+rax*4]
    0x258117c: ret
    */
    throw "TODO: reconstruct 0x2581170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>
// XP2 pending 0x25814a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::EffectFactory() {
    /* XP2 assembly
    0x25814a0: push   r14
    0x25814a2: push   rbx
    0x25814a3: push   rax
    0x25814a4: mov    rbx,rdi
    0x25814a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25814ac: mov    rax,QWORD PTR [rip+0x159db15]        # 3b1efc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>+0x8baa0>
    0x25814b3: add    rax,0x10
    0x25814b7: mov    QWORD PTR [rbx],rax
    0x25814ba: lea    rdi,[rip+0x91cc61]        # 2e9e122 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89f2>
    0x25814c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25814c6: mov    DWORD PTR [rbx+0x8],eax
    0x25814c9: add    rsp,0x8
    0x25814cd: pop    rbx
    0x25814ce: pop    r14
    0x25814d0: ret
    0x25814d1: mov    r14,rax
    0x25814d4: mov    rdi,rbx
    0x25814d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25814dc: mov    rdi,r14
    0x25814df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25814a0";
}
// XP2 pending 0x25815c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::~EffectFactory() {
    /* XP2 assembly
    0x25815c0: push   rbx
    0x25815c1: mov    rbx,rdi
    0x25815c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25815c9: mov    rdi,rbx
    0x25815cc: pop    rbx
    0x25815cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25815c0";
}
// XP2 pending 0x25815e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::GetTypeId() const {
    /* XP2 assembly
    0x25815e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25815e3: ret
    */
    throw "TODO: reconstruct 0x25815e0";
}
// XP2 pending 0x25815f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::GetTypeName() const {
    /* XP2 assembly
    0x25815f0: lea    rax,[rip+0x91cb2b]        # 2e9e122 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x89f2>
    0x25815f7: ret
    */
    throw "TODO: reconstruct 0x25815f0";
}
// XP2 pending 0x2581600
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2581600: ret
    */
    throw "TODO: reconstruct 0x2581600";
}
// XP2 pending 0x2581610
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2581610: mov    al,0x1
    0x2581612: ret
    */
    throw "TODO: reconstruct 0x2581610";
}
// XP2 pending 0x2581620
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2581620: push   r15
    0x2581622: push   r14
    0x2581624: push   rbx
    0x2581625: sub    rsp,0x20
    0x2581629: mov    r14,rdx
    0x258162c: mov    rbx,rdi
    0x258162f: lea    r15,[rsp+0x8]
    0x2581634: mov    rdi,r15
    0x2581637: call   1f4f2b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableSettling>::Allocator()@plt>
    0x258163c: lea    rdi,[rsp+0x10]
    0x2581641: mov    rsi,r15
    0x2581644: call   1e7a000 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableSettling> std::__1::shared_ptr<GameEffects::Effects::AdjustDisableSettling>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableSettling>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableSettling> const&)@plt>
    0x2581649: mov    rdi,QWORD PTR [rsp+0x10]
    0x258164e: test   rdi,rdi
    0x2581651: je     2581676
    0x2581653: mov    rsi,r14
    0x2581656: call   1e716e0 <GameEffects::Effects::AdjustDisableSettling::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258165b: mov    rax,QWORD PTR [rsp+0x10]
    0x2581660: mov    QWORD PTR [rbx],rax
    0x2581663: mov    rax,QWORD PTR [rsp+0x18]
    0x2581668: mov    QWORD PTR [rbx+0x8],rax
    0x258166c: xorps  xmm0,xmm0
    0x258166f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2581674: jmp    258167c
    0x2581676: xorps  xmm0,xmm0
    0x2581679: movups XMMWORD PTR [rbx],xmm0
    0x258167c: lea    rdi,[rsp+0x10]
    0x2581681: call   1f7b0c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableSettling>::~shared_ptr()@plt>
    0x2581686: lea    rdi,[rsp+0x8]
    0x258168b: call   1e1b3e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableSettling>::~Allocator()@plt>
    0x2581690: mov    rax,rbx
    0x2581693: add    rsp,0x20
    0x2581697: pop    rbx
    0x2581698: pop    r14
    0x258169a: pop    r15
    0x258169c: ret
    0x258169d: mov    rbx,rax
    0x25816a0: lea    rdi,[rsp+0x10]
    0x25816a5: call   1f7b0c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDisableSettling>::~shared_ptr()@plt>
    0x25816aa: jmp    25816af
    0x25816ac: mov    rbx,rax
    0x25816af: lea    rdi,[rsp+0x8]
    0x25816b4: call   1e1b3e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDisableSettling>::~Allocator()@plt>
    0x25816b9: mov    rdi,rbx
    0x25816bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2581620";
}
// XP2 pending 0x25816d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25816d0: xor    eax,eax
    0x25816d2: cmp    QWORD PTR [rsi],0x0
    0x25816d6: sete   al
    0x25816d9: lea    eax,[rax+rax*4]
    0x25816dc: ret
    */
    throw "TODO: reconstruct 0x25816d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>
// XP2 pending 0x25efb70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::EffectFactory() {
    /* XP2 assembly
    0x25efb70: push   r14
    0x25efb72: push   rbx
    0x25efb73: push   rax
    0x25efb74: mov    rbx,rdi
    0x25efb77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25efb7c: mov    rax,QWORD PTR [rip+0x151b605]        # 3b0b188 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>+0x6c010>
    0x25efb83: add    rax,0x10
    0x25efb87: mov    QWORD PTR [rbx],rax
    0x25efb8a: lea    rdi,[rip+0x8b2a08]        # 2ea2599 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce69>
    0x25efb91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25efb96: mov    DWORD PTR [rbx+0x8],eax
    0x25efb99: add    rsp,0x8
    0x25efb9d: pop    rbx
    0x25efb9e: pop    r14
    0x25efba0: ret
    0x25efba1: mov    r14,rax
    0x25efba4: mov    rdi,rbx
    0x25efba7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25efbac: mov    rdi,r14
    0x25efbaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25efb70";
}
// XP2 pending 0x25efc90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::~EffectFactory() {
    /* XP2 assembly
    0x25efc90: push   rbx
    0x25efc91: mov    rbx,rdi
    0x25efc94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25efc99: mov    rdi,rbx
    0x25efc9c: pop    rbx
    0x25efc9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25efc90";
}
// XP2 pending 0x25efcb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::GetTypeId() const {
    /* XP2 assembly
    0x25efcb0: mov    eax,DWORD PTR [rdi+0x8]
    0x25efcb3: ret
    */
    throw "TODO: reconstruct 0x25efcb0";
}
// XP2 pending 0x25efcc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::GetTypeName() const {
    /* XP2 assembly
    0x25efcc0: lea    rax,[rip+0x8b28d2]        # 2ea2599 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce69>
    0x25efcc7: ret
    */
    throw "TODO: reconstruct 0x25efcc0";
}
// XP2 pending 0x25efcd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25efcd0: ret
    */
    throw "TODO: reconstruct 0x25efcd0";
}
// XP2 pending 0x25efce0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25efce0: mov    al,0x1
    0x25efce2: ret
    */
    throw "TODO: reconstruct 0x25efce0";
}
// XP2 pending 0x25efcf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25efcf0: push   r15
    0x25efcf2: push   r14
    0x25efcf4: push   rbx
    0x25efcf5: sub    rsp,0x20
    0x25efcf9: mov    r14,rdx
    0x25efcfc: mov    rbx,rdi
    0x25efcff: lea    r15,[rsp+0x8]
    0x25efd04: mov    rdi,r15
    0x25efd07: call   1ed0300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAddNavalUnit>::Allocator()@plt>
    0x25efd0c: lea    rdi,[rsp+0x10]
    0x25efd11: mov    rsi,r15
    0x25efd14: call   1e96c30 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAddNavalUnit> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAddNavalUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAddNavalUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAddNavalUnit> const&)@plt>
    0x25efd19: mov    rdi,QWORD PTR [rsp+0x10]
    0x25efd1e: test   rdi,rdi
    0x25efd21: je     25efd46
    0x25efd23: mov    rsi,r14
    0x25efd26: call   1e39f60 <GameEffects::Effects::AdjustDistrictAddNavalUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25efd2b: mov    rax,QWORD PTR [rsp+0x10]
    0x25efd30: mov    QWORD PTR [rbx],rax
    0x25efd33: mov    rax,QWORD PTR [rsp+0x18]
    0x25efd38: mov    QWORD PTR [rbx+0x8],rax
    0x25efd3c: xorps  xmm0,xmm0
    0x25efd3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25efd44: jmp    25efd4c
    0x25efd46: xorps  xmm0,xmm0
    0x25efd49: movups XMMWORD PTR [rbx],xmm0
    0x25efd4c: lea    rdi,[rsp+0x10]
    0x25efd51: call   1e62680 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAddNavalUnit>::~shared_ptr()@plt>
    0x25efd56: lea    rdi,[rsp+0x8]
    0x25efd5b: call   1e4c4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAddNavalUnit>::~Allocator()@plt>
    0x25efd60: mov    rax,rbx
    0x25efd63: add    rsp,0x20
    0x25efd67: pop    rbx
    0x25efd68: pop    r14
    0x25efd6a: pop    r15
    0x25efd6c: ret
    0x25efd6d: mov    rbx,rax
    0x25efd70: lea    rdi,[rsp+0x10]
    0x25efd75: call   1e62680 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAddNavalUnit>::~shared_ptr()@plt>
    0x25efd7a: jmp    25efd7f
    0x25efd7c: mov    rbx,rax
    0x25efd7f: lea    rdi,[rsp+0x8]
    0x25efd84: call   1e4c4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAddNavalUnit>::~Allocator()@plt>
    0x25efd89: mov    rdi,rbx
    0x25efd8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25efcf0";
}
// XP2 pending 0x25efda0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25efda0: xor    eax,eax
    0x25efda2: cmp    QWORD PTR [rsi],0x0
    0x25efda6: sete   al
    0x25efda9: lea    eax,[rax+rax*4]
    0x25efdac: ret
    */
    throw "TODO: reconstruct 0x25efda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>
// XP2 pending 0x25f00d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::EffectFactory() {
    /* XP2 assembly
    0x25f00d0: push   r14
    0x25f00d2: push   rbx
    0x25f00d3: push   rax
    0x25f00d4: mov    rbx,rdi
    0x25f00d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f00dc: mov    rax,QWORD PTR [rip+0x151b09d]        # 3b0b180 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>+0x6bf48>
    0x25f00e3: add    rax,0x10
    0x25f00e7: mov    QWORD PTR [rbx],rax
    0x25f00ea: lea    rdi,[rip+0x8b24c7]        # 2ea25b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce88>
    0x25f00f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f00f6: mov    DWORD PTR [rbx+0x8],eax
    0x25f00f9: add    rsp,0x8
    0x25f00fd: pop    rbx
    0x25f00fe: pop    r14
    0x25f0100: ret
    0x25f0101: mov    r14,rax
    0x25f0104: mov    rdi,rbx
    0x25f0107: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f010c: mov    rdi,r14
    0x25f010f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f00d0";
}
// XP2 pending 0x25f01f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25f01f0: push   rbx
    0x25f01f1: mov    rbx,rdi
    0x25f01f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f01f9: mov    rdi,rbx
    0x25f01fc: pop    rbx
    0x25f01fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f01f0";
}
// XP2 pending 0x25f0210
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::GetTypeId() const {
    /* XP2 assembly
    0x25f0210: mov    eax,DWORD PTR [rdi+0x8]
    0x25f0213: ret
    */
    throw "TODO: reconstruct 0x25f0210";
}
// XP2 pending 0x25f0220
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::GetTypeName() const {
    /* XP2 assembly
    0x25f0220: lea    rax,[rip+0x8b2391]        # 2ea25b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce88>
    0x25f0227: ret
    */
    throw "TODO: reconstruct 0x25f0220";
}
// XP2 pending 0x25f0230
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f0230: ret
    */
    throw "TODO: reconstruct 0x25f0230";
}
// XP2 pending 0x25f0240
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f0240: mov    al,0x1
    0x25f0242: ret
    */
    throw "TODO: reconstruct 0x25f0240";
}
// XP2 pending 0x25f0250
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f0250: push   r15
    0x25f0252: push   r14
    0x25f0254: push   rbx
    0x25f0255: sub    rsp,0x20
    0x25f0259: mov    r14,rdx
    0x25f025c: mov    rbx,rdi
    0x25f025f: lea    r15,[rsp+0x8]
    0x25f0264: mov    rdi,r15
    0x25f0267: call   1e3b020 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::Allocator()@plt>
    0x25f026c: lea    rdi,[rsp+0x10]
    0x25f0271: mov    rsi,r15
    0x25f0274: call   1e521f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction> const&)@plt>
    0x25f0279: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f027e: test   rdi,rdi
    0x25f0281: je     25f02a6
    0x25f0283: mov    rsi,r14
    0x25f0286: call   1fadfe0 <GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f028b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f0290: mov    QWORD PTR [rbx],rax
    0x25f0293: mov    rax,QWORD PTR [rsp+0x18]
    0x25f0298: mov    QWORD PTR [rbx+0x8],rax
    0x25f029c: xorps  xmm0,xmm0
    0x25f029f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f02a4: jmp    25f02ac
    0x25f02a6: xorps  xmm0,xmm0
    0x25f02a9: movups XMMWORD PTR [rbx],xmm0
    0x25f02ac: lea    rdi,[rsp+0x10]
    0x25f02b1: call   1f7d3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::~shared_ptr()@plt>
    0x25f02b6: lea    rdi,[rsp+0x8]
    0x25f02bb: call   1f81e10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::~Allocator()@plt>
    0x25f02c0: mov    rax,rbx
    0x25f02c3: add    rsp,0x20
    0x25f02c7: pop    rbx
    0x25f02c8: pop    r14
    0x25f02ca: pop    r15
    0x25f02cc: ret
    0x25f02cd: mov    rbx,rax
    0x25f02d0: lea    rdi,[rsp+0x10]
    0x25f02d5: call   1f7d3a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::~shared_ptr()@plt>
    0x25f02da: jmp    25f02df
    0x25f02dc: mov    rbx,rax
    0x25f02df: lea    rdi,[rsp+0x8]
    0x25f02e4: call   1f81e10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::~Allocator()@plt>
    0x25f02e9: mov    rdi,rbx
    0x25f02ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f0250";
}
// XP2 pending 0x25f0300
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f0300: xor    eax,eax
    0x25f0302: cmp    QWORD PTR [rsi],0x0
    0x25f0306: sete   al
    0x25f0309: lea    eax,[rax+rax*4]
    0x25f030c: ret
    */
    throw "TODO: reconstruct 0x25f0300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>
// XP2 pending 0x24809a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::EffectFactory() {
    /* XP2 assembly
    0x24809a0: push   r14
    0x24809a2: push   rbx
    0x24809a3: push   rax
    0x24809a4: mov    rbx,rdi
    0x24809a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24809ac: mov    rax,QWORD PTR [rip+0x169c0bd]        # 3b1ca70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>+0xa5f48>
    0x24809b3: add    rax,0x10
    0x24809b7: mov    QWORD PTR [rbx],rax
    0x24809ba: lea    rdi,[rip+0xa16ee1]        # 2e978a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2172>
    0x24809c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24809c6: mov    DWORD PTR [rbx+0x8],eax
    0x24809c9: add    rsp,0x8
    0x24809cd: pop    rbx
    0x24809ce: pop    r14
    0x24809d0: ret
    0x24809d1: mov    r14,rax
    0x24809d4: mov    rdi,rbx
    0x24809d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24809dc: mov    rdi,r14
    0x24809df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24809a0";
}
// XP2 pending 0x2480ac0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::~EffectFactory() {
    /* XP2 assembly
    0x2480ac0: push   rbx
    0x2480ac1: mov    rbx,rdi
    0x2480ac4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2480ac9: mov    rdi,rbx
    0x2480acc: pop    rbx
    0x2480acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2480ac0";
}
// XP2 pending 0x2480ae0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::GetTypeId() const {
    /* XP2 assembly
    0x2480ae0: mov    eax,DWORD PTR [rdi+0x8]
    0x2480ae3: ret
    */
    throw "TODO: reconstruct 0x2480ae0";
}
// XP2 pending 0x2480af0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::GetTypeName() const {
    /* XP2 assembly
    0x2480af0: lea    rax,[rip+0xa16dab]        # 2e978a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2172>
    0x2480af7: ret
    */
    throw "TODO: reconstruct 0x2480af0";
}
// XP2 pending 0x2480b00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2480b00: ret
    */
    throw "TODO: reconstruct 0x2480b00";
}
// XP2 pending 0x2480b10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2480b10: mov    al,0x1
    0x2480b12: ret
    */
    throw "TODO: reconstruct 0x2480b10";
}
// XP2 pending 0x2480b20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2480b20: push   r15
    0x2480b22: push   r14
    0x2480b24: push   rbx
    0x2480b25: sub    rsp,0x20
    0x2480b29: mov    r14,rdx
    0x2480b2c: mov    rbx,rdi
    0x2480b2f: lea    r15,[rsp+0x8]
    0x2480b34: mov    rdi,r15
    0x2480b37: call   1f48a90 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAirSlots>::Allocator()@plt>
    0x2480b3c: lea    rdi,[rsp+0x10]
    0x2480b41: mov    rsi,r15
    0x2480b44: call   1e5a500 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAirSlots> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAirSlots>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAirSlots>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAirSlots> const&)@plt>
    0x2480b49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2480b4e: test   rdi,rdi
    0x2480b51: je     2480b76
    0x2480b53: mov    rsi,r14
    0x2480b56: call   1f6d770 <GameEffects::Effects::AdjustDistrictAirSlots::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2480b5b: mov    rax,QWORD PTR [rsp+0x10]
    0x2480b60: mov    QWORD PTR [rbx],rax
    0x2480b63: mov    rax,QWORD PTR [rsp+0x18]
    0x2480b68: mov    QWORD PTR [rbx+0x8],rax
    0x2480b6c: xorps  xmm0,xmm0
    0x2480b6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2480b74: jmp    2480b7c
    0x2480b76: xorps  xmm0,xmm0
    0x2480b79: movups XMMWORD PTR [rbx],xmm0
    0x2480b7c: lea    rdi,[rsp+0x10]
    0x2480b81: call   1e04d00 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAirSlots>::~shared_ptr()@plt>
    0x2480b86: lea    rdi,[rsp+0x8]
    0x2480b8b: call   1f85460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAirSlots>::~Allocator()@plt>
    0x2480b90: mov    rax,rbx
    0x2480b93: add    rsp,0x20
    0x2480b97: pop    rbx
    0x2480b98: pop    r14
    0x2480b9a: pop    r15
    0x2480b9c: ret
    0x2480b9d: mov    rbx,rax
    0x2480ba0: lea    rdi,[rsp+0x10]
    0x2480ba5: call   1e04d00 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAirSlots>::~shared_ptr()@plt>
    0x2480baa: jmp    2480baf
    0x2480bac: mov    rbx,rax
    0x2480baf: lea    rdi,[rsp+0x8]
    0x2480bb4: call   1f85460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAirSlots>::~Allocator()@plt>
    0x2480bb9: mov    rdi,rbx
    0x2480bbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2480b20";
}
// XP2 pending 0x2480bd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAirSlots>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2480bd0: xor    eax,eax
    0x2480bd2: cmp    QWORD PTR [rsi],0x0
    0x2480bd6: sete   al
    0x2480bd9: lea    eax,[rax+rax*4]
    0x2480bdc: ret
    */
    throw "TODO: reconstruct 0x2480bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>
// XP2 pending 0x2480f20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::EffectFactory() {
    /* XP2 assembly
    0x2480f20: push   r14
    0x2480f22: push   rbx
    0x2480f23: push   rax
    0x2480f24: mov    rbx,rdi
    0x2480f27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2480f2c: mov    rax,QWORD PTR [rip+0x169f4bd]        # 3b203f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>+0xa9808>
    0x2480f33: add    rax,0x10
    0x2480f37: mov    QWORD PTR [rbx],rax
    0x2480f3a: lea    rdi,[rip+0x991416]        # 2e12357 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8a7>
    0x2480f41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2480f46: mov    DWORD PTR [rbx+0x8],eax
    0x2480f49: add    rsp,0x8
    0x2480f4d: pop    rbx
    0x2480f4e: pop    r14
    0x2480f50: ret
    0x2480f51: mov    r14,rax
    0x2480f54: mov    rdi,rbx
    0x2480f57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2480f5c: mov    rdi,r14
    0x2480f5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2480f20";
}
// XP2 pending 0x2481040
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::~EffectFactory() {
    /* XP2 assembly
    0x2481040: push   rbx
    0x2481041: mov    rbx,rdi
    0x2481044: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2481049: mov    rdi,rbx
    0x248104c: pop    rbx
    0x248104d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2481040";
}
// XP2 pending 0x2481060
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::GetTypeId() const {
    /* XP2 assembly
    0x2481060: mov    eax,DWORD PTR [rdi+0x8]
    0x2481063: ret
    */
    throw "TODO: reconstruct 0x2481060";
}
// XP2 pending 0x2481070
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::GetTypeName() const {
    /* XP2 assembly
    0x2481070: lea    rax,[rip+0x9912e0]        # 2e12357 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8a7>
    0x2481077: ret
    */
    throw "TODO: reconstruct 0x2481070";
}
// XP2 pending 0x2481080
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2481080: ret
    */
    throw "TODO: reconstruct 0x2481080";
}
// XP2 pending 0x2481090
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2481090: mov    al,0x1
    0x2481092: ret
    */
    throw "TODO: reconstruct 0x2481090";
}
// XP2 pending 0x24810a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24810a0: push   r15
    0x24810a2: push   r14
    0x24810a4: push   rbx
    0x24810a5: sub    rsp,0x20
    0x24810a9: mov    r14,rdx
    0x24810ac: mov    rbx,rdi
    0x24810af: lea    r15,[rsp+0x8]
    0x24810b4: mov    rdi,r15
    0x24810b7: call   1f67ea0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAmenity>::Allocator()@plt>
    0x24810bc: lea    rdi,[rsp+0x10]
    0x24810c1: mov    rsi,r15
    0x24810c4: call   1f8dc10 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAmenity> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAmenity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAmenity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAmenity> const&)@plt>
    0x24810c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24810ce: test   rdi,rdi
    0x24810d1: je     24810f6
    0x24810d3: mov    rsi,r14
    0x24810d6: call   1e5e160 <GameEffects::Effects::AdjustDistrictAmenity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24810db: mov    rax,QWORD PTR [rsp+0x10]
    0x24810e0: mov    QWORD PTR [rbx],rax
    0x24810e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24810e8: mov    QWORD PTR [rbx+0x8],rax
    0x24810ec: xorps  xmm0,xmm0
    0x24810ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24810f4: jmp    24810fc
    0x24810f6: xorps  xmm0,xmm0
    0x24810f9: movups XMMWORD PTR [rbx],xmm0
    0x24810fc: lea    rdi,[rsp+0x10]
    0x2481101: call   1eeb360 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAmenity>::~shared_ptr()@plt>
    0x2481106: lea    rdi,[rsp+0x8]
    0x248110b: call   1fb31c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAmenity>::~Allocator()@plt>
    0x2481110: mov    rax,rbx
    0x2481113: add    rsp,0x20
    0x2481117: pop    rbx
    0x2481118: pop    r14
    0x248111a: pop    r15
    0x248111c: ret
    0x248111d: mov    rbx,rax
    0x2481120: lea    rdi,[rsp+0x10]
    0x2481125: call   1eeb360 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAmenity>::~shared_ptr()@plt>
    0x248112a: jmp    248112f
    0x248112c: mov    rbx,rax
    0x248112f: lea    rdi,[rsp+0x8]
    0x2481134: call   1fb31c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAmenity>::~Allocator()@plt>
    0x2481139: mov    rdi,rbx
    0x248113c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24810a0";
}
// XP2 pending 0x2481150
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAmenity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2481150: xor    eax,eax
    0x2481152: cmp    QWORD PTR [rsi],0x0
    0x2481156: sete   al
    0x2481159: lea    eax,[rax+rax*4]
    0x248115c: ret
    */
    throw "TODO: reconstruct 0x2481150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>
// XP2 pending 0x25f0630
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::EffectFactory() {
    /* XP2 assembly
    0x25f0630: push   r14
    0x25f0632: push   rbx
    0x25f0633: push   rax
    0x25f0634: mov    rbx,rdi
    0x25f0637: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f063c: mov    rax,QWORD PTR [rip+0x1524645]        # 3b14c88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>+0x75990>
    0x25f0643: add    rax,0x10
    0x25f0647: mov    QWORD PTR [rbx],rax
    0x25f064a: lea    rdi,[rip+0x8b1fa1]        # 2ea25f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcec2>
    0x25f0651: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f0656: mov    DWORD PTR [rbx+0x8],eax
    0x25f0659: add    rsp,0x8
    0x25f065d: pop    rbx
    0x25f065e: pop    r14
    0x25f0660: ret
    0x25f0661: mov    r14,rax
    0x25f0664: mov    rdi,rbx
    0x25f0667: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f066c: mov    rdi,r14
    0x25f066f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f0630";
}
// XP2 pending 0x25f0750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::~EffectFactory() {
    /* XP2 assembly
    0x25f0750: push   rbx
    0x25f0751: mov    rbx,rdi
    0x25f0754: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f0759: mov    rdi,rbx
    0x25f075c: pop    rbx
    0x25f075d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f0750";
}
// XP2 pending 0x25f0770
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::GetTypeId() const {
    /* XP2 assembly
    0x25f0770: mov    eax,DWORD PTR [rdi+0x8]
    0x25f0773: ret
    */
    throw "TODO: reconstruct 0x25f0770";
}
// XP2 pending 0x25f0780
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::GetTypeName() const {
    /* XP2 assembly
    0x25f0780: lea    rax,[rip+0x8b1e6b]        # 2ea25f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcec2>
    0x25f0787: ret
    */
    throw "TODO: reconstruct 0x25f0780";
}
// XP2 pending 0x25f0790
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f0790: ret
    */
    throw "TODO: reconstruct 0x25f0790";
}
// XP2 pending 0x25f07a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f07a0: mov    al,0x1
    0x25f07a2: ret
    */
    throw "TODO: reconstruct 0x25f07a0";
}
// XP2 pending 0x25f07b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f07b0: push   r15
    0x25f07b2: push   r14
    0x25f07b4: push   rbx
    0x25f07b5: sub    rsp,0x20
    0x25f07b9: mov    r14,rdx
    0x25f07bc: mov    rbx,rdi
    0x25f07bf: lea    r15,[rsp+0x8]
    0x25f07c4: mov    rdi,r15
    0x25f07c7: call   1eb3150 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAttackRange>::Allocator()@plt>
    0x25f07cc: lea    rdi,[rsp+0x10]
    0x25f07d1: mov    rsi,r15
    0x25f07d4: call   1f0b0a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAttackRange> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAttackRange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAttackRange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAttackRange> const&)@plt>
    0x25f07d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f07de: test   rdi,rdi
    0x25f07e1: je     25f0806
    0x25f07e3: mov    rsi,r14
    0x25f07e6: call   1faef00 <GameEffects::Effects::AdjustDistrictAttackRange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f07eb: mov    rax,QWORD PTR [rsp+0x10]
    0x25f07f0: mov    QWORD PTR [rbx],rax
    0x25f07f3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f07f8: mov    QWORD PTR [rbx+0x8],rax
    0x25f07fc: xorps  xmm0,xmm0
    0x25f07ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f0804: jmp    25f080c
    0x25f0806: xorps  xmm0,xmm0
    0x25f0809: movups XMMWORD PTR [rbx],xmm0
    0x25f080c: lea    rdi,[rsp+0x10]
    0x25f0811: call   1f26600 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAttackRange>::~shared_ptr()@plt>
    0x25f0816: lea    rdi,[rsp+0x8]
    0x25f081b: call   1eae3f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAttackRange>::~Allocator()@plt>
    0x25f0820: mov    rax,rbx
    0x25f0823: add    rsp,0x20
    0x25f0827: pop    rbx
    0x25f0828: pop    r14
    0x25f082a: pop    r15
    0x25f082c: ret
    0x25f082d: mov    rbx,rax
    0x25f0830: lea    rdi,[rsp+0x10]
    0x25f0835: call   1f26600 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictAttackRange>::~shared_ptr()@plt>
    0x25f083a: jmp    25f083f
    0x25f083c: mov    rbx,rax
    0x25f083f: lea    rdi,[rsp+0x8]
    0x25f0844: call   1eae3f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictAttackRange>::~Allocator()@plt>
    0x25f0849: mov    rdi,rbx
    0x25f084c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f07b0";
}
// XP2 pending 0x25f0860
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f0860: xor    eax,eax
    0x25f0862: cmp    QWORD PTR [rsi],0x0
    0x25f0866: sete   al
    0x25f0869: lea    eax,[rax+rax*4]
    0x25f086c: ret
    */
    throw "TODO: reconstruct 0x25f0860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>
// XP2 pending 0x2481480
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x2481480: push   r14
    0x2481482: push   rbx
    0x2481483: push   rax
    0x2481484: mov    rbx,rdi
    0x2481487: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248148c: mov    rax,QWORD PTR [rip+0x1692eb5]        # 3b14348 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>+0x9d6a0>
    0x2481493: add    rax,0x10
    0x2481497: mov    QWORD PTR [rbx],rax
    0x248149a: lea    rdi,[rip+0x990f8e]        # 2e1242f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x97f>
    0x24814a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24814a6: mov    DWORD PTR [rbx+0x8],eax
    0x24814a9: add    rsp,0x8
    0x24814ad: pop    rbx
    0x24814ae: pop    r14
    0x24814b0: ret
    0x24814b1: mov    r14,rax
    0x24814b4: mov    rdi,rbx
    0x24814b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24814bc: mov    rdi,r14
    0x24814bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2481480";
}
// XP2 pending 0x24815a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x24815a0: push   rbx
    0x24815a1: mov    rbx,rdi
    0x24815a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24815a9: mov    rdi,rbx
    0x24815ac: pop    rbx
    0x24815ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24815a0";
}
// XP2 pending 0x24815c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x24815c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24815c3: ret
    */
    throw "TODO: reconstruct 0x24815c0";
}
// XP2 pending 0x24815d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x24815d0: lea    rax,[rip+0x990e58]        # 2e1242f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x97f>
    0x24815d7: ret
    */
    throw "TODO: reconstruct 0x24815d0";
}
// XP2 pending 0x24815e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24815e0: ret
    */
    throw "TODO: reconstruct 0x24815e0";
}
// XP2 pending 0x24815f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24815f0: mov    al,0x1
    0x24815f2: ret
    */
    throw "TODO: reconstruct 0x24815f0";
}
// XP2 pending 0x2481600
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2481600: push   r15
    0x2481602: push   r14
    0x2481604: push   rbx
    0x2481605: sub    rsp,0x20
    0x2481609: mov    r14,rdx
    0x248160c: mov    rbx,rdi
    0x248160f: lea    r15,[rsp+0x8]
    0x2481614: mov    rdi,r15
    0x2481617: call   1ed4bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBaseYieldChange>::Allocator()@plt>
    0x248161c: lea    rdi,[rsp+0x10]
    0x2481621: mov    rsi,r15
    0x2481624: call   1e4dbc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBaseYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBaseYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBaseYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBaseYieldChange> const&)@plt>
    0x2481629: mov    rdi,QWORD PTR [rsp+0x10]
    0x248162e: test   rdi,rdi
    0x2481631: je     2481656
    0x2481633: mov    rsi,r14
    0x2481636: call   1e6bf20 <GameEffects::Effects::AdjustDistrictBaseYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248163b: mov    rax,QWORD PTR [rsp+0x10]
    0x2481640: mov    QWORD PTR [rbx],rax
    0x2481643: mov    rax,QWORD PTR [rsp+0x18]
    0x2481648: mov    QWORD PTR [rbx+0x8],rax
    0x248164c: xorps  xmm0,xmm0
    0x248164f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2481654: jmp    248165c
    0x2481656: xorps  xmm0,xmm0
    0x2481659: movups XMMWORD PTR [rbx],xmm0
    0x248165c: lea    rdi,[rsp+0x10]
    0x2481661: call   1f8fe20 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBaseYieldChange>::~shared_ptr()@plt>
    0x2481666: lea    rdi,[rsp+0x8]
    0x248166b: call   1ed8970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBaseYieldChange>::~Allocator()@plt>
    0x2481670: mov    rax,rbx
    0x2481673: add    rsp,0x20
    0x2481677: pop    rbx
    0x2481678: pop    r14
    0x248167a: pop    r15
    0x248167c: ret
    0x248167d: mov    rbx,rax
    0x2481680: lea    rdi,[rsp+0x10]
    0x2481685: call   1f8fe20 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBaseYieldChange>::~shared_ptr()@plt>
    0x248168a: jmp    248168f
    0x248168c: mov    rbx,rax
    0x248168f: lea    rdi,[rsp+0x8]
    0x2481694: call   1ed8970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBaseYieldChange>::~Allocator()@plt>
    0x2481699: mov    rdi,rbx
    0x248169c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2481600";
}
// XP2 pending 0x24816b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBaseYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24816b0: xor    eax,eax
    0x24816b2: cmp    QWORD PTR [rsi],0x0
    0x24816b6: sete   al
    0x24816b9: lea    eax,[rax+rax*4]
    0x24816bc: ret
    */
    throw "TODO: reconstruct 0x24816b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>
// XP2 pending 0x25f0b90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::EffectFactory() {
    /* XP2 assembly
    0x25f0b90: push   r14
    0x25f0b92: push   rbx
    0x25f0b93: push   rax
    0x25f0b94: mov    rbx,rdi
    0x25f0b97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f0b9c: mov    rax,QWORD PTR [rip+0x151f9cd]        # 3b10570 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>+0x711b8>
    0x25f0ba3: add    rax,0x10
    0x25f0ba7: mov    QWORD PTR [rbx],rax
    0x25f0baa: lea    rdi,[rip+0x8b1a65]        # 2ea2616 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcee6>
    0x25f0bb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f0bb6: mov    DWORD PTR [rbx+0x8],eax
    0x25f0bb9: add    rsp,0x8
    0x25f0bbd: pop    rbx
    0x25f0bbe: pop    r14
    0x25f0bc0: ret
    0x25f0bc1: mov    r14,rax
    0x25f0bc4: mov    rdi,rbx
    0x25f0bc7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f0bcc: mov    rdi,r14
    0x25f0bcf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f0b90";
}
// XP2 pending 0x25f0cb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25f0cb0: push   rbx
    0x25f0cb1: mov    rbx,rdi
    0x25f0cb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f0cb9: mov    rdi,rbx
    0x25f0cbc: pop    rbx
    0x25f0cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f0cb0";
}
// XP2 pending 0x25f0cd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::GetTypeId() const {
    /* XP2 assembly
    0x25f0cd0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f0cd3: ret
    */
    throw "TODO: reconstruct 0x25f0cd0";
}
// XP2 pending 0x25f0ce0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::GetTypeName() const {
    /* XP2 assembly
    0x25f0ce0: lea    rax,[rip+0x8b192f]        # 2ea2616 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcee6>
    0x25f0ce7: ret
    */
    throw "TODO: reconstruct 0x25f0ce0";
}
// XP2 pending 0x25f0cf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f0cf0: ret
    */
    throw "TODO: reconstruct 0x25f0cf0";
}
// XP2 pending 0x25f0d00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f0d00: mov    al,0x1
    0x25f0d02: ret
    */
    throw "TODO: reconstruct 0x25f0d00";
}
// XP2 pending 0x25f0d10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f0d10: push   r15
    0x25f0d12: push   r14
    0x25f0d14: push   rbx
    0x25f0d15: sub    rsp,0x20
    0x25f0d19: mov    r14,rdx
    0x25f0d1c: mov    rbx,rdi
    0x25f0d1f: lea    r15,[rsp+0x8]
    0x25f0d24: mov    rdi,r15
    0x25f0d27: call   1e4fba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBuildingProduction>::Allocator()@plt>
    0x25f0d2c: lea    rdi,[rsp+0x10]
    0x25f0d31: mov    rsi,r15
    0x25f0d34: call   1ecc180 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBuildingProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBuildingProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBuildingProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBuildingProduction> const&)@plt>
    0x25f0d39: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f0d3e: test   rdi,rdi
    0x25f0d41: je     25f0d66
    0x25f0d43: mov    rsi,r14
    0x25f0d46: call   1e15fb0 <GameEffects::Effects::AdjustDistrictBuildingProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f0d4b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f0d50: mov    QWORD PTR [rbx],rax
    0x25f0d53: mov    rax,QWORD PTR [rsp+0x18]
    0x25f0d58: mov    QWORD PTR [rbx+0x8],rax
    0x25f0d5c: xorps  xmm0,xmm0
    0x25f0d5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f0d64: jmp    25f0d6c
    0x25f0d66: xorps  xmm0,xmm0
    0x25f0d69: movups XMMWORD PTR [rbx],xmm0
    0x25f0d6c: lea    rdi,[rsp+0x10]
    0x25f0d71: call   1f75500 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBuildingProduction>::~shared_ptr()@plt>
    0x25f0d76: lea    rdi,[rsp+0x8]
    0x25f0d7b: call   1f73fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBuildingProduction>::~Allocator()@plt>
    0x25f0d80: mov    rax,rbx
    0x25f0d83: add    rsp,0x20
    0x25f0d87: pop    rbx
    0x25f0d88: pop    r14
    0x25f0d8a: pop    r15
    0x25f0d8c: ret
    0x25f0d8d: mov    rbx,rax
    0x25f0d90: lea    rdi,[rsp+0x10]
    0x25f0d95: call   1f75500 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictBuildingProduction>::~shared_ptr()@plt>
    0x25f0d9a: jmp    25f0d9f
    0x25f0d9c: mov    rbx,rax
    0x25f0d9f: lea    rdi,[rsp+0x8]
    0x25f0da4: call   1f73fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictBuildingProduction>::~Allocator()@plt>
    0x25f0da9: mov    rdi,rbx
    0x25f0dac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f0d10";
}
// XP2 pending 0x25f0dc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictBuildingProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f0dc0: xor    eax,eax
    0x25f0dc2: cmp    QWORD PTR [rsi],0x0
    0x25f0dc6: sete   al
    0x25f0dc9: lea    eax,[rax+rax*4]
    0x25f0dcc: ret
    */
    throw "TODO: reconstruct 0x25f0dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>
// XP2 pending 0x24819e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::EffectFactory() {
    /* XP2 assembly
    0x24819e0: push   r14
    0x24819e2: push   rbx
    0x24819e3: push   rax
    0x24819e4: mov    rbx,rdi
    0x24819e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24819ec: mov    rax,QWORD PTR [rip+0x1695eb5]        # 3b178a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>+0xa0b40>
    0x24819f3: add    rax,0x10
    0x24819f7: mov    QWORD PTR [rbx],rax
    0x24819fa: lea    rdi,[rip+0xa15ec9]        # 2e978ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x219a>
    0x2481a01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2481a06: mov    DWORD PTR [rbx+0x8],eax
    0x2481a09: add    rsp,0x8
    0x2481a0d: pop    rbx
    0x2481a0e: pop    r14
    0x2481a10: ret
    0x2481a11: mov    r14,rax
    0x2481a14: mov    rdi,rbx
    0x2481a17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2481a1c: mov    rdi,r14
    0x2481a1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24819e0";
}
// XP2 pending 0x2481b00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::~EffectFactory() {
    /* XP2 assembly
    0x2481b00: push   rbx
    0x2481b01: mov    rbx,rdi
    0x2481b04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2481b09: mov    rdi,rbx
    0x2481b0c: pop    rbx
    0x2481b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2481b00";
}
// XP2 pending 0x2481b20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::GetTypeId() const {
    /* XP2 assembly
    0x2481b20: mov    eax,DWORD PTR [rdi+0x8]
    0x2481b23: ret
    */
    throw "TODO: reconstruct 0x2481b20";
}
// XP2 pending 0x2481b30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::GetTypeName() const {
    /* XP2 assembly
    0x2481b30: lea    rax,[rip+0xa15d93]        # 2e978ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x219a>
    0x2481b37: ret
    */
    throw "TODO: reconstruct 0x2481b30";
}
// XP2 pending 0x2481b40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2481b40: ret
    */
    throw "TODO: reconstruct 0x2481b40";
}
// XP2 pending 0x2481b50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2481b50: mov    al,0x1
    0x2481b52: ret
    */
    throw "TODO: reconstruct 0x2481b50";
}
// XP2 pending 0x2481b60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2481b60: push   r15
    0x2481b62: push   r14
    0x2481b64: push   rbx
    0x2481b65: sub    rsp,0x20
    0x2481b69: mov    r14,rdx
    0x2481b6c: mov    rbx,rdi
    0x2481b6f: lea    r15,[rsp+0x8]
    0x2481b74: mov    rdi,r15
    0x2481b77: call   1f15510 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraEntertainment>::Allocator()@plt>
    0x2481b7c: lea    rdi,[rsp+0x10]
    0x2481b81: mov    rsi,r15
    0x2481b84: call   1f0c2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraEntertainment> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraEntertainment>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraEntertainment>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraEntertainment> const&)@plt>
    0x2481b89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2481b8e: test   rdi,rdi
    0x2481b91: je     2481bb6
    0x2481b93: mov    rsi,r14
    0x2481b96: call   1e785b0 <GameEffects::Effects::AdjustDistrictExtraEntertainment::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2481b9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2481ba0: mov    QWORD PTR [rbx],rax
    0x2481ba3: mov    rax,QWORD PTR [rsp+0x18]
    0x2481ba8: mov    QWORD PTR [rbx+0x8],rax
    0x2481bac: xorps  xmm0,xmm0
    0x2481baf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2481bb4: jmp    2481bbc
    0x2481bb6: xorps  xmm0,xmm0
    0x2481bb9: movups XMMWORD PTR [rbx],xmm0
    0x2481bbc: lea    rdi,[rsp+0x10]
    0x2481bc1: call   1f85f50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraEntertainment>::~shared_ptr()@plt>
    0x2481bc6: lea    rdi,[rsp+0x8]
    0x2481bcb: call   1e59340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraEntertainment>::~Allocator()@plt>
    0x2481bd0: mov    rax,rbx
    0x2481bd3: add    rsp,0x20
    0x2481bd7: pop    rbx
    0x2481bd8: pop    r14
    0x2481bda: pop    r15
    0x2481bdc: ret
    0x2481bdd: mov    rbx,rax
    0x2481be0: lea    rdi,[rsp+0x10]
    0x2481be5: call   1f85f50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraEntertainment>::~shared_ptr()@plt>
    0x2481bea: jmp    2481bef
    0x2481bec: mov    rbx,rax
    0x2481bef: lea    rdi,[rsp+0x8]
    0x2481bf4: call   1e59340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraEntertainment>::~Allocator()@plt>
    0x2481bf9: mov    rdi,rbx
    0x2481bfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2481b60";
}
// XP2 pending 0x2481c10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2481c10: xor    eax,eax
    0x2481c12: cmp    QWORD PTR [rsi],0x0
    0x2481c16: sete   al
    0x2481c19: lea    eax,[rax+rax*4]
    0x2481c1c: ret
    */
    throw "TODO: reconstruct 0x2481c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>
// XP2 pending 0x2481f40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::EffectFactory() {
    /* XP2 assembly
    0x2481f40: push   r14
    0x2481f42: push   rbx
    0x2481f43: push   rax
    0x2481f44: mov    rbx,rdi
    0x2481f47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2481f4c: mov    rax,QWORD PTR [rip+0x16873ad]        # 3b09300 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>+0x924d8>
    0x2481f53: add    rax,0x10
    0x2481f57: mov    QWORD PTR [rbx],rax
    0x2481f5a: lea    rdi,[rip+0xa15994]        # 2e978f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21c5>
    0x2481f61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2481f66: mov    DWORD PTR [rbx+0x8],eax
    0x2481f69: add    rsp,0x8
    0x2481f6d: pop    rbx
    0x2481f6e: pop    r14
    0x2481f70: ret
    0x2481f71: mov    r14,rax
    0x2481f74: mov    rdi,rbx
    0x2481f77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2481f7c: mov    rdi,r14
    0x2481f7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2481f40";
}
// XP2 pending 0x2482060
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::~EffectFactory() {
    /* XP2 assembly
    0x2482060: push   rbx
    0x2482061: mov    rbx,rdi
    0x2482064: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2482069: mov    rdi,rbx
    0x248206c: pop    rbx
    0x248206d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2482060";
}
// XP2 pending 0x2482080
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::GetTypeId() const {
    /* XP2 assembly
    0x2482080: mov    eax,DWORD PTR [rdi+0x8]
    0x2482083: ret
    */
    throw "TODO: reconstruct 0x2482080";
}
// XP2 pending 0x2482090
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::GetTypeName() const {
    /* XP2 assembly
    0x2482090: lea    rax,[rip+0xa1585e]        # 2e978f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21c5>
    0x2482097: ret
    */
    throw "TODO: reconstruct 0x2482090";
}
// XP2 pending 0x24820a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24820a0: ret
    */
    throw "TODO: reconstruct 0x24820a0";
}
// XP2 pending 0x24820b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24820b0: mov    al,0x1
    0x24820b2: ret
    */
    throw "TODO: reconstruct 0x24820b0";
}
// XP2 pending 0x24820c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24820c0: push   r15
    0x24820c2: push   r14
    0x24820c4: push   rbx
    0x24820c5: sub    rsp,0x20
    0x24820c9: mov    r14,rdx
    0x24820cc: mov    rbx,rdi
    0x24820cf: lea    r15,[rsp+0x8]
    0x24820d4: mov    rdi,r15
    0x24820d7: call   1f56450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::Allocator()@plt>
    0x24820dc: lea    rdi,[rsp+0x10]
    0x24820e1: mov    rsi,r15
    0x24820e4: call   1f8d230 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment> const&)@plt>
    0x24820e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24820ee: test   rdi,rdi
    0x24820f1: je     2482116
    0x24820f3: mov    rsi,r14
    0x24820f6: call   1e52680 <GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24820fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2482100: mov    QWORD PTR [rbx],rax
    0x2482103: mov    rax,QWORD PTR [rsp+0x18]
    0x2482108: mov    QWORD PTR [rbx+0x8],rax
    0x248210c: xorps  xmm0,xmm0
    0x248210f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2482114: jmp    248211c
    0x2482116: xorps  xmm0,xmm0
    0x2482119: movups XMMWORD PTR [rbx],xmm0
    0x248211c: lea    rdi,[rsp+0x10]
    0x2482121: call   1e58d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::~shared_ptr()@plt>
    0x2482126: lea    rdi,[rsp+0x8]
    0x248212b: call   1f83330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::~Allocator()@plt>
    0x2482130: mov    rax,rbx
    0x2482133: add    rsp,0x20
    0x2482137: pop    rbx
    0x2482138: pop    r14
    0x248213a: pop    r15
    0x248213c: ret
    0x248213d: mov    rbx,rax
    0x2482140: lea    rdi,[rsp+0x10]
    0x2482145: call   1e58d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::~shared_ptr()@plt>
    0x248214a: jmp    248214f
    0x248214c: mov    rbx,rax
    0x248214f: lea    rdi,[rsp+0x8]
    0x2482154: call   1f83330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::~Allocator()@plt>
    0x2482159: mov    rdi,rbx
    0x248215c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24820c0";
}
// XP2 pending 0x2482170
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2482170: xor    eax,eax
    0x2482172: cmp    QWORD PTR [rsi],0x0
    0x2482176: sete   al
    0x2482179: lea    eax,[rax+rax*4]
    0x248217c: ret
    */
    throw "TODO: reconstruct 0x2482170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>
// XP2 pending 0x24824a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::EffectFactory() {
    /* XP2 assembly
    0x24824a0: push   r14
    0x24824a2: push   rbx
    0x24824a3: push   rax
    0x24824a4: mov    rbx,rdi
    0x24824a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24824ac: mov    rax,QWORD PTR [rip+0x1697fed]        # 3b1a4a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>+0xa35b8>
    0x24824b3: add    rax,0x10
    0x24824b7: mov    QWORD PTR [rbx],rax
    0x24824ba: lea    rdi,[rip+0xa15468]        # 2e97929 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21f9>
    0x24824c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24824c6: mov    DWORD PTR [rbx+0x8],eax
    0x24824c9: add    rsp,0x8
    0x24824cd: pop    rbx
    0x24824ce: pop    r14
    0x24824d0: ret
    0x24824d1: mov    r14,rax
    0x24824d4: mov    rdi,rbx
    0x24824d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24824dc: mov    rdi,r14
    0x24824df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24824a0";
}
// XP2 pending 0x24825c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::~EffectFactory() {
    /* XP2 assembly
    0x24825c0: push   rbx
    0x24825c1: mov    rbx,rdi
    0x24825c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24825c9: mov    rdi,rbx
    0x24825cc: pop    rbx
    0x24825cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24825c0";
}
// XP2 pending 0x24825e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::GetTypeId() const {
    /* XP2 assembly
    0x24825e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24825e3: ret
    */
    throw "TODO: reconstruct 0x24825e0";
}
// XP2 pending 0x24825f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::GetTypeName() const {
    /* XP2 assembly
    0x24825f0: lea    rax,[rip+0xa15332]        # 2e97929 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21f9>
    0x24825f7: ret
    */
    throw "TODO: reconstruct 0x24825f0";
}
// XP2 pending 0x2482600
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2482600: ret
    */
    throw "TODO: reconstruct 0x2482600";
}
// XP2 pending 0x2482610
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2482610: mov    al,0x1
    0x2482612: ret
    */
    throw "TODO: reconstruct 0x2482610";
}
// XP2 pending 0x2482620
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2482620: push   r15
    0x2482622: push   r14
    0x2482624: push   rbx
    0x2482625: sub    rsp,0x20
    0x2482629: mov    r14,rdx
    0x248262c: mov    rbx,rdi
    0x248262f: lea    r15,[rsp+0x8]
    0x2482634: mov    rdi,r15
    0x2482637: call   1e77940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::Allocator()@plt>
    0x248263c: lea    rdi,[rsp+0x10]
    0x2482641: mov    rsi,r15
    0x2482644: call   1fa5c80 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalRange> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalRange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalRange> const&)@plt>
    0x2482649: mov    rdi,QWORD PTR [rsp+0x10]
    0x248264e: test   rdi,rdi
    0x2482651: je     2482676
    0x2482653: mov    rsi,r14
    0x2482656: call   1ee0ef0 <GameEffects::Effects::AdjustDistrictExtraRegionalRange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248265b: mov    rax,QWORD PTR [rsp+0x10]
    0x2482660: mov    QWORD PTR [rbx],rax
    0x2482663: mov    rax,QWORD PTR [rsp+0x18]
    0x2482668: mov    QWORD PTR [rbx+0x8],rax
    0x248266c: xorps  xmm0,xmm0
    0x248266f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2482674: jmp    248267c
    0x2482676: xorps  xmm0,xmm0
    0x2482679: movups XMMWORD PTR [rbx],xmm0
    0x248267c: lea    rdi,[rsp+0x10]
    0x2482681: call   1f262f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::~shared_ptr()@plt>
    0x2482686: lea    rdi,[rsp+0x8]
    0x248268b: call   1ebcd60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::~Allocator()@plt>
    0x2482690: mov    rax,rbx
    0x2482693: add    rsp,0x20
    0x2482697: pop    rbx
    0x2482698: pop    r14
    0x248269a: pop    r15
    0x248269c: ret
    0x248269d: mov    rbx,rax
    0x24826a0: lea    rdi,[rsp+0x10]
    0x24826a5: call   1f262f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::~shared_ptr()@plt>
    0x24826aa: jmp    24826af
    0x24826ac: mov    rbx,rax
    0x24826af: lea    rdi,[rsp+0x8]
    0x24826b4: call   1ebcd60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::~Allocator()@plt>
    0x24826b9: mov    rdi,rbx
    0x24826bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2482620";
}
// XP2 pending 0x24826d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24826d0: xor    eax,eax
    0x24826d2: cmp    QWORD PTR [rsi],0x0
    0x24826d6: sete   al
    0x24826d9: lea    eax,[rax+rax*4]
    0x24826dc: ret
    */
    throw "TODO: reconstruct 0x24826d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>
// XP2 pending 0x2482a00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::EffectFactory() {
    /* XP2 assembly
    0x2482a00: push   r14
    0x2482a02: push   rbx
    0x2482a03: push   rax
    0x2482a04: mov    rbx,rdi
    0x2482a07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2482a0c: mov    rax,QWORD PTR [rip+0x1697f5d]        # 3b1a970 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>+0xa39c8>
    0x2482a13: add    rax,0x10
    0x2482a17: mov    QWORD PTR [rbx],rax
    0x2482a1a: lea    rdi,[rip+0xa14f34]        # 2e97955 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2225>
    0x2482a21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2482a26: mov    DWORD PTR [rbx+0x8],eax
    0x2482a29: add    rsp,0x8
    0x2482a2d: pop    rbx
    0x2482a2e: pop    r14
    0x2482a30: ret
    0x2482a31: mov    r14,rax
    0x2482a34: mov    rdi,rbx
    0x2482a37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2482a3c: mov    rdi,r14
    0x2482a3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2482a00";
}
// XP2 pending 0x2482b20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::~EffectFactory() {
    /* XP2 assembly
    0x2482b20: push   rbx
    0x2482b21: mov    rbx,rdi
    0x2482b24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2482b29: mov    rdi,rbx
    0x2482b2c: pop    rbx
    0x2482b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2482b20";
}
// XP2 pending 0x2482b40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::GetTypeId() const {
    /* XP2 assembly
    0x2482b40: mov    eax,DWORD PTR [rdi+0x8]
    0x2482b43: ret
    */
    throw "TODO: reconstruct 0x2482b40";
}
// XP2 pending 0x2482b50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::GetTypeName() const {
    /* XP2 assembly
    0x2482b50: lea    rax,[rip+0xa14dfe]        # 2e97955 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2225>
    0x2482b57: ret
    */
    throw "TODO: reconstruct 0x2482b50";
}
// XP2 pending 0x2482b60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2482b60: ret
    */
    throw "TODO: reconstruct 0x2482b60";
}
// XP2 pending 0x2482b70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2482b70: mov    al,0x1
    0x2482b72: ret
    */
    throw "TODO: reconstruct 0x2482b70";
}
// XP2 pending 0x2482b80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2482b80: push   r15
    0x2482b82: push   r14
    0x2482b84: push   rbx
    0x2482b85: sub    rsp,0x20
    0x2482b89: mov    r14,rdx
    0x2482b8c: mov    rbx,rdi
    0x2482b8f: lea    r15,[rsp+0x8]
    0x2482b94: mov    rdi,r15
    0x2482b97: call   1fa8cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::Allocator()@plt>
    0x2482b9c: lea    rdi,[rsp+0x10]
    0x2482ba1: mov    rsi,r15
    0x2482ba4: call   1e2afd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalYield> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalYield> const&)@plt>
    0x2482ba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2482bae: test   rdi,rdi
    0x2482bb1: je     2482bd6
    0x2482bb3: mov    rsi,r14
    0x2482bb6: call   1e995a0 <GameEffects::Effects::AdjustDistrictExtraRegionalYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2482bbb: mov    rax,QWORD PTR [rsp+0x10]
    0x2482bc0: mov    QWORD PTR [rbx],rax
    0x2482bc3: mov    rax,QWORD PTR [rsp+0x18]
    0x2482bc8: mov    QWORD PTR [rbx+0x8],rax
    0x2482bcc: xorps  xmm0,xmm0
    0x2482bcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2482bd4: jmp    2482bdc
    0x2482bd6: xorps  xmm0,xmm0
    0x2482bd9: movups XMMWORD PTR [rbx],xmm0
    0x2482bdc: lea    rdi,[rsp+0x10]
    0x2482be1: call   1eb7990 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::~shared_ptr()@plt>
    0x2482be6: lea    rdi,[rsp+0x8]
    0x2482beb: call   1e84de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::~Allocator()@plt>
    0x2482bf0: mov    rax,rbx
    0x2482bf3: add    rsp,0x20
    0x2482bf7: pop    rbx
    0x2482bf8: pop    r14
    0x2482bfa: pop    r15
    0x2482bfc: ret
    0x2482bfd: mov    rbx,rax
    0x2482c00: lea    rdi,[rsp+0x10]
    0x2482c05: call   1eb7990 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::~shared_ptr()@plt>
    0x2482c0a: jmp    2482c0f
    0x2482c0c: mov    rbx,rax
    0x2482c0f: lea    rdi,[rsp+0x8]
    0x2482c14: call   1e84de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::~Allocator()@plt>
    0x2482c19: mov    rdi,rbx
    0x2482c1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2482b80";
}
// XP2 pending 0x2482c30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2482c30: xor    eax,eax
    0x2482c32: cmp    QWORD PTR [rsi],0x0
    0x2482c36: sete   al
    0x2482c39: lea    eax,[rax+rax*4]
    0x2482c3c: ret
    */
    throw "TODO: reconstruct 0x2482c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>
// XP2 pending 0x2581a00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::EffectFactory() {
    /* XP2 assembly
    0x2581a00: push   r14
    0x2581a02: push   rbx
    0x2581a03: push   rax
    0x2581a04: mov    rbx,rdi
    0x2581a07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2581a0c: mov    rax,QWORD PTR [rip+0x1596a25]        # 3b18438 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>+0x84e50>
    0x2581a13: add    rax,0x10
    0x2581a17: mov    QWORD PTR [rbx],rax
    0x2581a1a: lea    rdi,[rip+0x890955]        # 2e12376 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8c6>
    0x2581a21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2581a26: mov    DWORD PTR [rbx+0x8],eax
    0x2581a29: add    rsp,0x8
    0x2581a2d: pop    rbx
    0x2581a2e: pop    r14
    0x2581a30: ret
    0x2581a31: mov    r14,rax
    0x2581a34: mov    rdi,rbx
    0x2581a37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2581a3c: mov    rdi,r14
    0x2581a3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2581a00";
}
// XP2 pending 0x2581b20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::~EffectFactory() {
    /* XP2 assembly
    0x2581b20: push   rbx
    0x2581b21: mov    rbx,rdi
    0x2581b24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2581b29: mov    rdi,rbx
    0x2581b2c: pop    rbx
    0x2581b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2581b20";
}
// XP2 pending 0x2581b40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::GetTypeId() const {
    /* XP2 assembly
    0x2581b40: mov    eax,DWORD PTR [rdi+0x8]
    0x2581b43: ret
    */
    throw "TODO: reconstruct 0x2581b40";
}
// XP2 pending 0x2581b50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::GetTypeName() const {
    /* XP2 assembly
    0x2581b50: lea    rax,[rip+0x89081f]        # 2e12376 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8c6>
    0x2581b57: ret
    */
    throw "TODO: reconstruct 0x2581b50";
}
// XP2 pending 0x2581b60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2581b60: ret
    */
    throw "TODO: reconstruct 0x2581b60";
}
// XP2 pending 0x2581b70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2581b70: mov    al,0x1
    0x2581b72: ret
    */
    throw "TODO: reconstruct 0x2581b70";
}
// XP2 pending 0x2581b80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2581b80: push   r15
    0x2581b82: push   r14
    0x2581b84: push   rbx
    0x2581b85: sub    rsp,0x20
    0x2581b89: mov    r14,rdx
    0x2581b8c: mov    rbx,rdi
    0x2581b8f: lea    r15,[rsp+0x8]
    0x2581b94: mov    rdi,r15
    0x2581b97: call   1e52120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::Allocator()@plt>
    0x2581b9c: lea    rdi,[rsp+0x10]
    0x2581ba1: mov    rsi,r15
    0x2581ba4: call   1f5e020 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictGreatPersonPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictGreatPersonPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictGreatPersonPoints> const&)@plt>
    0x2581ba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2581bae: test   rdi,rdi
    0x2581bb1: je     2581bd6
    0x2581bb3: mov    rsi,r14
    0x2581bb6: call   1f221e0 <GameEffects::Effects::AdjustDistrictGreatPersonPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2581bbb: mov    rax,QWORD PTR [rsp+0x10]
    0x2581bc0: mov    QWORD PTR [rbx],rax
    0x2581bc3: mov    rax,QWORD PTR [rsp+0x18]
    0x2581bc8: mov    QWORD PTR [rbx+0x8],rax
    0x2581bcc: xorps  xmm0,xmm0
    0x2581bcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2581bd4: jmp    2581bdc
    0x2581bd6: xorps  xmm0,xmm0
    0x2581bd9: movups XMMWORD PTR [rbx],xmm0
    0x2581bdc: lea    rdi,[rsp+0x10]
    0x2581be1: call   1e8de60 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::~shared_ptr()@plt>
    0x2581be6: lea    rdi,[rsp+0x8]
    0x2581beb: call   1f1a970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::~Allocator()@plt>
    0x2581bf0: mov    rax,rbx
    0x2581bf3: add    rsp,0x20
    0x2581bf7: pop    rbx
    0x2581bf8: pop    r14
    0x2581bfa: pop    r15
    0x2581bfc: ret
    0x2581bfd: mov    rbx,rax
    0x2581c00: lea    rdi,[rsp+0x10]
    0x2581c05: call   1e8de60 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::~shared_ptr()@plt>
    0x2581c0a: jmp    2581c0f
    0x2581c0c: mov    rbx,rax
    0x2581c0f: lea    rdi,[rsp+0x8]
    0x2581c14: call   1f1a970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::~Allocator()@plt>
    0x2581c19: mov    rdi,rbx
    0x2581c1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2581b80";
}
// XP2 pending 0x2581c30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2581c30: xor    eax,eax
    0x2581c32: cmp    QWORD PTR [rsi],0x0
    0x2581c36: sete   al
    0x2581c39: lea    eax,[rax+rax*4]
    0x2581c3c: ret
    */
    throw "TODO: reconstruct 0x2581c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>
// XP2 pending 0x2482f60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::EffectFactory() {
    /* XP2 assembly
    0x2482f60: push   r14
    0x2482f62: push   rbx
    0x2482f63: push   rax
    0x2482f64: mov    rbx,rdi
    0x2482f67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2482f6c: mov    rax,QWORD PTR [rip+0x1689d0d]        # 3b0cc80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>+0x95c18>
    0x2482f73: add    rax,0x10
    0x2482f77: mov    QWORD PTR [rbx],rax
    0x2482f7a: lea    rdi,[rip+0x98f420]        # 2e123a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8f1>
    0x2482f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2482f86: mov    DWORD PTR [rbx+0x8],eax
    0x2482f89: add    rsp,0x8
    0x2482f8d: pop    rbx
    0x2482f8e: pop    r14
    0x2482f90: ret
    0x2482f91: mov    r14,rax
    0x2482f94: mov    rdi,rbx
    0x2482f97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2482f9c: mov    rdi,r14
    0x2482f9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2482f60";
}
// XP2 pending 0x2483080
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::~EffectFactory() {
    /* XP2 assembly
    0x2483080: push   rbx
    0x2483081: mov    rbx,rdi
    0x2483084: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2483089: mov    rdi,rbx
    0x248308c: pop    rbx
    0x248308d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2483080";
}
// XP2 pending 0x24830a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::GetTypeId() const {
    /* XP2 assembly
    0x24830a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24830a3: ret
    */
    throw "TODO: reconstruct 0x24830a0";
}
// XP2 pending 0x24830b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::GetTypeName() const {
    /* XP2 assembly
    0x24830b0: lea    rax,[rip+0x98f2ea]        # 2e123a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8f1>
    0x24830b7: ret
    */
    throw "TODO: reconstruct 0x24830b0";
}
// XP2 pending 0x24830c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24830c0: ret
    */
    throw "TODO: reconstruct 0x24830c0";
}
// XP2 pending 0x24830d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24830d0: mov    al,0x1
    0x24830d2: ret
    */
    throw "TODO: reconstruct 0x24830d0";
}
// XP2 pending 0x24830e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24830e0: push   r15
    0x24830e2: push   r14
    0x24830e4: push   rbx
    0x24830e5: sub    rsp,0x20
    0x24830e9: mov    r14,rdx
    0x24830ec: mov    rbx,rdi
    0x24830ef: lea    r15,[rsp+0x8]
    0x24830f4: mov    rdi,r15
    0x24830f7: call   1e6c530 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictHousing>::Allocator()@plt>
    0x24830fc: lea    rdi,[rsp+0x10]
    0x2483101: mov    rsi,r15
    0x2483104: call   1f4a570 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictHousing> const&)@plt>
    0x2483109: mov    rdi,QWORD PTR [rsp+0x10]
    0x248310e: test   rdi,rdi
    0x2483111: je     2483136
    0x2483113: mov    rsi,r14
    0x2483116: call   1f4cfe0 <GameEffects::Effects::AdjustDistrictHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248311b: mov    rax,QWORD PTR [rsp+0x10]
    0x2483120: mov    QWORD PTR [rbx],rax
    0x2483123: mov    rax,QWORD PTR [rsp+0x18]
    0x2483128: mov    QWORD PTR [rbx+0x8],rax
    0x248312c: xorps  xmm0,xmm0
    0x248312f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2483134: jmp    248313c
    0x2483136: xorps  xmm0,xmm0
    0x2483139: movups XMMWORD PTR [rbx],xmm0
    0x248313c: lea    rdi,[rsp+0x10]
    0x2483141: call   1e76ab0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictHousing>::~shared_ptr()@plt>
    0x2483146: lea    rdi,[rsp+0x8]
    0x248314b: call   1f199c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictHousing>::~Allocator()@plt>
    0x2483150: mov    rax,rbx
    0x2483153: add    rsp,0x20
    0x2483157: pop    rbx
    0x2483158: pop    r14
    0x248315a: pop    r15
    0x248315c: ret
    0x248315d: mov    rbx,rax
    0x2483160: lea    rdi,[rsp+0x10]
    0x2483165: call   1e76ab0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictHousing>::~shared_ptr()@plt>
    0x248316a: jmp    248316f
    0x248316c: mov    rbx,rax
    0x248316f: lea    rdi,[rsp+0x8]
    0x2483174: call   1f199c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictHousing>::~Allocator()@plt>
    0x2483179: mov    rdi,rbx
    0x248317c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24830e0";
}
// XP2 pending 0x2483190
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2483190: xor    eax,eax
    0x2483192: cmp    QWORD PTR [rsi],0x0
    0x2483196: sete   al
    0x2483199: lea    eax,[rax+rax*4]
    0x248319c: ret
    */
    throw "TODO: reconstruct 0x2483190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>
// XP2 pending 0x25f10f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::EffectFactory() {
    /* XP2 assembly
    0x25f10f0: push   r14
    0x25f10f2: push   rbx
    0x25f10f3: push   rax
    0x25f10f4: mov    rbx,rdi
    0x25f10f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f10fc: mov    rax,QWORD PTR [rip+0x1526125]        # 3b17228 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>+0x77db0>
    0x25f1103: add    rax,0x10
    0x25f1107: mov    QWORD PTR [rbx],rax
    0x25f110a: lea    rdi,[rip+0x8b1530]        # 2ea2641 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf11>
    0x25f1111: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f1116: mov    DWORD PTR [rbx+0x8],eax
    0x25f1119: add    rsp,0x8
    0x25f111d: pop    rbx
    0x25f111e: pop    r14
    0x25f1120: ret
    0x25f1121: mov    r14,rax
    0x25f1124: mov    rdi,rbx
    0x25f1127: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f112c: mov    rdi,r14
    0x25f112f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f10f0";
}
// XP2 pending 0x25f1210
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::~EffectFactory() {
    /* XP2 assembly
    0x25f1210: push   rbx
    0x25f1211: mov    rbx,rdi
    0x25f1214: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f1219: mov    rdi,rbx
    0x25f121c: pop    rbx
    0x25f121d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f1210";
}
// XP2 pending 0x25f1230
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::GetTypeId() const {
    /* XP2 assembly
    0x25f1230: mov    eax,DWORD PTR [rdi+0x8]
    0x25f1233: ret
    */
    throw "TODO: reconstruct 0x25f1230";
}
// XP2 pending 0x25f1240
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::GetTypeName() const {
    /* XP2 assembly
    0x25f1240: lea    rax,[rip+0x8b13fa]        # 2ea2641 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf11>
    0x25f1247: ret
    */
    throw "TODO: reconstruct 0x25f1240";
}
// XP2 pending 0x25f1250
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f1250: ret
    */
    throw "TODO: reconstruct 0x25f1250";
}
// XP2 pending 0x25f1260
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f1260: mov    al,0x1
    0x25f1262: ret
    */
    throw "TODO: reconstruct 0x25f1260";
}
// XP2 pending 0x25f1270
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f1270: push   r15
    0x25f1272: push   r14
    0x25f1274: push   rbx
    0x25f1275: sub    rsp,0x20
    0x25f1279: mov    r14,rdx
    0x25f127c: mov    rbx,rdi
    0x25f127f: lea    r15,[rsp+0x8]
    0x25f1284: mov    rdi,r15
    0x25f1287: call   1f88780 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictPrereq>::Allocator()@plt>
    0x25f128c: lea    rdi,[rsp+0x10]
    0x25f1291: mov    rsi,r15
    0x25f1294: call   1f7e060 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictPrereq> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictPrereq>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictPrereq>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictPrereq> const&)@plt>
    0x25f1299: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f129e: test   rdi,rdi
    0x25f12a1: je     25f12c6
    0x25f12a3: mov    rsi,r14
    0x25f12a6: call   1ecdd90 <GameEffects::Effects::AdjustDistrictPrereq::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f12ab: mov    rax,QWORD PTR [rsp+0x10]
    0x25f12b0: mov    QWORD PTR [rbx],rax
    0x25f12b3: mov    rax,QWORD PTR [rsp+0x18]
    0x25f12b8: mov    QWORD PTR [rbx+0x8],rax
    0x25f12bc: xorps  xmm0,xmm0
    0x25f12bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f12c4: jmp    25f12cc
    0x25f12c6: xorps  xmm0,xmm0
    0x25f12c9: movups XMMWORD PTR [rbx],xmm0
    0x25f12cc: lea    rdi,[rsp+0x10]
    0x25f12d1: call   1e36ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictPrereq>::~shared_ptr()@plt>
    0x25f12d6: lea    rdi,[rsp+0x8]
    0x25f12db: call   1e85960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictPrereq>::~Allocator()@plt>
    0x25f12e0: mov    rax,rbx
    0x25f12e3: add    rsp,0x20
    0x25f12e7: pop    rbx
    0x25f12e8: pop    r14
    0x25f12ea: pop    r15
    0x25f12ec: ret
    0x25f12ed: mov    rbx,rax
    0x25f12f0: lea    rdi,[rsp+0x10]
    0x25f12f5: call   1e36ee0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictPrereq>::~shared_ptr()@plt>
    0x25f12fa: jmp    25f12ff
    0x25f12fc: mov    rbx,rax
    0x25f12ff: lea    rdi,[rsp+0x8]
    0x25f1304: call   1e85960 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictPrereq>::~Allocator()@plt>
    0x25f1309: mov    rdi,rbx
    0x25f130c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f1270";
}
// XP2 pending 0x25f1320
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictPrereq>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f1320: xor    eax,eax
    0x25f1322: cmp    QWORD PTR [rsi],0x0
    0x25f1326: sete   al
    0x25f1329: lea    eax,[rax+rax*4]
    0x25f132c: ret
    */
    throw "TODO: reconstruct 0x25f1320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>
// XP2 pending 0x24834c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::EffectFactory() {
    /* XP2 assembly
    0x24834c0: push   r14
    0x24834c2: push   rbx
    0x24834c3: push   rax
    0x24834c4: mov    rbx,rdi
    0x24834c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24834cc: mov    rax,QWORD PTR [rip+0x168576d]        # 3b08c40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>+0x91b18>
    0x24834d3: add    rax,0x10
    0x24834d7: mov    QWORD PTR [rbx],rax
    0x24834da: lea    rdi,[rip+0x98eedf]        # 2e123c0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x910>
    0x24834e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24834e6: mov    DWORD PTR [rbx+0x8],eax
    0x24834e9: add    rsp,0x8
    0x24834ed: pop    rbx
    0x24834ee: pop    r14
    0x24834f0: ret
    0x24834f1: mov    r14,rax
    0x24834f4: mov    rdi,rbx
    0x24834f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24834fc: mov    rdi,r14
    0x24834ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24834c0";
}
// XP2 pending 0x24835e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::~EffectFactory() {
    /* XP2 assembly
    0x24835e0: push   rbx
    0x24835e1: mov    rbx,rdi
    0x24835e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24835e9: mov    rdi,rbx
    0x24835ec: pop    rbx
    0x24835ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24835e0";
}
// XP2 pending 0x2483600
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::GetTypeId() const {
    /* XP2 assembly
    0x2483600: mov    eax,DWORD PTR [rdi+0x8]
    0x2483603: ret
    */
    throw "TODO: reconstruct 0x2483600";
}
// XP2 pending 0x2483610
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::GetTypeName() const {
    /* XP2 assembly
    0x2483610: lea    rax,[rip+0x98eda9]        # 2e123c0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x910>
    0x2483617: ret
    */
    throw "TODO: reconstruct 0x2483610";
}
// XP2 pending 0x2483620
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2483620: ret
    */
    throw "TODO: reconstruct 0x2483620";
}
// XP2 pending 0x2483630
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2483630: mov    al,0x1
    0x2483632: ret
    */
    throw "TODO: reconstruct 0x2483630";
}
// XP2 pending 0x2483640
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2483640: push   r15
    0x2483642: push   r14
    0x2483644: push   rbx
    0x2483645: sub    rsp,0x20
    0x2483649: mov    r14,rdx
    0x248364c: mov    rbx,rdi
    0x248364f: lea    r15,[rsp+0x8]
    0x2483654: mov    rdi,r15
    0x2483657: call   1e31f10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProduction>::Allocator()@plt>
    0x248365c: lea    rdi,[rsp+0x10]
    0x2483661: mov    rsi,r15
    0x2483664: call   1f0b520 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProduction> const&)@plt>
    0x2483669: mov    rdi,QWORD PTR [rsp+0x10]
    0x248366e: test   rdi,rdi
    0x2483671: je     2483696
    0x2483673: mov    rsi,r14
    0x2483676: call   1e575c0 <GameEffects::Effects::AdjustDistrictProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248367b: mov    rax,QWORD PTR [rsp+0x10]
    0x2483680: mov    QWORD PTR [rbx],rax
    0x2483683: mov    rax,QWORD PTR [rsp+0x18]
    0x2483688: mov    QWORD PTR [rbx+0x8],rax
    0x248368c: xorps  xmm0,xmm0
    0x248368f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2483694: jmp    248369c
    0x2483696: xorps  xmm0,xmm0
    0x2483699: movups XMMWORD PTR [rbx],xmm0
    0x248369c: lea    rdi,[rsp+0x10]
    0x24836a1: call   1f5e350 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProduction>::~shared_ptr()@plt>
    0x24836a6: lea    rdi,[rsp+0x8]
    0x24836ab: call   1e84230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProduction>::~Allocator()@plt>
    0x24836b0: mov    rax,rbx
    0x24836b3: add    rsp,0x20
    0x24836b7: pop    rbx
    0x24836b8: pop    r14
    0x24836ba: pop    r15
    0x24836bc: ret
    0x24836bd: mov    rbx,rax
    0x24836c0: lea    rdi,[rsp+0x10]
    0x24836c5: call   1f5e350 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProduction>::~shared_ptr()@plt>
    0x24836ca: jmp    24836cf
    0x24836cc: mov    rbx,rax
    0x24836cf: lea    rdi,[rsp+0x8]
    0x24836d4: call   1e84230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProduction>::~Allocator()@plt>
    0x24836d9: mov    rdi,rbx
    0x24836dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2483640";
}
// XP2 pending 0x24836f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24836f0: xor    eax,eax
    0x24836f2: cmp    QWORD PTR [rsi],0x0
    0x24836f6: sete   al
    0x24836f9: lea    eax,[rax+rax*4]
    0x24836fc: ret
    */
    throw "TODO: reconstruct 0x24836f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>
// XP2 pending 0x2483a20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::EffectFactory() {
    /* XP2 assembly
    0x2483a20: push   r14
    0x2483a22: push   rbx
    0x2483a23: push   rax
    0x2483a24: mov    rbx,rdi
    0x2483a27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2483a2c: mov    rax,QWORD PTR [rip+0x169002d]        # 3b13a60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>+0x9c878>
    0x2483a33: add    rax,0x10
    0x2483a37: mov    QWORD PTR [rbx],rax
    0x2483a3a: lea    rdi,[rip+0x98e9a1]        # 2e123e2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x932>
    0x2483a41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2483a46: mov    DWORD PTR [rbx+0x8],eax
    0x2483a49: add    rsp,0x8
    0x2483a4d: pop    rbx
    0x2483a4e: pop    r14
    0x2483a50: ret
    0x2483a51: mov    r14,rax
    0x2483a54: mov    rdi,rbx
    0x2483a57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2483a5c: mov    rdi,r14
    0x2483a5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2483a20";
}
// XP2 pending 0x2483b40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::~EffectFactory() {
    /* XP2 assembly
    0x2483b40: push   rbx
    0x2483b41: mov    rbx,rdi
    0x2483b44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2483b49: mov    rdi,rbx
    0x2483b4c: pop    rbx
    0x2483b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2483b40";
}
// XP2 pending 0x2483b60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::GetTypeId() const {
    /* XP2 assembly
    0x2483b60: mov    eax,DWORD PTR [rdi+0x8]
    0x2483b63: ret
    */
    throw "TODO: reconstruct 0x2483b60";
}
// XP2 pending 0x2483b70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::GetTypeName() const {
    /* XP2 assembly
    0x2483b70: lea    rax,[rip+0x98e86b]        # 2e123e2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x932>
    0x2483b77: ret
    */
    throw "TODO: reconstruct 0x2483b70";
}
// XP2 pending 0x2483b80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2483b80: ret
    */
    throw "TODO: reconstruct 0x2483b80";
}
// XP2 pending 0x2483b90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2483b90: mov    al,0x1
    0x2483b92: ret
    */
    throw "TODO: reconstruct 0x2483b90";
}
// XP2 pending 0x2483ba0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2483ba0: push   r15
    0x2483ba2: push   r14
    0x2483ba4: push   rbx
    0x2483ba5: sub    rsp,0x20
    0x2483ba9: mov    r14,rdx
    0x2483bac: mov    rbx,rdi
    0x2483baf: lea    r15,[rsp+0x8]
    0x2483bb4: mov    rdi,r15
    0x2483bb7: call   1ec4dd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProperty>::Allocator()@plt>
    0x2483bbc: lea    rdi,[rsp+0x10]
    0x2483bc1: mov    rsi,r15
    0x2483bc4: call   1e97fc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProperty> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProperty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProperty>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProperty> const&)@plt>
    0x2483bc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2483bce: test   rdi,rdi
    0x2483bd1: je     2483bf6
    0x2483bd3: mov    rsi,r14
    0x2483bd6: call   1e54510 <GameEffects::Effects::AdjustDistrictProperty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2483bdb: mov    rax,QWORD PTR [rsp+0x10]
    0x2483be0: mov    QWORD PTR [rbx],rax
    0x2483be3: mov    rax,QWORD PTR [rsp+0x18]
    0x2483be8: mov    QWORD PTR [rbx+0x8],rax
    0x2483bec: xorps  xmm0,xmm0
    0x2483bef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2483bf4: jmp    2483bfc
    0x2483bf6: xorps  xmm0,xmm0
    0x2483bf9: movups XMMWORD PTR [rbx],xmm0
    0x2483bfc: lea    rdi,[rsp+0x10]
    0x2483c01: call   1e834e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProperty>::~shared_ptr()@plt>
    0x2483c06: lea    rdi,[rsp+0x8]
    0x2483c0b: call   1e4fee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProperty>::~Allocator()@plt>
    0x2483c10: mov    rax,rbx
    0x2483c13: add    rsp,0x20
    0x2483c17: pop    rbx
    0x2483c18: pop    r14
    0x2483c1a: pop    r15
    0x2483c1c: ret
    0x2483c1d: mov    rbx,rax
    0x2483c20: lea    rdi,[rsp+0x10]
    0x2483c25: call   1e834e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictProperty>::~shared_ptr()@plt>
    0x2483c2a: jmp    2483c2f
    0x2483c2c: mov    rbx,rax
    0x2483c2f: lea    rdi,[rsp+0x8]
    0x2483c34: call   1e4fee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictProperty>::~Allocator()@plt>
    0x2483c39: mov    rdi,rbx
    0x2483c3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2483ba0";
}
// XP2 pending 0x2483c50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2483c50: xor    eax,eax
    0x2483c52: cmp    QWORD PTR [rsi],0x0
    0x2483c56: sete   al
    0x2483c59: lea    eax,[rax+rax*4]
    0x2483c5c: ret
    */
    throw "TODO: reconstruct 0x2483c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>
// XP2 pending 0x2483f80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x2483f80: push   r14
    0x2483f82: push   rbx
    0x2483f83: push   rax
    0x2483f84: mov    rbx,rdi
    0x2483f87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2483f8c: mov    rax,QWORD PTR [rip+0x1682fed]        # 3b06f80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>+0x8fcd8>
    0x2483f93: add    rax,0x10
    0x2483f97: mov    QWORD PTR [rbx],rax
    0x2483f9a: lea    rdi,[rip+0xa139e0]        # 2e97981 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2251>
    0x2483fa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2483fa6: mov    DWORD PTR [rbx+0x8],eax
    0x2483fa9: add    rsp,0x8
    0x2483fad: pop    rbx
    0x2483fae: pop    r14
    0x2483fb0: ret
    0x2483fb1: mov    r14,rax
    0x2483fb4: mov    rdi,rbx
    0x2483fb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2483fbc: mov    rdi,r14
    0x2483fbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2483f80";
}
// XP2 pending 0x24840a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24840a0: push   rbx
    0x24840a1: mov    rbx,rdi
    0x24840a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24840a9: mov    rdi,rbx
    0x24840ac: pop    rbx
    0x24840ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24840a0";
}
// XP2 pending 0x24840c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24840c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24840c3: ret
    */
    throw "TODO: reconstruct 0x24840c0";
}
// XP2 pending 0x24840d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24840d0: lea    rax,[rip+0xa138aa]        # 2e97981 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2251>
    0x24840d7: ret
    */
    throw "TODO: reconstruct 0x24840d0";
}
// XP2 pending 0x24840e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24840e0: ret
    */
    throw "TODO: reconstruct 0x24840e0";
}
// XP2 pending 0x24840f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24840f0: mov    al,0x1
    0x24840f2: ret
    */
    throw "TODO: reconstruct 0x24840f0";
}
// XP2 pending 0x2484100
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2484100: push   r15
    0x2484102: push   r14
    0x2484104: push   rbx
    0x2484105: sub    rsp,0x20
    0x2484109: mov    r14,rdx
    0x248410c: mov    rbx,rdi
    0x248410f: lea    r15,[rsp+0x8]
    0x2484114: mov    rdi,r15
    0x2484117: call   1e809e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::Allocator()@plt>
    0x248411c: lea    rdi,[rsp+0x10]
    0x2484121: mov    rsi,r15
    0x2484124: call   1e48f50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier> const&)@plt>
    0x2484129: mov    rdi,QWORD PTR [rsp+0x10]
    0x248412e: test   rdi,rdi
    0x2484131: je     2484156
    0x2484133: mov    rsi,r14
    0x2484136: call   1e91d20 <GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248413b: mov    rax,QWORD PTR [rsp+0x10]
    0x2484140: mov    QWORD PTR [rbx],rax
    0x2484143: mov    rax,QWORD PTR [rsp+0x18]
    0x2484148: mov    QWORD PTR [rbx+0x8],rax
    0x248414c: xorps  xmm0,xmm0
    0x248414f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2484154: jmp    248415c
    0x2484156: xorps  xmm0,xmm0
    0x2484159: movups XMMWORD PTR [rbx],xmm0
    0x248415c: lea    rdi,[rsp+0x10]
    0x2484161: call   1f06120 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::~shared_ptr()@plt>
    0x2484166: lea    rdi,[rsp+0x8]
    0x248416b: call   1f7a630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::~Allocator()@plt>
    0x2484170: mov    rax,rbx
    0x2484173: add    rsp,0x20
    0x2484177: pop    rbx
    0x2484178: pop    r14
    0x248417a: pop    r15
    0x248417c: ret
    0x248417d: mov    rbx,rax
    0x2484180: lea    rdi,[rsp+0x10]
    0x2484185: call   1f06120 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::~shared_ptr()@plt>
    0x248418a: jmp    248418f
    0x248418c: mov    rbx,rax
    0x248418f: lea    rdi,[rsp+0x8]
    0x2484194: call   1f7a630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::~Allocator()@plt>
    0x2484199: mov    rdi,rbx
    0x248419c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2484100";
}
// XP2 pending 0x24841b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24841b0: xor    eax,eax
    0x24841b2: cmp    QWORD PTR [rsi],0x0
    0x24841b6: sete   al
    0x24841b9: lea    eax,[rax+rax*4]
    0x24841bc: ret
    */
    throw "TODO: reconstruct 0x24841b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>
// XP2 pending 0x24844e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::EffectFactory() {
    /* XP2 assembly
    0x24844e0: push   r14
    0x24844e2: push   rbx
    0x24844e3: push   rax
    0x24844e4: mov    rbx,rdi
    0x24844e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24844ec: mov    rax,QWORD PTR [rip+0x1685a35]        # 3b09f28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>+0x92bc0>
    0x24844f3: add    rax,0x10
    0x24844f7: mov    QWORD PTR [rbx],rax
    0x24844fa: lea    rdi,[rip+0xa134b8]        # 2e979b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2289>
    0x2484501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2484506: mov    DWORD PTR [rbx+0x8],eax
    0x2484509: add    rsp,0x8
    0x248450d: pop    rbx
    0x248450e: pop    r14
    0x2484510: ret
    0x2484511: mov    r14,rax
    0x2484514: mov    rdi,rbx
    0x2484517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248451c: mov    rdi,r14
    0x248451f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24844e0";
}
// XP2 pending 0x2484600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::~EffectFactory() {
    /* XP2 assembly
    0x2484600: push   rbx
    0x2484601: mov    rbx,rdi
    0x2484604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2484609: mov    rdi,rbx
    0x248460c: pop    rbx
    0x248460d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2484600";
}
// XP2 pending 0x2484620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::GetTypeId() const {
    /* XP2 assembly
    0x2484620: mov    eax,DWORD PTR [rdi+0x8]
    0x2484623: ret
    */
    throw "TODO: reconstruct 0x2484620";
}
// XP2 pending 0x2484630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::GetTypeName() const {
    /* XP2 assembly
    0x2484630: lea    rax,[rip+0xa13382]        # 2e979b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2289>
    0x2484637: ret
    */
    throw "TODO: reconstruct 0x2484630";
}
// XP2 pending 0x2484640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2484640: ret
    */
    throw "TODO: reconstruct 0x2484640";
}
// XP2 pending 0x2484650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2484650: mov    al,0x1
    0x2484652: ret
    */
    throw "TODO: reconstruct 0x2484650";
}
// XP2 pending 0x2484660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2484660: push   r15
    0x2484662: push   r14
    0x2484664: push   rbx
    0x2484665: sub    rsp,0x20
    0x2484669: mov    r14,rdx
    0x248466c: mov    rbx,rdi
    0x248466f: lea    r15,[rsp+0x8]
    0x2484674: mov    rdi,r15
    0x2484677: call   1eb8590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismChange>::Allocator()@plt>
    0x248467c: lea    rdi,[rsp+0x10]
    0x2484681: mov    rsi,r15
    0x2484684: call   1eff460 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismChange> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismChange> const&)@plt>
    0x2484689: mov    rdi,QWORD PTR [rsp+0x10]
    0x248468e: test   rdi,rdi
    0x2484691: je     24846b6
    0x2484693: mov    rsi,r14
    0x2484696: call   1fa90c0 <GameEffects::Effects::AdjustDistrictTourismChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248469b: mov    rax,QWORD PTR [rsp+0x10]
    0x24846a0: mov    QWORD PTR [rbx],rax
    0x24846a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24846a8: mov    QWORD PTR [rbx+0x8],rax
    0x24846ac: xorps  xmm0,xmm0
    0x24846af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24846b4: jmp    24846bc
    0x24846b6: xorps  xmm0,xmm0
    0x24846b9: movups XMMWORD PTR [rbx],xmm0
    0x24846bc: lea    rdi,[rsp+0x10]
    0x24846c1: call   1ec5000 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismChange>::~shared_ptr()@plt>
    0x24846c6: lea    rdi,[rsp+0x8]
    0x24846cb: call   1e45990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismChange>::~Allocator()@plt>
    0x24846d0: mov    rax,rbx
    0x24846d3: add    rsp,0x20
    0x24846d7: pop    rbx
    0x24846d8: pop    r14
    0x24846da: pop    r15
    0x24846dc: ret
    0x24846dd: mov    rbx,rax
    0x24846e0: lea    rdi,[rsp+0x10]
    0x24846e5: call   1ec5000 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictTourismChange>::~shared_ptr()@plt>
    0x24846ea: jmp    24846ef
    0x24846ec: mov    rbx,rax
    0x24846ef: lea    rdi,[rsp+0x8]
    0x24846f4: call   1e45990 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictTourismChange>::~Allocator()@plt>
    0x24846f9: mov    rdi,rbx
    0x24846fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2484660";
}
// XP2 pending 0x2484710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2484710: xor    eax,eax
    0x2484712: cmp    QWORD PTR [rsi],0x0
    0x2484716: sete   al
    0x2484719: lea    eax,[rax+rax*4]
    0x248471c: ret
    */
    throw "TODO: reconstruct 0x2484710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>
// XP2 pending 0x2484a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::EffectFactory() {
    /* XP2 assembly
    0x2484a40: push   r14
    0x2484a42: push   rbx
    0x2484a43: push   rax
    0x2484a44: mov    rbx,rdi
    0x2484a47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2484a4c: mov    rax,QWORD PTR [rip+0x16814cd]        # 3b05f20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>+0x8eaf8>
    0x2484a53: add    rax,0x10
    0x2484a57: mov    QWORD PTR [rbx],rax
    0x2484a5a: lea    rdi,[rip+0xa12f7e]        # 2e979df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22af>
    0x2484a61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2484a66: mov    DWORD PTR [rbx+0x8],eax
    0x2484a69: add    rsp,0x8
    0x2484a6d: pop    rbx
    0x2484a6e: pop    r14
    0x2484a70: ret
    0x2484a71: mov    r14,rax
    0x2484a74: mov    rdi,rbx
    0x2484a77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2484a7c: mov    rdi,r14
    0x2484a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2484a40";
}
// XP2 pending 0x2484b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2484b60: push   rbx
    0x2484b61: mov    rbx,rdi
    0x2484b64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2484b69: mov    rdi,rbx
    0x2484b6c: pop    rbx
    0x2484b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2484b60";
}
// XP2 pending 0x2484b80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::GetTypeId() const {
    /* XP2 assembly
    0x2484b80: mov    eax,DWORD PTR [rdi+0x8]
    0x2484b83: ret
    */
    throw "TODO: reconstruct 0x2484b80";
}
// XP2 pending 0x2484b90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::GetTypeName() const {
    /* XP2 assembly
    0x2484b90: lea    rax,[rip+0xa12e48]        # 2e979df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22af>
    0x2484b97: ret
    */
    throw "TODO: reconstruct 0x2484b90";
}
// XP2 pending 0x2484ba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2484ba0: ret
    */
    throw "TODO: reconstruct 0x2484ba0";
}
// XP2 pending 0x2484bb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2484bb0: mov    al,0x1
    0x2484bb2: ret
    */
    throw "TODO: reconstruct 0x2484bb0";
}
// XP2 pending 0x2484bc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2484bc0: push   r15
    0x2484bc2: push   r14
    0x2484bc4: push   rbx
    0x2484bc5: sub    rsp,0x20
    0x2484bc9: mov    r14,rdx
    0x2484bcc: mov    rbx,rdi
    0x2484bcf: lea    r15,[rsp+0x8]
    0x2484bd4: mov    rdi,r15
    0x2484bd7: call   1e30de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::Allocator()@plt>
    0x2484bdc: lea    rdi,[rsp+0x10]
    0x2484be1: mov    rsi,r15
    0x2484be4: call   1e069c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus> const&)@plt>
    0x2484be9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2484bee: test   rdi,rdi
    0x2484bf1: je     2484c16
    0x2484bf3: mov    rsi,r14
    0x2484bf6: call   1f32cf0 <GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2484bfb: mov    rax,QWORD PTR [rsp+0x10]
    0x2484c00: mov    QWORD PTR [rbx],rax
    0x2484c03: mov    rax,QWORD PTR [rsp+0x18]
    0x2484c08: mov    QWORD PTR [rbx+0x8],rax
    0x2484c0c: xorps  xmm0,xmm0
    0x2484c0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2484c14: jmp    2484c1c
    0x2484c16: xorps  xmm0,xmm0
    0x2484c19: movups XMMWORD PTR [rbx],xmm0
    0x2484c1c: lea    rdi,[rsp+0x10]
    0x2484c21: call   1e969a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::~shared_ptr()@plt>
    0x2484c26: lea    rdi,[rsp+0x8]
    0x2484c2b: call   1e43ca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::~Allocator()@plt>
    0x2484c30: mov    rax,rbx
    0x2484c33: add    rsp,0x20
    0x2484c37: pop    rbx
    0x2484c38: pop    r14
    0x2484c3a: pop    r15
    0x2484c3c: ret
    0x2484c3d: mov    rbx,rax
    0x2484c40: lea    rdi,[rsp+0x10]
    0x2484c45: call   1e969a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::~shared_ptr()@plt>
    0x2484c4a: jmp    2484c4f
    0x2484c4c: mov    rbx,rax
    0x2484c4f: lea    rdi,[rsp+0x8]
    0x2484c54: call   1e43ca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::~Allocator()@plt>
    0x2484c59: mov    rdi,rbx
    0x2484c5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2484bc0";
}
// XP2 pending 0x2484c70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2484c70: xor    eax,eax
    0x2484c72: cmp    QWORD PTR [rsi],0x0
    0x2484c76: sete   al
    0x2484c79: lea    eax,[rax+rax*4]
    0x2484c7c: ret
    */
    throw "TODO: reconstruct 0x2484c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>
// XP2 pending 0x2484fa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::EffectFactory() {
    /* XP2 assembly
    0x2484fa0: push   r14
    0x2484fa2: push   rbx
    0x2484fa3: push   rax
    0x2484fa4: mov    rbx,rdi
    0x2484fa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2484fac: mov    rax,QWORD PTR [rip+0x1690c6d]        # 3b15c20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>+0x9e738>
    0x2484fb3: add    rax,0x10
    0x2484fb7: mov    QWORD PTR [rbx],rax
    0x2484fba: lea    rdi,[rip+0xa12a5c]        # 2e97a1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22ed>
    0x2484fc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2484fc6: mov    DWORD PTR [rbx+0x8],eax
    0x2484fc9: add    rsp,0x8
    0x2484fcd: pop    rbx
    0x2484fce: pop    r14
    0x2484fd0: ret
    0x2484fd1: mov    r14,rax
    0x2484fd4: mov    rdi,rbx
    0x2484fd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2484fdc: mov    rdi,r14
    0x2484fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2484fa0";
}
// XP2 pending 0x24850c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::~EffectFactory() {
    /* XP2 assembly
    0x24850c0: push   rbx
    0x24850c1: mov    rbx,rdi
    0x24850c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24850c9: mov    rdi,rbx
    0x24850cc: pop    rbx
    0x24850cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24850c0";
}
// XP2 pending 0x24850e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::GetTypeId() const {
    /* XP2 assembly
    0x24850e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24850e3: ret
    */
    throw "TODO: reconstruct 0x24850e0";
}
// XP2 pending 0x24850f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::GetTypeName() const {
    /* XP2 assembly
    0x24850f0: lea    rax,[rip+0xa12926]        # 2e97a1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x22ed>
    0x24850f7: ret
    */
    throw "TODO: reconstruct 0x24850f0";
}
// XP2 pending 0x2485100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2485100: ret
    */
    throw "TODO: reconstruct 0x2485100";
}
// XP2 pending 0x2485110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2485110: mov    al,0x1
    0x2485112: ret
    */
    throw "TODO: reconstruct 0x2485110";
}
// XP2 pending 0x2485120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2485120: push   r15
    0x2485122: push   r14
    0x2485124: push   rbx
    0x2485125: sub    rsp,0x20
    0x2485129: mov    r14,rdx
    0x248512c: mov    rbx,rdi
    0x248512f: lea    r15,[rsp+0x8]
    0x2485134: mov    rdi,r15
    0x2485137: call   1e91870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::Allocator()@plt>
    0x248513c: lea    rdi,[rsp+0x10]
    0x2485141: mov    rsi,r15
    0x2485144: call   1fa12c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus> const&)@plt>
    0x2485149: mov    rdi,QWORD PTR [rsp+0x10]
    0x248514e: test   rdi,rdi
    0x2485151: je     2485176
    0x2485153: mov    rsi,r14
    0x2485156: call   1e14270 <GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248515b: mov    rax,QWORD PTR [rsp+0x10]
    0x2485160: mov    QWORD PTR [rbx],rax
    0x2485163: mov    rax,QWORD PTR [rsp+0x18]
    0x2485168: mov    QWORD PTR [rbx+0x8],rax
    0x248516c: xorps  xmm0,xmm0
    0x248516f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2485174: jmp    248517c
    0x2485176: xorps  xmm0,xmm0
    0x2485179: movups XMMWORD PTR [rbx],xmm0
    0x248517c: lea    rdi,[rsp+0x10]
    0x2485181: call   1e32d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::~shared_ptr()@plt>
    0x2485186: lea    rdi,[rsp+0x8]
    0x248518b: call   1e1f7d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::~Allocator()@plt>
    0x2485190: mov    rax,rbx
    0x2485193: add    rsp,0x20
    0x2485197: pop    rbx
    0x2485198: pop    r14
    0x248519a: pop    r15
    0x248519c: ret
    0x248519d: mov    rbx,rax
    0x24851a0: lea    rdi,[rsp+0x10]
    0x24851a5: call   1e32d50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::~shared_ptr()@plt>
    0x24851aa: jmp    24851af
    0x24851ac: mov    rbx,rax
    0x24851af: lea    rdi,[rsp+0x8]
    0x24851b4: call   1e1f7d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::~Allocator()@plt>
    0x24851b9: mov    rdi,rbx
    0x24851bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485120";
}
// XP2 pending 0x24851d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24851d0: xor    eax,eax
    0x24851d2: cmp    QWORD PTR [rsi],0x0
    0x24851d6: sete   al
    0x24851d9: lea    eax,[rax+rax*4]
    0x24851dc: ret
    */
    throw "TODO: reconstruct 0x24851d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>
// XP2 pending 0x2581fb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::EffectFactory() {
    /* XP2 assembly
    0x2581fb0: push   r14
    0x2581fb2: push   rbx
    0x2581fb3: push   rax
    0x2581fb4: mov    rbx,rdi
    0x2581fb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2581fbc: mov    rax,QWORD PTR [rip+0x158dbdd]        # 3b0fba0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>+0x7c4f8>
    0x2581fc3: add    rax,0x10
    0x2581fc7: mov    QWORD PTR [rbx],rax
    0x2581fca: lea    rdi,[rip+0x890431]        # 2e12402 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x952>
    0x2581fd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2581fd6: mov    DWORD PTR [rbx+0x8],eax
    0x2581fd9: add    rsp,0x8
    0x2581fdd: pop    rbx
    0x2581fde: pop    r14
    0x2581fe0: ret
    0x2581fe1: mov    r14,rax
    0x2581fe4: mov    rdi,rbx
    0x2581fe7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2581fec: mov    rdi,r14
    0x2581fef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2581fb0";
}
// XP2 pending 0x25820d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::~EffectFactory() {
    /* XP2 assembly
    0x25820d0: push   rbx
    0x25820d1: mov    rbx,rdi
    0x25820d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25820d9: mov    rdi,rbx
    0x25820dc: pop    rbx
    0x25820dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25820d0";
}
// XP2 pending 0x25820f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::GetTypeId() const {
    /* XP2 assembly
    0x25820f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25820f3: ret
    */
    throw "TODO: reconstruct 0x25820f0";
}
// XP2 pending 0x2582100
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::GetTypeName() const {
    /* XP2 assembly
    0x2582100: lea    rax,[rip+0x8902fb]        # 2e12402 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x952>
    0x2582107: ret
    */
    throw "TODO: reconstruct 0x2582100";
}
// XP2 pending 0x2582110
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2582110: ret
    */
    throw "TODO: reconstruct 0x2582110";
}
// XP2 pending 0x2582120
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2582120: mov    al,0x1
    0x2582122: ret
    */
    throw "TODO: reconstruct 0x2582120";
}
// XP2 pending 0x2582130
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2582130: push   r15
    0x2582132: push   r14
    0x2582134: push   rbx
    0x2582135: sub    rsp,0x20
    0x2582139: mov    r14,rdx
    0x258213c: mov    rbx,rdi
    0x258213f: lea    r15,[rsp+0x8]
    0x2582144: mov    rdi,r15
    0x2582147: call   1f080b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::Allocator()@plt>
    0x258214c: lea    rdi,[rsp+0x10]
    0x2582151: mov    rsi,r15
    0x2582154: call   1f1a410 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal> const&)@plt>
    0x2582159: mov    rdi,QWORD PTR [rsp+0x10]
    0x258215e: test   rdi,rdi
    0x2582161: je     2582186
    0x2582163: mov    rsi,r14
    0x2582166: call   1ea3f70 <GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258216b: mov    rax,QWORD PTR [rsp+0x10]
    0x2582170: mov    QWORD PTR [rbx],rax
    0x2582173: mov    rax,QWORD PTR [rsp+0x18]
    0x2582178: mov    QWORD PTR [rbx+0x8],rax
    0x258217c: xorps  xmm0,xmm0
    0x258217f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2582184: jmp    258218c
    0x2582186: xorps  xmm0,xmm0
    0x2582189: movups XMMWORD PTR [rbx],xmm0
    0x258218c: lea    rdi,[rsp+0x10]
    0x2582191: call   1e4b0a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::~shared_ptr()@plt>
    0x2582196: lea    rdi,[rsp+0x8]
    0x258219b: call   1e72450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::~Allocator()@plt>
    0x25821a0: mov    rax,rbx
    0x25821a3: add    rsp,0x20
    0x25821a7: pop    rbx
    0x25821a8: pop    r14
    0x25821aa: pop    r15
    0x25821ac: ret
    0x25821ad: mov    rbx,rax
    0x25821b0: lea    rdi,[rsp+0x10]
    0x25821b5: call   1e4b0a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::~shared_ptr()@plt>
    0x25821ba: jmp    25821bf
    0x25821bc: mov    rbx,rax
    0x25821bf: lea    rdi,[rsp+0x8]
    0x25821c4: call   1e72450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::~Allocator()@plt>
    0x25821c9: mov    rdi,rbx
    0x25821cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582130";
}
// XP2 pending 0x25821e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25821e0: xor    eax,eax
    0x25821e2: cmp    QWORD PTR [rsi],0x0
    0x25821e6: sete   al
    0x25821e9: lea    eax,[rax+rax*4]
    0x25821ec: ret
    */
    throw "TODO: reconstruct 0x25821e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>
// XP2 pending 0x2485500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x2485500: push   r14
    0x2485502: push   rbx
    0x2485503: push   rax
    0x2485504: mov    rbx,rdi
    0x2485507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248550c: mov    rax,QWORD PTR [rip+0x16884a5]        # 3b0d9b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>+0x96410>
    0x2485513: add    rax,0x10
    0x2485517: mov    QWORD PTR [rbx],rax
    0x248551a: lea    rdi,[rip+0x98cf37]        # 2e12458 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9a8>
    0x2485521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2485526: mov    DWORD PTR [rbx+0x8],eax
    0x2485529: add    rsp,0x8
    0x248552d: pop    rbx
    0x248552e: pop    r14
    0x2485530: ret
    0x2485531: mov    r14,rax
    0x2485534: mov    rdi,rbx
    0x2485537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248553c: mov    rdi,r14
    0x248553f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485500";
}
// XP2 pending 0x2485620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x2485620: push   rbx
    0x2485621: mov    rbx,rdi
    0x2485624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2485629: mov    rdi,rbx
    0x248562c: pop    rbx
    0x248562d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2485620";
}
// XP2 pending 0x2485640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x2485640: mov    eax,DWORD PTR [rdi+0x8]
    0x2485643: ret
    */
    throw "TODO: reconstruct 0x2485640";
}
// XP2 pending 0x2485650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x2485650: lea    rax,[rip+0x98ce01]        # 2e12458 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9a8>
    0x2485657: ret
    */
    throw "TODO: reconstruct 0x2485650";
}
// XP2 pending 0x2485660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2485660: ret
    */
    throw "TODO: reconstruct 0x2485660";
}
// XP2 pending 0x2485670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2485670: mov    al,0x1
    0x2485672: ret
    */
    throw "TODO: reconstruct 0x2485670";
}
// XP2 pending 0x2485680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2485680: push   r15
    0x2485682: push   r14
    0x2485684: push   rbx
    0x2485685: sub    rsp,0x20
    0x2485689: mov    r14,rdx
    0x248568c: mov    rbx,rdi
    0x248568f: lea    r15,[rsp+0x8]
    0x2485694: mov    rdi,r15
    0x2485697: call   1f65160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldChange>::Allocator()@plt>
    0x248569c: lea    rdi,[rsp+0x10]
    0x24856a1: mov    rsi,r15
    0x24856a4: call   1f221c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldChange> const&)@plt>
    0x24856a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24856ae: test   rdi,rdi
    0x24856b1: je     24856d6
    0x24856b3: mov    rsi,r14
    0x24856b6: call   1e05820 <GameEffects::Effects::AdjustDistrictYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24856bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24856c0: mov    QWORD PTR [rbx],rax
    0x24856c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24856c8: mov    QWORD PTR [rbx+0x8],rax
    0x24856cc: xorps  xmm0,xmm0
    0x24856cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24856d4: jmp    24856dc
    0x24856d6: xorps  xmm0,xmm0
    0x24856d9: movups XMMWORD PTR [rbx],xmm0
    0x24856dc: lea    rdi,[rsp+0x10]
    0x24856e1: call   1f44500 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldChange>::~shared_ptr()@plt>
    0x24856e6: lea    rdi,[rsp+0x8]
    0x24856eb: call   1f43480 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldChange>::~Allocator()@plt>
    0x24856f0: mov    rax,rbx
    0x24856f3: add    rsp,0x20
    0x24856f7: pop    rbx
    0x24856f8: pop    r14
    0x24856fa: pop    r15
    0x24856fc: ret
    0x24856fd: mov    rbx,rax
    0x2485700: lea    rdi,[rsp+0x10]
    0x2485705: call   1f44500 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldChange>::~shared_ptr()@plt>
    0x248570a: jmp    248570f
    0x248570c: mov    rbx,rax
    0x248570f: lea    rdi,[rsp+0x8]
    0x2485714: call   1f43480 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldChange>::~Allocator()@plt>
    0x2485719: mov    rdi,rbx
    0x248571c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485680";
}
// XP2 pending 0x2485730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2485730: xor    eax,eax
    0x2485732: cmp    QWORD PTR [rsi],0x0
    0x2485736: sete   al
    0x2485739: lea    eax,[rax+rax*4]
    0x248573c: ret
    */
    throw "TODO: reconstruct 0x2485730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>
// XP2 pending 0x2485a60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x2485a60: push   r14
    0x2485a62: push   rbx
    0x2485a63: push   rax
    0x2485a64: mov    rbx,rdi
    0x2485a67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2485a6c: mov    rax,QWORD PTR [rip+0x16942b5]        # 3b19d28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>+0xa26c0>
    0x2485a73: add    rax,0x10
    0x2485a77: mov    QWORD PTR [rbx],rax
    0x2485a7a: lea    rdi,[rip+0x98c9fb]        # 2e1247c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9cc>
    0x2485a81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2485a86: mov    DWORD PTR [rbx+0x8],eax
    0x2485a89: add    rsp,0x8
    0x2485a8d: pop    rbx
    0x2485a8e: pop    r14
    0x2485a90: ret
    0x2485a91: mov    r14,rax
    0x2485a94: mov    rdi,rbx
    0x2485a97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2485a9c: mov    rdi,r14
    0x2485a9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485a60";
}
// XP2 pending 0x2485b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2485b80: push   rbx
    0x2485b81: mov    rbx,rdi
    0x2485b84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2485b89: mov    rdi,rbx
    0x2485b8c: pop    rbx
    0x2485b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2485b80";
}
// XP2 pending 0x2485ba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2485ba0: mov    eax,DWORD PTR [rdi+0x8]
    0x2485ba3: ret
    */
    throw "TODO: reconstruct 0x2485ba0";
}
// XP2 pending 0x2485bb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2485bb0: lea    rax,[rip+0x98c8c5]        # 2e1247c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9cc>
    0x2485bb7: ret
    */
    throw "TODO: reconstruct 0x2485bb0";
}
// XP2 pending 0x2485bc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2485bc0: ret
    */
    throw "TODO: reconstruct 0x2485bc0";
}
// XP2 pending 0x2485bd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2485bd0: mov    al,0x1
    0x2485bd2: ret
    */
    throw "TODO: reconstruct 0x2485bd0";
}
// XP2 pending 0x2485be0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2485be0: push   r15
    0x2485be2: push   r14
    0x2485be4: push   rbx
    0x2485be5: sub    rsp,0x20
    0x2485be9: mov    r14,rdx
    0x2485bec: mov    rbx,rdi
    0x2485bef: lea    r15,[rsp+0x8]
    0x2485bf4: mov    rdi,r15
    0x2485bf7: call   1e8f450 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldModifier>::Allocator()@plt>
    0x2485bfc: lea    rdi,[rsp+0x10]
    0x2485c01: mov    rsi,r15
    0x2485c04: call   1e71bf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldModifier> const&)@plt>
    0x2485c09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2485c0e: test   rdi,rdi
    0x2485c11: je     2485c36
    0x2485c13: mov    rsi,r14
    0x2485c16: call   1f64270 <GameEffects::Effects::AdjustDistrictYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2485c1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2485c20: mov    QWORD PTR [rbx],rax
    0x2485c23: mov    rax,QWORD PTR [rsp+0x18]
    0x2485c28: mov    QWORD PTR [rbx+0x8],rax
    0x2485c2c: xorps  xmm0,xmm0
    0x2485c2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2485c34: jmp    2485c3c
    0x2485c36: xorps  xmm0,xmm0
    0x2485c39: movups XMMWORD PTR [rbx],xmm0
    0x2485c3c: lea    rdi,[rsp+0x10]
    0x2485c41: call   1eff890 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldModifier>::~shared_ptr()@plt>
    0x2485c46: lea    rdi,[rsp+0x8]
    0x2485c4b: call   1e547d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldModifier>::~Allocator()@plt>
    0x2485c50: mov    rax,rbx
    0x2485c53: add    rsp,0x20
    0x2485c57: pop    rbx
    0x2485c58: pop    r14
    0x2485c5a: pop    r15
    0x2485c5c: ret
    0x2485c5d: mov    rbx,rax
    0x2485c60: lea    rdi,[rsp+0x10]
    0x2485c65: call   1eff890 <std::__1::shared_ptr<GameEffects::Effects::AdjustDistrictYieldModifier>::~shared_ptr()@plt>
    0x2485c6a: jmp    2485c6f
    0x2485c6c: mov    rbx,rax
    0x2485c6f: lea    rdi,[rsp+0x8]
    0x2485c74: call   1e547d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDistrictYieldModifier>::~Allocator()@plt>
    0x2485c79: mov    rdi,rbx
    0x2485c7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485be0";
}
// XP2 pending 0x2485c90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2485c90: xor    eax,eax
    0x2485c92: cmp    QWORD PTR [rsi],0x0
    0x2485c96: sete   al
    0x2485c99: lea    eax,[rax+rax*4]
    0x2485c9c: ret
    */
    throw "TODO: reconstruct 0x2485c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>
// XP2 pending 0x2485fc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::EffectFactory() {
    /* XP2 assembly
    0x2485fc0: push   r14
    0x2485fc2: push   rbx
    0x2485fc3: push   rax
    0x2485fc4: mov    rbx,rdi
    0x2485fc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2485fcc: mov    rax,QWORD PTR [rip+0x16968f5]        # 3b1c8c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>+0xa51a0>
    0x2485fd3: add    rax,0x10
    0x2485fd7: mov    QWORD PTR [rbx],rax
    0x2485fda: lea    rdi,[rip+0x98c4c1]        # 2e124a2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9f2>
    0x2485fe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2485fe6: mov    DWORD PTR [rbx+0x8],eax
    0x2485fe9: add    rsp,0x8
    0x2485fed: pop    rbx
    0x2485fee: pop    r14
    0x2485ff0: ret
    0x2485ff1: mov    r14,rax
    0x2485ff4: mov    rdi,rbx
    0x2485ff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2485ffc: mov    rdi,r14
    0x2485fff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2485fc0";
}
// XP2 pending 0x24860e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::~EffectFactory() {
    /* XP2 assembly
    0x24860e0: push   rbx
    0x24860e1: mov    rbx,rdi
    0x24860e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24860e9: mov    rdi,rbx
    0x24860ec: pop    rbx
    0x24860ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24860e0";
}
// XP2 pending 0x2486100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::GetTypeId() const {
    /* XP2 assembly
    0x2486100: mov    eax,DWORD PTR [rdi+0x8]
    0x2486103: ret
    */
    throw "TODO: reconstruct 0x2486100";
}
// XP2 pending 0x2486110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::GetTypeName() const {
    /* XP2 assembly
    0x2486110: lea    rax,[rip+0x98c38b]        # 2e124a2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9f2>
    0x2486117: ret
    */
    throw "TODO: reconstruct 0x2486110";
}
// XP2 pending 0x2486120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2486120: ret
    */
    throw "TODO: reconstruct 0x2486120";
}
// XP2 pending 0x2486130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2486130: mov    al,0x1
    0x2486132: ret
    */
    throw "TODO: reconstruct 0x2486130";
}
// XP2 pending 0x2486140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2486140: push   r15
    0x2486142: push   r14
    0x2486144: push   rbx
    0x2486145: sub    rsp,0x20
    0x2486149: mov    r14,rdx
    0x248614c: mov    rbx,rdi
    0x248614f: lea    r15,[rsp+0x8]
    0x2486154: mov    rdi,r15
    0x2486157: call   1f7f2c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::Allocator()@plt>
    0x248615c: lea    rdi,[rsp+0x10]
    0x2486161: mov    rsi,r15
    0x2486164: call   1edbd20 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken> const&)@plt>
    0x2486169: mov    rdi,QWORD PTR [rsp+0x10]
    0x248616e: test   rdi,rdi
    0x2486171: je     2486196
    0x2486173: mov    rsi,r14
    0x2486176: call   1f60de0 <GameEffects::Effects::AdjustDuplicateFirstInfluenceToken::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248617b: mov    rax,QWORD PTR [rsp+0x10]
    0x2486180: mov    QWORD PTR [rbx],rax
    0x2486183: mov    rax,QWORD PTR [rsp+0x18]
    0x2486188: mov    QWORD PTR [rbx+0x8],rax
    0x248618c: xorps  xmm0,xmm0
    0x248618f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2486194: jmp    248619c
    0x2486196: xorps  xmm0,xmm0
    0x2486199: movups XMMWORD PTR [rbx],xmm0
    0x248619c: lea    rdi,[rsp+0x10]
    0x24861a1: call   1edd550 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::~shared_ptr()@plt>
    0x24861a6: lea    rdi,[rsp+0x8]
    0x24861ab: call   1ee1a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::~Allocator()@plt>
    0x24861b0: mov    rax,rbx
    0x24861b3: add    rsp,0x20
    0x24861b7: pop    rbx
    0x24861b8: pop    r14
    0x24861ba: pop    r15
    0x24861bc: ret
    0x24861bd: mov    rbx,rax
    0x24861c0: lea    rdi,[rsp+0x10]
    0x24861c5: call   1edd550 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::~shared_ptr()@plt>
    0x24861ca: jmp    24861cf
    0x24861cc: mov    rbx,rax
    0x24861cf: lea    rdi,[rsp+0x8]
    0x24861d4: call   1ee1a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::~Allocator()@plt>
    0x24861d9: mov    rdi,rbx
    0x24861dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2486140";
}
// XP2 pending 0x24861f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24861f0: xor    eax,eax
    0x24861f2: cmp    QWORD PTR [rsi],0x0
    0x24861f6: sete   al
    0x24861f9: lea    eax,[rax+rax*4]
    0x24861fc: ret
    */
    throw "TODO: reconstruct 0x24861f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>
// XP2 pending 0x2486520
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::EffectFactory() {
    /* XP2 assembly
    0x2486520: push   r14
    0x2486522: push   rbx
    0x2486523: push   rax
    0x2486524: mov    rbx,rdi
    0x2486527: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248652c: mov    rax,QWORD PTR [rip+0x1698b4d]        # 3b1f080 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>+0xa7898>
    0x2486533: add    rax,0x10
    0x2486537: mov    QWORD PTR [rbx],rax
    0x248653a: lea    rdi,[rip+0x98bf8f]        # 2e124d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa20>
    0x2486541: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2486546: mov    DWORD PTR [rbx+0x8],eax
    0x2486549: add    rsp,0x8
    0x248654d: pop    rbx
    0x248654e: pop    r14
    0x2486550: ret
    0x2486551: mov    r14,rax
    0x2486554: mov    rdi,rbx
    0x2486557: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248655c: mov    rdi,r14
    0x248655f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2486520";
}
// XP2 pending 0x2486640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::~EffectFactory() {
    /* XP2 assembly
    0x2486640: push   rbx
    0x2486641: mov    rbx,rdi
    0x2486644: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2486649: mov    rdi,rbx
    0x248664c: pop    rbx
    0x248664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2486640";
}
// XP2 pending 0x2486660
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::GetTypeId() const {
    /* XP2 assembly
    0x2486660: mov    eax,DWORD PTR [rdi+0x8]
    0x2486663: ret
    */
    throw "TODO: reconstruct 0x2486660";
}
// XP2 pending 0x2486670
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::GetTypeName() const {
    /* XP2 assembly
    0x2486670: lea    rax,[rip+0x98be59]        # 2e124d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa20>
    0x2486677: ret
    */
    throw "TODO: reconstruct 0x2486670";
}
// XP2 pending 0x2486680
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2486680: ret
    */
    throw "TODO: reconstruct 0x2486680";
}
// XP2 pending 0x2486690
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2486690: mov    al,0x1
    0x2486692: ret
    */
    throw "TODO: reconstruct 0x2486690";
}
// XP2 pending 0x24866a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24866a0: push   r15
    0x24866a2: push   r14
    0x24866a4: push   rbx
    0x24866a5: sub    rsp,0x20
    0x24866a9: mov    r14,rdx
    0x24866ac: mov    rbx,rdi
    0x24866af: lea    r15,[rsp+0x8]
    0x24866b4: mov    rdi,r15
    0x24866b7: call   1e72ec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::Allocator()@plt>
    0x24866bc: lea    rdi,[rsp+0x10]
    0x24866c1: mov    rsi,r15
    0x24866c4: call   1f1c250 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment> const&)@plt>
    0x24866c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24866ce: test   rdi,rdi
    0x24866d1: je     24866f6
    0x24866d3: mov    rsi,r14
    0x24866d6: call   1e690d0 <GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24866db: mov    rax,QWORD PTR [rsp+0x10]
    0x24866e0: mov    QWORD PTR [rbx],rax
    0x24866e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24866e8: mov    QWORD PTR [rbx+0x8],rax
    0x24866ec: xorps  xmm0,xmm0
    0x24866ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24866f4: jmp    24866fc
    0x24866f6: xorps  xmm0,xmm0
    0x24866f9: movups XMMWORD PTR [rbx],xmm0
    0x24866fc: lea    rdi,[rsp+0x10]
    0x2486701: call   1f0dd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::~shared_ptr()@plt>
    0x2486706: lea    rdi,[rsp+0x8]
    0x248670b: call   1e54300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::~Allocator()@plt>
    0x2486710: mov    rax,rbx
    0x2486713: add    rsp,0x20
    0x2486717: pop    rbx
    0x2486718: pop    r14
    0x248671a: pop    r15
    0x248671c: ret
    0x248671d: mov    rbx,rax
    0x2486720: lea    rdi,[rsp+0x10]
    0x2486725: call   1f0dd50 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::~shared_ptr()@plt>
    0x248672a: jmp    248672f
    0x248672c: mov    rbx,rax
    0x248672f: lea    rdi,[rsp+0x8]
    0x2486734: call   1e54300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::~Allocator()@plt>
    0x2486739: mov    rdi,rbx
    0x248673c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24866a0";
}
// XP2 pending 0x2486750
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2486750: xor    eax,eax
    0x2486752: cmp    QWORD PTR [rsi],0x0
    0x2486756: sete   al
    0x2486759: lea    eax,[rax+rax*4]
    0x248675c: ret
    */
    throw "TODO: reconstruct 0x2486750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>
// XP2 pending 0x2582580
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::EffectFactory() {
    /* XP2 assembly
    0x2582580: push   r14
    0x2582582: push   rbx
    0x2582583: push   rax
    0x2582584: mov    rbx,rdi
    0x2582587: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x258258c: mov    rax,QWORD PTR [rip+0x1593a85]        # 3b16018 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>+0x828b0>
    0x2582593: add    rax,0x10
    0x2582597: mov    QWORD PTR [rbx],rax
    0x258259a: lea    rdi,[rip+0x91bbaf]        # 2e9e150 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a20>
    0x25825a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25825a6: mov    DWORD PTR [rbx+0x8],eax
    0x25825a9: add    rsp,0x8
    0x25825ad: pop    rbx
    0x25825ae: pop    r14
    0x25825b0: ret
    0x25825b1: mov    r14,rax
    0x25825b4: mov    rdi,rbx
    0x25825b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25825bc: mov    rdi,r14
    0x25825bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582580";
}
// XP2 pending 0x25826a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::~EffectFactory() {
    /* XP2 assembly
    0x25826a0: push   rbx
    0x25826a1: mov    rbx,rdi
    0x25826a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25826a9: mov    rdi,rbx
    0x25826ac: pop    rbx
    0x25826ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25826a0";
}
// XP2 pending 0x25826c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::GetTypeId() const {
    /* XP2 assembly
    0x25826c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25826c3: ret
    */
    throw "TODO: reconstruct 0x25826c0";
}
// XP2 pending 0x25826d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::GetTypeName() const {
    /* XP2 assembly
    0x25826d0: lea    rax,[rip+0x91ba79]        # 2e9e150 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a20>
    0x25826d7: ret
    */
    throw "TODO: reconstruct 0x25826d0";
}
// XP2 pending 0x25826e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25826e0: ret
    */
    throw "TODO: reconstruct 0x25826e0";
}
// XP2 pending 0x25826f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25826f0: mov    al,0x1
    0x25826f2: ret
    */
    throw "TODO: reconstruct 0x25826f0";
}
// XP2 pending 0x2582700
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2582700: push   r15
    0x2582702: push   r14
    0x2582704: push   rbx
    0x2582705: sub    rsp,0x20
    0x2582709: mov    r14,rdx
    0x258270c: mov    rbx,rdi
    0x258270f: lea    r15,[rsp+0x8]
    0x2582714: mov    rdi,r15
    0x2582717: call   1e22c40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::Allocator()@plt>
    0x258271c: lea    rdi,[rsp+0x10]
    0x2582721: mov    rsi,r15
    0x2582724: call   1edd890 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion> const&)@plt>
    0x2582729: mov    rdi,QWORD PTR [rsp+0x10]
    0x258272e: test   rdi,rdi
    0x2582731: je     2582756
    0x2582733: mov    rsi,r14
    0x2582736: call   1f79070 <GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x258273b: mov    rax,QWORD PTR [rsp+0x10]
    0x2582740: mov    QWORD PTR [rbx],rax
    0x2582743: mov    rax,QWORD PTR [rsp+0x18]
    0x2582748: mov    QWORD PTR [rbx+0x8],rax
    0x258274c: xorps  xmm0,xmm0
    0x258274f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2582754: jmp    258275c
    0x2582756: xorps  xmm0,xmm0
    0x2582759: movups XMMWORD PTR [rbx],xmm0
    0x258275c: lea    rdi,[rsp+0x10]
    0x2582761: call   1f9ea00 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::~shared_ptr()@plt>
    0x2582766: lea    rdi,[rsp+0x8]
    0x258276b: call   1f2a8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::~Allocator()@plt>
    0x2582770: mov    rax,rbx
    0x2582773: add    rsp,0x20
    0x2582777: pop    rbx
    0x2582778: pop    r14
    0x258277a: pop    r15
    0x258277c: ret
    0x258277d: mov    rbx,rax
    0x2582780: lea    rdi,[rsp+0x10]
    0x2582785: call   1f9ea00 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::~shared_ptr()@plt>
    0x258278a: jmp    258278f
    0x258278c: mov    rbx,rax
    0x258278f: lea    rdi,[rsp+0x8]
    0x2582794: call   1f2a8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::~Allocator()@plt>
    0x2582799: mov    rdi,rbx
    0x258279c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582700";
}
// XP2 pending 0x25827b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25827b0: xor    eax,eax
    0x25827b2: cmp    QWORD PTR [rsi],0x0
    0x25827b6: sete   al
    0x25827b9: lea    eax,[rax+rax*4]
    0x25827bc: ret
    */
    throw "TODO: reconstruct 0x25827b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>
// XP2 pending 0x2486a80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::EffectFactory() {
    /* XP2 assembly
    0x2486a80: push   r14
    0x2486a82: push   rbx
    0x2486a83: push   rax
    0x2486a84: mov    rbx,rdi
    0x2486a87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2486a8c: mov    rax,QWORD PTR [rip+0x1697f75]        # 3b1ea08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>+0xa7160>
    0x2486a93: add    rax,0x10
    0x2486a97: mov    QWORD PTR [rbx],rax
    0x2486a9a: lea    rdi,[rip+0xa10fd5]        # 2e97a76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2346>
    0x2486aa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2486aa6: mov    DWORD PTR [rbx+0x8],eax
    0x2486aa9: add    rsp,0x8
    0x2486aad: pop    rbx
    0x2486aae: pop    r14
    0x2486ab0: ret
    0x2486ab1: mov    r14,rax
    0x2486ab4: mov    rdi,rbx
    0x2486ab7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2486abc: mov    rdi,r14
    0x2486abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2486a80";
}
// XP2 pending 0x2486ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::~EffectFactory() {
    /* XP2 assembly
    0x2486ba0: push   rbx
    0x2486ba1: mov    rbx,rdi
    0x2486ba4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2486ba9: mov    rdi,rbx
    0x2486bac: pop    rbx
    0x2486bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2486ba0";
}
// XP2 pending 0x2486bc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::GetTypeId() const {
    /* XP2 assembly
    0x2486bc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2486bc3: ret
    */
    throw "TODO: reconstruct 0x2486bc0";
}
// XP2 pending 0x2486bd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::GetTypeName() const {
    /* XP2 assembly
    0x2486bd0: lea    rax,[rip+0xa10e9f]        # 2e97a76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2346>
    0x2486bd7: ret
    */
    throw "TODO: reconstruct 0x2486bd0";
}
// XP2 pending 0x2486be0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2486be0: ret
    */
    throw "TODO: reconstruct 0x2486be0";
}
// XP2 pending 0x2486bf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2486bf0: mov    al,0x1
    0x2486bf2: ret
    */
    throw "TODO: reconstruct 0x2486bf0";
}
// XP2 pending 0x2486c00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2486c00: push   r15
    0x2486c02: push   r14
    0x2486c04: push   rbx
    0x2486c05: sub    rsp,0x20
    0x2486c09: mov    r14,rdx
    0x2486c0c: mov    rbx,rdi
    0x2486c0f: lea    r15,[rsp+0x8]
    0x2486c14: mov    rdi,r15
    0x2486c17: call   1e9f0c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::Allocator()@plt>
    0x2486c1c: lea    rdi,[rsp+0x10]
    0x2486c21: mov    rsi,r15
    0x2486c24: call   1faa1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo> const&)@plt>
    0x2486c29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2486c2e: test   rdi,rdi
    0x2486c31: je     2486c56
    0x2486c33: mov    rsi,r14
    0x2486c36: call   1eec2a0 <GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2486c3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2486c40: mov    QWORD PTR [rbx],rax
    0x2486c43: mov    rax,QWORD PTR [rsp+0x18]
    0x2486c48: mov    QWORD PTR [rbx+0x8],rax
    0x2486c4c: xorps  xmm0,xmm0
    0x2486c4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2486c54: jmp    2486c5c
    0x2486c56: xorps  xmm0,xmm0
    0x2486c59: movups XMMWORD PTR [rbx],xmm0
    0x2486c5c: lea    rdi,[rsp+0x10]
    0x2486c61: call   1e1dc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::~shared_ptr()@plt>
    0x2486c66: lea    rdi,[rsp+0x8]
    0x2486c6b: call   1f00600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::~Allocator()@plt>
    0x2486c70: mov    rax,rbx
    0x2486c73: add    rsp,0x20
    0x2486c77: pop    rbx
    0x2486c78: pop    r14
    0x2486c7a: pop    r15
    0x2486c7c: ret
    0x2486c7d: mov    rbx,rax
    0x2486c80: lea    rdi,[rsp+0x10]
    0x2486c85: call   1e1dc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::~shared_ptr()@plt>
    0x2486c8a: jmp    2486c8f
    0x2486c8c: mov    rbx,rax
    0x2486c8f: lea    rdi,[rsp+0x8]
    0x2486c94: call   1f00600 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::~Allocator()@plt>
    0x2486c99: mov    rdi,rbx
    0x2486c9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2486c00";
}
// XP2 pending 0x2486cb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2486cb0: xor    eax,eax
    0x2486cb2: cmp    QWORD PTR [rsi],0x0
    0x2486cb6: sete   al
    0x2486cb9: lea    eax,[rax+rax*4]
    0x2486cbc: ret
    */
    throw "TODO: reconstruct 0x2486cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>
// XP2 pending 0x2486fe0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::EffectFactory() {
    /* XP2 assembly
    0x2486fe0: push   r14
    0x2486fe2: push   rbx
    0x2486fe3: push   rax
    0x2486fe4: mov    rbx,rdi
    0x2486fe7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2486fec: mov    rax,QWORD PTR [rip+0x1680e95]        # 3b07e88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>+0x90520>
    0x2486ff3: add    rax,0x10
    0x2486ff7: mov    QWORD PTR [rbx],rax
    0x2486ffa: lea    rdi,[rip+0xa10ab1]        # 2e97ab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2382>
    0x2487001: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2487006: mov    DWORD PTR [rbx+0x8],eax
    0x2487009: add    rsp,0x8
    0x248700d: pop    rbx
    0x248700e: pop    r14
    0x2487010: ret
    0x2487011: mov    r14,rax
    0x2487014: mov    rdi,rbx
    0x2487017: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248701c: mov    rdi,r14
    0x248701f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2486fe0";
}
// XP2 pending 0x2487100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::~EffectFactory() {
    /* XP2 assembly
    0x2487100: push   rbx
    0x2487101: mov    rbx,rdi
    0x2487104: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2487109: mov    rdi,rbx
    0x248710c: pop    rbx
    0x248710d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2487100";
}
// XP2 pending 0x2487120
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::GetTypeId() const {
    /* XP2 assembly
    0x2487120: mov    eax,DWORD PTR [rdi+0x8]
    0x2487123: ret
    */
    throw "TODO: reconstruct 0x2487120";
}
// XP2 pending 0x2487130
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::GetTypeName() const {
    /* XP2 assembly
    0x2487130: lea    rax,[rip+0xa1097b]        # 2e97ab2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2382>
    0x2487137: ret
    */
    throw "TODO: reconstruct 0x2487130";
}
// XP2 pending 0x2487140
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2487140: ret
    */
    throw "TODO: reconstruct 0x2487140";
}
// XP2 pending 0x2487150
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2487150: mov    al,0x1
    0x2487152: ret
    */
    throw "TODO: reconstruct 0x2487150";
}
// XP2 pending 0x2487160
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2487160: push   r15
    0x2487162: push   r14
    0x2487164: push   rbx
    0x2487165: sub    rsp,0x20
    0x2487169: mov    r14,rdx
    0x248716c: mov    rbx,rdi
    0x248716f: lea    r15,[rsp+0x8]
    0x2487174: mov    rdi,r15
    0x2487177: call   1eaeaf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEmbarkedUnitMovement>::Allocator()@plt>
    0x248717c: lea    rdi,[rsp+0x10]
    0x2487181: mov    rsi,r15
    0x2487184: call   1e59740 <std::__1::shared_ptr<GameEffects::Effects::AdjustEmbarkedUnitMovement> std::__1::shared_ptr<GameEffects::Effects::AdjustEmbarkedUnitMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEmbarkedUnitMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEmbarkedUnitMovement> const&)@plt>
    0x2487189: mov    rdi,QWORD PTR [rsp+0x10]
    0x248718e: test   rdi,rdi
    0x2487191: je     24871b6
    0x2487193: mov    rsi,r14
    0x2487196: call   1f1fa40 <GameEffects::Effects::AdjustEmbarkedUnitMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248719b: mov    rax,QWORD PTR [rsp+0x10]
    0x24871a0: mov    QWORD PTR [rbx],rax
    0x24871a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24871a8: mov    QWORD PTR [rbx+0x8],rax
    0x24871ac: xorps  xmm0,xmm0
    0x24871af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24871b4: jmp    24871bc
    0x24871b6: xorps  xmm0,xmm0
    0x24871b9: movups XMMWORD PTR [rbx],xmm0
    0x24871bc: lea    rdi,[rsp+0x10]
    0x24871c1: call   1f25370 <std::__1::shared_ptr<GameEffects::Effects::AdjustEmbarkedUnitMovement>::~shared_ptr()@plt>
    0x24871c6: lea    rdi,[rsp+0x8]
    0x24871cb: call   1fab8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEmbarkedUnitMovement>::~Allocator()@plt>
    0x24871d0: mov    rax,rbx
    0x24871d3: add    rsp,0x20
    0x24871d7: pop    rbx
    0x24871d8: pop    r14
    0x24871da: pop    r15
    0x24871dc: ret
    0x24871dd: mov    rbx,rax
    0x24871e0: lea    rdi,[rsp+0x10]
    0x24871e5: call   1f25370 <std::__1::shared_ptr<GameEffects::Effects::AdjustEmbarkedUnitMovement>::~shared_ptr()@plt>
    0x24871ea: jmp    24871ef
    0x24871ec: mov    rbx,rax
    0x24871ef: lea    rdi,[rsp+0x8]
    0x24871f4: call   1fab8d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEmbarkedUnitMovement>::~Allocator()@plt>
    0x24871f9: mov    rdi,rbx
    0x24871fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2487160";
}
// XP2 pending 0x2487210
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEmbarkedUnitMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2487210: xor    eax,eax
    0x2487212: cmp    QWORD PTR [rsi],0x0
    0x2487216: sete   al
    0x2487219: lea    eax,[rax+rax*4]
    0x248721c: ret
    */
    throw "TODO: reconstruct 0x2487210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>
// XP2 pending 0x2487540
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::EffectFactory() {
    /* XP2 assembly
    0x2487540: push   r14
    0x2487542: push   rbx
    0x2487543: push   rax
    0x2487544: mov    rbx,rdi
    0x2487547: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248754c: mov    rax,QWORD PTR [rip+0x168addd]        # 3b12330 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>+0x9a908>
    0x2487553: add    rax,0x10
    0x2487557: mov    QWORD PTR [rbx],rax
    0x248755a: lea    rdi,[rip+0xa1057d]        # 2e97ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ae>
    0x2487561: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2487566: mov    DWORD PTR [rbx+0x8],eax
    0x2487569: add    rsp,0x8
    0x248756d: pop    rbx
    0x248756e: pop    r14
    0x2487570: ret
    0x2487571: mov    r14,rax
    0x2487574: mov    rdi,rbx
    0x2487577: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248757c: mov    rdi,r14
    0x248757f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2487540";
}
// XP2 pending 0x2487660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::~EffectFactory() {
    /* XP2 assembly
    0x2487660: push   rbx
    0x2487661: mov    rbx,rdi
    0x2487664: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2487669: mov    rdi,rbx
    0x248766c: pop    rbx
    0x248766d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2487660";
}
// XP2 pending 0x2487680
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::GetTypeId() const {
    /* XP2 assembly
    0x2487680: mov    eax,DWORD PTR [rdi+0x8]
    0x2487683: ret
    */
    throw "TODO: reconstruct 0x2487680";
}
// XP2 pending 0x2487690
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::GetTypeName() const {
    /* XP2 assembly
    0x2487690: lea    rax,[rip+0xa10447]        # 2e97ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ae>
    0x2487697: ret
    */
    throw "TODO: reconstruct 0x2487690";
}
// XP2 pending 0x24876a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24876a0: ret
    */
    throw "TODO: reconstruct 0x24876a0";
}
// XP2 pending 0x24876b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24876b0: mov    al,0x1
    0x24876b2: ret
    */
    throw "TODO: reconstruct 0x24876b0";
}
// XP2 pending 0x24876c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24876c0: push   r15
    0x24876c2: push   r14
    0x24876c4: push   rbx
    0x24876c5: sub    rsp,0x20
    0x24876c9: mov    r14,rdx
    0x24876cc: mov    rbx,rdi
    0x24876cf: lea    r15,[rsp+0x8]
    0x24876d4: mov    rdi,r15
    0x24876d7: call   1e5f890 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEscapeBoost>::Allocator()@plt>
    0x24876dc: lea    rdi,[rsp+0x10]
    0x24876e1: mov    rsi,r15
    0x24876e4: call   1e14a90 <std::__1::shared_ptr<GameEffects::Effects::AdjustEscapeBoost> std::__1::shared_ptr<GameEffects::Effects::AdjustEscapeBoost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEscapeBoost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEscapeBoost> const&)@plt>
    0x24876e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24876ee: test   rdi,rdi
    0x24876f1: je     2487716
    0x24876f3: mov    rsi,r14
    0x24876f6: call   1e0c3d0 <GameEffects::Effects::AdjustEscapeBoost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24876fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2487700: mov    QWORD PTR [rbx],rax
    0x2487703: mov    rax,QWORD PTR [rsp+0x18]
    0x2487708: mov    QWORD PTR [rbx+0x8],rax
    0x248770c: xorps  xmm0,xmm0
    0x248770f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2487714: jmp    248771c
    0x2487716: xorps  xmm0,xmm0
    0x2487719: movups XMMWORD PTR [rbx],xmm0
    0x248771c: lea    rdi,[rsp+0x10]
    0x2487721: call   1fa0cc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustEscapeBoost>::~shared_ptr()@plt>
    0x2487726: lea    rdi,[rsp+0x8]
    0x248772b: call   1e523e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEscapeBoost>::~Allocator()@plt>
    0x2487730: mov    rax,rbx
    0x2487733: add    rsp,0x20
    0x2487737: pop    rbx
    0x2487738: pop    r14
    0x248773a: pop    r15
    0x248773c: ret
    0x248773d: mov    rbx,rax
    0x2487740: lea    rdi,[rsp+0x10]
    0x2487745: call   1fa0cc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustEscapeBoost>::~shared_ptr()@plt>
    0x248774a: jmp    248774f
    0x248774c: mov    rbx,rax
    0x248774f: lea    rdi,[rsp+0x8]
    0x2487754: call   1e523e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustEscapeBoost>::~Allocator()@plt>
    0x2487759: mov    rdi,rbx
    0x248775c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24876c0";
}
// XP2 pending 0x2487770
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustEscapeBoost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2487770: xor    eax,eax
    0x2487772: cmp    QWORD PTR [rsi],0x0
    0x2487776: sete   al
    0x2487779: lea    eax,[rax+rax*4]
    0x248777c: ret
    */
    throw "TODO: reconstruct 0x2487770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>
// XP2 pending 0x25f1650
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::EffectFactory() {
    /* XP2 assembly
    0x25f1650: push   r14
    0x25f1652: push   rbx
    0x25f1653: push   rax
    0x25f1654: mov    rbx,rdi
    0x25f1657: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f165c: mov    rax,QWORD PTR [rip+0x151ad8d]        # 3b0c3f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>+0x6ceb8>
    0x25f1663: add    rax,0x10
    0x25f1667: mov    QWORD PTR [rbx],rax
    0x25f166a: lea    rdi,[rip+0x8b0fee]        # 2ea265f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf2f>
    0x25f1671: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f1676: mov    DWORD PTR [rbx+0x8],eax
    0x25f1679: add    rsp,0x8
    0x25f167d: pop    rbx
    0x25f167e: pop    r14
    0x25f1680: ret
    0x25f1681: mov    r14,rax
    0x25f1684: mov    rdi,rbx
    0x25f1687: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f168c: mov    rdi,r14
    0x25f168f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f1650";
}
// XP2 pending 0x25f1770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25f1770: push   rbx
    0x25f1771: mov    rbx,rdi
    0x25f1774: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f1779: mov    rdi,rbx
    0x25f177c: pop    rbx
    0x25f177d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f1770";
}
// XP2 pending 0x25f1790
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25f1790: mov    eax,DWORD PTR [rdi+0x8]
    0x25f1793: ret
    */
    throw "TODO: reconstruct 0x25f1790";
}
// XP2 pending 0x25f17a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25f17a0: lea    rax,[rip+0x8b0eb8]        # 2ea265f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf2f>
    0x25f17a7: ret
    */
    throw "TODO: reconstruct 0x25f17a0";
}
// XP2 pending 0x25f17b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f17b0: ret
    */
    throw "TODO: reconstruct 0x25f17b0";
}
// XP2 pending 0x25f17c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f17c0: mov    al,0x1
    0x25f17c2: ret
    */
    throw "TODO: reconstruct 0x25f17c0";
}
// XP2 pending 0x25f17d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f17d0: push   r15
    0x25f17d2: push   r14
    0x25f17d4: push   rbx
    0x25f17d5: sub    rsp,0x20
    0x25f17d9: mov    r14,rdx
    0x25f17dc: mov    rbx,rdi
    0x25f17df: lea    r15,[rsp+0x8]
    0x25f17e4: mov    rdi,r15
    0x25f17e7: call   1f3e9b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::Allocator()@plt>
    0x25f17ec: lea    rdi,[rsp+0x10]
    0x25f17f1: mov    rsi,r15
    0x25f17f4: call   1fa8650 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier> const&)@plt>
    0x25f17f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f17fe: test   rdi,rdi
    0x25f1801: je     25f1826
    0x25f1803: mov    rsi,r14
    0x25f1806: call   1f144b0 <GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f180b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f1810: mov    QWORD PTR [rbx],rax
    0x25f1813: mov    rax,QWORD PTR [rsp+0x18]
    0x25f1818: mov    QWORD PTR [rbx+0x8],rax
    0x25f181c: xorps  xmm0,xmm0
    0x25f181f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f1824: jmp    25f182c
    0x25f1826: xorps  xmm0,xmm0
    0x25f1829: movups XMMWORD PTR [rbx],xmm0
    0x25f182c: lea    rdi,[rsp+0x10]
    0x25f1831: call   1e7c2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::~shared_ptr()@plt>
    0x25f1836: lea    rdi,[rsp+0x8]
    0x25f183b: call   1ec9860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::~Allocator()@plt>
    0x25f1840: mov    rax,rbx
    0x25f1843: add    rsp,0x20
    0x25f1847: pop    rbx
    0x25f1848: pop    r14
    0x25f184a: pop    r15
    0x25f184c: ret
    0x25f184d: mov    rbx,rax
    0x25f1850: lea    rdi,[rsp+0x10]
    0x25f1855: call   1e7c2a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::~shared_ptr()@plt>
    0x25f185a: jmp    25f185f
    0x25f185c: mov    rbx,rax
    0x25f185f: lea    rdi,[rsp+0x8]
    0x25f1864: call   1ec9860 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::~Allocator()@plt>
    0x25f1869: mov    rdi,rbx
    0x25f186c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f17d0";
}
// XP2 pending 0x25f1880
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f1880: xor    eax,eax
    0x25f1882: cmp    QWORD PTR [rsi],0x0
    0x25f1886: sete   al
    0x25f1889: lea    eax,[rax+rax*4]
    0x25f188c: ret
    */
    throw "TODO: reconstruct 0x25f1880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>
// XP2 pending 0x2487aa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::EffectFactory() {
    /* XP2 assembly
    0x2487aa0: push   r14
    0x2487aa2: push   rbx
    0x2487aa3: push   rax
    0x2487aa4: mov    rbx,rdi
    0x2487aa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2487aac: mov    rax,QWORD PTR [rip+0x168d405]        # 3b14eb8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>+0x9d3d0>
    0x2487ab3: add    rax,0x10
    0x2487ab7: mov    QWORD PTR [rbx],rax
    0x2487aba: lea    rdi,[rip+0xa1003d]        # 2e97afe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ce>
    0x2487ac1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2487ac6: mov    DWORD PTR [rbx+0x8],eax
    0x2487ac9: add    rsp,0x8
    0x2487acd: pop    rbx
    0x2487ace: pop    r14
    0x2487ad0: ret
    0x2487ad1: mov    r14,rax
    0x2487ad4: mov    rdi,rbx
    0x2487ad7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2487adc: mov    rdi,r14
    0x2487adf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2487aa0";
}
// XP2 pending 0x2487bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::~EffectFactory() {
    /* XP2 assembly
    0x2487bc0: push   rbx
    0x2487bc1: mov    rbx,rdi
    0x2487bc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2487bc9: mov    rdi,rbx
    0x2487bcc: pop    rbx
    0x2487bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2487bc0";
}
// XP2 pending 0x2487be0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::GetTypeId() const {
    /* XP2 assembly
    0x2487be0: mov    eax,DWORD PTR [rdi+0x8]
    0x2487be3: ret
    */
    throw "TODO: reconstruct 0x2487be0";
}
// XP2 pending 0x2487bf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::GetTypeName() const {
    /* XP2 assembly
    0x2487bf0: lea    rax,[rip+0xa0ff07]        # 2e97afe <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23ce>
    0x2487bf7: ret
    */
    throw "TODO: reconstruct 0x2487bf0";
}
// XP2 pending 0x2487c00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2487c00: ret
    */
    throw "TODO: reconstruct 0x2487c00";
}
// XP2 pending 0x2487c10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2487c10: mov    al,0x1
    0x2487c12: ret
    */
    throw "TODO: reconstruct 0x2487c10";
}
// XP2 pending 0x2487c20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2487c20: push   r15
    0x2487c22: push   r14
    0x2487c24: push   rbx
    0x2487c25: sub    rsp,0x20
    0x2487c29: mov    r14,rdx
    0x2487c2c: mov    rbx,rdi
    0x2487c2f: lea    r15,[rsp+0x8]
    0x2487c34: mov    rdi,r15
    0x2487c37: call   1f66870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraGreatWorkSlots>::Allocator()@plt>
    0x2487c3c: lea    rdi,[rsp+0x10]
    0x2487c41: mov    rsi,r15
    0x2487c44: call   1f40b60 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraGreatWorkSlots> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraGreatWorkSlots>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraGreatWorkSlots>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraGreatWorkSlots> const&)@plt>
    0x2487c49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2487c4e: test   rdi,rdi
    0x2487c51: je     2487c76
    0x2487c53: mov    rsi,r14
    0x2487c56: call   1f89ac0 <GameEffects::Effects::AdjustExtraGreatWorkSlots::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2487c5b: mov    rax,QWORD PTR [rsp+0x10]
    0x2487c60: mov    QWORD PTR [rbx],rax
    0x2487c63: mov    rax,QWORD PTR [rsp+0x18]
    0x2487c68: mov    QWORD PTR [rbx+0x8],rax
    0x2487c6c: xorps  xmm0,xmm0
    0x2487c6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2487c74: jmp    2487c7c
    0x2487c76: xorps  xmm0,xmm0
    0x2487c79: movups XMMWORD PTR [rbx],xmm0
    0x2487c7c: lea    rdi,[rsp+0x10]
    0x2487c81: call   1f9ec90 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraGreatWorkSlots>::~shared_ptr()@plt>
    0x2487c86: lea    rdi,[rsp+0x8]
    0x2487c8b: call   1fac5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraGreatWorkSlots>::~Allocator()@plt>
    0x2487c90: mov    rax,rbx
    0x2487c93: add    rsp,0x20
    0x2487c97: pop    rbx
    0x2487c98: pop    r14
    0x2487c9a: pop    r15
    0x2487c9c: ret
    0x2487c9d: mov    rbx,rax
    0x2487ca0: lea    rdi,[rsp+0x10]
    0x2487ca5: call   1f9ec90 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraGreatWorkSlots>::~shared_ptr()@plt>
    0x2487caa: jmp    2487caf
    0x2487cac: mov    rbx,rax
    0x2487caf: lea    rdi,[rsp+0x8]
    0x2487cb4: call   1fac5d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraGreatWorkSlots>::~Allocator()@plt>
    0x2487cb9: mov    rdi,rbx
    0x2487cbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2487c20";
}
// XP2 pending 0x2487cd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraGreatWorkSlots>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2487cd0: xor    eax,eax
    0x2487cd2: cmp    QWORD PTR [rsi],0x0
    0x2487cd6: sete   al
    0x2487cd9: lea    eax,[rax+rax*4]
    0x2487cdc: ret
    */
    throw "TODO: reconstruct 0x2487cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>
// XP2 pending 0x25f1bb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::EffectFactory() {
    /* XP2 assembly
    0x25f1bb0: push   r14
    0x25f1bb2: push   rbx
    0x25f1bb3: push   rax
    0x25f1bb4: mov    rbx,rdi
    0x25f1bb7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25f1bbc: mov    rax,QWORD PTR [rip+0x1521df5]        # 3b139b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>+0x743c0>
    0x25f1bc3: add    rax,0x10
    0x25f1bc7: mov    QWORD PTR [rbx],rax
    0x25f1bca: lea    rdi,[rip+0x8b0ab7]        # 2ea2688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf58>
    0x25f1bd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25f1bd6: mov    DWORD PTR [rbx+0x8],eax
    0x25f1bd9: add    rsp,0x8
    0x25f1bdd: pop    rbx
    0x25f1bde: pop    r14
    0x25f1be0: ret
    0x25f1be1: mov    r14,rax
    0x25f1be4: mov    rdi,rbx
    0x25f1be7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f1bec: mov    rdi,r14
    0x25f1bef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f1bb0";
}
// XP2 pending 0x25f1cd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::~EffectFactory() {
    /* XP2 assembly
    0x25f1cd0: push   rbx
    0x25f1cd1: mov    rbx,rdi
    0x25f1cd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25f1cd9: mov    rdi,rbx
    0x25f1cdc: pop    rbx
    0x25f1cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25f1cd0";
}
// XP2 pending 0x25f1cf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::GetTypeId() const {
    /* XP2 assembly
    0x25f1cf0: mov    eax,DWORD PTR [rdi+0x8]
    0x25f1cf3: ret
    */
    throw "TODO: reconstruct 0x25f1cf0";
}
// XP2 pending 0x25f1d00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::GetTypeName() const {
    /* XP2 assembly
    0x25f1d00: lea    rax,[rip+0x8b0981]        # 2ea2688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf58>
    0x25f1d07: ret
    */
    throw "TODO: reconstruct 0x25f1d00";
}
// XP2 pending 0x25f1d10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25f1d10: ret
    */
    throw "TODO: reconstruct 0x25f1d10";
}
// XP2 pending 0x25f1d20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25f1d20: mov    al,0x1
    0x25f1d22: ret
    */
    throw "TODO: reconstruct 0x25f1d20";
}
// XP2 pending 0x25f1d30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25f1d30: push   r15
    0x25f1d32: push   r14
    0x25f1d34: push   rbx
    0x25f1d35: sub    rsp,0x20
    0x25f1d39: mov    r14,rdx
    0x25f1d3c: mov    rbx,rdi
    0x25f1d3f: lea    r15,[rsp+0x8]
    0x25f1d44: mov    rdi,r15
    0x25f1d47: call   1e78de0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraHealGovernor>::Allocator()@plt>
    0x25f1d4c: lea    rdi,[rsp+0x10]
    0x25f1d51: mov    rsi,r15
    0x25f1d54: call   1f14140 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraHealGovernor> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraHealGovernor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraHealGovernor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraHealGovernor> const&)@plt>
    0x25f1d59: mov    rdi,QWORD PTR [rsp+0x10]
    0x25f1d5e: test   rdi,rdi
    0x25f1d61: je     25f1d86
    0x25f1d63: mov    rsi,r14
    0x25f1d66: call   1eb3890 <GameEffects::Effects::AdjustExtraHealGovernor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25f1d6b: mov    rax,QWORD PTR [rsp+0x10]
    0x25f1d70: mov    QWORD PTR [rbx],rax
    0x25f1d73: mov    rax,QWORD PTR [rsp+0x18]
    0x25f1d78: mov    QWORD PTR [rbx+0x8],rax
    0x25f1d7c: xorps  xmm0,xmm0
    0x25f1d7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25f1d84: jmp    25f1d8c
    0x25f1d86: xorps  xmm0,xmm0
    0x25f1d89: movups XMMWORD PTR [rbx],xmm0
    0x25f1d8c: lea    rdi,[rsp+0x10]
    0x25f1d91: call   1f9d920 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraHealGovernor>::~shared_ptr()@plt>
    0x25f1d96: lea    rdi,[rsp+0x8]
    0x25f1d9b: call   1faf1e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraHealGovernor>::~Allocator()@plt>
    0x25f1da0: mov    rax,rbx
    0x25f1da3: add    rsp,0x20
    0x25f1da7: pop    rbx
    0x25f1da8: pop    r14
    0x25f1daa: pop    r15
    0x25f1dac: ret
    0x25f1dad: mov    rbx,rax
    0x25f1db0: lea    rdi,[rsp+0x10]
    0x25f1db5: call   1f9d920 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraHealGovernor>::~shared_ptr()@plt>
    0x25f1dba: jmp    25f1dbf
    0x25f1dbc: mov    rbx,rax
    0x25f1dbf: lea    rdi,[rsp+0x8]
    0x25f1dc4: call   1faf1e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraHealGovernor>::~Allocator()@plt>
    0x25f1dc9: mov    rdi,rbx
    0x25f1dcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25f1d30";
}
// XP2 pending 0x25f1de0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraHealGovernor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25f1de0: xor    eax,eax
    0x25f1de2: cmp    QWORD PTR [rsi],0x0
    0x25f1de6: sete   al
    0x25f1de9: lea    eax,[rax+rax*4]
    0x25f1dec: ret
    */
    throw "TODO: reconstruct 0x25f1de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>
// XP2 pending 0x2582ae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::EffectFactory() {
    /* XP2 assembly
    0x2582ae0: push   r14
    0x2582ae2: push   rbx
    0x2582ae3: push   rax
    0x2582ae4: mov    rbx,rdi
    0x2582ae7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2582aec: mov    rax,QWORD PTR [rip+0x1585efd]        # 3b089f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>+0x751c8>
    0x2582af3: add    rax,0x10
    0x2582af7: mov    QWORD PTR [rbx],rax
    0x2582afa: lea    rdi,[rip+0x91b68a]        # 2e9e18b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a5b>
    0x2582b01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2582b06: mov    DWORD PTR [rbx+0x8],eax
    0x2582b09: add    rsp,0x8
    0x2582b0d: pop    rbx
    0x2582b0e: pop    r14
    0x2582b10: ret
    0x2582b11: mov    r14,rax
    0x2582b14: mov    rdi,rbx
    0x2582b17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2582b1c: mov    rdi,r14
    0x2582b1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582ae0";
}
// XP2 pending 0x2582c00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::~EffectFactory() {
    /* XP2 assembly
    0x2582c00: push   rbx
    0x2582c01: mov    rbx,rdi
    0x2582c04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2582c09: mov    rdi,rbx
    0x2582c0c: pop    rbx
    0x2582c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2582c00";
}
// XP2 pending 0x2582c20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::GetTypeId() const {
    /* XP2 assembly
    0x2582c20: mov    eax,DWORD PTR [rdi+0x8]
    0x2582c23: ret
    */
    throw "TODO: reconstruct 0x2582c20";
}
// XP2 pending 0x2582c30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::GetTypeName() const {
    /* XP2 assembly
    0x2582c30: lea    rax,[rip+0x91b554]        # 2e9e18b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a5b>
    0x2582c37: ret
    */
    throw "TODO: reconstruct 0x2582c30";
}
// XP2 pending 0x2582c40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2582c40: ret
    */
    throw "TODO: reconstruct 0x2582c40";
}
// XP2 pending 0x2582c50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2582c50: mov    al,0x1
    0x2582c52: ret
    */
    throw "TODO: reconstruct 0x2582c50";
}
// XP2 pending 0x2582c60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2582c60: push   r15
    0x2582c62: push   r14
    0x2582c64: push   rbx
    0x2582c65: sub    rsp,0x20
    0x2582c69: mov    r14,rdx
    0x2582c6c: mov    rbx,rdi
    0x2582c6f: lea    r15,[rsp+0x8]
    0x2582c74: mov    rdi,r15
    0x2582c77: call   1e71150 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::Allocator()@plt>
    0x2582c7c: lea    rdi,[rsp+0x10]
    0x2582c81: mov    rsi,r15
    0x2582c84: call   1e82810 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent> const&)@plt>
    0x2582c89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2582c8e: test   rdi,rdi
    0x2582c91: je     2582cb6
    0x2582c93: mov    rsi,r14
    0x2582c96: call   1ea4370 <GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2582c9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2582ca0: mov    QWORD PTR [rbx],rax
    0x2582ca3: mov    rax,QWORD PTR [rsp+0x18]
    0x2582ca8: mov    QWORD PTR [rbx+0x8],rax
    0x2582cac: xorps  xmm0,xmm0
    0x2582caf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2582cb4: jmp    2582cbc
    0x2582cb6: xorps  xmm0,xmm0
    0x2582cb9: movups XMMWORD PTR [rbx],xmm0
    0x2582cbc: lea    rdi,[rsp+0x10]
    0x2582cc1: call   1f50c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::~shared_ptr()@plt>
    0x2582cc6: lea    rdi,[rsp+0x8]
    0x2582ccb: call   1ef5be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::~Allocator()@plt>
    0x2582cd0: mov    rax,rbx
    0x2582cd3: add    rsp,0x20
    0x2582cd7: pop    rbx
    0x2582cd8: pop    r14
    0x2582cda: pop    r15
    0x2582cdc: ret
    0x2582cdd: mov    rbx,rax
    0x2582ce0: lea    rdi,[rsp+0x10]
    0x2582ce5: call   1f50c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::~shared_ptr()@plt>
    0x2582cea: jmp    2582cef
    0x2582cec: mov    rbx,rax
    0x2582cef: lea    rdi,[rsp+0x8]
    0x2582cf4: call   1ef5be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::~Allocator()@plt>
    0x2582cf9: mov    rdi,rbx
    0x2582cfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2582c60";
}
// XP2 pending 0x2582d10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2582d10: xor    eax,eax
    0x2582d12: cmp    QWORD PTR [rsi],0x0
    0x2582d16: sete   al
    0x2582d19: lea    eax,[rax+rax*4]
    0x2582d1c: ret
    */
    throw "TODO: reconstruct 0x2582d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>
// XP2 pending 0x2488000
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::EffectFactory() {
    /* XP2 assembly
    0x2488000: push   r14
    0x2488002: push   rbx
    0x2488003: push   rax
    0x2488004: mov    rbx,rdi
    0x2488007: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248800c: mov    rax,QWORD PTR [rip+0x1682d1d]        # 3b0ad30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>+0x93188>
    0x2488013: add    rax,0x10
    0x2488017: mov    QWORD PTR [rbx],rax
    0x248801a: lea    rdi,[rip+0x98a600]        # 2e12621 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb71>
    0x2488021: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2488026: mov    DWORD PTR [rbx+0x8],eax
    0x2488029: add    rsp,0x8
    0x248802d: pop    rbx
    0x248802e: pop    r14
    0x2488030: ret
    0x2488031: mov    r14,rax
    0x2488034: mov    rdi,rbx
    0x2488037: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248803c: mov    rdi,r14
    0x248803f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2488000";
}
// XP2 pending 0x2488120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::~EffectFactory() {
    /* XP2 assembly
    0x2488120: push   rbx
    0x2488121: mov    rbx,rdi
    0x2488124: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2488129: mov    rdi,rbx
    0x248812c: pop    rbx
    0x248812d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2488120";
}
// XP2 pending 0x2488140
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::GetTypeId() const {
    /* XP2 assembly
    0x2488140: mov    eax,DWORD PTR [rdi+0x8]
    0x2488143: ret
    */
    throw "TODO: reconstruct 0x2488140";
}
// XP2 pending 0x2488150
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::GetTypeName() const {
    /* XP2 assembly
    0x2488150: lea    rax,[rip+0x98a4ca]        # 2e12621 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb71>
    0x2488157: ret
    */
    throw "TODO: reconstruct 0x2488150";
}
// XP2 pending 0x2488160
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2488160: ret
    */
    throw "TODO: reconstruct 0x2488160";
}
// XP2 pending 0x2488170
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2488170: mov    al,0x1
    0x2488172: ret
    */
    throw "TODO: reconstruct 0x2488170";
}
// XP2 pending 0x2488180
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2488180: push   r15
    0x2488182: push   r14
    0x2488184: push   rbx
    0x2488185: sub    rsp,0x20
    0x2488189: mov    r14,rdx
    0x248818c: mov    rbx,rdi
    0x248818f: lea    r15,[rsp+0x8]
    0x2488194: mov    rdi,r15
    0x2488197: call   1f2c800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopy>::Allocator()@plt>
    0x248819c: lea    rdi,[rsp+0x10]
    0x24881a1: mov    rsi,r15
    0x24881a4: call   1ed42b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopy> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopy>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopy>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopy> const&)@plt>
    0x24881a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24881ae: test   rdi,rdi
    0x24881b1: je     24881d6
    0x24881b3: mov    rsi,r14
    0x24881b6: call   1e8ae80 <GameEffects::Effects::AdjustExtraUnitCopy::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24881bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24881c0: mov    QWORD PTR [rbx],rax
    0x24881c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24881c8: mov    QWORD PTR [rbx+0x8],rax
    0x24881cc: xorps  xmm0,xmm0
    0x24881cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24881d4: jmp    24881dc
    0x24881d6: xorps  xmm0,xmm0
    0x24881d9: movups XMMWORD PTR [rbx],xmm0
    0x24881dc: lea    rdi,[rsp+0x10]
    0x24881e1: call   1f1e930 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopy>::~shared_ptr()@plt>
    0x24881e6: lea    rdi,[rsp+0x8]
    0x24881eb: call   1f08d40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopy>::~Allocator()@plt>
    0x24881f0: mov    rax,rbx
    0x24881f3: add    rsp,0x20
    0x24881f7: pop    rbx
    0x24881f8: pop    r14
    0x24881fa: pop    r15
    0x24881fc: ret
    0x24881fd: mov    rbx,rax
    0x2488200: lea    rdi,[rsp+0x10]
    0x2488205: call   1f1e930 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopy>::~shared_ptr()@plt>
    0x248820a: jmp    248820f
    0x248820c: mov    rbx,rax
    0x248820f: lea    rdi,[rsp+0x8]
    0x2488214: call   1f08d40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopy>::~Allocator()@plt>
    0x2488219: mov    rdi,rbx
    0x248821c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2488180";
}
// XP2 pending 0x2488230
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2488230: xor    eax,eax
    0x2488232: cmp    QWORD PTR [rsi],0x0
    0x2488236: sete   al
    0x2488239: lea    eax,[rax+rax*4]
    0x248823c: ret
    */
    throw "TODO: reconstruct 0x2488230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>
// XP2 pending 0x2488560
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::EffectFactory() {
    /* XP2 assembly
    0x2488560: push   r14
    0x2488562: push   rbx
    0x2488563: push   rax
    0x2488564: mov    rbx,rdi
    0x2488567: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x248856c: mov    rax,QWORD PTR [rip+0x168ea5d]        # 3b16fd0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>+0x9f368>
    0x2488573: add    rax,0x10
    0x2488577: mov    QWORD PTR [rbx],rax
    0x248857a: lea    rdi,[rip+0xa0f5a2]        # 2e97b23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23f3>
    0x2488581: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2488586: mov    DWORD PTR [rbx+0x8],eax
    0x2488589: add    rsp,0x8
    0x248858d: pop    rbx
    0x248858e: pop    r14
    0x2488590: ret
    0x2488591: mov    r14,rax
    0x2488594: mov    rdi,rbx
    0x2488597: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x248859c: mov    rdi,r14
    0x248859f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2488560";
}
// XP2 pending 0x2488680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::~EffectFactory() {
    /* XP2 assembly
    0x2488680: push   rbx
    0x2488681: mov    rbx,rdi
    0x2488684: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2488689: mov    rdi,rbx
    0x248868c: pop    rbx
    0x248868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2488680";
}
// XP2 pending 0x24886a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::GetTypeId() const {
    /* XP2 assembly
    0x24886a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24886a3: ret
    */
    throw "TODO: reconstruct 0x24886a0";
}
// XP2 pending 0x24886b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::GetTypeName() const {
    /* XP2 assembly
    0x24886b0: lea    rax,[rip+0xa0f46c]        # 2e97b23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23f3>
    0x24886b7: ret
    */
    throw "TODO: reconstruct 0x24886b0";
}
// XP2 pending 0x24886c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24886c0: ret
    */
    throw "TODO: reconstruct 0x24886c0";
}
// XP2 pending 0x24886d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24886d0: mov    al,0x1
    0x24886d2: ret
    */
    throw "TODO: reconstruct 0x24886d0";
}
// XP2 pending 0x24886e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24886e0: push   r15
    0x24886e2: push   r14
    0x24886e4: push   rbx
    0x24886e5: sub    rsp,0x20
    0x24886e9: mov    r14,rdx
    0x24886ec: mov    rbx,rdi
    0x24886ef: lea    r15,[rsp+0x8]
    0x24886f4: mov    rdi,r15
    0x24886f7: call   1e2bc20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopyTag>::Allocator()@plt>
    0x24886fc: lea    rdi,[rsp+0x10]
    0x2488701: mov    rsi,r15
    0x2488704: call   1ee55b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopyTag> std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopyTag>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopyTag>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopyTag> const&)@plt>
    0x2488709: mov    rdi,QWORD PTR [rsp+0x10]
    0x248870e: test   rdi,rdi
    0x2488711: je     2488736
    0x2488713: mov    rsi,r14
    0x2488716: call   1e1fc30 <GameEffects::Effects::AdjustExtraUnitCopyTag::Initialize(GameEffects::EffectParameters const&)@plt>
    0x248871b: mov    rax,QWORD PTR [rsp+0x10]
    0x2488720: mov    QWORD PTR [rbx],rax
    0x2488723: mov    rax,QWORD PTR [rsp+0x18]
    0x2488728: mov    QWORD PTR [rbx+0x8],rax
    0x248872c: xorps  xmm0,xmm0
    0x248872f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2488734: jmp    248873c
    0x2488736: xorps  xmm0,xmm0
    0x2488739: movups XMMWORD PTR [rbx],xmm0
    0x248873c: lea    rdi,[rsp+0x10]
    0x2488741: call   1e2d310 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopyTag>::~shared_ptr()@plt>
    0x2488746: lea    rdi,[rsp+0x8]
    0x248874b: call   1eaec60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopyTag>::~Allocator()@plt>
    0x2488750: mov    rax,rbx
    0x2488753: add    rsp,0x20
    0x2488757: pop    rbx
    0x2488758: pop    r14
    0x248875a: pop    r15
    0x248875c: ret
    0x248875d: mov    rbx,rax
    0x2488760: lea    rdi,[rsp+0x10]
    0x2488765: call   1e2d310 <std::__1::shared_ptr<GameEffects::Effects::AdjustExtraUnitCopyTag>::~shared_ptr()@plt>
    0x248876a: jmp    248876f
    0x248876c: mov    rbx,rax
    0x248876f: lea    rdi,[rsp+0x8]
    0x2488774: call   1eaec60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustExtraUnitCopyTag>::~Allocator()@plt>
    0x2488779: mov    rdi,rbx
    0x248877c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24886e0";
}
// XP2 pending 0x2488790
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2488790: xor    eax,eax
    0x2488792: cmp    QWORD PTR [rsi],0x0
    0x2488796: sete   al
    0x2488799: lea    eax,[rax+rax*4]
    0x248879c: ret
    */
    throw "TODO: reconstruct 0x2488790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>
// XP2 pending 0x2488af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::EffectFactory() {
    /* XP2 assembly
    0x2488af0: push   r14
    0x2488af2: push   rbx
    0x2488af3: push   rax
    0x2488af4: mov    rbx,rdi
    0x2488af7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2488afc: mov    rax,QWORD PTR [rip+0x16969d5]        # 3b1f4d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>+0xa77b0>
    0x2488b03: add    rax,0x10
    0x2488b07: mov    QWORD PTR [rbx],rax
    0x2488b0a: lea    rdi,[rip+0xa0f034]        # 2e97b45 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2415>
    0x2488b11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2488b16: mov    DWORD PTR [rbx+0x8],eax
    0x2488b19: add    rsp,0x8
    0x2488b1d: pop    rbx
    0x2488b1e: pop    r14
    0x2488b20: ret
    0x2488b21: mov    r14,rax
    0x2488b24: mov    rdi,rbx
    0x2488b27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2488b2c: mov    rdi,r14
    0x2488b2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2488af0";
}
// XP2 pending 0x2488c10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::~EffectFactory() {
    /* XP2 assembly
    0x2488c10: push   rbx
    0x2488c11: mov    rbx,rdi
    0x2488c14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2488c19: mov    rdi,rbx
    0x2488c1c: pop    rbx
    0x2488c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2488c10";
}
// XP2 pending 0x2488c30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::GetTypeId() const {
    /* XP2 assembly
    0x2488c30: mov    eax,DWORD PTR [rdi+0x8]
    0x2488c33: ret
    */
    throw "TODO: reconstruct 0x2488c30";
}
// XP2 pending 0x2488c40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::GetTypeName() const {
    /* XP2 assembly
    0x2488c40: lea    rax,[rip+0xa0eefe]        # 2e97b45 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2415>
    0x2488c47: ret
    */
    throw "TODO: reconstruct 0x2488c40";
}
// XP2 pending 0x2488c50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2488c50: ret
    */
    throw "TODO: reconstruct 0x2488c50";
}
// XP2 pending 0x2488c60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2488c60: mov    al,0x1
    0x2488c62: ret
    */
    throw "TODO: reconstruct 0x2488c60";
}
// XP2 pending 0x2488c70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2488c70: push   r15
    0x2488c72: push   r14
    0x2488c74: push   rbx
    0x2488c75: sub    rsp,0x20
    0x2488c79: mov    r14,rdx
    0x2488c7c: mov    rbx,rdi
    0x2488c7f: lea    r15,[rsp+0x8]
    0x2488c84: mov    rdi,r15
    0x2488c87: call   1e34cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::Allocator()@plt>
    0x2488c8c: lea    rdi,[rsp+0x10]
    0x2488c91: mov    rsi,r15
    0x2488c94: call   1ea6830 <std::__1::shared_ptr<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> std::__1::shared_ptr<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFaithPeacefulReligionFounders> const&)@plt>
    0x2488c99: mov    rdi,QWORD PTR [rsp+0x10]
    0x2488c9e: test   rdi,rdi
    0x2488ca1: je     2488cc6
    0x2488ca3: mov    rsi,r14
    0x2488ca6: call   1efc5f0 <GameEffects::Effects::AdjustFaithPeacefulReligionFounders::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2488cab: mov    rax,QWORD PTR [rsp+0x10]
    0x2488cb0: mov    QWORD PTR [rbx],rax
    0x2488cb3: mov    rax,QWORD PTR [rsp+0x18]
    0x2488cb8: mov    QWORD PTR [rbx+0x8],rax
    0x2488cbc: xorps  xmm0,xmm0
    0x2488cbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2488cc4: jmp    2488ccc
    0x2488cc6: xorps  xmm0,xmm0
    0x2488cc9: movups XMMWORD PTR [rbx],xmm0
    0x2488ccc: lea    rdi,[rsp+0x10]
    0x2488cd1: call   1e97c50 <std::__1::shared_ptr<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::~shared_ptr()@plt>
    0x2488cd6: lea    rdi,[rsp+0x8]
    0x2488cdb: call   1e85840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::~Allocator()@plt>
    0x2488ce0: mov    rax,rbx
    0x2488ce3: add    rsp,0x20
    0x2488ce7: pop    rbx
    0x2488ce8: pop    r14
    0x2488cea: pop    r15
    0x2488cec: ret
    0x2488ced: mov    rbx,rax
    0x2488cf0: lea    rdi,[rsp+0x10]
    0x2488cf5: call   1e97c50 <std::__1::shared_ptr<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::~shared_ptr()@plt>
    0x2488cfa: jmp    2488cff
    0x2488cfc: mov    rbx,rax
    0x2488cff: lea    rdi,[rsp+0x8]
    0x2488d04: call   1e85840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::~Allocator()@plt>
    0x2488d09: mov    rdi,rbx
    0x2488d0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2488c70";
}
// XP2 pending 0x2488d20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2488d20: xor    eax,eax
    0x2488d22: cmp    QWORD PTR [rsi],0x0
    0x2488d26: sete   al
    0x2488d29: lea    eax,[rax+rax*4]
    0x2488d2c: ret
    */
    throw "TODO: reconstruct 0x2488d20";
}
#endif // XP2 scaffold
