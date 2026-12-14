
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Ability
// XP2 pending 0x27f4600
GameCore::Cache::Unit::Ability::~Ability() {
    /* XP2 assembly
    0x27f4600: add    rdi,0x8
    0x27f4604: jmp    1edff90 <GameCore::UnitAbility::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27f4600";
}
// XP2 pending 0x27fb030
GameCore::Cache::Unit::Ability::Ability(GameCore::Cache::Unit::Instance * pkParent) {
    /* XP2 assembly
    0x27fb030: mov    QWORD PTR [rdi],rsi
    0x27fb033: add    rdi,0x8
    0x27fb037: jmp    1e863a0 <GameCore::UnitAbility::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27fb030";
}
// XP2 pending 0x27fb040
void GameCore::Cache::Unit::Ability::Initialize(const GameCore::Unit::Instance * pkUnit, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27fb040: xor    edx,edx
    0x27fb042: xor    ecx,ecx
    0x27fb044: jmp    1eb6c10 <GameCore::Cache::Unit::Ability::Update(GameCore::Unit::Instance const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27fb040";
}
// XP2 pending 0x27fb050
void GameCore::Cache::Unit::Ability::Update(const GameCore::Unit::Instance * pkUnit, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27fb050: push   r15
    0x27fb052: push   r14
    0x27fb054: push   rbx
    0x27fb055: sub    rsp,0x20
    0x27fb059: mov    r14,rsi
    0x27fb05c: mov    rbx,rdi
    0x27fb05f: test   ecx,ecx
    0x27fb061: je     27fb085
    0x27fb063: lea    r15,[rsp+0x8]
    0x27fb068: mov    rdi,r15
    0x27fb06b: call   1e863a0 <GameCore::UnitAbility::Reflection::Variants1::Variants1()@plt>
    0x27fb070: mov    rdi,r14
    0x27fb073: mov    rsi,r15
    0x27fb076: call   1ee0fe0 <GameCore::Cache::Unit::Ability::Fill(GameCore::Unit::Instance const*, GameCore::UnitAbility::Reflection::Variants1*)@plt>
    0x27fb07b: lea    rdi,[rsp+0x8]
    0x27fb080: call   1edff90 <GameCore::UnitAbility::Reflection::Variants1::~Variants1()@plt>
    0x27fb085: add    rbx,0x8
    0x27fb089: mov    rdi,r14
    0x27fb08c: mov    rsi,rbx
    0x27fb08f: call   1ee0fe0 <GameCore::Cache::Unit::Ability::Fill(GameCore::Unit::Instance const*, GameCore::UnitAbility::Reflection::Variants1*)@plt>
    0x27fb094: add    rsp,0x20
    0x27fb098: pop    rbx
    0x27fb099: pop    r14
    0x27fb09b: pop    r15
    0x27fb09d: ret
    0x27fb09e: mov    rbx,rax
    0x27fb0a1: lea    rdi,[rsp+0x8]
    0x27fb0a6: call   1edff90 <GameCore::UnitAbility::Reflection::Variants1::~Variants1()@plt>
    0x27fb0ab: mov    rdi,rbx
    0x27fb0ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27fb050";
}
// XP2 pending 0x27fb110
void GameCore::Cache::Unit::Ability::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27fb110: add    rsi,0x8
    0x27fb114: add    rdi,0x8
    0x27fb118: jmp    1e074c0 <GameCore::UnitAbility::Reflection::Variants1::operator=(GameCore::UnitAbility::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27fb110";
}
// XP2 pending 0x27afa10
const Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::Unit::Ability::GetAbilities() const {
    /* XP2 assembly
    0x27afa10: lea    rax,[rdi+0x8]
    0x27afa14: ret
    */
    throw "TODO: reconstruct 0x27afa10";
}
// XP2 pending 0x27fb0c0
void GameCore::Cache::Unit::Ability::Fill(const GameCore::Unit::Instance * pkUnit, GameCore::UnitAbility::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27fb0c0: push   r14
    0x27fb0c2: push   rbx
    0x27fb0c3: sub    rsp,0x18
    0x27fb0c7: mov    rbx,rsi
    0x27fb0ca: mov    rax,rdi
    0x27fb0cd: mov    r14,rsp
    0x27fb0d0: mov    rdi,r14
    0x27fb0d3: mov    rsi,rax
    0x27fb0d6: call   1e17920 <GameCore::Unit::Instance::GetAbilities() const@plt>
    0x27fb0db: mov    rdi,rbx
    0x27fb0de: mov    rsi,r14
    0x27fb0e1: call   1e39100 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27fb0e6: mov    rdi,rsp
    0x27fb0e9: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27fb0ee: add    rsp,0x18
    0x27fb0f2: pop    rbx
    0x27fb0f3: pop    r14
    0x27fb0f5: ret
    0x27fb0f6: mov    rbx,rax
    0x27fb0f9: mov    rdi,rsp
    0x27fb0fc: call   1e1e880 <Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27fb101: mov    rdi,rbx
    0x27fb104: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27fb0c0";
}
#endif // XP2 scaffold
