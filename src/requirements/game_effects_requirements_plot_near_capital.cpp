
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearCapital
// XP2 pending 0x238e930
GameEffects::Requirements::PlotNearCapital::~PlotNearCapital() {
    /* XP2 assembly
    0x238e930: push   r15
    0x238e932: push   r14
    0x238e934: push   rbx
    0x238e935: mov    rbx,rdi
    0x238e938: mov    rax,QWORD PTR [rip+0x1792dc9]        # 3b21708 <vtable for GameEffects::Requirements::PlotNearCapital+0xf28a8>
    0x238e93f: add    rax,0x10
    0x238e943: mov    QWORD PTR [rbx],rax
    0x238e946: lea    r14,[rbx+0xa8]
    0x238e94d: mov    rdi,r14
    0x238e950: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e955: mov    rdi,r14
    0x238e958: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e95d: mov    rdi,rbx
    0x238e960: pop    rbx
    0x238e961: pop    r14
    0x238e963: pop    r15
    0x238e965: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e96a: mov    r15,rax
    0x238e96d: mov    rdi,r14
    0x238e970: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e975: mov    rdi,rbx
    0x238e978: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238e97d: mov    rdi,r15
    0x238e980: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238e930";
}
// XP2 pending 0x238e990
GameEffects::Requirements::PlotNearCapital::~PlotNearCapital() {
    /* XP2 assembly
    0x238e990: push   rbx
    0x238e991: mov    rbx,rdi
    0x238e994: call   1f08bd0 <GameEffects::Requirements::PlotNearCapital::~PlotNearCapital()@plt>
    0x238e999: mov    rdi,rbx
    0x238e99c: pop    rbx
    0x238e99d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238e990";
}
// XP2 pending 0x238e890
void GameEffects::Requirements::PlotNearCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e890: push   r14
    0x238e892: push   rbx
    0x238e893: push   rax
    0x238e894: mov    rbx,rdi
    0x238e897: lea    rsi,[rip+0xb0e8c8]        # 2e9d166 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7a36>
    0x238e89e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238e8a3: mov    rdi,rax
    0x238e8a6: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x238e8ab: mov    rdi,rax
    0x238e8ae: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x238e8b3: lea    rsi,[rip+0xb0e768]        # 2e9d022 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x78f2>
    0x238e8ba: mov    rdi,rbx
    0x238e8bd: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238e8c2: lea    r14,[rip+0xbf1c23]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x238e8c9: mov    rdi,rax
    0x238e8cc: mov    rsi,r14
    0x238e8cf: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238e8d4: lea    rsi,[rip+0xaa68fc]        # 2e351d7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b7>
    0x238e8db: mov    rdi,rax
    0x238e8de: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x238e8e3: mov    rdi,rax
    0x238e8e6: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x238e8eb: lea    rsi,[rip+0xb0e724]        # 2e9d016 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x78e6>
    0x238e8f2: mov    rdi,rbx
    0x238e8f5: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238e8fa: mov    rdi,rax
    0x238e8fd: mov    rsi,r14
    0x238e900: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238e905: lea    rsi,[rip+0xb0e8a8]        # 2e9d1b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7a84>
    0x238e90c: mov    rdi,rax
    0x238e90f: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x238e914: mov    rdi,rax
    0x238e917: add    rsp,0x8
    0x238e91b: pop    rbx
    0x238e91c: pop    r14
    0x238e91e: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x238e890";
}
#endif // XP2 scaffold
