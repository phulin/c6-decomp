#include "xp2/GameEffects/Requirements/PlotUnitCityHasAnyDistrict.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c8160
void PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8160: push   rbx
    0x23c8161: mov    rbx,rdi
    0x23c8164: lea    rsi,[rip+0xad8863]        # 2ea09ce <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb29e>
    0x23c816b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c8170: mov    rdi,rbx
    0x23c8173: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c8178: lea    rsi,[rip+0xad7640]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c817f: mov    rdi,rbx
    0x23c8182: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8187: lea    rsi,[rip+0xad8733]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c818e: mov    rdi,rax
    0x23c8191: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c8196: lea    rsi,[rip+0xacfe46]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c819d: mov    rdi,rax
    0x23c81a0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c81a5: lea    rsi,[rip+0xad4d8e]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c81ac: mov    rdi,rax
    0x23c81af: pop    rbx
    0x23c81b0: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23c8160);
}

// XP2 pending 0x23c84c0
// XP2 pending 0x23c85b0
PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    /* XP2 assembly
    0x23c84c0: push   rbp
    0x23c84c1: push   r15
    0x23c84c3: push   r14
    0x23c84c5: push   r13
    0x23c84c7: push   r12
    0x23c84c9: push   rbx
    0x23c84ca: push   rax
    0x23c84cb: mov    rbx,rdi
    0x23c84ce: mov    rax,QWORD PTR [rip+0x17519fb]        # 3b19ed0 <vtable for GameEffects::Requirements::PlotUnitCityHasAnyDistrict+0xe4340>
    0x23c84d5: add    rax,0x10
    0x23c84d9: mov    QWORD PTR [rbx],rax
    0x23c84dc: lea    r14,[rbx+0x90]
    0x23c84e3: mov    rdi,r14
    0x23c84e6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c84eb: lea    r15,[rbx+0xa0]
    0x23c84f2: mov    rdi,r15
    0x23c84f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c84fa: lea    r12,[rbx+0xb0]
    0x23c8501: mov    rdi,r12
    0x23c8504: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8509: lea    r13,[rbx+0xc0]
    0x23c8510: mov    rdi,r13
    0x23c8513: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8518: lea    rbp,[rbx+0xd0]
    0x23c851f: mov    rdi,rbp
    0x23c8522: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8527: mov    rdi,rbp
    0x23c852a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c852f: mov    rdi,r13
    0x23c8532: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8537: mov    rdi,r12
    0x23c853a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c853f: mov    rdi,r15
    0x23c8542: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8547: mov    rdi,r14
    0x23c854a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c854f: mov    rdi,rbx
    0x23c8552: add    rsp,0x8
    0x23c8556: pop    rbx
    0x23c8557: pop    r12
    0x23c8559: pop    r13
    0x23c855b: pop    r14
    0x23c855d: pop    r15
    0x23c855f: pop    rbp
    0x23c8560: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c8565: mov    rbp,rax
    0x23c8568: lea    rdi,[rbx+0xd0]
    0x23c856f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8574: lea    rdi,[rbx+0xc0]
    0x23c857b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8580: lea    rdi,[rbx+0xb0]
    0x23c8587: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c858c: lea    rdi,[rbx+0xa0]
    0x23c8593: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8598: mov    rdi,r14
    0x23c859b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c85a0: mov    rdi,rbx
    0x23c85a3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c85a8: mov    rdi,rbp
    0x23c85ab: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c85b0: push   rbx
    0x23c85b1: mov    rbx,rdi
    0x23c85b4: call   1f9ceb0 <GameEffects::Requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict()@plt>
    0x23c85b9: mov    rdi,rbx
    0x23c85bc: pop    rbx
    0x23c85bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c84c0);
}

} // namespace xp2::GameEffects::Requirements
