
#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>
// XP2 pending 0x2597480
GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::EffectFactory() {
    /* XP2 assembly
    0x2597480: push   r14
    0x2597482: push   rbx
    0x2597483: push   rax
    0x2597484: mov    rbx,rdi
    0x2597487: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x259748c: mov    rax,QWORD PTR [rip+0x158567d]        # 3b1cb10 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>+0x86528>
    0x2597493: add    rax,0x10
    0x2597497: mov    QWORD PTR [rbx],rax
    0x259749a: lea    rdi,[rip+0x907b35]        # 2e9efd6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98a6>
    0x25974a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25974a6: mov    DWORD PTR [rbx+0x8],eax
    0x25974a9: add    rsp,0x8
    0x25974ad: pop    rbx
    0x25974ae: pop    r14
    0x25974b0: ret
    0x25974b1: mov    r14,rax
    0x25974b4: mov    rdi,rbx
    0x25974b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25974bc: mov    rdi,r14
    0x25974bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2597480";
}
// XP2 pending 0x25975a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::~EffectFactory() {
    /* XP2 assembly
    0x25975a0: push   rbx
    0x25975a1: mov    rbx,rdi
    0x25975a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25975a9: mov    rdi,rbx
    0x25975ac: pop    rbx
    0x25975ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25975a0";
}
// XP2 pending 0x25975c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::GetTypeId() const {
    /* XP2 assembly
    0x25975c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25975c3: ret
    */
    throw "TODO: reconstruct 0x25975c0";
}
// XP2 pending 0x25975d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::GetTypeName() const {
    /* XP2 assembly
    0x25975d0: lea    rax,[rip+0x9079ff]        # 2e9efd6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98a6>
    0x25975d7: ret
    */
    throw "TODO: reconstruct 0x25975d0";
}
// XP2 pending 0x25975e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25975e0: ret
    */
    throw "TODO: reconstruct 0x25975e0";
}
// XP2 pending 0x25975f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25975f0: mov    al,0x1
    0x25975f2: ret
    */
    throw "TODO: reconstruct 0x25975f0";
}
// XP2 pending 0x2597600
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2597600: push   r15
    0x2597602: push   r14
    0x2597604: push   rbx
    0x2597605: sub    rsp,0x20
    0x2597609: mov    r14,rdx
    0x259760c: mov    rbx,rdi
    0x259760f: lea    r15,[rsp+0x8]
    0x2597614: mov    rdi,r15
    0x2597617: call   1e486d0 <GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>::Allocator()@plt>
    0x259761c: lea    rdi,[rsp+0x10]
    0x2597621: mov    rsi,r15
    0x2597624: call   1e61f10 <std::__1::shared_ptr<GameEffects::Effects::AllianceGrantSharedVis> std::__1::shared_ptr<GameEffects::Effects::AllianceGrantSharedVis>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>>(GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> const&)@plt>
    0x2597629: mov    rdi,QWORD PTR [rsp+0x10]
    0x259762e: test   rdi,rdi
    0x2597631: je     2597656
    0x2597633: mov    rsi,r14
    0x2597636: call   1ebc5c0 <GameEffects::Effects::AllianceGrantSharedVis::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259763b: mov    rax,QWORD PTR [rsp+0x10]
    0x2597640: mov    QWORD PTR [rbx],rax
    0x2597643: mov    rax,QWORD PTR [rsp+0x18]
    0x2597648: mov    QWORD PTR [rbx+0x8],rax
    0x259764c: xorps  xmm0,xmm0
    0x259764f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2597654: jmp    259765c
    0x2597656: xorps  xmm0,xmm0
    0x2597659: movups XMMWORD PTR [rbx],xmm0
    0x259765c: lea    rdi,[rsp+0x10]
    0x2597661: call   1eeb420 <std::__1::shared_ptr<GameEffects::Effects::AllianceGrantSharedVis>::~shared_ptr()@plt>
    0x2597666: lea    rdi,[rsp+0x8]
    0x259766b: call   1e8eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>::~Allocator()@plt>
    0x2597670: mov    rax,rbx
    0x2597673: add    rsp,0x20
    0x2597677: pop    rbx
    0x2597678: pop    r14
    0x259767a: pop    r15
    0x259767c: ret
    0x259767d: mov    rbx,rax
    0x2597680: lea    rdi,[rsp+0x8]
    0x2597685: call   1e8eeb0 <GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>::~Allocator()@plt>
    0x259768a: mov    rdi,rbx
    0x259768d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2597600";
}
// XP2 pending 0x25976a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AllianceGrantSharedVis>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25976a0: xor    eax,eax
    0x25976a2: cmp    QWORD PTR [rsi],0x0
    0x25976a6: sete   al
    0x25976a9: lea    eax,[rax+rax*4]
    0x25976ac: ret
    */
    throw "TODO: reconstruct 0x25976a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>
// XP2 pending 0x2597a00
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::EffectFactory() {
    /* XP2 assembly
    0x2597a00: push   r14
    0x2597a02: push   rbx
    0x2597a03: push   rax
    0x2597a04: mov    rbx,rdi
    0x2597a07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2597a0c: mov    rax,QWORD PTR [rip+0x1586fad]        # 3b1e9c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>+0x88318>
    0x2597a13: add    rax,0x10
    0x2597a17: mov    QWORD PTR [rbx],rax
    0x2597a1a: lea    rdi,[rip+0x9075d6]        # 2e9eff7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98c7>
    0x2597a21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2597a26: mov    DWORD PTR [rbx+0x8],eax
    0x2597a29: add    rsp,0x8
    0x2597a2d: pop    rbx
    0x2597a2e: pop    r14
    0x2597a30: ret
    0x2597a31: mov    r14,rax
    0x2597a34: mov    rdi,rbx
    0x2597a37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2597a3c: mov    rdi,r14
    0x2597a3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2597a00";
}
// XP2 pending 0x2597b20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::~EffectFactory() {
    /* XP2 assembly
    0x2597b20: push   rbx
    0x2597b21: mov    rbx,rdi
    0x2597b24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2597b29: mov    rdi,rbx
    0x2597b2c: pop    rbx
    0x2597b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2597b20";
}
// XP2 pending 0x2597b40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::GetTypeId() const {
    /* XP2 assembly
    0x2597b40: mov    eax,DWORD PTR [rdi+0x8]
    0x2597b43: ret
    */
    throw "TODO: reconstruct 0x2597b40";
}
// XP2 pending 0x2597b50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::GetTypeName() const {
    /* XP2 assembly
    0x2597b50: lea    rax,[rip+0x9074a0]        # 2e9eff7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98c7>
    0x2597b57: ret
    */
    throw "TODO: reconstruct 0x2597b50";
}
// XP2 pending 0x2597b60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2597b60: ret
    */
    throw "TODO: reconstruct 0x2597b60";
}
// XP2 pending 0x2597b70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2597b70: mov    al,0x1
    0x2597b72: ret
    */
    throw "TODO: reconstruct 0x2597b70";
}
// XP2 pending 0x2597b80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2597b80: push   r15
    0x2597b82: push   r14
    0x2597b84: push   rbx
    0x2597b85: sub    rsp,0x20
    0x2597b89: mov    r14,rdx
    0x2597b8c: mov    rbx,rdi
    0x2597b8f: lea    r15,[rsp+0x8]
    0x2597b94: mov    rdi,r15
    0x2597b97: call   1f4e4b0 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::Allocator()@plt>
    0x2597b9c: lea    rdi,[rsp+0x10]
    0x2597ba1: mov    rsi,r15
    0x2597ba4: call   1f9c8d0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> const&)@plt>
    0x2597ba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2597bae: test   rdi,rdi
    0x2597bb1: je     2597bd6
    0x2597bb3: mov    rsi,r14
    0x2597bb6: call   1f84a70 <GameEffects::Effects::AlliancePlayerCultureSharingWithAlly::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2597bbb: mov    rax,QWORD PTR [rsp+0x10]
    0x2597bc0: mov    QWORD PTR [rbx],rax
    0x2597bc3: mov    rax,QWORD PTR [rsp+0x18]
    0x2597bc8: mov    QWORD PTR [rbx+0x8],rax
    0x2597bcc: xorps  xmm0,xmm0
    0x2597bcf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2597bd4: jmp    2597bdc
    0x2597bd6: xorps  xmm0,xmm0
    0x2597bd9: movups XMMWORD PTR [rbx],xmm0
    0x2597bdc: lea    rdi,[rsp+0x10]
    0x2597be1: call   1eb35d0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::~shared_ptr()@plt>
    0x2597be6: lea    rdi,[rsp+0x8]
    0x2597beb: call   1f99320 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::~Allocator()@plt>
    0x2597bf0: mov    rax,rbx
    0x2597bf3: add    rsp,0x20
    0x2597bf7: pop    rbx
    0x2597bf8: pop    r14
    0x2597bfa: pop    r15
    0x2597bfc: ret
    0x2597bfd: mov    rbx,rax
    0x2597c00: lea    rdi,[rsp+0x10]
    0x2597c05: call   1eb35d0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::~shared_ptr()@plt>
    0x2597c0a: jmp    2597c0f
    0x2597c0c: mov    rbx,rax
    0x2597c0f: lea    rdi,[rsp+0x8]
    0x2597c14: call   1f99320 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::~Allocator()@plt>
    0x2597c19: mov    rdi,rbx
    0x2597c1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2597b80";
}
// XP2 pending 0x2597c30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2597c30: xor    eax,eax
    0x2597c32: cmp    QWORD PTR [rsi],0x0
    0x2597c36: sete   al
    0x2597c39: lea    eax,[rax+rax*4]
    0x2597c3c: ret
    */
    throw "TODO: reconstruct 0x2597c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>
// XP2 pending 0x2597f60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::EffectFactory() {
    /* XP2 assembly
    0x2597f60: push   r14
    0x2597f62: push   rbx
    0x2597f63: push   rax
    0x2597f64: mov    rbx,rdi
    0x2597f67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2597f6c: mov    rax,QWORD PTR [rip+0x15892f5]        # 3b21268 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>+0x8ab00>
    0x2597f73: add    rax,0x10
    0x2597f77: mov    QWORD PTR [rbx],rax
    0x2597f7a: lea    rdi,[rip+0x87b645]        # 2e135c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b16>
    0x2597f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2597f86: mov    DWORD PTR [rbx+0x8],eax
    0x2597f89: add    rsp,0x8
    0x2597f8d: pop    rbx
    0x2597f8e: pop    r14
    0x2597f90: ret
    0x2597f91: mov    r14,rax
    0x2597f94: mov    rdi,rbx
    0x2597f97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2597f9c: mov    rdi,r14
    0x2597f9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2597f60";
}
// XP2 pending 0x2598080
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::~EffectFactory() {
    /* XP2 assembly
    0x2598080: push   rbx
    0x2598081: mov    rbx,rdi
    0x2598084: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2598089: mov    rdi,rbx
    0x259808c: pop    rbx
    0x259808d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2598080";
}
// XP2 pending 0x25980a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::GetTypeId() const {
    /* XP2 assembly
    0x25980a0: mov    eax,DWORD PTR [rdi+0x8]
    0x25980a3: ret
    */
    throw "TODO: reconstruct 0x25980a0";
}
// XP2 pending 0x25980b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::GetTypeName() const {
    /* XP2 assembly
    0x25980b0: lea    rax,[rip+0x87b50f]        # 2e135c6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b16>
    0x25980b7: ret
    */
    throw "TODO: reconstruct 0x25980b0";
}
// XP2 pending 0x25980c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25980c0: ret
    */
    throw "TODO: reconstruct 0x25980c0";
}
// XP2 pending 0x25980d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25980d0: mov    al,0x1
    0x25980d2: ret
    */
    throw "TODO: reconstruct 0x25980d0";
}
// XP2 pending 0x25980e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25980e0: push   r15
    0x25980e2: push   r14
    0x25980e4: push   rbx
    0x25980e5: sub    rsp,0x20
    0x25980e9: mov    r14,rdx
    0x25980ec: mov    rbx,rdi
    0x25980ef: lea    r15,[rsp+0x8]
    0x25980f4: mov    rdi,r15
    0x25980f7: call   1e36d00 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::Allocator()@plt>
    0x25980fc: lea    rdi,[rsp+0x10]
    0x2598101: mov    rsi,r15
    0x2598104: call   1e70fd0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> const&)@plt>
    0x2598109: mov    rdi,QWORD PTR [rsp+0x10]
    0x259810e: test   rdi,rdi
    0x2598111: je     2598136
    0x2598113: mov    rsi,r14
    0x2598116: call   1ee7c90 <GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259811b: mov    rax,QWORD PTR [rsp+0x10]
    0x2598120: mov    QWORD PTR [rbx],rax
    0x2598123: mov    rax,QWORD PTR [rsp+0x18]
    0x2598128: mov    QWORD PTR [rbx+0x8],rax
    0x259812c: xorps  xmm0,xmm0
    0x259812f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2598134: jmp    259813c
    0x2598136: xorps  xmm0,xmm0
    0x2598139: movups XMMWORD PTR [rbx],xmm0
    0x259813c: lea    rdi,[rsp+0x10]
    0x2598141: call   1e05220 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::~shared_ptr()@plt>
    0x2598146: lea    rdi,[rsp+0x8]
    0x259814b: call   1e82450 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::~Allocator()@plt>
    0x2598150: mov    rax,rbx
    0x2598153: add    rsp,0x20
    0x2598157: pop    rbx
    0x2598158: pop    r14
    0x259815a: pop    r15
    0x259815c: ret
    0x259815d: mov    rbx,rax
    0x2598160: lea    rdi,[rsp+0x10]
    0x2598165: call   1e05220 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::~shared_ptr()@plt>
    0x259816a: jmp    259816f
    0x259816c: mov    rbx,rax
    0x259816f: lea    rdi,[rsp+0x8]
    0x2598174: call   1e82450 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::~Allocator()@plt>
    0x2598179: mov    rdi,rbx
    0x259817c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25980e0";
}
// XP2 pending 0x2598190
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2598190: xor    eax,eax
    0x2598192: cmp    QWORD PTR [rsi],0x0
    0x2598196: sete   al
    0x2598199: lea    eax,[rax+rax*4]
    0x259819c: ret
    */
    throw "TODO: reconstruct 0x2598190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>
// XP2 pending 0x2599a40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::EffectFactory() {
    /* XP2 assembly
    0x2599a40: push   r14
    0x2599a42: push   rbx
    0x2599a43: push   rax
    0x2599a44: mov    rbx,rdi
    0x2599a47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2599a4c: mov    rax,QWORD PTR [rip+0x157d805]        # 3b17258 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>+0x80730>
    0x2599a53: add    rax,0x10
    0x2599a57: mov    QWORD PTR [rbx],rax
    0x2599a5a: lea    rdi,[rip+0x879c2b]        # 2e1368c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bdc>
    0x2599a61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2599a66: mov    DWORD PTR [rbx+0x8],eax
    0x2599a69: add    rsp,0x8
    0x2599a6d: pop    rbx
    0x2599a6e: pop    r14
    0x2599a70: ret
    0x2599a71: mov    r14,rax
    0x2599a74: mov    rdi,rbx
    0x2599a77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2599a7c: mov    rdi,r14
    0x2599a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2599a40";
}
// XP2 pending 0x2599b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::~EffectFactory() {
    /* XP2 assembly
    0x2599b60: push   rbx
    0x2599b61: mov    rbx,rdi
    0x2599b64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2599b69: mov    rdi,rbx
    0x2599b6c: pop    rbx
    0x2599b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2599b60";
}
// XP2 pending 0x2599b80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::GetTypeId() const {
    /* XP2 assembly
    0x2599b80: mov    eax,DWORD PTR [rdi+0x8]
    0x2599b83: ret
    */
    throw "TODO: reconstruct 0x2599b80";
}
// XP2 pending 0x2599b90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::GetTypeName() const {
    /* XP2 assembly
    0x2599b90: lea    rax,[rip+0x879af5]        # 2e1368c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bdc>
    0x2599b97: ret
    */
    throw "TODO: reconstruct 0x2599b90";
}
// XP2 pending 0x2599ba0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2599ba0: ret
    */
    throw "TODO: reconstruct 0x2599ba0";
}
// XP2 pending 0x2599bb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2599bb0: mov    al,0x1
    0x2599bb2: ret
    */
    throw "TODO: reconstruct 0x2599bb0";
}
// XP2 pending 0x2599bc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2599bc0: push   r15
    0x2599bc2: push   r14
    0x2599bc4: push   rbx
    0x2599bc5: sub    rsp,0x20
    0x2599bc9: mov    r14,rdx
    0x2599bcc: mov    rbx,rdi
    0x2599bcf: lea    r15,[rsp+0x8]
    0x2599bd4: mov    rdi,r15
    0x2599bd7: call   1f25e30 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::Allocator()@plt>
    0x2599bdc: lea    rdi,[rsp+0x10]
    0x2599be1: mov    rsi,r15
    0x2599be4: call   1eecdc0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> const&)@plt>
    0x2599be9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2599bee: test   rdi,rdi
    0x2599bf1: je     2599c16
    0x2599bf3: mov    rsi,r14
    0x2599bf6: call   1f6f4f0 <GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2599bfb: mov    rax,QWORD PTR [rsp+0x10]
    0x2599c00: mov    QWORD PTR [rbx],rax
    0x2599c03: mov    rax,QWORD PTR [rsp+0x18]
    0x2599c08: mov    QWORD PTR [rbx+0x8],rax
    0x2599c0c: xorps  xmm0,xmm0
    0x2599c0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2599c14: jmp    2599c1c
    0x2599c16: xorps  xmm0,xmm0
    0x2599c19: movups XMMWORD PTR [rbx],xmm0
    0x2599c1c: lea    rdi,[rsp+0x10]
    0x2599c21: call   1f87ab0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::~shared_ptr()@plt>
    0x2599c26: lea    rdi,[rsp+0x8]
    0x2599c2b: call   1fa8570 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::~Allocator()@plt>
    0x2599c30: mov    rax,rbx
    0x2599c33: add    rsp,0x20
    0x2599c37: pop    rbx
    0x2599c38: pop    r14
    0x2599c3a: pop    r15
    0x2599c3c: ret
    0x2599c3d: mov    rbx,rax
    0x2599c40: lea    rdi,[rsp+0x10]
    0x2599c45: call   1f87ab0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::~shared_ptr()@plt>
    0x2599c4a: jmp    2599c4f
    0x2599c4c: mov    rbx,rax
    0x2599c4f: lea    rdi,[rsp+0x8]
    0x2599c54: call   1fa8570 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::~Allocator()@plt>
    0x2599c59: mov    rdi,rbx
    0x2599c5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2599bc0";
}
// XP2 pending 0x2599c70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2599c70: xor    eax,eax
    0x2599c72: cmp    QWORD PTR [rsi],0x0
    0x2599c76: sete   al
    0x2599c79: lea    eax,[rax+rax*4]
    0x2599c7c: ret
    */
    throw "TODO: reconstruct 0x2599c70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>
// XP2 pending 0x25984c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::EffectFactory() {
    /* XP2 assembly
    0x25984c0: push   r14
    0x25984c2: push   rbx
    0x25984c3: push   rax
    0x25984c4: mov    rbx,rdi
    0x25984c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25984cc: mov    rax,QWORD PTR [rip+0x156ffe5]        # 3b084b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>+0x71c90>
    0x25984d3: add    rax,0x10
    0x25984d7: mov    QWORD PTR [rbx],rax
    0x25984da: lea    rdi,[rip+0x906b36]        # 2e9f017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98e7>
    0x25984e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25984e6: mov    DWORD PTR [rbx+0x8],eax
    0x25984e9: add    rsp,0x8
    0x25984ed: pop    rbx
    0x25984ee: pop    r14
    0x25984f0: ret
    0x25984f1: mov    r14,rax
    0x25984f4: mov    rdi,rbx
    0x25984f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25984fc: mov    rdi,r14
    0x25984ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25984c0";
}
// XP2 pending 0x25985e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::~EffectFactory() {
    /* XP2 assembly
    0x25985e0: push   rbx
    0x25985e1: mov    rbx,rdi
    0x25985e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25985e9: mov    rdi,rbx
    0x25985ec: pop    rbx
    0x25985ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25985e0";
}
// XP2 pending 0x2598600
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::GetTypeId() const {
    /* XP2 assembly
    0x2598600: mov    eax,DWORD PTR [rdi+0x8]
    0x2598603: ret
    */
    throw "TODO: reconstruct 0x2598600";
}
// XP2 pending 0x2598610
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::GetTypeName() const {
    /* XP2 assembly
    0x2598610: lea    rax,[rip+0x906a00]        # 2e9f017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x98e7>
    0x2598617: ret
    */
    throw "TODO: reconstruct 0x2598610";
}
// XP2 pending 0x2598620
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2598620: ret
    */
    throw "TODO: reconstruct 0x2598620";
}
// XP2 pending 0x2598630
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2598630: mov    al,0x1
    0x2598632: ret
    */
    throw "TODO: reconstruct 0x2598630";
}
// XP2 pending 0x2598640
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2598640: push   r15
    0x2598642: push   r14
    0x2598644: push   rbx
    0x2598645: sub    rsp,0x20
    0x2598649: mov    r14,rdx
    0x259864c: mov    rbx,rdi
    0x259864f: lea    r15,[rsp+0x8]
    0x2598654: mov    rdi,r15
    0x2598657: call   1f7ff10 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::Allocator()@plt>
    0x259865c: lea    rdi,[rsp+0x10]
    0x2598661: mov    rsi,r15
    0x2598664: call   1eff740 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerReligiousPressure> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerReligiousPressure>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> const&)@plt>
    0x2598669: mov    rdi,QWORD PTR [rsp+0x10]
    0x259866e: test   rdi,rdi
    0x2598671: je     2598696
    0x2598673: mov    rsi,r14
    0x2598676: call   1e70730 <GameEffects::Effects::AlliancePlayerReligiousPressure::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259867b: mov    rax,QWORD PTR [rsp+0x10]
    0x2598680: mov    QWORD PTR [rbx],rax
    0x2598683: mov    rax,QWORD PTR [rsp+0x18]
    0x2598688: mov    QWORD PTR [rbx+0x8],rax
    0x259868c: xorps  xmm0,xmm0
    0x259868f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2598694: jmp    259869c
    0x2598696: xorps  xmm0,xmm0
    0x2598699: movups XMMWORD PTR [rbx],xmm0
    0x259869c: lea    rdi,[rsp+0x10]
    0x25986a1: call   1f6a080 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerReligiousPressure>::~shared_ptr()@plt>
    0x25986a6: lea    rdi,[rsp+0x8]
    0x25986ab: call   1e00d20 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::~Allocator()@plt>
    0x25986b0: mov    rax,rbx
    0x25986b3: add    rsp,0x20
    0x25986b7: pop    rbx
    0x25986b8: pop    r14
    0x25986ba: pop    r15
    0x25986bc: ret
    0x25986bd: mov    rbx,rax
    0x25986c0: lea    rdi,[rsp+0x10]
    0x25986c5: call   1f6a080 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerReligiousPressure>::~shared_ptr()@plt>
    0x25986ca: jmp    25986cf
    0x25986cc: mov    rbx,rax
    0x25986cf: lea    rdi,[rsp+0x8]
    0x25986d4: call   1e00d20 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::~Allocator()@plt>
    0x25986d9: mov    rdi,rbx
    0x25986dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2598640";
}
// XP2 pending 0x25986f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerReligiousPressure>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25986f0: xor    eax,eax
    0x25986f2: cmp    QWORD PTR [rsi],0x0
    0x25986f6: sete   al
    0x25986f9: lea    eax,[rax+rax*4]
    0x25986fc: ret
    */
    throw "TODO: reconstruct 0x25986f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>
// XP2 pending 0x2598a20
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::EffectFactory() {
    /* XP2 assembly
    0x2598a20: push   r14
    0x2598a22: push   rbx
    0x2598a23: push   rax
    0x2598a24: mov    rbx,rdi
    0x2598a27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2598a2c: mov    rax,QWORD PTR [rip+0x1582b8d]        # 3b1b5c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>+0x84cd8>
    0x2598a33: add    rax,0x10
    0x2598a37: mov    QWORD PTR [rbx],rax
    0x2598a3a: lea    rdi,[rip+0x87abe8]        # 2e13629 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b79>
    0x2598a41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2598a46: mov    DWORD PTR [rbx+0x8],eax
    0x2598a49: add    rsp,0x8
    0x2598a4d: pop    rbx
    0x2598a4e: pop    r14
    0x2598a50: ret
    0x2598a51: mov    r14,rax
    0x2598a54: mov    rdi,rbx
    0x2598a57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2598a5c: mov    rdi,r14
    0x2598a5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2598a20";
}
// XP2 pending 0x2598b40
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::~EffectFactory() {
    /* XP2 assembly
    0x2598b40: push   rbx
    0x2598b41: mov    rbx,rdi
    0x2598b44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2598b49: mov    rdi,rbx
    0x2598b4c: pop    rbx
    0x2598b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2598b40";
}
// XP2 pending 0x2598b60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::GetTypeId() const {
    /* XP2 assembly
    0x2598b60: mov    eax,DWORD PTR [rdi+0x8]
    0x2598b63: ret
    */
    throw "TODO: reconstruct 0x2598b60";
}
// XP2 pending 0x2598b70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::GetTypeName() const {
    /* XP2 assembly
    0x2598b70: lea    rax,[rip+0x87aab2]        # 2e13629 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b79>
    0x2598b77: ret
    */
    throw "TODO: reconstruct 0x2598b70";
}
// XP2 pending 0x2598b80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2598b80: ret
    */
    throw "TODO: reconstruct 0x2598b80";
}
// XP2 pending 0x2598b90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2598b90: mov    al,0x1
    0x2598b92: ret
    */
    throw "TODO: reconstruct 0x2598b90";
}
// XP2 pending 0x2598ba0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2598ba0: push   r15
    0x2598ba2: push   r14
    0x2598ba4: push   rbx
    0x2598ba5: sub    rsp,0x20
    0x2598ba9: mov    r14,rdx
    0x2598bac: mov    rbx,rdi
    0x2598baf: lea    r15,[rsp+0x8]
    0x2598bb4: mov    rdi,r15
    0x2598bb7: call   1f6d780 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::Allocator()@plt>
    0x2598bbc: lea    rdi,[rsp+0x10]
    0x2598bc1: mov    rsi,r15
    0x2598bc4: call   1f62560 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerResearchAgreement> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerResearchAgreement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> const&)@plt>
    0x2598bc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x2598bce: test   rdi,rdi
    0x2598bd1: je     2598bf6
    0x2598bd3: mov    rsi,r14
    0x2598bd6: call   1e4ef70 <GameEffects::Effects::AlliancePlayerResearchAgreement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2598bdb: mov    rax,QWORD PTR [rsp+0x10]
    0x2598be0: mov    QWORD PTR [rbx],rax
    0x2598be3: mov    rax,QWORD PTR [rsp+0x18]
    0x2598be8: mov    QWORD PTR [rbx+0x8],rax
    0x2598bec: xorps  xmm0,xmm0
    0x2598bef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2598bf4: jmp    2598bfc
    0x2598bf6: xorps  xmm0,xmm0
    0x2598bf9: movups XMMWORD PTR [rbx],xmm0
    0x2598bfc: lea    rdi,[rsp+0x10]
    0x2598c01: call   1ebdc00 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerResearchAgreement>::~shared_ptr()@plt>
    0x2598c06: lea    rdi,[rsp+0x8]
    0x2598c0b: call   1ea4ce0 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::~Allocator()@plt>
    0x2598c10: mov    rax,rbx
    0x2598c13: add    rsp,0x20
    0x2598c17: pop    rbx
    0x2598c18: pop    r14
    0x2598c1a: pop    r15
    0x2598c1c: ret
    0x2598c1d: mov    rbx,rax
    0x2598c20: lea    rdi,[rsp+0x10]
    0x2598c25: call   1ebdc00 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerResearchAgreement>::~shared_ptr()@plt>
    0x2598c2a: jmp    2598c2f
    0x2598c2c: mov    rbx,rax
    0x2598c2f: lea    rdi,[rsp+0x8]
    0x2598c34: call   1ea4ce0 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::~Allocator()@plt>
    0x2598c39: mov    rdi,rbx
    0x2598c3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2598ba0";
}
// XP2 pending 0x2598c50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2598c50: xor    eax,eax
    0x2598c52: cmp    QWORD PTR [rsi],0x0
    0x2598c56: sete   al
    0x2598c59: lea    eax,[rax+rax*4]
    0x2598c5c: ret
    */
    throw "TODO: reconstruct 0x2598c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>
// XP2 pending 0x2598f80
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::EffectFactory() {
    /* XP2 assembly
    0x2598f80: push   r14
    0x2598f82: push   rbx
    0x2598f83: push   rax
    0x2598f84: mov    rbx,rdi
    0x2598f87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2598f8c: mov    rax,QWORD PTR [rip+0x15817bd]        # 3b1a750 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>+0x83da8>
    0x2598f93: add    rax,0x10
    0x2598f97: mov    QWORD PTR [rbx],rax
    0x2598f9a: lea    rdi,[rip+0x87a6ab]        # 2e1364c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b9c>
    0x2598fa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2598fa6: mov    DWORD PTR [rbx+0x8],eax
    0x2598fa9: add    rsp,0x8
    0x2598fad: pop    rbx
    0x2598fae: pop    r14
    0x2598fb0: ret
    0x2598fb1: mov    r14,rax
    0x2598fb4: mov    rdi,rbx
    0x2598fb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2598fbc: mov    rdi,r14
    0x2598fbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2598f80";
}
// XP2 pending 0x25990a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::~EffectFactory() {
    /* XP2 assembly
    0x25990a0: push   rbx
    0x25990a1: mov    rbx,rdi
    0x25990a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25990a9: mov    rdi,rbx
    0x25990ac: pop    rbx
    0x25990ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25990a0";
}
// XP2 pending 0x25990c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::GetTypeId() const {
    /* XP2 assembly
    0x25990c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25990c3: ret
    */
    throw "TODO: reconstruct 0x25990c0";
}
// XP2 pending 0x25990d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::GetTypeName() const {
    /* XP2 assembly
    0x25990d0: lea    rax,[rip+0x87a575]        # 2e1364c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1b9c>
    0x25990d7: ret
    */
    throw "TODO: reconstruct 0x25990d0";
}
// XP2 pending 0x25990e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25990e0: ret
    */
    throw "TODO: reconstruct 0x25990e0";
}
// XP2 pending 0x25990f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25990f0: mov    al,0x1
    0x25990f2: ret
    */
    throw "TODO: reconstruct 0x25990f0";
}
// XP2 pending 0x2599100
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2599100: push   r15
    0x2599102: push   r14
    0x2599104: push   rbx
    0x2599105: sub    rsp,0x20
    0x2599109: mov    r14,rdx
    0x259910c: mov    rbx,rdi
    0x259910f: lea    r15,[rsp+0x8]
    0x2599114: mov    rdi,r15
    0x2599117: call   1e34250 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::Allocator()@plt>
    0x259911c: lea    rdi,[rsp+0x10]
    0x2599121: mov    rsi,r15
    0x2599124: call   1e554e0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> const&)@plt>
    0x2599129: mov    rdi,QWORD PTR [rsp+0x10]
    0x259912e: test   rdi,rdi
    0x2599131: je     2599156
    0x2599133: mov    rsi,r14
    0x2599136: call   1eaf0e0 <GameEffects::Effects::AlliancePlayerScienceForAllyTechs::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259913b: mov    rax,QWORD PTR [rsp+0x10]
    0x2599140: mov    QWORD PTR [rbx],rax
    0x2599143: mov    rax,QWORD PTR [rsp+0x18]
    0x2599148: mov    QWORD PTR [rbx+0x8],rax
    0x259914c: xorps  xmm0,xmm0
    0x259914f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2599154: jmp    259915c
    0x2599156: xorps  xmm0,xmm0
    0x2599159: movups XMMWORD PTR [rbx],xmm0
    0x259915c: lea    rdi,[rsp+0x10]
    0x2599161: call   1e594f0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::~shared_ptr()@plt>
    0x2599166: lea    rdi,[rsp+0x8]
    0x259916b: call   1eb6d90 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::~Allocator()@plt>
    0x2599170: mov    rax,rbx
    0x2599173: add    rsp,0x20
    0x2599177: pop    rbx
    0x2599178: pop    r14
    0x259917a: pop    r15
    0x259917c: ret
    0x259917d: mov    rbx,rax
    0x2599180: lea    rdi,[rsp+0x10]
    0x2599185: call   1e594f0 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::~shared_ptr()@plt>
    0x259918a: jmp    259918f
    0x259918c: mov    rbx,rax
    0x259918f: lea    rdi,[rsp+0x8]
    0x2599194: call   1eb6d90 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::~Allocator()@plt>
    0x2599199: mov    rdi,rbx
    0x259919c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2599100";
}
// XP2 pending 0x25991b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25991b0: xor    eax,eax
    0x25991b2: cmp    QWORD PTR [rsi],0x0
    0x25991b6: sete   al
    0x25991b9: lea    eax,[rax+rax*4]
    0x25991bc: ret
    */
    throw "TODO: reconstruct 0x25991b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>
// XP2 pending 0x25994e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::EffectFactory() {
    /* XP2 assembly
    0x25994e0: push   r14
    0x25994e2: push   rbx
    0x25994e3: push   rax
    0x25994e4: mov    rbx,rdi
    0x25994e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25994ec: mov    rax,QWORD PTR [rip+0x1572e55]        # 3b0c348 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>+0x758e0>
    0x25994f3: add    rax,0x10
    0x25994f7: mov    QWORD PTR [rbx],rax
    0x25994fa: lea    rdi,[rip+0x87a16b]        # 2e1366c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bbc>
    0x2599501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2599506: mov    DWORD PTR [rbx+0x8],eax
    0x2599509: add    rsp,0x8
    0x259950d: pop    rbx
    0x259950e: pop    r14
    0x2599510: ret
    0x2599511: mov    r14,rax
    0x2599514: mov    rdi,rbx
    0x2599517: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259951c: mov    rdi,r14
    0x259951f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25994e0";
}
// XP2 pending 0x2599600
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::~EffectFactory() {
    /* XP2 assembly
    0x2599600: push   rbx
    0x2599601: mov    rbx,rdi
    0x2599604: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2599609: mov    rdi,rbx
    0x259960c: pop    rbx
    0x259960d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2599600";
}
// XP2 pending 0x2599620
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::GetTypeId() const {
    /* XP2 assembly
    0x2599620: mov    eax,DWORD PTR [rdi+0x8]
    0x2599623: ret
    */
    throw "TODO: reconstruct 0x2599620";
}
// XP2 pending 0x2599630
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::GetTypeName() const {
    /* XP2 assembly
    0x2599630: lea    rax,[rip+0x87a035]        # 2e1366c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1bbc>
    0x2599637: ret
    */
    throw "TODO: reconstruct 0x2599630";
}
// XP2 pending 0x2599640
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2599640: ret
    */
    throw "TODO: reconstruct 0x2599640";
}
// XP2 pending 0x2599650
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2599650: mov    al,0x1
    0x2599652: ret
    */
    throw "TODO: reconstruct 0x2599650";
}
// XP2 pending 0x2599660
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2599660: push   r15
    0x2599662: push   r14
    0x2599664: push   rbx
    0x2599665: sub    rsp,0x20
    0x2599669: mov    r14,rdx
    0x259966c: mov    rbx,rdi
    0x259966f: lea    r15,[rsp+0x8]
    0x2599674: mov    rdi,r15
    0x2599677: call   1f09c50 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::Allocator()@plt>
    0x259967c: lea    rdi,[rsp+0x10]
    0x2599681: mov    rsi,r15
    0x2599684: call   1e65580 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> const&)@plt>
    0x2599689: mov    rdi,QWORD PTR [rsp+0x10]
    0x259968e: test   rdi,rdi
    0x2599691: je     25996b6
    0x2599693: mov    rsi,r14
    0x2599696: call   1e889d0 <GameEffects::Effects::AlliancePlayerTourismSharingWithAlly::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259969b: mov    rax,QWORD PTR [rsp+0x10]
    0x25996a0: mov    QWORD PTR [rbx],rax
    0x25996a3: mov    rax,QWORD PTR [rsp+0x18]
    0x25996a8: mov    QWORD PTR [rbx+0x8],rax
    0x25996ac: xorps  xmm0,xmm0
    0x25996af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25996b4: jmp    25996bc
    0x25996b6: xorps  xmm0,xmm0
    0x25996b9: movups XMMWORD PTR [rbx],xmm0
    0x25996bc: lea    rdi,[rsp+0x10]
    0x25996c1: call   1fa6110 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::~shared_ptr()@plt>
    0x25996c6: lea    rdi,[rsp+0x8]
    0x25996cb: call   1e21a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::~Allocator()@plt>
    0x25996d0: mov    rax,rbx
    0x25996d3: add    rsp,0x20
    0x25996d7: pop    rbx
    0x25996d8: pop    r14
    0x25996da: pop    r15
    0x25996dc: ret
    0x25996dd: mov    rbx,rax
    0x25996e0: lea    rdi,[rsp+0x10]
    0x25996e5: call   1fa6110 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::~shared_ptr()@plt>
    0x25996ea: jmp    25996ef
    0x25996ec: mov    rbx,rax
    0x25996ef: lea    rdi,[rsp+0x8]
    0x25996f4: call   1e21a80 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::~Allocator()@plt>
    0x25996f9: mov    rdi,rbx
    0x25996fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2599660";
}
// XP2 pending 0x2599710
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2599710: xor    eax,eax
    0x2599712: cmp    QWORD PTR [rsi],0x0
    0x2599716: sete   al
    0x2599719: lea    eax,[rax+rax*4]
    0x259971c: ret
    */
    throw "TODO: reconstruct 0x2599710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>
// XP2 pending 0x2599fa0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::EffectFactory() {
    /* XP2 assembly
    0x2599fa0: push   r14
    0x2599fa2: push   rbx
    0x2599fa3: push   rax
    0x2599fa4: mov    rbx,rdi
    0x2599fa7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2599fac: mov    rax,QWORD PTR [rip+0x15798f5]        # 3b138a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>+0x7ccc0>
    0x2599fb3: add    rax,0x10
    0x2599fb7: mov    QWORD PTR [rbx],rax
    0x2599fba: lea    rdi,[rip+0x905085]        # 2e9f046 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9916>
    0x2599fc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2599fc6: mov    DWORD PTR [rbx+0x8],eax
    0x2599fc9: add    rsp,0x8
    0x2599fcd: pop    rbx
    0x2599fce: pop    r14
    0x2599fd0: ret
    0x2599fd1: mov    r14,rax
    0x2599fd4: mov    rdi,rbx
    0x2599fd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2599fdc: mov    rdi,r14
    0x2599fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2599fa0";
}
// XP2 pending 0x259a0c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::~EffectFactory() {
    /* XP2 assembly
    0x259a0c0: push   rbx
    0x259a0c1: mov    rbx,rdi
    0x259a0c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x259a0c9: mov    rdi,rbx
    0x259a0cc: pop    rbx
    0x259a0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x259a0c0";
}
// XP2 pending 0x259a0e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::GetTypeId() const {
    /* XP2 assembly
    0x259a0e0: mov    eax,DWORD PTR [rdi+0x8]
    0x259a0e3: ret
    */
    throw "TODO: reconstruct 0x259a0e0";
}
// XP2 pending 0x259a0f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::GetTypeName() const {
    /* XP2 assembly
    0x259a0f0: lea    rax,[rip+0x904f4f]        # 2e9f046 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9916>
    0x259a0f7: ret
    */
    throw "TODO: reconstruct 0x259a0f0";
}
// XP2 pending 0x259a100
void GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x259a100: ret
    */
    throw "TODO: reconstruct 0x259a100";
}
// XP2 pending 0x259a110
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::GetSupportsRemove() const {
    /* XP2 assembly
    0x259a110: mov    al,0x1
    0x259a112: ret
    */
    throw "TODO: reconstruct 0x259a110";
}
// XP2 pending 0x259a120
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x259a120: push   r15
    0x259a122: push   r14
    0x259a124: push   rbx
    0x259a125: sub    rsp,0x20
    0x259a129: mov    r14,rdx
    0x259a12c: mov    rbx,rdi
    0x259a12f: lea    r15,[rsp+0x8]
    0x259a134: mov    rdi,r15
    0x259a137: call   1eeea30 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::Allocator()@plt>
    0x259a13c: lea    rdi,[rsp+0x10]
    0x259a141: mov    rsi,r15
    0x259a144: call   1e8c130 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayersShareSuzerain> std::__1::shared_ptr<GameEffects::Effects::AlliancePlayersShareSuzerain>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>>(GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> const&)@plt>
    0x259a149: mov    rdi,QWORD PTR [rsp+0x10]
    0x259a14e: test   rdi,rdi
    0x259a151: je     259a176
    0x259a153: mov    rsi,r14
    0x259a156: call   1f81df0 <GameEffects::Effects::AlliancePlayersShareSuzerain::Initialize(GameEffects::EffectParameters const&)@plt>
    0x259a15b: mov    rax,QWORD PTR [rsp+0x10]
    0x259a160: mov    QWORD PTR [rbx],rax
    0x259a163: mov    rax,QWORD PTR [rsp+0x18]
    0x259a168: mov    QWORD PTR [rbx+0x8],rax
    0x259a16c: xorps  xmm0,xmm0
    0x259a16f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x259a174: jmp    259a17c
    0x259a176: xorps  xmm0,xmm0
    0x259a179: movups XMMWORD PTR [rbx],xmm0
    0x259a17c: lea    rdi,[rsp+0x10]
    0x259a181: call   1f62b30 <std::__1::shared_ptr<GameEffects::Effects::AlliancePlayersShareSuzerain>::~shared_ptr()@plt>
    0x259a186: lea    rdi,[rsp+0x8]
    0x259a18b: call   1f0fbf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::~Allocator()@plt>
    0x259a190: mov    rax,rbx
    0x259a193: add    rsp,0x20
    0x259a197: pop    rbx
    0x259a198: pop    r14
    0x259a19a: pop    r15
    0x259a19c: ret
    0x259a19d: mov    rbx,rax
    0x259a1a0: lea    rdi,[rsp+0x8]
    0x259a1a5: call   1f0fbf0 <GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::~Allocator()@plt>
    0x259a1aa: mov    rdi,rbx
    0x259a1ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x259a120";
}
// XP2 pending 0x259a1c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayersShareSuzerain>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x259a1c0: xor    eax,eax
    0x259a1c2: cmp    QWORD PTR [rsi],0x0
    0x259a1c6: sete   al
    0x259a1c9: lea    eax,[rax+rax*4]
    0x259a1cc: ret
    */
    throw "TODO: reconstruct 0x259a1c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>
// XP2 pending 0x24eb840
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::EffectFactory() {
    /* XP2 assembly
    0x24eb840: push   r14
    0x24eb842: push   rbx
    0x24eb843: push   rax
    0x24eb844: mov    rbx,rdi
    0x24eb847: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24eb84c: mov    rax,QWORD PTR [rip+0x1623a15]        # 3b0f268 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>+0x89e00>
    0x24eb853: add    rax,0x10
    0x24eb857: mov    QWORD PTR [rbx],rax
    0x24eb85a: lea    rdi,[rip+0x9af899]        # 2e9b0fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59ca>
    0x24eb861: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24eb866: mov    DWORD PTR [rbx+0x8],eax
    0x24eb869: add    rsp,0x8
    0x24eb86d: pop    rbx
    0x24eb86e: pop    r14
    0x24eb870: ret
    0x24eb871: mov    r14,rax
    0x24eb874: mov    rdi,rbx
    0x24eb877: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eb87c: mov    rdi,r14
    0x24eb87f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eb840";
}
// XP2 pending 0x24eb960
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::~EffectFactory() {
    /* XP2 assembly
    0x24eb960: push   rbx
    0x24eb961: mov    rbx,rdi
    0x24eb964: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eb969: mov    rdi,rbx
    0x24eb96c: pop    rbx
    0x24eb96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24eb960";
}
// XP2 pending 0x24eb980
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::GetTypeId() const {
    /* XP2 assembly
    0x24eb980: mov    eax,DWORD PTR [rdi+0x8]
    0x24eb983: ret
    */
    throw "TODO: reconstruct 0x24eb980";
}
// XP2 pending 0x24eb990
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::GetTypeName() const {
    /* XP2 assembly
    0x24eb990: lea    rax,[rip+0x9af763]        # 2e9b0fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x59ca>
    0x24eb997: ret
    */
    throw "TODO: reconstruct 0x24eb990";
}
// XP2 pending 0x24eb9a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24eb9a0: ret
    */
    throw "TODO: reconstruct 0x24eb9a0";
}
// XP2 pending 0x24eb9b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24eb9b0: mov    al,0x1
    0x24eb9b2: ret
    */
    throw "TODO: reconstruct 0x24eb9b0";
}
// XP2 pending 0x24eb9c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24eb9c0: push   r15
    0x24eb9c2: push   r14
    0x24eb9c4: push   rbx
    0x24eb9c5: sub    rsp,0x20
    0x24eb9c9: mov    r14,rdx
    0x24eb9cc: mov    rbx,rdi
    0x24eb9cf: lea    r15,[rsp+0x8]
    0x24eb9d4: mov    rdi,r15
    0x24eb9d7: call   1e43e20 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::Allocator()@plt>
    0x24eb9dc: lea    rdi,[rsp+0x10]
    0x24eb9e1: mov    rsi,r15
    0x24eb9e4: call   1e6a8b0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerYieldUnitCost> std::__1::shared_ptr<GameEffects::Effects::GrantPlayerYieldUnitCost>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> const&)@plt>
    0x24eb9e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24eb9ee: test   rdi,rdi
    0x24eb9f1: je     24eba16
    0x24eb9f3: mov    rsi,r14
    0x24eb9f6: call   1ef9190 <GameEffects::Effects::GrantPlayerYieldUnitCost::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24eb9fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24eba00: mov    QWORD PTR [rbx],rax
    0x24eba03: mov    rax,QWORD PTR [rsp+0x18]
    0x24eba08: mov    QWORD PTR [rbx+0x8],rax
    0x24eba0c: xorps  xmm0,xmm0
    0x24eba0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24eba14: jmp    24eba1c
    0x24eba16: xorps  xmm0,xmm0
    0x24eba19: movups XMMWORD PTR [rbx],xmm0
    0x24eba1c: lea    rdi,[rsp+0x10]
    0x24eba21: call   1eb0c70 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerYieldUnitCost>::~shared_ptr()@plt>
    0x24eba26: lea    rdi,[rsp+0x8]
    0x24eba2b: call   1f97210 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::~Allocator()@plt>
    0x24eba30: mov    rax,rbx
    0x24eba33: add    rsp,0x20
    0x24eba37: pop    rbx
    0x24eba38: pop    r14
    0x24eba3a: pop    r15
    0x24eba3c: ret
    0x24eba3d: mov    rbx,rax
    0x24eba40: lea    rdi,[rsp+0x10]
    0x24eba45: call   1eb0c70 <std::__1::shared_ptr<GameEffects::Effects::GrantPlayerYieldUnitCost>::~shared_ptr()@plt>
    0x24eba4a: jmp    24eba4f
    0x24eba4c: mov    rbx,rax
    0x24eba4f: lea    rdi,[rsp+0x8]
    0x24eba54: call   1f97210 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::~Allocator()@plt>
    0x24eba59: mov    rdi,rbx
    0x24eba5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eb9c0";
}
// XP2 pending 0x24eba70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerYieldUnitCost>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eba70: xor    eax,eax
    0x24eba72: cmp    QWORD PTR [rsi],0x0
    0x24eba76: sete   al
    0x24eba79: lea    eax,[rax+rax*4]
    0x24eba7c: ret
    */
    throw "TODO: reconstruct 0x24eba70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>
// XP2 pending 0x24ebda0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::EffectFactory() {
    /* XP2 assembly
    0x24ebda0: push   r14
    0x24ebda2: push   rbx
    0x24ebda3: push   rax
    0x24ebda4: mov    rbx,rdi
    0x24ebda7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ebdac: mov    rax,QWORD PTR [rip+0x162505d]        # 3b10e10 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>+0x8b8e8>
    0x24ebdb3: add    rax,0x10
    0x24ebdb7: mov    QWORD PTR [rbx],rax
    0x24ebdba: lea    rdi,[rip+0x9af375]        # 2e9b136 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a06>
    0x24ebdc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ebdc6: mov    DWORD PTR [rbx+0x8],eax
    0x24ebdc9: add    rsp,0x8
    0x24ebdcd: pop    rbx
    0x24ebdce: pop    r14
    0x24ebdd0: ret
    0x24ebdd1: mov    r14,rax
    0x24ebdd4: mov    rdi,rbx
    0x24ebdd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ebddc: mov    rdi,r14
    0x24ebddf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ebda0";
}
// XP2 pending 0x24ebec0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::~EffectFactory() {
    /* XP2 assembly
    0x24ebec0: push   rbx
    0x24ebec1: mov    rbx,rdi
    0x24ebec4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ebec9: mov    rdi,rbx
    0x24ebecc: pop    rbx
    0x24ebecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ebec0";
}
// XP2 pending 0x24ebee0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::GetTypeId() const {
    /* XP2 assembly
    0x24ebee0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ebee3: ret
    */
    throw "TODO: reconstruct 0x24ebee0";
}
// XP2 pending 0x24ebef0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::GetTypeName() const {
    /* XP2 assembly
    0x24ebef0: lea    rax,[rip+0x9af23f]        # 2e9b136 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a06>
    0x24ebef7: ret
    */
    throw "TODO: reconstruct 0x24ebef0";
}
// XP2 pending 0x24ebf00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ebf00: ret
    */
    throw "TODO: reconstruct 0x24ebf00";
}
// XP2 pending 0x24ebf10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ebf10: mov    al,0x1
    0x24ebf12: ret
    */
    throw "TODO: reconstruct 0x24ebf10";
}
// XP2 pending 0x24ebf20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ebf20: push   r14
    0x24ebf22: push   rbx
    0x24ebf23: sub    rsp,0x28
    0x24ebf27: mov    rbx,rdi
    0x24ebf2a: lea    r14,[rsp+0x8]
    0x24ebf2f: mov    rdi,r14
    0x24ebf32: call   1e3b1b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>::Allocator()@plt>
    0x24ebf37: lea    rdi,[rsp+0x10]
    0x24ebf3c: mov    rsi,r14
    0x24ebf3f: call   1e0dde0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlot> std::__1::shared_ptr<GameEffects::Effects::GrantPlot>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> const&)@plt>
    0x24ebf44: cmp    QWORD PTR [rsp+0x10],0x0
    0x24ebf4a: je     24ebf67
    0x24ebf4c: mov    rax,QWORD PTR [rsp+0x10]
    0x24ebf51: mov    QWORD PTR [rbx],rax
    0x24ebf54: mov    rax,QWORD PTR [rsp+0x18]
    0x24ebf59: mov    QWORD PTR [rbx+0x8],rax
    0x24ebf5d: xorps  xmm0,xmm0
    0x24ebf60: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ebf65: jmp    24ebf6d
    0x24ebf67: xorps  xmm0,xmm0
    0x24ebf6a: movups XMMWORD PTR [rbx],xmm0
    0x24ebf6d: lea    rdi,[rsp+0x10]
    0x24ebf72: call   1e159a0 <std::__1::shared_ptr<GameEffects::Effects::GrantPlot>::~shared_ptr()@plt>
    0x24ebf77: lea    rdi,[rsp+0x8]
    0x24ebf7c: call   1fa94c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>::~Allocator()@plt>
    0x24ebf81: mov    rax,rbx
    0x24ebf84: add    rsp,0x28
    0x24ebf88: pop    rbx
    0x24ebf89: pop    r14
    0x24ebf8b: ret
    0x24ebf8c: mov    rbx,rax
    0x24ebf8f: lea    rdi,[rsp+0x8]
    0x24ebf94: call   1fa94c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>::~Allocator()@plt>
    0x24ebf99: mov    rdi,rbx
    0x24ebf9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ebf20";
}
// XP2 pending 0x24ebfb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ebfb0: xor    eax,eax
    0x24ebfb2: cmp    QWORD PTR [rsi],0x0
    0x24ebfb6: sete   al
    0x24ebfb9: lea    eax,[rax+rax*4]
    0x24ebfbc: ret
    */
    throw "TODO: reconstruct 0x24ebfb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>
// XP2 pending 0x24ec2e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::EffectFactory() {
    /* XP2 assembly
    0x24ec2e0: push   r14
    0x24ec2e2: push   rbx
    0x24ec2e3: push   rax
    0x24ec2e4: mov    rbx,rdi
    0x24ec2e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ec2ec: mov    rax,QWORD PTR [rip+0x1624a15]        # 3b10d08 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>+0x8b720>
    0x24ec2f3: add    rax,0x10
    0x24ec2f7: mov    QWORD PTR [rbx],rax
    0x24ec2fa: lea    rdi,[rip+0x9aee47]        # 2e9b148 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a18>
    0x24ec301: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ec306: mov    DWORD PTR [rbx+0x8],eax
    0x24ec309: add    rsp,0x8
    0x24ec30d: pop    rbx
    0x24ec30e: pop    r14
    0x24ec310: ret
    0x24ec311: mov    r14,rax
    0x24ec314: mov    rdi,rbx
    0x24ec317: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ec31c: mov    rdi,r14
    0x24ec31f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ec2e0";
}
// XP2 pending 0x24ec400
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24ec400: push   rbx
    0x24ec401: mov    rbx,rdi
    0x24ec404: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ec409: mov    rdi,rbx
    0x24ec40c: pop    rbx
    0x24ec40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ec400";
}
// XP2 pending 0x24ec420
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24ec420: mov    eax,DWORD PTR [rdi+0x8]
    0x24ec423: ret
    */
    throw "TODO: reconstruct 0x24ec420";
}
// XP2 pending 0x24ec430
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24ec430: lea    rax,[rip+0x9aed11]        # 2e9b148 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a18>
    0x24ec437: ret
    */
    throw "TODO: reconstruct 0x24ec430";
}
// XP2 pending 0x24ec440
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ec440: ret
    */
    throw "TODO: reconstruct 0x24ec440";
}
// XP2 pending 0x24ec450
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ec450: mov    al,0x1
    0x24ec452: ret
    */
    throw "TODO: reconstruct 0x24ec450";
}
// XP2 pending 0x24ec460
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ec460: push   r15
    0x24ec462: push   r14
    0x24ec464: push   rbx
    0x24ec465: sub    rsp,0x20
    0x24ec469: mov    r14,rdx
    0x24ec46c: mov    rbx,rdi
    0x24ec46f: lea    r15,[rsp+0x8]
    0x24ec474: mov    rdi,r15
    0x24ec477: call   1f57590 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>::Allocator()@plt>
    0x24ec47c: lea    rdi,[rsp+0x10]
    0x24ec481: mov    rsi,r15
    0x24ec484: call   1f75af0 <std::__1::shared_ptr<GameEffects::Effects::GrantProductionInCity> std::__1::shared_ptr<GameEffects::Effects::GrantProductionInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> const&)@plt>
    0x24ec489: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ec48e: test   rdi,rdi
    0x24ec491: je     24ec4b6
    0x24ec493: mov    rsi,r14
    0x24ec496: call   1e00cd0 <GameEffects::Effects::GrantProductionInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ec49b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ec4a0: mov    QWORD PTR [rbx],rax
    0x24ec4a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ec4a8: mov    QWORD PTR [rbx+0x8],rax
    0x24ec4ac: xorps  xmm0,xmm0
    0x24ec4af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ec4b4: jmp    24ec4bc
    0x24ec4b6: xorps  xmm0,xmm0
    0x24ec4b9: movups XMMWORD PTR [rbx],xmm0
    0x24ec4bc: lea    rdi,[rsp+0x10]
    0x24ec4c1: call   1e519a0 <std::__1::shared_ptr<GameEffects::Effects::GrantProductionInCity>::~shared_ptr()@plt>
    0x24ec4c6: lea    rdi,[rsp+0x8]
    0x24ec4cb: call   1f598d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>::~Allocator()@plt>
    0x24ec4d0: mov    rax,rbx
    0x24ec4d3: add    rsp,0x20
    0x24ec4d7: pop    rbx
    0x24ec4d8: pop    r14
    0x24ec4da: pop    r15
    0x24ec4dc: ret
    0x24ec4dd: mov    rbx,rax
    0x24ec4e0: lea    rdi,[rsp+0x10]
    0x24ec4e5: call   1e519a0 <std::__1::shared_ptr<GameEffects::Effects::GrantProductionInCity>::~shared_ptr()@plt>
    0x24ec4ea: jmp    24ec4ef
    0x24ec4ec: mov    rbx,rax
    0x24ec4ef: lea    rdi,[rsp+0x8]
    0x24ec4f4: call   1f598d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>::~Allocator()@plt>
    0x24ec4f9: mov    rdi,rbx
    0x24ec4fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ec460";
}
// XP2 pending 0x24ec510
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantProductionInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ec510: xor    eax,eax
    0x24ec512: cmp    QWORD PTR [rsi],0x0
    0x24ec516: sete   al
    0x24ec519: lea    eax,[rax+rax*4]
    0x24ec51c: ret
    */
    throw "TODO: reconstruct 0x24ec510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>
// XP2 pending 0x24ec840
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::EffectFactory() {
    /* XP2 assembly
    0x24ec840: push   r14
    0x24ec842: push   rbx
    0x24ec843: push   rax
    0x24ec844: mov    rbx,rdi
    0x24ec847: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ec84c: mov    rax,QWORD PTR [rip+0x1633305]        # 3b1fb58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>+0x9a4b0>
    0x24ec853: add    rax,0x10
    0x24ec857: mov    QWORD PTR [rbx],rax
    0x24ec85a: lea    rdi,[rip+0x9ae914]        # 2e9b175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a45>
    0x24ec861: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ec866: mov    DWORD PTR [rbx+0x8],eax
    0x24ec869: add    rsp,0x8
    0x24ec86d: pop    rbx
    0x24ec86e: pop    r14
    0x24ec870: ret
    0x24ec871: mov    r14,rax
    0x24ec874: mov    rdi,rbx
    0x24ec877: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ec87c: mov    rdi,r14
    0x24ec87f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ec840";
}
// XP2 pending 0x24ec960
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::~EffectFactory() {
    /* XP2 assembly
    0x24ec960: push   rbx
    0x24ec961: mov    rbx,rdi
    0x24ec964: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ec969: mov    rdi,rbx
    0x24ec96c: pop    rbx
    0x24ec96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ec960";
}
// XP2 pending 0x24ec980
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::GetTypeId() const {
    /* XP2 assembly
    0x24ec980: mov    eax,DWORD PTR [rdi+0x8]
    0x24ec983: ret
    */
    throw "TODO: reconstruct 0x24ec980";
}
// XP2 pending 0x24ec990
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::GetTypeName() const {
    /* XP2 assembly
    0x24ec990: lea    rax,[rip+0x9ae7de]        # 2e9b175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a45>
    0x24ec997: ret
    */
    throw "TODO: reconstruct 0x24ec990";
}
// XP2 pending 0x24ec9a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ec9a0: mov    rdi,rsi
    0x24ec9a3: jmp    1eb8f40 <GameEffects::Effects::GrantPromotion::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24ec9a0";
}
// XP2 pending 0x24ec9b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ec9b0: mov    al,0x1
    0x24ec9b2: ret
    */
    throw "TODO: reconstruct 0x24ec9b0";
}
// XP2 pending 0x24ec9c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ec9c0: push   r15
    0x24ec9c2: push   r14
    0x24ec9c4: push   rbx
    0x24ec9c5: sub    rsp,0x20
    0x24ec9c9: mov    r14,rdx
    0x24ec9cc: mov    rbx,rdi
    0x24ec9cf: lea    r15,[rsp+0x8]
    0x24ec9d4: mov    rdi,r15
    0x24ec9d7: call   1fa3490 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>::Allocator()@plt>
    0x24ec9dc: lea    rdi,[rsp+0x10]
    0x24ec9e1: mov    rsi,r15
    0x24ec9e4: call   1e63060 <std::__1::shared_ptr<GameEffects::Effects::GrantPromotion> std::__1::shared_ptr<GameEffects::Effects::GrantPromotion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> const&)@plt>
    0x24ec9e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ec9ee: test   rdi,rdi
    0x24ec9f1: je     24eca16
    0x24ec9f3: mov    rsi,r14
    0x24ec9f6: call   1faafc0 <GameEffects::Effects::GrantPromotion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ec9fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24eca00: mov    QWORD PTR [rbx],rax
    0x24eca03: mov    rax,QWORD PTR [rsp+0x18]
    0x24eca08: mov    QWORD PTR [rbx+0x8],rax
    0x24eca0c: xorps  xmm0,xmm0
    0x24eca0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24eca14: jmp    24eca1c
    0x24eca16: xorps  xmm0,xmm0
    0x24eca19: movups XMMWORD PTR [rbx],xmm0
    0x24eca1c: lea    rdi,[rsp+0x10]
    0x24eca21: call   1e1e5d0 <std::__1::shared_ptr<GameEffects::Effects::GrantPromotion>::~shared_ptr()@plt>
    0x24eca26: lea    rdi,[rsp+0x8]
    0x24eca2b: call   1e0d2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>::~Allocator()@plt>
    0x24eca30: mov    rax,rbx
    0x24eca33: add    rsp,0x20
    0x24eca37: pop    rbx
    0x24eca38: pop    r14
    0x24eca3a: pop    r15
    0x24eca3c: ret
    0x24eca3d: mov    rbx,rax
    0x24eca40: lea    rdi,[rsp+0x10]
    0x24eca45: call   1e1e5d0 <std::__1::shared_ptr<GameEffects::Effects::GrantPromotion>::~shared_ptr()@plt>
    0x24eca4a: jmp    24eca4f
    0x24eca4c: mov    rbx,rax
    0x24eca4f: lea    rdi,[rsp+0x8]
    0x24eca54: call   1e0d2d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>::~Allocator()@plt>
    0x24eca59: mov    rdi,rbx
    0x24eca5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ec9c0";
}
// XP2 pending 0x24eca70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPromotion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eca70: xor    eax,eax
    0x24eca72: cmp    QWORD PTR [rsi],0x0
    0x24eca76: sete   al
    0x24eca79: lea    eax,[rax+rax*4]
    0x24eca7c: ret
    */
    throw "TODO: reconstruct 0x24eca70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>
// XP2 pending 0x24ecfd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::EffectFactory() {
    /* XP2 assembly
    0x24ecfd0: push   r14
    0x24ecfd2: push   rbx
    0x24ecfd3: push   rax
    0x24ecfd4: mov    rbx,rdi
    0x24ecfd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ecfdc: mov    rax,QWORD PTR [rip+0x1623bad]        # 3b10b90 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>+0x8b428>
    0x24ecfe3: add    rax,0x10
    0x24ecfe7: mov    QWORD PTR [rbx],rax
    0x24ecfea: lea    rdi,[rip+0x926ac7]        # 2e13ab8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2008>
    0x24ecff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ecff6: mov    DWORD PTR [rbx+0x8],eax
    0x24ecff9: add    rsp,0x8
    0x24ecffd: pop    rbx
    0x24ecffe: pop    r14
    0x24ed000: ret
    0x24ed001: mov    r14,rax
    0x24ed004: mov    rdi,rbx
    0x24ed007: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ed00c: mov    rdi,r14
    0x24ed00f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ecfd0";
}
// XP2 pending 0x24ed0f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::~EffectFactory() {
    /* XP2 assembly
    0x24ed0f0: push   rbx
    0x24ed0f1: mov    rbx,rdi
    0x24ed0f4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ed0f9: mov    rdi,rbx
    0x24ed0fc: pop    rbx
    0x24ed0fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ed0f0";
}
// XP2 pending 0x24ed110
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::GetTypeId() const {
    /* XP2 assembly
    0x24ed110: mov    eax,DWORD PTR [rdi+0x8]
    0x24ed113: ret
    */
    throw "TODO: reconstruct 0x24ed110";
}
// XP2 pending 0x24ed120
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::GetTypeName() const {
    /* XP2 assembly
    0x24ed120: lea    rax,[rip+0x926991]        # 2e13ab8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2008>
    0x24ed127: ret
    */
    throw "TODO: reconstruct 0x24ed120";
}
// XP2 pending 0x24ed130
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ed130: mov    rdi,rsi
    0x24ed133: jmp    1e62330 <GameEffects::Effects::GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24ed130";
}
// XP2 pending 0x24ed140
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ed140: mov    al,0x1
    0x24ed142: ret
    */
    throw "TODO: reconstruct 0x24ed140";
}
// XP2 pending 0x24ed150
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ed150: push   r15
    0x24ed152: push   r14
    0x24ed154: push   rbx
    0x24ed155: sub    rsp,0x20
    0x24ed159: mov    r14,rdx
    0x24ed15c: mov    rbx,rdi
    0x24ed15f: lea    r15,[rsp+0x8]
    0x24ed164: mov    rdi,r15
    0x24ed167: call   1f23aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::Allocator()@plt>
    0x24ed16c: lea    rdi,[rsp+0x10]
    0x24ed171: mov    rsi,r15
    0x24ed174: call   1e829b0 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostByEra> std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostByEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> const&)@plt>
    0x24ed179: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ed17e: test   rdi,rdi
    0x24ed181: je     24ed1a6
    0x24ed183: mov    rsi,r14
    0x24ed186: call   1ed4990 <GameEffects::Effects::GrantRandomCivicBoostByEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ed18b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ed190: mov    QWORD PTR [rbx],rax
    0x24ed193: mov    rax,QWORD PTR [rsp+0x18]
    0x24ed198: mov    QWORD PTR [rbx+0x8],rax
    0x24ed19c: xorps  xmm0,xmm0
    0x24ed19f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ed1a4: jmp    24ed1ac
    0x24ed1a6: xorps  xmm0,xmm0
    0x24ed1a9: movups XMMWORD PTR [rbx],xmm0
    0x24ed1ac: lea    rdi,[rsp+0x10]
    0x24ed1b1: call   1ed4520 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostByEra>::~shared_ptr()@plt>
    0x24ed1b6: lea    rdi,[rsp+0x8]
    0x24ed1bb: call   1fa5770 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::~Allocator()@plt>
    0x24ed1c0: mov    rax,rbx
    0x24ed1c3: add    rsp,0x20
    0x24ed1c7: pop    rbx
    0x24ed1c8: pop    r14
    0x24ed1ca: pop    r15
    0x24ed1cc: ret
    0x24ed1cd: mov    rbx,rax
    0x24ed1d0: lea    rdi,[rsp+0x10]
    0x24ed1d5: call   1ed4520 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostByEra>::~shared_ptr()@plt>
    0x24ed1da: jmp    24ed1df
    0x24ed1dc: mov    rbx,rax
    0x24ed1df: lea    rdi,[rsp+0x8]
    0x24ed1e4: call   1fa5770 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::~Allocator()@plt>
    0x24ed1e9: mov    rdi,rbx
    0x24ed1ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ed150";
}
// XP2 pending 0x24ed200
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostByEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ed200: xor    eax,eax
    0x24ed202: cmp    QWORD PTR [rsi],0x0
    0x24ed206: sete   al
    0x24ed209: lea    eax,[rax+rax*4]
    0x24ed20c: ret
    */
    throw "TODO: reconstruct 0x24ed200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>
// XP2 pending 0x24ed530
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::EffectFactory() {
    /* XP2 assembly
    0x24ed530: push   r14
    0x24ed532: push   rbx
    0x24ed533: push   rax
    0x24ed534: mov    rbx,rdi
    0x24ed537: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ed53c: mov    rax,QWORD PTR [rip+0x1631be5]        # 3b1f128 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>+0x99900>
    0x24ed543: add    rax,0x10
    0x24ed547: mov    QWORD PTR [rbx],rax
    0x24ed54a: lea    rdi,[rip+0x9adc57]        # 2e9b1a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a78>
    0x24ed551: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ed556: mov    DWORD PTR [rbx+0x8],eax
    0x24ed559: add    rsp,0x8
    0x24ed55d: pop    rbx
    0x24ed55e: pop    r14
    0x24ed560: ret
    0x24ed561: mov    r14,rax
    0x24ed564: mov    rdi,rbx
    0x24ed567: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ed56c: mov    rdi,r14
    0x24ed56f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ed530";
}
// XP2 pending 0x24ed650
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::~EffectFactory() {
    /* XP2 assembly
    0x24ed650: push   rbx
    0x24ed651: mov    rbx,rdi
    0x24ed654: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ed659: mov    rdi,rbx
    0x24ed65c: pop    rbx
    0x24ed65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ed650";
}
// XP2 pending 0x24ed670
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::GetTypeId() const {
    /* XP2 assembly
    0x24ed670: mov    eax,DWORD PTR [rdi+0x8]
    0x24ed673: ret
    */
    throw "TODO: reconstruct 0x24ed670";
}
// XP2 pending 0x24ed680
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::GetTypeName() const {
    /* XP2 assembly
    0x24ed680: lea    rax,[rip+0x9adb21]        # 2e9b1a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a78>
    0x24ed687: ret
    */
    throw "TODO: reconstruct 0x24ed680";
}
// XP2 pending 0x24ed690
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ed690: ret
    */
    throw "TODO: reconstruct 0x24ed690";
}
// XP2 pending 0x24ed6a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ed6a0: mov    al,0x1
    0x24ed6a2: ret
    */
    throw "TODO: reconstruct 0x24ed6a0";
}
// XP2 pending 0x24ed6b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ed6b0: push   r15
    0x24ed6b2: push   r14
    0x24ed6b4: push   rbx
    0x24ed6b5: sub    rsp,0x20
    0x24ed6b9: mov    r14,rdx
    0x24ed6bc: mov    rbx,rdi
    0x24ed6bf: lea    r15,[rsp+0x8]
    0x24ed6c4: mov    rdi,r15
    0x24ed6c7: call   1ee7610 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::Allocator()@plt>
    0x24ed6cc: lea    rdi,[rsp+0x10]
    0x24ed6d1: mov    rsi,r15
    0x24ed6d4: call   1e87d70 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> const&)@plt>
    0x24ed6d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ed6de: test   rdi,rdi
    0x24ed6e1: je     24ed706
    0x24ed6e3: mov    rsi,r14
    0x24ed6e6: call   1e5a5e0 <GameEffects::Effects::GrantRandomCivicBoostsOnNewEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ed6eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ed6f0: mov    QWORD PTR [rbx],rax
    0x24ed6f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ed6f8: mov    QWORD PTR [rbx+0x8],rax
    0x24ed6fc: xorps  xmm0,xmm0
    0x24ed6ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ed704: jmp    24ed70c
    0x24ed706: xorps  xmm0,xmm0
    0x24ed709: movups XMMWORD PTR [rbx],xmm0
    0x24ed70c: lea    rdi,[rsp+0x10]
    0x24ed711: call   1f762e0 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::~shared_ptr()@plt>
    0x24ed716: lea    rdi,[rsp+0x8]
    0x24ed71b: call   1f81aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::~Allocator()@plt>
    0x24ed720: mov    rax,rbx
    0x24ed723: add    rsp,0x20
    0x24ed727: pop    rbx
    0x24ed728: pop    r14
    0x24ed72a: pop    r15
    0x24ed72c: ret
    0x24ed72d: mov    rbx,rax
    0x24ed730: lea    rdi,[rsp+0x10]
    0x24ed735: call   1f762e0 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::~shared_ptr()@plt>
    0x24ed73a: jmp    24ed73f
    0x24ed73c: mov    rbx,rax
    0x24ed73f: lea    rdi,[rsp+0x8]
    0x24ed744: call   1f81aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::~Allocator()@plt>
    0x24ed749: mov    rdi,rbx
    0x24ed74c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ed6b0";
}
// XP2 pending 0x24ed760
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ed760: xor    eax,eax
    0x24ed762: cmp    QWORD PTR [rsi],0x0
    0x24ed766: sete   al
    0x24ed769: lea    eax,[rax+rax*4]
    0x24ed76c: ret
    */
    throw "TODO: reconstruct 0x24ed760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>
// XP2 pending 0x24eda90
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::EffectFactory() {
    /* XP2 assembly
    0x24eda90: push   r14
    0x24eda92: push   rbx
    0x24eda93: push   rax
    0x24eda94: mov    rbx,rdi
    0x24eda97: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24eda9c: mov    rax,QWORD PTR [rip+0x16253cd]        # 3b12e70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>+0x8d588>
    0x24edaa3: add    rax,0x10
    0x24edaa7: mov    QWORD PTR [rbx],rax
    0x24edaaa: lea    rdi,[rip+0x925fdb]        # 2e13a8c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fdc>
    0x24edab1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24edab6: mov    DWORD PTR [rbx+0x8],eax
    0x24edab9: add    rsp,0x8
    0x24edabd: pop    rbx
    0x24edabe: pop    r14
    0x24edac0: ret
    0x24edac1: mov    r14,rax
    0x24edac4: mov    rdi,rbx
    0x24edac7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24edacc: mov    rdi,r14
    0x24edacf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eda90";
}
// XP2 pending 0x24edbb0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::~EffectFactory() {
    /* XP2 assembly
    0x24edbb0: push   rbx
    0x24edbb1: mov    rbx,rdi
    0x24edbb4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24edbb9: mov    rdi,rbx
    0x24edbbc: pop    rbx
    0x24edbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24edbb0";
}
// XP2 pending 0x24edbd0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::GetTypeId() const {
    /* XP2 assembly
    0x24edbd0: mov    eax,DWORD PTR [rdi+0x8]
    0x24edbd3: ret
    */
    throw "TODO: reconstruct 0x24edbd0";
}
// XP2 pending 0x24edbe0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::GetTypeName() const {
    /* XP2 assembly
    0x24edbe0: lea    rax,[rip+0x925ea5]        # 2e13a8c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1fdc>
    0x24edbe7: ret
    */
    throw "TODO: reconstruct 0x24edbe0";
}
// XP2 pending 0x24edbf0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24edbf0: mov    rdi,rsi
    0x24edbf3: jmp    1e09e60 <GameEffects::Effects::GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24edbf0";
}
// XP2 pending 0x24edc00
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24edc00: mov    al,0x1
    0x24edc02: ret
    */
    throw "TODO: reconstruct 0x24edc00";
}
// XP2 pending 0x24edc10
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24edc10: push   r15
    0x24edc12: push   r14
    0x24edc14: push   rbx
    0x24edc15: sub    rsp,0x20
    0x24edc19: mov    r14,rdx
    0x24edc1c: mov    rbx,rdi
    0x24edc1f: lea    r15,[rsp+0x8]
    0x24edc24: mov    rdi,r15
    0x24edc27: call   1f831f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::Allocator()@plt>
    0x24edc2c: lea    rdi,[rsp+0x10]
    0x24edc31: mov    rsi,r15
    0x24edc34: call   1f34950 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostByEra> std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> const&)@plt>
    0x24edc39: mov    rdi,QWORD PTR [rsp+0x10]
    0x24edc3e: test   rdi,rdi
    0x24edc41: je     24edc66
    0x24edc43: mov    rsi,r14
    0x24edc46: call   1ea1d60 <GameEffects::Effects::GrantRandomTechnologyBoostByEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24edc4b: mov    rax,QWORD PTR [rsp+0x10]
    0x24edc50: mov    QWORD PTR [rbx],rax
    0x24edc53: mov    rax,QWORD PTR [rsp+0x18]
    0x24edc58: mov    QWORD PTR [rbx+0x8],rax
    0x24edc5c: xorps  xmm0,xmm0
    0x24edc5f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24edc64: jmp    24edc6c
    0x24edc66: xorps  xmm0,xmm0
    0x24edc69: movups XMMWORD PTR [rbx],xmm0
    0x24edc6c: lea    rdi,[rsp+0x10]
    0x24edc71: call   1efc320 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::~shared_ptr()@plt>
    0x24edc76: lea    rdi,[rsp+0x8]
    0x24edc7b: call   1f5c2b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::~Allocator()@plt>
    0x24edc80: mov    rax,rbx
    0x24edc83: add    rsp,0x20
    0x24edc87: pop    rbx
    0x24edc88: pop    r14
    0x24edc8a: pop    r15
    0x24edc8c: ret
    0x24edc8d: mov    rbx,rax
    0x24edc90: lea    rdi,[rsp+0x10]
    0x24edc95: call   1efc320 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::~shared_ptr()@plt>
    0x24edc9a: jmp    24edc9f
    0x24edc9c: mov    rbx,rax
    0x24edc9f: lea    rdi,[rsp+0x8]
    0x24edca4: call   1f5c2b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::~Allocator()@plt>
    0x24edca9: mov    rdi,rbx
    0x24edcac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24edc10";
}
// XP2 pending 0x24edcc0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24edcc0: xor    eax,eax
    0x24edcc2: cmp    QWORD PTR [rsi],0x0
    0x24edcc6: sete   al
    0x24edcc9: lea    eax,[rax+rax*4]
    0x24edccc: ret
    */
    throw "TODO: reconstruct 0x24edcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>
// XP2 pending 0x24edff0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::EffectFactory() {
    /* XP2 assembly
    0x24edff0: push   r14
    0x24edff2: push   rbx
    0x24edff3: push   rax
    0x24edff4: mov    rbx,rdi
    0x24edff7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24edffc: mov    rax,QWORD PTR [rip+0x162b635]        # 3b19638 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>+0x93c90>
    0x24ee003: add    rax,0x10
    0x24ee007: mov    QWORD PTR [rbx],rax
    0x24ee00a: lea    rdi,[rip+0x9ad1d3]        # 2e9b1e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ab4>
    0x24ee011: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ee016: mov    DWORD PTR [rbx+0x8],eax
    0x24ee019: add    rsp,0x8
    0x24ee01d: pop    rbx
    0x24ee01e: pop    r14
    0x24ee020: ret
    0x24ee021: mov    r14,rax
    0x24ee024: mov    rdi,rbx
    0x24ee027: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ee02c: mov    rdi,r14
    0x24ee02f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24edff0";
}
// XP2 pending 0x24ee110
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::~EffectFactory() {
    /* XP2 assembly
    0x24ee110: push   rbx
    0x24ee111: mov    rbx,rdi
    0x24ee114: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ee119: mov    rdi,rbx
    0x24ee11c: pop    rbx
    0x24ee11d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ee110";
}
// XP2 pending 0x24ee130
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::GetTypeId() const {
    /* XP2 assembly
    0x24ee130: mov    eax,DWORD PTR [rdi+0x8]
    0x24ee133: ret
    */
    throw "TODO: reconstruct 0x24ee130";
}
// XP2 pending 0x24ee140
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::GetTypeName() const {
    /* XP2 assembly
    0x24ee140: lea    rax,[rip+0x9ad09d]        # 2e9b1e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ab4>
    0x24ee147: ret
    */
    throw "TODO: reconstruct 0x24ee140";
}
// XP2 pending 0x24ee150
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ee150: ret
    */
    throw "TODO: reconstruct 0x24ee150";
}
// XP2 pending 0x24ee160
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ee160: mov    al,0x1
    0x24ee162: ret
    */
    throw "TODO: reconstruct 0x24ee160";
}
// XP2 pending 0x24ee170
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ee170: push   r15
    0x24ee172: push   r14
    0x24ee174: push   rbx
    0x24ee175: sub    rsp,0x20
    0x24ee179: mov    r14,rdx
    0x24ee17c: mov    rbx,rdi
    0x24ee17f: lea    r15,[rsp+0x8]
    0x24ee184: mov    rdi,r15
    0x24ee187: call   1e04c60 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::Allocator()@plt>
    0x24ee18c: lea    rdi,[rsp+0x10]
    0x24ee191: mov    rsi,r15
    0x24ee194: call   1f63a20 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> const&)@plt>
    0x24ee199: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ee19e: test   rdi,rdi
    0x24ee1a1: je     24ee1c6
    0x24ee1a3: mov    rsi,r14
    0x24ee1a6: call   1ee4670 <GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ee1ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24ee1b0: mov    QWORD PTR [rbx],rax
    0x24ee1b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ee1b8: mov    QWORD PTR [rbx+0x8],rax
    0x24ee1bc: xorps  xmm0,xmm0
    0x24ee1bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ee1c4: jmp    24ee1cc
    0x24ee1c6: xorps  xmm0,xmm0
    0x24ee1c9: movups XMMWORD PTR [rbx],xmm0
    0x24ee1cc: lea    rdi,[rsp+0x10]
    0x24ee1d1: call   1f589b0 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::~shared_ptr()@plt>
    0x24ee1d6: lea    rdi,[rsp+0x8]
    0x24ee1db: call   1e38c10 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::~Allocator()@plt>
    0x24ee1e0: mov    rax,rbx
    0x24ee1e3: add    rsp,0x20
    0x24ee1e7: pop    rbx
    0x24ee1e8: pop    r14
    0x24ee1ea: pop    r15
    0x24ee1ec: ret
    0x24ee1ed: mov    rbx,rax
    0x24ee1f0: lea    rdi,[rsp+0x10]
    0x24ee1f5: call   1f589b0 <std::__1::shared_ptr<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::~shared_ptr()@plt>
    0x24ee1fa: jmp    24ee1ff
    0x24ee1fc: mov    rbx,rax
    0x24ee1ff: lea    rdi,[rsp+0x8]
    0x24ee204: call   1e38c10 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::~Allocator()@plt>
    0x24ee209: mov    rdi,rbx
    0x24ee20c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ee170";
}
// XP2 pending 0x24ee220
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ee220: xor    eax,eax
    0x24ee222: cmp    QWORD PTR [rsi],0x0
    0x24ee226: sete   al
    0x24ee229: lea    eax,[rax+rax*4]
    0x24ee22c: ret
    */
    throw "TODO: reconstruct 0x24ee220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>
// XP2 pending 0x24ee550
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::EffectFactory() {
    /* XP2 assembly
    0x24ee550: push   r14
    0x24ee552: push   rbx
    0x24ee553: push   rax
    0x24ee554: mov    rbx,rdi
    0x24ee557: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ee55c: mov    rax,QWORD PTR [rip+0x1628cdd]        # 3b17240 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>+0x917d8>
    0x24ee563: add    rax,0x10
    0x24ee567: mov    QWORD PTR [rbx],rax
    0x24ee56a: lea    rdi,[rip+0x9acca3]        # 2e9b214 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ae4>
    0x24ee571: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ee576: mov    DWORD PTR [rbx+0x8],eax
    0x24ee579: add    rsp,0x8
    0x24ee57d: pop    rbx
    0x24ee57e: pop    r14
    0x24ee580: ret
    0x24ee581: mov    r14,rax
    0x24ee584: mov    rdi,rbx
    0x24ee587: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ee58c: mov    rdi,r14
    0x24ee58f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ee550";
}
// XP2 pending 0x24ee670
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::~EffectFactory() {
    /* XP2 assembly
    0x24ee670: push   rbx
    0x24ee671: mov    rbx,rdi
    0x24ee674: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ee679: mov    rdi,rbx
    0x24ee67c: pop    rbx
    0x24ee67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ee670";
}
// XP2 pending 0x24ee690
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::GetTypeId() const {
    /* XP2 assembly
    0x24ee690: mov    eax,DWORD PTR [rdi+0x8]
    0x24ee693: ret
    */
    throw "TODO: reconstruct 0x24ee690";
}
// XP2 pending 0x24ee6a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::GetTypeName() const {
    /* XP2 assembly
    0x24ee6a0: lea    rax,[rip+0x9acb6d]        # 2e9b214 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ae4>
    0x24ee6a7: ret
    */
    throw "TODO: reconstruct 0x24ee6a0";
}
// XP2 pending 0x24ee6b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ee6b0: mov    rdi,rsi
    0x24ee6b3: jmp    1e10a70 <GameEffects::Effects::GrantRelic::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24ee6b0";
}
// XP2 pending 0x24ee6c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ee6c0: mov    al,0x1
    0x24ee6c2: ret
    */
    throw "TODO: reconstruct 0x24ee6c0";
}
// XP2 pending 0x24ee6d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ee6d0: push   r15
    0x24ee6d2: push   r14
    0x24ee6d4: push   rbx
    0x24ee6d5: sub    rsp,0x20
    0x24ee6d9: mov    r14,rdx
    0x24ee6dc: mov    rbx,rdi
    0x24ee6df: lea    r15,[rsp+0x8]
    0x24ee6e4: mov    rdi,r15
    0x24ee6e7: call   1e57890 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>::Allocator()@plt>
    0x24ee6ec: lea    rdi,[rsp+0x10]
    0x24ee6f1: mov    rsi,r15
    0x24ee6f4: call   1f7c640 <std::__1::shared_ptr<GameEffects::Effects::GrantRelic> std::__1::shared_ptr<GameEffects::Effects::GrantRelic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> const&)@plt>
    0x24ee6f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ee6fe: test   rdi,rdi
    0x24ee701: je     24ee726
    0x24ee703: mov    rsi,r14
    0x24ee706: call   1f3fbd0 <GameEffects::Effects::GrantRelic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ee70b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ee710: mov    QWORD PTR [rbx],rax
    0x24ee713: mov    rax,QWORD PTR [rsp+0x18]
    0x24ee718: mov    QWORD PTR [rbx+0x8],rax
    0x24ee71c: xorps  xmm0,xmm0
    0x24ee71f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ee724: jmp    24ee72c
    0x24ee726: xorps  xmm0,xmm0
    0x24ee729: movups XMMWORD PTR [rbx],xmm0
    0x24ee72c: lea    rdi,[rsp+0x10]
    0x24ee731: call   1e76eb0 <std::__1::shared_ptr<GameEffects::Effects::GrantRelic>::~shared_ptr()@plt>
    0x24ee736: lea    rdi,[rsp+0x8]
    0x24ee73b: call   1f13510 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>::~Allocator()@plt>
    0x24ee740: mov    rax,rbx
    0x24ee743: add    rsp,0x20
    0x24ee747: pop    rbx
    0x24ee748: pop    r14
    0x24ee74a: pop    r15
    0x24ee74c: ret
    0x24ee74d: mov    rbx,rax
    0x24ee750: lea    rdi,[rsp+0x10]
    0x24ee755: call   1e76eb0 <std::__1::shared_ptr<GameEffects::Effects::GrantRelic>::~shared_ptr()@plt>
    0x24ee75a: jmp    24ee75f
    0x24ee75c: mov    rbx,rax
    0x24ee75f: lea    rdi,[rsp+0x8]
    0x24ee764: call   1f13510 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>::~Allocator()@plt>
    0x24ee769: mov    rdi,rbx
    0x24ee76c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ee6d0";
}
// XP2 pending 0x24ee780
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRelic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ee780: xor    eax,eax
    0x24ee782: cmp    QWORD PTR [rsi],0x0
    0x24ee786: sete   al
    0x24ee789: lea    eax,[rax+rax*4]
    0x24ee78c: ret
    */
    throw "TODO: reconstruct 0x24ee780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>
// XP2 pending 0x25a1580
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::EffectFactory() {
    /* XP2 assembly
    0x25a1580: push   r14
    0x25a1582: push   rbx
    0x25a1583: push   rax
    0x25a1584: mov    rbx,rdi
    0x25a1587: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a158c: mov    rax,QWORD PTR [rip+0x157e55d]        # 3b1faf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>+0x87f48>
    0x25a1593: add    rax,0x10
    0x25a1597: mov    QWORD PTR [rbx],rax
    0x25a159a: lea    rdi,[rip+0x8fdf72]        # 2e9f513 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9de3>
    0x25a15a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a15a6: mov    DWORD PTR [rbx+0x8],eax
    0x25a15a9: add    rsp,0x8
    0x25a15ad: pop    rbx
    0x25a15ae: pop    r14
    0x25a15b0: ret
    0x25a15b1: mov    r14,rax
    0x25a15b4: mov    rdi,rbx
    0x25a15b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a15bc: mov    rdi,r14
    0x25a15bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a1580";
}
// XP2 pending 0x25a16a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::~EffectFactory() {
    /* XP2 assembly
    0x25a16a0: push   rbx
    0x25a16a1: mov    rbx,rdi
    0x25a16a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a16a9: mov    rdi,rbx
    0x25a16ac: pop    rbx
    0x25a16ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a16a0";
}
// XP2 pending 0x25a16c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::GetTypeId() const {
    /* XP2 assembly
    0x25a16c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25a16c3: ret
    */
    throw "TODO: reconstruct 0x25a16c0";
}
// XP2 pending 0x25a16d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::GetTypeName() const {
    /* XP2 assembly
    0x25a16d0: lea    rax,[rip+0x8fde3c]        # 2e9f513 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9de3>
    0x25a16d7: ret
    */
    throw "TODO: reconstruct 0x25a16d0";
}
// XP2 pending 0x25a16e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a16e0: ret
    */
    throw "TODO: reconstruct 0x25a16e0";
}
// XP2 pending 0x25a16f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a16f0: mov    al,0x1
    0x25a16f2: ret
    */
    throw "TODO: reconstruct 0x25a16f0";
}
// XP2 pending 0x25a1700
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a1700: push   r15
    0x25a1702: push   r14
    0x25a1704: push   rbx
    0x25a1705: sub    rsp,0x20
    0x25a1709: mov    r14,rdx
    0x25a170c: mov    rbx,rdi
    0x25a170f: lea    r15,[rsp+0x8]
    0x25a1714: mov    rdi,r15
    0x25a1717: call   1f09d30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::Allocator()@plt>
    0x25a171c: lea    rdi,[rsp+0x10]
    0x25a1721: mov    rsi,r15
    0x25a1724: call   1f57c20 <std::__1::shared_ptr<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> std::__1::shared_ptr<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> const&)@plt>
    0x25a1729: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a172e: test   rdi,rdi
    0x25a1731: je     25a1756
    0x25a1733: mov    rsi,r14
    0x25a1736: call   1e98330 <GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a173b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a1740: mov    QWORD PTR [rbx],rax
    0x25a1743: mov    rax,QWORD PTR [rsp+0x18]
    0x25a1748: mov    QWORD PTR [rbx+0x8],rax
    0x25a174c: xorps  xmm0,xmm0
    0x25a174f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a1754: jmp    25a175c
    0x25a1756: xorps  xmm0,xmm0
    0x25a1759: movups XMMWORD PTR [rbx],xmm0
    0x25a175c: lea    rdi,[rsp+0x10]
    0x25a1761: call   1e133b0 <std::__1::shared_ptr<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::~shared_ptr()@plt>
    0x25a1766: lea    rdi,[rsp+0x8]
    0x25a176b: call   1ece260 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::~Allocator()@plt>
    0x25a1770: mov    rax,rbx
    0x25a1773: add    rsp,0x20
    0x25a1777: pop    rbx
    0x25a1778: pop    r14
    0x25a177a: pop    r15
    0x25a177c: ret
    0x25a177d: mov    rbx,rax
    0x25a1780: lea    rdi,[rsp+0x10]
    0x25a1785: call   1e133b0 <std::__1::shared_ptr<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::~shared_ptr()@plt>
    0x25a178a: jmp    25a178f
    0x25a178c: mov    rbx,rax
    0x25a178f: lea    rdi,[rsp+0x8]
    0x25a1794: call   1ece260 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::~Allocator()@plt>
    0x25a1799: mov    rdi,rbx
    0x25a179c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a1700";
}
// XP2 pending 0x25a17b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a17b0: xor    eax,eax
    0x25a17b2: cmp    QWORD PTR [rsi],0x0
    0x25a17b6: sete   al
    0x25a17b9: lea    eax,[rax+rax*4]
    0x25a17bc: ret
    */
    throw "TODO: reconstruct 0x25a17b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>
// XP2 pending 0x261f5f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::EffectFactory() {
    /* XP2 assembly
    0x261f5f0: push   r14
    0x261f5f2: push   rbx
    0x261f5f3: push   rax
    0x261f5f4: mov    rbx,rdi
    0x261f5f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261f5fc: mov    rax,QWORD PTR [rip+0x14ffded]        # 3b1f3f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>+0x79978>
    0x261f603: add    rax,0x10
    0x261f607: mov    QWORD PTR [rbx],rax
    0x261f60a: lea    rdi,[rip+0x884f31]        # 2ea4542 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee12>
    0x261f611: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261f616: mov    DWORD PTR [rbx+0x8],eax
    0x261f619: add    rsp,0x8
    0x261f61d: pop    rbx
    0x261f61e: pop    r14
    0x261f620: ret
    0x261f621: mov    r14,rax
    0x261f624: mov    rdi,rbx
    0x261f627: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261f62c: mov    rdi,r14
    0x261f62f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261f5f0";
}
// XP2 pending 0x261f710
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::~EffectFactory() {
    /* XP2 assembly
    0x261f710: push   rbx
    0x261f711: mov    rbx,rdi
    0x261f714: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261f719: mov    rdi,rbx
    0x261f71c: pop    rbx
    0x261f71d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261f710";
}
// XP2 pending 0x261f730
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::GetTypeId() const {
    /* XP2 assembly
    0x261f730: mov    eax,DWORD PTR [rdi+0x8]
    0x261f733: ret
    */
    throw "TODO: reconstruct 0x261f730";
}
// XP2 pending 0x261f740
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::GetTypeName() const {
    /* XP2 assembly
    0x261f740: lea    rax,[rip+0x884dfb]        # 2ea4542 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee12>
    0x261f747: ret
    */
    throw "TODO: reconstruct 0x261f740";
}
// XP2 pending 0x261f750
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261f750: ret
    */
    throw "TODO: reconstruct 0x261f750";
}
// XP2 pending 0x261f760
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261f760: mov    al,0x1
    0x261f762: ret
    */
    throw "TODO: reconstruct 0x261f760";
}
// XP2 pending 0x261f770
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261f770: push   r15
    0x261f772: push   r14
    0x261f774: push   rbx
    0x261f775: sub    rsp,0x20
    0x261f779: mov    r14,rdx
    0x261f77c: mov    r15,rdi
    0x261f77f: lea    rbx,[rsp+0x8]
    0x261f784: mov    rdi,rbx
    0x261f787: call   1e1e5b0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>::Allocator()@plt>
    0x261f78c: lea    rdi,[rsp+0x10]
    0x261f791: mov    rsi,rbx
    0x261f794: call   1eb7a00 <std::__1::shared_ptr<GameEffects::Effects::GrantRouteInRadius> std::__1::shared_ptr<GameEffects::Effects::GrantRouteInRadius>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> const&)@plt>
    0x261f799: mov    rdi,QWORD PTR [rsp+0x10]
    0x261f79e: test   rdi,rdi
    0x261f7a1: je     261f7ca
    0x261f7a3: mov    rax,QWORD PTR [rdi]
    0x261f7a6: mov    rsi,r14
    0x261f7a9: call   QWORD PTR [rax]
    0x261f7ab: test   al,al
    0x261f7ad: je     261f7ca
    0x261f7af: mov    rax,QWORD PTR [rsp+0x10]
    0x261f7b4: mov    QWORD PTR [r15],rax
    0x261f7b7: mov    rax,QWORD PTR [rsp+0x18]
    0x261f7bc: mov    QWORD PTR [r15+0x8],rax
    0x261f7c0: xorps  xmm0,xmm0
    0x261f7c3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261f7c8: jmp    261f7d1
    0x261f7ca: xorps  xmm0,xmm0
    0x261f7cd: movups XMMWORD PTR [r15],xmm0
    0x261f7d1: lea    rdi,[rsp+0x10]
    0x261f7d6: call   1e17420 <std::__1::shared_ptr<GameEffects::Effects::GrantRouteInRadius>::~shared_ptr()@plt>
    0x261f7db: lea    rdi,[rsp+0x8]
    0x261f7e0: call   1f1fc30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>::~Allocator()@plt>
    0x261f7e5: mov    rax,r15
    0x261f7e8: add    rsp,0x20
    0x261f7ec: pop    rbx
    0x261f7ed: pop    r14
    0x261f7ef: pop    r15
    0x261f7f1: ret
    0x261f7f2: mov    rbx,rax
    0x261f7f5: lea    rdi,[rsp+0x10]
    0x261f7fa: call   1e17420 <std::__1::shared_ptr<GameEffects::Effects::GrantRouteInRadius>::~shared_ptr()@plt>
    0x261f7ff: jmp    261f804
    0x261f801: mov    rbx,rax
    0x261f804: lea    rdi,[rsp+0x8]
    0x261f809: call   1f1fc30 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>::~Allocator()@plt>
    0x261f80e: mov    rdi,rbx
    0x261f811: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261f770";
}
// XP2 pending 0x261f820
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261f820: xor    eax,eax
    0x261f822: cmp    QWORD PTR [rsi],0x0
    0x261f826: sete   al
    0x261f829: lea    eax,[rax+rax*4]
    0x261f82c: ret
    */
    throw "TODO: reconstruct 0x261f820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>
// XP2 pending 0x24eeab0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::EffectFactory() {
    /* XP2 assembly
    0x24eeab0: push   r14
    0x24eeab2: push   rbx
    0x24eeab3: push   rax
    0x24eeab4: mov    rbx,rdi
    0x24eeab7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24eeabc: mov    rax,QWORD PTR [rip+0x162b5f5]        # 3b1a0b8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>+0x94590>
    0x24eeac3: add    rax,0x10
    0x24eeac7: mov    QWORD PTR [rbx],rax
    0x24eeaca: lea    rdi,[rip+0x92500e]        # 2e13adf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x202f>
    0x24eead1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24eead6: mov    DWORD PTR [rbx+0x8],eax
    0x24eead9: add    rsp,0x8
    0x24eeadd: pop    rbx
    0x24eeade: pop    r14
    0x24eeae0: ret
    0x24eeae1: mov    r14,rax
    0x24eeae4: mov    rdi,rbx
    0x24eeae7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eeaec: mov    rdi,r14
    0x24eeaef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eeab0";
}
// XP2 pending 0x24eebd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::~EffectFactory() {
    /* XP2 assembly
    0x24eebd0: push   rbx
    0x24eebd1: mov    rbx,rdi
    0x24eebd4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24eebd9: mov    rdi,rbx
    0x24eebdc: pop    rbx
    0x24eebdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24eebd0";
}
// XP2 pending 0x24eebf0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::GetTypeId() const {
    /* XP2 assembly
    0x24eebf0: mov    eax,DWORD PTR [rdi+0x8]
    0x24eebf3: ret
    */
    throw "TODO: reconstruct 0x24eebf0";
}
// XP2 pending 0x24eec00
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::GetTypeName() const {
    /* XP2 assembly
    0x24eec00: lea    rax,[rip+0x924ed8]        # 2e13adf <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x202f>
    0x24eec07: ret
    */
    throw "TODO: reconstruct 0x24eec00";
}
// XP2 pending 0x24eec10
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24eec10: mov    rdi,rsi
    0x24eec13: jmp    1fb0aa0 <GameEffects::Effects::GrantSpy::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24eec10";
}
// XP2 pending 0x24eec20
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24eec20: mov    al,0x1
    0x24eec22: ret
    */
    throw "TODO: reconstruct 0x24eec20";
}
// XP2 pending 0x24eec30
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24eec30: push   r15
    0x24eec32: push   r14
    0x24eec34: push   rbx
    0x24eec35: sub    rsp,0x20
    0x24eec39: mov    r14,rdx
    0x24eec3c: mov    rbx,rdi
    0x24eec3f: lea    r15,[rsp+0x8]
    0x24eec44: mov    rdi,r15
    0x24eec47: call   1f635a0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>::Allocator()@plt>
    0x24eec4c: lea    rdi,[rsp+0x10]
    0x24eec51: mov    rsi,r15
    0x24eec54: call   1edff20 <std::__1::shared_ptr<GameEffects::Effects::GrantSpy> std::__1::shared_ptr<GameEffects::Effects::GrantSpy>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> const&)@plt>
    0x24eec59: mov    rdi,QWORD PTR [rsp+0x10]
    0x24eec5e: test   rdi,rdi
    0x24eec61: je     24eec86
    0x24eec63: mov    rsi,r14
    0x24eec66: call   1ed3770 <GameEffects::Effects::GrantSpy::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24eec6b: mov    rax,QWORD PTR [rsp+0x10]
    0x24eec70: mov    QWORD PTR [rbx],rax
    0x24eec73: mov    rax,QWORD PTR [rsp+0x18]
    0x24eec78: mov    QWORD PTR [rbx+0x8],rax
    0x24eec7c: xorps  xmm0,xmm0
    0x24eec7f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24eec84: jmp    24eec8c
    0x24eec86: xorps  xmm0,xmm0
    0x24eec89: movups XMMWORD PTR [rbx],xmm0
    0x24eec8c: lea    rdi,[rsp+0x10]
    0x24eec91: call   1e1df10 <std::__1::shared_ptr<GameEffects::Effects::GrantSpy>::~shared_ptr()@plt>
    0x24eec96: lea    rdi,[rsp+0x8]
    0x24eec9b: call   1ed99f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>::~Allocator()@plt>
    0x24eeca0: mov    rax,rbx
    0x24eeca3: add    rsp,0x20
    0x24eeca7: pop    rbx
    0x24eeca8: pop    r14
    0x24eecaa: pop    r15
    0x24eecac: ret
    0x24eecad: mov    rbx,rax
    0x24eecb0: lea    rdi,[rsp+0x10]
    0x24eecb5: call   1e1df10 <std::__1::shared_ptr<GameEffects::Effects::GrantSpy>::~shared_ptr()@plt>
    0x24eecba: jmp    24eecbf
    0x24eecbc: mov    rbx,rax
    0x24eecbf: lea    rdi,[rsp+0x8]
    0x24eecc4: call   1ed99f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>::~Allocator()@plt>
    0x24eecc9: mov    rdi,rbx
    0x24eeccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24eec30";
}
// XP2 pending 0x24eece0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantSpy>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24eece0: xor    eax,eax
    0x24eece2: cmp    QWORD PTR [rsi],0x0
    0x24eece6: sete   al
    0x24eece9: lea    eax,[rax+rax*4]
    0x24eecec: ret
    */
    throw "TODO: reconstruct 0x24eece0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>
// XP2 pending 0x24ef010
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::EffectFactory() {
    /* XP2 assembly
    0x24ef010: push   r14
    0x24ef012: push   rbx
    0x24ef013: push   rax
    0x24ef014: mov    rbx,rdi
    0x24ef017: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ef01c: mov    rax,QWORD PTR [rip+0x162942d]        # 3b18450 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>+0x92868>
    0x24ef023: add    rax,0x10
    0x24ef027: mov    QWORD PTR [rbx],rax
    0x24ef02a: lea    rdi,[rip+0x9ac1f6]        # 2e9b227 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5af7>
    0x24ef031: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ef036: mov    DWORD PTR [rbx+0x8],eax
    0x24ef039: add    rsp,0x8
    0x24ef03d: pop    rbx
    0x24ef03e: pop    r14
    0x24ef040: ret
    0x24ef041: mov    r14,rax
    0x24ef044: mov    rdi,rbx
    0x24ef047: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ef04c: mov    rdi,r14
    0x24ef04f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ef010";
}
// XP2 pending 0x24ef130
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::~EffectFactory() {
    /* XP2 assembly
    0x24ef130: push   rbx
    0x24ef131: mov    rbx,rdi
    0x24ef134: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ef139: mov    rdi,rbx
    0x24ef13c: pop    rbx
    0x24ef13d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ef130";
}
// XP2 pending 0x24ef150
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::GetTypeId() const {
    /* XP2 assembly
    0x24ef150: mov    eax,DWORD PTR [rdi+0x8]
    0x24ef153: ret
    */
    throw "TODO: reconstruct 0x24ef150";
}
// XP2 pending 0x24ef160
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::GetTypeName() const {
    /* XP2 assembly
    0x24ef160: lea    rax,[rip+0x9ac0c0]        # 2e9b227 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5af7>
    0x24ef167: ret
    */
    throw "TODO: reconstruct 0x24ef160";
}
// XP2 pending 0x24ef170
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ef170: ret
    */
    throw "TODO: reconstruct 0x24ef170";
}
// XP2 pending 0x24ef180
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ef180: mov    al,0x1
    0x24ef182: ret
    */
    throw "TODO: reconstruct 0x24ef180";
}
// XP2 pending 0x24ef190
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ef190: push   r15
    0x24ef192: push   r14
    0x24ef194: push   rbx
    0x24ef195: sub    rsp,0x20
    0x24ef199: mov    r14,rdx
    0x24ef19c: mov    rbx,rdi
    0x24ef19f: lea    r15,[rsp+0x8]
    0x24ef1a4: mov    rdi,r15
    0x24ef1a7: call   1e41890 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::Allocator()@plt>
    0x24ef1ac: lea    rdi,[rsp+0x10]
    0x24ef1b1: mov    rsi,r15
    0x24ef1b4: call   1e4bd70 <std::__1::shared_ptr<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> std::__1::shared_ptr<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> const&)@plt>
    0x24ef1b9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ef1be: test   rdi,rdi
    0x24ef1c1: je     24ef1e6
    0x24ef1c3: mov    rsi,r14
    0x24ef1c6: call   1e4f290 <GameEffects::Effects::GrantStrengthPerAdjacentUnitType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ef1cb: mov    rax,QWORD PTR [rsp+0x10]
    0x24ef1d0: mov    QWORD PTR [rbx],rax
    0x24ef1d3: mov    rax,QWORD PTR [rsp+0x18]
    0x24ef1d8: mov    QWORD PTR [rbx+0x8],rax
    0x24ef1dc: xorps  xmm0,xmm0
    0x24ef1df: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ef1e4: jmp    24ef1ec
    0x24ef1e6: xorps  xmm0,xmm0
    0x24ef1e9: movups XMMWORD PTR [rbx],xmm0
    0x24ef1ec: lea    rdi,[rsp+0x10]
    0x24ef1f1: call   1e27860 <std::__1::shared_ptr<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::~shared_ptr()@plt>
    0x24ef1f6: lea    rdi,[rsp+0x8]
    0x24ef1fb: call   1f8ed50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::~Allocator()@plt>
    0x24ef200: mov    rax,rbx
    0x24ef203: add    rsp,0x20
    0x24ef207: pop    rbx
    0x24ef208: pop    r14
    0x24ef20a: pop    r15
    0x24ef20c: ret
    0x24ef20d: mov    rbx,rax
    0x24ef210: lea    rdi,[rsp+0x10]
    0x24ef215: call   1e27860 <std::__1::shared_ptr<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::~shared_ptr()@plt>
    0x24ef21a: jmp    24ef21f
    0x24ef21c: mov    rbx,rax
    0x24ef21f: lea    rdi,[rsp+0x8]
    0x24ef224: call   1f8ed50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::~Allocator()@plt>
    0x24ef229: mov    rdi,rbx
    0x24ef22c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ef190";
}
// XP2 pending 0x24ef240
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ef240: xor    eax,eax
    0x24ef242: cmp    QWORD PTR [rsi],0x0
    0x24ef246: sete   al
    0x24ef249: lea    eax,[rax+rax*4]
    0x24ef24c: ret
    */
    throw "TODO: reconstruct 0x24ef240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>
// XP2 pending 0x24ef5a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::EffectFactory() {
    /* XP2 assembly
    0x24ef5a0: push   r14
    0x24ef5a2: push   rbx
    0x24ef5a3: push   rax
    0x24ef5a4: mov    rbx,rdi
    0x24ef5a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24ef5ac: mov    rax,QWORD PTR [rip+0x16229a5]        # 3b11f58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>+0x8c2b0>
    0x24ef5b3: add    rax,0x10
    0x24ef5b7: mov    QWORD PTR [rbx],rax
    0x24ef5ba: lea    rdi,[rip+0x9abca4]        # 2e9b265 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b35>
    0x24ef5c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24ef5c6: mov    DWORD PTR [rbx+0x8],eax
    0x24ef5c9: add    rsp,0x8
    0x24ef5cd: pop    rbx
    0x24ef5ce: pop    r14
    0x24ef5d0: ret
    0x24ef5d1: mov    r14,rax
    0x24ef5d4: mov    rdi,rbx
    0x24ef5d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ef5dc: mov    rdi,r14
    0x24ef5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ef5a0";
}
// XP2 pending 0x24ef6c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::~EffectFactory() {
    /* XP2 assembly
    0x24ef6c0: push   rbx
    0x24ef6c1: mov    rbx,rdi
    0x24ef6c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24ef6c9: mov    rdi,rbx
    0x24ef6cc: pop    rbx
    0x24ef6cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24ef6c0";
}
// XP2 pending 0x24ef6e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::GetTypeId() const {
    /* XP2 assembly
    0x24ef6e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24ef6e3: ret
    */
    throw "TODO: reconstruct 0x24ef6e0";
}
// XP2 pending 0x24ef6f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::GetTypeName() const {
    /* XP2 assembly
    0x24ef6f0: lea    rax,[rip+0x9abb6e]        # 2e9b265 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b35>
    0x24ef6f7: ret
    */
    throw "TODO: reconstruct 0x24ef6f0";
}
// XP2 pending 0x24ef700
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24ef700: ret
    */
    throw "TODO: reconstruct 0x24ef700";
}
// XP2 pending 0x24ef710
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24ef710: mov    al,0x1
    0x24ef712: ret
    */
    throw "TODO: reconstruct 0x24ef710";
}
// XP2 pending 0x24ef720
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24ef720: push   r15
    0x24ef722: push   r14
    0x24ef724: push   rbx
    0x24ef725: sub    rsp,0x20
    0x24ef729: mov    r14,rdx
    0x24ef72c: mov    rbx,rdi
    0x24ef72f: lea    r15,[rsp+0x8]
    0x24ef734: mov    rdi,r15
    0x24ef737: call   1ecf520 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::Allocator()@plt>
    0x24ef73c: lea    rdi,[rsp+0x10]
    0x24ef741: mov    rsi,r15
    0x24ef744: call   1f07980 <std::__1::shared_ptr<GameEffects::Effects::GrantTourismPerExcessLuxuries> std::__1::shared_ptr<GameEffects::Effects::GrantTourismPerExcessLuxuries>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> const&)@plt>
    0x24ef749: mov    rdi,QWORD PTR [rsp+0x10]
    0x24ef74e: test   rdi,rdi
    0x24ef751: je     24ef776
    0x24ef753: mov    rsi,r14
    0x24ef756: call   1f6e040 <GameEffects::Effects::GrantTourismPerExcessLuxuries::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24ef75b: mov    rax,QWORD PTR [rsp+0x10]
    0x24ef760: mov    QWORD PTR [rbx],rax
    0x24ef763: mov    rax,QWORD PTR [rsp+0x18]
    0x24ef768: mov    QWORD PTR [rbx+0x8],rax
    0x24ef76c: xorps  xmm0,xmm0
    0x24ef76f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24ef774: jmp    24ef77c
    0x24ef776: xorps  xmm0,xmm0
    0x24ef779: movups XMMWORD PTR [rbx],xmm0
    0x24ef77c: lea    rdi,[rsp+0x10]
    0x24ef781: call   1f56a10 <std::__1::shared_ptr<GameEffects::Effects::GrantTourismPerExcessLuxuries>::~shared_ptr()@plt>
    0x24ef786: lea    rdi,[rsp+0x8]
    0x24ef78b: call   1f26390 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::~Allocator()@plt>
    0x24ef790: mov    rax,rbx
    0x24ef793: add    rsp,0x20
    0x24ef797: pop    rbx
    0x24ef798: pop    r14
    0x24ef79a: pop    r15
    0x24ef79c: ret
    0x24ef79d: mov    rbx,rax
    0x24ef7a0: lea    rdi,[rsp+0x10]
    0x24ef7a5: call   1f56a10 <std::__1::shared_ptr<GameEffects::Effects::GrantTourismPerExcessLuxuries>::~shared_ptr()@plt>
    0x24ef7aa: jmp    24ef7af
    0x24ef7ac: mov    rbx,rax
    0x24ef7af: lea    rdi,[rsp+0x8]
    0x24ef7b4: call   1f26390 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::~Allocator()@plt>
    0x24ef7b9: mov    rdi,rbx
    0x24ef7bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24ef720";
}
// XP2 pending 0x24ef7d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24ef7d0: xor    eax,eax
    0x24ef7d2: cmp    QWORD PTR [rsi],0x0
    0x24ef7d6: sete   al
    0x24ef7d9: lea    eax,[rax+rax*4]
    0x24ef7dc: ret
    */
    throw "TODO: reconstruct 0x24ef7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>
// XP2 pending 0x24efb00
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::EffectFactory() {
    /* XP2 assembly
    0x24efb00: push   r14
    0x24efb02: push   rbx
    0x24efb03: push   rax
    0x24efb04: mov    rbx,rdi
    0x24efb07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24efb0c: mov    rax,QWORD PTR [rip+0x162fdd5]        # 3b1f8e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>+0x99b80>
    0x24efb13: add    rax,0x10
    0x24efb17: mov    QWORD PTR [rbx],rax
    0x24efb1a: lea    rdi,[rip+0x9ab76d]        # 2e9b28e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b5e>
    0x24efb21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24efb26: mov    DWORD PTR [rbx+0x8],eax
    0x24efb29: add    rsp,0x8
    0x24efb2d: pop    rbx
    0x24efb2e: pop    r14
    0x24efb30: ret
    0x24efb31: mov    r14,rax
    0x24efb34: mov    rdi,rbx
    0x24efb37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24efb3c: mov    rdi,r14
    0x24efb3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24efb00";
}
// XP2 pending 0x24efc20
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::~EffectFactory() {
    /* XP2 assembly
    0x24efc20: push   rbx
    0x24efc21: mov    rbx,rdi
    0x24efc24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24efc29: mov    rdi,rbx
    0x24efc2c: pop    rbx
    0x24efc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24efc20";
}
// XP2 pending 0x24efc40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::GetTypeId() const {
    /* XP2 assembly
    0x24efc40: mov    eax,DWORD PTR [rdi+0x8]
    0x24efc43: ret
    */
    throw "TODO: reconstruct 0x24efc40";
}
// XP2 pending 0x24efc50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::GetTypeName() const {
    /* XP2 assembly
    0x24efc50: lea    rax,[rip+0x9ab637]        # 2e9b28e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b5e>
    0x24efc57: ret
    */
    throw "TODO: reconstruct 0x24efc50";
}
// XP2 pending 0x24efc60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24efc60: ret
    */
    throw "TODO: reconstruct 0x24efc60";
}
// XP2 pending 0x24efc70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24efc70: mov    al,0x1
    0x24efc72: ret
    */
    throw "TODO: reconstruct 0x24efc70";
}
// XP2 pending 0x24efc80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24efc80: push   r15
    0x24efc82: push   r14
    0x24efc84: push   rbx
    0x24efc85: sub    rsp,0x20
    0x24efc89: mov    r14,rdx
    0x24efc8c: mov    rbx,rdi
    0x24efc8f: lea    r15,[rsp+0x8]
    0x24efc94: mov    rdi,r15
    0x24efc97: call   1e5eff0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::Allocator()@plt>
    0x24efc9c: lea    rdi,[rsp+0x10]
    0x24efca1: mov    rsi,r15
    0x24efca4: call   1f89c70 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitByClassAndApplyAbility> std::__1::shared_ptr<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> const&)@plt>
    0x24efca9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24efcae: test   rdi,rdi
    0x24efcb1: je     24efcd6
    0x24efcb3: mov    rsi,r14
    0x24efcb6: call   1fb0e90 <GameEffects::Effects::GrantUnitByClassAndApplyAbility::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24efcbb: mov    rax,QWORD PTR [rsp+0x10]
    0x24efcc0: mov    QWORD PTR [rbx],rax
    0x24efcc3: mov    rax,QWORD PTR [rsp+0x18]
    0x24efcc8: mov    QWORD PTR [rbx+0x8],rax
    0x24efccc: xorps  xmm0,xmm0
    0x24efccf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24efcd4: jmp    24efcdc
    0x24efcd6: xorps  xmm0,xmm0
    0x24efcd9: movups XMMWORD PTR [rbx],xmm0
    0x24efcdc: lea    rdi,[rsp+0x10]
    0x24efce1: call   1e24bb0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::~shared_ptr()@plt>
    0x24efce6: lea    rdi,[rsp+0x8]
    0x24efceb: call   1f34490 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::~Allocator()@plt>
    0x24efcf0: mov    rax,rbx
    0x24efcf3: add    rsp,0x20
    0x24efcf7: pop    rbx
    0x24efcf8: pop    r14
    0x24efcfa: pop    r15
    0x24efcfc: ret
    0x24efcfd: mov    rbx,rax
    0x24efd00: lea    rdi,[rsp+0x10]
    0x24efd05: call   1e24bb0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::~shared_ptr()@plt>
    0x24efd0a: jmp    24efd0f
    0x24efd0c: mov    rbx,rax
    0x24efd0f: lea    rdi,[rsp+0x8]
    0x24efd14: call   1f34490 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::~Allocator()@plt>
    0x24efd19: mov    rdi,rbx
    0x24efd1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24efc80";
}
// XP2 pending 0x24efd30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24efd30: xor    eax,eax
    0x24efd32: cmp    QWORD PTR [rsi],0x0
    0x24efd36: sete   al
    0x24efd39: lea    eax,[rax+rax*4]
    0x24efd3c: ret
    */
    throw "TODO: reconstruct 0x24efd30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>
// XP2 pending 0x24f0080
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::EffectFactory() {
    /* XP2 assembly
    0x24f0080: push   r14
    0x24f0082: push   rbx
    0x24f0083: push   rax
    0x24f0084: mov    rbx,rdi
    0x24f0087: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f008c: mov    rax,QWORD PTR [rip+0x16220a5]        # 3b12138 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>+0x8c310>
    0x24f0093: add    rax,0x10
    0x24f0097: mov    QWORD PTR [rbx],rax
    0x24f009a: lea    rdi,[rip+0x9ab21a]        # 2e9b2bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b8b>
    0x24f00a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f00a6: mov    DWORD PTR [rbx+0x8],eax
    0x24f00a9: add    rsp,0x8
    0x24f00ad: pop    rbx
    0x24f00ae: pop    r14
    0x24f00b0: ret
    0x24f00b1: mov    r14,rax
    0x24f00b4: mov    rdi,rbx
    0x24f00b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f00bc: mov    rdi,r14
    0x24f00bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f0080";
}
// XP2 pending 0x24f01a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::~EffectFactory() {
    /* XP2 assembly
    0x24f01a0: push   rbx
    0x24f01a1: mov    rbx,rdi
    0x24f01a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f01a9: mov    rdi,rbx
    0x24f01ac: pop    rbx
    0x24f01ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f01a0";
}
// XP2 pending 0x24f01c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::GetTypeId() const {
    /* XP2 assembly
    0x24f01c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f01c3: ret
    */
    throw "TODO: reconstruct 0x24f01c0";
}
// XP2 pending 0x24f01d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::GetTypeName() const {
    /* XP2 assembly
    0x24f01d0: lea    rax,[rip+0x9ab0e4]        # 2e9b2bb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b8b>
    0x24f01d7: ret
    */
    throw "TODO: reconstruct 0x24f01d0";
}
// XP2 pending 0x24f01e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f01e0: ret
    */
    throw "TODO: reconstruct 0x24f01e0";
}
// XP2 pending 0x24f01f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f01f0: mov    al,0x1
    0x24f01f2: ret
    */
    throw "TODO: reconstruct 0x24f01f0";
}
// XP2 pending 0x24f0200
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f0200: push   r15
    0x24f0202: push   r14
    0x24f0204: push   rbx
    0x24f0205: sub    rsp,0x20
    0x24f0209: mov    r14,rdx
    0x24f020c: mov    rbx,rdi
    0x24f020f: lea    r15,[rsp+0x8]
    0x24f0214: mov    rdi,r15
    0x24f0217: call   1f96080 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>::Allocator()@plt>
    0x24f021c: lea    rdi,[rsp+0x10]
    0x24f0221: mov    rsi,r15
    0x24f0224: call   1f57080 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitFeatureYield> std::__1::shared_ptr<GameEffects::Effects::GrantUnitFeatureYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> const&)@plt>
    0x24f0229: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f022e: test   rdi,rdi
    0x24f0231: je     24f0256
    0x24f0233: mov    rsi,r14
    0x24f0236: call   1edb370 <GameEffects::Effects::GrantUnitFeatureYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f023b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f0240: mov    QWORD PTR [rbx],rax
    0x24f0243: mov    rax,QWORD PTR [rsp+0x18]
    0x24f0248: mov    QWORD PTR [rbx+0x8],rax
    0x24f024c: xorps  xmm0,xmm0
    0x24f024f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f0254: jmp    24f025c
    0x24f0256: xorps  xmm0,xmm0
    0x24f0259: movups XMMWORD PTR [rbx],xmm0
    0x24f025c: lea    rdi,[rsp+0x10]
    0x24f0261: call   1f8c4c0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitFeatureYield>::~shared_ptr()@plt>
    0x24f0266: lea    rdi,[rsp+0x8]
    0x24f026b: call   1f03e90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>::~Allocator()@plt>
    0x24f0270: mov    rax,rbx
    0x24f0273: add    rsp,0x20
    0x24f0277: pop    rbx
    0x24f0278: pop    r14
    0x24f027a: pop    r15
    0x24f027c: ret
    0x24f027d: mov    rbx,rax
    0x24f0280: lea    rdi,[rsp+0x10]
    0x24f0285: call   1f8c4c0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitFeatureYield>::~shared_ptr()@plt>
    0x24f028a: jmp    24f028f
    0x24f028c: mov    rbx,rax
    0x24f028f: lea    rdi,[rsp+0x8]
    0x24f0294: call   1f03e90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>::~Allocator()@plt>
    0x24f0299: mov    rdi,rbx
    0x24f029c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f0200";
}
// XP2 pending 0x24f02b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f02b0: xor    eax,eax
    0x24f02b2: cmp    QWORD PTR [rsi],0x0
    0x24f02b6: sete   al
    0x24f02b9: lea    eax,[rax+rax*4]
    0x24f02bc: ret
    */
    throw "TODO: reconstruct 0x24f02b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>
// XP2 pending 0x24f05e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::EffectFactory() {
    /* XP2 assembly
    0x24f05e0: push   r14
    0x24f05e2: push   rbx
    0x24f05e3: push   rax
    0x24f05e4: mov    rbx,rdi
    0x24f05e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f05ec: mov    rax,QWORD PTR [rip+0x162e4dd]        # 3b1ead0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>+0x98be8>
    0x24f05f3: add    rax,0x10
    0x24f05f7: mov    QWORD PTR [rbx],rax
    0x24f05fa: lea    rdi,[rip+0x9aace4]        # 2e9b2e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bb5>
    0x24f0601: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f0606: mov    DWORD PTR [rbx+0x8],eax
    0x24f0609: add    rsp,0x8
    0x24f060d: pop    rbx
    0x24f060e: pop    r14
    0x24f0610: ret
    0x24f0611: mov    r14,rax
    0x24f0614: mov    rdi,rbx
    0x24f0617: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f061c: mov    rdi,r14
    0x24f061f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f05e0";
}
// XP2 pending 0x24f0700
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::~EffectFactory() {
    /* XP2 assembly
    0x24f0700: push   rbx
    0x24f0701: mov    rbx,rdi
    0x24f0704: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f0709: mov    rdi,rbx
    0x24f070c: pop    rbx
    0x24f070d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f0700";
}
// XP2 pending 0x24f0720
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::GetTypeId() const {
    /* XP2 assembly
    0x24f0720: mov    eax,DWORD PTR [rdi+0x8]
    0x24f0723: ret
    */
    throw "TODO: reconstruct 0x24f0720";
}
// XP2 pending 0x24f0730
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::GetTypeName() const {
    /* XP2 assembly
    0x24f0730: lea    rax,[rip+0x9aabae]        # 2e9b2e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bb5>
    0x24f0737: ret
    */
    throw "TODO: reconstruct 0x24f0730";
}
// XP2 pending 0x24f0740
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f0740: mov    rdi,rsi
    0x24f0743: jmp    1e1b9c0 <GameEffects::Effects::GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f0740";
}
// XP2 pending 0x24f0750
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f0750: mov    al,0x1
    0x24f0752: ret
    */
    throw "TODO: reconstruct 0x24f0750";
}
// XP2 pending 0x24f0760
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f0760: push   r15
    0x24f0762: push   r14
    0x24f0764: push   rbx
    0x24f0765: sub    rsp,0x20
    0x24f0769: mov    r14,rdx
    0x24f076c: mov    rbx,rdi
    0x24f076f: lea    r15,[rsp+0x8]
    0x24f0774: mov    rdi,r15
    0x24f0777: call   1f03700 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::Allocator()@plt>
    0x24f077c: lea    rdi,[rsp+0x10]
    0x24f0781: mov    rsi,r15
    0x24f0784: call   1f10e20 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitInEachDistrict> std::__1::shared_ptr<GameEffects::Effects::GrantUnitInEachDistrict>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> const&)@plt>
    0x24f0789: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f078e: test   rdi,rdi
    0x24f0791: je     24f07b6
    0x24f0793: mov    rsi,r14
    0x24f0796: call   1fabd10 <GameEffects::Effects::GrantUnitInEachDistrict::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f079b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f07a0: mov    QWORD PTR [rbx],rax
    0x24f07a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f07a8: mov    QWORD PTR [rbx+0x8],rax
    0x24f07ac: xorps  xmm0,xmm0
    0x24f07af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f07b4: jmp    24f07bc
    0x24f07b6: xorps  xmm0,xmm0
    0x24f07b9: movups XMMWORD PTR [rbx],xmm0
    0x24f07bc: lea    rdi,[rsp+0x10]
    0x24f07c1: call   1eebc50 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitInEachDistrict>::~shared_ptr()@plt>
    0x24f07c6: lea    rdi,[rsp+0x8]
    0x24f07cb: call   1f48a50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::~Allocator()@plt>
    0x24f07d0: mov    rax,rbx
    0x24f07d3: add    rsp,0x20
    0x24f07d7: pop    rbx
    0x24f07d8: pop    r14
    0x24f07da: pop    r15
    0x24f07dc: ret
    0x24f07dd: mov    rbx,rax
    0x24f07e0: lea    rdi,[rsp+0x10]
    0x24f07e5: call   1eebc50 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitInEachDistrict>::~shared_ptr()@plt>
    0x24f07ea: jmp    24f07ef
    0x24f07ec: mov    rbx,rax
    0x24f07ef: lea    rdi,[rsp+0x8]
    0x24f07f4: call   1f48a50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::~Allocator()@plt>
    0x24f07f9: mov    rdi,rbx
    0x24f07fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f0760";
}
// XP2 pending 0x24f0810
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitInEachDistrict>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f0810: xor    eax,eax
    0x24f0812: cmp    QWORD PTR [rsi],0x0
    0x24f0816: sete   al
    0x24f0819: lea    eax,[rax+rax*4]
    0x24f081c: ret
    */
    throw "TODO: reconstruct 0x24f0810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>
// XP2 pending 0x24f0b40
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::EffectFactory() {
    /* XP2 assembly
    0x24f0b40: push   r14
    0x24f0b42: push   rbx
    0x24f0b43: push   rax
    0x24f0b44: mov    rbx,rdi
    0x24f0b47: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f0b4c: mov    rax,QWORD PTR [rip+0x1620f1d]        # 3b11a70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>+0x8bac8>
    0x24f0b53: add    rax,0x10
    0x24f0b57: mov    QWORD PTR [rbx],rax
    0x24f0b5a: lea    rdi,[rip+0x9aa7ef]        # 2e9b350 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c20>
    0x24f0b61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f0b66: mov    DWORD PTR [rbx+0x8],eax
    0x24f0b69: add    rsp,0x8
    0x24f0b6d: pop    rbx
    0x24f0b6e: pop    r14
    0x24f0b70: ret
    0x24f0b71: mov    r14,rax
    0x24f0b74: mov    rdi,rbx
    0x24f0b77: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f0b7c: mov    rdi,r14
    0x24f0b7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f0b40";
}
// XP2 pending 0x24f0c60
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::~EffectFactory() {
    /* XP2 assembly
    0x24f0c60: push   rbx
    0x24f0c61: mov    rbx,rdi
    0x24f0c64: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f0c69: mov    rdi,rbx
    0x24f0c6c: pop    rbx
    0x24f0c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f0c60";
}
// XP2 pending 0x24f0c80
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::GetTypeId() const {
    /* XP2 assembly
    0x24f0c80: mov    eax,DWORD PTR [rdi+0x8]
    0x24f0c83: ret
    */
    throw "TODO: reconstruct 0x24f0c80";
}
// XP2 pending 0x24f0c90
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::GetTypeName() const {
    /* XP2 assembly
    0x24f0c90: lea    rax,[rip+0x9aa6b9]        # 2e9b350 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c20>
    0x24f0c97: ret
    */
    throw "TODO: reconstruct 0x24f0c90";
}
// XP2 pending 0x24f0ca0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f0ca0: ret
    */
    throw "TODO: reconstruct 0x24f0ca0";
}
// XP2 pending 0x24f0cb0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f0cb0: mov    al,0x1
    0x24f0cb2: ret
    */
    throw "TODO: reconstruct 0x24f0cb0";
}
// XP2 pending 0x24f0cc0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f0cc0: push   r15
    0x24f0cc2: push   r14
    0x24f0cc4: push   rbx
    0x24f0cc5: sub    rsp,0x20
    0x24f0cc9: mov    r14,rdx
    0x24f0ccc: mov    rbx,rdi
    0x24f0ccf: lea    r15,[rsp+0x8]
    0x24f0cd4: mov    rdi,r15
    0x24f0cd7: call   1f879d0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::Allocator()@plt>
    0x24f0cdc: lea    rdi,[rsp+0x10]
    0x24f0ce1: mov    rsi,r15
    0x24f0ce4: call   1ef5120 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitNaturalWonderYield> std::__1::shared_ptr<GameEffects::Effects::GrantUnitNaturalWonderYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> const&)@plt>
    0x24f0ce9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f0cee: test   rdi,rdi
    0x24f0cf1: je     24f0d16
    0x24f0cf3: mov    rsi,r14
    0x24f0cf6: call   1f88250 <GameEffects::Effects::GrantUnitNaturalWonderYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f0cfb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f0d00: mov    QWORD PTR [rbx],rax
    0x24f0d03: mov    rax,QWORD PTR [rsp+0x18]
    0x24f0d08: mov    QWORD PTR [rbx+0x8],rax
    0x24f0d0c: xorps  xmm0,xmm0
    0x24f0d0f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f0d14: jmp    24f0d1c
    0x24f0d16: xorps  xmm0,xmm0
    0x24f0d19: movups XMMWORD PTR [rbx],xmm0
    0x24f0d1c: lea    rdi,[rsp+0x10]
    0x24f0d21: call   1f7c7e0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitNaturalWonderYield>::~shared_ptr()@plt>
    0x24f0d26: lea    rdi,[rsp+0x8]
    0x24f0d2b: call   1fb3b70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::~Allocator()@plt>
    0x24f0d30: mov    rax,rbx
    0x24f0d33: add    rsp,0x20
    0x24f0d37: pop    rbx
    0x24f0d38: pop    r14
    0x24f0d3a: pop    r15
    0x24f0d3c: ret
    0x24f0d3d: mov    rbx,rax
    0x24f0d40: lea    rdi,[rsp+0x10]
    0x24f0d45: call   1f7c7e0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitNaturalWonderYield>::~shared_ptr()@plt>
    0x24f0d4a: jmp    24f0d4f
    0x24f0d4c: mov    rbx,rax
    0x24f0d4f: lea    rdi,[rsp+0x8]
    0x24f0d54: call   1fb3b70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::~Allocator()@plt>
    0x24f0d59: mov    rdi,rbx
    0x24f0d5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f0cc0";
}
// XP2 pending 0x24f0d70
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f0d70: xor    eax,eax
    0x24f0d72: cmp    QWORD PTR [rsi],0x0
    0x24f0d76: sete   al
    0x24f0d79: lea    eax,[rax+rax*4]
    0x24f0d7c: ret
    */
    throw "TODO: reconstruct 0x24f0d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>
// XP2 pending 0x24f10a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::EffectFactory() {
    /* XP2 assembly
    0x24f10a0: push   r14
    0x24f10a2: push   rbx
    0x24f10a3: push   rax
    0x24f10a4: mov    rbx,rdi
    0x24f10a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f10ac: mov    rax,QWORD PTR [rip+0x161e835]        # 3b0f8e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>+0x89880>
    0x24f10b3: add    rax,0x10
    0x24f10b7: mov    QWORD PTR [rbx],rax
    0x24f10ba: lea    rdi,[rip+0x9aa2c0]        # 2e9b381 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c51>
    0x24f10c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f10c6: mov    DWORD PTR [rbx+0x8],eax
    0x24f10c9: add    rsp,0x8
    0x24f10cd: pop    rbx
    0x24f10ce: pop    r14
    0x24f10d0: ret
    0x24f10d1: mov    r14,rax
    0x24f10d4: mov    rdi,rbx
    0x24f10d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f10dc: mov    rdi,r14
    0x24f10df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f10a0";
}
// XP2 pending 0x24f11c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::~EffectFactory() {
    /* XP2 assembly
    0x24f11c0: push   rbx
    0x24f11c1: mov    rbx,rdi
    0x24f11c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f11c9: mov    rdi,rbx
    0x24f11cc: pop    rbx
    0x24f11cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f11c0";
}
// XP2 pending 0x24f11e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::GetTypeId() const {
    /* XP2 assembly
    0x24f11e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f11e3: ret
    */
    throw "TODO: reconstruct 0x24f11e0";
}
// XP2 pending 0x24f11f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::GetTypeName() const {
    /* XP2 assembly
    0x24f11f0: lea    rax,[rip+0x9aa18a]        # 2e9b381 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c51>
    0x24f11f7: ret
    */
    throw "TODO: reconstruct 0x24f11f0";
}
// XP2 pending 0x24f1200
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f1200: ret
    */
    throw "TODO: reconstruct 0x24f1200";
}
// XP2 pending 0x24f1210
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f1210: mov    al,0x1
    0x24f1212: ret
    */
    throw "TODO: reconstruct 0x24f1210";
}
// XP2 pending 0x24f1220
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f1220: push   r15
    0x24f1222: push   r14
    0x24f1224: push   rbx
    0x24f1225: sub    rsp,0x20
    0x24f1229: mov    r14,rdx
    0x24f122c: mov    rbx,rdi
    0x24f122f: lea    r15,[rsp+0x8]
    0x24f1234: mov    rdi,r15
    0x24f1237: call   1e2aa90 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>::Allocator()@plt>
    0x24f123c: lea    rdi,[rsp+0x10]
    0x24f1241: mov    rsi,r15
    0x24f1244: call   1f9eaf0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTerrainYield> std::__1::shared_ptr<GameEffects::Effects::GrantUnitTerrainYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> const&)@plt>
    0x24f1249: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f124e: test   rdi,rdi
    0x24f1251: je     24f1276
    0x24f1253: mov    rsi,r14
    0x24f1256: call   1e05fb0 <GameEffects::Effects::GrantUnitTerrainYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f125b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f1260: mov    QWORD PTR [rbx],rax
    0x24f1263: mov    rax,QWORD PTR [rsp+0x18]
    0x24f1268: mov    QWORD PTR [rbx+0x8],rax
    0x24f126c: xorps  xmm0,xmm0
    0x24f126f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f1274: jmp    24f127c
    0x24f1276: xorps  xmm0,xmm0
    0x24f1279: movups XMMWORD PTR [rbx],xmm0
    0x24f127c: lea    rdi,[rsp+0x10]
    0x24f1281: call   1f3ae50 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTerrainYield>::~shared_ptr()@plt>
    0x24f1286: lea    rdi,[rsp+0x8]
    0x24f128b: call   1f06390 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>::~Allocator()@plt>
    0x24f1290: mov    rax,rbx
    0x24f1293: add    rsp,0x20
    0x24f1297: pop    rbx
    0x24f1298: pop    r14
    0x24f129a: pop    r15
    0x24f129c: ret
    0x24f129d: mov    rbx,rax
    0x24f12a0: lea    rdi,[rsp+0x10]
    0x24f12a5: call   1f3ae50 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTerrainYield>::~shared_ptr()@plt>
    0x24f12aa: jmp    24f12af
    0x24f12ac: mov    rbx,rax
    0x24f12af: lea    rdi,[rsp+0x8]
    0x24f12b4: call   1f06390 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>::~Allocator()@plt>
    0x24f12b9: mov    rdi,rbx
    0x24f12bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f1220";
}
// XP2 pending 0x24f12d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f12d0: xor    eax,eax
    0x24f12d2: cmp    QWORD PTR [rsi],0x0
    0x24f12d6: sete   al
    0x24f12d9: lea    eax,[rax+rax*4]
    0x24f12dc: ret
    */
    throw "TODO: reconstruct 0x24f12d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>
// XP2 pending 0x24f1600
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::EffectFactory() {
    /* XP2 assembly
    0x24f1600: push   r14
    0x24f1602: push   rbx
    0x24f1603: push   rax
    0x24f1604: mov    rbx,rdi
    0x24f1607: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f160c: mov    rax,QWORD PTR [rip+0x1622ded]        # 3b14400 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>+0x8e2d8>
    0x24f1613: add    rax,0x10
    0x24f1617: mov    QWORD PTR [rbx],rax
    0x24f161a: lea    rdi,[rip+0x9a9d8a]        # 2e9b3ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c7b>
    0x24f1621: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f1626: mov    DWORD PTR [rbx+0x8],eax
    0x24f1629: add    rsp,0x8
    0x24f162d: pop    rbx
    0x24f162e: pop    r14
    0x24f1630: ret
    0x24f1631: mov    r14,rax
    0x24f1634: mov    rdi,rbx
    0x24f1637: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f163c: mov    rdi,r14
    0x24f163f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f1600";
}
// XP2 pending 0x24f1720
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::~EffectFactory() {
    /* XP2 assembly
    0x24f1720: push   rbx
    0x24f1721: mov    rbx,rdi
    0x24f1724: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f1729: mov    rdi,rbx
    0x24f172c: pop    rbx
    0x24f172d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f1720";
}
// XP2 pending 0x24f1740
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::GetTypeId() const {
    /* XP2 assembly
    0x24f1740: mov    eax,DWORD PTR [rdi+0x8]
    0x24f1743: ret
    */
    throw "TODO: reconstruct 0x24f1740";
}
// XP2 pending 0x24f1750
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::GetTypeName() const {
    /* XP2 assembly
    0x24f1750: lea    rax,[rip+0x9a9c54]        # 2e9b3ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5c7b>
    0x24f1757: ret
    */
    throw "TODO: reconstruct 0x24f1750";
}
// XP2 pending 0x24f1760
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f1760: mov    rdi,rsi
    0x24f1763: jmp    1f7a3f0 <GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f1760";
}
// XP2 pending 0x24f1770
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f1770: mov    al,0x1
    0x24f1772: ret
    */
    throw "TODO: reconstruct 0x24f1770";
}
// XP2 pending 0x24f1780
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f1780: push   r15
    0x24f1782: push   r14
    0x24f1784: push   rbx
    0x24f1785: sub    rsp,0x20
    0x24f1789: mov    r14,rdx
    0x24f178c: mov    rbx,rdi
    0x24f178f: lea    r15,[rsp+0x8]
    0x24f1794: mov    rdi,r15
    0x24f1797: call   1ec7da0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::Allocator()@plt>
    0x24f179c: lea    rdi,[rsp+0x10]
    0x24f17a1: mov    rsi,r15
    0x24f17a4: call   1ef0c40 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> std::__1::shared_ptr<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> const&)@plt>
    0x24f17a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f17ae: test   rdi,rdi
    0x24f17b1: je     24f17d6
    0x24f17b3: mov    rsi,r14
    0x24f17b6: call   1f89080 <GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f17bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f17c0: mov    QWORD PTR [rbx],rax
    0x24f17c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f17c8: mov    QWORD PTR [rbx+0x8],rax
    0x24f17cc: xorps  xmm0,xmm0
    0x24f17cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f17d4: jmp    24f17dc
    0x24f17d6: xorps  xmm0,xmm0
    0x24f17d9: movups XMMWORD PTR [rbx],xmm0
    0x24f17dc: lea    rdi,[rsp+0x10]
    0x24f17e1: call   1f05830 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::~shared_ptr()@plt>
    0x24f17e6: lea    rdi,[rsp+0x8]
    0x24f17eb: call   1e75840 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::~Allocator()@plt>
    0x24f17f0: mov    rax,rbx
    0x24f17f3: add    rsp,0x20
    0x24f17f7: pop    rbx
    0x24f17f8: pop    r14
    0x24f17fa: pop    r15
    0x24f17fc: ret
    0x24f17fd: mov    rbx,rax
    0x24f1800: lea    rdi,[rsp+0x10]
    0x24f1805: call   1f05830 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::~shared_ptr()@plt>
    0x24f180a: jmp    24f180f
    0x24f180c: mov    rbx,rax
    0x24f180f: lea    rdi,[rsp+0x8]
    0x24f1814: call   1e75840 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::~Allocator()@plt>
    0x24f1819: mov    rdi,rbx
    0x24f181c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f1780";
}
// XP2 pending 0x24f1830
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f1830: xor    eax,eax
    0x24f1832: cmp    QWORD PTR [rsi],0x0
    0x24f1836: sete   al
    0x24f1839: lea    eax,[rax+rax*4]
    0x24f183c: ret
    */
    throw "TODO: reconstruct 0x24f1830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>
// XP2 pending 0x24f1b60
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::EffectFactory() {
    /* XP2 assembly
    0x24f1b60: push   r14
    0x24f1b62: push   rbx
    0x24f1b63: push   rax
    0x24f1b64: mov    rbx,rdi
    0x24f1b67: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f1b6c: mov    rax,QWORD PTR [rip+0x1626f45]        # 3b18ab8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>+0x928d0>
    0x24f1b73: add    rax,0x10
    0x24f1b77: mov    QWORD PTR [rbx],rax
    0x24f1b7a: lea    rdi,[rip+0x9a985d]        # 2e9b3de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cae>
    0x24f1b81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f1b86: mov    DWORD PTR [rbx+0x8],eax
    0x24f1b89: add    rsp,0x8
    0x24f1b8d: pop    rbx
    0x24f1b8e: pop    r14
    0x24f1b90: ret
    0x24f1b91: mov    r14,rax
    0x24f1b94: mov    rdi,rbx
    0x24f1b97: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f1b9c: mov    rdi,r14
    0x24f1b9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f1b60";
}
// XP2 pending 0x24f1c80
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::~EffectFactory() {
    /* XP2 assembly
    0x24f1c80: push   rbx
    0x24f1c81: mov    rbx,rdi
    0x24f1c84: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f1c89: mov    rdi,rbx
    0x24f1c8c: pop    rbx
    0x24f1c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f1c80";
}
// XP2 pending 0x24f1ca0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::GetTypeId() const {
    /* XP2 assembly
    0x24f1ca0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f1ca3: ret
    */
    throw "TODO: reconstruct 0x24f1ca0";
}
// XP2 pending 0x24f1cb0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::GetTypeName() const {
    /* XP2 assembly
    0x24f1cb0: lea    rax,[rip+0x9a9727]        # 2e9b3de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cae>
    0x24f1cb7: ret
    */
    throw "TODO: reconstruct 0x24f1cb0";
}
// XP2 pending 0x24f1cc0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f1cc0: mov    rdi,rsi
    0x24f1cc3: jmp    1e28ba0 <GameEffects::Effects::GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f1cc0";
}
// XP2 pending 0x24f1cd0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f1cd0: mov    al,0x1
    0x24f1cd2: ret
    */
    throw "TODO: reconstruct 0x24f1cd0";
}
// XP2 pending 0x24f1ce0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f1ce0: push   r15
    0x24f1ce2: push   r14
    0x24f1ce4: push   rbx
    0x24f1ce5: sub    rsp,0x20
    0x24f1ce9: mov    r14,rdx
    0x24f1cec: mov    rbx,rdi
    0x24f1cef: lea    r15,[rsp+0x8]
    0x24f1cf4: mov    rdi,r15
    0x24f1cf7: call   1f402f0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>::Allocator()@plt>
    0x24f1cfc: lea    rdi,[rsp+0x10]
    0x24f1d01: mov    rsi,r15
    0x24f1d04: call   1f65540 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitWithExperience> std::__1::shared_ptr<GameEffects::Effects::GrantUnitWithExperience>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> const&)@plt>
    0x24f1d09: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f1d0e: test   rdi,rdi
    0x24f1d11: je     24f1d36
    0x24f1d13: mov    rsi,r14
    0x24f1d16: call   1e7c7a0 <GameEffects::Effects::GrantUnitWithExperience::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f1d1b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f1d20: mov    QWORD PTR [rbx],rax
    0x24f1d23: mov    rax,QWORD PTR [rsp+0x18]
    0x24f1d28: mov    QWORD PTR [rbx+0x8],rax
    0x24f1d2c: xorps  xmm0,xmm0
    0x24f1d2f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f1d34: jmp    24f1d3c
    0x24f1d36: xorps  xmm0,xmm0
    0x24f1d39: movups XMMWORD PTR [rbx],xmm0
    0x24f1d3c: lea    rdi,[rsp+0x10]
    0x24f1d41: call   1ef80e0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitWithExperience>::~shared_ptr()@plt>
    0x24f1d46: lea    rdi,[rsp+0x8]
    0x24f1d4b: call   1e96820 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>::~Allocator()@plt>
    0x24f1d50: mov    rax,rbx
    0x24f1d53: add    rsp,0x20
    0x24f1d57: pop    rbx
    0x24f1d58: pop    r14
    0x24f1d5a: pop    r15
    0x24f1d5c: ret
    0x24f1d5d: mov    rbx,rax
    0x24f1d60: lea    rdi,[rsp+0x10]
    0x24f1d65: call   1ef80e0 <std::__1::shared_ptr<GameEffects::Effects::GrantUnitWithExperience>::~shared_ptr()@plt>
    0x24f1d6a: jmp    24f1d6f
    0x24f1d6c: mov    rbx,rax
    0x24f1d6f: lea    rdi,[rsp+0x8]
    0x24f1d74: call   1e96820 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>::~Allocator()@plt>
    0x24f1d79: mov    rdi,rbx
    0x24f1d7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f1ce0";
}
// XP2 pending 0x24f1d90
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f1d90: xor    eax,eax
    0x24f1d92: cmp    QWORD PTR [rsi],0x0
    0x24f1d96: sete   al
    0x24f1d99: lea    eax,[rax+rax*4]
    0x24f1d9c: ret
    */
    throw "TODO: reconstruct 0x24f1d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>
// XP2 pending 0x24f20c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::EffectFactory() {
    /* XP2 assembly
    0x24f20c0: push   r14
    0x24f20c2: push   rbx
    0x24f20c3: push   rax
    0x24f20c4: mov    rbx,rdi
    0x24f20c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f20cc: mov    rax,QWORD PTR [rip+0x162cfbd]        # 3b1f090 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>+0x98de8>
    0x24f20d3: add    rax,0x10
    0x24f20d7: mov    QWORD PTR [rbx],rax
    0x24f20da: lea    rdi,[rip+0x921a29]        # 2e13b0a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x205a>
    0x24f20e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f20e6: mov    DWORD PTR [rbx+0x8],eax
    0x24f20e9: add    rsp,0x8
    0x24f20ed: pop    rbx
    0x24f20ee: pop    r14
    0x24f20f0: ret
    0x24f20f1: mov    r14,rax
    0x24f20f4: mov    rdi,rbx
    0x24f20f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f20fc: mov    rdi,r14
    0x24f20ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f20c0";
}
// XP2 pending 0x24f21e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::~EffectFactory() {
    /* XP2 assembly
    0x24f21e0: push   rbx
    0x24f21e1: mov    rbx,rdi
    0x24f21e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f21e9: mov    rdi,rbx
    0x24f21ec: pop    rbx
    0x24f21ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f21e0";
}
// XP2 pending 0x24f2200
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::GetTypeId() const {
    /* XP2 assembly
    0x24f2200: mov    eax,DWORD PTR [rdi+0x8]
    0x24f2203: ret
    */
    throw "TODO: reconstruct 0x24f2200";
}
// XP2 pending 0x24f2210
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::GetTypeName() const {
    /* XP2 assembly
    0x24f2210: lea    rax,[rip+0x9218f3]        # 2e13b0a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x205a>
    0x24f2217: ret
    */
    throw "TODO: reconstruct 0x24f2210";
}
// XP2 pending 0x24f2220
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f2220: ret
    */
    throw "TODO: reconstruct 0x24f2220";
}
// XP2 pending 0x24f2230
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f2230: mov    al,0x1
    0x24f2232: ret
    */
    throw "TODO: reconstruct 0x24f2230";
}
// XP2 pending 0x24f2240
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f2240: push   r15
    0x24f2242: push   r14
    0x24f2244: push   rbx
    0x24f2245: sub    rsp,0x20
    0x24f2249: mov    r14,rdx
    0x24f224c: mov    rbx,rdi
    0x24f224f: lea    r15,[rsp+0x8]
    0x24f2254: mov    rdi,r15
    0x24f2257: call   1eef320 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>::Allocator()@plt>
    0x24f225c: lea    rdi,[rsp+0x10]
    0x24f2261: mov    rsi,r15
    0x24f2264: call   1ef1540 <std::__1::shared_ptr<GameEffects::Effects::GrantYield> std::__1::shared_ptr<GameEffects::Effects::GrantYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> const&)@plt>
    0x24f2269: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f226e: test   rdi,rdi
    0x24f2271: je     24f2296
    0x24f2273: mov    rsi,r14
    0x24f2276: call   1f1cb20 <GameEffects::Effects::GrantYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f227b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f2280: mov    QWORD PTR [rbx],rax
    0x24f2283: mov    rax,QWORD PTR [rsp+0x18]
    0x24f2288: mov    QWORD PTR [rbx+0x8],rax
    0x24f228c: xorps  xmm0,xmm0
    0x24f228f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f2294: jmp    24f229c
    0x24f2296: xorps  xmm0,xmm0
    0x24f2299: movups XMMWORD PTR [rbx],xmm0
    0x24f229c: lea    rdi,[rsp+0x10]
    0x24f22a1: call   1f782d0 <std::__1::shared_ptr<GameEffects::Effects::GrantYield>::~shared_ptr()@plt>
    0x24f22a6: lea    rdi,[rsp+0x8]
    0x24f22ab: call   1eeeee0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>::~Allocator()@plt>
    0x24f22b0: mov    rax,rbx
    0x24f22b3: add    rsp,0x20
    0x24f22b7: pop    rbx
    0x24f22b8: pop    r14
    0x24f22ba: pop    r15
    0x24f22bc: ret
    0x24f22bd: mov    rbx,rax
    0x24f22c0: lea    rdi,[rsp+0x10]
    0x24f22c5: call   1f782d0 <std::__1::shared_ptr<GameEffects::Effects::GrantYield>::~shared_ptr()@plt>
    0x24f22ca: jmp    24f22cf
    0x24f22cc: mov    rbx,rax
    0x24f22cf: lea    rdi,[rsp+0x8]
    0x24f22d4: call   1eeeee0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>::~Allocator()@plt>
    0x24f22d9: mov    rdi,rbx
    0x24f22dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f2240";
}
// XP2 pending 0x24f22f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f22f0: xor    eax,eax
    0x24f22f2: cmp    QWORD PTR [rsi],0x0
    0x24f22f6: sete   al
    0x24f22f9: lea    eax,[rax+rax*4]
    0x24f22fc: ret
    */
    throw "TODO: reconstruct 0x24f22f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>
// XP2 pending 0x24f2620
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::EffectFactory() {
    /* XP2 assembly
    0x24f2620: push   r14
    0x24f2622: push   rbx
    0x24f2623: push   rax
    0x24f2624: mov    rbx,rdi
    0x24f2627: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f262c: mov    rax,QWORD PTR [rip+0x1623ffd]        # 3b16630 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>+0x902c8>
    0x24f2633: add    rax,0x10
    0x24f2637: mov    QWORD PTR [rbx],rax
    0x24f263a: lea    rdi,[rip+0x9214dc]        # 2e13b1d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x206d>
    0x24f2641: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f2646: mov    DWORD PTR [rbx+0x8],eax
    0x24f2649: add    rsp,0x8
    0x24f264d: pop    rbx
    0x24f264e: pop    r14
    0x24f2650: ret
    0x24f2651: mov    r14,rax
    0x24f2654: mov    rdi,rbx
    0x24f2657: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f265c: mov    rdi,r14
    0x24f265f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f2620";
}
// XP2 pending 0x24f2740
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::~EffectFactory() {
    /* XP2 assembly
    0x24f2740: push   rbx
    0x24f2741: mov    rbx,rdi
    0x24f2744: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f2749: mov    rdi,rbx
    0x24f274c: pop    rbx
    0x24f274d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f2740";
}
// XP2 pending 0x24f2760
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::GetTypeId() const {
    /* XP2 assembly
    0x24f2760: mov    eax,DWORD PTR [rdi+0x8]
    0x24f2763: ret
    */
    throw "TODO: reconstruct 0x24f2760";
}
// XP2 pending 0x24f2770
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::GetTypeName() const {
    /* XP2 assembly
    0x24f2770: lea    rax,[rip+0x9213a6]        # 2e13b1d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x206d>
    0x24f2777: ret
    */
    throw "TODO: reconstruct 0x24f2770";
}
// XP2 pending 0x24f2780
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f2780: ret
    */
    throw "TODO: reconstruct 0x24f2780";
}
// XP2 pending 0x24f2790
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f2790: mov    al,0x1
    0x24f2792: ret
    */
    throw "TODO: reconstruct 0x24f2790";
}
// XP2 pending 0x24f27a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f27a0: push   r15
    0x24f27a2: push   r14
    0x24f27a4: push   rbx
    0x24f27a5: sub    rsp,0x20
    0x24f27a9: mov    r14,rdx
    0x24f27ac: mov    rbx,rdi
    0x24f27af: lea    r15,[rsp+0x8]
    0x24f27b4: mov    rdi,r15
    0x24f27b7: call   1f7dcd0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::Allocator()@plt>
    0x24f27bc: lea    rdi,[rsp+0x10]
    0x24f27c1: mov    rsi,r15
    0x24f27c4: call   1f11c90 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> std::__1::shared_ptr<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> const&)@plt>
    0x24f27c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f27ce: test   rdi,rdi
    0x24f27d1: je     24f27f6
    0x24f27d3: mov    rsi,r14
    0x24f27d6: call   1e615c0 <GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f27db: mov    rax,QWORD PTR [rsp+0x10]
    0x24f27e0: mov    QWORD PTR [rbx],rax
    0x24f27e3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f27e8: mov    QWORD PTR [rbx+0x8],rax
    0x24f27ec: xorps  xmm0,xmm0
    0x24f27ef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f27f4: jmp    24f27fc
    0x24f27f6: xorps  xmm0,xmm0
    0x24f27f9: movups XMMWORD PTR [rbx],xmm0
    0x24f27fc: lea    rdi,[rsp+0x10]
    0x24f2801: call   1f7efd0 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::~shared_ptr()@plt>
    0x24f2806: lea    rdi,[rsp+0x8]
    0x24f280b: call   1ed21c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::~Allocator()@plt>
    0x24f2810: mov    rax,rbx
    0x24f2813: add    rsp,0x20
    0x24f2817: pop    rbx
    0x24f2818: pop    r14
    0x24f281a: pop    r15
    0x24f281c: ret
    0x24f281d: mov    rbx,rax
    0x24f2820: lea    rdi,[rsp+0x10]
    0x24f2825: call   1f7efd0 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::~shared_ptr()@plt>
    0x24f282a: jmp    24f282f
    0x24f282c: mov    rbx,rax
    0x24f282f: lea    rdi,[rsp+0x8]
    0x24f2834: call   1ed21c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::~Allocator()@plt>
    0x24f2839: mov    rdi,rbx
    0x24f283c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f27a0";
}
// XP2 pending 0x24f2850
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f2850: xor    eax,eax
    0x24f2852: cmp    QWORD PTR [rsi],0x0
    0x24f2856: sete   al
    0x24f2859: lea    eax,[rax+rax*4]
    0x24f285c: ret
    */
    throw "TODO: reconstruct 0x24f2850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>
// XP2 pending 0x24f2bd0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::EffectFactory() {
    /* XP2 assembly
    0x24f2bd0: push   r14
    0x24f2bd2: push   rbx
    0x24f2bd3: push   rax
    0x24f2bd4: mov    rbx,rdi
    0x24f2bd7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f2bdc: mov    rax,QWORD PTR [rip+0x162ab4d]        # 3b1d730 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>+0x97308>
    0x24f2be3: add    rax,0x10
    0x24f2be7: mov    QWORD PTR [rbx],rax
    0x24f2bea: lea    rdi,[rip+0x9a8815]        # 2e9b406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cd6>
    0x24f2bf1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f2bf6: mov    DWORD PTR [rbx+0x8],eax
    0x24f2bf9: add    rsp,0x8
    0x24f2bfd: pop    rbx
    0x24f2bfe: pop    r14
    0x24f2c00: ret
    0x24f2c01: mov    r14,rax
    0x24f2c04: mov    rdi,rbx
    0x24f2c07: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f2c0c: mov    rdi,r14
    0x24f2c0f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f2bd0";
}
// XP2 pending 0x24f2cf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::~EffectFactory() {
    /* XP2 assembly
    0x24f2cf0: push   rbx
    0x24f2cf1: mov    rbx,rdi
    0x24f2cf4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f2cf9: mov    rdi,rbx
    0x24f2cfc: pop    rbx
    0x24f2cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f2cf0";
}
// XP2 pending 0x24f2d10
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::GetTypeId() const {
    /* XP2 assembly
    0x24f2d10: mov    eax,DWORD PTR [rdi+0x8]
    0x24f2d13: ret
    */
    throw "TODO: reconstruct 0x24f2d10";
}
// XP2 pending 0x24f2d20
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::GetTypeName() const {
    /* XP2 assembly
    0x24f2d20: lea    rax,[rip+0x9a86df]        # 2e9b406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cd6>
    0x24f2d27: ret
    */
    throw "TODO: reconstruct 0x24f2d20";
}
// XP2 pending 0x24f2d30
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f2d30: ret
    */
    throw "TODO: reconstruct 0x24f2d30";
}
// XP2 pending 0x24f2d40
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f2d40: mov    al,0x1
    0x24f2d42: ret
    */
    throw "TODO: reconstruct 0x24f2d40";
}
// XP2 pending 0x24f2d50
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f2d50: push   r15
    0x24f2d52: push   r14
    0x24f2d54: push   rbx
    0x24f2d55: sub    rsp,0x20
    0x24f2d59: mov    r14,rdx
    0x24f2d5c: mov    rbx,rdi
    0x24f2d5f: lea    r15,[rsp+0x8]
    0x24f2d64: mov    rdi,r15
    0x24f2d67: call   1f42a50 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::Allocator()@plt>
    0x24f2d6c: lea    rdi,[rsp+0x10]
    0x24f2d71: mov    rsi,r15
    0x24f2d74: call   1eacbc0 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerExcessLuxuries> std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerExcessLuxuries>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> const&)@plt>
    0x24f2d79: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f2d7e: test   rdi,rdi
    0x24f2d81: je     24f2da6
    0x24f2d83: mov    rsi,r14
    0x24f2d86: call   1fa9000 <GameEffects::Effects::GrantYieldPerExcessLuxuries::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f2d8b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f2d90: mov    QWORD PTR [rbx],rax
    0x24f2d93: mov    rax,QWORD PTR [rsp+0x18]
    0x24f2d98: mov    QWORD PTR [rbx+0x8],rax
    0x24f2d9c: xorps  xmm0,xmm0
    0x24f2d9f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f2da4: jmp    24f2dac
    0x24f2da6: xorps  xmm0,xmm0
    0x24f2da9: movups XMMWORD PTR [rbx],xmm0
    0x24f2dac: lea    rdi,[rsp+0x10]
    0x24f2db1: call   1f8af30 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerExcessLuxuries>::~shared_ptr()@plt>
    0x24f2db6: lea    rdi,[rsp+0x8]
    0x24f2dbb: call   1ec48c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::~Allocator()@plt>
    0x24f2dc0: mov    rax,rbx
    0x24f2dc3: add    rsp,0x20
    0x24f2dc7: pop    rbx
    0x24f2dc8: pop    r14
    0x24f2dca: pop    r15
    0x24f2dcc: ret
    0x24f2dcd: mov    rbx,rax
    0x24f2dd0: lea    rdi,[rsp+0x10]
    0x24f2dd5: call   1f8af30 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerExcessLuxuries>::~shared_ptr()@plt>
    0x24f2dda: jmp    24f2ddf
    0x24f2ddc: mov    rbx,rax
    0x24f2ddf: lea    rdi,[rsp+0x8]
    0x24f2de4: call   1ec48c0 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::~Allocator()@plt>
    0x24f2de9: mov    rdi,rbx
    0x24f2dec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f2d50";
}
// XP2 pending 0x24f2e00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f2e00: xor    eax,eax
    0x24f2e02: cmp    QWORD PTR [rsi],0x0
    0x24f2e06: sete   al
    0x24f2e09: lea    eax,[rax+rax*4]
    0x24f2e0c: ret
    */
    throw "TODO: reconstruct 0x24f2e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>
// XP2 pending 0x24f3130
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::EffectFactory() {
    /* XP2 assembly
    0x24f3130: push   r14
    0x24f3132: push   rbx
    0x24f3133: push   rax
    0x24f3134: mov    rbx,rdi
    0x24f3137: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f313c: mov    rax,QWORD PTR [rip+0x1619e6d]        # 3b0cfb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>+0x86ac8>
    0x24f3143: add    rax,0x10
    0x24f3147: mov    QWORD PTR [rbx],rax
    0x24f314a: lea    rdi,[rip+0x9a82dc]        # 2e9b42d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cfd>
    0x24f3151: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f3156: mov    DWORD PTR [rbx+0x8],eax
    0x24f3159: add    rsp,0x8
    0x24f315d: pop    rbx
    0x24f315e: pop    r14
    0x24f3160: ret
    0x24f3161: mov    r14,rax
    0x24f3164: mov    rdi,rbx
    0x24f3167: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f316c: mov    rdi,r14
    0x24f316f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f3130";
}
// XP2 pending 0x24f3250
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24f3250: push   rbx
    0x24f3251: mov    rbx,rdi
    0x24f3254: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f3259: mov    rdi,rbx
    0x24f325c: pop    rbx
    0x24f325d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f3250";
}
// XP2 pending 0x24f3270
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24f3270: mov    eax,DWORD PTR [rdi+0x8]
    0x24f3273: ret
    */
    throw "TODO: reconstruct 0x24f3270";
}
// XP2 pending 0x24f3280
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24f3280: lea    rax,[rip+0x9a81a6]        # 2e9b42d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cfd>
    0x24f3287: ret
    */
    throw "TODO: reconstruct 0x24f3280";
}
// XP2 pending 0x24f3290
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f3290: ret
    */
    throw "TODO: reconstruct 0x24f3290";
}
// XP2 pending 0x24f32a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f32a0: mov    al,0x1
    0x24f32a2: ret
    */
    throw "TODO: reconstruct 0x24f32a0";
}
// XP2 pending 0x24f32b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f32b0: push   r15
    0x24f32b2: push   r14
    0x24f32b4: push   rbx
    0x24f32b5: sub    rsp,0x20
    0x24f32b9: mov    r14,rdx
    0x24f32bc: mov    rbx,rdi
    0x24f32bf: lea    r15,[rsp+0x8]
    0x24f32c4: mov    rdi,r15
    0x24f32c7: call   1f53430 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::Allocator()@plt>
    0x24f32cc: lea    rdi,[rsp+0x10]
    0x24f32d1: mov    rsi,r15
    0x24f32d4: call   1e82d10 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> const&)@plt>
    0x24f32d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f32de: test   rdi,rdi
    0x24f32e1: je     24f3306
    0x24f32e3: mov    rsi,r14
    0x24f32e6: call   1fab470 <GameEffects::Effects::GrantYieldPerFeatureTypeInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f32eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f32f0: mov    QWORD PTR [rbx],rax
    0x24f32f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f32f8: mov    QWORD PTR [rbx+0x8],rax
    0x24f32fc: xorps  xmm0,xmm0
    0x24f32ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f3304: jmp    24f330c
    0x24f3306: xorps  xmm0,xmm0
    0x24f3309: movups XMMWORD PTR [rbx],xmm0
    0x24f330c: lea    rdi,[rsp+0x10]
    0x24f3311: call   1e8c090 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::~shared_ptr()@plt>
    0x24f3316: lea    rdi,[rsp+0x8]
    0x24f331b: call   1e1cd70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::~Allocator()@plt>
    0x24f3320: mov    rax,rbx
    0x24f3323: add    rsp,0x20
    0x24f3327: pop    rbx
    0x24f3328: pop    r14
    0x24f332a: pop    r15
    0x24f332c: ret
    0x24f332d: mov    rbx,rax
    0x24f3330: lea    rdi,[rsp+0x10]
    0x24f3335: call   1e8c090 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::~shared_ptr()@plt>
    0x24f333a: jmp    24f333f
    0x24f333c: mov    rbx,rax
    0x24f333f: lea    rdi,[rsp+0x8]
    0x24f3344: call   1e1cd70 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::~Allocator()@plt>
    0x24f3349: mov    rdi,rbx
    0x24f334c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f32b0";
}
// XP2 pending 0x24f3360
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f3360: xor    eax,eax
    0x24f3362: cmp    QWORD PTR [rsi],0x0
    0x24f3366: sete   al
    0x24f3369: lea    eax,[rax+rax*4]
    0x24f336c: ret
    */
    throw "TODO: reconstruct 0x24f3360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>
// XP2 pending 0x24f3690
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::EffectFactory() {
    /* XP2 assembly
    0x24f3690: push   r14
    0x24f3692: push   rbx
    0x24f3693: push   rax
    0x24f3694: mov    rbx,rdi
    0x24f3697: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f369c: mov    rax,QWORD PTR [rip+0x16286cd]        # 3b1bd70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>+0x957c8>
    0x24f36a3: add    rax,0x10
    0x24f36a7: mov    QWORD PTR [rbx],rax
    0x24f36aa: lea    rdi,[rip+0x9a7da3]        # 2e9b454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d24>
    0x24f36b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f36b6: mov    DWORD PTR [rbx+0x8],eax
    0x24f36b9: add    rsp,0x8
    0x24f36bd: pop    rbx
    0x24f36be: pop    r14
    0x24f36c0: ret
    0x24f36c1: mov    r14,rax
    0x24f36c4: mov    rdi,rbx
    0x24f36c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f36cc: mov    rdi,r14
    0x24f36cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f3690";
}
// XP2 pending 0x24f37b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24f37b0: push   rbx
    0x24f37b1: mov    rbx,rdi
    0x24f37b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f37b9: mov    rdi,rbx
    0x24f37bc: pop    rbx
    0x24f37bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f37b0";
}
// XP2 pending 0x24f37d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24f37d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f37d3: ret
    */
    throw "TODO: reconstruct 0x24f37d0";
}
// XP2 pending 0x24f37e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24f37e0: lea    rax,[rip+0x9a7c6d]        # 2e9b454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d24>
    0x24f37e7: ret
    */
    throw "TODO: reconstruct 0x24f37e0";
}
// XP2 pending 0x24f37f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f37f0: ret
    */
    throw "TODO: reconstruct 0x24f37f0";
}
// XP2 pending 0x24f3800
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f3800: mov    al,0x1
    0x24f3802: ret
    */
    throw "TODO: reconstruct 0x24f3800";
}
// XP2 pending 0x24f3810
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f3810: push   r15
    0x24f3812: push   r14
    0x24f3814: push   rbx
    0x24f3815: sub    rsp,0x20
    0x24f3819: mov    r14,rdx
    0x24f381c: mov    rbx,rdi
    0x24f381f: lea    r15,[rsp+0x8]
    0x24f3824: mov    rdi,r15
    0x24f3827: call   1f17180 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::Allocator()@plt>
    0x24f382c: lea    rdi,[rsp+0x10]
    0x24f3831: mov    rsi,r15
    0x24f3834: call   1e78910 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerGreatWorkInCity> std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> const&)@plt>
    0x24f3839: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f383e: test   rdi,rdi
    0x24f3841: je     24f3866
    0x24f3843: mov    rsi,r14
    0x24f3846: call   1f805c0 <GameEffects::Effects::GrantYieldPerGreatWorkInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f384b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f3850: mov    QWORD PTR [rbx],rax
    0x24f3853: mov    rax,QWORD PTR [rsp+0x18]
    0x24f3858: mov    QWORD PTR [rbx+0x8],rax
    0x24f385c: xorps  xmm0,xmm0
    0x24f385f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f3864: jmp    24f386c
    0x24f3866: xorps  xmm0,xmm0
    0x24f3869: movups XMMWORD PTR [rbx],xmm0
    0x24f386c: lea    rdi,[rsp+0x10]
    0x24f3871: call   1ef2b60 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::~shared_ptr()@plt>
    0x24f3876: lea    rdi,[rsp+0x8]
    0x24f387b: call   1e79d80 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::~Allocator()@plt>
    0x24f3880: mov    rax,rbx
    0x24f3883: add    rsp,0x20
    0x24f3887: pop    rbx
    0x24f3888: pop    r14
    0x24f388a: pop    r15
    0x24f388c: ret
    0x24f388d: mov    rbx,rax
    0x24f3890: lea    rdi,[rsp+0x10]
    0x24f3895: call   1ef2b60 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::~shared_ptr()@plt>
    0x24f389a: jmp    24f389f
    0x24f389c: mov    rbx,rax
    0x24f389f: lea    rdi,[rsp+0x8]
    0x24f38a4: call   1e79d80 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::~Allocator()@plt>
    0x24f38a9: mov    rdi,rbx
    0x24f38ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f3810";
}
// XP2 pending 0x24f38c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f38c0: xor    eax,eax
    0x24f38c2: cmp    QWORD PTR [rsi],0x0
    0x24f38c6: sete   al
    0x24f38c9: lea    eax,[rax+rax*4]
    0x24f38cc: ret
    */
    throw "TODO: reconstruct 0x24f38c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>
// XP2 pending 0x24f3bf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::EffectFactory() {
    /* XP2 assembly
    0x24f3bf0: push   r14
    0x24f3bf2: push   rbx
    0x24f3bf3: push   rax
    0x24f3bf4: mov    rbx,rdi
    0x24f3bf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f3bfc: mov    rax,QWORD PTR [rip+0x1625115]        # 3b18d18 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>+0x926b0>
    0x24f3c03: add    rax,0x10
    0x24f3c07: mov    QWORD PTR [rbx],rax
    0x24f3c0a: lea    rdi,[rip+0x9a786d]        # 2e9b47e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d4e>
    0x24f3c11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f3c16: mov    DWORD PTR [rbx+0x8],eax
    0x24f3c19: add    rsp,0x8
    0x24f3c1d: pop    rbx
    0x24f3c1e: pop    r14
    0x24f3c20: ret
    0x24f3c21: mov    r14,rax
    0x24f3c24: mov    rdi,rbx
    0x24f3c27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f3c2c: mov    rdi,r14
    0x24f3c2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f3bf0";
}
// XP2 pending 0x24f3d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24f3d10: push   rbx
    0x24f3d11: mov    rbx,rdi
    0x24f3d14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f3d19: mov    rdi,rbx
    0x24f3d1c: pop    rbx
    0x24f3d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f3d10";
}
// XP2 pending 0x24f3d30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24f3d30: mov    eax,DWORD PTR [rdi+0x8]
    0x24f3d33: ret
    */
    throw "TODO: reconstruct 0x24f3d30";
}
// XP2 pending 0x24f3d40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24f3d40: lea    rax,[rip+0x9a7737]        # 2e9b47e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d4e>
    0x24f3d47: ret
    */
    throw "TODO: reconstruct 0x24f3d40";
}
// XP2 pending 0x24f3d50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f3d50: ret
    */
    throw "TODO: reconstruct 0x24f3d50";
}
// XP2 pending 0x24f3d60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f3d60: mov    al,0x1
    0x24f3d62: ret
    */
    throw "TODO: reconstruct 0x24f3d60";
}
// XP2 pending 0x24f3d70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f3d70: push   r15
    0x24f3d72: push   r14
    0x24f3d74: push   rbx
    0x24f3d75: sub    rsp,0x20
    0x24f3d79: mov    r14,rdx
    0x24f3d7c: mov    rbx,rdi
    0x24f3d7f: lea    r15,[rsp+0x8]
    0x24f3d84: mov    rdi,r15
    0x24f3d87: call   1f05f60 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::Allocator()@plt>
    0x24f3d8c: lea    rdi,[rsp+0x10]
    0x24f3d91: mov    rsi,r15
    0x24f3d94: call   1e58930 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerResourceTypeInCity> std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> const&)@plt>
    0x24f3d99: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f3d9e: test   rdi,rdi
    0x24f3da1: je     24f3dc6
    0x24f3da3: mov    rsi,r14
    0x24f3da6: call   1ee89c0 <GameEffects::Effects::GrantYieldPerResourceTypeInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f3dab: mov    rax,QWORD PTR [rsp+0x10]
    0x24f3db0: mov    QWORD PTR [rbx],rax
    0x24f3db3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f3db8: mov    QWORD PTR [rbx+0x8],rax
    0x24f3dbc: xorps  xmm0,xmm0
    0x24f3dbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f3dc4: jmp    24f3dcc
    0x24f3dc6: xorps  xmm0,xmm0
    0x24f3dc9: movups XMMWORD PTR [rbx],xmm0
    0x24f3dcc: lea    rdi,[rsp+0x10]
    0x24f3dd1: call   1e92e70 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::~shared_ptr()@plt>
    0x24f3dd6: lea    rdi,[rsp+0x8]
    0x24f3ddb: call   1ed8250 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::~Allocator()@plt>
    0x24f3de0: mov    rax,rbx
    0x24f3de3: add    rsp,0x20
    0x24f3de7: pop    rbx
    0x24f3de8: pop    r14
    0x24f3dea: pop    r15
    0x24f3dec: ret
    0x24f3ded: mov    rbx,rax
    0x24f3df0: lea    rdi,[rsp+0x10]
    0x24f3df5: call   1e92e70 <std::__1::shared_ptr<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::~shared_ptr()@plt>
    0x24f3dfa: jmp    24f3dff
    0x24f3dfc: mov    rbx,rax
    0x24f3dff: lea    rdi,[rsp+0x8]
    0x24f3e04: call   1ed8250 <GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::~Allocator()@plt>
    0x24f3e09: mov    rdi,rbx
    0x24f3e0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f3d70";
}
// XP2 pending 0x24f3e20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f3e20: xor    eax,eax
    0x24f3e22: cmp    QWORD PTR [rsi],0x0
    0x24f3e26: sete   al
    0x24f3e29: lea    eax,[rax+rax*4]
    0x24f3e2c: ret
    */
    throw "TODO: reconstruct 0x24f3e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>
// XP2 pending 0x24f4150
GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x24f4150: push   r14
    0x24f4152: push   rbx
    0x24f4153: push   rax
    0x24f4154: mov    rbx,rdi
    0x24f4157: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f415c: mov    rax,QWORD PTR [rip+0x161b1b5]        # 3b0f318 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>+0x88bf0>
    0x24f4163: add    rax,0x10
    0x24f4167: mov    QWORD PTR [rbx],rax
    0x24f416a: lea    rdi,[rip+0x9a733e]        # 2e9b4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d7f>
    0x24f4171: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f4176: mov    DWORD PTR [rbx+0x8],eax
    0x24f4179: add    rsp,0x8
    0x24f417d: pop    rbx
    0x24f417e: pop    r14
    0x24f4180: ret
    0x24f4181: mov    r14,rax
    0x24f4184: mov    rdi,rbx
    0x24f4187: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f418c: mov    rdi,r14
    0x24f418f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f4150";
}
// XP2 pending 0x24f4270
GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x24f4270: push   rbx
    0x24f4271: mov    rbx,rdi
    0x24f4274: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f4279: mov    rdi,rbx
    0x24f427c: pop    rbx
    0x24f427d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f4270";
}
// XP2 pending 0x24f4290
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x24f4290: mov    eax,DWORD PTR [rdi+0x8]
    0x24f4293: ret
    */
    throw "TODO: reconstruct 0x24f4290";
}
// XP2 pending 0x24f42a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x24f42a0: lea    rax,[rip+0x9a7208]        # 2e9b4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d7f>
    0x24f42a7: ret
    */
    throw "TODO: reconstruct 0x24f42a0";
}
// XP2 pending 0x24f42b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f42b0: ret
    */
    throw "TODO: reconstruct 0x24f42b0";
}
// XP2 pending 0x24f42c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f42c0: mov    al,0x1
    0x24f42c2: ret
    */
    throw "TODO: reconstruct 0x24f42c0";
}
// XP2 pending 0x24f42d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f42d0: push   r15
    0x24f42d2: push   r14
    0x24f42d4: push   rbx
    0x24f42d5: sub    rsp,0x20
    0x24f42d9: mov    r14,rdx
    0x24f42dc: mov    rbx,rdi
    0x24f42df: lea    r15,[rsp+0x8]
    0x24f42e4: mov    rdi,r15
    0x24f42e7: call   1ece6e0 <GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>::Allocator()@plt>
    0x24f42ec: lea    rdi,[rsp+0x10]
    0x24f42f1: mov    rsi,r15
    0x24f42f4: call   1e51ab0 <std::__1::shared_ptr<GameEffects::Effects::ImprovementAdjacency> std::__1::shared_ptr<GameEffects::Effects::ImprovementAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> const&)@plt>
    0x24f42f9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f42fe: test   rdi,rdi
    0x24f4301: je     24f4326
    0x24f4303: mov    rsi,r14
    0x24f4306: call   1f98190 <GameEffects::Effects::ImprovementAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f430b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f4310: mov    QWORD PTR [rbx],rax
    0x24f4313: mov    rax,QWORD PTR [rsp+0x18]
    0x24f4318: mov    QWORD PTR [rbx+0x8],rax
    0x24f431c: xorps  xmm0,xmm0
    0x24f431f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f4324: jmp    24f432c
    0x24f4326: xorps  xmm0,xmm0
    0x24f4329: movups XMMWORD PTR [rbx],xmm0
    0x24f432c: lea    rdi,[rsp+0x10]
    0x24f4331: call   1f2baf0 <std::__1::shared_ptr<GameEffects::Effects::ImprovementAdjacency>::~shared_ptr()@plt>
    0x24f4336: lea    rdi,[rsp+0x8]
    0x24f433b: call   1e828c0 <GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>::~Allocator()@plt>
    0x24f4340: mov    rax,rbx
    0x24f4343: add    rsp,0x20
    0x24f4347: pop    rbx
    0x24f4348: pop    r14
    0x24f434a: pop    r15
    0x24f434c: ret
    0x24f434d: mov    rbx,rax
    0x24f4350: lea    rdi,[rsp+0x10]
    0x24f4355: call   1f2baf0 <std::__1::shared_ptr<GameEffects::Effects::ImprovementAdjacency>::~shared_ptr()@plt>
    0x24f435a: jmp    24f435f
    0x24f435c: mov    rbx,rax
    0x24f435f: lea    rdi,[rsp+0x8]
    0x24f4364: call   1e828c0 <GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>::~Allocator()@plt>
    0x24f4369: mov    rdi,rbx
    0x24f436c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f42d0";
}
// XP2 pending 0x24f4380
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f4380: xor    eax,eax
    0x24f4382: cmp    QWORD PTR [rsi],0x0
    0x24f4386: sete   al
    0x24f4389: lea    eax,[rax+rax*4]
    0x24f438c: ret
    */
    throw "TODO: reconstruct 0x24f4380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>
// XP2 pending 0x25a1ae0
GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::EffectFactory() {
    /* XP2 assembly
    0x25a1ae0: push   r14
    0x25a1ae2: push   rbx
    0x25a1ae3: push   rax
    0x25a1ae4: mov    rbx,rdi
    0x25a1ae7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a1aec: mov    rax,QWORD PTR [rip+0x156a7fd]        # 3b0c2f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>+0x74688>
    0x25a1af3: add    rax,0x10
    0x25a1af7: mov    QWORD PTR [rbx],rax
    0x25a1afa: lea    rdi,[rip+0x8fda38]        # 2e9f539 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e09>
    0x25a1b01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a1b06: mov    DWORD PTR [rbx+0x8],eax
    0x25a1b09: add    rsp,0x8
    0x25a1b0d: pop    rbx
    0x25a1b0e: pop    r14
    0x25a1b10: ret
    0x25a1b11: mov    r14,rax
    0x25a1b14: mov    rdi,rbx
    0x25a1b17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a1b1c: mov    rdi,r14
    0x25a1b1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a1ae0";
}
// XP2 pending 0x25a1c00
GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::~EffectFactory() {
    /* XP2 assembly
    0x25a1c00: push   rbx
    0x25a1c01: mov    rbx,rdi
    0x25a1c04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a1c09: mov    rdi,rbx
    0x25a1c0c: pop    rbx
    0x25a1c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a1c00";
}
// XP2 pending 0x25a1c20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::GetTypeId() const {
    /* XP2 assembly
    0x25a1c20: mov    eax,DWORD PTR [rdi+0x8]
    0x25a1c23: ret
    */
    throw "TODO: reconstruct 0x25a1c20";
}
// XP2 pending 0x25a1c30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::GetTypeName() const {
    /* XP2 assembly
    0x25a1c30: lea    rax,[rip+0x8fd902]        # 2e9f539 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e09>
    0x25a1c37: ret
    */
    throw "TODO: reconstruct 0x25a1c30";
}
// XP2 pending 0x25a1c40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a1c40: ret
    */
    throw "TODO: reconstruct 0x25a1c40";
}
// XP2 pending 0x25a1c50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a1c50: mov    al,0x1
    0x25a1c52: ret
    */
    throw "TODO: reconstruct 0x25a1c50";
}
// XP2 pending 0x25a1c60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a1c60: push   r15
    0x25a1c62: push   r14
    0x25a1c64: push   rbx
    0x25a1c65: sub    rsp,0x20
    0x25a1c69: mov    r14,rdx
    0x25a1c6c: mov    rbx,rdi
    0x25a1c6f: lea    r15,[rsp+0x8]
    0x25a1c74: mov    rdi,r15
    0x25a1c77: call   1ee0050 <GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::Allocator()@plt>
    0x25a1c7c: lea    rdi,[rsp+0x10]
    0x25a1c81: mov    rsi,r15
    0x25a1c84: call   1ecdcc0 <std::__1::shared_ptr<GameEffects::Effects::KillEmergencyTargetSpyInCity> std::__1::shared_ptr<GameEffects::Effects::KillEmergencyTargetSpyInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> const&)@plt>
    0x25a1c89: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a1c8e: test   rdi,rdi
    0x25a1c91: je     25a1cb6
    0x25a1c93: mov    rsi,r14
    0x25a1c96: call   1f26ed0 <GameEffects::Effects::KillEmergencyTargetSpyInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a1c9b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a1ca0: mov    QWORD PTR [rbx],rax
    0x25a1ca3: mov    rax,QWORD PTR [rsp+0x18]
    0x25a1ca8: mov    QWORD PTR [rbx+0x8],rax
    0x25a1cac: xorps  xmm0,xmm0
    0x25a1caf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a1cb4: jmp    25a1cbc
    0x25a1cb6: xorps  xmm0,xmm0
    0x25a1cb9: movups XMMWORD PTR [rbx],xmm0
    0x25a1cbc: lea    rdi,[rsp+0x10]
    0x25a1cc1: call   1f97ee0 <std::__1::shared_ptr<GameEffects::Effects::KillEmergencyTargetSpyInCity>::~shared_ptr()@plt>
    0x25a1cc6: lea    rdi,[rsp+0x8]
    0x25a1ccb: call   1fa84c0 <GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::~Allocator()@plt>
    0x25a1cd0: mov    rax,rbx
    0x25a1cd3: add    rsp,0x20
    0x25a1cd7: pop    rbx
    0x25a1cd8: pop    r14
    0x25a1cda: pop    r15
    0x25a1cdc: ret
    0x25a1cdd: mov    rbx,rax
    0x25a1ce0: lea    rdi,[rsp+0x8]
    0x25a1ce5: call   1fa84c0 <GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::~Allocator()@plt>
    0x25a1cea: mov    rdi,rbx
    0x25a1ced: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a1c60";
}
// XP2 pending 0x25a1d00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::KillEmergencyTargetSpyInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a1d00: xor    eax,eax
    0x25a1d02: cmp    QWORD PTR [rsi],0x0
    0x25a1d06: sete   al
    0x25a1d09: lea    eax,[rax+rax*4]
    0x25a1d0c: ret
    */
    throw "TODO: reconstruct 0x25a1d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>
// XP2 pending 0x24f4720
GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::EffectFactory() {
    /* XP2 assembly
    0x24f4720: push   r14
    0x24f4722: push   rbx
    0x24f4723: push   rax
    0x24f4724: mov    rbx,rdi
    0x24f4727: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f472c: mov    rax,QWORD PTR [rip+0x16176bd]        # 3b0bdf0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>+0x85608>
    0x24f4733: add    rax,0x10
    0x24f4737: mov    QWORD PTR [rbx],rax
    0x24f473a: lea    rdi,[rip+0x9a6d99]        # 2e9b4da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5daa>
    0x24f4741: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f4746: mov    DWORD PTR [rbx+0x8],eax
    0x24f4749: add    rsp,0x8
    0x24f474d: pop    rbx
    0x24f474e: pop    r14
    0x24f4750: ret
    0x24f4751: mov    r14,rax
    0x24f4754: mov    rdi,rbx
    0x24f4757: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f475c: mov    rdi,r14
    0x24f475f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f4720";
}
// XP2 pending 0x24f4840
GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::~EffectFactory() {
    /* XP2 assembly
    0x24f4840: push   rbx
    0x24f4841: mov    rbx,rdi
    0x24f4844: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f4849: mov    rdi,rbx
    0x24f484c: pop    rbx
    0x24f484d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f4840";
}
// XP2 pending 0x24f4860
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::GetTypeId() const {
    /* XP2 assembly
    0x24f4860: mov    eax,DWORD PTR [rdi+0x8]
    0x24f4863: ret
    */
    throw "TODO: reconstruct 0x24f4860";
}
// XP2 pending 0x24f4870
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::GetTypeName() const {
    /* XP2 assembly
    0x24f4870: lea    rax,[rip+0x9a6c63]        # 2e9b4da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5daa>
    0x24f4877: ret
    */
    throw "TODO: reconstruct 0x24f4870";
}
// XP2 pending 0x24f4880
void GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f4880: ret
    */
    throw "TODO: reconstruct 0x24f4880";
}
// XP2 pending 0x24f4890
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f4890: mov    al,0x1
    0x24f4892: ret
    */
    throw "TODO: reconstruct 0x24f4890";
}
// XP2 pending 0x24f48a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f48a0: push   r15
    0x24f48a2: push   r14
    0x24f48a4: push   rbx
    0x24f48a5: sub    rsp,0x20
    0x24f48a9: mov    r14,rdx
    0x24f48ac: mov    r15,rdi
    0x24f48af: lea    rbx,[rsp+0x8]
    0x24f48b4: mov    rdi,rbx
    0x24f48b7: call   1e76380 <GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::Allocator()@plt>
    0x24f48bc: lea    rdi,[rsp+0x10]
    0x24f48c1: mov    rsi,rbx
    0x24f48c4: call   1e98620 <std::__1::shared_ptr<GameEffects::Effects::MapRemoveCliffsInDirection> std::__1::shared_ptr<GameEffects::Effects::MapRemoveCliffsInDirection>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>>(GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> const&)@plt>
    0x24f48c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f48ce: test   rdi,rdi
    0x24f48d1: je     24f48fa
    0x24f48d3: mov    rax,QWORD PTR [rdi]
    0x24f48d6: mov    rsi,r14
    0x24f48d9: call   QWORD PTR [rax]
    0x24f48db: test   al,al
    0x24f48dd: je     24f48fa
    0x24f48df: mov    rax,QWORD PTR [rsp+0x10]
    0x24f48e4: mov    QWORD PTR [r15],rax
    0x24f48e7: mov    rax,QWORD PTR [rsp+0x18]
    0x24f48ec: mov    QWORD PTR [r15+0x8],rax
    0x24f48f0: xorps  xmm0,xmm0
    0x24f48f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f48f8: jmp    24f4901
    0x24f48fa: xorps  xmm0,xmm0
    0x24f48fd: movups XMMWORD PTR [r15],xmm0
    0x24f4901: lea    rdi,[rsp+0x10]
    0x24f4906: call   1f4e890 <std::__1::shared_ptr<GameEffects::Effects::MapRemoveCliffsInDirection>::~shared_ptr()@plt>
    0x24f490b: lea    rdi,[rsp+0x8]
    0x24f4910: call   1f9e7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::~Allocator()@plt>
    0x24f4915: mov    rax,r15
    0x24f4918: add    rsp,0x20
    0x24f491c: pop    rbx
    0x24f491d: pop    r14
    0x24f491f: pop    r15
    0x24f4921: ret
    0x24f4922: mov    rbx,rax
    0x24f4925: lea    rdi,[rsp+0x10]
    0x24f492a: call   1f4e890 <std::__1::shared_ptr<GameEffects::Effects::MapRemoveCliffsInDirection>::~shared_ptr()@plt>
    0x24f492f: jmp    24f4934
    0x24f4931: mov    rbx,rax
    0x24f4934: lea    rdi,[rsp+0x8]
    0x24f4939: call   1f9e7c0 <GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::~Allocator()@plt>
    0x24f493e: mov    rdi,rbx
    0x24f4941: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f48a0";
}
// XP2 pending 0x24f4950
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f4950: xor    eax,eax
    0x24f4952: cmp    QWORD PTR [rsi],0x0
    0x24f4956: sete   al
    0x24f4959: lea    eax,[rax+rax*4]
    0x24f495c: ret
    */
    throw "TODO: reconstruct 0x24f4950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>
// XP2 pending 0x24f4c80
GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::EffectFactory() {
    /* XP2 assembly
    0x24f4c80: push   r14
    0x24f4c82: push   rbx
    0x24f4c83: push   rax
    0x24f4c84: mov    rbx,rdi
    0x24f4c87: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f4c8c: mov    rax,QWORD PTR [rip+0x161c8dd]        # 3b11570 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>+0x8acc8>
    0x24f4c93: add    rax,0x10
    0x24f4c97: mov    QWORD PTR [rbx],rax
    0x24f4c9a: lea    rdi,[rip+0x9a685f]        # 2e9b500 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5dd0>
    0x24f4ca1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f4ca6: mov    DWORD PTR [rbx+0x8],eax
    0x24f4ca9: add    rsp,0x8
    0x24f4cad: pop    rbx
    0x24f4cae: pop    r14
    0x24f4cb0: ret
    0x24f4cb1: mov    r14,rax
    0x24f4cb4: mov    rdi,rbx
    0x24f4cb7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f4cbc: mov    rdi,r14
    0x24f4cbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f4c80";
}
// XP2 pending 0x24f4da0
GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::~EffectFactory() {
    /* XP2 assembly
    0x24f4da0: push   rbx
    0x24f4da1: mov    rbx,rdi
    0x24f4da4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f4da9: mov    rdi,rbx
    0x24f4dac: pop    rbx
    0x24f4dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f4da0";
}
// XP2 pending 0x24f4dc0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::GetTypeId() const {
    /* XP2 assembly
    0x24f4dc0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f4dc3: ret
    */
    throw "TODO: reconstruct 0x24f4dc0";
}
// XP2 pending 0x24f4dd0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::GetTypeName() const {
    /* XP2 assembly
    0x24f4dd0: lea    rax,[rip+0x9a6729]        # 2e9b500 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5dd0>
    0x24f4dd7: ret
    */
    throw "TODO: reconstruct 0x24f4dd0";
}
// XP2 pending 0x24f4de0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f4de0: mov    rdi,rsi
    0x24f4de3: jmp    1e91100 <GameEffects::Effects::NaturalWonderRelic::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f4de0";
}
// XP2 pending 0x24f4df0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f4df0: mov    al,0x1
    0x24f4df2: ret
    */
    throw "TODO: reconstruct 0x24f4df0";
}
// XP2 pending 0x24f4e00
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f4e00: push   r15
    0x24f4e02: push   r14
    0x24f4e04: push   rbx
    0x24f4e05: sub    rsp,0x20
    0x24f4e09: mov    r14,rdx
    0x24f4e0c: mov    rbx,rdi
    0x24f4e0f: lea    r15,[rsp+0x8]
    0x24f4e14: mov    rdi,r15
    0x24f4e17: call   1e38300 <GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>::Allocator()@plt>
    0x24f4e1c: lea    rdi,[rsp+0x10]
    0x24f4e21: mov    rsi,r15
    0x24f4e24: call   1e60580 <std::__1::shared_ptr<GameEffects::Effects::NaturalWonderRelic> std::__1::shared_ptr<GameEffects::Effects::NaturalWonderRelic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>>(GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> const&)@plt>
    0x24f4e29: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f4e2e: test   rdi,rdi
    0x24f4e31: je     24f4e56
    0x24f4e33: mov    rsi,r14
    0x24f4e36: call   1ed4fa0 <GameEffects::Effects::NaturalWonderRelic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f4e3b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f4e40: mov    QWORD PTR [rbx],rax
    0x24f4e43: mov    rax,QWORD PTR [rsp+0x18]
    0x24f4e48: mov    QWORD PTR [rbx+0x8],rax
    0x24f4e4c: xorps  xmm0,xmm0
    0x24f4e4f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f4e54: jmp    24f4e5c
    0x24f4e56: xorps  xmm0,xmm0
    0x24f4e59: movups XMMWORD PTR [rbx],xmm0
    0x24f4e5c: lea    rdi,[rsp+0x10]
    0x24f4e61: call   1f94b30 <std::__1::shared_ptr<GameEffects::Effects::NaturalWonderRelic>::~shared_ptr()@plt>
    0x24f4e66: lea    rdi,[rsp+0x8]
    0x24f4e6b: call   1e84580 <GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>::~Allocator()@plt>
    0x24f4e70: mov    rax,rbx
    0x24f4e73: add    rsp,0x20
    0x24f4e77: pop    rbx
    0x24f4e78: pop    r14
    0x24f4e7a: pop    r15
    0x24f4e7c: ret
    0x24f4e7d: mov    rbx,rax
    0x24f4e80: lea    rdi,[rsp+0x10]
    0x24f4e85: call   1f94b30 <std::__1::shared_ptr<GameEffects::Effects::NaturalWonderRelic>::~shared_ptr()@plt>
    0x24f4e8a: jmp    24f4e8f
    0x24f4e8c: mov    rbx,rax
    0x24f4e8f: lea    rdi,[rsp+0x8]
    0x24f4e94: call   1e84580 <GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>::~Allocator()@plt>
    0x24f4e99: mov    rdi,rbx
    0x24f4e9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f4e00";
}
// XP2 pending 0x24f4eb0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::NaturalWonderRelic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f4eb0: xor    eax,eax
    0x24f4eb2: cmp    QWORD PTR [rsi],0x0
    0x24f4eb6: sete   al
    0x24f4eb9: lea    eax,[rax+rax*4]
    0x24f4ebc: ret
    */
    throw "TODO: reconstruct 0x24f4eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>
// XP2 pending 0x261fce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::EffectFactory() {
    /* XP2 assembly
    0x261fce0: push   r14
    0x261fce2: push   rbx
    0x261fce3: push   rax
    0x261fce4: mov    rbx,rdi
    0x261fce7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x261fcec: mov    rax,QWORD PTR [rip+0x14f5cbd]        # 3b159b0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>+0x6fe78>
    0x261fcf3: add    rax,0x10
    0x261fcf7: mov    QWORD PTR [rbx],rax
    0x261fcfa: lea    rdi,[rip+0x88485e]        # 2ea455f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee2f>
    0x261fd01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x261fd06: mov    DWORD PTR [rbx+0x8],eax
    0x261fd09: add    rsp,0x8
    0x261fd0d: pop    rbx
    0x261fd0e: pop    r14
    0x261fd10: ret
    0x261fd11: mov    r14,rax
    0x261fd14: mov    rdi,rbx
    0x261fd17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261fd1c: mov    rdi,r14
    0x261fd1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261fce0";
}
// XP2 pending 0x261fe00
GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::~EffectFactory() {
    /* XP2 assembly
    0x261fe00: push   rbx
    0x261fe01: mov    rbx,rdi
    0x261fe04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x261fe09: mov    rdi,rbx
    0x261fe0c: pop    rbx
    0x261fe0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x261fe00";
}
// XP2 pending 0x261fe20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::GetTypeId() const {
    /* XP2 assembly
    0x261fe20: mov    eax,DWORD PTR [rdi+0x8]
    0x261fe23: ret
    */
    throw "TODO: reconstruct 0x261fe20";
}
// XP2 pending 0x261fe30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::GetTypeName() const {
    /* XP2 assembly
    0x261fe30: lea    rax,[rip+0x884728]        # 2ea455f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee2f>
    0x261fe37: ret
    */
    throw "TODO: reconstruct 0x261fe30";
}
// XP2 pending 0x261fe40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x261fe40: ret
    */
    throw "TODO: reconstruct 0x261fe40";
}
// XP2 pending 0x261fe50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x261fe50: mov    al,0x1
    0x261fe52: ret
    */
    throw "TODO: reconstruct 0x261fe50";
}
// XP2 pending 0x261fe60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x261fe60: push   r15
    0x261fe62: push   r14
    0x261fe64: push   rbx
    0x261fe65: sub    rsp,0x20
    0x261fe69: mov    r14,rdx
    0x261fe6c: mov    rbx,rdi
    0x261fe6f: lea    r15,[rsp+0x8]
    0x261fe74: mov    rdi,r15
    0x261fe77: call   1edd620 <GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>::Allocator()@plt>
    0x261fe7c: lea    rdi,[rsp+0x10]
    0x261fe81: mov    rsi,r15
    0x261fe84: call   1e8cd80 <std::__1::shared_ptr<GameEffects::Effects::NoCultureBorderExpansion> std::__1::shared_ptr<GameEffects::Effects::NoCultureBorderExpansion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>>(GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> const&)@plt>
    0x261fe89: cmp    QWORD PTR [rsp+0x10],0x0
    0x261fe8f: je     261feb4
    0x261fe91: mov    rsi,r14
    0x261fe94: call   1ea6f50 <GameEffects::Effects::NoCultureBorderExpansion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x261fe99: mov    rax,QWORD PTR [rsp+0x10]
    0x261fe9e: mov    QWORD PTR [rbx],rax
    0x261fea1: mov    rax,QWORD PTR [rsp+0x18]
    0x261fea6: mov    QWORD PTR [rbx+0x8],rax
    0x261feaa: xorps  xmm0,xmm0
    0x261fead: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x261feb2: jmp    261feba
    0x261feb4: xorps  xmm0,xmm0
    0x261feb7: movups XMMWORD PTR [rbx],xmm0
    0x261feba: lea    rdi,[rsp+0x10]
    0x261febf: call   1e21800 <std::__1::shared_ptr<GameEffects::Effects::NoCultureBorderExpansion>::~shared_ptr()@plt>
    0x261fec4: lea    rdi,[rsp+0x8]
    0x261fec9: call   1eec220 <GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>::~Allocator()@plt>
    0x261fece: mov    rax,rbx
    0x261fed1: add    rsp,0x20
    0x261fed5: pop    rbx
    0x261fed6: pop    r14
    0x261fed8: pop    r15
    0x261feda: ret
    0x261fedb: mov    rbx,rax
    0x261fede: lea    rdi,[rsp+0x10]
    0x261fee3: call   1e21800 <std::__1::shared_ptr<GameEffects::Effects::NoCultureBorderExpansion>::~shared_ptr()@plt>
    0x261fee8: jmp    261feed
    0x261feea: mov    rbx,rax
    0x261feed: lea    rdi,[rsp+0x8]
    0x261fef2: call   1eec220 <GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>::~Allocator()@plt>
    0x261fef7: mov    rdi,rbx
    0x261fefa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x261fe60";
}
// XP2 pending 0x261ff00
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x261ff00: xor    eax,eax
    0x261ff02: cmp    QWORD PTR [rsi],0x0
    0x261ff06: sete   al
    0x261ff09: lea    eax,[rax+rax*4]
    0x261ff0c: ret
    */
    throw "TODO: reconstruct 0x261ff00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>
// XP2 pending 0x24f51e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::EffectFactory() {
    /* XP2 assembly
    0x24f51e0: push   r14
    0x24f51e2: push   rbx
    0x24f51e3: push   rax
    0x24f51e4: mov    rbx,rdi
    0x24f51e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f51ec: mov    rax,QWORD PTR [rip+0x162c3b5]        # 3b215a8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>+0x9ac40>
    0x24f51f3: add    rax,0x10
    0x24f51f7: mov    QWORD PTR [rbx],rax
    0x24f51fa: lea    rdi,[rip+0x9a6322]        # 2e9b523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5df3>
    0x24f5201: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f5206: mov    DWORD PTR [rbx+0x8],eax
    0x24f5209: add    rsp,0x8
    0x24f520d: pop    rbx
    0x24f520e: pop    r14
    0x24f5210: ret
    0x24f5211: mov    r14,rax
    0x24f5214: mov    rdi,rbx
    0x24f5217: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f521c: mov    rdi,r14
    0x24f521f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f51e0";
}
// XP2 pending 0x24f5300
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::~EffectFactory() {
    /* XP2 assembly
    0x24f5300: push   rbx
    0x24f5301: mov    rbx,rdi
    0x24f5304: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f5309: mov    rdi,rbx
    0x24f530c: pop    rbx
    0x24f530d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f5300";
}
// XP2 pending 0x24f5320
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::GetTypeId() const {
    /* XP2 assembly
    0x24f5320: mov    eax,DWORD PTR [rdi+0x8]
    0x24f5323: ret
    */
    throw "TODO: reconstruct 0x24f5320";
}
// XP2 pending 0x24f5330
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::GetTypeName() const {
    /* XP2 assembly
    0x24f5330: lea    rax,[rip+0x9a61ec]        # 2e9b523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5df3>
    0x24f5337: ret
    */
    throw "TODO: reconstruct 0x24f5330";
}
// XP2 pending 0x24f5340
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f5340: ret
    */
    throw "TODO: reconstruct 0x24f5340";
}
// XP2 pending 0x24f5350
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f5350: mov    al,0x1
    0x24f5352: ret
    */
    throw "TODO: reconstruct 0x24f5350";
}
// XP2 pending 0x24f5360
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f5360: push   r15
    0x24f5362: push   r14
    0x24f5364: push   rbx
    0x24f5365: sub    rsp,0x20
    0x24f5369: mov    r14,rdx
    0x24f536c: mov    rbx,rdi
    0x24f536f: lea    r15,[rsp+0x8]
    0x24f5374: mov    rdi,r15
    0x24f5377: call   1ef1690 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::Allocator()@plt>
    0x24f537c: lea    rdi,[rsp+0x10]
    0x24f5381: mov    rsi,r15
    0x24f5384: call   1fa2660 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> const&)@plt>
    0x24f5389: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f538e: test   rdi,rdi
    0x24f5391: je     24f53b6
    0x24f5393: mov    rsi,r14
    0x24f5396: call   1ee5ae0 <GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f539b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f53a0: mov    QWORD PTR [rbx],rax
    0x24f53a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f53a8: mov    QWORD PTR [rbx+0x8],rax
    0x24f53ac: xorps  xmm0,xmm0
    0x24f53af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f53b4: jmp    24f53bc
    0x24f53b6: xorps  xmm0,xmm0
    0x24f53b9: movups XMMWORD PTR [rbx],xmm0
    0x24f53bc: lea    rdi,[rsp+0x10]
    0x24f53c1: call   1e484a0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::~shared_ptr()@plt>
    0x24f53c6: lea    rdi,[rsp+0x8]
    0x24f53cb: call   1f335c0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::~Allocator()@plt>
    0x24f53d0: mov    rax,rbx
    0x24f53d3: add    rsp,0x20
    0x24f53d7: pop    rbx
    0x24f53d8: pop    r14
    0x24f53da: pop    r15
    0x24f53dc: ret
    0x24f53dd: mov    rbx,rax
    0x24f53e0: lea    rdi,[rsp+0x10]
    0x24f53e5: call   1e484a0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::~shared_ptr()@plt>
    0x24f53ea: jmp    24f53ef
    0x24f53ec: mov    rbx,rax
    0x24f53ef: lea    rdi,[rsp+0x8]
    0x24f53f4: call   1f335c0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::~Allocator()@plt>
    0x24f53f9: mov    rdi,rbx
    0x24f53fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f5360";
}
// XP2 pending 0x24f5410
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f5410: xor    eax,eax
    0x24f5412: cmp    QWORD PTR [rsi],0x0
    0x24f5416: sete   al
    0x24f5419: lea    eax,[rax+rax*4]
    0x24f541c: ret
    */
    throw "TODO: reconstruct 0x24f5410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>
// XP2 pending 0x2620230
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::EffectFactory() {
    /* XP2 assembly
    0x2620230: push   r14
    0x2620232: push   rbx
    0x2620233: push   rax
    0x2620234: mov    rbx,rdi
    0x2620237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x262023c: mov    rax,QWORD PTR [rip+0x14f23d5]        # 3b12618 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>+0x6ca20>
    0x2620243: add    rax,0x10
    0x2620247: mov    QWORD PTR [rbx],rax
    0x262024a: lea    rdi,[rip+0x88433d]        # 2ea458e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee5e>
    0x2620251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2620256: mov    DWORD PTR [rbx+0x8],eax
    0x2620259: add    rsp,0x8
    0x262025d: pop    rbx
    0x262025e: pop    r14
    0x2620260: ret
    0x2620261: mov    r14,rax
    0x2620264: mov    rdi,rbx
    0x2620267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x262026c: mov    rdi,r14
    0x262026f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2620230";
}
// XP2 pending 0x2620350
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::~EffectFactory() {
    /* XP2 assembly
    0x2620350: push   rbx
    0x2620351: mov    rbx,rdi
    0x2620354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2620359: mov    rdi,rbx
    0x262035c: pop    rbx
    0x262035d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2620350";
}
// XP2 pending 0x2620370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::GetTypeId() const {
    /* XP2 assembly
    0x2620370: mov    eax,DWORD PTR [rdi+0x8]
    0x2620373: ret
    */
    throw "TODO: reconstruct 0x2620370";
}
// XP2 pending 0x2620380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::GetTypeName() const {
    /* XP2 assembly
    0x2620380: lea    rax,[rip+0x884207]        # 2ea458e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee5e>
    0x2620387: ret
    */
    throw "TODO: reconstruct 0x2620380";
}
// XP2 pending 0x2620390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2620390: ret
    */
    throw "TODO: reconstruct 0x2620390";
}
// XP2 pending 0x26203a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::GetSupportsRemove() const {
    /* XP2 assembly
    0x26203a0: mov    al,0x1
    0x26203a2: ret
    */
    throw "TODO: reconstruct 0x26203a0";
}
// XP2 pending 0x26203b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x26203b0: push   r15
    0x26203b2: push   r14
    0x26203b4: push   rbx
    0x26203b5: sub    rsp,0x20
    0x26203b9: mov    r14,rdx
    0x26203bc: mov    rbx,rdi
    0x26203bf: lea    r15,[rsp+0x8]
    0x26203c4: mov    rdi,r15
    0x26203c7: call   1f65d20 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::Allocator()@plt>
    0x26203cc: lea    rdi,[rsp+0x10]
    0x26203d1: mov    rsi,r15
    0x26203d4: call   1e88770 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromDelegations> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> const&)@plt>
    0x26203d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x26203de: test   rdi,rdi
    0x26203e1: je     2620406
    0x26203e3: mov    rsi,r14
    0x26203e6: call   1fa62e0 <GameEffects::Effects::PlayerAdjustFavorFromDelegations::Initialize(GameEffects::EffectParameters const&)@plt>
    0x26203eb: mov    rax,QWORD PTR [rsp+0x10]
    0x26203f0: mov    QWORD PTR [rbx],rax
    0x26203f3: mov    rax,QWORD PTR [rsp+0x18]
    0x26203f8: mov    QWORD PTR [rbx+0x8],rax
    0x26203fc: xorps  xmm0,xmm0
    0x26203ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2620404: jmp    262040c
    0x2620406: xorps  xmm0,xmm0
    0x2620409: movups XMMWORD PTR [rbx],xmm0
    0x262040c: lea    rdi,[rsp+0x10]
    0x2620411: call   1f5cfa0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::~shared_ptr()@plt>
    0x2620416: lea    rdi,[rsp+0x8]
    0x262041b: call   1f12f20 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::~Allocator()@plt>
    0x2620420: mov    rax,rbx
    0x2620423: add    rsp,0x20
    0x2620427: pop    rbx
    0x2620428: pop    r14
    0x262042a: pop    r15
    0x262042c: ret
    0x262042d: mov    rbx,rax
    0x2620430: lea    rdi,[rsp+0x10]
    0x2620435: call   1f5cfa0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::~shared_ptr()@plt>
    0x262043a: jmp    262043f
    0x262043c: mov    rbx,rax
    0x262043f: lea    rdi,[rsp+0x8]
    0x2620444: call   1f12f20 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::~Allocator()@plt>
    0x2620449: mov    rdi,rbx
    0x262044c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26203b0";
}
// XP2 pending 0x2620460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2620460: xor    eax,eax
    0x2620462: cmp    QWORD PTR [rsi],0x0
    0x2620466: sete   al
    0x2620469: lea    eax,[rax+rax*4]
    0x262046c: ret
    */
    throw "TODO: reconstruct 0x2620460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>
// XP2 pending 0x2620790
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::EffectFactory() {
    /* XP2 assembly
    0x2620790: push   r14
    0x2620792: push   rbx
    0x2620793: push   rax
    0x2620794: mov    rbx,rdi
    0x2620797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x262079c: mov    rax,QWORD PTR [rip+0x14ed2fd]        # 3b0daa0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>+0x67de8>
    0x26207a3: add    rax,0x10
    0x26207a7: mov    QWORD PTR [rbx],rax
    0x26207aa: lea    rdi,[rip+0x883e09]        # 2ea45ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee8a>
    0x26207b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26207b6: mov    DWORD PTR [rbx+0x8],eax
    0x26207b9: add    rsp,0x8
    0x26207bd: pop    rbx
    0x26207be: pop    r14
    0x26207c0: ret
    0x26207c1: mov    r14,rax
    0x26207c4: mov    rdi,rbx
    0x26207c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26207cc: mov    rdi,r14
    0x26207cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2620790";
}
// XP2 pending 0x26208b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::~EffectFactory() {
    /* XP2 assembly
    0x26208b0: push   rbx
    0x26208b1: mov    rbx,rdi
    0x26208b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26208b9: mov    rdi,rbx
    0x26208bc: pop    rbx
    0x26208bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26208b0";
}
// XP2 pending 0x26208d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::GetTypeId() const {
    /* XP2 assembly
    0x26208d0: mov    eax,DWORD PTR [rdi+0x8]
    0x26208d3: ret
    */
    throw "TODO: reconstruct 0x26208d0";
}
// XP2 pending 0x26208e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::GetTypeName() const {
    /* XP2 assembly
    0x26208e0: lea    rax,[rip+0x883cd3]        # 2ea45ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xee8a>
    0x26208e7: ret
    */
    throw "TODO: reconstruct 0x26208e0";
}
// XP2 pending 0x26208f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x26208f0: ret
    */
    throw "TODO: reconstruct 0x26208f0";
}
// XP2 pending 0x2620900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2620900: mov    al,0x1
    0x2620902: ret
    */
    throw "TODO: reconstruct 0x2620900";
}
// XP2 pending 0x2620910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2620910: push   r15
    0x2620912: push   r14
    0x2620914: push   rbx
    0x2620915: sub    rsp,0x20
    0x2620919: mov    r14,rdx
    0x262091c: mov    rbx,rdi
    0x262091f: lea    r15,[rsp+0x8]
    0x2620924: mov    rdi,r15
    0x2620927: call   1f99b50 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::Allocator()@plt>
    0x262092c: lea    rdi,[rsp+0x10]
    0x2620931: mov    rsi,r15
    0x2620934: call   1e28290 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> const&)@plt>
    0x2620939: mov    rdi,QWORD PTR [rsp+0x10]
    0x262093e: test   rdi,rdi
    0x2620941: je     2620966
    0x2620943: mov    rsi,r14
    0x2620946: call   1e170b0 <GameEffects::Effects::PlayerAdjustFavorFromEmbassies::Initialize(GameEffects::EffectParameters const&)@plt>
    0x262094b: mov    rax,QWORD PTR [rsp+0x10]
    0x2620950: mov    QWORD PTR [rbx],rax
    0x2620953: mov    rax,QWORD PTR [rsp+0x18]
    0x2620958: mov    QWORD PTR [rbx+0x8],rax
    0x262095c: xorps  xmm0,xmm0
    0x262095f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2620964: jmp    262096c
    0x2620966: xorps  xmm0,xmm0
    0x2620969: movups XMMWORD PTR [rbx],xmm0
    0x262096c: lea    rdi,[rsp+0x10]
    0x2620971: call   1e40ec0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::~shared_ptr()@plt>
    0x2620976: lea    rdi,[rsp+0x8]
    0x262097b: call   1e6dae0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::~Allocator()@plt>
    0x2620980: mov    rax,rbx
    0x2620983: add    rsp,0x20
    0x2620987: pop    rbx
    0x2620988: pop    r14
    0x262098a: pop    r15
    0x262098c: ret
    0x262098d: mov    rbx,rax
    0x2620990: lea    rdi,[rsp+0x10]
    0x2620995: call   1e40ec0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::~shared_ptr()@plt>
    0x262099a: jmp    262099f
    0x262099c: mov    rbx,rax
    0x262099f: lea    rdi,[rsp+0x8]
    0x26209a4: call   1e6dae0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::~Allocator()@plt>
    0x26209a9: mov    rdi,rbx
    0x26209ac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2620910";
}
// XP2 pending 0x26209c0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26209c0: xor    eax,eax
    0x26209c2: cmp    QWORD PTR [rsi],0x0
    0x26209c6: sete   al
    0x26209c9: lea    eax,[rax+rax*4]
    0x26209cc: ret
    */
    throw "TODO: reconstruct 0x26209c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>
// XP2 pending 0x24f5740
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::EffectFactory() {
    /* XP2 assembly
    0x24f5740: push   r14
    0x24f5742: push   rbx
    0x24f5743: push   rax
    0x24f5744: mov    rbx,rdi
    0x24f5747: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f574c: mov    rax,QWORD PTR [rip+0x162977d]        # 3b1eed0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>+0x984a8>
    0x24f5753: add    rax,0x10
    0x24f5757: mov    QWORD PTR [rbx],rax
    0x24f575a: lea    rdi,[rip+0x9a5df3]        # 2e9b554 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e24>
    0x24f5761: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f5766: mov    DWORD PTR [rbx+0x8],eax
    0x24f5769: add    rsp,0x8
    0x24f576d: pop    rbx
    0x24f576e: pop    r14
    0x24f5770: ret
    0x24f5771: mov    r14,rax
    0x24f5774: mov    rdi,rbx
    0x24f5777: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f577c: mov    rdi,r14
    0x24f577f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f5740";
}
// XP2 pending 0x24f5860
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::~EffectFactory() {
    /* XP2 assembly
    0x24f5860: push   rbx
    0x24f5861: mov    rbx,rdi
    0x24f5864: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f5869: mov    rdi,rbx
    0x24f586c: pop    rbx
    0x24f586d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f5860";
}
// XP2 pending 0x24f5880
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x24f5880: mov    eax,DWORD PTR [rdi+0x8]
    0x24f5883: ret
    */
    throw "TODO: reconstruct 0x24f5880";
}
// XP2 pending 0x24f5890
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x24f5890: lea    rax,[rip+0x9a5cbd]        # 2e9b554 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e24>
    0x24f5897: ret
    */
    throw "TODO: reconstruct 0x24f5890";
}
// XP2 pending 0x24f58a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f58a0: mov    rdi,rsi
    0x24f58a3: jmp    1ef4cc0 <GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f58a0";
}
// XP2 pending 0x24f58b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f58b0: mov    al,0x1
    0x24f58b2: ret
    */
    throw "TODO: reconstruct 0x24f58b0";
}
// XP2 pending 0x24f58c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f58c0: push   r15
    0x24f58c2: push   r14
    0x24f58c4: push   rbx
    0x24f58c5: sub    rsp,0x20
    0x24f58c9: mov    r14,rdx
    0x24f58cc: mov    rbx,rdi
    0x24f58cf: lea    r15,[rsp+0x8]
    0x24f58d4: mov    rdi,r15
    0x24f58d7: call   1e6e900 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::Allocator()@plt>
    0x24f58dc: lea    rdi,[rsp+0x10]
    0x24f58e1: mov    rsi,r15
    0x24f58e4: call   1e7ce90 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> const&)@plt>
    0x24f58e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f58ee: test   rdi,rdi
    0x24f58f1: je     24f5916
    0x24f58f3: mov    rsi,r14
    0x24f58f6: call   1f68e70 <GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f58fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f5900: mov    QWORD PTR [rbx],rax
    0x24f5903: mov    rax,QWORD PTR [rsp+0x18]
    0x24f5908: mov    QWORD PTR [rbx+0x8],rax
    0x24f590c: xorps  xmm0,xmm0
    0x24f590f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f5914: jmp    24f591c
    0x24f5916: xorps  xmm0,xmm0
    0x24f5919: movups XMMWORD PTR [rbx],xmm0
    0x24f591c: lea    rdi,[rsp+0x10]
    0x24f5921: call   1e406a0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::~shared_ptr()@plt>
    0x24f5926: lea    rdi,[rsp+0x8]
    0x24f592b: call   1f96340 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::~Allocator()@plt>
    0x24f5930: mov    rax,rbx
    0x24f5933: add    rsp,0x20
    0x24f5937: pop    rbx
    0x24f5938: pop    r14
    0x24f593a: pop    r15
    0x24f593c: ret
    0x24f593d: mov    rbx,rax
    0x24f5940: lea    rdi,[rsp+0x10]
    0x24f5945: call   1e406a0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::~shared_ptr()@plt>
    0x24f594a: jmp    24f594f
    0x24f594c: mov    rbx,rax
    0x24f594f: lea    rdi,[rsp+0x8]
    0x24f5954: call   1f96340 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::~Allocator()@plt>
    0x24f5959: mov    rdi,rbx
    0x24f595c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f58c0";
}
// XP2 pending 0x24f5970
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f5970: xor    eax,eax
    0x24f5972: cmp    QWORD PTR [rsi],0x0
    0x24f5976: sete   al
    0x24f5979: lea    eax,[rax+rax*4]
    0x24f597c: ret
    */
    throw "TODO: reconstruct 0x24f5970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>
// XP2 pending 0x24f5ca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::EffectFactory() {
    /* XP2 assembly
    0x24f5ca0: push   r14
    0x24f5ca2: push   rbx
    0x24f5ca3: push   rax
    0x24f5ca4: mov    rbx,rdi
    0x24f5ca7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f5cac: mov    rax,QWORD PTR [rip+0x1625215]        # 3b1aec8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>+0x943e0>
    0x24f5cb3: add    rax,0x10
    0x24f5cb7: mov    QWORD PTR [rbx],rax
    0x24f5cba: lea    rdi,[rip+0x9a58d0]        # 2e9b591 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e61>
    0x24f5cc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f5cc6: mov    DWORD PTR [rbx+0x8],eax
    0x24f5cc9: add    rsp,0x8
    0x24f5ccd: pop    rbx
    0x24f5cce: pop    r14
    0x24f5cd0: ret
    0x24f5cd1: mov    r14,rax
    0x24f5cd4: mov    rdi,rbx
    0x24f5cd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f5cdc: mov    rdi,r14
    0x24f5cdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f5ca0";
}
// XP2 pending 0x24f5dc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::~EffectFactory() {
    /* XP2 assembly
    0x24f5dc0: push   rbx
    0x24f5dc1: mov    rbx,rdi
    0x24f5dc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f5dc9: mov    rdi,rbx
    0x24f5dcc: pop    rbx
    0x24f5dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f5dc0";
}
// XP2 pending 0x24f5de0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::GetTypeId() const {
    /* XP2 assembly
    0x24f5de0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f5de3: ret
    */
    throw "TODO: reconstruct 0x24f5de0";
}
// XP2 pending 0x24f5df0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::GetTypeName() const {
    /* XP2 assembly
    0x24f5df0: lea    rax,[rip+0x9a579a]        # 2e9b591 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e61>
    0x24f5df7: ret
    */
    throw "TODO: reconstruct 0x24f5df0";
}
// XP2 pending 0x24f5e00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f5e00: ret
    */
    throw "TODO: reconstruct 0x24f5e00";
}
// XP2 pending 0x24f5e10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f5e10: mov    al,0x1
    0x24f5e12: ret
    */
    throw "TODO: reconstruct 0x24f5e10";
}
// XP2 pending 0x24f5e20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f5e20: push   r15
    0x24f5e22: push   r14
    0x24f5e24: push   rbx
    0x24f5e25: sub    rsp,0x20
    0x24f5e29: mov    r14,rdx
    0x24f5e2c: mov    rbx,rdi
    0x24f5e2f: lea    r15,[rsp+0x8]
    0x24f5e34: mov    rdi,r15
    0x24f5e37: call   1eee4d0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::Allocator()@plt>
    0x24f5e3c: lea    rdi,[rsp+0x10]
    0x24f5e41: mov    rsi,r15
    0x24f5e44: call   1e998f0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> const&)@plt>
    0x24f5e49: cmp    QWORD PTR [rsp+0x10],0x0
    0x24f5e4f: je     24f5e74
    0x24f5e51: mov    rsi,r14
    0x24f5e54: call   1e80420 <GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f5e59: mov    rax,QWORD PTR [rsp+0x10]
    0x24f5e5e: mov    QWORD PTR [rbx],rax
    0x24f5e61: mov    rax,QWORD PTR [rsp+0x18]
    0x24f5e66: mov    QWORD PTR [rbx+0x8],rax
    0x24f5e6a: xorps  xmm0,xmm0
    0x24f5e6d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f5e72: jmp    24f5e7a
    0x24f5e74: xorps  xmm0,xmm0
    0x24f5e77: movups XMMWORD PTR [rbx],xmm0
    0x24f5e7a: lea    rdi,[rsp+0x10]
    0x24f5e7f: call   1e8a290 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::~shared_ptr()@plt>
    0x24f5e84: lea    rdi,[rsp+0x8]
    0x24f5e89: call   1eac200 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::~Allocator()@plt>
    0x24f5e8e: mov    rax,rbx
    0x24f5e91: add    rsp,0x20
    0x24f5e95: pop    rbx
    0x24f5e96: pop    r14
    0x24f5e98: pop    r15
    0x24f5e9a: ret
    0x24f5e9b: mov    rbx,rax
    0x24f5e9e: lea    rdi,[rsp+0x10]
    0x24f5ea3: call   1e8a290 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::~shared_ptr()@plt>
    0x24f5ea8: jmp    24f5ead
    0x24f5eaa: mov    rbx,rax
    0x24f5ead: lea    rdi,[rsp+0x8]
    0x24f5eb2: call   1eac200 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::~Allocator()@plt>
    0x24f5eb7: mov    rdi,rbx
    0x24f5eba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f5e20";
}
// XP2 pending 0x24f5ec0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f5ec0: xor    eax,eax
    0x24f5ec2: cmp    QWORD PTR [rsi],0x0
    0x24f5ec6: sete   al
    0x24f5ec9: lea    eax,[rax+rax*4]
    0x24f5ecc: ret
    */
    throw "TODO: reconstruct 0x24f5ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>
// XP2 pending 0x24f61f0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::EffectFactory() {
    /* XP2 assembly
    0x24f61f0: push   r14
    0x24f61f2: push   rbx
    0x24f61f3: push   rax
    0x24f61f4: mov    rbx,rdi
    0x24f61f7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f61fc: mov    rax,QWORD PTR [rip+0x16143e5]        # 3b0a5e8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>+0x83a40>
    0x24f6203: add    rax,0x10
    0x24f6207: mov    QWORD PTR [rbx],rax
    0x24f620a: lea    rdi,[rip+0x9a53c7]        # 2e9b5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ea8>
    0x24f6211: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f6216: mov    DWORD PTR [rbx+0x8],eax
    0x24f6219: add    rsp,0x8
    0x24f621d: pop    rbx
    0x24f621e: pop    r14
    0x24f6220: ret
    0x24f6221: mov    r14,rax
    0x24f6224: mov    rdi,rbx
    0x24f6227: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f622c: mov    rdi,r14
    0x24f622f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f61f0";
}
// XP2 pending 0x24f6310
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::~EffectFactory() {
    /* XP2 assembly
    0x24f6310: push   rbx
    0x24f6311: mov    rbx,rdi
    0x24f6314: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f6319: mov    rdi,rbx
    0x24f631c: pop    rbx
    0x24f631d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f6310";
}
// XP2 pending 0x24f6330
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::GetTypeId() const {
    /* XP2 assembly
    0x24f6330: mov    eax,DWORD PTR [rdi+0x8]
    0x24f6333: ret
    */
    throw "TODO: reconstruct 0x24f6330";
}
// XP2 pending 0x24f6340
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::GetTypeName() const {
    /* XP2 assembly
    0x24f6340: lea    rax,[rip+0x9a5291]        # 2e9b5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ea8>
    0x24f6347: ret
    */
    throw "TODO: reconstruct 0x24f6340";
}
// XP2 pending 0x24f6350
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f6350: ret
    */
    throw "TODO: reconstruct 0x24f6350";
}
// XP2 pending 0x24f6360
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f6360: mov    al,0x1
    0x24f6362: ret
    */
    throw "TODO: reconstruct 0x24f6360";
}
// XP2 pending 0x24f6370
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f6370: push   r15
    0x24f6372: push   r14
    0x24f6374: push   rbx
    0x24f6375: sub    rsp,0x20
    0x24f6379: mov    r14,rdx
    0x24f637c: mov    rbx,rdi
    0x24f637f: lea    r15,[rsp+0x8]
    0x24f6384: mov    rdi,r15
    0x24f6387: call   1e237c0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::Allocator()@plt>
    0x24f638c: lea    rdi,[rsp+0x10]
    0x24f6391: mov    rsi,r15
    0x24f6394: call   1e76040 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> const&)@plt>
    0x24f6399: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f639e: test   rdi,rdi
    0x24f63a1: je     24f63c6
    0x24f63a3: mov    rsi,r14
    0x24f63a6: call   1f2ef90 <GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f63ab: mov    rax,QWORD PTR [rsp+0x10]
    0x24f63b0: mov    QWORD PTR [rbx],rax
    0x24f63b3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f63b8: mov    QWORD PTR [rbx+0x8],rax
    0x24f63bc: xorps  xmm0,xmm0
    0x24f63bf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f63c4: jmp    24f63cc
    0x24f63c6: xorps  xmm0,xmm0
    0x24f63c9: movups XMMWORD PTR [rbx],xmm0
    0x24f63cc: lea    rdi,[rsp+0x10]
    0x24f63d1: call   1ee6dc0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::~shared_ptr()@plt>
    0x24f63d6: lea    rdi,[rsp+0x8]
    0x24f63db: call   1ea4fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::~Allocator()@plt>
    0x24f63e0: mov    rax,rbx
    0x24f63e3: add    rsp,0x20
    0x24f63e7: pop    rbx
    0x24f63e8: pop    r14
    0x24f63ea: pop    r15
    0x24f63ec: ret
    0x24f63ed: mov    rbx,rax
    0x24f63f0: lea    rdi,[rsp+0x10]
    0x24f63f5: call   1ee6dc0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::~shared_ptr()@plt>
    0x24f63fa: jmp    24f63ff
    0x24f63fc: mov    rbx,rax
    0x24f63ff: lea    rdi,[rsp+0x8]
    0x24f6404: call   1ea4fb0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::~Allocator()@plt>
    0x24f6409: mov    rdi,rbx
    0x24f640c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f6370";
}
// XP2 pending 0x24f6420
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f6420: xor    eax,eax
    0x24f6422: cmp    QWORD PTR [rsi],0x0
    0x24f6426: sete   al
    0x24f6429: lea    eax,[rax+rax*4]
    0x24f642c: ret
    */
    throw "TODO: reconstruct 0x24f6420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>
// XP2 pending 0x24f6750
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::EffectFactory() {
    /* XP2 assembly
    0x24f6750: push   r14
    0x24f6752: push   rbx
    0x24f6753: push   rax
    0x24f6754: mov    rbx,rdi
    0x24f6757: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f675c: mov    rax,QWORD PTR [rip+0x161ab6d]        # 3b112d0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>+0x8a668>
    0x24f6763: add    rax,0x10
    0x24f6767: mov    QWORD PTR [rbx],rax
    0x24f676a: lea    rdi,[rip+0x9a4eb5]        # 2e9b626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ef6>
    0x24f6771: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f6776: mov    DWORD PTR [rbx+0x8],eax
    0x24f6779: add    rsp,0x8
    0x24f677d: pop    rbx
    0x24f677e: pop    r14
    0x24f6780: ret
    0x24f6781: mov    r14,rax
    0x24f6784: mov    rdi,rbx
    0x24f6787: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f678c: mov    rdi,r14
    0x24f678f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f6750";
}
// XP2 pending 0x24f6870
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::~EffectFactory() {
    /* XP2 assembly
    0x24f6870: push   rbx
    0x24f6871: mov    rbx,rdi
    0x24f6874: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f6879: mov    rdi,rbx
    0x24f687c: pop    rbx
    0x24f687d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f6870";
}
// XP2 pending 0x24f6890
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::GetTypeId() const {
    /* XP2 assembly
    0x24f6890: mov    eax,DWORD PTR [rdi+0x8]
    0x24f6893: ret
    */
    throw "TODO: reconstruct 0x24f6890";
}
// XP2 pending 0x24f68a0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::GetTypeName() const {
    /* XP2 assembly
    0x24f68a0: lea    rax,[rip+0x9a4d7f]        # 2e9b626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ef6>
    0x24f68a7: ret
    */
    throw "TODO: reconstruct 0x24f68a0";
}
// XP2 pending 0x24f68b0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f68b0: ret
    */
    throw "TODO: reconstruct 0x24f68b0";
}
// XP2 pending 0x24f68c0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f68c0: mov    al,0x1
    0x24f68c2: ret
    */
    throw "TODO: reconstruct 0x24f68c0";
}
// XP2 pending 0x24f68d0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f68d0: push   r15
    0x24f68d2: push   r14
    0x24f68d4: push   rbx
    0x24f68d5: sub    rsp,0x20
    0x24f68d9: mov    r14,rdx
    0x24f68dc: mov    rbx,rdi
    0x24f68df: lea    r15,[rsp+0x8]
    0x24f68e4: mov    rdi,r15
    0x24f68e7: call   1e4fb30 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::Allocator()@plt>
    0x24f68ec: lea    rdi,[rsp+0x10]
    0x24f68f1: mov    rsi,r15
    0x24f68f4: call   1f41b70 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> const&)@plt>
    0x24f68f9: cmp    QWORD PTR [rsp+0x10],0x0
    0x24f68ff: je     24f6924
    0x24f6901: mov    rsi,r14
    0x24f6904: call   1e8b520 <GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f6909: mov    rax,QWORD PTR [rsp+0x10]
    0x24f690e: mov    QWORD PTR [rbx],rax
    0x24f6911: mov    rax,QWORD PTR [rsp+0x18]
    0x24f6916: mov    QWORD PTR [rbx+0x8],rax
    0x24f691a: xorps  xmm0,xmm0
    0x24f691d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f6922: jmp    24f692a
    0x24f6924: xorps  xmm0,xmm0
    0x24f6927: movups XMMWORD PTR [rbx],xmm0
    0x24f692a: lea    rdi,[rsp+0x10]
    0x24f692f: call   1e91de0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::~shared_ptr()@plt>
    0x24f6934: lea    rdi,[rsp+0x8]
    0x24f6939: call   1f9afb0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::~Allocator()@plt>
    0x24f693e: mov    rax,rbx
    0x24f6941: add    rsp,0x20
    0x24f6945: pop    rbx
    0x24f6946: pop    r14
    0x24f6948: pop    r15
    0x24f694a: ret
    0x24f694b: mov    rbx,rax
    0x24f694e: lea    rdi,[rsp+0x10]
    0x24f6953: call   1e91de0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::~shared_ptr()@plt>
    0x24f6958: jmp    24f695d
    0x24f695a: mov    rbx,rax
    0x24f695d: lea    rdi,[rsp+0x8]
    0x24f6962: call   1f9afb0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::~Allocator()@plt>
    0x24f6967: mov    rdi,rbx
    0x24f696a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f68d0";
}
// XP2 pending 0x24f6970
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f6970: xor    eax,eax
    0x24f6972: cmp    QWORD PTR [rsi],0x0
    0x24f6976: sete   al
    0x24f6979: lea    eax,[rax+rax*4]
    0x24f697c: ret
    */
    throw "TODO: reconstruct 0x24f6970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>
// XP2 pending 0x24f6ca0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::EffectFactory() {
    /* XP2 assembly
    0x24f6ca0: push   r14
    0x24f6ca2: push   rbx
    0x24f6ca3: push   rax
    0x24f6ca4: mov    rbx,rdi
    0x24f6ca7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f6cac: mov    rax,QWORD PTR [rip+0x1625f8d]        # 3b1cc40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>+0x95f18>
    0x24f6cb3: add    rax,0x10
    0x24f6cb7: mov    QWORD PTR [rbx],rax
    0x24f6cba: lea    rdi,[rip+0x9a49ae]        # 2e9b66f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f3f>
    0x24f6cc1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f6cc6: mov    DWORD PTR [rbx+0x8],eax
    0x24f6cc9: add    rsp,0x8
    0x24f6ccd: pop    rbx
    0x24f6cce: pop    r14
    0x24f6cd0: ret
    0x24f6cd1: mov    r14,rax
    0x24f6cd4: mov    rdi,rbx
    0x24f6cd7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f6cdc: mov    rdi,r14
    0x24f6cdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f6ca0";
}
// XP2 pending 0x24f6dc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::~EffectFactory() {
    /* XP2 assembly
    0x24f6dc0: push   rbx
    0x24f6dc1: mov    rbx,rdi
    0x24f6dc4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f6dc9: mov    rdi,rbx
    0x24f6dcc: pop    rbx
    0x24f6dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f6dc0";
}
// XP2 pending 0x24f6de0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::GetTypeId() const {
    /* XP2 assembly
    0x24f6de0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f6de3: ret
    */
    throw "TODO: reconstruct 0x24f6de0";
}
// XP2 pending 0x24f6df0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::GetTypeName() const {
    /* XP2 assembly
    0x24f6df0: lea    rax,[rip+0x9a4878]        # 2e9b66f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f3f>
    0x24f6df7: ret
    */
    throw "TODO: reconstruct 0x24f6df0";
}
// XP2 pending 0x24f6e00
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f6e00: ret
    */
    throw "TODO: reconstruct 0x24f6e00";
}
// XP2 pending 0x24f6e10
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f6e10: mov    al,0x1
    0x24f6e12: ret
    */
    throw "TODO: reconstruct 0x24f6e10";
}
// XP2 pending 0x24f6e20
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f6e20: push   r15
    0x24f6e22: push   r14
    0x24f6e24: push   rbx
    0x24f6e25: sub    rsp,0x20
    0x24f6e29: mov    r14,rdx
    0x24f6e2c: mov    rbx,rdi
    0x24f6e2f: lea    r15,[rsp+0x8]
    0x24f6e34: mov    rdi,r15
    0x24f6e37: call   1f8d340 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::Allocator()@plt>
    0x24f6e3c: lea    rdi,[rsp+0x10]
    0x24f6e41: mov    rsi,r15
    0x24f6e44: call   1e590e0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> const&)@plt>
    0x24f6e49: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f6e4e: test   rdi,rdi
    0x24f6e51: je     24f6e76
    0x24f6e53: mov    rsi,r14
    0x24f6e56: call   1f498d0 <GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f6e5b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f6e60: mov    QWORD PTR [rbx],rax
    0x24f6e63: mov    rax,QWORD PTR [rsp+0x18]
    0x24f6e68: mov    QWORD PTR [rbx+0x8],rax
    0x24f6e6c: xorps  xmm0,xmm0
    0x24f6e6f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f6e74: jmp    24f6e7c
    0x24f6e76: xorps  xmm0,xmm0
    0x24f6e79: movups XMMWORD PTR [rbx],xmm0
    0x24f6e7c: lea    rdi,[rsp+0x10]
    0x24f6e81: call   1efa110 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::~shared_ptr()@plt>
    0x24f6e86: lea    rdi,[rsp+0x8]
    0x24f6e8b: call   1f5c130 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::~Allocator()@plt>
    0x24f6e90: mov    rax,rbx
    0x24f6e93: add    rsp,0x20
    0x24f6e97: pop    rbx
    0x24f6e98: pop    r14
    0x24f6e9a: pop    r15
    0x24f6e9c: ret
    0x24f6e9d: mov    rbx,rax
    0x24f6ea0: lea    rdi,[rsp+0x10]
    0x24f6ea5: call   1efa110 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::~shared_ptr()@plt>
    0x24f6eaa: jmp    24f6eaf
    0x24f6eac: mov    rbx,rax
    0x24f6eaf: lea    rdi,[rsp+0x8]
    0x24f6eb4: call   1f5c130 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::~Allocator()@plt>
    0x24f6eb9: mov    rdi,rbx
    0x24f6ebc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f6e20";
}
// XP2 pending 0x24f6ed0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f6ed0: xor    eax,eax
    0x24f6ed2: cmp    QWORD PTR [rsi],0x0
    0x24f6ed6: sete   al
    0x24f6ed9: lea    eax,[rax+rax*4]
    0x24f6edc: ret
    */
    throw "TODO: reconstruct 0x24f6ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>
// XP2 pending 0x24f7200
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::EffectFactory() {
    /* XP2 assembly
    0x24f7200: push   r14
    0x24f7202: push   rbx
    0x24f7203: push   rax
    0x24f7204: mov    rbx,rdi
    0x24f7207: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f720c: mov    rax,QWORD PTR [rip+0x1627b15]        # 3b1ed28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>+0x97f40>
    0x24f7213: add    rax,0x10
    0x24f7217: mov    QWORD PTR [rbx],rax
    0x24f721a: lea    rdi,[rip+0x9a4482]        # 2e9b6a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f73>
    0x24f7221: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f7226: mov    DWORD PTR [rbx+0x8],eax
    0x24f7229: add    rsp,0x8
    0x24f722d: pop    rbx
    0x24f722e: pop    r14
    0x24f7230: ret
    0x24f7231: mov    r14,rax
    0x24f7234: mov    rdi,rbx
    0x24f7237: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f723c: mov    rdi,r14
    0x24f723f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f7200";
}
// XP2 pending 0x24f7320
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::~EffectFactory() {
    /* XP2 assembly
    0x24f7320: push   rbx
    0x24f7321: mov    rbx,rdi
    0x24f7324: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f7329: mov    rdi,rbx
    0x24f732c: pop    rbx
    0x24f732d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f7320";
}
// XP2 pending 0x24f7340
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::GetTypeId() const {
    /* XP2 assembly
    0x24f7340: mov    eax,DWORD PTR [rdi+0x8]
    0x24f7343: ret
    */
    throw "TODO: reconstruct 0x24f7340";
}
// XP2 pending 0x24f7350
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::GetTypeName() const {
    /* XP2 assembly
    0x24f7350: lea    rax,[rip+0x9a434c]        # 2e9b6a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f73>
    0x24f7357: ret
    */
    throw "TODO: reconstruct 0x24f7350";
}
// XP2 pending 0x24f7360
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f7360: ret
    */
    throw "TODO: reconstruct 0x24f7360";
}
// XP2 pending 0x24f7370
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f7370: mov    al,0x1
    0x24f7372: ret
    */
    throw "TODO: reconstruct 0x24f7370";
}
// XP2 pending 0x24f7380
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f7380: push   r15
    0x24f7382: push   r14
    0x24f7384: push   rbx
    0x24f7385: sub    rsp,0x20
    0x24f7389: mov    r14,rdx
    0x24f738c: mov    rbx,rdi
    0x24f738f: lea    r15,[rsp+0x8]
    0x24f7394: mov    rdi,r15
    0x24f7397: call   1e41b50 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::Allocator()@plt>
    0x24f739c: lea    rdi,[rsp+0x10]
    0x24f73a1: mov    rsi,r15
    0x24f73a4: call   1e4dfa0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromDelegations> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> const&)@plt>
    0x24f73a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f73ae: test   rdi,rdi
    0x24f73b1: je     24f73d6
    0x24f73b3: mov    rsi,r14
    0x24f73b6: call   1e786b0 <GameEffects::Effects::PlayerAdjustYieldFromDelegations::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f73bb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f73c0: mov    QWORD PTR [rbx],rax
    0x24f73c3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f73c8: mov    QWORD PTR [rbx+0x8],rax
    0x24f73cc: xorps  xmm0,xmm0
    0x24f73cf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f73d4: jmp    24f73dc
    0x24f73d6: xorps  xmm0,xmm0
    0x24f73d9: movups XMMWORD PTR [rbx],xmm0
    0x24f73dc: lea    rdi,[rsp+0x10]
    0x24f73e1: call   1f53190 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::~shared_ptr()@plt>
    0x24f73e6: lea    rdi,[rsp+0x8]
    0x24f73eb: call   1e2a630 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::~Allocator()@plt>
    0x24f73f0: mov    rax,rbx
    0x24f73f3: add    rsp,0x20
    0x24f73f7: pop    rbx
    0x24f73f8: pop    r14
    0x24f73fa: pop    r15
    0x24f73fc: ret
    0x24f73fd: mov    rbx,rax
    0x24f7400: lea    rdi,[rsp+0x10]
    0x24f7405: call   1f53190 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::~shared_ptr()@plt>
    0x24f740a: jmp    24f740f
    0x24f740c: mov    rbx,rax
    0x24f740f: lea    rdi,[rsp+0x8]
    0x24f7414: call   1e2a630 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::~Allocator()@plt>
    0x24f7419: mov    rdi,rbx
    0x24f741c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f7380";
}
// XP2 pending 0x24f7430
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f7430: xor    eax,eax
    0x24f7432: cmp    QWORD PTR [rsi],0x0
    0x24f7436: sete   al
    0x24f7439: lea    eax,[rax+rax*4]
    0x24f743c: ret
    */
    throw "TODO: reconstruct 0x24f7430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>
// XP2 pending 0x24f7760
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::EffectFactory() {
    /* XP2 assembly
    0x24f7760: push   r14
    0x24f7762: push   rbx
    0x24f7763: push   rax
    0x24f7764: mov    rbx,rdi
    0x24f7767: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f776c: mov    rax,QWORD PTR [rip+0x161a39d]        # 3b11b10 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>+0x8ac68>
    0x24f7773: add    rax,0x10
    0x24f7777: mov    QWORD PTR [rbx],rax
    0x24f777a: lea    rdi,[rip+0x9a3f4e]        # 2e9b6cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f9f>
    0x24f7781: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f7786: mov    DWORD PTR [rbx+0x8],eax
    0x24f7789: add    rsp,0x8
    0x24f778d: pop    rbx
    0x24f778e: pop    r14
    0x24f7790: ret
    0x24f7791: mov    r14,rax
    0x24f7794: mov    rdi,rbx
    0x24f7797: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f779c: mov    rdi,r14
    0x24f779f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f7760";
}
// XP2 pending 0x24f7880
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::~EffectFactory() {
    /* XP2 assembly
    0x24f7880: push   rbx
    0x24f7881: mov    rbx,rdi
    0x24f7884: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f7889: mov    rdi,rbx
    0x24f788c: pop    rbx
    0x24f788d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f7880";
}
// XP2 pending 0x24f78a0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::GetTypeId() const {
    /* XP2 assembly
    0x24f78a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f78a3: ret
    */
    throw "TODO: reconstruct 0x24f78a0";
}
// XP2 pending 0x24f78b0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::GetTypeName() const {
    /* XP2 assembly
    0x24f78b0: lea    rax,[rip+0x9a3e18]        # 2e9b6cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f9f>
    0x24f78b7: ret
    */
    throw "TODO: reconstruct 0x24f78b0";
}
// XP2 pending 0x24f78c0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f78c0: ret
    */
    throw "TODO: reconstruct 0x24f78c0";
}
// XP2 pending 0x24f78d0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f78d0: mov    al,0x1
    0x24f78d2: ret
    */
    throw "TODO: reconstruct 0x24f78d0";
}
// XP2 pending 0x24f78e0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f78e0: push   r15
    0x24f78e2: push   r14
    0x24f78e4: push   rbx
    0x24f78e5: sub    rsp,0x20
    0x24f78e9: mov    r14,rdx
    0x24f78ec: mov    rbx,rdi
    0x24f78ef: lea    r15,[rsp+0x8]
    0x24f78f4: mov    rdi,r15
    0x24f78f7: call   1e95aa0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::Allocator()@plt>
    0x24f78fc: lea    rdi,[rsp+0x10]
    0x24f7901: mov    rsi,r15
    0x24f7904: call   1efefa0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> const&)@plt>
    0x24f7909: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f790e: test   rdi,rdi
    0x24f7911: je     24f7936
    0x24f7913: mov    rsi,r14
    0x24f7916: call   1f54f90 <GameEffects::Effects::PlayerAdjustYieldFromEmbassies::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f791b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f7920: mov    QWORD PTR [rbx],rax
    0x24f7923: mov    rax,QWORD PTR [rsp+0x18]
    0x24f7928: mov    QWORD PTR [rbx+0x8],rax
    0x24f792c: xorps  xmm0,xmm0
    0x24f792f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f7934: jmp    24f793c
    0x24f7936: xorps  xmm0,xmm0
    0x24f7939: movups XMMWORD PTR [rbx],xmm0
    0x24f793c: lea    rdi,[rsp+0x10]
    0x24f7941: call   1e262d0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::~shared_ptr()@plt>
    0x24f7946: lea    rdi,[rsp+0x8]
    0x24f794b: call   1f49b50 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::~Allocator()@plt>
    0x24f7950: mov    rax,rbx
    0x24f7953: add    rsp,0x20
    0x24f7957: pop    rbx
    0x24f7958: pop    r14
    0x24f795a: pop    r15
    0x24f795c: ret
    0x24f795d: mov    rbx,rax
    0x24f7960: lea    rdi,[rsp+0x10]
    0x24f7965: call   1e262d0 <std::__1::shared_ptr<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::~shared_ptr()@plt>
    0x24f796a: jmp    24f796f
    0x24f796c: mov    rbx,rax
    0x24f796f: lea    rdi,[rsp+0x8]
    0x24f7974: call   1f49b50 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::~Allocator()@plt>
    0x24f7979: mov    rdi,rbx
    0x24f797c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f78e0";
}
// XP2 pending 0x24f7990
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f7990: xor    eax,eax
    0x24f7992: cmp    QWORD PTR [rsi],0x0
    0x24f7996: sete   al
    0x24f7999: lea    eax,[rax+rax*4]
    0x24f799c: ret
    */
    throw "TODO: reconstruct 0x24f7990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>
// XP2 pending 0x24f7cc0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::EffectFactory() {
    /* XP2 assembly
    0x24f7cc0: push   r14
    0x24f7cc2: push   rbx
    0x24f7cc3: push   rax
    0x24f7cc4: mov    rbx,rdi
    0x24f7cc7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f7ccc: mov    rax,QWORD PTR [rip+0x1623f25]        # 3b1bbf8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>+0x94c90>
    0x24f7cd3: add    rax,0x10
    0x24f7cd7: mov    QWORD PTR [rbx],rax
    0x24f7cda: lea    rdi,[rip+0x9a3a18]        # 2e9b6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5fc9>
    0x24f7ce1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f7ce6: mov    DWORD PTR [rbx+0x8],eax
    0x24f7ce9: add    rsp,0x8
    0x24f7ced: pop    rbx
    0x24f7cee: pop    r14
    0x24f7cf0: ret
    0x24f7cf1: mov    r14,rax
    0x24f7cf4: mov    rdi,rbx
    0x24f7cf7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f7cfc: mov    rdi,r14
    0x24f7cff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f7cc0";
}
// XP2 pending 0x24f7de0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::~EffectFactory() {
    /* XP2 assembly
    0x24f7de0: push   rbx
    0x24f7de1: mov    rbx,rdi
    0x24f7de4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f7de9: mov    rdi,rbx
    0x24f7dec: pop    rbx
    0x24f7ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f7de0";
}
// XP2 pending 0x24f7e00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::GetTypeId() const {
    /* XP2 assembly
    0x24f7e00: mov    eax,DWORD PTR [rdi+0x8]
    0x24f7e03: ret
    */
    throw "TODO: reconstruct 0x24f7e00";
}
// XP2 pending 0x24f7e10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::GetTypeName() const {
    /* XP2 assembly
    0x24f7e10: lea    rax,[rip+0x9a38e2]        # 2e9b6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5fc9>
    0x24f7e17: ret
    */
    throw "TODO: reconstruct 0x24f7e10";
}
// XP2 pending 0x24f7e20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f7e20: mov    rdi,rsi
    0x24f7e23: jmp    1e00880 <GameEffects::Effects::PlayerDiscoverHero::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f7e20";
}
// XP2 pending 0x24f7e30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f7e30: mov    al,0x1
    0x24f7e32: ret
    */
    throw "TODO: reconstruct 0x24f7e30";
}
// XP2 pending 0x24f7e40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f7e40: push   r15
    0x24f7e42: push   r14
    0x24f7e44: push   rbx
    0x24f7e45: sub    rsp,0x20
    0x24f7e49: mov    r14,rdx
    0x24f7e4c: mov    rbx,rdi
    0x24f7e4f: lea    r15,[rsp+0x8]
    0x24f7e54: mov    rdi,r15
    0x24f7e57: call   1fb0b30 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>::Allocator()@plt>
    0x24f7e5c: lea    rdi,[rsp+0x10]
    0x24f7e61: mov    rsi,r15
    0x24f7e64: call   1f6be80 <std::__1::shared_ptr<GameEffects::Effects::PlayerDiscoverHero> std::__1::shared_ptr<GameEffects::Effects::PlayerDiscoverHero>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> const&)@plt>
    0x24f7e69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f7e6e: test   rdi,rdi
    0x24f7e71: je     24f7e96
    0x24f7e73: mov    rsi,r14
    0x24f7e76: call   1e75d50 <GameEffects::Effects::PlayerDiscoverHero::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f7e7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f7e80: mov    QWORD PTR [rbx],rax
    0x24f7e83: mov    rax,QWORD PTR [rsp+0x18]
    0x24f7e88: mov    QWORD PTR [rbx+0x8],rax
    0x24f7e8c: xorps  xmm0,xmm0
    0x24f7e8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f7e94: jmp    24f7e9c
    0x24f7e96: xorps  xmm0,xmm0
    0x24f7e99: movups XMMWORD PTR [rbx],xmm0
    0x24f7e9c: lea    rdi,[rsp+0x10]
    0x24f7ea1: call   1ef7c80 <std::__1::shared_ptr<GameEffects::Effects::PlayerDiscoverHero>::~shared_ptr()@plt>
    0x24f7ea6: lea    rdi,[rsp+0x8]
    0x24f7eab: call   1eae9e0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>::~Allocator()@plt>
    0x24f7eb0: mov    rax,rbx
    0x24f7eb3: add    rsp,0x20
    0x24f7eb7: pop    rbx
    0x24f7eb8: pop    r14
    0x24f7eba: pop    r15
    0x24f7ebc: ret
    0x24f7ebd: mov    rbx,rax
    0x24f7ec0: lea    rdi,[rsp+0x10]
    0x24f7ec5: call   1ef7c80 <std::__1::shared_ptr<GameEffects::Effects::PlayerDiscoverHero>::~shared_ptr()@plt>
    0x24f7eca: jmp    24f7ecf
    0x24f7ecc: mov    rbx,rax
    0x24f7ecf: lea    rdi,[rsp+0x8]
    0x24f7ed4: call   1eae9e0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>::~Allocator()@plt>
    0x24f7ed9: mov    rdi,rbx
    0x24f7edc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f7e40";
}
// XP2 pending 0x24f7ef0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f7ef0: xor    eax,eax
    0x24f7ef2: cmp    QWORD PTR [rsi],0x0
    0x24f7ef6: sete   al
    0x24f7ef9: lea    eax,[rax+rax*4]
    0x24f7efc: ret
    */
    throw "TODO: reconstruct 0x24f7ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>
// XP2 pending 0x24f8220
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::EffectFactory() {
    /* XP2 assembly
    0x24f8220: push   r14
    0x24f8222: push   rbx
    0x24f8223: push   rax
    0x24f8224: mov    rbx,rdi
    0x24f8227: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f822c: mov    rax,QWORD PTR [rip+0x1617a1d]        # 3b0fc50 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>+0x88c28>
    0x24f8233: add    rax,0x10
    0x24f8237: mov    QWORD PTR [rbx],rax
    0x24f823a: lea    rdi,[rip+0x9a3521]        # 2e9b762 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6032>
    0x24f8241: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f8246: mov    DWORD PTR [rbx+0x8],eax
    0x24f8249: add    rsp,0x8
    0x24f824d: pop    rbx
    0x24f824e: pop    r14
    0x24f8250: ret
    0x24f8251: mov    r14,rax
    0x24f8254: mov    rdi,rbx
    0x24f8257: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f825c: mov    rdi,r14
    0x24f825f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f8220";
}
// XP2 pending 0x24f8340
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::~EffectFactory() {
    /* XP2 assembly
    0x24f8340: push   rbx
    0x24f8341: mov    rbx,rdi
    0x24f8344: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f8349: mov    rdi,rbx
    0x24f834c: pop    rbx
    0x24f834d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f8340";
}
// XP2 pending 0x24f8360
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::GetTypeId() const {
    /* XP2 assembly
    0x24f8360: mov    eax,DWORD PTR [rdi+0x8]
    0x24f8363: ret
    */
    throw "TODO: reconstruct 0x24f8360";
}
// XP2 pending 0x24f8370
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::GetTypeName() const {
    /* XP2 assembly
    0x24f8370: lea    rax,[rip+0x9a33eb]        # 2e9b762 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6032>
    0x24f8377: ret
    */
    throw "TODO: reconstruct 0x24f8370";
}
// XP2 pending 0x24f8380
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f8380: mov    rdi,rsi
    0x24f8383: jmp    1e58cc0 <GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f8380";
}
// XP2 pending 0x24f8390
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f8390: mov    al,0x1
    0x24f8392: ret
    */
    throw "TODO: reconstruct 0x24f8390";
}
// XP2 pending 0x24f83a0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f83a0: push   r15
    0x24f83a2: push   r14
    0x24f83a4: push   rbx
    0x24f83a5: sub    rsp,0x20
    0x24f83a9: mov    r14,rdx
    0x24f83ac: mov    r15,rdi
    0x24f83af: lea    rbx,[rsp+0x8]
    0x24f83b4: mov    rdi,rbx
    0x24f83b7: call   1e0d950 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::Allocator()@plt>
    0x24f83bc: lea    rdi,[rsp+0x10]
    0x24f83c1: mov    rsi,rbx
    0x24f83c4: call   1f69430 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> const&)@plt>
    0x24f83c9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f83ce: test   rdi,rdi
    0x24f83d1: je     24f83fa
    0x24f83d3: mov    rsi,r14
    0x24f83d6: call   1e81c00 <GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f83db: test   al,al
    0x24f83dd: je     24f83fa
    0x24f83df: mov    rax,QWORD PTR [rsp+0x10]
    0x24f83e4: mov    QWORD PTR [r15],rax
    0x24f83e7: mov    rax,QWORD PTR [rsp+0x18]
    0x24f83ec: mov    QWORD PTR [r15+0x8],rax
    0x24f83f0: xorps  xmm0,xmm0
    0x24f83f3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f83f8: jmp    24f8401
    0x24f83fa: xorps  xmm0,xmm0
    0x24f83fd: movups XMMWORD PTR [r15],xmm0
    0x24f8401: lea    rdi,[rsp+0x10]
    0x24f8406: call   1face70 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::~shared_ptr()@plt>
    0x24f840b: lea    rdi,[rsp+0x8]
    0x24f8410: call   1e15c80 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::~Allocator()@plt>
    0x24f8415: mov    rax,r15
    0x24f8418: add    rsp,0x20
    0x24f841c: pop    rbx
    0x24f841d: pop    r14
    0x24f841f: pop    r15
    0x24f8421: ret
    0x24f8422: mov    rbx,rax
    0x24f8425: lea    rdi,[rsp+0x10]
    0x24f842a: call   1face70 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::~shared_ptr()@plt>
    0x24f842f: jmp    24f8434
    0x24f8431: mov    rbx,rax
    0x24f8434: lea    rdi,[rsp+0x8]
    0x24f8439: call   1e15c80 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::~Allocator()@plt>
    0x24f843e: mov    rdi,rbx
    0x24f8441: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f83a0";
}
// XP2 pending 0x24f8450
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f8450: xor    eax,eax
    0x24f8452: cmp    QWORD PTR [rsi],0x0
    0x24f8456: sete   al
    0x24f8459: lea    eax,[rax+rax*4]
    0x24f845c: ret
    */
    throw "TODO: reconstruct 0x24f8450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>
// XP2 pending 0x24f8780
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::EffectFactory() {
    /* XP2 assembly
    0x24f8780: push   r14
    0x24f8782: push   rbx
    0x24f8783: push   rax
    0x24f8784: mov    rbx,rdi
    0x24f8787: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f878c: mov    rax,QWORD PTR [rip+0x160d4cd]        # 3b05c60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>+0x7eb78>
    0x24f8793: add    rax,0x10
    0x24f8797: mov    QWORD PTR [rbx],rax
    0x24f879a: lea    rdi,[rip+0x9a301f]        # 2e9b7c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6090>
    0x24f87a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f87a6: mov    DWORD PTR [rbx+0x8],eax
    0x24f87a9: add    rsp,0x8
    0x24f87ad: pop    rbx
    0x24f87ae: pop    r14
    0x24f87b0: ret
    0x24f87b1: mov    r14,rax
    0x24f87b4: mov    rdi,rbx
    0x24f87b7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f87bc: mov    rdi,r14
    0x24f87bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f8780";
}
// XP2 pending 0x24f88a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::~EffectFactory() {
    /* XP2 assembly
    0x24f88a0: push   rbx
    0x24f88a1: mov    rbx,rdi
    0x24f88a4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f88a9: mov    rdi,rbx
    0x24f88ac: pop    rbx
    0x24f88ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f88a0";
}
// XP2 pending 0x24f88c0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::GetTypeId() const {
    /* XP2 assembly
    0x24f88c0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f88c3: ret
    */
    throw "TODO: reconstruct 0x24f88c0";
}
// XP2 pending 0x24f88d0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::GetTypeName() const {
    /* XP2 assembly
    0x24f88d0: lea    rax,[rip+0x9a2ee9]        # 2e9b7c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6090>
    0x24f88d7: ret
    */
    throw "TODO: reconstruct 0x24f88d0";
}
// XP2 pending 0x24f88e0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f88e0: mov    rdi,rsi
    0x24f88e3: jmp    1f7cc50 <GameEffects::Effects::PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f88e0";
}
// XP2 pending 0x24f88f0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f88f0: mov    al,0x1
    0x24f88f2: ret
    */
    throw "TODO: reconstruct 0x24f88f0";
}
// XP2 pending 0x24f8900
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f8900: push   r15
    0x24f8902: push   r14
    0x24f8904: push   rbx
    0x24f8905: sub    rsp,0x20
    0x24f8909: mov    r14,rdx
    0x24f890c: mov    rbx,rdi
    0x24f890f: lea    r15,[rsp+0x8]
    0x24f8914: mov    rdi,r15
    0x24f8917: call   1f21720 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::Allocator()@plt>
    0x24f891c: lea    rdi,[rsp+0x10]
    0x24f8921: mov    rsi,r15
    0x24f8924: call   1e26360 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateUnit> std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> const&)@plt>
    0x24f8929: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f892e: test   rdi,rdi
    0x24f8931: je     24f8956
    0x24f8933: mov    rsi,r14
    0x24f8936: call   1f63ad0 <GameEffects::Effects::PlayerDistrictCreateUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f893b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f8940: mov    QWORD PTR [rbx],rax
    0x24f8943: mov    rax,QWORD PTR [rsp+0x18]
    0x24f8948: mov    QWORD PTR [rbx+0x8],rax
    0x24f894c: xorps  xmm0,xmm0
    0x24f894f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f8954: jmp    24f895c
    0x24f8956: xorps  xmm0,xmm0
    0x24f8959: movups XMMWORD PTR [rbx],xmm0
    0x24f895c: lea    rdi,[rsp+0x10]
    0x24f8961: call   1e94750 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateUnit>::~shared_ptr()@plt>
    0x24f8966: lea    rdi,[rsp+0x8]
    0x24f896b: call   1ecdb20 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::~Allocator()@plt>
    0x24f8970: mov    rax,rbx
    0x24f8973: add    rsp,0x20
    0x24f8977: pop    rbx
    0x24f8978: pop    r14
    0x24f897a: pop    r15
    0x24f897c: ret
    0x24f897d: mov    rbx,rax
    0x24f8980: lea    rdi,[rsp+0x10]
    0x24f8985: call   1e94750 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateUnit>::~shared_ptr()@plt>
    0x24f898a: jmp    24f898f
    0x24f898c: mov    rbx,rax
    0x24f898f: lea    rdi,[rsp+0x8]
    0x24f8994: call   1ecdb20 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::~Allocator()@plt>
    0x24f8999: mov    rdi,rbx
    0x24f899c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f8900";
}
// XP2 pending 0x24f89b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f89b0: xor    eax,eax
    0x24f89b2: cmp    QWORD PTR [rsi],0x0
    0x24f89b6: sete   al
    0x24f89b9: lea    eax,[rax+rax*4]
    0x24f89bc: ret
    */
    throw "TODO: reconstruct 0x24f89b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>
// XP2 pending 0x24f8ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::EffectFactory() {
    /* XP2 assembly
    0x24f8ce0: push   r14
    0x24f8ce2: push   rbx
    0x24f8ce3: push   rax
    0x24f8ce4: mov    rbx,rdi
    0x24f8ce7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f8cec: mov    rax,QWORD PTR [rip+0x1620595]        # 3b19288 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>+0x920e0>
    0x24f8cf3: add    rax,0x10
    0x24f8cf7: mov    QWORD PTR [rbx],rax
    0x24f8cfa: lea    rdi,[rip+0x919bda]        # 2e128db <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe2b>
    0x24f8d01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f8d06: mov    DWORD PTR [rbx+0x8],eax
    0x24f8d09: add    rsp,0x8
    0x24f8d0d: pop    rbx
    0x24f8d0e: pop    r14
    0x24f8d10: ret
    0x24f8d11: mov    r14,rax
    0x24f8d14: mov    rdi,rbx
    0x24f8d17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f8d1c: mov    rdi,r14
    0x24f8d1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f8ce0";
}
// XP2 pending 0x24f8e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::~EffectFactory() {
    /* XP2 assembly
    0x24f8e00: push   rbx
    0x24f8e01: mov    rbx,rdi
    0x24f8e04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f8e09: mov    rdi,rbx
    0x24f8e0c: pop    rbx
    0x24f8e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f8e00";
}
// XP2 pending 0x24f8e20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::GetTypeId() const {
    /* XP2 assembly
    0x24f8e20: mov    eax,DWORD PTR [rdi+0x8]
    0x24f8e23: ret
    */
    throw "TODO: reconstruct 0x24f8e20";
}
// XP2 pending 0x24f8e30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::GetTypeName() const {
    /* XP2 assembly
    0x24f8e30: lea    rax,[rip+0x919aa4]        # 2e128db <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe2b>
    0x24f8e37: ret
    */
    throw "TODO: reconstruct 0x24f8e30";
}
// XP2 pending 0x24f8e40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f8e40: mov    rdi,rsi
    0x24f8e43: jmp    1f94f30 <GameEffects::Effects::PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24f8e40";
}
// XP2 pending 0x24f8e50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f8e50: mov    al,0x1
    0x24f8e52: ret
    */
    throw "TODO: reconstruct 0x24f8e50";
}
// XP2 pending 0x24f8e60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f8e60: push   r15
    0x24f8e62: push   r14
    0x24f8e64: push   rbx
    0x24f8e65: sub    rsp,0x20
    0x24f8e69: mov    r14,rdx
    0x24f8e6c: mov    r15,rdi
    0x24f8e6f: lea    rbx,[rsp+0x8]
    0x24f8e74: mov    rdi,rbx
    0x24f8e77: call   1f4e010 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::Allocator()@plt>
    0x24f8e7c: lea    rdi,[rsp+0x10]
    0x24f8e81: mov    rsi,rbx
    0x24f8e84: call   1ee8b60 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateYield> std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateYield>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> const&)@plt>
    0x24f8e89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f8e8e: test   rdi,rdi
    0x24f8e91: je     24f8eba
    0x24f8e93: mov    rsi,r14
    0x24f8e96: call   1e39d90 <GameEffects::Effects::PlayerDistrictCreateYield::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f8e9b: test   al,al
    0x24f8e9d: je     24f8eba
    0x24f8e9f: mov    rax,QWORD PTR [rsp+0x10]
    0x24f8ea4: mov    QWORD PTR [r15],rax
    0x24f8ea7: mov    rax,QWORD PTR [rsp+0x18]
    0x24f8eac: mov    QWORD PTR [r15+0x8],rax
    0x24f8eb0: xorps  xmm0,xmm0
    0x24f8eb3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f8eb8: jmp    24f8ec1
    0x24f8eba: xorps  xmm0,xmm0
    0x24f8ebd: movups XMMWORD PTR [r15],xmm0
    0x24f8ec1: lea    rdi,[rsp+0x10]
    0x24f8ec6: call   1e5c1e0 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateYield>::~shared_ptr()@plt>
    0x24f8ecb: lea    rdi,[rsp+0x8]
    0x24f8ed0: call   1e255e0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::~Allocator()@plt>
    0x24f8ed5: mov    rax,r15
    0x24f8ed8: add    rsp,0x20
    0x24f8edc: pop    rbx
    0x24f8edd: pop    r14
    0x24f8edf: pop    r15
    0x24f8ee1: ret
    0x24f8ee2: mov    rbx,rax
    0x24f8ee5: lea    rdi,[rsp+0x10]
    0x24f8eea: call   1e5c1e0 <std::__1::shared_ptr<GameEffects::Effects::PlayerDistrictCreateYield>::~shared_ptr()@plt>
    0x24f8eef: jmp    24f8ef4
    0x24f8ef1: mov    rbx,rax
    0x24f8ef4: lea    rdi,[rsp+0x8]
    0x24f8ef9: call   1e255e0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::~Allocator()@plt>
    0x24f8efe: mov    rdi,rbx
    0x24f8f01: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f8e60";
}
// XP2 pending 0x24f8f10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDistrictCreateYield>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f8f10: xor    eax,eax
    0x24f8f12: cmp    QWORD PTR [rsi],0x0
    0x24f8f16: sete   al
    0x24f8f19: lea    eax,[rax+rax*4]
    0x24f8f1c: ret
    */
    throw "TODO: reconstruct 0x24f8f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>
// XP2 pending 0x2620cf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::EffectFactory() {
    /* XP2 assembly
    0x2620cf0: push   r14
    0x2620cf2: push   rbx
    0x2620cf3: push   rax
    0x2620cf4: mov    rbx,rdi
    0x2620cf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x2620cfc: mov    rax,QWORD PTR [rip+0x14fe84d]        # 3b1f550 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>+0x797d8>
    0x2620d03: add    rax,0x10
    0x2620d07: mov    QWORD PTR [rbx],rax
    0x2620d0a: lea    rdi,[rip+0x8838d3]        # 2ea45e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeeb4>
    0x2620d11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2620d16: mov    DWORD PTR [rbx+0x8],eax
    0x2620d19: add    rsp,0x8
    0x2620d1d: pop    rbx
    0x2620d1e: pop    r14
    0x2620d20: ret
    0x2620d21: mov    r14,rax
    0x2620d24: mov    rdi,rbx
    0x2620d27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2620d2c: mov    rdi,r14
    0x2620d2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2620cf0";
}
// XP2 pending 0x2620e10
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::~EffectFactory() {
    /* XP2 assembly
    0x2620e10: push   rbx
    0x2620e11: mov    rbx,rdi
    0x2620e14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x2620e19: mov    rdi,rbx
    0x2620e1c: pop    rbx
    0x2620e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2620e10";
}
// XP2 pending 0x2620e30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::GetTypeId() const {
    /* XP2 assembly
    0x2620e30: mov    eax,DWORD PTR [rdi+0x8]
    0x2620e33: ret
    */
    throw "TODO: reconstruct 0x2620e30";
}
// XP2 pending 0x2620e40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::GetTypeName() const {
    /* XP2 assembly
    0x2620e40: lea    rax,[rip+0x88379d]        # 2ea45e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeeb4>
    0x2620e47: ret
    */
    throw "TODO: reconstruct 0x2620e40";
}
// XP2 pending 0x2620e50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2620e50: ret
    */
    throw "TODO: reconstruct 0x2620e50";
}
// XP2 pending 0x2620e60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2620e60: mov    al,0x1
    0x2620e62: ret
    */
    throw "TODO: reconstruct 0x2620e60";
}
// XP2 pending 0x2620e70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2620e70: push   r15
    0x2620e72: push   r14
    0x2620e74: push   rbx
    0x2620e75: sub    rsp,0x20
    0x2620e79: mov    r14,rdx
    0x2620e7c: mov    rbx,rdi
    0x2620e7f: lea    r15,[rsp+0x8]
    0x2620e84: mov    rdi,r15
    0x2620e87: call   1f6b700 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::Allocator()@plt>
    0x2620e8c: lea    rdi,[rsp+0x10]
    0x2620e91: mov    rsi,r15
    0x2620e94: call   1f6a360 <std::__1::shared_ptr<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> std::__1::shared_ptr<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> const&)@plt>
    0x2620e99: mov    rdi,QWORD PTR [rsp+0x10]
    0x2620e9e: test   rdi,rdi
    0x2620ea1: je     2620ec6
    0x2620ea3: mov    rsi,r14
    0x2620ea6: call   1e67080 <GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x2620eab: mov    rax,QWORD PTR [rsp+0x10]
    0x2620eb0: mov    QWORD PTR [rbx],rax
    0x2620eb3: mov    rax,QWORD PTR [rsp+0x18]
    0x2620eb8: mov    QWORD PTR [rbx+0x8],rax
    0x2620ebc: xorps  xmm0,xmm0
    0x2620ebf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2620ec4: jmp    2620ecc
    0x2620ec6: xorps  xmm0,xmm0
    0x2620ec9: movups XMMWORD PTR [rbx],xmm0
    0x2620ecc: lea    rdi,[rsp+0x10]
    0x2620ed1: call   1f19e10 <std::__1::shared_ptr<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::~shared_ptr()@plt>
    0x2620ed6: lea    rdi,[rsp+0x8]
    0x2620edb: call   1ea3cd0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::~Allocator()@plt>
    0x2620ee0: mov    rax,rbx
    0x2620ee3: add    rsp,0x20
    0x2620ee7: pop    rbx
    0x2620ee8: pop    r14
    0x2620eea: pop    r15
    0x2620eec: ret
    0x2620eed: mov    rbx,rax
    0x2620ef0: lea    rdi,[rsp+0x10]
    0x2620ef5: call   1f19e10 <std::__1::shared_ptr<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::~shared_ptr()@plt>
    0x2620efa: jmp    2620eff
    0x2620efc: mov    rbx,rax
    0x2620eff: lea    rdi,[rsp+0x8]
    0x2620f04: call   1ea3cd0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::~Allocator()@plt>
    0x2620f09: mov    rdi,rbx
    0x2620f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2620e70";
}
// XP2 pending 0x2620f20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x2620f20: xor    eax,eax
    0x2620f22: cmp    QWORD PTR [rsi],0x0
    0x2620f26: sete   al
    0x2620f29: lea    eax,[rax+rax*4]
    0x2620f2c: ret
    */
    throw "TODO: reconstruct 0x2620f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>
// XP2 pending 0x25a2040
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::EffectFactory() {
    /* XP2 assembly
    0x25a2040: push   r14
    0x25a2042: push   rbx
    0x25a2043: push   rax
    0x25a2044: mov    rbx,rdi
    0x25a2047: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a204c: mov    rax,QWORD PTR [rip+0x1574a05]        # 3b16a58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>+0x7ed30>
    0x25a2053: add    rax,0x10
    0x25a2057: mov    QWORD PTR [rbx],rax
    0x25a205a: lea    rdi,[rip+0x8fd503]        # 2e9f564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e34>
    0x25a2061: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a2066: mov    DWORD PTR [rbx+0x8],eax
    0x25a2069: add    rsp,0x8
    0x25a206d: pop    rbx
    0x25a206e: pop    r14
    0x25a2070: ret
    0x25a2071: mov    r14,rax
    0x25a2074: mov    rdi,rbx
    0x25a2077: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a207c: mov    rdi,r14
    0x25a207f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a2040";
}
// XP2 pending 0x25a2160
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::~EffectFactory() {
    /* XP2 assembly
    0x25a2160: push   rbx
    0x25a2161: mov    rbx,rdi
    0x25a2164: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a2169: mov    rdi,rbx
    0x25a216c: pop    rbx
    0x25a216d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a2160";
}
// XP2 pending 0x25a2180
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::GetTypeId() const {
    /* XP2 assembly
    0x25a2180: mov    eax,DWORD PTR [rdi+0x8]
    0x25a2183: ret
    */
    throw "TODO: reconstruct 0x25a2180";
}
// XP2 pending 0x25a2190
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::GetTypeName() const {
    /* XP2 assembly
    0x25a2190: lea    rax,[rip+0x8fd3cd]        # 2e9f564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e34>
    0x25a2197: ret
    */
    throw "TODO: reconstruct 0x25a2190";
}
// XP2 pending 0x25a21a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a21a0: mov    rdi,rsi
    0x25a21a3: jmp    1e13d30 <GameEffects::Effects::PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25a21a0";
}
// XP2 pending 0x25a21b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a21b0: mov    al,0x1
    0x25a21b2: ret
    */
    throw "TODO: reconstruct 0x25a21b0";
}
// XP2 pending 0x25a21c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a21c0: push   r15
    0x25a21c2: push   r14
    0x25a21c4: push   rbx
    0x25a21c5: sub    rsp,0x20
    0x25a21c9: mov    r14,rdx
    0x25a21cc: mov    rbx,rdi
    0x25a21cf: lea    r15,[rsp+0x8]
    0x25a21d4: mov    rdi,r15
    0x25a21d7: call   1ec1660 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::Allocator()@plt>
    0x25a21dc: lea    rdi,[rsp+0x10]
    0x25a21e1: mov    rsi,r15
    0x25a21e4: call   1e735c0 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitBuildDisabled> std::__1::shared_ptr<GameEffects::Effects::PlayerUnitBuildDisabled>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> const&)@plt>
    0x25a21e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a21ee: test   rdi,rdi
    0x25a21f1: je     25a2216
    0x25a21f3: mov    rsi,r14
    0x25a21f6: call   1e389a0 <GameEffects::Effects::PlayerUnitBuildDisabled::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a21fb: mov    rax,QWORD PTR [rsp+0x10]
    0x25a2200: mov    QWORD PTR [rbx],rax
    0x25a2203: mov    rax,QWORD PTR [rsp+0x18]
    0x25a2208: mov    QWORD PTR [rbx+0x8],rax
    0x25a220c: xorps  xmm0,xmm0
    0x25a220f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a2214: jmp    25a221c
    0x25a2216: xorps  xmm0,xmm0
    0x25a2219: movups XMMWORD PTR [rbx],xmm0
    0x25a221c: lea    rdi,[rsp+0x10]
    0x25a2221: call   1ebc790 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitBuildDisabled>::~shared_ptr()@plt>
    0x25a2226: lea    rdi,[rsp+0x8]
    0x25a222b: call   1e13ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::~Allocator()@plt>
    0x25a2230: mov    rax,rbx
    0x25a2233: add    rsp,0x20
    0x25a2237: pop    rbx
    0x25a2238: pop    r14
    0x25a223a: pop    r15
    0x25a223c: ret
    0x25a223d: mov    rbx,rax
    0x25a2240: lea    rdi,[rsp+0x10]
    0x25a2245: call   1ebc790 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitBuildDisabled>::~shared_ptr()@plt>
    0x25a224a: jmp    25a224f
    0x25a224c: mov    rbx,rax
    0x25a224f: lea    rdi,[rsp+0x8]
    0x25a2254: call   1e13ef0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::~Allocator()@plt>
    0x25a2259: mov    rdi,rbx
    0x25a225c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a21c0";
}
// XP2 pending 0x25a2270
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitBuildDisabled>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a2270: xor    eax,eax
    0x25a2272: cmp    QWORD PTR [rsi],0x0
    0x25a2276: sete   al
    0x25a2279: lea    eax,[rax+rax*4]
    0x25a227c: ret
    */
    throw "TODO: reconstruct 0x25a2270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>
// XP2 pending 0x24f9230
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::EffectFactory() {
    /* XP2 assembly
    0x24f9230: push   r14
    0x24f9232: push   rbx
    0x24f9233: push   rax
    0x24f9234: mov    rbx,rdi
    0x24f9237: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f923c: mov    rax,QWORD PTR [rip+0x1627d2d]        # 3b20f70 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>+0x99d08>
    0x24f9243: add    rax,0x10
    0x24f9247: mov    QWORD PTR [rbx],rax
    0x24f924a: lea    rdi,[rip+0x9a25a7]        # 2e9b7f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60c8>
    0x24f9251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f9256: mov    DWORD PTR [rbx+0x8],eax
    0x24f9259: add    rsp,0x8
    0x24f925d: pop    rbx
    0x24f925e: pop    r14
    0x24f9260: ret
    0x24f9261: mov    r14,rax
    0x24f9264: mov    rdi,rbx
    0x24f9267: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f926c: mov    rdi,r14
    0x24f926f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f9230";
}
// XP2 pending 0x24f9350
GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::~EffectFactory() {
    /* XP2 assembly
    0x24f9350: push   rbx
    0x24f9351: mov    rbx,rdi
    0x24f9354: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f9359: mov    rdi,rbx
    0x24f935c: pop    rbx
    0x24f935d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f9350";
}
// XP2 pending 0x24f9370
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::GetTypeId() const {
    /* XP2 assembly
    0x24f9370: mov    eax,DWORD PTR [rdi+0x8]
    0x24f9373: ret
    */
    throw "TODO: reconstruct 0x24f9370";
}
// XP2 pending 0x24f9380
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::GetTypeName() const {
    /* XP2 assembly
    0x24f9380: lea    rax,[rip+0x9a2471]        # 2e9b7f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60c8>
    0x24f9387: ret
    */
    throw "TODO: reconstruct 0x24f9380";
}
// XP2 pending 0x24f9390
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f9390: ret
    */
    throw "TODO: reconstruct 0x24f9390";
}
// XP2 pending 0x24f93a0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f93a0: mov    al,0x1
    0x24f93a2: ret
    */
    throw "TODO: reconstruct 0x24f93a0";
}
// XP2 pending 0x24f93b0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f93b0: push   r15
    0x24f93b2: push   r14
    0x24f93b4: push   rbx
    0x24f93b5: sub    rsp,0x20
    0x24f93b9: mov    r14,rdx
    0x24f93bc: mov    rbx,rdi
    0x24f93bf: lea    r15,[rsp+0x8]
    0x24f93c4: mov    rdi,r15
    0x24f93c7: call   1f858d0 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::Allocator()@plt>
    0x24f93cc: lea    rdi,[rsp+0x10]
    0x24f93d1: mov    rsi,r15
    0x24f93d4: call   1e5de30 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> std::__1::shared_ptr<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>>(GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> const&)@plt>
    0x24f93d9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f93de: test   rdi,rdi
    0x24f93e1: je     24f9406
    0x24f93e3: mov    rsi,r14
    0x24f93e6: call   1efc410 <GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f93eb: mov    rax,QWORD PTR [rsp+0x10]
    0x24f93f0: mov    QWORD PTR [rbx],rax
    0x24f93f3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f93f8: mov    QWORD PTR [rbx+0x8],rax
    0x24f93fc: xorps  xmm0,xmm0
    0x24f93ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f9404: jmp    24f940c
    0x24f9406: xorps  xmm0,xmm0
    0x24f9409: movups XMMWORD PTR [rbx],xmm0
    0x24f940c: lea    rdi,[rsp+0x10]
    0x24f9411: call   1e8f840 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::~shared_ptr()@plt>
    0x24f9416: lea    rdi,[rsp+0x8]
    0x24f941b: call   1ebf680 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::~Allocator()@plt>
    0x24f9420: mov    rax,rbx
    0x24f9423: add    rsp,0x20
    0x24f9427: pop    rbx
    0x24f9428: pop    r14
    0x24f942a: pop    r15
    0x24f942c: ret
    0x24f942d: mov    rbx,rax
    0x24f9430: lea    rdi,[rsp+0x10]
    0x24f9435: call   1e8f840 <std::__1::shared_ptr<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::~shared_ptr()@plt>
    0x24f943a: jmp    24f943f
    0x24f943c: mov    rbx,rax
    0x24f943f: lea    rdi,[rsp+0x8]
    0x24f9444: call   1ebf680 <GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::~Allocator()@plt>
    0x24f9449: mov    rdi,rbx
    0x24f944c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f93b0";
}
// XP2 pending 0x24f9460
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f9460: xor    eax,eax
    0x24f9462: cmp    QWORD PTR [rsi],0x0
    0x24f9466: sete   al
    0x24f9469: lea    eax,[rax+rax*4]
    0x24f946c: ret
    */
    throw "TODO: reconstruct 0x24f9460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>
// XP2 pending 0x24f9790
GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::EffectFactory() {
    /* XP2 assembly
    0x24f9790: push   r14
    0x24f9792: push   rbx
    0x24f9793: push   rax
    0x24f9794: mov    rbx,rdi
    0x24f9797: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f979c: mov    rax,QWORD PTR [rip+0x16253bd]        # 3b1eb60 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>+0x97838>
    0x24f97a3: add    rax,0x10
    0x24f97a7: mov    QWORD PTR [rbx],rax
    0x24f97aa: lea    rdi,[rip+0x9a206a]        # 2e9b81b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60eb>
    0x24f97b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f97b6: mov    DWORD PTR [rbx+0x8],eax
    0x24f97b9: add    rsp,0x8
    0x24f97bd: pop    rbx
    0x24f97be: pop    r14
    0x24f97c0: ret
    0x24f97c1: mov    r14,rax
    0x24f97c4: mov    rdi,rbx
    0x24f97c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f97cc: mov    rdi,r14
    0x24f97cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f9790";
}
// XP2 pending 0x24f98b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::~EffectFactory() {
    /* XP2 assembly
    0x24f98b0: push   rbx
    0x24f98b1: mov    rbx,rdi
    0x24f98b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f98b9: mov    rdi,rbx
    0x24f98bc: pop    rbx
    0x24f98bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f98b0";
}
// XP2 pending 0x24f98d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::GetTypeId() const {
    /* XP2 assembly
    0x24f98d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24f98d3: ret
    */
    throw "TODO: reconstruct 0x24f98d0";
}
// XP2 pending 0x24f98e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::GetTypeName() const {
    /* XP2 assembly
    0x24f98e0: lea    rax,[rip+0x9a1f34]        # 2e9b81b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60eb>
    0x24f98e7: ret
    */
    throw "TODO: reconstruct 0x24f98e0";
}
// XP2 pending 0x24f98f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f98f0: ret
    */
    throw "TODO: reconstruct 0x24f98f0";
}
// XP2 pending 0x24f9900
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f9900: mov    al,0x1
    0x24f9902: ret
    */
    throw "TODO: reconstruct 0x24f9900";
}
// XP2 pending 0x24f9910
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f9910: push   r15
    0x24f9912: push   r14
    0x24f9914: push   rbx
    0x24f9915: sub    rsp,0x20
    0x24f9919: mov    r14,rdx
    0x24f991c: mov    rbx,rdi
    0x24f991f: lea    r15,[rsp+0x8]
    0x24f9924: mov    rdi,r15
    0x24f9927: call   1fa2910 <GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>::Allocator()@plt>
    0x24f992c: lea    rdi,[rsp+0x10]
    0x24f9931: mov    rsi,r15
    0x24f9934: call   1f90a70 <std::__1::shared_ptr<GameEffects::Effects::PurchaseProductionInCity> std::__1::shared_ptr<GameEffects::Effects::PurchaseProductionInCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> const&)@plt>
    0x24f9939: cmp    QWORD PTR [rsp+0x10],0x0
    0x24f993f: je     24f9964
    0x24f9941: mov    rsi,r14
    0x24f9944: call   1f3a850 <GameEffects::Effects::PurchaseProductionInCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f9949: mov    rax,QWORD PTR [rsp+0x10]
    0x24f994e: mov    QWORD PTR [rbx],rax
    0x24f9951: mov    rax,QWORD PTR [rsp+0x18]
    0x24f9956: mov    QWORD PTR [rbx+0x8],rax
    0x24f995a: xorps  xmm0,xmm0
    0x24f995d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f9962: jmp    24f996a
    0x24f9964: xorps  xmm0,xmm0
    0x24f9967: movups XMMWORD PTR [rbx],xmm0
    0x24f996a: lea    rdi,[rsp+0x10]
    0x24f996f: call   1f9ee20 <std::__1::shared_ptr<GameEffects::Effects::PurchaseProductionInCity>::~shared_ptr()@plt>
    0x24f9974: lea    rdi,[rsp+0x8]
    0x24f9979: call   1f21140 <GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>::~Allocator()@plt>
    0x24f997e: mov    rax,rbx
    0x24f9981: add    rsp,0x20
    0x24f9985: pop    rbx
    0x24f9986: pop    r14
    0x24f9988: pop    r15
    0x24f998a: ret
    0x24f998b: mov    rbx,rax
    0x24f998e: lea    rdi,[rsp+0x10]
    0x24f9993: call   1f9ee20 <std::__1::shared_ptr<GameEffects::Effects::PurchaseProductionInCity>::~shared_ptr()@plt>
    0x24f9998: jmp    24f999d
    0x24f999a: mov    rbx,rax
    0x24f999d: lea    rdi,[rsp+0x8]
    0x24f99a2: call   1f21140 <GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>::~Allocator()@plt>
    0x24f99a7: mov    rdi,rbx
    0x24f99aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f9910";
}
// XP2 pending 0x24f99b0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f99b0: xor    eax,eax
    0x24f99b2: cmp    QWORD PTR [rsi],0x0
    0x24f99b6: sete   al
    0x24f99b9: lea    eax,[rax+rax*4]
    0x24f99bc: ret
    */
    throw "TODO: reconstruct 0x24f99b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>
// XP2 pending 0x25a25a0
GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::EffectFactory() {
    /* XP2 assembly
    0x25a25a0: push   r14
    0x25a25a2: push   rbx
    0x25a25a3: push   rax
    0x25a25a4: mov    rbx,rdi
    0x25a25a7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a25ac: mov    rax,QWORD PTR [rip+0x15670d5]        # 3b09688 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>+0x718a0>
    0x25a25b3: add    rax,0x10
    0x25a25b7: mov    QWORD PTR [rbx],rax
    0x25a25ba: lea    rdi,[rip+0x8fcfcc]        # 2e9f58d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e5d>
    0x25a25c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a25c6: mov    DWORD PTR [rbx+0x8],eax
    0x25a25c9: add    rsp,0x8
    0x25a25cd: pop    rbx
    0x25a25ce: pop    r14
    0x25a25d0: ret
    0x25a25d1: mov    r14,rax
    0x25a25d4: mov    rdi,rbx
    0x25a25d7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a25dc: mov    rdi,r14
    0x25a25df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a25a0";
}
// XP2 pending 0x25a26c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::~EffectFactory() {
    /* XP2 assembly
    0x25a26c0: push   rbx
    0x25a26c1: mov    rbx,rdi
    0x25a26c4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a26c9: mov    rdi,rbx
    0x25a26cc: pop    rbx
    0x25a26cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a26c0";
}
// XP2 pending 0x25a26e0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::GetTypeId() const {
    /* XP2 assembly
    0x25a26e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25a26e3: ret
    */
    throw "TODO: reconstruct 0x25a26e0";
}
// XP2 pending 0x25a26f0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::GetTypeName() const {
    /* XP2 assembly
    0x25a26f0: lea    rax,[rip+0x8fce96]        # 2e9f58d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e5d>
    0x25a26f7: ret
    */
    throw "TODO: reconstruct 0x25a26f0";
}
// XP2 pending 0x25a2700
void GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a2700: mov    rdi,rsi
    0x25a2703: jmp    1e0e350 <GameEffects::Effects::ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25a2700";
}
// XP2 pending 0x25a2710
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a2710: mov    al,0x1
    0x25a2712: ret
    */
    throw "TODO: reconstruct 0x25a2710";
}
// XP2 pending 0x25a2720
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a2720: push   r15
    0x25a2722: push   r14
    0x25a2724: push   rbx
    0x25a2725: sub    rsp,0x20
    0x25a2729: mov    r14,rdx
    0x25a272c: mov    rbx,rdi
    0x25a272f: lea    r15,[rsp+0x8]
    0x25a2734: mov    rdi,r15
    0x25a2737: call   1f96c90 <GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::Allocator()@plt>
    0x25a273c: lea    rdi,[rsp+0x10]
    0x25a2741: mov    rsi,r15
    0x25a2744: call   1f808d0 <std::__1::shared_ptr<GameEffects::Effects::ReplaceGovernmentSlotType> std::__1::shared_ptr<GameEffects::Effects::ReplaceGovernmentSlotType>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>>(GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> const&)@plt>
    0x25a2749: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a274e: test   rdi,rdi
    0x25a2751: je     25a2776
    0x25a2753: mov    rsi,r14
    0x25a2756: call   1eb8fd0 <GameEffects::Effects::ReplaceGovernmentSlotType::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a275b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a2760: mov    QWORD PTR [rbx],rax
    0x25a2763: mov    rax,QWORD PTR [rsp+0x18]
    0x25a2768: mov    QWORD PTR [rbx+0x8],rax
    0x25a276c: xorps  xmm0,xmm0
    0x25a276f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a2774: jmp    25a277c
    0x25a2776: xorps  xmm0,xmm0
    0x25a2779: movups XMMWORD PTR [rbx],xmm0
    0x25a277c: lea    rdi,[rsp+0x10]
    0x25a2781: call   1eb8f70 <std::__1::shared_ptr<GameEffects::Effects::ReplaceGovernmentSlotType>::~shared_ptr()@plt>
    0x25a2786: lea    rdi,[rsp+0x8]
    0x25a278b: call   1f675e0 <GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::~Allocator()@plt>
    0x25a2790: mov    rax,rbx
    0x25a2793: add    rsp,0x20
    0x25a2797: pop    rbx
    0x25a2798: pop    r14
    0x25a279a: pop    r15
    0x25a279c: ret
    0x25a279d: mov    rbx,rax
    0x25a27a0: lea    rdi,[rsp+0x10]
    0x25a27a5: call   1eb8f70 <std::__1::shared_ptr<GameEffects::Effects::ReplaceGovernmentSlotType>::~shared_ptr()@plt>
    0x25a27aa: jmp    25a27af
    0x25a27ac: mov    rbx,rax
    0x25a27af: lea    rdi,[rsp+0x8]
    0x25a27b4: call   1f675e0 <GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::~Allocator()@plt>
    0x25a27b9: mov    rdi,rbx
    0x25a27bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a2720";
}
// XP2 pending 0x25a27d0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::ReplaceGovernmentSlotType>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a27d0: xor    eax,eax
    0x25a27d2: cmp    QWORD PTR [rsi],0x0
    0x25a27d6: sete   al
    0x25a27d9: lea    eax,[rax+rax*4]
    0x25a27dc: ret
    */
    throw "TODO: reconstruct 0x25a27d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>
// XP2 pending 0x24f9ce0
GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::EffectFactory() {
    /* XP2 assembly
    0x24f9ce0: push   r14
    0x24f9ce2: push   rbx
    0x24f9ce3: push   rax
    0x24f9ce4: mov    rbx,rdi
    0x24f9ce7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24f9cec: mov    rax,QWORD PTR [rip+0x16101a5]        # 3b09e98 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>+0x82ab0>
    0x24f9cf3: add    rax,0x10
    0x24f9cf7: mov    QWORD PTR [rbx],rax
    0x24f9cfa: lea    rdi,[rip+0x9a1b3d]        # 2e9b83e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x610e>
    0x24f9d01: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24f9d06: mov    DWORD PTR [rbx+0x8],eax
    0x24f9d09: add    rsp,0x8
    0x24f9d0d: pop    rbx
    0x24f9d0e: pop    r14
    0x24f9d10: ret
    0x24f9d11: mov    r14,rax
    0x24f9d14: mov    rdi,rbx
    0x24f9d17: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f9d1c: mov    rdi,r14
    0x24f9d1f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f9ce0";
}
// XP2 pending 0x24f9e00
GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::~EffectFactory() {
    /* XP2 assembly
    0x24f9e00: push   rbx
    0x24f9e01: mov    rbx,rdi
    0x24f9e04: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24f9e09: mov    rdi,rbx
    0x24f9e0c: pop    rbx
    0x24f9e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24f9e00";
}
// XP2 pending 0x24f9e20
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::GetTypeId() const {
    /* XP2 assembly
    0x24f9e20: mov    eax,DWORD PTR [rdi+0x8]
    0x24f9e23: ret
    */
    throw "TODO: reconstruct 0x24f9e20";
}
// XP2 pending 0x24f9e30
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::GetTypeName() const {
    /* XP2 assembly
    0x24f9e30: lea    rax,[rip+0x9a1a07]        # 2e9b83e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x610e>
    0x24f9e37: ret
    */
    throw "TODO: reconstruct 0x24f9e30";
}
// XP2 pending 0x24f9e40
void GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24f9e40: ret
    */
    throw "TODO: reconstruct 0x24f9e40";
}
// XP2 pending 0x24f9e50
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24f9e50: mov    al,0x1
    0x24f9e52: ret
    */
    throw "TODO: reconstruct 0x24f9e50";
}
// XP2 pending 0x24f9e60
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24f9e60: push   r15
    0x24f9e62: push   r14
    0x24f9e64: push   rbx
    0x24f9e65: sub    rsp,0x20
    0x24f9e69: mov    r14,rdx
    0x24f9e6c: mov    rbx,rdi
    0x24f9e6f: lea    r15,[rsp+0x8]
    0x24f9e74: mov    rdi,r15
    0x24f9e77: call   1e41470 <GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>::Allocator()@plt>
    0x24f9e7c: lea    rdi,[rsp+0x10]
    0x24f9e81: mov    rsi,r15
    0x24f9e84: call   1e8d680 <std::__1::shared_ptr<GameEffects::Effects::RestoreUnitMovement> std::__1::shared_ptr<GameEffects::Effects::RestoreUnitMovement>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>>(GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> const&)@plt>
    0x24f9e89: mov    rdi,QWORD PTR [rsp+0x10]
    0x24f9e8e: test   rdi,rdi
    0x24f9e91: je     24f9eb6
    0x24f9e93: mov    rsi,r14
    0x24f9e96: call   1e29890 <GameEffects::Effects::RestoreUnitMovement::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24f9e9b: mov    rax,QWORD PTR [rsp+0x10]
    0x24f9ea0: mov    QWORD PTR [rbx],rax
    0x24f9ea3: mov    rax,QWORD PTR [rsp+0x18]
    0x24f9ea8: mov    QWORD PTR [rbx+0x8],rax
    0x24f9eac: xorps  xmm0,xmm0
    0x24f9eaf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24f9eb4: jmp    24f9ebc
    0x24f9eb6: xorps  xmm0,xmm0
    0x24f9eb9: movups XMMWORD PTR [rbx],xmm0
    0x24f9ebc: lea    rdi,[rsp+0x10]
    0x24f9ec1: call   1f46220 <std::__1::shared_ptr<GameEffects::Effects::RestoreUnitMovement>::~shared_ptr()@plt>
    0x24f9ec6: lea    rdi,[rsp+0x8]
    0x24f9ecb: call   1eaeb60 <GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>::~Allocator()@plt>
    0x24f9ed0: mov    rax,rbx
    0x24f9ed3: add    rsp,0x20
    0x24f9ed7: pop    rbx
    0x24f9ed8: pop    r14
    0x24f9eda: pop    r15
    0x24f9edc: ret
    0x24f9edd: mov    rbx,rax
    0x24f9ee0: lea    rdi,[rsp+0x10]
    0x24f9ee5: call   1f46220 <std::__1::shared_ptr<GameEffects::Effects::RestoreUnitMovement>::~shared_ptr()@plt>
    0x24f9eea: jmp    24f9eef
    0x24f9eec: mov    rbx,rax
    0x24f9eef: lea    rdi,[rsp+0x8]
    0x24f9ef4: call   1eaeb60 <GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>::~Allocator()@plt>
    0x24f9ef9: mov    rdi,rbx
    0x24f9efc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24f9e60";
}
// XP2 pending 0x24f9f10
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::RestoreUnitMovement>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24f9f10: xor    eax,eax
    0x24f9f12: cmp    QWORD PTR [rsi],0x0
    0x24f9f16: sete   al
    0x24f9f19: lea    eax,[rax+rax*4]
    0x24f9f1c: ret
    */
    throw "TODO: reconstruct 0x24f9f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>
// XP2 pending 0x25a2b00
GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x25a2b00: push   r14
    0x25a2b02: push   rbx
    0x25a2b03: push   rax
    0x25a2b04: mov    rbx,rdi
    0x25a2b07: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a2b0c: mov    rax,QWORD PTR [rip+0x1571bad]        # 3b146c0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>+0x7c818>
    0x25a2b13: add    rax,0x10
    0x25a2b17: mov    QWORD PTR [rbx],rax
    0x25a2b1a: lea    rdi,[rip+0x8fcad6]        # 2e9f5f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ec7>
    0x25a2b21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a2b26: mov    DWORD PTR [rbx+0x8],eax
    0x25a2b29: add    rsp,0x8
    0x25a2b2d: pop    rbx
    0x25a2b2e: pop    r14
    0x25a2b30: ret
    0x25a2b31: mov    r14,rax
    0x25a2b34: mov    rdi,rbx
    0x25a2b37: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a2b3c: mov    rdi,r14
    0x25a2b3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a2b00";
}
// XP2 pending 0x25a2c20
GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x25a2c20: push   rbx
    0x25a2c21: mov    rbx,rdi
    0x25a2c24: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a2c29: mov    rdi,rbx
    0x25a2c2c: pop    rbx
    0x25a2c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a2c20";
}
// XP2 pending 0x25a2c40
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x25a2c40: mov    eax,DWORD PTR [rdi+0x8]
    0x25a2c43: ret
    */
    throw "TODO: reconstruct 0x25a2c40";
}
// XP2 pending 0x25a2c50
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x25a2c50: lea    rax,[rip+0x8fc9a0]        # 2e9f5f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ec7>
    0x25a2c57: ret
    */
    throw "TODO: reconstruct 0x25a2c50";
}
// XP2 pending 0x25a2c60
void GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a2c60: mov    rdi,rsi
    0x25a2c63: jmp    1f24e60 <GameEffects::Effects::RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25a2c60";
}
// XP2 pending 0x25a2c70
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a2c70: mov    al,0x1
    0x25a2c72: ret
    */
    throw "TODO: reconstruct 0x25a2c70";
}
// XP2 pending 0x25a2c80
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a2c80: push   r15
    0x25a2c82: push   r14
    0x25a2c84: push   rbx
    0x25a2c85: sub    rsp,0x20
    0x25a2c89: mov    r14,rdx
    0x25a2c8c: mov    rbx,rdi
    0x25a2c8f: lea    r15,[rsp+0x8]
    0x25a2c94: mov    rdi,r15
    0x25a2c97: call   1f2ea70 <GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>::Allocator()@plt>
    0x25a2c9c: lea    rdi,[rsp+0x10]
    0x25a2ca1: mov    rsi,r15
    0x25a2ca4: call   1eb4f40 <std::__1::shared_ptr<GameEffects::Effects::RiverAdjacency> std::__1::shared_ptr<GameEffects::Effects::RiverAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> const&)@plt>
    0x25a2ca9: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a2cae: test   rdi,rdi
    0x25a2cb1: je     25a2cd6
    0x25a2cb3: mov    rsi,r14
    0x25a2cb6: call   1f7a9a0 <GameEffects::Effects::RiverAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a2cbb: mov    rax,QWORD PTR [rsp+0x10]
    0x25a2cc0: mov    QWORD PTR [rbx],rax
    0x25a2cc3: mov    rax,QWORD PTR [rsp+0x18]
    0x25a2cc8: mov    QWORD PTR [rbx+0x8],rax
    0x25a2ccc: xorps  xmm0,xmm0
    0x25a2ccf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a2cd4: jmp    25a2cdc
    0x25a2cd6: xorps  xmm0,xmm0
    0x25a2cd9: movups XMMWORD PTR [rbx],xmm0
    0x25a2cdc: lea    rdi,[rsp+0x10]
    0x25a2ce1: call   1e41a50 <std::__1::shared_ptr<GameEffects::Effects::RiverAdjacency>::~shared_ptr()@plt>
    0x25a2ce6: lea    rdi,[rsp+0x8]
    0x25a2ceb: call   1e2d920 <GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>::~Allocator()@plt>
    0x25a2cf0: mov    rax,rbx
    0x25a2cf3: add    rsp,0x20
    0x25a2cf7: pop    rbx
    0x25a2cf8: pop    r14
    0x25a2cfa: pop    r15
    0x25a2cfc: ret
    0x25a2cfd: mov    rbx,rax
    0x25a2d00: lea    rdi,[rsp+0x10]
    0x25a2d05: call   1e41a50 <std::__1::shared_ptr<GameEffects::Effects::RiverAdjacency>::~shared_ptr()@plt>
    0x25a2d0a: jmp    25a2d0f
    0x25a2d0c: mov    rbx,rax
    0x25a2d0f: lea    rdi,[rsp+0x8]
    0x25a2d14: call   1e2d920 <GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>::~Allocator()@plt>
    0x25a2d19: mov    rdi,rbx
    0x25a2d1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a2c80";
}
// XP2 pending 0x25a2d30
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a2d30: xor    eax,eax
    0x25a2d32: cmp    QWORD PTR [rsi],0x0
    0x25a2d36: sete   al
    0x25a2d39: lea    eax,[rax+rax*4]
    0x25a2d3c: ret
    */
    throw "TODO: reconstruct 0x25a2d30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>
// XP2 pending 0x24fa240
GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::EffectFactory() {
    /* XP2 assembly
    0x24fa240: push   r14
    0x24fa242: push   rbx
    0x24fa243: push   rax
    0x24fa244: mov    rbx,rdi
    0x24fa247: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24fa24c: mov    rax,QWORD PTR [rip+0x161cd5d]        # 3b16fb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>+0x8fb08>
    0x24fa253: add    rax,0x10
    0x24fa257: mov    QWORD PTR [rbx],rax
    0x24fa25a: lea    rdi,[rip+0x9a1607]        # 2e9b868 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6138>
    0x24fa261: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fa266: mov    DWORD PTR [rbx+0x8],eax
    0x24fa269: add    rsp,0x8
    0x24fa26d: pop    rbx
    0x24fa26e: pop    r14
    0x24fa270: ret
    0x24fa271: mov    r14,rax
    0x24fa274: mov    rdi,rbx
    0x24fa277: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fa27c: mov    rdi,r14
    0x24fa27f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fa240";
}
// XP2 pending 0x24fa360
GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::~EffectFactory() {
    /* XP2 assembly
    0x24fa360: push   rbx
    0x24fa361: mov    rbx,rdi
    0x24fa364: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fa369: mov    rdi,rbx
    0x24fa36c: pop    rbx
    0x24fa36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fa360";
}
// XP2 pending 0x24fa380
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::GetTypeId() const {
    /* XP2 assembly
    0x24fa380: mov    eax,DWORD PTR [rdi+0x8]
    0x24fa383: ret
    */
    throw "TODO: reconstruct 0x24fa380";
}
// XP2 pending 0x24fa390
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::GetTypeName() const {
    /* XP2 assembly
    0x24fa390: lea    rax,[rip+0x9a14d1]        # 2e9b868 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6138>
    0x24fa397: ret
    */
    throw "TODO: reconstruct 0x24fa390";
}
// XP2 pending 0x24fa3a0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24fa3a0: ret
    */
    throw "TODO: reconstruct 0x24fa3a0";
}
// XP2 pending 0x24fa3b0
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24fa3b0: mov    al,0x1
    0x24fa3b2: ret
    */
    throw "TODO: reconstruct 0x24fa3b0";
}
// XP2 pending 0x24fa3c0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24fa3c0: push   r15
    0x24fa3c2: push   r14
    0x24fa3c4: push   rbx
    0x24fa3c5: sub    rsp,0x20
    0x24fa3c9: mov    r14,rdx
    0x24fa3cc: mov    rbx,rdi
    0x24fa3cf: lea    r15,[rsp+0x8]
    0x24fa3d4: mov    rdi,r15
    0x24fa3d7: call   1eb8c60 <GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::Allocator()@plt>
    0x24fa3dc: lea    rdi,[rsp+0x10]
    0x24fa3e1: mov    rsi,r15
    0x24fa3e4: call   1e51590 <std::__1::shared_ptr<GameEffects::Effects::StealPopOnPlotToCreateUnit> std::__1::shared_ptr<GameEffects::Effects::StealPopOnPlotToCreateUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>>(GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> const&)@plt>
    0x24fa3e9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24fa3ee: test   rdi,rdi
    0x24fa3f1: je     24fa416
    0x24fa3f3: mov    rsi,r14
    0x24fa3f6: call   1eace70 <GameEffects::Effects::StealPopOnPlotToCreateUnit::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24fa3fb: mov    rax,QWORD PTR [rsp+0x10]
    0x24fa400: mov    QWORD PTR [rbx],rax
    0x24fa403: mov    rax,QWORD PTR [rsp+0x18]
    0x24fa408: mov    QWORD PTR [rbx+0x8],rax
    0x24fa40c: xorps  xmm0,xmm0
    0x24fa40f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24fa414: jmp    24fa41c
    0x24fa416: xorps  xmm0,xmm0
    0x24fa419: movups XMMWORD PTR [rbx],xmm0
    0x24fa41c: lea    rdi,[rsp+0x10]
    0x24fa421: call   1f49d60 <std::__1::shared_ptr<GameEffects::Effects::StealPopOnPlotToCreateUnit>::~shared_ptr()@plt>
    0x24fa426: lea    rdi,[rsp+0x8]
    0x24fa42b: call   1e9f350 <GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::~Allocator()@plt>
    0x24fa430: mov    rax,rbx
    0x24fa433: add    rsp,0x20
    0x24fa437: pop    rbx
    0x24fa438: pop    r14
    0x24fa43a: pop    r15
    0x24fa43c: ret
    0x24fa43d: mov    rbx,rax
    0x24fa440: lea    rdi,[rsp+0x10]
    0x24fa445: call   1f49d60 <std::__1::shared_ptr<GameEffects::Effects::StealPopOnPlotToCreateUnit>::~shared_ptr()@plt>
    0x24fa44a: jmp    24fa44f
    0x24fa44c: mov    rbx,rax
    0x24fa44f: lea    rdi,[rsp+0x8]
    0x24fa454: call   1e9f350 <GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::~Allocator()@plt>
    0x24fa459: mov    rdi,rbx
    0x24fa45c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fa3c0";
}
// XP2 pending 0x24fa470
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::StealPopOnPlotToCreateUnit>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24fa470: xor    eax,eax
    0x24fa472: cmp    QWORD PTR [rsi],0x0
    0x24fa476: sete   al
    0x24fa479: lea    eax,[rax+rax*4]
    0x24fa47c: ret
    */
    throw "TODO: reconstruct 0x24fa470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>
// XP2 pending 0x25a30c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::EffectFactory() {
    /* XP2 assembly
    0x25a30c0: push   r14
    0x25a30c2: push   rbx
    0x25a30c3: push   rax
    0x25a30c4: mov    rbx,rdi
    0x25a30c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a30cc: mov    rax,QWORD PTR [rip+0x1578cdd]        # 3b1bdb0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>+0x83e48>
    0x25a30d3: add    rax,0x10
    0x25a30d7: mov    QWORD PTR [rbx],rax
    0x25a30da: lea    rdi,[rip+0x870a82]        # 2e13b63 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20b3>
    0x25a30e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a30e6: mov    DWORD PTR [rbx+0x8],eax
    0x25a30e9: add    rsp,0x8
    0x25a30ed: pop    rbx
    0x25a30ee: pop    r14
    0x25a30f0: ret
    0x25a30f1: mov    r14,rax
    0x25a30f4: mov    rdi,rbx
    0x25a30f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a30fc: mov    rdi,r14
    0x25a30ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a30c0";
}
// XP2 pending 0x25a31e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::~EffectFactory() {
    /* XP2 assembly
    0x25a31e0: push   rbx
    0x25a31e1: mov    rbx,rdi
    0x25a31e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a31e9: mov    rdi,rbx
    0x25a31ec: pop    rbx
    0x25a31ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a31e0";
}
// XP2 pending 0x25a3200
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::GetTypeId() const {
    /* XP2 assembly
    0x25a3200: mov    eax,DWORD PTR [rdi+0x8]
    0x25a3203: ret
    */
    throw "TODO: reconstruct 0x25a3200";
}
// XP2 pending 0x25a3210
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::GetTypeName() const {
    /* XP2 assembly
    0x25a3210: lea    rax,[rip+0x87094c]        # 2e13b63 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20b3>
    0x25a3217: ret
    */
    throw "TODO: reconstruct 0x25a3210";
}
// XP2 pending 0x25a3220
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a3220: mov    rdi,rsi
    0x25a3223: jmp    1fb2aa0 <GameEffects::Effects::TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25a3220";
}
// XP2 pending 0x25a3230
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a3230: mov    al,0x1
    0x25a3232: ret
    */
    throw "TODO: reconstruct 0x25a3230";
}
// XP2 pending 0x25a3240
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a3240: push   r15
    0x25a3242: push   r14
    0x25a3244: push   rbx
    0x25a3245: sub    rsp,0x20
    0x25a3249: mov    r14,rdx
    0x25a324c: mov    rbx,rdi
    0x25a324f: lea    r15,[rsp+0x8]
    0x25a3254: mov    rdi,r15
    0x25a3257: call   1f11a70 <GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>::Allocator()@plt>
    0x25a325c: lea    rdi,[rsp+0x10]
    0x25a3261: mov    rsi,r15
    0x25a3264: call   1e0dc30 <std::__1::shared_ptr<GameEffects::Effects::TerrainAdjacency> std::__1::shared_ptr<GameEffects::Effects::TerrainAdjacency>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>>(GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> const&)@plt>
    0x25a3269: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a326e: test   rdi,rdi
    0x25a3271: je     25a3296
    0x25a3273: mov    rsi,r14
    0x25a3276: call   1e26f80 <GameEffects::Effects::TerrainAdjacency::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a327b: mov    rax,QWORD PTR [rsp+0x10]
    0x25a3280: mov    QWORD PTR [rbx],rax
    0x25a3283: mov    rax,QWORD PTR [rsp+0x18]
    0x25a3288: mov    QWORD PTR [rbx+0x8],rax
    0x25a328c: xorps  xmm0,xmm0
    0x25a328f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a3294: jmp    25a329c
    0x25a3296: xorps  xmm0,xmm0
    0x25a3299: movups XMMWORD PTR [rbx],xmm0
    0x25a329c: lea    rdi,[rsp+0x10]
    0x25a32a1: call   1e947d0 <std::__1::shared_ptr<GameEffects::Effects::TerrainAdjacency>::~shared_ptr()@plt>
    0x25a32a6: lea    rdi,[rsp+0x8]
    0x25a32ab: call   1f1c780 <GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>::~Allocator()@plt>
    0x25a32b0: mov    rax,rbx
    0x25a32b3: add    rsp,0x20
    0x25a32b7: pop    rbx
    0x25a32b8: pop    r14
    0x25a32ba: pop    r15
    0x25a32bc: ret
    0x25a32bd: mov    rbx,rax
    0x25a32c0: lea    rdi,[rsp+0x10]
    0x25a32c5: call   1e947d0 <std::__1::shared_ptr<GameEffects::Effects::TerrainAdjacency>::~shared_ptr()@plt>
    0x25a32ca: jmp    25a32cf
    0x25a32cc: mov    rbx,rax
    0x25a32cf: lea    rdi,[rsp+0x8]
    0x25a32d4: call   1f1c780 <GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>::~Allocator()@plt>
    0x25a32d9: mov    rdi,rbx
    0x25a32dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a3240";
}
// XP2 pending 0x25a32f0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TerrainAdjacency>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a32f0: xor    eax,eax
    0x25a32f2: cmp    QWORD PTR [rsi],0x0
    0x25a32f6: sete   al
    0x25a32f9: lea    eax,[rax+rax*4]
    0x25a32fc: ret
    */
    throw "TODO: reconstruct 0x25a32f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>
// XP2 pending 0x25a3690
GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::EffectFactory() {
    /* XP2 assembly
    0x25a3690: push   r14
    0x25a3692: push   rbx
    0x25a3693: push   rax
    0x25a3694: mov    rbx,rdi
    0x25a3697: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a369c: mov    rax,QWORD PTR [rip+0x157759d]        # 3b1ac40 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>+0x82c18>
    0x25a36a3: add    rax,0x10
    0x25a36a7: mov    QWORD PTR [rbx],rax
    0x25a36aa: lea    rdi,[rip+0x8fbf5d]        # 2e9f60e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ede>
    0x25a36b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a36b6: mov    DWORD PTR [rbx+0x8],eax
    0x25a36b9: add    rsp,0x8
    0x25a36bd: pop    rbx
    0x25a36be: pop    r14
    0x25a36c0: ret
    0x25a36c1: mov    r14,rax
    0x25a36c4: mov    rdi,rbx
    0x25a36c7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a36cc: mov    rdi,r14
    0x25a36cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a3690";
}
// XP2 pending 0x25a37b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::~EffectFactory() {
    /* XP2 assembly
    0x25a37b0: push   rbx
    0x25a37b1: mov    rbx,rdi
    0x25a37b4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a37b9: mov    rdi,rbx
    0x25a37bc: pop    rbx
    0x25a37bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a37b0";
}
// XP2 pending 0x25a37d0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::GetTypeId() const {
    /* XP2 assembly
    0x25a37d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25a37d3: ret
    */
    throw "TODO: reconstruct 0x25a37d0";
}
// XP2 pending 0x25a37e0
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::GetTypeName() const {
    /* XP2 assembly
    0x25a37e0: lea    rax,[rip+0x8fbe27]        # 2e9f60e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ede>
    0x25a37e7: ret
    */
    throw "TODO: reconstruct 0x25a37e0";
}
// XP2 pending 0x25a37f0
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a37f0: ret
    */
    throw "TODO: reconstruct 0x25a37f0";
}
// XP2 pending 0x25a3800
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a3800: mov    al,0x1
    0x25a3802: ret
    */
    throw "TODO: reconstruct 0x25a3800";
}
// XP2 pending 0x25a3810
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a3810: push   r14
    0x25a3812: push   rbx
    0x25a3813: sub    rsp,0x28
    0x25a3817: mov    rbx,rdi
    0x25a381a: lea    r14,[rsp+0x8]
    0x25a381f: mov    rdi,r14
    0x25a3822: call   1ed8910 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>::Allocator()@plt>
    0x25a3827: lea    rdi,[rsp+0x10]
    0x25a382c: mov    rsi,r14
    0x25a382f: call   1e50a80 <std::__1::shared_ptr<GameEffects::Effects::TradeRouteCancel> std::__1::shared_ptr<GameEffects::Effects::TradeRouteCancel>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>>(GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> const&)@plt>
    0x25a3834: cmp    QWORD PTR [rsp+0x10],0x0
    0x25a383a: je     25a3857
    0x25a383c: mov    rax,QWORD PTR [rsp+0x10]
    0x25a3841: mov    QWORD PTR [rbx],rax
    0x25a3844: mov    rax,QWORD PTR [rsp+0x18]
    0x25a3849: mov    QWORD PTR [rbx+0x8],rax
    0x25a384d: xorps  xmm0,xmm0
    0x25a3850: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a3855: jmp    25a385d
    0x25a3857: xorps  xmm0,xmm0
    0x25a385a: movups XMMWORD PTR [rbx],xmm0
    0x25a385d: lea    rdi,[rsp+0x10]
    0x25a3862: call   1e5ac70 <std::__1::shared_ptr<GameEffects::Effects::TradeRouteCancel>::~shared_ptr()@plt>
    0x25a3867: lea    rdi,[rsp+0x8]
    0x25a386c: call   1f5c4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>::~Allocator()@plt>
    0x25a3871: mov    rax,rbx
    0x25a3874: add    rsp,0x28
    0x25a3878: pop    rbx
    0x25a3879: pop    r14
    0x25a387b: ret
    0x25a387c: mov    rbx,rax
    0x25a387f: lea    rdi,[rsp+0x8]
    0x25a3884: call   1f5c4a0 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>::~Allocator()@plt>
    0x25a3889: mov    rdi,rbx
    0x25a388c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a3810";
}
// XP2 pending 0x25a38a0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a38a0: xor    eax,eax
    0x25a38a2: cmp    QWORD PTR [rsi],0x0
    0x25a38a6: sete   al
    0x25a38a9: lea    eax,[rax+rax*4]
    0x25a38ac: ret
    */
    throw "TODO: reconstruct 0x25a38a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>
// XP2 pending 0x26212b0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::EffectFactory() {
    /* XP2 assembly
    0x26212b0: push   r14
    0x26212b2: push   rbx
    0x26212b3: push   rax
    0x26212b4: mov    rbx,rdi
    0x26212b7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x26212bc: mov    rax,QWORD PTR [rip+0x14e7b95]        # 3b08e58 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>+0x63020>
    0x26212c3: add    rax,0x10
    0x26212c7: mov    QWORD PTR [rbx],rax
    0x26212ca: lea    rdi,[rip+0x883342]        # 2ea4613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeee3>
    0x26212d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26212d6: mov    DWORD PTR [rbx+0x8],eax
    0x26212d9: add    rsp,0x8
    0x26212dd: pop    rbx
    0x26212de: pop    r14
    0x26212e0: ret
    0x26212e1: mov    r14,rax
    0x26212e4: mov    rdi,rbx
    0x26212e7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26212ec: mov    rdi,r14
    0x26212ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26212b0";
}
// XP2 pending 0x26213d0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::~EffectFactory() {
    /* XP2 assembly
    0x26213d0: push   rbx
    0x26213d1: mov    rbx,rdi
    0x26213d4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x26213d9: mov    rdi,rbx
    0x26213dc: pop    rbx
    0x26213dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x26213d0";
}
// XP2 pending 0x26213f0
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::GetTypeId() const {
    /* XP2 assembly
    0x26213f0: mov    eax,DWORD PTR [rdi+0x8]
    0x26213f3: ret
    */
    throw "TODO: reconstruct 0x26213f0";
}
// XP2 pending 0x2621400
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::GetTypeName() const {
    /* XP2 assembly
    0x2621400: lea    rax,[rip+0x88320c]        # 2ea4613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeee3>
    0x2621407: ret
    */
    throw "TODO: reconstruct 0x2621400";
}
// XP2 pending 0x2621410
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2621410: ret
    */
    throw "TODO: reconstruct 0x2621410";
}
// XP2 pending 0x2621420
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::GetSupportsRemove() const {
    /* XP2 assembly
    0x2621420: mov    al,0x1
    0x2621422: ret
    */
    throw "TODO: reconstruct 0x2621420";
}
// XP2 pending 0x2621430
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2621430: push   r15
    0x2621432: push   r14
    0x2621434: push   rbx
    0x2621435: sub    rsp,0x20
    0x2621439: mov    r14,rdx
    0x262143c: mov    rbx,rdi
    0x262143f: lea    r15,[rsp+0x8]
    0x2621444: mov    rdi,r15
    0x2621447: call   1e96d10 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>::Allocator()@plt>
    0x262144c: lea    rdi,[rsp+0x10]
    0x2621451: mov    rsi,r15
    0x2621454: call   1f0cc00 <std::__1::shared_ptr<GameEffects::Effects::TradeRouteDisable> std::__1::shared_ptr<GameEffects::Effects::TradeRouteDisable>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>>(GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> const&)@plt>
    0x2621459: mov    rdi,QWORD PTR [rsp+0x10]
    0x262145e: test   rdi,rdi
    0x2621461: je     2621486
    0x2621463: mov    rsi,r14
    0x2621466: call   1dfeb00 <GameEffects::Effects::TradeRouteDisable::Initialize(GameEffects::EffectParameters const&)@plt>
    0x262146b: mov    rax,QWORD PTR [rsp+0x10]
    0x2621470: mov    QWORD PTR [rbx],rax
    0x2621473: mov    rax,QWORD PTR [rsp+0x18]
    0x2621478: mov    QWORD PTR [rbx+0x8],rax
    0x262147c: xorps  xmm0,xmm0
    0x262147f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2621484: jmp    262148c
    0x2621486: xorps  xmm0,xmm0
    0x2621489: movups XMMWORD PTR [rbx],xmm0
    0x262148c: lea    rdi,[rsp+0x10]
    0x2621491: call   1e25db0 <std::__1::shared_ptr<GameEffects::Effects::TradeRouteDisable>::~shared_ptr()@plt>
    0x2621496: lea    rdi,[rsp+0x8]
    0x262149b: call   1e95dd0 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>::~Allocator()@plt>
    0x26214a0: mov    rax,rbx
    0x26214a3: add    rsp,0x20
    0x26214a7: pop    rbx
    0x26214a8: pop    r14
    0x26214aa: pop    r15
    0x26214ac: ret
    0x26214ad: mov    rbx,rax
    0x26214b0: lea    rdi,[rsp+0x10]
    0x26214b5: call   1e25db0 <std::__1::shared_ptr<GameEffects::Effects::TradeRouteDisable>::~shared_ptr()@plt>
    0x26214ba: jmp    26214bf
    0x26214bc: mov    rbx,rax
    0x26214bf: lea    rdi,[rsp+0x8]
    0x26214c4: call   1e95dd0 <GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>::~Allocator()@plt>
    0x26214c9: mov    rdi,rbx
    0x26214cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2621430";
}
// XP2 pending 0x26214e0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteDisable>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x26214e0: xor    eax,eax
    0x26214e2: cmp    QWORD PTR [rsi],0x0
    0x26214e6: sete   al
    0x26214e9: lea    eax,[rax+rax*4]
    0x26214ec: ret
    */
    throw "TODO: reconstruct 0x26214e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>
// XP2 pending 0x24fa8c0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::EffectFactory() {
    /* XP2 assembly
    0x24fa8c0: push   r14
    0x24fa8c2: push   rbx
    0x24fa8c3: push   rax
    0x24fa8c4: mov    rbx,rdi
    0x24fa8c7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24fa8cc: mov    rax,QWORD PTR [rip+0x161bf25]        # 3b167f8 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>+0x8f290>
    0x24fa8d3: add    rax,0x10
    0x24fa8d7: mov    QWORD PTR [rbx],rax
    0x24fa8da: lea    rdi,[rip+0x9a0fb7]        # 2e9b898 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6168>
    0x24fa8e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fa8e6: mov    DWORD PTR [rbx+0x8],eax
    0x24fa8e9: add    rsp,0x8
    0x24fa8ed: pop    rbx
    0x24fa8ee: pop    r14
    0x24fa8f0: ret
    0x24fa8f1: mov    r14,rax
    0x24fa8f4: mov    rdi,rbx
    0x24fa8f7: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fa8fc: mov    rdi,r14
    0x24fa8ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fa8c0";
}
// XP2 pending 0x24fa9e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::~EffectFactory() {
    /* XP2 assembly
    0x24fa9e0: push   rbx
    0x24fa9e1: mov    rbx,rdi
    0x24fa9e4: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fa9e9: mov    rdi,rbx
    0x24fa9ec: pop    rbx
    0x24fa9ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fa9e0";
}
// XP2 pending 0x24faa00
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::GetTypeId() const {
    /* XP2 assembly
    0x24faa00: mov    eax,DWORD PTR [rdi+0x8]
    0x24faa03: ret
    */
    throw "TODO: reconstruct 0x24faa00";
}
// XP2 pending 0x24faa10
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::GetTypeName() const {
    /* XP2 assembly
    0x24faa10: lea    rax,[rip+0x9a0e81]        # 2e9b898 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6168>
    0x24faa17: ret
    */
    throw "TODO: reconstruct 0x24faa10";
}
// XP2 pending 0x24faa20
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24faa20: mov    rdi,rsi
    0x24faa23: jmp    1eb4e30 <GameEffects::Effects::TreatCapitalAsHolyCity::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24faa20";
}
// XP2 pending 0x24faa30
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24faa30: mov    al,0x1
    0x24faa32: ret
    */
    throw "TODO: reconstruct 0x24faa30";
}
// XP2 pending 0x24faa40
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24faa40: push   r15
    0x24faa42: push   r14
    0x24faa44: push   rbx
    0x24faa45: sub    rsp,0x20
    0x24faa49: mov    r14,rdx
    0x24faa4c: mov    rbx,rdi
    0x24faa4f: lea    r15,[rsp+0x8]
    0x24faa54: mov    rdi,r15
    0x24faa57: call   1e9c540 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::Allocator()@plt>
    0x24faa5c: lea    rdi,[rsp+0x10]
    0x24faa61: mov    rsi,r15
    0x24faa64: call   1fb8210 <std::__1::shared_ptr<GameEffects::Effects::TreatCapitalAsHolyCity> std::__1::shared_ptr<GameEffects::Effects::TreatCapitalAsHolyCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> const&)@plt>
    0x24faa69: mov    rdi,QWORD PTR [rsp+0x10]
    0x24faa6e: test   rdi,rdi
    0x24faa71: je     24faa96
    0x24faa73: mov    rsi,r14
    0x24faa76: call   1e22620 <GameEffects::Effects::TreatCapitalAsHolyCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24faa7b: mov    rax,QWORD PTR [rsp+0x10]
    0x24faa80: mov    QWORD PTR [rbx],rax
    0x24faa83: mov    rax,QWORD PTR [rsp+0x18]
    0x24faa88: mov    QWORD PTR [rbx+0x8],rax
    0x24faa8c: xorps  xmm0,xmm0
    0x24faa8f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24faa94: jmp    24faa9c
    0x24faa96: xorps  xmm0,xmm0
    0x24faa99: movups XMMWORD PTR [rbx],xmm0
    0x24faa9c: lea    rdi,[rsp+0x10]
    0x24faaa1: call   1e051a0 <std::__1::shared_ptr<GameEffects::Effects::TreatCapitalAsHolyCity>::~shared_ptr()@plt>
    0x24faaa6: lea    rdi,[rsp+0x8]
    0x24faaab: call   1e4c4f0 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::~Allocator()@plt>
    0x24faab0: mov    rax,rbx
    0x24faab3: add    rsp,0x20
    0x24faab7: pop    rbx
    0x24faab8: pop    r14
    0x24faaba: pop    r15
    0x24faabc: ret
    0x24faabd: mov    rbx,rax
    0x24faac0: lea    rdi,[rsp+0x10]
    0x24faac5: call   1e051a0 <std::__1::shared_ptr<GameEffects::Effects::TreatCapitalAsHolyCity>::~shared_ptr()@plt>
    0x24faaca: jmp    24faacf
    0x24faacc: mov    rbx,rax
    0x24faacf: lea    rdi,[rsp+0x8]
    0x24faad4: call   1e4c4f0 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::~Allocator()@plt>
    0x24faad9: mov    rdi,rbx
    0x24faadc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24faa40";
}
// XP2 pending 0x24faaf0
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatCapitalAsHolyCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24faaf0: xor    eax,eax
    0x24faaf2: cmp    QWORD PTR [rsi],0x0
    0x24faaf6: sete   al
    0x24faaf9: lea    eax,[rax+rax*4]
    0x24faafc: ret
    */
    throw "TODO: reconstruct 0x24faaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>
// XP2 pending 0x25a3bf0
GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::EffectFactory() {
    /* XP2 assembly
    0x25a3bf0: push   r14
    0x25a3bf2: push   rbx
    0x25a3bf3: push   rax
    0x25a3bf4: mov    rbx,rdi
    0x25a3bf7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x25a3bfc: mov    rax,QWORD PTR [rip+0x15727ed]        # 3b163f0 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>+0x7e308>
    0x25a3c03: add    rax,0x10
    0x25a3c07: mov    QWORD PTR [rbx],rax
    0x25a3c0a: lea    rdi,[rip+0x8fba17]        # 2e9f628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ef8>
    0x25a3c11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25a3c16: mov    DWORD PTR [rbx+0x8],eax
    0x25a3c19: add    rsp,0x8
    0x25a3c1d: pop    rbx
    0x25a3c1e: pop    r14
    0x25a3c20: ret
    0x25a3c21: mov    r14,rax
    0x25a3c24: mov    rdi,rbx
    0x25a3c27: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a3c2c: mov    rdi,r14
    0x25a3c2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a3bf0";
}
// XP2 pending 0x25a3d10
GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::~EffectFactory() {
    /* XP2 assembly
    0x25a3d10: push   rbx
    0x25a3d11: mov    rbx,rdi
    0x25a3d14: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x25a3d19: mov    rdi,rbx
    0x25a3d1c: pop    rbx
    0x25a3d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25a3d10";
}
// XP2 pending 0x25a3d30
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::GetTypeId() const {
    /* XP2 assembly
    0x25a3d30: mov    eax,DWORD PTR [rdi+0x8]
    0x25a3d33: ret
    */
    throw "TODO: reconstruct 0x25a3d30";
}
// XP2 pending 0x25a3d40
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::GetTypeName() const {
    /* XP2 assembly
    0x25a3d40: lea    rax,[rip+0x8fb8e1]        # 2e9f628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ef8>
    0x25a3d47: ret
    */
    throw "TODO: reconstruct 0x25a3d40";
}
// XP2 pending 0x25a3d50
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25a3d50: mov    rdi,rsi
    0x25a3d53: jmp    1e47840 <GameEffects::Effects::TreatHolySiteAsHolyCity::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x25a3d50";
}
// XP2 pending 0x25a3d60
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::GetSupportsRemove() const {
    /* XP2 assembly
    0x25a3d60: mov    al,0x1
    0x25a3d62: ret
    */
    throw "TODO: reconstruct 0x25a3d60";
}
// XP2 pending 0x25a3d70
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x25a3d70: push   r15
    0x25a3d72: push   r14
    0x25a3d74: push   rbx
    0x25a3d75: sub    rsp,0x20
    0x25a3d79: mov    r14,rdx
    0x25a3d7c: mov    rbx,rdi
    0x25a3d7f: lea    r15,[rsp+0x8]
    0x25a3d84: mov    rdi,r15
    0x25a3d87: call   1f09790 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::Allocator()@plt>
    0x25a3d8c: lea    rdi,[rsp+0x10]
    0x25a3d91: mov    rsi,r15
    0x25a3d94: call   1ef8cb0 <std::__1::shared_ptr<GameEffects::Effects::TreatHolySiteAsHolyCity> std::__1::shared_ptr<GameEffects::Effects::TreatHolySiteAsHolyCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>>(GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> const&)@plt>
    0x25a3d99: mov    rdi,QWORD PTR [rsp+0x10]
    0x25a3d9e: test   rdi,rdi
    0x25a3da1: je     25a3dc6
    0x25a3da3: mov    rsi,r14
    0x25a3da6: call   1e5c070 <GameEffects::Effects::TreatHolySiteAsHolyCity::Initialize(GameEffects::EffectParameters const&)@plt>
    0x25a3dab: mov    rax,QWORD PTR [rsp+0x10]
    0x25a3db0: mov    QWORD PTR [rbx],rax
    0x25a3db3: mov    rax,QWORD PTR [rsp+0x18]
    0x25a3db8: mov    QWORD PTR [rbx+0x8],rax
    0x25a3dbc: xorps  xmm0,xmm0
    0x25a3dbf: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25a3dc4: jmp    25a3dcc
    0x25a3dc6: xorps  xmm0,xmm0
    0x25a3dc9: movups XMMWORD PTR [rbx],xmm0
    0x25a3dcc: lea    rdi,[rsp+0x10]
    0x25a3dd1: call   1f90e70 <std::__1::shared_ptr<GameEffects::Effects::TreatHolySiteAsHolyCity>::~shared_ptr()@plt>
    0x25a3dd6: lea    rdi,[rsp+0x8]
    0x25a3ddb: call   1ef1c60 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::~Allocator()@plt>
    0x25a3de0: mov    rax,rbx
    0x25a3de3: add    rsp,0x20
    0x25a3de7: pop    rbx
    0x25a3de8: pop    r14
    0x25a3dea: pop    r15
    0x25a3dec: ret
    0x25a3ded: mov    rbx,rax
    0x25a3df0: lea    rdi,[rsp+0x10]
    0x25a3df5: call   1f90e70 <std::__1::shared_ptr<GameEffects::Effects::TreatHolySiteAsHolyCity>::~shared_ptr()@plt>
    0x25a3dfa: jmp    25a3dff
    0x25a3dfc: mov    rbx,rax
    0x25a3dff: lea    rdi,[rsp+0x8]
    0x25a3e04: call   1ef1c60 <GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::~Allocator()@plt>
    0x25a3e09: mov    rdi,rbx
    0x25a3e0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25a3d70";
}
// XP2 pending 0x25a3e20
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TreatHolySiteAsHolyCity>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x25a3e20: xor    eax,eax
    0x25a3e22: cmp    QWORD PTR [rsi],0x0
    0x25a3e26: sete   al
    0x25a3e29: lea    eax,[rax+rax*4]
    0x25a3e2c: ret
    */
    throw "TODO: reconstruct 0x25a3e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>
// XP2 pending 0x24fae20
GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::EffectFactory() {
    /* XP2 assembly
    0x24fae20: push   r14
    0x24fae22: push   rbx
    0x24fae23: push   rax
    0x24fae24: mov    rbx,rdi
    0x24fae27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24fae2c: mov    rax,QWORD PTR [rip+0x1613815]        # 3b0e648 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>+0x87020>
    0x24fae33: add    rax,0x10
    0x24fae37: mov    QWORD PTR [rbx],rax
    0x24fae3a: lea    rdi,[rip+0x9a0a79]        # 2e9b8ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x618a>
    0x24fae41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fae46: mov    DWORD PTR [rbx+0x8],eax
    0x24fae49: add    rsp,0x8
    0x24fae4d: pop    rbx
    0x24fae4e: pop    r14
    0x24fae50: ret
    0x24fae51: mov    r14,rax
    0x24fae54: mov    rdi,rbx
    0x24fae57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fae5c: mov    rdi,r14
    0x24fae5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fae20";
}
// XP2 pending 0x24faf40
GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::~EffectFactory() {
    /* XP2 assembly
    0x24faf40: push   rbx
    0x24faf41: mov    rbx,rdi
    0x24faf44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24faf49: mov    rdi,rbx
    0x24faf4c: pop    rbx
    0x24faf4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24faf40";
}
// XP2 pending 0x24faf60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::GetTypeId() const {
    /* XP2 assembly
    0x24faf60: mov    eax,DWORD PTR [rdi+0x8]
    0x24faf63: ret
    */
    throw "TODO: reconstruct 0x24faf60";
}
// XP2 pending 0x24faf70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::GetTypeName() const {
    /* XP2 assembly
    0x24faf70: lea    rax,[rip+0x9a0943]        # 2e9b8ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x618a>
    0x24faf77: ret
    */
    throw "TODO: reconstruct 0x24faf70";
}
// XP2 pending 0x24faf80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24faf80: mov    rdi,rsi
    0x24faf83: jmp    1eb03d0 <GameEffects::Effects::TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x24faf80";
}
// XP2 pending 0x24faf90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24faf90: mov    al,0x1
    0x24faf92: ret
    */
    throw "TODO: reconstruct 0x24faf90";
}
// XP2 pending 0x24fafa0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24fafa0: push   r15
    0x24fafa2: push   r14
    0x24fafa4: push   rbx
    0x24fafa5: sub    rsp,0x20
    0x24fafa9: mov    r14,rdx
    0x24fafac: mov    rbx,rdi
    0x24fafaf: lea    r15,[rsp+0x8]
    0x24fafb4: mov    rdi,r15
    0x24fafb7: call   1e9f820 <GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>::Allocator()@plt>
    0x24fafbc: lea    rdi,[rsp+0x10]
    0x24fafc1: mov    rsi,r15
    0x24fafc4: call   1f8e010 <std::__1::shared_ptr<GameEffects::Effects::TriggerGameMechanic> std::__1::shared_ptr<GameEffects::Effects::TriggerGameMechanic>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>>(GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> const&)@plt>
    0x24fafc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24fafce: test   rdi,rdi
    0x24fafd1: je     24faff6
    0x24fafd3: mov    rsi,r14
    0x24fafd6: call   1e4cd00 <GameEffects::Effects::TriggerGameMechanic::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24fafdb: mov    rax,QWORD PTR [rsp+0x10]
    0x24fafe0: mov    QWORD PTR [rbx],rax
    0x24fafe3: mov    rax,QWORD PTR [rsp+0x18]
    0x24fafe8: mov    QWORD PTR [rbx+0x8],rax
    0x24fafec: xorps  xmm0,xmm0
    0x24fafef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24faff4: jmp    24faffc
    0x24faff6: xorps  xmm0,xmm0
    0x24faff9: movups XMMWORD PTR [rbx],xmm0
    0x24faffc: lea    rdi,[rsp+0x10]
    0x24fb001: call   1fab0c0 <std::__1::shared_ptr<GameEffects::Effects::TriggerGameMechanic>::~shared_ptr()@plt>
    0x24fb006: lea    rdi,[rsp+0x8]
    0x24fb00b: call   1f319e0 <GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>::~Allocator()@plt>
    0x24fb010: mov    rax,rbx
    0x24fb013: add    rsp,0x20
    0x24fb017: pop    rbx
    0x24fb018: pop    r14
    0x24fb01a: pop    r15
    0x24fb01c: ret
    0x24fb01d: mov    rbx,rax
    0x24fb020: lea    rdi,[rsp+0x10]
    0x24fb025: call   1fab0c0 <std::__1::shared_ptr<GameEffects::Effects::TriggerGameMechanic>::~shared_ptr()@plt>
    0x24fb02a: jmp    24fb02f
    0x24fb02c: mov    rbx,rax
    0x24fb02f: lea    rdi,[rsp+0x8]
    0x24fb034: call   1f319e0 <GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>::~Allocator()@plt>
    0x24fb039: mov    rdi,rbx
    0x24fb03c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fafa0";
}
// XP2 pending 0x24fb050
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::TriggerGameMechanic>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24fb050: xor    eax,eax
    0x24fb052: cmp    QWORD PTR [rsi],0x0
    0x24fb056: sete   al
    0x24fb059: lea    eax,[rax+rax*4]
    0x24fb05c: ret
    */
    throw "TODO: reconstruct 0x24fb050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>
// XP2 pending 0x24fb3e0
GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::EffectFactory() {
    /* XP2 assembly
    0x24fb3e0: push   r14
    0x24fb3e2: push   rbx
    0x24fb3e3: push   rax
    0x24fb3e4: mov    rbx,rdi
    0x24fb3e7: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24fb3ec: mov    rax,QWORD PTR [rip+0x161d47d]        # 3b18870 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>+0x91188>
    0x24fb3f3: add    rax,0x10
    0x24fb3f7: mov    QWORD PTR [rbx],rax
    0x24fb3fa: lea    rdi,[rip+0x9a0512]        # 2e9b913 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x61e3>
    0x24fb401: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fb406: mov    DWORD PTR [rbx+0x8],eax
    0x24fb409: add    rsp,0x8
    0x24fb40d: pop    rbx
    0x24fb40e: pop    r14
    0x24fb410: ret
    0x24fb411: mov    r14,rax
    0x24fb414: mov    rdi,rbx
    0x24fb417: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fb41c: mov    rdi,r14
    0x24fb41f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fb3e0";
}
// XP2 pending 0x24fb500
GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::~EffectFactory() {
    /* XP2 assembly
    0x24fb500: push   rbx
    0x24fb501: mov    rbx,rdi
    0x24fb504: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fb509: mov    rdi,rbx
    0x24fb50c: pop    rbx
    0x24fb50d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fb500";
}
// XP2 pending 0x24fb520
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::GetTypeId() const {
    /* XP2 assembly
    0x24fb520: mov    eax,DWORD PTR [rdi+0x8]
    0x24fb523: ret
    */
    throw "TODO: reconstruct 0x24fb520";
}
// XP2 pending 0x24fb530
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::GetTypeName() const {
    /* XP2 assembly
    0x24fb530: lea    rax,[rip+0x9a03dc]        # 2e9b913 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x61e3>
    0x24fb537: ret
    */
    throw "TODO: reconstruct 0x24fb530";
}
// XP2 pending 0x24fb540
void GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24fb540: ret
    */
    throw "TODO: reconstruct 0x24fb540";
}
// XP2 pending 0x24fb550
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24fb550: mov    al,0x1
    0x24fb552: ret
    */
    throw "TODO: reconstruct 0x24fb550";
}
// XP2 pending 0x24fb560
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24fb560: push   r15
    0x24fb562: push   r14
    0x24fb564: push   rbx
    0x24fb565: sub    rsp,0x20
    0x24fb569: mov    r14,rdx
    0x24fb56c: mov    rbx,rdi
    0x24fb56f: lea    r15,[rsp+0x8]
    0x24fb574: mov    rdi,r15
    0x24fb577: call   1e398b0 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>::Allocator()@plt>
    0x24fb57c: lea    rdi,[rsp+0x10]
    0x24fb581: mov    rsi,r15
    0x24fb584: call   1efe040 <std::__1::shared_ptr<GameEffects::Effects::UnitTeleport> std::__1::shared_ptr<GameEffects::Effects::UnitTeleport>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>>(GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> const&)@plt>
    0x24fb589: mov    rdi,QWORD PTR [rsp+0x10]
    0x24fb58e: test   rdi,rdi
    0x24fb591: je     24fb5b6
    0x24fb593: mov    rsi,r14
    0x24fb596: call   1fb1590 <GameEffects::Effects::UnitTeleport::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24fb59b: mov    rax,QWORD PTR [rsp+0x10]
    0x24fb5a0: mov    QWORD PTR [rbx],rax
    0x24fb5a3: mov    rax,QWORD PTR [rsp+0x18]
    0x24fb5a8: mov    QWORD PTR [rbx+0x8],rax
    0x24fb5ac: xorps  xmm0,xmm0
    0x24fb5af: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24fb5b4: jmp    24fb5bc
    0x24fb5b6: xorps  xmm0,xmm0
    0x24fb5b9: movups XMMWORD PTR [rbx],xmm0
    0x24fb5bc: lea    rdi,[rsp+0x10]
    0x24fb5c1: call   1faeba0 <std::__1::shared_ptr<GameEffects::Effects::UnitTeleport>::~shared_ptr()@plt>
    0x24fb5c6: lea    rdi,[rsp+0x8]
    0x24fb5cb: call   1f79100 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>::~Allocator()@plt>
    0x24fb5d0: mov    rax,rbx
    0x24fb5d3: add    rsp,0x20
    0x24fb5d7: pop    rbx
    0x24fb5d8: pop    r14
    0x24fb5da: pop    r15
    0x24fb5dc: ret
    0x24fb5dd: mov    rbx,rax
    0x24fb5e0: lea    rdi,[rsp+0x10]
    0x24fb5e5: call   1faeba0 <std::__1::shared_ptr<GameEffects::Effects::UnitTeleport>::~shared_ptr()@plt>
    0x24fb5ea: jmp    24fb5ef
    0x24fb5ec: mov    rbx,rax
    0x24fb5ef: lea    rdi,[rsp+0x8]
    0x24fb5f4: call   1f79100 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>::~Allocator()@plt>
    0x24fb5f9: mov    rdi,rbx
    0x24fb5fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fb560";
}
// XP2 pending 0x24fb610
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTeleport>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24fb610: xor    eax,eax
    0x24fb612: cmp    QWORD PTR [rsi],0x0
    0x24fb616: sete   al
    0x24fb619: lea    eax,[rax+rax*4]
    0x24fb61c: ret
    */
    throw "TODO: reconstruct 0x24fb610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>
// XP2 pending 0x24fbb20
GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::EffectFactory() {
    /* XP2 assembly
    0x24fbb20: push   r14
    0x24fbb22: push   rbx
    0x24fbb23: push   rax
    0x24fbb24: mov    rbx,rdi
    0x24fbb27: call   1e1c240 <GameEffects::IModifierEffectFactory::IModifierEffectFactory()@plt>
    0x24fbb2c: mov    rax,QWORD PTR [rip+0x161f1f5]        # 3b1ad28 <vtable for GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>+0x93580>
    0x24fbb33: add    rax,0x10
    0x24fbb37: mov    QWORD PTR [rbx],rax
    0x24fbb3a: lea    rdi,[rip+0x99fe23]        # 2e9b964 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6234>
    0x24fbb41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24fbb46: mov    DWORD PTR [rbx+0x8],eax
    0x24fbb49: add    rsp,0x8
    0x24fbb4d: pop    rbx
    0x24fbb4e: pop    r14
    0x24fbb50: ret
    0x24fbb51: mov    r14,rax
    0x24fbb54: mov    rdi,rbx
    0x24fbb57: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fbb5c: mov    rdi,r14
    0x24fbb5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fbb20";
}
// XP2 pending 0x24fbc40
GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::~EffectFactory() {
    /* XP2 assembly
    0x24fbc40: push   rbx
    0x24fbc41: mov    rbx,rdi
    0x24fbc44: call   1fb31a0 <GameEffects::IModifierEffectFactory::~IModifierEffectFactory()@plt>
    0x24fbc49: mov    rdi,rbx
    0x24fbc4c: pop    rbx
    0x24fbc4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24fbc40";
}
// XP2 pending 0x24fbc60
GameEffects::EffectTypeId GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::GetTypeId() const {
    /* XP2 assembly
    0x24fbc60: mov    eax,DWORD PTR [rdi+0x8]
    0x24fbc63: ret
    */
    throw "TODO: reconstruct 0x24fbc60";
}
// XP2 pending 0x24fbc70
const char * GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::GetTypeName() const {
    /* XP2 assembly
    0x24fbc70: lea    rax,[rip+0x99fced]        # 2e9b964 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6234>
    0x24fbc77: ret
    */
    throw "TODO: reconstruct 0x24fbc70";
}
// XP2 pending 0x24fbc80
void GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24fbc80: ret
    */
    throw "TODO: reconstruct 0x24fbc80";
}
// XP2 pending 0x24fbc90
bool GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::GetSupportsRemove() const {
    /* XP2 assembly
    0x24fbc90: mov    al,0x1
    0x24fbc92: ret
    */
    throw "TODO: reconstruct 0x24fbc90";
}
// XP2 pending 0x24fbca0
GameEffects::ModifierEffectReference GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::Create(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x24fbca0: push   r15
    0x24fbca2: push   r14
    0x24fbca4: push   rbx
    0x24fbca5: sub    rsp,0x20
    0x24fbca9: mov    r14,rdx
    0x24fbcac: mov    rbx,rdi
    0x24fbcaf: lea    r15,[rsp+0x8]
    0x24fbcb4: mov    rdi,r15
    0x24fbcb7: call   1f81e20 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::Allocator()@plt>
    0x24fbcbc: lea    rdi,[rsp+0x10]
    0x24fbcc1: mov    rsi,r15
    0x24fbcc4: call   1e46d30 <std::__1::shared_ptr<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> std::__1::shared_ptr<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>>(GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> const&)@plt>
    0x24fbcc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x24fbcce: test   rdi,rdi
    0x24fbcd1: je     24fbcf6
    0x24fbcd3: mov    rsi,r14
    0x24fbcd6: call   1ec6930 <GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier::Initialize(GameEffects::EffectParameters const&)@plt>
    0x24fbcdb: mov    rax,QWORD PTR [rsp+0x10]
    0x24fbce0: mov    QWORD PTR [rbx],rax
    0x24fbce3: mov    rax,QWORD PTR [rsp+0x18]
    0x24fbce8: mov    QWORD PTR [rbx+0x8],rax
    0x24fbcec: xorps  xmm0,xmm0
    0x24fbcef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24fbcf4: jmp    24fbcfc
    0x24fbcf6: xorps  xmm0,xmm0
    0x24fbcf9: movups XMMWORD PTR [rbx],xmm0
    0x24fbcfc: lea    rdi,[rsp+0x10]
    0x24fbd01: call   1e6b9c0 <std::__1::shared_ptr<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::~shared_ptr()@plt>
    0x24fbd06: lea    rdi,[rsp+0x8]
    0x24fbd0b: call   1e86160 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::~Allocator()@plt>
    0x24fbd10: mov    rax,rbx
    0x24fbd13: add    rsp,0x20
    0x24fbd17: pop    rbx
    0x24fbd18: pop    r14
    0x24fbd1a: pop    r15
    0x24fbd1c: ret
    0x24fbd1d: mov    rbx,rax
    0x24fbd20: lea    rdi,[rsp+0x10]
    0x24fbd25: call   1e6b9c0 <std::__1::shared_ptr<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::~shared_ptr()@plt>
    0x24fbd2a: jmp    24fbd2f
    0x24fbd2c: mov    rbx,rax
    0x24fbd2f: lea    rdi,[rsp+0x8]
    0x24fbd34: call   1e86160 <GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::~Allocator()@plt>
    0x24fbd39: mov    rdi,rbx
    0x24fbd3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fbca0";
}
// XP2 pending 0x24fbd50
GameEffects::ValidateDefinitionResult GameEffects::Factories::EffectFactory<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::ValidateDefinition(const GameEffects::ModifierDefinitionReference & definition) {
    /* XP2 assembly
    0x24fbd50: xor    eax,eax
    0x24fbd52: cmp    QWORD PTR [rsi],0x0
    0x24fbd56: sete   al
    0x24fbd59: lea    eax,[rax+rax*4]
    0x24fbd5c: ret
    */
    throw "TODO: reconstruct 0x24fbd50";
}
#endif // XP2 scaffold
