
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitInEachDistrict
// XP2 pending 0x2434990
GameEffects::Effects::GrantUnitInEachDistrict::~GrantUnitInEachDistrict() {
    /* XP2 assembly
    0x2434990: push   rbx
    0x2434991: mov    rbx,rdi
    0x2434994: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434999: mov    rdi,rbx
    0x243499c: pop    rbx
    0x243499d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434990";
}
// XP2 pending 0x24f0a70
GameEffects::Effects::GrantUnitInEachDistrict::GrantUnitInEachDistrict() {
    /* XP2 assembly
    0x24f0a70: push   rbx
    0x24f0a71: mov    rbx,rdi
    0x24f0a74: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0a79: mov    rax,QWORD PTR [rip+0x161e500]        # 3b0ef80 <vtable for GameEffects::Effects::GrantUnitInEachDistrict+0xc5978>
    0x24f0a80: add    rax,0x10
    0x24f0a84: mov    QWORD PTR [rbx],rax
    0x24f0a87: pop    rbx
    0x24f0a88: ret
    */
    throw "TODO: reconstruct 0x24f0a70";
}
// XP2 pending 0x236dfa0
const char * GameEffects::Effects::GrantUnitInEachDistrict::GetTypeName() {
    /* XP2 assembly
    0x236dfa0: lea    rax,[rip+0xb2d33e]        # 2e9b2e5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bb5>
    0x236dfa7: ret
    */
    throw "TODO: reconstruct 0x236dfa0";
}
// XP2 pending 0x236dfb0
void GameEffects::Effects::GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236dfb0: push   r14
    0x236dfb2: push   rbx
    0x236dfb3: push   rax
    0x236dfb4: mov    rbx,rdi
    0x236dfb7: lea    rsi,[rip+0xb2d34a]        # 2e9b308 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bd8>
    0x236dfbe: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236dfc3: lea    r14,[rip+0xb2a019]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x236dfca: mov    rdi,rax
    0x236dfcd: mov    rsi,r14
    0x236dfd0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236dfd5: lea    rsi,[rip+0xac1882]        # 2e2f85e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1ce>
    0x236dfdc: mov    rdi,rax
    0x236dfdf: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x236dfe4: lea    rsi,[rip+0xb9ba8f]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236dfeb: mov    rdi,rbx
    0x236dfee: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236dff3: lea    rsi,[rip+0xb2a6e3]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236dffa: mov    rdi,rax
    0x236dffd: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e002: lea    rsi,[rip+0xb2d310]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x236e009: mov    rdi,rax
    0x236e00c: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236e011: mov    rdi,rax
    0x236e014: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e019: lea    rsi,[rip+0xb2cf7f]        # 2e9af9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586f>
    0x236e020: mov    rdi,rbx
    0x236e023: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e028: lea    rsi,[rip+0xb2d2f4]        # 2e9b323 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bf3>
    0x236e02f: mov    rdi,rax
    0x236e032: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x236e037: mov    rdi,rax
    0x236e03a: mov    rsi,r14
    0x236e03d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e042: lea    rsi,[rip+0xac181a]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x236e049: mov    rdi,rax
    0x236e04c: add    rsp,0x8
    0x236e050: pop    rbx
    0x236e051: pop    r14
    0x236e053: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x236dfb0";
}
#endif // XP2 scaffold
