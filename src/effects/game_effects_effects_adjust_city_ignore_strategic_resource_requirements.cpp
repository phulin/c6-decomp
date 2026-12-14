
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements
// XP2 pending 0x2435b70
GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::~AdjustCityIgnoreStrategicResourceRequirements() {
    /* XP2 assembly
    0x2435b70: push   rbx
    0x2435b71: mov    rbx,rdi
    0x2435b74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b79: mov    rdi,rbx
    0x2435b7c: pop    rbx
    0x2435b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435b70";
}
// XP2 pending 0x257bd70
GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::AdjustCityIgnoreStrategicResourceRequirements() {
    /* XP2 assembly
    0x257bd70: push   rbx
    0x257bd71: mov    rbx,rdi
    0x257bd74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257bd79: mov    rax,QWORD PTR [rip+0x158af78]        # 3b06cf8 <vtable for GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements+0xb5fa0>
    0x257bd80: add    rax,0x10
    0x257bd84: mov    QWORD PTR [rbx],rax
    0x257bd87: pop    rbx
    0x257bd88: ret
    */
    throw "TODO: reconstruct 0x257bd70";
}
// XP2 pending 0x23a3490
const char * GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::GetTypeName() {
    /* XP2 assembly
    0x23a3490: lea    rax,[rip+0xa6eaad]        # 2e11f44 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x494>
    0x23a3497: ret
    */
    throw "TODO: reconstruct 0x23a3490";
}
// XP2 pending 0x23a34a0
void GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a34a0: ret
    */
    throw "TODO: reconstruct 0x23a34a0";
}
// XP2 pending 0x23a34b0
bool GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23a34b0: push   rbx
    0x23a34b1: sub    rsp,0x30
    0x23a34b5: mov    rbx,rdi
    0x23a34b8: lea    rdi,[rsp+0x10]
    0x23a34bd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23a34c2: lea    rsi,[rip+0xa6798d]        # 2e0ae56 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xb6>
    0x23a34c9: mov    rdi,rsp
    0x23a34cc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23a34d1: mov    rsi,QWORD PTR [rsp]
    0x23a34d5: mov    rdx,QWORD PTR [rsp+0x8]
    0x23a34da: lea    rdi,[rsp+0x10]
    0x23a34df: xor    ecx,ecx
    0x23a34e1: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x23a34e6: mov    BYTE PTR [rbx+0x8],al
    0x23a34e9: lea    rdi,[rsp+0x10]
    0x23a34ee: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a34f3: mov    al,0x1
    0x23a34f5: add    rsp,0x30
    0x23a34f9: pop    rbx
    0x23a34fa: ret
    0x23a34fb: mov    rbx,rax
    0x23a34fe: lea    rdi,[rsp+0x10]
    0x23a3503: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23a3508: mov    rdi,rbx
    0x23a350b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23a34b0";
}
// XP2 pending 0x23a3510
bool GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23a3510: push   rbx
    0x23a3511: mov    rbx,rdi
    0x23a3514: mov    rdi,rsi
    0x23a3517: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x23a351c: movzx  esi,BYTE PTR [rbx+0x8]
    0x23a3520: mov    rdi,rax
    0x23a3523: call   1faff80 <GameCore::City::BuildQueue::SetIgnoreStrategicResourceRequirements(bool)@plt>
    0x23a3528: mov    al,0x1
    0x23a352a: pop    rbx
    0x23a352b: ret
    */
    throw "TODO: reconstruct 0x23a3510";
}
// XP2 pending 0x23a3530
bool GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23a3530: push   rbx
    0x23a3531: mov    rbx,rdi
    0x23a3534: mov    rdi,rsi
    0x23a3537: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x23a353c: xor    esi,esi
    0x23a353e: cmp    BYTE PTR [rbx+0x8],0x0
    0x23a3542: sete   sil
    0x23a3546: mov    rdi,rax
    0x23a3549: call   1faff80 <GameCore::City::BuildQueue::SetIgnoreStrategicResourceRequirements(bool)@plt>
    0x23a354e: mov    al,0x1
    0x23a3550: pop    rbx
    0x23a3551: ret
    */
    throw "TODO: reconstruct 0x23a3530";
}
#endif // XP2 scaffold
