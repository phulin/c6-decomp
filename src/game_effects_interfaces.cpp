
#if 0 // XP2 scaffold
// GameEffects::CollectionParameters
// XP2 pending 0x241b750
GameEffects::CollectionParameters::~CollectionParameters() {
    /* XP2 assembly
    0x241b750: add    rdi,0x8
    0x241b754: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241b750";
}
// XP2 pending 0x241b730
GameEffects::CollectionParameters::CollectionParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierObjectReference owner) {
    /* XP2 assembly
    0x241b730: mov    QWORD PTR [rdi],rsi
    0x241b733: mov    rax,QWORD PTR [rdx]
    0x241b736: mov    QWORD PTR [rdi+0x8],rax
    0x241b73a: mov    rax,QWORD PTR [rdx+0x8]
    0x241b73e: mov    QWORD PTR [rdi+0x10],rax
    0x241b742: xorps  xmm0,xmm0
    0x241b745: movups XMMWORD PTR [rdx],xmm0
    0x241b748: ret
    */
    throw "TODO: reconstruct 0x241b730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::EffectParameters
// XP2 pending 0x241b800
GameEffects::EffectParameters::~EffectParameters() {
    /* XP2 assembly
    0x241b800: push   rbx
    0x241b801: mov    rbx,rdi
    0x241b804: lea    rdi,[rbx+0x18]
    0x241b808: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241b80d: add    rbx,0x8
    0x241b811: mov    rdi,rbx
    0x241b814: pop    rbx
    0x241b815: jmp    1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241b800";
}
// XP2 pending 0x241b760
GameEffects::EffectParameters::EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner) {
    /* XP2 assembly
    0x241b760: mov    QWORD PTR [rdi],rsi
    0x241b763: mov    rax,QWORD PTR [rdx]
    0x241b766: mov    QWORD PTR [rdi+0x8],rax
    0x241b76a: mov    rax,QWORD PTR [rdx+0x8]
    0x241b76e: mov    QWORD PTR [rdi+0x10],rax
    0x241b772: xorps  xmm0,xmm0
    0x241b775: movups XMMWORD PTR [rdx],xmm0
    0x241b778: mov    rax,QWORD PTR [rcx]
    0x241b77b: mov    QWORD PTR [rdi+0x18],rax
    0x241b77f: mov    rax,QWORD PTR [rcx+0x8]
    0x241b783: mov    QWORD PTR [rdi+0x20],rax
    0x241b787: movups XMMWORD PTR [rcx],xmm0
    0x241b78a: ret
    */
    throw "TODO: reconstruct 0x241b760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierCollection
// XP2 pending 0x241b250
GameEffects::IModifierCollection::IModifierCollection() {
    /* XP2 assembly
    0x241b250: xorps  xmm0,xmm0
    0x241b253: movups XMMWORD PTR [rdi+0x8],xmm0
    0x241b257: mov    rax,QWORD PTR [rip+0x16ef90a]        # 3b0ab68 <vtable for GameEffects::IModifierCollection+0x9ac30>
    0x241b25e: add    rax,0x10
    0x241b262: mov    QWORD PTR [rdi],rax
    0x241b265: ret
    */
    throw "TODO: reconstruct 0x241b250";
}
// XP2 pending 0x241b3a0
GameEffects::IModifierCollection::~IModifierCollection() {
    /* XP2 assembly
    0x241b3a0: add    rdi,0x8
    0x241b3a4: jmp    1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241b3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierEffect
// XP2 pending 0x2423800
GameEffects::IModifierEffect::IModifierEffect() {
    /* XP2 assembly
    0x2423800: mov    rax,QWORD PTR [rip+0x16f71f1]        # 3b1a9f8 <vtable for GameEffects::IModifierEffect+0xaa110>
    0x2423807: add    rax,0x10
    0x242380b: mov    QWORD PTR [rdi],rax
    0x242380e: ret
    */
    throw "TODO: reconstruct 0x2423800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementParameters
// XP2 pending 0x241e080
GameEffects::RequirementParameters::~RequirementParameters() {
    /* XP2 assembly
    0x241e080: push   rbx
    0x241e081: mov    rbx,rdi
    0x241e084: lea    rdi,[rbx+0x28]
    0x241e088: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e08d: lea    rdi,[rbx+0x18]
    0x241e091: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e096: add    rbx,0x8
    0x241e09a: mov    rdi,rbx
    0x241e09d: pop    rbx
    0x241e09e: jmp    1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241e080";
}
// XP2 pending 0x241e040
GameEffects::RequirementParameters::RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject) {
    /* XP2 assembly
    0x241e040: mov    QWORD PTR [rdi],rsi
    0x241e043: mov    rax,QWORD PTR [rdx]
    0x241e046: mov    QWORD PTR [rdi+0x8],rax
    0x241e04a: mov    rax,QWORD PTR [rdx+0x8]
    0x241e04e: mov    QWORD PTR [rdi+0x10],rax
    0x241e052: xorps  xmm0,xmm0
    0x241e055: movups XMMWORD PTR [rdx],xmm0
    0x241e058: mov    rax,QWORD PTR [rcx]
    0x241e05b: mov    QWORD PTR [rdi+0x18],rax
    0x241e05f: mov    rax,QWORD PTR [rcx+0x8]
    0x241e063: mov    QWORD PTR [rdi+0x20],rax
    0x241e067: movups XMMWORD PTR [rcx],xmm0
    0x241e06a: mov    rax,QWORD PTR [r8]
    0x241e06d: mov    QWORD PTR [rdi+0x28],rax
    0x241e071: mov    rax,QWORD PTR [r8+0x8]
    0x241e075: mov    QWORD PTR [rdi+0x30],rax
    0x241e079: movups XMMWORD PTR [r8],xmm0
    0x241e07d: ret
    */
    throw "TODO: reconstruct 0x241e040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::RequirementSetParameters
// XP2 pending 0x241e170
GameEffects::RequirementSetParameters::~RequirementSetParameters() {
    /* XP2 assembly
    0x241e170: push   rbx
    0x241e171: mov    rbx,rdi
    0x241e174: lea    rdi,[rbx+0x28]
    0x241e178: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e17d: lea    rdi,[rbx+0x18]
    0x241e181: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x241e186: add    rbx,0x8
    0x241e18a: mov    rdi,rbx
    0x241e18d: pop    rbx
    0x241e18e: jmp    1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x241e170";
}
// XP2 pending 0x241e130
GameEffects::RequirementSetParameters::RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject) {
    /* XP2 assembly
    0x241e130: mov    QWORD PTR [rdi],rsi
    0x241e133: mov    rax,QWORD PTR [rdx]
    0x241e136: mov    QWORD PTR [rdi+0x8],rax
    0x241e13a: mov    rax,QWORD PTR [rdx+0x8]
    0x241e13e: mov    QWORD PTR [rdi+0x10],rax
    0x241e142: xorps  xmm0,xmm0
    0x241e145: movups XMMWORD PTR [rdx],xmm0
    0x241e148: mov    rax,QWORD PTR [rcx]
    0x241e14b: mov    QWORD PTR [rdi+0x18],rax
    0x241e14f: mov    rax,QWORD PTR [rcx+0x8]
    0x241e153: mov    QWORD PTR [rdi+0x20],rax
    0x241e157: movups XMMWORD PTR [rcx],xmm0
    0x241e15a: mov    rax,QWORD PTR [r8]
    0x241e15d: mov    QWORD PTR [rdi+0x28],rax
    0x241e161: mov    rax,QWORD PTR [r8+0x8]
    0x241e165: mov    QWORD PTR [rdi+0x30],rax
    0x241e169: movups XMMWORD PTR [r8],xmm0
    0x241e16d: ret
    */
    throw "TODO: reconstruct 0x241e130";
}
#endif // XP2 scaffold
