#include "xp2/GameEffects/Requirements/PlotHasAnyDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c6c50
void PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c6c50: push   rbx
    0x23c6c51: mov    rbx,rdi
    0x23c6c54: lea    rsi,[rip+0xad9c3e]        # 2ea0899 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb169>
    0x23c6c5b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c6c60: mov    rdi,rbx
    0x23c6c63: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c6c68: lea    rsi,[rip+0xad8b50]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c6c6f: mov    rdi,rbx
    0x23c6c72: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c6c77: lea    rsi,[rip+0xad9c43]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c6c7e: mov    rdi,rax
    0x23c6c81: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c6c86: lea    rsi,[rip+0xad1356]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6c8d: mov    rdi,rax
    0x23c6c90: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c6c95: lea    rsi,[rip+0xad629e]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c6c9c: mov    rdi,rax
    0x23c6c9f: pop    rbx
    0x23c6ca0: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23c6c50);
}

// XP2 pending 0x23c6f10
// XP2 pending 0x23c6fe0
PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    /* XP2 assembly
    0x23c6f10: push   r15
    0x23c6f12: push   r14
    0x23c6f14: push   r13
    0x23c6f16: push   r12
    0x23c6f18: push   rbx
    0x23c6f19: mov    r13,rdi
    0x23c6f1c: mov    rax,QWORD PTR [rip+0x173f11d]        # 3b06040 <vtable for GameEffects::Requirements::PlotHasAnyDistrict+0xd0820>
    0x23c6f23: add    rax,0x10
    0x23c6f27: mov    QWORD PTR [r13+0x0],rax
    0x23c6f2b: lea    r14,[r13+0xa8]
    0x23c6f32: mov    rdi,r14
    0x23c6f35: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f3a: lea    r15,[r13+0xb8]
    0x23c6f41: mov    rdi,r15
    0x23c6f44: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f49: lea    r12,[r13+0xc8]
    0x23c6f50: mov    rdi,r12
    0x23c6f53: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f58: lea    rbx,[r13+0xd8]
    0x23c6f5f: mov    rdi,rbx
    0x23c6f62: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f67: mov    rdi,rbx
    0x23c6f6a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f6f: mov    rdi,r12
    0x23c6f72: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f77: mov    rdi,r15
    0x23c6f7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f7f: mov    rdi,r14
    0x23c6f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f87: mov    rdi,r13
    0x23c6f8a: pop    rbx
    0x23c6f8b: pop    r12
    0x23c6f8d: pop    r13
    0x23c6f8f: pop    r14
    0x23c6f91: pop    r15
    0x23c6f93: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6f98: mov    rbx,rax
    0x23c6f9b: lea    rdi,[r13+0xd8]
    0x23c6fa2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fa7: lea    rdi,[r13+0xc8]
    0x23c6fae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fb3: lea    rdi,[r13+0xb8]
    0x23c6fba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fbf: mov    rdi,r14
    0x23c6fc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fc7: mov    rdi,r13
    0x23c6fca: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6fcf: mov    rdi,rbx
    0x23c6fd2: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c6fe0: push   rbx
    0x23c6fe1: mov    rbx,rdi
    0x23c6fe4: call   1e4f680 <GameEffects::Requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict()@plt>
    0x23c6fe9: mov    rdi,rbx
    0x23c6fec: pop    rbx
    0x23c6fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c6f10);
}

} // namespace xp2::GameEffects::Requirements
