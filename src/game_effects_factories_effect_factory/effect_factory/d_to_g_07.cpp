
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>
// XP2 pending 0x2616490
GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::EffectFactory() {
    /* XP2 assembly
    0x2616490: push   r14
    0x2616492: push   rbx
    0x2616493: push   rax
    0x2616494: mov    rbx,rdi
    0x2616497: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261649c: mov    rax,QWORD PTR [rip+0x150a22d]        # 3b206d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>+0x7bfd8>
    0x26164a3: add    rax,0x10
    0x26164a7: mov    QWORD PTR [rbx],rax
    0x26164aa: lea    rdi,[rip+0x88da8e]        # 2ea3f3f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe80f>
    0x26164b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26164b6: mov    DWORD PTR [rbx+0x8],eax
    0x26164b9: add    rsp,0x8
    0x26164bd: pop    rbx
    0x26164be: pop    r14
    0x26164c0: ret
    0x26164c1: mov    r14,rax
    0x26164c4: mov    rdi,rbx
    0x26164c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26164cc: mov    rdi,r14
    0x26164cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2616490";
}
// XP2 pending 0x26165b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::~EffectFactory() {
    /* XP2 assembly
    0x26165b0: push   rbx
    0x26165b1: mov    rbx,rdi
    0x26165b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26165b9: mov    rdi,rbx
    0x26165bc: pop    rbx
    0x26165bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26165b0";
}
// XP2 pending 0x26165d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::GetTypeId() const {
    /* XP2 assembly
    0x26165d0: mov    eax,DWORD PTR [rdi+0x8]
    0x26165d3: ret
    */
    throw "TODO: reconstruct 0x26165d0";
}
// XP2 pending 0x26165e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::GetTypeName() const {
    /* XP2 assembly
    0x26165e0: lea    rax,[rip+0x88d958]        # 2ea3f3f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe80f>
    0x26165e7: ret
    */
    throw "TODO: reconstruct 0x26165e0";
}
// XP2 pending 0x26165f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26165f0: ret
    */
    throw "TODO: reconstruct 0x26165f0";
}
// XP2 pending 0x2616600
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2616600: mov    al,0x1
    0x2616602: ret
    */
    throw "TODO: reconstruct 0x2616600";
}
// XP2 pending 0x2616610
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2616610: push   r15
    0x2616612: push   r14
    0x2616614: push   rbx
    0x2616615: sub    rsp,0x20
    0x2616619: mov    r14,rdx
    0x261661c: mov    rbx,rdi
    0x261661f: lea    r15,[rsp+0x8]
    0x2616624: mov    rdi,r15
    0x2616627: call   1ec9490 <GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::Allocator()@plt>
    0x261662c: lea    rdi,[rsp+0x10]
    0x2616631: mov    rsi,r15
    0x2616634: call   1e4d1a0 <std::__1::shared_ptr<GameEffects::Effects::AllDistrictsCultureBomb> std::__1::shared_ptr<GameEffects::Effects::AllDistrictsCultureBomb>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>>(GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> const&)@plt>
    0x2616639: cmp    QWORD PTR [rsp+0x10],0x0
    0x261663f: je     2616664
    0x2616641: mov    rsi,r14
    0x2616644: call   1f36820 <GameEffects::Effects::AllDistrictsCultureBomb::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2616649: mov    rax,QWORD PTR [rsp+0x10]
    0x261664e: mov    QWORD PTR [rbx],rax
    0x2616651: mov    rax,QWORD PTR [rsp+0x18]
    0x2616656: mov    QWORD PTR [rbx+0x8],rax
    0x261665a: xorps  xmm0,xmm0
    0x261665d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2616662: jmp    261666a
    0x2616664: xorps  xmm0,xmm0
    0x2616667: movups XMMWORD PTR [rbx],xmm0
    0x261666a: lea    rdi,[rsp+0x10]
    0x261666f: call   1ef5f90 <std::__1::shared_ptr<GameEffects::Effects::AllDistrictsCultureBomb>::~shared_ptr()@plt>
    0x2616674: lea    rdi,[rsp+0x8]
    0x2616679: call   1f14130 <GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::~Allocator()@plt>
    0x261667e: mov    rax,rbx
    0x2616681: add    rsp,0x20
    0x2616685: pop    rbx
    0x2616686: pop    r14
    0x2616688: pop    r15
    0x261668a: ret
    0x261668b: mov    rbx,rax
    0x261668e: lea    rdi,[rsp+0x10]
    0x2616693: call   1ef5f90 <std::__1::shared_ptr<GameEffects::Effects::AllDistrictsCultureBomb>::~shared_ptr()@plt>
    0x2616698: jmp    261669d
    0x261669a: mov    rbx,rax
    0x261669d: lea    rdi,[rsp+0x8]
    0x26166a2: call   1f14130 <GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::~Allocator()@plt>
    0x26166a7: mov    rdi,rbx
    0x26166aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2616610";
}
// XP2 pending 0x26166b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AllDistrictsCultureBomb>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26166b0: xor    eax,eax
    0x26166b2: cmp    QWORD PTR [rsi],0x0
    0x26166b6: sete   al
    0x26166b9: lea    eax,[rax+rax*4]
    0x26166bc: ret
    */
    throw "TODO: reconstruct 0x26166b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>
// XP2 pending 0x24d5d30
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::EffectFactory() {
    /* XP2 assembly
    0x24d5d30: push   r14
    0x24d5d32: push   rbx
    0x24d5d33: push   rax
    0x24d5d34: mov    rbx,rdi
    0x24d5d37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d5d3c: mov    rax,QWORD PTR [rip+0x1630515]        # 3b06258 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>+0x83c70>
    0x24d5d43: add    rax,0x10
    0x24d5d47: mov    QWORD PTR [rbx],rax
    0x24d5d4a: lea    rdi,[rip+0x9c4094]        # 2e99de5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x46b5>
    0x24d5d51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d5d56: mov    DWORD PTR [rbx+0x8],eax
    0x24d5d59: add    rsp,0x8
    0x24d5d5d: pop    rbx
    0x24d5d5e: pop    r14
    0x24d5d60: ret
    0x24d5d61: mov    r14,rax
    0x24d5d64: mov    rdi,rbx
    0x24d5d67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d5d6c: mov    rdi,r14
    0x24d5d6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d5d30";
}
// XP2 pending 0x24d5e50
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::~EffectFactory() {
    /* XP2 assembly
    0x24d5e50: push   rbx
    0x24d5e51: mov    rbx,rdi
    0x24d5e54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d5e59: mov    rdi,rbx
    0x24d5e5c: pop    rbx
    0x24d5e5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d5e50";
}
// XP2 pending 0x24d5e70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::GetTypeId() const {
    /* XP2 assembly
    0x24d5e70: mov    eax,DWORD PTR [rdi+0x8]
    0x24d5e73: ret
    */
    throw "TODO: reconstruct 0x24d5e70";
}
// XP2 pending 0x24d5e80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::GetTypeName() const {
    /* XP2 assembly
    0x24d5e80: lea    rax,[rip+0x9c3f5e]        # 2e99de5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x46b5>
    0x24d5e87: ret
    */
    throw "TODO: reconstruct 0x24d5e80";
}
// XP2 pending 0x24d5e90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d5e90: ret
    */
    throw "TODO: reconstruct 0x24d5e90";
}
// XP2 pending 0x24d5ea0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d5ea0: mov    al,0x1
    0x24d5ea2: ret
    */
    throw "TODO: reconstruct 0x24d5ea0";
}
// XP2 pending 0x24d5eb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d5eb0: push   r15
    0x24d5eb2: push   r14
    0x24d5eb4: push   rbx
    0x24d5eb5: sub    rsp,0x20
    0x24d5eb9: mov    r14,rdx
    0x24d5ebc: mov    r15,rdi
    0x24d5ebf: lea    rbx,[rsp+0x8]
    0x24d5ec4: mov    rdi,rbx
    0x24d5ec7: call   1f5ffa0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::Allocator()@plt>
    0x24d5ecc: lea    rdi,[rsp+0x10]
    0x24d5ed1: mov    rsi,rbx
    0x24d5ed4: call   1f7a990 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEndToSuffering> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEndToSuffering>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEndToSuffering> const&)@plt>
    0x24d5ed9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d5ede: test   rdi,rdi
    0x24d5ee1: je     24d5f0a
    0x24d5ee3: mov    rsi,r14
    0x24d5ee6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d5eeb: test   al,al
    0x24d5eed: je     24d5f0a
    0x24d5eef: mov    rax,QWORD PTR [rsp+0x10]
    0x24d5ef4: mov    QWORD PTR [r15],rax
    0x24d5ef7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d5efc: mov    QWORD PTR [r15+0x8],rax
    0x24d5f00: xorps  xmm0,xmm0
    0x24d5f03: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d5f08: jmp    24d5f11
    0x24d5f0a: xorps  xmm0,xmm0
    0x24d5f0d: movups XMMWORD PTR [r15],xmm0
    0x24d5f11: lea    rdi,[rsp+0x10]
    0x24d5f16: call   1f1a3e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::~shared_ptr()@plt>
    0x24d5f1b: lea    rdi,[rsp+0x8]
    0x24d5f20: call   1f3d7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::~Allocator()@plt>
    0x24d5f25: mov    rax,r15
    0x24d5f28: add    rsp,0x20
    0x24d5f2c: pop    rbx
    0x24d5f2d: pop    r14
    0x24d5f2f: pop    r15
    0x24d5f31: ret
    0x24d5f32: mov    rbx,rax
    0x24d5f35: lea    rdi,[rsp+0x10]
    0x24d5f3a: call   1f1a3e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::~shared_ptr()@plt>
    0x24d5f3f: jmp    24d5f44
    0x24d5f41: mov    rbx,rax
    0x24d5f44: lea    rdi,[rsp+0x8]
    0x24d5f49: call   1f3d7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::~Allocator()@plt>
    0x24d5f4e: mov    rdi,rbx
    0x24d5f51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d5eb0";
}
// XP2 pending 0x24d5f60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d5f60: xor    eax,eax
    0x24d5f62: cmp    QWORD PTR [rsi],0x0
    0x24d5f66: sete   al
    0x24d5f69: lea    eax,[rax+rax*4]
    0x24d5f6c: ret
    */
    throw "TODO: reconstruct 0x24d5f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>
// XP2 pending 0x24d6300
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::EffectFactory() {
    /* XP2 assembly
    0x24d6300: push   r14
    0x24d6302: push   rbx
    0x24d6303: push   rax
    0x24d6304: mov    rbx,rdi
    0x24d6307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d630c: mov    rax,QWORD PTR [rip+0x1644d1d]        # 3b1b030 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>+0x98988>
    0x24d6313: add    rax,0x10
    0x24d6317: mov    QWORD PTR [rbx],rax
    0x24d631a: lea    rdi,[rip+0x9c3b74]        # 2e99e95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4765>
    0x24d6321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d6326: mov    DWORD PTR [rbx+0x8],eax
    0x24d6329: add    rsp,0x8
    0x24d632d: pop    rbx
    0x24d632e: pop    r14
    0x24d6330: ret
    0x24d6331: mov    r14,rax
    0x24d6334: mov    rdi,rbx
    0x24d6337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d633c: mov    rdi,r14
    0x24d633f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d6300";
}
// XP2 pending 0x24d6420
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::~EffectFactory() {
    /* XP2 assembly
    0x24d6420: push   rbx
    0x24d6421: mov    rbx,rdi
    0x24d6424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d6429: mov    rdi,rbx
    0x24d642c: pop    rbx
    0x24d642d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d6420";
}
// XP2 pending 0x24d6440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::GetTypeId() const {
    /* XP2 assembly
    0x24d6440: mov    eax,DWORD PTR [rdi+0x8]
    0x24d6443: ret
    */
    throw "TODO: reconstruct 0x24d6440";
}
// XP2 pending 0x24d6450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::GetTypeName() const {
    /* XP2 assembly
    0x24d6450: lea    rax,[rip+0x9c3a3e]        # 2e99e95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4765>
    0x24d6457: ret
    */
    throw "TODO: reconstruct 0x24d6450";
}
// XP2 pending 0x24d6460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d6460: ret
    */
    throw "TODO: reconstruct 0x24d6460";
}
// XP2 pending 0x24d6470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d6470: mov    al,0x1
    0x24d6472: ret
    */
    throw "TODO: reconstruct 0x24d6470";
}
// XP2 pending 0x24d6480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d6480: push   r15
    0x24d6482: push   r14
    0x24d6484: push   rbx
    0x24d6485: sub    rsp,0x20
    0x24d6489: mov    r14,rdx
    0x24d648c: mov    r15,rdi
    0x24d648f: lea    rbx,[rsp+0x8]
    0x24d6494: mov    rdi,rbx
    0x24d6497: call   1f6b430 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEnvironment>::Allocator()@plt>
    0x24d649c: lea    rdi,[rsp+0x10]
    0x24d64a1: mov    rsi,rbx
    0x24d64a4: call   1fb78c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEnvironment> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEnvironment>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEnvironment>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEnvironment> const&)@plt>
    0x24d64a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d64ae: test   rdi,rdi
    0x24d64b1: je     24d64da
    0x24d64b3: mov    rsi,r14
    0x24d64b6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d64bb: test   al,al
    0x24d64bd: je     24d64da
    0x24d64bf: mov    rax,QWORD PTR [rsp+0x10]
    0x24d64c4: mov    QWORD PTR [r15],rax
    0x24d64c7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d64cc: mov    QWORD PTR [r15+0x8],rax
    0x24d64d0: xorps  xmm0,xmm0
    0x24d64d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d64d8: jmp    24d64e1
    0x24d64da: xorps  xmm0,xmm0
    0x24d64dd: movups XMMWORD PTR [r15],xmm0
    0x24d64e1: lea    rdi,[rsp+0x10]
    0x24d64e6: call   1f8c1a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEnvironment>::~shared_ptr()@plt>
    0x24d64eb: lea    rdi,[rsp+0x8]
    0x24d64f0: call   1ef7ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEnvironment>::~Allocator()@plt>
    0x24d64f5: mov    rax,r15
    0x24d64f8: add    rsp,0x20
    0x24d64fc: pop    rbx
    0x24d64fd: pop    r14
    0x24d64ff: pop    r15
    0x24d6501: ret
    0x24d6502: mov    rbx,rax
    0x24d6505: lea    rdi,[rsp+0x10]
    0x24d650a: call   1f8c1a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEnvironment>::~shared_ptr()@plt>
    0x24d650f: jmp    24d6514
    0x24d6511: mov    rbx,rax
    0x24d6514: lea    rdi,[rsp+0x8]
    0x24d6519: call   1ef7ee0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEnvironment>::~Allocator()@plt>
    0x24d651e: mov    rdi,rbx
    0x24d6521: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d6480";
}
// XP2 pending 0x24d6530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d6530: xor    eax,eax
    0x24d6532: cmp    QWORD PTR [rsi],0x0
    0x24d6536: sete   al
    0x24d6539: lea    eax,[rax+rax*4]
    0x24d653c: ret
    */
    throw "TODO: reconstruct 0x24d6530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>
// XP2 pending 0x24d3a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::EffectFactory() {
    /* XP2 assembly
    0x24d3a40: push   r14
    0x24d3a42: push   rbx
    0x24d3a43: push   rax
    0x24d3a44: mov    rbx,rdi
    0x24d3a47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d3a4c: mov    rax,QWORD PTR [rip+0x164bded]        # 3b1f840 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>+0x9d6d8>
    0x24d3a53: add    rax,0x10
    0x24d3a57: mov    QWORD PTR [rbx],rax
    0x24d3a5a: lea    rdi,[rip+0x9c5f4c]        # 2e999ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x427d>
    0x24d3a61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d3a66: mov    DWORD PTR [rbx+0x8],eax
    0x24d3a69: add    rsp,0x8
    0x24d3a6d: pop    rbx
    0x24d3a6e: pop    r14
    0x24d3a70: ret
    0x24d3a71: mov    r14,rax
    0x24d3a74: mov    rdi,rbx
    0x24d3a77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d3a7c: mov    rdi,r14
    0x24d3a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d3a40";
}
// XP2 pending 0x24d3b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::~EffectFactory() {
    /* XP2 assembly
    0x24d3b60: push   rbx
    0x24d3b61: mov    rbx,rdi
    0x24d3b64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d3b69: mov    rdi,rbx
    0x24d3b6c: pop    rbx
    0x24d3b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d3b60";
}
// XP2 pending 0x24d3b80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::GetTypeId() const {
    /* XP2 assembly
    0x24d3b80: mov    eax,DWORD PTR [rdi+0x8]
    0x24d3b83: ret
    */
    throw "TODO: reconstruct 0x24d3b80";
}
// XP2 pending 0x24d3b90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::GetTypeName() const {
    /* XP2 assembly
    0x24d3b90: lea    rax,[rip+0x9c5e16]        # 2e999ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x427d>
    0x24d3b97: ret
    */
    throw "TODO: reconstruct 0x24d3b90";
}
// XP2 pending 0x24d3ba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d3ba0: ret
    */
    throw "TODO: reconstruct 0x24d3ba0";
}
// XP2 pending 0x24d3bb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d3bb0: mov    al,0x1
    0x24d3bb2: ret
    */
    throw "TODO: reconstruct 0x24d3bb0";
}
// XP2 pending 0x24d3bc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d3bc0: push   r15
    0x24d3bc2: push   r14
    0x24d3bc4: push   rbx
    0x24d3bc5: sub    rsp,0x20
    0x24d3bc9: mov    r14,rdx
    0x24d3bcc: mov    r15,rdi
    0x24d3bcf: lea    rbx,[rsp+0x8]
    0x24d3bd4: mov    rdi,rbx
    0x24d3bd7: call   1ee3b80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::Allocator()@plt>
    0x24d3bdc: lea    rdi,[rsp+0x10]
    0x24d3be1: mov    rsi,rbx
    0x24d3be4: call   1ecdee0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands> const&)@plt>
    0x24d3be9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d3bee: test   rdi,rdi
    0x24d3bf1: je     24d3c1a
    0x24d3bf3: mov    rsi,r14
    0x24d3bf6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d3bfb: test   al,al
    0x24d3bfd: je     24d3c1a
    0x24d3bff: mov    rax,QWORD PTR [rsp+0x10]
    0x24d3c04: mov    QWORD PTR [r15],rax
    0x24d3c07: mov    rax,QWORD PTR [rsp+0x18]
    0x24d3c0c: mov    QWORD PTR [r15+0x8],rax
    0x24d3c10: xorps  xmm0,xmm0
    0x24d3c13: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d3c18: jmp    24d3c21
    0x24d3c1a: xorps  xmm0,xmm0
    0x24d3c1d: movups XMMWORD PTR [r15],xmm0
    0x24d3c21: lea    rdi,[rsp+0x10]
    0x24d3c26: call   1e62310 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::~shared_ptr()@plt>
    0x24d3c2b: lea    rdi,[rsp+0x8]
    0x24d3c30: call   1f9f3c0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::~Allocator()@plt>
    0x24d3c35: mov    rax,r15
    0x24d3c38: add    rsp,0x20
    0x24d3c3c: pop    rbx
    0x24d3c3d: pop    r14
    0x24d3c3f: pop    r15
    0x24d3c41: ret
    0x24d3c42: mov    rbx,rax
    0x24d3c45: lea    rdi,[rsp+0x10]
    0x24d3c4a: call   1e62310 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::~shared_ptr()@plt>
    0x24d3c4f: jmp    24d3c54
    0x24d3c51: mov    rbx,rax
    0x24d3c54: lea    rdi,[rsp+0x8]
    0x24d3c59: call   1f9f3c0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::~Allocator()@plt>
    0x24d3c5e: mov    rdi,rbx
    0x24d3c61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d3bc0";
}
// XP2 pending 0x24d3c70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEthiopianHighlands>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d3c70: xor    eax,eax
    0x24d3c72: cmp    QWORD PTR [rsi],0x0
    0x24d3c76: sete   al
    0x24d3c79: lea    eax,[rax+rax*4]
    0x24d3c7c: ret
    */
    throw "TODO: reconstruct 0x24d3c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>
// XP2 pending 0x24d68d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::EffectFactory() {
    /* XP2 assembly
    0x24d68d0: push   r14
    0x24d68d2: push   rbx
    0x24d68d3: push   rax
    0x24d68d4: mov    rbx,rdi
    0x24d68d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d68dc: mov    rax,QWORD PTR [rip+0x16383dd]        # 3b0ecc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>+0x8c558>
    0x24d68e3: add    rax,0x10
    0x24d68e7: mov    QWORD PTR [rbx],rax
    0x24d68ea: lea    rdi,[rip+0x9c3625]        # 2e99f16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47e6>
    0x24d68f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d68f6: mov    DWORD PTR [rbx+0x8],eax
    0x24d68f9: add    rsp,0x8
    0x24d68fd: pop    rbx
    0x24d68fe: pop    r14
    0x24d6900: ret
    0x24d6901: mov    r14,rax
    0x24d6904: mov    rdi,rbx
    0x24d6907: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d690c: mov    rdi,r14
    0x24d690f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d68d0";
}
// XP2 pending 0x24d69f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::~EffectFactory() {
    /* XP2 assembly
    0x24d69f0: push   rbx
    0x24d69f1: mov    rbx,rdi
    0x24d69f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d69f9: mov    rdi,rbx
    0x24d69fc: pop    rbx
    0x24d69fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d69f0";
}
// XP2 pending 0x24d6a10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::GetTypeId() const {
    /* XP2 assembly
    0x24d6a10: mov    eax,DWORD PTR [rdi+0x8]
    0x24d6a13: ret
    */
    throw "TODO: reconstruct 0x24d6a10";
}
// XP2 pending 0x24d6a20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::GetTypeName() const {
    /* XP2 assembly
    0x24d6a20: lea    rax,[rip+0x9c34ef]        # 2e99f16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47e6>
    0x24d6a27: ret
    */
    throw "TODO: reconstruct 0x24d6a20";
}
// XP2 pending 0x24d6a30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d6a30: ret
    */
    throw "TODO: reconstruct 0x24d6a30";
}
// XP2 pending 0x24d6a40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d6a40: mov    al,0x1
    0x24d6a42: ret
    */
    throw "TODO: reconstruct 0x24d6a40";
}
// XP2 pending 0x24d6a50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d6a50: push   r15
    0x24d6a52: push   r14
    0x24d6a54: push   rbx
    0x24d6a55: sub    rsp,0x20
    0x24d6a59: mov    r14,rdx
    0x24d6a5c: mov    r15,rdi
    0x24d6a5f: lea    rbx,[rsp+0x8]
    0x24d6a64: mov    rdi,rbx
    0x24d6a67: call   1f48990 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaExploitative>::Allocator()@plt>
    0x24d6a6c: lea    rdi,[rsp+0x10]
    0x24d6a71: mov    rsi,rbx
    0x24d6a74: call   1ec50b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaExploitative> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaExploitative>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaExploitative>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaExploitative> const&)@plt>
    0x24d6a79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d6a7e: test   rdi,rdi
    0x24d6a81: je     24d6aaa
    0x24d6a83: mov    rsi,r14
    0x24d6a86: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d6a8b: test   al,al
    0x24d6a8d: je     24d6aaa
    0x24d6a8f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d6a94: mov    QWORD PTR [r15],rax
    0x24d6a97: mov    rax,QWORD PTR [rsp+0x18]
    0x24d6a9c: mov    QWORD PTR [r15+0x8],rax
    0x24d6aa0: xorps  xmm0,xmm0
    0x24d6aa3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d6aa8: jmp    24d6ab1
    0x24d6aaa: xorps  xmm0,xmm0
    0x24d6aad: movups XMMWORD PTR [r15],xmm0
    0x24d6ab1: lea    rdi,[rsp+0x10]
    0x24d6ab6: call   1faa580 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaExploitative>::~shared_ptr()@plt>
    0x24d6abb: lea    rdi,[rsp+0x8]
    0x24d6ac0: call   1e54bc0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaExploitative>::~Allocator()@plt>
    0x24d6ac5: mov    rax,r15
    0x24d6ac8: add    rsp,0x20
    0x24d6acc: pop    rbx
    0x24d6acd: pop    r14
    0x24d6acf: pop    r15
    0x24d6ad1: ret
    0x24d6ad2: mov    rbx,rax
    0x24d6ad5: lea    rdi,[rsp+0x10]
    0x24d6ada: call   1faa580 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaExploitative>::~shared_ptr()@plt>
    0x24d6adf: jmp    24d6ae4
    0x24d6ae1: mov    rbx,rax
    0x24d6ae4: lea    rdi,[rsp+0x8]
    0x24d6ae9: call   1e54bc0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaExploitative>::~Allocator()@plt>
    0x24d6aee: mov    rdi,rbx
    0x24d6af1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d6a50";
}
// XP2 pending 0x24d6b00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaExploitative>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d6b00: xor    eax,eax
    0x24d6b02: cmp    QWORD PTR [rsi],0x0
    0x24d6b06: sete   al
    0x24d6b09: lea    eax,[rax+rax*4]
    0x24d6b0c: ret
    */
    throw "TODO: reconstruct 0x24d6b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>
// XP2 pending 0x2619680
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::EffectFactory() {
    /* XP2 assembly
    0x2619680: push   r14
    0x2619682: push   rbx
    0x2619683: push   rax
    0x2619684: mov    rbx,rdi
    0x2619687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261968c: mov    rax,QWORD PTR [rip+0x14f693d]        # 3b0ffd0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>+0x6b218>
    0x2619693: add    rax,0x10
    0x2619697: mov    QWORD PTR [rbx],rax
    0x261969a: lea    rdi,[rip+0x88abc2]        # 2ea4263 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb33>
    0x26196a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26196a6: mov    DWORD PTR [rbx+0x8],eax
    0x26196a9: add    rsp,0x8
    0x26196ad: pop    rbx
    0x26196ae: pop    r14
    0x26196b0: ret
    0x26196b1: mov    r14,rax
    0x26196b4: mov    rdi,rbx
    0x26196b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26196bc: mov    rdi,r14
    0x26196bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2619680";
}
// XP2 pending 0x26197a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::~EffectFactory() {
    /* XP2 assembly
    0x26197a0: push   rbx
    0x26197a1: mov    rbx,rdi
    0x26197a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26197a9: mov    rdi,rbx
    0x26197ac: pop    rbx
    0x26197ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26197a0";
}
// XP2 pending 0x26197c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::GetTypeId() const {
    /* XP2 assembly
    0x26197c0: mov    eax,DWORD PTR [rdi+0x8]
    0x26197c3: ret
    */
    throw "TODO: reconstruct 0x26197c0";
}
// XP2 pending 0x26197d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::GetTypeName() const {
    /* XP2 assembly
    0x26197d0: lea    rax,[rip+0x88aa8c]        # 2ea4263 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeb33>
    0x26197d7: ret
    */
    throw "TODO: reconstruct 0x26197d0";
}
// XP2 pending 0x26197e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26197e0: ret
    */
    throw "TODO: reconstruct 0x26197e0";
}
// XP2 pending 0x26197f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26197f0: mov    al,0x1
    0x26197f2: ret
    */
    throw "TODO: reconstruct 0x26197f0";
}
// XP2 pending 0x2619800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2619800: push   r15
    0x2619802: push   r14
    0x2619804: push   rbx
    0x2619805: sub    rsp,0x20
    0x2619809: mov    r14,rdx
    0x261980c: mov    r15,rdi
    0x261980f: lea    rbx,[rsp+0x8]
    0x2619814: mov    rdi,rbx
    0x2619817: call   1f36d90 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaFlatEarther>::Allocator()@plt>
    0x261981c: lea    rdi,[rsp+0x10]
    0x2619821: mov    rsi,rbx
    0x2619824: call   1f7f460 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaFlatEarther> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaFlatEarther>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaFlatEarther>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaFlatEarther> const&)@plt>
    0x2619829: mov    rdi,QWORD PTR [rsp+0x10]
    0x261982e: test   rdi,rdi
    0x2619831: je     261985a
    0x2619833: mov    rsi,r14
    0x2619836: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261983b: test   al,al
    0x261983d: je     261985a
    0x261983f: mov    rax,QWORD PTR [rsp+0x10]
    0x2619844: mov    QWORD PTR [r15],rax
    0x2619847: mov    rax,QWORD PTR [rsp+0x18]
    0x261984c: mov    QWORD PTR [r15+0x8],rax
    0x2619850: xorps  xmm0,xmm0
    0x2619853: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2619858: jmp    2619861
    0x261985a: xorps  xmm0,xmm0
    0x261985d: movups XMMWORD PTR [r15],xmm0
    0x2619861: lea    rdi,[rsp+0x10]
    0x2619866: call   1e162d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaFlatEarther>::~shared_ptr()@plt>
    0x261986b: lea    rdi,[rsp+0x8]
    0x2619870: call   1e58190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaFlatEarther>::~Allocator()@plt>
    0x2619875: mov    rax,r15
    0x2619878: add    rsp,0x20
    0x261987c: pop    rbx
    0x261987d: pop    r14
    0x261987f: pop    r15
    0x2619881: ret
    0x2619882: mov    rbx,rax
    0x2619885: lea    rdi,[rsp+0x10]
    0x261988a: call   1e162d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaFlatEarther>::~shared_ptr()@plt>
    0x261988f: jmp    2619894
    0x2619891: mov    rbx,rax
    0x2619894: lea    rdi,[rsp+0x8]
    0x2619899: call   1e58190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaFlatEarther>::~Allocator()@plt>
    0x261989e: mov    rdi,rbx
    0x26198a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2619800";
}
// XP2 pending 0x26198b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaFlatEarther>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26198b0: xor    eax,eax
    0x26198b2: cmp    QWORD PTR [rsi],0x0
    0x26198b6: sete   al
    0x26198b9: lea    eax,[rax+rax*4]
    0x26198bc: ret
    */
    throw "TODO: reconstruct 0x26198b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>
// XP2 pending 0x24d6ea0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::EffectFactory() {
    /* XP2 assembly
    0x24d6ea0: push   r14
    0x24d6ea2: push   rbx
    0x24d6ea3: push   rax
    0x24d6ea4: mov    rbx,rdi
    0x24d6ea7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d6eac: mov    rax,QWORD PTR [rip+0x16312d5]        # 3b08188 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>+0x85960>
    0x24d6eb3: add    rax,0x10
    0x24d6eb7: mov    QWORD PTR [rbx],rax
    0x24d6eba: lea    rdi,[rip+0x9c30f7]        # 2e99fb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4888>
    0x24d6ec1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d6ec6: mov    DWORD PTR [rbx+0x8],eax
    0x24d6ec9: add    rsp,0x8
    0x24d6ecd: pop    rbx
    0x24d6ece: pop    r14
    0x24d6ed0: ret
    0x24d6ed1: mov    r14,rax
    0x24d6ed4: mov    rdi,rbx
    0x24d6ed7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d6edc: mov    rdi,r14
    0x24d6edf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d6ea0";
}
// XP2 pending 0x24d6fc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x24d6fc0: push   rbx
    0x24d6fc1: mov    rbx,rdi
    0x24d6fc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d6fc9: mov    rdi,rbx
    0x24d6fcc: pop    rbx
    0x24d6fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d6fc0";
}
// XP2 pending 0x24d6fe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x24d6fe0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d6fe3: ret
    */
    throw "TODO: reconstruct 0x24d6fe0";
}
// XP2 pending 0x24d6ff0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x24d6ff0: lea    rax,[rip+0x9c2fc1]        # 2e99fb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4888>
    0x24d6ff7: ret
    */
    throw "TODO: reconstruct 0x24d6ff0";
}
// XP2 pending 0x24d7000
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d7000: ret
    */
    throw "TODO: reconstruct 0x24d7000";
}
// XP2 pending 0x24d7010
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d7010: mov    al,0x1
    0x24d7012: ret
    */
    throw "TODO: reconstruct 0x24d7010";
}
// XP2 pending 0x24d7020
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d7020: push   r15
    0x24d7022: push   r14
    0x24d7024: push   rbx
    0x24d7025: sub    rsp,0x20
    0x24d7029: mov    r14,rdx
    0x24d702c: mov    r15,rdi
    0x24d702f: lea    rbx,[rsp+0x8]
    0x24d7034: mov    rdi,rbx
    0x24d7037: call   1e76c70 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::Allocator()@plt>
    0x24d703c: lea    rdi,[rsp+0x10]
    0x24d7041: mov    rsi,rbx
    0x24d7044: call   1ed6420 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts> const&)@plt>
    0x24d7049: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d704e: test   rdi,rdi
    0x24d7051: je     24d707a
    0x24d7053: mov    rsi,r14
    0x24d7056: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d705b: test   al,al
    0x24d705d: je     24d707a
    0x24d705f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d7064: mov    QWORD PTR [r15],rax
    0x24d7067: mov    rax,QWORD PTR [rsp+0x18]
    0x24d706c: mov    QWORD PTR [r15+0x8],rax
    0x24d7070: xorps  xmm0,xmm0
    0x24d7073: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d7078: jmp    24d7081
    0x24d707a: xorps  xmm0,xmm0
    0x24d707d: movups XMMWORD PTR [r15],xmm0
    0x24d7081: lea    rdi,[rsp+0x10]
    0x24d7086: call   1f881f0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::~shared_ptr()@plt>
    0x24d708b: lea    rdi,[rsp+0x8]
    0x24d7090: call   1ea5a80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::~Allocator()@plt>
    0x24d7095: mov    rax,r15
    0x24d7098: add    rsp,0x20
    0x24d709c: pop    rbx
    0x24d709d: pop    r14
    0x24d709f: pop    r15
    0x24d70a1: ret
    0x24d70a2: mov    rbx,rax
    0x24d70a5: lea    rdi,[rsp+0x10]
    0x24d70aa: call   1f881f0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::~shared_ptr()@plt>
    0x24d70af: jmp    24d70b4
    0x24d70b1: mov    rbx,rax
    0x24d70b4: lea    rdi,[rsp+0x8]
    0x24d70b9: call   1ea5a80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::~Allocator()@plt>
    0x24d70be: mov    rdi,rbx
    0x24d70c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d7020";
}
// XP2 pending 0x24d70d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHammurabiDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d70d0: xor    eax,eax
    0x24d70d2: cmp    QWORD PTR [rsi],0x0
    0x24d70d6: sete   al
    0x24d70d9: lea    eax,[rax+rax*4]
    0x24d70dc: ret
    */
    throw "TODO: reconstruct 0x24d70d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>
// XP2 pending 0x259bbc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::EffectFactory() {
    /* XP2 assembly
    0x259bbc0: push   r14
    0x259bbc2: push   rbx
    0x259bbc3: push   rax
    0x259bbc4: mov    rbx,rdi
    0x259bbc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259bbcc: mov    rax,QWORD PTR [rip+0x1580975]        # 3b1c548 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>+0x855a0>
    0x259bbd3: add    rax,0x10
    0x259bbd7: mov    QWORD PTR [rbx],rax
    0x259bbda: lea    rdi,[rip+0x90362a]        # 2e9f20b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9adb>
    0x259bbe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259bbe6: mov    DWORD PTR [rbx+0x8],eax
    0x259bbe9: add    rsp,0x8
    0x259bbed: pop    rbx
    0x259bbee: pop    r14
    0x259bbf0: ret
    0x259bbf1: mov    r14,rax
    0x259bbf4: mov    rdi,rbx
    0x259bbf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259bbfc: mov    rdi,r14
    0x259bbff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259bbc0";
}
// XP2 pending 0x259bce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::~EffectFactory() {
    /* XP2 assembly
    0x259bce0: push   rbx
    0x259bce1: mov    rbx,rdi
    0x259bce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259bce9: mov    rdi,rbx
    0x259bcec: pop    rbx
    0x259bced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259bce0";
}
// XP2 pending 0x259bd00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::GetTypeId() const {
    /* XP2 assembly
    0x259bd00: mov    eax,DWORD PTR [rdi+0x8]
    0x259bd03: ret
    */
    throw "TODO: reconstruct 0x259bd00";
}
// XP2 pending 0x259bd10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::GetTypeName() const {
    /* XP2 assembly
    0x259bd10: lea    rax,[rip+0x9034f4]        # 2e9f20b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9adb>
    0x259bd17: ret
    */
    throw "TODO: reconstruct 0x259bd10";
}
// XP2 pending 0x259bd20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259bd20: ret
    */
    throw "TODO: reconstruct 0x259bd20";
}
// XP2 pending 0x259bd30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259bd30: mov    al,0x1
    0x259bd32: ret
    */
    throw "TODO: reconstruct 0x259bd30";
}
// XP2 pending 0x259bd40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259bd40: push   r15
    0x259bd42: push   r14
    0x259bd44: push   rbx
    0x259bd45: sub    rsp,0x20
    0x259bd49: mov    r14,rdx
    0x259bd4c: mov    r15,rdi
    0x259bd4f: lea    rbx,[rsp+0x8]
    0x259bd54: mov    rdi,rbx
    0x259bd57: call   1f2da50 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::Allocator()@plt>
    0x259bd5c: lea    rdi,[rsp+0x10]
    0x259bd61: mov    rsi,rbx
    0x259bd64: call   1f0dc10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHornChestLoins> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHornChestLoins>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHornChestLoins> const&)@plt>
    0x259bd69: mov    rdi,QWORD PTR [rsp+0x10]
    0x259bd6e: test   rdi,rdi
    0x259bd71: je     259bd9a
    0x259bd73: mov    rsi,r14
    0x259bd76: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259bd7b: test   al,al
    0x259bd7d: je     259bd9a
    0x259bd7f: mov    rax,QWORD PTR [rsp+0x10]
    0x259bd84: mov    QWORD PTR [r15],rax
    0x259bd87: mov    rax,QWORD PTR [rsp+0x18]
    0x259bd8c: mov    QWORD PTR [r15+0x8],rax
    0x259bd90: xorps  xmm0,xmm0
    0x259bd93: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259bd98: jmp    259bda1
    0x259bd9a: xorps  xmm0,xmm0
    0x259bd9d: movups XMMWORD PTR [r15],xmm0
    0x259bda1: lea    rdi,[rsp+0x10]
    0x259bda6: call   1fa6b30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::~shared_ptr()@plt>
    0x259bdab: lea    rdi,[rsp+0x8]
    0x259bdb0: call   1fa2a10 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::~Allocator()@plt>
    0x259bdb5: mov    rax,r15
    0x259bdb8: add    rsp,0x20
    0x259bdbc: pop    rbx
    0x259bdbd: pop    r14
    0x259bdbf: pop    r15
    0x259bdc1: ret
    0x259bdc2: mov    rbx,rax
    0x259bdc5: lea    rdi,[rsp+0x10]
    0x259bdca: call   1fa6b30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::~shared_ptr()@plt>
    0x259bdcf: jmp    259bdd4
    0x259bdd1: mov    rbx,rax
    0x259bdd4: lea    rdi,[rsp+0x8]
    0x259bdd9: call   1fa2a10 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::~Allocator()@plt>
    0x259bdde: mov    rdi,rbx
    0x259bde1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259bd40";
}
// XP2 pending 0x259bdf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259bdf0: xor    eax,eax
    0x259bdf2: cmp    QWORD PTR [rsi],0x0
    0x259bdf6: sete   al
    0x259bdf9: lea    eax,[rax+rax*4]
    0x259bdfc: ret
    */
    throw "TODO: reconstruct 0x259bdf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>
// XP2 pending 0x2619c50
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::EffectFactory() {
    /* XP2 assembly
    0x2619c50: push   r14
    0x2619c52: push   rbx
    0x2619c53: push   rax
    0x2619c54: mov    rbx,rdi
    0x2619c57: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2619c5c: mov    rax,QWORD PTR [rip+0x14f15c5]        # 3b0b228 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>+0x663b0>
    0x2619c63: add    rax,0x10
    0x2619c67: mov    QWORD PTR [rbx],rax
    0x2619c6a: lea    rdi,[rip+0x88a673]        # 2ea42e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebb4>
    0x2619c71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2619c76: mov    DWORD PTR [rbx+0x8],eax
    0x2619c79: add    rsp,0x8
    0x2619c7d: pop    rbx
    0x2619c7e: pop    r14
    0x2619c80: ret
    0x2619c81: mov    r14,rax
    0x2619c84: mov    rdi,rbx
    0x2619c87: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2619c8c: mov    rdi,r14
    0x2619c8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2619c50";
}
// XP2 pending 0x2619d70
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::~EffectFactory() {
    /* XP2 assembly
    0x2619d70: push   rbx
    0x2619d71: mov    rbx,rdi
    0x2619d74: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2619d79: mov    rdi,rbx
    0x2619d7c: pop    rbx
    0x2619d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2619d70";
}
// XP2 pending 0x2619d90
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::GetTypeId() const {
    /* XP2 assembly
    0x2619d90: mov    eax,DWORD PTR [rdi+0x8]
    0x2619d93: ret
    */
    throw "TODO: reconstruct 0x2619d90";
}
// XP2 pending 0x2619da0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::GetTypeName() const {
    /* XP2 assembly
    0x2619da0: lea    rax,[rip+0x88a53d]        # 2ea42e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebb4>
    0x2619da7: ret
    */
    throw "TODO: reconstruct 0x2619da0";
}
// XP2 pending 0x2619db0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2619db0: ret
    */
    throw "TODO: reconstruct 0x2619db0";
}
// XP2 pending 0x2619dc0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2619dc0: mov    al,0x1
    0x2619dc2: ret
    */
    throw "TODO: reconstruct 0x2619dc0";
}
// XP2 pending 0x2619dd0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2619dd0: push   r15
    0x2619dd2: push   r14
    0x2619dd4: push   rbx
    0x2619dd5: sub    rsp,0x20
    0x2619dd9: mov    r14,rdx
    0x2619ddc: mov    r15,rdi
    0x2619ddf: lea    rbx,[rsp+0x8]
    0x2619de4: mov    rdi,rbx
    0x2619de7: call   1e674b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHorseLord>::Allocator()@plt>
    0x2619dec: lea    rdi,[rsp+0x10]
    0x2619df1: mov    rsi,rbx
    0x2619df4: call   1f3d2f0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHorseLord> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHorseLord>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHorseLord>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHorseLord> const&)@plt>
    0x2619df9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2619dfe: test   rdi,rdi
    0x2619e01: je     2619e2a
    0x2619e03: mov    rsi,r14
    0x2619e06: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2619e0b: test   al,al
    0x2619e0d: je     2619e2a
    0x2619e0f: mov    rax,QWORD PTR [rsp+0x10]
    0x2619e14: mov    QWORD PTR [r15],rax
    0x2619e17: mov    rax,QWORD PTR [rsp+0x18]
    0x2619e1c: mov    QWORD PTR [r15+0x8],rax
    0x2619e20: xorps  xmm0,xmm0
    0x2619e23: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2619e28: jmp    2619e31
    0x2619e2a: xorps  xmm0,xmm0
    0x2619e2d: movups XMMWORD PTR [r15],xmm0
    0x2619e31: lea    rdi,[rsp+0x10]
    0x2619e36: call   1edb2e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHorseLord>::~shared_ptr()@plt>
    0x2619e3b: lea    rdi,[rsp+0x8]
    0x2619e40: call   1ea6b20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHorseLord>::~Allocator()@plt>
    0x2619e45: mov    rax,r15
    0x2619e48: add    rsp,0x20
    0x2619e4c: pop    rbx
    0x2619e4d: pop    r14
    0x2619e4f: pop    r15
    0x2619e51: ret
    0x2619e52: mov    rbx,rax
    0x2619e55: lea    rdi,[rsp+0x10]
    0x2619e5a: call   1edb2e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaHorseLord>::~shared_ptr()@plt>
    0x2619e5f: jmp    2619e64
    0x2619e61: mov    rbx,rax
    0x2619e64: lea    rdi,[rsp+0x8]
    0x2619e69: call   1ea6b20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaHorseLord>::~Allocator()@plt>
    0x2619e6e: mov    rdi,rbx
    0x2619e71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2619dd0";
}
// XP2 pending 0x2619e80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2619e80: xor    eax,eax
    0x2619e82: cmp    QWORD PTR [rsi],0x0
    0x2619e86: sete   al
    0x2619e89: lea    eax,[rax+rax*4]
    0x2619e8c: ret
    */
    throw "TODO: reconstruct 0x2619e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>
// XP2 pending 0x261a220
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::EffectFactory() {
    /* XP2 assembly
    0x261a220: push   r14
    0x261a222: push   rbx
    0x261a223: push   rax
    0x261a224: mov    rbx,rdi
    0x261a227: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261a22c: mov    rax,QWORD PTR [rip+0x150392d]        # 3b1db60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>+0x78c28>
    0x261a233: add    rax,0x10
    0x261a237: mov    QWORD PTR [rbx],rax
    0x261a23a: lea    rdi,[rip+0x88a0e6]        # 2ea4327 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebf7>
    0x261a241: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261a246: mov    DWORD PTR [rbx+0x8],eax
    0x261a249: add    rsp,0x8
    0x261a24d: pop    rbx
    0x261a24e: pop    r14
    0x261a250: ret
    0x261a251: mov    r14,rax
    0x261a254: mov    rdi,rbx
    0x261a257: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261a25c: mov    rdi,r14
    0x261a25f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261a220";
}
// XP2 pending 0x261a340
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::~EffectFactory() {
    /* XP2 assembly
    0x261a340: push   rbx
    0x261a341: mov    rbx,rdi
    0x261a344: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261a349: mov    rdi,rbx
    0x261a34c: pop    rbx
    0x261a34d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261a340";
}
// XP2 pending 0x261a360
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::GetTypeId() const {
    /* XP2 assembly
    0x261a360: mov    eax,DWORD PTR [rdi+0x8]
    0x261a363: ret
    */
    throw "TODO: reconstruct 0x261a360";
}
// XP2 pending 0x261a370
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::GetTypeName() const {
    /* XP2 assembly
    0x261a370: lea    rax,[rip+0x889fb0]        # 2ea4327 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebf7>
    0x261a377: ret
    */
    throw "TODO: reconstruct 0x261a370";
}
// XP2 pending 0x261a380
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261a380: ret
    */
    throw "TODO: reconstruct 0x261a380";
}
// XP2 pending 0x261a390
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261a390: mov    al,0x1
    0x261a392: ret
    */
    throw "TODO: reconstruct 0x261a390";
}
// XP2 pending 0x261a3a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261a3a0: push   r15
    0x261a3a2: push   r14
    0x261a3a4: push   rbx
    0x261a3a5: sub    rsp,0x20
    0x261a3a9: mov    r14,rdx
    0x261a3ac: mov    r15,rdi
    0x261a3af: lea    rbx,[rsp+0x8]
    0x261a3b4: mov    rdi,rbx
    0x261a3b7: call   1edcf50 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::Allocator()@plt>
    0x261a3bc: lea    rdi,[rsp+0x10]
    0x261a3c1: mov    rsi,rbx
    0x261a3c4: call   1eda600 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKaitiakitanga> const&)@plt>
    0x261a3c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x261a3ce: test   rdi,rdi
    0x261a3d1: je     261a3fa
    0x261a3d3: mov    rsi,r14
    0x261a3d6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261a3db: test   al,al
    0x261a3dd: je     261a3fa
    0x261a3df: mov    rax,QWORD PTR [rsp+0x10]
    0x261a3e4: mov    QWORD PTR [r15],rax
    0x261a3e7: mov    rax,QWORD PTR [rsp+0x18]
    0x261a3ec: mov    QWORD PTR [r15+0x8],rax
    0x261a3f0: xorps  xmm0,xmm0
    0x261a3f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261a3f8: jmp    261a401
    0x261a3fa: xorps  xmm0,xmm0
    0x261a3fd: movups XMMWORD PTR [r15],xmm0
    0x261a401: lea    rdi,[rsp+0x10]
    0x261a406: call   1f47060 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::~shared_ptr()@plt>
    0x261a40b: lea    rdi,[rsp+0x8]
    0x261a410: call   1fb5610 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::~Allocator()@plt>
    0x261a415: mov    rax,r15
    0x261a418: add    rsp,0x20
    0x261a41c: pop    rbx
    0x261a41d: pop    r14
    0x261a41f: pop    r15
    0x261a421: ret
    0x261a422: mov    rbx,rax
    0x261a425: lea    rdi,[rsp+0x10]
    0x261a42a: call   1f47060 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::~shared_ptr()@plt>
    0x261a42f: jmp    261a434
    0x261a431: mov    rbx,rax
    0x261a434: lea    rdi,[rsp+0x8]
    0x261a439: call   1fb5610 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::~Allocator()@plt>
    0x261a43e: mov    rdi,rbx
    0x261a441: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261a3a0";
}
// XP2 pending 0x261a450
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261a450: xor    eax,eax
    0x261a452: cmp    QWORD PTR [rsi],0x0
    0x261a456: sete   al
    0x261a459: lea    eax,[rax+rax*4]
    0x261a45c: ret
    */
    throw "TODO: reconstruct 0x261a450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>
// XP2 pending 0x24d7470
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::EffectFactory() {
    /* XP2 assembly
    0x24d7470: push   r14
    0x24d7472: push   rbx
    0x24d7473: push   rax
    0x24d7474: mov    rbx,rdi
    0x24d7477: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d747c: mov    rax,QWORD PTR [rip+0x16324ed]        # 3b09970 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>+0x87088>
    0x24d7483: add    rax,0x10
    0x24d7487: mov    QWORD PTR [rbx],rax
    0x24d748a: lea    rdi,[rip+0x9c2c44]        # 2e9a0d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49a5>
    0x24d7491: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d7496: mov    DWORD PTR [rbx+0x8],eax
    0x24d7499: add    rsp,0x8
    0x24d749d: pop    rbx
    0x24d749e: pop    r14
    0x24d74a0: ret
    0x24d74a1: mov    r14,rax
    0x24d74a4: mov    rdi,rbx
    0x24d74a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d74ac: mov    rdi,r14
    0x24d74af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d7470";
}
// XP2 pending 0x24d7590
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::~EffectFactory() {
    /* XP2 assembly
    0x24d7590: push   rbx
    0x24d7591: mov    rbx,rdi
    0x24d7594: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d7599: mov    rdi,rbx
    0x24d759c: pop    rbx
    0x24d759d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d7590";
}
// XP2 pending 0x24d75b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::GetTypeId() const {
    /* XP2 assembly
    0x24d75b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d75b3: ret
    */
    throw "TODO: reconstruct 0x24d75b0";
}
// XP2 pending 0x24d75c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::GetTypeName() const {
    /* XP2 assembly
    0x24d75c0: lea    rax,[rip+0x9c2b0e]        # 2e9a0d5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x49a5>
    0x24d75c7: ret
    */
    throw "TODO: reconstruct 0x24d75c0";
}
// XP2 pending 0x24d75d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d75d0: ret
    */
    throw "TODO: reconstruct 0x24d75d0";
}
// XP2 pending 0x24d75e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d75e0: mov    al,0x1
    0x24d75e2: ret
    */
    throw "TODO: reconstruct 0x24d75e0";
}
// XP2 pending 0x24d75f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d75f0: push   r15
    0x24d75f2: push   r14
    0x24d75f4: push   rbx
    0x24d75f5: sub    rsp,0x20
    0x24d75f9: mov    r14,rdx
    0x24d75fc: mov    r15,rdi
    0x24d75ff: lea    rbx,[rsp+0x8]
    0x24d7604: mov    rdi,rbx
    0x24d7607: call   1ed5e80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKublaiPax>::Allocator()@plt>
    0x24d760c: lea    rdi,[rsp+0x10]
    0x24d7611: mov    rsi,rbx
    0x24d7614: call   1f59260 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKublaiPax> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKublaiPax>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKublaiPax>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKublaiPax> const&)@plt>
    0x24d7619: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d761e: test   rdi,rdi
    0x24d7621: je     24d764a
    0x24d7623: mov    rsi,r14
    0x24d7626: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d762b: test   al,al
    0x24d762d: je     24d764a
    0x24d762f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d7634: mov    QWORD PTR [r15],rax
    0x24d7637: mov    rax,QWORD PTR [rsp+0x18]
    0x24d763c: mov    QWORD PTR [r15+0x8],rax
    0x24d7640: xorps  xmm0,xmm0
    0x24d7643: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d7648: jmp    24d7651
    0x24d764a: xorps  xmm0,xmm0
    0x24d764d: movups XMMWORD PTR [r15],xmm0
    0x24d7651: lea    rdi,[rsp+0x10]
    0x24d7656: call   1f9a1d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKublaiPax>::~shared_ptr()@plt>
    0x24d765b: lea    rdi,[rsp+0x8]
    0x24d7660: call   1e89120 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKublaiPax>::~Allocator()@plt>
    0x24d7665: mov    rax,r15
    0x24d7668: add    rsp,0x20
    0x24d766c: pop    rbx
    0x24d766d: pop    r14
    0x24d766f: pop    r15
    0x24d7671: ret
    0x24d7672: mov    rbx,rax
    0x24d7675: lea    rdi,[rsp+0x10]
    0x24d767a: call   1f9a1d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaKublaiPax>::~shared_ptr()@plt>
    0x24d767f: jmp    24d7684
    0x24d7681: mov    rbx,rax
    0x24d7684: lea    rdi,[rsp+0x8]
    0x24d7689: call   1e89120 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaKublaiPax>::~Allocator()@plt>
    0x24d768e: mov    rdi,rbx
    0x24d7691: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d75f0";
}
// XP2 pending 0x24d76a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d76a0: xor    eax,eax
    0x24d76a2: cmp    QWORD PTR [rsi],0x0
    0x24d76a6: sete   al
    0x24d76a9: lea    eax,[rax+rax*4]
    0x24d76ac: ret
    */
    throw "TODO: reconstruct 0x24d76a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>
// XP2 pending 0x24d7a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::EffectFactory() {
    /* XP2 assembly
    0x24d7a40: push   r14
    0x24d7a42: push   rbx
    0x24d7a43: push   rax
    0x24d7a44: mov    rbx,rdi
    0x24d7a47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d7a4c: mov    rax,QWORD PTR [rip+0x163c8ed]        # 3b14340 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>+0x91998>
    0x24d7a53: add    rax,0x10
    0x24d7a57: mov    QWORD PTR [rbx],rax
    0x24d7a5a: lea    rdi,[rip+0x9c2729]        # 2e9a18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a5a>
    0x24d7a61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d7a66: mov    DWORD PTR [rbx+0x8],eax
    0x24d7a69: add    rsp,0x8
    0x24d7a6d: pop    rbx
    0x24d7a6e: pop    r14
    0x24d7a70: ret
    0x24d7a71: mov    r14,rax
    0x24d7a74: mov    rdi,rbx
    0x24d7a77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d7a7c: mov    rdi,r14
    0x24d7a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d7a40";
}
// XP2 pending 0x24d7b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::~EffectFactory() {
    /* XP2 assembly
    0x24d7b60: push   rbx
    0x24d7b61: mov    rbx,rdi
    0x24d7b64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d7b69: mov    rdi,rbx
    0x24d7b6c: pop    rbx
    0x24d7b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d7b60";
}
// XP2 pending 0x24d7b80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::GetTypeId() const {
    /* XP2 assembly
    0x24d7b80: mov    eax,DWORD PTR [rdi+0x8]
    0x24d7b83: ret
    */
    throw "TODO: reconstruct 0x24d7b80";
}
// XP2 pending 0x24d7b90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::GetTypeName() const {
    /* XP2 assembly
    0x24d7b90: lea    rax,[rip+0x9c25f3]        # 2e9a18a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4a5a>
    0x24d7b97: ret
    */
    throw "TODO: reconstruct 0x24d7b90";
}
// XP2 pending 0x24d7ba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d7ba0: ret
    */
    throw "TODO: reconstruct 0x24d7ba0";
}
// XP2 pending 0x24d7bb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d7bb0: mov    al,0x1
    0x24d7bb2: ret
    */
    throw "TODO: reconstruct 0x24d7bb0";
}
// XP2 pending 0x24d7bc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d7bc0: push   r15
    0x24d7bc2: push   r14
    0x24d7bc4: push   rbx
    0x24d7bc5: sub    rsp,0x20
    0x24d7bc9: mov    r14,rdx
    0x24d7bcc: mov    r15,rdi
    0x24d7bcf: lea    rbx,[rsp+0x8]
    0x24d7bd4: mov    rdi,rbx
    0x24d7bd7: call   1f36c60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::Allocator()@plt>
    0x24d7bdc: lea    rdi,[rsp+0x10]
    0x24d7be1: mov    rsi,rbx
    0x24d7be4: call   1f2aa10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLastVikingKing> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLastVikingKing>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLastVikingKing> const&)@plt>
    0x24d7be9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d7bee: test   rdi,rdi
    0x24d7bf1: je     24d7c1a
    0x24d7bf3: mov    rsi,r14
    0x24d7bf6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d7bfb: test   al,al
    0x24d7bfd: je     24d7c1a
    0x24d7bff: mov    rax,QWORD PTR [rsp+0x10]
    0x24d7c04: mov    QWORD PTR [r15],rax
    0x24d7c07: mov    rax,QWORD PTR [rsp+0x18]
    0x24d7c0c: mov    QWORD PTR [r15+0x8],rax
    0x24d7c10: xorps  xmm0,xmm0
    0x24d7c13: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d7c18: jmp    24d7c21
    0x24d7c1a: xorps  xmm0,xmm0
    0x24d7c1d: movups XMMWORD PTR [r15],xmm0
    0x24d7c21: lea    rdi,[rsp+0x10]
    0x24d7c26: call   1eb7a40 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::~shared_ptr()@plt>
    0x24d7c2b: lea    rdi,[rsp+0x8]
    0x24d7c30: call   1f154a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::~Allocator()@plt>
    0x24d7c35: mov    rax,r15
    0x24d7c38: add    rsp,0x20
    0x24d7c3c: pop    rbx
    0x24d7c3d: pop    r14
    0x24d7c3f: pop    r15
    0x24d7c41: ret
    0x24d7c42: mov    rbx,rax
    0x24d7c45: lea    rdi,[rsp+0x10]
    0x24d7c4a: call   1eb7a40 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::~shared_ptr()@plt>
    0x24d7c4f: jmp    24d7c54
    0x24d7c51: mov    rbx,rax
    0x24d7c54: lea    rdi,[rsp+0x8]
    0x24d7c59: call   1f154a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::~Allocator()@plt>
    0x24d7c5e: mov    rdi,rbx
    0x24d7c61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d7bc0";
}
// XP2 pending 0x24d7c70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLastVikingKing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d7c70: xor    eax,eax
    0x24d7c72: cmp    QWORD PTR [rsi],0x0
    0x24d7c76: sete   al
    0x24d7c79: lea    eax,[rax+rax*4]
    0x24d7c7c: ret
    */
    throw "TODO: reconstruct 0x24d7c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>
// XP2 pending 0x261a7f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::EffectFactory() {
    /* XP2 assembly
    0x261a7f0: push   r14
    0x261a7f2: push   rbx
    0x261a7f3: push   rax
    0x261a7f4: mov    rbx,rdi
    0x261a7f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261a7fc: mov    rax,QWORD PTR [rip+0x14f1d7d]        # 3b0c580 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>+0x67588>
    0x261a803: add    rax,0x10
    0x261a807: mov    QWORD PTR [rbx],rax
    0x261a80a: lea    rdi,[rip+0x889b3c]        # 2ea434d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec1d>
    0x261a811: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261a816: mov    DWORD PTR [rbx+0x8],eax
    0x261a819: add    rsp,0x8
    0x261a81d: pop    rbx
    0x261a81e: pop    r14
    0x261a820: ret
    0x261a821: mov    r14,rax
    0x261a824: mov    rdi,rbx
    0x261a827: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261a82c: mov    rdi,r14
    0x261a82f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261a7f0";
}
// XP2 pending 0x261a910
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::~EffectFactory() {
    /* XP2 assembly
    0x261a910: push   rbx
    0x261a911: mov    rbx,rdi
    0x261a914: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261a919: mov    rdi,rbx
    0x261a91c: pop    rbx
    0x261a91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261a910";
}
// XP2 pending 0x261a930
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::GetTypeId() const {
    /* XP2 assembly
    0x261a930: mov    eax,DWORD PTR [rdi+0x8]
    0x261a933: ret
    */
    throw "TODO: reconstruct 0x261a930";
}
// XP2 pending 0x261a940
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::GetTypeName() const {
    /* XP2 assembly
    0x261a940: lea    rax,[rip+0x889a06]        # 2ea434d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec1d>
    0x261a947: ret
    */
    throw "TODO: reconstruct 0x261a940";
}
// XP2 pending 0x261a950
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261a950: ret
    */
    throw "TODO: reconstruct 0x261a950";
}
// XP2 pending 0x261a960
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261a960: mov    al,0x1
    0x261a962: ret
    */
    throw "TODO: reconstruct 0x261a960";
}
// XP2 pending 0x261a970
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261a970: push   r15
    0x261a972: push   r14
    0x261a974: push   rbx
    0x261a975: sub    rsp,0x20
    0x261a979: mov    r14,rdx
    0x261a97c: mov    r15,rdi
    0x261a97f: lea    rbx,[rsp+0x8]
    0x261a984: mov    rdi,rbx
    0x261a987: call   1e4a1d0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLawgiver>::Allocator()@plt>
    0x261a98c: lea    rdi,[rsp+0x10]
    0x261a991: mov    rsi,rbx
    0x261a994: call   1fafb70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLawgiver> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLawgiver>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLawgiver>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLawgiver> const&)@plt>
    0x261a999: mov    rdi,QWORD PTR [rsp+0x10]
    0x261a99e: test   rdi,rdi
    0x261a9a1: je     261a9ca
    0x261a9a3: mov    rsi,r14
    0x261a9a6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261a9ab: test   al,al
    0x261a9ad: je     261a9ca
    0x261a9af: mov    rax,QWORD PTR [rsp+0x10]
    0x261a9b4: mov    QWORD PTR [r15],rax
    0x261a9b7: mov    rax,QWORD PTR [rsp+0x18]
    0x261a9bc: mov    QWORD PTR [r15+0x8],rax
    0x261a9c0: xorps  xmm0,xmm0
    0x261a9c3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261a9c8: jmp    261a9d1
    0x261a9ca: xorps  xmm0,xmm0
    0x261a9cd: movups XMMWORD PTR [r15],xmm0
    0x261a9d1: lea    rdi,[rsp+0x10]
    0x261a9d6: call   1f29850 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLawgiver>::~shared_ptr()@plt>
    0x261a9db: lea    rdi,[rsp+0x8]
    0x261a9e0: call   1e0c700 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLawgiver>::~Allocator()@plt>
    0x261a9e5: mov    rax,r15
    0x261a9e8: add    rsp,0x20
    0x261a9ec: pop    rbx
    0x261a9ed: pop    r14
    0x261a9ef: pop    r15
    0x261a9f1: ret
    0x261a9f2: mov    rbx,rax
    0x261a9f5: lea    rdi,[rsp+0x10]
    0x261a9fa: call   1f29850 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLawgiver>::~shared_ptr()@plt>
    0x261a9ff: jmp    261aa04
    0x261aa01: mov    rbx,rax
    0x261aa04: lea    rdi,[rsp+0x8]
    0x261aa09: call   1e0c700 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLawgiver>::~Allocator()@plt>
    0x261aa0e: mov    rdi,rbx
    0x261aa11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261a970";
}
// XP2 pending 0x261aa20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261aa20: xor    eax,eax
    0x261aa22: cmp    QWORD PTR [rsi],0x0
    0x261aa26: sete   al
    0x261aa29: lea    eax,[rax+rax*4]
    0x261aa2c: ret
    */
    throw "TODO: reconstruct 0x261aa20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>
// XP2 pending 0x24d8010
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::EffectFactory() {
    /* XP2 assembly
    0x24d8010: push   r14
    0x24d8012: push   rbx
    0x24d8013: push   rax
    0x24d8014: mov    rbx,rdi
    0x24d8017: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d801c: mov    rax,QWORD PTR [rip+0x1631155]        # 3b09178 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>+0x86710>
    0x24d8023: add    rax,0x10
    0x24d8027: mov    QWORD PTR [rbx],rax
    0x24d802a: lea    rdi,[rip+0x9c21de]        # 2e9a20f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4adf>
    0x24d8031: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d8036: mov    DWORD PTR [rbx+0x8],eax
    0x24d8039: add    rsp,0x8
    0x24d803d: pop    rbx
    0x24d803e: pop    r14
    0x24d8040: ret
    0x24d8041: mov    r14,rax
    0x24d8044: mov    rdi,rbx
    0x24d8047: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d804c: mov    rdi,r14
    0x24d804f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d8010";
}
// XP2 pending 0x24d8130
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::~EffectFactory() {
    /* XP2 assembly
    0x24d8130: push   rbx
    0x24d8131: mov    rbx,rdi
    0x24d8134: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d8139: mov    rdi,rbx
    0x24d813c: pop    rbx
    0x24d813d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d8130";
}
// XP2 pending 0x24d8150
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::GetTypeId() const {
    /* XP2 assembly
    0x24d8150: mov    eax,DWORD PTR [rdi+0x8]
    0x24d8153: ret
    */
    throw "TODO: reconstruct 0x24d8150";
}
// XP2 pending 0x24d8160
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::GetTypeName() const {
    /* XP2 assembly
    0x24d8160: lea    rax,[rip+0x9c20a8]        # 2e9a20f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4adf>
    0x24d8167: ret
    */
    throw "TODO: reconstruct 0x24d8160";
}
// XP2 pending 0x24d8170
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d8170: ret
    */
    throw "TODO: reconstruct 0x24d8170";
}
// XP2 pending 0x24d8180
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d8180: mov    al,0x1
    0x24d8182: ret
    */
    throw "TODO: reconstruct 0x24d8180";
}
// XP2 pending 0x24d8190
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d8190: push   r15
    0x24d8192: push   r14
    0x24d8194: push   rbx
    0x24d8195: sub    rsp,0x20
    0x24d8199: mov    r14,rdx
    0x24d819c: mov    r15,rdi
    0x24d819f: lea    rbx,[rsp+0x8]
    0x24d81a4: mov    rdi,rbx
    0x24d81a7: call   1f68e60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLordMines>::Allocator()@plt>
    0x24d81ac: lea    rdi,[rsp+0x10]
    0x24d81b1: mov    rsi,rbx
    0x24d81b4: call   1e998a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLordMines> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLordMines>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLordMines>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLordMines> const&)@plt>
    0x24d81b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d81be: test   rdi,rdi
    0x24d81c1: je     24d81ea
    0x24d81c3: mov    rsi,r14
    0x24d81c6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d81cb: test   al,al
    0x24d81cd: je     24d81ea
    0x24d81cf: mov    rax,QWORD PTR [rsp+0x10]
    0x24d81d4: mov    QWORD PTR [r15],rax
    0x24d81d7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d81dc: mov    QWORD PTR [r15+0x8],rax
    0x24d81e0: xorps  xmm0,xmm0
    0x24d81e3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d81e8: jmp    24d81f1
    0x24d81ea: xorps  xmm0,xmm0
    0x24d81ed: movups XMMWORD PTR [r15],xmm0
    0x24d81f1: lea    rdi,[rsp+0x10]
    0x24d81f6: call   1e3a120 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLordMines>::~shared_ptr()@plt>
    0x24d81fb: lea    rdi,[rsp+0x8]
    0x24d8200: call   1e6a2e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLordMines>::~Allocator()@plt>
    0x24d8205: mov    rax,r15
    0x24d8208: add    rsp,0x20
    0x24d820c: pop    rbx
    0x24d820d: pop    r14
    0x24d820f: pop    r15
    0x24d8211: ret
    0x24d8212: mov    rbx,rax
    0x24d8215: lea    rdi,[rsp+0x10]
    0x24d821a: call   1e3a120 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaLordMines>::~shared_ptr()@plt>
    0x24d821f: jmp    24d8224
    0x24d8221: mov    rbx,rax
    0x24d8224: lea    rdi,[rsp+0x8]
    0x24d8229: call   1e6a2e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaLordMines>::~Allocator()@plt>
    0x24d822e: mov    rdi,rbx
    0x24d8231: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d8190";
}
// XP2 pending 0x24d8240
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d8240: xor    eax,eax
    0x24d8242: cmp    QWORD PTR [rsi],0x0
    0x24d8246: sete   al
    0x24d8249: lea    eax,[rax+rax*4]
    0x24d824c: ret
    */
    throw "TODO: reconstruct 0x24d8240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>
// XP2 pending 0x24d85e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::EffectFactory() {
    /* XP2 assembly
    0x24d85e0: push   r14
    0x24d85e2: push   rbx
    0x24d85e3: push   rax
    0x24d85e4: mov    rbx,rdi
    0x24d85e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d85ec: mov    rax,QWORD PTR [rip+0x163c425]        # 3b14a18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>+0x91ef0>
    0x24d85f3: add    rax,0x10
    0x24d85f7: mov    QWORD PTR [rbx],rax
    0x24d85fa: lea    rdi,[rip+0x9c1c7c]        # 2e9a27d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b4d>
    0x24d8601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d8606: mov    DWORD PTR [rbx+0x8],eax
    0x24d8609: add    rsp,0x8
    0x24d860d: pop    rbx
    0x24d860e: pop    r14
    0x24d8610: ret
    0x24d8611: mov    r14,rax
    0x24d8614: mov    rdi,rbx
    0x24d8617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d861c: mov    rdi,r14
    0x24d861f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d85e0";
}
// XP2 pending 0x24d8700
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::~EffectFactory() {
    /* XP2 assembly
    0x24d8700: push   rbx
    0x24d8701: mov    rbx,rdi
    0x24d8704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d8709: mov    rdi,rbx
    0x24d870c: pop    rbx
    0x24d870d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d8700";
}
// XP2 pending 0x24d8720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::GetTypeId() const {
    /* XP2 assembly
    0x24d8720: mov    eax,DWORD PTR [rdi+0x8]
    0x24d8723: ret
    */
    throw "TODO: reconstruct 0x24d8720";
}
// XP2 pending 0x24d8730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::GetTypeName() const {
    /* XP2 assembly
    0x24d8730: lea    rax,[rip+0x9c1b46]        # 2e9a27d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b4d>
    0x24d8737: ret
    */
    throw "TODO: reconstruct 0x24d8730";
}
// XP2 pending 0x24d8740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d8740: ret
    */
    throw "TODO: reconstruct 0x24d8740";
}
// XP2 pending 0x24d8750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d8750: mov    al,0x1
    0x24d8752: ret
    */
    throw "TODO: reconstruct 0x24d8750";
}
// XP2 pending 0x24d8760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d8760: push   r15
    0x24d8762: push   r14
    0x24d8764: push   rbx
    0x24d8765: sub    rsp,0x20
    0x24d8769: mov    r14,rdx
    0x24d876c: mov    r15,rdi
    0x24d876f: lea    rbx,[rsp+0x8]
    0x24d8774: mov    rdi,rbx
    0x24d8777: call   1f8e860 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaMagnificences>::Allocator()@plt>
    0x24d877c: lea    rdi,[rsp+0x10]
    0x24d8781: mov    rsi,rbx
    0x24d8784: call   1e45290 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaMagnificences> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaMagnificences>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaMagnificences>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaMagnificences> const&)@plt>
    0x24d8789: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d878e: test   rdi,rdi
    0x24d8791: je     24d87ba
    0x24d8793: mov    rsi,r14
    0x24d8796: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d879b: test   al,al
    0x24d879d: je     24d87ba
    0x24d879f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d87a4: mov    QWORD PTR [r15],rax
    0x24d87a7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d87ac: mov    QWORD PTR [r15+0x8],rax
    0x24d87b0: xorps  xmm0,xmm0
    0x24d87b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d87b8: jmp    24d87c1
    0x24d87ba: xorps  xmm0,xmm0
    0x24d87bd: movups XMMWORD PTR [r15],xmm0
    0x24d87c1: lea    rdi,[rsp+0x10]
    0x24d87c6: call   1fb4c10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaMagnificences>::~shared_ptr()@plt>
    0x24d87cb: lea    rdi,[rsp+0x8]
    0x24d87d0: call   1e00350 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaMagnificences>::~Allocator()@plt>
    0x24d87d5: mov    rax,r15
    0x24d87d8: add    rsp,0x20
    0x24d87dc: pop    rbx
    0x24d87dd: pop    r14
    0x24d87df: pop    r15
    0x24d87e1: ret
    0x24d87e2: mov    rbx,rax
    0x24d87e5: lea    rdi,[rsp+0x10]
    0x24d87ea: call   1fb4c10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaMagnificences>::~shared_ptr()@plt>
    0x24d87ef: jmp    24d87f4
    0x24d87f1: mov    rbx,rax
    0x24d87f4: lea    rdi,[rsp+0x8]
    0x24d87f9: call   1e00350 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaMagnificences>::~Allocator()@plt>
    0x24d87fe: mov    rdi,rbx
    0x24d8801: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d8760";
}
// XP2 pending 0x24d8810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaMagnificences>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d8810: xor    eax,eax
    0x24d8812: cmp    QWORD PTR [rsi],0x0
    0x24d8816: sete   al
    0x24d8819: lea    eax,[rax+rax*4]
    0x24d881c: ret
    */
    throw "TODO: reconstruct 0x24d8810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>
// XP2 pending 0x24d8ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::EffectFactory() {
    /* XP2 assembly
    0x24d8ba0: push   r14
    0x24d8ba2: push   rbx
    0x24d8ba3: push   rax
    0x24d8ba4: mov    rbx,rdi
    0x24d8ba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d8bac: mov    rax,QWORD PTR [rip+0x1635d6d]        # 3b0e920 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>+0x8bd38>
    0x24d8bb3: add    rax,0x10
    0x24d8bb7: mov    QWORD PTR [rbx],rax
    0x24d8bba: lea    rdi,[rip+0x9c1760]        # 2e9a321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4bf1>
    0x24d8bc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d8bc6: mov    DWORD PTR [rbx+0x8],eax
    0x24d8bc9: add    rsp,0x8
    0x24d8bcd: pop    rbx
    0x24d8bce: pop    r14
    0x24d8bd0: ret
    0x24d8bd1: mov    r14,rax
    0x24d8bd4: mov    rdi,rbx
    0x24d8bd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d8bdc: mov    rdi,r14
    0x24d8bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d8ba0";
}
// XP2 pending 0x24d8cc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::~EffectFactory() {
    /* XP2 assembly
    0x24d8cc0: push   rbx
    0x24d8cc1: mov    rbx,rdi
    0x24d8cc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d8cc9: mov    rdi,rbx
    0x24d8ccc: pop    rbx
    0x24d8ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d8cc0";
}
// XP2 pending 0x24d8ce0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::GetTypeId() const {
    /* XP2 assembly
    0x24d8ce0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d8ce3: ret
    */
    throw "TODO: reconstruct 0x24d8ce0";
}
// XP2 pending 0x24d8cf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::GetTypeName() const {
    /* XP2 assembly
    0x24d8cf0: lea    rax,[rip+0x9c162a]        # 2e9a321 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4bf1>
    0x24d8cf7: ret
    */
    throw "TODO: reconstruct 0x24d8cf0";
}
// XP2 pending 0x24d8d00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d8d00: mov    rdi,rsi
    0x24d8d03: jmp    1f87790 <GameEffects::Effects::DiplomacyAgendaOpportunist::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24d8d00";
}
// XP2 pending 0x24d8d10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d8d10: mov    al,0x1
    0x24d8d12: ret
    */
    throw "TODO: reconstruct 0x24d8d10";
}
// XP2 pending 0x24d8d20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d8d20: push   r15
    0x24d8d22: push   r14
    0x24d8d24: push   rbx
    0x24d8d25: sub    rsp,0x20
    0x24d8d29: mov    r14,rdx
    0x24d8d2c: mov    r15,rdi
    0x24d8d2f: lea    rbx,[rsp+0x8]
    0x24d8d34: mov    rdi,rbx
    0x24d8d37: call   1f8fef0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOpportunist>::Allocator()@plt>
    0x24d8d3c: lea    rdi,[rsp+0x10]
    0x24d8d41: mov    rsi,rbx
    0x24d8d44: call   1e02cd0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOpportunist> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOpportunist>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOpportunist>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOpportunist> const&)@plt>
    0x24d8d49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d8d4e: test   rdi,rdi
    0x24d8d51: je     24d8d7a
    0x24d8d53: mov    rsi,r14
    0x24d8d56: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d8d5b: test   al,al
    0x24d8d5d: je     24d8d7a
    0x24d8d5f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d8d64: mov    QWORD PTR [r15],rax
    0x24d8d67: mov    rax,QWORD PTR [rsp+0x18]
    0x24d8d6c: mov    QWORD PTR [r15+0x8],rax
    0x24d8d70: xorps  xmm0,xmm0
    0x24d8d73: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d8d78: jmp    24d8d81
    0x24d8d7a: xorps  xmm0,xmm0
    0x24d8d7d: movups XMMWORD PTR [r15],xmm0
    0x24d8d81: lea    rdi,[rsp+0x10]
    0x24d8d86: call   1f4fb80 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOpportunist>::~shared_ptr()@plt>
    0x24d8d8b: lea    rdi,[rsp+0x8]
    0x24d8d90: call   1f7c920 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOpportunist>::~Allocator()@plt>
    0x24d8d95: mov    rax,r15
    0x24d8d98: add    rsp,0x20
    0x24d8d9c: pop    rbx
    0x24d8d9d: pop    r14
    0x24d8d9f: pop    r15
    0x24d8da1: ret
    0x24d8da2: mov    rbx,rax
    0x24d8da5: lea    rdi,[rsp+0x10]
    0x24d8daa: call   1f4fb80 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOpportunist>::~shared_ptr()@plt>
    0x24d8daf: jmp    24d8db4
    0x24d8db1: mov    rbx,rax
    0x24d8db4: lea    rdi,[rsp+0x8]
    0x24d8db9: call   1f7c920 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOpportunist>::~Allocator()@plt>
    0x24d8dbe: mov    rdi,rbx
    0x24d8dc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d8d20";
}
// XP2 pending 0x24d8dd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOpportunist>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d8dd0: xor    eax,eax
    0x24d8dd2: cmp    QWORD PTR [rsi],0x0
    0x24d8dd6: sete   al
    0x24d8dd9: lea    eax,[rax+rax*4]
    0x24d8ddc: ret
    */
    throw "TODO: reconstruct 0x24d8dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>
// XP2 pending 0x24d9170
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::EffectFactory() {
    /* XP2 assembly
    0x24d9170: push   r14
    0x24d9172: push   rbx
    0x24d9173: push   rax
    0x24d9174: mov    rbx,rdi
    0x24d9177: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d917c: mov    rax,QWORD PTR [rip+0x163f7d5]        # 3b18958 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>+0x95cb0>
    0x24d9183: add    rax,0x10
    0x24d9187: mov    QWORD PTR [rbx],rax
    0x24d918a: lea    rdi,[rip+0x9c126e]        # 2e9a3ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ccf>
    0x24d9191: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d9196: mov    DWORD PTR [rbx+0x8],eax
    0x24d9199: add    rsp,0x8
    0x24d919d: pop    rbx
    0x24d919e: pop    r14
    0x24d91a0: ret
    0x24d91a1: mov    r14,rax
    0x24d91a4: mov    rdi,rbx
    0x24d91a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d91ac: mov    rdi,r14
    0x24d91af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d9170";
}
// XP2 pending 0x24d9290
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::~EffectFactory() {
    /* XP2 assembly
    0x24d9290: push   rbx
    0x24d9291: mov    rbx,rdi
    0x24d9294: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d9299: mov    rdi,rbx
    0x24d929c: pop    rbx
    0x24d929d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d9290";
}
// XP2 pending 0x24d92b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::GetTypeId() const {
    /* XP2 assembly
    0x24d92b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24d92b3: ret
    */
    throw "TODO: reconstruct 0x24d92b0";
}
// XP2 pending 0x24d92c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::GetTypeName() const {
    /* XP2 assembly
    0x24d92c0: lea    rax,[rip+0x9c1138]        # 2e9a3ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ccf>
    0x24d92c7: ret
    */
    throw "TODO: reconstruct 0x24d92c0";
}
// XP2 pending 0x24d92d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d92d0: ret
    */
    throw "TODO: reconstruct 0x24d92d0";
}
// XP2 pending 0x24d92e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d92e0: mov    al,0x1
    0x24d92e2: ret
    */
    throw "TODO: reconstruct 0x24d92e0";
}
// XP2 pending 0x24d92f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d92f0: push   r15
    0x24d92f2: push   r14
    0x24d92f4: push   rbx
    0x24d92f5: sub    rsp,0x20
    0x24d92f9: mov    r14,rdx
    0x24d92fc: mov    r15,rdi
    0x24d92ff: lea    rbx,[rsp+0x8]
    0x24d9304: mov    rdi,rbx
    0x24d9307: call   1e71ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::Allocator()@plt>
    0x24d930c: lea    rdi,[rsp+0x10]
    0x24d9311: mov    rsi,rbx
    0x24d9314: call   1e78970 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps> const&)@plt>
    0x24d9319: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d931e: test   rdi,rdi
    0x24d9321: je     24d934a
    0x24d9323: mov    rsi,r14
    0x24d9326: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d932b: test   al,al
    0x24d932d: je     24d934a
    0x24d932f: mov    rax,QWORD PTR [rsp+0x10]
    0x24d9334: mov    QWORD PTR [r15],rax
    0x24d9337: mov    rax,QWORD PTR [rsp+0x18]
    0x24d933c: mov    QWORD PTR [r15+0x8],rax
    0x24d9340: xorps  xmm0,xmm0
    0x24d9343: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d9348: jmp    24d9351
    0x24d934a: xorps  xmm0,xmm0
    0x24d934d: movups XMMWORD PTR [r15],xmm0
    0x24d9351: lea    rdi,[rsp+0x10]
    0x24d9356: call   1f0def0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::~shared_ptr()@plt>
    0x24d935b: lea    rdi,[rsp+0x8]
    0x24d9360: call   1f2c700 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::~Allocator()@plt>
    0x24d9365: mov    rax,r15
    0x24d9368: add    rsp,0x20
    0x24d936c: pop    rbx
    0x24d936d: pop    r14
    0x24d936f: pop    r15
    0x24d9371: ret
    0x24d9372: mov    rbx,rax
    0x24d9375: lea    rdi,[rsp+0x10]
    0x24d937a: call   1f0def0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::~shared_ptr()@plt>
    0x24d937f: jmp    24d9384
    0x24d9381: mov    rbx,rax
    0x24d9384: lea    rdi,[rsp+0x8]
    0x24d9389: call   1f2c700 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::~Allocator()@plt>
    0x24d938e: mov    rdi,rbx
    0x24d9391: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d92f0";
}
// XP2 pending 0x24d93a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaOptimusPrinceps>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d93a0: xor    eax,eax
    0x24d93a2: cmp    QWORD PTR [rsi],0x0
    0x24d93a6: sete   al
    0x24d93a9: lea    eax,[rax+rax*4]
    0x24d93ac: ret
    */
    throw "TODO: reconstruct 0x24d93a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>
// XP2 pending 0x24d9740
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::EffectFactory() {
    /* XP2 assembly
    0x24d9740: push   r14
    0x24d9742: push   rbx
    0x24d9743: push   rax
    0x24d9744: mov    rbx,rdi
    0x24d9747: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d974c: mov    rax,QWORD PTR [rip+0x16346ad]        # 3b0de00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>+0x8b098>
    0x24d9753: add    rax,0x10
    0x24d9757: mov    QWORD PTR [rbx],rax
    0x24d975a: lea    rdi,[rip+0x9c0d52]        # 2e9a4b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d83>
    0x24d9761: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d9766: mov    DWORD PTR [rbx+0x8],eax
    0x24d9769: add    rsp,0x8
    0x24d976d: pop    rbx
    0x24d976e: pop    r14
    0x24d9770: ret
    0x24d9771: mov    r14,rax
    0x24d9774: mov    rdi,rbx
    0x24d9777: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d977c: mov    rdi,r14
    0x24d977f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d9740";
}
// XP2 pending 0x24d9860
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::~EffectFactory() {
    /* XP2 assembly
    0x24d9860: push   rbx
    0x24d9861: mov    rbx,rdi
    0x24d9864: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d9869: mov    rdi,rbx
    0x24d986c: pop    rbx
    0x24d986d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d9860";
}
// XP2 pending 0x24d9880
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::GetTypeId() const {
    /* XP2 assembly
    0x24d9880: mov    eax,DWORD PTR [rdi+0x8]
    0x24d9883: ret
    */
    throw "TODO: reconstruct 0x24d9880";
}
// XP2 pending 0x24d9890
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::GetTypeName() const {
    /* XP2 assembly
    0x24d9890: lea    rax,[rip+0x9c0c1c]        # 2e9a4b3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4d83>
    0x24d9897: ret
    */
    throw "TODO: reconstruct 0x24d9890";
}
// XP2 pending 0x24d98a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d98a0: ret
    */
    throw "TODO: reconstruct 0x24d98a0";
}
// XP2 pending 0x24d98b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d98b0: mov    al,0x1
    0x24d98b2: ret
    */
    throw "TODO: reconstruct 0x24d98b0";
}
// XP2 pending 0x24d98c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d98c0: push   r15
    0x24d98c2: push   r14
    0x24d98c4: push   rbx
    0x24d98c5: sub    rsp,0x20
    0x24d98c9: mov    r14,rdx
    0x24d98cc: mov    r15,rdi
    0x24d98cf: lea    rbx,[rsp+0x8]
    0x24d98d4: mov    rdi,rbx
    0x24d98d7: call   1e131f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaParanoid>::Allocator()@plt>
    0x24d98dc: lea    rdi,[rsp+0x10]
    0x24d98e1: mov    rsi,rbx
    0x24d98e4: call   1e21240 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaParanoid> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaParanoid>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaParanoid>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaParanoid> const&)@plt>
    0x24d98e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d98ee: test   rdi,rdi
    0x24d98f1: je     24d991a
    0x24d98f3: mov    rsi,r14
    0x24d98f6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d98fb: test   al,al
    0x24d98fd: je     24d991a
    0x24d98ff: mov    rax,QWORD PTR [rsp+0x10]
    0x24d9904: mov    QWORD PTR [r15],rax
    0x24d9907: mov    rax,QWORD PTR [rsp+0x18]
    0x24d990c: mov    QWORD PTR [r15+0x8],rax
    0x24d9910: xorps  xmm0,xmm0
    0x24d9913: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d9918: jmp    24d9921
    0x24d991a: xorps  xmm0,xmm0
    0x24d991d: movups XMMWORD PTR [r15],xmm0
    0x24d9921: lea    rdi,[rsp+0x10]
    0x24d9926: call   1f445c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaParanoid>::~shared_ptr()@plt>
    0x24d992b: lea    rdi,[rsp+0x8]
    0x24d9930: call   1f1f220 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaParanoid>::~Allocator()@plt>
    0x24d9935: mov    rax,r15
    0x24d9938: add    rsp,0x20
    0x24d993c: pop    rbx
    0x24d993d: pop    r14
    0x24d993f: pop    r15
    0x24d9941: ret
    0x24d9942: mov    rbx,rax
    0x24d9945: lea    rdi,[rsp+0x10]
    0x24d994a: call   1f445c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaParanoid>::~shared_ptr()@plt>
    0x24d994f: jmp    24d9954
    0x24d9951: mov    rbx,rax
    0x24d9954: lea    rdi,[rsp+0x8]
    0x24d9959: call   1f1f220 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaParanoid>::~Allocator()@plt>
    0x24d995e: mov    rdi,rbx
    0x24d9961: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d98c0";
}
// XP2 pending 0x24d9970
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d9970: xor    eax,eax
    0x24d9972: cmp    QWORD PTR [rsi],0x0
    0x24d9976: sete   al
    0x24d9979: lea    eax,[rax+rax*4]
    0x24d997c: ret
    */
    throw "TODO: reconstruct 0x24d9970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>
// XP2 pending 0x261adc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::EffectFactory() {
    /* XP2 assembly
    0x261adc0: push   r14
    0x261adc2: push   rbx
    0x261adc3: push   rax
    0x261adc4: mov    rbx,rdi
    0x261adc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261adcc: mov    rax,QWORD PTR [rip+0x14fd15d]        # 3b17f30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>+0x72e78>
    0x261add3: add    rax,0x10
    0x261add7: mov    QWORD PTR [rbx],rax
    0x261adda: lea    rdi,[rip+0x8895a5]        # 2ea4386 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec56>
    0x261ade1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261ade6: mov    DWORD PTR [rbx+0x8],eax
    0x261ade9: add    rsp,0x8
    0x261aded: pop    rbx
    0x261adee: pop    r14
    0x261adf0: ret
    0x261adf1: mov    r14,rax
    0x261adf4: mov    rdi,rbx
    0x261adf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261adfc: mov    rdi,r14
    0x261adff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261adc0";
}
// XP2 pending 0x261aee0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::~EffectFactory() {
    /* XP2 assembly
    0x261aee0: push   rbx
    0x261aee1: mov    rbx,rdi
    0x261aee4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261aee9: mov    rdi,rbx
    0x261aeec: pop    rbx
    0x261aeed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261aee0";
}
// XP2 pending 0x261af00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::GetTypeId() const {
    /* XP2 assembly
    0x261af00: mov    eax,DWORD PTR [rdi+0x8]
    0x261af03: ret
    */
    throw "TODO: reconstruct 0x261af00";
}
// XP2 pending 0x261af10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::GetTypeName() const {
    /* XP2 assembly
    0x261af10: lea    rax,[rip+0x88946f]        # 2ea4386 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec56>
    0x261af17: ret
    */
    throw "TODO: reconstruct 0x261af10";
}
// XP2 pending 0x261af20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261af20: ret
    */
    throw "TODO: reconstruct 0x261af20";
}
// XP2 pending 0x261af30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261af30: mov    al,0x1
    0x261af32: ret
    */
    throw "TODO: reconstruct 0x261af30";
}
// XP2 pending 0x261af40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261af40: push   r15
    0x261af42: push   r14
    0x261af44: push   rbx
    0x261af45: sub    rsp,0x20
    0x261af49: mov    r14,rdx
    0x261af4c: mov    r15,rdi
    0x261af4f: lea    rbx,[rsp+0x8]
    0x261af54: mov    rdi,rbx
    0x261af57: call   1e8c520 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPatronArts>::Allocator()@plt>
    0x261af5c: lea    rdi,[rsp+0x10]
    0x261af61: mov    rsi,rbx
    0x261af64: call   1dfe490 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPatronArts> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPatronArts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPatronArts>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPatronArts> const&)@plt>
    0x261af69: mov    rdi,QWORD PTR [rsp+0x10]
    0x261af6e: test   rdi,rdi
    0x261af71: je     261af9a
    0x261af73: mov    rsi,r14
    0x261af76: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261af7b: test   al,al
    0x261af7d: je     261af9a
    0x261af7f: mov    rax,QWORD PTR [rsp+0x10]
    0x261af84: mov    QWORD PTR [r15],rax
    0x261af87: mov    rax,QWORD PTR [rsp+0x18]
    0x261af8c: mov    QWORD PTR [r15+0x8],rax
    0x261af90: xorps  xmm0,xmm0
    0x261af93: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261af98: jmp    261afa1
    0x261af9a: xorps  xmm0,xmm0
    0x261af9d: movups XMMWORD PTR [r15],xmm0
    0x261afa1: lea    rdi,[rsp+0x10]
    0x261afa6: call   1f78e70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPatronArts>::~shared_ptr()@plt>
    0x261afab: lea    rdi,[rsp+0x8]
    0x261afb0: call   1f63740 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPatronArts>::~Allocator()@plt>
    0x261afb5: mov    rax,r15
    0x261afb8: add    rsp,0x20
    0x261afbc: pop    rbx
    0x261afbd: pop    r14
    0x261afbf: pop    r15
    0x261afc1: ret
    0x261afc2: mov    rbx,rax
    0x261afc5: lea    rdi,[rsp+0x10]
    0x261afca: call   1f78e70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPatronArts>::~shared_ptr()@plt>
    0x261afcf: jmp    261afd4
    0x261afd1: mov    rbx,rax
    0x261afd4: lea    rdi,[rsp+0x8]
    0x261afd9: call   1f63740 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPatronArts>::~Allocator()@plt>
    0x261afde: mov    rdi,rbx
    0x261afe1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261af40";
}
// XP2 pending 0x261aff0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPatronArts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261aff0: xor    eax,eax
    0x261aff2: cmp    QWORD PTR [rsi],0x0
    0x261aff6: sete   al
    0x261aff9: lea    eax,[rax+rax*4]
    0x261affc: ret
    */
    throw "TODO: reconstruct 0x261aff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>
// XP2 pending 0x24d9d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::EffectFactory() {
    /* XP2 assembly
    0x24d9d10: push   r14
    0x24d9d12: push   rbx
    0x24d9d13: push   rax
    0x24d9d14: mov    rbx,rdi
    0x24d9d17: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24d9d1c: mov    rax,QWORD PTR [rip+0x1638a15]        # 3b12738 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>+0x8f910>
    0x24d9d23: add    rax,0x10
    0x24d9d27: mov    QWORD PTR [rbx],rax
    0x24d9d2a: lea    rdi,[rip+0x9c07f0]        # 2e9a521 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4df1>
    0x24d9d31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24d9d36: mov    DWORD PTR [rbx+0x8],eax
    0x24d9d39: add    rsp,0x8
    0x24d9d3d: pop    rbx
    0x24d9d3e: pop    r14
    0x24d9d40: ret
    0x24d9d41: mov    r14,rax
    0x24d9d44: mov    rdi,rbx
    0x24d9d47: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d9d4c: mov    rdi,r14
    0x24d9d4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d9d10";
}
// XP2 pending 0x24d9e30
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::~EffectFactory() {
    /* XP2 assembly
    0x24d9e30: push   rbx
    0x24d9e31: mov    rbx,rdi
    0x24d9e34: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24d9e39: mov    rdi,rbx
    0x24d9e3c: pop    rbx
    0x24d9e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24d9e30";
}
// XP2 pending 0x24d9e50
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::GetTypeId() const {
    /* XP2 assembly
    0x24d9e50: mov    eax,DWORD PTR [rdi+0x8]
    0x24d9e53: ret
    */
    throw "TODO: reconstruct 0x24d9e50";
}
// XP2 pending 0x24d9e60
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::GetTypeName() const {
    /* XP2 assembly
    0x24d9e60: lea    rax,[rip+0x9c06ba]        # 2e9a521 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4df1>
    0x24d9e67: ret
    */
    throw "TODO: reconstruct 0x24d9e60";
}
// XP2 pending 0x24d9e70
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24d9e70: ret
    */
    throw "TODO: reconstruct 0x24d9e70";
}
// XP2 pending 0x24d9e80
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24d9e80: mov    al,0x1
    0x24d9e82: ret
    */
    throw "TODO: reconstruct 0x24d9e80";
}
// XP2 pending 0x24d9e90
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24d9e90: push   r15
    0x24d9e92: push   r14
    0x24d9e94: push   rbx
    0x24d9e95: sub    rsp,0x20
    0x24d9e99: mov    r14,rdx
    0x24d9e9c: mov    r15,rdi
    0x24d9e9f: lea    rbx,[rsp+0x8]
    0x24d9ea4: mov    rdi,rbx
    0x24d9ea7: call   1eb73e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::Allocator()@plt>
    0x24d9eac: lea    rdi,[rsp+0x10]
    0x24d9eb1: mov    rsi,rbx
    0x24d9eb4: call   1e314a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard> const&)@plt>
    0x24d9eb9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24d9ebe: test   rdi,rdi
    0x24d9ec1: je     24d9eea
    0x24d9ec3: mov    rsi,r14
    0x24d9ec6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24d9ecb: test   al,al
    0x24d9ecd: je     24d9eea
    0x24d9ecf: mov    rax,QWORD PTR [rsp+0x10]
    0x24d9ed4: mov    QWORD PTR [r15],rax
    0x24d9ed7: mov    rax,QWORD PTR [rsp+0x18]
    0x24d9edc: mov    QWORD PTR [r15+0x8],rax
    0x24d9ee0: xorps  xmm0,xmm0
    0x24d9ee3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24d9ee8: jmp    24d9ef1
    0x24d9eea: xorps  xmm0,xmm0
    0x24d9eed: movups XMMWORD PTR [r15],xmm0
    0x24d9ef1: lea    rdi,[rsp+0x10]
    0x24d9ef6: call   1e1c7e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::~shared_ptr()@plt>
    0x24d9efb: lea    rdi,[rsp+0x8]
    0x24d9f00: call   1e7bdf0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::~Allocator()@plt>
    0x24d9f05: mov    rax,r15
    0x24d9f08: add    rsp,0x20
    0x24d9f0c: pop    rbx
    0x24d9f0d: pop    r14
    0x24d9f0f: pop    r15
    0x24d9f11: ret
    0x24d9f12: mov    rbx,rax
    0x24d9f15: lea    rdi,[rsp+0x10]
    0x24d9f1a: call   1e1c7e0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::~shared_ptr()@plt>
    0x24d9f1f: jmp    24d9f24
    0x24d9f21: mov    rbx,rax
    0x24d9f24: lea    rdi,[rsp+0x8]
    0x24d9f29: call   1e7bdf0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::~Allocator()@plt>
    0x24d9f2e: mov    rdi,rbx
    0x24d9f31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24d9e90";
}
// XP2 pending 0x24d9f40
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24d9f40: xor    eax,eax
    0x24d9f42: cmp    QWORD PTR [rsi],0x0
    0x24d9f46: sete   al
    0x24d9f49: lea    eax,[rax+rax*4]
    0x24d9f4c: ret
    */
    throw "TODO: reconstruct 0x24d9f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>
// XP2 pending 0x24da2d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::EffectFactory() {
    /* XP2 assembly
    0x24da2d0: push   r14
    0x24da2d2: push   rbx
    0x24da2d3: push   rax
    0x24da2d4: mov    rbx,rdi
    0x24da2d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24da2dc: mov    rax,QWORD PTR [rip+0x16449cd]        # 3b1ecb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>+0x9bdc8>
    0x24da2e3: add    rax,0x10
    0x24da2e7: mov    QWORD PTR [rbx],rax
    0x24da2ea: lea    rdi,[rip+0x9c0274]        # 2e9a565 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e35>
    0x24da2f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24da2f6: mov    DWORD PTR [rbx+0x8],eax
    0x24da2f9: add    rsp,0x8
    0x24da2fd: pop    rbx
    0x24da2fe: pop    r14
    0x24da300: ret
    0x24da301: mov    r14,rax
    0x24da304: mov    rdi,rbx
    0x24da307: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24da30c: mov    rdi,r14
    0x24da30f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24da2d0";
}
// XP2 pending 0x24da3f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::~EffectFactory() {
    /* XP2 assembly
    0x24da3f0: push   rbx
    0x24da3f1: mov    rbx,rdi
    0x24da3f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24da3f9: mov    rdi,rbx
    0x24da3fc: pop    rbx
    0x24da3fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24da3f0";
}
// XP2 pending 0x24da410
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::GetTypeId() const {
    /* XP2 assembly
    0x24da410: mov    eax,DWORD PTR [rdi+0x8]
    0x24da413: ret
    */
    throw "TODO: reconstruct 0x24da410";
}
// XP2 pending 0x24da420
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::GetTypeName() const {
    /* XP2 assembly
    0x24da420: lea    rax,[rip+0x9c013e]        # 2e9a565 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e35>
    0x24da427: ret
    */
    throw "TODO: reconstruct 0x24da420";
}
// XP2 pending 0x24da430
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24da430: ret
    */
    throw "TODO: reconstruct 0x24da430";
}
// XP2 pending 0x24da440
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24da440: mov    al,0x1
    0x24da442: ret
    */
    throw "TODO: reconstruct 0x24da440";
}
// XP2 pending 0x24da450
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24da450: push   r15
    0x24da452: push   r14
    0x24da454: push   rbx
    0x24da455: sub    rsp,0x20
    0x24da459: mov    r14,rdx
    0x24da45c: mov    r15,rdi
    0x24da45f: lea    rbx,[rsp+0x8]
    0x24da464: mov    rdi,rbx
    0x24da467: call   1f960b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaQueenNile>::Allocator()@plt>
    0x24da46c: lea    rdi,[rsp+0x10]
    0x24da471: mov    rsi,rbx
    0x24da474: call   1eaa2b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaQueenNile> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaQueenNile>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaQueenNile>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaQueenNile> const&)@plt>
    0x24da479: mov    rdi,QWORD PTR [rsp+0x10]
    0x24da47e: test   rdi,rdi
    0x24da481: je     24da4aa
    0x24da483: mov    rsi,r14
    0x24da486: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24da48b: test   al,al
    0x24da48d: je     24da4aa
    0x24da48f: mov    rax,QWORD PTR [rsp+0x10]
    0x24da494: mov    QWORD PTR [r15],rax
    0x24da497: mov    rax,QWORD PTR [rsp+0x18]
    0x24da49c: mov    QWORD PTR [r15+0x8],rax
    0x24da4a0: xorps  xmm0,xmm0
    0x24da4a3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24da4a8: jmp    24da4b1
    0x24da4aa: xorps  xmm0,xmm0
    0x24da4ad: movups XMMWORD PTR [r15],xmm0
    0x24da4b1: lea    rdi,[rsp+0x10]
    0x24da4b6: call   1ec9b40 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaQueenNile>::~shared_ptr()@plt>
    0x24da4bb: lea    rdi,[rsp+0x8]
    0x24da4c0: call   1e955b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaQueenNile>::~Allocator()@plt>
    0x24da4c5: mov    rax,r15
    0x24da4c8: add    rsp,0x20
    0x24da4cc: pop    rbx
    0x24da4cd: pop    r14
    0x24da4cf: pop    r15
    0x24da4d1: ret
    0x24da4d2: mov    rbx,rax
    0x24da4d5: lea    rdi,[rsp+0x10]
    0x24da4da: call   1ec9b40 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaQueenNile>::~shared_ptr()@plt>
    0x24da4df: jmp    24da4e4
    0x24da4e1: mov    rbx,rax
    0x24da4e4: lea    rdi,[rsp+0x8]
    0x24da4e9: call   1e955b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaQueenNile>::~Allocator()@plt>
    0x24da4ee: mov    rdi,rbx
    0x24da4f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24da450";
}
// XP2 pending 0x24da500
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaQueenNile>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24da500: xor    eax,eax
    0x24da502: cmp    QWORD PTR [rsi],0x0
    0x24da506: sete   al
    0x24da509: lea    eax,[rax+rax*4]
    0x24da50c: ret
    */
    throw "TODO: reconstruct 0x24da500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>
// XP2 pending 0x261b390
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::EffectFactory() {
    /* XP2 assembly
    0x261b390: push   r14
    0x261b392: push   rbx
    0x261b393: push   rax
    0x261b394: mov    rbx,rdi
    0x261b397: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261b39c: mov    rax,QWORD PTR [rip+0x150564d]        # 3b209f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>+0x7b878>
    0x261b3a3: add    rax,0x10
    0x261b3a7: mov    QWORD PTR [rbx],rax
    0x261b3aa: lea    rdi,[rip+0x888ffc]        # 2ea43ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec7d>
    0x261b3b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261b3b6: mov    DWORD PTR [rbx+0x8],eax
    0x261b3b9: add    rsp,0x8
    0x261b3bd: pop    rbx
    0x261b3be: pop    r14
    0x261b3c0: ret
    0x261b3c1: mov    r14,rax
    0x261b3c4: mov    rdi,rbx
    0x261b3c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261b3cc: mov    rdi,r14
    0x261b3cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261b390";
}
// XP2 pending 0x261b4b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::~EffectFactory() {
    /* XP2 assembly
    0x261b4b0: push   rbx
    0x261b4b1: mov    rbx,rdi
    0x261b4b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261b4b9: mov    rdi,rbx
    0x261b4bc: pop    rbx
    0x261b4bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261b4b0";
}
// XP2 pending 0x261b4d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::GetTypeId() const {
    /* XP2 assembly
    0x261b4d0: mov    eax,DWORD PTR [rdi+0x8]
    0x261b4d3: ret
    */
    throw "TODO: reconstruct 0x261b4d0";
}
// XP2 pending 0x261b4e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::GetTypeName() const {
    /* XP2 assembly
    0x261b4e0: lea    rax,[rip+0x888ec6]        # 2ea43ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xec7d>
    0x261b4e7: ret
    */
    throw "TODO: reconstruct 0x261b4e0";
}
// XP2 pending 0x261b4f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261b4f0: ret
    */
    throw "TODO: reconstruct 0x261b4f0";
}
// XP2 pending 0x261b500
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261b500: mov    al,0x1
    0x261b502: ret
    */
    throw "TODO: reconstruct 0x261b500";
}
// XP2 pending 0x261b510
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261b510: push   r15
    0x261b512: push   r14
    0x261b514: push   rbx
    0x261b515: sub    rsp,0x20
    0x261b519: mov    r14,rdx
    0x261b51c: mov    r15,rdi
    0x261b51f: lea    rbx,[rsp+0x8]
    0x261b524: mov    rdi,rbx
    0x261b527: call   1f01b20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaRavenBanner>::Allocator()@plt>
    0x261b52c: lea    rdi,[rsp+0x10]
    0x261b531: mov    rsi,rbx
    0x261b534: call   1f14470 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaRavenBanner> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaRavenBanner>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaRavenBanner>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaRavenBanner> const&)@plt>
    0x261b539: mov    rdi,QWORD PTR [rsp+0x10]
    0x261b53e: test   rdi,rdi
    0x261b541: je     261b56a
    0x261b543: mov    rsi,r14
    0x261b546: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261b54b: test   al,al
    0x261b54d: je     261b56a
    0x261b54f: mov    rax,QWORD PTR [rsp+0x10]
    0x261b554: mov    QWORD PTR [r15],rax
    0x261b557: mov    rax,QWORD PTR [rsp+0x18]
    0x261b55c: mov    QWORD PTR [r15+0x8],rax
    0x261b560: xorps  xmm0,xmm0
    0x261b563: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261b568: jmp    261b571
    0x261b56a: xorps  xmm0,xmm0
    0x261b56d: movups XMMWORD PTR [r15],xmm0
    0x261b571: lea    rdi,[rsp+0x10]
    0x261b576: call   1e64830 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaRavenBanner>::~shared_ptr()@plt>
    0x261b57b: lea    rdi,[rsp+0x8]
    0x261b580: call   1e92040 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaRavenBanner>::~Allocator()@plt>
    0x261b585: mov    rax,r15
    0x261b588: add    rsp,0x20
    0x261b58c: pop    rbx
    0x261b58d: pop    r14
    0x261b58f: pop    r15
    0x261b591: ret
    0x261b592: mov    rbx,rax
    0x261b595: lea    rdi,[rsp+0x10]
    0x261b59a: call   1e64830 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaRavenBanner>::~shared_ptr()@plt>
    0x261b59f: jmp    261b5a4
    0x261b5a1: mov    rbx,rax
    0x261b5a4: lea    rdi,[rsp+0x8]
    0x261b5a9: call   1e92040 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaRavenBanner>::~Allocator()@plt>
    0x261b5ae: mov    rdi,rbx
    0x261b5b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261b510";
}
// XP2 pending 0x261b5c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaRavenBanner>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261b5c0: xor    eax,eax
    0x261b5c2: cmp    QWORD PTR [rsi],0x0
    0x261b5c6: sete   al
    0x261b5c9: lea    eax,[rax+rax*4]
    0x261b5cc: ret
    */
    throw "TODO: reconstruct 0x261b5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>
// XP2 pending 0x259c190
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::EffectFactory() {
    /* XP2 assembly
    0x259c190: push   r14
    0x259c192: push   rbx
    0x259c193: push   rax
    0x259c194: mov    rbx,rdi
    0x259c197: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259c19c: mov    rax,QWORD PTR [rip+0x156e805]        # 3b0a9a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>+0x73940>
    0x259c1a3: add    rax,0x10
    0x259c1a7: mov    QWORD PTR [rbx],rax
    0x259c1aa: lea    rdi,[rip+0x9030a6]        # 2e9f257 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b27>
    0x259c1b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259c1b6: mov    DWORD PTR [rbx+0x8],eax
    0x259c1b9: add    rsp,0x8
    0x259c1bd: pop    rbx
    0x259c1be: pop    r14
    0x259c1c0: ret
    0x259c1c1: mov    r14,rax
    0x259c1c4: mov    rdi,rbx
    0x259c1c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259c1cc: mov    rdi,r14
    0x259c1cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259c190";
}
// XP2 pending 0x259c2b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::~EffectFactory() {
    /* XP2 assembly
    0x259c2b0: push   rbx
    0x259c2b1: mov    rbx,rdi
    0x259c2b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259c2b9: mov    rdi,rbx
    0x259c2bc: pop    rbx
    0x259c2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259c2b0";
}
// XP2 pending 0x259c2d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::GetTypeId() const {
    /* XP2 assembly
    0x259c2d0: mov    eax,DWORD PTR [rdi+0x8]
    0x259c2d3: ret
    */
    throw "TODO: reconstruct 0x259c2d0";
}
// XP2 pending 0x259c2e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::GetTypeName() const {
    /* XP2 assembly
    0x259c2e0: lea    rax,[rip+0x902f70]        # 2e9f257 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9b27>
    0x259c2e7: ret
    */
    throw "TODO: reconstruct 0x259c2e0";
}
// XP2 pending 0x259c2f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259c2f0: ret
    */
    throw "TODO: reconstruct 0x259c2f0";
}
// XP2 pending 0x259c300
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259c300: mov    al,0x1
    0x259c302: ret
    */
    throw "TODO: reconstruct 0x259c300";
}
// XP2 pending 0x259c310
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259c310: push   r15
    0x259c312: push   r14
    0x259c314: push   rbx
    0x259c315: sub    rsp,0x20
    0x259c319: mov    r14,rdx
    0x259c31c: mov    r15,rdi
    0x259c31f: lea    rbx,[rsp+0x8]
    0x259c324: mov    rdi,rbx
    0x259c327: call   1f8a1f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::Allocator()@plt>
    0x259c32c: lea    rdi,[rsp+0x10]
    0x259c331: mov    rsi,rbx
    0x259c334: call   1edeb60 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaShortLifeGlory> const&)@plt>
    0x259c339: mov    rdi,QWORD PTR [rsp+0x10]
    0x259c33e: test   rdi,rdi
    0x259c341: je     259c36a
    0x259c343: mov    rsi,r14
    0x259c346: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259c34b: test   al,al
    0x259c34d: je     259c36a
    0x259c34f: mov    rax,QWORD PTR [rsp+0x10]
    0x259c354: mov    QWORD PTR [r15],rax
    0x259c357: mov    rax,QWORD PTR [rsp+0x18]
    0x259c35c: mov    QWORD PTR [r15+0x8],rax
    0x259c360: xorps  xmm0,xmm0
    0x259c363: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259c368: jmp    259c371
    0x259c36a: xorps  xmm0,xmm0
    0x259c36d: movups XMMWORD PTR [r15],xmm0
    0x259c371: lea    rdi,[rsp+0x10]
    0x259c376: call   1ef25d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::~shared_ptr()@plt>
    0x259c37b: lea    rdi,[rsp+0x8]
    0x259c380: call   1fb7ca0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::~Allocator()@plt>
    0x259c385: mov    rax,r15
    0x259c388: add    rsp,0x20
    0x259c38c: pop    rbx
    0x259c38d: pop    r14
    0x259c38f: pop    r15
    0x259c391: ret
    0x259c392: mov    rbx,rax
    0x259c395: lea    rdi,[rsp+0x10]
    0x259c39a: call   1ef25d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::~shared_ptr()@plt>
    0x259c39f: jmp    259c3a4
    0x259c3a1: mov    rbx,rax
    0x259c3a4: lea    rdi,[rsp+0x8]
    0x259c3a9: call   1fb7ca0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::~Allocator()@plt>
    0x259c3ae: mov    rdi,rbx
    0x259c3b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259c310";
}
// XP2 pending 0x259c3c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaShortLifeGlory>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259c3c0: xor    eax,eax
    0x259c3c2: cmp    QWORD PTR [rsi],0x0
    0x259c3c6: sete   al
    0x259c3c9: lea    eax,[rax+rax*4]
    0x259c3cc: ret
    */
    throw "TODO: reconstruct 0x259c3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>
// XP2 pending 0x2618500
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::EffectFactory() {
    /* XP2 assembly
    0x2618500: push   r14
    0x2618502: push   rbx
    0x2618503: push   rax
    0x2618504: mov    rbx,rdi
    0x2618507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261850c: mov    rax,QWORD PTR [rip+0x1503f55]        # 3b1c468 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>+0x778f0>
    0x2618513: add    rax,0x10
    0x2618517: mov    QWORD PTR [rbx],rax
    0x261851a: lea    rdi,[rip+0x88bc54]        # 2ea4175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea45>
    0x2618521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2618526: mov    DWORD PTR [rbx+0x8],eax
    0x2618529: add    rsp,0x8
    0x261852d: pop    rbx
    0x261852e: pop    r14
    0x2618530: ret
    0x2618531: mov    r14,rax
    0x2618534: mov    rdi,rbx
    0x2618537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261853c: mov    rdi,r14
    0x261853f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2618500";
}
// XP2 pending 0x2618620
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::~EffectFactory() {
    /* XP2 assembly
    0x2618620: push   rbx
    0x2618621: mov    rbx,rdi
    0x2618624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2618629: mov    rdi,rbx
    0x261862c: pop    rbx
    0x261862d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2618620";
}
// XP2 pending 0x2618640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::GetTypeId() const {
    /* XP2 assembly
    0x2618640: mov    eax,DWORD PTR [rdi+0x8]
    0x2618643: ret
    */
    throw "TODO: reconstruct 0x2618640";
}
// XP2 pending 0x2618650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::GetTypeName() const {
    /* XP2 assembly
    0x2618650: lea    rax,[rip+0x88bb1e]        # 2ea4175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea45>
    0x2618657: ret
    */
    throw "TODO: reconstruct 0x2618650";
}
// XP2 pending 0x2618660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2618660: ret
    */
    throw "TODO: reconstruct 0x2618660";
}
// XP2 pending 0x2618670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2618670: mov    al,0x1
    0x2618672: ret
    */
    throw "TODO: reconstruct 0x2618670";
}
// XP2 pending 0x2618680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2618680: push   r15
    0x2618682: push   r14
    0x2618684: push   rbx
    0x2618685: sub    rsp,0x20
    0x2618689: mov    r14,rdx
    0x261868c: mov    r15,rdi
    0x261868f: lea    rbx,[rsp+0x8]
    0x2618694: mov    rdi,rbx
    0x2618697: call   1f98500 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::Allocator()@plt>
    0x261869c: lea    rdi,[rsp+0x10]
    0x26186a1: mov    rsi,rbx
    0x26186a4: call   1f84040 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaSimonBolivar> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaSimonBolivar>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaSimonBolivar> const&)@plt>
    0x26186a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26186ae: test   rdi,rdi
    0x26186b1: je     26186da
    0x26186b3: mov    rsi,r14
    0x26186b6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26186bb: test   al,al
    0x26186bd: je     26186da
    0x26186bf: mov    rax,QWORD PTR [rsp+0x10]
    0x26186c4: mov    QWORD PTR [r15],rax
    0x26186c7: mov    rax,QWORD PTR [rsp+0x18]
    0x26186cc: mov    QWORD PTR [r15+0x8],rax
    0x26186d0: xorps  xmm0,xmm0
    0x26186d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x26186d8: jmp    26186e1
    0x26186da: xorps  xmm0,xmm0
    0x26186dd: movups XMMWORD PTR [r15],xmm0
    0x26186e1: lea    rdi,[rsp+0x10]
    0x26186e6: call   1ed5910 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::~shared_ptr()@plt>
    0x26186eb: lea    rdi,[rsp+0x8]
    0x26186f0: call   1e289a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::~Allocator()@plt>
    0x26186f5: mov    rax,r15
    0x26186f8: add    rsp,0x20
    0x26186fc: pop    rbx
    0x26186fd: pop    r14
    0x26186ff: pop    r15
    0x2618701: ret
    0x2618702: mov    rbx,rax
    0x2618705: lea    rdi,[rsp+0x10]
    0x261870a: call   1ed5910 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::~shared_ptr()@plt>
    0x261870f: jmp    2618714
    0x2618711: mov    rbx,rax
    0x2618714: lea    rdi,[rsp+0x8]
    0x2618719: call   1e289a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::~Allocator()@plt>
    0x261871e: mov    rdi,rbx
    0x2618721: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2618680";
}
// XP2 pending 0x2618730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2618730: xor    eax,eax
    0x2618732: cmp    QWORD PTR [rsi],0x0
    0x2618736: sete   al
    0x2618739: lea    eax,[rax+rax*4]
    0x261873c: ret
    */
    throw "TODO: reconstruct 0x2618730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>
// XP2 pending 0x24da8a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::EffectFactory() {
    /* XP2 assembly
    0x24da8a0: push   r14
    0x24da8a2: push   rbx
    0x24da8a3: push   rax
    0x24da8a4: mov    rbx,rdi
    0x24da8a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24da8ac: mov    rax,QWORD PTR [rip+0x163caed]        # 3b173a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>+0x943f8>
    0x24da8b3: add    rax,0x10
    0x24da8b7: mov    QWORD PTR [rbx],rax
    0x24da8ba: lea    rdi,[rip+0x9bfcca]        # 2e9a58b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e5b>
    0x24da8c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24da8c6: mov    DWORD PTR [rbx+0x8],eax
    0x24da8c9: add    rsp,0x8
    0x24da8cd: pop    rbx
    0x24da8ce: pop    r14
    0x24da8d0: ret
    0x24da8d1: mov    r14,rax
    0x24da8d4: mov    rdi,rbx
    0x24da8d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24da8dc: mov    rdi,r14
    0x24da8df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24da8a0";
}
// XP2 pending 0x24da9c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::~EffectFactory() {
    /* XP2 assembly
    0x24da9c0: push   rbx
    0x24da9c1: mov    rbx,rdi
    0x24da9c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24da9c9: mov    rdi,rbx
    0x24da9cc: pop    rbx
    0x24da9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24da9c0";
}
// XP2 pending 0x24da9e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::GetTypeId() const {
    /* XP2 assembly
    0x24da9e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24da9e3: ret
    */
    throw "TODO: reconstruct 0x24da9e0";
}
// XP2 pending 0x24da9f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::GetTypeName() const {
    /* XP2 assembly
    0x24da9f0: lea    rax,[rip+0x9bfb94]        # 2e9a58b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4e5b>
    0x24da9f7: ret
    */
    throw "TODO: reconstruct 0x24da9f0";
}
// XP2 pending 0x24daa00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24daa00: ret
    */
    throw "TODO: reconstruct 0x24daa00";
}
// XP2 pending 0x24daa10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24daa10: mov    al,0x1
    0x24daa12: ret
    */
    throw "TODO: reconstruct 0x24daa10";
}
// XP2 pending 0x24daa20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24daa20: push   r15
    0x24daa22: push   r14
    0x24daa24: push   rbx
    0x24daa25: sub    rsp,0x20
    0x24daa29: mov    r14,rdx
    0x24daa2c: mov    r15,rdi
    0x24daa2f: lea    rbx,[rsp+0x8]
    0x24daa34: mov    rdi,rbx
    0x24daa37: call   1ed9200 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::Allocator()@plt>
    0x24daa3c: lea    rdi,[rsp+0x10]
    0x24daa41: mov    rsi,rbx
    0x24daa44: call   1fb0800 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTrieuDefender> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTrieuDefender>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTrieuDefender> const&)@plt>
    0x24daa49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24daa4e: test   rdi,rdi
    0x24daa51: je     24daa7a
    0x24daa53: mov    rsi,r14
    0x24daa56: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24daa5b: test   al,al
    0x24daa5d: je     24daa7a
    0x24daa5f: mov    rax,QWORD PTR [rsp+0x10]
    0x24daa64: mov    QWORD PTR [r15],rax
    0x24daa67: mov    rax,QWORD PTR [rsp+0x18]
    0x24daa6c: mov    QWORD PTR [r15+0x8],rax
    0x24daa70: xorps  xmm0,xmm0
    0x24daa73: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24daa78: jmp    24daa81
    0x24daa7a: xorps  xmm0,xmm0
    0x24daa7d: movups XMMWORD PTR [r15],xmm0
    0x24daa81: lea    rdi,[rsp+0x10]
    0x24daa86: call   1eceac0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::~shared_ptr()@plt>
    0x24daa8b: lea    rdi,[rsp+0x8]
    0x24daa90: call   1eedb10 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::~Allocator()@plt>
    0x24daa95: mov    rax,r15
    0x24daa98: add    rsp,0x20
    0x24daa9c: pop    rbx
    0x24daa9d: pop    r14
    0x24daa9f: pop    r15
    0x24daaa1: ret
    0x24daaa2: mov    rbx,rax
    0x24daaa5: lea    rdi,[rsp+0x10]
    0x24daaaa: call   1eceac0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::~shared_ptr()@plt>
    0x24daaaf: jmp    24daab4
    0x24daab1: mov    rbx,rax
    0x24daab4: lea    rdi,[rsp+0x8]
    0x24daab9: call   1eedb10 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::~Allocator()@plt>
    0x24daabe: mov    rdi,rbx
    0x24daac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24daa20";
}
// XP2 pending 0x24daad0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24daad0: xor    eax,eax
    0x24daad2: cmp    QWORD PTR [rsi],0x0
    0x24daad6: sete   al
    0x24daad9: lea    eax,[rax+rax*4]
    0x24daadc: ret
    */
    throw "TODO: reconstruct 0x24daad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>
// XP2 pending 0x261b960
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::EffectFactory() {
    /* XP2 assembly
    0x261b960: push   r14
    0x261b962: push   rbx
    0x261b963: push   rax
    0x261b964: mov    rbx,rdi
    0x261b967: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261b96c: mov    rax,QWORD PTR [rip+0x14ee585]        # 3b09ef8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>+0x64cc0>
    0x261b973: add    rax,0x10
    0x261b977: mov    QWORD PTR [rbx],rax
    0x261b97a: lea    rdi,[rip+0x888a51]        # 2ea43d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeca2>
    0x261b981: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261b986: mov    DWORD PTR [rbx+0x8],eax
    0x261b989: add    rsp,0x8
    0x261b98d: pop    rbx
    0x261b98e: pop    r14
    0x261b990: ret
    0x261b991: mov    r14,rax
    0x261b994: mov    rdi,rbx
    0x261b997: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261b99c: mov    rdi,r14
    0x261b99f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261b960";
}
// XP2 pending 0x261ba80
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::~EffectFactory() {
    /* XP2 assembly
    0x261ba80: push   rbx
    0x261ba81: mov    rbx,rdi
    0x261ba84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261ba89: mov    rdi,rbx
    0x261ba8c: pop    rbx
    0x261ba8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261ba80";
}
// XP2 pending 0x261baa0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::GetTypeId() const {
    /* XP2 assembly
    0x261baa0: mov    eax,DWORD PTR [rdi+0x8]
    0x261baa3: ret
    */
    throw "TODO: reconstruct 0x261baa0";
}
// XP2 pending 0x261bab0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::GetTypeName() const {
    /* XP2 assembly
    0x261bab0: lea    rax,[rip+0x88891b]        # 2ea43d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeca2>
    0x261bab7: ret
    */
    throw "TODO: reconstruct 0x261bab0";
}
// XP2 pending 0x261bac0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261bac0: ret
    */
    throw "TODO: reconstruct 0x261bac0";
}
// XP2 pending 0x261bad0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261bad0: mov    al,0x1
    0x261bad2: ret
    */
    throw "TODO: reconstruct 0x261bad0";
}
// XP2 pending 0x261bae0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261bae0: push   r15
    0x261bae2: push   r14
    0x261bae4: push   rbx
    0x261bae5: sub    rsp,0x20
    0x261bae9: mov    r14,rdx
    0x261baec: mov    r15,rdi
    0x261baef: lea    rbx,[rsp+0x8]
    0x261baf4: mov    rdi,rbx
    0x261baf7: call   1f29340 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTurtler>::Allocator()@plt>
    0x261bafc: lea    rdi,[rsp+0x10]
    0x261bb01: mov    rsi,rbx
    0x261bb04: call   1eb1da0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTurtler> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTurtler>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTurtler>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTurtler> const&)@plt>
    0x261bb09: mov    rdi,QWORD PTR [rsp+0x10]
    0x261bb0e: test   rdi,rdi
    0x261bb11: je     261bb3a
    0x261bb13: mov    rsi,r14
    0x261bb16: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261bb1b: test   al,al
    0x261bb1d: je     261bb3a
    0x261bb1f: mov    rax,QWORD PTR [rsp+0x10]
    0x261bb24: mov    QWORD PTR [r15],rax
    0x261bb27: mov    rax,QWORD PTR [rsp+0x18]
    0x261bb2c: mov    QWORD PTR [r15+0x8],rax
    0x261bb30: xorps  xmm0,xmm0
    0x261bb33: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261bb38: jmp    261bb41
    0x261bb3a: xorps  xmm0,xmm0
    0x261bb3d: movups XMMWORD PTR [r15],xmm0
    0x261bb41: lea    rdi,[rsp+0x10]
    0x261bb46: call   1f3f010 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTurtler>::~shared_ptr()@plt>
    0x261bb4b: lea    rdi,[rsp+0x8]
    0x261bb50: call   1f53440 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTurtler>::~Allocator()@plt>
    0x261bb55: mov    rax,r15
    0x261bb58: add    rsp,0x20
    0x261bb5c: pop    rbx
    0x261bb5d: pop    r14
    0x261bb5f: pop    r15
    0x261bb61: ret
    0x261bb62: mov    rbx,rax
    0x261bb65: lea    rdi,[rsp+0x10]
    0x261bb6a: call   1f3f010 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaTurtler>::~shared_ptr()@plt>
    0x261bb6f: jmp    261bb74
    0x261bb71: mov    rbx,rax
    0x261bb74: lea    rdi,[rsp+0x8]
    0x261bb79: call   1f53440 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaTurtler>::~Allocator()@plt>
    0x261bb7e: mov    rdi,rbx
    0x261bb81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261bae0";
}
// XP2 pending 0x261bb90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTurtler>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261bb90: xor    eax,eax
    0x261bb92: cmp    QWORD PTR [rsi],0x0
    0x261bb96: sete   al
    0x261bb99: lea    eax,[rax+rax*4]
    0x261bb9c: ret
    */
    throw "TODO: reconstruct 0x261bb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>
// XP2 pending 0x24dae70
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::EffectFactory() {
    /* XP2 assembly
    0x24dae70: push   r14
    0x24dae72: push   rbx
    0x24dae73: push   rax
    0x24dae74: mov    rbx,rdi
    0x24dae77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dae7c: mov    rax,QWORD PTR [rip+0x163811d]        # 3b12fa0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>+0x8ff38>
    0x24dae83: add    rax,0x10
    0x24dae87: mov    QWORD PTR [rbx],rax
    0x24dae8a: lea    rdi,[rip+0x9bf7a3]        # 2e9a634 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f04>
    0x24dae91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dae96: mov    DWORD PTR [rbx+0x8],eax
    0x24dae99: add    rsp,0x8
    0x24dae9d: pop    rbx
    0x24dae9e: pop    r14
    0x24daea0: ret
    0x24daea1: mov    r14,rax
    0x24daea4: mov    rdi,rbx
    0x24daea7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24daeac: mov    rdi,r14
    0x24daeaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dae70";
}
// XP2 pending 0x24daf90
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::~EffectFactory() {
    /* XP2 assembly
    0x24daf90: push   rbx
    0x24daf91: mov    rbx,rdi
    0x24daf94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24daf99: mov    rdi,rbx
    0x24daf9c: pop    rbx
    0x24daf9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24daf90";
}
// XP2 pending 0x24dafb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::GetTypeId() const {
    /* XP2 assembly
    0x24dafb0: mov    eax,DWORD PTR [rdi+0x8]
    0x24dafb3: ret
    */
    throw "TODO: reconstruct 0x24dafb0";
}
// XP2 pending 0x24dafc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::GetTypeName() const {
    /* XP2 assembly
    0x24dafc0: lea    rax,[rip+0x9bf66d]        # 2e9a634 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f04>
    0x24dafc7: ret
    */
    throw "TODO: reconstruct 0x24dafc0";
}
// XP2 pending 0x24dafd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dafd0: ret
    */
    throw "TODO: reconstruct 0x24dafd0";
}
// XP2 pending 0x24dafe0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dafe0: mov    al,0x1
    0x24dafe2: ret
    */
    throw "TODO: reconstruct 0x24dafe0";
}
// XP2 pending 0x24daff0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24daff0: push   r15
    0x24daff2: push   r14
    0x24daff4: push   rbx
    0x24daff5: sub    rsp,0x20
    0x24daff9: mov    r14,rdx
    0x24daffc: mov    r15,rdi
    0x24dafff: lea    rbx,[rsp+0x8]
    0x24db004: mov    rdi,rbx
    0x24db007: call   1f431d0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::Allocator()@plt>
    0x24db00c: lea    rdi,[rsp+0x10]
    0x24db011: mov    rsi,rbx
    0x24db014: call   1f94ee0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt> const&)@plt>
    0x24db019: mov    rdi,QWORD PTR [rsp+0x10]
    0x24db01e: test   rdi,rdi
    0x24db021: je     24db04a
    0x24db023: mov    rsi,r14
    0x24db026: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24db02b: test   al,al
    0x24db02d: je     24db04a
    0x24db02f: mov    rax,QWORD PTR [rsp+0x10]
    0x24db034: mov    QWORD PTR [r15],rax
    0x24db037: mov    rax,QWORD PTR [rsp+0x18]
    0x24db03c: mov    QWORD PTR [r15+0x8],rax
    0x24db040: xorps  xmm0,xmm0
    0x24db043: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24db048: jmp    24db051
    0x24db04a: xorps  xmm0,xmm0
    0x24db04d: movups XMMWORD PTR [r15],xmm0
    0x24db051: lea    rdi,[rsp+0x10]
    0x24db056: call   1eea150 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::~shared_ptr()@plt>
    0x24db05b: lea    rdi,[rsp+0x8]
    0x24db060: call   1f859a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::~Allocator()@plt>
    0x24db065: mov    rax,r15
    0x24db068: add    rsp,0x20
    0x24db06c: pop    rbx
    0x24db06d: pop    r14
    0x24db06f: pop    r15
    0x24db071: ret
    0x24db072: mov    rbx,rax
    0x24db075: lea    rdi,[rsp+0x10]
    0x24db07a: call   1eea150 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::~shared_ptr()@plt>
    0x24db07f: jmp    24db084
    0x24db081: mov    rbx,rax
    0x24db084: lea    rdi,[rsp+0x8]
    0x24db089: call   1f859a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::~Allocator()@plt>
    0x24db08e: mov    rdi,rbx
    0x24db091: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24daff0";
}
// XP2 pending 0x24db0a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24db0a0: xor    eax,eax
    0x24db0a2: cmp    QWORD PTR [rsi],0x0
    0x24db0a6: sete   al
    0x24db0a9: lea    eax,[rax+rax*4]
    0x24db0ac: ret
    */
    throw "TODO: reconstruct 0x24db0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>
// XP2 pending 0x24db4e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::EffectFactory() {
    /* XP2 assembly
    0x24db4e0: push   r14
    0x24db4e2: push   rbx
    0x24db4e3: push   rax
    0x24db4e4: mov    rbx,rdi
    0x24db4e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24db4ec: mov    rax,QWORD PTR [rip+0x1634b95]        # 3b10088 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>+0x8cf60>
    0x24db4f3: add    rax,0x10
    0x24db4f7: mov    QWORD PTR [rbx],rax
    0x24db4fa: lea    rdi,[rip+0x9bf27e]        # 2e9a77f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x504f>
    0x24db501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24db506: mov    DWORD PTR [rbx+0x8],eax
    0x24db509: add    rsp,0x8
    0x24db50d: pop    rbx
    0x24db50e: pop    r14
    0x24db510: ret
    0x24db511: mov    r14,rax
    0x24db514: mov    rdi,rbx
    0x24db517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24db51c: mov    rdi,r14
    0x24db51f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24db4e0";
}
// XP2 pending 0x24db600
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::~EffectFactory() {
    /* XP2 assembly
    0x24db600: push   rbx
    0x24db601: mov    rbx,rdi
    0x24db604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24db609: mov    rdi,rbx
    0x24db60c: pop    rbx
    0x24db60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24db600";
}
// XP2 pending 0x24db620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::GetTypeId() const {
    /* XP2 assembly
    0x24db620: mov    eax,DWORD PTR [rdi+0x8]
    0x24db623: ret
    */
    throw "TODO: reconstruct 0x24db620";
}
// XP2 pending 0x24db630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::GetTypeName() const {
    /* XP2 assembly
    0x24db630: lea    rax,[rip+0x9bf148]        # 2e9a77f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x504f>
    0x24db637: ret
    */
    throw "TODO: reconstruct 0x24db630";
}
// XP2 pending 0x24db640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24db640: ret
    */
    throw "TODO: reconstruct 0x24db640";
}
// XP2 pending 0x24db650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24db650: mov    al,0x1
    0x24db652: ret
    */
    throw "TODO: reconstruct 0x24db650";
}
// XP2 pending 0x24db660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24db660: push   r15
    0x24db662: push   r14
    0x24db664: push   rbx
    0x24db665: sub    rsp,0x20
    0x24db669: mov    r14,rdx
    0x24db66c: mov    r15,rdi
    0x24db66f: lea    rbx,[rsp+0x8]
    0x24db674: mov    rdi,rbx
    0x24db677: call   1dfeb60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaZealot>::Allocator()@plt>
    0x24db67c: lea    rdi,[rsp+0x10]
    0x24db681: mov    rsi,rbx
    0x24db684: call   1f782a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaZealot> std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaZealot>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaZealot>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaZealot> const&)@plt>
    0x24db689: mov    rdi,QWORD PTR [rsp+0x10]
    0x24db68e: test   rdi,rdi
    0x24db691: je     24db6ba
    0x24db693: mov    rsi,r14
    0x24db696: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24db69b: test   al,al
    0x24db69d: je     24db6ba
    0x24db69f: mov    rax,QWORD PTR [rsp+0x10]
    0x24db6a4: mov    QWORD PTR [r15],rax
    0x24db6a7: mov    rax,QWORD PTR [rsp+0x18]
    0x24db6ac: mov    QWORD PTR [r15+0x8],rax
    0x24db6b0: xorps  xmm0,xmm0
    0x24db6b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24db6b8: jmp    24db6c1
    0x24db6ba: xorps  xmm0,xmm0
    0x24db6bd: movups XMMWORD PTR [r15],xmm0
    0x24db6c1: lea    rdi,[rsp+0x10]
    0x24db6c6: call   1f04010 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaZealot>::~shared_ptr()@plt>
    0x24db6cb: lea    rdi,[rsp+0x8]
    0x24db6d0: call   1f6e0d0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaZealot>::~Allocator()@plt>
    0x24db6d5: mov    rax,r15
    0x24db6d8: add    rsp,0x20
    0x24db6dc: pop    rbx
    0x24db6dd: pop    r14
    0x24db6df: pop    r15
    0x24db6e1: ret
    0x24db6e2: mov    rbx,rax
    0x24db6e5: lea    rdi,[rsp+0x10]
    0x24db6ea: call   1f04010 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyAgendaZealot>::~shared_ptr()@plt>
    0x24db6ef: jmp    24db6f4
    0x24db6f1: mov    rbx,rax
    0x24db6f4: lea    rdi,[rsp+0x8]
    0x24db6f9: call   1f6e0d0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyAgendaZealot>::~Allocator()@plt>
    0x24db6fe: mov    rdi,rbx
    0x24db701: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24db660";
}
// XP2 pending 0x24db710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaZealot>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24db710: xor    eax,eax
    0x24db712: cmp    QWORD PTR [rsi],0x0
    0x24db716: sete   al
    0x24db719: lea    eax,[rax+rax*4]
    0x24db71c: ret
    */
    throw "TODO: reconstruct 0x24db710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>
// XP2 pending 0x24dbaa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::EffectFactory() {
    /* XP2 assembly
    0x24dbaa0: push   r14
    0x24dbaa2: push   rbx
    0x24dbaa3: push   rax
    0x24dbaa4: mov    rbx,rdi
    0x24dbaa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dbaac: mov    rax,QWORD PTR [rip+0x1631f0d]        # 3b0d9c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>+0x8a7d8>
    0x24dbab3: add    rax,0x10
    0x24dbab7: mov    QWORD PTR [rbx],rax
    0x24dbaba: lea    rdi,[rip+0x9becdd]        # 2e9a79e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x506e>
    0x24dbac1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dbac6: mov    DWORD PTR [rbx+0x8],eax
    0x24dbac9: add    rsp,0x8
    0x24dbacd: pop    rbx
    0x24dbace: pop    r14
    0x24dbad0: ret
    0x24dbad1: mov    r14,rax
    0x24dbad4: mov    rdi,rbx
    0x24dbad7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dbadc: mov    rdi,r14
    0x24dbadf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dbaa0";
}
// XP2 pending 0x24dbbc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::~EffectFactory() {
    /* XP2 assembly
    0x24dbbc0: push   rbx
    0x24dbbc1: mov    rbx,rdi
    0x24dbbc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dbbc9: mov    rdi,rbx
    0x24dbbcc: pop    rbx
    0x24dbbcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dbbc0";
}
// XP2 pending 0x24dbbe0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::GetTypeId() const {
    /* XP2 assembly
    0x24dbbe0: mov    eax,DWORD PTR [rdi+0x8]
    0x24dbbe3: ret
    */
    throw "TODO: reconstruct 0x24dbbe0";
}
// XP2 pending 0x24dbbf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::GetTypeName() const {
    /* XP2 assembly
    0x24dbbf0: lea    rax,[rip+0x9beba7]        # 2e9a79e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x506e>
    0x24dbbf7: ret
    */
    throw "TODO: reconstruct 0x24dbbf0";
}
// XP2 pending 0x24dbc00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dbc00: ret
    */
    throw "TODO: reconstruct 0x24dbc00";
}
// XP2 pending 0x24dbc10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dbc10: mov    al,0x1
    0x24dbc12: ret
    */
    throw "TODO: reconstruct 0x24dbc10";
}
// XP2 pending 0x24dbc20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dbc20: push   r15
    0x24dbc22: push   r14
    0x24dbc24: push   rbx
    0x24dbc25: sub    rsp,0x20
    0x24dbc29: mov    r14,rdx
    0x24dbc2c: mov    r15,rdi
    0x24dbc2f: lea    rbx,[rsp+0x8]
    0x24dbc34: mov    rdi,rbx
    0x24dbc37: call   1f91c80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology>::Allocator()@plt>
    0x24dbc3c: lea    rdi,[rsp+0x10]
    0x24dbc41: mov    rsi,rbx
    0x24dbc44: call   1e8d620 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyArchaeology> std::__1::shared_ptr<GameEffects::Effects::DiplomacyArchaeology>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> const&)@plt>
    0x24dbc49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dbc4e: test   rdi,rdi
    0x24dbc51: je     24dbc7a
    0x24dbc53: mov    rsi,r14
    0x24dbc56: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dbc5b: test   al,al
    0x24dbc5d: je     24dbc7a
    0x24dbc5f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dbc64: mov    QWORD PTR [r15],rax
    0x24dbc67: mov    rax,QWORD PTR [rsp+0x18]
    0x24dbc6c: mov    QWORD PTR [r15+0x8],rax
    0x24dbc70: xorps  xmm0,xmm0
    0x24dbc73: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dbc78: jmp    24dbc81
    0x24dbc7a: xorps  xmm0,xmm0
    0x24dbc7d: movups XMMWORD PTR [r15],xmm0
    0x24dbc81: lea    rdi,[rsp+0x10]
    0x24dbc86: call   1f60b80 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyArchaeology>::~shared_ptr()@plt>
    0x24dbc8b: lea    rdi,[rsp+0x8]
    0x24dbc90: call   1effff0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology>::~Allocator()@plt>
    0x24dbc95: mov    rax,r15
    0x24dbc98: add    rsp,0x20
    0x24dbc9c: pop    rbx
    0x24dbc9d: pop    r14
    0x24dbc9f: pop    r15
    0x24dbca1: ret
    0x24dbca2: mov    rbx,rax
    0x24dbca5: lea    rdi,[rsp+0x10]
    0x24dbcaa: call   1f60b80 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyArchaeology>::~shared_ptr()@plt>
    0x24dbcaf: jmp    24dbcb4
    0x24dbcb1: mov    rbx,rax
    0x24dbcb4: lea    rdi,[rsp+0x8]
    0x24dbcb9: call   1effff0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology>::~Allocator()@plt>
    0x24dbcbe: mov    rdi,rbx
    0x24dbcc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dbc20";
}
// XP2 pending 0x24dbcd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyArchaeology>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dbcd0: xor    eax,eax
    0x24dbcd2: cmp    QWORD PTR [rsi],0x0
    0x24dbcd6: sete   al
    0x24dbcd9: lea    eax,[rax+rax*4]
    0x24dbcdc: ret
    */
    throw "TODO: reconstruct 0x24dbcd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>
// XP2 pending 0x259c760
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::EffectFactory() {
    /* XP2 assembly
    0x259c760: push   r14
    0x259c762: push   rbx
    0x259c763: push   rax
    0x259c764: mov    rbx,rdi
    0x259c767: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259c76c: mov    rax,QWORD PTR [rip+0x15794bd]        # 3b15c30 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>+0x7eb08>
    0x259c773: add    rax,0x10
    0x259c777: mov    QWORD PTR [rbx],rax
    0x259c77a: lea    rdi,[rip+0x902bb5]        # 2e9f336 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c06>
    0x259c781: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259c786: mov    DWORD PTR [rbx+0x8],eax
    0x259c789: add    rsp,0x8
    0x259c78d: pop    rbx
    0x259c78e: pop    r14
    0x259c790: ret
    0x259c791: mov    r14,rax
    0x259c794: mov    rdi,rbx
    0x259c797: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259c79c: mov    rdi,r14
    0x259c79f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259c760";
}
// XP2 pending 0x259c880
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::~EffectFactory() {
    /* XP2 assembly
    0x259c880: push   rbx
    0x259c881: mov    rbx,rdi
    0x259c884: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259c889: mov    rdi,rbx
    0x259c88c: pop    rbx
    0x259c88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259c880";
}
// XP2 pending 0x259c8a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::GetTypeId() const {
    /* XP2 assembly
    0x259c8a0: mov    eax,DWORD PTR [rdi+0x8]
    0x259c8a3: ret
    */
    throw "TODO: reconstruct 0x259c8a0";
}
// XP2 pending 0x259c8b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::GetTypeName() const {
    /* XP2 assembly
    0x259c8b0: lea    rax,[rip+0x902a7f]        # 2e9f336 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c06>
    0x259c8b7: ret
    */
    throw "TODO: reconstruct 0x259c8b0";
}
// XP2 pending 0x259c8c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259c8c0: ret
    */
    throw "TODO: reconstruct 0x259c8c0";
}
// XP2 pending 0x259c8d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259c8d0: mov    al,0x1
    0x259c8d2: ret
    */
    throw "TODO: reconstruct 0x259c8d0";
}
// XP2 pending 0x259c8e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259c8e0: push   r15
    0x259c8e2: push   r14
    0x259c8e4: push   rbx
    0x259c8e5: sub    rsp,0x20
    0x259c8e9: mov    r14,rdx
    0x259c8ec: mov    r15,rdi
    0x259c8ef: lea    rbx,[rsp+0x8]
    0x259c8f4: mov    rdi,rbx
    0x259c8f7: call   1e06300 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::Allocator()@plt>
    0x259c8fc: lea    rdi,[rsp+0x10]
    0x259c901: mov    rsi,rbx
    0x259c904: call   1f524b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPledge> std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPledge>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> const&)@plt>
    0x259c909: mov    rdi,QWORD PTR [rsp+0x10]
    0x259c90e: test   rdi,rdi
    0x259c911: je     259c93a
    0x259c913: mov    rsi,r14
    0x259c916: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259c91b: test   al,al
    0x259c91d: je     259c93a
    0x259c91f: mov    rax,QWORD PTR [rsp+0x10]
    0x259c924: mov    QWORD PTR [r15],rax
    0x259c927: mov    rax,QWORD PTR [rsp+0x18]
    0x259c92c: mov    QWORD PTR [r15+0x8],rax
    0x259c930: xorps  xmm0,xmm0
    0x259c933: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259c938: jmp    259c941
    0x259c93a: xorps  xmm0,xmm0
    0x259c93d: movups XMMWORD PTR [r15],xmm0
    0x259c941: lea    rdi,[rsp+0x10]
    0x259c946: call   1f3e4b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPledge>::~shared_ptr()@plt>
    0x259c94b: lea    rdi,[rsp+0x8]
    0x259c950: call   1ebfb90 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::~Allocator()@plt>
    0x259c955: mov    rax,r15
    0x259c958: add    rsp,0x20
    0x259c95c: pop    rbx
    0x259c95d: pop    r14
    0x259c95f: pop    r15
    0x259c961: ret
    0x259c962: mov    rbx,rax
    0x259c965: lea    rdi,[rsp+0x10]
    0x259c96a: call   1f3e4b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPledge>::~shared_ptr()@plt>
    0x259c96f: jmp    259c974
    0x259c971: mov    rbx,rax
    0x259c974: lea    rdi,[rsp+0x8]
    0x259c979: call   1ebfb90 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::~Allocator()@plt>
    0x259c97e: mov    rdi,rbx
    0x259c981: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259c8e0";
}
// XP2 pending 0x259c990
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259c990: xor    eax,eax
    0x259c992: cmp    QWORD PTR [rsi],0x0
    0x259c996: sete   al
    0x259c999: lea    eax,[rax+rax*4]
    0x259c99c: ret
    */
    throw "TODO: reconstruct 0x259c990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>
// XP2 pending 0x24dc060
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::EffectFactory() {
    /* XP2 assembly
    0x24dc060: push   r14
    0x24dc062: push   rbx
    0x24dc063: push   rax
    0x24dc064: mov    rbx,rdi
    0x24dc067: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dc06c: mov    rax,QWORD PTR [rip+0x163846d]        # 3b144e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>+0x91238>
    0x24dc073: add    rax,0x10
    0x24dc077: mov    QWORD PTR [rbx],rax
    0x24dc07a: lea    rdi,[rip+0x9be81e]        # 2e9a89f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x516f>
    0x24dc081: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dc086: mov    DWORD PTR [rbx+0x8],eax
    0x24dc089: add    rsp,0x8
    0x24dc08d: pop    rbx
    0x24dc08e: pop    r14
    0x24dc090: ret
    0x24dc091: mov    r14,rax
    0x24dc094: mov    rdi,rbx
    0x24dc097: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dc09c: mov    rdi,r14
    0x24dc09f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dc060";
}
// XP2 pending 0x24dc180
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::~EffectFactory() {
    /* XP2 assembly
    0x24dc180: push   rbx
    0x24dc181: mov    rbx,rdi
    0x24dc184: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dc189: mov    rdi,rbx
    0x24dc18c: pop    rbx
    0x24dc18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dc180";
}
// XP2 pending 0x24dc1a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::GetTypeId() const {
    /* XP2 assembly
    0x24dc1a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24dc1a3: ret
    */
    throw "TODO: reconstruct 0x24dc1a0";
}
// XP2 pending 0x24dc1b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::GetTypeName() const {
    /* XP2 assembly
    0x24dc1b0: lea    rax,[rip+0x9be6e8]        # 2e9a89f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x516f>
    0x24dc1b7: ret
    */
    throw "TODO: reconstruct 0x24dc1b0";
}
// XP2 pending 0x24dc1c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dc1c0: ret
    */
    throw "TODO: reconstruct 0x24dc1c0";
}
// XP2 pending 0x24dc1d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dc1d0: mov    al,0x1
    0x24dc1d2: ret
    */
    throw "TODO: reconstruct 0x24dc1d0";
}
// XP2 pending 0x24dc1e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dc1e0: push   r15
    0x24dc1e2: push   r14
    0x24dc1e4: push   rbx
    0x24dc1e5: sub    rsp,0x20
    0x24dc1e9: mov    r14,rdx
    0x24dc1ec: mov    r15,rdi
    0x24dc1ef: lea    rbx,[rsp+0x8]
    0x24dc1f4: mov    rdi,rbx
    0x24dc1f7: call   1e2f2e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::Allocator()@plt>
    0x24dc1fc: lea    rdi,[rsp+0x10]
    0x24dc201: mov    rsi,rbx
    0x24dc204: call   1f9ce50 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPromise> std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPromise>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> const&)@plt>
    0x24dc209: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dc20e: test   rdi,rdi
    0x24dc211: je     24dc23a
    0x24dc213: mov    rsi,r14
    0x24dc216: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dc21b: test   al,al
    0x24dc21d: je     24dc23a
    0x24dc21f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dc224: mov    QWORD PTR [r15],rax
    0x24dc227: mov    rax,QWORD PTR [rsp+0x18]
    0x24dc22c: mov    QWORD PTR [r15+0x8],rax
    0x24dc230: xorps  xmm0,xmm0
    0x24dc233: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dc238: jmp    24dc241
    0x24dc23a: xorps  xmm0,xmm0
    0x24dc23d: movups XMMWORD PTR [r15],xmm0
    0x24dc241: lea    rdi,[rsp+0x10]
    0x24dc246: call   1e4d480 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPromise>::~shared_ptr()@plt>
    0x24dc24b: lea    rdi,[rsp+0x8]
    0x24dc250: call   1eff470 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::~Allocator()@plt>
    0x24dc255: mov    rax,r15
    0x24dc258: add    rsp,0x20
    0x24dc25c: pop    rbx
    0x24dc25d: pop    r14
    0x24dc25f: pop    r15
    0x24dc261: ret
    0x24dc262: mov    rbx,rax
    0x24dc265: lea    rdi,[rsp+0x10]
    0x24dc26a: call   1e4d480 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyBrokenPromise>::~shared_ptr()@plt>
    0x24dc26f: jmp    24dc274
    0x24dc271: mov    rbx,rax
    0x24dc274: lea    rdi,[rsp+0x8]
    0x24dc279: call   1eff470 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::~Allocator()@plt>
    0x24dc27e: mov    rdi,rbx
    0x24dc281: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dc1e0";
}
// XP2 pending 0x24dc290
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dc290: xor    eax,eax
    0x24dc292: cmp    QWORD PTR [rsi],0x0
    0x24dc296: sete   al
    0x24dc299: lea    eax,[rax+rax*4]
    0x24dc29c: ret
    */
    throw "TODO: reconstruct 0x24dc290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>
// XP2 pending 0x24dc620
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::EffectFactory() {
    /* XP2 assembly
    0x24dc620: push   r14
    0x24dc622: push   rbx
    0x24dc623: push   rax
    0x24dc624: mov    rbx,rdi
    0x24dc627: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dc62c: mov    rax,QWORD PTR [rip+0x163cdd5]        # 3b19408 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>+0x960a0>
    0x24dc633: add    rax,0x10
    0x24dc637: mov    QWORD PTR [rbx],rax
    0x24dc63a: lea    rdi,[rip+0x9be27e]        # 2e9a8bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x518f>
    0x24dc641: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dc646: mov    DWORD PTR [rbx+0x8],eax
    0x24dc649: add    rsp,0x8
    0x24dc64d: pop    rbx
    0x24dc64e: pop    r14
    0x24dc650: ret
    0x24dc651: mov    r14,rax
    0x24dc654: mov    rdi,rbx
    0x24dc657: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dc65c: mov    rdi,r14
    0x24dc65f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dc620";
}
// XP2 pending 0x24dc740
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::~EffectFactory() {
    /* XP2 assembly
    0x24dc740: push   rbx
    0x24dc741: mov    rbx,rdi
    0x24dc744: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dc749: mov    rdi,rbx
    0x24dc74c: pop    rbx
    0x24dc74d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dc740";
}
// XP2 pending 0x24dc760
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::GetTypeId() const {
    /* XP2 assembly
    0x24dc760: mov    eax,DWORD PTR [rdi+0x8]
    0x24dc763: ret
    */
    throw "TODO: reconstruct 0x24dc760";
}
// XP2 pending 0x24dc770
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::GetTypeName() const {
    /* XP2 assembly
    0x24dc770: lea    rax,[rip+0x9be148]        # 2e9a8bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x518f>
    0x24dc777: ret
    */
    throw "TODO: reconstruct 0x24dc770";
}
// XP2 pending 0x24dc780
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dc780: ret
    */
    throw "TODO: reconstruct 0x24dc780";
}
// XP2 pending 0x24dc790
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dc790: mov    al,0x1
    0x24dc792: ret
    */
    throw "TODO: reconstruct 0x24dc790";
}
// XP2 pending 0x24dc7a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dc7a0: push   r15
    0x24dc7a2: push   r14
    0x24dc7a4: push   rbx
    0x24dc7a5: sub    rsp,0x20
    0x24dc7a9: mov    r14,rdx
    0x24dc7ac: mov    r15,rdi
    0x24dc7af: lea    rbx,[rsp+0x8]
    0x24dc7b4: mov    rdi,rbx
    0x24dc7b7: call   1f24cd0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>::Allocator()@plt>
    0x24dc7bc: lea    rdi,[rsp+0x10]
    0x24dc7c1: mov    rsi,rbx
    0x24dc7c4: call   1f0b3a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyConvertCity> std::__1::shared_ptr<GameEffects::Effects::DiplomacyConvertCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> const&)@plt>
    0x24dc7c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dc7ce: test   rdi,rdi
    0x24dc7d1: je     24dc7fa
    0x24dc7d3: mov    rsi,r14
    0x24dc7d6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dc7db: test   al,al
    0x24dc7dd: je     24dc7fa
    0x24dc7df: mov    rax,QWORD PTR [rsp+0x10]
    0x24dc7e4: mov    QWORD PTR [r15],rax
    0x24dc7e7: mov    rax,QWORD PTR [rsp+0x18]
    0x24dc7ec: mov    QWORD PTR [r15+0x8],rax
    0x24dc7f0: xorps  xmm0,xmm0
    0x24dc7f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dc7f8: jmp    24dc801
    0x24dc7fa: xorps  xmm0,xmm0
    0x24dc7fd: movups XMMWORD PTR [r15],xmm0
    0x24dc801: lea    rdi,[rsp+0x10]
    0x24dc806: call   1e9acd0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyConvertCity>::~shared_ptr()@plt>
    0x24dc80b: lea    rdi,[rsp+0x8]
    0x24dc810: call   1e19190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>::~Allocator()@plt>
    0x24dc815: mov    rax,r15
    0x24dc818: add    rsp,0x20
    0x24dc81c: pop    rbx
    0x24dc81d: pop    r14
    0x24dc81f: pop    r15
    0x24dc821: ret
    0x24dc822: mov    rbx,rax
    0x24dc825: lea    rdi,[rsp+0x10]
    0x24dc82a: call   1e9acd0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyConvertCity>::~shared_ptr()@plt>
    0x24dc82f: jmp    24dc834
    0x24dc831: mov    rbx,rax
    0x24dc834: lea    rdi,[rsp+0x8]
    0x24dc839: call   1e19190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>::~Allocator()@plt>
    0x24dc83e: mov    rdi,rbx
    0x24dc841: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dc7a0";
}
// XP2 pending 0x24dc850
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyConvertCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dc850: xor    eax,eax
    0x24dc852: cmp    QWORD PTR [rsi],0x0
    0x24dc856: sete   al
    0x24dc859: lea    eax,[rax+rax*4]
    0x24dc85c: ret
    */
    throw "TODO: reconstruct 0x24dc850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>
// XP2 pending 0x259b5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::EffectFactory() {
    /* XP2 assembly
    0x259b5f0: push   r14
    0x259b5f2: push   rbx
    0x259b5f3: push   rax
    0x259b5f4: mov    rbx,rdi
    0x259b5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259b5fc: mov    rax,QWORD PTR [rip+0x157f53d]        # 3b1ab40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>+0x83c58>
    0x259b603: add    rax,0x10
    0x259b607: mov    QWORD PTR [rbx],rax
    0x259b60a: lea    rdi,[rip+0x903baa]        # 2e9f1bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a8b>
    0x259b611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259b616: mov    DWORD PTR [rbx+0x8],eax
    0x259b619: add    rsp,0x8
    0x259b61d: pop    rbx
    0x259b61e: pop    r14
    0x259b620: ret
    0x259b621: mov    r14,rax
    0x259b624: mov    rdi,rbx
    0x259b627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259b62c: mov    rdi,r14
    0x259b62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259b5f0";
}
// XP2 pending 0x259b710
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::~EffectFactory() {
    /* XP2 assembly
    0x259b710: push   rbx
    0x259b711: mov    rbx,rdi
    0x259b714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259b719: mov    rdi,rbx
    0x259b71c: pop    rbx
    0x259b71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259b710";
}
// XP2 pending 0x259b730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::GetTypeId() const {
    /* XP2 assembly
    0x259b730: mov    eax,DWORD PTR [rdi+0x8]
    0x259b733: ret
    */
    throw "TODO: reconstruct 0x259b730";
}
// XP2 pending 0x259b740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::GetTypeName() const {
    /* XP2 assembly
    0x259b740: lea    rax,[rip+0x903a74]        # 2e9f1bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9a8b>
    0x259b747: ret
    */
    throw "TODO: reconstruct 0x259b740";
}
// XP2 pending 0x259b750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259b750: ret
    */
    throw "TODO: reconstruct 0x259b750";
}
// XP2 pending 0x259b760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259b760: mov    al,0x1
    0x259b762: ret
    */
    throw "TODO: reconstruct 0x259b760";
}
// XP2 pending 0x259b770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259b770: push   r15
    0x259b772: push   r14
    0x259b774: push   rbx
    0x259b775: sub    rsp,0x20
    0x259b779: mov    r14,rdx
    0x259b77c: mov    r15,rdi
    0x259b77f: lea    rbx,[rsp+0x8]
    0x259b784: mov    rdi,rbx
    0x259b787: call   1f839f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>::Allocator()@plt>
    0x259b78c: lea    rdi,[rsp+0x10]
    0x259b791: mov    rsi,rbx
    0x259b794: call   1f913a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyCulturalId> std::__1::shared_ptr<GameEffects::Effects::DiplomacyCulturalId>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> const&)@plt>
    0x259b799: mov    rdi,QWORD PTR [rsp+0x10]
    0x259b79e: test   rdi,rdi
    0x259b7a1: je     259b7ca
    0x259b7a3: mov    rsi,r14
    0x259b7a6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259b7ab: test   al,al
    0x259b7ad: je     259b7ca
    0x259b7af: mov    rax,QWORD PTR [rsp+0x10]
    0x259b7b4: mov    QWORD PTR [r15],rax
    0x259b7b7: mov    rax,QWORD PTR [rsp+0x18]
    0x259b7bc: mov    QWORD PTR [r15+0x8],rax
    0x259b7c0: xorps  xmm0,xmm0
    0x259b7c3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259b7c8: jmp    259b7d1
    0x259b7ca: xorps  xmm0,xmm0
    0x259b7cd: movups XMMWORD PTR [r15],xmm0
    0x259b7d1: lea    rdi,[rsp+0x10]
    0x259b7d6: call   1e20940 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyCulturalId>::~shared_ptr()@plt>
    0x259b7db: lea    rdi,[rsp+0x8]
    0x259b7e0: call   1e5b190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>::~Allocator()@plt>
    0x259b7e5: mov    rax,r15
    0x259b7e8: add    rsp,0x20
    0x259b7ec: pop    rbx
    0x259b7ed: pop    r14
    0x259b7ef: pop    r15
    0x259b7f1: ret
    0x259b7f2: mov    rbx,rax
    0x259b7f5: lea    rdi,[rsp+0x10]
    0x259b7fa: call   1e20940 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyCulturalId>::~shared_ptr()@plt>
    0x259b7ff: jmp    259b804
    0x259b801: mov    rbx,rax
    0x259b804: lea    rdi,[rsp+0x8]
    0x259b809: call   1e5b190 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>::~Allocator()@plt>
    0x259b80e: mov    rdi,rbx
    0x259b811: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259b770";
}
// XP2 pending 0x259b820
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259b820: xor    eax,eax
    0x259b822: cmp    QWORD PTR [rsi],0x0
    0x259b826: sete   al
    0x259b829: lea    eax,[rax+rax*4]
    0x259b82c: ret
    */
    throw "TODO: reconstruct 0x259b820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>
// XP2 pending 0x24dcbe0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::EffectFactory() {
    /* XP2 assembly
    0x24dcbe0: push   r14
    0x24dcbe2: push   rbx
    0x24dcbe3: push   rax
    0x24dcbe4: mov    rbx,rdi
    0x24dcbe7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dcbec: mov    rax,QWORD PTR [rip+0x1640675]        # 3b1d268 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>+0x99e40>
    0x24dcbf3: add    rax,0x10
    0x24dcbf7: mov    QWORD PTR [rbx],rax
    0x24dcbfa: lea    rdi,[rip+0x9bdcee]        # 2e9a8ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51bf>
    0x24dcc01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dcc06: mov    DWORD PTR [rbx+0x8],eax
    0x24dcc09: add    rsp,0x8
    0x24dcc0d: pop    rbx
    0x24dcc0e: pop    r14
    0x24dcc10: ret
    0x24dcc11: mov    r14,rax
    0x24dcc14: mov    rdi,rbx
    0x24dcc17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dcc1c: mov    rdi,r14
    0x24dcc1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dcbe0";
}
// XP2 pending 0x24dcd00
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::~EffectFactory() {
    /* XP2 assembly
    0x24dcd00: push   rbx
    0x24dcd01: mov    rbx,rdi
    0x24dcd04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dcd09: mov    rdi,rbx
    0x24dcd0c: pop    rbx
    0x24dcd0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dcd00";
}
// XP2 pending 0x24dcd20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::GetTypeId() const {
    /* XP2 assembly
    0x24dcd20: mov    eax,DWORD PTR [rdi+0x8]
    0x24dcd23: ret
    */
    throw "TODO: reconstruct 0x24dcd20";
}
// XP2 pending 0x24dcd30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::GetTypeName() const {
    /* XP2 assembly
    0x24dcd30: lea    rax,[rip+0x9bdbb8]        # 2e9a8ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51bf>
    0x24dcd37: ret
    */
    throw "TODO: reconstruct 0x24dcd30";
}
// XP2 pending 0x24dcd40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dcd40: ret
    */
    throw "TODO: reconstruct 0x24dcd40";
}
// XP2 pending 0x24dcd50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dcd50: mov    al,0x1
    0x24dcd52: ret
    */
    throw "TODO: reconstruct 0x24dcd50";
}
// XP2 pending 0x24dcd60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dcd60: push   r15
    0x24dcd62: push   r14
    0x24dcd64: push   rbx
    0x24dcd65: sub    rsp,0x20
    0x24dcd69: mov    r14,rdx
    0x24dcd6c: mov    r15,rdi
    0x24dcd6f: lea    rbx,[rsp+0x8]
    0x24dcd74: mov    rdi,rbx
    0x24dcd77: call   1f24420 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>::Allocator()@plt>
    0x24dcd7c: lea    rdi,[rsp+0x10]
    0x24dcd81: mov    rsi,rbx
    0x24dcd84: call   1f16990 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyEspionage> std::__1::shared_ptr<GameEffects::Effects::DiplomacyEspionage>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> const&)@plt>
    0x24dcd89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dcd8e: test   rdi,rdi
    0x24dcd91: je     24dcdba
    0x24dcd93: mov    rsi,r14
    0x24dcd96: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dcd9b: test   al,al
    0x24dcd9d: je     24dcdba
    0x24dcd9f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dcda4: mov    QWORD PTR [r15],rax
    0x24dcda7: mov    rax,QWORD PTR [rsp+0x18]
    0x24dcdac: mov    QWORD PTR [r15+0x8],rax
    0x24dcdb0: xorps  xmm0,xmm0
    0x24dcdb3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dcdb8: jmp    24dcdc1
    0x24dcdba: xorps  xmm0,xmm0
    0x24dcdbd: movups XMMWORD PTR [r15],xmm0
    0x24dcdc1: lea    rdi,[rsp+0x10]
    0x24dcdc6: call   1e85ee0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyEspionage>::~shared_ptr()@plt>
    0x24dcdcb: lea    rdi,[rsp+0x8]
    0x24dcdd0: call   1e91a60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>::~Allocator()@plt>
    0x24dcdd5: mov    rax,r15
    0x24dcdd8: add    rsp,0x20
    0x24dcddc: pop    rbx
    0x24dcddd: pop    r14
    0x24dcddf: pop    r15
    0x24dcde1: ret
    0x24dcde2: mov    rbx,rax
    0x24dcde5: lea    rdi,[rsp+0x10]
    0x24dcdea: call   1e85ee0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyEspionage>::~shared_ptr()@plt>
    0x24dcdef: jmp    24dcdf4
    0x24dcdf1: mov    rbx,rax
    0x24dcdf4: lea    rdi,[rsp+0x8]
    0x24dcdf9: call   1e91a60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>::~Allocator()@plt>
    0x24dcdfe: mov    rdi,rbx
    0x24dce01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dcd60";
}
// XP2 pending 0x24dce10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyEspionage>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dce10: xor    eax,eax
    0x24dce12: cmp    QWORD PTR [rsi],0x0
    0x24dce16: sete   al
    0x24dce19: lea    eax,[rax+rax*4]
    0x24dce1c: ret
    */
    throw "TODO: reconstruct 0x24dce10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>
// XP2 pending 0x24dd1a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::EffectFactory() {
    /* XP2 assembly
    0x24dd1a0: push   r14
    0x24dd1a2: push   rbx
    0x24dd1a3: push   rax
    0x24dd1a4: mov    rbx,rdi
    0x24dd1a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dd1ac: mov    rax,QWORD PTR [rip+0x163ea0d]        # 3b1bbc0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>+0x986d8>
    0x24dd1b3: add    rax,0x10
    0x24dd1b7: mov    QWORD PTR [rbx],rax
    0x24dd1ba: lea    rdi,[rip+0x9bd749]        # 2e9a90a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51da>
    0x24dd1c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dd1c6: mov    DWORD PTR [rbx+0x8],eax
    0x24dd1c9: add    rsp,0x8
    0x24dd1cd: pop    rbx
    0x24dd1ce: pop    r14
    0x24dd1d0: ret
    0x24dd1d1: mov    r14,rax
    0x24dd1d4: mov    rdi,rbx
    0x24dd1d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dd1dc: mov    rdi,r14
    0x24dd1df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dd1a0";
}
// XP2 pending 0x24dd2c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::~EffectFactory() {
    /* XP2 assembly
    0x24dd2c0: push   rbx
    0x24dd2c1: mov    rbx,rdi
    0x24dd2c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dd2c9: mov    rdi,rbx
    0x24dd2cc: pop    rbx
    0x24dd2cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dd2c0";
}
// XP2 pending 0x24dd2e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::GetTypeId() const {
    /* XP2 assembly
    0x24dd2e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24dd2e3: ret
    */
    throw "TODO: reconstruct 0x24dd2e0";
}
// XP2 pending 0x24dd2f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::GetTypeName() const {
    /* XP2 assembly
    0x24dd2f0: lea    rax,[rip+0x9bd613]        # 2e9a90a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51da>
    0x24dd2f7: ret
    */
    throw "TODO: reconstruct 0x24dd2f0";
}
// XP2 pending 0x24dd300
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dd300: ret
    */
    throw "TODO: reconstruct 0x24dd300";
}
// XP2 pending 0x24dd310
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dd310: mov    al,0x1
    0x24dd312: ret
    */
    throw "TODO: reconstruct 0x24dd310";
}
// XP2 pending 0x24dd320
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dd320: push   r15
    0x24dd322: push   r14
    0x24dd324: push   rbx
    0x24dd325: sub    rsp,0x20
    0x24dd329: mov    r14,rdx
    0x24dd32c: mov    r15,rdi
    0x24dd32f: lea    rbx,[rsp+0x8]
    0x24dd334: mov    rdi,rbx
    0x24dd337: call   1f56a20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>::Allocator()@plt>
    0x24dd33c: lea    rdi,[rsp+0x10]
    0x24dd341: mov    rsi,rbx
    0x24dd344: call   1e71090 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyForceIncursion> std::__1::shared_ptr<GameEffects::Effects::DiplomacyForceIncursion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> const&)@plt>
    0x24dd349: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dd34e: test   rdi,rdi
    0x24dd351: je     24dd37a
    0x24dd353: mov    rsi,r14
    0x24dd356: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dd35b: test   al,al
    0x24dd35d: je     24dd37a
    0x24dd35f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dd364: mov    QWORD PTR [r15],rax
    0x24dd367: mov    rax,QWORD PTR [rsp+0x18]
    0x24dd36c: mov    QWORD PTR [r15+0x8],rax
    0x24dd370: xorps  xmm0,xmm0
    0x24dd373: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dd378: jmp    24dd381
    0x24dd37a: xorps  xmm0,xmm0
    0x24dd37d: movups XMMWORD PTR [r15],xmm0
    0x24dd381: lea    rdi,[rsp+0x10]
    0x24dd386: call   1ea8230 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyForceIncursion>::~shared_ptr()@plt>
    0x24dd38b: lea    rdi,[rsp+0x8]
    0x24dd390: call   1f88840 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>::~Allocator()@plt>
    0x24dd395: mov    rax,r15
    0x24dd398: add    rsp,0x20
    0x24dd39c: pop    rbx
    0x24dd39d: pop    r14
    0x24dd39f: pop    r15
    0x24dd3a1: ret
    0x24dd3a2: mov    rbx,rax
    0x24dd3a5: lea    rdi,[rsp+0x10]
    0x24dd3aa: call   1ea8230 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyForceIncursion>::~shared_ptr()@plt>
    0x24dd3af: jmp    24dd3b4
    0x24dd3b1: mov    rbx,rax
    0x24dd3b4: lea    rdi,[rsp+0x8]
    0x24dd3b9: call   1f88840 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>::~Allocator()@plt>
    0x24dd3be: mov    rdi,rbx
    0x24dd3c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dd320";
}
// XP2 pending 0x24dd3d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyForceIncursion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dd3d0: xor    eax,eax
    0x24dd3d2: cmp    QWORD PTR [rsi],0x0
    0x24dd3d6: sete   al
    0x24dd3d9: lea    eax,[rax+rax*4]
    0x24dd3dc: ret
    */
    throw "TODO: reconstruct 0x24dd3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>
// XP2 pending 0x24dd770
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::EffectFactory() {
    /* XP2 assembly
    0x24dd770: push   r14
    0x24dd772: push   rbx
    0x24dd773: push   rax
    0x24dd774: mov    rbx,rdi
    0x24dd777: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dd77c: mov    rax,QWORD PTR [rip+0x1629a75]        # 3b071f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>+0x83c50>
    0x24dd783: add    rax,0x10
    0x24dd787: mov    QWORD PTR [rbx],rax
    0x24dd78a: lea    rdi,[rip+0x9bd19a]        # 2e9a92b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51fb>
    0x24dd791: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dd796: mov    DWORD PTR [rbx+0x8],eax
    0x24dd799: add    rsp,0x8
    0x24dd79d: pop    rbx
    0x24dd79e: pop    r14
    0x24dd7a0: ret
    0x24dd7a1: mov    r14,rax
    0x24dd7a4: mov    rdi,rbx
    0x24dd7a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dd7ac: mov    rdi,r14
    0x24dd7af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dd770";
}
// XP2 pending 0x24dd890
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::~EffectFactory() {
    /* XP2 assembly
    0x24dd890: push   rbx
    0x24dd891: mov    rbx,rdi
    0x24dd894: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dd899: mov    rdi,rbx
    0x24dd89c: pop    rbx
    0x24dd89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dd890";
}
// XP2 pending 0x24dd8b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::GetTypeId() const {
    /* XP2 assembly
    0x24dd8b0: mov    eax,DWORD PTR [rdi+0x8]
    0x24dd8b3: ret
    */
    throw "TODO: reconstruct 0x24dd8b0";
}
// XP2 pending 0x24dd8c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::GetTypeName() const {
    /* XP2 assembly
    0x24dd8c0: lea    rax,[rip+0x9bd064]        # 2e9a92b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51fb>
    0x24dd8c7: ret
    */
    throw "TODO: reconstruct 0x24dd8c0";
}
// XP2 pending 0x24dd8d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dd8d0: ret
    */
    throw "TODO: reconstruct 0x24dd8d0";
}
// XP2 pending 0x24dd8e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dd8e0: mov    al,0x1
    0x24dd8e2: ret
    */
    throw "TODO: reconstruct 0x24dd8e0";
}
// XP2 pending 0x24dd8f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dd8f0: push   r15
    0x24dd8f2: push   r14
    0x24dd8f4: push   rbx
    0x24dd8f5: sub    rsp,0x20
    0x24dd8f9: mov    r14,rdx
    0x24dd8fc: mov    r15,rdi
    0x24dd8ff: lea    rbx,[rsp+0x8]
    0x24dd904: mov    rdi,rbx
    0x24dd907: call   1f50a40 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>::Allocator()@plt>
    0x24dd90c: lea    rdi,[rsp+0x10]
    0x24dd911: mov    rsi,rbx
    0x24dd914: call   1e54540 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyGovernments> std::__1::shared_ptr<GameEffects::Effects::DiplomacyGovernments>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> const&)@plt>
    0x24dd919: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dd91e: test   rdi,rdi
    0x24dd921: je     24dd94a
    0x24dd923: mov    rsi,r14
    0x24dd926: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dd92b: test   al,al
    0x24dd92d: je     24dd94a
    0x24dd92f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dd934: mov    QWORD PTR [r15],rax
    0x24dd937: mov    rax,QWORD PTR [rsp+0x18]
    0x24dd93c: mov    QWORD PTR [r15+0x8],rax
    0x24dd940: xorps  xmm0,xmm0
    0x24dd943: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dd948: jmp    24dd951
    0x24dd94a: xorps  xmm0,xmm0
    0x24dd94d: movups XMMWORD PTR [r15],xmm0
    0x24dd951: lea    rdi,[rsp+0x10]
    0x24dd956: call   1fa09b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyGovernments>::~shared_ptr()@plt>
    0x24dd95b: lea    rdi,[rsp+0x8]
    0x24dd960: call   1e2c280 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>::~Allocator()@plt>
    0x24dd965: mov    rax,r15
    0x24dd968: add    rsp,0x20
    0x24dd96c: pop    rbx
    0x24dd96d: pop    r14
    0x24dd96f: pop    r15
    0x24dd971: ret
    0x24dd972: mov    rbx,rax
    0x24dd975: lea    rdi,[rsp+0x10]
    0x24dd97a: call   1fa09b0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyGovernments>::~shared_ptr()@plt>
    0x24dd97f: jmp    24dd984
    0x24dd981: mov    rbx,rax
    0x24dd984: lea    rdi,[rsp+0x8]
    0x24dd989: call   1e2c280 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>::~Allocator()@plt>
    0x24dd98e: mov    rdi,rbx
    0x24dd991: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dd8f0";
}
// XP2 pending 0x24dd9a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyGovernments>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dd9a0: xor    eax,eax
    0x24dd9a2: cmp    QWORD PTR [rsi],0x0
    0x24dd9a6: sete   al
    0x24dd9a9: lea    eax,[rax+rax*4]
    0x24dd9ac: ret
    */
    throw "TODO: reconstruct 0x24dd9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>
// XP2 pending 0x259cd20
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::EffectFactory() {
    /* XP2 assembly
    0x259cd20: push   r14
    0x259cd22: push   rbx
    0x259cd23: push   rax
    0x259cd24: mov    rbx,rdi
    0x259cd27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259cd2c: mov    rax,QWORD PTR [rip+0x15805b5]        # 3b1d2e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>+0x86100>
    0x259cd33: add    rax,0x10
    0x259cd37: mov    QWORD PTR [rbx],rax
    0x259cd3a: lea    rdi,[rip+0x902614]        # 2e9f355 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c25>
    0x259cd41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259cd46: mov    DWORD PTR [rbx+0x8],eax
    0x259cd49: add    rsp,0x8
    0x259cd4d: pop    rbx
    0x259cd4e: pop    r14
    0x259cd50: ret
    0x259cd51: mov    r14,rax
    0x259cd54: mov    rdi,rbx
    0x259cd57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259cd5c: mov    rdi,r14
    0x259cd5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259cd20";
}
// XP2 pending 0x259ce40
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::~EffectFactory() {
    /* XP2 assembly
    0x259ce40: push   rbx
    0x259ce41: mov    rbx,rdi
    0x259ce44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259ce49: mov    rdi,rbx
    0x259ce4c: pop    rbx
    0x259ce4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259ce40";
}
// XP2 pending 0x259ce60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::GetTypeId() const {
    /* XP2 assembly
    0x259ce60: mov    eax,DWORD PTR [rdi+0x8]
    0x259ce63: ret
    */
    throw "TODO: reconstruct 0x259ce60";
}
// XP2 pending 0x259ce70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::GetTypeName() const {
    /* XP2 assembly
    0x259ce70: lea    rax,[rip+0x9024de]        # 2e9f355 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c25>
    0x259ce77: ret
    */
    throw "TODO: reconstruct 0x259ce70";
}
// XP2 pending 0x259ce80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259ce80: ret
    */
    throw "TODO: reconstruct 0x259ce80";
}
// XP2 pending 0x259ce90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259ce90: mov    al,0x1
    0x259ce92: ret
    */
    throw "TODO: reconstruct 0x259ce90";
}
// XP2 pending 0x259cea0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259cea0: push   r15
    0x259cea2: push   r14
    0x259cea4: push   rbx
    0x259cea5: sub    rsp,0x20
    0x259cea9: mov    r14,rdx
    0x259ceac: mov    r15,rdi
    0x259ceaf: lea    rbx,[rsp+0x8]
    0x259ceb4: mov    rdi,rbx
    0x259ceb7: call   1f05930 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>::Allocator()@plt>
    0x259cebc: lea    rdi,[rsp+0x10]
    0x259cec1: mov    rsi,rbx
    0x259cec4: call   1e98350 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPledge> std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPledge>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> const&)@plt>
    0x259cec9: mov    rdi,QWORD PTR [rsp+0x10]
    0x259cece: test   rdi,rdi
    0x259ced1: je     259cefa
    0x259ced3: mov    rsi,r14
    0x259ced6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259cedb: test   al,al
    0x259cedd: je     259cefa
    0x259cedf: mov    rax,QWORD PTR [rsp+0x10]
    0x259cee4: mov    QWORD PTR [r15],rax
    0x259cee7: mov    rax,QWORD PTR [rsp+0x18]
    0x259ceec: mov    QWORD PTR [r15+0x8],rax
    0x259cef0: xorps  xmm0,xmm0
    0x259cef3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259cef8: jmp    259cf01
    0x259cefa: xorps  xmm0,xmm0
    0x259cefd: movups XMMWORD PTR [r15],xmm0
    0x259cf01: lea    rdi,[rsp+0x10]
    0x259cf06: call   1f0e230 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPledge>::~shared_ptr()@plt>
    0x259cf0b: lea    rdi,[rsp+0x8]
    0x259cf10: call   1f28ff0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>::~Allocator()@plt>
    0x259cf15: mov    rax,r15
    0x259cf18: add    rsp,0x20
    0x259cf1c: pop    rbx
    0x259cf1d: pop    r14
    0x259cf1f: pop    r15
    0x259cf21: ret
    0x259cf22: mov    rbx,rax
    0x259cf25: lea    rdi,[rsp+0x10]
    0x259cf2a: call   1f0e230 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPledge>::~shared_ptr()@plt>
    0x259cf2f: jmp    259cf34
    0x259cf31: mov    rbx,rax
    0x259cf34: lea    rdi,[rsp+0x8]
    0x259cf39: call   1f28ff0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>::~Allocator()@plt>
    0x259cf3e: mov    rdi,rbx
    0x259cf41: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259cea0";
}
// XP2 pending 0x259cf50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259cf50: xor    eax,eax
    0x259cf52: cmp    QWORD PTR [rsi],0x0
    0x259cf56: sete   al
    0x259cf59: lea    eax,[rax+rax*4]
    0x259cf5c: ret
    */
    throw "TODO: reconstruct 0x259cf50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>
// XP2 pending 0x24ddd40
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::EffectFactory() {
    /* XP2 assembly
    0x24ddd40: push   r14
    0x24ddd42: push   rbx
    0x24ddd43: push   rax
    0x24ddd44: mov    rbx,rdi
    0x24ddd47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ddd4c: mov    rax,QWORD PTR [rip+0x162c5d5]        # 3b0a328 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>+0x86cc0>
    0x24ddd53: add    rax,0x10
    0x24ddd57: mov    QWORD PTR [rbx],rax
    0x24ddd5a: lea    rdi,[rip+0x9bcbe7]        # 2e9a948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5218>
    0x24ddd61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ddd66: mov    DWORD PTR [rbx+0x8],eax
    0x24ddd69: add    rsp,0x8
    0x24ddd6d: pop    rbx
    0x24ddd6e: pop    r14
    0x24ddd70: ret
    0x24ddd71: mov    r14,rax
    0x24ddd74: mov    rdi,rbx
    0x24ddd77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ddd7c: mov    rdi,r14
    0x24ddd7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ddd40";
}
// XP2 pending 0x24dde60
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::~EffectFactory() {
    /* XP2 assembly
    0x24dde60: push   rbx
    0x24dde61: mov    rbx,rdi
    0x24dde64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dde69: mov    rdi,rbx
    0x24dde6c: pop    rbx
    0x24dde6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dde60";
}
// XP2 pending 0x24dde80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::GetTypeId() const {
    /* XP2 assembly
    0x24dde80: mov    eax,DWORD PTR [rdi+0x8]
    0x24dde83: ret
    */
    throw "TODO: reconstruct 0x24dde80";
}
// XP2 pending 0x24dde90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::GetTypeName() const {
    /* XP2 assembly
    0x24dde90: lea    rax,[rip+0x9bcab1]        # 2e9a948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5218>
    0x24dde97: ret
    */
    throw "TODO: reconstruct 0x24dde90";
}
// XP2 pending 0x24ddea0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ddea0: ret
    */
    throw "TODO: reconstruct 0x24ddea0";
}
// XP2 pending 0x24ddeb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ddeb0: mov    al,0x1
    0x24ddeb2: ret
    */
    throw "TODO: reconstruct 0x24ddeb0";
}
// XP2 pending 0x24ddec0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ddec0: push   r15
    0x24ddec2: push   r14
    0x24ddec4: push   rbx
    0x24ddec5: sub    rsp,0x20
    0x24ddec9: mov    r14,rdx
    0x24ddecc: mov    r15,rdi
    0x24ddecf: lea    rbx,[rsp+0x8]
    0x24dded4: mov    rdi,rbx
    0x24dded7: call   1e54720 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>::Allocator()@plt>
    0x24ddedc: lea    rdi,[rsp+0x10]
    0x24ddee1: mov    rsi,rbx
    0x24ddee4: call   1ef8300 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPromise> std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPromise>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> const&)@plt>
    0x24ddee9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ddeee: test   rdi,rdi
    0x24ddef1: je     24ddf1a
    0x24ddef3: mov    rsi,r14
    0x24ddef6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ddefb: test   al,al
    0x24ddefd: je     24ddf1a
    0x24ddeff: mov    rax,QWORD PTR [rsp+0x10]
    0x24ddf04: mov    QWORD PTR [r15],rax
    0x24ddf07: mov    rax,QWORD PTR [rsp+0x18]
    0x24ddf0c: mov    QWORD PTR [r15+0x8],rax
    0x24ddf10: xorps  xmm0,xmm0
    0x24ddf13: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ddf18: jmp    24ddf21
    0x24ddf1a: xorps  xmm0,xmm0
    0x24ddf1d: movups XMMWORD PTR [r15],xmm0
    0x24ddf21: lea    rdi,[rsp+0x10]
    0x24ddf26: call   1e9aa50 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPromise>::~shared_ptr()@plt>
    0x24ddf2b: lea    rdi,[rsp+0x8]
    0x24ddf30: call   1f53c70 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>::~Allocator()@plt>
    0x24ddf35: mov    rax,r15
    0x24ddf38: add    rsp,0x20
    0x24ddf3c: pop    rbx
    0x24ddf3d: pop    r14
    0x24ddf3f: pop    r15
    0x24ddf41: ret
    0x24ddf42: mov    rbx,rax
    0x24ddf45: lea    rdi,[rsp+0x10]
    0x24ddf4a: call   1e9aa50 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyKeptPromise>::~shared_ptr()@plt>
    0x24ddf4f: jmp    24ddf54
    0x24ddf51: mov    rbx,rax
    0x24ddf54: lea    rdi,[rsp+0x8]
    0x24ddf59: call   1f53c70 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>::~Allocator()@plt>
    0x24ddf5e: mov    rdi,rbx
    0x24ddf61: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ddec0";
}
// XP2 pending 0x24ddf70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ddf70: xor    eax,eax
    0x24ddf72: cmp    QWORD PTR [rsi],0x0
    0x24ddf76: sete   al
    0x24ddf79: lea    eax,[rax+rax*4]
    0x24ddf7c: ret
    */
    throw "TODO: reconstruct 0x24ddf70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>
// XP2 pending 0x261bf20
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::EffectFactory() {
    /* XP2 assembly
    0x261bf20: push   r14
    0x261bf22: push   rbx
    0x261bf23: push   rax
    0x261bf24: mov    rbx,rdi
    0x261bf27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261bf2c: mov    rax,QWORD PTR [rip+0x1502bf5]        # 3b1eb28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>+0x79830>
    0x261bf33: add    rax,0x10
    0x261bf37: mov    QWORD PTR [rbx],rax
    0x261bf3a: lea    rdi,[rip+0x8884b1]        # 2ea43f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xecc2>
    0x261bf41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261bf46: mov    DWORD PTR [rbx+0x8],eax
    0x261bf49: add    rsp,0x8
    0x261bf4d: pop    rbx
    0x261bf4e: pop    r14
    0x261bf50: ret
    0x261bf51: mov    r14,rax
    0x261bf54: mov    rdi,rbx
    0x261bf57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261bf5c: mov    rdi,r14
    0x261bf5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261bf20";
}
// XP2 pending 0x261c040
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::~EffectFactory() {
    /* XP2 assembly
    0x261c040: push   rbx
    0x261c041: mov    rbx,rdi
    0x261c044: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261c049: mov    rdi,rbx
    0x261c04c: pop    rbx
    0x261c04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261c040";
}
// XP2 pending 0x261c060
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::GetTypeId() const {
    /* XP2 assembly
    0x261c060: mov    eax,DWORD PTR [rdi+0x8]
    0x261c063: ret
    */
    throw "TODO: reconstruct 0x261c060";
}
// XP2 pending 0x261c070
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::GetTypeName() const {
    /* XP2 assembly
    0x261c070: lea    rax,[rip+0x88837b]        # 2ea43f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xecc2>
    0x261c077: ret
    */
    throw "TODO: reconstruct 0x261c070";
}
// XP2 pending 0x261c080
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261c080: ret
    */
    throw "TODO: reconstruct 0x261c080";
}
// XP2 pending 0x261c090
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261c090: mov    al,0x1
    0x261c092: ret
    */
    throw "TODO: reconstruct 0x261c090";
}
// XP2 pending 0x261c0a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261c0a0: push   r15
    0x261c0a2: push   r14
    0x261c0a4: push   rbx
    0x261c0a5: sub    rsp,0x20
    0x261c0a9: mov    r14,rdx
    0x261c0ac: mov    r15,rdi
    0x261c0af: lea    rbx,[rsp+0x8]
    0x261c0b4: mov    rdi,rbx
    0x261c0b7: call   1e31080 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::Allocator()@plt>
    0x261c0bc: lea    rdi,[rsp+0x10]
    0x261c0c1: mov    rsi,rbx
    0x261c0c4: call   1f95570 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNewWarmonger> std::__1::shared_ptr<GameEffects::Effects::DiplomacyNewWarmonger>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> const&)@plt>
    0x261c0c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x261c0ce: test   rdi,rdi
    0x261c0d1: je     261c0fa
    0x261c0d3: mov    rsi,r14
    0x261c0d6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261c0db: test   al,al
    0x261c0dd: je     261c0fa
    0x261c0df: mov    rax,QWORD PTR [rsp+0x10]
    0x261c0e4: mov    QWORD PTR [r15],rax
    0x261c0e7: mov    rax,QWORD PTR [rsp+0x18]
    0x261c0ec: mov    QWORD PTR [r15+0x8],rax
    0x261c0f0: xorps  xmm0,xmm0
    0x261c0f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261c0f8: jmp    261c101
    0x261c0fa: xorps  xmm0,xmm0
    0x261c0fd: movups XMMWORD PTR [r15],xmm0
    0x261c101: lea    rdi,[rsp+0x10]
    0x261c106: call   1e6a4a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNewWarmonger>::~shared_ptr()@plt>
    0x261c10b: lea    rdi,[rsp+0x8]
    0x261c110: call   1e4f210 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::~Allocator()@plt>
    0x261c115: mov    rax,r15
    0x261c118: add    rsp,0x20
    0x261c11c: pop    rbx
    0x261c11d: pop    r14
    0x261c11f: pop    r15
    0x261c121: ret
    0x261c122: mov    rbx,rax
    0x261c125: lea    rdi,[rsp+0x10]
    0x261c12a: call   1e6a4a0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNewWarmonger>::~shared_ptr()@plt>
    0x261c12f: jmp    261c134
    0x261c131: mov    rbx,rax
    0x261c134: lea    rdi,[rsp+0x8]
    0x261c139: call   1e4f210 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::~Allocator()@plt>
    0x261c13e: mov    rdi,rbx
    0x261c141: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261c0a0";
}
// XP2 pending 0x261c150
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261c150: xor    eax,eax
    0x261c152: cmp    QWORD PTR [rsi],0x0
    0x261c156: sete   al
    0x261c159: lea    eax,[rax+rax*4]
    0x261c15c: ret
    */
    throw "TODO: reconstruct 0x261c150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>
// XP2 pending 0x259d2e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::EffectFactory() {
    /* XP2 assembly
    0x259d2e0: push   r14
    0x259d2e2: push   rbx
    0x259d2e3: push   rax
    0x259d2e4: mov    rbx,rdi
    0x259d2e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259d2ec: mov    rax,QWORD PTR [rip+0x157246d]        # 3b0f760 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>+0x784b8>
    0x259d2f3: add    rax,0x10
    0x259d2f7: mov    QWORD PTR [rbx],rax
    0x259d2fa: lea    rdi,[rip+0x902087]        # 2e9f388 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c58>
    0x259d301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259d306: mov    DWORD PTR [rbx+0x8],eax
    0x259d309: add    rsp,0x8
    0x259d30d: pop    rbx
    0x259d30e: pop    r14
    0x259d310: ret
    0x259d311: mov    r14,rax
    0x259d314: mov    rdi,rbx
    0x259d317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259d31c: mov    rdi,r14
    0x259d31f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259d2e0";
}
// XP2 pending 0x259d400
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::~EffectFactory() {
    /* XP2 assembly
    0x259d400: push   rbx
    0x259d401: mov    rbx,rdi
    0x259d404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259d409: mov    rdi,rbx
    0x259d40c: pop    rbx
    0x259d40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259d400";
}
// XP2 pending 0x259d420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::GetTypeId() const {
    /* XP2 assembly
    0x259d420: mov    eax,DWORD PTR [rdi+0x8]
    0x259d423: ret
    */
    throw "TODO: reconstruct 0x259d420";
}
// XP2 pending 0x259d430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::GetTypeName() const {
    /* XP2 assembly
    0x259d430: lea    rax,[rip+0x901f51]        # 2e9f388 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c58>
    0x259d437: ret
    */
    throw "TODO: reconstruct 0x259d430";
}
// XP2 pending 0x259d440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259d440: ret
    */
    throw "TODO: reconstruct 0x259d440";
}
// XP2 pending 0x259d450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259d450: mov    al,0x1
    0x259d452: ret
    */
    throw "TODO: reconstruct 0x259d450";
}
// XP2 pending 0x259d460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259d460: push   r15
    0x259d462: push   r14
    0x259d464: push   rbx
    0x259d465: sub    rsp,0x20
    0x259d469: mov    r14,rdx
    0x259d46c: mov    r15,rdi
    0x259d46f: lea    rbx,[rsp+0x8]
    0x259d474: mov    rdi,rbx
    0x259d477: call   1dfedb0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>::Allocator()@plt>
    0x259d47c: lea    rdi,[rsp+0x10]
    0x259d481: mov    rsi,rbx
    0x259d484: call   1ec0630 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPledge> std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPledge>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> const&)@plt>
    0x259d489: mov    rdi,QWORD PTR [rsp+0x10]
    0x259d48e: test   rdi,rdi
    0x259d491: je     259d4ba
    0x259d493: mov    rsi,r14
    0x259d496: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259d49b: test   al,al
    0x259d49d: je     259d4ba
    0x259d49f: mov    rax,QWORD PTR [rsp+0x10]
    0x259d4a4: mov    QWORD PTR [r15],rax
    0x259d4a7: mov    rax,QWORD PTR [rsp+0x18]
    0x259d4ac: mov    QWORD PTR [r15+0x8],rax
    0x259d4b0: xorps  xmm0,xmm0
    0x259d4b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259d4b8: jmp    259d4c1
    0x259d4ba: xorps  xmm0,xmm0
    0x259d4bd: movups XMMWORD PTR [r15],xmm0
    0x259d4c1: lea    rdi,[rsp+0x10]
    0x259d4c6: call   1e10950 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPledge>::~shared_ptr()@plt>
    0x259d4cb: lea    rdi,[rsp+0x8]
    0x259d4d0: call   1f61ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>::~Allocator()@plt>
    0x259d4d5: mov    rax,r15
    0x259d4d8: add    rsp,0x20
    0x259d4dc: pop    rbx
    0x259d4dd: pop    r14
    0x259d4df: pop    r15
    0x259d4e1: ret
    0x259d4e2: mov    rbx,rax
    0x259d4e5: lea    rdi,[rsp+0x10]
    0x259d4ea: call   1e10950 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPledge>::~shared_ptr()@plt>
    0x259d4ef: jmp    259d4f4
    0x259d4f1: mov    rbx,rax
    0x259d4f4: lea    rdi,[rsp+0x8]
    0x259d4f9: call   1f61ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>::~Allocator()@plt>
    0x259d4fe: mov    rdi,rbx
    0x259d501: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259d460";
}
// XP2 pending 0x259d510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259d510: xor    eax,eax
    0x259d512: cmp    QWORD PTR [rsi],0x0
    0x259d516: sete   al
    0x259d519: lea    eax,[rax+rax*4]
    0x259d51c: ret
    */
    throw "TODO: reconstruct 0x259d510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>
// XP2 pending 0x24de300
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::EffectFactory() {
    /* XP2 assembly
    0x24de300: push   r14
    0x24de302: push   rbx
    0x24de303: push   rax
    0x24de304: mov    rbx,rdi
    0x24de307: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24de30c: mov    rax,QWORD PTR [rip+0x163b925]        # 3b19c38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>+0x96510>
    0x24de313: add    rax,0x10
    0x24de317: mov    QWORD PTR [rbx],rax
    0x24de31a: lea    rdi,[rip+0x9bc65c]        # 2e9a97d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x524d>
    0x24de321: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24de326: mov    DWORD PTR [rbx+0x8],eax
    0x24de329: add    rsp,0x8
    0x24de32d: pop    rbx
    0x24de32e: pop    r14
    0x24de330: ret
    0x24de331: mov    r14,rax
    0x24de334: mov    rdi,rbx
    0x24de337: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24de33c: mov    rdi,r14
    0x24de33f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24de300";
}
// XP2 pending 0x24de420
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::~EffectFactory() {
    /* XP2 assembly
    0x24de420: push   rbx
    0x24de421: mov    rbx,rdi
    0x24de424: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24de429: mov    rdi,rbx
    0x24de42c: pop    rbx
    0x24de42d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24de420";
}
// XP2 pending 0x24de440
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::GetTypeId() const {
    /* XP2 assembly
    0x24de440: mov    eax,DWORD PTR [rdi+0x8]
    0x24de443: ret
    */
    throw "TODO: reconstruct 0x24de440";
}
// XP2 pending 0x24de450
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::GetTypeName() const {
    /* XP2 assembly
    0x24de450: lea    rax,[rip+0x9bc526]        # 2e9a97d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x524d>
    0x24de457: ret
    */
    throw "TODO: reconstruct 0x24de450";
}
// XP2 pending 0x24de460
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24de460: ret
    */
    throw "TODO: reconstruct 0x24de460";
}
// XP2 pending 0x24de470
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24de470: mov    al,0x1
    0x24de472: ret
    */
    throw "TODO: reconstruct 0x24de470";
}
// XP2 pending 0x24de480
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24de480: push   r15
    0x24de482: push   r14
    0x24de484: push   rbx
    0x24de485: sub    rsp,0x20
    0x24de489: mov    r14,rdx
    0x24de48c: mov    r15,rdi
    0x24de48f: lea    rbx,[rsp+0x8]
    0x24de494: mov    rdi,rbx
    0x24de497: call   1f6d4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>::Allocator()@plt>
    0x24de49c: lea    rdi,[rsp+0x10]
    0x24de4a1: mov    rsi,rbx
    0x24de4a4: call   1efdfc0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPromise> std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPromise>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> const&)@plt>
    0x24de4a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24de4ae: test   rdi,rdi
    0x24de4b1: je     24de4da
    0x24de4b3: mov    rsi,r14
    0x24de4b6: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24de4bb: test   al,al
    0x24de4bd: je     24de4da
    0x24de4bf: mov    rax,QWORD PTR [rsp+0x10]
    0x24de4c4: mov    QWORD PTR [r15],rax
    0x24de4c7: mov    rax,QWORD PTR [rsp+0x18]
    0x24de4cc: mov    QWORD PTR [r15+0x8],rax
    0x24de4d0: xorps  xmm0,xmm0
    0x24de4d3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24de4d8: jmp    24de4e1
    0x24de4da: xorps  xmm0,xmm0
    0x24de4dd: movups XMMWORD PTR [r15],xmm0
    0x24de4e1: lea    rdi,[rsp+0x10]
    0x24de4e6: call   1e13190 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPromise>::~shared_ptr()@plt>
    0x24de4eb: lea    rdi,[rsp+0x8]
    0x24de4f0: call   1e6e7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>::~Allocator()@plt>
    0x24de4f5: mov    rax,r15
    0x24de4f8: add    rsp,0x20
    0x24de4fc: pop    rbx
    0x24de4fd: pop    r14
    0x24de4ff: pop    r15
    0x24de501: ret
    0x24de502: mov    rbx,rax
    0x24de505: lea    rdi,[rsp+0x10]
    0x24de50a: call   1e13190 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyNoPromise>::~shared_ptr()@plt>
    0x24de50f: jmp    24de514
    0x24de511: mov    rbx,rax
    0x24de514: lea    rdi,[rsp+0x8]
    0x24de519: call   1e6e7f0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>::~Allocator()@plt>
    0x24de51e: mov    rdi,rbx
    0x24de521: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24de480";
}
// XP2 pending 0x24de530
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24de530: xor    eax,eax
    0x24de532: cmp    QWORD PTR [rsi],0x0
    0x24de536: sete   al
    0x24de539: lea    eax,[rax+rax*4]
    0x24de53c: ret
    */
    throw "TODO: reconstruct 0x24de530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>
// XP2 pending 0x24de8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::EffectFactory() {
    /* XP2 assembly
    0x24de8c0: push   r14
    0x24de8c2: push   rbx
    0x24de8c3: push   rax
    0x24de8c4: mov    rbx,rdi
    0x24de8c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24de8cc: mov    rax,QWORD PTR [rip+0x162dad5]        # 3b0c3a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>+0x88bc0>
    0x24de8d3: add    rax,0x10
    0x24de8d7: mov    QWORD PTR [rbx],rax
    0x24de8da: lea    rdi,[rip+0x9bc0b8]        # 2e9a999 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5269>
    0x24de8e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24de8e6: mov    DWORD PTR [rbx+0x8],eax
    0x24de8e9: add    rsp,0x8
    0x24de8ed: pop    rbx
    0x24de8ee: pop    r14
    0x24de8f0: ret
    0x24de8f1: mov    r14,rax
    0x24de8f4: mov    rdi,rbx
    0x24de8f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24de8fc: mov    rdi,r14
    0x24de8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24de8c0";
}
// XP2 pending 0x24de9e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::~EffectFactory() {
    /* XP2 assembly
    0x24de9e0: push   rbx
    0x24de9e1: mov    rbx,rdi
    0x24de9e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24de9e9: mov    rdi,rbx
    0x24de9ec: pop    rbx
    0x24de9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24de9e0";
}
// XP2 pending 0x24dea00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::GetTypeId() const {
    /* XP2 assembly
    0x24dea00: mov    eax,DWORD PTR [rdi+0x8]
    0x24dea03: ret
    */
    throw "TODO: reconstruct 0x24dea00";
}
// XP2 pending 0x24dea10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::GetTypeName() const {
    /* XP2 assembly
    0x24dea10: lea    rax,[rip+0x9bbf82]        # 2e9a999 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5269>
    0x24dea17: ret
    */
    throw "TODO: reconstruct 0x24dea10";
}
// XP2 pending 0x24dea20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dea20: ret
    */
    throw "TODO: reconstruct 0x24dea20";
}
// XP2 pending 0x24dea30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dea30: mov    al,0x1
    0x24dea32: ret
    */
    throw "TODO: reconstruct 0x24dea30";
}
// XP2 pending 0x24dea40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dea40: push   r15
    0x24dea42: push   r14
    0x24dea44: push   rbx
    0x24dea45: sub    rsp,0x20
    0x24dea49: mov    r14,rdx
    0x24dea4c: mov    r15,rdi
    0x24dea4f: lea    rbx,[rsp+0x8]
    0x24dea54: mov    rdi,rbx
    0x24dea57: call   1eea480 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::Allocator()@plt>
    0x24dea5c: lea    rdi,[rsp+0x10]
    0x24dea61: mov    rsi,rbx
    0x24dea64: call   1f5dcc0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyOneSidedTrades> std::__1::shared_ptr<GameEffects::Effects::DiplomacyOneSidedTrades>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> const&)@plt>
    0x24dea69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dea6e: test   rdi,rdi
    0x24dea71: je     24dea9a
    0x24dea73: mov    rsi,r14
    0x24dea76: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dea7b: test   al,al
    0x24dea7d: je     24dea9a
    0x24dea7f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dea84: mov    QWORD PTR [r15],rax
    0x24dea87: mov    rax,QWORD PTR [rsp+0x18]
    0x24dea8c: mov    QWORD PTR [r15+0x8],rax
    0x24dea90: xorps  xmm0,xmm0
    0x24dea93: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dea98: jmp    24deaa1
    0x24dea9a: xorps  xmm0,xmm0
    0x24dea9d: movups XMMWORD PTR [r15],xmm0
    0x24deaa1: lea    rdi,[rsp+0x10]
    0x24deaa6: call   1e4eb70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyOneSidedTrades>::~shared_ptr()@plt>
    0x24deaab: lea    rdi,[rsp+0x8]
    0x24deab0: call   1f57c00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::~Allocator()@plt>
    0x24deab5: mov    rax,r15
    0x24deab8: add    rsp,0x20
    0x24deabc: pop    rbx
    0x24deabd: pop    r14
    0x24deabf: pop    r15
    0x24deac1: ret
    0x24deac2: mov    rbx,rax
    0x24deac5: lea    rdi,[rsp+0x10]
    0x24deaca: call   1e4eb70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyOneSidedTrades>::~shared_ptr()@plt>
    0x24deacf: jmp    24dead4
    0x24dead1: mov    rbx,rax
    0x24dead4: lea    rdi,[rsp+0x8]
    0x24dead9: call   1f57c00 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::~Allocator()@plt>
    0x24deade: mov    rdi,rbx
    0x24deae1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dea40";
}
// XP2 pending 0x24deaf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyOneSidedTrades>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24deaf0: xor    eax,eax
    0x24deaf2: cmp    QWORD PTR [rsi],0x0
    0x24deaf6: sete   al
    0x24deaf9: lea    eax,[rax+rax*4]
    0x24deafc: ret
    */
    throw "TODO: reconstruct 0x24deaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>
// XP2 pending 0x259d8a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::EffectFactory() {
    /* XP2 assembly
    0x259d8a0: push   r14
    0x259d8a2: push   rbx
    0x259d8a3: push   rax
    0x259d8a4: mov    rbx,rdi
    0x259d8a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259d8ac: mov    rax,QWORD PTR [rip+0x156b12d]        # 3b089e0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>+0x71678>
    0x259d8b3: add    rax,0x10
    0x259d8b7: mov    QWORD PTR [rbx],rax
    0x259d8ba: lea    rdi,[rip+0x901af3]        # 2e9f3b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c84>
    0x259d8c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259d8c6: mov    DWORD PTR [rbx+0x8],eax
    0x259d8c9: add    rsp,0x8
    0x259d8cd: pop    rbx
    0x259d8ce: pop    r14
    0x259d8d0: ret
    0x259d8d1: mov    r14,rax
    0x259d8d4: mov    rdi,rbx
    0x259d8d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259d8dc: mov    rdi,r14
    0x259d8df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259d8a0";
}
// XP2 pending 0x259d9c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::~EffectFactory() {
    /* XP2 assembly
    0x259d9c0: push   rbx
    0x259d9c1: mov    rbx,rdi
    0x259d9c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259d9c9: mov    rdi,rbx
    0x259d9cc: pop    rbx
    0x259d9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259d9c0";
}
// XP2 pending 0x259d9e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::GetTypeId() const {
    /* XP2 assembly
    0x259d9e0: mov    eax,DWORD PTR [rdi+0x8]
    0x259d9e3: ret
    */
    throw "TODO: reconstruct 0x259d9e0";
}
// XP2 pending 0x259d9f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::GetTypeName() const {
    /* XP2 assembly
    0x259d9f0: lea    rax,[rip+0x9019bd]        # 2e9f3b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c84>
    0x259d9f7: ret
    */
    throw "TODO: reconstruct 0x259d9f0";
}
// XP2 pending 0x259da00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259da00: ret
    */
    throw "TODO: reconstruct 0x259da00";
}
// XP2 pending 0x259da10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259da10: mov    al,0x1
    0x259da12: ret
    */
    throw "TODO: reconstruct 0x259da10";
}
// XP2 pending 0x259da20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259da20: push   r15
    0x259da22: push   r14
    0x259da24: push   rbx
    0x259da25: sub    rsp,0x20
    0x259da29: mov    r14,rdx
    0x259da2c: mov    r15,rdi
    0x259da2f: lea    rbx,[rsp+0x8]
    0x259da34: mov    rdi,rbx
    0x259da37: call   1f8ca80 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>::Allocator()@plt>
    0x259da3c: lea    rdi,[rsp+0x10]
    0x259da41: mov    rsi,rbx
    0x259da44: call   1f0f3c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyRandomEffect> std::__1::shared_ptr<GameEffects::Effects::DiplomacyRandomEffect>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> const&)@plt>
    0x259da49: mov    rdi,QWORD PTR [rsp+0x10]
    0x259da4e: test   rdi,rdi
    0x259da51: je     259da7a
    0x259da53: mov    rsi,r14
    0x259da56: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259da5b: test   al,al
    0x259da5d: je     259da7a
    0x259da5f: mov    rax,QWORD PTR [rsp+0x10]
    0x259da64: mov    QWORD PTR [r15],rax
    0x259da67: mov    rax,QWORD PTR [rsp+0x18]
    0x259da6c: mov    QWORD PTR [r15+0x8],rax
    0x259da70: xorps  xmm0,xmm0
    0x259da73: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259da78: jmp    259da81
    0x259da7a: xorps  xmm0,xmm0
    0x259da7d: movups XMMWORD PTR [r15],xmm0
    0x259da81: lea    rdi,[rsp+0x10]
    0x259da86: call   1f91d90 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyRandomEffect>::~shared_ptr()@plt>
    0x259da8b: lea    rdi,[rsp+0x8]
    0x259da90: call   1e16f20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>::~Allocator()@plt>
    0x259da95: mov    rax,r15
    0x259da98: add    rsp,0x20
    0x259da9c: pop    rbx
    0x259da9d: pop    r14
    0x259da9f: pop    r15
    0x259daa1: ret
    0x259daa2: mov    rbx,rax
    0x259daa5: lea    rdi,[rsp+0x10]
    0x259daaa: call   1f91d90 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyRandomEffect>::~shared_ptr()@plt>
    0x259daaf: jmp    259dab4
    0x259dab1: mov    rbx,rax
    0x259dab4: lea    rdi,[rsp+0x8]
    0x259dab9: call   1e16f20 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>::~Allocator()@plt>
    0x259dabe: mov    rdi,rbx
    0x259dac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259da20";
}
// XP2 pending 0x259dad0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259dad0: xor    eax,eax
    0x259dad2: cmp    QWORD PTR [rsi],0x0
    0x259dad6: sete   al
    0x259dad9: lea    eax,[rax+rax*4]
    0x259dadc: ret
    */
    throw "TODO: reconstruct 0x259dad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>
// XP2 pending 0x24dee80
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::EffectFactory() {
    /* XP2 assembly
    0x24dee80: push   r14
    0x24dee82: push   rbx
    0x24dee83: push   rax
    0x24dee84: mov    rbx,rdi
    0x24dee87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dee8c: mov    rax,QWORD PTR [rip+0x1641375]        # 3b20208 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>+0x9c960>
    0x24dee93: add    rax,0x10
    0x24dee97: mov    QWORD PTR [rbx],rax
    0x24dee9a: lea    rdi,[rip+0x9bbb35]        # 2e9a9d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52a6>
    0x24deea1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24deea6: mov    DWORD PTR [rbx+0x8],eax
    0x24deea9: add    rsp,0x8
    0x24deead: pop    rbx
    0x24deeae: pop    r14
    0x24deeb0: ret
    0x24deeb1: mov    r14,rax
    0x24deeb4: mov    rdi,rbx
    0x24deeb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24deebc: mov    rdi,r14
    0x24deebf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dee80";
}
// XP2 pending 0x24defa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::~EffectFactory() {
    /* XP2 assembly
    0x24defa0: push   rbx
    0x24defa1: mov    rbx,rdi
    0x24defa4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24defa9: mov    rdi,rbx
    0x24defac: pop    rbx
    0x24defad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24defa0";
}
// XP2 pending 0x24defc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::GetTypeId() const {
    /* XP2 assembly
    0x24defc0: mov    eax,DWORD PTR [rdi+0x8]
    0x24defc3: ret
    */
    throw "TODO: reconstruct 0x24defc0";
}
// XP2 pending 0x24defd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::GetTypeName() const {
    /* XP2 assembly
    0x24defd0: lea    rax,[rip+0x9bb9ff]        # 2e9a9d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52a6>
    0x24defd7: ret
    */
    throw "TODO: reconstruct 0x24defd0";
}
// XP2 pending 0x24defe0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24defe0: ret
    */
    throw "TODO: reconstruct 0x24defe0";
}
// XP2 pending 0x24deff0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24deff0: mov    al,0x1
    0x24deff2: ret
    */
    throw "TODO: reconstruct 0x24deff0";
}
// XP2 pending 0x24df000
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24df000: push   r15
    0x24df002: push   r14
    0x24df004: push   rbx
    0x24df005: sub    rsp,0x20
    0x24df009: mov    r14,rdx
    0x24df00c: mov    r15,rdi
    0x24df00f: lea    rbx,[rsp+0x8]
    0x24df014: mov    rdi,rbx
    0x24df017: call   1e3d890 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>::Allocator()@plt>
    0x24df01c: lea    rdi,[rsp+0x10]
    0x24df021: mov    rsi,rbx
    0x24df024: call   1f9ce30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySettledCities> std::__1::shared_ptr<GameEffects::Effects::DiplomacySettledCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> const&)@plt>
    0x24df029: mov    rdi,QWORD PTR [rsp+0x10]
    0x24df02e: test   rdi,rdi
    0x24df031: je     24df05a
    0x24df033: mov    rsi,r14
    0x24df036: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24df03b: test   al,al
    0x24df03d: je     24df05a
    0x24df03f: mov    rax,QWORD PTR [rsp+0x10]
    0x24df044: mov    QWORD PTR [r15],rax
    0x24df047: mov    rax,QWORD PTR [rsp+0x18]
    0x24df04c: mov    QWORD PTR [r15+0x8],rax
    0x24df050: xorps  xmm0,xmm0
    0x24df053: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24df058: jmp    24df061
    0x24df05a: xorps  xmm0,xmm0
    0x24df05d: movups XMMWORD PTR [r15],xmm0
    0x24df061: lea    rdi,[rsp+0x10]
    0x24df066: call   1f776d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySettledCities>::~shared_ptr()@plt>
    0x24df06b: lea    rdi,[rsp+0x8]
    0x24df070: call   1edd730 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>::~Allocator()@plt>
    0x24df075: mov    rax,r15
    0x24df078: add    rsp,0x20
    0x24df07c: pop    rbx
    0x24df07d: pop    r14
    0x24df07f: pop    r15
    0x24df081: ret
    0x24df082: mov    rbx,rax
    0x24df085: lea    rdi,[rsp+0x10]
    0x24df08a: call   1f776d0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySettledCities>::~shared_ptr()@plt>
    0x24df08f: jmp    24df094
    0x24df091: mov    rbx,rax
    0x24df094: lea    rdi,[rsp+0x8]
    0x24df099: call   1edd730 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>::~Allocator()@plt>
    0x24df09e: mov    rdi,rbx
    0x24df0a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24df000";
}
// XP2 pending 0x24df0b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySettledCities>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24df0b0: xor    eax,eax
    0x24df0b2: cmp    QWORD PTR [rsi],0x0
    0x24df0b6: sete   al
    0x24df0b9: lea    eax,[rax+rax*4]
    0x24df0bc: ret
    */
    throw "TODO: reconstruct 0x24df0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>
// XP2 pending 0x24df450
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::EffectFactory() {
    /* XP2 assembly
    0x24df450: push   r14
    0x24df452: push   rbx
    0x24df453: push   rax
    0x24df454: mov    rbx,rdi
    0x24df457: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24df45c: mov    rax,QWORD PTR [rip+0x162db25]        # 3b0cf88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>+0x89620>
    0x24df463: add    rax,0x10
    0x24df467: mov    QWORD PTR [rbx],rax
    0x24df46a: lea    rdi,[rip+0x9bb5b6]        # 2e9aa27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52f7>
    0x24df471: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24df476: mov    DWORD PTR [rbx+0x8],eax
    0x24df479: add    rsp,0x8
    0x24df47d: pop    rbx
    0x24df47e: pop    r14
    0x24df480: ret
    0x24df481: mov    r14,rax
    0x24df484: mov    rdi,rbx
    0x24df487: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24df48c: mov    rdi,r14
    0x24df48f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24df450";
}
// XP2 pending 0x24df570
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::~EffectFactory() {
    /* XP2 assembly
    0x24df570: push   rbx
    0x24df571: mov    rbx,rdi
    0x24df574: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24df579: mov    rdi,rbx
    0x24df57c: pop    rbx
    0x24df57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24df570";
}
// XP2 pending 0x24df590
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::GetTypeId() const {
    /* XP2 assembly
    0x24df590: mov    eax,DWORD PTR [rdi+0x8]
    0x24df593: ret
    */
    throw "TODO: reconstruct 0x24df590";
}
// XP2 pending 0x24df5a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::GetTypeName() const {
    /* XP2 assembly
    0x24df5a0: lea    rax,[rip+0x9bb480]        # 2e9aa27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52f7>
    0x24df5a7: ret
    */
    throw "TODO: reconstruct 0x24df5a0";
}
// XP2 pending 0x24df5b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24df5b0: ret
    */
    throw "TODO: reconstruct 0x24df5b0";
}
// XP2 pending 0x24df5c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24df5c0: mov    al,0x1
    0x24df5c2: ret
    */
    throw "TODO: reconstruct 0x24df5c0";
}
// XP2 pending 0x24df5d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24df5d0: push   r15
    0x24df5d2: push   r14
    0x24df5d4: push   rbx
    0x24df5d5: sub    rsp,0x20
    0x24df5d9: mov    r14,rdx
    0x24df5dc: mov    r15,rdi
    0x24df5df: lea    rbx,[rsp+0x8]
    0x24df5e4: mov    rdi,rbx
    0x24df5e7: call   1f58160 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>::Allocator()@plt>
    0x24df5ec: lea    rdi,[rsp+0x10]
    0x24df5f1: mov    rsi,rbx
    0x24df5f4: call   1e25af0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySimpleEffect> std::__1::shared_ptr<GameEffects::Effects::DiplomacySimpleEffect>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> const&)@plt>
    0x24df5f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24df5fe: test   rdi,rdi
    0x24df601: je     24df62a
    0x24df603: mov    rsi,r14
    0x24df606: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24df60b: test   al,al
    0x24df60d: je     24df62a
    0x24df60f: mov    rax,QWORD PTR [rsp+0x10]
    0x24df614: mov    QWORD PTR [r15],rax
    0x24df617: mov    rax,QWORD PTR [rsp+0x18]
    0x24df61c: mov    QWORD PTR [r15+0x8],rax
    0x24df620: xorps  xmm0,xmm0
    0x24df623: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24df628: jmp    24df631
    0x24df62a: xorps  xmm0,xmm0
    0x24df62d: movups XMMWORD PTR [r15],xmm0
    0x24df631: lea    rdi,[rsp+0x10]
    0x24df636: call   1f17f70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySimpleEffect>::~shared_ptr()@plt>
    0x24df63b: lea    rdi,[rsp+0x8]
    0x24df640: call   1f45520 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>::~Allocator()@plt>
    0x24df645: mov    rax,r15
    0x24df648: add    rsp,0x20
    0x24df64c: pop    rbx
    0x24df64d: pop    r14
    0x24df64f: pop    r15
    0x24df651: ret
    0x24df652: mov    rbx,rax
    0x24df655: lea    rdi,[rsp+0x10]
    0x24df65a: call   1f17f70 <std::__1::shared_ptr<GameEffects::Effects::DiplomacySimpleEffect>::~shared_ptr()@plt>
    0x24df65f: jmp    24df664
    0x24df661: mov    rbx,rax
    0x24df664: lea    rdi,[rsp+0x8]
    0x24df669: call   1f45520 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>::~Allocator()@plt>
    0x24df66e: mov    rdi,rbx
    0x24df671: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24df5d0";
}
// XP2 pending 0x24df680
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacySimpleEffect>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24df680: xor    eax,eax
    0x24df682: cmp    QWORD PTR [rsi],0x0
    0x24df686: sete   al
    0x24df689: lea    eax,[rax+rax*4]
    0x24df68c: ret
    */
    throw "TODO: reconstruct 0x24df680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>
// XP2 pending 0x261c4e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::EffectFactory() {
    /* XP2 assembly
    0x261c4e0: push   r14
    0x261c4e2: push   rbx
    0x261c4e3: push   rax
    0x261c4e4: mov    rbx,rdi
    0x261c4e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261c4ec: mov    rax,QWORD PTR [rip+0x14f9a2d]        # 3b15f20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>+0x70b68>
    0x261c4f3: add    rax,0x10
    0x261c4f7: mov    QWORD PTR [rbx],rax
    0x261c4fa: lea    rdi,[rip+0x887f2f]        # 2ea4430 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed00>
    0x261c501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261c506: mov    DWORD PTR [rbx+0x8],eax
    0x261c509: add    rsp,0x8
    0x261c50d: pop    rbx
    0x261c50e: pop    r14
    0x261c510: ret
    0x261c511: mov    r14,rax
    0x261c514: mov    rdi,rbx
    0x261c517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261c51c: mov    rdi,r14
    0x261c51f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261c4e0";
}
// XP2 pending 0x261c600
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::~EffectFactory() {
    /* XP2 assembly
    0x261c600: push   rbx
    0x261c601: mov    rbx,rdi
    0x261c604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261c609: mov    rdi,rbx
    0x261c60c: pop    rbx
    0x261c60d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261c600";
}
// XP2 pending 0x261c620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::GetTypeId() const {
    /* XP2 assembly
    0x261c620: mov    eax,DWORD PTR [rdi+0x8]
    0x261c623: ret
    */
    throw "TODO: reconstruct 0x261c620";
}
// XP2 pending 0x261c630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::GetTypeName() const {
    /* XP2 assembly
    0x261c630: lea    rax,[rip+0x887df9]        # 2ea4430 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed00>
    0x261c637: ret
    */
    throw "TODO: reconstruct 0x261c630";
}
// XP2 pending 0x261c640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261c640: ret
    */
    throw "TODO: reconstruct 0x261c640";
}
// XP2 pending 0x261c650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261c650: mov    al,0x1
    0x261c652: ret
    */
    throw "TODO: reconstruct 0x261c650";
}
// XP2 pending 0x261c660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261c660: push   r15
    0x261c662: push   r14
    0x261c664: push   rbx
    0x261c665: sub    rsp,0x20
    0x261c669: mov    r14,rdx
    0x261c66c: mov    r15,rdi
    0x261c66f: lea    rbx,[rsp+0x8]
    0x261c674: mov    rdi,rbx
    0x261c677: call   1f81120 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>::Allocator()@plt>
    0x261c67c: lea    rdi,[rsp+0x10]
    0x261c681: mov    rsi,rbx
    0x261c684: call   1f34e80 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTension> std::__1::shared_ptr<GameEffects::Effects::DiplomacyTension>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> const&)@plt>
    0x261c689: mov    rdi,QWORD PTR [rsp+0x10]
    0x261c68e: test   rdi,rdi
    0x261c691: je     261c6ba
    0x261c693: mov    rsi,r14
    0x261c696: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261c69b: test   al,al
    0x261c69d: je     261c6ba
    0x261c69f: mov    rax,QWORD PTR [rsp+0x10]
    0x261c6a4: mov    QWORD PTR [r15],rax
    0x261c6a7: mov    rax,QWORD PTR [rsp+0x18]
    0x261c6ac: mov    QWORD PTR [r15+0x8],rax
    0x261c6b0: xorps  xmm0,xmm0
    0x261c6b3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261c6b8: jmp    261c6c1
    0x261c6ba: xorps  xmm0,xmm0
    0x261c6bd: movups XMMWORD PTR [r15],xmm0
    0x261c6c1: lea    rdi,[rsp+0x10]
    0x261c6c6: call   1f2ff50 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTension>::~shared_ptr()@plt>
    0x261c6cb: lea    rdi,[rsp+0x8]
    0x261c6d0: call   1e90950 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>::~Allocator()@plt>
    0x261c6d5: mov    rax,r15
    0x261c6d8: add    rsp,0x20
    0x261c6dc: pop    rbx
    0x261c6dd: pop    r14
    0x261c6df: pop    r15
    0x261c6e1: ret
    0x261c6e2: mov    rbx,rax
    0x261c6e5: lea    rdi,[rsp+0x10]
    0x261c6ea: call   1f2ff50 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTension>::~shared_ptr()@plt>
    0x261c6ef: jmp    261c6f4
    0x261c6f1: mov    rbx,rax
    0x261c6f4: lea    rdi,[rsp+0x8]
    0x261c6f9: call   1e90950 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>::~Allocator()@plt>
    0x261c6fe: mov    rdi,rbx
    0x261c701: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261c660";
}
// XP2 pending 0x261c710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261c710: xor    eax,eax
    0x261c712: cmp    QWORD PTR [rsi],0x0
    0x261c716: sete   al
    0x261c719: lea    eax,[rax+rax*4]
    0x261c71c: ret
    */
    throw "TODO: reconstruct 0x261c710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>
// XP2 pending 0x24df9d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::EffectFactory() {
    /* XP2 assembly
    0x24df9d0: push   r14
    0x24df9d2: push   rbx
    0x24df9d3: push   rax
    0x24df9d4: mov    rbx,rdi
    0x24df9d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24df9dc: mov    rax,QWORD PTR [rip+0x162c9ad]        # 3b0c390 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>+0x88968>
    0x24df9e3: add    rax,0x10
    0x24df9e7: mov    QWORD PTR [rbx],rax
    0x24df9ea: lea    rdi,[rip+0x9bb31c]        # 2e9ad0d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x55dd>
    0x24df9f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24df9f6: mov    DWORD PTR [rbx+0x8],eax
    0x24df9f9: add    rsp,0x8
    0x24df9fd: pop    rbx
    0x24df9fe: pop    r14
    0x24dfa00: ret
    0x24dfa01: mov    r14,rax
    0x24dfa04: mov    rdi,rbx
    0x24dfa07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dfa0c: mov    rdi,r14
    0x24dfa0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24df9d0";
}
// XP2 pending 0x24dfaf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::~EffectFactory() {
    /* XP2 assembly
    0x24dfaf0: push   rbx
    0x24dfaf1: mov    rbx,rdi
    0x24dfaf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dfaf9: mov    rdi,rbx
    0x24dfafc: pop    rbx
    0x24dfafd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24dfaf0";
}
// XP2 pending 0x24dfb10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::GetTypeId() const {
    /* XP2 assembly
    0x24dfb10: mov    eax,DWORD PTR [rdi+0x8]
    0x24dfb13: ret
    */
    throw "TODO: reconstruct 0x24dfb10";
}
// XP2 pending 0x24dfb20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::GetTypeName() const {
    /* XP2 assembly
    0x24dfb20: lea    rax,[rip+0x9bb1e6]        # 2e9ad0d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x55dd>
    0x24dfb27: ret
    */
    throw "TODO: reconstruct 0x24dfb20";
}
// XP2 pending 0x24dfb30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24dfb30: ret
    */
    throw "TODO: reconstruct 0x24dfb30";
}
// XP2 pending 0x24dfb40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24dfb40: mov    al,0x1
    0x24dfb42: ret
    */
    throw "TODO: reconstruct 0x24dfb40";
}
// XP2 pending 0x24dfb50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24dfb50: push   r15
    0x24dfb52: push   r14
    0x24dfb54: push   rbx
    0x24dfb55: sub    rsp,0x20
    0x24dfb59: mov    r14,rdx
    0x24dfb5c: mov    r15,rdi
    0x24dfb5f: lea    rbx,[rsp+0x8]
    0x24dfb64: mov    rdi,rbx
    0x24dfb67: call   1f3d9e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::Allocator()@plt>
    0x24dfb6c: lea    rdi,[rsp+0x10]
    0x24dfb71: mov    rsi,rbx
    0x24dfb74: call   1fab730 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyEffects> std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyEffects>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> const&)@plt>
    0x24dfb79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24dfb7e: test   rdi,rdi
    0x24dfb81: je     24dfbaa
    0x24dfb83: mov    rsi,r14
    0x24dfb86: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24dfb8b: test   al,al
    0x24dfb8d: je     24dfbaa
    0x24dfb8f: mov    rax,QWORD PTR [rsp+0x10]
    0x24dfb94: mov    QWORD PTR [r15],rax
    0x24dfb97: mov    rax,QWORD PTR [rsp+0x18]
    0x24dfb9c: mov    QWORD PTR [r15+0x8],rax
    0x24dfba0: xorps  xmm0,xmm0
    0x24dfba3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24dfba8: jmp    24dfbb1
    0x24dfbaa: xorps  xmm0,xmm0
    0x24dfbad: movups XMMWORD PTR [r15],xmm0
    0x24dfbb1: lea    rdi,[rsp+0x10]
    0x24dfbb6: call   1edcb30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyEffects>::~shared_ptr()@plt>
    0x24dfbbb: lea    rdi,[rsp+0x8]
    0x24dfbc0: call   1f727b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::~Allocator()@plt>
    0x24dfbc5: mov    rax,r15
    0x24dfbc8: add    rsp,0x20
    0x24dfbcc: pop    rbx
    0x24dfbcd: pop    r14
    0x24dfbcf: pop    r15
    0x24dfbd1: ret
    0x24dfbd2: mov    rbx,rax
    0x24dfbd5: lea    rdi,[rsp+0x10]
    0x24dfbda: call   1edcb30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyEffects>::~shared_ptr()@plt>
    0x24dfbdf: jmp    24dfbe4
    0x24dfbe1: mov    rbx,rax
    0x24dfbe4: lea    rdi,[rsp+0x8]
    0x24dfbe9: call   1f727b0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::~Allocator()@plt>
    0x24dfbee: mov    rdi,rbx
    0x24dfbf1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dfb50";
}
// XP2 pending 0x24dfc00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyEffects>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24dfc00: xor    eax,eax
    0x24dfc02: cmp    QWORD PTR [rsi],0x0
    0x24dfc06: sete   al
    0x24dfc09: lea    eax,[rax+rax*4]
    0x24dfc0c: ret
    */
    throw "TODO: reconstruct 0x24dfc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>
// XP2 pending 0x261cab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::EffectFactory() {
    /* XP2 assembly
    0x261cab0: push   r14
    0x261cab2: push   rbx
    0x261cab3: push   rax
    0x261cab4: mov    rbx,rdi
    0x261cab7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261cabc: mov    rax,QWORD PTR [rip+0x14fdc95]        # 3b1a758 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>+0x752e0>
    0x261cac3: add    rax,0x10
    0x261cac7: mov    QWORD PTR [rbx],rax
    0x261caca: lea    rdi,[rip+0x887978]        # 2ea4449 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed19>
    0x261cad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261cad6: mov    DWORD PTR [rbx+0x8],eax
    0x261cad9: add    rsp,0x8
    0x261cadd: pop    rbx
    0x261cade: pop    r14
    0x261cae0: ret
    0x261cae1: mov    r14,rax
    0x261cae4: mov    rdi,rbx
    0x261cae7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261caec: mov    rdi,r14
    0x261caef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261cab0";
}
// XP2 pending 0x261cbd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::~EffectFactory() {
    /* XP2 assembly
    0x261cbd0: push   rbx
    0x261cbd1: mov    rbx,rdi
    0x261cbd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261cbd9: mov    rdi,rbx
    0x261cbdc: pop    rbx
    0x261cbdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261cbd0";
}
// XP2 pending 0x261cbf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::GetTypeId() const {
    /* XP2 assembly
    0x261cbf0: mov    eax,DWORD PTR [rdi+0x8]
    0x261cbf3: ret
    */
    throw "TODO: reconstruct 0x261cbf0";
}
// XP2 pending 0x261cc00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::GetTypeName() const {
    /* XP2 assembly
    0x261cc00: lea    rax,[rip+0x887842]        # 2ea4449 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed19>
    0x261cc07: ret
    */
    throw "TODO: reconstruct 0x261cc00";
}
// XP2 pending 0x261cc10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261cc10: ret
    */
    throw "TODO: reconstruct 0x261cc10";
}
// XP2 pending 0x261cc20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261cc20: mov    al,0x1
    0x261cc22: ret
    */
    throw "TODO: reconstruct 0x261cc20";
}
// XP2 pending 0x261cc30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261cc30: push   r15
    0x261cc32: push   r14
    0x261cc34: push   rbx
    0x261cc35: sub    rsp,0x20
    0x261cc39: mov    r14,rdx
    0x261cc3c: mov    r15,rdi
    0x261cc3f: lea    rbx,[rsp+0x8]
    0x261cc44: mov    rdi,rbx
    0x261cc47: call   1f15640 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::Allocator()@plt>
    0x261cc4c: lea    rdi,[rsp+0x10]
    0x261cc51: mov    rsi,rbx
    0x261cc54: call   1ee82c0 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyWarmonger> std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> const&)@plt>
    0x261cc59: mov    rdi,QWORD PTR [rsp+0x10]
    0x261cc5e: test   rdi,rdi
    0x261cc61: je     261cc8a
    0x261cc63: mov    rsi,r14
    0x261cc66: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261cc6b: test   al,al
    0x261cc6d: je     261cc8a
    0x261cc6f: mov    rax,QWORD PTR [rsp+0x10]
    0x261cc74: mov    QWORD PTR [r15],rax
    0x261cc77: mov    rax,QWORD PTR [rsp+0x18]
    0x261cc7c: mov    QWORD PTR [r15+0x8],rax
    0x261cc80: xorps  xmm0,xmm0
    0x261cc83: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261cc88: jmp    261cc91
    0x261cc8a: xorps  xmm0,xmm0
    0x261cc8d: movups XMMWORD PTR [r15],xmm0
    0x261cc91: lea    rdi,[rsp+0x10]
    0x261cc96: call   1e5ee10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::~shared_ptr()@plt>
    0x261cc9b: lea    rdi,[rsp+0x8]
    0x261cca0: call   1ed8de0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::~Allocator()@plt>
    0x261cca5: mov    rax,r15
    0x261cca8: add    rsp,0x20
    0x261ccac: pop    rbx
    0x261ccad: pop    r14
    0x261ccaf: pop    r15
    0x261ccb1: ret
    0x261ccb2: mov    rbx,rax
    0x261ccb5: lea    rdi,[rsp+0x10]
    0x261ccba: call   1e5ee10 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::~shared_ptr()@plt>
    0x261ccbf: jmp    261ccc4
    0x261ccc1: mov    rbx,rax
    0x261ccc4: lea    rdi,[rsp+0x8]
    0x261ccc9: call   1ed8de0 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::~Allocator()@plt>
    0x261ccce: mov    rdi,rbx
    0x261ccd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261cc30";
}
// XP2 pending 0x261cce0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261cce0: xor    eax,eax
    0x261cce2: cmp    QWORD PTR [rsi],0x0
    0x261cce6: sete   al
    0x261cce9: lea    eax,[rax+rax*4]
    0x261ccec: ret
    */
    throw "TODO: reconstruct 0x261cce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>
// XP2 pending 0x259de60
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::EffectFactory() {
    /* XP2 assembly
    0x259de60: push   r14
    0x259de62: push   rbx
    0x259de63: push   rax
    0x259de64: mov    rbx,rdi
    0x259de67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259de6c: mov    rax,QWORD PTR [rip+0x1568e25]        # 3b06c98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>+0x6f870>
    0x259de73: add    rax,0x10
    0x259de77: mov    QWORD PTR [rbx],rax
    0x259de7a: lea    rdi,[rip+0x901568]        # 2e9f3e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cb9>
    0x259de81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259de86: mov    DWORD PTR [rbx+0x8],eax
    0x259de89: add    rsp,0x8
    0x259de8d: pop    rbx
    0x259de8e: pop    r14
    0x259de90: ret
    0x259de91: mov    r14,rax
    0x259de94: mov    rdi,rbx
    0x259de97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259de9c: mov    rdi,r14
    0x259de9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259de60";
}
// XP2 pending 0x259df80
GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::~EffectFactory() {
    /* XP2 assembly
    0x259df80: push   rbx
    0x259df81: mov    rbx,rdi
    0x259df84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259df89: mov    rdi,rbx
    0x259df8c: pop    rbx
    0x259df8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259df80";
}
// XP2 pending 0x259dfa0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::GetTypeId() const {
    /* XP2 assembly
    0x259dfa0: mov    eax,DWORD PTR [rdi+0x8]
    0x259dfa3: ret
    */
    throw "TODO: reconstruct 0x259dfa0";
}
// XP2 pending 0x259dfb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::GetTypeName() const {
    /* XP2 assembly
    0x259dfb0: lea    rax,[rip+0x901432]        # 2e9f3e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cb9>
    0x259dfb7: ret
    */
    throw "TODO: reconstruct 0x259dfb0";
}
// XP2 pending 0x259dfc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259dfc0: ret
    */
    throw "TODO: reconstruct 0x259dfc0";
}
// XP2 pending 0x259dfd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259dfd0: mov    al,0x1
    0x259dfd2: ret
    */
    throw "TODO: reconstruct 0x259dfd0";
}
// XP2 pending 0x259dfe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259dfe0: push   r15
    0x259dfe2: push   r14
    0x259dfe4: push   rbx
    0x259dfe5: sub    rsp,0x20
    0x259dfe9: mov    r14,rdx
    0x259dfec: mov    r15,rdi
    0x259dfef: lea    rbx,[rsp+0x8]
    0x259dff4: mov    rdi,rbx
    0x259dff7: call   1e7df60 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>::Allocator()@plt>
    0x259dffc: lea    rdi,[rsp+0x10]
    0x259e001: mov    rsi,rbx
    0x259e004: call   1e2ab30 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTradeRelations> std::__1::shared_ptr<GameEffects::Effects::DiplomacyTradeRelations>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>>(GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> const&)@plt>
    0x259e009: mov    rdi,QWORD PTR [rsp+0x10]
    0x259e00e: test   rdi,rdi
    0x259e011: je     259e03a
    0x259e013: mov    rsi,r14
    0x259e016: call   1eff430 <GameEffects::Effects::DiplomacyBaseEffect::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259e01b: test   al,al
    0x259e01d: je     259e03a
    0x259e01f: mov    rax,QWORD PTR [rsp+0x10]
    0x259e024: mov    QWORD PTR [r15],rax
    0x259e027: mov    rax,QWORD PTR [rsp+0x18]
    0x259e02c: mov    QWORD PTR [r15+0x8],rax
    0x259e030: xorps  xmm0,xmm0
    0x259e033: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259e038: jmp    259e041
    0x259e03a: xorps  xmm0,xmm0
    0x259e03d: movups XMMWORD PTR [r15],xmm0
    0x259e041: lea    rdi,[rsp+0x10]
    0x259e046: call   1f09530 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTradeRelations>::~shared_ptr()@plt>
    0x259e04b: lea    rdi,[rsp+0x8]
    0x259e050: call   1fb2660 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>::~Allocator()@plt>
    0x259e055: mov    rax,r15
    0x259e058: add    rsp,0x20
    0x259e05c: pop    rbx
    0x259e05d: pop    r14
    0x259e05f: pop    r15
    0x259e061: ret
    0x259e062: mov    rbx,rax
    0x259e065: lea    rdi,[rsp+0x10]
    0x259e06a: call   1f09530 <std::__1::shared_ptr<GameEffects::Effects::DiplomacyTradeRelations>::~shared_ptr()@plt>
    0x259e06f: jmp    259e074
    0x259e071: mov    rbx,rax
    0x259e074: lea    rdi,[rsp+0x8]
    0x259e079: call   1fb2660 <GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>::~Allocator()@plt>
    0x259e07e: mov    rdi,rbx
    0x259e081: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259dfe0";
}
// XP2 pending 0x259e090
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTradeRelations>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259e090: xor    eax,eax
    0x259e092: cmp    QWORD PTR [rsi],0x0
    0x259e096: sete   al
    0x259e099: lea    eax,[rax+rax*4]
    0x259e09c: ret
    */
    throw "TODO: reconstruct 0x259e090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>
// XP2 pending 0x261d070
GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::EffectFactory() {
    /* XP2 assembly
    0x261d070: push   r14
    0x261d072: push   rbx
    0x261d073: push   rax
    0x261d074: mov    rbx,rdi
    0x261d077: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261d07c: mov    rax,QWORD PTR [rip+0x14fbf8d]        # 3b19010 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>+0x73ad8>
    0x261d083: add    rax,0x10
    0x261d087: mov    QWORD PTR [rbx],rax
    0x261d08a: lea    rdi,[rip+0x7f66f5]        # 2e13786 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cd6>
    0x261d091: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261d096: mov    DWORD PTR [rbx+0x8],eax
    0x261d099: add    rsp,0x8
    0x261d09d: pop    rbx
    0x261d09e: pop    r14
    0x261d0a0: ret
    0x261d0a1: mov    r14,rax
    0x261d0a4: mov    rdi,rbx
    0x261d0a7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261d0ac: mov    rdi,r14
    0x261d0af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261d070";
}
// XP2 pending 0x261d190
GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::~EffectFactory() {
    /* XP2 assembly
    0x261d190: push   rbx
    0x261d191: mov    rbx,rdi
    0x261d194: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261d199: mov    rdi,rbx
    0x261d19c: pop    rbx
    0x261d19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261d190";
}
// XP2 pending 0x261d1b0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::GetTypeId() const {
    /* XP2 assembly
    0x261d1b0: mov    eax,DWORD PTR [rdi+0x8]
    0x261d1b3: ret
    */
    throw "TODO: reconstruct 0x261d1b0";
}
// XP2 pending 0x261d1c0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::GetTypeName() const {
    /* XP2 assembly
    0x261d1c0: lea    rax,[rip+0x7f65bf]        # 2e13786 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cd6>
    0x261d1c7: ret
    */
    throw "TODO: reconstruct 0x261d1c0";
}
// XP2 pending 0x261d1d0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261d1d0: mov    rdi,rsi
    0x261d1d3: jmp    1e523c0 <GameEffects::Effects::DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x261d1d0";
}
// XP2 pending 0x261d1e0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261d1e0: mov    al,0x1
    0x261d1e2: ret
    */
    throw "TODO: reconstruct 0x261d1e0";
}
// XP2 pending 0x261d1f0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261d1f0: push   r15
    0x261d1f2: push   r14
    0x261d1f4: push   rbx
    0x261d1f5: sub    rsp,0x20
    0x261d1f9: mov    r14,rdx
    0x261d1fc: mov    rbx,rdi
    0x261d1ff: lea    r15,[rsp+0x8]
    0x261d204: mov    rdi,r15
    0x261d207: call   1f3c340 <GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>::Allocator()@plt>
    0x261d20c: lea    rdi,[rsp+0x10]
    0x261d211: mov    rsi,r15
    0x261d214: call   1e828e0 <std::__1::shared_ptr<GameEffects::Effects::DisableGrievanceDecay> std::__1::shared_ptr<GameEffects::Effects::DisableGrievanceDecay>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>>(GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> const&)@plt>
    0x261d219: mov    rdi,QWORD PTR [rsp+0x10]
    0x261d21e: test   rdi,rdi
    0x261d221: je     261d246
    0x261d223: mov    rsi,r14
    0x261d226: call   1f47350 <GameEffects::Effects::DisableGrievanceDecay::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261d22b: mov    rax,QWORD PTR [rsp+0x10]
    0x261d230: mov    QWORD PTR [rbx],rax
    0x261d233: mov    rax,QWORD PTR [rsp+0x18]
    0x261d238: mov    QWORD PTR [rbx+0x8],rax
    0x261d23c: xorps  xmm0,xmm0
    0x261d23f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261d244: jmp    261d24c
    0x261d246: xorps  xmm0,xmm0
    0x261d249: movups XMMWORD PTR [rbx],xmm0
    0x261d24c: lea    rdi,[rsp+0x10]
    0x261d251: call   1e6e000 <std::__1::shared_ptr<GameEffects::Effects::DisableGrievanceDecay>::~shared_ptr()@plt>
    0x261d256: lea    rdi,[rsp+0x8]
    0x261d25b: call   1f10010 <GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>::~Allocator()@plt>
    0x261d260: mov    rax,rbx
    0x261d263: add    rsp,0x20
    0x261d267: pop    rbx
    0x261d268: pop    r14
    0x261d26a: pop    r15
    0x261d26c: ret
    0x261d26d: mov    rbx,rax
    0x261d270: lea    rdi,[rsp+0x10]
    0x261d275: call   1e6e000 <std::__1::shared_ptr<GameEffects::Effects::DisableGrievanceDecay>::~shared_ptr()@plt>
    0x261d27a: jmp    261d27f
    0x261d27c: mov    rbx,rax
    0x261d27f: lea    rdi,[rsp+0x8]
    0x261d284: call   1f10010 <GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>::~Allocator()@plt>
    0x261d289: mov    rdi,rbx
    0x261d28c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261d1f0";
}
// XP2 pending 0x261d2a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261d2a0: xor    eax,eax
    0x261d2a2: cmp    QWORD PTR [rsi],0x0
    0x261d2a6: sete   al
    0x261d2a9: lea    eax,[rax+rax*4]
    0x261d2ac: ret
    */
    throw "TODO: reconstruct 0x261d2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>
// XP2 pending 0x259e430
GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x259e430: push   r14
    0x259e432: push   rbx
    0x259e433: push   rax
    0x259e434: mov    rbx,rdi
    0x259e437: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259e43c: mov    rax,QWORD PTR [rip+0x157986d]        # 3b17cb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>+0x807c8>
    0x259e443: add    rax,0x10
    0x259e447: mov    QWORD PTR [rbx],rax
    0x259e44a: lea    rdi,[rip+0x900ffe]        # 2e9f44f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d1f>
    0x259e451: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259e456: mov    DWORD PTR [rbx+0x8],eax
    0x259e459: add    rsp,0x8
    0x259e45d: pop    rbx
    0x259e45e: pop    r14
    0x259e460: ret
    0x259e461: mov    r14,rax
    0x259e464: mov    rdi,rbx
    0x259e467: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259e46c: mov    rdi,r14
    0x259e46f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259e430";
}
// XP2 pending 0x259e550
GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x259e550: push   rbx
    0x259e551: mov    rbx,rdi
    0x259e554: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259e559: mov    rdi,rbx
    0x259e55c: pop    rbx
    0x259e55d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259e550";
}
// XP2 pending 0x259e570
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x259e570: mov    eax,DWORD PTR [rdi+0x8]
    0x259e573: ret
    */
    throw "TODO: reconstruct 0x259e570";
}
// XP2 pending 0x259e580
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x259e580: lea    rax,[rip+0x900ec8]        # 2e9f44f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d1f>
    0x259e587: ret
    */
    throw "TODO: reconstruct 0x259e580";
}
// XP2 pending 0x259e590
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259e590: mov    rdi,rsi
    0x259e593: jmp    1e3acb0 <GameEffects::Effects::DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x259e590";
}
// XP2 pending 0x259e5a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259e5a0: mov    al,0x1
    0x259e5a2: ret
    */
    throw "TODO: reconstruct 0x259e5a0";
}
// XP2 pending 0x259e5b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259e5b0: push   r15
    0x259e5b2: push   r14
    0x259e5b4: push   rbx
    0x259e5b5: sub    rsp,0x20
    0x259e5b9: mov    r14,rdx
    0x259e5bc: mov    rbx,rdi
    0x259e5bf: lea    r15,[rsp+0x8]
    0x259e5c4: mov    rdi,r15
    0x259e5c7: call   1eea240 <GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>::Allocator()@plt>
    0x259e5cc: lea    rdi,[rsp+0x10]
    0x259e5d1: mov    rsi,r15
    0x259e5d4: call   1fb5530 <std::__1::shared_ptr<GameEffects::Effects::DistrictAdjacency> std::__1::shared_ptr<GameEffects::Effects::DistrictAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> const&)@plt>
    0x259e5d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x259e5de: test   rdi,rdi
    0x259e5e1: je     259e606
    0x259e5e3: mov    rsi,r14
    0x259e5e6: call   1ec2d10 <GameEffects::Effects::DistrictAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259e5eb: mov    rax,QWORD PTR [rsp+0x10]
    0x259e5f0: mov    QWORD PTR [rbx],rax
    0x259e5f3: mov    rax,QWORD PTR [rsp+0x18]
    0x259e5f8: mov    QWORD PTR [rbx+0x8],rax
    0x259e5fc: xorps  xmm0,xmm0
    0x259e5ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259e604: jmp    259e60c
    0x259e606: xorps  xmm0,xmm0
    0x259e609: movups XMMWORD PTR [rbx],xmm0
    0x259e60c: lea    rdi,[rsp+0x10]
    0x259e611: call   1eb8260 <std::__1::shared_ptr<GameEffects::Effects::DistrictAdjacency>::~shared_ptr()@plt>
    0x259e616: lea    rdi,[rsp+0x8]
    0x259e61b: call   1e66c70 <GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>::~Allocator()@plt>
    0x259e620: mov    rax,rbx
    0x259e623: add    rsp,0x20
    0x259e627: pop    rbx
    0x259e628: pop    r14
    0x259e62a: pop    r15
    0x259e62c: ret
    0x259e62d: mov    rbx,rax
    0x259e630: lea    rdi,[rsp+0x10]
    0x259e635: call   1eb8260 <std::__1::shared_ptr<GameEffects::Effects::DistrictAdjacency>::~shared_ptr()@plt>
    0x259e63a: jmp    259e63f
    0x259e63c: mov    rbx,rax
    0x259e63f: lea    rdi,[rsp+0x8]
    0x259e644: call   1e66c70 <GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>::~Allocator()@plt>
    0x259e649: mov    rdi,rbx
    0x259e64c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259e5b0";
}
// XP2 pending 0x259e660
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DistrictAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259e660: xor    eax,eax
    0x259e662: cmp    QWORD PTR [rsi],0x0
    0x259e666: sete   al
    0x259e669: lea    eax,[rax+rax*4]
    0x259e66c: ret
    */
    throw "TODO: reconstruct 0x259e660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>
// XP2 pending 0x243f7d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::EffectFactory() {
    /* XP2 assembly
    0x243f7d0: push   r14
    0x243f7d2: push   rbx
    0x243f7d3: push   rax
    0x243f7d4: mov    rbx,rdi
    0x243f7d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x243f7dc: mov    rax,QWORD PTR [rip+0x16c6935]        # 3b06118 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>+0x952c0>
    0x243f7e3: add    rax,0x10
    0x243f7e7: mov    QWORD PTR [rbx],rax
    0x243f7ea: lea    rdi,[rip+0xa56191]        # 2e95982 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x252>
    0x243f7f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x243f7f6: mov    DWORD PTR [rbx+0x8],eax
    0x243f7f9: add    rsp,0x8
    0x243f7fd: pop    rbx
    0x243f7fe: pop    r14
    0x243f800: ret
    0x243f801: mov    r14,rax
    0x243f804: mov    rdi,rbx
    0x243f807: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x243f80c: mov    rdi,r14
    0x243f80f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x243f7d0";
}
// XP2 pending 0x243fa90
GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::~EffectFactory() {
    /* XP2 assembly
    0x243fa90: push   rbx
    0x243fa91: mov    rbx,rdi
    0x243fa94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x243fa99: mov    rdi,rbx
    0x243fa9c: pop    rbx
    0x243fa9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x243fa90";
}
// XP2 pending 0x243fab0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::GetTypeId() const {
    /* XP2 assembly
    0x243fab0: mov    eax,DWORD PTR [rdi+0x8]
    0x243fab3: ret
    */
    throw "TODO: reconstruct 0x243fab0";
}
// XP2 pending 0x243fac0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::GetTypeName() const {
    /* XP2 assembly
    0x243fac0: lea    rax,[rip+0xa55ebb]        # 2e95982 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x252>
    0x243fac7: ret
    */
    throw "TODO: reconstruct 0x243fac0";
}
// XP2 pending 0x243fad0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x243fad0: ret
    */
    throw "TODO: reconstruct 0x243fad0";
}
// XP2 pending 0x243fae0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::GetSupportsRemove() const {
    /* XP2 assembly
    0x243fae0: mov    al,0x1
    0x243fae2: ret
    */
    throw "TODO: reconstruct 0x243fae0";
}
// XP2 pending 0x243faf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x243faf0: push   r14
    0x243faf2: push   rbx
    0x243faf3: sub    rsp,0x28
    0x243faf7: mov    rbx,rdi
    0x243fafa: lea    r14,[rsp+0x8]
    0x243faff: mov    rdi,r14
    0x243fb02: call   1e12890 <GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>::Allocator()@plt>
    0x243fb07: lea    rdi,[rsp+0x10]
    0x243fb0c: mov    rsi,r14
    0x243fb0f: call   1f4a530 <std::__1::shared_ptr<GameEffects::Effects::DoNothing> std::__1::shared_ptr<GameEffects::Effects::DoNothing>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>>(GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> const&)@plt>
    0x243fb14: cmp    QWORD PTR [rsp+0x10],0x0
    0x243fb1a: je     243fb37
    0x243fb1c: mov    rax,QWORD PTR [rsp+0x10]
    0x243fb21: mov    QWORD PTR [rbx],rax
    0x243fb24: mov    rax,QWORD PTR [rsp+0x18]
    0x243fb29: mov    QWORD PTR [rbx+0x8],rax
    0x243fb2d: xorps  xmm0,xmm0
    0x243fb30: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x243fb35: jmp    243fb3d
    0x243fb37: xorps  xmm0,xmm0
    0x243fb3a: movups XMMWORD PTR [rbx],xmm0
    0x243fb3d: lea    rdi,[rsp+0x10]
    0x243fb42: call   1f2ad40 <std::__1::shared_ptr<GameEffects::Effects::DoNothing>::~shared_ptr()@plt>
    0x243fb47: lea    rdi,[rsp+0x8]
    0x243fb4c: call   1f1e0e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>::~Allocator()@plt>
    0x243fb51: mov    rax,rbx
    0x243fb54: add    rsp,0x28
    0x243fb58: pop    rbx
    0x243fb59: pop    r14
    0x243fb5b: ret
    0x243fb5c: mov    rbx,rax
    0x243fb5f: lea    rdi,[rsp+0x8]
    0x243fb64: call   1f1e0e0 <GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>::~Allocator()@plt>
    0x243fb69: mov    rdi,rbx
    0x243fb6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x243faf0";
}
// XP2 pending 0x243fb80
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x243fb80: xor    eax,eax
    0x243fb82: cmp    QWORD PTR [rsi],0x0
    0x243fb86: sete   al
    0x243fb89: lea    eax,[rax+rax*4]
    0x243fb8c: ret
    */
    throw "TODO: reconstruct 0x243fb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>
// XP2 pending 0x24dffa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::EffectFactory() {
    /* XP2 assembly
    0x24dffa0: push   r14
    0x24dffa2: push   rbx
    0x24dffa3: push   rax
    0x24dffa4: mov    rbx,rdi
    0x24dffa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24dffac: mov    rax,QWORD PTR [rip+0x163f5fd]        # 3b1f5b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>+0x9bac8>
    0x24dffb3: add    rax,0x10
    0x24dffb7: mov    QWORD PTR [rbx],rax
    0x24dffba: lea    rdi,[rip+0x9badbb]        # 2e9ad7c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x564c>
    0x24dffc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24dffc6: mov    DWORD PTR [rbx+0x8],eax
    0x24dffc9: add    rsp,0x8
    0x24dffcd: pop    rbx
    0x24dffce: pop    r14
    0x24dffd0: ret
    0x24dffd1: mov    r14,rax
    0x24dffd4: mov    rdi,rbx
    0x24dffd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24dffdc: mov    rdi,r14
    0x24dffdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24dffa0";
}
// XP2 pending 0x24e00c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::~EffectFactory() {
    /* XP2 assembly
    0x24e00c0: push   rbx
    0x24e00c1: mov    rbx,rdi
    0x24e00c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e00c9: mov    rdi,rbx
    0x24e00cc: pop    rbx
    0x24e00cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e00c0";
}
// XP2 pending 0x24e00e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::GetTypeId() const {
    /* XP2 assembly
    0x24e00e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e00e3: ret
    */
    throw "TODO: reconstruct 0x24e00e0";
}
// XP2 pending 0x24e00f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::GetTypeName() const {
    /* XP2 assembly
    0x24e00f0: lea    rax,[rip+0x9bac85]        # 2e9ad7c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x564c>
    0x24e00f7: ret
    */
    throw "TODO: reconstruct 0x24e00f0";
}
// XP2 pending 0x24e0100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e0100: ret
    */
    throw "TODO: reconstruct 0x24e0100";
}
// XP2 pending 0x24e0110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e0110: mov    al,0x1
    0x24e0112: ret
    */
    throw "TODO: reconstruct 0x24e0110";
}
// XP2 pending 0x24e0120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e0120: push   r15
    0x24e0122: push   r14
    0x24e0124: push   rbx
    0x24e0125: sub    rsp,0x20
    0x24e0129: mov    r14,rdx
    0x24e012c: mov    rbx,rdi
    0x24e012f: lea    r15,[rsp+0x8]
    0x24e0134: mov    rdi,r15
    0x24e0137: call   1fa0210 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::Allocator()@plt>
    0x24e013c: lea    rdi,[rsp+0x10]
    0x24e0141: mov    rsi,r15
    0x24e0144: call   1ef47f0 <std::__1::shared_ptr<GameEffects::Effects::EnableBuildingFaithPurchase> std::__1::shared_ptr<GameEffects::Effects::EnableBuildingFaithPurchase>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>>(GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> const&)@plt>
    0x24e0149: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e014e: test   rdi,rdi
    0x24e0151: je     24e0176
    0x24e0153: mov    rsi,r14
    0x24e0156: call   1f6e1c0 <GameEffects::Effects::EnableBuildingFaithPurchase::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e015b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e0160: mov    QWORD PTR [rbx],rax
    0x24e0163: mov    rax,QWORD PTR [rsp+0x18]
    0x24e0168: mov    QWORD PTR [rbx+0x8],rax
    0x24e016c: xorps  xmm0,xmm0
    0x24e016f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e0174: jmp    24e017c
    0x24e0176: xorps  xmm0,xmm0
    0x24e0179: movups XMMWORD PTR [rbx],xmm0
    0x24e017c: lea    rdi,[rsp+0x10]
    0x24e0181: call   1e17b30 <std::__1::shared_ptr<GameEffects::Effects::EnableBuildingFaithPurchase>::~shared_ptr()@plt>
    0x24e0186: lea    rdi,[rsp+0x8]
    0x24e018b: call   1f92910 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::~Allocator()@plt>
    0x24e0190: mov    rax,rbx
    0x24e0193: add    rsp,0x20
    0x24e0197: pop    rbx
    0x24e0198: pop    r14
    0x24e019a: pop    r15
    0x24e019c: ret
    0x24e019d: mov    rbx,rax
    0x24e01a0: lea    rdi,[rsp+0x10]
    0x24e01a5: call   1e17b30 <std::__1::shared_ptr<GameEffects::Effects::EnableBuildingFaithPurchase>::~shared_ptr()@plt>
    0x24e01aa: jmp    24e01af
    0x24e01ac: mov    rbx,rax
    0x24e01af: lea    rdi,[rsp+0x8]
    0x24e01b4: call   1f92910 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::~Allocator()@plt>
    0x24e01b9: mov    rdi,rbx
    0x24e01bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0120";
}
// XP2 pending 0x24e01d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableBuildingFaithPurchase>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e01d0: xor    eax,eax
    0x24e01d2: cmp    QWORD PTR [rsi],0x0
    0x24e01d6: sete   al
    0x24e01d9: lea    eax,[rax+rax*4]
    0x24e01dc: ret
    */
    throw "TODO: reconstruct 0x24e01d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>
// XP2 pending 0x24e0500
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::EffectFactory() {
    /* XP2 assembly
    0x24e0500: push   r14
    0x24e0502: push   rbx
    0x24e0503: push   rax
    0x24e0504: mov    rbx,rdi
    0x24e0507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e050c: mov    rax,QWORD PTR [rip+0x162a5a5]        # 3b0aab8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>+0x86f10>
    0x24e0513: add    rax,0x10
    0x24e0517: mov    QWORD PTR [rbx],rax
    0x24e051a: lea    rdi,[rip+0x9ba881]        # 2e9ada2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5672>
    0x24e0521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e0526: mov    DWORD PTR [rbx+0x8],eax
    0x24e0529: add    rsp,0x8
    0x24e052d: pop    rbx
    0x24e052e: pop    r14
    0x24e0530: ret
    0x24e0531: mov    r14,rax
    0x24e0534: mov    rdi,rbx
    0x24e0537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e053c: mov    rdi,r14
    0x24e053f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0500";
}
// XP2 pending 0x24e0620
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::~EffectFactory() {
    /* XP2 assembly
    0x24e0620: push   rbx
    0x24e0621: mov    rbx,rdi
    0x24e0624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e0629: mov    rdi,rbx
    0x24e062c: pop    rbx
    0x24e062d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e0620";
}
// XP2 pending 0x24e0640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::GetTypeId() const {
    /* XP2 assembly
    0x24e0640: mov    eax,DWORD PTR [rdi+0x8]
    0x24e0643: ret
    */
    throw "TODO: reconstruct 0x24e0640";
}
// XP2 pending 0x24e0650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::GetTypeName() const {
    /* XP2 assembly
    0x24e0650: lea    rax,[rip+0x9ba74b]        # 2e9ada2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5672>
    0x24e0657: ret
    */
    throw "TODO: reconstruct 0x24e0650";
}
// XP2 pending 0x24e0660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e0660: ret
    */
    throw "TODO: reconstruct 0x24e0660";
}
// XP2 pending 0x24e0670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e0670: mov    al,0x1
    0x24e0672: ret
    */
    throw "TODO: reconstruct 0x24e0670";
}
// XP2 pending 0x24e0680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e0680: push   r15
    0x24e0682: push   r14
    0x24e0684: push   rbx
    0x24e0685: sub    rsp,0x20
    0x24e0689: mov    r14,rdx
    0x24e068c: mov    rbx,rdi
    0x24e068f: lea    r15,[rsp+0x8]
    0x24e0694: mov    rdi,r15
    0x24e0697: call   1faaf50 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::Allocator()@plt>
    0x24e069c: lea    rdi,[rsp+0x10]
    0x24e06a1: mov    rsi,r15
    0x24e06a4: call   1e20490 <std::__1::shared_ptr<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> std::__1::shared_ptr<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>>(GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> const&)@plt>
    0x24e06a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e06ae: test   rdi,rdi
    0x24e06b1: je     24e06d6
    0x24e06b3: mov    rsi,r14
    0x24e06b6: call   1eaf630 <GameEffects::Effects::EnableSpecificBuildingFaithPurchase::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e06bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e06c0: mov    QWORD PTR [rbx],rax
    0x24e06c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e06c8: mov    QWORD PTR [rbx+0x8],rax
    0x24e06cc: xorps  xmm0,xmm0
    0x24e06cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e06d4: jmp    24e06dc
    0x24e06d6: xorps  xmm0,xmm0
    0x24e06d9: movups XMMWORD PTR [rbx],xmm0
    0x24e06dc: lea    rdi,[rsp+0x10]
    0x24e06e1: call   1ee47b0 <std::__1::shared_ptr<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::~shared_ptr()@plt>
    0x24e06e6: lea    rdi,[rsp+0x8]
    0x24e06eb: call   1e16960 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::~Allocator()@plt>
    0x24e06f0: mov    rax,rbx
    0x24e06f3: add    rsp,0x20
    0x24e06f7: pop    rbx
    0x24e06f8: pop    r14
    0x24e06fa: pop    r15
    0x24e06fc: ret
    0x24e06fd: mov    rbx,rax
    0x24e0700: lea    rdi,[rsp+0x10]
    0x24e0705: call   1ee47b0 <std::__1::shared_ptr<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::~shared_ptr()@plt>
    0x24e070a: jmp    24e070f
    0x24e070c: mov    rbx,rax
    0x24e070f: lea    rdi,[rsp+0x8]
    0x24e0714: call   1e16960 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::~Allocator()@plt>
    0x24e0719: mov    rdi,rbx
    0x24e071c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0680";
}
// XP2 pending 0x24e0730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e0730: xor    eax,eax
    0x24e0732: cmp    QWORD PTR [rsi],0x0
    0x24e0736: sete   al
    0x24e0739: lea    eax,[rax+rax*4]
    0x24e073c: ret
    */
    throw "TODO: reconstruct 0x24e0730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>
// XP2 pending 0x24e0a60
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::EffectFactory() {
    /* XP2 assembly
    0x24e0a60: push   r14
    0x24e0a62: push   rbx
    0x24e0a63: push   rax
    0x24e0a64: mov    rbx,rdi
    0x24e0a67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e0a6c: mov    rax,QWORD PTR [rip+0x163f3a5]        # 3b1fe18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>+0x9c1b0>
    0x24e0a73: add    rax,0x10
    0x24e0a77: mov    QWORD PTR [rbx],rax
    0x24e0a7a: lea    rdi,[rip+0x932d2b]        # 2e137ac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfc>
    0x24e0a81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e0a86: mov    DWORD PTR [rbx+0x8],eax
    0x24e0a89: add    rsp,0x8
    0x24e0a8d: pop    rbx
    0x24e0a8e: pop    r14
    0x24e0a90: ret
    0x24e0a91: mov    r14,rax
    0x24e0a94: mov    rdi,rbx
    0x24e0a97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e0a9c: mov    rdi,r14
    0x24e0a9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0a60";
}
// XP2 pending 0x24e0b80
GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::~EffectFactory() {
    /* XP2 assembly
    0x24e0b80: push   rbx
    0x24e0b81: mov    rbx,rdi
    0x24e0b84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e0b89: mov    rdi,rbx
    0x24e0b8c: pop    rbx
    0x24e0b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e0b80";
}
// XP2 pending 0x24e0ba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::GetTypeId() const {
    /* XP2 assembly
    0x24e0ba0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e0ba3: ret
    */
    throw "TODO: reconstruct 0x24e0ba0";
}
// XP2 pending 0x24e0bb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::GetTypeName() const {
    /* XP2 assembly
    0x24e0bb0: lea    rax,[rip+0x932bf5]        # 2e137ac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfc>
    0x24e0bb7: ret
    */
    throw "TODO: reconstruct 0x24e0bb0";
}
// XP2 pending 0x24e0bc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e0bc0: ret
    */
    throw "TODO: reconstruct 0x24e0bc0";
}
// XP2 pending 0x24e0bd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e0bd0: mov    al,0x1
    0x24e0bd2: ret
    */
    throw "TODO: reconstruct 0x24e0bd0";
}
// XP2 pending 0x24e0be0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e0be0: push   r15
    0x24e0be2: push   r14
    0x24e0be4: push   rbx
    0x24e0be5: sub    rsp,0x20
    0x24e0be9: mov    r14,rdx
    0x24e0bec: mov    rbx,rdi
    0x24e0bef: lea    r15,[rsp+0x8]
    0x24e0bf4: mov    rdi,r15
    0x24e0bf7: call   1e1a610 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::Allocator()@plt>
    0x24e0bfc: lea    rdi,[rsp+0x10]
    0x24e0c01: mov    rsi,r15
    0x24e0c04: call   1ecd2f0 <std::__1::shared_ptr<GameEffects::Effects::EnableUnitFaithPurchase> std::__1::shared_ptr<GameEffects::Effects::EnableUnitFaithPurchase>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>>(GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> const&)@plt>
    0x24e0c09: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e0c0e: test   rdi,rdi
    0x24e0c11: je     24e0c36
    0x24e0c13: mov    rsi,r14
    0x24e0c16: call   1e807b0 <GameEffects::Effects::EnableUnitFaithPurchase::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e0c1b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e0c20: mov    QWORD PTR [rbx],rax
    0x24e0c23: mov    rax,QWORD PTR [rsp+0x18]
    0x24e0c28: mov    QWORD PTR [rbx+0x8],rax
    0x24e0c2c: xorps  xmm0,xmm0
    0x24e0c2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e0c34: jmp    24e0c3c
    0x24e0c36: xorps  xmm0,xmm0
    0x24e0c39: movups XMMWORD PTR [rbx],xmm0
    0x24e0c3c: lea    rdi,[rsp+0x10]
    0x24e0c41: call   1e8acb0 <std::__1::shared_ptr<GameEffects::Effects::EnableUnitFaithPurchase>::~shared_ptr()@plt>
    0x24e0c46: lea    rdi,[rsp+0x8]
    0x24e0c4b: call   1ef7240 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::~Allocator()@plt>
    0x24e0c50: mov    rax,rbx
    0x24e0c53: add    rsp,0x20
    0x24e0c57: pop    rbx
    0x24e0c58: pop    r14
    0x24e0c5a: pop    r15
    0x24e0c5c: ret
    0x24e0c5d: mov    rbx,rax
    0x24e0c60: lea    rdi,[rsp+0x10]
    0x24e0c65: call   1e8acb0 <std::__1::shared_ptr<GameEffects::Effects::EnableUnitFaithPurchase>::~shared_ptr()@plt>
    0x24e0c6a: jmp    24e0c6f
    0x24e0c6c: mov    rbx,rax
    0x24e0c6f: lea    rdi,[rsp+0x8]
    0x24e0c74: call   1ef7240 <GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::~Allocator()@plt>
    0x24e0c79: mov    rdi,rbx
    0x24e0c7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0be0";
}
// XP2 pending 0x24e0c90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::EnableUnitFaithPurchase>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e0c90: xor    eax,eax
    0x24e0c92: cmp    QWORD PTR [rsi],0x0
    0x24e0c96: sete   al
    0x24e0c99: lea    eax,[rax+rax*4]
    0x24e0c9c: ret
    */
    throw "TODO: reconstruct 0x24e0c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>
// XP2 pending 0x24e0fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::EffectFactory() {
    /* XP2 assembly
    0x24e0fd0: push   r14
    0x24e0fd2: push   rbx
    0x24e0fd3: push   rax
    0x24e0fd4: mov    rbx,rdi
    0x24e0fd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e0fdc: mov    rax,QWORD PTR [rip+0x16278bd]        # 3b088a0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>+0x84b78>
    0x24e0fe3: add    rax,0x10
    0x24e0fe7: mov    QWORD PTR [rbx],rax
    0x24e0fea: lea    rdi,[rip+0x9327dd]        # 2e137ce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d1e>
    0x24e0ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e0ff6: mov    DWORD PTR [rbx+0x8],eax
    0x24e0ff9: add    rsp,0x8
    0x24e0ffd: pop    rbx
    0x24e0ffe: pop    r14
    0x24e1000: ret
    0x24e1001: mov    r14,rax
    0x24e1004: mov    rdi,rbx
    0x24e1007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e100c: mov    rdi,r14
    0x24e100f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e0fd0";
}
// XP2 pending 0x24e10f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::~EffectFactory() {
    /* XP2 assembly
    0x24e10f0: push   rbx
    0x24e10f1: mov    rbx,rdi
    0x24e10f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e10f9: mov    rdi,rbx
    0x24e10fc: pop    rbx
    0x24e10fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e10f0";
}
// XP2 pending 0x24e1110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::GetTypeId() const {
    /* XP2 assembly
    0x24e1110: mov    eax,DWORD PTR [rdi+0x8]
    0x24e1113: ret
    */
    throw "TODO: reconstruct 0x24e1110";
}
// XP2 pending 0x24e1120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::GetTypeName() const {
    /* XP2 assembly
    0x24e1120: lea    rax,[rip+0x9326a7]        # 2e137ce <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d1e>
    0x24e1127: ret
    */
    throw "TODO: reconstruct 0x24e1120";
}
// XP2 pending 0x24e1130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e1130: ret
    */
    throw "TODO: reconstruct 0x24e1130";
}
// XP2 pending 0x24e1140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e1140: mov    al,0x1
    0x24e1142: ret
    */
    throw "TODO: reconstruct 0x24e1140";
}
// XP2 pending 0x24e1150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e1150: push   r14
    0x24e1152: push   rbx
    0x24e1153: sub    rsp,0x28
    0x24e1157: mov    rbx,rdi
    0x24e115a: lea    r14,[rsp+0x8]
    0x24e115f: mov    rdi,r14
    0x24e1162: call   1f512a0 <GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>::Allocator()@plt>
    0x24e1167: lea    rdi,[rsp+0x10]
    0x24e116c: mov    rsi,r14
    0x24e116f: call   1e9e0b0 <std::__1::shared_ptr<GameEffects::Effects::ExploreEntireMap> std::__1::shared_ptr<GameEffects::Effects::ExploreEntireMap>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>>(GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> const&)@plt>
    0x24e1174: cmp    QWORD PTR [rsp+0x10],0x0
    0x24e117a: je     24e1197
    0x24e117c: mov    rax,QWORD PTR [rsp+0x10]
    0x24e1181: mov    QWORD PTR [rbx],rax
    0x24e1184: mov    rax,QWORD PTR [rsp+0x18]
    0x24e1189: mov    QWORD PTR [rbx+0x8],rax
    0x24e118d: xorps  xmm0,xmm0
    0x24e1190: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e1195: jmp    24e119d
    0x24e1197: xorps  xmm0,xmm0
    0x24e119a: movups XMMWORD PTR [rbx],xmm0
    0x24e119d: lea    rdi,[rsp+0x10]
    0x24e11a2: call   1ee9130 <std::__1::shared_ptr<GameEffects::Effects::ExploreEntireMap>::~shared_ptr()@plt>
    0x24e11a7: lea    rdi,[rsp+0x8]
    0x24e11ac: call   1e26040 <GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>::~Allocator()@plt>
    0x24e11b1: mov    rax,rbx
    0x24e11b4: add    rsp,0x28
    0x24e11b8: pop    rbx
    0x24e11b9: pop    r14
    0x24e11bb: ret
    0x24e11bc: mov    rbx,rax
    0x24e11bf: lea    rdi,[rsp+0x8]
    0x24e11c4: call   1e26040 <GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>::~Allocator()@plt>
    0x24e11c9: mov    rdi,rbx
    0x24e11cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1150";
}
// XP2 pending 0x24e11e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::ExploreEntireMap>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e11e0: xor    eax,eax
    0x24e11e2: cmp    QWORD PTR [rsi],0x0
    0x24e11e6: sete   al
    0x24e11e9: lea    eax,[rax+rax*4]
    0x24e11ec: ret
    */
    throw "TODO: reconstruct 0x24e11e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>
// XP2 pending 0x259e9f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x259e9f0: push   r14
    0x259e9f2: push   rbx
    0x259e9f3: push   rax
    0x259e9f4: mov    rbx,rdi
    0x259e9f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259e9fc: mov    rax,QWORD PTR [rip+0x1573305]        # 3b11d08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>+0x7a760>
    0x259ea03: add    rax,0x10
    0x259ea07: mov    QWORD PTR [rbx],rax
    0x259ea0a: lea    rdi,[rip+0x874dd7]        # 2e137e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d38>
    0x259ea11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259ea16: mov    DWORD PTR [rbx+0x8],eax
    0x259ea19: add    rsp,0x8
    0x259ea1d: pop    rbx
    0x259ea1e: pop    r14
    0x259ea20: ret
    0x259ea21: mov    r14,rax
    0x259ea24: mov    rdi,rbx
    0x259ea27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259ea2c: mov    rdi,r14
    0x259ea2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259e9f0";
}
// XP2 pending 0x259eb10
GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x259eb10: push   rbx
    0x259eb11: mov    rbx,rdi
    0x259eb14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259eb19: mov    rdi,rbx
    0x259eb1c: pop    rbx
    0x259eb1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259eb10";
}
// XP2 pending 0x259eb30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x259eb30: mov    eax,DWORD PTR [rdi+0x8]
    0x259eb33: ret
    */
    throw "TODO: reconstruct 0x259eb30";
}
// XP2 pending 0x259eb40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x259eb40: lea    rax,[rip+0x874ca1]        # 2e137e8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d38>
    0x259eb47: ret
    */
    throw "TODO: reconstruct 0x259eb40";
}
// XP2 pending 0x259eb50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259eb50: ret
    */
    throw "TODO: reconstruct 0x259eb50";
}
// XP2 pending 0x259eb60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259eb60: mov    al,0x1
    0x259eb62: ret
    */
    throw "TODO: reconstruct 0x259eb60";
}
// XP2 pending 0x259eb70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259eb70: push   r15
    0x259eb72: push   r14
    0x259eb74: push   rbx
    0x259eb75: sub    rsp,0x20
    0x259eb79: mov    r14,rdx
    0x259eb7c: mov    rbx,rdi
    0x259eb7f: lea    r15,[rsp+0x8]
    0x259eb84: mov    rdi,r15
    0x259eb87: call   1e5f640 <GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>::Allocator()@plt>
    0x259eb8c: lea    rdi,[rsp+0x10]
    0x259eb91: mov    rsi,r15
    0x259eb94: call   1e1fe70 <std::__1::shared_ptr<GameEffects::Effects::FeatureAdjacency> std::__1::shared_ptr<GameEffects::Effects::FeatureAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> const&)@plt>
    0x259eb99: mov    rdi,QWORD PTR [rsp+0x10]
    0x259eb9e: test   rdi,rdi
    0x259eba1: je     259ebc6
    0x259eba3: mov    rsi,r14
    0x259eba6: call   1e99d30 <GameEffects::Effects::FeatureAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259ebab: mov    rax,QWORD PTR [rsp+0x10]
    0x259ebb0: mov    QWORD PTR [rbx],rax
    0x259ebb3: mov    rax,QWORD PTR [rsp+0x18]
    0x259ebb8: mov    QWORD PTR [rbx+0x8],rax
    0x259ebbc: xorps  xmm0,xmm0
    0x259ebbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259ebc4: jmp    259ebcc
    0x259ebc6: xorps  xmm0,xmm0
    0x259ebc9: movups XMMWORD PTR [rbx],xmm0
    0x259ebcc: lea    rdi,[rsp+0x10]
    0x259ebd1: call   1f6e6a0 <std::__1::shared_ptr<GameEffects::Effects::FeatureAdjacency>::~shared_ptr()@plt>
    0x259ebd6: lea    rdi,[rsp+0x8]
    0x259ebdb: call   1efce40 <GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>::~Allocator()@plt>
    0x259ebe0: mov    rax,rbx
    0x259ebe3: add    rsp,0x20
    0x259ebe7: pop    rbx
    0x259ebe8: pop    r14
    0x259ebea: pop    r15
    0x259ebec: ret
    0x259ebed: mov    rbx,rax
    0x259ebf0: lea    rdi,[rsp+0x10]
    0x259ebf5: call   1f6e6a0 <std::__1::shared_ptr<GameEffects::Effects::FeatureAdjacency>::~shared_ptr()@plt>
    0x259ebfa: jmp    259ebff
    0x259ebfc: mov    rbx,rax
    0x259ebff: lea    rdi,[rsp+0x8]
    0x259ec04: call   1efce40 <GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>::~Allocator()@plt>
    0x259ec09: mov    rdi,rbx
    0x259ec0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259eb70";
}
// XP2 pending 0x259ec20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::FeatureAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259ec20: xor    eax,eax
    0x259ec22: cmp    QWORD PTR [rsi],0x0
    0x259ec26: sete   al
    0x259ec29: lea    eax,[rax+rax*4]
    0x259ec2c: ret
    */
    throw "TODO: reconstruct 0x259ec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>
// XP2 pending 0x261d5d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::EffectFactory() {
    /* XP2 assembly
    0x261d5d0: push   r14
    0x261d5d2: push   rbx
    0x261d5d3: push   rax
    0x261d5d4: mov    rbx,rdi
    0x261d5d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261d5dc: mov    rax,QWORD PTR [rip+0x14ecdb5]        # 3b0a398 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>+0x64da0>
    0x261d5e3: add    rax,0x10
    0x261d5e7: mov    QWORD PTR [rbx],rax
    0x261d5ea: lea    rdi,[rip+0x886e98]        # 2ea4489 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed59>
    0x261d5f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261d5f6: mov    DWORD PTR [rbx+0x8],eax
    0x261d5f9: add    rsp,0x8
    0x261d5fd: pop    rbx
    0x261d5fe: pop    r14
    0x261d600: ret
    0x261d601: mov    r14,rax
    0x261d604: mov    rdi,rbx
    0x261d607: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261d60c: mov    rdi,r14
    0x261d60f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261d5d0";
}
// XP2 pending 0x261d6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::~EffectFactory() {
    /* XP2 assembly
    0x261d6f0: push   rbx
    0x261d6f1: mov    rbx,rdi
    0x261d6f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261d6f9: mov    rdi,rbx
    0x261d6fc: pop    rbx
    0x261d6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261d6f0";
}
// XP2 pending 0x261d710
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::GetTypeId() const {
    /* XP2 assembly
    0x261d710: mov    eax,DWORD PTR [rdi+0x8]
    0x261d713: ret
    */
    throw "TODO: reconstruct 0x261d710";
}
// XP2 pending 0x261d720
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::GetTypeName() const {
    /* XP2 assembly
    0x261d720: lea    rax,[rip+0x886d62]        # 2ea4489 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed59>
    0x261d727: ret
    */
    throw "TODO: reconstruct 0x261d720";
}
// XP2 pending 0x261d730
void GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261d730: mov    rdi,rsi
    0x261d733: jmp    1ead910 <GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x261d730";
}
// XP2 pending 0x261d740
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261d740: mov    al,0x1
    0x261d742: ret
    */
    throw "TODO: reconstruct 0x261d740";
}
// XP2 pending 0x261d750
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261d750: push   r15
    0x261d752: push   r14
    0x261d754: push   rbx
    0x261d755: sub    rsp,0x20
    0x261d759: mov    r14,rdx
    0x261d75c: mov    rbx,rdi
    0x261d75f: lea    r15,[rsp+0x8]
    0x261d764: mov    rdi,r15
    0x261d767: call   1f18070 <GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::Allocator()@plt>
    0x261d76c: lea    rdi,[rsp+0x10]
    0x261d771: mov    rsi,r15
    0x261d774: call   1ed7b60 <std::__1::shared_ptr<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> std::__1::shared_ptr<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>>(GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> const&)@plt>
    0x261d779: mov    rdi,QWORD PTR [rsp+0x10]
    0x261d77e: test   rdi,rdi
    0x261d781: je     261d7a6
    0x261d783: mov    rsi,r14
    0x261d786: call   1e14e10 <GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261d78b: mov    rax,QWORD PTR [rsp+0x10]
    0x261d790: mov    QWORD PTR [rbx],rax
    0x261d793: mov    rax,QWORD PTR [rsp+0x18]
    0x261d798: mov    QWORD PTR [rbx+0x8],rax
    0x261d79c: xorps  xmm0,xmm0
    0x261d79f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261d7a4: jmp    261d7ac
    0x261d7a6: xorps  xmm0,xmm0
    0x261d7a9: movups XMMWORD PTR [rbx],xmm0
    0x261d7ac: lea    rdi,[rsp+0x10]
    0x261d7b1: call   1ee0d40 <std::__1::shared_ptr<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::~shared_ptr()@plt>
    0x261d7b6: lea    rdi,[rsp+0x8]
    0x261d7bb: call   1eb6e70 <GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::~Allocator()@plt>
    0x261d7c0: mov    rax,rbx
    0x261d7c3: add    rsp,0x20
    0x261d7c7: pop    rbx
    0x261d7c8: pop    r14
    0x261d7ca: pop    r15
    0x261d7cc: ret
    0x261d7cd: mov    rbx,rax
    0x261d7d0: lea    rdi,[rsp+0x10]
    0x261d7d5: call   1ee0d40 <std::__1::shared_ptr<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::~shared_ptr()@plt>
    0x261d7da: jmp    261d7df
    0x261d7dc: mov    rbx,rax
    0x261d7df: lea    rdi,[rsp+0x8]
    0x261d7e4: call   1eb6e70 <GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::~Allocator()@plt>
    0x261d7e9: mov    rdi,rbx
    0x261d7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261d750";
}
// XP2 pending 0x261d800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261d800: xor    eax,eax
    0x261d802: cmp    QWORD PTR [rsi],0x0
    0x261d806: sete   al
    0x261d809: lea    eax,[rax+rax*4]
    0x261d80c: ret
    */
    throw "TODO: reconstruct 0x261d800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>
// XP2 pending 0x261db30
GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::EffectFactory() {
    /* XP2 assembly
    0x261db30: push   r14
    0x261db32: push   rbx
    0x261db33: push   rax
    0x261db34: mov    rbx,rdi
    0x261db37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261db3c: mov    rax,QWORD PTR [rip+0x14ec0c5]        # 3b09c08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>+0x64550>
    0x261db43: add    rax,0x10
    0x261db47: mov    QWORD PTR [rbx],rax
    0x261db4a: lea    rdi,[rip+0x88696d]        # 2ea44be <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed8e>
    0x261db51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261db56: mov    DWORD PTR [rbx+0x8],eax
    0x261db59: add    rsp,0x8
    0x261db5d: pop    rbx
    0x261db5e: pop    r14
    0x261db60: ret
    0x261db61: mov    r14,rax
    0x261db64: mov    rdi,rbx
    0x261db67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261db6c: mov    rdi,r14
    0x261db6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261db30";
}
// XP2 pending 0x261dc50
GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::~EffectFactory() {
    /* XP2 assembly
    0x261dc50: push   rbx
    0x261dc51: mov    rbx,rdi
    0x261dc54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261dc59: mov    rdi,rbx
    0x261dc5c: pop    rbx
    0x261dc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261dc50";
}
// XP2 pending 0x261dc70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::GetTypeId() const {
    /* XP2 assembly
    0x261dc70: mov    eax,DWORD PTR [rdi+0x8]
    0x261dc73: ret
    */
    throw "TODO: reconstruct 0x261dc70";
}
// XP2 pending 0x261dc80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::GetTypeName() const {
    /* XP2 assembly
    0x261dc80: lea    rax,[rip+0x886837]        # 2ea44be <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed8e>
    0x261dc87: ret
    */
    throw "TODO: reconstruct 0x261dc80";
}
// XP2 pending 0x261dc90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261dc90: mov    rdi,rsi
    0x261dc93: jmp    1e809b0 <GameEffects::Effects::GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x261dc90";
}
// XP2 pending 0x261dca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261dca0: mov    al,0x1
    0x261dca2: ret
    */
    throw "TODO: reconstruct 0x261dca0";
}
// XP2 pending 0x261dcb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261dcb0: push   r15
    0x261dcb2: push   r14
    0x261dcb4: push   rbx
    0x261dcb5: sub    rsp,0x20
    0x261dcb9: mov    r14,rdx
    0x261dcbc: mov    rbx,rdi
    0x261dcbf: lea    r15,[rsp+0x8]
    0x261dcc4: mov    rdi,r15
    0x261dcc7: call   1e6e610 <GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::Allocator()@plt>
    0x261dccc: lea    rdi,[rsp+0x10]
    0x261dcd1: mov    rsi,r15
    0x261dcd4: call   1e2f320 <std::__1::shared_ptr<GameEffects::Effects::GoldenAgeTradeRouteCapacity> std::__1::shared_ptr<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> const&)@plt>
    0x261dcd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x261dcde: test   rdi,rdi
    0x261dce1: je     261dd06
    0x261dce3: mov    rsi,r14
    0x261dce6: call   1e32960 <GameEffects::Effects::GoldenAgeTradeRouteCapacity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261dceb: mov    rax,QWORD PTR [rsp+0x10]
    0x261dcf0: mov    QWORD PTR [rbx],rax
    0x261dcf3: mov    rax,QWORD PTR [rsp+0x18]
    0x261dcf8: mov    QWORD PTR [rbx+0x8],rax
    0x261dcfc: xorps  xmm0,xmm0
    0x261dcff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261dd04: jmp    261dd0c
    0x261dd06: xorps  xmm0,xmm0
    0x261dd09: movups XMMWORD PTR [rbx],xmm0
    0x261dd0c: lea    rdi,[rsp+0x10]
    0x261dd11: call   1f22850 <std::__1::shared_ptr<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::~shared_ptr()@plt>
    0x261dd16: lea    rdi,[rsp+0x8]
    0x261dd1b: call   1f29a70 <GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::~Allocator()@plt>
    0x261dd20: mov    rax,rbx
    0x261dd23: add    rsp,0x20
    0x261dd27: pop    rbx
    0x261dd28: pop    r14
    0x261dd2a: pop    r15
    0x261dd2c: ret
    0x261dd2d: mov    rbx,rax
    0x261dd30: lea    rdi,[rsp+0x10]
    0x261dd35: call   1f22850 <std::__1::shared_ptr<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::~shared_ptr()@plt>
    0x261dd3a: jmp    261dd3f
    0x261dd3c: mov    rbx,rax
    0x261dd3f: lea    rdi,[rsp+0x8]
    0x261dd44: call   1f29a70 <GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::~Allocator()@plt>
    0x261dd49: mov    rdi,rbx
    0x261dd4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261dcb0";
}
// XP2 pending 0x261dd60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261dd60: xor    eax,eax
    0x261dd62: cmp    QWORD PTR [rsi],0x0
    0x261dd66: sete   al
    0x261dd69: lea    eax,[rax+rax*4]
    0x261dd6c: ret
    */
    throw "TODO: reconstruct 0x261dd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>
// XP2 pending 0x259efc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::EffectFactory() {
    /* XP2 assembly
    0x259efc0: push   r14
    0x259efc2: push   rbx
    0x259efc3: push   rax
    0x259efc4: mov    rbx,rdi
    0x259efc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259efcc: mov    rax,QWORD PTR [rip+0x156eb1d]        # 3b0daf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>+0x76488>
    0x259efd3: add    rax,0x10
    0x259efd7: mov    QWORD PTR [rbx],rax
    0x259efda: lea    rdi,[rip+0x874820]        # 2e13801 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d51>
    0x259efe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259efe6: mov    DWORD PTR [rbx+0x8],eax
    0x259efe9: add    rsp,0x8
    0x259efed: pop    rbx
    0x259efee: pop    r14
    0x259eff0: ret
    0x259eff1: mov    r14,rax
    0x259eff4: mov    rdi,rbx
    0x259eff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259effc: mov    rdi,r14
    0x259efff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259efc0";
}
// XP2 pending 0x259f0e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::~EffectFactory() {
    /* XP2 assembly
    0x259f0e0: push   rbx
    0x259f0e1: mov    rbx,rdi
    0x259f0e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259f0e9: mov    rdi,rbx
    0x259f0ec: pop    rbx
    0x259f0ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259f0e0";
}
// XP2 pending 0x259f100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::GetTypeId() const {
    /* XP2 assembly
    0x259f100: mov    eax,DWORD PTR [rdi+0x8]
    0x259f103: ret
    */
    throw "TODO: reconstruct 0x259f100";
}
// XP2 pending 0x259f110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::GetTypeName() const {
    /* XP2 assembly
    0x259f110: lea    rax,[rip+0x8746ea]        # 2e13801 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d51>
    0x259f117: ret
    */
    throw "TODO: reconstruct 0x259f110";
}
// XP2 pending 0x259f120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259f120: ret
    */
    throw "TODO: reconstruct 0x259f120";
}
// XP2 pending 0x259f130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259f130: mov    al,0x1
    0x259f132: ret
    */
    throw "TODO: reconstruct 0x259f130";
}
// XP2 pending 0x259f140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259f140: push   r14
    0x259f142: push   rbx
    0x259f143: sub    rsp,0x28
    0x259f147: mov    rbx,rdi
    0x259f14a: lea    r14,[rsp+0x8]
    0x259f14f: mov    rdi,r14
    0x259f152: call   1f52d70 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::Allocator()@plt>
    0x259f157: lea    rdi,[rsp+0x10]
    0x259f15c: mov    rsi,r14
    0x259f15f: call   1f2ad50 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>>(GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> const&)@plt>
    0x259f164: cmp    QWORD PTR [rsp+0x10],0x0
    0x259f16a: je     259f187
    0x259f16c: mov    rax,QWORD PTR [rsp+0x10]
    0x259f171: mov    QWORD PTR [rbx],rax
    0x259f174: mov    rax,QWORD PTR [rsp+0x18]
    0x259f179: mov    QWORD PTR [rbx+0x8],rax
    0x259f17d: xorps  xmm0,xmm0
    0x259f180: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259f185: jmp    259f18d
    0x259f187: xorps  xmm0,xmm0
    0x259f18a: movups XMMWORD PTR [rbx],xmm0
    0x259f18d: lea    rdi,[rsp+0x10]
    0x259f192: call   1e5b1c0 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::~shared_ptr()@plt>
    0x259f197: lea    rdi,[rsp+0x8]
    0x259f19c: call   1f390d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::~Allocator()@plt>
    0x259f1a1: mov    rax,rbx
    0x259f1a4: add    rsp,0x28
    0x259f1a8: pop    rbx
    0x259f1a9: pop    r14
    0x259f1ab: ret
    0x259f1ac: mov    rbx,rax
    0x259f1af: lea    rdi,[rsp+0x8]
    0x259f1b4: call   1f390d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::~Allocator()@plt>
    0x259f1b9: mov    rdi,rbx
    0x259f1bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259f140";
}
// XP2 pending 0x259f1d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259f1d0: xor    eax,eax
    0x259f1d2: cmp    QWORD PTR [rsi],0x0
    0x259f1d6: sete   al
    0x259f1d9: lea    eax,[rax+rax*4]
    0x259f1dc: ret
    */
    throw "TODO: reconstruct 0x259f1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>
// XP2 pending 0x261e090
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::EffectFactory() {
    /* XP2 assembly
    0x261e090: push   r14
    0x261e092: push   rbx
    0x261e093: push   rax
    0x261e094: mov    rbx,rdi
    0x261e097: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261e09c: mov    rax,QWORD PTR [rip+0x14eb9f5]        # 3b09a98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>+0x64320>
    0x261e0a3: add    rax,0x10
    0x261e0a7: mov    QWORD PTR [rbx],rax
    0x261e0aa: lea    rdi,[rip+0x7f5785]        # 2e13836 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d86>
    0x261e0b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261e0b6: mov    DWORD PTR [rbx+0x8],eax
    0x261e0b9: add    rsp,0x8
    0x261e0bd: pop    rbx
    0x261e0be: pop    r14
    0x261e0c0: ret
    0x261e0c1: mov    r14,rax
    0x261e0c4: mov    rdi,rbx
    0x261e0c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261e0cc: mov    rdi,r14
    0x261e0cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261e090";
}
// XP2 pending 0x261e1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::~EffectFactory() {
    /* XP2 assembly
    0x261e1b0: push   rbx
    0x261e1b1: mov    rbx,rdi
    0x261e1b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261e1b9: mov    rdi,rbx
    0x261e1bc: pop    rbx
    0x261e1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261e1b0";
}
// XP2 pending 0x261e1d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::GetTypeId() const {
    /* XP2 assembly
    0x261e1d0: mov    eax,DWORD PTR [rdi+0x8]
    0x261e1d3: ret
    */
    throw "TODO: reconstruct 0x261e1d0";
}
// XP2 pending 0x261e1e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::GetTypeName() const {
    /* XP2 assembly
    0x261e1e0: lea    rax,[rip+0x7f564f]        # 2e13836 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d86>
    0x261e1e7: ret
    */
    throw "TODO: reconstruct 0x261e1e0";
}
// XP2 pending 0x261e1f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261e1f0: ret
    */
    throw "TODO: reconstruct 0x261e1f0";
}
// XP2 pending 0x261e200
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261e200: mov    al,0x1
    0x261e202: ret
    */
    throw "TODO: reconstruct 0x261e200";
}
// XP2 pending 0x261e210
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261e210: push   r14
    0x261e212: push   rbx
    0x261e213: sub    rsp,0x28
    0x261e217: mov    rbx,rdi
    0x261e21a: lea    r14,[rsp+0x8]
    0x261e21f: mov    rdi,r14
    0x261e222: call   1fabac0 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::Allocator()@plt>
    0x261e227: lea    rdi,[rsp+0x10]
    0x261e22c: mov    rsi,r14
    0x261e22f: call   1f3f4f0 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>>(GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> const&)@plt>
    0x261e234: cmp    QWORD PTR [rsp+0x10],0x0
    0x261e23a: je     261e257
    0x261e23c: mov    rax,QWORD PTR [rsp+0x10]
    0x261e241: mov    QWORD PTR [rbx],rax
    0x261e244: mov    rax,QWORD PTR [rsp+0x18]
    0x261e249: mov    QWORD PTR [rbx+0x8],rax
    0x261e24d: xorps  xmm0,xmm0
    0x261e250: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261e255: jmp    261e25d
    0x261e257: xorps  xmm0,xmm0
    0x261e25a: movups XMMWORD PTR [rbx],xmm0
    0x261e25d: lea    rdi,[rsp+0x10]
    0x261e262: call   1eae4b0 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::~shared_ptr()@plt>
    0x261e267: lea    rdi,[rsp+0x8]
    0x261e26c: call   1e7d630 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::~Allocator()@plt>
    0x261e271: mov    rax,rbx
    0x261e274: add    rsp,0x28
    0x261e278: pop    rbx
    0x261e279: pop    r14
    0x261e27b: ret
    0x261e27c: mov    rbx,rax
    0x261e27f: lea    rdi,[rsp+0x8]
    0x261e284: call   1e7d630 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::~Allocator()@plt>
    0x261e289: mov    rdi,rbx
    0x261e28c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261e210";
}
// XP2 pending 0x261e2a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261e2a0: xor    eax,eax
    0x261e2a2: cmp    QWORD PTR [rsi],0x0
    0x261e2a6: sete   al
    0x261e2a9: lea    eax,[rax+rax*4]
    0x261e2ac: ret
    */
    throw "TODO: reconstruct 0x261e2a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>
// XP2 pending 0x259f500
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::EffectFactory() {
    /* XP2 assembly
    0x259f500: push   r14
    0x259f502: push   rbx
    0x259f503: push   rax
    0x259f504: mov    rbx,rdi
    0x259f507: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259f50c: mov    rax,QWORD PTR [rip+0x157db5d]        # 3b1d070 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>+0x85948>
    0x259f513: add    rax,0x10
    0x259f517: mov    QWORD PTR [rbx],rax
    0x259f51a: lea    rdi,[rip+0x87434c]        # 2e1386d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1dbd>
    0x259f521: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259f526: mov    DWORD PTR [rbx+0x8],eax
    0x259f529: add    rsp,0x8
    0x259f52d: pop    rbx
    0x259f52e: pop    r14
    0x259f530: ret
    0x259f531: mov    r14,rax
    0x259f534: mov    rdi,rbx
    0x259f537: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259f53c: mov    rdi,r14
    0x259f53f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259f500";
}
// XP2 pending 0x259f620
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::~EffectFactory() {
    /* XP2 assembly
    0x259f620: push   rbx
    0x259f621: mov    rbx,rdi
    0x259f624: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259f629: mov    rdi,rbx
    0x259f62c: pop    rbx
    0x259f62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259f620";
}
// XP2 pending 0x259f640
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::GetTypeId() const {
    /* XP2 assembly
    0x259f640: mov    eax,DWORD PTR [rdi+0x8]
    0x259f643: ret
    */
    throw "TODO: reconstruct 0x259f640";
}
// XP2 pending 0x259f650
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::GetTypeName() const {
    /* XP2 assembly
    0x259f650: lea    rax,[rip+0x874216]        # 2e1386d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1dbd>
    0x259f657: ret
    */
    throw "TODO: reconstruct 0x259f650";
}
// XP2 pending 0x259f660
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259f660: ret
    */
    throw "TODO: reconstruct 0x259f660";
}
// XP2 pending 0x259f670
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259f670: mov    al,0x1
    0x259f672: ret
    */
    throw "TODO: reconstruct 0x259f670";
}
// XP2 pending 0x259f680
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259f680: push   r15
    0x259f682: push   r14
    0x259f684: push   rbx
    0x259f685: sub    rsp,0x20
    0x259f689: mov    r14,rdx
    0x259f68c: mov    rbx,rdi
    0x259f68f: lea    r15,[rsp+0x8]
    0x259f694: mov    rdi,r15
    0x259f697: call   1e67020 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::Allocator()@plt>
    0x259f69c: lea    rdi,[rsp+0x10]
    0x259f6a1: mov    rsi,r15
    0x259f6a4: call   1e2dcc0 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGranted> std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGranted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>>(GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> const&)@plt>
    0x259f6a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x259f6ae: test   rdi,rdi
    0x259f6b1: je     259f6d6
    0x259f6b3: mov    rsi,r14
    0x259f6b6: call   1e447a0 <GameEffects::Effects::GovernorAdjustCityTokensGranted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259f6bb: mov    rax,QWORD PTR [rsp+0x10]
    0x259f6c0: mov    QWORD PTR [rbx],rax
    0x259f6c3: mov    rax,QWORD PTR [rsp+0x18]
    0x259f6c8: mov    QWORD PTR [rbx+0x8],rax
    0x259f6cc: xorps  xmm0,xmm0
    0x259f6cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259f6d4: jmp    259f6dc
    0x259f6d6: xorps  xmm0,xmm0
    0x259f6d9: movups XMMWORD PTR [rbx],xmm0
    0x259f6dc: lea    rdi,[rsp+0x10]
    0x259f6e1: call   1f17b60 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGranted>::~shared_ptr()@plt>
    0x259f6e6: lea    rdi,[rsp+0x8]
    0x259f6eb: call   1f90b80 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::~Allocator()@plt>
    0x259f6f0: mov    rax,rbx
    0x259f6f3: add    rsp,0x20
    0x259f6f7: pop    rbx
    0x259f6f8: pop    r14
    0x259f6fa: pop    r15
    0x259f6fc: ret
    0x259f6fd: mov    rbx,rax
    0x259f700: lea    rdi,[rsp+0x10]
    0x259f705: call   1f17b60 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGranted>::~shared_ptr()@plt>
    0x259f70a: jmp    259f70f
    0x259f70c: mov    rbx,rax
    0x259f70f: lea    rdi,[rsp+0x8]
    0x259f714: call   1f90b80 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::~Allocator()@plt>
    0x259f719: mov    rdi,rbx
    0x259f71c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259f680";
}
// XP2 pending 0x259f730
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259f730: xor    eax,eax
    0x259f732: cmp    QWORD PTR [rsi],0x0
    0x259f736: sete   al
    0x259f739: lea    eax,[rax+rax*4]
    0x259f73c: ret
    */
    throw "TODO: reconstruct 0x259f730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>
// XP2 pending 0x259fa60
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::EffectFactory() {
    /* XP2 assembly
    0x259fa60: push   r14
    0x259fa62: push   rbx
    0x259fa63: push   rax
    0x259fa64: mov    rbx,rdi
    0x259fa67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259fa6c: mov    rax,QWORD PTR [rip+0x157e6fd]        # 3b1e170 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>+0x86988>
    0x259fa73: add    rax,0x10
    0x259fa77: mov    QWORD PTR [rbx],rax
    0x259fa7a: lea    rdi,[rip+0x873e17]        # 2e13898 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1de8>
    0x259fa81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259fa86: mov    DWORD PTR [rbx+0x8],eax
    0x259fa89: add    rsp,0x8
    0x259fa8d: pop    rbx
    0x259fa8e: pop    r14
    0x259fa90: ret
    0x259fa91: mov    r14,rax
    0x259fa94: mov    rdi,rbx
    0x259fa97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259fa9c: mov    rdi,r14
    0x259fa9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259fa60";
}
// XP2 pending 0x259fb80
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::~EffectFactory() {
    /* XP2 assembly
    0x259fb80: push   rbx
    0x259fb81: mov    rbx,rdi
    0x259fb84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259fb89: mov    rdi,rbx
    0x259fb8c: pop    rbx
    0x259fb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259fb80";
}
// XP2 pending 0x259fba0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::GetTypeId() const {
    /* XP2 assembly
    0x259fba0: mov    eax,DWORD PTR [rdi+0x8]
    0x259fba3: ret
    */
    throw "TODO: reconstruct 0x259fba0";
}
// XP2 pending 0x259fbb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::GetTypeName() const {
    /* XP2 assembly
    0x259fbb0: lea    rax,[rip+0x873ce1]        # 2e13898 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1de8>
    0x259fbb7: ret
    */
    throw "TODO: reconstruct 0x259fbb0";
}
// XP2 pending 0x259fbc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259fbc0: ret
    */
    throw "TODO: reconstruct 0x259fbc0";
}
// XP2 pending 0x259fbd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259fbd0: mov    al,0x1
    0x259fbd2: ret
    */
    throw "TODO: reconstruct 0x259fbd0";
}
// XP2 pending 0x259fbe0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259fbe0: push   r15
    0x259fbe2: push   r14
    0x259fbe4: push   rbx
    0x259fbe5: sub    rsp,0x20
    0x259fbe9: mov    r14,rdx
    0x259fbec: mov    rbx,rdi
    0x259fbef: lea    r15,[rsp+0x8]
    0x259fbf4: mov    rdi,r15
    0x259fbf7: call   1f5a540 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::Allocator()@plt>
    0x259fbfc: lea    rdi,[rsp+0x10]
    0x259fc01: mov    rsi,r15
    0x259fc04: call   1f20430 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> const&)@plt>
    0x259fc09: mov    rdi,QWORD PTR [rsp+0x10]
    0x259fc0e: test   rdi,rdi
    0x259fc11: je     259fc36
    0x259fc13: mov    rsi,r14
    0x259fc16: call   1faf520 <GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259fc1b: mov    rax,QWORD PTR [rsp+0x10]
    0x259fc20: mov    QWORD PTR [rbx],rax
    0x259fc23: mov    rax,QWORD PTR [rsp+0x18]
    0x259fc28: mov    QWORD PTR [rbx+0x8],rax
    0x259fc2c: xorps  xmm0,xmm0
    0x259fc2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259fc34: jmp    259fc3c
    0x259fc36: xorps  xmm0,xmm0
    0x259fc39: movups XMMWORD PTR [rbx],xmm0
    0x259fc3c: lea    rdi,[rsp+0x10]
    0x259fc41: call   1e25070 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::~shared_ptr()@plt>
    0x259fc46: lea    rdi,[rsp+0x8]
    0x259fc4b: call   1f7dff0 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::~Allocator()@plt>
    0x259fc50: mov    rax,rbx
    0x259fc53: add    rsp,0x20
    0x259fc57: pop    rbx
    0x259fc58: pop    r14
    0x259fc5a: pop    r15
    0x259fc5c: ret
    0x259fc5d: mov    rbx,rax
    0x259fc60: lea    rdi,[rsp+0x10]
    0x259fc65: call   1e25070 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::~shared_ptr()@plt>
    0x259fc6a: jmp    259fc6f
    0x259fc6c: mov    rbx,rax
    0x259fc6f: lea    rdi,[rsp+0x8]
    0x259fc74: call   1f7dff0 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::~Allocator()@plt>
    0x259fc79: mov    rdi,rbx
    0x259fc7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259fbe0";
}
// XP2 pending 0x259fc90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259fc90: xor    eax,eax
    0x259fc92: cmp    QWORD PTR [rsi],0x0
    0x259fc96: sete   al
    0x259fc99: lea    eax,[rax+rax*4]
    0x259fc9c: ret
    */
    throw "TODO: reconstruct 0x259fc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>
// XP2 pending 0x259ffc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::EffectFactory() {
    /* XP2 assembly
    0x259ffc0: push   r14
    0x259ffc2: push   rbx
    0x259ffc3: push   rax
    0x259ffc4: mov    rbx,rdi
    0x259ffc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259ffcc: mov    rax,QWORD PTR [rip+0x15686ed]        # 3b086c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>+0x70e18>
    0x259ffd3: add    rax,0x10
    0x259ffd7: mov    QWORD PTR [rbx],rax
    0x259ffda: lea    rdi,[rip+0x8ff488]        # 2e9f469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d39>
    0x259ffe1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x259ffe6: mov    DWORD PTR [rbx+0x8],eax
    0x259ffe9: add    rsp,0x8
    0x259ffed: pop    rbx
    0x259ffee: pop    r14
    0x259fff0: ret
    0x259fff1: mov    r14,rax
    0x259fff4: mov    rdi,rbx
    0x259fff7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259fffc: mov    rdi,r14
    0x259ffff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259ffc0";
}
// XP2 pending 0x25a00e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::~EffectFactory() {
    /* XP2 assembly
    0x25a00e0: push   rbx
    0x25a00e1: mov    rbx,rdi
    0x25a00e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a00e9: mov    rdi,rbx
    0x25a00ec: pop    rbx
    0x25a00ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a00e0";
}
// XP2 pending 0x25a0100
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::GetTypeId() const {
    /* XP2 assembly
    0x25a0100: mov    eax,DWORD PTR [rdi+0x8]
    0x25a0103: ret
    */
    throw "TODO: reconstruct 0x25a0100";
}
// XP2 pending 0x25a0110
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::GetTypeName() const {
    /* XP2 assembly
    0x25a0110: lea    rax,[rip+0x8ff352]        # 2e9f469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d39>
    0x25a0117: ret
    */
    throw "TODO: reconstruct 0x25a0110";
}
// XP2 pending 0x25a0120
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a0120: ret
    */
    throw "TODO: reconstruct 0x25a0120";
}
// XP2 pending 0x25a0130
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a0130: mov    al,0x1
    0x25a0132: ret
    */
    throw "TODO: reconstruct 0x25a0130";
}
// XP2 pending 0x25a0140
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a0140: push   r15
    0x25a0142: push   r14
    0x25a0144: push   rbx
    0x25a0145: sub    rsp,0x20
    0x25a0149: mov    r14,rdx
    0x25a014c: mov    rbx,rdi
    0x25a014f: lea    r15,[rsp+0x8]
    0x25a0154: mov    rdi,r15
    0x25a0157: call   1e08b20 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::Allocator()@plt>
    0x25a015c: lea    rdi,[rsp+0x10]
    0x25a0161: mov    rsi,r15
    0x25a0164: call   1e89f60 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustIdentityPerTitle> std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>>(GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> const&)@plt>
    0x25a0169: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a016e: test   rdi,rdi
    0x25a0171: je     25a0196
    0x25a0173: mov    rsi,r14
    0x25a0176: call   1e4dc30 <GameEffects::Effects::GovernorAdjustIdentityPerTitle::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a017b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a0180: mov    QWORD PTR [rbx],rax
    0x25a0183: mov    rax,QWORD PTR [rsp+0x18]
    0x25a0188: mov    QWORD PTR [rbx+0x8],rax
    0x25a018c: xorps  xmm0,xmm0
    0x25a018f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a0194: jmp    25a019c
    0x25a0196: xorps  xmm0,xmm0
    0x25a0199: movups XMMWORD PTR [rbx],xmm0
    0x25a019c: lea    rdi,[rsp+0x10]
    0x25a01a1: call   1f94b00 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::~shared_ptr()@plt>
    0x25a01a6: lea    rdi,[rsp+0x8]
    0x25a01ab: call   1ec3420 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::~Allocator()@plt>
    0x25a01b0: mov    rax,rbx
    0x25a01b3: add    rsp,0x20
    0x25a01b7: pop    rbx
    0x25a01b8: pop    r14
    0x25a01ba: pop    r15
    0x25a01bc: ret
    0x25a01bd: mov    rbx,rax
    0x25a01c0: lea    rdi,[rsp+0x10]
    0x25a01c5: call   1f94b00 <std::__1::shared_ptr<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::~shared_ptr()@plt>
    0x25a01ca: jmp    25a01cf
    0x25a01cc: mov    rbx,rax
    0x25a01cf: lea    rdi,[rsp+0x8]
    0x25a01d4: call   1ec3420 <GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::~Allocator()@plt>
    0x25a01d9: mov    rdi,rbx
    0x25a01dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a0140";
}
// XP2 pending 0x25a01f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a01f0: xor    eax,eax
    0x25a01f2: cmp    QWORD PTR [rsi],0x0
    0x25a01f6: sete   al
    0x25a01f9: lea    eax,[rax+rax*4]
    0x25a01fc: ret
    */
    throw "TODO: reconstruct 0x25a01f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>
// XP2 pending 0x24e1510
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::EffectFactory() {
    /* XP2 assembly
    0x24e1510: push   r14
    0x24e1512: push   rbx
    0x24e1513: push   rax
    0x24e1514: mov    rbx,rdi
    0x24e1517: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e151c: mov    rax,QWORD PTR [rip+0x162ef1d]        # 3b10440 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>+0x8c658>
    0x24e1523: add    rax,0x10
    0x24e1527: mov    QWORD PTR [rbx],rax
    0x24e152a: lea    rdi,[rip+0x93239b]        # 2e138cc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e1c>
    0x24e1531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e1536: mov    DWORD PTR [rbx+0x8],eax
    0x24e1539: add    rsp,0x8
    0x24e153d: pop    rbx
    0x24e153e: pop    r14
    0x24e1540: ret
    0x24e1541: mov    r14,rax
    0x24e1544: mov    rdi,rbx
    0x24e1547: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e154c: mov    rdi,r14
    0x24e154f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1510";
}
// XP2 pending 0x24e1630
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::~EffectFactory() {
    /* XP2 assembly
    0x24e1630: push   rbx
    0x24e1631: mov    rbx,rdi
    0x24e1634: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e1639: mov    rdi,rbx
    0x24e163c: pop    rbx
    0x24e163d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e1630";
}
// XP2 pending 0x24e1650
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::GetTypeId() const {
    /* XP2 assembly
    0x24e1650: mov    eax,DWORD PTR [rdi+0x8]
    0x24e1653: ret
    */
    throw "TODO: reconstruct 0x24e1650";
}
// XP2 pending 0x24e1660
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::GetTypeName() const {
    /* XP2 assembly
    0x24e1660: lea    rax,[rip+0x932265]        # 2e138cc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e1c>
    0x24e1667: ret
    */
    throw "TODO: reconstruct 0x24e1660";
}
// XP2 pending 0x24e1670
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e1670: ret
    */
    throw "TODO: reconstruct 0x24e1670";
}
// XP2 pending 0x24e1680
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e1680: mov    al,0x1
    0x24e1682: ret
    */
    throw "TODO: reconstruct 0x24e1680";
}
// XP2 pending 0x24e1690
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e1690: push   r15
    0x24e1692: push   r14
    0x24e1694: push   rbx
    0x24e1695: sub    rsp,0x20
    0x24e1699: mov    r14,rdx
    0x24e169c: mov    rbx,rdi
    0x24e169f: lea    r15,[rsp+0x8]
    0x24e16a4: mov    rdi,r15
    0x24e16a7: call   1e09ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>::Allocator()@plt>
    0x24e16ac: lea    rdi,[rsp+0x10]
    0x24e16b1: mov    rsi,r15
    0x24e16b4: call   1f56730 <std::__1::shared_ptr<GameEffects::Effects::GrantAbility> std::__1::shared_ptr<GameEffects::Effects::GrantAbility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> const&)@plt>
    0x24e16b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e16be: test   rdi,rdi
    0x24e16c1: je     24e16e6
    0x24e16c3: mov    rsi,r14
    0x24e16c6: call   1f7d7d0 <GameEffects::Effects::GrantAbility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e16cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e16d0: mov    QWORD PTR [rbx],rax
    0x24e16d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e16d8: mov    QWORD PTR [rbx+0x8],rax
    0x24e16dc: xorps  xmm0,xmm0
    0x24e16df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e16e4: jmp    24e16ec
    0x24e16e6: xorps  xmm0,xmm0
    0x24e16e9: movups XMMWORD PTR [rbx],xmm0
    0x24e16ec: lea    rdi,[rsp+0x10]
    0x24e16f1: call   1f67980 <std::__1::shared_ptr<GameEffects::Effects::GrantAbility>::~shared_ptr()@plt>
    0x24e16f6: lea    rdi,[rsp+0x8]
    0x24e16fb: call   1f11d80 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>::~Allocator()@plt>
    0x24e1700: mov    rax,rbx
    0x24e1703: add    rsp,0x20
    0x24e1707: pop    rbx
    0x24e1708: pop    r14
    0x24e170a: pop    r15
    0x24e170c: ret
    0x24e170d: mov    rbx,rax
    0x24e1710: lea    rdi,[rsp+0x10]
    0x24e1715: call   1f67980 <std::__1::shared_ptr<GameEffects::Effects::GrantAbility>::~shared_ptr()@plt>
    0x24e171a: jmp    24e171f
    0x24e171c: mov    rbx,rax
    0x24e171f: lea    rdi,[rsp+0x8]
    0x24e1724: call   1f11d80 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>::~Allocator()@plt>
    0x24e1729: mov    rdi,rbx
    0x24e172c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1690";
}
// XP2 pending 0x24e1740
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAbility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e1740: xor    eax,eax
    0x24e1742: cmp    QWORD PTR [rsi],0x0
    0x24e1746: sete   al
    0x24e1749: lea    eax,[rax+rax*4]
    0x24e174c: ret
    */
    throw "TODO: reconstruct 0x24e1740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>
// XP2 pending 0x24e1a70
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::EffectFactory() {
    /* XP2 assembly
    0x24e1a70: push   r14
    0x24e1a72: push   rbx
    0x24e1a73: push   rax
    0x24e1a74: mov    rbx,rdi
    0x24e1a77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e1a7c: mov    rax,QWORD PTR [rip+0x16344e5]        # 3b15f68 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>+0x920c0>
    0x24e1a83: add    rax,0x10
    0x24e1a87: mov    QWORD PTR [rbx],rax
    0x24e1a8a: lea    rdi,[rip+0x9b9340]        # 2e9add1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56a1>
    0x24e1a91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e1a96: mov    DWORD PTR [rbx+0x8],eax
    0x24e1a99: add    rsp,0x8
    0x24e1a9d: pop    rbx
    0x24e1a9e: pop    r14
    0x24e1aa0: ret
    0x24e1aa1: mov    r14,rax
    0x24e1aa4: mov    rdi,rbx
    0x24e1aa7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e1aac: mov    rdi,r14
    0x24e1aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1a70";
}
// XP2 pending 0x24e1b90
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::~EffectFactory() {
    /* XP2 assembly
    0x24e1b90: push   rbx
    0x24e1b91: mov    rbx,rdi
    0x24e1b94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e1b99: mov    rdi,rbx
    0x24e1b9c: pop    rbx
    0x24e1b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e1b90";
}
// XP2 pending 0x24e1bb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::GetTypeId() const {
    /* XP2 assembly
    0x24e1bb0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e1bb3: ret
    */
    throw "TODO: reconstruct 0x24e1bb0";
}
// XP2 pending 0x24e1bc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::GetTypeName() const {
    /* XP2 assembly
    0x24e1bc0: lea    rax,[rip+0x9b920a]        # 2e9add1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56a1>
    0x24e1bc7: ret
    */
    throw "TODO: reconstruct 0x24e1bc0";
}
// XP2 pending 0x24e1bd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e1bd0: ret
    */
    throw "TODO: reconstruct 0x24e1bd0";
}
// XP2 pending 0x24e1be0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e1be0: mov    al,0x1
    0x24e1be2: ret
    */
    throw "TODO: reconstruct 0x24e1be0";
}
// XP2 pending 0x24e1bf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e1bf0: push   r15
    0x24e1bf2: push   r14
    0x24e1bf4: push   rbx
    0x24e1bf5: sub    rsp,0x20
    0x24e1bf9: mov    r14,rdx
    0x24e1bfc: mov    rbx,rdi
    0x24e1bff: lea    r15,[rsp+0x8]
    0x24e1c04: mov    rdi,r15
    0x24e1c07: call   1e4e650 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAirSlots>::Allocator()@plt>
    0x24e1c0c: lea    rdi,[rsp+0x10]
    0x24e1c11: mov    rsi,r15
    0x24e1c14: call   1f296f0 <std::__1::shared_ptr<GameEffects::Effects::GrantAirSlots> std::__1::shared_ptr<GameEffects::Effects::GrantAirSlots>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantAirSlots>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantAirSlots> const&)@plt>
    0x24e1c19: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e1c1e: test   rdi,rdi
    0x24e1c21: je     24e1c46
    0x24e1c23: mov    rsi,r14
    0x24e1c26: call   1e1d880 <GameEffects::Effects::GrantAirSlots::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e1c2b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e1c30: mov    QWORD PTR [rbx],rax
    0x24e1c33: mov    rax,QWORD PTR [rsp+0x18]
    0x24e1c38: mov    QWORD PTR [rbx+0x8],rax
    0x24e1c3c: xorps  xmm0,xmm0
    0x24e1c3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e1c44: jmp    24e1c4c
    0x24e1c46: xorps  xmm0,xmm0
    0x24e1c49: movups XMMWORD PTR [rbx],xmm0
    0x24e1c4c: lea    rdi,[rsp+0x10]
    0x24e1c51: call   1e8c690 <std::__1::shared_ptr<GameEffects::Effects::GrantAirSlots>::~shared_ptr()@plt>
    0x24e1c56: lea    rdi,[rsp+0x8]
    0x24e1c5b: call   1eac950 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAirSlots>::~Allocator()@plt>
    0x24e1c60: mov    rax,rbx
    0x24e1c63: add    rsp,0x20
    0x24e1c67: pop    rbx
    0x24e1c68: pop    r14
    0x24e1c6a: pop    r15
    0x24e1c6c: ret
    0x24e1c6d: mov    rbx,rax
    0x24e1c70: lea    rdi,[rsp+0x10]
    0x24e1c75: call   1e8c690 <std::__1::shared_ptr<GameEffects::Effects::GrantAirSlots>::~shared_ptr()@plt>
    0x24e1c7a: jmp    24e1c7f
    0x24e1c7c: mov    rbx,rax
    0x24e1c7f: lea    rdi,[rsp+0x8]
    0x24e1c84: call   1eac950 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAirSlots>::~Allocator()@plt>
    0x24e1c89: mov    rdi,rbx
    0x24e1c8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1bf0";
}
// XP2 pending 0x24e1ca0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAirSlots>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e1ca0: xor    eax,eax
    0x24e1ca2: cmp    QWORD PTR [rsi],0x0
    0x24e1ca6: sete   al
    0x24e1ca9: lea    eax,[rax+rax*4]
    0x24e1cac: ret
    */
    throw "TODO: reconstruct 0x24e1ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>
// XP2 pending 0x24e1fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::EffectFactory() {
    /* XP2 assembly
    0x24e1fd0: push   r14
    0x24e1fd2: push   rbx
    0x24e1fd3: push   rax
    0x24e1fd4: mov    rbx,rdi
    0x24e1fd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e1fdc: mov    rax,QWORD PTR [rip+0x163f5cd]        # 3b215b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>+0x9d648>
    0x24e1fe3: add    rax,0x10
    0x24e1fe7: mov    QWORD PTR [rbx],rax
    0x24e1fea: lea    rdi,[rip+0x9318f0]        # 2e138e1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e31>
    0x24e1ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e1ff6: mov    DWORD PTR [rbx+0x8],eax
    0x24e1ff9: add    rsp,0x8
    0x24e1ffd: pop    rbx
    0x24e1ffe: pop    r14
    0x24e2000: ret
    0x24e2001: mov    r14,rax
    0x24e2004: mov    rdi,rbx
    0x24e2007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e200c: mov    rdi,r14
    0x24e200f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e1fd0";
}
// XP2 pending 0x24e20f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::~EffectFactory() {
    /* XP2 assembly
    0x24e20f0: push   rbx
    0x24e20f1: mov    rbx,rdi
    0x24e20f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e20f9: mov    rdi,rbx
    0x24e20fc: pop    rbx
    0x24e20fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e20f0";
}
// XP2 pending 0x24e2110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::GetTypeId() const {
    /* XP2 assembly
    0x24e2110: mov    eax,DWORD PTR [rdi+0x8]
    0x24e2113: ret
    */
    throw "TODO: reconstruct 0x24e2110";
}
// XP2 pending 0x24e2120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::GetTypeName() const {
    /* XP2 assembly
    0x24e2120: lea    rax,[rip+0x9317ba]        # 2e138e1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e31>
    0x24e2127: ret
    */
    throw "TODO: reconstruct 0x24e2120";
}
// XP2 pending 0x24e2130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e2130: ret
    */
    throw "TODO: reconstruct 0x24e2130";
}
// XP2 pending 0x24e2140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e2140: mov    al,0x1
    0x24e2142: ret
    */
    throw "TODO: reconstruct 0x24e2140";
}
// XP2 pending 0x24e2150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e2150: push   r15
    0x24e2152: push   r14
    0x24e2154: push   rbx
    0x24e2155: sub    rsp,0x20
    0x24e2159: mov    r14,rdx
    0x24e215c: mov    rbx,rdi
    0x24e215f: lea    r15,[rsp+0x8]
    0x24e2164: mov    rdi,r15
    0x24e2167: call   1e34c90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAllTechnologyBoostByEra>::Allocator()@plt>
    0x24e216c: lea    rdi,[rsp+0x10]
    0x24e2171: mov    rsi,r15
    0x24e2174: call   1f70f60 <std::__1::shared_ptr<GameEffects::Effects::GrantAllTechnologyBoostByEra> std::__1::shared_ptr<GameEffects::Effects::GrantAllTechnologyBoostByEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantAllTechnologyBoostByEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantAllTechnologyBoostByEra> const&)@plt>
    0x24e2179: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e217e: test   rdi,rdi
    0x24e2181: je     24e21a6
    0x24e2183: mov    rsi,r14
    0x24e2186: call   1f85610 <GameEffects::Effects::GrantAllTechnologyBoostByEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e218b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e2190: mov    QWORD PTR [rbx],rax
    0x24e2193: mov    rax,QWORD PTR [rsp+0x18]
    0x24e2198: mov    QWORD PTR [rbx+0x8],rax
    0x24e219c: xorps  xmm0,xmm0
    0x24e219f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e21a4: jmp    24e21ac
    0x24e21a6: xorps  xmm0,xmm0
    0x24e21a9: movups XMMWORD PTR [rbx],xmm0
    0x24e21ac: lea    rdi,[rsp+0x10]
    0x24e21b1: call   1e38ce0 <std::__1::shared_ptr<GameEffects::Effects::GrantAllTechnologyBoostByEra>::~shared_ptr()@plt>
    0x24e21b6: lea    rdi,[rsp+0x8]
    0x24e21bb: call   1e075d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAllTechnologyBoostByEra>::~Allocator()@plt>
    0x24e21c0: mov    rax,rbx
    0x24e21c3: add    rsp,0x20
    0x24e21c7: pop    rbx
    0x24e21c8: pop    r14
    0x24e21ca: pop    r15
    0x24e21cc: ret
    0x24e21cd: mov    rbx,rax
    0x24e21d0: lea    rdi,[rsp+0x10]
    0x24e21d5: call   1e38ce0 <std::__1::shared_ptr<GameEffects::Effects::GrantAllTechnologyBoostByEra>::~shared_ptr()@plt>
    0x24e21da: jmp    24e21df
    0x24e21dc: mov    rbx,rax
    0x24e21df: lea    rdi,[rsp+0x8]
    0x24e21e4: call   1e075d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantAllTechnologyBoostByEra>::~Allocator()@plt>
    0x24e21e9: mov    rdi,rbx
    0x24e21ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e2150";
}
// XP2 pending 0x24e2200
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e2200: xor    eax,eax
    0x24e2202: cmp    QWORD PTR [rsi],0x0
    0x24e2206: sete   al
    0x24e2209: lea    eax,[rax+rax*4]
    0x24e220c: ret
    */
    throw "TODO: reconstruct 0x24e2200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>
// XP2 pending 0x25a0520
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::EffectFactory() {
    /* XP2 assembly
    0x25a0520: push   r14
    0x25a0522: push   rbx
    0x25a0523: push   rax
    0x25a0524: mov    rbx,rdi
    0x25a0527: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a052c: mov    rax,QWORD PTR [rip+0x156d0f5]        # 3b0d628 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>+0x75cc0>
    0x25a0533: add    rax,0x10
    0x25a0537: mov    QWORD PTR [rbx],rax
    0x25a053a: lea    rdi,[rip+0x8fef53]        # 2e9f494 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d64>
    0x25a0541: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a0546: mov    DWORD PTR [rbx+0x8],eax
    0x25a0549: add    rsp,0x8
    0x25a054d: pop    rbx
    0x25a054e: pop    r14
    0x25a0550: ret
    0x25a0551: mov    r14,rax
    0x25a0554: mov    rdi,rbx
    0x25a0557: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a055c: mov    rdi,r14
    0x25a055f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a0520";
}
// XP2 pending 0x25a0640
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::~EffectFactory() {
    /* XP2 assembly
    0x25a0640: push   rbx
    0x25a0641: mov    rbx,rdi
    0x25a0644: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a0649: mov    rdi,rbx
    0x25a064c: pop    rbx
    0x25a064d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a0640";
}
// XP2 pending 0x25a0660
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::GetTypeId() const {
    /* XP2 assembly
    0x25a0660: mov    eax,DWORD PTR [rdi+0x8]
    0x25a0663: ret
    */
    throw "TODO: reconstruct 0x25a0660";
}
// XP2 pending 0x25a0670
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::GetTypeName() const {
    /* XP2 assembly
    0x25a0670: lea    rax,[rip+0x8fee1d]        # 2e9f494 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d64>
    0x25a0677: ret
    */
    throw "TODO: reconstruct 0x25a0670";
}
// XP2 pending 0x25a0680
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a0680: ret
    */
    throw "TODO: reconstruct 0x25a0680";
}
// XP2 pending 0x25a0690
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a0690: mov    al,0x1
    0x25a0692: ret
    */
    throw "TODO: reconstruct 0x25a0690";
}
// XP2 pending 0x25a06a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a06a0: push   r15
    0x25a06a2: push   r14
    0x25a06a4: push   rbx
    0x25a06a5: sub    rsp,0x20
    0x25a06a9: mov    r14,rdx
    0x25a06ac: mov    rbx,rdi
    0x25a06af: lea    r15,[rsp+0x8]
    0x25a06b4: mov    rdi,r15
    0x25a06b7: call   1eba630 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantBoostWithGreatPerson>::Allocator()@plt>
    0x25a06bc: lea    rdi,[rsp+0x10]
    0x25a06c1: mov    rsi,r15
    0x25a06c4: call   1eb1320 <std::__1::shared_ptr<GameEffects::Effects::GrantBoostWithGreatPerson> std::__1::shared_ptr<GameEffects::Effects::GrantBoostWithGreatPerson>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantBoostWithGreatPerson>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantBoostWithGreatPerson> const&)@plt>
    0x25a06c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a06ce: test   rdi,rdi
    0x25a06d1: je     25a06f6
    0x25a06d3: mov    rsi,r14
    0x25a06d6: call   1f6c470 <GameEffects::Effects::GrantBoostWithGreatPerson::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a06db: mov    rax,QWORD PTR [rsp+0x10]
    0x25a06e0: mov    QWORD PTR [rbx],rax
    0x25a06e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25a06e8: mov    QWORD PTR [rbx+0x8],rax
    0x25a06ec: xorps  xmm0,xmm0
    0x25a06ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a06f4: jmp    25a06fc
    0x25a06f6: xorps  xmm0,xmm0
    0x25a06f9: movups XMMWORD PTR [rbx],xmm0
    0x25a06fc: lea    rdi,[rsp+0x10]
    0x25a0701: call   1f28a90 <std::__1::shared_ptr<GameEffects::Effects::GrantBoostWithGreatPerson>::~shared_ptr()@plt>
    0x25a0706: lea    rdi,[rsp+0x8]
    0x25a070b: call   1f776c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantBoostWithGreatPerson>::~Allocator()@plt>
    0x25a0710: mov    rax,rbx
    0x25a0713: add    rsp,0x20
    0x25a0717: pop    rbx
    0x25a0718: pop    r14
    0x25a071a: pop    r15
    0x25a071c: ret
    0x25a071d: mov    rbx,rax
    0x25a0720: lea    rdi,[rsp+0x10]
    0x25a0725: call   1f28a90 <std::__1::shared_ptr<GameEffects::Effects::GrantBoostWithGreatPerson>::~shared_ptr()@plt>
    0x25a072a: jmp    25a072f
    0x25a072c: mov    rbx,rax
    0x25a072f: lea    rdi,[rsp+0x8]
    0x25a0734: call   1f776c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantBoostWithGreatPerson>::~Allocator()@plt>
    0x25a0739: mov    rdi,rbx
    0x25a073c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a06a0";
}
// XP2 pending 0x25a0750
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a0750: xor    eax,eax
    0x25a0752: cmp    QWORD PTR [rsi],0x0
    0x25a0756: sete   al
    0x25a0759: lea    eax,[rax+rax*4]
    0x25a075c: ret
    */
    throw "TODO: reconstruct 0x25a0750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>
// XP2 pending 0x25a0a80
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::EffectFactory() {
    /* XP2 assembly
    0x25a0a80: push   r14
    0x25a0a82: push   rbx
    0x25a0a83: push   rax
    0x25a0a84: mov    rbx,rdi
    0x25a0a87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a0a8c: mov    rax,QWORD PTR [rip+0x157516d]        # 3b15c00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>+0x7e1d8>
    0x25a0a93: add    rax,0x10
    0x25a0a97: mov    QWORD PTR [rbx],rax
    0x25a0a9a: lea    rdi,[rip+0x8fea2f]        # 2e9f4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9da0>
    0x25a0aa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a0aa6: mov    DWORD PTR [rbx+0x8],eax
    0x25a0aa9: add    rsp,0x8
    0x25a0aad: pop    rbx
    0x25a0aae: pop    r14
    0x25a0ab0: ret
    0x25a0ab1: mov    r14,rax
    0x25a0ab4: mov    rdi,rbx
    0x25a0ab7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a0abc: mov    rdi,r14
    0x25a0abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a0a80";
}
// XP2 pending 0x25a0ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::~EffectFactory() {
    /* XP2 assembly
    0x25a0ba0: push   rbx
    0x25a0ba1: mov    rbx,rdi
    0x25a0ba4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a0ba9: mov    rdi,rbx
    0x25a0bac: pop    rbx
    0x25a0bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a0ba0";
}
// XP2 pending 0x25a0bc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::GetTypeId() const {
    /* XP2 assembly
    0x25a0bc0: mov    eax,DWORD PTR [rdi+0x8]
    0x25a0bc3: ret
    */
    throw "TODO: reconstruct 0x25a0bc0";
}
// XP2 pending 0x25a0bd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::GetTypeName() const {
    /* XP2 assembly
    0x25a0bd0: lea    rax,[rip+0x8fe8f9]        # 2e9f4d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9da0>
    0x25a0bd7: ret
    */
    throw "TODO: reconstruct 0x25a0bd0";
}
// XP2 pending 0x25a0be0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a0be0: ret
    */
    throw "TODO: reconstruct 0x25a0be0";
}
// XP2 pending 0x25a0bf0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a0bf0: mov    al,0x1
    0x25a0bf2: ret
    */
    throw "TODO: reconstruct 0x25a0bf0";
}
// XP2 pending 0x25a0c00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a0c00: push   r15
    0x25a0c02: push   r14
    0x25a0c04: push   rbx
    0x25a0c05: sub    rsp,0x20
    0x25a0c09: mov    r14,rdx
    0x25a0c0c: mov    rbx,rdi
    0x25a0c0f: lea    r15,[rsp+0x8]
    0x25a0c14: mov    rdi,r15
    0x25a0c17: call   1e6dc90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityLoyalty>::Allocator()@plt>
    0x25a0c1c: lea    rdi,[rsp+0x10]
    0x25a0c21: mov    rsi,r15
    0x25a0c24: call   1f38530 <std::__1::shared_ptr<GameEffects::Effects::GrantCityLoyalty> std::__1::shared_ptr<GameEffects::Effects::GrantCityLoyalty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityLoyalty>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityLoyalty> const&)@plt>
    0x25a0c29: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a0c2e: test   rdi,rdi
    0x25a0c31: je     25a0c56
    0x25a0c33: mov    rsi,r14
    0x25a0c36: call   1f73ff0 <GameEffects::Effects::GrantCityLoyalty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a0c3b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a0c40: mov    QWORD PTR [rbx],rax
    0x25a0c43: mov    rax,QWORD PTR [rsp+0x18]
    0x25a0c48: mov    QWORD PTR [rbx+0x8],rax
    0x25a0c4c: xorps  xmm0,xmm0
    0x25a0c4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a0c54: jmp    25a0c5c
    0x25a0c56: xorps  xmm0,xmm0
    0x25a0c59: movups XMMWORD PTR [rbx],xmm0
    0x25a0c5c: lea    rdi,[rsp+0x10]
    0x25a0c61: call   1e05740 <std::__1::shared_ptr<GameEffects::Effects::GrantCityLoyalty>::~shared_ptr()@plt>
    0x25a0c66: lea    rdi,[rsp+0x8]
    0x25a0c6b: call   1f28610 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityLoyalty>::~Allocator()@plt>
    0x25a0c70: mov    rax,rbx
    0x25a0c73: add    rsp,0x20
    0x25a0c77: pop    rbx
    0x25a0c78: pop    r14
    0x25a0c7a: pop    r15
    0x25a0c7c: ret
    0x25a0c7d: mov    rbx,rax
    0x25a0c80: lea    rdi,[rsp+0x10]
    0x25a0c85: call   1e05740 <std::__1::shared_ptr<GameEffects::Effects::GrantCityLoyalty>::~shared_ptr()@plt>
    0x25a0c8a: jmp    25a0c8f
    0x25a0c8c: mov    rbx,rax
    0x25a0c8f: lea    rdi,[rsp+0x8]
    0x25a0c94: call   1f28610 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityLoyalty>::~Allocator()@plt>
    0x25a0c99: mov    rdi,rbx
    0x25a0c9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a0c00";
}
// XP2 pending 0x25a0cb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityLoyalty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a0cb0: xor    eax,eax
    0x25a0cb2: cmp    QWORD PTR [rsi],0x0
    0x25a0cb6: sete   al
    0x25a0cb9: lea    eax,[rax+rax*4]
    0x25a0cbc: ret
    */
    throw "TODO: reconstruct 0x25a0cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>
// XP2 pending 0x24e2530
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::EffectFactory() {
    /* XP2 assembly
    0x24e2530: push   r14
    0x24e2532: push   rbx
    0x24e2533: push   rax
    0x24e2534: mov    rbx,rdi
    0x24e2537: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e253c: mov    rax,QWORD PTR [rip+0x162d195]        # 3b0f6d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>+0x8b6b0>
    0x24e2543: add    rax,0x10
    0x24e2547: mov    QWORD PTR [rbx],rax
    0x24e254a: lea    rdi,[rip+0x9313d7]        # 2e13928 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e78>
    0x24e2551: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e2556: mov    DWORD PTR [rbx+0x8],eax
    0x24e2559: add    rsp,0x8
    0x24e255d: pop    rbx
    0x24e255e: pop    r14
    0x24e2560: ret
    0x24e2561: mov    r14,rax
    0x24e2564: mov    rdi,rbx
    0x24e2567: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e256c: mov    rdi,r14
    0x24e256f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e2530";
}
// XP2 pending 0x24e2650
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::~EffectFactory() {
    /* XP2 assembly
    0x24e2650: push   rbx
    0x24e2651: mov    rbx,rdi
    0x24e2654: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e2659: mov    rdi,rbx
    0x24e265c: pop    rbx
    0x24e265d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e2650";
}
// XP2 pending 0x24e2670
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::GetTypeId() const {
    /* XP2 assembly
    0x24e2670: mov    eax,DWORD PTR [rdi+0x8]
    0x24e2673: ret
    */
    throw "TODO: reconstruct 0x24e2670";
}
// XP2 pending 0x24e2680
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::GetTypeName() const {
    /* XP2 assembly
    0x24e2680: lea    rax,[rip+0x9312a1]        # 2e13928 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e78>
    0x24e2687: ret
    */
    throw "TODO: reconstruct 0x24e2680";
}
// XP2 pending 0x24e2690
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e2690: ret
    */
    throw "TODO: reconstruct 0x24e2690";
}
// XP2 pending 0x24e26a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e26a0: mov    al,0x1
    0x24e26a2: ret
    */
    throw "TODO: reconstruct 0x24e26a0";
}
// XP2 pending 0x24e26b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e26b0: push   r15
    0x24e26b2: push   r14
    0x24e26b4: push   rbx
    0x24e26b5: sub    rsp,0x20
    0x24e26b9: mov    r14,rdx
    0x24e26bc: mov    rbx,rdi
    0x24e26bf: lea    r15,[rsp+0x8]
    0x24e26c4: mov    rdi,r15
    0x24e26c7: call   1e41e30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::Allocator()@plt>
    0x24e26cc: lea    rdi,[rsp+0x10]
    0x24e26d1: mov    rsi,r15
    0x24e26d4: call   1f49700 <std::__1::shared_ptr<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> std::__1::shared_ptr<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder> const&)@plt>
    0x24e26d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e26de: test   rdi,rdi
    0x24e26e1: je     24e2706
    0x24e26e3: mov    rsi,r14
    0x24e26e6: call   1faef50 <GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e26eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e26f0: mov    QWORD PTR [rbx],rax
    0x24e26f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e26f8: mov    QWORD PTR [rbx+0x8],rax
    0x24e26fc: xorps  xmm0,xmm0
    0x24e26ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e2704: jmp    24e270c
    0x24e2706: xorps  xmm0,xmm0
    0x24e2709: movups XMMWORD PTR [rbx],xmm0
    0x24e270c: lea    rdi,[rsp+0x10]
    0x24e2711: call   1e4ccc0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::~shared_ptr()@plt>
    0x24e2716: lea    rdi,[rsp+0x8]
    0x24e271b: call   1e8af30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::~Allocator()@plt>
    0x24e2720: mov    rax,rbx
    0x24e2723: add    rsp,0x20
    0x24e2727: pop    rbx
    0x24e2728: pop    r14
    0x24e272a: pop    r15
    0x24e272c: ret
    0x24e272d: mov    rbx,rax
    0x24e2730: lea    rdi,[rsp+0x10]
    0x24e2735: call   1e4ccc0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::~shared_ptr()@plt>
    0x24e273a: jmp    24e273f
    0x24e273c: mov    rbx,rax
    0x24e273f: lea    rdi,[rsp+0x8]
    0x24e2744: call   1e8af30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::~Allocator()@plt>
    0x24e2749: mov    rdi,rbx
    0x24e274c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e26b0";
}
// XP2 pending 0x24e2760
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e2760: xor    eax,eax
    0x24e2762: cmp    QWORD PTR [rsi],0x0
    0x24e2766: sete   al
    0x24e2769: lea    eax,[rax+rax*4]
    0x24e276c: ret
    */
    throw "TODO: reconstruct 0x24e2760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>
// XP2 pending 0x24e2a90
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::EffectFactory() {
    /* XP2 assembly
    0x24e2a90: push   r14
    0x24e2a92: push   rbx
    0x24e2a93: push   rax
    0x24e2a94: mov    rbx,rdi
    0x24e2a97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e2a9c: mov    rax,QWORD PTR [rip+0x16336e5]        # 3b16188 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>+0x920a0>
    0x24e2aa3: add    rax,0x10
    0x24e2aa7: mov    QWORD PTR [rbx],rax
    0x24e2aaa: lea    rdi,[rip+0x9b8337]        # 2e9ade8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56b8>
    0x24e2ab1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e2ab6: mov    DWORD PTR [rbx+0x8],eax
    0x24e2ab9: add    rsp,0x8
    0x24e2abd: pop    rbx
    0x24e2abe: pop    r14
    0x24e2ac0: ret
    0x24e2ac1: mov    r14,rax
    0x24e2ac4: mov    rdi,rbx
    0x24e2ac7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e2acc: mov    rdi,r14
    0x24e2acf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e2a90";
}
// XP2 pending 0x24e2bb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::~EffectFactory() {
    /* XP2 assembly
    0x24e2bb0: push   rbx
    0x24e2bb1: mov    rbx,rdi
    0x24e2bb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e2bb9: mov    rdi,rbx
    0x24e2bbc: pop    rbx
    0x24e2bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e2bb0";
}
// XP2 pending 0x24e2bd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::GetTypeId() const {
    /* XP2 assembly
    0x24e2bd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e2bd3: ret
    */
    throw "TODO: reconstruct 0x24e2bd0";
}
// XP2 pending 0x24e2be0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::GetTypeName() const {
    /* XP2 assembly
    0x24e2be0: lea    rax,[rip+0x9b8201]        # 2e9ade8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56b8>
    0x24e2be7: ret
    */
    throw "TODO: reconstruct 0x24e2be0";
}
// XP2 pending 0x24e2bf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e2bf0: ret
    */
    throw "TODO: reconstruct 0x24e2bf0";
}
// XP2 pending 0x24e2c00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e2c00: mov    al,0x1
    0x24e2c02: ret
    */
    throw "TODO: reconstruct 0x24e2c00";
}
// XP2 pending 0x24e2c10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e2c10: push   r14
    0x24e2c12: push   rbx
    0x24e2c13: sub    rsp,0x28
    0x24e2c17: mov    rbx,rdi
    0x24e2c1a: lea    r14,[rsp+0x8]
    0x24e2c1f: mov    rdi,r14
    0x24e2c22: call   1f50ad0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityRoadToCapital>::Allocator()@plt>
    0x24e2c27: lea    rdi,[rsp+0x10]
    0x24e2c2c: mov    rsi,r14
    0x24e2c2f: call   1e1dcf0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityRoadToCapital> std::__1::shared_ptr<GameEffects::Effects::GrantCityRoadToCapital>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityRoadToCapital>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityRoadToCapital> const&)@plt>
    0x24e2c34: cmp    QWORD PTR [rsp+0x10],0x0
    0x24e2c3a: je     24e2c57
    0x24e2c3c: mov    rax,QWORD PTR [rsp+0x10]
    0x24e2c41: mov    QWORD PTR [rbx],rax
    0x24e2c44: mov    rax,QWORD PTR [rsp+0x18]
    0x24e2c49: mov    QWORD PTR [rbx+0x8],rax
    0x24e2c4d: xorps  xmm0,xmm0
    0x24e2c50: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e2c55: jmp    24e2c5d
    0x24e2c57: xorps  xmm0,xmm0
    0x24e2c5a: movups XMMWORD PTR [rbx],xmm0
    0x24e2c5d: lea    rdi,[rsp+0x10]
    0x24e2c62: call   1f69520 <std::__1::shared_ptr<GameEffects::Effects::GrantCityRoadToCapital>::~shared_ptr()@plt>
    0x24e2c67: lea    rdi,[rsp+0x8]
    0x24e2c6c: call   1f2c620 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityRoadToCapital>::~Allocator()@plt>
    0x24e2c71: mov    rax,rbx
    0x24e2c74: add    rsp,0x28
    0x24e2c78: pop    rbx
    0x24e2c79: pop    r14
    0x24e2c7b: ret
    0x24e2c7c: mov    rbx,rax
    0x24e2c7f: lea    rdi,[rsp+0x8]
    0x24e2c84: call   1f2c620 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityRoadToCapital>::~Allocator()@plt>
    0x24e2c89: mov    rdi,rbx
    0x24e2c8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e2c10";
}
// XP2 pending 0x24e2ca0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e2ca0: xor    eax,eax
    0x24e2ca2: cmp    QWORD PTR [rsi],0x0
    0x24e2ca6: sete   al
    0x24e2ca9: lea    eax,[rax+rax*4]
    0x24e2cac: ret
    */
    throw "TODO: reconstruct 0x24e2ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>
// XP2 pending 0x24e2fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::EffectFactory() {
    /* XP2 assembly
    0x24e2fd0: push   r14
    0x24e2fd2: push   rbx
    0x24e2fd3: push   rax
    0x24e2fd4: mov    rbx,rdi
    0x24e2fd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e2fdc: mov    rax,QWORD PTR [rip+0x163ba1d]        # 3b1ea00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>+0x9a858>
    0x24e2fe3: add    rax,0x10
    0x24e2fe7: mov    QWORD PTR [rbx],rax
    0x24e2fea: lea    rdi,[rip+0x9b7e19]        # 2e9ae0a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56da>
    0x24e2ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e2ff6: mov    DWORD PTR [rbx+0x8],eax
    0x24e2ff9: add    rsp,0x8
    0x24e2ffd: pop    rbx
    0x24e2ffe: pop    r14
    0x24e3000: ret
    0x24e3001: mov    r14,rax
    0x24e3004: mov    rdi,rbx
    0x24e3007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e300c: mov    rdi,r14
    0x24e300f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e2fd0";
}
// XP2 pending 0x24e30f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::~EffectFactory() {
    /* XP2 assembly
    0x24e30f0: push   rbx
    0x24e30f1: mov    rbx,rdi
    0x24e30f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e30f9: mov    rdi,rbx
    0x24e30fc: pop    rbx
    0x24e30fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e30f0";
}
// XP2 pending 0x24e3110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::GetTypeId() const {
    /* XP2 assembly
    0x24e3110: mov    eax,DWORD PTR [rdi+0x8]
    0x24e3113: ret
    */
    throw "TODO: reconstruct 0x24e3110";
}
// XP2 pending 0x24e3120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::GetTypeName() const {
    /* XP2 assembly
    0x24e3120: lea    rax,[rip+0x9b7ce3]        # 2e9ae0a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56da>
    0x24e3127: ret
    */
    throw "TODO: reconstruct 0x24e3120";
}
// XP2 pending 0x24e3130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e3130: ret
    */
    throw "TODO: reconstruct 0x24e3130";
}
// XP2 pending 0x24e3140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e3140: mov    al,0x1
    0x24e3142: ret
    */
    throw "TODO: reconstruct 0x24e3140";
}
// XP2 pending 0x24e3150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e3150: push   r14
    0x24e3152: push   rbx
    0x24e3153: sub    rsp,0x28
    0x24e3157: mov    rbx,rdi
    0x24e315a: lea    r14,[rsp+0x8]
    0x24e315f: mov    rdi,r14
    0x24e3162: call   1e5d020 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityTradingPost>::Allocator()@plt>
    0x24e3167: lea    rdi,[rsp+0x10]
    0x24e316c: mov    rsi,r14
    0x24e316f: call   1e154f0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityTradingPost> std::__1::shared_ptr<GameEffects::Effects::GrantCityTradingPost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityTradingPost>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityTradingPost> const&)@plt>
    0x24e3174: cmp    QWORD PTR [rsp+0x10],0x0
    0x24e317a: je     24e3197
    0x24e317c: mov    rax,QWORD PTR [rsp+0x10]
    0x24e3181: mov    QWORD PTR [rbx],rax
    0x24e3184: mov    rax,QWORD PTR [rsp+0x18]
    0x24e3189: mov    QWORD PTR [rbx+0x8],rax
    0x24e318d: xorps  xmm0,xmm0
    0x24e3190: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e3195: jmp    24e319d
    0x24e3197: xorps  xmm0,xmm0
    0x24e319a: movups XMMWORD PTR [rbx],xmm0
    0x24e319d: lea    rdi,[rsp+0x10]
    0x24e31a2: call   1e268b0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityTradingPost>::~shared_ptr()@plt>
    0x24e31a7: lea    rdi,[rsp+0x8]
    0x24e31ac: call   1f742e0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityTradingPost>::~Allocator()@plt>
    0x24e31b1: mov    rax,rbx
    0x24e31b4: add    rsp,0x28
    0x24e31b8: pop    rbx
    0x24e31b9: pop    r14
    0x24e31bb: ret
    0x24e31bc: mov    rbx,rax
    0x24e31bf: lea    rdi,[rsp+0x8]
    0x24e31c4: call   1f742e0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityTradingPost>::~Allocator()@plt>
    0x24e31c9: mov    rdi,rbx
    0x24e31cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3150";
}
// XP2 pending 0x24e31e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e31e0: xor    eax,eax
    0x24e31e2: cmp    QWORD PTR [rsi],0x0
    0x24e31e6: sete   al
    0x24e31e9: lea    eax,[rax+rax*4]
    0x24e31ec: ret
    */
    throw "TODO: reconstruct 0x24e31e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>
// XP2 pending 0x24e3510
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::EffectFactory() {
    /* XP2 assembly
    0x24e3510: push   r14
    0x24e3512: push   rbx
    0x24e3513: push   rax
    0x24e3514: mov    rbx,rdi
    0x24e3517: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e351c: mov    rax,QWORD PTR [rip+0x1628e55]        # 3b0c378 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>+0x88110>
    0x24e3523: add    rax,0x10
    0x24e3527: mov    QWORD PTR [rbx],rax
    0x24e352a: lea    rdi,[rip+0x9b78f8]        # 2e9ae29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56f9>
    0x24e3531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e3536: mov    DWORD PTR [rbx+0x8],eax
    0x24e3539: add    rsp,0x8
    0x24e353d: pop    rbx
    0x24e353e: pop    r14
    0x24e3540: ret
    0x24e3541: mov    r14,rax
    0x24e3544: mov    rdi,rbx
    0x24e3547: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e354c: mov    rdi,r14
    0x24e354f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3510";
}
// XP2 pending 0x24e3630
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::~EffectFactory() {
    /* XP2 assembly
    0x24e3630: push   rbx
    0x24e3631: mov    rbx,rdi
    0x24e3634: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e3639: mov    rdi,rbx
    0x24e363c: pop    rbx
    0x24e363d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e3630";
}
// XP2 pending 0x24e3650
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::GetTypeId() const {
    /* XP2 assembly
    0x24e3650: mov    eax,DWORD PTR [rdi+0x8]
    0x24e3653: ret
    */
    throw "TODO: reconstruct 0x24e3650";
}
// XP2 pending 0x24e3660
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::GetTypeName() const {
    /* XP2 assembly
    0x24e3660: lea    rax,[rip+0x9b77c2]        # 2e9ae29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56f9>
    0x24e3667: ret
    */
    throw "TODO: reconstruct 0x24e3660";
}
// XP2 pending 0x24e3670
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e3670: ret
    */
    throw "TODO: reconstruct 0x24e3670";
}
// XP2 pending 0x24e3680
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e3680: mov    al,0x1
    0x24e3682: ret
    */
    throw "TODO: reconstruct 0x24e3680";
}
// XP2 pending 0x24e3690
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e3690: push   r15
    0x24e3692: push   r14
    0x24e3694: push   rbx
    0x24e3695: sub    rsp,0x20
    0x24e3699: mov    r14,rdx
    0x24e369c: mov    rbx,rdi
    0x24e369f: lea    r15,[rsp+0x8]
    0x24e36a4: mov    rdi,r15
    0x24e36a7: call   1f5e340 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldBuildingCreated>::Allocator()@plt>
    0x24e36ac: lea    rdi,[rsp+0x10]
    0x24e36b1: mov    rsi,r15
    0x24e36b4: call   1ec80a0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldBuildingCreated> std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldBuildingCreated>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldBuildingCreated>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldBuildingCreated> const&)@plt>
    0x24e36b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e36be: test   rdi,rdi
    0x24e36c1: je     24e36e6
    0x24e36c3: mov    rsi,r14
    0x24e36c6: call   1f74530 <GameEffects::Effects::GrantCityYieldBuildingCreated::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e36cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e36d0: mov    QWORD PTR [rbx],rax
    0x24e36d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e36d8: mov    QWORD PTR [rbx+0x8],rax
    0x24e36dc: xorps  xmm0,xmm0
    0x24e36df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e36e4: jmp    24e36ec
    0x24e36e6: xorps  xmm0,xmm0
    0x24e36e9: movups XMMWORD PTR [rbx],xmm0
    0x24e36ec: lea    rdi,[rsp+0x10]
    0x24e36f1: call   1f225d0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldBuildingCreated>::~shared_ptr()@plt>
    0x24e36f6: lea    rdi,[rsp+0x8]
    0x24e36fb: call   1eebbe0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldBuildingCreated>::~Allocator()@plt>
    0x24e3700: mov    rax,rbx
    0x24e3703: add    rsp,0x20
    0x24e3707: pop    rbx
    0x24e3708: pop    r14
    0x24e370a: pop    r15
    0x24e370c: ret
    0x24e370d: mov    rbx,rax
    0x24e3710: lea    rdi,[rsp+0x10]
    0x24e3715: call   1f225d0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldBuildingCreated>::~shared_ptr()@plt>
    0x24e371a: jmp    24e371f
    0x24e371c: mov    rbx,rax
    0x24e371f: lea    rdi,[rsp+0x8]
    0x24e3724: call   1eebbe0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldBuildingCreated>::~Allocator()@plt>
    0x24e3729: mov    rdi,rbx
    0x24e372c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3690";
}
// XP2 pending 0x24e3740
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldBuildingCreated>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e3740: xor    eax,eax
    0x24e3742: cmp    QWORD PTR [rsi],0x0
    0x24e3746: sete   al
    0x24e3749: lea    eax,[rax+rax*4]
    0x24e374c: ret
    */
    throw "TODO: reconstruct 0x24e3740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>
// XP2 pending 0x24e3a70
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::EffectFactory() {
    /* XP2 assembly
    0x24e3a70: push   r14
    0x24e3a72: push   rbx
    0x24e3a73: push   rax
    0x24e3a74: mov    rbx,rdi
    0x24e3a77: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e3a7c: mov    rax,QWORD PTR [rip+0x163dc6d]        # 3b216f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>+0x9d3c8>
    0x24e3a83: add    rax,0x10
    0x24e3a87: mov    QWORD PTR [rbx],rax
    0x24e3a8a: lea    rdi,[rip+0x92fec6]        # 2e13957 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea7>
    0x24e3a91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e3a96: mov    DWORD PTR [rbx+0x8],eax
    0x24e3a99: add    rsp,0x8
    0x24e3a9d: pop    rbx
    0x24e3a9e: pop    r14
    0x24e3aa0: ret
    0x24e3aa1: mov    r14,rax
    0x24e3aa4: mov    rdi,rbx
    0x24e3aa7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e3aac: mov    rdi,r14
    0x24e3aaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3a70";
}
// XP2 pending 0x24e3b90
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::~EffectFactory() {
    /* XP2 assembly
    0x24e3b90: push   rbx
    0x24e3b91: mov    rbx,rdi
    0x24e3b94: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e3b99: mov    rdi,rbx
    0x24e3b9c: pop    rbx
    0x24e3b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e3b90";
}
// XP2 pending 0x24e3bb0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::GetTypeId() const {
    /* XP2 assembly
    0x24e3bb0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e3bb3: ret
    */
    throw "TODO: reconstruct 0x24e3bb0";
}
// XP2 pending 0x24e3bc0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::GetTypeName() const {
    /* XP2 assembly
    0x24e3bc0: lea    rax,[rip+0x92fd90]        # 2e13957 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea7>
    0x24e3bc7: ret
    */
    throw "TODO: reconstruct 0x24e3bc0";
}
// XP2 pending 0x24e3bd0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e3bd0: ret
    */
    throw "TODO: reconstruct 0x24e3bd0";
}
// XP2 pending 0x24e3be0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e3be0: mov    al,0x1
    0x24e3be2: ret
    */
    throw "TODO: reconstruct 0x24e3be0";
}
// XP2 pending 0x24e3bf0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e3bf0: push   r15
    0x24e3bf2: push   r14
    0x24e3bf4: push   rbx
    0x24e3bf5: sub    rsp,0x20
    0x24e3bf9: mov    r14,rdx
    0x24e3bfc: mov    rbx,rdi
    0x24e3bff: lea    r15,[rsp+0x8]
    0x24e3c04: mov    rdi,r15
    0x24e3c07: call   1e939d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldUnitCreated>::Allocator()@plt>
    0x24e3c0c: lea    rdi,[rsp+0x10]
    0x24e3c11: mov    rsi,r15
    0x24e3c14: call   1e48360 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldUnitCreated> std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldUnitCreated>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldUnitCreated>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldUnitCreated> const&)@plt>
    0x24e3c19: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e3c1e: test   rdi,rdi
    0x24e3c21: je     24e3c46
    0x24e3c23: mov    rsi,r14
    0x24e3c26: call   1eb2960 <GameEffects::Effects::GrantCityYieldUnitCreated::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e3c2b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e3c30: mov    QWORD PTR [rbx],rax
    0x24e3c33: mov    rax,QWORD PTR [rsp+0x18]
    0x24e3c38: mov    QWORD PTR [rbx+0x8],rax
    0x24e3c3c: xorps  xmm0,xmm0
    0x24e3c3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e3c44: jmp    24e3c4c
    0x24e3c46: xorps  xmm0,xmm0
    0x24e3c49: movups XMMWORD PTR [rbx],xmm0
    0x24e3c4c: lea    rdi,[rsp+0x10]
    0x24e3c51: call   1e283b0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldUnitCreated>::~shared_ptr()@plt>
    0x24e3c56: lea    rdi,[rsp+0x8]
    0x24e3c5b: call   1f49190 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldUnitCreated>::~Allocator()@plt>
    0x24e3c60: mov    rax,rbx
    0x24e3c63: add    rsp,0x20
    0x24e3c67: pop    rbx
    0x24e3c68: pop    r14
    0x24e3c6a: pop    r15
    0x24e3c6c: ret
    0x24e3c6d: mov    rbx,rax
    0x24e3c70: lea    rdi,[rsp+0x10]
    0x24e3c75: call   1e283b0 <std::__1::shared_ptr<GameEffects::Effects::GrantCityYieldUnitCreated>::~shared_ptr()@plt>
    0x24e3c7a: jmp    24e3c7f
    0x24e3c7c: mov    rbx,rax
    0x24e3c7f: lea    rdi,[rsp+0x8]
    0x24e3c84: call   1f49190 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCityYieldUnitCreated>::~Allocator()@plt>
    0x24e3c89: mov    rdi,rbx
    0x24e3c8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3bf0";
}
// XP2 pending 0x24e3ca0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityYieldUnitCreated>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e3ca0: xor    eax,eax
    0x24e3ca2: cmp    QWORD PTR [rsi],0x0
    0x24e3ca6: sete   al
    0x24e3ca9: lea    eax,[rax+rax*4]
    0x24e3cac: ret
    */
    throw "TODO: reconstruct 0x24e3ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>
// XP2 pending 0x24e3fd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x24e3fd0: push   r14
    0x24e3fd2: push   rbx
    0x24e3fd3: push   rax
    0x24e3fd4: mov    rbx,rdi
    0x24e3fd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e3fdc: mov    rax,QWORD PTR [rip+0x16377ad]        # 3b1b790 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>+0x973a8>
    0x24e3fe3: add    rax,0x10
    0x24e3fe7: mov    QWORD PTR [rbx],rax
    0x24e3fea: lea    rdi,[rip+0x92f998]        # 2e13989 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ed9>
    0x24e3ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e3ff6: mov    DWORD PTR [rbx+0x8],eax
    0x24e3ff9: add    rsp,0x8
    0x24e3ffd: pop    rbx
    0x24e3ffe: pop    r14
    0x24e4000: ret
    0x24e4001: mov    r14,rax
    0x24e4004: mov    rdi,rbx
    0x24e4007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e400c: mov    rdi,r14
    0x24e400f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e3fd0";
}
// XP2 pending 0x24e40f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x24e40f0: push   rbx
    0x24e40f1: mov    rbx,rdi
    0x24e40f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e40f9: mov    rdi,rbx
    0x24e40fc: pop    rbx
    0x24e40fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e40f0";
}
// XP2 pending 0x24e4110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x24e4110: mov    eax,DWORD PTR [rdi+0x8]
    0x24e4113: ret
    */
    throw "TODO: reconstruct 0x24e4110";
}
// XP2 pending 0x24e4120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x24e4120: lea    rax,[rip+0x92f862]        # 2e13989 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ed9>
    0x24e4127: ret
    */
    throw "TODO: reconstruct 0x24e4120";
}
// XP2 pending 0x24e4130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e4130: ret
    */
    throw "TODO: reconstruct 0x24e4130";
}
// XP2 pending 0x24e4140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e4140: mov    al,0x1
    0x24e4142: ret
    */
    throw "TODO: reconstruct 0x24e4140";
}
// XP2 pending 0x24e4150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e4150: push   r15
    0x24e4152: push   r14
    0x24e4154: push   rbx
    0x24e4155: sub    rsp,0x20
    0x24e4159: mov    r14,rdx
    0x24e415c: mov    rbx,rdi
    0x24e415f: lea    r15,[rsp+0x8]
    0x24e4164: mov    rdi,r15
    0x24e4167: call   1f80680 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCombatAdjacency>::Allocator()@plt>
    0x24e416c: lea    rdi,[rsp+0x10]
    0x24e4171: mov    rsi,r15
    0x24e4174: call   1e9fb10 <std::__1::shared_ptr<GameEffects::Effects::GrantCombatAdjacency> std::__1::shared_ptr<GameEffects::Effects::GrantCombatAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantCombatAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantCombatAdjacency> const&)@plt>
    0x24e4179: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e417e: test   rdi,rdi
    0x24e4181: je     24e41a6
    0x24e4183: mov    rsi,r14
    0x24e4186: call   1e21eb0 <GameEffects::Effects::GrantCombatAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e418b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e4190: mov    QWORD PTR [rbx],rax
    0x24e4193: mov    rax,QWORD PTR [rsp+0x18]
    0x24e4198: mov    QWORD PTR [rbx+0x8],rax
    0x24e419c: xorps  xmm0,xmm0
    0x24e419f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e41a4: jmp    24e41ac
    0x24e41a6: xorps  xmm0,xmm0
    0x24e41a9: movups XMMWORD PTR [rbx],xmm0
    0x24e41ac: lea    rdi,[rsp+0x10]
    0x24e41b1: call   1f7bca0 <std::__1::shared_ptr<GameEffects::Effects::GrantCombatAdjacency>::~shared_ptr()@plt>
    0x24e41b6: lea    rdi,[rsp+0x8]
    0x24e41bb: call   1e4aa40 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCombatAdjacency>::~Allocator()@plt>
    0x24e41c0: mov    rax,rbx
    0x24e41c3: add    rsp,0x20
    0x24e41c7: pop    rbx
    0x24e41c8: pop    r14
    0x24e41ca: pop    r15
    0x24e41cc: ret
    0x24e41cd: mov    rbx,rax
    0x24e41d0: lea    rdi,[rsp+0x10]
    0x24e41d5: call   1f7bca0 <std::__1::shared_ptr<GameEffects::Effects::GrantCombatAdjacency>::~shared_ptr()@plt>
    0x24e41da: jmp    24e41df
    0x24e41dc: mov    rbx,rax
    0x24e41df: lea    rdi,[rsp+0x8]
    0x24e41e4: call   1e4aa40 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantCombatAdjacency>::~Allocator()@plt>
    0x24e41e9: mov    rdi,rbx
    0x24e41ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e4150";
}
// XP2 pending 0x24e4200
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCombatAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e4200: xor    eax,eax
    0x24e4202: cmp    QWORD PTR [rsi],0x0
    0x24e4206: sete   al
    0x24e4209: lea    eax,[rax+rax*4]
    0x24e420c: ret
    */
    throw "TODO: reconstruct 0x24e4200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>
// XP2 pending 0x24e4530
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::EffectFactory() {
    /* XP2 assembly
    0x24e4530: push   r14
    0x24e4532: push   rbx
    0x24e4533: push   rax
    0x24e4534: mov    rbx,rdi
    0x24e4537: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e453c: mov    rax,QWORD PTR [rip+0x16266cd]        # 3b0ac10 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>+0x86768>
    0x24e4543: add    rax,0x10
    0x24e4547: mov    QWORD PTR [rbx],rax
    0x24e454a: lea    rdi,[rip+0x92f3b9]        # 2e1390a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e5a>
    0x24e4551: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e4556: mov    DWORD PTR [rbx+0x8],eax
    0x24e4559: add    rsp,0x8
    0x24e455d: pop    rbx
    0x24e455e: pop    r14
    0x24e4560: ret
    0x24e4561: mov    r14,rax
    0x24e4564: mov    rdi,rbx
    0x24e4567: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e456c: mov    rdi,r14
    0x24e456f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e4530";
}
// XP2 pending 0x24e4650
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x24e4650: push   rbx
    0x24e4651: mov    rbx,rdi
    0x24e4654: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e4659: mov    rdi,rbx
    0x24e465c: pop    rbx
    0x24e465d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e4650";
}
// XP2 pending 0x24e4670
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x24e4670: mov    eax,DWORD PTR [rdi+0x8]
    0x24e4673: ret
    */
    throw "TODO: reconstruct 0x24e4670";
}
// XP2 pending 0x24e4680
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x24e4680: lea    rax,[rip+0x92f283]        # 2e1390a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e5a>
    0x24e4687: ret
    */
    throw "TODO: reconstruct 0x24e4680";
}
// XP2 pending 0x24e4690
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e4690: ret
    */
    throw "TODO: reconstruct 0x24e4690";
}
// XP2 pending 0x24e46a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e46a0: mov    al,0x1
    0x24e46a2: ret
    */
    throw "TODO: reconstruct 0x24e46a0";
}
// XP2 pending 0x24e46b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e46b0: push   r15
    0x24e46b2: push   r14
    0x24e46b4: push   rbx
    0x24e46b5: sub    rsp,0x20
    0x24e46b9: mov    r14,rdx
    0x24e46bc: mov    rbx,rdi
    0x24e46bf: lea    r15,[rsp+0x8]
    0x24e46c4: mov    rdi,r15
    0x24e46c7: call   1ebb830 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuilding>::Allocator()@plt>
    0x24e46cc: lea    rdi,[rsp+0x10]
    0x24e46d1: mov    rsi,r15
    0x24e46d4: call   1f69b50 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuilding> std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuilding> const&)@plt>
    0x24e46d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e46de: test   rdi,rdi
    0x24e46e1: je     24e4706
    0x24e46e3: mov    rsi,r14
    0x24e46e6: call   1f512f0 <GameEffects::Effects::GrantFreeBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e46eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e46f0: mov    QWORD PTR [rbx],rax
    0x24e46f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e46f8: mov    QWORD PTR [rbx+0x8],rax
    0x24e46fc: xorps  xmm0,xmm0
    0x24e46ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e4704: jmp    24e470c
    0x24e4706: xorps  xmm0,xmm0
    0x24e4709: movups XMMWORD PTR [rbx],xmm0
    0x24e470c: lea    rdi,[rsp+0x10]
    0x24e4711: call   1e89910 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuilding>::~shared_ptr()@plt>
    0x24e4716: lea    rdi,[rsp+0x8]
    0x24e471b: call   1ed3a50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuilding>::~Allocator()@plt>
    0x24e4720: mov    rax,rbx
    0x24e4723: add    rsp,0x20
    0x24e4727: pop    rbx
    0x24e4728: pop    r14
    0x24e472a: pop    r15
    0x24e472c: ret
    0x24e472d: mov    rbx,rax
    0x24e4730: lea    rdi,[rsp+0x10]
    0x24e4735: call   1e89910 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuilding>::~shared_ptr()@plt>
    0x24e473a: jmp    24e473f
    0x24e473c: mov    rbx,rax
    0x24e473f: lea    rdi,[rsp+0x8]
    0x24e4744: call   1ed3a50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuilding>::~Allocator()@plt>
    0x24e4749: mov    rdi,rbx
    0x24e474c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e46b0";
}
// XP2 pending 0x24e4760
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e4760: xor    eax,eax
    0x24e4762: cmp    QWORD PTR [rsi],0x0
    0x24e4766: sete   al
    0x24e4769: lea    eax,[rax+rax*4]
    0x24e476c: ret
    */
    throw "TODO: reconstruct 0x24e4760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>
// XP2 pending 0x24e4a90
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::EffectFactory() {
    /* XP2 assembly
    0x24e4a90: push   r14
    0x24e4a92: push   rbx
    0x24e4a93: push   rax
    0x24e4a94: mov    rbx,rdi
    0x24e4a97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e4a9c: mov    rax,QWORD PTR [rip+0x16286bd]        # 3b0d160 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>+0x88bf8>
    0x24e4aa3: add    rax,0x10
    0x24e4aa7: mov    QWORD PTR [rbx],rax
    0x24e4aaa: lea    rdi,[rip+0x9b63e4]        # 2e9ae95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5765>
    0x24e4ab1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e4ab6: mov    DWORD PTR [rbx+0x8],eax
    0x24e4ab9: add    rsp,0x8
    0x24e4abd: pop    rbx
    0x24e4abe: pop    r14
    0x24e4ac0: ret
    0x24e4ac1: mov    r14,rax
    0x24e4ac4: mov    rdi,rbx
    0x24e4ac7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e4acc: mov    rdi,r14
    0x24e4acf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e4a90";
}
// XP2 pending 0x24e4bb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::~EffectFactory() {
    /* XP2 assembly
    0x24e4bb0: push   rbx
    0x24e4bb1: mov    rbx,rdi
    0x24e4bb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e4bb9: mov    rdi,rbx
    0x24e4bbc: pop    rbx
    0x24e4bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e4bb0";
}
// XP2 pending 0x24e4bd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::GetTypeId() const {
    /* XP2 assembly
    0x24e4bd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e4bd3: ret
    */
    throw "TODO: reconstruct 0x24e4bd0";
}
// XP2 pending 0x24e4be0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::GetTypeName() const {
    /* XP2 assembly
    0x24e4be0: lea    rax,[rip+0x9b62ae]        # 2e9ae95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5765>
    0x24e4be7: ret
    */
    throw "TODO: reconstruct 0x24e4be0";
}
// XP2 pending 0x24e4bf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e4bf0: ret
    */
    throw "TODO: reconstruct 0x24e4bf0";
}
// XP2 pending 0x24e4c00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e4c00: mov    al,0x1
    0x24e4c02: ret
    */
    throw "TODO: reconstruct 0x24e4c00";
}
// XP2 pending 0x24e4c10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e4c10: push   r15
    0x24e4c12: push   r14
    0x24e4c14: push   rbx
    0x24e4c15: sub    rsp,0x20
    0x24e4c19: mov    r14,rdx
    0x24e4c1c: mov    rbx,rdi
    0x24e4c1f: lea    r15,[rsp+0x8]
    0x24e4c24: mov    rdi,r15
    0x24e4c27: call   1f50400 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuildingIgnore>::Allocator()@plt>
    0x24e4c2c: lea    rdi,[rsp+0x10]
    0x24e4c31: mov    rsi,r15
    0x24e4c34: call   1e77e90 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuildingIgnore> std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuildingIgnore>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuildingIgnore>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuildingIgnore> const&)@plt>
    0x24e4c39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e4c3e: test   rdi,rdi
    0x24e4c41: je     24e4c66
    0x24e4c43: mov    rsi,r14
    0x24e4c46: call   1eb3720 <GameEffects::Effects::GrantFreeBuildingIgnore::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e4c4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e4c50: mov    QWORD PTR [rbx],rax
    0x24e4c53: mov    rax,QWORD PTR [rsp+0x18]
    0x24e4c58: mov    QWORD PTR [rbx+0x8],rax
    0x24e4c5c: xorps  xmm0,xmm0
    0x24e4c5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e4c64: jmp    24e4c6c
    0x24e4c66: xorps  xmm0,xmm0
    0x24e4c69: movups XMMWORD PTR [rbx],xmm0
    0x24e4c6c: lea    rdi,[rsp+0x10]
    0x24e4c71: call   1f79560 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuildingIgnore>::~shared_ptr()@plt>
    0x24e4c76: lea    rdi,[rsp+0x8]
    0x24e4c7b: call   1e5d190 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuildingIgnore>::~Allocator()@plt>
    0x24e4c80: mov    rax,rbx
    0x24e4c83: add    rsp,0x20
    0x24e4c87: pop    rbx
    0x24e4c88: pop    r14
    0x24e4c8a: pop    r15
    0x24e4c8c: ret
    0x24e4c8d: mov    rbx,rax
    0x24e4c90: lea    rdi,[rsp+0x10]
    0x24e4c95: call   1f79560 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeBuildingIgnore>::~shared_ptr()@plt>
    0x24e4c9a: jmp    24e4c9f
    0x24e4c9c: mov    rbx,rax
    0x24e4c9f: lea    rdi,[rsp+0x8]
    0x24e4ca4: call   1e5d190 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeBuildingIgnore>::~Allocator()@plt>
    0x24e4ca9: mov    rdi,rbx
    0x24e4cac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e4c10";
}
// XP2 pending 0x24e4cc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeBuildingIgnore>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e4cc0: xor    eax,eax
    0x24e4cc2: cmp    QWORD PTR [rsi],0x0
    0x24e4cc6: sete   al
    0x24e4cc9: lea    eax,[rax+rax*4]
    0x24e4ccc: ret
    */
    throw "TODO: reconstruct 0x24e4cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>
// XP2 pending 0x24e4ff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::EffectFactory() {
    /* XP2 assembly
    0x24e4ff0: push   r14
    0x24e4ff2: push   rbx
    0x24e4ff3: push   rax
    0x24e4ff4: mov    rbx,rdi
    0x24e4ff7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e4ffc: mov    rax,QWORD PTR [rip+0x163a8d5]        # 3b1f8d8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>+0x9b2b0>
    0x24e5003: add    rax,0x10
    0x24e5007: mov    QWORD PTR [rbx],rax
    0x24e500a: lea    rdi,[rip+0x9b5ea9]        # 2e9aeba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x578a>
    0x24e5011: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e5016: mov    DWORD PTR [rbx+0x8],eax
    0x24e5019: add    rsp,0x8
    0x24e501d: pop    rbx
    0x24e501e: pop    r14
    0x24e5020: ret
    0x24e5021: mov    r14,rax
    0x24e5024: mov    rdi,rbx
    0x24e5027: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e502c: mov    rdi,r14
    0x24e502f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e4ff0";
}
// XP2 pending 0x24e5110
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::~EffectFactory() {
    /* XP2 assembly
    0x24e5110: push   rbx
    0x24e5111: mov    rbx,rdi
    0x24e5114: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e5119: mov    rdi,rbx
    0x24e511c: pop    rbx
    0x24e511d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e5110";
}
// XP2 pending 0x24e5130
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::GetTypeId() const {
    /* XP2 assembly
    0x24e5130: mov    eax,DWORD PTR [rdi+0x8]
    0x24e5133: ret
    */
    throw "TODO: reconstruct 0x24e5130";
}
// XP2 pending 0x24e5140
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::GetTypeName() const {
    /* XP2 assembly
    0x24e5140: lea    rax,[rip+0x9b5d73]        # 2e9aeba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x578a>
    0x24e5147: ret
    */
    throw "TODO: reconstruct 0x24e5140";
}
// XP2 pending 0x24e5150
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e5150: ret
    */
    throw "TODO: reconstruct 0x24e5150";
}
// XP2 pending 0x24e5160
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e5160: mov    al,0x1
    0x24e5162: ret
    */
    throw "TODO: reconstruct 0x24e5160";
}
// XP2 pending 0x24e5170
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e5170: push   r15
    0x24e5172: push   r14
    0x24e5174: push   rbx
    0x24e5175: sub    rsp,0x20
    0x24e5179: mov    r14,rdx
    0x24e517c: mov    rbx,rdi
    0x24e517f: lea    r15,[rsp+0x8]
    0x24e5184: mov    rdi,r15
    0x24e5187: call   1f426b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeCheapestBuilding>::Allocator()@plt>
    0x24e518c: lea    rdi,[rsp+0x10]
    0x24e5191: mov    rsi,r15
    0x24e5194: call   1fb0b00 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeCheapestBuilding> std::__1::shared_ptr<GameEffects::Effects::GrantFreeCheapestBuilding>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeCheapestBuilding>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeCheapestBuilding> const&)@plt>
    0x24e5199: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e519e: test   rdi,rdi
    0x24e51a1: je     24e51c6
    0x24e51a3: mov    rsi,r14
    0x24e51a6: call   1fa2570 <GameEffects::Effects::GrantFreeCheapestBuilding::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e51ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24e51b0: mov    QWORD PTR [rbx],rax
    0x24e51b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e51b8: mov    QWORD PTR [rbx+0x8],rax
    0x24e51bc: xorps  xmm0,xmm0
    0x24e51bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e51c4: jmp    24e51cc
    0x24e51c6: xorps  xmm0,xmm0
    0x24e51c9: movups XMMWORD PTR [rbx],xmm0
    0x24e51cc: lea    rdi,[rsp+0x10]
    0x24e51d1: call   1ef9770 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeCheapestBuilding>::~shared_ptr()@plt>
    0x24e51d6: lea    rdi,[rsp+0x8]
    0x24e51db: call   1e19920 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeCheapestBuilding>::~Allocator()@plt>
    0x24e51e0: mov    rax,rbx
    0x24e51e3: add    rsp,0x20
    0x24e51e7: pop    rbx
    0x24e51e8: pop    r14
    0x24e51ea: pop    r15
    0x24e51ec: ret
    0x24e51ed: mov    rbx,rax
    0x24e51f0: lea    rdi,[rsp+0x10]
    0x24e51f5: call   1ef9770 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeCheapestBuilding>::~shared_ptr()@plt>
    0x24e51fa: jmp    24e51ff
    0x24e51fc: mov    rbx,rax
    0x24e51ff: lea    rdi,[rsp+0x8]
    0x24e5204: call   1e19920 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeCheapestBuilding>::~Allocator()@plt>
    0x24e5209: mov    rdi,rbx
    0x24e520c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e5170";
}
// XP2 pending 0x24e5220
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e5220: xor    eax,eax
    0x24e5222: cmp    QWORD PTR [rsi],0x0
    0x24e5226: sete   al
    0x24e5229: lea    eax,[rax+rax*4]
    0x24e522c: ret
    */
    throw "TODO: reconstruct 0x24e5220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>
// XP2 pending 0x24e5640
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::EffectFactory() {
    /* XP2 assembly
    0x24e5640: push   r14
    0x24e5642: push   rbx
    0x24e5643: push   rax
    0x24e5644: mov    rbx,rdi
    0x24e5647: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e564c: mov    rax,QWORD PTR [rip+0x1639345]        # 3b1e998 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>+0x9a2b0>
    0x24e5653: add    rax,0x10
    0x24e5657: mov    QWORD PTR [rbx],rax
    0x24e565a: lea    rdi,[rip+0x9b5880]        # 2e9aee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57b1>
    0x24e5661: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e5666: mov    DWORD PTR [rbx+0x8],eax
    0x24e5669: add    rsp,0x8
    0x24e566d: pop    rbx
    0x24e566e: pop    r14
    0x24e5670: ret
    0x24e5671: mov    r14,rax
    0x24e5674: mov    rdi,rbx
    0x24e5677: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e567c: mov    rdi,r14
    0x24e567f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e5640";
}
// XP2 pending 0x24e5760
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::~EffectFactory() {
    /* XP2 assembly
    0x24e5760: push   rbx
    0x24e5761: mov    rbx,rdi
    0x24e5764: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e5769: mov    rdi,rbx
    0x24e576c: pop    rbx
    0x24e576d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e5760";
}
// XP2 pending 0x24e5780
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::GetTypeId() const {
    /* XP2 assembly
    0x24e5780: mov    eax,DWORD PTR [rdi+0x8]
    0x24e5783: ret
    */
    throw "TODO: reconstruct 0x24e5780";
}
// XP2 pending 0x24e5790
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::GetTypeName() const {
    /* XP2 assembly
    0x24e5790: lea    rax,[rip+0x9b574a]        # 2e9aee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57b1>
    0x24e5797: ret
    */
    throw "TODO: reconstruct 0x24e5790";
}
// XP2 pending 0x24e57a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e57a0: ret
    */
    throw "TODO: reconstruct 0x24e57a0";
}
// XP2 pending 0x24e57b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e57b0: mov    al,0x1
    0x24e57b2: ret
    */
    throw "TODO: reconstruct 0x24e57b0";
}
// XP2 pending 0x24e57c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e57c0: push   r15
    0x24e57c2: push   r14
    0x24e57c4: push   rbx
    0x24e57c5: sub    rsp,0x20
    0x24e57c9: mov    r14,rdx
    0x24e57cc: mov    rbx,rdi
    0x24e57cf: lea    r15,[rsp+0x8]
    0x24e57d4: mov    rdi,r15
    0x24e57d7: call   1f92530 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeEnvoysHere>::Allocator()@plt>
    0x24e57dc: lea    rdi,[rsp+0x10]
    0x24e57e1: mov    rsi,r15
    0x24e57e4: call   1e59bc0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeEnvoysHere> std::__1::shared_ptr<GameEffects::Effects::GrantFreeEnvoysHere>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeEnvoysHere>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeEnvoysHere> const&)@plt>
    0x24e57e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e57ee: test   rdi,rdi
    0x24e57f1: je     24e5816
    0x24e57f3: mov    rsi,r14
    0x24e57f6: call   1e9f680 <GameEffects::Effects::GrantFreeEnvoysHere::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e57fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e5800: mov    QWORD PTR [rbx],rax
    0x24e5803: mov    rax,QWORD PTR [rsp+0x18]
    0x24e5808: mov    QWORD PTR [rbx+0x8],rax
    0x24e580c: xorps  xmm0,xmm0
    0x24e580f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e5814: jmp    24e581c
    0x24e5816: xorps  xmm0,xmm0
    0x24e5819: movups XMMWORD PTR [rbx],xmm0
    0x24e581c: lea    rdi,[rsp+0x10]
    0x24e5821: call   1e27ce0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeEnvoysHere>::~shared_ptr()@plt>
    0x24e5826: lea    rdi,[rsp+0x8]
    0x24e582b: call   1ee4110 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeEnvoysHere>::~Allocator()@plt>
    0x24e5830: mov    rax,rbx
    0x24e5833: add    rsp,0x20
    0x24e5837: pop    rbx
    0x24e5838: pop    r14
    0x24e583a: pop    r15
    0x24e583c: ret
    0x24e583d: mov    rbx,rax
    0x24e5840: lea    rdi,[rsp+0x10]
    0x24e5845: call   1e27ce0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeEnvoysHere>::~shared_ptr()@plt>
    0x24e584a: jmp    24e584f
    0x24e584c: mov    rbx,rax
    0x24e584f: lea    rdi,[rsp+0x8]
    0x24e5854: call   1ee4110 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeEnvoysHere>::~Allocator()@plt>
    0x24e5859: mov    rdi,rbx
    0x24e585c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e57c0";
}
// XP2 pending 0x24e5870
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e5870: xor    eax,eax
    0x24e5872: cmp    QWORD PTR [rsi],0x0
    0x24e5876: sete   al
    0x24e5879: lea    eax,[rax+rax*4]
    0x24e587c: ret
    */
    throw "TODO: reconstruct 0x24e5870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>
// XP2 pending 0x24e5ba0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::EffectFactory() {
    /* XP2 assembly
    0x24e5ba0: push   r14
    0x24e5ba2: push   rbx
    0x24e5ba3: push   rax
    0x24e5ba4: mov    rbx,rdi
    0x24e5ba7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e5bac: mov    rax,QWORD PTR [rip+0x1626985]        # 3b0c538 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>+0x87d90>
    0x24e5bb3: add    rax,0x10
    0x24e5bb7: mov    QWORD PTR [rbx],rax
    0x24e5bba: lea    rdi,[rip+0x92dde6]        # 2e139a7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ef7>
    0x24e5bc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e5bc6: mov    DWORD PTR [rbx+0x8],eax
    0x24e5bc9: add    rsp,0x8
    0x24e5bcd: pop    rbx
    0x24e5bce: pop    r14
    0x24e5bd0: ret
    0x24e5bd1: mov    r14,rax
    0x24e5bd4: mov    rdi,rbx
    0x24e5bd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e5bdc: mov    rdi,r14
    0x24e5bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e5ba0";
}
// XP2 pending 0x24e5cc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24e5cc0: push   rbx
    0x24e5cc1: mov    rbx,rdi
    0x24e5cc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e5cc9: mov    rdi,rbx
    0x24e5ccc: pop    rbx
    0x24e5ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e5cc0";
}
// XP2 pending 0x24e5ce0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24e5ce0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e5ce3: ret
    */
    throw "TODO: reconstruct 0x24e5ce0";
}
// XP2 pending 0x24e5cf0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24e5cf0: lea    rax,[rip+0x92dcb0]        # 2e139a7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ef7>
    0x24e5cf7: ret
    */
    throw "TODO: reconstruct 0x24e5cf0";
}
// XP2 pending 0x24e5d00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e5d00: ret
    */
    throw "TODO: reconstruct 0x24e5d00";
}
// XP2 pending 0x24e5d10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e5d10: mov    al,0x1
    0x24e5d12: ret
    */
    throw "TODO: reconstruct 0x24e5d10";
}
// XP2 pending 0x24e5d20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e5d20: push   r15
    0x24e5d22: push   r14
    0x24e5d24: push   rbx
    0x24e5d25: sub    rsp,0x20
    0x24e5d29: mov    r14,rdx
    0x24e5d2c: mov    rbx,rdi
    0x24e5d2f: lea    r15,[rsp+0x8]
    0x24e5d34: mov    rdi,r15
    0x24e5d37: call   1e7e910 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::Allocator()@plt>
    0x24e5d3c: lea    rdi,[rsp+0x10]
    0x24e5d41: mov    rsi,r15
    0x24e5d44: call   1e11280 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeGreatPersonClassInCity> std::__1::shared_ptr<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeGreatPersonClassInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeGreatPersonClassInCity> const&)@plt>
    0x24e5d49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e5d4e: test   rdi,rdi
    0x24e5d51: je     24e5d76
    0x24e5d53: mov    rsi,r14
    0x24e5d56: call   1e30be0 <GameEffects::Effects::GrantFreeGreatPersonClassInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e5d5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e5d60: mov    QWORD PTR [rbx],rax
    0x24e5d63: mov    rax,QWORD PTR [rsp+0x18]
    0x24e5d68: mov    QWORD PTR [rbx+0x8],rax
    0x24e5d6c: xorps  xmm0,xmm0
    0x24e5d6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e5d74: jmp    24e5d7c
    0x24e5d76: xorps  xmm0,xmm0
    0x24e5d79: movups XMMWORD PTR [rbx],xmm0
    0x24e5d7c: lea    rdi,[rsp+0x10]
    0x24e5d81: call   1f2ae60 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::~shared_ptr()@plt>
    0x24e5d86: lea    rdi,[rsp+0x8]
    0x24e5d8b: call   1e235a0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::~Allocator()@plt>
    0x24e5d90: mov    rax,rbx
    0x24e5d93: add    rsp,0x20
    0x24e5d97: pop    rbx
    0x24e5d98: pop    r14
    0x24e5d9a: pop    r15
    0x24e5d9c: ret
    0x24e5d9d: mov    rbx,rax
    0x24e5da0: lea    rdi,[rsp+0x10]
    0x24e5da5: call   1f2ae60 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::~shared_ptr()@plt>
    0x24e5daa: jmp    24e5daf
    0x24e5dac: mov    rbx,rax
    0x24e5daf: lea    rdi,[rsp+0x8]
    0x24e5db4: call   1e235a0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::~Allocator()@plt>
    0x24e5db9: mov    rdi,rbx
    0x24e5dbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e5d20";
}
// XP2 pending 0x24e5dd0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e5dd0: xor    eax,eax
    0x24e5dd2: cmp    QWORD PTR [rsi],0x0
    0x24e5dd6: sete   al
    0x24e5dd9: lea    eax,[rax+rax*4]
    0x24e5ddc: ret
    */
    throw "TODO: reconstruct 0x24e5dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>
// XP2 pending 0x261e5d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::EffectFactory() {
    /* XP2 assembly
    0x261e5d0: push   r14
    0x261e5d2: push   rbx
    0x261e5d3: push   rax
    0x261e5d4: mov    rbx,rdi
    0x261e5d7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261e5dc: mov    rax,QWORD PTR [rip+0x14f84ad]        # 3b16a90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>+0x71258>
    0x261e5e3: add    rax,0x10
    0x261e5e7: mov    QWORD PTR [rbx],rax
    0x261e5ea: lea    rdi,[rip+0x7f53de]        # 2e139cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f1f>
    0x261e5f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261e5f6: mov    DWORD PTR [rbx+0x8],eax
    0x261e5f9: add    rsp,0x8
    0x261e5fd: pop    rbx
    0x261e5fe: pop    r14
    0x261e600: ret
    0x261e601: mov    r14,rax
    0x261e604: mov    rdi,rbx
    0x261e607: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261e60c: mov    rdi,r14
    0x261e60f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261e5d0";
}
// XP2 pending 0x261e6f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::~EffectFactory() {
    /* XP2 assembly
    0x261e6f0: push   rbx
    0x261e6f1: mov    rbx,rdi
    0x261e6f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261e6f9: mov    rdi,rbx
    0x261e6fc: pop    rbx
    0x261e6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261e6f0";
}
// XP2 pending 0x261e710
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::GetTypeId() const {
    /* XP2 assembly
    0x261e710: mov    eax,DWORD PTR [rdi+0x8]
    0x261e713: ret
    */
    throw "TODO: reconstruct 0x261e710";
}
// XP2 pending 0x261e720
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::GetTypeName() const {
    /* XP2 assembly
    0x261e720: lea    rax,[rip+0x7f52a8]        # 2e139cf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f1f>
    0x261e727: ret
    */
    throw "TODO: reconstruct 0x261e720";
}
// XP2 pending 0x261e730
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261e730: ret
    */
    throw "TODO: reconstruct 0x261e730";
}
// XP2 pending 0x261e740
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261e740: mov    al,0x1
    0x261e742: ret
    */
    throw "TODO: reconstruct 0x261e740";
}
// XP2 pending 0x261e750
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261e750: push   r15
    0x261e752: push   r14
    0x261e754: push   rbx
    0x261e755: sub    rsp,0x20
    0x261e759: mov    r14,rdx
    0x261e75c: mov    rbx,rdi
    0x261e75f: lea    r15,[rsp+0x8]
    0x261e764: mov    rdi,r15
    0x261e767: call   1e4dac0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceExtracted>::Allocator()@plt>
    0x261e76c: lea    rdi,[rsp+0x10]
    0x261e771: mov    rsi,r15
    0x261e774: call   1f5d9d0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceExtracted> std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceExtracted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceExtracted>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceExtracted> const&)@plt>
    0x261e779: mov    rdi,QWORD PTR [rsp+0x10]
    0x261e77e: test   rdi,rdi
    0x261e781: je     261e7a6
    0x261e783: mov    rsi,r14
    0x261e786: call   1e03b60 <GameEffects::Effects::GrantFreeResourceExtracted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261e78b: mov    rax,QWORD PTR [rsp+0x10]
    0x261e790: mov    QWORD PTR [rbx],rax
    0x261e793: mov    rax,QWORD PTR [rsp+0x18]
    0x261e798: mov    QWORD PTR [rbx+0x8],rax
    0x261e79c: xorps  xmm0,xmm0
    0x261e79f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261e7a4: jmp    261e7ac
    0x261e7a6: xorps  xmm0,xmm0
    0x261e7a9: movups XMMWORD PTR [rbx],xmm0
    0x261e7ac: lea    rdi,[rsp+0x10]
    0x261e7b1: call   1f1f890 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceExtracted>::~shared_ptr()@plt>
    0x261e7b6: lea    rdi,[rsp+0x8]
    0x261e7bb: call   1f76590 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceExtracted>::~Allocator()@plt>
    0x261e7c0: mov    rax,rbx
    0x261e7c3: add    rsp,0x20
    0x261e7c7: pop    rbx
    0x261e7c8: pop    r14
    0x261e7ca: pop    r15
    0x261e7cc: ret
    0x261e7cd: mov    rbx,rax
    0x261e7d0: lea    rdi,[rsp+0x10]
    0x261e7d5: call   1f1f890 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceExtracted>::~shared_ptr()@plt>
    0x261e7da: jmp    261e7df
    0x261e7dc: mov    rbx,rax
    0x261e7df: lea    rdi,[rsp+0x8]
    0x261e7e4: call   1f76590 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceExtracted>::~Allocator()@plt>
    0x261e7e9: mov    rdi,rbx
    0x261e7ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261e750";
}
// XP2 pending 0x261e800
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceExtracted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261e800: xor    eax,eax
    0x261e802: cmp    QWORD PTR [rsi],0x0
    0x261e806: sete   al
    0x261e809: lea    eax,[rax+rax*4]
    0x261e80c: ret
    */
    throw "TODO: reconstruct 0x261e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>
// XP2 pending 0x24e6100
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::EffectFactory() {
    /* XP2 assembly
    0x24e6100: push   r14
    0x24e6102: push   rbx
    0x24e6103: push   rax
    0x24e6104: mov    rbx,rdi
    0x24e6107: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e610c: mov    rax,QWORD PTR [rip+0x162a0b5]        # 3b101c8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>+0x8b960>
    0x24e6113: add    rax,0x10
    0x24e6117: mov    QWORD PTR [rbx],rax
    0x24e611a: lea    rdi,[rip+0x9b4dde]        # 2e9aeff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57cf>
    0x24e6121: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e6126: mov    DWORD PTR [rbx+0x8],eax
    0x24e6129: add    rsp,0x8
    0x24e612d: pop    rbx
    0x24e612e: pop    r14
    0x24e6130: ret
    0x24e6131: mov    r14,rax
    0x24e6134: mov    rdi,rbx
    0x24e6137: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e613c: mov    rdi,r14
    0x24e613f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e6100";
}
// XP2 pending 0x24e6220
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::~EffectFactory() {
    /* XP2 assembly
    0x24e6220: push   rbx
    0x24e6221: mov    rbx,rdi
    0x24e6224: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e6229: mov    rdi,rbx
    0x24e622c: pop    rbx
    0x24e622d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e6220";
}
// XP2 pending 0x24e6240
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::GetTypeId() const {
    /* XP2 assembly
    0x24e6240: mov    eax,DWORD PTR [rdi+0x8]
    0x24e6243: ret
    */
    throw "TODO: reconstruct 0x24e6240";
}
// XP2 pending 0x24e6250
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::GetTypeName() const {
    /* XP2 assembly
    0x24e6250: lea    rax,[rip+0x9b4ca8]        # 2e9aeff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57cf>
    0x24e6257: ret
    */
    throw "TODO: reconstruct 0x24e6250";
}
// XP2 pending 0x24e6260
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e6260: ret
    */
    throw "TODO: reconstruct 0x24e6260";
}
// XP2 pending 0x24e6270
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e6270: mov    al,0x1
    0x24e6272: ret
    */
    throw "TODO: reconstruct 0x24e6270";
}
// XP2 pending 0x24e6280
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e6280: push   r15
    0x24e6282: push   r14
    0x24e6284: push   rbx
    0x24e6285: sub    rsp,0x20
    0x24e6289: mov    r14,rdx
    0x24e628c: mov    rbx,rdi
    0x24e628f: lea    r15,[rsp+0x8]
    0x24e6294: mov    rdi,r15
    0x24e6297: call   1f69e50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::Allocator()@plt>
    0x24e629c: lea    rdi,[rsp+0x10]
    0x24e62a1: mov    rsi,r15
    0x24e62a4: call   1f2bd00 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceFromUnitPlot> std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceFromUnitPlot>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceFromUnitPlot> const&)@plt>
    0x24e62a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e62ae: test   rdi,rdi
    0x24e62b1: je     24e62d6
    0x24e62b3: mov    rsi,r14
    0x24e62b6: call   1eebb80 <GameEffects::Effects::GrantFreeResourceFromUnitPlot::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e62bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e62c0: mov    QWORD PTR [rbx],rax
    0x24e62c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e62c8: mov    QWORD PTR [rbx+0x8],rax
    0x24e62cc: xorps  xmm0,xmm0
    0x24e62cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e62d4: jmp    24e62dc
    0x24e62d6: xorps  xmm0,xmm0
    0x24e62d9: movups XMMWORD PTR [rbx],xmm0
    0x24e62dc: lea    rdi,[rsp+0x10]
    0x24e62e1: call   1f65730 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::~shared_ptr()@plt>
    0x24e62e6: lea    rdi,[rsp+0x8]
    0x24e62eb: call   1f7d750 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::~Allocator()@plt>
    0x24e62f0: mov    rax,rbx
    0x24e62f3: add    rsp,0x20
    0x24e62f7: pop    rbx
    0x24e62f8: pop    r14
    0x24e62fa: pop    r15
    0x24e62fc: ret
    0x24e62fd: mov    rbx,rax
    0x24e6300: lea    rdi,[rsp+0x10]
    0x24e6305: call   1f65730 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::~shared_ptr()@plt>
    0x24e630a: jmp    24e630f
    0x24e630c: mov    rbx,rax
    0x24e630f: lea    rdi,[rsp+0x8]
    0x24e6314: call   1f7d750 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::~Allocator()@plt>
    0x24e6319: mov    rdi,rbx
    0x24e631c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e6280";
}
// XP2 pending 0x24e6330
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceFromUnitPlot>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e6330: xor    eax,eax
    0x24e6332: cmp    QWORD PTR [rsi],0x0
    0x24e6336: sete   al
    0x24e6339: lea    eax,[rax+rax*4]
    0x24e633c: ret
    */
    throw "TODO: reconstruct 0x24e6330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>
// XP2 pending 0x24e6660
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::EffectFactory() {
    /* XP2 assembly
    0x24e6660: push   r14
    0x24e6662: push   rbx
    0x24e6663: push   rax
    0x24e6664: mov    rbx,rdi
    0x24e6667: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e666c: mov    rax,QWORD PTR [rip+0x1627e35]        # 3b0e4a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>+0x89b80>
    0x24e6673: add    rax,0x10
    0x24e6677: mov    QWORD PTR [rbx],rax
    0x24e667a: lea    rdi,[rip+0x9b48a8]        # 2e9af29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57f9>
    0x24e6681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e6686: mov    DWORD PTR [rbx+0x8],eax
    0x24e6689: add    rsp,0x8
    0x24e668d: pop    rbx
    0x24e668e: pop    r14
    0x24e6690: ret
    0x24e6691: mov    r14,rax
    0x24e6694: mov    rdi,rbx
    0x24e6697: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e669c: mov    rdi,r14
    0x24e669f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e6660";
}
// XP2 pending 0x24e6780
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24e6780: push   rbx
    0x24e6781: mov    rbx,rdi
    0x24e6784: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e6789: mov    rdi,rbx
    0x24e678c: pop    rbx
    0x24e678d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e6780";
}
// XP2 pending 0x24e67a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24e67a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e67a3: ret
    */
    throw "TODO: reconstruct 0x24e67a0";
}
// XP2 pending 0x24e67b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24e67b0: lea    rax,[rip+0x9b4772]        # 2e9af29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57f9>
    0x24e67b7: ret
    */
    throw "TODO: reconstruct 0x24e67b0";
}
// XP2 pending 0x24e67c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e67c0: ret
    */
    throw "TODO: reconstruct 0x24e67c0";
}
// XP2 pending 0x24e67d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e67d0: mov    al,0x1
    0x24e67d2: ret
    */
    throw "TODO: reconstruct 0x24e67d0";
}
// XP2 pending 0x24e67e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e67e0: push   r15
    0x24e67e2: push   r14
    0x24e67e4: push   rbx
    0x24e67e5: sub    rsp,0x20
    0x24e67e9: mov    r14,rdx
    0x24e67ec: mov    rbx,rdi
    0x24e67ef: lea    r15,[rsp+0x8]
    0x24e67f4: mov    rdi,r15
    0x24e67f7: call   1ebe960 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceInCity>::Allocator()@plt>
    0x24e67fc: lea    rdi,[rsp+0x10]
    0x24e6801: mov    rsi,r15
    0x24e6804: call   1ef5690 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceInCity> std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceInCity> const&)@plt>
    0x24e6809: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e680e: test   rdi,rdi
    0x24e6811: je     24e6836
    0x24e6813: mov    rsi,r14
    0x24e6816: call   1e3f460 <GameEffects::Effects::GrantFreeResourceInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e681b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e6820: mov    QWORD PTR [rbx],rax
    0x24e6823: mov    rax,QWORD PTR [rsp+0x18]
    0x24e6828: mov    QWORD PTR [rbx+0x8],rax
    0x24e682c: xorps  xmm0,xmm0
    0x24e682f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e6834: jmp    24e683c
    0x24e6836: xorps  xmm0,xmm0
    0x24e6839: movups XMMWORD PTR [rbx],xmm0
    0x24e683c: lea    rdi,[rsp+0x10]
    0x24e6841: call   1e1eb60 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceInCity>::~shared_ptr()@plt>
    0x24e6846: lea    rdi,[rsp+0x8]
    0x24e684b: call   1e9ef90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceInCity>::~Allocator()@plt>
    0x24e6850: mov    rax,rbx
    0x24e6853: add    rsp,0x20
    0x24e6857: pop    rbx
    0x24e6858: pop    r14
    0x24e685a: pop    r15
    0x24e685c: ret
    0x24e685d: mov    rbx,rax
    0x24e6860: lea    rdi,[rsp+0x10]
    0x24e6865: call   1e1eb60 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceInCity>::~shared_ptr()@plt>
    0x24e686a: jmp    24e686f
    0x24e686c: mov    rbx,rax
    0x24e686f: lea    rdi,[rsp+0x8]
    0x24e6874: call   1e9ef90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceInCity>::~Allocator()@plt>
    0x24e6879: mov    rdi,rbx
    0x24e687c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e67e0";
}
// XP2 pending 0x24e6890
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e6890: xor    eax,eax
    0x24e6892: cmp    QWORD PTR [rsi],0x0
    0x24e6896: sete   al
    0x24e6899: lea    eax,[rax+rax*4]
    0x24e689c: ret
    */
    throw "TODO: reconstruct 0x24e6890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>
// XP2 pending 0x24e6bc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::EffectFactory() {
    /* XP2 assembly
    0x24e6bc0: push   r14
    0x24e6bc2: push   rbx
    0x24e6bc3: push   rax
    0x24e6bc4: mov    rbx,rdi
    0x24e6bc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e6bcc: mov    rax,QWORD PTR [rip+0x162dfcd]        # 3b14ba0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>+0x901b8>
    0x24e6bd3: add    rax,0x10
    0x24e6bd7: mov    QWORD PTR [rbx],rax
    0x24e6bda: lea    rdi,[rip+0x92ce13]        # 2e139f4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f44>
    0x24e6be1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e6be6: mov    DWORD PTR [rbx+0x8],eax
    0x24e6be9: add    rsp,0x8
    0x24e6bed: pop    rbx
    0x24e6bee: pop    r14
    0x24e6bf0: ret
    0x24e6bf1: mov    r14,rax
    0x24e6bf4: mov    rdi,rbx
    0x24e6bf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e6bfc: mov    rdi,r14
    0x24e6bff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e6bc0";
}
// XP2 pending 0x24e6ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::~EffectFactory() {
    /* XP2 assembly
    0x24e6ce0: push   rbx
    0x24e6ce1: mov    rbx,rdi
    0x24e6ce4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e6ce9: mov    rdi,rbx
    0x24e6cec: pop    rbx
    0x24e6ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e6ce0";
}
// XP2 pending 0x24e6d00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::GetTypeId() const {
    /* XP2 assembly
    0x24e6d00: mov    eax,DWORD PTR [rdi+0x8]
    0x24e6d03: ret
    */
    throw "TODO: reconstruct 0x24e6d00";
}
// XP2 pending 0x24e6d10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::GetTypeName() const {
    /* XP2 assembly
    0x24e6d10: lea    rax,[rip+0x92ccdd]        # 2e139f4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f44>
    0x24e6d17: ret
    */
    throw "TODO: reconstruct 0x24e6d10";
}
// XP2 pending 0x24e6d20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e6d20: ret
    */
    throw "TODO: reconstruct 0x24e6d20";
}
// XP2 pending 0x24e6d30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e6d30: mov    al,0x1
    0x24e6d32: ret
    */
    throw "TODO: reconstruct 0x24e6d30";
}
// XP2 pending 0x24e6d40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e6d40: push   r15
    0x24e6d42: push   r14
    0x24e6d44: push   rbx
    0x24e6d45: sub    rsp,0x20
    0x24e6d49: mov    r14,rdx
    0x24e6d4c: mov    rbx,rdi
    0x24e6d4f: lea    r15,[rsp+0x8]
    0x24e6d54: mov    rdi,r15
    0x24e6d57: call   1f97f50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceVisibility>::Allocator()@plt>
    0x24e6d5c: lea    rdi,[rsp+0x10]
    0x24e6d61: mov    rsi,r15
    0x24e6d64: call   1ea7a50 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceVisibility> std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceVisibility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceVisibility>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceVisibility> const&)@plt>
    0x24e6d69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e6d6e: test   rdi,rdi
    0x24e6d71: je     24e6d96
    0x24e6d73: mov    rsi,r14
    0x24e6d76: call   1f08ac0 <GameEffects::Effects::GrantFreeResourceVisibility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e6d7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e6d80: mov    QWORD PTR [rbx],rax
    0x24e6d83: mov    rax,QWORD PTR [rsp+0x18]
    0x24e6d88: mov    QWORD PTR [rbx+0x8],rax
    0x24e6d8c: xorps  xmm0,xmm0
    0x24e6d8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e6d94: jmp    24e6d9c
    0x24e6d96: xorps  xmm0,xmm0
    0x24e6d99: movups XMMWORD PTR [rbx],xmm0
    0x24e6d9c: lea    rdi,[rsp+0x10]
    0x24e6da1: call   1f3cfa0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceVisibility>::~shared_ptr()@plt>
    0x24e6da6: lea    rdi,[rsp+0x8]
    0x24e6dab: call   1ea1150 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceVisibility>::~Allocator()@plt>
    0x24e6db0: mov    rax,rbx
    0x24e6db3: add    rsp,0x20
    0x24e6db7: pop    rbx
    0x24e6db8: pop    r14
    0x24e6dba: pop    r15
    0x24e6dbc: ret
    0x24e6dbd: mov    rbx,rax
    0x24e6dc0: lea    rdi,[rsp+0x10]
    0x24e6dc5: call   1f3cfa0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeResourceVisibility>::~shared_ptr()@plt>
    0x24e6dca: jmp    24e6dcf
    0x24e6dcc: mov    rbx,rax
    0x24e6dcf: lea    rdi,[rsp+0x8]
    0x24e6dd4: call   1ea1150 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeResourceVisibility>::~Allocator()@plt>
    0x24e6dd9: mov    rdi,rbx
    0x24e6ddc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e6d40";
}
// XP2 pending 0x24e6df0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceVisibility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e6df0: xor    eax,eax
    0x24e6df2: cmp    QWORD PTR [rsi],0x0
    0x24e6df6: sete   al
    0x24e6df9: lea    eax,[rax+rax*4]
    0x24e6dfc: ret
    */
    throw "TODO: reconstruct 0x24e6df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>
// XP2 pending 0x24e7120
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::EffectFactory() {
    /* XP2 assembly
    0x24e7120: push   r14
    0x24e7122: push   rbx
    0x24e7123: push   rax
    0x24e7124: mov    rbx,rdi
    0x24e7127: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e712c: mov    rax,QWORD PTR [rip+0x1621ec5]        # 3b08ff8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>+0x84550>
    0x24e7133: add    rax,0x10
    0x24e7137: mov    QWORD PTR [rbx],rax
    0x24e713a: lea    rdi,[rip+0x9b3e0b]        # 2e9af4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x581c>
    0x24e7141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e7146: mov    DWORD PTR [rbx+0x8],eax
    0x24e7149: add    rsp,0x8
    0x24e714d: pop    rbx
    0x24e714e: pop    r14
    0x24e7150: ret
    0x24e7151: mov    r14,rax
    0x24e7154: mov    rdi,rbx
    0x24e7157: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e715c: mov    rdi,r14
    0x24e715f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e7120";
}
// XP2 pending 0x24e7240
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::~EffectFactory() {
    /* XP2 assembly
    0x24e7240: push   rbx
    0x24e7241: mov    rbx,rdi
    0x24e7244: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e7249: mov    rdi,rbx
    0x24e724c: pop    rbx
    0x24e724d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e7240";
}
// XP2 pending 0x24e7260
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::GetTypeId() const {
    /* XP2 assembly
    0x24e7260: mov    eax,DWORD PTR [rdi+0x8]
    0x24e7263: ret
    */
    throw "TODO: reconstruct 0x24e7260";
}
// XP2 pending 0x24e7270
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::GetTypeName() const {
    /* XP2 assembly
    0x24e7270: lea    rax,[rip+0x9b3cd5]        # 2e9af4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x581c>
    0x24e7277: ret
    */
    throw "TODO: reconstruct 0x24e7270";
}
// XP2 pending 0x24e7280
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e7280: ret
    */
    throw "TODO: reconstruct 0x24e7280";
}
// XP2 pending 0x24e7290
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e7290: mov    al,0x1
    0x24e7292: ret
    */
    throw "TODO: reconstruct 0x24e7290";
}
// XP2 pending 0x24e72a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e72a0: push   r15
    0x24e72a2: push   r14
    0x24e72a4: push   rbx
    0x24e72a5: sub    rsp,0x20
    0x24e72a9: mov    r14,rdx
    0x24e72ac: mov    rbx,rdi
    0x24e72af: lea    r15,[rsp+0x8]
    0x24e72b4: mov    rdi,r15
    0x24e72b7: call   1e02060 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByClass>::Allocator()@plt>
    0x24e72bc: lea    rdi,[rsp+0x10]
    0x24e72c1: mov    rsi,r15
    0x24e72c4: call   1f409e0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByClass> std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByClass> const&)@plt>
    0x24e72c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e72ce: test   rdi,rdi
    0x24e72d1: je     24e72f6
    0x24e72d3: mov    rsi,r14
    0x24e72d6: call   1e11610 <GameEffects::Effects::GrantFreeUnitByClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e72db: mov    rax,QWORD PTR [rsp+0x10]
    0x24e72e0: mov    QWORD PTR [rbx],rax
    0x24e72e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e72e8: mov    QWORD PTR [rbx+0x8],rax
    0x24e72ec: xorps  xmm0,xmm0
    0x24e72ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e72f4: jmp    24e72fc
    0x24e72f6: xorps  xmm0,xmm0
    0x24e72f9: movups XMMWORD PTR [rbx],xmm0
    0x24e72fc: lea    rdi,[rsp+0x10]
    0x24e7301: call   1e89cd0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByClass>::~shared_ptr()@plt>
    0x24e7306: lea    rdi,[rsp+0x8]
    0x24e730b: call   1e54030 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByClass>::~Allocator()@plt>
    0x24e7310: mov    rax,rbx
    0x24e7313: add    rsp,0x20
    0x24e7317: pop    rbx
    0x24e7318: pop    r14
    0x24e731a: pop    r15
    0x24e731c: ret
    0x24e731d: mov    rbx,rax
    0x24e7320: lea    rdi,[rsp+0x10]
    0x24e7325: call   1e89cd0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByClass>::~shared_ptr()@plt>
    0x24e732a: jmp    24e732f
    0x24e732c: mov    rbx,rax
    0x24e732f: lea    rdi,[rsp+0x8]
    0x24e7334: call   1e54030 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByClass>::~Allocator()@plt>
    0x24e7339: mov    rdi,rbx
    0x24e733c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e72a0";
}
// XP2 pending 0x24e7350
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e7350: xor    eax,eax
    0x24e7352: cmp    QWORD PTR [rsi],0x0
    0x24e7356: sete   al
    0x24e7359: lea    eax,[rax+rax*4]
    0x24e735c: ret
    */
    throw "TODO: reconstruct 0x24e7350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>
// XP2 pending 0x24e7680
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::EffectFactory() {
    /* XP2 assembly
    0x24e7680: push   r14
    0x24e7682: push   rbx
    0x24e7683: push   rax
    0x24e7684: mov    rbx,rdi
    0x24e7687: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e768c: mov    rax,QWORD PTR [rip+0x163048d]        # 3b17b20 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>+0x92fb8>
    0x24e7693: add    rax,0x10
    0x24e7697: mov    QWORD PTR [rbx],rax
    0x24e769a: lea    rdi,[rip+0x9b38dd]        # 2e9af7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x584e>
    0x24e76a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e76a6: mov    DWORD PTR [rbx+0x8],eax
    0x24e76a9: add    rsp,0x8
    0x24e76ad: pop    rbx
    0x24e76ae: pop    r14
    0x24e76b0: ret
    0x24e76b1: mov    r14,rax
    0x24e76b4: mov    rdi,rbx
    0x24e76b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e76bc: mov    rdi,r14
    0x24e76bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e7680";
}
// XP2 pending 0x24e77a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::~EffectFactory() {
    /* XP2 assembly
    0x24e77a0: push   rbx
    0x24e77a1: mov    rbx,rdi
    0x24e77a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e77a9: mov    rdi,rbx
    0x24e77ac: pop    rbx
    0x24e77ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e77a0";
}
// XP2 pending 0x24e77c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::GetTypeId() const {
    /* XP2 assembly
    0x24e77c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e77c3: ret
    */
    throw "TODO: reconstruct 0x24e77c0";
}
// XP2 pending 0x24e77d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::GetTypeName() const {
    /* XP2 assembly
    0x24e77d0: lea    rax,[rip+0x9b37a7]        # 2e9af7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x584e>
    0x24e77d7: ret
    */
    throw "TODO: reconstruct 0x24e77d0";
}
// XP2 pending 0x24e77e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e77e0: ret
    */
    throw "TODO: reconstruct 0x24e77e0";
}
// XP2 pending 0x24e77f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e77f0: mov    al,0x1
    0x24e77f2: ret
    */
    throw "TODO: reconstruct 0x24e77f0";
}
// XP2 pending 0x24e7800
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e7800: push   r15
    0x24e7802: push   r14
    0x24e7804: push   rbx
    0x24e7805: sub    rsp,0x20
    0x24e7809: mov    r14,rdx
    0x24e780c: mov    rbx,rdi
    0x24e780f: lea    r15,[rsp+0x8]
    0x24e7814: mov    rdi,r15
    0x24e7817: call   1ef2230 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByDomain>::Allocator()@plt>
    0x24e781c: lea    rdi,[rsp+0x10]
    0x24e7821: mov    rsi,r15
    0x24e7824: call   1ee2400 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByDomain> std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByDomain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByDomain>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByDomain> const&)@plt>
    0x24e7829: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e782e: test   rdi,rdi
    0x24e7831: je     24e7856
    0x24e7833: mov    rsi,r14
    0x24e7836: call   1e25550 <GameEffects::Effects::GrantFreeUnitByDomain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e783b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e7840: mov    QWORD PTR [rbx],rax
    0x24e7843: mov    rax,QWORD PTR [rsp+0x18]
    0x24e7848: mov    QWORD PTR [rbx+0x8],rax
    0x24e784c: xorps  xmm0,xmm0
    0x24e784f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e7854: jmp    24e785c
    0x24e7856: xorps  xmm0,xmm0
    0x24e7859: movups XMMWORD PTR [rbx],xmm0
    0x24e785c: lea    rdi,[rsp+0x10]
    0x24e7861: call   1ebf1b0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByDomain>::~shared_ptr()@plt>
    0x24e7866: lea    rdi,[rsp+0x8]
    0x24e786b: call   1e31fc0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByDomain>::~Allocator()@plt>
    0x24e7870: mov    rax,rbx
    0x24e7873: add    rsp,0x20
    0x24e7877: pop    rbx
    0x24e7878: pop    r14
    0x24e787a: pop    r15
    0x24e787c: ret
    0x24e787d: mov    rbx,rax
    0x24e7880: lea    rdi,[rsp+0x10]
    0x24e7885: call   1ebf1b0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitByDomain>::~shared_ptr()@plt>
    0x24e788a: jmp    24e788f
    0x24e788c: mov    rbx,rax
    0x24e788f: lea    rdi,[rsp+0x8]
    0x24e7894: call   1e31fc0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitByDomain>::~Allocator()@plt>
    0x24e7899: mov    rdi,rbx
    0x24e789c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e7800";
}
// XP2 pending 0x24e78b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByDomain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e78b0: xor    eax,eax
    0x24e78b2: cmp    QWORD PTR [rsi],0x0
    0x24e78b6: sete   al
    0x24e78b9: lea    eax,[rax+rax*4]
    0x24e78bc: ret
    */
    throw "TODO: reconstruct 0x24e78b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>
// XP2 pending 0x24e7d20
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::EffectFactory() {
    /* XP2 assembly
    0x24e7d20: push   r14
    0x24e7d22: push   rbx
    0x24e7d23: push   rax
    0x24e7d24: mov    rbx,rdi
    0x24e7d27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e7d2c: mov    rax,QWORD PTR [rip+0x161e88d]        # 3b065c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>+0x81998>
    0x24e7d33: add    rax,0x10
    0x24e7d37: mov    QWORD PTR [rbx],rax
    0x24e7d3a: lea    rdi,[rip+0x92bdaf]        # 2e13af0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2040>
    0x24e7d41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e7d46: mov    DWORD PTR [rbx+0x8],eax
    0x24e7d49: add    rsp,0x8
    0x24e7d4d: pop    rbx
    0x24e7d4e: pop    r14
    0x24e7d50: ret
    0x24e7d51: mov    r14,rax
    0x24e7d54: mov    rdi,rbx
    0x24e7d57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e7d5c: mov    rdi,r14
    0x24e7d5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e7d20";
}
// XP2 pending 0x24e7e40
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24e7e40: push   rbx
    0x24e7e41: mov    rbx,rdi
    0x24e7e44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e7e49: mov    rdi,rbx
    0x24e7e4c: pop    rbx
    0x24e7e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e7e40";
}
// XP2 pending 0x24e7e60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24e7e60: mov    eax,DWORD PTR [rdi+0x8]
    0x24e7e63: ret
    */
    throw "TODO: reconstruct 0x24e7e60";
}
// XP2 pending 0x24e7e70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24e7e70: lea    rax,[rip+0x92bc79]        # 2e13af0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2040>
    0x24e7e77: ret
    */
    throw "TODO: reconstruct 0x24e7e70";
}
// XP2 pending 0x24e7e80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e7e80: ret
    */
    throw "TODO: reconstruct 0x24e7e80";
}
// XP2 pending 0x24e7e90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e7e90: mov    al,0x1
    0x24e7e92: ret
    */
    throw "TODO: reconstruct 0x24e7e90";
}
// XP2 pending 0x24e7ea0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e7ea0: push   r15
    0x24e7ea2: push   r14
    0x24e7ea4: push   rbx
    0x24e7ea5: sub    rsp,0x20
    0x24e7ea9: mov    r14,rdx
    0x24e7eac: mov    rbx,rdi
    0x24e7eaf: lea    r15,[rsp+0x8]
    0x24e7eb4: mov    rdi,r15
    0x24e7eb7: call   1e37ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitInCity>::Allocator()@plt>
    0x24e7ebc: lea    rdi,[rsp+0x10]
    0x24e7ec1: mov    rsi,r15
    0x24e7ec4: call   1ebbac0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitInCity> std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitInCity> const&)@plt>
    0x24e7ec9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e7ece: test   rdi,rdi
    0x24e7ed1: je     24e7ef6
    0x24e7ed3: mov    rsi,r14
    0x24e7ed6: call   1e41090 <GameEffects::Effects::GrantFreeUnitInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e7edb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e7ee0: mov    QWORD PTR [rbx],rax
    0x24e7ee3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e7ee8: mov    QWORD PTR [rbx+0x8],rax
    0x24e7eec: xorps  xmm0,xmm0
    0x24e7eef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e7ef4: jmp    24e7efc
    0x24e7ef6: xorps  xmm0,xmm0
    0x24e7ef9: movups XMMWORD PTR [rbx],xmm0
    0x24e7efc: lea    rdi,[rsp+0x10]
    0x24e7f01: call   1ec8400 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitInCity>::~shared_ptr()@plt>
    0x24e7f06: lea    rdi,[rsp+0x8]
    0x24e7f0b: call   1ea7870 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitInCity>::~Allocator()@plt>
    0x24e7f10: mov    rax,rbx
    0x24e7f13: add    rsp,0x20
    0x24e7f17: pop    rbx
    0x24e7f18: pop    r14
    0x24e7f1a: pop    r15
    0x24e7f1c: ret
    0x24e7f1d: mov    rbx,rax
    0x24e7f20: lea    rdi,[rsp+0x10]
    0x24e7f25: call   1ec8400 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitInCity>::~shared_ptr()@plt>
    0x24e7f2a: jmp    24e7f2f
    0x24e7f2c: mov    rbx,rax
    0x24e7f2f: lea    rdi,[rsp+0x8]
    0x24e7f34: call   1ea7870 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitInCity>::~Allocator()@plt>
    0x24e7f39: mov    rdi,rbx
    0x24e7f3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e7ea0";
}
// XP2 pending 0x24e7f50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e7f50: xor    eax,eax
    0x24e7f52: cmp    QWORD PTR [rsi],0x0
    0x24e7f56: sete   al
    0x24e7f59: lea    eax,[rax+rax*4]
    0x24e7f5c: ret
    */
    throw "TODO: reconstruct 0x24e7f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>
// XP2 pending 0x24e8280
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::EffectFactory() {
    /* XP2 assembly
    0x24e8280: push   r14
    0x24e8282: push   rbx
    0x24e8283: push   rax
    0x24e8284: mov    rbx,rdi
    0x24e8287: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e828c: mov    rax,QWORD PTR [rip+0x162935d]        # 3b115f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>+0x8c908>
    0x24e8293: add    rax,0x10
    0x24e8297: mov    QWORD PTR [rbx],rax
    0x24e829a: lea    rdi,[rip+0x9b2d0d]        # 2e9afae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x587e>
    0x24e82a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e82a6: mov    DWORD PTR [rbx+0x8],eax
    0x24e82a9: add    rsp,0x8
    0x24e82ad: pop    rbx
    0x24e82ae: pop    r14
    0x24e82b0: ret
    0x24e82b1: mov    r14,rax
    0x24e82b4: mov    rdi,rbx
    0x24e82b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e82bc: mov    rdi,r14
    0x24e82bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e8280";
}
// XP2 pending 0x24e83a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::~EffectFactory() {
    /* XP2 assembly
    0x24e83a0: push   rbx
    0x24e83a1: mov    rbx,rdi
    0x24e83a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e83a9: mov    rdi,rbx
    0x24e83ac: pop    rbx
    0x24e83ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e83a0";
}
// XP2 pending 0x24e83c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::GetTypeId() const {
    /* XP2 assembly
    0x24e83c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e83c3: ret
    */
    throw "TODO: reconstruct 0x24e83c0";
}
// XP2 pending 0x24e83d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::GetTypeName() const {
    /* XP2 assembly
    0x24e83d0: lea    rax,[rip+0x9b2bd7]        # 2e9afae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x587e>
    0x24e83d7: ret
    */
    throw "TODO: reconstruct 0x24e83d0";
}
// XP2 pending 0x24e83e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e83e0: ret
    */
    throw "TODO: reconstruct 0x24e83e0";
}
// XP2 pending 0x24e83f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e83f0: mov    al,0x1
    0x24e83f2: ret
    */
    throw "TODO: reconstruct 0x24e83f0";
}
// XP2 pending 0x24e8400
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e8400: push   r15
    0x24e8402: push   r14
    0x24e8404: push   rbx
    0x24e8405: sub    rsp,0x20
    0x24e8409: mov    r14,rdx
    0x24e840c: mov    rbx,rdi
    0x24e840f: lea    r15,[rsp+0x8]
    0x24e8414: mov    rdi,r15
    0x24e8417: call   1ede420 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitOnPlot>::Allocator()@plt>
    0x24e841c: lea    rdi,[rsp+0x10]
    0x24e8421: mov    rsi,r15
    0x24e8424: call   1ef93e0 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitOnPlot> std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitOnPlot>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitOnPlot>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitOnPlot> const&)@plt>
    0x24e8429: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e842e: test   rdi,rdi
    0x24e8431: je     24e8456
    0x24e8433: mov    rsi,r14
    0x24e8436: call   1f80320 <GameEffects::Effects::GrantFreeUnitOnPlot::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e843b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e8440: mov    QWORD PTR [rbx],rax
    0x24e8443: mov    rax,QWORD PTR [rsp+0x18]
    0x24e8448: mov    QWORD PTR [rbx+0x8],rax
    0x24e844c: xorps  xmm0,xmm0
    0x24e844f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e8454: jmp    24e845c
    0x24e8456: xorps  xmm0,xmm0
    0x24e8459: movups XMMWORD PTR [rbx],xmm0
    0x24e845c: lea    rdi,[rsp+0x10]
    0x24e8461: call   1eec930 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitOnPlot>::~shared_ptr()@plt>
    0x24e8466: lea    rdi,[rsp+0x8]
    0x24e846b: call   1f62bd0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitOnPlot>::~Allocator()@plt>
    0x24e8470: mov    rax,rbx
    0x24e8473: add    rsp,0x20
    0x24e8477: pop    rbx
    0x24e8478: pop    r14
    0x24e847a: pop    r15
    0x24e847c: ret
    0x24e847d: mov    rbx,rax
    0x24e8480: lea    rdi,[rsp+0x10]
    0x24e8485: call   1eec930 <std::__1::shared_ptr<GameEffects::Effects::GrantFreeUnitOnPlot>::~shared_ptr()@plt>
    0x24e848a: jmp    24e848f
    0x24e848c: mov    rbx,rax
    0x24e848f: lea    rdi,[rsp+0x8]
    0x24e8494: call   1f62bd0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantFreeUnitOnPlot>::~Allocator()@plt>
    0x24e8499: mov    rdi,rbx
    0x24e849c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e8400";
}
// XP2 pending 0x24e84b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitOnPlot>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e84b0: xor    eax,eax
    0x24e84b2: cmp    QWORD PTR [rsi],0x0
    0x24e84b6: sete   al
    0x24e84b9: lea    eax,[rax+rax*4]
    0x24e84bc: ret
    */
    throw "TODO: reconstruct 0x24e84b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>
// XP2 pending 0x24e87e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::EffectFactory() {
    /* XP2 assembly
    0x24e87e0: push   r14
    0x24e87e2: push   rbx
    0x24e87e3: push   rax
    0x24e87e4: mov    rbx,rdi
    0x24e87e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e87ec: mov    rax,QWORD PTR [rip+0x1620ca5]        # 3b09498 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>+0x846f0>
    0x24e87f3: add    rax,0x10
    0x24e87f7: mov    QWORD PTR [rbx],rax
    0x24e87fa: lea    rdi,[rip+0x9b27e5]        # 2e9afe6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58b6>
    0x24e8801: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e8806: mov    DWORD PTR [rbx+0x8],eax
    0x24e8809: add    rsp,0x8
    0x24e880d: pop    rbx
    0x24e880e: pop    r14
    0x24e8810: ret
    0x24e8811: mov    r14,rax
    0x24e8814: mov    rdi,rbx
    0x24e8817: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e881c: mov    rdi,r14
    0x24e881f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e87e0";
}
// XP2 pending 0x24e8900
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::~EffectFactory() {
    /* XP2 assembly
    0x24e8900: push   rbx
    0x24e8901: mov    rbx,rdi
    0x24e8904: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e8909: mov    rdi,rbx
    0x24e890c: pop    rbx
    0x24e890d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e8900";
}
// XP2 pending 0x24e8920
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::GetTypeId() const {
    /* XP2 assembly
    0x24e8920: mov    eax,DWORD PTR [rdi+0x8]
    0x24e8923: ret
    */
    throw "TODO: reconstruct 0x24e8920";
}
// XP2 pending 0x24e8930
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::GetTypeName() const {
    /* XP2 assembly
    0x24e8930: lea    rax,[rip+0x9b26af]        # 2e9afe6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58b6>
    0x24e8937: ret
    */
    throw "TODO: reconstruct 0x24e8930";
}
// XP2 pending 0x24e8940
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e8940: ret
    */
    throw "TODO: reconstruct 0x24e8940";
}
// XP2 pending 0x24e8950
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e8950: mov    al,0x1
    0x24e8952: ret
    */
    throw "TODO: reconstruct 0x24e8950";
}
// XP2 pending 0x24e8960
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e8960: push   r14
    0x24e8962: push   rbx
    0x24e8963: sub    rsp,0x28
    0x24e8967: mov    rbx,rdi
    0x24e896a: lea    r14,[rsp+0x8]
    0x24e896f: mov    rdi,r14
    0x24e8972: call   1e5feb0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantHealAfterAction>::Allocator()@plt>
    0x24e8977: lea    rdi,[rsp+0x10]
    0x24e897c: mov    rsi,r14
    0x24e897f: call   1e86d20 <std::__1::shared_ptr<GameEffects::Effects::GrantHealAfterAction> std::__1::shared_ptr<GameEffects::Effects::GrantHealAfterAction>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantHealAfterAction>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantHealAfterAction> const&)@plt>
    0x24e8984: cmp    QWORD PTR [rsp+0x10],0x0
    0x24e898a: je     24e89a7
    0x24e898c: mov    rax,QWORD PTR [rsp+0x10]
    0x24e8991: mov    QWORD PTR [rbx],rax
    0x24e8994: mov    rax,QWORD PTR [rsp+0x18]
    0x24e8999: mov    QWORD PTR [rbx+0x8],rax
    0x24e899d: xorps  xmm0,xmm0
    0x24e89a0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e89a5: jmp    24e89ad
    0x24e89a7: xorps  xmm0,xmm0
    0x24e89aa: movups XMMWORD PTR [rbx],xmm0
    0x24e89ad: lea    rdi,[rsp+0x10]
    0x24e89b2: call   1e161f0 <std::__1::shared_ptr<GameEffects::Effects::GrantHealAfterAction>::~shared_ptr()@plt>
    0x24e89b7: lea    rdi,[rsp+0x8]
    0x24e89bc: call   1f97300 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantHealAfterAction>::~Allocator()@plt>
    0x24e89c1: mov    rax,rbx
    0x24e89c4: add    rsp,0x28
    0x24e89c8: pop    rbx
    0x24e89c9: pop    r14
    0x24e89cb: ret
    0x24e89cc: mov    rbx,rax
    0x24e89cf: lea    rdi,[rsp+0x8]
    0x24e89d4: call   1f97300 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantHealAfterAction>::~Allocator()@plt>
    0x24e89d9: mov    rdi,rbx
    0x24e89dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e8960";
}
// XP2 pending 0x24e89f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e89f0: xor    eax,eax
    0x24e89f2: cmp    QWORD PTR [rsi],0x0
    0x24e89f6: sete   al
    0x24e89f9: lea    eax,[rax+rax*4]
    0x24e89fc: ret
    */
    throw "TODO: reconstruct 0x24e89f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>
// XP2 pending 0x25a1020
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::EffectFactory() {
    /* XP2 assembly
    0x25a1020: push   r14
    0x25a1022: push   rbx
    0x25a1023: push   rax
    0x25a1024: mov    rbx,rdi
    0x25a1027: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a102c: mov    rax,QWORD PTR [rip+0x1575ce5]        # 3b16d18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>+0x7f230>
    0x25a1033: add    rax,0x10
    0x25a1037: mov    QWORD PTR [rbx],rax
    0x25a103a: lea    rdi,[rip+0x8fe4a9]        # 2e9f4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9dba>
    0x25a1041: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a1046: mov    DWORD PTR [rbx+0x8],eax
    0x25a1049: add    rsp,0x8
    0x25a104d: pop    rbx
    0x25a104e: pop    r14
    0x25a1050: ret
    0x25a1051: mov    r14,rax
    0x25a1054: mov    rdi,rbx
    0x25a1057: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a105c: mov    rdi,r14
    0x25a105f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a1020";
}
// XP2 pending 0x25a1140
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::~EffectFactory() {
    /* XP2 assembly
    0x25a1140: push   rbx
    0x25a1141: mov    rbx,rdi
    0x25a1144: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a1149: mov    rdi,rbx
    0x25a114c: pop    rbx
    0x25a114d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a1140";
}
// XP2 pending 0x25a1160
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::GetTypeId() const {
    /* XP2 assembly
    0x25a1160: mov    eax,DWORD PTR [rdi+0x8]
    0x25a1163: ret
    */
    throw "TODO: reconstruct 0x25a1160";
}
// XP2 pending 0x25a1170
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::GetTypeName() const {
    /* XP2 assembly
    0x25a1170: lea    rax,[rip+0x8fe373]        # 2e9f4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9dba>
    0x25a1177: ret
    */
    throw "TODO: reconstruct 0x25a1170";
}
// XP2 pending 0x25a1180
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a1180: ret
    */
    throw "TODO: reconstruct 0x25a1180";
}
// XP2 pending 0x25a1190
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a1190: mov    al,0x1
    0x25a1192: ret
    */
    throw "TODO: reconstruct 0x25a1190";
}
// XP2 pending 0x25a11a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a11a0: push   r15
    0x25a11a2: push   r14
    0x25a11a4: push   rbx
    0x25a11a5: sub    rsp,0x20
    0x25a11a9: mov    r14,rdx
    0x25a11ac: mov    rbx,rdi
    0x25a11af: lea    r15,[rsp+0x8]
    0x25a11b4: mov    rdi,r15
    0x25a11b7: call   1f621c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantImprovementAdjacentYields>::Allocator()@plt>
    0x25a11bc: lea    rdi,[rsp+0x10]
    0x25a11c1: mov    rsi,r15
    0x25a11c4: call   1f553c0 <std::__1::shared_ptr<GameEffects::Effects::GrantImprovementAdjacentYields> std::__1::shared_ptr<GameEffects::Effects::GrantImprovementAdjacentYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantImprovementAdjacentYields>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantImprovementAdjacentYields> const&)@plt>
    0x25a11c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a11ce: test   rdi,rdi
    0x25a11d1: je     25a11f6
    0x25a11d3: mov    rsi,r14
    0x25a11d6: call   1f286e0 <GameEffects::Effects::GrantImprovementAdjacentYields::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a11db: mov    rax,QWORD PTR [rsp+0x10]
    0x25a11e0: mov    QWORD PTR [rbx],rax
    0x25a11e3: mov    rax,QWORD PTR [rsp+0x18]
    0x25a11e8: mov    QWORD PTR [rbx+0x8],rax
    0x25a11ec: xorps  xmm0,xmm0
    0x25a11ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a11f4: jmp    25a11fc
    0x25a11f6: xorps  xmm0,xmm0
    0x25a11f9: movups XMMWORD PTR [rbx],xmm0
    0x25a11fc: lea    rdi,[rsp+0x10]
    0x25a1201: call   1ea0290 <std::__1::shared_ptr<GameEffects::Effects::GrantImprovementAdjacentYields>::~shared_ptr()@plt>
    0x25a1206: lea    rdi,[rsp+0x8]
    0x25a120b: call   1e5ec70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantImprovementAdjacentYields>::~Allocator()@plt>
    0x25a1210: mov    rax,rbx
    0x25a1213: add    rsp,0x20
    0x25a1217: pop    rbx
    0x25a1218: pop    r14
    0x25a121a: pop    r15
    0x25a121c: ret
    0x25a121d: mov    rbx,rax
    0x25a1220: lea    rdi,[rsp+0x10]
    0x25a1225: call   1ea0290 <std::__1::shared_ptr<GameEffects::Effects::GrantImprovementAdjacentYields>::~shared_ptr()@plt>
    0x25a122a: jmp    25a122f
    0x25a122c: mov    rbx,rax
    0x25a122f: lea    rdi,[rsp+0x8]
    0x25a1234: call   1e5ec70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantImprovementAdjacentYields>::~Allocator()@plt>
    0x25a1239: mov    rdi,rbx
    0x25a123c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a11a0";
}
// XP2 pending 0x25a1250
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a1250: xor    eax,eax
    0x25a1252: cmp    QWORD PTR [rsi],0x0
    0x25a1256: sete   al
    0x25a1259: lea    eax,[rax+rax*4]
    0x25a125c: ret
    */
    throw "TODO: reconstruct 0x25a1250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>
// XP2 pending 0x24e8d20
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::EffectFactory() {
    /* XP2 assembly
    0x24e8d20: push   r14
    0x24e8d22: push   rbx
    0x24e8d23: push   rax
    0x24e8d24: mov    rbx,rdi
    0x24e8d27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e8d2c: mov    rax,QWORD PTR [rip+0x16215cd]        # 3b0a300 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>+0x85498>
    0x24e8d33: add    rax,0x10
    0x24e8d37: mov    QWORD PTR [rbx],rax
    0x24e8d3a: lea    rdi,[rip+0x92acd9]        # 2e13a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f6a>
    0x24e8d41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e8d46: mov    DWORD PTR [rbx+0x8],eax
    0x24e8d49: add    rsp,0x8
    0x24e8d4d: pop    rbx
    0x24e8d4e: pop    r14
    0x24e8d50: ret
    0x24e8d51: mov    r14,rax
    0x24e8d54: mov    rdi,rbx
    0x24e8d57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e8d5c: mov    rdi,r14
    0x24e8d5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e8d20";
}
// XP2 pending 0x24e8e40
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::~EffectFactory() {
    /* XP2 assembly
    0x24e8e40: push   rbx
    0x24e8e41: mov    rbx,rdi
    0x24e8e44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e8e49: mov    rdi,rbx
    0x24e8e4c: pop    rbx
    0x24e8e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e8e40";
}
// XP2 pending 0x24e8e60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::GetTypeId() const {
    /* XP2 assembly
    0x24e8e60: mov    eax,DWORD PTR [rdi+0x8]
    0x24e8e63: ret
    */
    throw "TODO: reconstruct 0x24e8e60";
}
// XP2 pending 0x24e8e70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::GetTypeName() const {
    /* XP2 assembly
    0x24e8e70: lea    rax,[rip+0x92aba3]        # 2e13a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f6a>
    0x24e8e77: ret
    */
    throw "TODO: reconstruct 0x24e8e70";
}
// XP2 pending 0x24e8e80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e8e80: mov    rdi,rsi
    0x24e8e83: jmp    1f90d00 <GameEffects::Effects::GrantInfluenceToken::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24e8e80";
}
// XP2 pending 0x24e8e90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e8e90: mov    al,0x1
    0x24e8e92: ret
    */
    throw "TODO: reconstruct 0x24e8e90";
}
// XP2 pending 0x24e8ea0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e8ea0: push   r15
    0x24e8ea2: push   r14
    0x24e8ea4: push   rbx
    0x24e8ea5: sub    rsp,0x20
    0x24e8ea9: mov    r14,rdx
    0x24e8eac: mov    rbx,rdi
    0x24e8eaf: lea    r15,[rsp+0x8]
    0x24e8eb4: mov    rdi,r15
    0x24e8eb7: call   1e98fd0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceToken>::Allocator()@plt>
    0x24e8ebc: lea    rdi,[rsp+0x10]
    0x24e8ec1: mov    rsi,r15
    0x24e8ec4: call   1e7f6e0 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceToken> std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceToken>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceToken>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceToken> const&)@plt>
    0x24e8ec9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e8ece: test   rdi,rdi
    0x24e8ed1: je     24e8ef6
    0x24e8ed3: mov    rsi,r14
    0x24e8ed6: call   1e79da0 <GameEffects::Effects::GrantInfluenceToken::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e8edb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e8ee0: mov    QWORD PTR [rbx],rax
    0x24e8ee3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e8ee8: mov    QWORD PTR [rbx+0x8],rax
    0x24e8eec: xorps  xmm0,xmm0
    0x24e8eef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e8ef4: jmp    24e8efc
    0x24e8ef6: xorps  xmm0,xmm0
    0x24e8ef9: movups XMMWORD PTR [rbx],xmm0
    0x24e8efc: lea    rdi,[rsp+0x10]
    0x24e8f01: call   1e7fdc0 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceToken>::~shared_ptr()@plt>
    0x24e8f06: lea    rdi,[rsp+0x8]
    0x24e8f0b: call   1f46db0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceToken>::~Allocator()@plt>
    0x24e8f10: mov    rax,rbx
    0x24e8f13: add    rsp,0x20
    0x24e8f17: pop    rbx
    0x24e8f18: pop    r14
    0x24e8f1a: pop    r15
    0x24e8f1c: ret
    0x24e8f1d: mov    rbx,rax
    0x24e8f20: lea    rdi,[rsp+0x10]
    0x24e8f25: call   1e7fdc0 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceToken>::~shared_ptr()@plt>
    0x24e8f2a: jmp    24e8f2f
    0x24e8f2c: mov    rbx,rax
    0x24e8f2f: lea    rdi,[rsp+0x8]
    0x24e8f34: call   1f46db0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceToken>::~Allocator()@plt>
    0x24e8f39: mov    rdi,rbx
    0x24e8f3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e8ea0";
}
// XP2 pending 0x24e8f50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceToken>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e8f50: xor    eax,eax
    0x24e8f52: cmp    QWORD PTR [rsi],0x0
    0x24e8f56: sete   al
    0x24e8f59: lea    eax,[rax+rax*4]
    0x24e8f5c: ret
    */
    throw "TODO: reconstruct 0x24e8f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>
// XP2 pending 0x261eb30
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::EffectFactory() {
    /* XP2 assembly
    0x261eb30: push   r14
    0x261eb32: push   rbx
    0x261eb33: push   rax
    0x261eb34: mov    rbx,rdi
    0x261eb37: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261eb3c: mov    rax,QWORD PTR [rip+0x14fec05]        # 3b1d748 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>+0x77e50>
    0x261eb43: add    rax,0x10
    0x261eb47: mov    QWORD PTR [rbx],rax
    0x261eb4a: lea    rdi,[rip+0x88599a]        # 2ea44eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xedbb>
    0x261eb51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261eb56: mov    DWORD PTR [rbx+0x8],eax
    0x261eb59: add    rsp,0x8
    0x261eb5d: pop    rbx
    0x261eb5e: pop    r14
    0x261eb60: ret
    0x261eb61: mov    r14,rax
    0x261eb64: mov    rdi,rbx
    0x261eb67: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261eb6c: mov    rdi,r14
    0x261eb6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261eb30";
}
// XP2 pending 0x261ec50
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::~EffectFactory() {
    /* XP2 assembly
    0x261ec50: push   rbx
    0x261ec51: mov    rbx,rdi
    0x261ec54: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261ec59: mov    rdi,rbx
    0x261ec5c: pop    rbx
    0x261ec5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261ec50";
}
// XP2 pending 0x261ec70
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::GetTypeId() const {
    /* XP2 assembly
    0x261ec70: mov    eax,DWORD PTR [rdi+0x8]
    0x261ec73: ret
    */
    throw "TODO: reconstruct 0x261ec70";
}
// XP2 pending 0x261ec80
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::GetTypeName() const {
    /* XP2 assembly
    0x261ec80: lea    rax,[rip+0x885864]        # 2ea44eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xedbb>
    0x261ec87: ret
    */
    throw "TODO: reconstruct 0x261ec80";
}
// XP2 pending 0x261ec90
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261ec90: mov    rdi,rsi
    0x261ec93: jmp    1ee6e30 <GameEffects::Effects::GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x261ec90";
}
// XP2 pending 0x261eca0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261eca0: mov    al,0x1
    0x261eca2: ret
    */
    throw "TODO: reconstruct 0x261eca0";
}
// XP2 pending 0x261ecb0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261ecb0: push   r15
    0x261ecb2: push   r14
    0x261ecb4: push   rbx
    0x261ecb5: sub    rsp,0x20
    0x261ecb9: mov    r14,rdx
    0x261ecbc: mov    rbx,rdi
    0x261ecbf: lea    r15,[rsp+0x8]
    0x261ecc4: mov    rdi,r15
    0x261ecc7: call   1e86bb0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::Allocator()@plt>
    0x261eccc: lea    rdi,[rsp+0x10]
    0x261ecd1: mov    rsi,r15
    0x261ecd4: call   1f2fb70 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceTokenLevyMilitary> const&)@plt>
    0x261ecd9: mov    rdi,QWORD PTR [rsp+0x10]
    0x261ecde: test   rdi,rdi
    0x261ece1: je     261ed06
    0x261ece3: mov    rsi,r14
    0x261ece6: call   1ea4070 <GameEffects::Effects::GrantInfluenceTokenLevyMilitary::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261eceb: mov    rax,QWORD PTR [rsp+0x10]
    0x261ecf0: mov    QWORD PTR [rbx],rax
    0x261ecf3: mov    rax,QWORD PTR [rsp+0x18]
    0x261ecf8: mov    QWORD PTR [rbx+0x8],rax
    0x261ecfc: xorps  xmm0,xmm0
    0x261ecff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261ed04: jmp    261ed0c
    0x261ed06: xorps  xmm0,xmm0
    0x261ed09: movups XMMWORD PTR [rbx],xmm0
    0x261ed0c: lea    rdi,[rsp+0x10]
    0x261ed11: call   1e77870 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::~shared_ptr()@plt>
    0x261ed16: lea    rdi,[rsp+0x8]
    0x261ed1b: call   1ef64b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::~Allocator()@plt>
    0x261ed20: mov    rax,rbx
    0x261ed23: add    rsp,0x20
    0x261ed27: pop    rbx
    0x261ed28: pop    r14
    0x261ed2a: pop    r15
    0x261ed2c: ret
    0x261ed2d: mov    rbx,rax
    0x261ed30: lea    rdi,[rsp+0x10]
    0x261ed35: call   1e77870 <std::__1::shared_ptr<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::~shared_ptr()@plt>
    0x261ed3a: jmp    261ed3f
    0x261ed3c: mov    rbx,rax
    0x261ed3f: lea    rdi,[rsp+0x8]
    0x261ed44: call   1ef64b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::~Allocator()@plt>
    0x261ed49: mov    rdi,rbx
    0x261ed4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261ecb0";
}
// XP2 pending 0x261ed60
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantInfluenceTokenLevyMilitary>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261ed60: xor    eax,eax
    0x261ed62: cmp    QWORD PTR [rsi],0x0
    0x261ed66: sete   al
    0x261ed69: lea    eax,[rax+rax*4]
    0x261ed6c: ret
    */
    throw "TODO: reconstruct 0x261ed60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>
// XP2 pending 0x24e9280
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::EffectFactory() {
    /* XP2 assembly
    0x24e9280: push   r14
    0x24e9282: push   rbx
    0x24e9283: push   rax
    0x24e9284: mov    rbx,rdi
    0x24e9287: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e928c: mov    rax,QWORD PTR [rip+0x16207f5]        # 3b09a88 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>+0x84b60>
    0x24e9293: add    rax,0x10
    0x24e9297: mov    QWORD PTR [rbx],rax
    0x24e929a: lea    rdi,[rip+0x92a796]        # 2e13a37 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f87>
    0x24e92a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e92a6: mov    DWORD PTR [rbx+0x8],eax
    0x24e92a9: add    rsp,0x8
    0x24e92ad: pop    rbx
    0x24e92ae: pop    r14
    0x24e92b0: ret
    0x24e92b1: mov    r14,rax
    0x24e92b4: mov    rdi,rbx
    0x24e92b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e92bc: mov    rdi,r14
    0x24e92bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e9280";
}
// XP2 pending 0x24e93a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::~EffectFactory() {
    /* XP2 assembly
    0x24e93a0: push   rbx
    0x24e93a1: mov    rbx,rdi
    0x24e93a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e93a9: mov    rdi,rbx
    0x24e93ac: pop    rbx
    0x24e93ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e93a0";
}
// XP2 pending 0x24e93c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::GetTypeId() const {
    /* XP2 assembly
    0x24e93c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24e93c3: ret
    */
    throw "TODO: reconstruct 0x24e93c0";
}
// XP2 pending 0x24e93d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::GetTypeName() const {
    /* XP2 assembly
    0x24e93d0: lea    rax,[rip+0x92a660]        # 2e13a37 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f87>
    0x24e93d7: ret
    */
    throw "TODO: reconstruct 0x24e93d0";
}
// XP2 pending 0x24e93e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e93e0: ret
    */
    throw "TODO: reconstruct 0x24e93e0";
}
// XP2 pending 0x24e93f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e93f0: mov    al,0x1
    0x24e93f2: ret
    */
    throw "TODO: reconstruct 0x24e93f0";
}
// XP2 pending 0x24e9400
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e9400: push   r15
    0x24e9402: push   r14
    0x24e9404: push   rbx
    0x24e9405: sub    rsp,0x20
    0x24e9409: mov    r14,rdx
    0x24e940c: mov    rbx,rdi
    0x24e940f: lea    r15,[rsp+0x8]
    0x24e9414: mov    rdi,r15
    0x24e9417: call   1ec5ae0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromHarvest>::Allocator()@plt>
    0x24e941c: lea    rdi,[rsp+0x10]
    0x24e9421: mov    rsi,r15
    0x24e9424: call   1eb4f30 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromHarvest> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromHarvest>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromHarvest>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromHarvest> const&)@plt>
    0x24e9429: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e942e: test   rdi,rdi
    0x24e9431: je     24e9456
    0x24e9433: mov    rsi,r14
    0x24e9436: call   1eaa890 <GameEffects::Effects::GrantPlayerFaithFromHarvest::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e943b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e9440: mov    QWORD PTR [rbx],rax
    0x24e9443: mov    rax,QWORD PTR [rsp+0x18]
    0x24e9448: mov    QWORD PTR [rbx+0x8],rax
    0x24e944c: xorps  xmm0,xmm0
    0x24e944f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e9454: jmp    24e945c
    0x24e9456: xorps  xmm0,xmm0
    0x24e9459: movups XMMWORD PTR [rbx],xmm0
    0x24e945c: lea    rdi,[rsp+0x10]
    0x24e9461: call   1f9eee0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromHarvest>::~shared_ptr()@plt>
    0x24e9466: lea    rdi,[rsp+0x8]
    0x24e946b: call   1f25b40 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromHarvest>::~Allocator()@plt>
    0x24e9470: mov    rax,rbx
    0x24e9473: add    rsp,0x20
    0x24e9477: pop    rbx
    0x24e9478: pop    r14
    0x24e947a: pop    r15
    0x24e947c: ret
    0x24e947d: mov    rbx,rax
    0x24e9480: lea    rdi,[rsp+0x10]
    0x24e9485: call   1f9eee0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromHarvest>::~shared_ptr()@plt>
    0x24e948a: jmp    24e948f
    0x24e948c: mov    rbx,rax
    0x24e948f: lea    rdi,[rsp+0x8]
    0x24e9494: call   1f25b40 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromHarvest>::~Allocator()@plt>
    0x24e9499: mov    rdi,rbx
    0x24e949c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e9400";
}
// XP2 pending 0x24e94b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromHarvest>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e94b0: xor    eax,eax
    0x24e94b2: cmp    QWORD PTR [rsi],0x0
    0x24e94b6: sete   al
    0x24e94b9: lea    eax,[rax+rax*4]
    0x24e94bc: ret
    */
    throw "TODO: reconstruct 0x24e94b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>
// XP2 pending 0x24e97e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::EffectFactory() {
    /* XP2 assembly
    0x24e97e0: push   r14
    0x24e97e2: push   rbx
    0x24e97e3: push   rax
    0x24e97e4: mov    rbx,rdi
    0x24e97e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e97ec: mov    rax,QWORD PTR [rip+0x16374c5]        # 3b20cb8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>+0x9bcd0>
    0x24e97f3: add    rax,0x10
    0x24e97f7: mov    QWORD PTR [rbx],rax
    0x24e97fa: lea    rdi,[rip+0x92a25d]        # 2e13a5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fae>
    0x24e9801: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e9806: mov    DWORD PTR [rbx+0x8],eax
    0x24e9809: add    rsp,0x8
    0x24e980d: pop    rbx
    0x24e980e: pop    r14
    0x24e9810: ret
    0x24e9811: mov    r14,rax
    0x24e9814: mov    rdi,rbx
    0x24e9817: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e981c: mov    rdi,r14
    0x24e981f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e97e0";
}
// XP2 pending 0x24e9900
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::~EffectFactory() {
    /* XP2 assembly
    0x24e9900: push   rbx
    0x24e9901: mov    rbx,rdi
    0x24e9904: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e9909: mov    rdi,rbx
    0x24e990c: pop    rbx
    0x24e990d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e9900";
}
// XP2 pending 0x24e9920
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::GetTypeId() const {
    /* XP2 assembly
    0x24e9920: mov    eax,DWORD PTR [rdi+0x8]
    0x24e9923: ret
    */
    throw "TODO: reconstruct 0x24e9920";
}
// XP2 pending 0x24e9930
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::GetTypeName() const {
    /* XP2 assembly
    0x24e9930: lea    rax,[rip+0x92a127]        # 2e13a5e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fae>
    0x24e9937: ret
    */
    throw "TODO: reconstruct 0x24e9930";
}
// XP2 pending 0x24e9940
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e9940: ret
    */
    throw "TODO: reconstruct 0x24e9940";
}
// XP2 pending 0x24e9950
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e9950: mov    al,0x1
    0x24e9952: ret
    */
    throw "TODO: reconstruct 0x24e9950";
}
// XP2 pending 0x24e9960
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e9960: push   r15
    0x24e9962: push   r14
    0x24e9964: push   rbx
    0x24e9965: sub    rsp,0x20
    0x24e9969: mov    r14,rdx
    0x24e996c: mov    rbx,rdi
    0x24e996f: lea    r15,[rsp+0x8]
    0x24e9974: mov    rdi,r15
    0x24e9977: call   1f10020 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::Allocator()@plt>
    0x24e997c: lea    rdi,[rsp+0x10]
    0x24e9981: mov    rsi,r15
    0x24e9984: call   1e81070 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature> const&)@plt>
    0x24e9989: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e998e: test   rdi,rdi
    0x24e9991: je     24e99b6
    0x24e9993: mov    rsi,r14
    0x24e9996: call   1f04250 <GameEffects::Effects::GrantPlayerFaithFromRemoveFeature::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e999b: mov    rax,QWORD PTR [rsp+0x10]
    0x24e99a0: mov    QWORD PTR [rbx],rax
    0x24e99a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24e99a8: mov    QWORD PTR [rbx+0x8],rax
    0x24e99ac: xorps  xmm0,xmm0
    0x24e99af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e99b4: jmp    24e99bc
    0x24e99b6: xorps  xmm0,xmm0
    0x24e99b9: movups XMMWORD PTR [rbx],xmm0
    0x24e99bc: lea    rdi,[rsp+0x10]
    0x24e99c1: call   1e6e9f0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::~shared_ptr()@plt>
    0x24e99c6: lea    rdi,[rsp+0x8]
    0x24e99cb: call   1f23a10 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::~Allocator()@plt>
    0x24e99d0: mov    rax,rbx
    0x24e99d3: add    rsp,0x20
    0x24e99d7: pop    rbx
    0x24e99d8: pop    r14
    0x24e99da: pop    r15
    0x24e99dc: ret
    0x24e99dd: mov    rbx,rax
    0x24e99e0: lea    rdi,[rsp+0x10]
    0x24e99e5: call   1e6e9f0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::~shared_ptr()@plt>
    0x24e99ea: jmp    24e99ef
    0x24e99ec: mov    rbx,rax
    0x24e99ef: lea    rdi,[rsp+0x8]
    0x24e99f4: call   1f23a10 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::~Allocator()@plt>
    0x24e99f9: mov    rdi,rbx
    0x24e99fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e9960";
}
// XP2 pending 0x24e9a10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e9a10: xor    eax,eax
    0x24e9a12: cmp    QWORD PTR [rsi],0x0
    0x24e9a16: sete   al
    0x24e9a19: lea    eax,[rax+rax*4]
    0x24e9a1c: ret
    */
    throw "TODO: reconstruct 0x24e9a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>
// XP2 pending 0x261f090
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::EffectFactory() {
    /* XP2 assembly
    0x261f090: push   r14
    0x261f092: push   rbx
    0x261f093: push   rax
    0x261f094: mov    rbx,rdi
    0x261f097: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261f09c: mov    rax,QWORD PTR [rip+0x14f9e95]        # 3b18f38 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>+0x73580>
    0x261f0a3: add    rax,0x10
    0x261f0a7: mov    QWORD PTR [rbx],rax
    0x261f0aa: lea    rdi,[rip+0x885465]        # 2ea4516 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xede6>
    0x261f0b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261f0b6: mov    DWORD PTR [rbx+0x8],eax
    0x261f0b9: add    rsp,0x8
    0x261f0bd: pop    rbx
    0x261f0be: pop    r14
    0x261f0c0: ret
    0x261f0c1: mov    r14,rax
    0x261f0c4: mov    rdi,rbx
    0x261f0c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261f0cc: mov    rdi,r14
    0x261f0cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261f090";
}
// XP2 pending 0x261f1b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::~EffectFactory() {
    /* XP2 assembly
    0x261f1b0: push   rbx
    0x261f1b1: mov    rbx,rdi
    0x261f1b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261f1b9: mov    rdi,rbx
    0x261f1bc: pop    rbx
    0x261f1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261f1b0";
}
// XP2 pending 0x261f1d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::GetTypeId() const {
    /* XP2 assembly
    0x261f1d0: mov    eax,DWORD PTR [rdi+0x8]
    0x261f1d3: ret
    */
    throw "TODO: reconstruct 0x261f1d0";
}
// XP2 pending 0x261f1e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::GetTypeName() const {
    /* XP2 assembly
    0x261f1e0: lea    rax,[rip+0x88532f]        # 2ea4516 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xede6>
    0x261f1e7: ret
    */
    throw "TODO: reconstruct 0x261f1e0";
}
// XP2 pending 0x261f1f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261f1f0: ret
    */
    throw "TODO: reconstruct 0x261f1f0";
}
// XP2 pending 0x261f200
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261f200: mov    al,0x1
    0x261f202: ret
    */
    throw "TODO: reconstruct 0x261f200";
}
// XP2 pending 0x261f210
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261f210: push   r15
    0x261f212: push   r14
    0x261f214: push   rbx
    0x261f215: sub    rsp,0x20
    0x261f219: mov    r14,rdx
    0x261f21c: mov    rbx,rdi
    0x261f21f: lea    r15,[rsp+0x8]
    0x261f224: mov    rdi,r15
    0x261f227: call   1ea3d80 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::Allocator()@plt>
    0x261f22c: lea    rdi,[rsp+0x10]
    0x261f231: mov    rsi,r15
    0x261f234: call   1f2acd0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFreeResourceExtracted> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFreeResourceExtracted>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFreeResourceExtracted> const&)@plt>
    0x261f239: mov    rdi,QWORD PTR [rsp+0x10]
    0x261f23e: test   rdi,rdi
    0x261f241: je     261f266
    0x261f243: mov    rsi,r14
    0x261f246: call   1e51a20 <GameEffects::Effects::GrantPlayerFreeResourceExtracted::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261f24b: mov    rax,QWORD PTR [rsp+0x10]
    0x261f250: mov    QWORD PTR [rbx],rax
    0x261f253: mov    rax,QWORD PTR [rsp+0x18]
    0x261f258: mov    QWORD PTR [rbx+0x8],rax
    0x261f25c: xorps  xmm0,xmm0
    0x261f25f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261f264: jmp    261f26c
    0x261f266: xorps  xmm0,xmm0
    0x261f269: movups XMMWORD PTR [rbx],xmm0
    0x261f26c: lea    rdi,[rsp+0x10]
    0x261f271: call   1f29de0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::~shared_ptr()@plt>
    0x261f276: lea    rdi,[rsp+0x8]
    0x261f27b: call   1ed24f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::~Allocator()@plt>
    0x261f280: mov    rax,rbx
    0x261f283: add    rsp,0x20
    0x261f287: pop    rbx
    0x261f288: pop    r14
    0x261f28a: pop    r15
    0x261f28c: ret
    0x261f28d: mov    rbx,rax
    0x261f290: lea    rdi,[rsp+0x10]
    0x261f295: call   1f29de0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::~shared_ptr()@plt>
    0x261f29a: jmp    261f29f
    0x261f29c: mov    rbx,rax
    0x261f29f: lea    rdi,[rsp+0x8]
    0x261f2a4: call   1ed24f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::~Allocator()@plt>
    0x261f2a9: mov    rdi,rbx
    0x261f2ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261f210";
}
// XP2 pending 0x261f2c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerFreeResourceExtracted>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261f2c0: xor    eax,eax
    0x261f2c2: cmp    QWORD PTR [rsi],0x0
    0x261f2c6: sete   al
    0x261f2c9: lea    eax,[rax+rax*4]
    0x261f2cc: ret
    */
    throw "TODO: reconstruct 0x261f2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>
// XP2 pending 0x24e9d40
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::EffectFactory() {
    /* XP2 assembly
    0x24e9d40: push   r14
    0x24e9d42: push   rbx
    0x24e9d43: push   rax
    0x24e9d44: mov    rbx,rdi
    0x24e9d47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24e9d4c: mov    rax,QWORD PTR [rip+0x16306e5]        # 3b1a438 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>+0x95390>
    0x24e9d53: add    rax,0x10
    0x24e9d57: mov    QWORD PTR [rbx],rax
    0x24e9d5a: lea    rdi,[rip+0x9b12a4]        # 2e9b005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58d5>
    0x24e9d61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24e9d66: mov    DWORD PTR [rbx+0x8],eax
    0x24e9d69: add    rsp,0x8
    0x24e9d6d: pop    rbx
    0x24e9d6e: pop    r14
    0x24e9d70: ret
    0x24e9d71: mov    r14,rax
    0x24e9d74: mov    rdi,rbx
    0x24e9d77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e9d7c: mov    rdi,r14
    0x24e9d7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e9d40";
}
// XP2 pending 0x24e9e60
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::~EffectFactory() {
    /* XP2 assembly
    0x24e9e60: push   rbx
    0x24e9e61: mov    rbx,rdi
    0x24e9e64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24e9e69: mov    rdi,rbx
    0x24e9e6c: pop    rbx
    0x24e9e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24e9e60";
}
// XP2 pending 0x24e9e80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::GetTypeId() const {
    /* XP2 assembly
    0x24e9e80: mov    eax,DWORD PTR [rdi+0x8]
    0x24e9e83: ret
    */
    throw "TODO: reconstruct 0x24e9e80";
}
// XP2 pending 0x24e9e90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::GetTypeName() const {
    /* XP2 assembly
    0x24e9e90: lea    rax,[rip+0x9b116e]        # 2e9b005 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58d5>
    0x24e9e97: ret
    */
    throw "TODO: reconstruct 0x24e9e90";
}
// XP2 pending 0x24e9ea0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24e9ea0: ret
    */
    throw "TODO: reconstruct 0x24e9ea0";
}
// XP2 pending 0x24e9eb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24e9eb0: mov    al,0x1
    0x24e9eb2: ret
    */
    throw "TODO: reconstruct 0x24e9eb0";
}
// XP2 pending 0x24e9ec0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24e9ec0: push   r15
    0x24e9ec2: push   r14
    0x24e9ec4: push   rbx
    0x24e9ec5: sub    rsp,0x20
    0x24e9ec9: mov    r14,rdx
    0x24e9ecc: mov    rbx,rdi
    0x24e9ecf: lea    r15,[rsp+0x8]
    0x24e9ed4: mov    rdi,r15
    0x24e9ed7: call   1f8a8c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomCivic>::Allocator()@plt>
    0x24e9edc: lea    rdi,[rsp+0x10]
    0x24e9ee1: mov    rsi,r15
    0x24e9ee4: call   1f8dac0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomCivic> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomCivic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomCivic>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomCivic> const&)@plt>
    0x24e9ee9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24e9eee: test   rdi,rdi
    0x24e9ef1: je     24e9f16
    0x24e9ef3: mov    rsi,r14
    0x24e9ef6: call   1e51570 <GameEffects::Effects::GrantPlayerRandomCivic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24e9efb: mov    rax,QWORD PTR [rsp+0x10]
    0x24e9f00: mov    QWORD PTR [rbx],rax
    0x24e9f03: mov    rax,QWORD PTR [rsp+0x18]
    0x24e9f08: mov    QWORD PTR [rbx+0x8],rax
    0x24e9f0c: xorps  xmm0,xmm0
    0x24e9f0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24e9f14: jmp    24e9f1c
    0x24e9f16: xorps  xmm0,xmm0
    0x24e9f19: movups XMMWORD PTR [rbx],xmm0
    0x24e9f1c: lea    rdi,[rsp+0x10]
    0x24e9f21: call   1fa41d0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomCivic>::~shared_ptr()@plt>
    0x24e9f26: lea    rdi,[rsp+0x8]
    0x24e9f2b: call   1f24bc0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomCivic>::~Allocator()@plt>
    0x24e9f30: mov    rax,rbx
    0x24e9f33: add    rsp,0x20
    0x24e9f37: pop    rbx
    0x24e9f38: pop    r14
    0x24e9f3a: pop    r15
    0x24e9f3c: ret
    0x24e9f3d: mov    rbx,rax
    0x24e9f40: lea    rdi,[rsp+0x10]
    0x24e9f45: call   1fa41d0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomCivic>::~shared_ptr()@plt>
    0x24e9f4a: jmp    24e9f4f
    0x24e9f4c: mov    rbx,rax
    0x24e9f4f: lea    rdi,[rsp+0x8]
    0x24e9f54: call   1f24bc0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomCivic>::~Allocator()@plt>
    0x24e9f59: mov    rdi,rbx
    0x24e9f5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24e9ec0";
}
// XP2 pending 0x24e9f70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24e9f70: xor    eax,eax
    0x24e9f72: cmp    QWORD PTR [rsi],0x0
    0x24e9f76: sete   al
    0x24e9f79: lea    eax,[rax+rax*4]
    0x24e9f7c: ret
    */
    throw "TODO: reconstruct 0x24e9f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>
// XP2 pending 0x24ea2a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::EffectFactory() {
    /* XP2 assembly
    0x24ea2a0: push   r14
    0x24ea2a2: push   rbx
    0x24ea2a3: push   rax
    0x24ea2a4: mov    rbx,rdi
    0x24ea2a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ea2ac: mov    rax,QWORD PTR [rip+0x1625855]        # 3b0fb08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>+0x8a9a0>
    0x24ea2b3: add    rax,0x10
    0x24ea2b7: mov    QWORD PTR [rbx],rax
    0x24ea2ba: lea    rdi,[rip+0x9b0d65]        # 2e9b026 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58f6>
    0x24ea2c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ea2c6: mov    DWORD PTR [rbx+0x8],eax
    0x24ea2c9: add    rsp,0x8
    0x24ea2cd: pop    rbx
    0x24ea2ce: pop    r14
    0x24ea2d0: ret
    0x24ea2d1: mov    r14,rax
    0x24ea2d4: mov    rdi,rbx
    0x24ea2d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ea2dc: mov    rdi,r14
    0x24ea2df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ea2a0";
}
// XP2 pending 0x24ea3c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::~EffectFactory() {
    /* XP2 assembly
    0x24ea3c0: push   rbx
    0x24ea3c1: mov    rbx,rdi
    0x24ea3c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ea3c9: mov    rdi,rbx
    0x24ea3cc: pop    rbx
    0x24ea3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ea3c0";
}
// XP2 pending 0x24ea3e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::GetTypeId() const {
    /* XP2 assembly
    0x24ea3e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ea3e3: ret
    */
    throw "TODO: reconstruct 0x24ea3e0";
}
// XP2 pending 0x24ea3f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::GetTypeName() const {
    /* XP2 assembly
    0x24ea3f0: lea    rax,[rip+0x9b0c2f]        # 2e9b026 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58f6>
    0x24ea3f7: ret
    */
    throw "TODO: reconstruct 0x24ea3f0";
}
// XP2 pending 0x24ea400
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ea400: ret
    */
    throw "TODO: reconstruct 0x24ea400";
}
// XP2 pending 0x24ea410
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ea410: mov    al,0x1
    0x24ea412: ret
    */
    throw "TODO: reconstruct 0x24ea410";
}
// XP2 pending 0x24ea420
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ea420: push   r15
    0x24ea422: push   r14
    0x24ea424: push   rbx
    0x24ea425: sub    rsp,0x20
    0x24ea429: mov    r14,rdx
    0x24ea42c: mov    rbx,rdi
    0x24ea42f: lea    r15,[rsp+0x8]
    0x24ea434: mov    rdi,r15
    0x24ea437: call   1f90330 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomTechnology>::Allocator()@plt>
    0x24ea43c: lea    rdi,[rsp+0x10]
    0x24ea441: mov    rsi,r15
    0x24ea444: call   1e2f520 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomTechnology> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomTechnology>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomTechnology>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomTechnology> const&)@plt>
    0x24ea449: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ea44e: test   rdi,rdi
    0x24ea451: je     24ea476
    0x24ea453: mov    rsi,r14
    0x24ea456: call   1e6fd30 <GameEffects::Effects::GrantPlayerRandomTechnology::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ea45b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ea460: mov    QWORD PTR [rbx],rax
    0x24ea463: mov    rax,QWORD PTR [rsp+0x18]
    0x24ea468: mov    QWORD PTR [rbx+0x8],rax
    0x24ea46c: xorps  xmm0,xmm0
    0x24ea46f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ea474: jmp    24ea47c
    0x24ea476: xorps  xmm0,xmm0
    0x24ea479: movups XMMWORD PTR [rbx],xmm0
    0x24ea47c: lea    rdi,[rsp+0x10]
    0x24ea481: call   1f9f3b0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomTechnology>::~shared_ptr()@plt>
    0x24ea486: lea    rdi,[rsp+0x8]
    0x24ea48b: call   1e226d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomTechnology>::~Allocator()@plt>
    0x24ea490: mov    rax,rbx
    0x24ea493: add    rsp,0x20
    0x24ea497: pop    rbx
    0x24ea498: pop    r14
    0x24ea49a: pop    r15
    0x24ea49c: ret
    0x24ea49d: mov    rbx,rax
    0x24ea4a0: lea    rdi,[rsp+0x10]
    0x24ea4a5: call   1f9f3b0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerRandomTechnology>::~shared_ptr()@plt>
    0x24ea4aa: jmp    24ea4af
    0x24ea4ac: mov    rbx,rax
    0x24ea4af: lea    rdi,[rsp+0x8]
    0x24ea4b4: call   1e226d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerRandomTechnology>::~Allocator()@plt>
    0x24ea4b9: mov    rdi,rbx
    0x24ea4bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ea420";
}
// XP2 pending 0x24ea4d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ea4d0: xor    eax,eax
    0x24ea4d2: cmp    QWORD PTR [rsi],0x0
    0x24ea4d6: sete   al
    0x24ea4d9: lea    eax,[rax+rax*4]
    0x24ea4dc: ret
    */
    throw "TODO: reconstruct 0x24ea4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>
// XP2 pending 0x24ea800
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::EffectFactory() {
    /* XP2 assembly
    0x24ea800: push   r14
    0x24ea802: push   rbx
    0x24ea803: push   rax
    0x24ea804: mov    rbx,rdi
    0x24ea807: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ea80c: mov    rax,QWORD PTR [rip+0x16258fd]        # 3b10110 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>+0x8aee8>
    0x24ea813: add    rax,0x10
    0x24ea817: mov    QWORD PTR [rbx],rax
    0x24ea81a: lea    rdi,[rip+0x9b082b]        # 2e9b04c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x591c>
    0x24ea821: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ea826: mov    DWORD PTR [rbx+0x8],eax
    0x24ea829: add    rsp,0x8
    0x24ea82d: pop    rbx
    0x24ea82e: pop    r14
    0x24ea830: ret
    0x24ea831: mov    r14,rax
    0x24ea834: mov    rdi,rbx
    0x24ea837: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ea83c: mov    rdi,r14
    0x24ea83f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ea800";
}
// XP2 pending 0x24ea920
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::~EffectFactory() {
    /* XP2 assembly
    0x24ea920: push   rbx
    0x24ea921: mov    rbx,rdi
    0x24ea924: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ea929: mov    rdi,rbx
    0x24ea92c: pop    rbx
    0x24ea92d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ea920";
}
// XP2 pending 0x24ea940
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::GetTypeId() const {
    /* XP2 assembly
    0x24ea940: mov    eax,DWORD PTR [rdi+0x8]
    0x24ea943: ret
    */
    throw "TODO: reconstruct 0x24ea940";
}
// XP2 pending 0x24ea950
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::GetTypeName() const {
    /* XP2 assembly
    0x24ea950: lea    rax,[rip+0x9b06f5]        # 2e9b04c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x591c>
    0x24ea957: ret
    */
    throw "TODO: reconstruct 0x24ea950";
}
// XP2 pending 0x24ea960
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ea960: ret
    */
    throw "TODO: reconstruct 0x24ea960";
}
// XP2 pending 0x24ea970
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ea970: mov    al,0x1
    0x24ea972: ret
    */
    throw "TODO: reconstruct 0x24ea970";
}
// XP2 pending 0x24ea980
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ea980: push   r15
    0x24ea982: push   r14
    0x24ea984: push   rbx
    0x24ea985: sub    rsp,0x20
    0x24ea989: mov    r14,rdx
    0x24ea98c: mov    rbx,rdi
    0x24ea98f: lea    r15,[rsp+0x8]
    0x24ea994: mov    rdi,r15
    0x24ea997: call   1e93190 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::Allocator()@plt>
    0x24ea99c: lea    rdi,[rsp+0x10]
    0x24ea9a1: mov    rsi,r15
    0x24ea9a4: call   1ea50b0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated> const&)@plt>
    0x24ea9a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ea9ae: test   rdi,rdi
    0x24ea9b1: je     24ea9d6
    0x24ea9b3: mov    rsi,r14
    0x24ea9b6: call   1e17560 <GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ea9bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ea9c0: mov    QWORD PTR [rbx],rax
    0x24ea9c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ea9c8: mov    QWORD PTR [rbx+0x8],rax
    0x24ea9cc: xorps  xmm0,xmm0
    0x24ea9cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ea9d4: jmp    24ea9dc
    0x24ea9d6: xorps  xmm0,xmm0
    0x24ea9d9: movups XMMWORD PTR [rbx],xmm0
    0x24ea9dc: lea    rdi,[rsp+0x10]
    0x24ea9e1: call   1f7d670 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::~shared_ptr()@plt>
    0x24ea9e6: lea    rdi,[rsp+0x8]
    0x24ea9eb: call   1e01070 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::~Allocator()@plt>
    0x24ea9f0: mov    rax,rbx
    0x24ea9f3: add    rsp,0x20
    0x24ea9f7: pop    rbx
    0x24ea9f8: pop    r14
    0x24ea9fa: pop    r15
    0x24ea9fc: ret
    0x24ea9fd: mov    rbx,rax
    0x24eaa00: lea    rdi,[rsp+0x10]
    0x24eaa05: call   1f7d670 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::~shared_ptr()@plt>
    0x24eaa0a: jmp    24eaa0f
    0x24eaa0c: mov    rbx,rax
    0x24eaa0f: lea    rdi,[rsp+0x8]
    0x24eaa14: call   1e01070 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::~Allocator()@plt>
    0x24eaa19: mov    rdi,rbx
    0x24eaa1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ea980";
}
// XP2 pending 0x24eaa30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eaa30: xor    eax,eax
    0x24eaa32: cmp    QWORD PTR [rsi],0x0
    0x24eaa36: sete   al
    0x24eaa39: lea    eax,[rax+rax*4]
    0x24eaa3c: ret
    */
    throw "TODO: reconstruct 0x24eaa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>
// XP2 pending 0x24ead60
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::EffectFactory() {
    /* XP2 assembly
    0x24ead60: push   r14
    0x24ead62: push   rbx
    0x24ead63: push   rax
    0x24ead64: mov    rbx,rdi
    0x24ead67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ead6c: mov    rax,QWORD PTR [rip+0x1628845]        # 3b135b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>+0x8e2d0>
    0x24ead73: add    rax,0x10
    0x24ead77: mov    QWORD PTR [rbx],rax
    0x24ead7a: lea    rdi,[rip+0x9b0309]        # 2e9b08a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x595a>
    0x24ead81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ead86: mov    DWORD PTR [rbx+0x8],eax
    0x24ead89: add    rsp,0x8
    0x24ead8d: pop    rbx
    0x24ead8e: pop    r14
    0x24ead90: ret
    0x24ead91: mov    r14,rax
    0x24ead94: mov    rdi,rbx
    0x24ead97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ead9c: mov    rdi,r14
    0x24ead9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ead60";
}
// XP2 pending 0x24eae80
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::~EffectFactory() {
    /* XP2 assembly
    0x24eae80: push   rbx
    0x24eae81: mov    rbx,rdi
    0x24eae84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eae89: mov    rdi,rbx
    0x24eae8c: pop    rbx
    0x24eae8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24eae80";
}
// XP2 pending 0x24eaea0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::GetTypeId() const {
    /* XP2 assembly
    0x24eaea0: mov    eax,DWORD PTR [rdi+0x8]
    0x24eaea3: ret
    */
    throw "TODO: reconstruct 0x24eaea0";
}
// XP2 pending 0x24eaeb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::GetTypeName() const {
    /* XP2 assembly
    0x24eaeb0: lea    rax,[rip+0x9b01d3]        # 2e9b08a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x595a>
    0x24eaeb7: ret
    */
    throw "TODO: reconstruct 0x24eaeb0";
}
// XP2 pending 0x24eaec0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24eaec0: ret
    */
    throw "TODO: reconstruct 0x24eaec0";
}
// XP2 pending 0x24eaed0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24eaed0: mov    al,0x1
    0x24eaed2: ret
    */
    throw "TODO: reconstruct 0x24eaed0";
}
// XP2 pending 0x24eaee0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24eaee0: push   r15
    0x24eaee2: push   r14
    0x24eaee4: push   rbx
    0x24eaee5: sub    rsp,0x20
    0x24eaee9: mov    r14,rdx
    0x24eaeec: mov    rbx,rdi
    0x24eaeef: lea    r15,[rsp+0x8]
    0x24eaef4: mov    rdi,r15
    0x24eaef7: call   1e1a9a0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::Allocator()@plt>
    0x24eaefc: lea    rdi,[rsp+0x10]
    0x24eaf01: mov    rsi,r15
    0x24eaf04: call   1e98eb0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> const&)@plt>
    0x24eaf09: mov    rdi,QWORD PTR [rsp+0x10]
    0x24eaf0e: test   rdi,rdi
    0x24eaf11: je     24eaf36
    0x24eaf13: mov    rsi,r14
    0x24eaf16: call   1ee50c0 <GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24eaf1b: mov    rax,QWORD PTR [rsp+0x10]
    0x24eaf20: mov    QWORD PTR [rbx],rax
    0x24eaf23: mov    rax,QWORD PTR [rsp+0x18]
    0x24eaf28: mov    QWORD PTR [rbx+0x8],rax
    0x24eaf2c: xorps  xmm0,xmm0
    0x24eaf2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24eaf34: jmp    24eaf3c
    0x24eaf36: xorps  xmm0,xmm0
    0x24eaf39: movups XMMWORD PTR [rbx],xmm0
    0x24eaf3c: lea    rdi,[rsp+0x10]
    0x24eaf41: call   1e13840 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::~shared_ptr()@plt>
    0x24eaf46: lea    rdi,[rsp+0x8]
    0x24eaf4b: call   1e9df20 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::~Allocator()@plt>
    0x24eaf50: mov    rax,rbx
    0x24eaf53: add    rsp,0x20
    0x24eaf57: pop    rbx
    0x24eaf58: pop    r14
    0x24eaf5a: pop    r15
    0x24eaf5c: ret
    0x24eaf5d: mov    rbx,rax
    0x24eaf60: lea    rdi,[rsp+0x10]
    0x24eaf65: call   1e13840 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::~shared_ptr()@plt>
    0x24eaf6a: jmp    24eaf6f
    0x24eaf6c: mov    rbx,rax
    0x24eaf6f: lea    rdi,[rsp+0x8]
    0x24eaf74: call   1e9df20 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::~Allocator()@plt>
    0x24eaf79: mov    rdi,rbx
    0x24eaf7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eaee0";
}
// XP2 pending 0x24eaf90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eaf90: xor    eax,eax
    0x24eaf92: cmp    QWORD PTR [rsi],0x0
    0x24eaf96: sete   al
    0x24eaf99: lea    eax,[rax+rax*4]
    0x24eaf9c: ret
    */
    throw "TODO: reconstruct 0x24eaf90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>
// XP2 pending 0x24eb2e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::EffectFactory() {
    /* XP2 assembly
    0x24eb2e0: push   r14
    0x24eb2e2: push   rbx
    0x24eb2e3: push   rax
    0x24eb2e4: mov    rbx,rdi
    0x24eb2e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24eb2ec: mov    rax,QWORD PTR [rip+0x162aa0d]        # 3b15d00 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>+0x90958>
    0x24eb2f3: add    rax,0x10
    0x24eb2f7: mov    QWORD PTR [rbx],rax
    0x24eb2fa: lea    rdi,[rip+0x9afdd1]        # 2e9b0d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59a2>
    0x24eb301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24eb306: mov    DWORD PTR [rbx+0x8],eax
    0x24eb309: add    rsp,0x8
    0x24eb30d: pop    rbx
    0x24eb30e: pop    r14
    0x24eb310: ret
    0x24eb311: mov    r14,rax
    0x24eb314: mov    rdi,rbx
    0x24eb317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eb31c: mov    rdi,r14
    0x24eb31f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eb2e0";
}
// XP2 pending 0x24eb400
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::~EffectFactory() {
    /* XP2 assembly
    0x24eb400: push   rbx
    0x24eb401: mov    rbx,rdi
    0x24eb404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eb409: mov    rdi,rbx
    0x24eb40c: pop    rbx
    0x24eb40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24eb400";
}
// XP2 pending 0x24eb420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::GetTypeId() const {
    /* XP2 assembly
    0x24eb420: mov    eax,DWORD PTR [rdi+0x8]
    0x24eb423: ret
    */
    throw "TODO: reconstruct 0x24eb420";
}
// XP2 pending 0x24eb430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::GetTypeName() const {
    /* XP2 assembly
    0x24eb430: lea    rax,[rip+0x9afc9b]        # 2e9b0d2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59a2>
    0x24eb437: ret
    */
    throw "TODO: reconstruct 0x24eb430";
}
// XP2 pending 0x24eb440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24eb440: ret
    */
    throw "TODO: reconstruct 0x24eb440";
}
// XP2 pending 0x24eb450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24eb450: mov    al,0x1
    0x24eb452: ret
    */
    throw "TODO: reconstruct 0x24eb450";
}
// XP2 pending 0x24eb460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24eb460: push   r15
    0x24eb462: push   r14
    0x24eb464: push   rbx
    0x24eb465: sub    rsp,0x20
    0x24eb469: mov    r14,rdx
    0x24eb46c: mov    rbx,rdi
    0x24eb46f: lea    r15,[rsp+0x8]
    0x24eb474: mov    rdi,r15
    0x24eb477: call   1f96790 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::Allocator()@plt>
    0x24eb47c: lea    rdi,[rsp+0x10]
    0x24eb481: mov    rsi,r15
    0x24eb484: call   1f048b0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechnology> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechnology>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> const&)@plt>
    0x24eb489: mov    rdi,QWORD PTR [rsp+0x10]
    0x24eb48e: test   rdi,rdi
    0x24eb491: je     24eb4b6
    0x24eb493: mov    rsi,r14
    0x24eb496: call   1ee4330 <GameEffects::Effects::GrantPlayerSpecificTechnology::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24eb49b: mov    rax,QWORD PTR [rsp+0x10]
    0x24eb4a0: mov    QWORD PTR [rbx],rax
    0x24eb4a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24eb4a8: mov    QWORD PTR [rbx+0x8],rax
    0x24eb4ac: xorps  xmm0,xmm0
    0x24eb4af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24eb4b4: jmp    24eb4bc
    0x24eb4b6: xorps  xmm0,xmm0
    0x24eb4b9: movups XMMWORD PTR [rbx],xmm0
    0x24eb4bc: lea    rdi,[rsp+0x10]
    0x24eb4c1: call   1ee7a20 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechnology>::~shared_ptr()@plt>
    0x24eb4c6: lea    rdi,[rsp+0x8]
    0x24eb4cb: call   1e4d6e0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::~Allocator()@plt>
    0x24eb4d0: mov    rax,rbx
    0x24eb4d3: add    rsp,0x20
    0x24eb4d7: pop    rbx
    0x24eb4d8: pop    r14
    0x24eb4da: pop    r15
    0x24eb4dc: ret
    0x24eb4dd: mov    rbx,rax
    0x24eb4e0: lea    rdi,[rsp+0x10]
    0x24eb4e5: call   1ee7a20 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerSpecificTechnology>::~shared_ptr()@plt>
    0x24eb4ea: jmp    24eb4ef
    0x24eb4ec: mov    rbx,rax
    0x24eb4ef: lea    rdi,[rsp+0x8]
    0x24eb4f4: call   1e4d6e0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::~Allocator()@plt>
    0x24eb4f9: mov    rdi,rbx
    0x24eb4fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eb460";
}
// XP2 pending 0x24eb510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerSpecificTechnology>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eb510: xor    eax,eax
    0x24eb512: cmp    QWORD PTR [rsi],0x0
    0x24eb516: sete   al
    0x24eb519: lea    eax,[rax+rax*4]
    0x24eb51c: ret
    */
    throw "TODO: reconstruct 0x24eb510";
}
#endif // XP2 scaffold
