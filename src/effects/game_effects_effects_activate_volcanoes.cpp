
#if 0 // XP2 scaffold
// GameEffects::Effects::ActivateVolcanoes
// XP2 pending 0x2437250
GameEffects::Effects::ActivateVolcanoes::~ActivateVolcanoes() {
    /* XP2 assembly
    0x2437250: push   rbx
    0x2437251: mov    rbx,rdi
    0x2437254: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437259: mov    rdi,rbx
    0x243725c: pop    rbx
    0x243725d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437250";
}
// XP2 pending 0x25e13a0
GameEffects::Effects::ActivateVolcanoes::ActivateVolcanoes() {
    /* XP2 assembly
    0x25e13a0: push   rbx
    0x25e13a1: mov    rbx,rdi
    0x25e13a4: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x25e13a9: mov    rax,QWORD PTR [rip+0x152cb18]        # 3b0dec8 <vtable for GameEffects::Effects::ActivateVolcanoes+0xb6500>
    0x25e13b0: add    rax,0x10
    0x25e13b4: mov    QWORD PTR [rbx],rax
    0x25e13b7: pop    rbx
    0x25e13b8: ret
    */
    throw "TODO: reconstruct 0x25e13a0";
}
// XP2 pending 0x23cc680
const char * GameEffects::Effects::ActivateVolcanoes::GetTypeName() {
    /* XP2 assembly
    0x23cc680: lea    rax,[rip+0xad5875]        # 2ea1efc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7cc>
    0x23cc687: ret
    */
    throw "TODO: reconstruct 0x23cc680";
}
// XP2 pending 0x23cc690
void GameEffects::Effects::ActivateVolcanoes::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cc690: ret
    */
    throw "TODO: reconstruct 0x23cc690";
}
// XP2 pending 0x23cc6a0
bool GameEffects::Effects::ActivateVolcanoes::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23cc6a0: push   rbx
    0x23cc6a1: sub    rsp,0x40
    0x23cc6a5: mov    rbx,rdi
    0x23cc6a8: lea    rdi,[rsp+0x20]
    0x23cc6ad: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23cc6b2: lea    rsi,[rip+0xad585d]        # 2ea1f16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc7e6>
    0x23cc6b9: lea    rdi,[rsp+0x10]
    0x23cc6be: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23cc6c3: mov    rdi,rsp
    0x23cc6c6: mov    esi,0x64
    0x23cc6cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23cc6d0: mov    rdx,QWORD PTR [rsp+0x10]
    0x23cc6d5: mov    rcx,QWORD PTR [rsp+0x18]
    0x23cc6da: lea    rdi,[rsp+0x8]
    0x23cc6df: lea    rsi,[rsp+0x20]
    0x23cc6e4: mov    r8,rsp
    0x23cc6e7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23cc6ec: lea    rdi,[rsp+0x8]
    0x23cc6f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23cc6f6: mov    DWORD PTR [rbx+0x8],eax
    0x23cc6f9: lea    rdi,[rsp+0x20]
    0x23cc6fe: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cc703: mov    al,0x1
    0x23cc705: add    rsp,0x40
    0x23cc709: pop    rbx
    0x23cc70a: ret
    0x23cc70b: jmp    23cc70d
    0x23cc70d: mov    rbx,rax
    0x23cc710: lea    rdi,[rsp+0x20]
    0x23cc715: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cc71a: mov    rdi,rbx
    0x23cc71d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cc6a0";
}
// XP2 pending 0x23cc730
bool GameEffects::Effects::ActivateVolcanoes::Apply(GameEffects::GameReference object) {
    /* XP2 assembly
    0x23cc730: push   rbp
    0x23cc731: push   r15
    0x23cc733: push   r14
    0x23cc735: push   r12
    0x23cc737: push   rbx
    0x23cc738: mov    r14,rdi
    0x23cc73b: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x23cc740: mov    r12,rax
    0x23cc743: mov    rax,QWORD PTR [r12]
    0x23cc747: xor    esi,esi
    0x23cc749: mov    rdi,r12
    0x23cc74c: call   QWORD PTR [rax+0xb8]
    0x23cc752: mov    r15d,eax
    0x23cc755: mov    rax,QWORD PTR [r12]
    0x23cc759: mov    rdi,r12
    0x23cc75c: call   QWORD PTR [rax+0xa8]
    0x23cc762: mov    ebp,eax
    0x23cc764: imul   r15d,DWORD PTR [r14+0x8]
    0x23cc769: movsxd rax,r15d
    0x23cc76c: imul   rax,rax,0x51eb851f
    0x23cc773: mov    rcx,rax
    0x23cc776: shr    rcx,0x3f
    0x23cc77a: sar    rax,0x25
    0x23cc77e: add    eax,ecx
    0x23cc780: mov    ebx,eax
    0x23cc782: sub    ebx,ebp
    0x23cc784: jle    23cc7a1
    0x23cc786: cs nop WORD PTR [rax+rax*1+0x0]
    0x23cc790: xor    esi,esi
    0x23cc792: mov    rdi,r12
    0x23cc795: call   1f1acd0 <GameCore::Map::Feature::Manager::SetVolcanoActive(bool)@plt>
    0x23cc79a: add    ebx,0xffffffff
    0x23cc79d: jne    23cc790
    0x23cc79f: jmp    23cc7bf
    0x23cc7a1: jge    23cc7bf
    0x23cc7a3: sub    ebp,eax
    0x23cc7a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cc7b0: xor    esi,esi
    0x23cc7b2: mov    rdi,r12
    0x23cc7b5: call   1e91010 <GameCore::Map::Feature::Manager::SetVolcanoInactive(bool)@plt>
    0x23cc7ba: add    ebp,0xffffffff
    0x23cc7bd: jne    23cc7b0
    0x23cc7bf: mov    al,0x1
    0x23cc7c1: pop    rbx
    0x23cc7c2: pop    r12
    0x23cc7c4: pop    r14
    0x23cc7c6: pop    r15
    0x23cc7c8: pop    rbp
    0x23cc7c9: ret
    */
    throw "TODO: reconstruct 0x23cc730";
}
// XP2 pending 0x23cc7d0
bool GameEffects::Effects::ActivateVolcanoes::Remove(GameEffects::GameReference object) {
    /* XP2 assembly
    0x23cc7d0: xor    eax,eax
    0x23cc7d2: ret
    */
    throw "TODO: reconstruct 0x23cc7d0";
}
#endif // XP2 scaffold
