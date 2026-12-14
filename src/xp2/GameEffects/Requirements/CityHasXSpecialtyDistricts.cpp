#include "xp2/GameEffects/Requirements/CityHasXSpecialtyDistricts.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23b2ac0
const char * CityHasXSpecialtyDistricts::GetTypeName() {
    /* XP2 assembly
    0x23b2ac0: lea    rax,[rip+0xa6146c]        # 2e13f33 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2483>
    0x23b2ac7: ret
    */
    xp2::unimplemented(0x23b2ac0);
}

// XP2 pending 0x23b2ad0
void CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b2ad0: push   rbx
    0x23b2ad1: mov    rbx,rdi
    0x23b2ad4: lea    rsi,[rip+0xaecdeb]        # 2e9f8c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa196>
    0x23b2adb: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23b2ae0: lea    rsi,[rip+0xae60cf]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23b2ae7: mov    rdi,rbx
    0x23b2aea: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b2aef: lea    rsi,[rip+0xaece52]        # 2e9f948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa218>
    0x23b2af6: mov    rdi,rax
    0x23b2af9: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b2afe: lea    rsi,[rip+0xbcd9e7]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23b2b05: mov    rdi,rax
    0x23b2b08: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b2b0d: lea    rsi,[rip+0xa826c3]        # 2e351d7 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b7>
    0x23b2b14: mov    rdi,rax
    0x23b2b17: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23b2b1c: lea    rsi,[rip+0xaecc9c]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23b2b23: mov    rdi,rbx
    0x23b2b26: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23b2b2b: lea    rsi,[rip+0xaecc9f]        # 2e9f7d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa0a1>
    0x23b2b32: mov    rdi,rax
    0x23b2b35: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23b2b3a: lea    rsi,[rip+0xae54a2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23b2b41: mov    rdi,rax
    0x23b2b44: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23b2b49: lea    rsi,[rip+0xaea3ea]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23b2b50: mov    rdi,rax
    0x23b2b53: pop    rbx
    0x23b2b54: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23b2ad0);
}

// XP2 pending 0x23b2e60
// XP2 pending 0x23b2f30
CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    /* XP2 assembly
    0x23b2e60: push   r15
    0x23b2e62: push   r14
    0x23b2e64: push   r13
    0x23b2e66: push   r12
    0x23b2e68: push   rbx
    0x23b2e69: mov    r13,rdi
    0x23b2e6c: mov    rax,QWORD PTR [rip+0x176e89d]        # 3b21710 <vtable for GameEffects::Requirements::CityHasXSpecialtyDistricts+0xef610>
    0x23b2e73: add    rax,0x10
    0x23b2e77: mov    QWORD PTR [r13+0x0],rax
    0x23b2e7b: lea    r14,[r13+0x90]
    0x23b2e82: mov    rdi,r14
    0x23b2e85: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2e8a: lea    r15,[r13+0xa0]
    0x23b2e91: mov    rdi,r15
    0x23b2e94: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2e99: lea    r12,[r13+0xb0]
    0x23b2ea0: mov    rdi,r12
    0x23b2ea3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2ea8: lea    rbx,[r13+0xc0]
    0x23b2eaf: mov    rdi,rbx
    0x23b2eb2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b2eb7: mov    rdi,rbx
    0x23b2eba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ebf: mov    rdi,r12
    0x23b2ec2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ec7: mov    rdi,r15
    0x23b2eca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ecf: mov    rdi,r14
    0x23b2ed2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ed7: mov    rdi,r13
    0x23b2eda: pop    rbx
    0x23b2edb: pop    r12
    0x23b2edd: pop    r13
    0x23b2edf: pop    r14
    0x23b2ee1: pop    r15
    0x23b2ee3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2ee8: mov    rbx,rax
    0x23b2eeb: lea    rdi,[r13+0xc0]
    0x23b2ef2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2ef7: lea    rdi,[r13+0xb0]
    0x23b2efe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f03: lea    rdi,[r13+0xa0]
    0x23b2f0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f0f: mov    rdi,r14
    0x23b2f12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b2f17: mov    rdi,r13
    0x23b2f1a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2f1f: mov    rdi,rbx
    0x23b2f22: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23b2f30: push   rbx
    0x23b2f31: mov    rbx,rdi
    0x23b2f34: call   1e03150 <GameEffects::Requirements::CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts()@plt>
    0x23b2f39: mov    rdi,rbx
    0x23b2f3c: pop    rbx
    0x23b2f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23b2e60);
}

} // namespace xp2::GameEffects::Requirements
