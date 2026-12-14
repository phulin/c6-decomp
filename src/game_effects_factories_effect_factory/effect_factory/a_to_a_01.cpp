
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>
// XP2 pending 0x25e0f10
GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::EffectFactory() {
    /* XP2 assembly
    0x25e0f10: push   r14
    0x25e0f12: push   rbx
    0x25e0f13: push   rax
    0x25e0f14: mov    rbx,rdi
    0x25e0f17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e0f1c: mov    rax,QWORD PTR [rip+0x15376dd]        # 3b18600 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>+0x7b588>
    0x25e0f23: add    rax,0x10
    0x25e0f27: mov    QWORD PTR [rbx],rax
    0x25e0f2a: lea    rdi,[rip+0x8c0fcb]        # 2ea1efc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7cc>
    0x25e0f31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e0f36: mov    DWORD PTR [rbx+0x8],eax
    0x25e0f39: add    rsp,0x8
    0x25e0f3d: pop    rbx
    0x25e0f3e: pop    r14
    0x25e0f40: ret
    0x25e0f41: mov    r14,rax
    0x25e0f44: mov    rdi,rbx
    0x25e0f47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e0f4c: mov    rdi,r14
    0x25e0f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e0f10";
}
// XP2 pending 0x25e1030
GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::~EffectFactory() {
    /* XP2 assembly
    0x25e1030: push   rbx
    0x25e1031: mov    rbx,rdi
    0x25e1034: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e1039: mov    rdi,rbx
    0x25e103c: pop    rbx
    0x25e103d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e1030";
}
// XP2 pending 0x25e1050
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::GetTypeId() const {
    /* XP2 assembly
    0x25e1050: mov    eax,DWORD PTR [rdi+0x8]
    0x25e1053: ret
    */
    throw "TODO: reconstruct 0x25e1050";
}
// XP2 pending 0x25e1060
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::GetTypeName() const {
    /* XP2 assembly
    0x25e1060: lea    rax,[rip+0x8c0e95]        # 2ea1efc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7cc>
    0x25e1067: ret
    */
    throw "TODO: reconstruct 0x25e1060";
}
// XP2 pending 0x25e1070
void GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e1070: ret
    */
    throw "TODO: reconstruct 0x25e1070";
}
// XP2 pending 0x25e1080
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e1080: mov    al,0x1
    0x25e1082: ret
    */
    throw "TODO: reconstruct 0x25e1080";
}
// XP2 pending 0x25e1090
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e1090: push   r15
    0x25e1092: push   r14
    0x25e1094: push   rbx
    0x25e1095: sub    rsp,0x20
    0x25e1099: mov    r14,rdx
    0x25e109c: mov    rbx,rdi
    0x25e109f: lea    r15,[rsp+0x8]
    0x25e10a4: mov    rdi,r15
    0x25e10a7: call   1e09160 <GameEffects::Memory::Allocator<GameEffects::Effects::ActivateVolcanoes>::Allocator()@plt>
    0x25e10ac: lea    rdi,[rsp+0x10]
    0x25e10b1: mov    rsi,r15
    0x25e10b4: call   1e7cc80 <std::__1::shared_ptr<GameEffects::Effects::ActivateVolcanoes> std::__1::shared_ptr<GameEffects::Effects::ActivateVolcanoes>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::ActivateVolcanoes>>(GameEffects::Memory::Allocator<GameEffects::Effects::ActivateVolcanoes> const&)@plt>
    0x25e10b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e10be: test   rdi,rdi
    0x25e10c1: je     25e10e6
    0x25e10c3: mov    rsi,r14
    0x25e10c6: call   1e14b50 <GameEffects::Effects::ActivateVolcanoes::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e10cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e10d0: mov    QWORD PTR [rbx],rax
    0x25e10d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e10d8: mov    QWORD PTR [rbx+0x8],rax
    0x25e10dc: xorps  xmm0,xmm0
    0x25e10df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e10e4: jmp    25e10ec
    0x25e10e6: xorps  xmm0,xmm0
    0x25e10e9: movups XMMWORD PTR [rbx],xmm0
    0x25e10ec: lea    rdi,[rsp+0x10]
    0x25e10f1: call   1f97af0 <std::__1::shared_ptr<GameEffects::Effects::ActivateVolcanoes>::~shared_ptr()@plt>
    0x25e10f6: lea    rdi,[rsp+0x8]
    0x25e10fb: call   1e18750 <GameEffects::Memory::Allocator<GameEffects::Effects::ActivateVolcanoes>::~Allocator()@plt>
    0x25e1100: mov    rax,rbx
    0x25e1103: add    rsp,0x20
    0x25e1107: pop    rbx
    0x25e1108: pop    r14
    0x25e110a: pop    r15
    0x25e110c: ret
    0x25e110d: mov    rbx,rax
    0x25e1110: lea    rdi,[rsp+0x10]
    0x25e1115: call   1f97af0 <std::__1::shared_ptr<GameEffects::Effects::ActivateVolcanoes>::~shared_ptr()@plt>
    0x25e111a: jmp    25e111f
    0x25e111c: mov    rbx,rax
    0x25e111f: lea    rdi,[rsp+0x8]
    0x25e1124: call   1e18750 <GameEffects::Memory::Allocator<GameEffects::Effects::ActivateVolcanoes>::~Allocator()@plt>
    0x25e1129: mov    rdi,rbx
    0x25e112c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e1090";
}
// XP2 pending 0x25e1140
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::ActivateVolcanoes>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e1140: xor    eax,eax
    0x25e1142: cmp    QWORD PTR [rsi],0x0
    0x25e1146: sete   al
    0x25e1149: lea    eax,[rax+rax*4]
    0x25e114c: ret
    */
    throw "TODO: reconstruct 0x25e1140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>
// XP2 pending 0x24685e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::EffectFactory() {
    /* XP2 assembly
    0x24685e0: push   r14
    0x24685e2: push   rbx
    0x24685e3: push   rax
    0x24685e4: mov    rbx,rdi
    0x24685e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24685ec: mov    rax,QWORD PTR [rip+0x16a2bfd]        # 3b0b1f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>+0x97c08>
    0x24685f3: add    rax,0x10
    0x24685f7: mov    QWORD PTR [rbx],rax
    0x24685fa: lea    rdi,[rip+0xa2ea16]        # 2e97017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18e7>
    0x2468601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2468606: mov    DWORD PTR [rbx+0x8],eax
    0x2468609: add    rsp,0x8
    0x246860d: pop    rbx
    0x246860e: pop    r14
    0x2468610: ret
    0x2468611: mov    r14,rax
    0x2468614: mov    rdi,rbx
    0x2468617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246861c: mov    rdi,r14
    0x246861f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24685e0";
}
// XP2 pending 0x2468700
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::~EffectFactory() {
    /* XP2 assembly
    0x2468700: push   rbx
    0x2468701: mov    rbx,rdi
    0x2468704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2468709: mov    rdi,rbx
    0x246870c: pop    rbx
    0x246870d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2468700";
}
// XP2 pending 0x2468720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::GetTypeId() const {
    /* XP2 assembly
    0x2468720: mov    eax,DWORD PTR [rdi+0x8]
    0x2468723: ret
    */
    throw "TODO: reconstruct 0x2468720";
}
// XP2 pending 0x2468730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::GetTypeName() const {
    /* XP2 assembly
    0x2468730: lea    rax,[rip+0xa2e8e0]        # 2e97017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18e7>
    0x2468737: ret
    */
    throw "TODO: reconstruct 0x2468730";
}
// XP2 pending 0x2468740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2468740: mov    rdi,rsi
    0x2468743: jmp    1f41040 <GameEffects::Effects::AddBelief::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2468740";
}
// XP2 pending 0x2468750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2468750: mov    al,0x1
    0x2468752: ret
    */
    throw "TODO: reconstruct 0x2468750";
}
// XP2 pending 0x2468760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2468760: push   r15
    0x2468762: push   r14
    0x2468764: push   rbx
    0x2468765: sub    rsp,0x20
    0x2468769: mov    r14,rdx
    0x246876c: mov    rbx,rdi
    0x246876f: lea    r15,[rsp+0x8]
    0x2468774: mov    rdi,r15
    0x2468777: call   1f0c8f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddBelief>::Allocator()@plt>
    0x246877c: lea    rdi,[rsp+0x10]
    0x2468781: mov    rsi,r15
    0x2468784: call   1ec82e0 <std::__1::shared_ptr<GameEffects::Effects::AddBelief> std::__1::shared_ptr<GameEffects::Effects::AddBelief>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddBelief>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddBelief> const&)@plt>
    0x2468789: mov    rdi,QWORD PTR [rsp+0x10]
    0x246878e: test   rdi,rdi
    0x2468791: je     24687b6
    0x2468793: mov    rsi,r14
    0x2468796: call   1e97770 <GameEffects::Effects::AddBelief::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246879b: mov    rax,QWORD PTR [rsp+0x10]
    0x24687a0: mov    QWORD PTR [rbx],rax
    0x24687a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24687a8: mov    QWORD PTR [rbx+0x8],rax
    0x24687ac: xorps  xmm0,xmm0
    0x24687af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24687b4: jmp    24687bc
    0x24687b6: xorps  xmm0,xmm0
    0x24687b9: movups XMMWORD PTR [rbx],xmm0
    0x24687bc: lea    rdi,[rsp+0x10]
    0x24687c1: call   1e490e0 <std::__1::shared_ptr<GameEffects::Effects::AddBelief>::~shared_ptr()@plt>
    0x24687c6: lea    rdi,[rsp+0x8]
    0x24687cb: call   1e76760 <GameEffects::Memory::Allocator<GameEffects::Effects::AddBelief>::~Allocator()@plt>
    0x24687d0: mov    rax,rbx
    0x24687d3: add    rsp,0x20
    0x24687d7: pop    rbx
    0x24687d8: pop    r14
    0x24687da: pop    r15
    0x24687dc: ret
    0x24687dd: mov    rbx,rax
    0x24687e0: lea    rdi,[rsp+0x10]
    0x24687e5: call   1e490e0 <std::__1::shared_ptr<GameEffects::Effects::AddBelief>::~shared_ptr()@plt>
    0x24687ea: jmp    24687ef
    0x24687ec: mov    rbx,rax
    0x24687ef: lea    rdi,[rsp+0x8]
    0x24687f4: call   1e76760 <GameEffects::Memory::Allocator<GameEffects::Effects::AddBelief>::~Allocator()@plt>
    0x24687f9: mov    rdi,rbx
    0x24687fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2468760";
}
// XP2 pending 0x2468810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddBelief>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2468810: xor    eax,eax
    0x2468812: cmp    QWORD PTR [rsi],0x0
    0x2468816: sete   al
    0x2468819: lea    eax,[rax+rax*4]
    0x246881c: ret
    */
    throw "TODO: reconstruct 0x2468810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>
// XP2 pending 0x2468b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::EffectFactory() {
    /* XP2 assembly
    0x2468b60: push   r14
    0x2468b62: push   rbx
    0x2468b63: push   rax
    0x2468b64: mov    rbx,rdi
    0x2468b67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2468b6c: mov    rax,QWORD PTR [rip+0x16b5e1d]        # 3b1e990 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>+0xab2e8>
    0x2468b73: add    rax,0x10
    0x2468b77: mov    QWORD PTR [rbx],rax
    0x2468b7a: lea    rdi,[rip+0xa2e4ea]        # 2e9706b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x193b>
    0x2468b81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2468b86: mov    DWORD PTR [rbx+0x8],eax
    0x2468b89: add    rsp,0x8
    0x2468b8d: pop    rbx
    0x2468b8e: pop    r14
    0x2468b90: ret
    0x2468b91: mov    r14,rax
    0x2468b94: mov    rdi,rbx
    0x2468b97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2468b9c: mov    rdi,r14
    0x2468b9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2468b60";
}
// XP2 pending 0x2468c80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::~EffectFactory() {
    /* XP2 assembly
    0x2468c80: push   rbx
    0x2468c81: mov    rbx,rdi
    0x2468c84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2468c89: mov    rdi,rbx
    0x2468c8c: pop    rbx
    0x2468c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2468c80";
}
// XP2 pending 0x2468ca0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::GetTypeId() const {
    /* XP2 assembly
    0x2468ca0: mov    eax,DWORD PTR [rdi+0x8]
    0x2468ca3: ret
    */
    throw "TODO: reconstruct 0x2468ca0";
}
// XP2 pending 0x2468cb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::GetTypeName() const {
    /* XP2 assembly
    0x2468cb0: lea    rax,[rip+0xa2e3b4]        # 2e9706b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x193b>
    0x2468cb7: ret
    */
    throw "TODO: reconstruct 0x2468cb0";
}
// XP2 pending 0x2468cc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2468cc0: ret
    */
    throw "TODO: reconstruct 0x2468cc0";
}
// XP2 pending 0x2468cd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2468cd0: mov    al,0x1
    0x2468cd2: ret
    */
    throw "TODO: reconstruct 0x2468cd0";
}
// XP2 pending 0x2468ce0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2468ce0: push   r15
    0x2468ce2: push   r14
    0x2468ce4: push   rbx
    0x2468ce5: sub    rsp,0x20
    0x2468ce9: mov    r14,rdx
    0x2468cec: mov    rbx,rdi
    0x2468cef: lea    r15,[rsp+0x8]
    0x2468cf4: mov    rdi,r15
    0x2468cf7: call   1f76aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddCultureBombTrigger>::Allocator()@plt>
    0x2468cfc: lea    rdi,[rsp+0x10]
    0x2468d01: mov    rsi,r15
    0x2468d04: call   1ef6740 <std::__1::shared_ptr<GameEffects::Effects::AddCultureBombTrigger> std::__1::shared_ptr<GameEffects::Effects::AddCultureBombTrigger>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddCultureBombTrigger>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddCultureBombTrigger> const&)@plt>
    0x2468d09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2468d0e: test   rdi,rdi
    0x2468d11: je     2468d36
    0x2468d13: mov    rsi,r14
    0x2468d16: call   1f69b00 <GameEffects::Effects::AddCultureBombTrigger::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2468d1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2468d20: mov    QWORD PTR [rbx],rax
    0x2468d23: mov    rax,QWORD PTR [rsp+0x18]
    0x2468d28: mov    QWORD PTR [rbx+0x8],rax
    0x2468d2c: xorps  xmm0,xmm0
    0x2468d2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2468d34: jmp    2468d3c
    0x2468d36: xorps  xmm0,xmm0
    0x2468d39: movups XMMWORD PTR [rbx],xmm0
    0x2468d3c: lea    rdi,[rsp+0x10]
    0x2468d41: call   1f242d0 <std::__1::shared_ptr<GameEffects::Effects::AddCultureBombTrigger>::~shared_ptr()@plt>
    0x2468d46: lea    rdi,[rsp+0x8]
    0x2468d4b: call   1f4c000 <GameEffects::Memory::Allocator<GameEffects::Effects::AddCultureBombTrigger>::~Allocator()@plt>
    0x2468d50: mov    rax,rbx
    0x2468d53: add    rsp,0x20
    0x2468d57: pop    rbx
    0x2468d58: pop    r14
    0x2468d5a: pop    r15
    0x2468d5c: ret
    0x2468d5d: mov    rbx,rax
    0x2468d60: lea    rdi,[rsp+0x10]
    0x2468d65: call   1f242d0 <std::__1::shared_ptr<GameEffects::Effects::AddCultureBombTrigger>::~shared_ptr()@plt>
    0x2468d6a: jmp    2468d6f
    0x2468d6c: mov    rbx,rax
    0x2468d6f: lea    rdi,[rsp+0x8]
    0x2468d74: call   1f4c000 <GameEffects::Memory::Allocator<GameEffects::Effects::AddCultureBombTrigger>::~Allocator()@plt>
    0x2468d79: mov    rdi,rbx
    0x2468d7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2468ce0";
}
// XP2 pending 0x2468d90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddCultureBombTrigger>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2468d90: xor    eax,eax
    0x2468d92: cmp    QWORD PTR [rsi],0x0
    0x2468d96: sete   al
    0x2468d99: lea    eax,[rax+rax*4]
    0x2468d9c: ret
    */
    throw "TODO: reconstruct 0x2468d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>
// XP2 pending 0x2571770
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::EffectFactory() {
    /* XP2 assembly
    0x2571770: push   r14
    0x2571772: push   rbx
    0x2571773: push   rax
    0x2571774: mov    rbx,rdi
    0x2571777: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257177c: mov    rax,QWORD PTR [rip+0x15a84a5]        # 3b19c28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>+0x88a40>
    0x2571783: add    rax,0x10
    0x2571787: mov    QWORD PTR [rbx],rax
    0x257178a: lea    rdi,[rip+0x92c32e]        # 2e9dabf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x838f>
    0x2571791: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2571796: mov    DWORD PTR [rbx+0x8],eax
    0x2571799: add    rsp,0x8
    0x257179d: pop    rbx
    0x257179e: pop    r14
    0x25717a0: ret
    0x25717a1: mov    r14,rax
    0x25717a4: mov    rdi,rbx
    0x25717a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25717ac: mov    rdi,r14
    0x25717af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2571770";
}
// XP2 pending 0x2571890
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::~EffectFactory() {
    /* XP2 assembly
    0x2571890: push   rbx
    0x2571891: mov    rbx,rdi
    0x2571894: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2571899: mov    rdi,rbx
    0x257189c: pop    rbx
    0x257189d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2571890";
}
// XP2 pending 0x25718b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::GetTypeId() const {
    /* XP2 assembly
    0x25718b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25718b3: ret
    */
    throw "TODO: reconstruct 0x25718b0";
}
// XP2 pending 0x25718c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::GetTypeName() const {
    /* XP2 assembly
    0x25718c0: lea    rax,[rip+0x92c1f8]        # 2e9dabf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x838f>
    0x25718c7: ret
    */
    throw "TODO: reconstruct 0x25718c0";
}
// XP2 pending 0x25718d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25718d0: ret
    */
    throw "TODO: reconstruct 0x25718d0";
}
// XP2 pending 0x25718e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25718e0: mov    al,0x1
    0x25718e2: ret
    */
    throw "TODO: reconstruct 0x25718e0";
}
// XP2 pending 0x25718f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25718f0: push   r15
    0x25718f2: push   r14
    0x25718f4: push   rbx
    0x25718f5: sub    rsp,0x20
    0x25718f9: mov    r14,rdx
    0x25718fc: mov    rbx,rdi
    0x25718ff: lea    r15,[rsp+0x8]
    0x2571904: mov    rdi,r15
    0x2571907: call   1f25840 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploActionOverride>::Allocator()@plt>
    0x257190c: lea    rdi,[rsp+0x10]
    0x2571911: mov    rsi,r15
    0x2571914: call   1e321c0 <std::__1::shared_ptr<GameEffects::Effects::AddDiploActionOverride> std::__1::shared_ptr<GameEffects::Effects::AddDiploActionOverride>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploActionOverride>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploActionOverride> const&)@plt>
    0x2571919: mov    rdi,QWORD PTR [rsp+0x10]
    0x257191e: test   rdi,rdi
    0x2571921: je     2571946
    0x2571923: mov    rsi,r14
    0x2571926: call   1eacae0 <GameEffects::Effects::AddDiploActionOverride::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257192b: mov    rax,QWORD PTR [rsp+0x10]
    0x2571930: mov    QWORD PTR [rbx],rax
    0x2571933: mov    rax,QWORD PTR [rsp+0x18]
    0x2571938: mov    QWORD PTR [rbx+0x8],rax
    0x257193c: xorps  xmm0,xmm0
    0x257193f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2571944: jmp    257194c
    0x2571946: xorps  xmm0,xmm0
    0x2571949: movups XMMWORD PTR [rbx],xmm0
    0x257194c: lea    rdi,[rsp+0x10]
    0x2571951: call   1e5e540 <std::__1::shared_ptr<GameEffects::Effects::AddDiploActionOverride>::~shared_ptr()@plt>
    0x2571956: lea    rdi,[rsp+0x8]
    0x257195b: call   1f77b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploActionOverride>::~Allocator()@plt>
    0x2571960: mov    rax,rbx
    0x2571963: add    rsp,0x20
    0x2571967: pop    rbx
    0x2571968: pop    r14
    0x257196a: pop    r15
    0x257196c: ret
    0x257196d: mov    rbx,rax
    0x2571970: lea    rdi,[rsp+0x10]
    0x2571975: call   1e5e540 <std::__1::shared_ptr<GameEffects::Effects::AddDiploActionOverride>::~shared_ptr()@plt>
    0x257197a: jmp    257197f
    0x257197c: mov    rbx,rax
    0x257197f: lea    rdi,[rsp+0x8]
    0x2571984: call   1f77b70 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploActionOverride>::~Allocator()@plt>
    0x2571989: mov    rdi,rbx
    0x257198c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25718f0";
}
// XP2 pending 0x25719a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploActionOverride>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25719a0: xor    eax,eax
    0x25719a2: cmp    QWORD PTR [rsi],0x0
    0x25719a6: sete   al
    0x25719a9: lea    eax,[rax+rax*4]
    0x25719ac: ret
    */
    throw "TODO: reconstruct 0x25719a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>
// XP2 pending 0x2571cd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::EffectFactory() {
    /* XP2 assembly
    0x2571cd0: push   r14
    0x2571cd2: push   rbx
    0x2571cd3: push   rax
    0x2571cd4: mov    rbx,rdi
    0x2571cd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2571cdc: mov    rax,QWORD PTR [rip+0x159f7d5]        # 3b114b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>+0x80210>
    0x2571ce3: add    rax,0x10
    0x2571ce7: mov    QWORD PTR [rbx],rax
    0x2571cea: lea    rdi,[rip+0x92be05]        # 2e9daf6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x83c6>
    0x2571cf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2571cf6: mov    DWORD PTR [rbx+0x8],eax
    0x2571cf9: add    rsp,0x8
    0x2571cfd: pop    rbx
    0x2571cfe: pop    r14
    0x2571d00: ret
    0x2571d01: mov    r14,rax
    0x2571d04: mov    rdi,rbx
    0x2571d07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2571d0c: mov    rdi,r14
    0x2571d0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2571cd0";
}
// XP2 pending 0x2571df0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2571df0: push   rbx
    0x2571df1: mov    rbx,rdi
    0x2571df4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2571df9: mov    rdi,rbx
    0x2571dfc: pop    rbx
    0x2571dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2571df0";
}
// XP2 pending 0x2571e10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2571e10: mov    eax,DWORD PTR [rdi+0x8]
    0x2571e13: ret
    */
    throw "TODO: reconstruct 0x2571e10";
}
// XP2 pending 0x2571e20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2571e20: lea    rax,[rip+0x92bccf]        # 2e9daf6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x83c6>
    0x2571e27: ret
    */
    throw "TODO: reconstruct 0x2571e20";
}
// XP2 pending 0x2571e30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2571e30: ret
    */
    throw "TODO: reconstruct 0x2571e30";
}
// XP2 pending 0x2571e40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2571e40: mov    al,0x1
    0x2571e42: ret
    */
    throw "TODO: reconstruct 0x2571e40";
}
// XP2 pending 0x2571e50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2571e50: push   r15
    0x2571e52: push   r14
    0x2571e54: push   rbx
    0x2571e55: sub    rsp,0x20
    0x2571e59: mov    r14,rdx
    0x2571e5c: mov    rbx,rdi
    0x2571e5f: lea    r15,[rsp+0x8]
    0x2571e64: mov    rdi,r15
    0x2571e67: call   1ea06e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploCombatModifier>::Allocator()@plt>
    0x2571e6c: lea    rdi,[rsp+0x10]
    0x2571e71: mov    rsi,r15
    0x2571e74: call   1ef6420 <std::__1::shared_ptr<GameEffects::Effects::AddDiploCombatModifier> std::__1::shared_ptr<GameEffects::Effects::AddDiploCombatModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploCombatModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploCombatModifier> const&)@plt>
    0x2571e79: mov    rdi,QWORD PTR [rsp+0x10]
    0x2571e7e: test   rdi,rdi
    0x2571e81: je     2571ea6
    0x2571e83: mov    rsi,r14
    0x2571e86: call   1ea48c0 <GameEffects::Effects::AddDiploCombatModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2571e8b: mov    rax,QWORD PTR [rsp+0x10]
    0x2571e90: mov    QWORD PTR [rbx],rax
    0x2571e93: mov    rax,QWORD PTR [rsp+0x18]
    0x2571e98: mov    QWORD PTR [rbx+0x8],rax
    0x2571e9c: xorps  xmm0,xmm0
    0x2571e9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2571ea4: jmp    2571eac
    0x2571ea6: xorps  xmm0,xmm0
    0x2571ea9: movups XMMWORD PTR [rbx],xmm0
    0x2571eac: lea    rdi,[rsp+0x10]
    0x2571eb1: call   1ecc680 <std::__1::shared_ptr<GameEffects::Effects::AddDiploCombatModifier>::~shared_ptr()@plt>
    0x2571eb6: lea    rdi,[rsp+0x8]
    0x2571ebb: call   1f33900 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploCombatModifier>::~Allocator()@plt>
    0x2571ec0: mov    rax,rbx
    0x2571ec3: add    rsp,0x20
    0x2571ec7: pop    rbx
    0x2571ec8: pop    r14
    0x2571eca: pop    r15
    0x2571ecc: ret
    0x2571ecd: mov    rbx,rax
    0x2571ed0: lea    rdi,[rsp+0x10]
    0x2571ed5: call   1ecc680 <std::__1::shared_ptr<GameEffects::Effects::AddDiploCombatModifier>::~shared_ptr()@plt>
    0x2571eda: jmp    2571edf
    0x2571edc: mov    rbx,rax
    0x2571edf: lea    rdi,[rsp+0x8]
    0x2571ee4: call   1f33900 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploCombatModifier>::~Allocator()@plt>
    0x2571ee9: mov    rdi,rbx
    0x2571eec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2571e50";
}
// XP2 pending 0x2571f00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2571f00: xor    eax,eax
    0x2571f02: cmp    QWORD PTR [rsi],0x0
    0x2571f06: sete   al
    0x2571f09: lea    eax,[rax+rax*4]
    0x2571f0c: ret
    */
    throw "TODO: reconstruct 0x2571f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>
// XP2 pending 0x2572230
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::EffectFactory() {
    /* XP2 assembly
    0x2572230: push   r14
    0x2572232: push   rbx
    0x2572233: push   rax
    0x2572234: mov    rbx,rdi
    0x2572237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257223c: mov    rax,QWORD PTR [rip+0x159b5c5]        # 3b0d808 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>+0x7c4a0>
    0x2572243: add    rax,0x10
    0x2572247: mov    QWORD PTR [rbx],rax
    0x257224a: lea    rdi,[rip+0x92b99d]        # 2e9dbee <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84be>
    0x2572251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2572256: mov    DWORD PTR [rbx+0x8],eax
    0x2572259: add    rsp,0x8
    0x257225d: pop    rbx
    0x257225e: pop    r14
    0x2572260: ret
    0x2572261: mov    r14,rax
    0x2572264: mov    rdi,rbx
    0x2572267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257226c: mov    rdi,r14
    0x257226f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2572230";
}
// XP2 pending 0x2572350
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2572350: push   rbx
    0x2572351: mov    rbx,rdi
    0x2572354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2572359: mov    rdi,rbx
    0x257235c: pop    rbx
    0x257235d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2572350";
}
// XP2 pending 0x2572370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2572370: mov    eax,DWORD PTR [rdi+0x8]
    0x2572373: ret
    */
    throw "TODO: reconstruct 0x2572370";
}
// XP2 pending 0x2572380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2572380: lea    rax,[rip+0x92b867]        # 2e9dbee <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84be>
    0x2572387: ret
    */
    throw "TODO: reconstruct 0x2572380";
}
// XP2 pending 0x2572390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2572390: ret
    */
    throw "TODO: reconstruct 0x2572390";
}
// XP2 pending 0x25723a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25723a0: mov    al,0x1
    0x25723a2: ret
    */
    throw "TODO: reconstruct 0x25723a0";
}
// XP2 pending 0x25723b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25723b0: push   r15
    0x25723b2: push   r14
    0x25723b4: push   rbx
    0x25723b5: sub    rsp,0x20
    0x25723b9: mov    r14,rdx
    0x25723bc: mov    rbx,rdi
    0x25723bf: lea    r15,[rsp+0x8]
    0x25723c4: mov    rdi,r15
    0x25723c7: call   1e44220 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploMovementModifier>::Allocator()@plt>
    0x25723cc: lea    rdi,[rsp+0x10]
    0x25723d1: mov    rsi,r15
    0x25723d4: call   1f995e0 <std::__1::shared_ptr<GameEffects::Effects::AddDiploMovementModifier> std::__1::shared_ptr<GameEffects::Effects::AddDiploMovementModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploMovementModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploMovementModifier> const&)@plt>
    0x25723d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25723de: test   rdi,rdi
    0x25723e1: je     2572406
    0x25723e3: mov    rsi,r14
    0x25723e6: call   1ee3f80 <GameEffects::Effects::AddDiploMovementModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25723eb: mov    rax,QWORD PTR [rsp+0x10]
    0x25723f0: mov    QWORD PTR [rbx],rax
    0x25723f3: mov    rax,QWORD PTR [rsp+0x18]
    0x25723f8: mov    QWORD PTR [rbx+0x8],rax
    0x25723fc: xorps  xmm0,xmm0
    0x25723ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2572404: jmp    257240c
    0x2572406: xorps  xmm0,xmm0
    0x2572409: movups XMMWORD PTR [rbx],xmm0
    0x257240c: lea    rdi,[rsp+0x10]
    0x2572411: call   1faa6b0 <std::__1::shared_ptr<GameEffects::Effects::AddDiploMovementModifier>::~shared_ptr()@plt>
    0x2572416: lea    rdi,[rsp+0x8]
    0x257241b: call   1e2fee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploMovementModifier>::~Allocator()@plt>
    0x2572420: mov    rax,rbx
    0x2572423: add    rsp,0x20
    0x2572427: pop    rbx
    0x2572428: pop    r14
    0x257242a: pop    r15
    0x257242c: ret
    0x257242d: mov    rbx,rax
    0x2572430: lea    rdi,[rsp+0x10]
    0x2572435: call   1faa6b0 <std::__1::shared_ptr<GameEffects::Effects::AddDiploMovementModifier>::~shared_ptr()@plt>
    0x257243a: jmp    257243f
    0x257243c: mov    rbx,rax
    0x257243f: lea    rdi,[rsp+0x8]
    0x2572444: call   1e2fee0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploMovementModifier>::~Allocator()@plt>
    0x2572449: mov    rdi,rbx
    0x257244c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25723b0";
}
// XP2 pending 0x2572460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2572460: xor    eax,eax
    0x2572462: cmp    QWORD PTR [rsi],0x0
    0x2572466: sete   al
    0x2572469: lea    eax,[rax+rax*4]
    0x257246c: ret
    */
    throw "TODO: reconstruct 0x2572460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>
// XP2 pending 0x24690c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::EffectFactory() {
    /* XP2 assembly
    0x24690c0: push   r14
    0x24690c2: push   rbx
    0x24690c3: push   rax
    0x24690c4: mov    rbx,rdi
    0x24690c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24690cc: mov    rax,QWORD PTR [rip+0x16b1c0d]        # 3b1ace0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>+0xa7578>
    0x24690d3: add    rax,0x10
    0x24690d7: mov    QWORD PTR [rbx],rax
    0x24690da: lea    rdi,[rip+0xa2dfc0]        # 2e970a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1971>
    0x24690e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24690e6: mov    DWORD PTR [rbx+0x8],eax
    0x24690e9: add    rsp,0x8
    0x24690ed: pop    rbx
    0x24690ee: pop    r14
    0x24690f0: ret
    0x24690f1: mov    r14,rax
    0x24690f4: mov    rdi,rbx
    0x24690f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24690fc: mov    rdi,r14
    0x24690ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24690c0";
}
// XP2 pending 0x24691e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::~EffectFactory() {
    /* XP2 assembly
    0x24691e0: push   rbx
    0x24691e1: mov    rbx,rdi
    0x24691e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24691e9: mov    rdi,rbx
    0x24691ec: pop    rbx
    0x24691ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24691e0";
}
// XP2 pending 0x2469200
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::GetTypeId() const {
    /* XP2 assembly
    0x2469200: mov    eax,DWORD PTR [rdi+0x8]
    0x2469203: ret
    */
    throw "TODO: reconstruct 0x2469200";
}
// XP2 pending 0x2469210
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::GetTypeName() const {
    /* XP2 assembly
    0x2469210: lea    rax,[rip+0xa2de8a]        # 2e970a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1971>
    0x2469217: ret
    */
    throw "TODO: reconstruct 0x2469210";
}
// XP2 pending 0x2469220
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2469220: ret
    */
    throw "TODO: reconstruct 0x2469220";
}
// XP2 pending 0x2469230
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2469230: mov    al,0x1
    0x2469232: ret
    */
    throw "TODO: reconstruct 0x2469230";
}
// XP2 pending 0x2469240
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2469240: push   r15
    0x2469242: push   r14
    0x2469244: push   rbx
    0x2469245: sub    rsp,0x20
    0x2469249: mov    r14,rdx
    0x246924c: mov    rbx,rdi
    0x246924f: lea    r15,[rsp+0x8]
    0x2469254: mov    rdi,r15
    0x2469257: call   1f80430 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploVisibility>::Allocator()@plt>
    0x246925c: lea    rdi,[rsp+0x10]
    0x2469261: mov    rsi,r15
    0x2469264: call   1f856d0 <std::__1::shared_ptr<GameEffects::Effects::AddDiploVisibility> std::__1::shared_ptr<GameEffects::Effects::AddDiploVisibility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploVisibility>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploVisibility> const&)@plt>
    0x2469269: mov    rdi,QWORD PTR [rsp+0x10]
    0x246926e: test   rdi,rdi
    0x2469271: je     2469296
    0x2469273: mov    rsi,r14
    0x2469276: call   1eca090 <GameEffects::Effects::AddDiploVisibility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246927b: mov    rax,QWORD PTR [rsp+0x10]
    0x2469280: mov    QWORD PTR [rbx],rax
    0x2469283: mov    rax,QWORD PTR [rsp+0x18]
    0x2469288: mov    QWORD PTR [rbx+0x8],rax
    0x246928c: xorps  xmm0,xmm0
    0x246928f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2469294: jmp    246929c
    0x2469296: xorps  xmm0,xmm0
    0x2469299: movups XMMWORD PTR [rbx],xmm0
    0x246929c: lea    rdi,[rsp+0x10]
    0x24692a1: call   1e5b730 <std::__1::shared_ptr<GameEffects::Effects::AddDiploVisibility>::~shared_ptr()@plt>
    0x24692a6: lea    rdi,[rsp+0x8]
    0x24692ab: call   1ebcdc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploVisibility>::~Allocator()@plt>
    0x24692b0: mov    rax,rbx
    0x24692b3: add    rsp,0x20
    0x24692b7: pop    rbx
    0x24692b8: pop    r14
    0x24692ba: pop    r15
    0x24692bc: ret
    0x24692bd: mov    rbx,rax
    0x24692c0: lea    rdi,[rsp+0x10]
    0x24692c5: call   1e5b730 <std::__1::shared_ptr<GameEffects::Effects::AddDiploVisibility>::~shared_ptr()@plt>
    0x24692ca: jmp    24692cf
    0x24692cc: mov    rbx,rax
    0x24692cf: lea    rdi,[rsp+0x8]
    0x24692d4: call   1ebcdc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploVisibility>::~Allocator()@plt>
    0x24692d9: mov    rdi,rbx
    0x24692dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2469240";
}
// XP2 pending 0x24692f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploVisibility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24692f0: xor    eax,eax
    0x24692f2: cmp    QWORD PTR [rsi],0x0
    0x24692f6: sete   al
    0x24692f9: lea    eax,[rax+rax*4]
    0x24692fc: ret
    */
    throw "TODO: reconstruct 0x24692f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>
// XP2 pending 0x2572790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x2572790: push   r14
    0x2572792: push   rbx
    0x2572793: push   rax
    0x2572794: mov    rbx,rdi
    0x2572797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257279c: mov    rax,QWORD PTR [rip+0x15a0a7d]        # 3b13220 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>+0x81df8>
    0x25727a3: add    rax,0x10
    0x25727a7: mov    QWORD PTR [rbx],rax
    0x25727aa: lea    rdi,[rip+0x92b465]        # 2e9dc16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84e6>
    0x25727b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25727b6: mov    DWORD PTR [rbx+0x8],eax
    0x25727b9: add    rsp,0x8
    0x25727bd: pop    rbx
    0x25727be: pop    r14
    0x25727c0: ret
    0x25727c1: mov    r14,rax
    0x25727c4: mov    rdi,rbx
    0x25727c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25727cc: mov    rdi,r14
    0x25727cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2572790";
}
// XP2 pending 0x25728b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25728b0: push   rbx
    0x25728b1: mov    rbx,rdi
    0x25728b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25728b9: mov    rdi,rbx
    0x25728bc: pop    rbx
    0x25728bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25728b0";
}
// XP2 pending 0x25728d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25728d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25728d3: ret
    */
    throw "TODO: reconstruct 0x25728d0";
}
// XP2 pending 0x25728e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25728e0: lea    rax,[rip+0x92b32f]        # 2e9dc16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84e6>
    0x25728e7: ret
    */
    throw "TODO: reconstruct 0x25728e0";
}
// XP2 pending 0x25728f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25728f0: ret
    */
    throw "TODO: reconstruct 0x25728f0";
}
// XP2 pending 0x2572900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2572900: mov    al,0x1
    0x2572902: ret
    */
    throw "TODO: reconstruct 0x2572900";
}
// XP2 pending 0x2572910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2572910: push   r15
    0x2572912: push   r14
    0x2572914: push   rbx
    0x2572915: sub    rsp,0x20
    0x2572919: mov    r14,rdx
    0x257291c: mov    rbx,rdi
    0x257291f: lea    r15,[rsp+0x8]
    0x2572924: mov    rdi,r15
    0x2572927: call   1ef6860 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploYieldModifier>::Allocator()@plt>
    0x257292c: lea    rdi,[rsp+0x10]
    0x2572931: mov    rsi,r15
    0x2572934: call   1f48e20 <std::__1::shared_ptr<GameEffects::Effects::AddDiploYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AddDiploYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploYieldModifier> const&)@plt>
    0x2572939: mov    rdi,QWORD PTR [rsp+0x10]
    0x257293e: test   rdi,rdi
    0x2572941: je     2572966
    0x2572943: mov    rsi,r14
    0x2572946: call   1ec3720 <GameEffects::Effects::AddDiploYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257294b: mov    rax,QWORD PTR [rsp+0x10]
    0x2572950: mov    QWORD PTR [rbx],rax
    0x2572953: mov    rax,QWORD PTR [rsp+0x18]
    0x2572958: mov    QWORD PTR [rbx+0x8],rax
    0x257295c: xorps  xmm0,xmm0
    0x257295f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2572964: jmp    257296c
    0x2572966: xorps  xmm0,xmm0
    0x2572969: movups XMMWORD PTR [rbx],xmm0
    0x257296c: lea    rdi,[rsp+0x10]
    0x2572971: call   1e1fc80 <std::__1::shared_ptr<GameEffects::Effects::AddDiploYieldModifier>::~shared_ptr()@plt>
    0x2572976: lea    rdi,[rsp+0x8]
    0x257297b: call   1f7bae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploYieldModifier>::~Allocator()@plt>
    0x2572980: mov    rax,rbx
    0x2572983: add    rsp,0x20
    0x2572987: pop    rbx
    0x2572988: pop    r14
    0x257298a: pop    r15
    0x257298c: ret
    0x257298d: mov    rbx,rax
    0x2572990: lea    rdi,[rsp+0x10]
    0x2572995: call   1e1fc80 <std::__1::shared_ptr<GameEffects::Effects::AddDiploYieldModifier>::~shared_ptr()@plt>
    0x257299a: jmp    257299f
    0x257299c: mov    rbx,rax
    0x257299f: lea    rdi,[rsp+0x8]
    0x25729a4: call   1f7bae0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddDiploYieldModifier>::~Allocator()@plt>
    0x25729a9: mov    rdi,rbx
    0x25729ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2572910";
}
// XP2 pending 0x25729c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25729c0: xor    eax,eax
    0x25729c2: cmp    QWORD PTR [rsi],0x0
    0x25729c6: sete   al
    0x25729c9: lea    eax,[rax+rax*4]
    0x25729cc: ret
    */
    throw "TODO: reconstruct 0x25729c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>
// XP2 pending 0x2469620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::EffectFactory() {
    /* XP2 assembly
    0x2469620: push   r14
    0x2469622: push   rbx
    0x2469623: push   rax
    0x2469624: mov    rbx,rdi
    0x2469627: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246962c: mov    rax,QWORD PTR [rip+0x16b0b85]        # 3b1a1b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>+0xa6990>
    0x2469633: add    rax,0x10
    0x2469637: mov    QWORD PTR [rbx],rax
    0x246963a: lea    rdi,[rip+0xa2da87]        # 2e970c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1998>
    0x2469641: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2469646: mov    DWORD PTR [rbx+0x8],eax
    0x2469649: add    rsp,0x8
    0x246964d: pop    rbx
    0x246964e: pop    r14
    0x2469650: ret
    0x2469651: mov    r14,rax
    0x2469654: mov    rdi,rbx
    0x2469657: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246965c: mov    rdi,r14
    0x246965f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2469620";
}
// XP2 pending 0x2469740
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::~EffectFactory() {
    /* XP2 assembly
    0x2469740: push   rbx
    0x2469741: mov    rbx,rdi
    0x2469744: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2469749: mov    rdi,rbx
    0x246974c: pop    rbx
    0x246974d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2469740";
}
// XP2 pending 0x2469760
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::GetTypeId() const {
    /* XP2 assembly
    0x2469760: mov    eax,DWORD PTR [rdi+0x8]
    0x2469763: ret
    */
    throw "TODO: reconstruct 0x2469760";
}
// XP2 pending 0x2469770
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::GetTypeName() const {
    /* XP2 assembly
    0x2469770: lea    rax,[rip+0xa2d951]        # 2e970c8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1998>
    0x2469777: ret
    */
    throw "TODO: reconstruct 0x2469770";
}
// XP2 pending 0x2469780
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2469780: ret
    */
    throw "TODO: reconstruct 0x2469780";
}
// XP2 pending 0x2469790
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2469790: mov    al,0x1
    0x2469792: ret
    */
    throw "TODO: reconstruct 0x2469790";
}
// XP2 pending 0x24697a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24697a0: push   r15
    0x24697a2: push   r14
    0x24697a4: push   rbx
    0x24697a5: sub    rsp,0x20
    0x24697a9: mov    r14,rdx
    0x24697ac: mov    rbx,rdi
    0x24697af: lea    r15,[rsp+0x8]
    0x24697b4: mov    rdi,r15
    0x24697b7: call   1f53920 <GameEffects::Memory::Allocator<GameEffects::Effects::AddExpendedGreatPersonTiles>::Allocator()@plt>
    0x24697bc: lea    rdi,[rsp+0x10]
    0x24697c1: mov    rsi,r15
    0x24697c4: call   1ef8a70 <std::__1::shared_ptr<GameEffects::Effects::AddExpendedGreatPersonTiles> std::__1::shared_ptr<GameEffects::Effects::AddExpendedGreatPersonTiles>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddExpendedGreatPersonTiles>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddExpendedGreatPersonTiles> const&)@plt>
    0x24697c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24697ce: test   rdi,rdi
    0x24697d1: je     24697f6
    0x24697d3: mov    rsi,r14
    0x24697d6: call   1f5d300 <GameEffects::Effects::AddExpendedGreatPersonTiles::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24697db: mov    rax,QWORD PTR [rsp+0x10]
    0x24697e0: mov    QWORD PTR [rbx],rax
    0x24697e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24697e8: mov    QWORD PTR [rbx+0x8],rax
    0x24697ec: xorps  xmm0,xmm0
    0x24697ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24697f4: jmp    24697fc
    0x24697f6: xorps  xmm0,xmm0
    0x24697f9: movups XMMWORD PTR [rbx],xmm0
    0x24697fc: lea    rdi,[rsp+0x10]
    0x2469801: call   1f640c0 <std::__1::shared_ptr<GameEffects::Effects::AddExpendedGreatPersonTiles>::~shared_ptr()@plt>
    0x2469806: lea    rdi,[rsp+0x8]
    0x246980b: call   1f7ca00 <GameEffects::Memory::Allocator<GameEffects::Effects::AddExpendedGreatPersonTiles>::~Allocator()@plt>
    0x2469810: mov    rax,rbx
    0x2469813: add    rsp,0x20
    0x2469817: pop    rbx
    0x2469818: pop    r14
    0x246981a: pop    r15
    0x246981c: ret
    0x246981d: mov    rbx,rax
    0x2469820: lea    rdi,[rsp+0x10]
    0x2469825: call   1f640c0 <std::__1::shared_ptr<GameEffects::Effects::AddExpendedGreatPersonTiles>::~shared_ptr()@plt>
    0x246982a: jmp    246982f
    0x246982c: mov    rbx,rax
    0x246982f: lea    rdi,[rsp+0x8]
    0x2469834: call   1f7ca00 <GameEffects::Memory::Allocator<GameEffects::Effects::AddExpendedGreatPersonTiles>::~Allocator()@plt>
    0x2469839: mov    rdi,rbx
    0x246983c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24697a0";
}
// XP2 pending 0x2469850
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2469850: xor    eax,eax
    0x2469852: cmp    QWORD PTR [rsi],0x0
    0x2469856: sete   al
    0x2469859: lea    eax,[rax+rax*4]
    0x246985c: ret
    */
    throw "TODO: reconstruct 0x2469850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>
// XP2 pending 0x25e1470
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::EffectFactory() {
    /* XP2 assembly
    0x25e1470: push   r14
    0x25e1472: push   rbx
    0x25e1473: push   rax
    0x25e1474: mov    rbx,rdi
    0x25e1477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e147c: mov    rax,QWORD PTR [rip+0x15259fd]        # 3b06e80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>+0x69d48>
    0x25e1483: add    rax,0x10
    0x25e1487: mov    QWORD PTR [rbx],rax
    0x25e148a: lea    rdi,[rip+0x8314a4]        # 2e12935 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe85>
    0x25e1491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e1496: mov    DWORD PTR [rbx+0x8],eax
    0x25e1499: add    rsp,0x8
    0x25e149d: pop    rbx
    0x25e149e: pop    r14
    0x25e14a0: ret
    0x25e14a1: mov    r14,rax
    0x25e14a4: mov    rdi,rbx
    0x25e14a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e14ac: mov    rdi,r14
    0x25e14af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e1470";
}
// XP2 pending 0x25e1590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25e1590: push   rbx
    0x25e1591: mov    rbx,rdi
    0x25e1594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e1599: mov    rdi,rbx
    0x25e159c: pop    rbx
    0x25e159d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e1590";
}
// XP2 pending 0x25e15b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25e15b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e15b3: ret
    */
    throw "TODO: reconstruct 0x25e15b0";
}
// XP2 pending 0x25e15c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25e15c0: lea    rax,[rip+0x83136e]        # 2e12935 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe85>
    0x25e15c7: ret
    */
    throw "TODO: reconstruct 0x25e15c0";
}
// XP2 pending 0x25e15d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e15d0: ret
    */
    throw "TODO: reconstruct 0x25e15d0";
}
// XP2 pending 0x25e15e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e15e0: mov    al,0x1
    0x25e15e2: ret
    */
    throw "TODO: reconstruct 0x25e15e0";
}
// XP2 pending 0x25e15f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e15f0: push   r15
    0x25e15f2: push   r14
    0x25e15f4: push   rbx
    0x25e15f5: sub    rsp,0x20
    0x25e15f9: mov    r14,rdx
    0x25e15fc: mov    rbx,rdi
    0x25e15ff: lea    r15,[rsp+0x8]
    0x25e1604: mov    rdi,r15
    0x25e1607: call   1e971f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor>::Allocator()@plt>
    0x25e160c: lea    rdi,[rsp+0x10]
    0x25e1611: mov    rsi,r15
    0x25e1614: call   1f054d0 <std::__1::shared_ptr<GameEffects::Effects::AddFavor> std::__1::shared_ptr<GameEffects::Effects::AddFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor> const&)@plt>
    0x25e1619: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e161e: test   rdi,rdi
    0x25e1621: je     25e1646
    0x25e1623: mov    rsi,r14
    0x25e1626: call   1f2d820 <GameEffects::Effects::AddFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e162b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e1630: mov    QWORD PTR [rbx],rax
    0x25e1633: mov    rax,QWORD PTR [rsp+0x18]
    0x25e1638: mov    QWORD PTR [rbx+0x8],rax
    0x25e163c: xorps  xmm0,xmm0
    0x25e163f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e1644: jmp    25e164c
    0x25e1646: xorps  xmm0,xmm0
    0x25e1649: movups XMMWORD PTR [rbx],xmm0
    0x25e164c: lea    rdi,[rsp+0x10]
    0x25e1651: call   1e00210 <std::__1::shared_ptr<GameEffects::Effects::AddFavor>::~shared_ptr()@plt>
    0x25e1656: lea    rdi,[rsp+0x8]
    0x25e165b: call   1eb76a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor>::~Allocator()@plt>
    0x25e1660: mov    rax,rbx
    0x25e1663: add    rsp,0x20
    0x25e1667: pop    rbx
    0x25e1668: pop    r14
    0x25e166a: pop    r15
    0x25e166c: ret
    0x25e166d: mov    rbx,rax
    0x25e1670: lea    rdi,[rsp+0x10]
    0x25e1675: call   1e00210 <std::__1::shared_ptr<GameEffects::Effects::AddFavor>::~shared_ptr()@plt>
    0x25e167a: jmp    25e167f
    0x25e167c: mov    rbx,rax
    0x25e167f: lea    rdi,[rsp+0x8]
    0x25e1684: call   1eb76a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddFavor>::~Allocator()@plt>
    0x25e1689: mov    rdi,rbx
    0x25e168c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e15f0";
}
// XP2 pending 0x25e16a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e16a0: xor    eax,eax
    0x25e16a2: cmp    QWORD PTR [rsi],0x0
    0x25e16a6: sete   al
    0x25e16a9: lea    eax,[rax+rax*4]
    0x25e16ac: ret
    */
    throw "TODO: reconstruct 0x25e16a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>
// XP2 pending 0x25e19d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::EffectFactory() {
    /* XP2 assembly
    0x25e19d0: push   r14
    0x25e19d2: push   rbx
    0x25e19d3: push   rax
    0x25e19d4: mov    rbx,rdi
    0x25e19d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e19dc: mov    rax,QWORD PTR [rip+0x152ffd5]        # 3b119b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>+0x747c0>
    0x25e19e3: add    rax,0x10
    0x25e19e7: mov    QWORD PTR [rbx],rax
    0x25e19ea: lea    rdi,[rip+0x83215b]        # 2e13b4c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x209c>
    0x25e19f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e19f6: mov    DWORD PTR [rbx+0x8],eax
    0x25e19f9: add    rsp,0x8
    0x25e19fd: pop    rbx
    0x25e19fe: pop    r14
    0x25e1a00: ret
    0x25e1a01: mov    r14,rax
    0x25e1a04: mov    rdi,rbx
    0x25e1a07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e1a0c: mov    rdi,r14
    0x25e1a0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e19d0";
}
// XP2 pending 0x25e1af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::~EffectFactory() {
    /* XP2 assembly
    0x25e1af0: push   rbx
    0x25e1af1: mov    rbx,rdi
    0x25e1af4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e1af9: mov    rdi,rbx
    0x25e1afc: pop    rbx
    0x25e1afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e1af0";
}
// XP2 pending 0x25e1b10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::GetTypeId() const {
    /* XP2 assembly
    0x25e1b10: mov    eax,DWORD PTR [rdi+0x8]
    0x25e1b13: ret
    */
    throw "TODO: reconstruct 0x25e1b10";
}
// XP2 pending 0x25e1b20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::GetTypeName() const {
    /* XP2 assembly
    0x25e1b20: lea    rax,[rip+0x832025]        # 2e13b4c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x209c>
    0x25e1b27: ret
    */
    throw "TODO: reconstruct 0x25e1b20";
}
// XP2 pending 0x25e1b30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e1b30: ret
    */
    throw "TODO: reconstruct 0x25e1b30";
}
// XP2 pending 0x25e1b40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e1b40: mov    al,0x1
    0x25e1b42: ret
    */
    throw "TODO: reconstruct 0x25e1b40";
}
// XP2 pending 0x25e1b50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e1b50: push   r14
    0x25e1b52: push   rbx
    0x25e1b53: sub    rsp,0x28
    0x25e1b57: mov    rbx,rdi
    0x25e1b5a: lea    r14,[rsp+0x8]
    0x25e1b5f: mov    rdi,r14
    0x25e1b62: call   1fb78f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddMountainPortal>::Allocator()@plt>
    0x25e1b67: lea    rdi,[rsp+0x10]
    0x25e1b6c: mov    rsi,r14
    0x25e1b6f: call   1f616a0 <std::__1::shared_ptr<GameEffects::Effects::AddMountainPortal> std::__1::shared_ptr<GameEffects::Effects::AddMountainPortal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddMountainPortal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddMountainPortal> const&)@plt>
    0x25e1b74: cmp    QWORD PTR [rsp+0x10],0x0
    0x25e1b7a: je     25e1b97
    0x25e1b7c: mov    rax,QWORD PTR [rsp+0x10]
    0x25e1b81: mov    QWORD PTR [rbx],rax
    0x25e1b84: mov    rax,QWORD PTR [rsp+0x18]
    0x25e1b89: mov    QWORD PTR [rbx+0x8],rax
    0x25e1b8d: xorps  xmm0,xmm0
    0x25e1b90: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e1b95: jmp    25e1b9d
    0x25e1b97: xorps  xmm0,xmm0
    0x25e1b9a: movups XMMWORD PTR [rbx],xmm0
    0x25e1b9d: lea    rdi,[rsp+0x10]
    0x25e1ba2: call   1eb8d90 <std::__1::shared_ptr<GameEffects::Effects::AddMountainPortal>::~shared_ptr()@plt>
    0x25e1ba7: lea    rdi,[rsp+0x8]
    0x25e1bac: call   1ed7b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AddMountainPortal>::~Allocator()@plt>
    0x25e1bb1: mov    rax,rbx
    0x25e1bb4: add    rsp,0x28
    0x25e1bb8: pop    rbx
    0x25e1bb9: pop    r14
    0x25e1bbb: ret
    0x25e1bbc: mov    rbx,rax
    0x25e1bbf: lea    rdi,[rsp+0x8]
    0x25e1bc4: call   1ed7b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AddMountainPortal>::~Allocator()@plt>
    0x25e1bc9: mov    rdi,rbx
    0x25e1bcc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e1b50";
}
// XP2 pending 0x25e1be0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e1be0: xor    eax,eax
    0x25e1be2: cmp    QWORD PTR [rsi],0x0
    0x25e1be6: sete   al
    0x25e1be9: lea    eax,[rax+rax*4]
    0x25e1bec: ret
    */
    throw "TODO: reconstruct 0x25e1be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>
// XP2 pending 0x2469b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::EffectFactory() {
    /* XP2 assembly
    0x2469b80: push   r14
    0x2469b82: push   rbx
    0x2469b83: push   rax
    0x2469b84: mov    rbx,rdi
    0x2469b87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2469b8c: mov    rax,QWORD PTR [rip+0x169ddbd]        # 3b07950 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>+0x94068>
    0x2469b93: add    rax,0x10
    0x2469b97: mov    QWORD PTR [rbx],rax
    0x2469b9a: lea    rdi,[rip+0xa2d54e]        # 2e970ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19bf>
    0x2469ba1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2469ba6: mov    DWORD PTR [rbx+0x8],eax
    0x2469ba9: add    rsp,0x8
    0x2469bad: pop    rbx
    0x2469bae: pop    r14
    0x2469bb0: ret
    0x2469bb1: mov    r14,rax
    0x2469bb4: mov    rdi,rbx
    0x2469bb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2469bbc: mov    rdi,r14
    0x2469bbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2469b80";
}
// XP2 pending 0x2469ca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::~EffectFactory() {
    /* XP2 assembly
    0x2469ca0: push   rbx
    0x2469ca1: mov    rbx,rdi
    0x2469ca4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2469ca9: mov    rdi,rbx
    0x2469cac: pop    rbx
    0x2469cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2469ca0";
}
// XP2 pending 0x2469cc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::GetTypeId() const {
    /* XP2 assembly
    0x2469cc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2469cc3: ret
    */
    throw "TODO: reconstruct 0x2469cc0";
}
// XP2 pending 0x2469cd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::GetTypeName() const {
    /* XP2 assembly
    0x2469cd0: lea    rax,[rip+0xa2d418]        # 2e970ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19bf>
    0x2469cd7: ret
    */
    throw "TODO: reconstruct 0x2469cd0";
}
// XP2 pending 0x2469ce0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2469ce0: ret
    */
    throw "TODO: reconstruct 0x2469ce0";
}
// XP2 pending 0x2469cf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2469cf0: mov    al,0x1
    0x2469cf2: ret
    */
    throw "TODO: reconstruct 0x2469cf0";
}
// XP2 pending 0x2469d00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2469d00: push   r15
    0x2469d02: push   r14
    0x2469d04: push   rbx
    0x2469d05: sub    rsp,0x20
    0x2469d09: mov    r14,rdx
    0x2469d0c: mov    rbx,rdi
    0x2469d0f: lea    r15,[rsp+0x8]
    0x2469d14: mov    rdi,r15
    0x2469d17: call   1f31230 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerBeliefYield>::Allocator()@plt>
    0x2469d1c: lea    rdi,[rsp+0x10]
    0x2469d21: mov    rsi,r15
    0x2469d24: call   1ef1100 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerBeliefYield> std::__1::shared_ptr<GameEffects::Effects::AddPlayerBeliefYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerBeliefYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerBeliefYield> const&)@plt>
    0x2469d29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2469d2e: test   rdi,rdi
    0x2469d31: je     2469d56
    0x2469d33: mov    rsi,r14
    0x2469d36: call   1e9f9b0 <GameEffects::Effects::AddPlayerBeliefYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2469d3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2469d40: mov    QWORD PTR [rbx],rax
    0x2469d43: mov    rax,QWORD PTR [rsp+0x18]
    0x2469d48: mov    QWORD PTR [rbx+0x8],rax
    0x2469d4c: xorps  xmm0,xmm0
    0x2469d4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2469d54: jmp    2469d5c
    0x2469d56: xorps  xmm0,xmm0
    0x2469d59: movups XMMWORD PTR [rbx],xmm0
    0x2469d5c: lea    rdi,[rsp+0x10]
    0x2469d61: call   1e0dd30 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerBeliefYield>::~shared_ptr()@plt>
    0x2469d66: lea    rdi,[rsp+0x8]
    0x2469d6b: call   1e08d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerBeliefYield>::~Allocator()@plt>
    0x2469d70: mov    rax,rbx
    0x2469d73: add    rsp,0x20
    0x2469d77: pop    rbx
    0x2469d78: pop    r14
    0x2469d7a: pop    r15
    0x2469d7c: ret
    0x2469d7d: mov    rbx,rax
    0x2469d80: lea    rdi,[rsp+0x10]
    0x2469d85: call   1e0dd30 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerBeliefYield>::~shared_ptr()@plt>
    0x2469d8a: jmp    2469d8f
    0x2469d8c: mov    rbx,rax
    0x2469d8f: lea    rdi,[rsp+0x8]
    0x2469d94: call   1e08d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerBeliefYield>::~Allocator()@plt>
    0x2469d99: mov    rdi,rbx
    0x2469d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2469d00";
}
// XP2 pending 0x2469db0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerBeliefYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2469db0: xor    eax,eax
    0x2469db2: cmp    QWORD PTR [rsi],0x0
    0x2469db6: sete   al
    0x2469db9: lea    eax,[rax+rax*4]
    0x2469dbc: ret
    */
    throw "TODO: reconstruct 0x2469db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>
// XP2 pending 0x246a0d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::EffectFactory() {
    /* XP2 assembly
    0x246a0d0: push   r14
    0x246a0d2: push   rbx
    0x246a0d3: push   rax
    0x246a0d4: mov    rbx,rdi
    0x246a0d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246a0dc: mov    rax,QWORD PTR [rip+0x16a631d]        # 3b10400 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>+0x9ca58>
    0x246a0e3: add    rax,0x10
    0x246a0e7: mov    QWORD PTR [rbx],rax
    0x246a0ea: lea    rdi,[rip+0xa2d037]        # 2e97128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19f8>
    0x246a0f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246a0f6: mov    DWORD PTR [rbx+0x8],eax
    0x246a0f9: add    rsp,0x8
    0x246a0fd: pop    rbx
    0x246a0fe: pop    r14
    0x246a100: ret
    0x246a101: mov    r14,rax
    0x246a104: mov    rdi,rbx
    0x246a107: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246a10c: mov    rdi,r14
    0x246a10f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246a0d0";
}
// XP2 pending 0x246a1f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::~EffectFactory() {
    /* XP2 assembly
    0x246a1f0: push   rbx
    0x246a1f1: mov    rbx,rdi
    0x246a1f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246a1f9: mov    rdi,rbx
    0x246a1fc: pop    rbx
    0x246a1fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246a1f0";
}
// XP2 pending 0x246a210
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::GetTypeId() const {
    /* XP2 assembly
    0x246a210: mov    eax,DWORD PTR [rdi+0x8]
    0x246a213: ret
    */
    throw "TODO: reconstruct 0x246a210";
}
// XP2 pending 0x246a220
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::GetTypeName() const {
    /* XP2 assembly
    0x246a220: lea    rax,[rip+0xa2cf01]        # 2e97128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19f8>
    0x246a227: ret
    */
    throw "TODO: reconstruct 0x246a220";
}
// XP2 pending 0x246a230
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246a230: ret
    */
    throw "TODO: reconstruct 0x246a230";
}
// XP2 pending 0x246a240
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246a240: mov    al,0x1
    0x246a242: ret
    */
    throw "TODO: reconstruct 0x246a240";
}
// XP2 pending 0x246a250
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246a250: push   r15
    0x246a252: push   r14
    0x246a254: push   rbx
    0x246a255: sub    rsp,0x20
    0x246a259: mov    r14,rdx
    0x246a25c: mov    rbx,rdi
    0x246a25f: lea    r15,[rsp+0x8]
    0x246a264: mov    rdi,r15
    0x246a267: call   1e5c9f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerProjectAvailability>::Allocator()@plt>
    0x246a26c: lea    rdi,[rsp+0x10]
    0x246a271: mov    rsi,r15
    0x246a274: call   1f87930 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerProjectAvailability> std::__1::shared_ptr<GameEffects::Effects::AddPlayerProjectAvailability>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerProjectAvailability>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerProjectAvailability> const&)@plt>
    0x246a279: mov    rdi,QWORD PTR [rsp+0x10]
    0x246a27e: test   rdi,rdi
    0x246a281: je     246a2a6
    0x246a283: mov    rsi,r14
    0x246a286: call   1e48130 <GameEffects::Effects::AddPlayerProjectAvailability::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246a28b: mov    rax,QWORD PTR [rsp+0x10]
    0x246a290: mov    QWORD PTR [rbx],rax
    0x246a293: mov    rax,QWORD PTR [rsp+0x18]
    0x246a298: mov    QWORD PTR [rbx+0x8],rax
    0x246a29c: xorps  xmm0,xmm0
    0x246a29f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246a2a4: jmp    246a2ac
    0x246a2a6: xorps  xmm0,xmm0
    0x246a2a9: movups XMMWORD PTR [rbx],xmm0
    0x246a2ac: lea    rdi,[rsp+0x10]
    0x246a2b1: call   1eaaa60 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerProjectAvailability>::~shared_ptr()@plt>
    0x246a2b6: lea    rdi,[rsp+0x8]
    0x246a2bb: call   1f49290 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerProjectAvailability>::~Allocator()@plt>
    0x246a2c0: mov    rax,rbx
    0x246a2c3: add    rsp,0x20
    0x246a2c7: pop    rbx
    0x246a2c8: pop    r14
    0x246a2ca: pop    r15
    0x246a2cc: ret
    0x246a2cd: mov    rbx,rax
    0x246a2d0: lea    rdi,[rsp+0x10]
    0x246a2d5: call   1eaaa60 <std::__1::shared_ptr<GameEffects::Effects::AddPlayerProjectAvailability>::~shared_ptr()@plt>
    0x246a2da: jmp    246a2df
    0x246a2dc: mov    rbx,rax
    0x246a2df: lea    rdi,[rsp+0x8]
    0x246a2e4: call   1f49290 <GameEffects::Memory::Allocator<GameEffects::Effects::AddPlayerProjectAvailability>::~Allocator()@plt>
    0x246a2e9: mov    rdi,rbx
    0x246a2ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246a250";
}
// XP2 pending 0x246a300
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddPlayerProjectAvailability>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246a300: xor    eax,eax
    0x246a302: cmp    QWORD PTR [rsi],0x0
    0x246a306: sete   al
    0x246a309: lea    eax,[rax+rax*4]
    0x246a30c: ret
    */
    throw "TODO: reconstruct 0x246a300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>
// XP2 pending 0x246a630
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::EffectFactory() {
    /* XP2 assembly
    0x246a630: push   r14
    0x246a632: push   rbx
    0x246a633: push   rax
    0x246a634: mov    rbx,rdi
    0x246a637: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246a63c: mov    rax,QWORD PTR [rip+0x16a5b3d]        # 3b10180 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>+0x9c718>
    0x246a643: add    rax,0x10
    0x246a647: mov    QWORD PTR [rbx],rax
    0x246a64a: lea    rdi,[rip+0xa2cafe]        # 2e9714f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a1f>
    0x246a651: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246a656: mov    DWORD PTR [rbx+0x8],eax
    0x246a659: add    rsp,0x8
    0x246a65d: pop    rbx
    0x246a65e: pop    r14
    0x246a660: ret
    0x246a661: mov    r14,rax
    0x246a664: mov    rdi,rbx
    0x246a667: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246a66c: mov    rdi,r14
    0x246a66f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246a630";
}
// XP2 pending 0x246a750
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::~EffectFactory() {
    /* XP2 assembly
    0x246a750: push   rbx
    0x246a751: mov    rbx,rdi
    0x246a754: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246a759: mov    rdi,rbx
    0x246a75c: pop    rbx
    0x246a75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246a750";
}
// XP2 pending 0x246a770
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::GetTypeId() const {
    /* XP2 assembly
    0x246a770: mov    eax,DWORD PTR [rdi+0x8]
    0x246a773: ret
    */
    throw "TODO: reconstruct 0x246a770";
}
// XP2 pending 0x246a780
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::GetTypeName() const {
    /* XP2 assembly
    0x246a780: lea    rax,[rip+0xa2c9c8]        # 2e9714f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a1f>
    0x246a787: ret
    */
    throw "TODO: reconstruct 0x246a780";
}
// XP2 pending 0x246a790
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246a790: ret
    */
    throw "TODO: reconstruct 0x246a790";
}
// XP2 pending 0x246a7a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246a7a0: mov    al,0x1
    0x246a7a2: ret
    */
    throw "TODO: reconstruct 0x246a7a0";
}
// XP2 pending 0x246a7b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246a7b0: push   r15
    0x246a7b2: push   r14
    0x246a7b4: push   rbx
    0x246a7b5: sub    rsp,0x20
    0x246a7b9: mov    r14,rdx
    0x246a7bc: mov    rbx,rdi
    0x246a7bf: lea    r15,[rsp+0x8]
    0x246a7c4: mov    rdi,r15
    0x246a7c7: call   1f1a680 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBeliefYield>::Allocator()@plt>
    0x246a7cc: lea    rdi,[rsp+0x10]
    0x246a7d1: mov    rsi,r15
    0x246a7d4: call   1f1f7d0 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBeliefYield> std::__1::shared_ptr<GameEffects::Effects::AddReligiousBeliefYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBeliefYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBeliefYield> const&)@plt>
    0x246a7d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246a7de: test   rdi,rdi
    0x246a7e1: je     246a806
    0x246a7e3: mov    rsi,r14
    0x246a7e6: call   1e7bf40 <GameEffects::Effects::AddReligiousBeliefYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246a7eb: mov    rax,QWORD PTR [rsp+0x10]
    0x246a7f0: mov    QWORD PTR [rbx],rax
    0x246a7f3: mov    rax,QWORD PTR [rsp+0x18]
    0x246a7f8: mov    QWORD PTR [rbx+0x8],rax
    0x246a7fc: xorps  xmm0,xmm0
    0x246a7ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246a804: jmp    246a80c
    0x246a806: xorps  xmm0,xmm0
    0x246a809: movups XMMWORD PTR [rbx],xmm0
    0x246a80c: lea    rdi,[rsp+0x10]
    0x246a811: call   1f7ec60 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBeliefYield>::~shared_ptr()@plt>
    0x246a816: lea    rdi,[rsp+0x8]
    0x246a81b: call   1eec0c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBeliefYield>::~Allocator()@plt>
    0x246a820: mov    rax,rbx
    0x246a823: add    rsp,0x20
    0x246a827: pop    rbx
    0x246a828: pop    r14
    0x246a82a: pop    r15
    0x246a82c: ret
    0x246a82d: mov    rbx,rax
    0x246a830: lea    rdi,[rsp+0x10]
    0x246a835: call   1f7ec60 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBeliefYield>::~shared_ptr()@plt>
    0x246a83a: jmp    246a83f
    0x246a83c: mov    rbx,rax
    0x246a83f: lea    rdi,[rsp+0x8]
    0x246a844: call   1eec0c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBeliefYield>::~Allocator()@plt>
    0x246a849: mov    rdi,rbx
    0x246a84c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246a7b0";
}
// XP2 pending 0x246a860
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBeliefYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246a860: xor    eax,eax
    0x246a862: cmp    QWORD PTR [rsi],0x0
    0x246a866: sete   al
    0x246a869: lea    eax,[rax+rax*4]
    0x246a86c: ret
    */
    throw "TODO: reconstruct 0x246a860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>
// XP2 pending 0x246ab80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::EffectFactory() {
    /* XP2 assembly
    0x246ab80: push   r14
    0x246ab82: push   rbx
    0x246ab83: push   rax
    0x246ab84: mov    rbx,rdi
    0x246ab87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246ab8c: mov    rax,QWORD PTR [rip+0x16aed0d]        # 3b198a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>+0xa5d78>
    0x246ab93: add    rax,0x10
    0x246ab97: mov    QWORD PTR [rbx],rax
    0x246ab9a: lea    rdi,[rip+0x9a700d]        # 2e11bae <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfe>
    0x246aba1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246aba6: mov    DWORD PTR [rbx+0x8],eax
    0x246aba9: add    rsp,0x8
    0x246abad: pop    rbx
    0x246abae: pop    r14
    0x246abb0: ret
    0x246abb1: mov    r14,rax
    0x246abb4: mov    rdi,rbx
    0x246abb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246abbc: mov    rdi,r14
    0x246abbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246ab80";
}
// XP2 pending 0x246aca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x246aca0: push   rbx
    0x246aca1: mov    rbx,rdi
    0x246aca4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246aca9: mov    rdi,rbx
    0x246acac: pop    rbx
    0x246acad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246aca0";
}
// XP2 pending 0x246acc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x246acc0: mov    eax,DWORD PTR [rdi+0x8]
    0x246acc3: ret
    */
    throw "TODO: reconstruct 0x246acc0";
}
// XP2 pending 0x246acd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x246acd0: lea    rax,[rip+0x9a6ed7]        # 2e11bae <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xfe>
    0x246acd7: ret
    */
    throw "TODO: reconstruct 0x246acd0";
}
// XP2 pending 0x246ace0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246ace0: ret
    */
    throw "TODO: reconstruct 0x246ace0";
}
// XP2 pending 0x246acf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246acf0: mov    al,0x1
    0x246acf2: ret
    */
    throw "TODO: reconstruct 0x246acf0";
}
// XP2 pending 0x246ad00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246ad00: push   r15
    0x246ad02: push   r14
    0x246ad04: push   rbx
    0x246ad05: sub    rsp,0x20
    0x246ad09: mov    r14,rdx
    0x246ad0c: mov    rbx,rdi
    0x246ad0f: lea    r15,[rsp+0x8]
    0x246ad14: mov    rdi,r15
    0x246ad17: call   1eda760 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuilding>::Allocator()@plt>
    0x246ad1c: lea    rdi,[rsp+0x10]
    0x246ad21: mov    rsi,r15
    0x246ad24: call   1ed4000 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuilding> std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuilding> const&)@plt>
    0x246ad29: mov    rdi,QWORD PTR [rsp+0x10]
    0x246ad2e: test   rdi,rdi
    0x246ad31: je     246ad56
    0x246ad33: mov    rsi,r14
    0x246ad36: call   1e94960 <GameEffects::Effects::AddReligiousBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246ad3b: mov    rax,QWORD PTR [rsp+0x10]
    0x246ad40: mov    QWORD PTR [rbx],rax
    0x246ad43: mov    rax,QWORD PTR [rsp+0x18]
    0x246ad48: mov    QWORD PTR [rbx+0x8],rax
    0x246ad4c: xorps  xmm0,xmm0
    0x246ad4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246ad54: jmp    246ad5c
    0x246ad56: xorps  xmm0,xmm0
    0x246ad59: movups XMMWORD PTR [rbx],xmm0
    0x246ad5c: lea    rdi,[rsp+0x10]
    0x246ad61: call   1ed5450 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuilding>::~shared_ptr()@plt>
    0x246ad66: lea    rdi,[rsp+0x8]
    0x246ad6b: call   1f499e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuilding>::~Allocator()@plt>
    0x246ad70: mov    rax,rbx
    0x246ad73: add    rsp,0x20
    0x246ad77: pop    rbx
    0x246ad78: pop    r14
    0x246ad7a: pop    r15
    0x246ad7c: ret
    0x246ad7d: mov    rbx,rax
    0x246ad80: lea    rdi,[rsp+0x10]
    0x246ad85: call   1ed5450 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuilding>::~shared_ptr()@plt>
    0x246ad8a: jmp    246ad8f
    0x246ad8c: mov    rbx,rax
    0x246ad8f: lea    rdi,[rsp+0x8]
    0x246ad94: call   1f499e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuilding>::~Allocator()@plt>
    0x246ad99: mov    rdi,rbx
    0x246ad9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246ad00";
}
// XP2 pending 0x246adb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246adb0: xor    eax,eax
    0x246adb2: cmp    QWORD PTR [rsi],0x0
    0x246adb6: sete   al
    0x246adb9: lea    eax,[rax+rax*4]
    0x246adbc: ret
    */
    throw "TODO: reconstruct 0x246adb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>
// XP2 pending 0x246b100
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::EffectFactory() {
    /* XP2 assembly
    0x246b100: push   r14
    0x246b102: push   rbx
    0x246b103: push   rax
    0x246b104: mov    rbx,rdi
    0x246b107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246b10c: mov    rax,QWORD PTR [rip+0x169b2b5]        # 3b063c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>+0x927e0>
    0x246b113: add    rax,0x10
    0x246b117: mov    QWORD PTR [rbx],rax
    0x246b11a: lea    rdi,[rip+0x9a6aab]        # 2e11bcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c>
    0x246b121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246b126: mov    DWORD PTR [rbx+0x8],eax
    0x246b129: add    rsp,0x8
    0x246b12d: pop    rbx
    0x246b12e: pop    r14
    0x246b130: ret
    0x246b131: mov    r14,rax
    0x246b134: mov    rdi,rbx
    0x246b137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246b13c: mov    rdi,r14
    0x246b13f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246b100";
}
// XP2 pending 0x246b220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::~EffectFactory() {
    /* XP2 assembly
    0x246b220: push   rbx
    0x246b221: mov    rbx,rdi
    0x246b224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246b229: mov    rdi,rbx
    0x246b22c: pop    rbx
    0x246b22d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246b220";
}
// XP2 pending 0x246b240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::GetTypeId() const {
    /* XP2 assembly
    0x246b240: mov    eax,DWORD PTR [rdi+0x8]
    0x246b243: ret
    */
    throw "TODO: reconstruct 0x246b240";
}
// XP2 pending 0x246b250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::GetTypeName() const {
    /* XP2 assembly
    0x246b250: lea    rax,[rip+0x9a6975]        # 2e11bcc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x11c>
    0x246b257: ret
    */
    throw "TODO: reconstruct 0x246b250";
}
// XP2 pending 0x246b260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246b260: ret
    */
    throw "TODO: reconstruct 0x246b260";
}
// XP2 pending 0x246b270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246b270: mov    al,0x1
    0x246b272: ret
    */
    throw "TODO: reconstruct 0x246b270";
}
// XP2 pending 0x246b280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246b280: push   r15
    0x246b282: push   r14
    0x246b284: push   rbx
    0x246b285: sub    rsp,0x20
    0x246b289: mov    r14,rdx
    0x246b28c: mov    rbx,rdi
    0x246b28f: lea    r15,[rsp+0x8]
    0x246b294: mov    rdi,r15
    0x246b297: call   1f09cb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuildingMultiplier>::Allocator()@plt>
    0x246b29c: lea    rdi,[rsp+0x10]
    0x246b2a1: mov    rsi,r15
    0x246b2a4: call   1f0f2d0 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuildingMultiplier> std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuildingMultiplier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuildingMultiplier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuildingMultiplier> const&)@plt>
    0x246b2a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246b2ae: test   rdi,rdi
    0x246b2b1: je     246b2d6
    0x246b2b3: mov    rsi,r14
    0x246b2b6: call   1eb2c70 <GameEffects::Effects::AddReligiousBuildingMultiplier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246b2bb: mov    rax,QWORD PTR [rsp+0x10]
    0x246b2c0: mov    QWORD PTR [rbx],rax
    0x246b2c3: mov    rax,QWORD PTR [rsp+0x18]
    0x246b2c8: mov    QWORD PTR [rbx+0x8],rax
    0x246b2cc: xorps  xmm0,xmm0
    0x246b2cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246b2d4: jmp    246b2dc
    0x246b2d6: xorps  xmm0,xmm0
    0x246b2d9: movups XMMWORD PTR [rbx],xmm0
    0x246b2dc: lea    rdi,[rsp+0x10]
    0x246b2e1: call   1faa2b0 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuildingMultiplier>::~shared_ptr()@plt>
    0x246b2e6: lea    rdi,[rsp+0x8]
    0x246b2eb: call   1f2b020 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuildingMultiplier>::~Allocator()@plt>
    0x246b2f0: mov    rax,rbx
    0x246b2f3: add    rsp,0x20
    0x246b2f7: pop    rbx
    0x246b2f8: pop    r14
    0x246b2fa: pop    r15
    0x246b2fc: ret
    0x246b2fd: mov    rbx,rax
    0x246b300: lea    rdi,[rsp+0x10]
    0x246b305: call   1faa2b0 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousBuildingMultiplier>::~shared_ptr()@plt>
    0x246b30a: jmp    246b30f
    0x246b30c: mov    rbx,rax
    0x246b30f: lea    rdi,[rsp+0x8]
    0x246b314: call   1f2b020 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousBuildingMultiplier>::~Allocator()@plt>
    0x246b319: mov    rdi,rbx
    0x246b31c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246b280";
}
// XP2 pending 0x246b330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuildingMultiplier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246b330: xor    eax,eax
    0x246b332: cmp    QWORD PTR [rsi],0x0
    0x246b336: sete   al
    0x246b339: lea    eax,[rax+rax*4]
    0x246b33c: ret
    */
    throw "TODO: reconstruct 0x246b330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>
// XP2 pending 0x246b660
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::EffectFactory() {
    /* XP2 assembly
    0x246b660: push   r14
    0x246b662: push   rbx
    0x246b663: push   rax
    0x246b664: mov    rbx,rdi
    0x246b667: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246b66c: mov    rax,QWORD PTR [rip+0x16b677d]        # 3b21df0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>+0xae148>
    0x246b673: add    rax,0x10
    0x246b677: mov    QWORD PTR [rbx],rax
    0x246b67a: lea    rdi,[rip+0x9a6574]        # 2e11bf5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145>
    0x246b681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246b686: mov    DWORD PTR [rbx+0x8],eax
    0x246b689: add    rsp,0x8
    0x246b68d: pop    rbx
    0x246b68e: pop    r14
    0x246b690: ret
    0x246b691: mov    r14,rax
    0x246b694: mov    rdi,rbx
    0x246b697: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246b69c: mov    rdi,r14
    0x246b69f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246b660";
}
// XP2 pending 0x246b780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::~EffectFactory() {
    /* XP2 assembly
    0x246b780: push   rbx
    0x246b781: mov    rbx,rdi
    0x246b784: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246b789: mov    rdi,rbx
    0x246b78c: pop    rbx
    0x246b78d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246b780";
}
// XP2 pending 0x246b7a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::GetTypeId() const {
    /* XP2 assembly
    0x246b7a0: mov    eax,DWORD PTR [rdi+0x8]
    0x246b7a3: ret
    */
    throw "TODO: reconstruct 0x246b7a0";
}
// XP2 pending 0x246b7b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::GetTypeName() const {
    /* XP2 assembly
    0x246b7b0: lea    rax,[rip+0x9a643e]        # 2e11bf5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145>
    0x246b7b7: ret
    */
    throw "TODO: reconstruct 0x246b7b0";
}
// XP2 pending 0x246b7c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246b7c0: ret
    */
    throw "TODO: reconstruct 0x246b7c0";
}
// XP2 pending 0x246b7d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246b7d0: mov    al,0x1
    0x246b7d2: ret
    */
    throw "TODO: reconstruct 0x246b7d0";
}
// XP2 pending 0x246b7e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246b7e0: push   r15
    0x246b7e2: push   r14
    0x246b7e4: push   rbx
    0x246b7e5: sub    rsp,0x20
    0x246b7e9: mov    r14,rdx
    0x246b7ec: mov    rbx,rdi
    0x246b7ef: lea    r15,[rsp+0x8]
    0x246b7f4: mov    rdi,r15
    0x246b7f7: call   1e9a840 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousUnit>::Allocator()@plt>
    0x246b7fc: lea    rdi,[rsp+0x10]
    0x246b801: mov    rsi,r15
    0x246b804: call   1e17d90 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousUnit> std::__1::shared_ptr<GameEffects::Effects::AddReligiousUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousUnit> const&)@plt>
    0x246b809: mov    rdi,QWORD PTR [rsp+0x10]
    0x246b80e: test   rdi,rdi
    0x246b811: je     246b836
    0x246b813: mov    rsi,r14
    0x246b816: call   1f4e8f0 <GameEffects::Effects::AddReligiousUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246b81b: mov    rax,QWORD PTR [rsp+0x10]
    0x246b820: mov    QWORD PTR [rbx],rax
    0x246b823: mov    rax,QWORD PTR [rsp+0x18]
    0x246b828: mov    QWORD PTR [rbx+0x8],rax
    0x246b82c: xorps  xmm0,xmm0
    0x246b82f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246b834: jmp    246b83c
    0x246b836: xorps  xmm0,xmm0
    0x246b839: movups XMMWORD PTR [rbx],xmm0
    0x246b83c: lea    rdi,[rsp+0x10]
    0x246b841: call   1e5d280 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousUnit>::~shared_ptr()@plt>
    0x246b846: lea    rdi,[rsp+0x8]
    0x246b84b: call   1e4dde0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousUnit>::~Allocator()@plt>
    0x246b850: mov    rax,rbx
    0x246b853: add    rsp,0x20
    0x246b857: pop    rbx
    0x246b858: pop    r14
    0x246b85a: pop    r15
    0x246b85c: ret
    0x246b85d: mov    rbx,rax
    0x246b860: lea    rdi,[rsp+0x10]
    0x246b865: call   1e5d280 <std::__1::shared_ptr<GameEffects::Effects::AddReligiousUnit>::~shared_ptr()@plt>
    0x246b86a: jmp    246b86f
    0x246b86c: mov    rbx,rax
    0x246b86f: lea    rdi,[rsp+0x8]
    0x246b874: call   1e4dde0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddReligiousUnit>::~Allocator()@plt>
    0x246b879: mov    rdi,rbx
    0x246b87c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246b7e0";
}
// XP2 pending 0x246b890
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246b890: xor    eax,eax
    0x246b892: cmp    QWORD PTR [rsi],0x0
    0x246b896: sete   al
    0x246b899: lea    eax,[rax+rax*4]
    0x246b89c: ret
    */
    throw "TODO: reconstruct 0x246b890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>
// XP2 pending 0x25e1f10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::EffectFactory() {
    /* XP2 assembly
    0x25e1f10: push   r14
    0x25e1f12: push   rbx
    0x25e1f13: push   rax
    0x25e1f14: mov    rbx,rdi
    0x25e1f17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e1f1c: mov    rax,QWORD PTR [rip+0x153c8dd]        # 3b1e800 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>+0x81548>
    0x25e1f23: add    rax,0x10
    0x25e1f27: mov    QWORD PTR [rbx],rax
    0x25e1f2a: lea    rdi,[rip+0x8bfff6]        # 2ea1f27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7f7>
    0x25e1f31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e1f36: mov    DWORD PTR [rbx+0x8],eax
    0x25e1f39: add    rsp,0x8
    0x25e1f3d: pop    rbx
    0x25e1f3e: pop    r14
    0x25e1f40: ret
    0x25e1f41: mov    r14,rax
    0x25e1f44: mov    rdi,rbx
    0x25e1f47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e1f4c: mov    rdi,r14
    0x25e1f4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e1f10";
}
// XP2 pending 0x25e2030
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::~EffectFactory() {
    /* XP2 assembly
    0x25e2030: push   rbx
    0x25e2031: mov    rbx,rdi
    0x25e2034: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e2039: mov    rdi,rbx
    0x25e203c: pop    rbx
    0x25e203d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e2030";
}
// XP2 pending 0x25e2050
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::GetTypeId() const {
    /* XP2 assembly
    0x25e2050: mov    eax,DWORD PTR [rdi+0x8]
    0x25e2053: ret
    */
    throw "TODO: reconstruct 0x25e2050";
}
// XP2 pending 0x25e2060
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::GetTypeName() const {
    /* XP2 assembly
    0x25e2060: lea    rax,[rip+0x8bfec0]        # 2ea1f27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7f7>
    0x25e2067: ret
    */
    throw "TODO: reconstruct 0x25e2060";
}
// XP2 pending 0x25e2070
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e2070: ret
    */
    throw "TODO: reconstruct 0x25e2070";
}
// XP2 pending 0x25e2080
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e2080: mov    al,0x1
    0x25e2082: ret
    */
    throw "TODO: reconstruct 0x25e2080";
}
// XP2 pending 0x25e2090
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e2090: push   r15
    0x25e2092: push   r14
    0x25e2094: push   rbx
    0x25e2095: sub    rsp,0x20
    0x25e2099: mov    r14,rdx
    0x25e209c: mov    rbx,rdi
    0x25e209f: lea    r15,[rsp+0x8]
    0x25e20a4: mov    rdi,r15
    0x25e20a7: call   1ec8160 <GameEffects::Memory::Allocator<GameEffects::Effects::AddSequesteredCarbon>::Allocator()@plt>
    0x25e20ac: lea    rdi,[rsp+0x10]
    0x25e20b1: mov    rsi,r15
    0x25e20b4: call   1f4c330 <std::__1::shared_ptr<GameEffects::Effects::AddSequesteredCarbon> std::__1::shared_ptr<GameEffects::Effects::AddSequesteredCarbon>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddSequesteredCarbon>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddSequesteredCarbon> const&)@plt>
    0x25e20b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e20be: test   rdi,rdi
    0x25e20c1: je     25e20e6
    0x25e20c3: mov    rsi,r14
    0x25e20c6: call   1e022e0 <GameEffects::Effects::AddSequesteredCarbon::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e20cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e20d0: mov    QWORD PTR [rbx],rax
    0x25e20d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e20d8: mov    QWORD PTR [rbx+0x8],rax
    0x25e20dc: xorps  xmm0,xmm0
    0x25e20df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e20e4: jmp    25e20ec
    0x25e20e6: xorps  xmm0,xmm0
    0x25e20e9: movups XMMWORD PTR [rbx],xmm0
    0x25e20ec: lea    rdi,[rsp+0x10]
    0x25e20f1: call   1dff2d0 <std::__1::shared_ptr<GameEffects::Effects::AddSequesteredCarbon>::~shared_ptr()@plt>
    0x25e20f6: lea    rdi,[rsp+0x8]
    0x25e20fb: call   1eac800 <GameEffects::Memory::Allocator<GameEffects::Effects::AddSequesteredCarbon>::~Allocator()@plt>
    0x25e2100: mov    rax,rbx
    0x25e2103: add    rsp,0x20
    0x25e2107: pop    rbx
    0x25e2108: pop    r14
    0x25e210a: pop    r15
    0x25e210c: ret
    0x25e210d: mov    rbx,rax
    0x25e2110: lea    rdi,[rsp+0x10]
    0x25e2115: call   1dff2d0 <std::__1::shared_ptr<GameEffects::Effects::AddSequesteredCarbon>::~shared_ptr()@plt>
    0x25e211a: jmp    25e211f
    0x25e211c: mov    rbx,rax
    0x25e211f: lea    rdi,[rsp+0x8]
    0x25e2124: call   1eac800 <GameEffects::Memory::Allocator<GameEffects::Effects::AddSequesteredCarbon>::~Allocator()@plt>
    0x25e2129: mov    rdi,rbx
    0x25e212c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e2090";
}
// XP2 pending 0x25e2140
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddSequesteredCarbon>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e2140: xor    eax,eax
    0x25e2142: cmp    QWORD PTR [rsi],0x0
    0x25e2146: sete   al
    0x25e2149: lea    eax,[rax+rax*4]
    0x25e214c: ret
    */
    throw "TODO: reconstruct 0x25e2140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>
// XP2 pending 0x2572ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::EffectFactory() {
    /* XP2 assembly
    0x2572ce0: push   r14
    0x2572ce2: push   rbx
    0x2572ce3: push   rax
    0x2572ce4: mov    rbx,rdi
    0x2572ce7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2572cec: mov    rax,QWORD PTR [rip+0x159c385]        # 3b0f078 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>+0x7db90>
    0x2572cf3: add    rax,0x10
    0x2572cf7: mov    QWORD PTR [rbx],rax
    0x2572cfa: lea    rdi,[rip+0x92af5c]        # 2e9dc5d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x852d>
    0x2572d01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2572d06: mov    DWORD PTR [rbx+0x8],eax
    0x2572d09: add    rsp,0x8
    0x2572d0d: pop    rbx
    0x2572d0e: pop    r14
    0x2572d10: ret
    0x2572d11: mov    r14,rax
    0x2572d14: mov    rdi,rbx
    0x2572d17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2572d1c: mov    rdi,r14
    0x2572d1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2572ce0";
}
// XP2 pending 0x2572e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::~EffectFactory() {
    /* XP2 assembly
    0x2572e00: push   rbx
    0x2572e01: mov    rbx,rdi
    0x2572e04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2572e09: mov    rdi,rbx
    0x2572e0c: pop    rbx
    0x2572e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2572e00";
}
// XP2 pending 0x2572e20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::GetTypeId() const {
    /* XP2 assembly
    0x2572e20: mov    eax,DWORD PTR [rdi+0x8]
    0x2572e23: ret
    */
    throw "TODO: reconstruct 0x2572e20";
}
// XP2 pending 0x2572e30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::GetTypeName() const {
    /* XP2 assembly
    0x2572e30: lea    rax,[rip+0x92ae26]        # 2e9dc5d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x852d>
    0x2572e37: ret
    */
    throw "TODO: reconstruct 0x2572e30";
}
// XP2 pending 0x2572e40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2572e40: ret
    */
    throw "TODO: reconstruct 0x2572e40";
}
// XP2 pending 0x2572e50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2572e50: mov    al,0x1
    0x2572e52: ret
    */
    throw "TODO: reconstruct 0x2572e50";
}
// XP2 pending 0x2572e60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2572e60: push   r14
    0x2572e62: push   rbx
    0x2572e63: sub    rsp,0x28
    0x2572e67: mov    rbx,rdi
    0x2572e6a: lea    r14,[rsp+0x8]
    0x2572e6f: mov    rdi,r14
    0x2572e72: call   1e83120 <GameEffects::Memory::Allocator<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::Allocator()@plt>
    0x2572e77: lea    rdi,[rsp+0x10]
    0x2572e7c: mov    rsi,r14
    0x2572e7f: call   1e31430 <std::__1::shared_ptr<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> std::__1::shared_ptr<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>>(GameEffects::Memory::Allocator<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest> const&)@plt>
    0x2572e84: cmp    QWORD PTR [rsp+0x10],0x0
    0x2572e8a: je     2572ea7
    0x2572e8c: mov    rax,QWORD PTR [rsp+0x10]
    0x2572e91: mov    QWORD PTR [rbx],rax
    0x2572e94: mov    rax,QWORD PTR [rsp+0x18]
    0x2572e99: mov    QWORD PTR [rbx+0x8],rax
    0x2572e9d: xorps  xmm0,xmm0
    0x2572ea0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2572ea5: jmp    2572ead
    0x2572ea7: xorps  xmm0,xmm0
    0x2572eaa: movups XMMWORD PTR [rbx],xmm0
    0x2572ead: lea    rdi,[rsp+0x10]
    0x2572eb2: call   1f0f5d0 <std::__1::shared_ptr<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::~shared_ptr()@plt>
    0x2572eb7: lea    rdi,[rsp+0x8]
    0x2572ebc: call   1e4feb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::~Allocator()@plt>
    0x2572ec1: mov    rax,rbx
    0x2572ec4: add    rsp,0x28
    0x2572ec8: pop    rbx
    0x2572ec9: pop    r14
    0x2572ecb: ret
    0x2572ecc: mov    rbx,rax
    0x2572ecf: lea    rdi,[rsp+0x8]
    0x2572ed4: call   1e4feb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::~Allocator()@plt>
    0x2572ed9: mov    rdi,rbx
    0x2572edc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2572e60";
}
// XP2 pending 0x2572ef0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2572ef0: xor    eax,eax
    0x2572ef2: cmp    QWORD PTR [rsi],0x0
    0x2572ef6: sete   al
    0x2572ef9: lea    eax,[rax+rax*4]
    0x2572efc: ret
    */
    throw "TODO: reconstruct 0x2572ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>
// XP2 pending 0x2573220
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::EffectFactory() {
    /* XP2 assembly
    0x2573220: push   r14
    0x2573222: push   rbx
    0x2573223: push   rax
    0x2573224: mov    rbx,rdi
    0x2573227: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257322c: mov    rax,QWORD PTR [rip+0x15997bd]        # 3b0c9f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>+0x7b448>
    0x2573233: add    rax,0x10
    0x2573237: mov    QWORD PTR [rbx],rax
    0x257323a: lea    rdi,[rip+0x92aa5a]        # 2e9dc9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x856b>
    0x2573241: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2573246: mov    DWORD PTR [rbx+0x8],eax
    0x2573249: add    rsp,0x8
    0x257324d: pop    rbx
    0x257324e: pop    r14
    0x2573250: ret
    0x2573251: mov    r14,rax
    0x2573254: mov    rdi,rbx
    0x2573257: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257325c: mov    rdi,r14
    0x257325f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2573220";
}
// XP2 pending 0x2573340
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2573340: push   rbx
    0x2573341: mov    rbx,rdi
    0x2573344: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2573349: mov    rdi,rbx
    0x257334c: pop    rbx
    0x257334d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2573340";
}
// XP2 pending 0x2573360
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::GetTypeId() const {
    /* XP2 assembly
    0x2573360: mov    eax,DWORD PTR [rdi+0x8]
    0x2573363: ret
    */
    throw "TODO: reconstruct 0x2573360";
}
// XP2 pending 0x2573370
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::GetTypeName() const {
    /* XP2 assembly
    0x2573370: lea    rax,[rip+0x92a924]        # 2e9dc9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x856b>
    0x2573377: ret
    */
    throw "TODO: reconstruct 0x2573370";
}
// XP2 pending 0x2573380
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2573380: ret
    */
    throw "TODO: reconstruct 0x2573380";
}
// XP2 pending 0x2573390
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2573390: mov    al,0x1
    0x2573392: ret
    */
    throw "TODO: reconstruct 0x2573390";
}
// XP2 pending 0x25733a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25733a0: push   r15
    0x25733a2: push   r14
    0x25733a4: push   rbx
    0x25733a5: sub    rsp,0x20
    0x25733a9: mov    r14,rdx
    0x25733ac: mov    rbx,rdi
    0x25733af: lea    r15,[rsp+0x8]
    0x25733b4: mov    rdi,r15
    0x25733b7: call   1e04330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAccumulatingBonus>::Allocator()@plt>
    0x25733bc: lea    rdi,[rsp+0x10]
    0x25733c1: mov    rsi,r15
    0x25733c4: call   1ec3650 <std::__1::shared_ptr<GameEffects::Effects::AdjustAccumulatingBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustAccumulatingBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAccumulatingBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAccumulatingBonus> const&)@plt>
    0x25733c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25733ce: test   rdi,rdi
    0x25733d1: je     25733f6
    0x25733d3: mov    rsi,r14
    0x25733d6: call   1ea6cc0 <GameEffects::Effects::AdjustAccumulatingBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25733db: mov    rax,QWORD PTR [rsp+0x10]
    0x25733e0: mov    QWORD PTR [rbx],rax
    0x25733e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25733e8: mov    QWORD PTR [rbx+0x8],rax
    0x25733ec: xorps  xmm0,xmm0
    0x25733ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25733f4: jmp    25733fc
    0x25733f6: xorps  xmm0,xmm0
    0x25733f9: movups XMMWORD PTR [rbx],xmm0
    0x25733fc: lea    rdi,[rsp+0x10]
    0x2573401: call   1e32690 <std::__1::shared_ptr<GameEffects::Effects::AdjustAccumulatingBonus>::~shared_ptr()@plt>
    0x2573406: lea    rdi,[rsp+0x8]
    0x257340b: call   1e05920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAccumulatingBonus>::~Allocator()@plt>
    0x2573410: mov    rax,rbx
    0x2573413: add    rsp,0x20
    0x2573417: pop    rbx
    0x2573418: pop    r14
    0x257341a: pop    r15
    0x257341c: ret
    0x257341d: mov    rbx,rax
    0x2573420: lea    rdi,[rsp+0x10]
    0x2573425: call   1e32690 <std::__1::shared_ptr<GameEffects::Effects::AdjustAccumulatingBonus>::~shared_ptr()@plt>
    0x257342a: jmp    257342f
    0x257342c: mov    rbx,rax
    0x257342f: lea    rdi,[rsp+0x8]
    0x2573434: call   1e05920 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAccumulatingBonus>::~Allocator()@plt>
    0x2573439: mov    rdi,rbx
    0x257343c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25733a0";
}
// XP2 pending 0x2573450
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2573450: xor    eax,eax
    0x2573452: cmp    QWORD PTR [rsi],0x0
    0x2573456: sete   al
    0x2573459: lea    eax,[rax+rax*4]
    0x257345c: ret
    */
    throw "TODO: reconstruct 0x2573450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>
// XP2 pending 0x246bbc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::EffectFactory() {
    /* XP2 assembly
    0x246bbc0: push   r14
    0x246bbc2: push   rbx
    0x246bbc3: push   rax
    0x246bbc4: mov    rbx,rdi
    0x246bbc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246bbcc: mov    rax,QWORD PTR [rip+0x16b1aed]        # 3b1d6c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>+0xa9958>
    0x246bbd3: add    rax,0x10
    0x246bbd7: mov    QWORD PTR [rbx],rax
    0x246bbda: lea    rdi,[rip+0xa2b590]        # 2e97171 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a41>
    0x246bbe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246bbe6: mov    DWORD PTR [rbx+0x8],eax
    0x246bbe9: add    rsp,0x8
    0x246bbed: pop    rbx
    0x246bbee: pop    r14
    0x246bbf0: ret
    0x246bbf1: mov    r14,rax
    0x246bbf4: mov    rdi,rbx
    0x246bbf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246bbfc: mov    rdi,r14
    0x246bbff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246bbc0";
}
// XP2 pending 0x246bce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::~EffectFactory() {
    /* XP2 assembly
    0x246bce0: push   rbx
    0x246bce1: mov    rbx,rdi
    0x246bce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246bce9: mov    rdi,rbx
    0x246bcec: pop    rbx
    0x246bced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246bce0";
}
// XP2 pending 0x246bd00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::GetTypeId() const {
    /* XP2 assembly
    0x246bd00: mov    eax,DWORD PTR [rdi+0x8]
    0x246bd03: ret
    */
    throw "TODO: reconstruct 0x246bd00";
}
// XP2 pending 0x246bd10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::GetTypeName() const {
    /* XP2 assembly
    0x246bd10: lea    rax,[rip+0xa2b45a]        # 2e97171 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a41>
    0x246bd17: ret
    */
    throw "TODO: reconstruct 0x246bd10";
}
// XP2 pending 0x246bd20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246bd20: ret
    */
    throw "TODO: reconstruct 0x246bd20";
}
// XP2 pending 0x246bd30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246bd30: mov    al,0x1
    0x246bd32: ret
    */
    throw "TODO: reconstruct 0x246bd30";
}
// XP2 pending 0x246bd40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246bd40: push   r15
    0x246bd42: push   r14
    0x246bd44: push   rbx
    0x246bd45: sub    rsp,0x20
    0x246bd49: mov    r14,rdx
    0x246bd4c: mov    rbx,rdi
    0x246bd4f: lea    r15,[rsp+0x8]
    0x246bd54: mov    rdi,r15
    0x246bd57: call   1ea1400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustActiveBuildingProduction>::Allocator()@plt>
    0x246bd5c: lea    rdi,[rsp+0x10]
    0x246bd61: mov    rsi,r15
    0x246bd64: call   1f79020 <std::__1::shared_ptr<GameEffects::Effects::AdjustActiveBuildingProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustActiveBuildingProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustActiveBuildingProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustActiveBuildingProduction> const&)@plt>
    0x246bd69: mov    rdi,QWORD PTR [rsp+0x10]
    0x246bd6e: test   rdi,rdi
    0x246bd71: je     246bd96
    0x246bd73: mov    rsi,r14
    0x246bd76: call   1f0e310 <GameEffects::Effects::AdjustActiveBuildingProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246bd7b: mov    rax,QWORD PTR [rsp+0x10]
    0x246bd80: mov    QWORD PTR [rbx],rax
    0x246bd83: mov    rax,QWORD PTR [rsp+0x18]
    0x246bd88: mov    QWORD PTR [rbx+0x8],rax
    0x246bd8c: xorps  xmm0,xmm0
    0x246bd8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246bd94: jmp    246bd9c
    0x246bd96: xorps  xmm0,xmm0
    0x246bd99: movups XMMWORD PTR [rbx],xmm0
    0x246bd9c: lea    rdi,[rsp+0x10]
    0x246bda1: call   1ea12e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustActiveBuildingProduction>::~shared_ptr()@plt>
    0x246bda6: lea    rdi,[rsp+0x8]
    0x246bdab: call   1ed5950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustActiveBuildingProduction>::~Allocator()@plt>
    0x246bdb0: mov    rax,rbx
    0x246bdb3: add    rsp,0x20
    0x246bdb7: pop    rbx
    0x246bdb8: pop    r14
    0x246bdba: pop    r15
    0x246bdbc: ret
    0x246bdbd: mov    rbx,rax
    0x246bdc0: lea    rdi,[rsp+0x10]
    0x246bdc5: call   1ea12e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustActiveBuildingProduction>::~shared_ptr()@plt>
    0x246bdca: jmp    246bdcf
    0x246bdcc: mov    rbx,rax
    0x246bdcf: lea    rdi,[rsp+0x8]
    0x246bdd4: call   1ed5950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustActiveBuildingProduction>::~Allocator()@plt>
    0x246bdd9: mov    rdi,rbx
    0x246bddc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246bd40";
}
// XP2 pending 0x246bdf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustActiveBuildingProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246bdf0: xor    eax,eax
    0x246bdf2: cmp    QWORD PTR [rsi],0x0
    0x246bdf6: sete   al
    0x246bdf9: lea    eax,[rax+rax*4]
    0x246bdfc: ret
    */
    throw "TODO: reconstruct 0x246bdf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>
// XP2 pending 0x246c120
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::EffectFactory() {
    /* XP2 assembly
    0x246c120: push   r14
    0x246c122: push   rbx
    0x246c123: push   rax
    0x246c124: mov    rbx,rdi
    0x246c127: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246c12c: mov    rax,QWORD PTR [rip+0x169da0d]        # 3b09b40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>+0x95d18>
    0x246c133: add    rax,0x10
    0x246c137: mov    QWORD PTR [rbx],rax
    0x246c13a: lea    rdi,[rip+0xa2b059]        # 2e9719a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a6a>
    0x246c141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246c146: mov    DWORD PTR [rbx+0x8],eax
    0x246c149: add    rsp,0x8
    0x246c14d: pop    rbx
    0x246c14e: pop    r14
    0x246c150: ret
    0x246c151: mov    r14,rax
    0x246c154: mov    rdi,rbx
    0x246c157: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246c15c: mov    rdi,r14
    0x246c15f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246c120";
}
// XP2 pending 0x246c240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::~EffectFactory() {
    /* XP2 assembly
    0x246c240: push   rbx
    0x246c241: mov    rbx,rdi
    0x246c244: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246c249: mov    rdi,rbx
    0x246c24c: pop    rbx
    0x246c24d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246c240";
}
// XP2 pending 0x246c260
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::GetTypeId() const {
    /* XP2 assembly
    0x246c260: mov    eax,DWORD PTR [rdi+0x8]
    0x246c263: ret
    */
    throw "TODO: reconstruct 0x246c260";
}
// XP2 pending 0x246c270
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::GetTypeName() const {
    /* XP2 assembly
    0x246c270: lea    rax,[rip+0xa2af23]        # 2e9719a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a6a>
    0x246c277: ret
    */
    throw "TODO: reconstruct 0x246c270";
}
// XP2 pending 0x246c280
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246c280: ret
    */
    throw "TODO: reconstruct 0x246c280";
}
// XP2 pending 0x246c290
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246c290: mov    al,0x1
    0x246c292: ret
    */
    throw "TODO: reconstruct 0x246c290";
}
// XP2 pending 0x246c2a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246c2a0: push   r15
    0x246c2a2: push   r14
    0x246c2a4: push   rbx
    0x246c2a5: sub    rsp,0x20
    0x246c2a9: mov    r14,rdx
    0x246c2ac: mov    rbx,rdi
    0x246c2af: lea    r15,[rsp+0x8]
    0x246c2b4: mov    rdi,r15
    0x246c2b7: call   1edc950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::Allocator()@plt>
    0x246c2bc: lea    rdi,[rsp+0x10]
    0x246c2c1: mov    rsi,r15
    0x246c2c4: call   1e3e990 <std::__1::shared_ptr<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> std::__1::shared_ptr<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury> const&)@plt>
    0x246c2c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246c2ce: test   rdi,rdi
    0x246c2d1: je     246c2f6
    0x246c2d3: mov    rsi,r14
    0x246c2d6: call   1e11160 <GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246c2db: mov    rax,QWORD PTR [rsp+0x10]
    0x246c2e0: mov    QWORD PTR [rbx],rax
    0x246c2e3: mov    rax,QWORD PTR [rsp+0x18]
    0x246c2e8: mov    QWORD PTR [rbx+0x8],rax
    0x246c2ec: xorps  xmm0,xmm0
    0x246c2ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246c2f4: jmp    246c2fc
    0x246c2f6: xorps  xmm0,xmm0
    0x246c2f9: movups XMMWORD PTR [rbx],xmm0
    0x246c2fc: lea    rdi,[rsp+0x10]
    0x246c301: call   1f7c360 <std::__1::shared_ptr<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::~shared_ptr()@plt>
    0x246c306: lea    rdi,[rsp+0x8]
    0x246c30b: call   1e918a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::~Allocator()@plt>
    0x246c310: mov    rax,rbx
    0x246c313: add    rsp,0x20
    0x246c317: pop    rbx
    0x246c318: pop    r14
    0x246c31a: pop    r15
    0x246c31c: ret
    0x246c31d: mov    rbx,rax
    0x246c320: lea    rdi,[rsp+0x10]
    0x246c325: call   1f7c360 <std::__1::shared_ptr<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::~shared_ptr()@plt>
    0x246c32a: jmp    246c32f
    0x246c32c: mov    rbx,rax
    0x246c32f: lea    rdi,[rsp+0x8]
    0x246c334: call   1e918a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::~Allocator()@plt>
    0x246c339: mov    rdi,rbx
    0x246c33c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246c2a0";
}
// XP2 pending 0x246c350
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246c350: xor    eax,eax
    0x246c352: cmp    QWORD PTR [rsi],0x0
    0x246c356: sete   al
    0x246c359: lea    eax,[rax+rax*4]
    0x246c35c: ret
    */
    throw "TODO: reconstruct 0x246c350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>
// XP2 pending 0x25e2470
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::EffectFactory() {
    /* XP2 assembly
    0x25e2470: push   r14
    0x25e2472: push   rbx
    0x25e2473: push   rax
    0x25e2474: mov    rbx,rdi
    0x25e2477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e247c: mov    rax,QWORD PTR [rip+0x15313f5]        # 3b13878 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>+0x76500>
    0x25e2483: add    rax,0x10
    0x25e2487: mov    QWORD PTR [rbx],rax
    0x25e248a: lea    rdi,[rip+0x8bfabb]        # 2ea1f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc81c>
    0x25e2491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e2496: mov    DWORD PTR [rbx+0x8],eax
    0x25e2499: add    rsp,0x8
    0x25e249d: pop    rbx
    0x25e249e: pop    r14
    0x25e24a0: ret
    0x25e24a1: mov    r14,rax
    0x25e24a4: mov    rdi,rbx
    0x25e24a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e24ac: mov    rdi,r14
    0x25e24af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e2470";
}
// XP2 pending 0x25e2590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::~EffectFactory() {
    /* XP2 assembly
    0x25e2590: push   rbx
    0x25e2591: mov    rbx,rdi
    0x25e2594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e2599: mov    rdi,rbx
    0x25e259c: pop    rbx
    0x25e259d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e2590";
}
// XP2 pending 0x25e25b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::GetTypeId() const {
    /* XP2 assembly
    0x25e25b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e25b3: ret
    */
    throw "TODO: reconstruct 0x25e25b0";
}
// XP2 pending 0x25e25c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::GetTypeName() const {
    /* XP2 assembly
    0x25e25c0: lea    rax,[rip+0x8bf985]        # 2ea1f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc81c>
    0x25e25c7: ret
    */
    throw "TODO: reconstruct 0x25e25c0";
}
// XP2 pending 0x25e25d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e25d0: ret
    */
    throw "TODO: reconstruct 0x25e25d0";
}
// XP2 pending 0x25e25e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e25e0: mov    al,0x1
    0x25e25e2: ret
    */
    throw "TODO: reconstruct 0x25e25e0";
}
// XP2 pending 0x25e25f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e25f0: push   r15
    0x25e25f2: push   r14
    0x25e25f4: push   rbx
    0x25e25f5: sub    rsp,0x20
    0x25e25f9: mov    r14,rdx
    0x25e25fc: mov    rbx,rdi
    0x25e25ff: lea    r15,[rsp+0x8]
    0x25e2604: mov    rdi,r15
    0x25e2607: call   1eab200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdditionalPillaging>::Allocator()@plt>
    0x25e260c: lea    rdi,[rsp+0x10]
    0x25e2611: mov    rsi,r15
    0x25e2614: call   1f9c970 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdditionalPillaging> std::__1::shared_ptr<GameEffects::Effects::AdjustAdditionalPillaging>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdditionalPillaging>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdditionalPillaging> const&)@plt>
    0x25e2619: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e261e: test   rdi,rdi
    0x25e2621: je     25e2646
    0x25e2623: mov    rsi,r14
    0x25e2626: call   1f63240 <GameEffects::Effects::AdjustAdditionalPillaging::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e262b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e2630: mov    QWORD PTR [rbx],rax
    0x25e2633: mov    rax,QWORD PTR [rsp+0x18]
    0x25e2638: mov    QWORD PTR [rbx+0x8],rax
    0x25e263c: xorps  xmm0,xmm0
    0x25e263f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e2644: jmp    25e264c
    0x25e2646: xorps  xmm0,xmm0
    0x25e2649: movups XMMWORD PTR [rbx],xmm0
    0x25e264c: lea    rdi,[rsp+0x10]
    0x25e2651: call   1ea40d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdditionalPillaging>::~shared_ptr()@plt>
    0x25e2656: lea    rdi,[rsp+0x8]
    0x25e265b: call   1f380b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdditionalPillaging>::~Allocator()@plt>
    0x25e2660: mov    rax,rbx
    0x25e2663: add    rsp,0x20
    0x25e2667: pop    rbx
    0x25e2668: pop    r14
    0x25e266a: pop    r15
    0x25e266c: ret
    0x25e266d: mov    rbx,rax
    0x25e2670: lea    rdi,[rsp+0x10]
    0x25e2675: call   1ea40d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdditionalPillaging>::~shared_ptr()@plt>
    0x25e267a: jmp    25e267f
    0x25e267c: mov    rbx,rax
    0x25e267f: lea    rdi,[rsp+0x8]
    0x25e2684: call   1f380b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdditionalPillaging>::~Allocator()@plt>
    0x25e2689: mov    rdi,rbx
    0x25e268c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e25f0";
}
// XP2 pending 0x25e26a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e26a0: xor    eax,eax
    0x25e26a2: cmp    QWORD PTR [rsi],0x0
    0x25e26a6: sete   al
    0x25e26a9: lea    eax,[rax+rax*4]
    0x25e26ac: ret
    */
    throw "TODO: reconstruct 0x25e26a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>
// XP2 pending 0x25e29d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::EffectFactory() {
    /* XP2 assembly
    0x25e29d0: push   r14
    0x25e29d2: push   rbx
    0x25e29d3: push   rax
    0x25e29d4: mov    rbx,rdi
    0x25e29d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e29dc: mov    rax,QWORD PTR [rip+0x1539ddd]        # 3b1c7c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>+0x7f388>
    0x25e29e3: add    rax,0x10
    0x25e29e7: mov    QWORD PTR [rbx],rax
    0x25e29ea: lea    rdi,[rip+0x8bf58a]        # 2ea1f7b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc84b>
    0x25e29f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e29f6: mov    DWORD PTR [rbx+0x8],eax
    0x25e29f9: add    rsp,0x8
    0x25e29fd: pop    rbx
    0x25e29fe: pop    r14
    0x25e2a00: ret
    0x25e2a01: mov    r14,rax
    0x25e2a04: mov    rdi,rbx
    0x25e2a07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e2a0c: mov    rdi,r14
    0x25e2a0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e29d0";
}
// XP2 pending 0x25e2af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25e2af0: push   rbx
    0x25e2af1: mov    rbx,rdi
    0x25e2af4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e2af9: mov    rdi,rbx
    0x25e2afc: pop    rbx
    0x25e2afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e2af0";
}
// XP2 pending 0x25e2b10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::GetTypeId() const {
    /* XP2 assembly
    0x25e2b10: mov    eax,DWORD PTR [rdi+0x8]
    0x25e2b13: ret
    */
    throw "TODO: reconstruct 0x25e2b10";
}
// XP2 pending 0x25e2b20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::GetTypeName() const {
    /* XP2 assembly
    0x25e2b20: lea    rax,[rip+0x8bf454]        # 2ea1f7b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc84b>
    0x25e2b27: ret
    */
    throw "TODO: reconstruct 0x25e2b20";
}
// XP2 pending 0x25e2b30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e2b30: ret
    */
    throw "TODO: reconstruct 0x25e2b30";
}
// XP2 pending 0x25e2b40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e2b40: mov    al,0x1
    0x25e2b42: ret
    */
    throw "TODO: reconstruct 0x25e2b40";
}
// XP2 pending 0x25e2b50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e2b50: push   r15
    0x25e2b52: push   r14
    0x25e2b54: push   rbx
    0x25e2b55: sub    rsp,0x20
    0x25e2b59: mov    r14,rdx
    0x25e2b5c: mov    rbx,rdi
    0x25e2b5f: lea    r15,[rsp+0x8]
    0x25e2b64: mov    rdi,r15
    0x25e2b67: call   1e89400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::Allocator()@plt>
    0x25e2b6c: lea    rdi,[rsp+0x10]
    0x25e2b71: mov    rsi,r15
    0x25e2b74: call   1f3d890 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction> const&)@plt>
    0x25e2b79: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e2b7e: test   rdi,rdi
    0x25e2b81: je     25e2ba6
    0x25e2b83: mov    rsi,r14
    0x25e2b86: call   1e53920 <GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e2b8b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e2b90: mov    QWORD PTR [rbx],rax
    0x25e2b93: mov    rax,QWORD PTR [rsp+0x18]
    0x25e2b98: mov    QWORD PTR [rbx+0x8],rax
    0x25e2b9c: xorps  xmm0,xmm0
    0x25e2b9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e2ba4: jmp    25e2bac
    0x25e2ba6: xorps  xmm0,xmm0
    0x25e2ba9: movups XMMWORD PTR [rbx],xmm0
    0x25e2bac: lea    rdi,[rsp+0x10]
    0x25e2bb1: call   1ec57a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::~shared_ptr()@plt>
    0x25e2bb6: lea    rdi,[rsp+0x8]
    0x25e2bbb: call   1e61fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::~Allocator()@plt>
    0x25e2bc0: mov    rax,rbx
    0x25e2bc3: add    rsp,0x20
    0x25e2bc7: pop    rbx
    0x25e2bc8: pop    r14
    0x25e2bca: pop    r15
    0x25e2bcc: ret
    0x25e2bcd: mov    rbx,rax
    0x25e2bd0: lea    rdi,[rsp+0x10]
    0x25e2bd5: call   1ec57a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::~shared_ptr()@plt>
    0x25e2bda: jmp    25e2bdf
    0x25e2bdc: mov    rbx,rax
    0x25e2bdf: lea    rdi,[rsp+0x8]
    0x25e2be4: call   1e61fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::~Allocator()@plt>
    0x25e2be9: mov    rdi,rbx
    0x25e2bec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e2b50";
}
// XP2 pending 0x25e2c00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e2c00: xor    eax,eax
    0x25e2c02: cmp    QWORD PTR [rsi],0x0
    0x25e2c06: sete   al
    0x25e2c09: lea    eax,[rax+rax*4]
    0x25e2c0c: ret
    */
    throw "TODO: reconstruct 0x25e2c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>
// XP2 pending 0x25e2f30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::EffectFactory() {
    /* XP2 assembly
    0x25e2f30: push   r14
    0x25e2f32: push   rbx
    0x25e2f33: push   rax
    0x25e2f34: mov    rbx,rdi
    0x25e2f37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e2f3c: mov    rax,QWORD PTR [rip+0x1528405]        # 3b0b348 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>+0x6de50>
    0x25e2f43: add    rax,0x10
    0x25e2f47: mov    QWORD PTR [rbx],rax
    0x25e2f4a: lea    rdi,[rip+0x8bf060]        # 2ea1fb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc881>
    0x25e2f51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e2f56: mov    DWORD PTR [rbx+0x8],eax
    0x25e2f59: add    rsp,0x8
    0x25e2f5d: pop    rbx
    0x25e2f5e: pop    r14
    0x25e2f60: ret
    0x25e2f61: mov    r14,rax
    0x25e2f64: mov    rdi,rbx
    0x25e2f67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e2f6c: mov    rdi,r14
    0x25e2f6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e2f30";
}
// XP2 pending 0x25e3050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::~EffectFactory() {
    /* XP2 assembly
    0x25e3050: push   rbx
    0x25e3051: mov    rbx,rdi
    0x25e3054: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e3059: mov    rdi,rbx
    0x25e305c: pop    rbx
    0x25e305d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e3050";
}
// XP2 pending 0x25e3070
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::GetTypeId() const {
    /* XP2 assembly
    0x25e3070: mov    eax,DWORD PTR [rdi+0x8]
    0x25e3073: ret
    */
    throw "TODO: reconstruct 0x25e3070";
}
// XP2 pending 0x25e3080
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::GetTypeName() const {
    /* XP2 assembly
    0x25e3080: lea    rax,[rip+0x8bef2a]        # 2ea1fb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc881>
    0x25e3087: ret
    */
    throw "TODO: reconstruct 0x25e3080";
}
// XP2 pending 0x25e3090
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e3090: ret
    */
    throw "TODO: reconstruct 0x25e3090";
}
// XP2 pending 0x25e30a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e30a0: mov    al,0x1
    0x25e30a2: ret
    */
    throw "TODO: reconstruct 0x25e30a0";
}
// XP2 pending 0x25e30b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e30b0: push   r15
    0x25e30b2: push   r14
    0x25e30b4: push   rbx
    0x25e30b5: sub    rsp,0x20
    0x25e30b9: mov    r14,rdx
    0x25e30bc: mov    rbx,rdi
    0x25e30bf: lea    r15,[rsp+0x8]
    0x25e30c4: mov    rdi,r15
    0x25e30c7: call   1ec8010 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::Allocator()@plt>
    0x25e30cc: lea    rdi,[rsp+0x10]
    0x25e30d1: mov    rsi,r15
    0x25e30d4: call   1e35b40 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction> const&)@plt>
    0x25e30d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e30de: test   rdi,rdi
    0x25e30e1: je     25e3106
    0x25e30e3: mov    rsi,r14
    0x25e30e6: call   1f1fbe0 <GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e30eb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e30f0: mov    QWORD PTR [rbx],rax
    0x25e30f3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e30f8: mov    QWORD PTR [rbx+0x8],rax
    0x25e30fc: xorps  xmm0,xmm0
    0x25e30ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e3104: jmp    25e310c
    0x25e3106: xorps  xmm0,xmm0
    0x25e3109: movups XMMWORD PTR [rbx],xmm0
    0x25e310c: lea    rdi,[rsp+0x10]
    0x25e3111: call   1e686f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::~shared_ptr()@plt>
    0x25e3116: lea    rdi,[rsp+0x8]
    0x25e311b: call   1e7a3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::~Allocator()@plt>
    0x25e3120: mov    rax,rbx
    0x25e3123: add    rsp,0x20
    0x25e3127: pop    rbx
    0x25e3128: pop    r14
    0x25e312a: pop    r15
    0x25e312c: ret
    0x25e312d: mov    rbx,rax
    0x25e3130: lea    rdi,[rsp+0x10]
    0x25e3135: call   1e686f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::~shared_ptr()@plt>
    0x25e313a: jmp    25e313f
    0x25e313c: mov    rbx,rax
    0x25e313f: lea    rdi,[rsp+0x8]
    0x25e3144: call   1e7a3d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::~Allocator()@plt>
    0x25e3149: mov    rdi,rbx
    0x25e314c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e30b0";
}
// XP2 pending 0x25e3160
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e3160: xor    eax,eax
    0x25e3162: cmp    QWORD PTR [rsi],0x0
    0x25e3166: sete   al
    0x25e3169: lea    eax,[rax+rax*4]
    0x25e316c: ret
    */
    throw "TODO: reconstruct 0x25e3160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>
// XP2 pending 0x25e3490
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x25e3490: push   r14
    0x25e3492: push   rbx
    0x25e3493: push   rax
    0x25e3494: mov    rbx,rdi
    0x25e3497: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e349c: mov    rax,QWORD PTR [rip+0x152a7f5]        # 3b0dc98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>+0x706e0>
    0x25e34a3: add    rax,0x10
    0x25e34a7: mov    QWORD PTR [rbx],rax
    0x25e34aa: lea    rdi,[rip+0x8beb36]        # 2ea1fe7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b7>
    0x25e34b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e34b6: mov    DWORD PTR [rbx+0x8],eax
    0x25e34b9: add    rsp,0x8
    0x25e34bd: pop    rbx
    0x25e34be: pop    r14
    0x25e34c0: ret
    0x25e34c1: mov    r14,rax
    0x25e34c4: mov    rdi,rbx
    0x25e34c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e34cc: mov    rdi,r14
    0x25e34cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e3490";
}
// XP2 pending 0x25e35b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x25e35b0: push   rbx
    0x25e35b1: mov    rbx,rdi
    0x25e35b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e35b9: mov    rdi,rbx
    0x25e35bc: pop    rbx
    0x25e35bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e35b0";
}
// XP2 pending 0x25e35d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x25e35d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e35d3: ret
    */
    throw "TODO: reconstruct 0x25e35d0";
}
// XP2 pending 0x25e35e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x25e35e0: lea    rax,[rip+0x8bea00]        # 2ea1fe7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8b7>
    0x25e35e7: ret
    */
    throw "TODO: reconstruct 0x25e35e0";
}
// XP2 pending 0x25e35f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e35f0: ret
    */
    throw "TODO: reconstruct 0x25e35f0";
}
// XP2 pending 0x25e3600
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e3600: mov    al,0x1
    0x25e3602: ret
    */
    throw "TODO: reconstruct 0x25e3600";
}
// XP2 pending 0x25e3610
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e3610: push   r15
    0x25e3612: push   r14
    0x25e3614: push   rbx
    0x25e3615: sub    rsp,0x20
    0x25e3619: mov    r14,rdx
    0x25e361c: mov    rbx,rdi
    0x25e361f: lea    r15,[rsp+0x8]
    0x25e3624: mov    rdi,r15
    0x25e3627: call   1f4d940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::Allocator()@plt>
    0x25e362c: lea    rdi,[rsp+0x10]
    0x25e3631: mov    rsi,r15
    0x25e3634: call   1e543d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentLevyCombatBonus> const&)@plt>
    0x25e3639: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e363e: test   rdi,rdi
    0x25e3641: je     25e3666
    0x25e3643: mov    rsi,r14
    0x25e3646: call   1f1fd20 <GameEffects::Effects::AdjustAdjacentLevyCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e364b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e3650: mov    QWORD PTR [rbx],rax
    0x25e3653: mov    rax,QWORD PTR [rsp+0x18]
    0x25e3658: mov    QWORD PTR [rbx+0x8],rax
    0x25e365c: xorps  xmm0,xmm0
    0x25e365f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e3664: jmp    25e366c
    0x25e3666: xorps  xmm0,xmm0
    0x25e3669: movups XMMWORD PTR [rbx],xmm0
    0x25e366c: lea    rdi,[rsp+0x10]
    0x25e3671: call   1f0d020 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::~shared_ptr()@plt>
    0x25e3676: lea    rdi,[rsp+0x8]
    0x25e367b: call   1ee05d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::~Allocator()@plt>
    0x25e3680: mov    rax,rbx
    0x25e3683: add    rsp,0x20
    0x25e3687: pop    rbx
    0x25e3688: pop    r14
    0x25e368a: pop    r15
    0x25e368c: ret
    0x25e368d: mov    rbx,rax
    0x25e3690: lea    rdi,[rsp+0x10]
    0x25e3695: call   1f0d020 <std::__1::shared_ptr<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::~shared_ptr()@plt>
    0x25e369a: jmp    25e369f
    0x25e369c: mov    rbx,rax
    0x25e369f: lea    rdi,[rsp+0x8]
    0x25e36a4: call   1ee05d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::~Allocator()@plt>
    0x25e36a9: mov    rdi,rbx
    0x25e36ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e3610";
}
// XP2 pending 0x25e36c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e36c0: xor    eax,eax
    0x25e36c2: cmp    QWORD PTR [rsi],0x0
    0x25e36c6: sete   al
    0x25e36c9: lea    eax,[rax+rax*4]
    0x25e36cc: ret
    */
    throw "TODO: reconstruct 0x25e36c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>
// XP2 pending 0x2573780
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::EffectFactory() {
    /* XP2 assembly
    0x2573780: push   r14
    0x2573782: push   rbx
    0x2573783: push   rax
    0x2573784: mov    rbx,rdi
    0x2573787: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257378c: mov    rax,QWORD PTR [rip+0x15a671d]        # 3b19eb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>+0x88848>
    0x2573793: add    rax,0x10
    0x2573797: mov    QWORD PTR [rbx],rax
    0x257379a: lea    rdi,[rip+0x92a51b]        # 2e9dcbc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x858c>
    0x25737a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25737a6: mov    DWORD PTR [rbx+0x8],eax
    0x25737a9: add    rsp,0x8
    0x25737ad: pop    rbx
    0x25737ae: pop    r14
    0x25737b0: ret
    0x25737b1: mov    r14,rax
    0x25737b4: mov    rdi,rbx
    0x25737b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25737bc: mov    rdi,r14
    0x25737bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2573780";
}
// XP2 pending 0x25738a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25738a0: push   rbx
    0x25738a1: mov    rbx,rdi
    0x25738a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25738a9: mov    rdi,rbx
    0x25738ac: pop    rbx
    0x25738ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25738a0";
}
// XP2 pending 0x25738c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25738c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25738c3: ret
    */
    throw "TODO: reconstruct 0x25738c0";
}
// XP2 pending 0x25738d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25738d0: lea    rax,[rip+0x92a3e5]        # 2e9dcbc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x858c>
    0x25738d7: ret
    */
    throw "TODO: reconstruct 0x25738d0";
}
// XP2 pending 0x25738e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25738e0: ret
    */
    throw "TODO: reconstruct 0x25738e0";
}
// XP2 pending 0x25738f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25738f0: mov    al,0x1
    0x25738f2: ret
    */
    throw "TODO: reconstruct 0x25738f0";
}
// XP2 pending 0x2573900
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2573900: push   r15
    0x2573902: push   r14
    0x2573904: push   rbx
    0x2573905: sub    rsp,0x20
    0x2573909: mov    r14,rdx
    0x257390c: mov    rbx,rdi
    0x257390f: lea    r15,[rsp+0x8]
    0x2573914: mov    rdi,r15
    0x2573917: call   1f17a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingProductionModifier>::Allocator()@plt>
    0x257391c: lea    rdi,[rsp+0x10]
    0x2573921: mov    rsi,r15
    0x2573924: call   1eee690 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingProductionModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingProductionModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingProductionModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingProductionModifier> const&)@plt>
    0x2573929: mov    rdi,QWORD PTR [rsp+0x10]
    0x257392e: test   rdi,rdi
    0x2573931: je     2573956
    0x2573933: mov    rsi,r14
    0x2573936: call   1e3d220 <GameEffects::Effects::AdjustAllBuildingProductionModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257393b: mov    rax,QWORD PTR [rsp+0x10]
    0x2573940: mov    QWORD PTR [rbx],rax
    0x2573943: mov    rax,QWORD PTR [rsp+0x18]
    0x2573948: mov    QWORD PTR [rbx+0x8],rax
    0x257394c: xorps  xmm0,xmm0
    0x257394f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2573954: jmp    257395c
    0x2573956: xorps  xmm0,xmm0
    0x2573959: movups XMMWORD PTR [rbx],xmm0
    0x257395c: lea    rdi,[rsp+0x10]
    0x2573961: call   1f64950 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingProductionModifier>::~shared_ptr()@plt>
    0x2573966: lea    rdi,[rsp+0x8]
    0x257396b: call   1e4e4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingProductionModifier>::~Allocator()@plt>
    0x2573970: mov    rax,rbx
    0x2573973: add    rsp,0x20
    0x2573977: pop    rbx
    0x2573978: pop    r14
    0x257397a: pop    r15
    0x257397c: ret
    0x257397d: mov    rbx,rax
    0x2573980: lea    rdi,[rsp+0x10]
    0x2573985: call   1f64950 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingProductionModifier>::~shared_ptr()@plt>
    0x257398a: jmp    257398f
    0x257398c: mov    rbx,rax
    0x257398f: lea    rdi,[rsp+0x8]
    0x2573994: call   1e4e4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingProductionModifier>::~Allocator()@plt>
    0x2573999: mov    rdi,rbx
    0x257399c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2573900";
}
// XP2 pending 0x25739b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingProductionModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25739b0: xor    eax,eax
    0x25739b2: cmp    QWORD PTR [rsi],0x0
    0x25739b6: sete   al
    0x25739b9: lea    eax,[rax+rax*4]
    0x25739bc: ret
    */
    throw "TODO: reconstruct 0x25739b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>
// XP2 pending 0x2573ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x2573ce0: push   r14
    0x2573ce2: push   rbx
    0x2573ce3: push   rax
    0x2573ce4: mov    rbx,rdi
    0x2573ce7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2573cec: mov    rax,QWORD PTR [rip+0x15944e5]        # 3b081d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>+0x76ab0>
    0x2573cf3: add    rax,0x10
    0x2573cf7: mov    QWORD PTR [rbx],rax
    0x2573cfa: lea    rdi,[rip+0x929fea]        # 2e9dceb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85bb>
    0x2573d01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2573d06: mov    DWORD PTR [rbx+0x8],eax
    0x2573d09: add    rsp,0x8
    0x2573d0d: pop    rbx
    0x2573d0e: pop    r14
    0x2573d10: ret
    0x2573d11: mov    r14,rax
    0x2573d14: mov    rdi,rbx
    0x2573d17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2573d1c: mov    rdi,r14
    0x2573d1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2573ce0";
}
// XP2 pending 0x2573e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x2573e00: push   rbx
    0x2573e01: mov    rbx,rdi
    0x2573e04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2573e09: mov    rdi,rbx
    0x2573e0c: pop    rbx
    0x2573e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2573e00";
}
// XP2 pending 0x2573e20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x2573e20: mov    eax,DWORD PTR [rdi+0x8]
    0x2573e23: ret
    */
    throw "TODO: reconstruct 0x2573e20";
}
// XP2 pending 0x2573e30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x2573e30: lea    rax,[rip+0x929eb4]        # 2e9dceb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85bb>
    0x2573e37: ret
    */
    throw "TODO: reconstruct 0x2573e30";
}
// XP2 pending 0x2573e40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2573e40: ret
    */
    throw "TODO: reconstruct 0x2573e40";
}
// XP2 pending 0x2573e50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2573e50: mov    al,0x1
    0x2573e52: ret
    */
    throw "TODO: reconstruct 0x2573e50";
}
// XP2 pending 0x2573e60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2573e60: push   r15
    0x2573e62: push   r14
    0x2573e64: push   rbx
    0x2573e65: sub    rsp,0x20
    0x2573e69: mov    r14,rdx
    0x2573e6c: mov    rbx,rdi
    0x2573e6f: lea    r15,[rsp+0x8]
    0x2573e74: mov    rdi,r15
    0x2573e77: call   1e121e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::Allocator()@plt>
    0x2573e7c: lea    rdi,[rsp+0x10]
    0x2573e81: mov    rsi,r15
    0x2573e84: call   1f86fc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingsPurchaseCost> const&)@plt>
    0x2573e89: mov    rdi,QWORD PTR [rsp+0x10]
    0x2573e8e: test   rdi,rdi
    0x2573e91: je     2573eb6
    0x2573e93: mov    rsi,r14
    0x2573e96: call   1f006c0 <GameEffects::Effects::AdjustAllBuildingsPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2573e9b: mov    rax,QWORD PTR [rsp+0x10]
    0x2573ea0: mov    QWORD PTR [rbx],rax
    0x2573ea3: mov    rax,QWORD PTR [rsp+0x18]
    0x2573ea8: mov    QWORD PTR [rbx+0x8],rax
    0x2573eac: xorps  xmm0,xmm0
    0x2573eaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2573eb4: jmp    2573ebc
    0x2573eb6: xorps  xmm0,xmm0
    0x2573eb9: movups XMMWORD PTR [rbx],xmm0
    0x2573ebc: lea    rdi,[rsp+0x10]
    0x2573ec1: call   1e565a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::~shared_ptr()@plt>
    0x2573ec6: lea    rdi,[rsp+0x8]
    0x2573ecb: call   1e6d210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::~Allocator()@plt>
    0x2573ed0: mov    rax,rbx
    0x2573ed3: add    rsp,0x20
    0x2573ed7: pop    rbx
    0x2573ed8: pop    r14
    0x2573eda: pop    r15
    0x2573edc: ret
    0x2573edd: mov    rbx,rax
    0x2573ee0: lea    rdi,[rsp+0x10]
    0x2573ee5: call   1e565a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::~shared_ptr()@plt>
    0x2573eea: jmp    2573eef
    0x2573eec: mov    rbx,rax
    0x2573eef: lea    rdi,[rsp+0x8]
    0x2573ef4: call   1e6d210 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::~Allocator()@plt>
    0x2573ef9: mov    rdi,rbx
    0x2573efc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2573e60";
}
// XP2 pending 0x2573f10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2573f10: xor    eax,eax
    0x2573f12: cmp    QWORD PTR [rsi],0x0
    0x2573f16: sete   al
    0x2573f19: lea    eax,[rax+rax*4]
    0x2573f1c: ret
    */
    throw "TODO: reconstruct 0x2573f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>
// XP2 pending 0x246c680
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::EffectFactory() {
    /* XP2 assembly
    0x246c680: push   r14
    0x246c682: push   rbx
    0x246c683: push   rax
    0x246c684: mov    rbx,rdi
    0x246c687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246c68c: mov    rax,QWORD PTR [rip+0x16a755d]        # 3b13bf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>+0x9fd08>
    0x246c693: add    rax,0x10
    0x246c697: mov    QWORD PTR [rbx],rax
    0x246c69a: lea    rdi,[rip+0xa2ab32]        # 2e971d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1aa3>
    0x246c6a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246c6a6: mov    DWORD PTR [rbx+0x8],eax
    0x246c6a9: add    rsp,0x8
    0x246c6ad: pop    rbx
    0x246c6ae: pop    r14
    0x246c6b0: ret
    0x246c6b1: mov    r14,rax
    0x246c6b4: mov    rdi,rbx
    0x246c6b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246c6bc: mov    rdi,r14
    0x246c6bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246c680";
}
// XP2 pending 0x246c7a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::~EffectFactory() {
    /* XP2 assembly
    0x246c7a0: push   rbx
    0x246c7a1: mov    rbx,rdi
    0x246c7a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246c7a9: mov    rdi,rbx
    0x246c7ac: pop    rbx
    0x246c7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246c7a0";
}
// XP2 pending 0x246c7c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::GetTypeId() const {
    /* XP2 assembly
    0x246c7c0: mov    eax,DWORD PTR [rdi+0x8]
    0x246c7c3: ret
    */
    throw "TODO: reconstruct 0x246c7c0";
}
// XP2 pending 0x246c7d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::GetTypeName() const {
    /* XP2 assembly
    0x246c7d0: lea    rax,[rip+0xa2a9fc]        # 2e971d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1aa3>
    0x246c7d7: ret
    */
    throw "TODO: reconstruct 0x246c7d0";
}
// XP2 pending 0x246c7e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246c7e0: ret
    */
    throw "TODO: reconstruct 0x246c7e0";
}
// XP2 pending 0x246c7f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246c7f0: mov    al,0x1
    0x246c7f2: ret
    */
    throw "TODO: reconstruct 0x246c7f0";
}
// XP2 pending 0x246c800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246c800: push   r15
    0x246c802: push   r14
    0x246c804: push   rbx
    0x246c805: sub    rsp,0x20
    0x246c809: mov    r14,rdx
    0x246c80c: mov    rbx,rdi
    0x246c80f: lea    r15,[rsp+0x8]
    0x246c814: mov    rdi,r15
    0x246c817: call   1e46230 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictProductionModifier>::Allocator()@plt>
    0x246c81c: lea    rdi,[rsp+0x10]
    0x246c821: mov    rsi,r15
    0x246c824: call   1f7adb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictProductionModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictProductionModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictProductionModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictProductionModifier> const&)@plt>
    0x246c829: mov    rdi,QWORD PTR [rsp+0x10]
    0x246c82e: test   rdi,rdi
    0x246c831: je     246c856
    0x246c833: mov    rsi,r14
    0x246c836: call   1ec88c0 <GameEffects::Effects::AdjustAllDistrictProductionModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246c83b: mov    rax,QWORD PTR [rsp+0x10]
    0x246c840: mov    QWORD PTR [rbx],rax
    0x246c843: mov    rax,QWORD PTR [rsp+0x18]
    0x246c848: mov    QWORD PTR [rbx+0x8],rax
    0x246c84c: xorps  xmm0,xmm0
    0x246c84f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246c854: jmp    246c85c
    0x246c856: xorps  xmm0,xmm0
    0x246c859: movups XMMWORD PTR [rbx],xmm0
    0x246c85c: lea    rdi,[rsp+0x10]
    0x246c861: call   1ec00d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictProductionModifier>::~shared_ptr()@plt>
    0x246c866: lea    rdi,[rsp+0x8]
    0x246c86b: call   1f0ec00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictProductionModifier>::~Allocator()@plt>
    0x246c870: mov    rax,rbx
    0x246c873: add    rsp,0x20
    0x246c877: pop    rbx
    0x246c878: pop    r14
    0x246c87a: pop    r15
    0x246c87c: ret
    0x246c87d: mov    rbx,rax
    0x246c880: lea    rdi,[rsp+0x10]
    0x246c885: call   1ec00d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictProductionModifier>::~shared_ptr()@plt>
    0x246c88a: jmp    246c88f
    0x246c88c: mov    rbx,rax
    0x246c88f: lea    rdi,[rsp+0x8]
    0x246c894: call   1f0ec00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictProductionModifier>::~Allocator()@plt>
    0x246c899: mov    rdi,rbx
    0x246c89c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246c800";
}
// XP2 pending 0x246c8b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictProductionModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246c8b0: xor    eax,eax
    0x246c8b2: cmp    QWORD PTR [rsi],0x0
    0x246c8b6: sete   al
    0x246c8b9: lea    eax,[rax+rax*4]
    0x246c8bc: ret
    */
    throw "TODO: reconstruct 0x246c8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>
// XP2 pending 0x246cbe0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::EffectFactory() {
    /* XP2 assembly
    0x246cbe0: push   r14
    0x246cbe2: push   rbx
    0x246cbe3: push   rax
    0x246cbe4: mov    rbx,rdi
    0x246cbe7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246cbec: mov    rax,QWORD PTR [rip+0x16b0d45]        # 3b1d938 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>+0xa9990>
    0x246cbf3: add    rax,0x10
    0x246cbf7: mov    QWORD PTR [rbx],rax
    0x246cbfa: lea    rdi,[rip+0x9a4f4a]        # 2e11b4b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9b>
    0x246cc01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246cc06: mov    DWORD PTR [rbx+0x8],eax
    0x246cc09: add    rsp,0x8
    0x246cc0d: pop    rbx
    0x246cc0e: pop    r14
    0x246cc10: ret
    0x246cc11: mov    r14,rax
    0x246cc14: mov    rdi,rbx
    0x246cc17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246cc1c: mov    rdi,r14
    0x246cc1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246cbe0";
}
// XP2 pending 0x246cd00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::~EffectFactory() {
    /* XP2 assembly
    0x246cd00: push   rbx
    0x246cd01: mov    rbx,rdi
    0x246cd04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246cd09: mov    rdi,rbx
    0x246cd0c: pop    rbx
    0x246cd0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246cd00";
}
// XP2 pending 0x246cd20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::GetTypeId() const {
    /* XP2 assembly
    0x246cd20: mov    eax,DWORD PTR [rdi+0x8]
    0x246cd23: ret
    */
    throw "TODO: reconstruct 0x246cd20";
}
// XP2 pending 0x246cd30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::GetTypeName() const {
    /* XP2 assembly
    0x246cd30: lea    rax,[rip+0x9a4e14]        # 2e11b4b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9b>
    0x246cd37: ret
    */
    throw "TODO: reconstruct 0x246cd30";
}
// XP2 pending 0x246cd40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246cd40: ret
    */
    throw "TODO: reconstruct 0x246cd40";
}
// XP2 pending 0x246cd50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246cd50: mov    al,0x1
    0x246cd52: ret
    */
    throw "TODO: reconstruct 0x246cd50";
}
// XP2 pending 0x246cd60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246cd60: push   r15
    0x246cd62: push   r14
    0x246cd64: push   rbx
    0x246cd65: sub    rsp,0x20
    0x246cd69: mov    r14,rdx
    0x246cd6c: mov    rbx,rdi
    0x246cd6f: lea    r15,[rsp+0x8]
    0x246cd74: mov    rdi,r15
    0x246cd77: call   1f33be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsProduction>::Allocator()@plt>
    0x246cd7c: lea    rdi,[rsp+0x10]
    0x246cd81: mov    rsi,r15
    0x246cd84: call   1f8c470 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsProduction> const&)@plt>
    0x246cd89: mov    rdi,QWORD PTR [rsp+0x10]
    0x246cd8e: test   rdi,rdi
    0x246cd91: je     246cdb6
    0x246cd93: mov    rsi,r14
    0x246cd96: call   1e4ef60 <GameEffects::Effects::AdjustAllDistrictsProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246cd9b: mov    rax,QWORD PTR [rsp+0x10]
    0x246cda0: mov    QWORD PTR [rbx],rax
    0x246cda3: mov    rax,QWORD PTR [rsp+0x18]
    0x246cda8: mov    QWORD PTR [rbx+0x8],rax
    0x246cdac: xorps  xmm0,xmm0
    0x246cdaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246cdb4: jmp    246cdbc
    0x246cdb6: xorps  xmm0,xmm0
    0x246cdb9: movups XMMWORD PTR [rbx],xmm0
    0x246cdbc: lea    rdi,[rsp+0x10]
    0x246cdc1: call   1ebf6f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsProduction>::~shared_ptr()@plt>
    0x246cdc6: lea    rdi,[rsp+0x8]
    0x246cdcb: call   1edd760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsProduction>::~Allocator()@plt>
    0x246cdd0: mov    rax,rbx
    0x246cdd3: add    rsp,0x20
    0x246cdd7: pop    rbx
    0x246cdd8: pop    r14
    0x246cdda: pop    r15
    0x246cddc: ret
    0x246cddd: mov    rbx,rax
    0x246cde0: lea    rdi,[rsp+0x10]
    0x246cde5: call   1ebf6f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsProduction>::~shared_ptr()@plt>
    0x246cdea: jmp    246cdef
    0x246cdec: mov    rbx,rax
    0x246cdef: lea    rdi,[rsp+0x8]
    0x246cdf4: call   1edd760 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsProduction>::~Allocator()@plt>
    0x246cdf9: mov    rdi,rbx
    0x246cdfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246cd60";
}
// XP2 pending 0x246ce10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246ce10: xor    eax,eax
    0x246ce12: cmp    QWORD PTR [rsi],0x0
    0x246ce16: sete   al
    0x246ce19: lea    eax,[rax+rax*4]
    0x246ce1c: ret
    */
    throw "TODO: reconstruct 0x246ce10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>
// XP2 pending 0x25e39f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x25e39f0: push   r14
    0x25e39f2: push   rbx
    0x25e39f3: push   rax
    0x25e39f4: mov    rbx,rdi
    0x25e39f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e39fc: mov    rax,QWORD PTR [rip+0x15314a5]        # 3b14ea8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>+0x77830>
    0x25e3a03: add    rax,0x10
    0x25e3a07: mov    QWORD PTR [rbx],rax
    0x25e3a0a: lea    rdi,[rip+0x8be606]        # 2ea2017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8e7>
    0x25e3a11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e3a16: mov    DWORD PTR [rbx+0x8],eax
    0x25e3a19: add    rsp,0x8
    0x25e3a1d: pop    rbx
    0x25e3a1e: pop    r14
    0x25e3a20: ret
    0x25e3a21: mov    r14,rax
    0x25e3a24: mov    rdi,rbx
    0x25e3a27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e3a2c: mov    rdi,r14
    0x25e3a2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e39f0";
}
// XP2 pending 0x25e3b10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x25e3b10: push   rbx
    0x25e3b11: mov    rbx,rdi
    0x25e3b14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e3b19: mov    rdi,rbx
    0x25e3b1c: pop    rbx
    0x25e3b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e3b10";
}
// XP2 pending 0x25e3b30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x25e3b30: mov    eax,DWORD PTR [rdi+0x8]
    0x25e3b33: ret
    */
    throw "TODO: reconstruct 0x25e3b30";
}
// XP2 pending 0x25e3b40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x25e3b40: lea    rax,[rip+0x8be4d0]        # 2ea2017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8e7>
    0x25e3b47: ret
    */
    throw "TODO: reconstruct 0x25e3b40";
}
// XP2 pending 0x25e3b50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e3b50: ret
    */
    throw "TODO: reconstruct 0x25e3b50";
}
// XP2 pending 0x25e3b60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e3b60: mov    al,0x1
    0x25e3b62: ret
    */
    throw "TODO: reconstruct 0x25e3b60";
}
// XP2 pending 0x25e3b70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e3b70: push   r15
    0x25e3b72: push   r14
    0x25e3b74: push   rbx
    0x25e3b75: sub    rsp,0x20
    0x25e3b79: mov    r14,rdx
    0x25e3b7c: mov    rbx,rdi
    0x25e3b7f: lea    r15,[rsp+0x8]
    0x25e3b84: mov    rdi,r15
    0x25e3b87: call   1f033f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::Allocator()@plt>
    0x25e3b8c: lea    rdi,[rsp+0x10]
    0x25e3b91: mov    rsi,r15
    0x25e3b94: call   1f3f780 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsPurchaseCost> const&)@plt>
    0x25e3b99: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e3b9e: test   rdi,rdi
    0x25e3ba1: je     25e3bc6
    0x25e3ba3: mov    rsi,r14
    0x25e3ba6: call   1f63980 <GameEffects::Effects::AdjustAllDistrictsPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e3bab: mov    rax,QWORD PTR [rsp+0x10]
    0x25e3bb0: mov    QWORD PTR [rbx],rax
    0x25e3bb3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e3bb8: mov    QWORD PTR [rbx+0x8],rax
    0x25e3bbc: xorps  xmm0,xmm0
    0x25e3bbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e3bc4: jmp    25e3bcc
    0x25e3bc6: xorps  xmm0,xmm0
    0x25e3bc9: movups XMMWORD PTR [rbx],xmm0
    0x25e3bcc: lea    rdi,[rsp+0x10]
    0x25e3bd1: call   1e55630 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::~shared_ptr()@plt>
    0x25e3bd6: lea    rdi,[rsp+0x8]
    0x25e3bdb: call   1e9cac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::~Allocator()@plt>
    0x25e3be0: mov    rax,rbx
    0x25e3be3: add    rsp,0x20
    0x25e3be7: pop    rbx
    0x25e3be8: pop    r14
    0x25e3bea: pop    r15
    0x25e3bec: ret
    0x25e3bed: mov    rbx,rax
    0x25e3bf0: lea    rdi,[rsp+0x10]
    0x25e3bf5: call   1e55630 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::~shared_ptr()@plt>
    0x25e3bfa: jmp    25e3bff
    0x25e3bfc: mov    rbx,rax
    0x25e3bff: lea    rdi,[rsp+0x8]
    0x25e3c04: call   1e9cac0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::~Allocator()@plt>
    0x25e3c09: mov    rdi,rbx
    0x25e3c0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e3b70";
}
// XP2 pending 0x25e3c20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e3c20: xor    eax,eax
    0x25e3c22: cmp    QWORD PTR [rsi],0x0
    0x25e3c26: sete   al
    0x25e3c29: lea    eax,[rax+rax*4]
    0x25e3c2c: ret
    */
    throw "TODO: reconstruct 0x25e3c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>
// XP2 pending 0x25e3f50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::EffectFactory() {
    /* XP2 assembly
    0x25e3f50: push   r14
    0x25e3f52: push   rbx
    0x25e3f53: push   rax
    0x25e3f54: mov    rbx,rdi
    0x25e3f57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e3f5c: mov    rax,QWORD PTR [rip+0x15250ad]        # 3b09010 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>+0x6b8d8>
    0x25e3f63: add    rax,0x10
    0x25e3f67: mov    QWORD PTR [rbx],rax
    0x25e3f6a: lea    rdi,[rip+0x8be0d0]        # 2ea2041 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc911>
    0x25e3f71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e3f76: mov    DWORD PTR [rbx+0x8],eax
    0x25e3f79: add    rsp,0x8
    0x25e3f7d: pop    rbx
    0x25e3f7e: pop    r14
    0x25e3f80: ret
    0x25e3f81: mov    r14,rax
    0x25e3f84: mov    rdi,rbx
    0x25e3f87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e3f8c: mov    rdi,r14
    0x25e3f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e3f50";
}
// XP2 pending 0x25e4070
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25e4070: push   rbx
    0x25e4071: mov    rbx,rdi
    0x25e4074: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e4079: mov    rdi,rbx
    0x25e407c: pop    rbx
    0x25e407d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e4070";
}
// XP2 pending 0x25e4090
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25e4090: mov    eax,DWORD PTR [rdi+0x8]
    0x25e4093: ret
    */
    throw "TODO: reconstruct 0x25e4090";
}
// XP2 pending 0x25e40a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25e40a0: lea    rax,[rip+0x8bdf9a]        # 2ea2041 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc911>
    0x25e40a7: ret
    */
    throw "TODO: reconstruct 0x25e40a0";
}
// XP2 pending 0x25e40b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e40b0: ret
    */
    throw "TODO: reconstruct 0x25e40b0";
}
// XP2 pending 0x25e40c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e40c0: mov    al,0x1
    0x25e40c2: ret
    */
    throw "TODO: reconstruct 0x25e40c0";
}
// XP2 pending 0x25e40d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e40d0: push   r15
    0x25e40d2: push   r14
    0x25e40d4: push   rbx
    0x25e40d5: sub    rsp,0x20
    0x25e40d9: mov    r14,rdx
    0x25e40dc: mov    rbx,rdi
    0x25e40df: lea    r15,[rsp+0x8]
    0x25e40e4: mov    rdi,r15
    0x25e40e7: call   1e75540 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::Allocator()@plt>
    0x25e40ec: lea    rdi,[rsp+0x10]
    0x25e40f1: mov    rsi,r15
    0x25e40f4: call   1f1fcf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksTourismModifier> const&)@plt>
    0x25e40f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e40fe: test   rdi,rdi
    0x25e4101: je     25e4126
    0x25e4103: mov    rsi,r14
    0x25e4106: call   1f622c0 <GameEffects::Effects::AdjustAllGreatWorksTourismModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e410b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e4110: mov    QWORD PTR [rbx],rax
    0x25e4113: mov    rax,QWORD PTR [rsp+0x18]
    0x25e4118: mov    QWORD PTR [rbx+0x8],rax
    0x25e411c: xorps  xmm0,xmm0
    0x25e411f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e4124: jmp    25e412c
    0x25e4126: xorps  xmm0,xmm0
    0x25e4129: movups XMMWORD PTR [rbx],xmm0
    0x25e412c: lea    rdi,[rsp+0x10]
    0x25e4131: call   1f7e5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::~shared_ptr()@plt>
    0x25e4136: lea    rdi,[rsp+0x8]
    0x25e413b: call   1e45790 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::~Allocator()@plt>
    0x25e4140: mov    rax,rbx
    0x25e4143: add    rsp,0x20
    0x25e4147: pop    rbx
    0x25e4148: pop    r14
    0x25e414a: pop    r15
    0x25e414c: ret
    0x25e414d: mov    rbx,rax
    0x25e4150: lea    rdi,[rsp+0x10]
    0x25e4155: call   1f7e5c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::~shared_ptr()@plt>
    0x25e415a: jmp    25e415f
    0x25e415c: mov    rbx,rax
    0x25e415f: lea    rdi,[rsp+0x8]
    0x25e4164: call   1e45790 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::~Allocator()@plt>
    0x25e4169: mov    rdi,rbx
    0x25e416c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e40d0";
}
// XP2 pending 0x25e4180
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e4180: xor    eax,eax
    0x25e4182: cmp    QWORD PTR [rsi],0x0
    0x25e4186: sete   al
    0x25e4189: lea    eax,[rax+rax*4]
    0x25e418c: ret
    */
    throw "TODO: reconstruct 0x25e4180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>
// XP2 pending 0x25e44b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::EffectFactory() {
    /* XP2 assembly
    0x25e44b0: push   r14
    0x25e44b2: push   rbx
    0x25e44b3: push   rax
    0x25e44b4: mov    rbx,rdi
    0x25e44b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e44bc: mov    rax,QWORD PTR [rip+0x153463d]        # 3b18b00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>+0x7b308>
    0x25e44c3: add    rax,0x10
    0x25e44c7: mov    QWORD PTR [rbx],rax
    0x25e44ca: lea    rdi,[rip+0x8bdb9f]        # 2ea2070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc940>
    0x25e44d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e44d6: mov    DWORD PTR [rbx+0x8],eax
    0x25e44d9: add    rsp,0x8
    0x25e44dd: pop    rbx
    0x25e44de: pop    r14
    0x25e44e0: ret
    0x25e44e1: mov    r14,rax
    0x25e44e4: mov    rdi,rbx
    0x25e44e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e44ec: mov    rdi,r14
    0x25e44ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e44b0";
}
// XP2 pending 0x25e45d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25e45d0: push   rbx
    0x25e45d1: mov    rbx,rdi
    0x25e45d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e45d9: mov    rdi,rbx
    0x25e45dc: pop    rbx
    0x25e45dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e45d0";
}
// XP2 pending 0x25e45f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25e45f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e45f3: ret
    */
    throw "TODO: reconstruct 0x25e45f0";
}
// XP2 pending 0x25e4600
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25e4600: lea    rax,[rip+0x8bda69]        # 2ea2070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc940>
    0x25e4607: ret
    */
    throw "TODO: reconstruct 0x25e4600";
}
// XP2 pending 0x25e4610
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e4610: ret
    */
    throw "TODO: reconstruct 0x25e4610";
}
// XP2 pending 0x25e4620
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e4620: mov    al,0x1
    0x25e4622: ret
    */
    throw "TODO: reconstruct 0x25e4620";
}
// XP2 pending 0x25e4630
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e4630: push   r15
    0x25e4632: push   r14
    0x25e4634: push   rbx
    0x25e4635: sub    rsp,0x20
    0x25e4639: mov    r14,rdx
    0x25e463c: mov    rbx,rdi
    0x25e463f: lea    r15,[rsp+0x8]
    0x25e4644: mov    rdi,r15
    0x25e4647: call   1e5acd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::Allocator()@plt>
    0x25e464c: lea    rdi,[rsp+0x10]
    0x25e4651: mov    rsi,r15
    0x25e4654: call   1f56970 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier> const&)@plt>
    0x25e4659: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e465e: test   rdi,rdi
    0x25e4661: je     25e4686
    0x25e4663: mov    rsi,r14
    0x25e4666: call   1f959e0 <GameEffects::Effects::AdjustAllGreatWorksYieldsModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e466b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e4670: mov    QWORD PTR [rbx],rax
    0x25e4673: mov    rax,QWORD PTR [rsp+0x18]
    0x25e4678: mov    QWORD PTR [rbx+0x8],rax
    0x25e467c: xorps  xmm0,xmm0
    0x25e467f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e4684: jmp    25e468c
    0x25e4686: xorps  xmm0,xmm0
    0x25e4689: movups XMMWORD PTR [rbx],xmm0
    0x25e468c: lea    rdi,[rsp+0x10]
    0x25e4691: call   1ea1e10 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::~shared_ptr()@plt>
    0x25e4696: lea    rdi,[rsp+0x8]
    0x25e469b: call   1e591b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::~Allocator()@plt>
    0x25e46a0: mov    rax,rbx
    0x25e46a3: add    rsp,0x20
    0x25e46a7: pop    rbx
    0x25e46a8: pop    r14
    0x25e46aa: pop    r15
    0x25e46ac: ret
    0x25e46ad: mov    rbx,rax
    0x25e46b0: lea    rdi,[rsp+0x10]
    0x25e46b5: call   1ea1e10 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::~shared_ptr()@plt>
    0x25e46ba: jmp    25e46bf
    0x25e46bc: mov    rbx,rax
    0x25e46bf: lea    rdi,[rsp+0x8]
    0x25e46c4: call   1e591b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::~Allocator()@plt>
    0x25e46c9: mov    rdi,rbx
    0x25e46cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e4630";
}
// XP2 pending 0x25e46e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e46e0: xor    eax,eax
    0x25e46e2: cmp    QWORD PTR [rsi],0x0
    0x25e46e6: sete   al
    0x25e46e9: lea    eax,[rax+rax*4]
    0x25e46ec: ret
    */
    throw "TODO: reconstruct 0x25e46e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>
// XP2 pending 0x246d140
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::EffectFactory() {
    /* XP2 assembly
    0x246d140: push   r14
    0x246d142: push   rbx
    0x246d143: push   rax
    0x246d144: mov    rbx,rdi
    0x246d147: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246d14c: mov    rax,QWORD PTR [rip+0x16a01a5]        # 3b0d2f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>+0x99290>
    0x246d153: add    rax,0x10
    0x246d157: mov    QWORD PTR [rbx],rax
    0x246d15a: lea    rdi,[rip+0xa2a0ae]        # 2e9720f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1adf>
    0x246d161: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246d166: mov    DWORD PTR [rbx+0x8],eax
    0x246d169: add    rsp,0x8
    0x246d16d: pop    rbx
    0x246d16e: pop    r14
    0x246d170: ret
    0x246d171: mov    r14,rax
    0x246d174: mov    rdi,rbx
    0x246d177: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246d17c: mov    rdi,r14
    0x246d17f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246d140";
}
// XP2 pending 0x246d260
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::~EffectFactory() {
    /* XP2 assembly
    0x246d260: push   rbx
    0x246d261: mov    rbx,rdi
    0x246d264: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246d269: mov    rdi,rbx
    0x246d26c: pop    rbx
    0x246d26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246d260";
}
// XP2 pending 0x246d280
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::GetTypeId() const {
    /* XP2 assembly
    0x246d280: mov    eax,DWORD PTR [rdi+0x8]
    0x246d283: ret
    */
    throw "TODO: reconstruct 0x246d280";
}
// XP2 pending 0x246d290
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::GetTypeName() const {
    /* XP2 assembly
    0x246d290: lea    rax,[rip+0xa29f78]        # 2e9720f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1adf>
    0x246d297: ret
    */
    throw "TODO: reconstruct 0x246d290";
}
// XP2 pending 0x246d2a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246d2a0: ret
    */
    throw "TODO: reconstruct 0x246d2a0";
}
// XP2 pending 0x246d2b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246d2b0: mov    al,0x1
    0x246d2b2: ret
    */
    throw "TODO: reconstruct 0x246d2b0";
}
// XP2 pending 0x246d2c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246d2c0: push   r15
    0x246d2c2: push   r14
    0x246d2c4: push   rbx
    0x246d2c5: sub    rsp,0x20
    0x246d2c9: mov    r14,rdx
    0x246d2cc: mov    rbx,rdi
    0x246d2cf: lea    r15,[rsp+0x8]
    0x246d2d4: mov    rdi,r15
    0x246d2d7: call   1ee7630 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllProjectsProduction>::Allocator()@plt>
    0x246d2dc: lea    rdi,[rsp+0x10]
    0x246d2e1: mov    rsi,r15
    0x246d2e4: call   1e031c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllProjectsProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustAllProjectsProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllProjectsProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllProjectsProduction> const&)@plt>
    0x246d2e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246d2ee: test   rdi,rdi
    0x246d2f1: je     246d316
    0x246d2f3: mov    rsi,r14
    0x246d2f6: call   1f9e270 <GameEffects::Effects::AdjustAllProjectsProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246d2fb: mov    rax,QWORD PTR [rsp+0x10]
    0x246d300: mov    QWORD PTR [rbx],rax
    0x246d303: mov    rax,QWORD PTR [rsp+0x18]
    0x246d308: mov    QWORD PTR [rbx+0x8],rax
    0x246d30c: xorps  xmm0,xmm0
    0x246d30f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246d314: jmp    246d31c
    0x246d316: xorps  xmm0,xmm0
    0x246d319: movups XMMWORD PTR [rbx],xmm0
    0x246d31c: lea    rdi,[rsp+0x10]
    0x246d321: call   1f49f70 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllProjectsProduction>::~shared_ptr()@plt>
    0x246d326: lea    rdi,[rsp+0x8]
    0x246d32b: call   1f2b690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllProjectsProduction>::~Allocator()@plt>
    0x246d330: mov    rax,rbx
    0x246d333: add    rsp,0x20
    0x246d337: pop    rbx
    0x246d338: pop    r14
    0x246d33a: pop    r15
    0x246d33c: ret
    0x246d33d: mov    rbx,rax
    0x246d340: lea    rdi,[rsp+0x10]
    0x246d345: call   1f49f70 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllProjectsProduction>::~shared_ptr()@plt>
    0x246d34a: jmp    246d34f
    0x246d34c: mov    rbx,rax
    0x246d34f: lea    rdi,[rsp+0x8]
    0x246d354: call   1f2b690 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllProjectsProduction>::~Allocator()@plt>
    0x246d359: mov    rdi,rbx
    0x246d35c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246d2c0";
}
// XP2 pending 0x246d370
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246d370: xor    eax,eax
    0x246d372: cmp    QWORD PTR [rsi],0x0
    0x246d376: sete   al
    0x246d379: lea    eax,[rax+rax*4]
    0x246d37c: ret
    */
    throw "TODO: reconstruct 0x246d370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>
// XP2 pending 0x2574240
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::EffectFactory() {
    /* XP2 assembly
    0x2574240: push   r14
    0x2574242: push   rbx
    0x2574243: push   rax
    0x2574244: mov    rbx,rdi
    0x2574247: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257424c: mov    rax,QWORD PTR [rip+0x15ad80d]        # 3b21a60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>+0x90278>
    0x2574253: add    rax,0x10
    0x2574257: mov    QWORD PTR [rbx],rax
    0x257425a: lea    rdi,[rip+0x929ab4]        # 2e9dd15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85e5>
    0x2574261: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2574266: mov    DWORD PTR [rbx+0x8],eax
    0x2574269: add    rsp,0x8
    0x257426d: pop    rbx
    0x257426e: pop    r14
    0x2574270: ret
    0x2574271: mov    r14,rax
    0x2574274: mov    rdi,rbx
    0x2574277: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257427c: mov    rdi,r14
    0x257427f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2574240";
}
// XP2 pending 0x2574360
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2574360: push   rbx
    0x2574361: mov    rbx,rdi
    0x2574364: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2574369: mov    rdi,rbx
    0x257436c: pop    rbx
    0x257436d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2574360";
}
// XP2 pending 0x2574380
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2574380: mov    eax,DWORD PTR [rdi+0x8]
    0x2574383: ret
    */
    throw "TODO: reconstruct 0x2574380";
}
// XP2 pending 0x2574390
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2574390: lea    rax,[rip+0x92997e]        # 2e9dd15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85e5>
    0x2574397: ret
    */
    throw "TODO: reconstruct 0x2574390";
}
// XP2 pending 0x25743a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25743a0: ret
    */
    throw "TODO: reconstruct 0x25743a0";
}
// XP2 pending 0x25743b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25743b0: mov    al,0x1
    0x25743b2: ret
    */
    throw "TODO: reconstruct 0x25743b0";
}
// XP2 pending 0x25743c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25743c0: push   r15
    0x25743c2: push   r14
    0x25743c4: push   rbx
    0x25743c5: sub    rsp,0x20
    0x25743c9: mov    r14,rdx
    0x25743cc: mov    rbx,rdi
    0x25743cf: lea    r15,[rsp+0x8]
    0x25743d4: mov    rdi,r15
    0x25743d7: call   1ea13e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitProductionModifier>::Allocator()@plt>
    0x25743dc: lea    rdi,[rsp+0x10]
    0x25743e1: mov    rsi,r15
    0x25743e4: call   1e1e8c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitProductionModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitProductionModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitProductionModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitProductionModifier> const&)@plt>
    0x25743e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25743ee: test   rdi,rdi
    0x25743f1: je     2574416
    0x25743f3: mov    rsi,r14
    0x25743f6: call   1f9d5c0 <GameEffects::Effects::AdjustAllUnitProductionModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25743fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2574400: mov    QWORD PTR [rbx],rax
    0x2574403: mov    rax,QWORD PTR [rsp+0x18]
    0x2574408: mov    QWORD PTR [rbx+0x8],rax
    0x257440c: xorps  xmm0,xmm0
    0x257440f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2574414: jmp    257441c
    0x2574416: xorps  xmm0,xmm0
    0x2574419: movups XMMWORD PTR [rbx],xmm0
    0x257441c: lea    rdi,[rsp+0x10]
    0x2574421: call   1f3a1e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitProductionModifier>::~shared_ptr()@plt>
    0x2574426: lea    rdi,[rsp+0x8]
    0x257442b: call   1fad160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitProductionModifier>::~Allocator()@plt>
    0x2574430: mov    rax,rbx
    0x2574433: add    rsp,0x20
    0x2574437: pop    rbx
    0x2574438: pop    r14
    0x257443a: pop    r15
    0x257443c: ret
    0x257443d: mov    rbx,rax
    0x2574440: lea    rdi,[rsp+0x10]
    0x2574445: call   1f3a1e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitProductionModifier>::~shared_ptr()@plt>
    0x257444a: jmp    257444f
    0x257444c: mov    rbx,rax
    0x257444f: lea    rdi,[rsp+0x8]
    0x2574454: call   1fad160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitProductionModifier>::~Allocator()@plt>
    0x2574459: mov    rdi,rbx
    0x257445c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25743c0";
}
// XP2 pending 0x2574470
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitProductionModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2574470: xor    eax,eax
    0x2574472: cmp    QWORD PTR [rsi],0x0
    0x2574476: sete   al
    0x2574479: lea    eax,[rax+rax*4]
    0x257447c: ret
    */
    throw "TODO: reconstruct 0x2574470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>
// XP2 pending 0x25e4a10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x25e4a10: push   r14
    0x25e4a12: push   rbx
    0x25e4a13: push   rax
    0x25e4a14: mov    rbx,rdi
    0x25e4a17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e4a1c: mov    rax,QWORD PTR [rip+0x15372e5]        # 3b1bd08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>+0x7e450>
    0x25e4a23: add    rax,0x10
    0x25e4a27: mov    QWORD PTR [rbx],rax
    0x25e4a2a: lea    rdi,[rip+0x82ea5d]        # 2e1348e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19de>
    0x25e4a31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e4a36: mov    DWORD PTR [rbx+0x8],eax
    0x25e4a39: add    rsp,0x8
    0x25e4a3d: pop    rbx
    0x25e4a3e: pop    r14
    0x25e4a40: ret
    0x25e4a41: mov    r14,rax
    0x25e4a44: mov    rdi,rbx
    0x25e4a47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e4a4c: mov    rdi,r14
    0x25e4a4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e4a10";
}
// XP2 pending 0x25e4b30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x25e4b30: push   rbx
    0x25e4b31: mov    rbx,rdi
    0x25e4b34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e4b39: mov    rdi,rbx
    0x25e4b3c: pop    rbx
    0x25e4b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e4b30";
}
// XP2 pending 0x25e4b50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x25e4b50: mov    eax,DWORD PTR [rdi+0x8]
    0x25e4b53: ret
    */
    throw "TODO: reconstruct 0x25e4b50";
}
// XP2 pending 0x25e4b60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x25e4b60: lea    rax,[rip+0x82e927]        # 2e1348e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19de>
    0x25e4b67: ret
    */
    throw "TODO: reconstruct 0x25e4b60";
}
// XP2 pending 0x25e4b70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e4b70: ret
    */
    throw "TODO: reconstruct 0x25e4b70";
}
// XP2 pending 0x25e4b80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e4b80: mov    al,0x1
    0x25e4b82: ret
    */
    throw "TODO: reconstruct 0x25e4b80";
}
// XP2 pending 0x25e4b90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e4b90: push   r15
    0x25e4b92: push   r14
    0x25e4b94: push   rbx
    0x25e4b95: sub    rsp,0x20
    0x25e4b99: mov    r14,rdx
    0x25e4b9c: mov    rbx,rdi
    0x25e4b9f: lea    r15,[rsp+0x8]
    0x25e4ba4: mov    rdi,r15
    0x25e4ba7: call   1f83120 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::Allocator()@plt>
    0x25e4bac: lea    rdi,[rsp+0x10]
    0x25e4bb1: mov    rsi,r15
    0x25e4bb4: call   1ebfbf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitsPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitsPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitsPurchaseCost> const&)@plt>
    0x25e4bb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e4bbe: test   rdi,rdi
    0x25e4bc1: je     25e4be6
    0x25e4bc3: mov    rsi,r14
    0x25e4bc6: call   1e28780 <GameEffects::Effects::AdjustAllUnitsPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e4bcb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e4bd0: mov    QWORD PTR [rbx],rax
    0x25e4bd3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e4bd8: mov    QWORD PTR [rbx+0x8],rax
    0x25e4bdc: xorps  xmm0,xmm0
    0x25e4bdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e4be4: jmp    25e4bec
    0x25e4be6: xorps  xmm0,xmm0
    0x25e4be9: movups XMMWORD PTR [rbx],xmm0
    0x25e4bec: lea    rdi,[rsp+0x10]
    0x25e4bf1: call   1e9b390 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::~shared_ptr()@plt>
    0x25e4bf6: lea    rdi,[rsp+0x8]
    0x25e4bfb: call   1f11970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::~Allocator()@plt>
    0x25e4c00: mov    rax,rbx
    0x25e4c03: add    rsp,0x20
    0x25e4c07: pop    rbx
    0x25e4c08: pop    r14
    0x25e4c0a: pop    r15
    0x25e4c0c: ret
    0x25e4c0d: mov    rbx,rax
    0x25e4c10: lea    rdi,[rsp+0x10]
    0x25e4c15: call   1e9b390 <std::__1::shared_ptr<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::~shared_ptr()@plt>
    0x25e4c1a: jmp    25e4c1f
    0x25e4c1c: mov    rbx,rax
    0x25e4c1f: lea    rdi,[rsp+0x8]
    0x25e4c24: call   1f11970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::~Allocator()@plt>
    0x25e4c29: mov    rdi,rbx
    0x25e4c2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e4b90";
}
// XP2 pending 0x25e4c40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllUnitsPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e4c40: xor    eax,eax
    0x25e4c42: cmp    QWORD PTR [rsi],0x0
    0x25e4c46: sete   al
    0x25e4c49: lea    eax,[rax+rax*4]
    0x25e4c4c: ret
    */
    throw "TODO: reconstruct 0x25e4c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>
// XP2 pending 0x25747a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::EffectFactory() {
    /* XP2 assembly
    0x25747a0: push   r14
    0x25747a2: push   rbx
    0x25747a3: push   rax
    0x25747a4: mov    rbx,rdi
    0x25747a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25747ac: mov    rax,QWORD PTR [rip+0x15a7af5]        # 3b1c2a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>+0x8aa00>
    0x25747b3: add    rax,0x10
    0x25747b7: mov    QWORD PTR [rbx],rax
    0x25747ba: lea    rdi,[rip+0x89ee38]        # 2e135f9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b49>
    0x25747c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25747c6: mov    DWORD PTR [rbx+0x8],eax
    0x25747c9: add    rsp,0x8
    0x25747cd: pop    rbx
    0x25747ce: pop    r14
    0x25747d0: ret
    0x25747d1: mov    r14,rax
    0x25747d4: mov    rdi,rbx
    0x25747d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25747dc: mov    rdi,r14
    0x25747df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25747a0";
}
// XP2 pending 0x25748c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::~EffectFactory() {
    /* XP2 assembly
    0x25748c0: push   rbx
    0x25748c1: mov    rbx,rdi
    0x25748c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25748c9: mov    rdi,rbx
    0x25748cc: pop    rbx
    0x25748cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25748c0";
}
// XP2 pending 0x25748e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25748e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25748e3: ret
    */
    throw "TODO: reconstruct 0x25748e0";
}
// XP2 pending 0x25748f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25748f0: lea    rax,[rip+0x89ed02]        # 2e135f9 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b49>
    0x25748f7: ret
    */
    throw "TODO: reconstruct 0x25748f0";
}
// XP2 pending 0x2574900
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2574900: ret
    */
    throw "TODO: reconstruct 0x2574900";
}
// XP2 pending 0x2574910
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2574910: mov    al,0x1
    0x2574912: ret
    */
    throw "TODO: reconstruct 0x2574910";
}
// XP2 pending 0x2574920
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2574920: push   r15
    0x2574922: push   r14
    0x2574924: push   rbx
    0x2574925: sub    rsp,0x20
    0x2574929: mov    r14,rdx
    0x257492c: mov    rbx,rdi
    0x257492f: lea    r15,[rsp+0x8]
    0x2574934: mov    rdi,r15
    0x2574937: call   1e677e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::Allocator()@plt>
    0x257493c: lea    rdi,[rsp+0x10]
    0x2574941: mov    rsi,r15
    0x2574944: call   1eac060 <std::__1::shared_ptr<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier> const&)@plt>
    0x2574949: mov    rdi,QWORD PTR [rsp+0x10]
    0x257494e: test   rdi,rdi
    0x2574951: je     2574976
    0x2574953: mov    rsi,r14
    0x2574956: call   1f8d0c0 <GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257495b: mov    rax,QWORD PTR [rsp+0x10]
    0x2574960: mov    QWORD PTR [rbx],rax
    0x2574963: mov    rax,QWORD PTR [rsp+0x18]
    0x2574968: mov    QWORD PTR [rbx+0x8],rax
    0x257496c: xorps  xmm0,xmm0
    0x257496f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2574974: jmp    257497c
    0x2574976: xorps  xmm0,xmm0
    0x2574979: movups XMMWORD PTR [rbx],xmm0
    0x257497c: lea    rdi,[rsp+0x10]
    0x2574981: call   1f788a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::~shared_ptr()@plt>
    0x2574986: lea    rdi,[rsp+0x8]
    0x257498b: call   1e35a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::~Allocator()@plt>
    0x2574990: mov    rax,rbx
    0x2574993: add    rsp,0x20
    0x2574997: pop    rbx
    0x2574998: pop    r14
    0x257499a: pop    r15
    0x257499c: ret
    0x257499d: mov    rbx,rax
    0x25749a0: lea    rdi,[rsp+0x10]
    0x25749a5: call   1f788a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::~shared_ptr()@plt>
    0x25749aa: jmp    25749af
    0x25749ac: mov    rbx,rax
    0x25749af: lea    rdi,[rsp+0x8]
    0x25749b4: call   1e35a30 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::~Allocator()@plt>
    0x25749b9: mov    rdi,rbx
    0x25749bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2574920";
}
// XP2 pending 0x25749d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25749d0: xor    eax,eax
    0x25749d2: cmp    QWORD PTR [rsi],0x0
    0x25749d6: sete   al
    0x25749d9: lea    eax,[rax+rax*4]
    0x25749dc: ret
    */
    throw "TODO: reconstruct 0x25749d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>
// XP2 pending 0x25e4fa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::EffectFactory() {
    /* XP2 assembly
    0x25e4fa0: push   r14
    0x25e4fa2: push   rbx
    0x25e4fa3: push   rax
    0x25e4fa4: mov    rbx,rdi
    0x25e4fa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e4fac: mov    rax,QWORD PTR [rip+0x152b84d]        # 3b10800 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>+0x72e88>
    0x25e4fb3: add    rax,0x10
    0x25e4fb7: mov    QWORD PTR [rbx],rax
    0x25e4fba: lea    rdi,[rip+0x8bd0f8]        # 2ea20b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc989>
    0x25e4fc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e4fc6: mov    DWORD PTR [rbx+0x8],eax
    0x25e4fc9: add    rsp,0x8
    0x25e4fcd: pop    rbx
    0x25e4fce: pop    r14
    0x25e4fd0: ret
    0x25e4fd1: mov    r14,rax
    0x25e4fd4: mov    rdi,rbx
    0x25e4fd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e4fdc: mov    rdi,r14
    0x25e4fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e4fa0";
}
// XP2 pending 0x25e50c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25e50c0: push   rbx
    0x25e50c1: mov    rbx,rdi
    0x25e50c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e50c9: mov    rdi,rbx
    0x25e50cc: pop    rbx
    0x25e50cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e50c0";
}
// XP2 pending 0x25e50e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25e50e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e50e3: ret
    */
    throw "TODO: reconstruct 0x25e50e0";
}
// XP2 pending 0x25e50f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25e50f0: lea    rax,[rip+0x8bcfc2]        # 2ea20b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc989>
    0x25e50f7: ret
    */
    throw "TODO: reconstruct 0x25e50f0";
}
// XP2 pending 0x25e5100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e5100: ret
    */
    throw "TODO: reconstruct 0x25e5100";
}
// XP2 pending 0x25e5110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e5110: mov    al,0x1
    0x25e5112: ret
    */
    throw "TODO: reconstruct 0x25e5110";
}
// XP2 pending 0x25e5120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e5120: push   r15
    0x25e5122: push   r14
    0x25e5124: push   rbx
    0x25e5125: sub    rsp,0x20
    0x25e5129: mov    r14,rdx
    0x25e512c: mov    rbx,rdi
    0x25e512f: lea    r15,[rsp+0x8]
    0x25e5134: mov    rdi,r15
    0x25e5137: call   1ec0bf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::Allocator()@plt>
    0x25e513c: lea    rdi,[rsp+0x10]
    0x25e5141: mov    rsi,r15
    0x25e5144: call   1e42d20 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneCondemnsFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneCondemnsFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneCondemnsFavor> const&)@plt>
    0x25e5149: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e514e: test   rdi,rdi
    0x25e5151: je     25e5176
    0x25e5153: mov    rsi,r14
    0x25e5156: call   1fac7c0 <GameEffects::Effects::AdjustAnyoneCondemnsFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e515b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e5160: mov    QWORD PTR [rbx],rax
    0x25e5163: mov    rax,QWORD PTR [rsp+0x18]
    0x25e5168: mov    QWORD PTR [rbx+0x8],rax
    0x25e516c: xorps  xmm0,xmm0
    0x25e516f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e5174: jmp    25e517c
    0x25e5176: xorps  xmm0,xmm0
    0x25e5179: movups XMMWORD PTR [rbx],xmm0
    0x25e517c: lea    rdi,[rsp+0x10]
    0x25e5181: call   1e5b7d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::~shared_ptr()@plt>
    0x25e5186: lea    rdi,[rsp+0x8]
    0x25e518b: call   1f50070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::~Allocator()@plt>
    0x25e5190: mov    rax,rbx
    0x25e5193: add    rsp,0x20
    0x25e5197: pop    rbx
    0x25e5198: pop    r14
    0x25e519a: pop    r15
    0x25e519c: ret
    0x25e519d: mov    rbx,rax
    0x25e51a0: lea    rdi,[rsp+0x10]
    0x25e51a5: call   1e5b7d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::~shared_ptr()@plt>
    0x25e51aa: jmp    25e51af
    0x25e51ac: mov    rbx,rax
    0x25e51af: lea    rdi,[rsp+0x8]
    0x25e51b4: call   1f50070 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::~Allocator()@plt>
    0x25e51b9: mov    rdi,rbx
    0x25e51bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5120";
}
// XP2 pending 0x25e51d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e51d0: xor    eax,eax
    0x25e51d2: cmp    QWORD PTR [rsi],0x0
    0x25e51d6: sete   al
    0x25e51d9: lea    eax,[rax+rax*4]
    0x25e51dc: ret
    */
    throw "TODO: reconstruct 0x25e51d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>
// XP2 pending 0x25e5500
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::EffectFactory() {
    /* XP2 assembly
    0x25e5500: push   r14
    0x25e5502: push   rbx
    0x25e5503: push   rax
    0x25e5504: mov    rbx,rdi
    0x25e5507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e550c: mov    rax,QWORD PTR [rip+0x152736d]        # 3b0c880 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>+0x6ee48>
    0x25e5513: add    rax,0x10
    0x25e5517: mov    QWORD PTR [rbx],rax
    0x25e551a: lea    rdi,[rip+0x8bcbc5]        # 2ea20e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9b6>
    0x25e5521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e5526: mov    DWORD PTR [rbx+0x8],eax
    0x25e5529: add    rsp,0x8
    0x25e552d: pop    rbx
    0x25e552e: pop    r14
    0x25e5530: ret
    0x25e5531: mov    r14,rax
    0x25e5534: mov    rdi,rbx
    0x25e5537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e553c: mov    rdi,r14
    0x25e553f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5500";
}
// XP2 pending 0x25e5620
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25e5620: push   rbx
    0x25e5621: mov    rbx,rdi
    0x25e5624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e5629: mov    rdi,rbx
    0x25e562c: pop    rbx
    0x25e562d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e5620";
}
// XP2 pending 0x25e5640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25e5640: mov    eax,DWORD PTR [rdi+0x8]
    0x25e5643: ret
    */
    throw "TODO: reconstruct 0x25e5640";
}
// XP2 pending 0x25e5650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25e5650: lea    rax,[rip+0x8bca8f]        # 2ea20e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9b6>
    0x25e5657: ret
    */
    throw "TODO: reconstruct 0x25e5650";
}
// XP2 pending 0x25e5660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e5660: ret
    */
    throw "TODO: reconstruct 0x25e5660";
}
// XP2 pending 0x25e5670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e5670: mov    al,0x1
    0x25e5672: ret
    */
    throw "TODO: reconstruct 0x25e5670";
}
// XP2 pending 0x25e5680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e5680: push   r15
    0x25e5682: push   r14
    0x25e5684: push   rbx
    0x25e5685: sub    rsp,0x20
    0x25e5689: mov    r14,rdx
    0x25e568c: mov    rbx,rdi
    0x25e568f: lea    r15,[rsp+0x8]
    0x25e5694: mov    rdi,r15
    0x25e5697: call   1e4c200 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyonePlunderFavor>::Allocator()@plt>
    0x25e569c: lea    rdi,[rsp+0x10]
    0x25e56a1: mov    rsi,r15
    0x25e56a4: call   1ec7200 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyonePlunderFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustAnyonePlunderFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyonePlunderFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyonePlunderFavor> const&)@plt>
    0x25e56a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e56ae: test   rdi,rdi
    0x25e56b1: je     25e56d6
    0x25e56b3: mov    rsi,r14
    0x25e56b6: call   1e3e880 <GameEffects::Effects::AdjustAnyonePlunderFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e56bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e56c0: mov    QWORD PTR [rbx],rax
    0x25e56c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e56c8: mov    QWORD PTR [rbx+0x8],rax
    0x25e56cc: xorps  xmm0,xmm0
    0x25e56cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e56d4: jmp    25e56dc
    0x25e56d6: xorps  xmm0,xmm0
    0x25e56d9: movups XMMWORD PTR [rbx],xmm0
    0x25e56dc: lea    rdi,[rsp+0x10]
    0x25e56e1: call   1e7fe50 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyonePlunderFavor>::~shared_ptr()@plt>
    0x25e56e6: lea    rdi,[rsp+0x8]
    0x25e56eb: call   1f96290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyonePlunderFavor>::~Allocator()@plt>
    0x25e56f0: mov    rax,rbx
    0x25e56f3: add    rsp,0x20
    0x25e56f7: pop    rbx
    0x25e56f8: pop    r14
    0x25e56fa: pop    r15
    0x25e56fc: ret
    0x25e56fd: mov    rbx,rax
    0x25e5700: lea    rdi,[rsp+0x10]
    0x25e5705: call   1e7fe50 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyonePlunderFavor>::~shared_ptr()@plt>
    0x25e570a: jmp    25e570f
    0x25e570c: mov    rbx,rax
    0x25e570f: lea    rdi,[rsp+0x8]
    0x25e5714: call   1f96290 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyonePlunderFavor>::~Allocator()@plt>
    0x25e5719: mov    rdi,rbx
    0x25e571c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5680";
}
// XP2 pending 0x25e5730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyonePlunderFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e5730: xor    eax,eax
    0x25e5732: cmp    QWORD PTR [rsi],0x0
    0x25e5736: sete   al
    0x25e5739: lea    eax,[rax+rax*4]
    0x25e573c: ret
    */
    throw "TODO: reconstruct 0x25e5730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>
// XP2 pending 0x25e5a60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::EffectFactory() {
    /* XP2 assembly
    0x25e5a60: push   r14
    0x25e5a62: push   rbx
    0x25e5a63: push   rax
    0x25e5a64: mov    rbx,rdi
    0x25e5a67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e5a6c: mov    rax,QWORD PTR [rip+0x152a86d]        # 3b102e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>+0x727e8>
    0x25e5a73: add    rax,0x10
    0x25e5a77: mov    QWORD PTR [rbx],rax
    0x25e5a7a: lea    rdi,[rip+0x82cd9a]        # 2e1281b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd6b>
    0x25e5a81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e5a86: mov    DWORD PTR [rbx+0x8],eax
    0x25e5a89: add    rsp,0x8
    0x25e5a8d: pop    rbx
    0x25e5a8e: pop    r14
    0x25e5a90: ret
    0x25e5a91: mov    r14,rax
    0x25e5a94: mov    rdi,rbx
    0x25e5a97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e5a9c: mov    rdi,r14
    0x25e5a9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5a60";
}
// XP2 pending 0x25e5b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::~EffectFactory() {
    /* XP2 assembly
    0x25e5b80: push   rbx
    0x25e5b81: mov    rbx,rdi
    0x25e5b84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e5b89: mov    rdi,rbx
    0x25e5b8c: pop    rbx
    0x25e5b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e5b80";
}
// XP2 pending 0x25e5ba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::GetTypeId() const {
    /* XP2 assembly
    0x25e5ba0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e5ba3: ret
    */
    throw "TODO: reconstruct 0x25e5ba0";
}
// XP2 pending 0x25e5bb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::GetTypeName() const {
    /* XP2 assembly
    0x25e5bb0: lea    rax,[rip+0x82cc64]        # 2e1281b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd6b>
    0x25e5bb7: ret
    */
    throw "TODO: reconstruct 0x25e5bb0";
}
// XP2 pending 0x25e5bc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e5bc0: ret
    */
    throw "TODO: reconstruct 0x25e5bc0";
}
// XP2 pending 0x25e5bd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e5bd0: mov    al,0x1
    0x25e5bd2: ret
    */
    throw "TODO: reconstruct 0x25e5bd0";
}
// XP2 pending 0x25e5be0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e5be0: push   r15
    0x25e5be2: push   r14
    0x25e5be4: push   rbx
    0x25e5be5: sub    rsp,0x20
    0x25e5be9: mov    r14,rdx
    0x25e5bec: mov    rbx,rdi
    0x25e5bef: lea    r15,[rsp+0x8]
    0x25e5bf4: mov    rdi,r15
    0x25e5bf7: call   1e60d40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneTradeToFavor>::Allocator()@plt>
    0x25e5bfc: lea    rdi,[rsp+0x10]
    0x25e5c01: mov    rsi,r15
    0x25e5c04: call   1e5c400 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneTradeToFavor> std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneTradeToFavor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneTradeToFavor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneTradeToFavor> const&)@plt>
    0x25e5c09: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e5c0e: test   rdi,rdi
    0x25e5c11: je     25e5c36
    0x25e5c13: mov    rsi,r14
    0x25e5c16: call   1f30770 <GameEffects::Effects::AdjustAnyoneTradeToFavor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e5c1b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e5c20: mov    QWORD PTR [rbx],rax
    0x25e5c23: mov    rax,QWORD PTR [rsp+0x18]
    0x25e5c28: mov    QWORD PTR [rbx+0x8],rax
    0x25e5c2c: xorps  xmm0,xmm0
    0x25e5c2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e5c34: jmp    25e5c3c
    0x25e5c36: xorps  xmm0,xmm0
    0x25e5c39: movups XMMWORD PTR [rbx],xmm0
    0x25e5c3c: lea    rdi,[rsp+0x10]
    0x25e5c41: call   1f58520 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneTradeToFavor>::~shared_ptr()@plt>
    0x25e5c46: lea    rdi,[rsp+0x8]
    0x25e5c4b: call   1e49570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneTradeToFavor>::~Allocator()@plt>
    0x25e5c50: mov    rax,rbx
    0x25e5c53: add    rsp,0x20
    0x25e5c57: pop    rbx
    0x25e5c58: pop    r14
    0x25e5c5a: pop    r15
    0x25e5c5c: ret
    0x25e5c5d: mov    rbx,rax
    0x25e5c60: lea    rdi,[rsp+0x10]
    0x25e5c65: call   1f58520 <std::__1::shared_ptr<GameEffects::Effects::AdjustAnyoneTradeToFavor>::~shared_ptr()@plt>
    0x25e5c6a: jmp    25e5c6f
    0x25e5c6c: mov    rbx,rax
    0x25e5c6f: lea    rdi,[rsp+0x8]
    0x25e5c74: call   1e49570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAnyoneTradeToFavor>::~Allocator()@plt>
    0x25e5c79: mov    rdi,rbx
    0x25e5c7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5be0";
}
// XP2 pending 0x25e5c90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e5c90: xor    eax,eax
    0x25e5c92: cmp    QWORD PTR [rsi],0x0
    0x25e5c96: sete   al
    0x25e5c99: lea    eax,[rax+rax*4]
    0x25e5c9c: ret
    */
    throw "TODO: reconstruct 0x25e5c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>
// XP2 pending 0x2574d00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::EffectFactory() {
    /* XP2 assembly
    0x2574d00: push   r14
    0x2574d02: push   rbx
    0x2574d03: push   rax
    0x2574d04: mov    rbx,rdi
    0x2574d07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2574d0c: mov    rax,QWORD PTR [rip+0x159508d]        # 3b09da0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>+0x78438>
    0x2574d13: add    rax,0x10
    0x2574d17: mov    QWORD PTR [rbx],rax
    0x2574d1a: lea    rdi,[rip+0x92901f]        # 2e9dd40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8610>
    0x2574d21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2574d26: mov    DWORD PTR [rbx+0x8],eax
    0x2574d29: add    rsp,0x8
    0x2574d2d: pop    rbx
    0x2574d2e: pop    r14
    0x2574d30: ret
    0x2574d31: mov    r14,rax
    0x2574d34: mov    rdi,rbx
    0x2574d37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2574d3c: mov    rdi,r14
    0x2574d3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2574d00";
}
// XP2 pending 0x2574e20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2574e20: push   rbx
    0x2574e21: mov    rbx,rdi
    0x2574e24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2574e29: mov    rdi,rbx
    0x2574e2c: pop    rbx
    0x2574e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2574e20";
}
// XP2 pending 0x2574e40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::GetTypeId() const {
    /* XP2 assembly
    0x2574e40: mov    eax,DWORD PTR [rdi+0x8]
    0x2574e43: ret
    */
    throw "TODO: reconstruct 0x2574e40";
}
// XP2 pending 0x2574e50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::GetTypeName() const {
    /* XP2 assembly
    0x2574e50: lea    rax,[rip+0x928ee9]        # 2e9dd40 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8610>
    0x2574e57: ret
    */
    throw "TODO: reconstruct 0x2574e50";
}
// XP2 pending 0x2574e60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2574e60: ret
    */
    throw "TODO: reconstruct 0x2574e60";
}
// XP2 pending 0x2574e70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2574e70: mov    al,0x1
    0x2574e72: ret
    */
    throw "TODO: reconstruct 0x2574e70";
}
// XP2 pending 0x2574e80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2574e80: push   r15
    0x2574e82: push   r14
    0x2574e84: push   rbx
    0x2574e85: sub    rsp,0x20
    0x2574e89: mov    r14,rdx
    0x2574e8c: mov    rbx,rdi
    0x2574e8f: lea    r15,[rsp+0x8]
    0x2574e94: mov    rdi,r15
    0x2574e97: call   1f84800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAttackerStrengthModifier>::Allocator()@plt>
    0x2574e9c: lea    rdi,[rsp+0x10]
    0x2574ea1: mov    rsi,r15
    0x2574ea4: call   1f95c80 <std::__1::shared_ptr<GameEffects::Effects::AdjustAttackerStrengthModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustAttackerStrengthModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAttackerStrengthModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAttackerStrengthModifier> const&)@plt>
    0x2574ea9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2574eae: test   rdi,rdi
    0x2574eb1: je     2574ed6
    0x2574eb3: mov    rsi,r14
    0x2574eb6: call   1eb70a0 <GameEffects::Effects::AdjustAttackerStrengthModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2574ebb: mov    rax,QWORD PTR [rsp+0x10]
    0x2574ec0: mov    QWORD PTR [rbx],rax
    0x2574ec3: mov    rax,QWORD PTR [rsp+0x18]
    0x2574ec8: mov    QWORD PTR [rbx+0x8],rax
    0x2574ecc: xorps  xmm0,xmm0
    0x2574ecf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2574ed4: jmp    2574edc
    0x2574ed6: xorps  xmm0,xmm0
    0x2574ed9: movups XMMWORD PTR [rbx],xmm0
    0x2574edc: lea    rdi,[rsp+0x10]
    0x2574ee1: call   1eef7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAttackerStrengthModifier>::~shared_ptr()@plt>
    0x2574ee6: lea    rdi,[rsp+0x8]
    0x2574eeb: call   1fb5160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAttackerStrengthModifier>::~Allocator()@plt>
    0x2574ef0: mov    rax,rbx
    0x2574ef3: add    rsp,0x20
    0x2574ef7: pop    rbx
    0x2574ef8: pop    r14
    0x2574efa: pop    r15
    0x2574efc: ret
    0x2574efd: mov    rbx,rax
    0x2574f00: lea    rdi,[rsp+0x10]
    0x2574f05: call   1eef7f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustAttackerStrengthModifier>::~shared_ptr()@plt>
    0x2574f0a: jmp    2574f0f
    0x2574f0c: mov    rbx,rax
    0x2574f0f: lea    rdi,[rsp+0x8]
    0x2574f14: call   1fb5160 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAttackerStrengthModifier>::~Allocator()@plt>
    0x2574f19: mov    rdi,rbx
    0x2574f1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2574e80";
}
// XP2 pending 0x2574f30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAttackerStrengthModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2574f30: xor    eax,eax
    0x2574f32: cmp    QWORD PTR [rsi],0x0
    0x2574f36: sete   al
    0x2574f39: lea    eax,[rax+rax*4]
    0x2574f3c: ret
    */
    throw "TODO: reconstruct 0x2574f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>
// XP2 pending 0x25e5fc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::EffectFactory() {
    /* XP2 assembly
    0x25e5fc0: push   r14
    0x25e5fc2: push   rbx
    0x25e5fc3: push   rax
    0x25e5fc4: mov    rbx,rdi
    0x25e5fc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e5fcc: mov    rax,QWORD PTR [rip+0x15229b5]        # 3b08988 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>+0x6add0>
    0x25e5fd3: add    rax,0x10
    0x25e5fd7: mov    QWORD PTR [rbx],rax
    0x25e5fda: lea    rdi,[rip+0x8bc12f]        # 2ea2110 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9e0>
    0x25e5fe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e5fe6: mov    DWORD PTR [rbx+0x8],eax
    0x25e5fe9: add    rsp,0x8
    0x25e5fed: pop    rbx
    0x25e5fee: pop    r14
    0x25e5ff0: ret
    0x25e5ff1: mov    r14,rax
    0x25e5ff4: mov    rdi,rbx
    0x25e5ff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e5ffc: mov    rdi,r14
    0x25e5fff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e5fc0";
}
// XP2 pending 0x25e60e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::~EffectFactory() {
    /* XP2 assembly
    0x25e60e0: push   rbx
    0x25e60e1: mov    rbx,rdi
    0x25e60e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e60e9: mov    rdi,rbx
    0x25e60ec: pop    rbx
    0x25e60ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e60e0";
}
// XP2 pending 0x25e6100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::GetTypeId() const {
    /* XP2 assembly
    0x25e6100: mov    eax,DWORD PTR [rdi+0x8]
    0x25e6103: ret
    */
    throw "TODO: reconstruct 0x25e6100";
}
// XP2 pending 0x25e6110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::GetTypeName() const {
    /* XP2 assembly
    0x25e6110: lea    rax,[rip+0x8bbff9]        # 2ea2110 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9e0>
    0x25e6117: ret
    */
    throw "TODO: reconstruct 0x25e6110";
}
// XP2 pending 0x25e6120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e6120: ret
    */
    throw "TODO: reconstruct 0x25e6120";
}
// XP2 pending 0x25e6130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e6130: mov    al,0x1
    0x25e6132: ret
    */
    throw "TODO: reconstruct 0x25e6130";
}
// XP2 pending 0x25e6140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e6140: push   r15
    0x25e6142: push   r14
    0x25e6144: push   rbx
    0x25e6145: sub    rsp,0x20
    0x25e6149: mov    r14,rdx
    0x25e614c: mov    rbx,rdi
    0x25e614f: lea    r15,[rsp+0x8]
    0x25e6154: mov    rdi,r15
    0x25e6157: call   1f3abe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::Allocator()@plt>
    0x25e615c: lea    rdi,[rsp+0x10]
    0x25e6161: mov    rsi,r15
    0x25e6164: call   1e4a270 <std::__1::shared_ptr<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> std::__1::shared_ptr<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots> const&)@plt>
    0x25e6169: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e616e: test   rdi,rdi
    0x25e6171: je     25e6196
    0x25e6173: mov    rsi,r14
    0x25e6176: call   1e0ed50 <GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e617b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e6180: mov    QWORD PTR [rbx],rax
    0x25e6183: mov    rax,QWORD PTR [rsp+0x18]
    0x25e6188: mov    QWORD PTR [rbx+0x8],rax
    0x25e618c: xorps  xmm0,xmm0
    0x25e618f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e6194: jmp    25e619c
    0x25e6196: xorps  xmm0,xmm0
    0x25e6199: movups XMMWORD PTR [rbx],xmm0
    0x25e619c: lea    rdi,[rsp+0x10]
    0x25e61a1: call   1ec4e60 <std::__1::shared_ptr<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::~shared_ptr()@plt>
    0x25e61a6: lea    rdi,[rsp+0x8]
    0x25e61ab: call   1e37840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::~Allocator()@plt>
    0x25e61b0: mov    rax,rbx
    0x25e61b3: add    rsp,0x20
    0x25e61b7: pop    rbx
    0x25e61b8: pop    r14
    0x25e61ba: pop    r15
    0x25e61bc: ret
    0x25e61bd: mov    rbx,rax
    0x25e61c0: lea    rdi,[rsp+0x10]
    0x25e61c5: call   1ec4e60 <std::__1::shared_ptr<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::~shared_ptr()@plt>
    0x25e61ca: jmp    25e61cf
    0x25e61cc: mov    rbx,rax
    0x25e61cf: lea    rdi,[rsp+0x8]
    0x25e61d4: call   1e37840 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::~Allocator()@plt>
    0x25e61d9: mov    rdi,rbx
    0x25e61dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e6140";
}
// XP2 pending 0x25e61f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e61f0: xor    eax,eax
    0x25e61f2: cmp    QWORD PTR [rsi],0x0
    0x25e61f6: sete   al
    0x25e61f9: lea    eax,[rax+rax*4]
    0x25e61fc: ret
    */
    throw "TODO: reconstruct 0x25e61f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>
// XP2 pending 0x25e6520
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::EffectFactory() {
    /* XP2 assembly
    0x25e6520: push   r14
    0x25e6522: push   rbx
    0x25e6523: push   rax
    0x25e6524: mov    rbx,rdi
    0x25e6527: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e652c: mov    rax,QWORD PTR [rip+0x152f9b5]        # 3b15ee8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>+0x78270>
    0x25e6533: add    rax,0x10
    0x25e6537: mov    QWORD PTR [rbx],rax
    0x25e653a: lea    rdi,[rip+0x8bbc00]        # 2ea2141 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca11>
    0x25e6541: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e6546: mov    DWORD PTR [rbx+0x8],eax
    0x25e6549: add    rsp,0x8
    0x25e654d: pop    rbx
    0x25e654e: pop    r14
    0x25e6550: ret
    0x25e6551: mov    r14,rax
    0x25e6554: mov    rdi,rbx
    0x25e6557: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e655c: mov    rdi,r14
    0x25e655f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e6520";
}
// XP2 pending 0x25e6640
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::~EffectFactory() {
    /* XP2 assembly
    0x25e6640: push   rbx
    0x25e6641: mov    rbx,rdi
    0x25e6644: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e6649: mov    rdi,rbx
    0x25e664c: pop    rbx
    0x25e664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e6640";
}
// XP2 pending 0x25e6660
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::GetTypeId() const {
    /* XP2 assembly
    0x25e6660: mov    eax,DWORD PTR [rdi+0x8]
    0x25e6663: ret
    */
    throw "TODO: reconstruct 0x25e6660";
}
// XP2 pending 0x25e6670
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::GetTypeName() const {
    /* XP2 assembly
    0x25e6670: lea    rax,[rip+0x8bbaca]        # 2ea2141 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca11>
    0x25e6677: ret
    */
    throw "TODO: reconstruct 0x25e6670";
}
// XP2 pending 0x25e6680
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e6680: ret
    */
    throw "TODO: reconstruct 0x25e6680";
}
// XP2 pending 0x25e6690
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e6690: mov    al,0x1
    0x25e6692: ret
    */
    throw "TODO: reconstruct 0x25e6690";
}
// XP2 pending 0x25e66a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e66a0: push   r15
    0x25e66a2: push   r14
    0x25e66a4: push   rbx
    0x25e66a5: sub    rsp,0x20
    0x25e66a9: mov    r14,rdx
    0x25e66ac: mov    rbx,rdi
    0x25e66af: lea    r15,[rsp+0x8]
    0x25e66b4: mov    rdi,r15
    0x25e66b7: call   1ee61b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActions>::Allocator()@plt>
    0x25e66bc: lea    rdi,[rsp+0x10]
    0x25e66c1: mov    rsi,r15
    0x25e66c4: call   1ee2080 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActions> std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActions>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActions>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActions> const&)@plt>
    0x25e66c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e66ce: test   rdi,rdi
    0x25e66d1: je     25e66f6
    0x25e66d3: mov    rsi,r14
    0x25e66d6: call   1e50f70 <GameEffects::Effects::AdjustBannedDiplomaticActions::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e66db: mov    rax,QWORD PTR [rsp+0x10]
    0x25e66e0: mov    QWORD PTR [rbx],rax
    0x25e66e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e66e8: mov    QWORD PTR [rbx+0x8],rax
    0x25e66ec: xorps  xmm0,xmm0
    0x25e66ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e66f4: jmp    25e66fc
    0x25e66f6: xorps  xmm0,xmm0
    0x25e66f9: movups XMMWORD PTR [rbx],xmm0
    0x25e66fc: lea    rdi,[rsp+0x10]
    0x25e6701: call   1eeff80 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActions>::~shared_ptr()@plt>
    0x25e6706: lea    rdi,[rsp+0x8]
    0x25e670b: call   1eb8a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActions>::~Allocator()@plt>
    0x25e6710: mov    rax,rbx
    0x25e6713: add    rsp,0x20
    0x25e6717: pop    rbx
    0x25e6718: pop    r14
    0x25e671a: pop    r15
    0x25e671c: ret
    0x25e671d: mov    rbx,rax
    0x25e6720: lea    rdi,[rsp+0x10]
    0x25e6725: call   1eeff80 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActions>::~shared_ptr()@plt>
    0x25e672a: jmp    25e672f
    0x25e672c: mov    rbx,rax
    0x25e672f: lea    rdi,[rsp+0x8]
    0x25e6734: call   1eb8a40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActions>::~Allocator()@plt>
    0x25e6739: mov    rdi,rbx
    0x25e673c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e66a0";
}
// XP2 pending 0x25e6750
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActions>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e6750: xor    eax,eax
    0x25e6752: cmp    QWORD PTR [rsi],0x0
    0x25e6756: sete   al
    0x25e6759: lea    eax,[rax+rax*4]
    0x25e675c: ret
    */
    throw "TODO: reconstruct 0x25e6750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>
// XP2 pending 0x25e6a80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::EffectFactory() {
    /* XP2 assembly
    0x25e6a80: push   r14
    0x25e6a82: push   rbx
    0x25e6a83: push   rax
    0x25e6a84: mov    rbx,rdi
    0x25e6a87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e6a8c: mov    rax,QWORD PTR [rip+0x1539305]        # 3b1fd98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>+0x82060>
    0x25e6a93: add    rax,0x10
    0x25e6a97: mov    QWORD PTR [rbx],rax
    0x25e6a9a: lea    rdi,[rip+0x8bb6c8]        # 2ea2169 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca39>
    0x25e6aa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e6aa6: mov    DWORD PTR [rbx+0x8],eax
    0x25e6aa9: add    rsp,0x8
    0x25e6aad: pop    rbx
    0x25e6aae: pop    r14
    0x25e6ab0: ret
    0x25e6ab1: mov    r14,rax
    0x25e6ab4: mov    rdi,rbx
    0x25e6ab7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e6abc: mov    rdi,r14
    0x25e6abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e6a80";
}
// XP2 pending 0x25e6ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::~EffectFactory() {
    /* XP2 assembly
    0x25e6ba0: push   rbx
    0x25e6ba1: mov    rbx,rdi
    0x25e6ba4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e6ba9: mov    rdi,rbx
    0x25e6bac: pop    rbx
    0x25e6bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e6ba0";
}
// XP2 pending 0x25e6bc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::GetTypeId() const {
    /* XP2 assembly
    0x25e6bc0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e6bc3: ret
    */
    throw "TODO: reconstruct 0x25e6bc0";
}
// XP2 pending 0x25e6bd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::GetTypeName() const {
    /* XP2 assembly
    0x25e6bd0: lea    rax,[rip+0x8bb592]        # 2ea2169 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca39>
    0x25e6bd7: ret
    */
    throw "TODO: reconstruct 0x25e6bd0";
}
// XP2 pending 0x25e6be0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e6be0: ret
    */
    throw "TODO: reconstruct 0x25e6be0";
}
// XP2 pending 0x25e6bf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e6bf0: mov    al,0x1
    0x25e6bf2: ret
    */
    throw "TODO: reconstruct 0x25e6bf0";
}
// XP2 pending 0x25e6c00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e6c00: push   r15
    0x25e6c02: push   r14
    0x25e6c04: push   rbx
    0x25e6c05: sub    rsp,0x20
    0x25e6c09: mov    r14,rdx
    0x25e6c0c: mov    rbx,rdi
    0x25e6c0f: lea    r15,[rsp+0x8]
    0x25e6c14: mov    rdi,r15
    0x25e6c17: call   1f68d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::Allocator()@plt>
    0x25e6c1c: lea    rdi,[rsp+0x10]
    0x25e6c21: mov    rsi,r15
    0x25e6c24: call   1ee4120 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization> const&)@plt>
    0x25e6c29: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e6c2e: test   rdi,rdi
    0x25e6c31: je     25e6c56
    0x25e6c33: mov    rsi,r14
    0x25e6c36: call   1e8ca60 <GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e6c3b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e6c40: mov    QWORD PTR [rbx],rax
    0x25e6c43: mov    rax,QWORD PTR [rsp+0x18]
    0x25e6c48: mov    QWORD PTR [rbx+0x8],rax
    0x25e6c4c: xorps  xmm0,xmm0
    0x25e6c4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e6c54: jmp    25e6c5c
    0x25e6c56: xorps  xmm0,xmm0
    0x25e6c59: movups XMMWORD PTR [rbx],xmm0
    0x25e6c5c: lea    rdi,[rsp+0x10]
    0x25e6c61: call   1f4f3c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::~shared_ptr()@plt>
    0x25e6c66: lea    rdi,[rsp+0x8]
    0x25e6c6b: call   1f87e40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::~Allocator()@plt>
    0x25e6c70: mov    rax,rbx
    0x25e6c73: add    rsp,0x20
    0x25e6c77: pop    rbx
    0x25e6c78: pop    r14
    0x25e6c7a: pop    r15
    0x25e6c7c: ret
    0x25e6c7d: mov    rbx,rax
    0x25e6c80: lea    rdi,[rsp+0x10]
    0x25e6c85: call   1f4f3c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::~shared_ptr()@plt>
    0x25e6c8a: jmp    25e6c8f
    0x25e6c8c: mov    rbx,rax
    0x25e6c8f: lea    rdi,[rsp+0x8]
    0x25e6c94: call   1f87e40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::~Allocator()@plt>
    0x25e6c99: mov    rdi,rbx
    0x25e6c9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e6c00";
}
// XP2 pending 0x25e6cb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e6cb0: xor    eax,eax
    0x25e6cb2: cmp    QWORD PTR [rsi],0x0
    0x25e6cb6: sete   al
    0x25e6cb9: lea    eax,[rax+rax*4]
    0x25e6cbc: ret
    */
    throw "TODO: reconstruct 0x25e6cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>
// XP2 pending 0x25e6ff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::EffectFactory() {
    /* XP2 assembly
    0x25e6ff0: push   r14
    0x25e6ff2: push   rbx
    0x25e6ff3: push   rax
    0x25e6ff4: mov    rbx,rdi
    0x25e6ff7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e6ffc: mov    rax,QWORD PTR [rip+0x152d02d]        # 3b14030 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>+0x76238>
    0x25e7003: add    rax,0x10
    0x25e7007: mov    QWORD PTR [rbx],rax
    0x25e700a: lea    rdi,[rip+0x82b880]        # 2e12891 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xde1>
    0x25e7011: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e7016: mov    DWORD PTR [rbx+0x8],eax
    0x25e7019: add    rsp,0x8
    0x25e701d: pop    rbx
    0x25e701e: pop    r14
    0x25e7020: ret
    0x25e7021: mov    r14,rax
    0x25e7024: mov    rdi,rbx
    0x25e7027: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e702c: mov    rdi,r14
    0x25e702f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e6ff0";
}
// XP2 pending 0x25e7110
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::~EffectFactory() {
    /* XP2 assembly
    0x25e7110: push   rbx
    0x25e7111: mov    rbx,rdi
    0x25e7114: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e7119: mov    rdi,rbx
    0x25e711c: pop    rbx
    0x25e711d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e7110";
}
// XP2 pending 0x25e7130
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::GetTypeId() const {
    /* XP2 assembly
    0x25e7130: mov    eax,DWORD PTR [rdi+0x8]
    0x25e7133: ret
    */
    throw "TODO: reconstruct 0x25e7130";
}
// XP2 pending 0x25e7140
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::GetTypeName() const {
    /* XP2 assembly
    0x25e7140: lea    rax,[rip+0x82b74a]        # 2e12891 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xde1>
    0x25e7147: ret
    */
    throw "TODO: reconstruct 0x25e7140";
}
// XP2 pending 0x25e7150
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e7150: mov    rdi,rsi
    0x25e7153: jmp    1e5d3d0 <GameEffects::Effects::AdjustBlockEntryUnitType::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25e7150";
}
// XP2 pending 0x25e7160
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e7160: mov    al,0x1
    0x25e7162: ret
    */
    throw "TODO: reconstruct 0x25e7160";
}
// XP2 pending 0x25e7170
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e7170: push   r15
    0x25e7172: push   r14
    0x25e7174: push   rbx
    0x25e7175: sub    rsp,0x20
    0x25e7179: mov    r14,rdx
    0x25e717c: mov    rbx,rdi
    0x25e717f: lea    r15,[rsp+0x8]
    0x25e7184: mov    rdi,r15
    0x25e7187: call   1f41fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBlockEntryUnitType>::Allocator()@plt>
    0x25e718c: lea    rdi,[rsp+0x10]
    0x25e7191: mov    rsi,r15
    0x25e7194: call   1faaf70 <std::__1::shared_ptr<GameEffects::Effects::AdjustBlockEntryUnitType> std::__1::shared_ptr<GameEffects::Effects::AdjustBlockEntryUnitType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBlockEntryUnitType>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBlockEntryUnitType> const&)@plt>
    0x25e7199: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e719e: test   rdi,rdi
    0x25e71a1: je     25e71c6
    0x25e71a3: mov    rsi,r14
    0x25e71a6: call   1e2e1b0 <GameEffects::Effects::AdjustBlockEntryUnitType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e71ab: mov    rax,QWORD PTR [rsp+0x10]
    0x25e71b0: mov    QWORD PTR [rbx],rax
    0x25e71b3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e71b8: mov    QWORD PTR [rbx+0x8],rax
    0x25e71bc: xorps  xmm0,xmm0
    0x25e71bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e71c4: jmp    25e71cc
    0x25e71c6: xorps  xmm0,xmm0
    0x25e71c9: movups XMMWORD PTR [rbx],xmm0
    0x25e71cc: lea    rdi,[rsp+0x10]
    0x25e71d1: call   1e60300 <std::__1::shared_ptr<GameEffects::Effects::AdjustBlockEntryUnitType>::~shared_ptr()@plt>
    0x25e71d6: lea    rdi,[rsp+0x8]
    0x25e71db: call   1ea24e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBlockEntryUnitType>::~Allocator()@plt>
    0x25e71e0: mov    rax,rbx
    0x25e71e3: add    rsp,0x20
    0x25e71e7: pop    rbx
    0x25e71e8: pop    r14
    0x25e71ea: pop    r15
    0x25e71ec: ret
    0x25e71ed: mov    rbx,rax
    0x25e71f0: lea    rdi,[rsp+0x10]
    0x25e71f5: call   1e60300 <std::__1::shared_ptr<GameEffects::Effects::AdjustBlockEntryUnitType>::~shared_ptr()@plt>
    0x25e71fa: jmp    25e71ff
    0x25e71fc: mov    rbx,rax
    0x25e71ff: lea    rdi,[rsp+0x8]
    0x25e7204: call   1ea24e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBlockEntryUnitType>::~Allocator()@plt>
    0x25e7209: mov    rdi,rbx
    0x25e720c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e7170";
}
// XP2 pending 0x25e7220
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBlockEntryUnitType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e7220: xor    eax,eax
    0x25e7222: cmp    QWORD PTR [rsi],0x0
    0x25e7226: sete   al
    0x25e7229: lea    eax,[rax+rax*4]
    0x25e722c: ret
    */
    throw "TODO: reconstruct 0x25e7220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>
// XP2 pending 0x2575280
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::EffectFactory() {
    /* XP2 assembly
    0x2575280: push   r14
    0x2575282: push   rbx
    0x2575283: push   rax
    0x2575284: mov    rbx,rdi
    0x2575287: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257528c: mov    rax,QWORD PTR [rip+0x159e485]        # 3b13718 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>+0x81cf0>
    0x2575293: add    rax,0x10
    0x2575297: mov    QWORD PTR [rbx],rax
    0x257529a: lea    rdi,[rip+0x928ac8]        # 2e9dd69 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8639>
    0x25752a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25752a6: mov    DWORD PTR [rbx+0x8],eax
    0x25752a9: add    rsp,0x8
    0x25752ad: pop    rbx
    0x25752ae: pop    r14
    0x25752b0: ret
    0x25752b1: mov    r14,rax
    0x25752b4: mov    rdi,rbx
    0x25752b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25752bc: mov    rdi,r14
    0x25752bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2575280";
}
// XP2 pending 0x25753a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::~EffectFactory() {
    /* XP2 assembly
    0x25753a0: push   rbx
    0x25753a1: mov    rbx,rdi
    0x25753a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25753a9: mov    rdi,rbx
    0x25753ac: pop    rbx
    0x25753ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25753a0";
}
// XP2 pending 0x25753c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::GetTypeId() const {
    /* XP2 assembly
    0x25753c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25753c3: ret
    */
    throw "TODO: reconstruct 0x25753c0";
}
// XP2 pending 0x25753d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::GetTypeName() const {
    /* XP2 assembly
    0x25753d0: lea    rax,[rip+0x928992]        # 2e9dd69 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8639>
    0x25753d7: ret
    */
    throw "TODO: reconstruct 0x25753d0";
}
// XP2 pending 0x25753e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25753e0: ret
    */
    throw "TODO: reconstruct 0x25753e0";
}
// XP2 pending 0x25753f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25753f0: mov    al,0x1
    0x25753f2: ret
    */
    throw "TODO: reconstruct 0x25753f0";
}
// XP2 pending 0x2575400
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2575400: push   r15
    0x2575402: push   r14
    0x2575404: push   rbx
    0x2575405: sub    rsp,0x20
    0x2575409: mov    r14,rdx
    0x257540c: mov    rbx,rdi
    0x257540f: lea    r15,[rsp+0x8]
    0x2575414: mov    rdi,r15
    0x2575417: call   1f934c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBonusRate>::Allocator()@plt>
    0x257541c: lea    rdi,[rsp+0x10]
    0x2575421: mov    rsi,r15
    0x2575424: call   1e0fac0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBonusRate> std::__1::shared_ptr<GameEffects::Effects::AdjustBonusRate>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBonusRate>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBonusRate> const&)@plt>
    0x2575429: mov    rdi,QWORD PTR [rsp+0x10]
    0x257542e: test   rdi,rdi
    0x2575431: je     2575456
    0x2575433: mov    rsi,r14
    0x2575436: call   1e4d390 <GameEffects::Effects::AdjustBonusRate::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257543b: mov    rax,QWORD PTR [rsp+0x10]
    0x2575440: mov    QWORD PTR [rbx],rax
    0x2575443: mov    rax,QWORD PTR [rsp+0x18]
    0x2575448: mov    QWORD PTR [rbx+0x8],rax
    0x257544c: xorps  xmm0,xmm0
    0x257544f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2575454: jmp    257545c
    0x2575456: xorps  xmm0,xmm0
    0x2575459: movups XMMWORD PTR [rbx],xmm0
    0x257545c: lea    rdi,[rsp+0x10]
    0x2575461: call   1e355d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBonusRate>::~shared_ptr()@plt>
    0x2575466: lea    rdi,[rsp+0x8]
    0x257546b: call   1e9d870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBonusRate>::~Allocator()@plt>
    0x2575470: mov    rax,rbx
    0x2575473: add    rsp,0x20
    0x2575477: pop    rbx
    0x2575478: pop    r14
    0x257547a: pop    r15
    0x257547c: ret
    0x257547d: mov    rbx,rax
    0x2575480: lea    rdi,[rsp+0x10]
    0x2575485: call   1e355d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBonusRate>::~shared_ptr()@plt>
    0x257548a: jmp    257548f
    0x257548c: mov    rbx,rax
    0x257548f: lea    rdi,[rsp+0x8]
    0x2575494: call   1e9d870 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBonusRate>::~Allocator()@plt>
    0x2575499: mov    rdi,rbx
    0x257549c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2575400";
}
// XP2 pending 0x25754b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25754b0: xor    eax,eax
    0x25754b2: cmp    QWORD PTR [rsi],0x0
    0x25754b6: sete   al
    0x25754b9: lea    eax,[rax+rax*4]
    0x25754bc: ret
    */
    throw "TODO: reconstruct 0x25754b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>
// XP2 pending 0x25e7550
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::EffectFactory() {
    /* XP2 assembly
    0x25e7550: push   r14
    0x25e7552: push   rbx
    0x25e7553: push   rax
    0x25e7554: mov    rbx,rdi
    0x25e7557: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e755c: mov    rax,QWORD PTR [rip+0x15320bd]        # 3b19620 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>+0x7b768>
    0x25e7563: add    rax,0x10
    0x25e7567: mov    QWORD PTR [rbx],rax
    0x25e756a: lea    rdi,[rip+0x8bac36]        # 2ea21a7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca77>
    0x25e7571: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e7576: mov    DWORD PTR [rbx+0x8],eax
    0x25e7579: add    rsp,0x8
    0x25e757d: pop    rbx
    0x25e757e: pop    r14
    0x25e7580: ret
    0x25e7581: mov    r14,rax
    0x25e7584: mov    rdi,rbx
    0x25e7587: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e758c: mov    rdi,r14
    0x25e758f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e7550";
}
// XP2 pending 0x25e7670
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::~EffectFactory() {
    /* XP2 assembly
    0x25e7670: push   rbx
    0x25e7671: mov    rbx,rdi
    0x25e7674: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e7679: mov    rdi,rbx
    0x25e767c: pop    rbx
    0x25e767d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e7670";
}
// XP2 pending 0x25e7690
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::GetTypeId() const {
    /* XP2 assembly
    0x25e7690: mov    eax,DWORD PTR [rdi+0x8]
    0x25e7693: ret
    */
    throw "TODO: reconstruct 0x25e7690";
}
// XP2 pending 0x25e76a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::GetTypeName() const {
    /* XP2 assembly
    0x25e76a0: lea    rax,[rip+0x8bab00]        # 2ea21a7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xca77>
    0x25e76a7: ret
    */
    throw "TODO: reconstruct 0x25e76a0";
}
// XP2 pending 0x25e76b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e76b0: ret
    */
    throw "TODO: reconstruct 0x25e76b0";
}
// XP2 pending 0x25e76c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e76c0: mov    al,0x1
    0x25e76c2: ret
    */
    throw "TODO: reconstruct 0x25e76c0";
}
// XP2 pending 0x25e76d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e76d0: push   r15
    0x25e76d2: push   r14
    0x25e76d4: push   rbx
    0x25e76d5: sub    rsp,0x20
    0x25e76d9: mov    r14,rdx
    0x25e76dc: mov    rbx,rdi
    0x25e76df: lea    r15,[rsp+0x8]
    0x25e76e4: mov    rdi,r15
    0x25e76e7: call   1f658d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBoostAllSpies>::Allocator()@plt>
    0x25e76ec: lea    rdi,[rsp+0x10]
    0x25e76f1: mov    rsi,r15
    0x25e76f4: call   1e92340 <std::__1::shared_ptr<GameEffects::Effects::AdjustBoostAllSpies> std::__1::shared_ptr<GameEffects::Effects::AdjustBoostAllSpies>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBoostAllSpies>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBoostAllSpies> const&)@plt>
    0x25e76f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e76fe: test   rdi,rdi
    0x25e7701: je     25e7726
    0x25e7703: mov    rsi,r14
    0x25e7706: call   1ecb550 <GameEffects::Effects::AdjustBoostAllSpies::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e770b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e7710: mov    QWORD PTR [rbx],rax
    0x25e7713: mov    rax,QWORD PTR [rsp+0x18]
    0x25e7718: mov    QWORD PTR [rbx+0x8],rax
    0x25e771c: xorps  xmm0,xmm0
    0x25e771f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e7724: jmp    25e772c
    0x25e7726: xorps  xmm0,xmm0
    0x25e7729: movups XMMWORD PTR [rbx],xmm0
    0x25e772c: lea    rdi,[rsp+0x10]
    0x25e7731: call   1f4ba90 <std::__1::shared_ptr<GameEffects::Effects::AdjustBoostAllSpies>::~shared_ptr()@plt>
    0x25e7736: lea    rdi,[rsp+0x8]
    0x25e773b: call   1ea3e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBoostAllSpies>::~Allocator()@plt>
    0x25e7740: mov    rax,rbx
    0x25e7743: add    rsp,0x20
    0x25e7747: pop    rbx
    0x25e7748: pop    r14
    0x25e774a: pop    r15
    0x25e774c: ret
    0x25e774d: mov    rbx,rax
    0x25e7750: lea    rdi,[rsp+0x10]
    0x25e7755: call   1f4ba90 <std::__1::shared_ptr<GameEffects::Effects::AdjustBoostAllSpies>::~shared_ptr()@plt>
    0x25e775a: jmp    25e775f
    0x25e775c: mov    rbx,rax
    0x25e775f: lea    rdi,[rsp+0x8]
    0x25e7764: call   1ea3e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBoostAllSpies>::~Allocator()@plt>
    0x25e7769: mov    rdi,rbx
    0x25e776c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e76d0";
}
// XP2 pending 0x25e7780
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e7780: xor    eax,eax
    0x25e7782: cmp    QWORD PTR [rsi],0x0
    0x25e7786: sete   al
    0x25e7789: lea    eax,[rax+rax*4]
    0x25e778c: ret
    */
    throw "TODO: reconstruct 0x25e7780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>
// XP2 pending 0x246d6a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::EffectFactory() {
    /* XP2 assembly
    0x246d6a0: push   r14
    0x246d6a2: push   rbx
    0x246d6a3: push   rax
    0x246d6a4: mov    rbx,rdi
    0x246d6a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246d6ac: mov    rax,QWORD PTR [rip+0x16a4f05]        # 3b125b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>+0x9e490>
    0x246d6b3: add    rax,0x10
    0x246d6b7: mov    QWORD PTR [rbx],rax
    0x246d6ba: lea    rdi,[rip+0x9a474c]        # 2e11e0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x35d>
    0x246d6c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246d6c6: mov    DWORD PTR [rbx+0x8],eax
    0x246d6c9: add    rsp,0x8
    0x246d6cd: pop    rbx
    0x246d6ce: pop    r14
    0x246d6d0: ret
    0x246d6d1: mov    r14,rax
    0x246d6d4: mov    rdi,rbx
    0x246d6d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246d6dc: mov    rdi,r14
    0x246d6df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246d6a0";
}
// XP2 pending 0x246d7c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::~EffectFactory() {
    /* XP2 assembly
    0x246d7c0: push   rbx
    0x246d7c1: mov    rbx,rdi
    0x246d7c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246d7c9: mov    rdi,rbx
    0x246d7cc: pop    rbx
    0x246d7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246d7c0";
}
// XP2 pending 0x246d7e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::GetTypeId() const {
    /* XP2 assembly
    0x246d7e0: mov    eax,DWORD PTR [rdi+0x8]
    0x246d7e3: ret
    */
    throw "TODO: reconstruct 0x246d7e0";
}
// XP2 pending 0x246d7f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::GetTypeName() const {
    /* XP2 assembly
    0x246d7f0: lea    rax,[rip+0x9a4616]        # 2e11e0d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x35d>
    0x246d7f7: ret
    */
    throw "TODO: reconstruct 0x246d7f0";
}
// XP2 pending 0x246d800
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246d800: ret
    */
    throw "TODO: reconstruct 0x246d800";
}
// XP2 pending 0x246d810
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246d810: mov    al,0x1
    0x246d812: ret
    */
    throw "TODO: reconstruct 0x246d810";
}
// XP2 pending 0x246d820
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246d820: push   r15
    0x246d822: push   r14
    0x246d824: push   rbx
    0x246d825: sub    rsp,0x20
    0x246d829: mov    r14,rdx
    0x246d82c: mov    rbx,rdi
    0x246d82f: lea    r15,[rsp+0x8]
    0x246d834: mov    rdi,r15
    0x246d837: call   1ec5460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBorderExpansion>::Allocator()@plt>
    0x246d83c: lea    rdi,[rsp+0x10]
    0x246d841: mov    rsi,r15
    0x246d844: call   1f72dc0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBorderExpansion> std::__1::shared_ptr<GameEffects::Effects::AdjustBorderExpansion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBorderExpansion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBorderExpansion> const&)@plt>
    0x246d849: mov    rdi,QWORD PTR [rsp+0x10]
    0x246d84e: test   rdi,rdi
    0x246d851: je     246d876
    0x246d853: mov    rsi,r14
    0x246d856: call   1efb790 <GameEffects::Effects::AdjustBorderExpansion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246d85b: mov    rax,QWORD PTR [rsp+0x10]
    0x246d860: mov    QWORD PTR [rbx],rax
    0x246d863: mov    rax,QWORD PTR [rsp+0x18]
    0x246d868: mov    QWORD PTR [rbx+0x8],rax
    0x246d86c: xorps  xmm0,xmm0
    0x246d86f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246d874: jmp    246d87c
    0x246d876: xorps  xmm0,xmm0
    0x246d879: movups XMMWORD PTR [rbx],xmm0
    0x246d87c: lea    rdi,[rsp+0x10]
    0x246d881: call   1f81800 <std::__1::shared_ptr<GameEffects::Effects::AdjustBorderExpansion>::~shared_ptr()@plt>
    0x246d886: lea    rdi,[rsp+0x8]
    0x246d88b: call   1ecc2e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBorderExpansion>::~Allocator()@plt>
    0x246d890: mov    rax,rbx
    0x246d893: add    rsp,0x20
    0x246d897: pop    rbx
    0x246d898: pop    r14
    0x246d89a: pop    r15
    0x246d89c: ret
    0x246d89d: mov    rbx,rax
    0x246d8a0: lea    rdi,[rsp+0x10]
    0x246d8a5: call   1f81800 <std::__1::shared_ptr<GameEffects::Effects::AdjustBorderExpansion>::~shared_ptr()@plt>
    0x246d8aa: jmp    246d8af
    0x246d8ac: mov    rbx,rax
    0x246d8af: lea    rdi,[rsp+0x8]
    0x246d8b4: call   1ecc2e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBorderExpansion>::~Allocator()@plt>
    0x246d8b9: mov    rdi,rbx
    0x246d8bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246d820";
}
// XP2 pending 0x246d8d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246d8d0: xor    eax,eax
    0x246d8d2: cmp    QWORD PTR [rsi],0x0
    0x246d8d6: sete   al
    0x246d8d9: lea    eax,[rax+rax*4]
    0x246d8dc: ret
    */
    throw "TODO: reconstruct 0x246d8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>
// XP2 pending 0x246dc00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::EffectFactory() {
    /* XP2 assembly
    0x246dc00: push   r14
    0x246dc02: push   rbx
    0x246dc03: push   rax
    0x246dc04: mov    rbx,rdi
    0x246dc07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246dc0c: mov    rax,QWORD PTR [rip+0x169827d]        # 3b05e90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>+0x91ca8>
    0x246dc13: add    rax,0x10
    0x246dc17: mov    QWORD PTR [rbx],rax
    0x246dc1a: lea    rdi,[rip+0x9a3fee]        # 2e11c0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15f>
    0x246dc21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246dc26: mov    DWORD PTR [rbx+0x8],eax
    0x246dc29: add    rsp,0x8
    0x246dc2d: pop    rbx
    0x246dc2e: pop    r14
    0x246dc30: ret
    0x246dc31: mov    r14,rax
    0x246dc34: mov    rdi,rbx
    0x246dc37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246dc3c: mov    rdi,r14
    0x246dc3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246dc00";
}
// XP2 pending 0x246dd20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::~EffectFactory() {
    /* XP2 assembly
    0x246dd20: push   rbx
    0x246dd21: mov    rbx,rdi
    0x246dd24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246dd29: mov    rdi,rbx
    0x246dd2c: pop    rbx
    0x246dd2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246dd20";
}
// XP2 pending 0x246dd40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::GetTypeId() const {
    /* XP2 assembly
    0x246dd40: mov    eax,DWORD PTR [rdi+0x8]
    0x246dd43: ret
    */
    throw "TODO: reconstruct 0x246dd40";
}
// XP2 pending 0x246dd50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::GetTypeName() const {
    /* XP2 assembly
    0x246dd50: lea    rax,[rip+0x9a3eb8]        # 2e11c0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15f>
    0x246dd57: ret
    */
    throw "TODO: reconstruct 0x246dd50";
}
// XP2 pending 0x246dd60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246dd60: ret
    */
    throw "TODO: reconstruct 0x246dd60";
}
// XP2 pending 0x246dd70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246dd70: mov    al,0x1
    0x246dd72: ret
    */
    throw "TODO: reconstruct 0x246dd70";
}
// XP2 pending 0x246dd80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246dd80: push   r15
    0x246dd82: push   r14
    0x246dd84: push   rbx
    0x246dd85: sub    rsp,0x20
    0x246dd89: mov    r14,rdx
    0x246dd8c: mov    rbx,rdi
    0x246dd8f: lea    r15,[rsp+0x8]
    0x246dd94: mov    rdi,r15
    0x246dd97: call   1f706f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingHousing>::Allocator()@plt>
    0x246dd9c: lea    rdi,[rsp+0x10]
    0x246dda1: mov    rsi,r15
    0x246dda4: call   1e18a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingHousing> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingHousing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingHousing>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingHousing> const&)@plt>
    0x246dda9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246ddae: test   rdi,rdi
    0x246ddb1: je     246ddd6
    0x246ddb3: mov    rsi,r14
    0x246ddb6: call   1e92cd0 <GameEffects::Effects::AdjustBuildingHousing::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246ddbb: mov    rax,QWORD PTR [rsp+0x10]
    0x246ddc0: mov    QWORD PTR [rbx],rax
    0x246ddc3: mov    rax,QWORD PTR [rsp+0x18]
    0x246ddc8: mov    QWORD PTR [rbx+0x8],rax
    0x246ddcc: xorps  xmm0,xmm0
    0x246ddcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246ddd4: jmp    246dddc
    0x246ddd6: xorps  xmm0,xmm0
    0x246ddd9: movups XMMWORD PTR [rbx],xmm0
    0x246dddc: lea    rdi,[rsp+0x10]
    0x246dde1: call   1e81870 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingHousing>::~shared_ptr()@plt>
    0x246dde6: lea    rdi,[rsp+0x8]
    0x246ddeb: call   1ec7820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingHousing>::~Allocator()@plt>
    0x246ddf0: mov    rax,rbx
    0x246ddf3: add    rsp,0x20
    0x246ddf7: pop    rbx
    0x246ddf8: pop    r14
    0x246ddfa: pop    r15
    0x246ddfc: ret
    0x246ddfd: mov    rbx,rax
    0x246de00: lea    rdi,[rsp+0x10]
    0x246de05: call   1e81870 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingHousing>::~shared_ptr()@plt>
    0x246de0a: jmp    246de0f
    0x246de0c: mov    rbx,rax
    0x246de0f: lea    rdi,[rsp+0x8]
    0x246de14: call   1ec7820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingHousing>::~Allocator()@plt>
    0x246de19: mov    rdi,rbx
    0x246de1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246dd80";
}
// XP2 pending 0x246de30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingHousing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246de30: xor    eax,eax
    0x246de32: cmp    QWORD PTR [rsi],0x0
    0x246de36: sete   al
    0x246de39: lea    eax,[rax+rax*4]
    0x246de3c: ret
    */
    throw "TODO: reconstruct 0x246de30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>
// XP2 pending 0x246e160
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::EffectFactory() {
    /* XP2 assembly
    0x246e160: push   r14
    0x246e162: push   rbx
    0x246e163: push   rax
    0x246e164: mov    rbx,rdi
    0x246e167: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246e16c: mov    rax,QWORD PTR [rip+0x16a6f55]        # 3b150c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>+0xa0e20>
    0x246e173: add    rax,0x10
    0x246e177: mov    QWORD PTR [rbx],rax
    0x246e17a: lea    rdi,[rip+0x9a3aad]        # 2e11c2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17e>
    0x246e181: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246e186: mov    DWORD PTR [rbx+0x8],eax
    0x246e189: add    rsp,0x8
    0x246e18d: pop    rbx
    0x246e18e: pop    r14
    0x246e190: ret
    0x246e191: mov    r14,rax
    0x246e194: mov    rdi,rbx
    0x246e197: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246e19c: mov    rdi,r14
    0x246e19f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246e160";
}
// XP2 pending 0x246e280
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::~EffectFactory() {
    /* XP2 assembly
    0x246e280: push   rbx
    0x246e281: mov    rbx,rdi
    0x246e284: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246e289: mov    rdi,rbx
    0x246e28c: pop    rbx
    0x246e28d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246e280";
}
// XP2 pending 0x246e2a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::GetTypeId() const {
    /* XP2 assembly
    0x246e2a0: mov    eax,DWORD PTR [rdi+0x8]
    0x246e2a3: ret
    */
    throw "TODO: reconstruct 0x246e2a0";
}
// XP2 pending 0x246e2b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::GetTypeName() const {
    /* XP2 assembly
    0x246e2b0: lea    rax,[rip+0x9a3977]        # 2e11c2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17e>
    0x246e2b7: ret
    */
    throw "TODO: reconstruct 0x246e2b0";
}
// XP2 pending 0x246e2c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246e2c0: ret
    */
    throw "TODO: reconstruct 0x246e2c0";
}
// XP2 pending 0x246e2d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246e2d0: mov    al,0x1
    0x246e2d2: ret
    */
    throw "TODO: reconstruct 0x246e2d0";
}
// XP2 pending 0x246e2e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246e2e0: push   r15
    0x246e2e2: push   r14
    0x246e2e4: push   rbx
    0x246e2e5: sub    rsp,0x20
    0x246e2e9: mov    r14,rdx
    0x246e2ec: mov    rbx,rdi
    0x246e2ef: lea    r15,[rsp+0x8]
    0x246e2f4: mov    rdi,r15
    0x246e2f7: call   1eecde0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingProduction>::Allocator()@plt>
    0x246e2fc: lea    rdi,[rsp+0x10]
    0x246e301: mov    rsi,r15
    0x246e304: call   1f228f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingProduction> const&)@plt>
    0x246e309: mov    rdi,QWORD PTR [rsp+0x10]
    0x246e30e: test   rdi,rdi
    0x246e311: je     246e336
    0x246e313: mov    rsi,r14
    0x246e316: call   1f51d80 <GameEffects::Effects::AdjustBuildingProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246e31b: mov    rax,QWORD PTR [rsp+0x10]
    0x246e320: mov    QWORD PTR [rbx],rax
    0x246e323: mov    rax,QWORD PTR [rsp+0x18]
    0x246e328: mov    QWORD PTR [rbx+0x8],rax
    0x246e32c: xorps  xmm0,xmm0
    0x246e32f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246e334: jmp    246e33c
    0x246e336: xorps  xmm0,xmm0
    0x246e339: movups XMMWORD PTR [rbx],xmm0
    0x246e33c: lea    rdi,[rsp+0x10]
    0x246e341: call   1f80a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingProduction>::~shared_ptr()@plt>
    0x246e346: lea    rdi,[rsp+0x8]
    0x246e34b: call   1ed85d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingProduction>::~Allocator()@plt>
    0x246e350: mov    rax,rbx
    0x246e353: add    rsp,0x20
    0x246e357: pop    rbx
    0x246e358: pop    r14
    0x246e35a: pop    r15
    0x246e35c: ret
    0x246e35d: mov    rbx,rax
    0x246e360: lea    rdi,[rsp+0x10]
    0x246e365: call   1f80a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingProduction>::~shared_ptr()@plt>
    0x246e36a: jmp    246e36f
    0x246e36c: mov    rbx,rax
    0x246e36f: lea    rdi,[rsp+0x8]
    0x246e374: call   1ed85d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingProduction>::~Allocator()@plt>
    0x246e379: mov    rdi,rbx
    0x246e37c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246e2e0";
}
// XP2 pending 0x246e390
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246e390: xor    eax,eax
    0x246e392: cmp    QWORD PTR [rsi],0x0
    0x246e396: sete   al
    0x246e399: lea    eax,[rax+rax*4]
    0x246e39c: ret
    */
    throw "TODO: reconstruct 0x246e390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>
// XP2 pending 0x246e790
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::EffectFactory() {
    /* XP2 assembly
    0x246e790: push   r14
    0x246e792: push   rbx
    0x246e793: push   rax
    0x246e794: mov    rbx,rdi
    0x246e797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246e79c: mov    rax,QWORD PTR [rip+0x16b34b5]        # 3b21c58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>+0xad8f0>
    0x246e7a3: add    rax,0x10
    0x246e7a7: mov    QWORD PTR [rbx],rax
    0x246e7aa: lea    rdi,[rip+0xa28a84]        # 2e97235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b05>
    0x246e7b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246e7b6: mov    DWORD PTR [rbx+0x8],eax
    0x246e7b9: add    rsp,0x8
    0x246e7bd: pop    rbx
    0x246e7be: pop    r14
    0x246e7c0: ret
    0x246e7c1: mov    r14,rax
    0x246e7c4: mov    rdi,rbx
    0x246e7c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246e7cc: mov    rdi,r14
    0x246e7cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246e790";
}
// XP2 pending 0x246e8b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::~EffectFactory() {
    /* XP2 assembly
    0x246e8b0: push   rbx
    0x246e8b1: mov    rbx,rdi
    0x246e8b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246e8b9: mov    rdi,rbx
    0x246e8bc: pop    rbx
    0x246e8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246e8b0";
}
// XP2 pending 0x246e8d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::GetTypeId() const {
    /* XP2 assembly
    0x246e8d0: mov    eax,DWORD PTR [rdi+0x8]
    0x246e8d3: ret
    */
    throw "TODO: reconstruct 0x246e8d0";
}
// XP2 pending 0x246e8e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::GetTypeName() const {
    /* XP2 assembly
    0x246e8e0: lea    rax,[rip+0xa2894e]        # 2e97235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b05>
    0x246e8e7: ret
    */
    throw "TODO: reconstruct 0x246e8e0";
}
// XP2 pending 0x246e8f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246e8f0: ret
    */
    throw "TODO: reconstruct 0x246e8f0";
}
// XP2 pending 0x246e900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246e900: mov    al,0x1
    0x246e902: ret
    */
    throw "TODO: reconstruct 0x246e900";
}
// XP2 pending 0x246e910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246e910: push   r15
    0x246e912: push   r14
    0x246e914: push   rbx
    0x246e915: sub    rsp,0x20
    0x246e919: mov    r14,rdx
    0x246e91c: mov    rbx,rdi
    0x246e91f: lea    r15,[rsp+0x8]
    0x246e924: mov    rdi,r15
    0x246e927: call   1e805c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingPurchaseCost>::Allocator()@plt>
    0x246e92c: lea    rdi,[rsp+0x10]
    0x246e931: mov    rsi,r15
    0x246e934: call   1e05480 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingPurchaseCost> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingPurchaseCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingPurchaseCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingPurchaseCost> const&)@plt>
    0x246e939: mov    rdi,QWORD PTR [rsp+0x10]
    0x246e93e: test   rdi,rdi
    0x246e941: je     246e966
    0x246e943: mov    rsi,r14
    0x246e946: call   1e095f0 <GameEffects::Effects::AdjustBuildingPurchaseCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246e94b: mov    rax,QWORD PTR [rsp+0x10]
    0x246e950: mov    QWORD PTR [rbx],rax
    0x246e953: mov    rax,QWORD PTR [rsp+0x18]
    0x246e958: mov    QWORD PTR [rbx+0x8],rax
    0x246e95c: xorps  xmm0,xmm0
    0x246e95f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246e964: jmp    246e96c
    0x246e966: xorps  xmm0,xmm0
    0x246e969: movups XMMWORD PTR [rbx],xmm0
    0x246e96c: lea    rdi,[rsp+0x10]
    0x246e971: call   1e6d740 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingPurchaseCost>::~shared_ptr()@plt>
    0x246e976: lea    rdi,[rsp+0x8]
    0x246e97b: call   1e59360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingPurchaseCost>::~Allocator()@plt>
    0x246e980: mov    rax,rbx
    0x246e983: add    rsp,0x20
    0x246e987: pop    rbx
    0x246e988: pop    r14
    0x246e98a: pop    r15
    0x246e98c: ret
    0x246e98d: mov    rbx,rax
    0x246e990: lea    rdi,[rsp+0x10]
    0x246e995: call   1e6d740 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingPurchaseCost>::~shared_ptr()@plt>
    0x246e99a: jmp    246e99f
    0x246e99c: mov    rbx,rax
    0x246e99f: lea    rdi,[rsp+0x8]
    0x246e9a4: call   1e59360 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingPurchaseCost>::~Allocator()@plt>
    0x246e9a9: mov    rdi,rbx
    0x246e9ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246e910";
}
// XP2 pending 0x246e9c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246e9c0: xor    eax,eax
    0x246e9c2: cmp    QWORD PTR [rsi],0x0
    0x246e9c6: sete   al
    0x246e9c9: lea    eax,[rax+rax*4]
    0x246e9cc: ret
    */
    throw "TODO: reconstruct 0x246e9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>
// XP2 pending 0x246ecf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::EffectFactory() {
    /* XP2 assembly
    0x246ecf0: push   r14
    0x246ecf2: push   rbx
    0x246ecf3: push   rax
    0x246ecf4: mov    rbx,rdi
    0x246ecf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246ecfc: mov    rax,QWORD PTR [rip+0x16a00d5]        # 3b0edd8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>+0x9a9b0>
    0x246ed03: add    rax,0x10
    0x246ed07: mov    QWORD PTR [rbx],rax
    0x246ed0a: lea    rdi,[rip+0xa28549]        # 2e9725a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b2a>
    0x246ed11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246ed16: mov    DWORD PTR [rbx+0x8],eax
    0x246ed19: add    rsp,0x8
    0x246ed1d: pop    rbx
    0x246ed1e: pop    r14
    0x246ed20: ret
    0x246ed21: mov    r14,rax
    0x246ed24: mov    rdi,rbx
    0x246ed27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246ed2c: mov    rdi,r14
    0x246ed2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246ecf0";
}
// XP2 pending 0x246ee10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::~EffectFactory() {
    /* XP2 assembly
    0x246ee10: push   rbx
    0x246ee11: mov    rbx,rdi
    0x246ee14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246ee19: mov    rdi,rbx
    0x246ee1c: pop    rbx
    0x246ee1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246ee10";
}
// XP2 pending 0x246ee30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::GetTypeId() const {
    /* XP2 assembly
    0x246ee30: mov    eax,DWORD PTR [rdi+0x8]
    0x246ee33: ret
    */
    throw "TODO: reconstruct 0x246ee30";
}
// XP2 pending 0x246ee40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::GetTypeName() const {
    /* XP2 assembly
    0x246ee40: lea    rax,[rip+0xa28413]        # 2e9725a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b2a>
    0x246ee47: ret
    */
    throw "TODO: reconstruct 0x246ee40";
}
// XP2 pending 0x246ee50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246ee50: ret
    */
    throw "TODO: reconstruct 0x246ee50";
}
// XP2 pending 0x246ee60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246ee60: mov    al,0x1
    0x246ee62: ret
    */
    throw "TODO: reconstruct 0x246ee60";
}
// XP2 pending 0x246ee70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246ee70: push   r15
    0x246ee72: push   r14
    0x246ee74: push   rbx
    0x246ee75: sub    rsp,0x20
    0x246ee79: mov    r14,rdx
    0x246ee7c: mov    rbx,rdi
    0x246ee7f: lea    r15,[rsp+0x8]
    0x246ee84: mov    rdi,r15
    0x246ee87: call   1e59c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingSpreadCharges>::Allocator()@plt>
    0x246ee8c: lea    rdi,[rsp+0x10]
    0x246ee91: mov    rsi,r15
    0x246ee94: call   1ea4e80 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingSpreadCharges> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingSpreadCharges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingSpreadCharges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingSpreadCharges> const&)@plt>
    0x246ee99: mov    rdi,QWORD PTR [rsp+0x10]
    0x246ee9e: test   rdi,rdi
    0x246eea1: je     246eec6
    0x246eea3: mov    rsi,r14
    0x246eea6: call   1f17b90 <GameEffects::Effects::AdjustBuildingSpreadCharges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246eeab: mov    rax,QWORD PTR [rsp+0x10]
    0x246eeb0: mov    QWORD PTR [rbx],rax
    0x246eeb3: mov    rax,QWORD PTR [rsp+0x18]
    0x246eeb8: mov    QWORD PTR [rbx+0x8],rax
    0x246eebc: xorps  xmm0,xmm0
    0x246eebf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246eec4: jmp    246eecc
    0x246eec6: xorps  xmm0,xmm0
    0x246eec9: movups XMMWORD PTR [rbx],xmm0
    0x246eecc: lea    rdi,[rsp+0x10]
    0x246eed1: call   1e8e460 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingSpreadCharges>::~shared_ptr()@plt>
    0x246eed6: lea    rdi,[rsp+0x8]
    0x246eedb: call   1e00bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingSpreadCharges>::~Allocator()@plt>
    0x246eee0: mov    rax,rbx
    0x246eee3: add    rsp,0x20
    0x246eee7: pop    rbx
    0x246eee8: pop    r14
    0x246eeea: pop    r15
    0x246eeec: ret
    0x246eeed: mov    rbx,rax
    0x246eef0: lea    rdi,[rsp+0x10]
    0x246eef5: call   1e8e460 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingSpreadCharges>::~shared_ptr()@plt>
    0x246eefa: jmp    246eeff
    0x246eefc: mov    rbx,rax
    0x246eeff: lea    rdi,[rsp+0x8]
    0x246ef04: call   1e00bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingSpreadCharges>::~Allocator()@plt>
    0x246ef09: mov    rdi,rbx
    0x246ef0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246ee70";
}
// XP2 pending 0x246ef20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingSpreadCharges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246ef20: xor    eax,eax
    0x246ef22: cmp    QWORD PTR [rsi],0x0
    0x246ef26: sete   al
    0x246ef29: lea    eax,[rax+rax*4]
    0x246ef2c: ret
    */
    throw "TODO: reconstruct 0x246ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>
// XP2 pending 0x25757e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::EffectFactory() {
    /* XP2 assembly
    0x25757e0: push   r14
    0x25757e2: push   rbx
    0x25757e3: push   rax
    0x25757e4: mov    rbx,rdi
    0x25757e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25757ec: mov    rax,QWORD PTR [rip+0x159c155]        # 3b11948 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>+0x7fe60>
    0x25757f3: add    rax,0x10
    0x25757f7: mov    QWORD PTR [rbx],rax
    0x25757fa: lea    rdi,[rip+0x89c44f]        # 2e11c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a0>
    0x2575801: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2575806: mov    DWORD PTR [rbx+0x8],eax
    0x2575809: add    rsp,0x8
    0x257580d: pop    rbx
    0x257580e: pop    r14
    0x2575810: ret
    0x2575811: mov    r14,rax
    0x2575814: mov    rdi,rbx
    0x2575817: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257581c: mov    rdi,r14
    0x257581f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25757e0";
}
// XP2 pending 0x2575900
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::~EffectFactory() {
    /* XP2 assembly
    0x2575900: push   rbx
    0x2575901: mov    rbx,rdi
    0x2575904: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2575909: mov    rdi,rbx
    0x257590c: pop    rbx
    0x257590d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2575900";
}
// XP2 pending 0x2575920
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::GetTypeId() const {
    /* XP2 assembly
    0x2575920: mov    eax,DWORD PTR [rdi+0x8]
    0x2575923: ret
    */
    throw "TODO: reconstruct 0x2575920";
}
// XP2 pending 0x2575930
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::GetTypeName() const {
    /* XP2 assembly
    0x2575930: lea    rax,[rip+0x89c319]        # 2e11c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1a0>
    0x2575937: ret
    */
    throw "TODO: reconstruct 0x2575930";
}
// XP2 pending 0x2575940
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2575940: ret
    */
    throw "TODO: reconstruct 0x2575940";
}
// XP2 pending 0x2575950
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2575950: mov    al,0x1
    0x2575952: ret
    */
    throw "TODO: reconstruct 0x2575950";
}
// XP2 pending 0x2575960
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2575960: push   r15
    0x2575962: push   r14
    0x2575964: push   rbx
    0x2575965: sub    rsp,0x20
    0x2575969: mov    r14,rdx
    0x257596c: mov    rbx,rdi
    0x257596f: lea    r15,[rsp+0x8]
    0x2575974: mov    rdi,r15
    0x2575977: call   1f7ce10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldChange>::Allocator()@plt>
    0x257597c: lea    rdi,[rsp+0x10]
    0x2575981: mov    rsi,r15
    0x2575984: call   1f5d8e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldChange> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldChange> const&)@plt>
    0x2575989: mov    rdi,QWORD PTR [rsp+0x10]
    0x257598e: test   rdi,rdi
    0x2575991: je     25759b6
    0x2575993: mov    rsi,r14
    0x2575996: call   1ea9060 <GameEffects::Effects::AdjustBuildingYieldChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257599b: mov    rax,QWORD PTR [rsp+0x10]
    0x25759a0: mov    QWORD PTR [rbx],rax
    0x25759a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25759a8: mov    QWORD PTR [rbx+0x8],rax
    0x25759ac: xorps  xmm0,xmm0
    0x25759af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25759b4: jmp    25759bc
    0x25759b6: xorps  xmm0,xmm0
    0x25759b9: movups XMMWORD PTR [rbx],xmm0
    0x25759bc: lea    rdi,[rsp+0x10]
    0x25759c1: call   1edb4c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldChange>::~shared_ptr()@plt>
    0x25759c6: lea    rdi,[rsp+0x8]
    0x25759cb: call   1e75bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldChange>::~Allocator()@plt>
    0x25759d0: mov    rax,rbx
    0x25759d3: add    rsp,0x20
    0x25759d7: pop    rbx
    0x25759d8: pop    r14
    0x25759da: pop    r15
    0x25759dc: ret
    0x25759dd: mov    rbx,rax
    0x25759e0: lea    rdi,[rsp+0x10]
    0x25759e5: call   1edb4c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldChange>::~shared_ptr()@plt>
    0x25759ea: jmp    25759ef
    0x25759ec: mov    rbx,rax
    0x25759ef: lea    rdi,[rsp+0x8]
    0x25759f4: call   1e75bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldChange>::~Allocator()@plt>
    0x25759f9: mov    rdi,rbx
    0x25759fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2575960";
}
// XP2 pending 0x2575a10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2575a10: xor    eax,eax
    0x2575a12: cmp    QWORD PTR [rsi],0x0
    0x2575a16: sete   al
    0x2575a19: lea    eax,[rax+rax*4]
    0x2575a1c: ret
    */
    throw "TODO: reconstruct 0x2575a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>
// XP2 pending 0x246f250
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::EffectFactory() {
    /* XP2 assembly
    0x246f250: push   r14
    0x246f252: push   rbx
    0x246f253: push   rax
    0x246f254: mov    rbx,rdi
    0x246f257: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246f25c: mov    rax,QWORD PTR [rip+0x16ae1e5]        # 3b1d448 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>+0xa8f60>
    0x246f263: add    rax,0x10
    0x246f267: mov    QWORD PTR [rbx],rax
    0x246f26a: lea    rdi,[rip+0x9a2a03]        # 2e11c74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c4>
    0x246f271: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246f276: mov    DWORD PTR [rbx+0x8],eax
    0x246f279: add    rsp,0x8
    0x246f27d: pop    rbx
    0x246f27e: pop    r14
    0x246f280: ret
    0x246f281: mov    r14,rax
    0x246f284: mov    rdi,rbx
    0x246f287: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246f28c: mov    rdi,r14
    0x246f28f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246f250";
}
// XP2 pending 0x246f370
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::~EffectFactory() {
    /* XP2 assembly
    0x246f370: push   rbx
    0x246f371: mov    rbx,rdi
    0x246f374: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246f379: mov    rdi,rbx
    0x246f37c: pop    rbx
    0x246f37d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246f370";
}
// XP2 pending 0x246f390
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::GetTypeId() const {
    /* XP2 assembly
    0x246f390: mov    eax,DWORD PTR [rdi+0x8]
    0x246f393: ret
    */
    throw "TODO: reconstruct 0x246f390";
}
// XP2 pending 0x246f3a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::GetTypeName() const {
    /* XP2 assembly
    0x246f3a0: lea    rax,[rip+0x9a28cd]        # 2e11c74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c4>
    0x246f3a7: ret
    */
    throw "TODO: reconstruct 0x246f3a0";
}
// XP2 pending 0x246f3b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246f3b0: ret
    */
    throw "TODO: reconstruct 0x246f3b0";
}
// XP2 pending 0x246f3c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246f3c0: mov    al,0x1
    0x246f3c2: ret
    */
    throw "TODO: reconstruct 0x246f3c0";
}
// XP2 pending 0x246f3d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246f3d0: push   r15
    0x246f3d2: push   r14
    0x246f3d4: push   rbx
    0x246f3d5: sub    rsp,0x20
    0x246f3d9: mov    r14,rdx
    0x246f3dc: mov    r15,rdi
    0x246f3df: lea    rbx,[rsp+0x8]
    0x246f3e4: mov    rdi,rbx
    0x246f3e7: call   1f29400 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifier>::Allocator()@plt>
    0x246f3ec: lea    rdi,[rsp+0x10]
    0x246f3f1: mov    rsi,rbx
    0x246f3f4: call   1efbc70 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifier> const&)@plt>
    0x246f3f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246f3fe: test   rdi,rdi
    0x246f401: je     246f42a
    0x246f403: mov    rsi,r14
    0x246f406: call   1f1eed0 <GameEffects::Effects::AdjustBuildingYieldModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246f40b: test   al,al
    0x246f40d: je     246f42a
    0x246f40f: mov    rax,QWORD PTR [rsp+0x10]
    0x246f414: mov    QWORD PTR [r15],rax
    0x246f417: mov    rax,QWORD PTR [rsp+0x18]
    0x246f41c: mov    QWORD PTR [r15+0x8],rax
    0x246f420: xorps  xmm0,xmm0
    0x246f423: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246f428: jmp    246f431
    0x246f42a: xorps  xmm0,xmm0
    0x246f42d: movups XMMWORD PTR [r15],xmm0
    0x246f431: lea    rdi,[rsp+0x10]
    0x246f436: call   1e1cc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifier>::~shared_ptr()@plt>
    0x246f43b: lea    rdi,[rsp+0x8]
    0x246f440: call   1e28040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifier>::~Allocator()@plt>
    0x246f445: mov    rax,r15
    0x246f448: add    rsp,0x20
    0x246f44c: pop    rbx
    0x246f44d: pop    r14
    0x246f44f: pop    r15
    0x246f451: ret
    0x246f452: mov    rbx,rax
    0x246f455: lea    rdi,[rsp+0x10]
    0x246f45a: call   1e1cc80 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifier>::~shared_ptr()@plt>
    0x246f45f: jmp    246f464
    0x246f461: mov    rbx,rax
    0x246f464: lea    rdi,[rsp+0x8]
    0x246f469: call   1e28040 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifier>::~Allocator()@plt>
    0x246f46e: mov    rdi,rbx
    0x246f471: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246f3d0";
}
// XP2 pending 0x246f480
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246f480: xor    eax,eax
    0x246f482: cmp    QWORD PTR [rsi],0x0
    0x246f486: sete   al
    0x246f489: lea    eax,[rax+rax*4]
    0x246f48c: ret
    */
    throw "TODO: reconstruct 0x246f480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>
// XP2 pending 0x2575d40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::EffectFactory() {
    /* XP2 assembly
    0x2575d40: push   r14
    0x2575d42: push   rbx
    0x2575d43: push   rax
    0x2575d44: mov    rbx,rdi
    0x2575d47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2575d4c: mov    rax,QWORD PTR [rip+0x1596d9d]        # 3b0caf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>+0x7af48>
    0x2575d53: add    rax,0x10
    0x2575d57: mov    QWORD PTR [rbx],rax
    0x2575d5a: lea    rdi,[rip+0x89bf39]        # 2e11c9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea>
    0x2575d61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2575d66: mov    DWORD PTR [rbx+0x8],eax
    0x2575d69: add    rsp,0x8
    0x2575d6d: pop    rbx
    0x2575d6e: pop    r14
    0x2575d70: ret
    0x2575d71: mov    r14,rax
    0x2575d74: mov    rdi,rbx
    0x2575d77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2575d7c: mov    rdi,r14
    0x2575d7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2575d40";
}
// XP2 pending 0x2575e60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x2575e60: push   rbx
    0x2575e61: mov    rbx,rdi
    0x2575e64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2575e69: mov    rdi,rbx
    0x2575e6c: pop    rbx
    0x2575e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2575e60";
}
// XP2 pending 0x2575e80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x2575e80: mov    eax,DWORD PTR [rdi+0x8]
    0x2575e83: ret
    */
    throw "TODO: reconstruct 0x2575e80";
}
// XP2 pending 0x2575e90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x2575e90: lea    rax,[rip+0x89be03]        # 2e11c9a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea>
    0x2575e97: ret
    */
    throw "TODO: reconstruct 0x2575e90";
}
// XP2 pending 0x2575ea0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2575ea0: ret
    */
    throw "TODO: reconstruct 0x2575ea0";
}
// XP2 pending 0x2575eb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2575eb0: mov    al,0x1
    0x2575eb2: ret
    */
    throw "TODO: reconstruct 0x2575eb0";
}
// XP2 pending 0x2575ec0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2575ec0: push   r15
    0x2575ec2: push   r14
    0x2575ec4: push   rbx
    0x2575ec5: sub    rsp,0x20
    0x2575ec9: mov    r14,rdx
    0x2575ecc: mov    r15,rdi
    0x2575ecf: lea    rbx,[rsp+0x8]
    0x2575ed4: mov    rdi,rbx
    0x2575ed7: call   1fa1fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::Allocator()@plt>
    0x2575edc: lea    rdi,[rsp+0x10]
    0x2575ee1: mov    rsi,rbx
    0x2575ee4: call   1e149a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict> const&)@plt>
    0x2575ee9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2575eee: test   rdi,rdi
    0x2575ef1: je     2575f1a
    0x2575ef3: mov    rsi,r14
    0x2575ef6: call   1f6d7a0 <GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2575efb: test   al,al
    0x2575efd: je     2575f1a
    0x2575eff: mov    rax,QWORD PTR [rsp+0x10]
    0x2575f04: mov    QWORD PTR [r15],rax
    0x2575f07: mov    rax,QWORD PTR [rsp+0x18]
    0x2575f0c: mov    QWORD PTR [r15+0x8],rax
    0x2575f10: xorps  xmm0,xmm0
    0x2575f13: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2575f18: jmp    2575f21
    0x2575f1a: xorps  xmm0,xmm0
    0x2575f1d: movups XMMWORD PTR [r15],xmm0
    0x2575f21: lea    rdi,[rsp+0x10]
    0x2575f26: call   1e00160 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::~shared_ptr()@plt>
    0x2575f2b: lea    rdi,[rsp+0x8]
    0x2575f30: call   1e6ad20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::~Allocator()@plt>
    0x2575f35: mov    rax,r15
    0x2575f38: add    rsp,0x20
    0x2575f3c: pop    rbx
    0x2575f3d: pop    r14
    0x2575f3f: pop    r15
    0x2575f41: ret
    0x2575f42: mov    rbx,rax
    0x2575f45: lea    rdi,[rsp+0x10]
    0x2575f4a: call   1e00160 <std::__1::shared_ptr<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::~shared_ptr()@plt>
    0x2575f4f: jmp    2575f54
    0x2575f51: mov    rbx,rax
    0x2575f54: lea    rdi,[rsp+0x8]
    0x2575f59: call   1e6ad20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::~Allocator()@plt>
    0x2575f5e: mov    rdi,rbx
    0x2575f61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2575ec0";
}
// XP2 pending 0x2575f70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2575f70: xor    eax,eax
    0x2575f72: cmp    QWORD PTR [rsi],0x0
    0x2575f76: sete   al
    0x2575f79: lea    eax,[rax+rax*4]
    0x2575f7c: ret
    */
    throw "TODO: reconstruct 0x2575f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>
// XP2 pending 0x25e8010
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::EffectFactory() {
    /* XP2 assembly
    0x25e8010: push   r14
    0x25e8012: push   rbx
    0x25e8013: push   rax
    0x25e8014: mov    rbx,rdi
    0x25e8017: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e801c: mov    rax,QWORD PTR [rip+0x152ad75]        # 3b12d98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>+0x74d60>
    0x25e8023: add    rax,0x10
    0x25e8027: mov    QWORD PTR [rbx],rax
    0x25e802a: lea    rdi,[rip+0x8ba1d2]        # 2ea2203 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcad3>
    0x25e8031: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e8036: mov    DWORD PTR [rbx+0x8],eax
    0x25e8039: add    rsp,0x8
    0x25e803d: pop    rbx
    0x25e803e: pop    r14
    0x25e8040: ret
    0x25e8041: mov    r14,rax
    0x25e8044: mov    rdi,rbx
    0x25e8047: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e804c: mov    rdi,r14
    0x25e804f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e8010";
}
// XP2 pending 0x25e8130
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x25e8130: push   rbx
    0x25e8131: mov    rbx,rdi
    0x25e8134: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e8139: mov    rdi,rbx
    0x25e813c: pop    rbx
    0x25e813d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e8130";
}
// XP2 pending 0x25e8150
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x25e8150: mov    eax,DWORD PTR [rdi+0x8]
    0x25e8153: ret
    */
    throw "TODO: reconstruct 0x25e8150";
}
// XP2 pending 0x25e8160
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x25e8160: lea    rax,[rip+0x8ba09c]        # 2ea2203 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcad3>
    0x25e8167: ret
    */
    throw "TODO: reconstruct 0x25e8160";
}
// XP2 pending 0x25e8170
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e8170: ret
    */
    throw "TODO: reconstruct 0x25e8170";
}
// XP2 pending 0x25e8180
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e8180: mov    al,0x1
    0x25e8182: ret
    */
    throw "TODO: reconstruct 0x25e8180";
}
// XP2 pending 0x25e8190
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e8190: push   r15
    0x25e8192: push   r14
    0x25e8194: push   rbx
    0x25e8195: sub    rsp,0x20
    0x25e8199: mov    r14,rdx
    0x25e819c: mov    rbx,rdi
    0x25e819f: lea    r15,[rsp+0x8]
    0x25e81a4: mov    rdi,r15
    0x25e81a7: call   1ef1340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::Allocator()@plt>
    0x25e81ac: lea    rdi,[rsp+0x10]
    0x25e81b1: mov    rsi,r15
    0x25e81b4: call   1e41020 <std::__1::shared_ptr<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> std::__1::shared_ptr<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCanFaithPurchaseDistricts> const&)@plt>
    0x25e81b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e81be: test   rdi,rdi
    0x25e81c1: je     25e81e6
    0x25e81c3: mov    rsi,r14
    0x25e81c6: call   1f081e0 <GameEffects::Effects::AdjustCanFaithPurchaseDistricts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e81cb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e81d0: mov    QWORD PTR [rbx],rax
    0x25e81d3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e81d8: mov    QWORD PTR [rbx+0x8],rax
    0x25e81dc: xorps  xmm0,xmm0
    0x25e81df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e81e4: jmp    25e81ec
    0x25e81e6: xorps  xmm0,xmm0
    0x25e81e9: movups XMMWORD PTR [rbx],xmm0
    0x25e81ec: lea    rdi,[rsp+0x10]
    0x25e81f1: call   1e98470 <std::__1::shared_ptr<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::~shared_ptr()@plt>
    0x25e81f6: lea    rdi,[rsp+0x8]
    0x25e81fb: call   1f72260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::~Allocator()@plt>
    0x25e8200: mov    rax,rbx
    0x25e8203: add    rsp,0x20
    0x25e8207: pop    rbx
    0x25e8208: pop    r14
    0x25e820a: pop    r15
    0x25e820c: ret
    0x25e820d: mov    rbx,rax
    0x25e8210: lea    rdi,[rsp+0x10]
    0x25e8215: call   1e98470 <std::__1::shared_ptr<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::~shared_ptr()@plt>
    0x25e821a: jmp    25e821f
    0x25e821c: mov    rbx,rax
    0x25e821f: lea    rdi,[rsp+0x8]
    0x25e8224: call   1f72260 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::~Allocator()@plt>
    0x25e8229: mov    rdi,rbx
    0x25e822c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e8190";
}
// XP2 pending 0x25e8240
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCanFaithPurchaseDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e8240: xor    eax,eax
    0x25e8242: cmp    QWORD PTR [rsi],0x0
    0x25e8246: sete   al
    0x25e8249: lea    eax,[rax+rax*4]
    0x25e824c: ret
    */
    throw "TODO: reconstruct 0x25e8240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>
// XP2 pending 0x25e8570
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::EffectFactory() {
    /* XP2 assembly
    0x25e8570: push   r14
    0x25e8572: push   rbx
    0x25e8573: push   rax
    0x25e8574: mov    rbx,rdi
    0x25e8577: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e857c: mov    rax,QWORD PTR [rip+0x1528985]        # 3b10f08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>+0x72e10>
    0x25e8583: add    rax,0x10
    0x25e8587: mov    QWORD PTR [rbx],rax
    0x25e858a: lea    rdi,[rip+0x82a8df]        # 2e12e70 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13c0>
    0x25e8591: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e8596: mov    DWORD PTR [rbx+0x8],eax
    0x25e8599: add    rsp,0x8
    0x25e859d: pop    rbx
    0x25e859e: pop    r14
    0x25e85a0: ret
    0x25e85a1: mov    r14,rax
    0x25e85a4: mov    rdi,rbx
    0x25e85a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e85ac: mov    rdi,r14
    0x25e85af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e8570";
}
// XP2 pending 0x25e8690
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::~EffectFactory() {
    /* XP2 assembly
    0x25e8690: push   rbx
    0x25e8691: mov    rbx,rdi
    0x25e8694: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e8699: mov    rdi,rbx
    0x25e869c: pop    rbx
    0x25e869d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e8690";
}
// XP2 pending 0x25e86b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::GetTypeId() const {
    /* XP2 assembly
    0x25e86b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e86b3: ret
    */
    throw "TODO: reconstruct 0x25e86b0";
}
// XP2 pending 0x25e86c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::GetTypeName() const {
    /* XP2 assembly
    0x25e86c0: lea    rax,[rip+0x82a7a9]        # 2e12e70 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13c0>
    0x25e86c7: ret
    */
    throw "TODO: reconstruct 0x25e86c0";
}
// XP2 pending 0x25e86d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e86d0: ret
    */
    throw "TODO: reconstruct 0x25e86d0";
}
// XP2 pending 0x25e86e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e86e0: mov    al,0x1
    0x25e86e2: ret
    */
    throw "TODO: reconstruct 0x25e86e0";
}
// XP2 pending 0x25e86f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e86f0: push   r15
    0x25e86f2: push   r14
    0x25e86f4: push   rbx
    0x25e86f5: sub    rsp,0x20
    0x25e86f9: mov    r14,rdx
    0x25e86fc: mov    rbx,rdi
    0x25e86ff: lea    r15,[rsp+0x8]
    0x25e8704: mov    rdi,r15
    0x25e8707: call   1e668f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::Allocator()@plt>
    0x25e870c: lea    rdi,[rsp+0x10]
    0x25e8711: mov    rsi,r15
    0x25e8714: call   1e3b080 <std::__1::shared_ptr<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> std::__1::shared_ptr<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor> const&)@plt>
    0x25e8719: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e871e: test   rdi,rdi
    0x25e8721: je     25e8746
    0x25e8723: mov    rsi,r14
    0x25e8726: call   1f03430 <GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e872b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e8730: mov    QWORD PTR [rbx],rax
    0x25e8733: mov    rax,QWORD PTR [rsp+0x18]
    0x25e8738: mov    QWORD PTR [rbx+0x8],rax
    0x25e873c: xorps  xmm0,xmm0
    0x25e873f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e8744: jmp    25e874c
    0x25e8746: xorps  xmm0,xmm0
    0x25e8749: movups XMMWORD PTR [rbx],xmm0
    0x25e874c: lea    rdi,[rsp+0x10]
    0x25e8751: call   1f4c1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::~shared_ptr()@plt>
    0x25e8756: lea    rdi,[rsp+0x8]
    0x25e875b: call   1e83650 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::~Allocator()@plt>
    0x25e8760: mov    rax,rbx
    0x25e8763: add    rsp,0x20
    0x25e8767: pop    rbx
    0x25e8768: pop    r14
    0x25e876a: pop    r15
    0x25e876c: ret
    0x25e876d: mov    rbx,rax
    0x25e8770: lea    rdi,[rsp+0x10]
    0x25e8775: call   1f4c1f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::~shared_ptr()@plt>
    0x25e877a: jmp    25e877f
    0x25e877c: mov    rbx,rax
    0x25e877f: lea    rdi,[rsp+0x8]
    0x25e8784: call   1e83650 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::~Allocator()@plt>
    0x25e8789: mov    rdi,rbx
    0x25e878c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e86f0";
}
// XP2 pending 0x25e87a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e87a0: xor    eax,eax
    0x25e87a2: cmp    QWORD PTR [rsi],0x0
    0x25e87a6: sete   al
    0x25e87a9: lea    eax,[rax+rax*4]
    0x25e87ac: ret
    */
    throw "TODO: reconstruct 0x25e87a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>
// XP2 pending 0x246f7b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::EffectFactory() {
    /* XP2 assembly
    0x246f7b0: push   r14
    0x246f7b2: push   rbx
    0x246f7b3: push   rax
    0x246f7b4: mov    rbx,rdi
    0x246f7b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246f7bc: mov    rax,QWORD PTR [rip+0x16b1f95]        # 3b21758 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>+0xad1b0>
    0x246f7c3: add    rax,0x10
    0x246f7c7: mov    QWORD PTR [rbx],rax
    0x246f7ca: lea    rdi,[rip+0xa27aaf]        # 2e97280 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b50>
    0x246f7d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246f7d6: mov    DWORD PTR [rbx+0x8],eax
    0x246f7d9: add    rsp,0x8
    0x246f7dd: pop    rbx
    0x246f7de: pop    r14
    0x246f7e0: ret
    0x246f7e1: mov    r14,rax
    0x246f7e4: mov    rdi,rbx
    0x246f7e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246f7ec: mov    rdi,r14
    0x246f7ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246f7b0";
}
// XP2 pending 0x246f8d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::~EffectFactory() {
    /* XP2 assembly
    0x246f8d0: push   rbx
    0x246f8d1: mov    rbx,rdi
    0x246f8d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246f8d9: mov    rdi,rbx
    0x246f8dc: pop    rbx
    0x246f8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246f8d0";
}
// XP2 pending 0x246f8f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::GetTypeId() const {
    /* XP2 assembly
    0x246f8f0: mov    eax,DWORD PTR [rdi+0x8]
    0x246f8f3: ret
    */
    throw "TODO: reconstruct 0x246f8f0";
}
// XP2 pending 0x246f900
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::GetTypeName() const {
    /* XP2 assembly
    0x246f900: lea    rax,[rip+0xa27979]        # 2e97280 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b50>
    0x246f907: ret
    */
    throw "TODO: reconstruct 0x246f900";
}
// XP2 pending 0x246f910
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246f910: ret
    */
    throw "TODO: reconstruct 0x246f910";
}
// XP2 pending 0x246f920
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246f920: mov    al,0x1
    0x246f922: ret
    */
    throw "TODO: reconstruct 0x246f920";
}
// XP2 pending 0x246f930
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246f930: push   r15
    0x246f932: push   r14
    0x246f934: push   rbx
    0x246f935: sub    rsp,0x20
    0x246f939: mov    r14,rdx
    0x246f93c: mov    rbx,rdi
    0x246f93f: lea    r15,[rsp+0x8]
    0x246f944: mov    rdi,r15
    0x246f947: call   1e07c40 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::Allocator()@plt>
    0x246f94c: lea    rdi,[rsp+0x10]
    0x246f951: mov    rsi,r15
    0x246f954: call   1f46ba0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesFreshWaterBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesFreshWaterBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesFreshWaterBonus> const&)@plt>
    0x246f959: mov    rdi,QWORD PTR [rsp+0x10]
    0x246f95e: test   rdi,rdi
    0x246f961: je     246f986
    0x246f963: mov    rsi,r14
    0x246f966: call   1e2ad50 <GameEffects::Effects::AdjustCitiesFreshWaterBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246f96b: mov    rax,QWORD PTR [rsp+0x10]
    0x246f970: mov    QWORD PTR [rbx],rax
    0x246f973: mov    rax,QWORD PTR [rsp+0x18]
    0x246f978: mov    QWORD PTR [rbx+0x8],rax
    0x246f97c: xorps  xmm0,xmm0
    0x246f97f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246f984: jmp    246f98c
    0x246f986: xorps  xmm0,xmm0
    0x246f989: movups XMMWORD PTR [rbx],xmm0
    0x246f98c: lea    rdi,[rsp+0x10]
    0x246f991: call   1e56c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::~shared_ptr()@plt>
    0x246f996: lea    rdi,[rsp+0x8]
    0x246f99b: call   1e38560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::~Allocator()@plt>
    0x246f9a0: mov    rax,rbx
    0x246f9a3: add    rsp,0x20
    0x246f9a7: pop    rbx
    0x246f9a8: pop    r14
    0x246f9aa: pop    r15
    0x246f9ac: ret
    0x246f9ad: mov    rbx,rax
    0x246f9b0: lea    rdi,[rsp+0x10]
    0x246f9b5: call   1e56c70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::~shared_ptr()@plt>
    0x246f9ba: jmp    246f9bf
    0x246f9bc: mov    rbx,rax
    0x246f9bf: lea    rdi,[rsp+0x8]
    0x246f9c4: call   1e38560 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::~Allocator()@plt>
    0x246f9c9: mov    rdi,rbx
    0x246f9cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246f930";
}
// XP2 pending 0x246f9e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesFreshWaterBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246f9e0: xor    eax,eax
    0x246f9e2: cmp    QWORD PTR [rsi],0x0
    0x246f9e6: sete   al
    0x246f9e9: lea    eax,[rax+rax*4]
    0x246f9ec: ret
    */
    throw "TODO: reconstruct 0x246f9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>
// XP2 pending 0x246fd10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::EffectFactory() {
    /* XP2 assembly
    0x246fd10: push   r14
    0x246fd12: push   rbx
    0x246fd13: push   rax
    0x246fd14: mov    rbx,rdi
    0x246fd17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246fd1c: mov    rax,QWORD PTR [rip+0x16a25a5]        # 3b122c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>+0x9dc60>
    0x246fd23: add    rax,0x10
    0x246fd27: mov    QWORD PTR [rbx],rax
    0x246fd2a: lea    rdi,[rip+0xa27586]        # 2e972b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b87>
    0x246fd31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x246fd36: mov    DWORD PTR [rbx+0x8],eax
    0x246fd39: add    rsp,0x8
    0x246fd3d: pop    rbx
    0x246fd3e: pop    r14
    0x246fd40: ret
    0x246fd41: mov    r14,rax
    0x246fd44: mov    rdi,rbx
    0x246fd47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246fd4c: mov    rdi,r14
    0x246fd4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246fd10";
}
// XP2 pending 0x246fe30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::~EffectFactory() {
    /* XP2 assembly
    0x246fe30: push   rbx
    0x246fe31: mov    rbx,rdi
    0x246fe34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246fe39: mov    rdi,rbx
    0x246fe3c: pop    rbx
    0x246fe3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x246fe30";
}
// XP2 pending 0x246fe50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::GetTypeId() const {
    /* XP2 assembly
    0x246fe50: mov    eax,DWORD PTR [rdi+0x8]
    0x246fe53: ret
    */
    throw "TODO: reconstruct 0x246fe50";
}
// XP2 pending 0x246fe60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::GetTypeName() const {
    /* XP2 assembly
    0x246fe60: lea    rax,[rip+0xa27450]        # 2e972b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b87>
    0x246fe67: ret
    */
    throw "TODO: reconstruct 0x246fe60";
}
// XP2 pending 0x246fe70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x246fe70: ret
    */
    throw "TODO: reconstruct 0x246fe70";
}
// XP2 pending 0x246fe80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::GetSupportsRemove() const {
    /* XP2 assembly
    0x246fe80: mov    al,0x1
    0x246fe82: ret
    */
    throw "TODO: reconstruct 0x246fe80";
}
// XP2 pending 0x246fe90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x246fe90: push   r15
    0x246fe92: push   r14
    0x246fe94: push   rbx
    0x246fe95: sub    rsp,0x20
    0x246fe99: mov    r14,rdx
    0x246fe9c: mov    rbx,rdi
    0x246fe9f: lea    r15,[rsp+0x8]
    0x246fea4: mov    rdi,r15
    0x246fea7: call   1ee01f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesUrbanDefenses>::Allocator()@plt>
    0x246feac: lea    rdi,[rsp+0x10]
    0x246feb1: mov    rsi,r15
    0x246feb4: call   1e1cb60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesUrbanDefenses> std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesUrbanDefenses>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesUrbanDefenses>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesUrbanDefenses> const&)@plt>
    0x246feb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x246febe: test   rdi,rdi
    0x246fec1: je     246fee6
    0x246fec3: mov    rsi,r14
    0x246fec6: call   1e1c1d0 <GameEffects::Effects::AdjustCitiesUrbanDefenses::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246fecb: mov    rax,QWORD PTR [rsp+0x10]
    0x246fed0: mov    QWORD PTR [rbx],rax
    0x246fed3: mov    rax,QWORD PTR [rsp+0x18]
    0x246fed8: mov    QWORD PTR [rbx+0x8],rax
    0x246fedc: xorps  xmm0,xmm0
    0x246fedf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x246fee4: jmp    246feec
    0x246fee6: xorps  xmm0,xmm0
    0x246fee9: movups XMMWORD PTR [rbx],xmm0
    0x246feec: lea    rdi,[rsp+0x10]
    0x246fef1: call   1e233d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesUrbanDefenses>::~shared_ptr()@plt>
    0x246fef6: lea    rdi,[rsp+0x8]
    0x246fefb: call   1f7b910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesUrbanDefenses>::~Allocator()@plt>
    0x246ff00: mov    rax,rbx
    0x246ff03: add    rsp,0x20
    0x246ff07: pop    rbx
    0x246ff08: pop    r14
    0x246ff0a: pop    r15
    0x246ff0c: ret
    0x246ff0d: mov    rbx,rax
    0x246ff10: lea    rdi,[rsp+0x10]
    0x246ff15: call   1e233d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCitiesUrbanDefenses>::~shared_ptr()@plt>
    0x246ff1a: jmp    246ff1f
    0x246ff1c: mov    rbx,rax
    0x246ff1f: lea    rdi,[rsp+0x8]
    0x246ff24: call   1f7b910 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitiesUrbanDefenses>::~Allocator()@plt>
    0x246ff29: mov    rdi,rbx
    0x246ff2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246fe90";
}
// XP2 pending 0x246ff40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitiesUrbanDefenses>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x246ff40: xor    eax,eax
    0x246ff42: cmp    QWORD PTR [rsi],0x0
    0x246ff46: sete   al
    0x246ff49: lea    eax,[rax+rax*4]
    0x246ff4c: ret
    */
    throw "TODO: reconstruct 0x246ff40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>
// XP2 pending 0x25762a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::EffectFactory() {
    /* XP2 assembly
    0x25762a0: push   r14
    0x25762a2: push   rbx
    0x25762a3: push   rax
    0x25762a4: mov    rbx,rdi
    0x25762a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25762ac: mov    rax,QWORD PTR [rip+0x15a7625]        # 3b1d8d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>+0x8bc70>
    0x25762b3: add    rax,0x10
    0x25762b7: mov    QWORD PTR [rbx],rax
    0x25762ba: lea    rdi,[rip+0x89ba0d]        # 2e11cce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e>
    0x25762c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25762c6: mov    DWORD PTR [rbx+0x8],eax
    0x25762c9: add    rsp,0x8
    0x25762cd: pop    rbx
    0x25762ce: pop    r14
    0x25762d0: ret
    0x25762d1: mov    r14,rax
    0x25762d4: mov    rdi,rbx
    0x25762d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25762dc: mov    rdi,r14
    0x25762df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25762a0";
}
// XP2 pending 0x25763c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::~EffectFactory() {
    /* XP2 assembly
    0x25763c0: push   rbx
    0x25763c1: mov    rbx,rdi
    0x25763c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25763c9: mov    rdi,rbx
    0x25763cc: pop    rbx
    0x25763cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25763c0";
}
// XP2 pending 0x25763e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::GetTypeId() const {
    /* XP2 assembly
    0x25763e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25763e3: ret
    */
    throw "TODO: reconstruct 0x25763e0";
}
// XP2 pending 0x25763f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::GetTypeName() const {
    /* XP2 assembly
    0x25763f0: lea    rax,[rip+0x89b8d7]        # 2e11cce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e>
    0x25763f7: ret
    */
    throw "TODO: reconstruct 0x25763f0";
}
// XP2 pending 0x2576400
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2576400: ret
    */
    throw "TODO: reconstruct 0x2576400";
}
// XP2 pending 0x2576410
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2576410: mov    al,0x1
    0x2576412: ret
    */
    throw "TODO: reconstruct 0x2576410";
}
// XP2 pending 0x2576420
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2576420: push   r15
    0x2576422: push   r14
    0x2576424: push   rbx
    0x2576425: sub    rsp,0x20
    0x2576429: mov    r14,rdx
    0x257642c: mov    rbx,rdi
    0x257642f: lea    r15,[rsp+0x8]
    0x2576434: mov    rdi,r15
    0x2576437: call   1e981c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAirDefenseBonus>::Allocator()@plt>
    0x257643c: lea    rdi,[rsp+0x10]
    0x2576441: mov    rsi,r15
    0x2576444: call   1e6eeb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAirDefenseBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAirDefenseBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAirDefenseBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAirDefenseBonus> const&)@plt>
    0x2576449: mov    rdi,QWORD PTR [rsp+0x10]
    0x257644e: test   rdi,rdi
    0x2576451: je     2576476
    0x2576453: mov    rsi,r14
    0x2576456: call   1f05950 <GameEffects::Effects::AdjustCityAirDefenseBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257645b: mov    rax,QWORD PTR [rsp+0x10]
    0x2576460: mov    QWORD PTR [rbx],rax
    0x2576463: mov    rax,QWORD PTR [rsp+0x18]
    0x2576468: mov    QWORD PTR [rbx+0x8],rax
    0x257646c: xorps  xmm0,xmm0
    0x257646f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2576474: jmp    257647c
    0x2576476: xorps  xmm0,xmm0
    0x2576479: movups XMMWORD PTR [rbx],xmm0
    0x257647c: lea    rdi,[rsp+0x10]
    0x2576481: call   1f2da90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAirDefenseBonus>::~shared_ptr()@plt>
    0x2576486: lea    rdi,[rsp+0x8]
    0x257648b: call   1f7d880 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAirDefenseBonus>::~Allocator()@plt>
    0x2576490: mov    rax,rbx
    0x2576493: add    rsp,0x20
    0x2576497: pop    rbx
    0x2576498: pop    r14
    0x257649a: pop    r15
    0x257649c: ret
    0x257649d: mov    rbx,rax
    0x25764a0: lea    rdi,[rsp+0x10]
    0x25764a5: call   1f2da90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAirDefenseBonus>::~shared_ptr()@plt>
    0x25764aa: jmp    25764af
    0x25764ac: mov    rbx,rax
    0x25764af: lea    rdi,[rsp+0x8]
    0x25764b4: call   1f7d880 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAirDefenseBonus>::~Allocator()@plt>
    0x25764b9: mov    rdi,rbx
    0x25764bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2576420";
}
// XP2 pending 0x25764d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25764d0: xor    eax,eax
    0x25764d2: cmp    QWORD PTR [rsi],0x0
    0x25764d6: sete   al
    0x25764d9: lea    eax,[rax+rax*4]
    0x25764dc: ret
    */
    throw "TODO: reconstruct 0x25764d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>
// XP2 pending 0x2470270
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::EffectFactory() {
    /* XP2 assembly
    0x2470270: push   r14
    0x2470272: push   rbx
    0x2470273: push   rax
    0x2470274: mov    rbx,rdi
    0x2470277: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247027c: mov    rax,QWORD PTR [rip+0x16a6825]        # 3b16aa8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>+0xa2380>
    0x2470283: add    rax,0x10
    0x2470287: mov    QWORD PTR [rbx],rax
    0x247028a: lea    rdi,[rip+0x9a1a62]        # 2e11cf3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x243>
    0x2470291: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2470296: mov    DWORD PTR [rbx+0x8],eax
    0x2470299: add    rsp,0x8
    0x247029d: pop    rbx
    0x247029e: pop    r14
    0x24702a0: ret
    0x24702a1: mov    r14,rax
    0x24702a4: mov    rdi,rbx
    0x24702a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24702ac: mov    rdi,r14
    0x24702af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2470270";
}
// XP2 pending 0x2470390
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::~EffectFactory() {
    /* XP2 assembly
    0x2470390: push   rbx
    0x2470391: mov    rbx,rdi
    0x2470394: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2470399: mov    rdi,rbx
    0x247039c: pop    rbx
    0x247039d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2470390";
}
// XP2 pending 0x24703b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::GetTypeId() const {
    /* XP2 assembly
    0x24703b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24703b3: ret
    */
    throw "TODO: reconstruct 0x24703b0";
}
// XP2 pending 0x24703c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::GetTypeName() const {
    /* XP2 assembly
    0x24703c0: lea    rax,[rip+0x9a192c]        # 2e11cf3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x243>
    0x24703c7: ret
    */
    throw "TODO: reconstruct 0x24703c0";
}
// XP2 pending 0x24703d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24703d0: ret
    */
    throw "TODO: reconstruct 0x24703d0";
}
// XP2 pending 0x24703e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24703e0: mov    al,0x1
    0x24703e2: ret
    */
    throw "TODO: reconstruct 0x24703e0";
}
// XP2 pending 0x24703f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24703f0: push   r15
    0x24703f2: push   r14
    0x24703f4: push   rbx
    0x24703f5: sub    rsp,0x20
    0x24703f9: mov    r14,rdx
    0x24703fc: mov    rbx,rdi
    0x24703ff: lea    r15,[rsp+0x8]
    0x2470404: mov    rdi,r15
    0x2470407: call   1e4ffd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::Allocator()@plt>
    0x247040c: lea    rdi,[rsp+0x10]
    0x2470411: mov    rsi,r15
    0x2470414: call   1f2f9d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction> const&)@plt>
    0x2470419: mov    rdi,QWORD PTR [rsp+0x10]
    0x247041e: test   rdi,rdi
    0x2470421: je     2470446
    0x2470423: mov    rsi,r14
    0x2470426: call   1ecbaa0 <GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247042b: mov    rax,QWORD PTR [rsp+0x10]
    0x2470430: mov    QWORD PTR [rbx],rax
    0x2470433: mov    rax,QWORD PTR [rsp+0x18]
    0x2470438: mov    QWORD PTR [rbx+0x8],rax
    0x247043c: xorps  xmm0,xmm0
    0x247043f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2470444: jmp    247044c
    0x2470446: xorps  xmm0,xmm0
    0x2470449: movups XMMWORD PTR [rbx],xmm0
    0x247044c: lea    rdi,[rsp+0x10]
    0x2470451: call   1ec0b20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::~shared_ptr()@plt>
    0x2470456: lea    rdi,[rsp+0x8]
    0x247045b: call   1eed8f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::~Allocator()@plt>
    0x2470460: mov    rax,rbx
    0x2470463: add    rsp,0x20
    0x2470467: pop    rbx
    0x2470468: pop    r14
    0x247046a: pop    r15
    0x247046c: ret
    0x247046d: mov    rbx,rax
    0x2470470: lea    rdi,[rsp+0x10]
    0x2470475: call   1ec0b20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::~shared_ptr()@plt>
    0x247047a: jmp    247047f
    0x247047c: mov    rbx,rax
    0x247047f: lea    rdi,[rsp+0x8]
    0x2470484: call   1eed8f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::~Allocator()@plt>
    0x2470489: mov    rdi,rbx
    0x247048c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24703f0";
}
// XP2 pending 0x24704a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24704a0: xor    eax,eax
    0x24704a2: cmp    QWORD PTR [rsi],0x0
    0x24704a6: sete   al
    0x24704a9: lea    eax,[rax+rax*4]
    0x24704ac: ret
    */
    throw "TODO: reconstruct 0x24704a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>
// XP2 pending 0x2576800
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::EffectFactory() {
    /* XP2 assembly
    0x2576800: push   r14
    0x2576802: push   rbx
    0x2576803: push   rax
    0x2576804: mov    rbx,rdi
    0x2576807: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257680c: mov    rax,QWORD PTR [rip+0x15a8005]        # 3b1e818 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>+0x8caf0>
    0x2576813: add    rax,0x10
    0x2576817: mov    QWORD PTR [rbx],rax
    0x257681a: lea    rdi,[rip+0x92757a]        # 2e9dd9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x866b>
    0x2576821: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2576826: mov    DWORD PTR [rbx+0x8],eax
    0x2576829: add    rsp,0x8
    0x257682d: pop    rbx
    0x257682e: pop    r14
    0x2576830: ret
    0x2576831: mov    r14,rax
    0x2576834: mov    rdi,rbx
    0x2576837: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257683c: mov    rdi,r14
    0x257683f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2576800";
}
// XP2 pending 0x2576920
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::~EffectFactory() {
    /* XP2 assembly
    0x2576920: push   rbx
    0x2576921: mov    rbx,rdi
    0x2576924: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2576929: mov    rdi,rbx
    0x257692c: pop    rbx
    0x257692d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2576920";
}
// XP2 pending 0x2576940
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::GetTypeId() const {
    /* XP2 assembly
    0x2576940: mov    eax,DWORD PTR [rdi+0x8]
    0x2576943: ret
    */
    throw "TODO: reconstruct 0x2576940";
}
// XP2 pending 0x2576950
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::GetTypeName() const {
    /* XP2 assembly
    0x2576950: lea    rax,[rip+0x927444]        # 2e9dd9b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x866b>
    0x2576957: ret
    */
    throw "TODO: reconstruct 0x2576950";
}
// XP2 pending 0x2576960
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2576960: ret
    */
    throw "TODO: reconstruct 0x2576960";
}
// XP2 pending 0x2576970
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2576970: mov    al,0x1
    0x2576972: ret
    */
    throw "TODO: reconstruct 0x2576970";
}
// XP2 pending 0x2576980
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2576980: push   r15
    0x2576982: push   r14
    0x2576984: push   rbx
    0x2576985: sub    rsp,0x20
    0x2576989: mov    r14,rdx
    0x257698c: mov    rbx,rdi
    0x257698f: lea    r15,[rsp+0x8]
    0x2576994: mov    rdi,r15
    0x2576997: call   1e9c1f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllYieldsChange>::Allocator()@plt>
    0x257699c: lea    rdi,[rsp+0x10]
    0x25769a1: mov    rsi,r15
    0x25769a4: call   1f92b70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllYieldsChange> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllYieldsChange>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllYieldsChange>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllYieldsChange> const&)@plt>
    0x25769a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25769ae: test   rdi,rdi
    0x25769b1: je     25769d6
    0x25769b3: mov    rsi,r14
    0x25769b6: call   1ec94a0 <GameEffects::Effects::AdjustCityAllYieldsChange::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25769bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25769c0: mov    QWORD PTR [rbx],rax
    0x25769c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25769c8: mov    QWORD PTR [rbx+0x8],rax
    0x25769cc: xorps  xmm0,xmm0
    0x25769cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25769d4: jmp    25769dc
    0x25769d6: xorps  xmm0,xmm0
    0x25769d9: movups XMMWORD PTR [rbx],xmm0
    0x25769dc: lea    rdi,[rsp+0x10]
    0x25769e1: call   1e2ffd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllYieldsChange>::~shared_ptr()@plt>
    0x25769e6: lea    rdi,[rsp+0x8]
    0x25769eb: call   1ef6af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllYieldsChange>::~Allocator()@plt>
    0x25769f0: mov    rax,rbx
    0x25769f3: add    rsp,0x20
    0x25769f7: pop    rbx
    0x25769f8: pop    r14
    0x25769fa: pop    r15
    0x25769fc: ret
    0x25769fd: mov    rbx,rax
    0x2576a00: lea    rdi,[rsp+0x10]
    0x2576a05: call   1e2ffd0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllYieldsChange>::~shared_ptr()@plt>
    0x2576a0a: jmp    2576a0f
    0x2576a0c: mov    rbx,rax
    0x2576a0f: lea    rdi,[rsp+0x8]
    0x2576a14: call   1ef6af0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllYieldsChange>::~Allocator()@plt>
    0x2576a19: mov    rdi,rbx
    0x2576a1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2576980";
}
// XP2 pending 0x2576a30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllYieldsChange>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2576a30: xor    eax,eax
    0x2576a32: cmp    QWORD PTR [rsi],0x0
    0x2576a36: sete   al
    0x2576a39: lea    eax,[rax+rax*4]
    0x2576a3c: ret
    */
    throw "TODO: reconstruct 0x2576a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>
// XP2 pending 0x2576d60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::EffectFactory() {
    /* XP2 assembly
    0x2576d60: push   r14
    0x2576d62: push   rbx
    0x2576d63: push   rax
    0x2576d64: mov    rbx,rdi
    0x2576d67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2576d6c: mov    rax,QWORD PTR [rip+0x15928cd]        # 3b09640 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>+0x77858>
    0x2576d73: add    rax,0x10
    0x2576d77: mov    QWORD PTR [rbx],rax
    0x2576d7a: lea    rdi,[rip+0x92703f]        # 2e9ddc0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8690>
    0x2576d81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2576d86: mov    DWORD PTR [rbx+0x8],eax
    0x2576d89: add    rsp,0x8
    0x2576d8d: pop    rbx
    0x2576d8e: pop    r14
    0x2576d90: ret
    0x2576d91: mov    r14,rax
    0x2576d94: mov    rdi,rbx
    0x2576d97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2576d9c: mov    rdi,r14
    0x2576d9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2576d60";
}
// XP2 pending 0x2576e80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::~EffectFactory() {
    /* XP2 assembly
    0x2576e80: push   rbx
    0x2576e81: mov    rbx,rdi
    0x2576e84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2576e89: mov    rdi,rbx
    0x2576e8c: pop    rbx
    0x2576e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2576e80";
}
// XP2 pending 0x2576ea0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::GetTypeId() const {
    /* XP2 assembly
    0x2576ea0: mov    eax,DWORD PTR [rdi+0x8]
    0x2576ea3: ret
    */
    throw "TODO: reconstruct 0x2576ea0";
}
// XP2 pending 0x2576eb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::GetTypeName() const {
    /* XP2 assembly
    0x2576eb0: lea    rax,[rip+0x926f09]        # 2e9ddc0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8690>
    0x2576eb7: ret
    */
    throw "TODO: reconstruct 0x2576eb0";
}
// XP2 pending 0x2576ec0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2576ec0: ret
    */
    throw "TODO: reconstruct 0x2576ec0";
}
// XP2 pending 0x2576ed0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2576ed0: mov    al,0x1
    0x2576ed2: ret
    */
    throw "TODO: reconstruct 0x2576ed0";
}
// XP2 pending 0x2576ee0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2576ee0: push   r15
    0x2576ee2: push   r14
    0x2576ee4: push   rbx
    0x2576ee5: sub    rsp,0x20
    0x2576ee9: mov    r14,rdx
    0x2576eec: mov    rbx,rdi
    0x2576eef: lea    r15,[rsp+0x8]
    0x2576ef4: mov    rdi,r15
    0x2576ef7: call   1e656c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedImprovement>::Allocator()@plt>
    0x2576efc: lea    rdi,[rsp+0x10]
    0x2576f01: mov    rsi,r15
    0x2576f04: call   1f7cc90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedImprovement> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedImprovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedImprovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedImprovement> const&)@plt>
    0x2576f09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2576f0e: test   rdi,rdi
    0x2576f11: je     2576f36
    0x2576f13: mov    rsi,r14
    0x2576f16: call   1e36bb0 <GameEffects::Effects::AdjustCityAllowedImprovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2576f1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2576f20: mov    QWORD PTR [rbx],rax
    0x2576f23: mov    rax,QWORD PTR [rsp+0x18]
    0x2576f28: mov    QWORD PTR [rbx+0x8],rax
    0x2576f2c: xorps  xmm0,xmm0
    0x2576f2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2576f34: jmp    2576f3c
    0x2576f36: xorps  xmm0,xmm0
    0x2576f39: movups XMMWORD PTR [rbx],xmm0
    0x2576f3c: lea    rdi,[rsp+0x10]
    0x2576f41: call   1e474c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedImprovement>::~shared_ptr()@plt>
    0x2576f46: lea    rdi,[rsp+0x8]
    0x2576f4b: call   1ef6610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedImprovement>::~Allocator()@plt>
    0x2576f50: mov    rax,rbx
    0x2576f53: add    rsp,0x20
    0x2576f57: pop    rbx
    0x2576f58: pop    r14
    0x2576f5a: pop    r15
    0x2576f5c: ret
    0x2576f5d: mov    rbx,rax
    0x2576f60: lea    rdi,[rsp+0x10]
    0x2576f65: call   1e474c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedImprovement>::~shared_ptr()@plt>
    0x2576f6a: jmp    2576f6f
    0x2576f6c: mov    rbx,rax
    0x2576f6f: lea    rdi,[rsp+0x8]
    0x2576f74: call   1ef6610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedImprovement>::~Allocator()@plt>
    0x2576f79: mov    rdi,rbx
    0x2576f7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2576ee0";
}
// XP2 pending 0x2576f90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2576f90: xor    eax,eax
    0x2576f92: cmp    QWORD PTR [rsi],0x0
    0x2576f96: sete   al
    0x2576f99: lea    eax,[rax+rax*4]
    0x2576f9c: ret
    */
    throw "TODO: reconstruct 0x2576f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>
// XP2 pending 0x25772c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::EffectFactory() {
    /* XP2 assembly
    0x25772c0: push   r14
    0x25772c2: push   rbx
    0x25772c3: push   rax
    0x25772c4: mov    rbx,rdi
    0x25772c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25772cc: mov    rax,QWORD PTR [rip+0x15a68ed]        # 3b1dbc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>+0x8bd18>
    0x25772d3: add    rax,0x10
    0x25772d7: mov    QWORD PTR [rbx],rax
    0x25772da: lea    rdi,[rip+0x926b06]        # 2e9dde7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86b7>
    0x25772e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25772e6: mov    DWORD PTR [rbx+0x8],eax
    0x25772e9: add    rsp,0x8
    0x25772ed: pop    rbx
    0x25772ee: pop    r14
    0x25772f0: ret
    0x25772f1: mov    r14,rax
    0x25772f4: mov    rdi,rbx
    0x25772f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25772fc: mov    rdi,r14
    0x25772ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25772c0";
}
// XP2 pending 0x25773e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::~EffectFactory() {
    /* XP2 assembly
    0x25773e0: push   rbx
    0x25773e1: mov    rbx,rdi
    0x25773e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25773e9: mov    rdi,rbx
    0x25773ec: pop    rbx
    0x25773ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25773e0";
}
// XP2 pending 0x2577400
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::GetTypeId() const {
    /* XP2 assembly
    0x2577400: mov    eax,DWORD PTR [rdi+0x8]
    0x2577403: ret
    */
    throw "TODO: reconstruct 0x2577400";
}
// XP2 pending 0x2577410
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::GetTypeName() const {
    /* XP2 assembly
    0x2577410: lea    rax,[rip+0x9269d0]        # 2e9dde7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86b7>
    0x2577417: ret
    */
    throw "TODO: reconstruct 0x2577410";
}
// XP2 pending 0x2577420
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2577420: ret
    */
    throw "TODO: reconstruct 0x2577420";
}
// XP2 pending 0x2577430
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2577430: mov    al,0x1
    0x2577432: ret
    */
    throw "TODO: reconstruct 0x2577430";
}
// XP2 pending 0x2577440
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2577440: push   r15
    0x2577442: push   r14
    0x2577444: push   rbx
    0x2577445: sub    rsp,0x20
    0x2577449: mov    r14,rdx
    0x257744c: mov    rbx,rdi
    0x257744f: lea    r15,[rsp+0x8]
    0x2577454: mov    rdi,r15
    0x2577457: call   1e7e7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::Allocator()@plt>
    0x257745c: lea    rdi,[rsp+0x10]
    0x2577461: mov    rsi,r15
    0x2577464: call   1f691c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking> const&)@plt>
    0x2577469: mov    rdi,QWORD PTR [rsp+0x10]
    0x257746e: test   rdi,rdi
    0x2577471: je     2577496
    0x2577473: mov    rsi,r14
    0x2577476: call   1e37740 <GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257747b: mov    rax,QWORD PTR [rsp+0x10]
    0x2577480: mov    QWORD PTR [rbx],rax
    0x2577483: mov    rax,QWORD PTR [rsp+0x18]
    0x2577488: mov    QWORD PTR [rbx+0x8],rax
    0x257748c: xorps  xmm0,xmm0
    0x257748f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2577494: jmp    257749c
    0x2577496: xorps  xmm0,xmm0
    0x2577499: movups XMMWORD PTR [rbx],xmm0
    0x257749c: lea    rdi,[rsp+0x10]
    0x25774a1: call   1f4baa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::~shared_ptr()@plt>
    0x25774a6: lea    rdi,[rsp+0x8]
    0x25774ab: call   1f02490 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::~Allocator()@plt>
    0x25774b0: mov    rax,rbx
    0x25774b3: add    rsp,0x20
    0x25774b7: pop    rbx
    0x25774b8: pop    r14
    0x25774ba: pop    r15
    0x25774bc: ret
    0x25774bd: mov    rbx,rax
    0x25774c0: lea    rdi,[rsp+0x10]
    0x25774c5: call   1f4baa0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::~shared_ptr()@plt>
    0x25774ca: jmp    25774cf
    0x25774cc: mov    rbx,rax
    0x25774cf: lea    rdi,[rsp+0x8]
    0x25774d4: call   1f02490 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::~Allocator()@plt>
    0x25774d9: mov    rdi,rbx
    0x25774dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2577440";
}
// XP2 pending 0x25774f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25774f0: xor    eax,eax
    0x25774f2: cmp    QWORD PTR [rsi],0x0
    0x25774f6: sete   al
    0x25774f9: lea    eax,[rax+rax*4]
    0x25774fc: ret
    */
    throw "TODO: reconstruct 0x25774f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>
// XP2 pending 0x2577820
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::EffectFactory() {
    /* XP2 assembly
    0x2577820: push   r14
    0x2577822: push   rbx
    0x2577823: push   rax
    0x2577824: mov    rbx,rdi
    0x2577827: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257782c: mov    rax,QWORD PTR [rip+0x159cd5d]        # 3b14590 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>+0x82628>
    0x2577833: add    rax,0x10
    0x2577837: mov    QWORD PTR [rbx],rax
    0x257783a: lea    rdi,[rip+0x9265dc]        # 2e9de1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86ed>
    0x2577841: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2577846: mov    DWORD PTR [rbx+0x8],eax
    0x2577849: add    rsp,0x8
    0x257784d: pop    rbx
    0x257784e: pop    r14
    0x2577850: ret
    0x2577851: mov    r14,rax
    0x2577854: mov    rdi,rbx
    0x2577857: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257785c: mov    rdi,r14
    0x257785f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2577820";
}
// XP2 pending 0x2577940
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::~EffectFactory() {
    /* XP2 assembly
    0x2577940: push   rbx
    0x2577941: mov    rbx,rdi
    0x2577944: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2577949: mov    rdi,rbx
    0x257794c: pop    rbx
    0x257794d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2577940";
}
// XP2 pending 0x2577960
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::GetTypeId() const {
    /* XP2 assembly
    0x2577960: mov    eax,DWORD PTR [rdi+0x8]
    0x2577963: ret
    */
    throw "TODO: reconstruct 0x2577960";
}
// XP2 pending 0x2577970
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::GetTypeName() const {
    /* XP2 assembly
    0x2577970: lea    rax,[rip+0x9264a6]        # 2e9de1d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x86ed>
    0x2577977: ret
    */
    throw "TODO: reconstruct 0x2577970";
}
// XP2 pending 0x2577980
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2577980: ret
    */
    throw "TODO: reconstruct 0x2577980";
}
// XP2 pending 0x2577990
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2577990: mov    al,0x1
    0x2577992: ret
    */
    throw "TODO: reconstruct 0x2577990";
}
// XP2 pending 0x25779a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25779a0: push   r15
    0x25779a2: push   r14
    0x25779a4: push   rbx
    0x25779a5: sub    rsp,0x20
    0x25779a9: mov    r14,rdx
    0x25779ac: mov    rbx,rdi
    0x25779af: lea    r15,[rsp+0x8]
    0x25779b4: mov    rdi,r15
    0x25779b7: call   1ea4fa0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAlwaysLoyal>::Allocator()@plt>
    0x25779bc: lea    rdi,[rsp+0x10]
    0x25779c1: mov    rsi,r15
    0x25779c4: call   1f793f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAlwaysLoyal> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAlwaysLoyal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAlwaysLoyal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAlwaysLoyal> const&)@plt>
    0x25779c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25779ce: test   rdi,rdi
    0x25779d1: je     25779f6
    0x25779d3: mov    rsi,r14
    0x25779d6: call   1f6dd40 <GameEffects::Effects::AdjustCityAlwaysLoyal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25779db: mov    rax,QWORD PTR [rsp+0x10]
    0x25779e0: mov    QWORD PTR [rbx],rax
    0x25779e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25779e8: mov    QWORD PTR [rbx+0x8],rax
    0x25779ec: xorps  xmm0,xmm0
    0x25779ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25779f4: jmp    25779fc
    0x25779f6: xorps  xmm0,xmm0
    0x25779f9: movups XMMWORD PTR [rbx],xmm0
    0x25779fc: lea    rdi,[rsp+0x10]
    0x2577a01: call   1e85d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAlwaysLoyal>::~shared_ptr()@plt>
    0x2577a06: lea    rdi,[rsp+0x8]
    0x2577a0b: call   1f56380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAlwaysLoyal>::~Allocator()@plt>
    0x2577a10: mov    rax,rbx
    0x2577a13: add    rsp,0x20
    0x2577a17: pop    rbx
    0x2577a18: pop    r14
    0x2577a1a: pop    r15
    0x2577a1c: ret
    0x2577a1d: mov    rbx,rax
    0x2577a20: lea    rdi,[rsp+0x10]
    0x2577a25: call   1e85d60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAlwaysLoyal>::~shared_ptr()@plt>
    0x2577a2a: jmp    2577a2f
    0x2577a2c: mov    rbx,rax
    0x2577a2f: lea    rdi,[rsp+0x8]
    0x2577a34: call   1f56380 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAlwaysLoyal>::~Allocator()@plt>
    0x2577a39: mov    rdi,rbx
    0x2577a3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25779a0";
}
// XP2 pending 0x2577a50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAlwaysLoyal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2577a50: xor    eax,eax
    0x2577a52: cmp    QWORD PTR [rsi],0x0
    0x2577a56: sete   al
    0x2577a59: lea    eax,[rax+rax*4]
    0x2577a5c: ret
    */
    throw "TODO: reconstruct 0x2577a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>
// XP2 pending 0x24707f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::EffectFactory() {
    /* XP2 assembly
    0x24707f0: push   r14
    0x24707f2: push   rbx
    0x24707f3: push   rax
    0x24707f4: mov    rbx,rdi
    0x24707f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24707fc: mov    rax,QWORD PTR [rip+0x16a6825]        # 3b17028 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>+0xa2840>
    0x2470803: add    rax,0x10
    0x2470807: mov    QWORD PTR [rbx],rax
    0x247080a: lea    rdi,[rip+0xa26adb]        # 2e972ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bbc>
    0x2470811: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2470816: mov    DWORD PTR [rbx+0x8],eax
    0x2470819: add    rsp,0x8
    0x247081d: pop    rbx
    0x247081e: pop    r14
    0x2470820: ret
    0x2470821: mov    r14,rax
    0x2470824: mov    rdi,rbx
    0x2470827: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247082c: mov    rdi,r14
    0x247082f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24707f0";
}
// XP2 pending 0x2470910
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::~EffectFactory() {
    /* XP2 assembly
    0x2470910: push   rbx
    0x2470911: mov    rbx,rdi
    0x2470914: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2470919: mov    rdi,rbx
    0x247091c: pop    rbx
    0x247091d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2470910";
}
// XP2 pending 0x2470930
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::GetTypeId() const {
    /* XP2 assembly
    0x2470930: mov    eax,DWORD PTR [rdi+0x8]
    0x2470933: ret
    */
    throw "TODO: reconstruct 0x2470930";
}
// XP2 pending 0x2470940
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::GetTypeName() const {
    /* XP2 assembly
    0x2470940: lea    rax,[rip+0xa269a5]        # 2e972ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bbc>
    0x2470947: ret
    */
    throw "TODO: reconstruct 0x2470940";
}
// XP2 pending 0x2470950
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2470950: ret
    */
    throw "TODO: reconstruct 0x2470950";
}
// XP2 pending 0x2470960
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2470960: mov    al,0x1
    0x2470962: ret
    */
    throw "TODO: reconstruct 0x2470960";
}
// XP2 pending 0x2470970
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2470970: push   r15
    0x2470972: push   r14
    0x2470974: push   rbx
    0x2470975: sub    rsp,0x20
    0x2470979: mov    r14,rdx
    0x247097c: mov    rbx,rdi
    0x247097f: lea    r15,[rsp+0x8]
    0x2470984: mov    rdi,r15
    0x2470987: call   1ead520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::Allocator()@plt>
    0x247098c: lea    rdi,[rsp+0x10]
    0x2470991: mov    rsi,r15
    0x2470994: call   1edf420 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromCityStates> const&)@plt>
    0x2470999: mov    rdi,QWORD PTR [rsp+0x10]
    0x247099e: test   rdi,rdi
    0x24709a1: je     24709c6
    0x24709a3: mov    rsi,r14
    0x24709a6: call   1e57600 <GameEffects::Effects::AdjustCityAmenitiesFromCityStates::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24709ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24709b0: mov    QWORD PTR [rbx],rax
    0x24709b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24709b8: mov    QWORD PTR [rbx+0x8],rax
    0x24709bc: xorps  xmm0,xmm0
    0x24709bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24709c4: jmp    24709cc
    0x24709c6: xorps  xmm0,xmm0
    0x24709c9: movups XMMWORD PTR [rbx],xmm0
    0x24709cc: lea    rdi,[rsp+0x10]
    0x24709d1: call   1e72900 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::~shared_ptr()@plt>
    0x24709d6: lea    rdi,[rsp+0x8]
    0x24709db: call   1e60610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::~Allocator()@plt>
    0x24709e0: mov    rax,rbx
    0x24709e3: add    rsp,0x20
    0x24709e7: pop    rbx
    0x24709e8: pop    r14
    0x24709ea: pop    r15
    0x24709ec: ret
    0x24709ed: mov    rbx,rax
    0x24709f0: lea    rdi,[rsp+0x10]
    0x24709f5: call   1e72900 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::~shared_ptr()@plt>
    0x24709fa: jmp    24709ff
    0x24709fc: mov    rbx,rax
    0x24709ff: lea    rdi,[rsp+0x8]
    0x2470a04: call   1e60610 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::~Allocator()@plt>
    0x2470a09: mov    rdi,rbx
    0x2470a0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2470970";
}
// XP2 pending 0x2470a20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2470a20: xor    eax,eax
    0x2470a22: cmp    QWORD PTR [rsi],0x0
    0x2470a26: sete   al
    0x2470a29: lea    eax,[rax+rax*4]
    0x2470a2c: ret
    */
    throw "TODO: reconstruct 0x2470a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>
// XP2 pending 0x2577d80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::EffectFactory() {
    /* XP2 assembly
    0x2577d80: push   r14
    0x2577d82: push   rbx
    0x2577d83: push   rax
    0x2577d84: mov    rbx,rdi
    0x2577d87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2577d8c: mov    rax,QWORD PTR [rip+0x159a155]        # 3b11ee8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>+0x7fec0>
    0x2577d93: add    rax,0x10
    0x2577d97: mov    QWORD PTR [rbx],rax
    0x2577d9a: lea    rdi,[rip+0x899fd3]        # 2e11d74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c4>
    0x2577da1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2577da6: mov    DWORD PTR [rbx+0x8],eax
    0x2577da9: add    rsp,0x8
    0x2577dad: pop    rbx
    0x2577dae: pop    r14
    0x2577db0: ret
    0x2577db1: mov    r14,rax
    0x2577db4: mov    rdi,rbx
    0x2577db7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2577dbc: mov    rdi,r14
    0x2577dbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2577d80";
}
// XP2 pending 0x2577ea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::~EffectFactory() {
    /* XP2 assembly
    0x2577ea0: push   rbx
    0x2577ea1: mov    rbx,rdi
    0x2577ea4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2577ea9: mov    rdi,rbx
    0x2577eac: pop    rbx
    0x2577ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2577ea0";
}
// XP2 pending 0x2577ec0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::GetTypeId() const {
    /* XP2 assembly
    0x2577ec0: mov    eax,DWORD PTR [rdi+0x8]
    0x2577ec3: ret
    */
    throw "TODO: reconstruct 0x2577ec0";
}
// XP2 pending 0x2577ed0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::GetTypeName() const {
    /* XP2 assembly
    0x2577ed0: lea    rax,[rip+0x899e9d]        # 2e11d74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c4>
    0x2577ed7: ret
    */
    throw "TODO: reconstruct 0x2577ed0";
}
// XP2 pending 0x2577ee0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2577ee0: ret
    */
    throw "TODO: reconstruct 0x2577ee0";
}
// XP2 pending 0x2577ef0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2577ef0: mov    al,0x1
    0x2577ef2: ret
    */
    throw "TODO: reconstruct 0x2577ef0";
}
// XP2 pending 0x2577f00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2577f00: push   r15
    0x2577f02: push   r14
    0x2577f04: push   rbx
    0x2577f05: sub    rsp,0x20
    0x2577f09: mov    r14,rdx
    0x2577f0c: mov    rbx,rdi
    0x2577f0f: lea    r15,[rsp+0x8]
    0x2577f14: mov    rdi,r15
    0x2577f17: call   1f46790 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::Allocator()@plt>
    0x2577f1c: lea    rdi,[rsp+0x10]
    0x2577f21: mov    rsi,r15
    0x2577f24: call   1ec62c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGovernors> const&)@plt>
    0x2577f29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2577f2e: test   rdi,rdi
    0x2577f31: je     2577f56
    0x2577f33: mov    rsi,r14
    0x2577f36: call   1eb60e0 <GameEffects::Effects::AdjustCityAmenitiesFromGovernors::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2577f3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2577f40: mov    QWORD PTR [rbx],rax
    0x2577f43: mov    rax,QWORD PTR [rsp+0x18]
    0x2577f48: mov    QWORD PTR [rbx+0x8],rax
    0x2577f4c: xorps  xmm0,xmm0
    0x2577f4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2577f54: jmp    2577f5c
    0x2577f56: xorps  xmm0,xmm0
    0x2577f59: movups XMMWORD PTR [rbx],xmm0
    0x2577f5c: lea    rdi,[rsp+0x10]
    0x2577f61: call   1eecb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::~shared_ptr()@plt>
    0x2577f66: lea    rdi,[rsp+0x8]
    0x2577f6b: call   1fa44f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::~Allocator()@plt>
    0x2577f70: mov    rax,rbx
    0x2577f73: add    rsp,0x20
    0x2577f77: pop    rbx
    0x2577f78: pop    r14
    0x2577f7a: pop    r15
    0x2577f7c: ret
    0x2577f7d: mov    rbx,rax
    0x2577f80: lea    rdi,[rsp+0x10]
    0x2577f85: call   1eecb40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::~shared_ptr()@plt>
    0x2577f8a: jmp    2577f8f
    0x2577f8c: mov    rbx,rax
    0x2577f8f: lea    rdi,[rsp+0x8]
    0x2577f94: call   1fa44f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::~Allocator()@plt>
    0x2577f99: mov    rdi,rbx
    0x2577f9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2577f00";
}
// XP2 pending 0x2577fb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGovernors>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2577fb0: xor    eax,eax
    0x2577fb2: cmp    QWORD PTR [rsi],0x0
    0x2577fb6: sete   al
    0x2577fb9: lea    eax,[rax+rax*4]
    0x2577fbc: ret
    */
    throw "TODO: reconstruct 0x2577fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>
// XP2 pending 0x2470d50
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::EffectFactory() {
    /* XP2 assembly
    0x2470d50: push   r14
    0x2470d52: push   rbx
    0x2470d53: push   rax
    0x2470d54: mov    rbx,rdi
    0x2470d57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2470d5c: mov    rax,QWORD PTR [rip+0x169af55]        # 3b0bcb8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>+0x97410>
    0x2470d63: add    rax,0x10
    0x2470d67: mov    QWORD PTR [rbx],rax
    0x2470d6a: lea    rdi,[rip+0xa265a9]        # 2e9731a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bea>
    0x2470d71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2470d76: mov    DWORD PTR [rbx+0x8],eax
    0x2470d79: add    rsp,0x8
    0x2470d7d: pop    rbx
    0x2470d7e: pop    r14
    0x2470d80: ret
    0x2470d81: mov    r14,rax
    0x2470d84: mov    rdi,rbx
    0x2470d87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2470d8c: mov    rdi,r14
    0x2470d8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2470d50";
}
// XP2 pending 0x2470e70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::~EffectFactory() {
    /* XP2 assembly
    0x2470e70: push   rbx
    0x2470e71: mov    rbx,rdi
    0x2470e74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2470e79: mov    rdi,rbx
    0x2470e7c: pop    rbx
    0x2470e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2470e70";
}
// XP2 pending 0x2470e90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::GetTypeId() const {
    /* XP2 assembly
    0x2470e90: mov    eax,DWORD PTR [rdi+0x8]
    0x2470e93: ret
    */
    throw "TODO: reconstruct 0x2470e90";
}
// XP2 pending 0x2470ea0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::GetTypeName() const {
    /* XP2 assembly
    0x2470ea0: lea    rax,[rip+0xa26473]        # 2e9731a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bea>
    0x2470ea7: ret
    */
    throw "TODO: reconstruct 0x2470ea0";
}
// XP2 pending 0x2470eb0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2470eb0: ret
    */
    throw "TODO: reconstruct 0x2470eb0";
}
// XP2 pending 0x2470ec0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2470ec0: mov    al,0x1
    0x2470ec2: ret
    */
    throw "TODO: reconstruct 0x2470ec0";
}
// XP2 pending 0x2470ed0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2470ed0: push   r15
    0x2470ed2: push   r14
    0x2470ed4: push   rbx
    0x2470ed5: sub    rsp,0x20
    0x2470ed9: mov    r14,rdx
    0x2470edc: mov    rbx,rdi
    0x2470edf: lea    r15,[rsp+0x8]
    0x2470ee4: mov    rdi,r15
    0x2470ee7: call   1f4a460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::Allocator()@plt>
    0x2470eec: lea    rdi,[rsp+0x10]
    0x2470ef1: mov    rsi,r15
    0x2470ef4: call   1fa56b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople> const&)@plt>
    0x2470ef9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2470efe: test   rdi,rdi
    0x2470f01: je     2470f26
    0x2470f03: mov    rsi,r14
    0x2470f06: call   1e947b0 <GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2470f0b: mov    rax,QWORD PTR [rsp+0x10]
    0x2470f10: mov    QWORD PTR [rbx],rax
    0x2470f13: mov    rax,QWORD PTR [rsp+0x18]
    0x2470f18: mov    QWORD PTR [rbx+0x8],rax
    0x2470f1c: xorps  xmm0,xmm0
    0x2470f1f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2470f24: jmp    2470f2c
    0x2470f26: xorps  xmm0,xmm0
    0x2470f29: movups XMMWORD PTR [rbx],xmm0
    0x2470f2c: lea    rdi,[rsp+0x10]
    0x2470f31: call   1e91820 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::~shared_ptr()@plt>
    0x2470f36: lea    rdi,[rsp+0x8]
    0x2470f3b: call   1f28a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::~Allocator()@plt>
    0x2470f40: mov    rax,rbx
    0x2470f43: add    rsp,0x20
    0x2470f47: pop    rbx
    0x2470f48: pop    r14
    0x2470f4a: pop    r15
    0x2470f4c: ret
    0x2470f4d: mov    rbx,rax
    0x2470f50: lea    rdi,[rsp+0x10]
    0x2470f55: call   1e91820 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::~shared_ptr()@plt>
    0x2470f5a: jmp    2470f5f
    0x2470f5c: mov    rbx,rax
    0x2470f5f: lea    rdi,[rsp+0x8]
    0x2470f64: call   1f28a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::~Allocator()@plt>
    0x2470f69: mov    rdi,rbx
    0x2470f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2470ed0";
}
// XP2 pending 0x2470f80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2470f80: xor    eax,eax
    0x2470f82: cmp    QWORD PTR [rsi],0x0
    0x2470f86: sete   al
    0x2470f89: lea    eax,[rax+rax*4]
    0x2470f8c: ret
    */
    throw "TODO: reconstruct 0x2470f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>
// XP2 pending 0x24712b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::EffectFactory() {
    /* XP2 assembly
    0x24712b0: push   r14
    0x24712b2: push   rbx
    0x24712b3: push   rax
    0x24712b4: mov    rbx,rdi
    0x24712b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24712bc: mov    rax,QWORD PTR [rip+0x169d525]        # 3b0e7e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>+0x99e80>
    0x24712c3: add    rax,0x10
    0x24712c7: mov    QWORD PTR [rbx],rax
    0x24712ca: lea    rdi,[rip+0x9a0a78]        # 2e11d49 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x299>
    0x24712d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24712d6: mov    DWORD PTR [rbx+0x8],eax
    0x24712d9: add    rsp,0x8
    0x24712dd: pop    rbx
    0x24712de: pop    r14
    0x24712e0: ret
    0x24712e1: mov    r14,rax
    0x24712e4: mov    rdi,rbx
    0x24712e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24712ec: mov    rdi,r14
    0x24712ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24712b0";
}
// XP2 pending 0x24713d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::~EffectFactory() {
    /* XP2 assembly
    0x24713d0: push   rbx
    0x24713d1: mov    rbx,rdi
    0x24713d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24713d9: mov    rdi,rbx
    0x24713dc: pop    rbx
    0x24713dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24713d0";
}
// XP2 pending 0x24713f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::GetTypeId() const {
    /* XP2 assembly
    0x24713f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24713f3: ret
    */
    throw "TODO: reconstruct 0x24713f0";
}
// XP2 pending 0x2471400
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::GetTypeName() const {
    /* XP2 assembly
    0x2471400: lea    rax,[rip+0x9a0942]        # 2e11d49 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x299>
    0x2471407: ret
    */
    throw "TODO: reconstruct 0x2471400";
}
// XP2 pending 0x2471410
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2471410: ret
    */
    throw "TODO: reconstruct 0x2471410";
}
// XP2 pending 0x2471420
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2471420: mov    al,0x1
    0x2471422: ret
    */
    throw "TODO: reconstruct 0x2471420";
}
// XP2 pending 0x2471430
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2471430: push   r15
    0x2471432: push   r14
    0x2471434: push   rbx
    0x2471435: sub    rsp,0x20
    0x2471439: mov    r14,rdx
    0x247143c: mov    rbx,rdi
    0x247143f: lea    r15,[rsp+0x8]
    0x2471444: mov    rdi,r15
    0x2471447: call   1ee9440 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::Allocator()@plt>
    0x247144c: lea    rdi,[rsp+0x10]
    0x2471451: mov    rsi,r15
    0x2471454: call   1e04510 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromReligion> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromReligion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromReligion> const&)@plt>
    0x2471459: mov    rdi,QWORD PTR [rsp+0x10]
    0x247145e: test   rdi,rdi
    0x2471461: je     2471486
    0x2471463: mov    rsi,r14
    0x2471466: call   1f7af50 <GameEffects::Effects::AdjustCityAmenitiesFromReligion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247146b: mov    rax,QWORD PTR [rsp+0x10]
    0x2471470: mov    QWORD PTR [rbx],rax
    0x2471473: mov    rax,QWORD PTR [rsp+0x18]
    0x2471478: mov    QWORD PTR [rbx+0x8],rax
    0x247147c: xorps  xmm0,xmm0
    0x247147f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2471484: jmp    247148c
    0x2471486: xorps  xmm0,xmm0
    0x2471489: movups XMMWORD PTR [rbx],xmm0
    0x247148c: lea    rdi,[rsp+0x10]
    0x2471491: call   1e28090 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::~shared_ptr()@plt>
    0x2471496: lea    rdi,[rsp+0x8]
    0x247149b: call   1ec5330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::~Allocator()@plt>
    0x24714a0: mov    rax,rbx
    0x24714a3: add    rsp,0x20
    0x24714a7: pop    rbx
    0x24714a8: pop    r14
    0x24714aa: pop    r15
    0x24714ac: ret
    0x24714ad: mov    rbx,rax
    0x24714b0: lea    rdi,[rsp+0x10]
    0x24714b5: call   1e28090 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::~shared_ptr()@plt>
    0x24714ba: jmp    24714bf
    0x24714bc: mov    rbx,rax
    0x24714bf: lea    rdi,[rsp+0x8]
    0x24714c4: call   1ec5330 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::~Allocator()@plt>
    0x24714c9: mov    rdi,rbx
    0x24714cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2471430";
}
// XP2 pending 0x24714e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromReligion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24714e0: xor    eax,eax
    0x24714e2: cmp    QWORD PTR [rsi],0x0
    0x24714e6: sete   al
    0x24714e9: lea    eax,[rax+rax*4]
    0x24714ec: ret
    */
    throw "TODO: reconstruct 0x24714e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>
// XP2 pending 0x2471810
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::EffectFactory() {
    /* XP2 assembly
    0x2471810: push   r14
    0x2471812: push   rbx
    0x2471813: push   rax
    0x2471814: mov    rbx,rdi
    0x2471817: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247181c: mov    rax,QWORD PTR [rip+0x16a8875]        # 3b1a098 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>+0xa5670>
    0x2471823: add    rax,0x10
    0x2471827: mov    QWORD PTR [rbx],rax
    0x247182a: lea    rdi,[rip+0xa25b18]        # 2e97349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c19>
    0x2471831: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2471836: mov    DWORD PTR [rbx+0x8],eax
    0x2471839: add    rsp,0x8
    0x247183d: pop    rbx
    0x247183e: pop    r14
    0x2471840: ret
    0x2471841: mov    r14,rax
    0x2471844: mov    rdi,rbx
    0x2471847: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247184c: mov    rdi,r14
    0x247184f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2471810";
}
// XP2 pending 0x2471930
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::~EffectFactory() {
    /* XP2 assembly
    0x2471930: push   rbx
    0x2471931: mov    rbx,rdi
    0x2471934: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2471939: mov    rdi,rbx
    0x247193c: pop    rbx
    0x247193d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2471930";
}
// XP2 pending 0x2471950
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::GetTypeId() const {
    /* XP2 assembly
    0x2471950: mov    eax,DWORD PTR [rdi+0x8]
    0x2471953: ret
    */
    throw "TODO: reconstruct 0x2471950";
}
// XP2 pending 0x2471960
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::GetTypeName() const {
    /* XP2 assembly
    0x2471960: lea    rax,[rip+0xa259e2]        # 2e97349 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c19>
    0x2471967: ret
    */
    throw "TODO: reconstruct 0x2471960";
}
// XP2 pending 0x2471970
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2471970: ret
    */
    throw "TODO: reconstruct 0x2471970";
}
// XP2 pending 0x2471980
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2471980: mov    al,0x1
    0x2471982: ret
    */
    throw "TODO: reconstruct 0x2471980";
}
// XP2 pending 0x2471990
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2471990: push   r15
    0x2471992: push   r14
    0x2471994: push   rbx
    0x2471995: sub    rsp,0x20
    0x2471999: mov    r14,rdx
    0x247199c: mov    rbx,rdi
    0x247199f: lea    r15,[rsp+0x8]
    0x24719a4: mov    rdi,r15
    0x24719a7: call   1fb5f50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAppeal>::Allocator()@plt>
    0x24719ac: lea    rdi,[rsp+0x10]
    0x24719b1: mov    rsi,r15
    0x24719b4: call   1ec1670 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAppeal> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAppeal>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAppeal>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAppeal> const&)@plt>
    0x24719b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24719be: test   rdi,rdi
    0x24719c1: je     24719e6
    0x24719c3: mov    rsi,r14
    0x24719c6: call   1ef6ef0 <GameEffects::Effects::AdjustCityAppeal::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24719cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24719d0: mov    QWORD PTR [rbx],rax
    0x24719d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24719d8: mov    QWORD PTR [rbx+0x8],rax
    0x24719dc: xorps  xmm0,xmm0
    0x24719df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24719e4: jmp    24719ec
    0x24719e6: xorps  xmm0,xmm0
    0x24719e9: movups XMMWORD PTR [rbx],xmm0
    0x24719ec: lea    rdi,[rsp+0x10]
    0x24719f1: call   1ec9240 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAppeal>::~shared_ptr()@plt>
    0x24719f6: lea    rdi,[rsp+0x8]
    0x24719fb: call   1e2c2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAppeal>::~Allocator()@plt>
    0x2471a00: mov    rax,rbx
    0x2471a03: add    rsp,0x20
    0x2471a07: pop    rbx
    0x2471a08: pop    r14
    0x2471a0a: pop    r15
    0x2471a0c: ret
    0x2471a0d: mov    rbx,rax
    0x2471a10: lea    rdi,[rsp+0x10]
    0x2471a15: call   1ec9240 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAppeal>::~shared_ptr()@plt>
    0x2471a1a: jmp    2471a1f
    0x2471a1c: mov    rbx,rax
    0x2471a1f: lea    rdi,[rsp+0x8]
    0x2471a24: call   1e2c2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAppeal>::~Allocator()@plt>
    0x2471a29: mov    rdi,rbx
    0x2471a2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2471990";
}
// XP2 pending 0x2471a40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAppeal>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2471a40: xor    eax,eax
    0x2471a42: cmp    QWORD PTR [rsi],0x0
    0x2471a46: sete   al
    0x2471a49: lea    eax,[rax+rax*4]
    0x2471a4c: ret
    */
    throw "TODO: reconstruct 0x2471a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>
// XP2 pending 0x25782e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::EffectFactory() {
    /* XP2 assembly
    0x25782e0: push   r14
    0x25782e2: push   rbx
    0x25782e3: push   rax
    0x25782e4: mov    rbx,rdi
    0x25782e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25782ec: mov    rax,QWORD PTR [rip+0x15a8b9d]        # 3b20e90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>+0x8eda8>
    0x25782f3: add    rax,0x10
    0x25782f7: mov    QWORD PTR [rbx],rax
    0x25782fa: lea    rdi,[rip+0x899a9f]        # 2e11da0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2f0>
    0x2578301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2578306: mov    DWORD PTR [rbx+0x8],eax
    0x2578309: add    rsp,0x8
    0x257830d: pop    rbx
    0x257830e: pop    r14
    0x2578310: ret
    0x2578311: mov    r14,rax
    0x2578314: mov    rdi,rbx
    0x2578317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257831c: mov    rdi,r14
    0x257831f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25782e0";
}
// XP2 pending 0x2578400
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::~EffectFactory() {
    /* XP2 assembly
    0x2578400: push   rbx
    0x2578401: mov    rbx,rdi
    0x2578404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2578409: mov    rdi,rbx
    0x257840c: pop    rbx
    0x257840d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2578400";
}
// XP2 pending 0x2578420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::GetTypeId() const {
    /* XP2 assembly
    0x2578420: mov    eax,DWORD PTR [rdi+0x8]
    0x2578423: ret
    */
    throw "TODO: reconstruct 0x2578420";
}
// XP2 pending 0x2578430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::GetTypeName() const {
    /* XP2 assembly
    0x2578430: lea    rax,[rip+0x899969]        # 2e11da0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2f0>
    0x2578437: ret
    */
    throw "TODO: reconstruct 0x2578430";
}
// XP2 pending 0x2578440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2578440: ret
    */
    throw "TODO: reconstruct 0x2578440";
}
// XP2 pending 0x2578450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2578450: mov    al,0x1
    0x2578452: ret
    */
    throw "TODO: reconstruct 0x2578450";
}
// XP2 pending 0x2578460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2578460: push   r15
    0x2578462: push   r14
    0x2578464: push   rbx
    0x2578465: sub    rsp,0x20
    0x2578469: mov    r14,rdx
    0x257846c: mov    rbx,rdi
    0x257846f: lea    r15,[rsp+0x8]
    0x2578474: mov    rdi,r15
    0x2578477: call   1e55be0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAttacksPerTurn>::Allocator()@plt>
    0x257847c: lea    rdi,[rsp+0x10]
    0x2578481: mov    rsi,r15
    0x2578484: call   1ee2440 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAttacksPerTurn> std::__1::shared_ptr<GameEffects::Effects::AdjustCityAttacksPerTurn>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAttacksPerTurn>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAttacksPerTurn> const&)@plt>
    0x2578489: mov    rdi,QWORD PTR [rsp+0x10]
    0x257848e: test   rdi,rdi
    0x2578491: je     25784b6
    0x2578493: mov    rsi,r14
    0x2578496: call   1f7df50 <GameEffects::Effects::AdjustCityAttacksPerTurn::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257849b: mov    rax,QWORD PTR [rsp+0x10]
    0x25784a0: mov    QWORD PTR [rbx],rax
    0x25784a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25784a8: mov    QWORD PTR [rbx+0x8],rax
    0x25784ac: xorps  xmm0,xmm0
    0x25784af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25784b4: jmp    25784bc
    0x25784b6: xorps  xmm0,xmm0
    0x25784b9: movups XMMWORD PTR [rbx],xmm0
    0x25784bc: lea    rdi,[rsp+0x10]
    0x25784c1: call   1ebbe70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAttacksPerTurn>::~shared_ptr()@plt>
    0x25784c6: lea    rdi,[rsp+0x8]
    0x25784cb: call   1e3fba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAttacksPerTurn>::~Allocator()@plt>
    0x25784d0: mov    rax,rbx
    0x25784d3: add    rsp,0x20
    0x25784d7: pop    rbx
    0x25784d8: pop    r14
    0x25784da: pop    r15
    0x25784dc: ret
    0x25784dd: mov    rbx,rax
    0x25784e0: lea    rdi,[rsp+0x10]
    0x25784e5: call   1ebbe70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityAttacksPerTurn>::~shared_ptr()@plt>
    0x25784ea: jmp    25784ef
    0x25784ec: mov    rbx,rax
    0x25784ef: lea    rdi,[rsp+0x8]
    0x25784f4: call   1e3fba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityAttacksPerTurn>::~Allocator()@plt>
    0x25784f9: mov    rdi,rbx
    0x25784fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2578460";
}
// XP2 pending 0x2578510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAttacksPerTurn>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2578510: xor    eax,eax
    0x2578512: cmp    QWORD PTR [rsi],0x0
    0x2578516: sete   al
    0x2578519: lea    eax,[rax+rax*4]
    0x257851c: ret
    */
    throw "TODO: reconstruct 0x2578510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>
// XP2 pending 0x2578840
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::EffectFactory() {
    /* XP2 assembly
    0x2578840: push   r14
    0x2578842: push   rbx
    0x2578843: push   rax
    0x2578844: mov    rbx,rdi
    0x2578847: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257884c: mov    rax,QWORD PTR [rip+0x15a4775]        # 3b1cfc8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>+0x8ae20>
    0x2578853: add    rax,0x10
    0x2578857: mov    QWORD PTR [rbx],rax
    0x257885a: lea    rdi,[rip+0x9255e8]        # 2e9de49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8719>
    0x2578861: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2578866: mov    DWORD PTR [rbx+0x8],eax
    0x2578869: add    rsp,0x8
    0x257886d: pop    rbx
    0x257886e: pop    r14
    0x2578870: ret
    0x2578871: mov    r14,rax
    0x2578874: mov    rdi,rbx
    0x2578877: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257887c: mov    rdi,r14
    0x257887f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2578840";
}
// XP2 pending 0x2578960
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x2578960: push   rbx
    0x2578961: mov    rbx,rdi
    0x2578964: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2578969: mov    rdi,rbx
    0x257896c: pop    rbx
    0x257896d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2578960";
}
// XP2 pending 0x2578980
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2578980: mov    eax,DWORD PTR [rdi+0x8]
    0x2578983: ret
    */
    throw "TODO: reconstruct 0x2578980";
}
// XP2 pending 0x2578990
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2578990: lea    rax,[rip+0x9254b2]        # 2e9de49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8719>
    0x2578997: ret
    */
    throw "TODO: reconstruct 0x2578990";
}
// XP2 pending 0x25789a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25789a0: ret
    */
    throw "TODO: reconstruct 0x25789a0";
}
// XP2 pending 0x25789b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25789b0: mov    al,0x1
    0x25789b2: ret
    */
    throw "TODO: reconstruct 0x25789b0";
}
// XP2 pending 0x25789c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25789c0: push   r15
    0x25789c2: push   r14
    0x25789c4: push   rbx
    0x25789c5: sub    rsp,0x20
    0x25789c9: mov    r14,rdx
    0x25789cc: mov    rbx,rdi
    0x25789cf: lea    r15,[rsp+0x8]
    0x25789d4: mov    rdi,r15
    0x25789d7: call   1e54e10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::Allocator()@plt>
    0x25789dc: lea    rdi,[rsp+0x10]
    0x25789e1: mov    rsi,r15
    0x25789e4: call   1f09a60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCanPurchaseDistricts> std::__1::shared_ptr<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCanPurchaseDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCanPurchaseDistricts> const&)@plt>
    0x25789e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25789ee: test   rdi,rdi
    0x25789f1: je     2578a16
    0x25789f3: mov    rsi,r14
    0x25789f6: call   1f10a80 <GameEffects::Effects::AdjustCityCanPurchaseDistricts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25789fb: mov    rax,QWORD PTR [rsp+0x10]
    0x2578a00: mov    QWORD PTR [rbx],rax
    0x2578a03: mov    rax,QWORD PTR [rsp+0x18]
    0x2578a08: mov    QWORD PTR [rbx+0x8],rax
    0x2578a0c: xorps  xmm0,xmm0
    0x2578a0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2578a14: jmp    2578a1c
    0x2578a16: xorps  xmm0,xmm0
    0x2578a19: movups XMMWORD PTR [rbx],xmm0
    0x2578a1c: lea    rdi,[rsp+0x10]
    0x2578a21: call   1f0a530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::~shared_ptr()@plt>
    0x2578a26: lea    rdi,[rsp+0x8]
    0x2578a2b: call   1e51820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::~Allocator()@plt>
    0x2578a30: mov    rax,rbx
    0x2578a33: add    rsp,0x20
    0x2578a37: pop    rbx
    0x2578a38: pop    r14
    0x2578a3a: pop    r15
    0x2578a3c: ret
    0x2578a3d: mov    rbx,rax
    0x2578a40: lea    rdi,[rsp+0x10]
    0x2578a45: call   1f0a530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::~shared_ptr()@plt>
    0x2578a4a: jmp    2578a4f
    0x2578a4c: mov    rbx,rax
    0x2578a4f: lea    rdi,[rsp+0x8]
    0x2578a54: call   1e51820 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::~Allocator()@plt>
    0x2578a59: mov    rdi,rbx
    0x2578a5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25789c0";
}
// XP2 pending 0x2578a70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2578a70: xor    eax,eax
    0x2578a72: cmp    QWORD PTR [rsi],0x0
    0x2578a76: sete   al
    0x2578a79: lea    eax,[rax+rax*4]
    0x2578a7c: ret
    */
    throw "TODO: reconstruct 0x2578a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>
// XP2 pending 0x2578da0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x2578da0: push   r14
    0x2578da2: push   rbx
    0x2578da3: push   rax
    0x2578da4: mov    rbx,rdi
    0x2578da7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2578dac: mov    rax,QWORD PTR [rip+0x15a4365]        # 3b1d118 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>+0x8aeb0>
    0x2578db3: add    rax,0x10
    0x2578db7: mov    QWORD PTR [rbx],rax
    0x2578dba: lea    rdi,[rip+0x899003]        # 2e11dc4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x314>
    0x2578dc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2578dc6: mov    DWORD PTR [rbx+0x8],eax
    0x2578dc9: add    rsp,0x8
    0x2578dcd: pop    rbx
    0x2578dce: pop    r14
    0x2578dd0: ret
    0x2578dd1: mov    r14,rax
    0x2578dd4: mov    rdi,rbx
    0x2578dd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2578ddc: mov    rdi,r14
    0x2578ddf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2578da0";
}
// XP2 pending 0x2578ec0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x2578ec0: push   rbx
    0x2578ec1: mov    rbx,rdi
    0x2578ec4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2578ec9: mov    rdi,rbx
    0x2578ecc: pop    rbx
    0x2578ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2578ec0";
}
// XP2 pending 0x2578ee0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x2578ee0: mov    eax,DWORD PTR [rdi+0x8]
    0x2578ee3: ret
    */
    throw "TODO: reconstruct 0x2578ee0";
}
// XP2 pending 0x2578ef0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x2578ef0: lea    rax,[rip+0x898ecd]        # 2e11dc4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x314>
    0x2578ef7: ret
    */
    throw "TODO: reconstruct 0x2578ef0";
}
// XP2 pending 0x2578f00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2578f00: ret
    */
    throw "TODO: reconstruct 0x2578f00";
}
// XP2 pending 0x2578f10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2578f10: mov    al,0x1
    0x2578f12: ret
    */
    throw "TODO: reconstruct 0x2578f10";
}
// XP2 pending 0x2578f20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2578f20: push   r15
    0x2578f22: push   r14
    0x2578f24: push   rbx
    0x2578f25: sub    rsp,0x20
    0x2578f29: mov    r14,rdx
    0x2578f2c: mov    rbx,rdi
    0x2578f2f: lea    r15,[rsp+0x8]
    0x2578f34: mov    rdi,r15
    0x2578f37: call   1fa98a0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCombatBonus>::Allocator()@plt>
    0x2578f3c: lea    rdi,[rsp+0x10]
    0x2578f41: mov    rsi,r15
    0x2578f44: call   1e0ba60 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCityCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCombatBonus> const&)@plt>
    0x2578f49: mov    rdi,QWORD PTR [rsp+0x10]
    0x2578f4e: test   rdi,rdi
    0x2578f51: je     2578f76
    0x2578f53: mov    rsi,r14
    0x2578f56: call   1e70cd0 <GameEffects::Effects::AdjustCityCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2578f5b: mov    rax,QWORD PTR [rsp+0x10]
    0x2578f60: mov    QWORD PTR [rbx],rax
    0x2578f63: mov    rax,QWORD PTR [rsp+0x18]
    0x2578f68: mov    QWORD PTR [rbx+0x8],rax
    0x2578f6c: xorps  xmm0,xmm0
    0x2578f6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2578f74: jmp    2578f7c
    0x2578f76: xorps  xmm0,xmm0
    0x2578f79: movups XMMWORD PTR [rbx],xmm0
    0x2578f7c: lea    rdi,[rsp+0x10]
    0x2578f81: call   1f21f40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCombatBonus>::~shared_ptr()@plt>
    0x2578f86: lea    rdi,[rsp+0x8]
    0x2578f8b: call   1ea8d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCombatBonus>::~Allocator()@plt>
    0x2578f90: mov    rax,rbx
    0x2578f93: add    rsp,0x20
    0x2578f97: pop    rbx
    0x2578f98: pop    r14
    0x2578f9a: pop    r15
    0x2578f9c: ret
    0x2578f9d: mov    rbx,rax
    0x2578fa0: lea    rdi,[rsp+0x10]
    0x2578fa5: call   1f21f40 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCombatBonus>::~shared_ptr()@plt>
    0x2578faa: jmp    2578faf
    0x2578fac: mov    rbx,rax
    0x2578faf: lea    rdi,[rsp+0x8]
    0x2578fb4: call   1ea8d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCombatBonus>::~Allocator()@plt>
    0x2578fb9: mov    rdi,rbx
    0x2578fbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2578f20";
}
// XP2 pending 0x2578fd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2578fd0: xor    eax,eax
    0x2578fd2: cmp    QWORD PTR [rsi],0x0
    0x2578fd6: sete   al
    0x2578fd9: lea    eax,[rax+rax*4]
    0x2578fdc: ret
    */
    throw "TODO: reconstruct 0x2578fd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>
// XP2 pending 0x2471d70
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::EffectFactory() {
    /* XP2 assembly
    0x2471d70: push   r14
    0x2471d72: push   rbx
    0x2471d73: push   rax
    0x2471d74: mov    rbx,rdi
    0x2471d77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2471d7c: mov    rax,QWORD PTR [rip+0x16a9b7d]        # 3b1b900 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>+0xa6e18>
    0x2471d83: add    rax,0x10
    0x2471d87: mov    QWORD PTR [rbx],rax
    0x2471d8a: lea    rdi,[rip+0x9a0053]        # 2e11de4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x334>
    0x2471d91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2471d96: mov    DWORD PTR [rbx+0x8],eax
    0x2471d99: add    rsp,0x8
    0x2471d9d: pop    rbx
    0x2471d9e: pop    r14
    0x2471da0: ret
    0x2471da1: mov    r14,rax
    0x2471da4: mov    rdi,rbx
    0x2471da7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2471dac: mov    rdi,r14
    0x2471daf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2471d70";
}
// XP2 pending 0x2471e90
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::~EffectFactory() {
    /* XP2 assembly
    0x2471e90: push   rbx
    0x2471e91: mov    rbx,rdi
    0x2471e94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2471e99: mov    rdi,rbx
    0x2471e9c: pop    rbx
    0x2471e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2471e90";
}
// XP2 pending 0x2471eb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::GetTypeId() const {
    /* XP2 assembly
    0x2471eb0: mov    eax,DWORD PTR [rdi+0x8]
    0x2471eb3: ret
    */
    throw "TODO: reconstruct 0x2471eb0";
}
// XP2 pending 0x2471ec0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::GetTypeName() const {
    /* XP2 assembly
    0x2471ec0: lea    rax,[rip+0x99ff1d]        # 2e11de4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x334>
    0x2471ec7: ret
    */
    throw "TODO: reconstruct 0x2471ec0";
}
// XP2 pending 0x2471ed0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2471ed0: ret
    */
    throw "TODO: reconstruct 0x2471ed0";
}
// XP2 pending 0x2471ee0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2471ee0: mov    al,0x1
    0x2471ee2: ret
    */
    throw "TODO: reconstruct 0x2471ee0";
}
// XP2 pending 0x2471ef0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2471ef0: push   r15
    0x2471ef2: push   r14
    0x2471ef4: push   rbx
    0x2471ef5: sub    rsp,0x20
    0x2471ef9: mov    r14,rdx
    0x2471efc: mov    rbx,rdi
    0x2471eff: lea    r15,[rsp+0x8]
    0x2471f04: mov    rdi,r15
    0x2471f07: call   1fac520 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCorpsArmyProduction>::Allocator()@plt>
    0x2471f0c: lea    rdi,[rsp+0x10]
    0x2471f11: mov    rsi,r15
    0x2471f14: call   1f503b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCorpsArmyProduction> std::__1::shared_ptr<GameEffects::Effects::AdjustCityCorpsArmyProduction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCorpsArmyProduction>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCorpsArmyProduction> const&)@plt>
    0x2471f19: mov    rdi,QWORD PTR [rsp+0x10]
    0x2471f1e: test   rdi,rdi
    0x2471f21: je     2471f46
    0x2471f23: mov    rsi,r14
    0x2471f26: call   1e5efb0 <GameEffects::Effects::AdjustCityCorpsArmyProduction::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2471f2b: mov    rax,QWORD PTR [rsp+0x10]
    0x2471f30: mov    QWORD PTR [rbx],rax
    0x2471f33: mov    rax,QWORD PTR [rsp+0x18]
    0x2471f38: mov    QWORD PTR [rbx+0x8],rax
    0x2471f3c: xorps  xmm0,xmm0
    0x2471f3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2471f44: jmp    2471f4c
    0x2471f46: xorps  xmm0,xmm0
    0x2471f49: movups XMMWORD PTR [rbx],xmm0
    0x2471f4c: lea    rdi,[rsp+0x10]
    0x2471f51: call   1fa3680 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCorpsArmyProduction>::~shared_ptr()@plt>
    0x2471f56: lea    rdi,[rsp+0x8]
    0x2471f5b: call   1f7b1b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCorpsArmyProduction>::~Allocator()@plt>
    0x2471f60: mov    rax,rbx
    0x2471f63: add    rsp,0x20
    0x2471f67: pop    rbx
    0x2471f68: pop    r14
    0x2471f6a: pop    r15
    0x2471f6c: ret
    0x2471f6d: mov    rbx,rax
    0x2471f70: lea    rdi,[rsp+0x10]
    0x2471f75: call   1fa3680 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityCorpsArmyProduction>::~shared_ptr()@plt>
    0x2471f7a: jmp    2471f7f
    0x2471f7c: mov    rbx,rax
    0x2471f7f: lea    rdi,[rsp+0x8]
    0x2471f84: call   1f7b1b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityCorpsArmyProduction>::~Allocator()@plt>
    0x2471f89: mov    rdi,rbx
    0x2471f8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2471ef0";
}
// XP2 pending 0x2471fa0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCorpsArmyProduction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2471fa0: xor    eax,eax
    0x2471fa2: cmp    QWORD PTR [rsi],0x0
    0x2471fa6: sete   al
    0x2471fa9: lea    eax,[rax+rax*4]
    0x2471fac: ret
    */
    throw "TODO: reconstruct 0x2471fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>
// XP2 pending 0x25e8ad0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::EffectFactory() {
    /* XP2 assembly
    0x25e8ad0: push   r14
    0x25e8ad2: push   rbx
    0x25e8ad3: push   rax
    0x25e8ad4: mov    rbx,rdi
    0x25e8ad7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e8adc: mov    rax,QWORD PTR [rip+0x1532c25]        # 3b1b708 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>+0x7d550>
    0x25e8ae3: add    rax,0x10
    0x25e8ae7: mov    QWORD PTR [rbx],rax
    0x25e8aea: lea    rdi,[rip+0x829348]        # 2e11e39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x389>
    0x25e8af1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e8af6: mov    DWORD PTR [rbx+0x8],eax
    0x25e8af9: add    rsp,0x8
    0x25e8afd: pop    rbx
    0x25e8afe: pop    r14
    0x25e8b00: ret
    0x25e8b01: mov    r14,rax
    0x25e8b04: mov    rdi,rbx
    0x25e8b07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e8b0c: mov    rdi,r14
    0x25e8b0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e8ad0";
}
// XP2 pending 0x25e8bf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::~EffectFactory() {
    /* XP2 assembly
    0x25e8bf0: push   rbx
    0x25e8bf1: mov    rbx,rdi
    0x25e8bf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e8bf9: mov    rdi,rbx
    0x25e8bfc: pop    rbx
    0x25e8bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e8bf0";
}
// XP2 pending 0x25e8c10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::GetTypeId() const {
    /* XP2 assembly
    0x25e8c10: mov    eax,DWORD PTR [rdi+0x8]
    0x25e8c13: ret
    */
    throw "TODO: reconstruct 0x25e8c10";
}
// XP2 pending 0x25e8c20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::GetTypeName() const {
    /* XP2 assembly
    0x25e8c20: lea    rax,[rip+0x829212]        # 2e11e39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x389>
    0x25e8c27: ret
    */
    throw "TODO: reconstruct 0x25e8c20";
}
// XP2 pending 0x25e8c30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e8c30: ret
    */
    throw "TODO: reconstruct 0x25e8c30";
}
// XP2 pending 0x25e8c40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e8c40: mov    al,0x1
    0x25e8c42: ret
    */
    throw "TODO: reconstruct 0x25e8c40";
}
// XP2 pending 0x25e8c50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e8c50: push   r15
    0x25e8c52: push   r14
    0x25e8c54: push   rbx
    0x25e8c55: sub    rsp,0x20
    0x25e8c59: mov    r14,rdx
    0x25e8c5c: mov    rbx,rdi
    0x25e8c5f: lea    r15,[rsp+0x8]
    0x25e8c64: mov    rdi,r15
    0x25e8c67: call   1e53a20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainment>::Allocator()@plt>
    0x25e8c6c: lea    rdi,[rsp+0x10]
    0x25e8c71: mov    rsi,r15
    0x25e8c74: call   1f3b9c0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainment> std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainment>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainment>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainment> const&)@plt>
    0x25e8c79: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e8c7e: test   rdi,rdi
    0x25e8c81: je     25e8ca6
    0x25e8c83: mov    rsi,r14
    0x25e8c86: call   1f9da20 <GameEffects::Effects::AdjustCityEntertainment::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e8c8b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e8c90: mov    QWORD PTR [rbx],rax
    0x25e8c93: mov    rax,QWORD PTR [rsp+0x18]
    0x25e8c98: mov    QWORD PTR [rbx+0x8],rax
    0x25e8c9c: xorps  xmm0,xmm0
    0x25e8c9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e8ca4: jmp    25e8cac
    0x25e8ca6: xorps  xmm0,xmm0
    0x25e8ca9: movups XMMWORD PTR [rbx],xmm0
    0x25e8cac: lea    rdi,[rsp+0x10]
    0x25e8cb1: call   1f0ba00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainment>::~shared_ptr()@plt>
    0x25e8cb6: lea    rdi,[rsp+0x8]
    0x25e8cbb: call   1e50db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainment>::~Allocator()@plt>
    0x25e8cc0: mov    rax,rbx
    0x25e8cc3: add    rsp,0x20
    0x25e8cc7: pop    rbx
    0x25e8cc8: pop    r14
    0x25e8cca: pop    r15
    0x25e8ccc: ret
    0x25e8ccd: mov    rbx,rax
    0x25e8cd0: lea    rdi,[rsp+0x10]
    0x25e8cd5: call   1f0ba00 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainment>::~shared_ptr()@plt>
    0x25e8cda: jmp    25e8cdf
    0x25e8cdc: mov    rbx,rax
    0x25e8cdf: lea    rdi,[rsp+0x8]
    0x25e8ce4: call   1e50db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainment>::~Allocator()@plt>
    0x25e8ce9: mov    rdi,rbx
    0x25e8cec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e8c50";
}
// XP2 pending 0x25e8d00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainment>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e8d00: xor    eax,eax
    0x25e8d02: cmp    QWORD PTR [rsi],0x0
    0x25e8d06: sete   al
    0x25e8d09: lea    eax,[rax+rax*4]
    0x25e8d0c: ret
    */
    throw "TODO: reconstruct 0x25e8d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>
// XP2 pending 0x2472300
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::EffectFactory() {
    /* XP2 assembly
    0x2472300: push   r14
    0x2472302: push   rbx
    0x2472303: push   rax
    0x2472304: mov    rbx,rdi
    0x2472307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247230c: mov    rax,QWORD PTR [rip+0x169d46d]        # 3b0f780 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>+0x9abd8>
    0x2472313: add    rax,0x10
    0x2472317: mov    QWORD PTR [rbx],rax
    0x247231a: lea    rdi,[rip+0xa25042]        # 2e97363 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c33>
    0x2472321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2472326: mov    DWORD PTR [rbx+0x8],eax
    0x2472329: add    rsp,0x8
    0x247232d: pop    rbx
    0x247232e: pop    r14
    0x2472330: ret
    0x2472331: mov    r14,rax
    0x2472334: mov    rdi,rbx
    0x2472337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247233c: mov    rdi,r14
    0x247233f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2472300";
}
// XP2 pending 0x2472420
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::~EffectFactory() {
    /* XP2 assembly
    0x2472420: push   rbx
    0x2472421: mov    rbx,rdi
    0x2472424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2472429: mov    rdi,rbx
    0x247242c: pop    rbx
    0x247242d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2472420";
}
// XP2 pending 0x2472440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::GetTypeId() const {
    /* XP2 assembly
    0x2472440: mov    eax,DWORD PTR [rdi+0x8]
    0x2472443: ret
    */
    throw "TODO: reconstruct 0x2472440";
}
// XP2 pending 0x2472450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::GetTypeName() const {
    /* XP2 assembly
    0x2472450: lea    rax,[rip+0xa24f0c]        # 2e97363 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c33>
    0x2472457: ret
    */
    throw "TODO: reconstruct 0x2472450";
}
// XP2 pending 0x2472460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2472460: ret
    */
    throw "TODO: reconstruct 0x2472460";
}
// XP2 pending 0x2472470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2472470: mov    al,0x1
    0x2472472: ret
    */
    throw "TODO: reconstruct 0x2472470";
}
// XP2 pending 0x2472480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2472480: push   r15
    0x2472482: push   r14
    0x2472484: push   rbx
    0x2472485: sub    rsp,0x20
    0x2472489: mov    r14,rdx
    0x247248c: mov    r15,rdi
    0x247248f: lea    rbx,[rsp+0x8]
    0x2472494: mov    rdi,rbx
    0x2472497: call   1f3f7e0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::Allocator()@plt>
    0x247249c: lea    rdi,[rsp+0x10]
    0x24724a1: mov    rsi,rbx
    0x24724a4: call   1e8ae50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake> const&)@plt>
    0x24724a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24724ae: test   rdi,rdi
    0x24724b1: je     24724da
    0x24724b3: mov    rsi,r14
    0x24724b6: call   1ed5180 <GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24724bb: test   al,al
    0x24724bd: je     24724da
    0x24724bf: mov    rax,QWORD PTR [rsp+0x10]
    0x24724c4: mov    QWORD PTR [r15],rax
    0x24724c7: mov    rax,QWORD PTR [rsp+0x18]
    0x24724cc: mov    QWORD PTR [r15+0x8],rax
    0x24724d0: xorps  xmm0,xmm0
    0x24724d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24724d8: jmp    24724e1
    0x24724da: xorps  xmm0,xmm0
    0x24724dd: movups XMMWORD PTR [r15],xmm0
    0x24724e1: lea    rdi,[rsp+0x10]
    0x24724e6: call   1f93470 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::~shared_ptr()@plt>
    0x24724eb: lea    rdi,[rsp+0x8]
    0x24724f0: call   1ef3b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::~Allocator()@plt>
    0x24724f5: mov    rax,r15
    0x24724f8: add    rsp,0x20
    0x24724fc: pop    rbx
    0x24724fd: pop    r14
    0x24724ff: pop    r15
    0x2472501: ret
    0x2472502: mov    rbx,rax
    0x2472505: lea    rdi,[rsp+0x10]
    0x247250a: call   1f93470 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::~shared_ptr()@plt>
    0x247250f: jmp    2472514
    0x2472511: mov    rbx,rax
    0x2472514: lea    rdi,[rsp+0x8]
    0x2472519: call   1ef3b50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::~Allocator()@plt>
    0x247251e: mov    rdi,rbx
    0x2472521: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2472480";
}
// XP2 pending 0x2472530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2472530: xor    eax,eax
    0x2472532: cmp    QWORD PTR [rsi],0x0
    0x2472536: sete   al
    0x2472539: lea    eax,[rax+rax*4]
    0x247253c: ret
    */
    throw "TODO: reconstruct 0x2472530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>
// XP2 pending 0x25e9030
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::EffectFactory() {
    /* XP2 assembly
    0x25e9030: push   r14
    0x25e9032: push   rbx
    0x25e9033: push   rax
    0x25e9034: mov    rbx,rdi
    0x25e9037: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e903c: mov    rax,QWORD PTR [rip+0x152c61d]        # 3b15660 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>+0x773e8>
    0x25e9043: add    rax,0x10
    0x25e9047: mov    QWORD PTR [rbx],rax
    0x25e904a: lea    rdi,[rip+0x828e09]        # 2e11e5a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3aa>
    0x25e9051: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e9056: mov    DWORD PTR [rbx+0x8],eax
    0x25e9059: add    rsp,0x8
    0x25e905d: pop    rbx
    0x25e905e: pop    r14
    0x25e9060: ret
    0x25e9061: mov    r14,rax
    0x25e9064: mov    rdi,rbx
    0x25e9067: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e906c: mov    rdi,r14
    0x25e906f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e9030";
}
// XP2 pending 0x25e9150
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::~EffectFactory() {
    /* XP2 assembly
    0x25e9150: push   rbx
    0x25e9151: mov    rbx,rdi
    0x25e9154: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e9159: mov    rdi,rbx
    0x25e915c: pop    rbx
    0x25e915d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e9150";
}
// XP2 pending 0x25e9170
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::GetTypeId() const {
    /* XP2 assembly
    0x25e9170: mov    eax,DWORD PTR [rdi+0x8]
    0x25e9173: ret
    */
    throw "TODO: reconstruct 0x25e9170";
}
// XP2 pending 0x25e9180
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::GetTypeName() const {
    /* XP2 assembly
    0x25e9180: lea    rax,[rip+0x828cd3]        # 2e11e5a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3aa>
    0x25e9187: ret
    */
    throw "TODO: reconstruct 0x25e9180";
}
// XP2 pending 0x25e9190
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e9190: ret
    */
    throw "TODO: reconstruct 0x25e9190";
}
// XP2 pending 0x25e91a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e91a0: mov    al,0x1
    0x25e91a2: ret
    */
    throw "TODO: reconstruct 0x25e91a0";
}
// XP2 pending 0x25e91b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e91b0: push   r15
    0x25e91b2: push   r14
    0x25e91b4: push   rbx
    0x25e91b5: sub    rsp,0x20
    0x25e91b9: mov    r14,rdx
    0x25e91bc: mov    rbx,rdi
    0x25e91bf: lea    r15,[rsp+0x8]
    0x25e91c4: mov    rdi,r15
    0x25e91c7: call   1eba970 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulate>::Allocator()@plt>
    0x25e91cc: lea    rdi,[rsp+0x10]
    0x25e91d1: mov    rsi,r15
    0x25e91d4: call   1fa9810 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulate> std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulate>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulate>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulate> const&)@plt>
    0x25e91d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e91de: test   rdi,rdi
    0x25e91e1: je     25e9206
    0x25e91e3: mov    rsi,r14
    0x25e91e6: call   1e092e0 <GameEffects::Effects::AdjustCityExtraAccumulate::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e91eb: mov    rax,QWORD PTR [rsp+0x10]
    0x25e91f0: mov    QWORD PTR [rbx],rax
    0x25e91f3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e91f8: mov    QWORD PTR [rbx+0x8],rax
    0x25e91fc: xorps  xmm0,xmm0
    0x25e91ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e9204: jmp    25e920c
    0x25e9206: xorps  xmm0,xmm0
    0x25e9209: movups XMMWORD PTR [rbx],xmm0
    0x25e920c: lea    rdi,[rsp+0x10]
    0x25e9211: call   1e37ec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulate>::~shared_ptr()@plt>
    0x25e9216: lea    rdi,[rsp+0x8]
    0x25e921b: call   1dff500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulate>::~Allocator()@plt>
    0x25e9220: mov    rax,rbx
    0x25e9223: add    rsp,0x20
    0x25e9227: pop    rbx
    0x25e9228: pop    r14
    0x25e922a: pop    r15
    0x25e922c: ret
    0x25e922d: mov    rbx,rax
    0x25e9230: lea    rdi,[rsp+0x10]
    0x25e9235: call   1e37ec0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulate>::~shared_ptr()@plt>
    0x25e923a: jmp    25e923f
    0x25e923c: mov    rbx,rax
    0x25e923f: lea    rdi,[rsp+0x8]
    0x25e9244: call   1dff500 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulate>::~Allocator()@plt>
    0x25e9249: mov    rdi,rbx
    0x25e924c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e91b0";
}
// XP2 pending 0x25e9260
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulate>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e9260: xor    eax,eax
    0x25e9262: cmp    QWORD PTR [rsi],0x0
    0x25e9266: sete   al
    0x25e9269: lea    eax,[rax+rax*4]
    0x25e926c: ret
    */
    throw "TODO: reconstruct 0x25e9260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>
// XP2 pending 0x25e9590
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::EffectFactory() {
    /* XP2 assembly
    0x25e9590: push   r14
    0x25e9592: push   rbx
    0x25e9593: push   rax
    0x25e9594: mov    rbx,rdi
    0x25e9597: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e959c: mov    rax,QWORD PTR [rip+0x1535295]        # 3b1e838 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>+0x80500>
    0x25e95a3: add    rax,0x10
    0x25e95a7: mov    QWORD PTR [rbx],rax
    0x25e95aa: lea    rdi,[rip+0x8b8c7d]        # 2ea222e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcafe>
    0x25e95b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e95b6: mov    DWORD PTR [rbx+0x8],eax
    0x25e95b9: add    rsp,0x8
    0x25e95bd: pop    rbx
    0x25e95be: pop    r14
    0x25e95c0: ret
    0x25e95c1: mov    r14,rax
    0x25e95c4: mov    rdi,rbx
    0x25e95c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e95cc: mov    rdi,r14
    0x25e95cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e9590";
}
// XP2 pending 0x25e96b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::~EffectFactory() {
    /* XP2 assembly
    0x25e96b0: push   rbx
    0x25e96b1: mov    rbx,rdi
    0x25e96b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e96b9: mov    rdi,rbx
    0x25e96bc: pop    rbx
    0x25e96bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e96b0";
}
// XP2 pending 0x25e96d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::GetTypeId() const {
    /* XP2 assembly
    0x25e96d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25e96d3: ret
    */
    throw "TODO: reconstruct 0x25e96d0";
}
// XP2 pending 0x25e96e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::GetTypeName() const {
    /* XP2 assembly
    0x25e96e0: lea    rax,[rip+0x8b8b47]        # 2ea222e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcafe>
    0x25e96e7: ret
    */
    throw "TODO: reconstruct 0x25e96e0";
}
// XP2 pending 0x25e96f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e96f0: ret
    */
    throw "TODO: reconstruct 0x25e96f0";
}
// XP2 pending 0x25e9700
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e9700: mov    al,0x1
    0x25e9702: ret
    */
    throw "TODO: reconstruct 0x25e9700";
}
// XP2 pending 0x25e9710
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e9710: push   r15
    0x25e9712: push   r14
    0x25e9714: push   rbx
    0x25e9715: sub    rsp,0x20
    0x25e9719: mov    r14,rdx
    0x25e971c: mov    rbx,rdi
    0x25e971f: lea    r15,[rsp+0x8]
    0x25e9724: mov    rdi,r15
    0x25e9727: call   1f152b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::Allocator()@plt>
    0x25e972c: lea    rdi,[rsp+0x10]
    0x25e9731: mov    rsi,r15
    0x25e9734: call   1e44fb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity> const&)@plt>
    0x25e9739: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e973e: test   rdi,rdi
    0x25e9741: je     25e9766
    0x25e9743: mov    rsi,r14
    0x25e9746: call   1f1aff0 <GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e974b: mov    rax,QWORD PTR [rsp+0x10]
    0x25e9750: mov    QWORD PTR [rbx],rax
    0x25e9753: mov    rax,QWORD PTR [rsp+0x18]
    0x25e9758: mov    QWORD PTR [rbx+0x8],rax
    0x25e975c: xorps  xmm0,xmm0
    0x25e975f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e9764: jmp    25e976c
    0x25e9766: xorps  xmm0,xmm0
    0x25e9769: movups XMMWORD PTR [rbx],xmm0
    0x25e976c: lea    rdi,[rsp+0x10]
    0x25e9771: call   1f3e660 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::~shared_ptr()@plt>
    0x25e9776: lea    rdi,[rsp+0x8]
    0x25e977b: call   1fa3940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::~Allocator()@plt>
    0x25e9780: mov    rax,rbx
    0x25e9783: add    rsp,0x20
    0x25e9787: pop    rbx
    0x25e9788: pop    r14
    0x25e978a: pop    r15
    0x25e978c: ret
    0x25e978d: mov    rbx,rax
    0x25e9790: lea    rdi,[rsp+0x10]
    0x25e9795: call   1f3e660 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::~shared_ptr()@plt>
    0x25e979a: jmp    25e979f
    0x25e979c: mov    rbx,rax
    0x25e979f: lea    rdi,[rsp+0x8]
    0x25e97a4: call   1fa3940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::~Allocator()@plt>
    0x25e97a9: mov    rdi,rbx
    0x25e97ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e9710";
}
// XP2 pending 0x25e97c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateForStrategicDiversity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e97c0: xor    eax,eax
    0x25e97c2: cmp    QWORD PTR [rsi],0x0
    0x25e97c6: sete   al
    0x25e97c9: lea    eax,[rax+rax*4]
    0x25e97cc: ret
    */
    throw "TODO: reconstruct 0x25e97c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>
// XP2 pending 0x25e9af0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::EffectFactory() {
    /* XP2 assembly
    0x25e9af0: push   r14
    0x25e9af2: push   rbx
    0x25e9af3: push   rax
    0x25e9af4: mov    rbx,rdi
    0x25e9af7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25e9afc: mov    rax,QWORD PTR [rip+0x1537ed5]        # 3b219d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>+0x835e0>
    0x25e9b03: add    rax,0x10
    0x25e9b07: mov    QWORD PTR [rbx],rax
    0x25e9b0a: lea    rdi,[rip+0x8b875b]        # 2ea226c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb3c>
    0x25e9b11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25e9b16: mov    DWORD PTR [rbx+0x8],eax
    0x25e9b19: add    rsp,0x8
    0x25e9b1d: pop    rbx
    0x25e9b1e: pop    r14
    0x25e9b20: ret
    0x25e9b21: mov    r14,rax
    0x25e9b24: mov    rdi,rbx
    0x25e9b27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e9b2c: mov    rdi,r14
    0x25e9b2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e9af0";
}
// XP2 pending 0x25e9c10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::~EffectFactory() {
    /* XP2 assembly
    0x25e9c10: push   rbx
    0x25e9c11: mov    rbx,rdi
    0x25e9c14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25e9c19: mov    rdi,rbx
    0x25e9c1c: pop    rbx
    0x25e9c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25e9c10";
}
// XP2 pending 0x25e9c30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::GetTypeId() const {
    /* XP2 assembly
    0x25e9c30: mov    eax,DWORD PTR [rdi+0x8]
    0x25e9c33: ret
    */
    throw "TODO: reconstruct 0x25e9c30";
}
// XP2 pending 0x25e9c40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::GetTypeName() const {
    /* XP2 assembly
    0x25e9c40: lea    rax,[rip+0x8b8625]        # 2ea226c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb3c>
    0x25e9c47: ret
    */
    throw "TODO: reconstruct 0x25e9c40";
}
// XP2 pending 0x25e9c50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25e9c50: ret
    */
    throw "TODO: reconstruct 0x25e9c50";
}
// XP2 pending 0x25e9c60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25e9c60: mov    al,0x1
    0x25e9c62: ret
    */
    throw "TODO: reconstruct 0x25e9c60";
}
// XP2 pending 0x25e9c70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25e9c70: push   r15
    0x25e9c72: push   r14
    0x25e9c74: push   rbx
    0x25e9c75: sub    rsp,0x20
    0x25e9c79: mov    r14,rdx
    0x25e9c7c: mov    rbx,rdi
    0x25e9c7f: lea    r15,[rsp+0x8]
    0x25e9c84: mov    rdi,r15
    0x25e9c87: call   1e91340 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::Allocator()@plt>
    0x25e9c8c: lea    rdi,[rsp+0x10]
    0x25e9c91: mov    rsi,r15
    0x25e9c94: call   1e13690 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource> const&)@plt>
    0x25e9c99: mov    rdi,QWORD PTR [rsp+0x10]
    0x25e9c9e: test   rdi,rdi
    0x25e9ca1: je     25e9cc6
    0x25e9ca3: mov    rsi,r14
    0x25e9ca6: call   1f8c7b0 <GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25e9cab: mov    rax,QWORD PTR [rsp+0x10]
    0x25e9cb0: mov    QWORD PTR [rbx],rax
    0x25e9cb3: mov    rax,QWORD PTR [rsp+0x18]
    0x25e9cb8: mov    QWORD PTR [rbx+0x8],rax
    0x25e9cbc: xorps  xmm0,xmm0
    0x25e9cbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25e9cc4: jmp    25e9ccc
    0x25e9cc6: xorps  xmm0,xmm0
    0x25e9cc9: movups XMMWORD PTR [rbx],xmm0
    0x25e9ccc: lea    rdi,[rsp+0x10]
    0x25e9cd1: call   1f586e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::~shared_ptr()@plt>
    0x25e9cd6: lea    rdi,[rsp+0x8]
    0x25e9cdb: call   1f69300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::~Allocator()@plt>
    0x25e9ce0: mov    rax,rbx
    0x25e9ce3: add    rsp,0x20
    0x25e9ce7: pop    rbx
    0x25e9ce8: pop    r14
    0x25e9cea: pop    r15
    0x25e9cec: ret
    0x25e9ced: mov    rbx,rax
    0x25e9cf0: lea    rdi,[rsp+0x10]
    0x25e9cf5: call   1f586e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::~shared_ptr()@plt>
    0x25e9cfa: jmp    25e9cff
    0x25e9cfc: mov    rbx,rax
    0x25e9cff: lea    rdi,[rsp+0x8]
    0x25e9d04: call   1f69300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::~Allocator()@plt>
    0x25e9d09: mov    rdi,rbx
    0x25e9d0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25e9c70";
}
// XP2 pending 0x25e9d20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAccumulateSpecificResource>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25e9d20: xor    eax,eax
    0x25e9d22: cmp    QWORD PTR [rsi],0x0
    0x25e9d26: sete   al
    0x25e9d29: lea    eax,[rax+rax*4]
    0x25e9d2c: ret
    */
    throw "TODO: reconstruct 0x25e9d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>
// XP2 pending 0x25ea050
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::EffectFactory() {
    /* XP2 assembly
    0x25ea050: push   r14
    0x25ea052: push   rbx
    0x25ea053: push   rax
    0x25ea054: mov    rbx,rdi
    0x25ea057: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ea05c: mov    rax,QWORD PTR [rip+0x1529985]        # 3b139e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>+0x75530>
    0x25ea063: add    rax,0x10
    0x25ea067: mov    QWORD PTR [rbx],rax
    0x25ea06a: lea    rdi,[rip+0x827e0f]        # 2e11e80 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3d0>
    0x25ea071: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ea076: mov    DWORD PTR [rbx+0x8],eax
    0x25ea079: add    rsp,0x8
    0x25ea07d: pop    rbx
    0x25ea07e: pop    r14
    0x25ea080: ret
    0x25ea081: mov    r14,rax
    0x25ea084: mov    rdi,rbx
    0x25ea087: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ea08c: mov    rdi,r14
    0x25ea08f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ea050";
}
// XP2 pending 0x25ea170
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::~EffectFactory() {
    /* XP2 assembly
    0x25ea170: push   rbx
    0x25ea171: mov    rbx,rdi
    0x25ea174: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ea179: mov    rdi,rbx
    0x25ea17c: pop    rbx
    0x25ea17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ea170";
}
// XP2 pending 0x25ea190
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::GetTypeId() const {
    /* XP2 assembly
    0x25ea190: mov    eax,DWORD PTR [rdi+0x8]
    0x25ea193: ret
    */
    throw "TODO: reconstruct 0x25ea190";
}
// XP2 pending 0x25ea1a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::GetTypeName() const {
    /* XP2 assembly
    0x25ea1a0: lea    rax,[rip+0x827cd9]        # 2e11e80 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x3d0>
    0x25ea1a7: ret
    */
    throw "TODO: reconstruct 0x25ea1a0";
}
// XP2 pending 0x25ea1b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ea1b0: ret
    */
    throw "TODO: reconstruct 0x25ea1b0";
}
// XP2 pending 0x25ea1c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ea1c0: mov    al,0x1
    0x25ea1c2: ret
    */
    throw "TODO: reconstruct 0x25ea1c0";
}
// XP2 pending 0x25ea1d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ea1d0: push   r15
    0x25ea1d2: push   r14
    0x25ea1d4: push   rbx
    0x25ea1d5: sub    rsp,0x20
    0x25ea1d9: mov    r14,rdx
    0x25ea1dc: mov    rbx,rdi
    0x25ea1df: lea    r15,[rsp+0x8]
    0x25ea1e4: mov    rdi,r15
    0x25ea1e7: call   1f28f50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::Allocator()@plt>
    0x25ea1ec: lea    rdi,[rsp+0x10]
    0x25ea1f1: mov    rsi,r15
    0x25ea1f4: call   1ec2a70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity> const&)@plt>
    0x25ea1f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ea1fe: test   rdi,rdi
    0x25ea201: je     25ea226
    0x25ea203: mov    rsi,r14
    0x25ea206: call   1efd7d0 <GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ea20b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ea210: mov    QWORD PTR [rbx],rax
    0x25ea213: mov    rax,QWORD PTR [rsp+0x18]
    0x25ea218: mov    QWORD PTR [rbx+0x8],rax
    0x25ea21c: xorps  xmm0,xmm0
    0x25ea21f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ea224: jmp    25ea22c
    0x25ea226: xorps  xmm0,xmm0
    0x25ea229: movups XMMWORD PTR [rbx],xmm0
    0x25ea22c: lea    rdi,[rsp+0x10]
    0x25ea231: call   1efdf20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::~shared_ptr()@plt>
    0x25ea236: lea    rdi,[rsp+0x8]
    0x25ea23b: call   1f4c660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::~Allocator()@plt>
    0x25ea240: mov    rax,rbx
    0x25ea243: add    rsp,0x20
    0x25ea247: pop    rbx
    0x25ea248: pop    r14
    0x25ea24a: pop    r15
    0x25ea24c: ret
    0x25ea24d: mov    rbx,rax
    0x25ea250: lea    rdi,[rsp+0x10]
    0x25ea255: call   1efdf20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::~shared_ptr()@plt>
    0x25ea25a: jmp    25ea25f
    0x25ea25c: mov    rbx,rax
    0x25ea25f: lea    rdi,[rsp+0x8]
    0x25ea264: call   1f4c660 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::~Allocator()@plt>
    0x25ea269: mov    rdi,rbx
    0x25ea26c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ea1d0";
}
// XP2 pending 0x25ea280
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ea280: xor    eax,eax
    0x25ea282: cmp    QWORD PTR [rsi],0x0
    0x25ea286: sete   al
    0x25ea289: lea    eax,[rax+rax*4]
    0x25ea28c: ret
    */
    throw "TODO: reconstruct 0x25ea280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>
// XP2 pending 0x2472860
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::EffectFactory() {
    /* XP2 assembly
    0x2472860: push   r14
    0x2472862: push   rbx
    0x2472863: push   rax
    0x2472864: mov    rbx,rdi
    0x2472867: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247286c: mov    rax,QWORD PTR [rip+0x16ae315]        # 3b20b88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>+0xabf20>
    0x2472873: add    rax,0x10
    0x2472877: mov    QWORD PTR [rbx],rax
    0x247287a: lea    rdi,[rip+0xa24b20]        # 2e973a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c71>
    0x2472881: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2472886: mov    DWORD PTR [rbx+0x8],eax
    0x2472889: add    rsp,0x8
    0x247288d: pop    rbx
    0x247288e: pop    r14
    0x2472890: ret
    0x2472891: mov    r14,rax
    0x2472894: mov    rdi,rbx
    0x2472897: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247289c: mov    rdi,r14
    0x247289f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2472860";
}
// XP2 pending 0x2472980
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x2472980: push   rbx
    0x2472981: mov    rbx,rdi
    0x2472984: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2472989: mov    rdi,rbx
    0x247298c: pop    rbx
    0x247298d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2472980";
}
// XP2 pending 0x24729a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x24729a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24729a3: ret
    */
    throw "TODO: reconstruct 0x24729a0";
}
// XP2 pending 0x24729b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x24729b0: lea    rax,[rip+0xa249ea]        # 2e973a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c71>
    0x24729b7: ret
    */
    throw "TODO: reconstruct 0x24729b0";
}
// XP2 pending 0x24729c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24729c0: ret
    */
    throw "TODO: reconstruct 0x24729c0";
}
// XP2 pending 0x24729d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24729d0: mov    al,0x1
    0x24729d2: ret
    */
    throw "TODO: reconstruct 0x24729d0";
}
// XP2 pending 0x24729e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24729e0: push   r15
    0x24729e2: push   r14
    0x24729e4: push   rbx
    0x24729e5: sub    rsp,0x20
    0x24729e9: mov    r14,rdx
    0x24729ec: mov    rbx,rdi
    0x24729ef: lea    r15,[rsp+0x8]
    0x24729f4: mov    rdi,r15
    0x24729f7: call   1f13f00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraDistricts>::Allocator()@plt>
    0x24729fc: lea    rdi,[rsp+0x10]
    0x2472a01: mov    rsi,r15
    0x2472a04: call   1e530e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraDistricts> std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraDistricts> const&)@plt>
    0x2472a09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2472a0e: test   rdi,rdi
    0x2472a11: je     2472a36
    0x2472a13: mov    rsi,r14
    0x2472a16: call   1fa07b0 <GameEffects::Effects::AdjustCityExtraDistricts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2472a1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2472a20: mov    QWORD PTR [rbx],rax
    0x2472a23: mov    rax,QWORD PTR [rsp+0x18]
    0x2472a28: mov    QWORD PTR [rbx+0x8],rax
    0x2472a2c: xorps  xmm0,xmm0
    0x2472a2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2472a34: jmp    2472a3c
    0x2472a36: xorps  xmm0,xmm0
    0x2472a39: movups XMMWORD PTR [rbx],xmm0
    0x2472a3c: lea    rdi,[rsp+0x10]
    0x2472a41: call   1e260b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraDistricts>::~shared_ptr()@plt>
    0x2472a46: lea    rdi,[rsp+0x8]
    0x2472a4b: call   1eba700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraDistricts>::~Allocator()@plt>
    0x2472a50: mov    rax,rbx
    0x2472a53: add    rsp,0x20
    0x2472a57: pop    rbx
    0x2472a58: pop    r14
    0x2472a5a: pop    r15
    0x2472a5c: ret
    0x2472a5d: mov    rbx,rax
    0x2472a60: lea    rdi,[rsp+0x10]
    0x2472a65: call   1e260b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityExtraDistricts>::~shared_ptr()@plt>
    0x2472a6a: jmp    2472a6f
    0x2472a6c: mov    rbx,rax
    0x2472a6f: lea    rdi,[rsp+0x8]
    0x2472a74: call   1eba700 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityExtraDistricts>::~Allocator()@plt>
    0x2472a79: mov    rdi,rbx
    0x2472a7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24729e0";
}
// XP2 pending 0x2472a90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2472a90: xor    eax,eax
    0x2472a92: cmp    QWORD PTR [rsi],0x0
    0x2472a96: sete   al
    0x2472a99: lea    eax,[rax+rax*4]
    0x2472a9c: ret
    */
    throw "TODO: reconstruct 0x2472a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>
// XP2 pending 0x25ea5b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::EffectFactory() {
    /* XP2 assembly
    0x25ea5b0: push   r14
    0x25ea5b2: push   rbx
    0x25ea5b3: push   rax
    0x25ea5b4: mov    rbx,rdi
    0x25ea5b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25ea5bc: mov    rax,QWORD PTR [rip+0x1524855]        # 3b0ee18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>+0x708a0>
    0x25ea5c3: add    rax,0x10
    0x25ea5c7: mov    QWORD PTR [rbx],rax
    0x25ea5ca: lea    rdi,[rip+0x8278e5]        # 2e11eb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x406>
    0x25ea5d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25ea5d6: mov    DWORD PTR [rbx+0x8],eax
    0x25ea5d9: add    rsp,0x8
    0x25ea5dd: pop    rbx
    0x25ea5de: pop    r14
    0x25ea5e0: ret
    0x25ea5e1: mov    r14,rax
    0x25ea5e4: mov    rdi,rbx
    0x25ea5e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ea5ec: mov    rdi,r14
    0x25ea5ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ea5b0";
}
// XP2 pending 0x25ea6d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::~EffectFactory() {
    /* XP2 assembly
    0x25ea6d0: push   rbx
    0x25ea6d1: mov    rbx,rdi
    0x25ea6d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25ea6d9: mov    rdi,rbx
    0x25ea6dc: pop    rbx
    0x25ea6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25ea6d0";
}
// XP2 pending 0x25ea6f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::GetTypeId() const {
    /* XP2 assembly
    0x25ea6f0: mov    eax,DWORD PTR [rdi+0x8]
    0x25ea6f3: ret
    */
    throw "TODO: reconstruct 0x25ea6f0";
}
// XP2 pending 0x25ea700
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::GetTypeName() const {
    /* XP2 assembly
    0x25ea700: lea    rax,[rip+0x8277af]        # 2e11eb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x406>
    0x25ea707: ret
    */
    throw "TODO: reconstruct 0x25ea700";
}
// XP2 pending 0x25ea710
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25ea710: ret
    */
    throw "TODO: reconstruct 0x25ea710";
}
// XP2 pending 0x25ea720
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25ea720: mov    al,0x1
    0x25ea722: ret
    */
    throw "TODO: reconstruct 0x25ea720";
}
// XP2 pending 0x25ea730
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25ea730: push   r15
    0x25ea732: push   r14
    0x25ea734: push   rbx
    0x25ea735: sub    rsp,0x20
    0x25ea739: mov    r14,rdx
    0x25ea73c: mov    rbx,rdi
    0x25ea73f: lea    r15,[rsp+0x8]
    0x25ea744: mov    rdi,r15
    0x25ea747: call   1f71a60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFreePower>::Allocator()@plt>
    0x25ea74c: lea    rdi,[rsp+0x10]
    0x25ea751: mov    rsi,r15
    0x25ea754: call   1f6a7e0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFreePower> std::__1::shared_ptr<GameEffects::Effects::AdjustCityFreePower>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFreePower>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFreePower> const&)@plt>
    0x25ea759: mov    rdi,QWORD PTR [rsp+0x10]
    0x25ea75e: test   rdi,rdi
    0x25ea761: je     25ea786
    0x25ea763: mov    rsi,r14
    0x25ea766: call   1e19e30 <GameEffects::Effects::AdjustCityFreePower::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25ea76b: mov    rax,QWORD PTR [rsp+0x10]
    0x25ea770: mov    QWORD PTR [rbx],rax
    0x25ea773: mov    rax,QWORD PTR [rsp+0x18]
    0x25ea778: mov    QWORD PTR [rbx+0x8],rax
    0x25ea77c: xorps  xmm0,xmm0
    0x25ea77f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25ea784: jmp    25ea78c
    0x25ea786: xorps  xmm0,xmm0
    0x25ea789: movups XMMWORD PTR [rbx],xmm0
    0x25ea78c: lea    rdi,[rsp+0x10]
    0x25ea791: call   1e89970 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFreePower>::~shared_ptr()@plt>
    0x25ea796: lea    rdi,[rsp+0x8]
    0x25ea79b: call   1e39050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFreePower>::~Allocator()@plt>
    0x25ea7a0: mov    rax,rbx
    0x25ea7a3: add    rsp,0x20
    0x25ea7a7: pop    rbx
    0x25ea7a8: pop    r14
    0x25ea7aa: pop    r15
    0x25ea7ac: ret
    0x25ea7ad: mov    rbx,rax
    0x25ea7b0: lea    rdi,[rsp+0x10]
    0x25ea7b5: call   1e89970 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFreePower>::~shared_ptr()@plt>
    0x25ea7ba: jmp    25ea7bf
    0x25ea7bc: mov    rbx,rax
    0x25ea7bf: lea    rdi,[rsp+0x8]
    0x25ea7c4: call   1e39050 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFreePower>::~Allocator()@plt>
    0x25ea7c9: mov    rdi,rbx
    0x25ea7cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25ea730";
}
// XP2 pending 0x25ea7e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ea7e0: xor    eax,eax
    0x25ea7e2: cmp    QWORD PTR [rsi],0x0
    0x25ea7e6: sete   al
    0x25ea7e9: lea    eax,[rax+rax*4]
    0x25ea7ec: ret
    */
    throw "TODO: reconstruct 0x25ea7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>
// XP2 pending 0x25eab10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::EffectFactory() {
    /* XP2 assembly
    0x25eab10: push   r14
    0x25eab12: push   rbx
    0x25eab13: push   rax
    0x25eab14: mov    rbx,rdi
    0x25eab17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25eab1c: mov    rax,QWORD PTR [rip+0x151dc9d]        # 3b087c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>+0x6a188>
    0x25eab23: add    rax,0x10
    0x25eab27: mov    QWORD PTR [rbx],rax
    0x25eab2a: lea    rdi,[rip+0x8b7773]        # 2ea22a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb74>
    0x25eab31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25eab36: mov    DWORD PTR [rbx+0x8],eax
    0x25eab39: add    rsp,0x8
    0x25eab3d: pop    rbx
    0x25eab3e: pop    r14
    0x25eab40: ret
    0x25eab41: mov    r14,rax
    0x25eab44: mov    rdi,rbx
    0x25eab47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eab4c: mov    rdi,r14
    0x25eab4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eab10";
}
// XP2 pending 0x25eac30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::~EffectFactory() {
    /* XP2 assembly
    0x25eac30: push   rbx
    0x25eac31: mov    rbx,rdi
    0x25eac34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eac39: mov    rdi,rbx
    0x25eac3c: pop    rbx
    0x25eac3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25eac30";
}
// XP2 pending 0x25eac50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::GetTypeId() const {
    /* XP2 assembly
    0x25eac50: mov    eax,DWORD PTR [rdi+0x8]
    0x25eac53: ret
    */
    throw "TODO: reconstruct 0x25eac50";
}
// XP2 pending 0x25eac60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::GetTypeName() const {
    /* XP2 assembly
    0x25eac60: lea    rax,[rip+0x8b763d]        # 2ea22a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb74>
    0x25eac67: ret
    */
    throw "TODO: reconstruct 0x25eac60";
}
// XP2 pending 0x25eac70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25eac70: ret
    */
    throw "TODO: reconstruct 0x25eac70";
}
// XP2 pending 0x25eac80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25eac80: mov    al,0x1
    0x25eac82: ret
    */
    throw "TODO: reconstruct 0x25eac80";
}
// XP2 pending 0x25eac90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25eac90: push   r15
    0x25eac92: push   r14
    0x25eac94: push   rbx
    0x25eac95: sub    rsp,0x20
    0x25eac99: mov    r14,rdx
    0x25eac9c: mov    rbx,rdi
    0x25eac9f: lea    r15,[rsp+0x8]
    0x25eaca4: mov    rdi,r15
    0x25eaca7: call   1f48ca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::Allocator()@plt>
    0x25eacac: lea    rdi,[rsp+0x10]
    0x25eacb1: mov    rsi,r15
    0x25eacb4: call   1efdef0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFriendlyCombatBonus> std::__1::shared_ptr<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFriendlyCombatBonus>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFriendlyCombatBonus> const&)@plt>
    0x25eacb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25eacbe: test   rdi,rdi
    0x25eacc1: je     25eace6
    0x25eacc3: mov    rsi,r14
    0x25eacc6: call   1fb74f0 <GameEffects::Effects::AdjustCityFriendlyCombatBonus::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25eaccb: mov    rax,QWORD PTR [rsp+0x10]
    0x25eacd0: mov    QWORD PTR [rbx],rax
    0x25eacd3: mov    rax,QWORD PTR [rsp+0x18]
    0x25eacd8: mov    QWORD PTR [rbx+0x8],rax
    0x25eacdc: xorps  xmm0,xmm0
    0x25eacdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25eace4: jmp    25eacec
    0x25eace6: xorps  xmm0,xmm0
    0x25eace9: movups XMMWORD PTR [rbx],xmm0
    0x25eacec: lea    rdi,[rsp+0x10]
    0x25eacf1: call   1fa5530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::~shared_ptr()@plt>
    0x25eacf6: lea    rdi,[rsp+0x8]
    0x25eacfb: call   1f4eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::~Allocator()@plt>
    0x25ead00: mov    rax,rbx
    0x25ead03: add    rsp,0x20
    0x25ead07: pop    rbx
    0x25ead08: pop    r14
    0x25ead0a: pop    r15
    0x25ead0c: ret
    0x25ead0d: mov    rbx,rax
    0x25ead10: lea    rdi,[rsp+0x10]
    0x25ead15: call   1fa5530 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::~shared_ptr()@plt>
    0x25ead1a: jmp    25ead1f
    0x25ead1c: mov    rbx,rax
    0x25ead1f: lea    rdi,[rsp+0x8]
    0x25ead24: call   1f4eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::~Allocator()@plt>
    0x25ead29: mov    rdi,rbx
    0x25ead2c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eac90";
}
// XP2 pending 0x25ead40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFriendlyCombatBonus>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25ead40: xor    eax,eax
    0x25ead42: cmp    QWORD PTR [rsi],0x0
    0x25ead46: sete   al
    0x25ead49: lea    eax,[rax+rax*4]
    0x25ead4c: ret
    */
    throw "TODO: reconstruct 0x25ead40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>
// XP2 pending 0x2579300
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::EffectFactory() {
    /* XP2 assembly
    0x2579300: push   r14
    0x2579302: push   rbx
    0x2579303: push   rax
    0x2579304: mov    rbx,rdi
    0x2579307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257930c: mov    rax,QWORD PTR [rip+0x1596f7d]        # 3b10290 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>+0x7df68>
    0x2579313: add    rax,0x10
    0x2579317: mov    QWORD PTR [rbx],rax
    0x257931a: lea    rdi,[rip+0x898be3]        # 2e11f04 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x454>
    0x2579321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2579326: mov    DWORD PTR [rbx+0x8],eax
    0x2579329: add    rsp,0x8
    0x257932d: pop    rbx
    0x257932e: pop    r14
    0x2579330: ret
    0x2579331: mov    r14,rax
    0x2579334: mov    rdi,rbx
    0x2579337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257933c: mov    rdi,r14
    0x257933f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2579300";
}
// XP2 pending 0x2579420
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::~EffectFactory() {
    /* XP2 assembly
    0x2579420: push   rbx
    0x2579421: mov    rbx,rdi
    0x2579424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2579429: mov    rdi,rbx
    0x257942c: pop    rbx
    0x257942d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2579420";
}
// XP2 pending 0x2579440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::GetTypeId() const {
    /* XP2 assembly
    0x2579440: mov    eax,DWORD PTR [rdi+0x8]
    0x2579443: ret
    */
    throw "TODO: reconstruct 0x2579440";
}
// XP2 pending 0x2579450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::GetTypeName() const {
    /* XP2 assembly
    0x2579450: lea    rax,[rip+0x898aad]        # 2e11f04 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x454>
    0x2579457: ret
    */
    throw "TODO: reconstruct 0x2579450";
}
// XP2 pending 0x2579460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2579460: ret
    */
    throw "TODO: reconstruct 0x2579460";
}
// XP2 pending 0x2579470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2579470: mov    al,0x1
    0x2579472: ret
    */
    throw "TODO: reconstruct 0x2579470";
}
// XP2 pending 0x2579480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2579480: push   r15
    0x2579482: push   r14
    0x2579484: push   rbx
    0x2579485: sub    rsp,0x20
    0x2579489: mov    r14,rdx
    0x257948c: mov    rbx,rdi
    0x257948f: lea    r15,[rsp+0x8]
    0x2579494: mov    rdi,r15
    0x2579497: call   1e121f0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGoldFromCitizens>::Allocator()@plt>
    0x257949c: lea    rdi,[rsp+0x10]
    0x25794a1: mov    rsi,r15
    0x25794a4: call   1e1fde0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGoldFromCitizens> std::__1::shared_ptr<GameEffects::Effects::AdjustCityGoldFromCitizens>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGoldFromCitizens>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGoldFromCitizens> const&)@plt>
    0x25794a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25794ae: test   rdi,rdi
    0x25794b1: je     25794d6
    0x25794b3: mov    rsi,r14
    0x25794b6: call   1ef05c0 <GameEffects::Effects::AdjustCityGoldFromCitizens::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25794bb: mov    rax,QWORD PTR [rsp+0x10]
    0x25794c0: mov    QWORD PTR [rbx],rax
    0x25794c3: mov    rax,QWORD PTR [rsp+0x18]
    0x25794c8: mov    QWORD PTR [rbx+0x8],rax
    0x25794cc: xorps  xmm0,xmm0
    0x25794cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25794d4: jmp    25794dc
    0x25794d6: xorps  xmm0,xmm0
    0x25794d9: movups XMMWORD PTR [rbx],xmm0
    0x25794dc: lea    rdi,[rsp+0x10]
    0x25794e1: call   1e42640 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGoldFromCitizens>::~shared_ptr()@plt>
    0x25794e6: lea    rdi,[rsp+0x8]
    0x25794eb: call   1ec4090 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGoldFromCitizens>::~Allocator()@plt>
    0x25794f0: mov    rax,rbx
    0x25794f3: add    rsp,0x20
    0x25794f7: pop    rbx
    0x25794f8: pop    r14
    0x25794fa: pop    r15
    0x25794fc: ret
    0x25794fd: mov    rbx,rax
    0x2579500: lea    rdi,[rsp+0x10]
    0x2579505: call   1e42640 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGoldFromCitizens>::~shared_ptr()@plt>
    0x257950a: jmp    257950f
    0x257950c: mov    rbx,rax
    0x257950f: lea    rdi,[rsp+0x8]
    0x2579514: call   1ec4090 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGoldFromCitizens>::~Allocator()@plt>
    0x2579519: mov    rdi,rbx
    0x257951c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2579480";
}
// XP2 pending 0x2579530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGoldFromCitizens>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2579530: xor    eax,eax
    0x2579532: cmp    QWORD PTR [rsi],0x0
    0x2579536: sete   al
    0x2579539: lea    eax,[rax+rax*4]
    0x257953c: ret
    */
    throw "TODO: reconstruct 0x2579530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>
// XP2 pending 0x2579860
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::EffectFactory() {
    /* XP2 assembly
    0x2579860: push   r14
    0x2579862: push   rbx
    0x2579863: push   rax
    0x2579864: mov    rbx,rdi
    0x2579867: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257986c: mov    rax,QWORD PTR [rip+0x1596e8d]        # 3b10700 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>+0x7e318>
    0x2579873: add    rax,0x10
    0x2579877: mov    QWORD PTR [rbx],rax
    0x257987a: lea    rdi,[rip+0x898653]        # 2e11ed4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x424>
    0x2579881: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2579886: mov    DWORD PTR [rbx+0x8],eax
    0x2579889: add    rsp,0x8
    0x257988d: pop    rbx
    0x257988e: pop    r14
    0x2579890: ret
    0x2579891: mov    r14,rax
    0x2579894: mov    rdi,rbx
    0x2579897: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257989c: mov    rdi,r14
    0x257989f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2579860";
}
// XP2 pending 0x2579980
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::~EffectFactory() {
    /* XP2 assembly
    0x2579980: push   rbx
    0x2579981: mov    rbx,rdi
    0x2579984: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2579989: mov    rdi,rbx
    0x257998c: pop    rbx
    0x257998d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2579980";
}
// XP2 pending 0x25799a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::GetTypeId() const {
    /* XP2 assembly
    0x25799a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25799a3: ret
    */
    throw "TODO: reconstruct 0x25799a0";
}
// XP2 pending 0x25799b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::GetTypeName() const {
    /* XP2 assembly
    0x25799b0: lea    rax,[rip+0x89851d]        # 2e11ed4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x424>
    0x25799b7: ret
    */
    throw "TODO: reconstruct 0x25799b0";
}
// XP2 pending 0x25799c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25799c0: ret
    */
    throw "TODO: reconstruct 0x25799c0";
}
// XP2 pending 0x25799d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25799d0: mov    al,0x1
    0x25799d2: ret
    */
    throw "TODO: reconstruct 0x25799d0";
}
// XP2 pending 0x25799e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25799e0: push   r15
    0x25799e2: push   r14
    0x25799e4: push   rbx
    0x25799e5: sub    rsp,0x20
    0x25799e9: mov    r14,rdx
    0x25799ec: mov    rbx,rdi
    0x25799ef: lea    r15,[rsp+0x8]
    0x25799f4: mov    rdi,r15
    0x25799f7: call   1f1be60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::Allocator()@plt>
    0x25799fc: lea    rdi,[rsp+0x10]
    0x2579a01: mov    rsi,r15
    0x2579a04: call   1edf330 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatPersonPointsModifier> const&)@plt>
    0x2579a09: mov    rdi,QWORD PTR [rsp+0x10]
    0x2579a0e: test   rdi,rdi
    0x2579a11: je     2579a36
    0x2579a13: mov    rsi,r14
    0x2579a16: call   1e73980 <GameEffects::Effects::AdjustCityGreatPersonPointsModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2579a1b: mov    rax,QWORD PTR [rsp+0x10]
    0x2579a20: mov    QWORD PTR [rbx],rax
    0x2579a23: mov    rax,QWORD PTR [rsp+0x18]
    0x2579a28: mov    QWORD PTR [rbx+0x8],rax
    0x2579a2c: xorps  xmm0,xmm0
    0x2579a2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2579a34: jmp    2579a3c
    0x2579a36: xorps  xmm0,xmm0
    0x2579a39: movups XMMWORD PTR [rbx],xmm0
    0x2579a3c: lea    rdi,[rsp+0x10]
    0x2579a41: call   1f15f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::~shared_ptr()@plt>
    0x2579a46: lea    rdi,[rsp+0x8]
    0x2579a4b: call   1e87620 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::~Allocator()@plt>
    0x2579a50: mov    rax,rbx
    0x2579a53: add    rsp,0x20
    0x2579a57: pop    rbx
    0x2579a58: pop    r14
    0x2579a5a: pop    r15
    0x2579a5c: ret
    0x2579a5d: mov    rbx,rax
    0x2579a60: lea    rdi,[rsp+0x10]
    0x2579a65: call   1f15f30 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::~shared_ptr()@plt>
    0x2579a6a: jmp    2579a6f
    0x2579a6c: mov    rbx,rax
    0x2579a6f: lea    rdi,[rsp+0x8]
    0x2579a74: call   1e87620 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::~Allocator()@plt>
    0x2579a79: mov    rdi,rbx
    0x2579a7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25799e0";
}
// XP2 pending 0x2579a90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2579a90: xor    eax,eax
    0x2579a92: cmp    QWORD PTR [rsi],0x0
    0x2579a96: sete   al
    0x2579a99: lea    eax,[rax+rax*4]
    0x2579a9c: ret
    */
    throw "TODO: reconstruct 0x2579a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>
// XP2 pending 0x2472dc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::EffectFactory() {
    /* XP2 assembly
    0x2472dc0: push   r14
    0x2472dc2: push   rbx
    0x2472dc3: push   rax
    0x2472dc4: mov    rbx,rdi
    0x2472dc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2472dcc: mov    rax,QWORD PTR [rip+0x16a89d5]        # 3b1b7a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>+0xa6a80>
    0x2472dd3: add    rax,0x10
    0x2472dd7: mov    QWORD PTR [rbx],rax
    0x2472dda: lea    rdi,[rip+0xa245e3]        # 2e973c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c94>
    0x2472de1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2472de6: mov    DWORD PTR [rbx+0x8],eax
    0x2472de9: add    rsp,0x8
    0x2472ded: pop    rbx
    0x2472dee: pop    r14
    0x2472df0: ret
    0x2472df1: mov    r14,rax
    0x2472df4: mov    rdi,rbx
    0x2472df7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2472dfc: mov    rdi,r14
    0x2472dff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2472dc0";
}
// XP2 pending 0x2472ee0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::~EffectFactory() {
    /* XP2 assembly
    0x2472ee0: push   rbx
    0x2472ee1: mov    rbx,rdi
    0x2472ee4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2472ee9: mov    rdi,rbx
    0x2472eec: pop    rbx
    0x2472eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2472ee0";
}
// XP2 pending 0x2472f00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::GetTypeId() const {
    /* XP2 assembly
    0x2472f00: mov    eax,DWORD PTR [rdi+0x8]
    0x2472f03: ret
    */
    throw "TODO: reconstruct 0x2472f00";
}
// XP2 pending 0x2472f10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::GetTypeName() const {
    /* XP2 assembly
    0x2472f10: lea    rax,[rip+0xa244ad]        # 2e973c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c94>
    0x2472f17: ret
    */
    throw "TODO: reconstruct 0x2472f10";
}
// XP2 pending 0x2472f20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2472f20: ret
    */
    throw "TODO: reconstruct 0x2472f20";
}
// XP2 pending 0x2472f30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2472f30: mov    al,0x1
    0x2472f32: ret
    */
    throw "TODO: reconstruct 0x2472f30";
}
// XP2 pending 0x2472f40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2472f40: push   r15
    0x2472f42: push   r14
    0x2472f44: push   rbx
    0x2472f45: sub    rsp,0x20
    0x2472f49: mov    r14,rdx
    0x2472f4c: mov    rbx,rdi
    0x2472f4f: lea    r15,[rsp+0x8]
    0x2472f54: mov    rdi,r15
    0x2472f57: call   1f73300 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatWorkYield>::Allocator()@plt>
    0x2472f5c: lea    rdi,[rsp+0x10]
    0x2472f61: mov    rsi,r15
    0x2472f64: call   1ecdb80 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatWorkYield> std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatWorkYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatWorkYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatWorkYield> const&)@plt>
    0x2472f69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2472f6e: test   rdi,rdi
    0x2472f71: je     2472f96
    0x2472f73: mov    rsi,r14
    0x2472f76: call   1e2f600 <GameEffects::Effects::AdjustCityGreatWorkYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2472f7b: mov    rax,QWORD PTR [rsp+0x10]
    0x2472f80: mov    QWORD PTR [rbx],rax
    0x2472f83: mov    rax,QWORD PTR [rsp+0x18]
    0x2472f88: mov    QWORD PTR [rbx+0x8],rax
    0x2472f8c: xorps  xmm0,xmm0
    0x2472f8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2472f94: jmp    2472f9c
    0x2472f96: xorps  xmm0,xmm0
    0x2472f99: movups XMMWORD PTR [rbx],xmm0
    0x2472f9c: lea    rdi,[rsp+0x10]
    0x2472fa1: call   1e872f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatWorkYield>::~shared_ptr()@plt>
    0x2472fa6: lea    rdi,[rsp+0x8]
    0x2472fab: call   1e8d950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatWorkYield>::~Allocator()@plt>
    0x2472fb0: mov    rax,rbx
    0x2472fb3: add    rsp,0x20
    0x2472fb7: pop    rbx
    0x2472fb8: pop    r14
    0x2472fba: pop    r15
    0x2472fbc: ret
    0x2472fbd: mov    rbx,rax
    0x2472fc0: lea    rdi,[rsp+0x10]
    0x2472fc5: call   1e872f0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreatWorkYield>::~shared_ptr()@plt>
    0x2472fca: jmp    2472fcf
    0x2472fcc: mov    rbx,rax
    0x2472fcf: lea    rdi,[rsp+0x8]
    0x2472fd4: call   1e8d950 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreatWorkYield>::~Allocator()@plt>
    0x2472fd9: mov    rdi,rbx
    0x2472fdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2472f40";
}
// XP2 pending 0x2472ff0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatWorkYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2472ff0: xor    eax,eax
    0x2472ff2: cmp    QWORD PTR [rsi],0x0
    0x2472ff6: sete   al
    0x2472ff9: lea    eax,[rax+rax*4]
    0x2472ffc: ret
    */
    throw "TODO: reconstruct 0x2472ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>
// XP2 pending 0x25eb070
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::EffectFactory() {
    /* XP2 assembly
    0x25eb070: push   r14
    0x25eb072: push   rbx
    0x25eb073: push   rax
    0x25eb074: mov    rbx,rdi
    0x25eb077: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25eb07c: mov    rax,QWORD PTR [rip+0x152dc6d]        # 3b18cf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>+0x7a5f8>
    0x25eb083: add    rax,0x10
    0x25eb087: mov    QWORD PTR [rbx],rax
    0x25eb08a: lea    rdi,[rip+0x8b723c]        # 2ea22cd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb9d>
    0x25eb091: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25eb096: mov    DWORD PTR [rbx+0x8],eax
    0x25eb099: add    rsp,0x8
    0x25eb09d: pop    rbx
    0x25eb09e: pop    r14
    0x25eb0a0: ret
    0x25eb0a1: mov    r14,rax
    0x25eb0a4: mov    rdi,rbx
    0x25eb0a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eb0ac: mov    rdi,r14
    0x25eb0af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eb070";
}
// XP2 pending 0x25eb190
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::~EffectFactory() {
    /* XP2 assembly
    0x25eb190: push   rbx
    0x25eb191: mov    rbx,rdi
    0x25eb194: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eb199: mov    rdi,rbx
    0x25eb19c: pop    rbx
    0x25eb19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25eb190";
}
// XP2 pending 0x25eb1b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::GetTypeId() const {
    /* XP2 assembly
    0x25eb1b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25eb1b3: ret
    */
    throw "TODO: reconstruct 0x25eb1b0";
}
// XP2 pending 0x25eb1c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::GetTypeName() const {
    /* XP2 assembly
    0x25eb1c0: lea    rax,[rip+0x8b7106]        # 2ea22cd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcb9d>
    0x25eb1c7: ret
    */
    throw "TODO: reconstruct 0x25eb1c0";
}
// XP2 pending 0x25eb1d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25eb1d0: ret
    */
    throw "TODO: reconstruct 0x25eb1d0";
}
// XP2 pending 0x25eb1e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25eb1e0: mov    al,0x1
    0x25eb1e2: ret
    */
    throw "TODO: reconstruct 0x25eb1e0";
}
// XP2 pending 0x25eb1f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25eb1f0: push   r15
    0x25eb1f2: push   r14
    0x25eb1f4: push   rbx
    0x25eb1f5: sub    rsp,0x20
    0x25eb1f9: mov    r14,rdx
    0x25eb1fc: mov    rbx,rdi
    0x25eb1ff: lea    r15,[rsp+0x8]
    0x25eb204: mov    rdi,r15
    0x25eb207: call   1f44000 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreenEnergyTourism>::Allocator()@plt>
    0x25eb20c: lea    rdi,[rsp+0x10]
    0x25eb211: mov    rsi,r15
    0x25eb214: call   1e09250 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreenEnergyTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreenEnergyTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreenEnergyTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreenEnergyTourism> const&)@plt>
    0x25eb219: mov    rdi,QWORD PTR [rsp+0x10]
    0x25eb21e: test   rdi,rdi
    0x25eb221: je     25eb246
    0x25eb223: mov    rsi,r14
    0x25eb226: call   1ed06f0 <GameEffects::Effects::AdjustCityGreenEnergyTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25eb22b: mov    rax,QWORD PTR [rsp+0x10]
    0x25eb230: mov    QWORD PTR [rbx],rax
    0x25eb233: mov    rax,QWORD PTR [rsp+0x18]
    0x25eb238: mov    QWORD PTR [rbx+0x8],rax
    0x25eb23c: xorps  xmm0,xmm0
    0x25eb23f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25eb244: jmp    25eb24c
    0x25eb246: xorps  xmm0,xmm0
    0x25eb249: movups XMMWORD PTR [rbx],xmm0
    0x25eb24c: lea    rdi,[rsp+0x10]
    0x25eb251: call   1edfa10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreenEnergyTourism>::~shared_ptr()@plt>
    0x25eb256: lea    rdi,[rsp+0x8]
    0x25eb25b: call   1f82dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreenEnergyTourism>::~Allocator()@plt>
    0x25eb260: mov    rax,rbx
    0x25eb263: add    rsp,0x20
    0x25eb267: pop    rbx
    0x25eb268: pop    r14
    0x25eb26a: pop    r15
    0x25eb26c: ret
    0x25eb26d: mov    rbx,rax
    0x25eb270: lea    rdi,[rsp+0x10]
    0x25eb275: call   1edfa10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGreenEnergyTourism>::~shared_ptr()@plt>
    0x25eb27a: jmp    25eb27f
    0x25eb27c: mov    rbx,rax
    0x25eb27f: lea    rdi,[rsp+0x8]
    0x25eb284: call   1f82dc0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGreenEnergyTourism>::~Allocator()@plt>
    0x25eb289: mov    rdi,rbx
    0x25eb28c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eb1f0";
}
// XP2 pending 0x25eb2a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreenEnergyTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25eb2a0: xor    eax,eax
    0x25eb2a2: cmp    QWORD PTR [rsi],0x0
    0x25eb2a6: sete   al
    0x25eb2a9: lea    eax,[rax+rax*4]
    0x25eb2ac: ret
    */
    throw "TODO: reconstruct 0x25eb2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>
// XP2 pending 0x2473320
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::EffectFactory() {
    /* XP2 assembly
    0x2473320: push   r14
    0x2473322: push   rbx
    0x2473323: push   rax
    0x2473324: mov    rbx,rdi
    0x2473327: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247332c: mov    rax,QWORD PTR [rip+0x16ad86d]        # 3b20ba0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>+0xabdb8>
    0x2473333: add    rax,0x10
    0x2473337: mov    QWORD PTR [rbx],rax
    0x247333a: lea    rdi,[rip+0x99ebe9]        # 2e11f2a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x47a>
    0x2473341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2473346: mov    DWORD PTR [rbx+0x8],eax
    0x2473349: add    rsp,0x8
    0x247334d: pop    rbx
    0x247334e: pop    r14
    0x2473350: ret
    0x2473351: mov    r14,rax
    0x2473354: mov    rdi,rbx
    0x2473357: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247335c: mov    rdi,r14
    0x247335f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2473320";
}
// XP2 pending 0x2473440
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::~EffectFactory() {
    /* XP2 assembly
    0x2473440: push   rbx
    0x2473441: mov    rbx,rdi
    0x2473444: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2473449: mov    rdi,rbx
    0x247344c: pop    rbx
    0x247344d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2473440";
}
// XP2 pending 0x2473460
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::GetTypeId() const {
    /* XP2 assembly
    0x2473460: mov    eax,DWORD PTR [rdi+0x8]
    0x2473463: ret
    */
    throw "TODO: reconstruct 0x2473460";
}
// XP2 pending 0x2473470
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::GetTypeName() const {
    /* XP2 assembly
    0x2473470: lea    rax,[rip+0x99eab3]        # 2e11f2a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x47a>
    0x2473477: ret
    */
    throw "TODO: reconstruct 0x2473470";
}
// XP2 pending 0x2473480
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2473480: ret
    */
    throw "TODO: reconstruct 0x2473480";
}
// XP2 pending 0x2473490
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2473490: mov    al,0x1
    0x2473492: ret
    */
    throw "TODO: reconstruct 0x2473490";
}
// XP2 pending 0x24734a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24734a0: push   r15
    0x24734a2: push   r14
    0x24734a4: push   rbx
    0x24734a5: sub    rsp,0x20
    0x24734a9: mov    r14,rdx
    0x24734ac: mov    rbx,rdi
    0x24734af: lea    r15,[rsp+0x8]
    0x24734b4: mov    rdi,r15
    0x24734b7: call   1e2cb50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGrowth>::Allocator()@plt>
    0x24734bc: lea    rdi,[rsp+0x10]
    0x24734c1: mov    rsi,r15
    0x24734c4: call   1e22610 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGrowth> std::__1::shared_ptr<GameEffects::Effects::AdjustCityGrowth>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGrowth>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGrowth> const&)@plt>
    0x24734c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24734ce: test   rdi,rdi
    0x24734d1: je     24734f6
    0x24734d3: mov    rsi,r14
    0x24734d6: call   1f91300 <GameEffects::Effects::AdjustCityGrowth::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24734db: mov    rax,QWORD PTR [rsp+0x10]
    0x24734e0: mov    QWORD PTR [rbx],rax
    0x24734e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24734e8: mov    QWORD PTR [rbx+0x8],rax
    0x24734ec: xorps  xmm0,xmm0
    0x24734ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24734f4: jmp    24734fc
    0x24734f6: xorps  xmm0,xmm0
    0x24734f9: movups XMMWORD PTR [rbx],xmm0
    0x24734fc: lea    rdi,[rsp+0x10]
    0x2473501: call   1f70950 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGrowth>::~shared_ptr()@plt>
    0x2473506: lea    rdi,[rsp+0x8]
    0x247350b: call   1f43410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGrowth>::~Allocator()@plt>
    0x2473510: mov    rax,rbx
    0x2473513: add    rsp,0x20
    0x2473517: pop    rbx
    0x2473518: pop    r14
    0x247351a: pop    r15
    0x247351c: ret
    0x247351d: mov    rbx,rax
    0x2473520: lea    rdi,[rsp+0x10]
    0x2473525: call   1f70950 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityGrowth>::~shared_ptr()@plt>
    0x247352a: jmp    247352f
    0x247352c: mov    rbx,rax
    0x247352f: lea    rdi,[rsp+0x8]
    0x2473534: call   1f43410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityGrowth>::~Allocator()@plt>
    0x2473539: mov    rdi,rbx
    0x247353c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24734a0";
}
// XP2 pending 0x2473550
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGrowth>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2473550: xor    eax,eax
    0x2473552: cmp    QWORD PTR [rsi],0x0
    0x2473556: sete   al
    0x2473559: lea    eax,[rax+rax*4]
    0x247355c: ret
    */
    throw "TODO: reconstruct 0x2473550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>
// XP2 pending 0x2473880
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::EffectFactory() {
    /* XP2 assembly
    0x2473880: push   r14
    0x2473882: push   rbx
    0x2473883: push   rax
    0x2473884: mov    rbx,rdi
    0x2473887: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247388c: mov    rax,QWORD PTR [rip+0x1693bcd]        # 3b07460 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>+0x925b8>
    0x2473893: add    rax,0x10
    0x2473897: mov    QWORD PTR [rbx],rax
    0x247389a: lea    rdi,[rip+0xa23b46]        # 2e973e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cb7>
    0x24738a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24738a6: mov    DWORD PTR [rbx+0x8],eax
    0x24738a9: add    rsp,0x8
    0x24738ad: pop    rbx
    0x24738ae: pop    r14
    0x24738b0: ret
    0x24738b1: mov    r14,rax
    0x24738b4: mov    rdi,rbx
    0x24738b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24738bc: mov    rdi,r14
    0x24738bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2473880";
}
// XP2 pending 0x24739a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::~EffectFactory() {
    /* XP2 assembly
    0x24739a0: push   rbx
    0x24739a1: mov    rbx,rdi
    0x24739a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24739a9: mov    rdi,rbx
    0x24739ac: pop    rbx
    0x24739ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24739a0";
}
// XP2 pending 0x24739c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::GetTypeId() const {
    /* XP2 assembly
    0x24739c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24739c3: ret
    */
    throw "TODO: reconstruct 0x24739c0";
}
// XP2 pending 0x24739d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::GetTypeName() const {
    /* XP2 assembly
    0x24739d0: lea    rax,[rip+0xa23a10]        # 2e973e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cb7>
    0x24739d7: ret
    */
    throw "TODO: reconstruct 0x24739d0";
}
// XP2 pending 0x24739e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24739e0: ret
    */
    throw "TODO: reconstruct 0x24739e0";
}
// XP2 pending 0x24739f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24739f0: mov    al,0x1
    0x24739f2: ret
    */
    throw "TODO: reconstruct 0x24739f0";
}
// XP2 pending 0x2473a00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2473a00: push   r15
    0x2473a02: push   r14
    0x2473a04: push   rbx
    0x2473a05: sub    rsp,0x20
    0x2473a09: mov    r14,rdx
    0x2473a0c: mov    rbx,rdi
    0x2473a0f: lea    r15,[rsp+0x8]
    0x2473a14: mov    rdi,r15
    0x2473a17: call   1ec8c00 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessGreatPerson>::Allocator()@plt>
    0x2473a1c: lea    rdi,[rsp+0x10]
    0x2473a21: mov    rsi,r15
    0x2473a24: call   1e36e70 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessGreatPerson> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessGreatPerson>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessGreatPerson>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessGreatPerson> const&)@plt>
    0x2473a29: mov    rdi,QWORD PTR [rsp+0x10]
    0x2473a2e: test   rdi,rdi
    0x2473a31: je     2473a56
    0x2473a33: mov    rsi,r14
    0x2473a36: call   1f7e100 <GameEffects::Effects::AdjustCityHappinessGreatPerson::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2473a3b: mov    rax,QWORD PTR [rsp+0x10]
    0x2473a40: mov    QWORD PTR [rbx],rax
    0x2473a43: mov    rax,QWORD PTR [rsp+0x18]
    0x2473a48: mov    QWORD PTR [rbx+0x8],rax
    0x2473a4c: xorps  xmm0,xmm0
    0x2473a4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2473a54: jmp    2473a5c
    0x2473a56: xorps  xmm0,xmm0
    0x2473a59: movups XMMWORD PTR [rbx],xmm0
    0x2473a5c: lea    rdi,[rsp+0x10]
    0x2473a61: call   1ea9300 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessGreatPerson>::~shared_ptr()@plt>
    0x2473a66: lea    rdi,[rsp+0x8]
    0x2473a6b: call   1f26db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessGreatPerson>::~Allocator()@plt>
    0x2473a70: mov    rax,rbx
    0x2473a73: add    rsp,0x20
    0x2473a77: pop    rbx
    0x2473a78: pop    r14
    0x2473a7a: pop    r15
    0x2473a7c: ret
    0x2473a7d: mov    rbx,rax
    0x2473a80: lea    rdi,[rsp+0x10]
    0x2473a85: call   1ea9300 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessGreatPerson>::~shared_ptr()@plt>
    0x2473a8a: jmp    2473a8f
    0x2473a8c: mov    rbx,rax
    0x2473a8f: lea    rdi,[rsp+0x8]
    0x2473a94: call   1f26db0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessGreatPerson>::~Allocator()@plt>
    0x2473a99: mov    rdi,rbx
    0x2473a9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2473a00";
}
// XP2 pending 0x2473ab0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessGreatPerson>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2473ab0: xor    eax,eax
    0x2473ab2: cmp    QWORD PTR [rsi],0x0
    0x2473ab6: sete   al
    0x2473ab9: lea    eax,[rax+rax*4]
    0x2473abc: ret
    */
    throw "TODO: reconstruct 0x2473ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>
// XP2 pending 0x2473e10
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::EffectFactory() {
    /* XP2 assembly
    0x2473e10: push   r14
    0x2473e12: push   rbx
    0x2473e13: push   rax
    0x2473e14: mov    rbx,rdi
    0x2473e17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2473e1c: mov    rax,QWORD PTR [rip+0x169ecd5]        # 3b12af8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>+0x9db90>
    0x2473e23: add    rax,0x10
    0x2473e27: mov    QWORD PTR [rbx],rax
    0x2473e2a: lea    rdi,[rip+0xa235ee]        # 2e9741f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cef>
    0x2473e31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2473e36: mov    DWORD PTR [rbx+0x8],eax
    0x2473e39: add    rsp,0x8
    0x2473e3d: pop    rbx
    0x2473e3e: pop    r14
    0x2473e40: ret
    0x2473e41: mov    r14,rax
    0x2473e44: mov    rdi,rbx
    0x2473e47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2473e4c: mov    rdi,r14
    0x2473e4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2473e10";
}
// XP2 pending 0x2473f30
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::~EffectFactory() {
    /* XP2 assembly
    0x2473f30: push   rbx
    0x2473f31: mov    rbx,rdi
    0x2473f34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2473f39: mov    rdi,rbx
    0x2473f3c: pop    rbx
    0x2473f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2473f30";
}
// XP2 pending 0x2473f50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::GetTypeId() const {
    /* XP2 assembly
    0x2473f50: mov    eax,DWORD PTR [rdi+0x8]
    0x2473f53: ret
    */
    throw "TODO: reconstruct 0x2473f50";
}
// XP2 pending 0x2473f60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::GetTypeName() const {
    /* XP2 assembly
    0x2473f60: lea    rax,[rip+0xa234b8]        # 2e9741f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cef>
    0x2473f67: ret
    */
    throw "TODO: reconstruct 0x2473f60";
}
// XP2 pending 0x2473f70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2473f70: ret
    */
    throw "TODO: reconstruct 0x2473f70";
}
// XP2 pending 0x2473f80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2473f80: mov    al,0x1
    0x2473f82: ret
    */
    throw "TODO: reconstruct 0x2473f80";
}
// XP2 pending 0x2473f90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2473f90: push   r15
    0x2473f92: push   r14
    0x2473f94: push   rbx
    0x2473f95: sub    rsp,0x20
    0x2473f99: mov    r14,rdx
    0x2473f9c: mov    rbx,rdi
    0x2473f9f: lea    r15,[rsp+0x8]
    0x2473fa4: mov    rdi,r15
    0x2473fa7: call   1f0d720 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessYield>::Allocator()@plt>
    0x2473fac: lea    rdi,[rsp+0x10]
    0x2473fb1: mov    rsi,r15
    0x2473fb4: call   1f5d980 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessYield> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessYield> const&)@plt>
    0x2473fb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2473fbe: test   rdi,rdi
    0x2473fc1: je     2473fe6
    0x2473fc3: mov    rsi,r14
    0x2473fc6: call   1e526b0 <GameEffects::Effects::AdjustCityHappinessYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2473fcb: mov    rax,QWORD PTR [rsp+0x10]
    0x2473fd0: mov    QWORD PTR [rbx],rax
    0x2473fd3: mov    rax,QWORD PTR [rsp+0x18]
    0x2473fd8: mov    QWORD PTR [rbx+0x8],rax
    0x2473fdc: xorps  xmm0,xmm0
    0x2473fdf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2473fe4: jmp    2473fec
    0x2473fe6: xorps  xmm0,xmm0
    0x2473fe9: movups XMMWORD PTR [rbx],xmm0
    0x2473fec: lea    rdi,[rsp+0x10]
    0x2473ff1: call   1e545d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessYield>::~shared_ptr()@plt>
    0x2473ff6: lea    rdi,[rsp+0x8]
    0x2473ffb: call   1eb4940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessYield>::~Allocator()@plt>
    0x2474000: mov    rax,rbx
    0x2474003: add    rsp,0x20
    0x2474007: pop    rbx
    0x2474008: pop    r14
    0x247400a: pop    r15
    0x247400c: ret
    0x247400d: mov    rbx,rax
    0x2474010: lea    rdi,[rsp+0x10]
    0x2474015: call   1e545d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHappinessYield>::~shared_ptr()@plt>
    0x247401a: jmp    247401f
    0x247401c: mov    rbx,rax
    0x247401f: lea    rdi,[rsp+0x8]
    0x2474024: call   1eb4940 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHappinessYield>::~Allocator()@plt>
    0x2474029: mov    rdi,rbx
    0x247402c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2473f90";
}
// XP2 pending 0x2474040
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHappinessYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2474040: xor    eax,eax
    0x2474042: cmp    QWORD PTR [rsi],0x0
    0x2474046: sete   al
    0x2474049: lea    eax,[rax+rax*4]
    0x247404c: ret
    */
    throw "TODO: reconstruct 0x2474040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>
// XP2 pending 0x2468060
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::EffectFactory() {
    /* XP2 assembly
    0x2468060: push   r14
    0x2468062: push   rbx
    0x2468063: push   rax
    0x2468064: mov    rbx,rdi
    0x2468067: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x246806c: mov    rax,QWORD PTR [rip+0x16b3eed]        # 3b1bf60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>+0xa8a38>
    0x2468073: add    rax,0x10
    0x2468077: mov    QWORD PTR [rbx],rax
    0x246807a: lea    rdi,[rip+0xa2ef78]        # 2e96ff9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18c9>
    0x2468081: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2468086: mov    DWORD PTR [rbx+0x8],eax
    0x2468089: add    rsp,0x8
    0x246808d: pop    rbx
    0x246808e: pop    r14
    0x2468090: ret
    0x2468091: mov    r14,rax
    0x2468094: mov    rdi,rbx
    0x2468097: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x246809c: mov    rdi,r14
    0x246809f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2468060";
}
// XP2 pending 0x2468180
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::~EffectFactory() {
    /* XP2 assembly
    0x2468180: push   rbx
    0x2468181: mov    rbx,rdi
    0x2468184: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2468189: mov    rdi,rbx
    0x246818c: pop    rbx
    0x246818d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2468180";
}
// XP2 pending 0x24681a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::GetTypeId() const {
    /* XP2 assembly
    0x24681a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24681a3: ret
    */
    throw "TODO: reconstruct 0x24681a0";
}
// XP2 pending 0x24681b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::GetTypeName() const {
    /* XP2 assembly
    0x24681b0: lea    rax,[rip+0xa2ee42]        # 2e96ff9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18c9>
    0x24681b7: ret
    */
    throw "TODO: reconstruct 0x24681b0";
}
// XP2 pending 0x24681c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24681c0: ret
    */
    throw "TODO: reconstruct 0x24681c0";
}
// XP2 pending 0x24681d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24681d0: mov    al,0x1
    0x24681d2: ret
    */
    throw "TODO: reconstruct 0x24681d0";
}
// XP2 pending 0x24681e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24681e0: push   r15
    0x24681e2: push   r14
    0x24681e4: push   rbx
    0x24681e5: sub    rsp,0x20
    0x24681e9: mov    r14,rdx
    0x24681ec: mov    rbx,rdi
    0x24681ef: lea    r15,[rsp+0x8]
    0x24681f4: mov    rdi,r15
    0x24681f7: call   1e26f60 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHitPoints>::Allocator()@plt>
    0x24681fc: lea    rdi,[rsp+0x10]
    0x2468201: mov    rsi,r15
    0x2468204: call   1f40bf0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHitPoints> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHitPoints>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHitPoints>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHitPoints> const&)@plt>
    0x2468209: mov    rdi,QWORD PTR [rsp+0x10]
    0x246820e: test   rdi,rdi
    0x2468211: je     2468236
    0x2468213: mov    rsi,r14
    0x2468216: call   1e1e7f0 <GameEffects::Effects::AdjustCityHitPoints::Initialize(GameEffects::EffectParameters const&)@plt>
    0x246821b: mov    rax,QWORD PTR [rsp+0x10]
    0x2468220: mov    QWORD PTR [rbx],rax
    0x2468223: mov    rax,QWORD PTR [rsp+0x18]
    0x2468228: mov    QWORD PTR [rbx+0x8],rax
    0x246822c: xorps  xmm0,xmm0
    0x246822f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2468234: jmp    246823c
    0x2468236: xorps  xmm0,xmm0
    0x2468239: movups XMMWORD PTR [rbx],xmm0
    0x246823c: lea    rdi,[rsp+0x10]
    0x2468241: call   1ef7520 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHitPoints>::~shared_ptr()@plt>
    0x2468246: lea    rdi,[rsp+0x8]
    0x246824b: call   1e8e800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHitPoints>::~Allocator()@plt>
    0x2468250: mov    rax,rbx
    0x2468253: add    rsp,0x20
    0x2468257: pop    rbx
    0x2468258: pop    r14
    0x246825a: pop    r15
    0x246825c: ret
    0x246825d: mov    rbx,rax
    0x2468260: lea    rdi,[rsp+0x10]
    0x2468265: call   1ef7520 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHitPoints>::~shared_ptr()@plt>
    0x246826a: jmp    246826f
    0x246826c: mov    rbx,rax
    0x246826f: lea    rdi,[rsp+0x8]
    0x2468274: call   1e8e800 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHitPoints>::~Allocator()@plt>
    0x2468279: mov    rdi,rbx
    0x246827c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24681e0";
}
// XP2 pending 0x2468290
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2468290: xor    eax,eax
    0x2468292: cmp    QWORD PTR [rsi],0x0
    0x2468296: sete   al
    0x2468299: lea    eax,[rax+rax*4]
    0x246829c: ret
    */
    throw "TODO: reconstruct 0x2468290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>
// XP2 pending 0x2474370
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::EffectFactory() {
    /* XP2 assembly
    0x2474370: push   r14
    0x2474372: push   rbx
    0x2474373: push   rax
    0x2474374: mov    rbx,rdi
    0x2474377: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x247437c: mov    rax,QWORD PTR [rip+0x169e865]        # 3b12be8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>+0x9dbc0>
    0x2474383: add    rax,0x10
    0x2474387: mov    QWORD PTR [rbx],rax
    0x247438a: lea    rdi,[rip+0xa230b1]        # 2e97442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d12>
    0x2474391: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2474396: mov    DWORD PTR [rbx+0x8],eax
    0x2474399: add    rsp,0x8
    0x247439d: pop    rbx
    0x247439e: pop    r14
    0x24743a0: ret
    0x24743a1: mov    r14,rax
    0x24743a4: mov    rdi,rbx
    0x24743a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24743ac: mov    rdi,r14
    0x24743af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2474370";
}
// XP2 pending 0x2474490
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::~EffectFactory() {
    /* XP2 assembly
    0x2474490: push   rbx
    0x2474491: mov    rbx,rdi
    0x2474494: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2474499: mov    rdi,rbx
    0x247449c: pop    rbx
    0x247449d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2474490";
}
// XP2 pending 0x24744b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::GetTypeId() const {
    /* XP2 assembly
    0x24744b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24744b3: ret
    */
    throw "TODO: reconstruct 0x24744b0";
}
// XP2 pending 0x24744c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::GetTypeName() const {
    /* XP2 assembly
    0x24744c0: lea    rax,[rip+0xa22f7b]        # 2e97442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d12>
    0x24744c7: ret
    */
    throw "TODO: reconstruct 0x24744c0";
}
// XP2 pending 0x24744d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24744d0: ret
    */
    throw "TODO: reconstruct 0x24744d0";
}
// XP2 pending 0x24744e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24744e0: mov    al,0x1
    0x24744e2: ret
    */
    throw "TODO: reconstruct 0x24744e0";
}
// XP2 pending 0x24744f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24744f0: push   r15
    0x24744f2: push   r14
    0x24744f4: push   rbx
    0x24744f5: sub    rsp,0x20
    0x24744f9: mov    r14,rdx
    0x24744fc: mov    rbx,rdi
    0x24744ff: lea    r15,[rsp+0x8]
    0x2474504: mov    rdi,r15
    0x2474507: call   1f9dec0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::Allocator()@plt>
    0x247450c: lea    rdi,[rsp+0x10]
    0x2474511: mov    rsi,r15
    0x2474514: call   1f00ff0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatPeople> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatPeople>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatPeople> const&)@plt>
    0x2474519: mov    rdi,QWORD PTR [rsp+0x10]
    0x247451e: test   rdi,rdi
    0x2474521: je     2474546
    0x2474523: mov    rsi,r14
    0x2474526: call   1e3cbb0 <GameEffects::Effects::AdjustCityHousingFromGreatPeople::Initialize(GameEffects::EffectParameters const&)@plt>
    0x247452b: mov    rax,QWORD PTR [rsp+0x10]
    0x2474530: mov    QWORD PTR [rbx],rax
    0x2474533: mov    rax,QWORD PTR [rsp+0x18]
    0x2474538: mov    QWORD PTR [rbx+0x8],rax
    0x247453c: xorps  xmm0,xmm0
    0x247453f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2474544: jmp    247454c
    0x2474546: xorps  xmm0,xmm0
    0x2474549: movups XMMWORD PTR [rbx],xmm0
    0x247454c: lea    rdi,[rsp+0x10]
    0x2474551: call   1f67a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::~shared_ptr()@plt>
    0x2474556: lea    rdi,[rsp+0x8]
    0x247455b: call   1e8bf10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::~Allocator()@plt>
    0x2474560: mov    rax,rbx
    0x2474563: add    rsp,0x20
    0x2474567: pop    rbx
    0x2474568: pop    r14
    0x247456a: pop    r15
    0x247456c: ret
    0x247456d: mov    rbx,rax
    0x2474570: lea    rdi,[rsp+0x10]
    0x2474575: call   1f67a10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::~shared_ptr()@plt>
    0x247457a: jmp    247457f
    0x247457c: mov    rbx,rax
    0x247457f: lea    rdi,[rsp+0x8]
    0x2474584: call   1e8bf10 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::~Allocator()@plt>
    0x2474589: mov    rdi,rbx
    0x247458c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24744f0";
}
// XP2 pending 0x24745a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatPeople>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24745a0: xor    eax,eax
    0x24745a2: cmp    QWORD PTR [rsi],0x0
    0x24745a6: sete   al
    0x24745a9: lea    eax,[rax+rax*4]
    0x24745ac: ret
    */
    throw "TODO: reconstruct 0x24745a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>
// XP2 pending 0x24748d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::EffectFactory() {
    /* XP2 assembly
    0x24748d0: push   r14
    0x24748d2: push   rbx
    0x24748d3: push   rax
    0x24748d4: mov    rbx,rdi
    0x24748d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24748dc: mov    rax,QWORD PTR [rip+0x16acf7d]        # 3b21860 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>+0xac778>
    0x24748e3: add    rax,0x10
    0x24748e7: mov    QWORD PTR [rbx],rax
    0x24748ea: lea    rdi,[rip+0xa22b7e]        # 2e9746f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d3f>
    0x24748f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24748f6: mov    DWORD PTR [rbx+0x8],eax
    0x24748f9: add    rsp,0x8
    0x24748fd: pop    rbx
    0x24748fe: pop    r14
    0x2474900: ret
    0x2474901: mov    r14,rax
    0x2474904: mov    rdi,rbx
    0x2474907: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x247490c: mov    rdi,r14
    0x247490f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24748d0";
}
// XP2 pending 0x24749f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::~EffectFactory() {
    /* XP2 assembly
    0x24749f0: push   rbx
    0x24749f1: mov    rbx,rdi
    0x24749f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24749f9: mov    rdi,rbx
    0x24749fc: pop    rbx
    0x24749fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24749f0";
}
// XP2 pending 0x2474a10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::GetTypeId() const {
    /* XP2 assembly
    0x2474a10: mov    eax,DWORD PTR [rdi+0x8]
    0x2474a13: ret
    */
    throw "TODO: reconstruct 0x2474a10";
}
// XP2 pending 0x2474a20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::GetTypeName() const {
    /* XP2 assembly
    0x2474a20: lea    rax,[rip+0xa22a48]        # 2e9746f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d3f>
    0x2474a27: ret
    */
    throw "TODO: reconstruct 0x2474a20";
}
// XP2 pending 0x2474a30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2474a30: ret
    */
    throw "TODO: reconstruct 0x2474a30";
}
// XP2 pending 0x2474a40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2474a40: mov    al,0x1
    0x2474a42: ret
    */
    throw "TODO: reconstruct 0x2474a40";
}
// XP2 pending 0x2474a50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2474a50: push   r15
    0x2474a52: push   r14
    0x2474a54: push   rbx
    0x2474a55: sub    rsp,0x20
    0x2474a59: mov    r14,rdx
    0x2474a5c: mov    rbx,rdi
    0x2474a5f: lea    r15,[rsp+0x8]
    0x2474a64: mov    rdi,r15
    0x2474a67: call   1e8cc20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::Allocator()@plt>
    0x2474a6c: lea    rdi,[rsp+0x10]
    0x2474a71: mov    rsi,r15
    0x2474a74: call   1ef81d0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatWorks> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatWorks>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatWorks> const&)@plt>
    0x2474a79: mov    rdi,QWORD PTR [rsp+0x10]
    0x2474a7e: test   rdi,rdi
    0x2474a81: je     2474aa6
    0x2474a83: mov    rsi,r14
    0x2474a86: call   1ea5160 <GameEffects::Effects::AdjustCityHousingFromGreatWorks::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2474a8b: mov    rax,QWORD PTR [rsp+0x10]
    0x2474a90: mov    QWORD PTR [rbx],rax
    0x2474a93: mov    rax,QWORD PTR [rsp+0x18]
    0x2474a98: mov    QWORD PTR [rbx+0x8],rax
    0x2474a9c: xorps  xmm0,xmm0
    0x2474a9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2474aa4: jmp    2474aac
    0x2474aa6: xorps  xmm0,xmm0
    0x2474aa9: movups XMMWORD PTR [rbx],xmm0
    0x2474aac: lea    rdi,[rsp+0x10]
    0x2474ab1: call   1f4ad10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::~shared_ptr()@plt>
    0x2474ab6: lea    rdi,[rsp+0x8]
    0x2474abb: call   1f12280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::~Allocator()@plt>
    0x2474ac0: mov    rax,rbx
    0x2474ac3: add    rsp,0x20
    0x2474ac7: pop    rbx
    0x2474ac8: pop    r14
    0x2474aca: pop    r15
    0x2474acc: ret
    0x2474acd: mov    rbx,rax
    0x2474ad0: lea    rdi,[rsp+0x10]
    0x2474ad5: call   1f4ad10 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::~shared_ptr()@plt>
    0x2474ada: jmp    2474adf
    0x2474adc: mov    rbx,rax
    0x2474adf: lea    rdi,[rsp+0x8]
    0x2474ae4: call   1f12280 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::~Allocator()@plt>
    0x2474ae9: mov    rdi,rbx
    0x2474aec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2474a50";
}
// XP2 pending 0x2474b00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingFromGreatWorks>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2474b00: xor    eax,eax
    0x2474b02: cmp    QWORD PTR [rsi],0x0
    0x2474b06: sete   al
    0x2474b09: lea    eax,[rax+rax*4]
    0x2474b0c: ret
    */
    throw "TODO: reconstruct 0x2474b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>
// XP2 pending 0x2579dc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::EffectFactory() {
    /* XP2 assembly
    0x2579dc0: push   r14
    0x2579dc2: push   rbx
    0x2579dc3: push   rax
    0x2579dc4: mov    rbx,rdi
    0x2579dc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2579dcc: mov    rax,QWORD PTR [rip+0x1599855]        # 3b13628 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>+0x81180>
    0x2579dd3: add    rax,0x10
    0x2579dd7: mov    QWORD PTR [rbx],rax
    0x2579dda: lea    rdi,[rip+0x92409e]        # 2e9de7f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x874f>
    0x2579de1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2579de6: mov    DWORD PTR [rbx+0x8],eax
    0x2579de9: add    rsp,0x8
    0x2579ded: pop    rbx
    0x2579dee: pop    r14
    0x2579df0: ret
    0x2579df1: mov    r14,rax
    0x2579df4: mov    rdi,rbx
    0x2579df7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2579dfc: mov    rdi,r14
    0x2579dff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2579dc0";
}
// XP2 pending 0x2579ee0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x2579ee0: push   rbx
    0x2579ee1: mov    rbx,rdi
    0x2579ee4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2579ee9: mov    rdi,rbx
    0x2579eec: pop    rbx
    0x2579eed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2579ee0";
}
// XP2 pending 0x2579f00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x2579f00: mov    eax,DWORD PTR [rdi+0x8]
    0x2579f03: ret
    */
    throw "TODO: reconstruct 0x2579f00";
}
// XP2 pending 0x2579f10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x2579f10: lea    rax,[rip+0x923f68]        # 2e9de7f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x874f>
    0x2579f17: ret
    */
    throw "TODO: reconstruct 0x2579f10";
}
// XP2 pending 0x2579f20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2579f20: ret
    */
    throw "TODO: reconstruct 0x2579f20";
}
// XP2 pending 0x2579f30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2579f30: mov    al,0x1
    0x2579f32: ret
    */
    throw "TODO: reconstruct 0x2579f30";
}
// XP2 pending 0x2579f40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2579f40: push   r15
    0x2579f42: push   r14
    0x2579f44: push   rbx
    0x2579f45: sub    rsp,0x20
    0x2579f49: mov    r14,rdx
    0x2579f4c: mov    rbx,rdi
    0x2579f4f: lea    r15,[rsp+0x8]
    0x2579f54: mov    rdi,r15
    0x2579f57: call   1e0cca0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingPerDistrict>::Allocator()@plt>
    0x2579f5c: lea    rdi,[rsp+0x10]
    0x2579f61: mov    rsi,r15
    0x2579f64: call   1e02140 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingPerDistrict> std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingPerDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingPerDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingPerDistrict> const&)@plt>
    0x2579f69: mov    rdi,QWORD PTR [rsp+0x10]
    0x2579f6e: test   rdi,rdi
    0x2579f71: je     2579f96
    0x2579f73: mov    rsi,r14
    0x2579f76: call   1f89dd0 <GameEffects::Effects::AdjustCityHousingPerDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2579f7b: mov    rax,QWORD PTR [rsp+0x10]
    0x2579f80: mov    QWORD PTR [rbx],rax
    0x2579f83: mov    rax,QWORD PTR [rsp+0x18]
    0x2579f88: mov    QWORD PTR [rbx+0x8],rax
    0x2579f8c: xorps  xmm0,xmm0
    0x2579f8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2579f94: jmp    2579f9c
    0x2579f96: xorps  xmm0,xmm0
    0x2579f99: movups XMMWORD PTR [rbx],xmm0
    0x2579f9c: lea    rdi,[rsp+0x10]
    0x2579fa1: call   1f3d3b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingPerDistrict>::~shared_ptr()@plt>
    0x2579fa6: lea    rdi,[rsp+0x8]
    0x2579fab: call   1fb2e50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingPerDistrict>::~Allocator()@plt>
    0x2579fb0: mov    rax,rbx
    0x2579fb3: add    rsp,0x20
    0x2579fb7: pop    rbx
    0x2579fb8: pop    r14
    0x2579fba: pop    r15
    0x2579fbc: ret
    0x2579fbd: mov    rbx,rax
    0x2579fc0: lea    rdi,[rsp+0x10]
    0x2579fc5: call   1f3d3b0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityHousingPerDistrict>::~shared_ptr()@plt>
    0x2579fca: jmp    2579fcf
    0x2579fcc: mov    rbx,rax
    0x2579fcf: lea    rdi,[rsp+0x8]
    0x2579fd4: call   1fb2e50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityHousingPerDistrict>::~Allocator()@plt>
    0x2579fd9: mov    rdi,rbx
    0x2579fdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2579f40";
}
// XP2 pending 0x2579ff0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2579ff0: xor    eax,eax
    0x2579ff2: cmp    QWORD PTR [rsi],0x0
    0x2579ff6: sete   al
    0x2579ff9: lea    eax,[rax+rax*4]
    0x2579ffc: ret
    */
    throw "TODO: reconstruct 0x2579ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>
// XP2 pending 0x257a320
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::EffectFactory() {
    /* XP2 assembly
    0x257a320: push   r14
    0x257a322: push   rbx
    0x257a323: push   rax
    0x257a324: mov    rbx,rdi
    0x257a327: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257a32c: mov    rax,QWORD PTR [rip+0x15957e5]        # 3b0fb18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>+0x7d5b0>
    0x257a333: add    rax,0x10
    0x257a337: mov    QWORD PTR [rbx],rax
    0x257a33a: lea    rdi,[rip+0x923b66]        # 2e9dea7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8777>
    0x257a341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257a346: mov    DWORD PTR [rbx+0x8],eax
    0x257a349: add    rsp,0x8
    0x257a34d: pop    rbx
    0x257a34e: pop    r14
    0x257a350: ret
    0x257a351: mov    r14,rax
    0x257a354: mov    rdi,rbx
    0x257a357: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257a35c: mov    rdi,r14
    0x257a35f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257a320";
}
// XP2 pending 0x257a440
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::~EffectFactory() {
    /* XP2 assembly
    0x257a440: push   rbx
    0x257a441: mov    rbx,rdi
    0x257a444: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257a449: mov    rdi,rbx
    0x257a44c: pop    rbx
    0x257a44d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257a440";
}
// XP2 pending 0x257a460
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::GetTypeId() const {
    /* XP2 assembly
    0x257a460: mov    eax,DWORD PTR [rdi+0x8]
    0x257a463: ret
    */
    throw "TODO: reconstruct 0x257a460";
}
// XP2 pending 0x257a470
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::GetTypeName() const {
    /* XP2 assembly
    0x257a470: lea    rax,[rip+0x923a30]        # 2e9dea7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8777>
    0x257a477: ret
    */
    throw "TODO: reconstruct 0x257a470";
}
// XP2 pending 0x257a480
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257a480: ret
    */
    throw "TODO: reconstruct 0x257a480";
}
// XP2 pending 0x257a490
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257a490: mov    al,0x1
    0x257a492: ret
    */
    throw "TODO: reconstruct 0x257a490";
}
// XP2 pending 0x257a4a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257a4a0: push   r15
    0x257a4a2: push   r14
    0x257a4a4: push   rbx
    0x257a4a5: sub    rsp,0x20
    0x257a4a9: mov    r14,rdx
    0x257a4ac: mov    rbx,rdi
    0x257a4af: lea    r15,[rsp+0x8]
    0x257a4b4: mov    rdi,r15
    0x257a4b7: call   1f66e20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerCitizen>::Allocator()@plt>
    0x257a4bc: lea    rdi,[rsp+0x10]
    0x257a4c1: mov    rsi,r15
    0x257a4c4: call   1e74620 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerCitizen> std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerCitizen>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerCitizen>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerCitizen> const&)@plt>
    0x257a4c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257a4ce: test   rdi,rdi
    0x257a4d1: je     257a4f6
    0x257a4d3: mov    rsi,r14
    0x257a4d6: call   1f712d0 <GameEffects::Effects::AdjustCityIdentityPerCitizen::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257a4db: mov    rax,QWORD PTR [rsp+0x10]
    0x257a4e0: mov    QWORD PTR [rbx],rax
    0x257a4e3: mov    rax,QWORD PTR [rsp+0x18]
    0x257a4e8: mov    QWORD PTR [rbx+0x8],rax
    0x257a4ec: xorps  xmm0,xmm0
    0x257a4ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257a4f4: jmp    257a4fc
    0x257a4f6: xorps  xmm0,xmm0
    0x257a4f9: movups XMMWORD PTR [rbx],xmm0
    0x257a4fc: lea    rdi,[rsp+0x10]
    0x257a501: call   1f14670 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerCitizen>::~shared_ptr()@plt>
    0x257a506: lea    rdi,[rsp+0x8]
    0x257a50b: call   1e00570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerCitizen>::~Allocator()@plt>
    0x257a510: mov    rax,rbx
    0x257a513: add    rsp,0x20
    0x257a517: pop    rbx
    0x257a518: pop    r14
    0x257a51a: pop    r15
    0x257a51c: ret
    0x257a51d: mov    rbx,rax
    0x257a520: lea    rdi,[rsp+0x10]
    0x257a525: call   1f14670 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerCitizen>::~shared_ptr()@plt>
    0x257a52a: jmp    257a52f
    0x257a52c: mov    rbx,rax
    0x257a52f: lea    rdi,[rsp+0x8]
    0x257a534: call   1e00570 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerCitizen>::~Allocator()@plt>
    0x257a539: mov    rdi,rbx
    0x257a53c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257a4a0";
}
// XP2 pending 0x257a550
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerCitizen>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257a550: xor    eax,eax
    0x257a552: cmp    QWORD PTR [rsi],0x0
    0x257a556: sete   al
    0x257a559: lea    eax,[rax+rax*4]
    0x257a55c: ret
    */
    throw "TODO: reconstruct 0x257a550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>
// XP2 pending 0x257a8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::EffectFactory() {
    /* XP2 assembly
    0x257a8c0: push   r14
    0x257a8c2: push   rbx
    0x257a8c3: push   rax
    0x257a8c4: mov    rbx,rdi
    0x257a8c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257a8cc: mov    rax,QWORD PTR [rip+0x1593415]        # 3b0dce8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>+0x7b6c0>
    0x257a8d3: add    rax,0x10
    0x257a8d7: mov    QWORD PTR [rbx],rax
    0x257a8da: lea    rdi,[rip+0x9235ee]        # 2e9decf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x879f>
    0x257a8e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257a8e6: mov    DWORD PTR [rbx+0x8],eax
    0x257a8e9: add    rsp,0x8
    0x257a8ed: pop    rbx
    0x257a8ee: pop    r14
    0x257a8f0: ret
    0x257a8f1: mov    r14,rax
    0x257a8f4: mov    rdi,rbx
    0x257a8f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257a8fc: mov    rdi,r14
    0x257a8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257a8c0";
}
// XP2 pending 0x257a9e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::~EffectFactory() {
    /* XP2 assembly
    0x257a9e0: push   rbx
    0x257a9e1: mov    rbx,rdi
    0x257a9e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257a9e9: mov    rdi,rbx
    0x257a9ec: pop    rbx
    0x257a9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257a9e0";
}
// XP2 pending 0x257aa00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::GetTypeId() const {
    /* XP2 assembly
    0x257aa00: mov    eax,DWORD PTR [rdi+0x8]
    0x257aa03: ret
    */
    throw "TODO: reconstruct 0x257aa00";
}
// XP2 pending 0x257aa10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::GetTypeName() const {
    /* XP2 assembly
    0x257aa10: lea    rax,[rip+0x9234b8]        # 2e9decf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x879f>
    0x257aa17: ret
    */
    throw "TODO: reconstruct 0x257aa10";
}
// XP2 pending 0x257aa20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257aa20: ret
    */
    throw "TODO: reconstruct 0x257aa20";
}
// XP2 pending 0x257aa30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257aa30: mov    al,0x1
    0x257aa32: ret
    */
    throw "TODO: reconstruct 0x257aa30";
}
// XP2 pending 0x257aa40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257aa40: push   r15
    0x257aa42: push   r14
    0x257aa44: push   rbx
    0x257aa45: sub    rsp,0x20
    0x257aa49: mov    r14,rdx
    0x257aa4c: mov    rbx,rdi
    0x257aa4f: lea    r15,[rsp+0x8]
    0x257aa54: mov    rdi,r15
    0x257aa57: call   1e11670 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerTurn>::Allocator()@plt>
    0x257aa5c: lea    rdi,[rsp+0x10]
    0x257aa61: mov    rsi,r15
    0x257aa64: call   1e29950 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerTurn> std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerTurn>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerTurn>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerTurn> const&)@plt>
    0x257aa69: mov    rdi,QWORD PTR [rsp+0x10]
    0x257aa6e: test   rdi,rdi
    0x257aa71: je     257aa96
    0x257aa73: mov    rsi,r14
    0x257aa76: call   1f80240 <GameEffects::Effects::AdjustCityIdentityPerTurn::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257aa7b: mov    rax,QWORD PTR [rsp+0x10]
    0x257aa80: mov    QWORD PTR [rbx],rax
    0x257aa83: mov    rax,QWORD PTR [rsp+0x18]
    0x257aa88: mov    QWORD PTR [rbx+0x8],rax
    0x257aa8c: xorps  xmm0,xmm0
    0x257aa8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257aa94: jmp    257aa9c
    0x257aa96: xorps  xmm0,xmm0
    0x257aa99: movups XMMWORD PTR [rbx],xmm0
    0x257aa9c: lea    rdi,[rsp+0x10]
    0x257aaa1: call   1e95b90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerTurn>::~shared_ptr()@plt>
    0x257aaa6: lea    rdi,[rsp+0x8]
    0x257aaab: call   1e0e410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerTurn>::~Allocator()@plt>
    0x257aab0: mov    rax,rbx
    0x257aab3: add    rsp,0x20
    0x257aab7: pop    rbx
    0x257aab8: pop    r14
    0x257aaba: pop    r15
    0x257aabc: ret
    0x257aabd: mov    rbx,rax
    0x257aac0: lea    rdi,[rsp+0x10]
    0x257aac5: call   1e95b90 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPerTurn>::~shared_ptr()@plt>
    0x257aaca: jmp    257aacf
    0x257aacc: mov    rbx,rax
    0x257aacf: lea    rdi,[rsp+0x8]
    0x257aad4: call   1e0e410 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPerTurn>::~Allocator()@plt>
    0x257aad9: mov    rdi,rbx
    0x257aadc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257aa40";
}
// XP2 pending 0x257aaf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPerTurn>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257aaf0: xor    eax,eax
    0x257aaf2: cmp    QWORD PTR [rsi],0x0
    0x257aaf6: sete   al
    0x257aaf9: lea    eax,[rax+rax*4]
    0x257aafc: ret
    */
    throw "TODO: reconstruct 0x257aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>
// XP2 pending 0x257ae20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::EffectFactory() {
    /* XP2 assembly
    0x257ae20: push   r14
    0x257ae22: push   rbx
    0x257ae23: push   rax
    0x257ae24: mov    rbx,rdi
    0x257ae27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257ae2c: mov    rax,QWORD PTR [rip+0x159254d]        # 3b0d380 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>+0x7ac98>
    0x257ae33: add    rax,0x10
    0x257ae37: mov    QWORD PTR [rbx],rax
    0x257ae3a: lea    rdi,[rip+0x9230b3]        # 2e9def4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87c4>
    0x257ae41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257ae46: mov    DWORD PTR [rbx+0x8],eax
    0x257ae49: add    rsp,0x8
    0x257ae4d: pop    rbx
    0x257ae4e: pop    r14
    0x257ae50: ret
    0x257ae51: mov    r14,rax
    0x257ae54: mov    rdi,rbx
    0x257ae57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ae5c: mov    rdi,r14
    0x257ae5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257ae20";
}
// XP2 pending 0x257af40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::~EffectFactory() {
    /* XP2 assembly
    0x257af40: push   rbx
    0x257af41: mov    rbx,rdi
    0x257af44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257af49: mov    rdi,rbx
    0x257af4c: pop    rbx
    0x257af4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257af40";
}
// XP2 pending 0x257af60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::GetTypeId() const {
    /* XP2 assembly
    0x257af60: mov    eax,DWORD PTR [rdi+0x8]
    0x257af63: ret
    */
    throw "TODO: reconstruct 0x257af60";
}
// XP2 pending 0x257af70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::GetTypeName() const {
    /* XP2 assembly
    0x257af70: lea    rax,[rip+0x922f7d]        # 2e9def4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87c4>
    0x257af77: ret
    */
    throw "TODO: reconstruct 0x257af70";
}
// XP2 pending 0x257af80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257af80: ret
    */
    throw "TODO: reconstruct 0x257af80";
}
// XP2 pending 0x257af90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257af90: mov    al,0x1
    0x257af92: ret
    */
    throw "TODO: reconstruct 0x257af90";
}
// XP2 pending 0x257afa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257afa0: push   r15
    0x257afa2: push   r14
    0x257afa4: push   rbx
    0x257afa5: sub    rsp,0x20
    0x257afa9: mov    r14,rdx
    0x257afac: mov    rbx,rdi
    0x257afaf: lea    r15,[rsp+0x8]
    0x257afb4: mov    rdi,r15
    0x257afb7: call   1e01a50 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressure>::Allocator()@plt>
    0x257afbc: lea    rdi,[rsp+0x10]
    0x257afc1: mov    rsi,r15
    0x257afc4: call   1e19bb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressure> std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressure> const&)@plt>
    0x257afc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x257afce: test   rdi,rdi
    0x257afd1: je     257aff6
    0x257afd3: mov    rsi,r14
    0x257afd6: call   1edc3e0 <GameEffects::Effects::AdjustCityIdentityPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257afdb: mov    rax,QWORD PTR [rsp+0x10]
    0x257afe0: mov    QWORD PTR [rbx],rax
    0x257afe3: mov    rax,QWORD PTR [rsp+0x18]
    0x257afe8: mov    QWORD PTR [rbx+0x8],rax
    0x257afec: xorps  xmm0,xmm0
    0x257afef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257aff4: jmp    257affc
    0x257aff6: xorps  xmm0,xmm0
    0x257aff9: movups XMMWORD PTR [rbx],xmm0
    0x257affc: lea    rdi,[rsp+0x10]
    0x257b001: call   1e083a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressure>::~shared_ptr()@plt>
    0x257b006: lea    rdi,[rsp+0x8]
    0x257b00b: call   1ecaba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressure>::~Allocator()@plt>
    0x257b010: mov    rax,rbx
    0x257b013: add    rsp,0x20
    0x257b017: pop    rbx
    0x257b018: pop    r14
    0x257b01a: pop    r15
    0x257b01c: ret
    0x257b01d: mov    rbx,rax
    0x257b020: lea    rdi,[rsp+0x10]
    0x257b025: call   1e083a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressure>::~shared_ptr()@plt>
    0x257b02a: jmp    257b02f
    0x257b02c: mov    rbx,rax
    0x257b02f: lea    rdi,[rsp+0x8]
    0x257b034: call   1ecaba0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressure>::~Allocator()@plt>
    0x257b039: mov    rdi,rbx
    0x257b03c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257afa0";
}
// XP2 pending 0x257b050
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257b050: xor    eax,eax
    0x257b052: cmp    QWORD PTR [rsi],0x0
    0x257b056: sete   al
    0x257b059: lea    eax,[rax+rax*4]
    0x257b05c: ret
    */
    throw "TODO: reconstruct 0x257b050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>
// XP2 pending 0x257b380
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::EffectFactory() {
    /* XP2 assembly
    0x257b380: push   r14
    0x257b382: push   rbx
    0x257b383: push   rax
    0x257b384: mov    rbx,rdi
    0x257b387: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257b38c: mov    rax,QWORD PTR [rip+0x15a3b4d]        # 3b1eee0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>+0x8c738>
    0x257b393: add    rax,0x10
    0x257b397: mov    QWORD PTR [rbx],rax
    0x257b39a: lea    rdi,[rip+0x922b78]        # 2e9df19 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87e9>
    0x257b3a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257b3a6: mov    DWORD PTR [rbx+0x8],eax
    0x257b3a9: add    rsp,0x8
    0x257b3ad: pop    rbx
    0x257b3ae: pop    r14
    0x257b3b0: ret
    0x257b3b1: mov    r14,rax
    0x257b3b4: mov    rdi,rbx
    0x257b3b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257b3bc: mov    rdi,r14
    0x257b3bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257b380";
}
// XP2 pending 0x257b4a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::~EffectFactory() {
    /* XP2 assembly
    0x257b4a0: push   rbx
    0x257b4a1: mov    rbx,rdi
    0x257b4a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257b4a9: mov    rdi,rbx
    0x257b4ac: pop    rbx
    0x257b4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257b4a0";
}
// XP2 pending 0x257b4c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::GetTypeId() const {
    /* XP2 assembly
    0x257b4c0: mov    eax,DWORD PTR [rdi+0x8]
    0x257b4c3: ret
    */
    throw "TODO: reconstruct 0x257b4c0";
}
// XP2 pending 0x257b4d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::GetTypeName() const {
    /* XP2 assembly
    0x257b4d0: lea    rax,[rip+0x922a42]        # 2e9df19 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87e9>
    0x257b4d7: ret
    */
    throw "TODO: reconstruct 0x257b4d0";
}
// XP2 pending 0x257b4e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257b4e0: ret
    */
    throw "TODO: reconstruct 0x257b4e0";
}
// XP2 pending 0x257b4f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257b4f0: mov    al,0x1
    0x257b4f2: ret
    */
    throw "TODO: reconstruct 0x257b4f0";
}
// XP2 pending 0x257b500
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257b500: push   r15
    0x257b502: push   r14
    0x257b504: push   rbx
    0x257b505: sub    rsp,0x20
    0x257b509: mov    r14,rdx
    0x257b50c: mov    rbx,rdi
    0x257b50f: lea    r15,[rsp+0x8]
    0x257b514: mov    rdi,r15
    0x257b517: call   1ed7590 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::Allocator()@plt>
    0x257b51c: lea    rdi,[rsp+0x10]
    0x257b521: mov    rsi,r15
    0x257b524: call   1e62860 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressureFromAges> std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressureFromAges>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressureFromAges> const&)@plt>
    0x257b529: mov    rdi,QWORD PTR [rsp+0x10]
    0x257b52e: test   rdi,rdi
    0x257b531: je     257b556
    0x257b533: mov    rsi,r14
    0x257b536: call   1e31e00 <GameEffects::Effects::AdjustCityIdentityPressureFromAges::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257b53b: mov    rax,QWORD PTR [rsp+0x10]
    0x257b540: mov    QWORD PTR [rbx],rax
    0x257b543: mov    rax,QWORD PTR [rsp+0x18]
    0x257b548: mov    QWORD PTR [rbx+0x8],rax
    0x257b54c: xorps  xmm0,xmm0
    0x257b54f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257b554: jmp    257b55c
    0x257b556: xorps  xmm0,xmm0
    0x257b559: movups XMMWORD PTR [rbx],xmm0
    0x257b55c: lea    rdi,[rsp+0x10]
    0x257b561: call   1e378a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::~shared_ptr()@plt>
    0x257b566: lea    rdi,[rsp+0x8]
    0x257b56b: call   1f5b2c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::~Allocator()@plt>
    0x257b570: mov    rax,rbx
    0x257b573: add    rsp,0x20
    0x257b577: pop    rbx
    0x257b578: pop    r14
    0x257b57a: pop    r15
    0x257b57c: ret
    0x257b57d: mov    rbx,rax
    0x257b580: lea    rdi,[rsp+0x10]
    0x257b585: call   1e378a0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::~shared_ptr()@plt>
    0x257b58a: jmp    257b58f
    0x257b58c: mov    rbx,rax
    0x257b58f: lea    rdi,[rsp+0x8]
    0x257b594: call   1f5b2c0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::~Allocator()@plt>
    0x257b599: mov    rdi,rbx
    0x257b59c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257b500";
}
// XP2 pending 0x257b5b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257b5b0: xor    eax,eax
    0x257b5b2: cmp    QWORD PTR [rsi],0x0
    0x257b5b6: sete   al
    0x257b5b9: lea    eax,[rax+rax*4]
    0x257b5bc: ret
    */
    throw "TODO: reconstruct 0x257b5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>
// XP2 pending 0x257b8e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::EffectFactory() {
    /* XP2 assembly
    0x257b8e0: push   r14
    0x257b8e2: push   rbx
    0x257b8e3: push   rax
    0x257b8e4: mov    rbx,rdi
    0x257b8e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x257b8ec: mov    rax,QWORD PTR [rip+0x159e5e5]        # 3b19ed8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>+0x87670>
    0x257b8f3: add    rax,0x10
    0x257b8f7: mov    QWORD PTR [rbx],rax
    0x257b8fa: lea    rdi,[rip+0x896643]        # 2e11f44 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x494>
    0x257b901: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x257b906: mov    DWORD PTR [rbx+0x8],eax
    0x257b909: add    rsp,0x8
    0x257b90d: pop    rbx
    0x257b90e: pop    r14
    0x257b910: ret
    0x257b911: mov    r14,rax
    0x257b914: mov    rdi,rbx
    0x257b917: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257b91c: mov    rdi,r14
    0x257b91f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257b8e0";
}
// XP2 pending 0x257ba00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::~EffectFactory() {
    /* XP2 assembly
    0x257ba00: push   rbx
    0x257ba01: mov    rbx,rdi
    0x257ba04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x257ba09: mov    rdi,rbx
    0x257ba0c: pop    rbx
    0x257ba0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x257ba00";
}
// XP2 pending 0x257ba20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::GetTypeId() const {
    /* XP2 assembly
    0x257ba20: mov    eax,DWORD PTR [rdi+0x8]
    0x257ba23: ret
    */
    throw "TODO: reconstruct 0x257ba20";
}
// XP2 pending 0x257ba30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::GetTypeName() const {
    /* XP2 assembly
    0x257ba30: lea    rax,[rip+0x89650d]        # 2e11f44 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x494>
    0x257ba37: ret
    */
    throw "TODO: reconstruct 0x257ba30";
}
// XP2 pending 0x257ba40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x257ba40: ret
    */
    throw "TODO: reconstruct 0x257ba40";
}
// XP2 pending 0x257ba50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::GetSupportsRemove() const {
    /* XP2 assembly
    0x257ba50: mov    al,0x1
    0x257ba52: ret
    */
    throw "TODO: reconstruct 0x257ba50";
}
// XP2 pending 0x257ba60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x257ba60: push   r15
    0x257ba62: push   r14
    0x257ba64: push   rbx
    0x257ba65: sub    rsp,0x20
    0x257ba69: mov    r14,rdx
    0x257ba6c: mov    rbx,rdi
    0x257ba6f: lea    r15,[rsp+0x8]
    0x257ba74: mov    rdi,r15
    0x257ba77: call   1e0dbd0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::Allocator()@plt>
    0x257ba7c: lea    rdi,[rsp+0x10]
    0x257ba81: mov    rsi,r15
    0x257ba84: call   1f09070 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> std::__1::shared_ptr<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements> const&)@plt>
    0x257ba89: mov    rdi,QWORD PTR [rsp+0x10]
    0x257ba8e: test   rdi,rdi
    0x257ba91: je     257bab6
    0x257ba93: mov    rsi,r14
    0x257ba96: call   1f7c540 <GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::Initialize(GameEffects::EffectParameters const&)@plt>
    0x257ba9b: mov    rax,QWORD PTR [rsp+0x10]
    0x257baa0: mov    QWORD PTR [rbx],rax
    0x257baa3: mov    rax,QWORD PTR [rsp+0x18]
    0x257baa8: mov    QWORD PTR [rbx+0x8],rax
    0x257baac: xorps  xmm0,xmm0
    0x257baaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x257bab4: jmp    257babc
    0x257bab6: xorps  xmm0,xmm0
    0x257bab9: movups XMMWORD PTR [rbx],xmm0
    0x257babc: lea    rdi,[rsp+0x10]
    0x257bac1: call   1f4ca20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::~shared_ptr()@plt>
    0x257bac6: lea    rdi,[rsp+0x8]
    0x257bacb: call   1e71c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::~Allocator()@plt>
    0x257bad0: mov    rax,rbx
    0x257bad3: add    rsp,0x20
    0x257bad7: pop    rbx
    0x257bad8: pop    r14
    0x257bada: pop    r15
    0x257badc: ret
    0x257badd: mov    rbx,rax
    0x257bae0: lea    rdi,[rsp+0x10]
    0x257bae5: call   1f4ca20 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::~shared_ptr()@plt>
    0x257baea: jmp    257baef
    0x257baec: mov    rbx,rax
    0x257baef: lea    rdi,[rsp+0x8]
    0x257baf4: call   1e71c20 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::~Allocator()@plt>
    0x257baf9: mov    rdi,rbx
    0x257bafc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x257ba60";
}
// XP2 pending 0x257bb10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x257bb10: xor    eax,eax
    0x257bb12: cmp    QWORD PTR [rsi],0x0
    0x257bb16: sete   al
    0x257bb19: lea    eax,[rax+rax*4]
    0x257bb1c: ret
    */
    throw "TODO: reconstruct 0x257bb10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>
// XP2 pending 0x25eb5d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::EffectFactory() {
    /* XP2 assembly
    0x25eb5d0: push   r14
    0x25eb5d2: push   rbx
    0x25eb5d3: push   rax
    0x25eb5d4: mov    rbx,rdi
    0x25eb5d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25eb5dc: mov    rax,QWORD PTR [rip+0x153549d]        # 3b20a80 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>+0x822c8>
    0x25eb5e3: add    rax,0x10
    0x25eb5e7: mov    QWORD PTR [rbx],rax
    0x25eb5ea: lea    rdi,[rip+0x826b1c]        # 2e1210d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x65d>
    0x25eb5f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25eb5f6: mov    DWORD PTR [rbx+0x8],eax
    0x25eb5f9: add    rsp,0x8
    0x25eb5fd: pop    rbx
    0x25eb5fe: pop    r14
    0x25eb600: ret
    0x25eb601: mov    r14,rax
    0x25eb604: mov    rdi,rbx
    0x25eb607: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eb60c: mov    rdi,r14
    0x25eb60f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eb5d0";
}
// XP2 pending 0x25eb6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::~EffectFactory() {
    /* XP2 assembly
    0x25eb6f0: push   rbx
    0x25eb6f1: mov    rbx,rdi
    0x25eb6f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25eb6f9: mov    rdi,rbx
    0x25eb6fc: pop    rbx
    0x25eb6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25eb6f0";
}
// XP2 pending 0x25eb710
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::GetTypeId() const {
    /* XP2 assembly
    0x25eb710: mov    eax,DWORD PTR [rdi+0x8]
    0x25eb713: ret
    */
    throw "TODO: reconstruct 0x25eb710";
}
// XP2 pending 0x25eb720
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::GetTypeName() const {
    /* XP2 assembly
    0x25eb720: lea    rax,[rip+0x8269e6]        # 2e1210d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x65d>
    0x25eb727: ret
    */
    throw "TODO: reconstruct 0x25eb720";
}
// XP2 pending 0x25eb730
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25eb730: ret
    */
    throw "TODO: reconstruct 0x25eb730";
}
// XP2 pending 0x25eb740
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25eb740: mov    al,0x1
    0x25eb742: ret
    */
    throw "TODO: reconstruct 0x25eb740";
}
// XP2 pending 0x25eb750
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25eb750: push   r15
    0x25eb752: push   r14
    0x25eb754: push   rbx
    0x25eb755: sub    rsp,0x20
    0x25eb759: mov    r14,rdx
    0x25eb75c: mov    rbx,rdi
    0x25eb75f: lea    r15,[rsp+0x8]
    0x25eb764: mov    rdi,r15
    0x25eb767: call   1fb2460 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityImprovementTourism>::Allocator()@plt>
    0x25eb76c: lea    rdi,[rsp+0x10]
    0x25eb771: mov    rsi,r15
    0x25eb774: call   1f43eb0 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityImprovementTourism> std::__1::shared_ptr<GameEffects::Effects::AdjustCityImprovementTourism>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityImprovementTourism>>(GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityImprovementTourism> const&)@plt>
    0x25eb779: mov    rdi,QWORD PTR [rsp+0x10]
    0x25eb77e: test   rdi,rdi
    0x25eb781: je     25eb7a6
    0x25eb783: mov    rsi,r14
    0x25eb786: call   1f8ef00 <GameEffects::Effects::AdjustCityImprovementTourism::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25eb78b: mov    rax,QWORD PTR [rsp+0x10]
    0x25eb790: mov    QWORD PTR [rbx],rax
    0x25eb793: mov    rax,QWORD PTR [rsp+0x18]
    0x25eb798: mov    QWORD PTR [rbx+0x8],rax
    0x25eb79c: xorps  xmm0,xmm0
    0x25eb79f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25eb7a4: jmp    25eb7ac
    0x25eb7a6: xorps  xmm0,xmm0
    0x25eb7a9: movups XMMWORD PTR [rbx],xmm0
    0x25eb7ac: lea    rdi,[rsp+0x10]
    0x25eb7b1: call   1f5ef50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityImprovementTourism>::~shared_ptr()@plt>
    0x25eb7b6: lea    rdi,[rsp+0x8]
    0x25eb7bb: call   1e17fe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityImprovementTourism>::~Allocator()@plt>
    0x25eb7c0: mov    rax,rbx
    0x25eb7c3: add    rsp,0x20
    0x25eb7c7: pop    rbx
    0x25eb7c8: pop    r14
    0x25eb7ca: pop    r15
    0x25eb7cc: ret
    0x25eb7cd: mov    rbx,rax
    0x25eb7d0: lea    rdi,[rsp+0x10]
    0x25eb7d5: call   1f5ef50 <std::__1::shared_ptr<GameEffects::Effects::AdjustCityImprovementTourism>::~shared_ptr()@plt>
    0x25eb7da: jmp    25eb7df
    0x25eb7dc: mov    rbx,rax
    0x25eb7df: lea    rdi,[rsp+0x8]
    0x25eb7e4: call   1e17fe0 <GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityImprovementTourism>::~Allocator()@plt>
    0x25eb7e9: mov    rdi,rbx
    0x25eb7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25eb750";
}
// XP2 pending 0x25eb800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityImprovementTourism>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25eb800: xor    eax,eax
    0x25eb802: cmp    QWORD PTR [rsi],0x0
    0x25eb806: sete   al
    0x25eb809: lea    eax,[rax+rax*4]
    0x25eb80c: ret
    */
    throw "TODO: reconstruct 0x25eb800";
}
#endif // XP2 scaffold
