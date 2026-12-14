
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeEnvoysHere
// XP2 pending 0x24344b0
GameEffects::Effects::GrantFreeEnvoysHere::~GrantFreeEnvoysHere() {
    /* XP2 assembly
    0x24344b0: push   rbx
    0x24344b1: mov    rbx,rdi
    0x24344b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24344b9: mov    rdi,rbx
    0x24344bc: pop    rbx
    0x24344bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24344b0";
}
// XP2 pending 0x24e5ad0
GameEffects::Effects::GrantFreeEnvoysHere::GrantFreeEnvoysHere() {
    /* XP2 assembly
    0x24e5ad0: push   rbx
    0x24e5ad1: mov    rbx,rdi
    0x24e5ad4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e5ad9: mov    rax,QWORD PTR [rip+0x162de10]        # 3b138f0 <vtable for GameEffects::Effects::GrantFreeEnvoysHere+0xcb678>
    0x24e5ae0: add    rax,0x10
    0x24e5ae4: mov    QWORD PTR [rbx],rax
    0x24e5ae7: pop    rbx
    0x24e5ae8: ret
    */
    throw "TODO: reconstruct 0x24e5ad0";
}
// XP2 pending 0x236a990
const char * GameEffects::Effects::GrantFreeEnvoysHere::GetTypeName() {
    /* XP2 assembly
    0x236a990: lea    rax,[rip+0xb3054a]        # 2e9aee1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x57b1>
    0x236a997: ret
    */
    throw "TODO: reconstruct 0x236a990";
}
// XP2 pending 0x236a9a0
void GameEffects::Effects::GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a9a0: ret
    */
    throw "TODO: reconstruct 0x236a9a0";
}
#endif // XP2 scaffold
