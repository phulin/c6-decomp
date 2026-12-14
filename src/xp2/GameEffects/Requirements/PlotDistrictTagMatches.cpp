#include "xp2/GameEffects/Requirements/PlotDistrictTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c60a0
void PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c60a0: push   rbx
    0x23c60a1: mov    rbx,rdi
    0x23c60a4: lea    rsi,[rip+0xada70d]        # 2ea07b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb088>
    0x23c60ab: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c60b0: mov    rdi,rbx
    0x23c60b3: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c60b8: lea    rsi,[rip+0xbc30d2]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x23c60bf: mov    rdi,rbx
    0x23c60c2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c60c7: lea    rsi,[rip+0xada724]        # 2ea07f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0c2>
    0x23c60ce: mov    rdi,rax
    0x23c60d1: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c60d6: lea    rsi,[rip+0xbb9980]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23c60dd: mov    rdi,rax
    0x23c60e0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c60e5: mov    rdi,rax
    0x23c60e8: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c60ed: lea    rsi,[rip+0xad96cb]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c60f4: mov    rdi,rbx
    0x23c60f7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c60fc: lea    rsi,[rip+0xada71c]        # 2ea081f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0ef>
    0x23c6103: mov    rdi,rax
    0x23c6106: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c610b: lea    rsi,[rip+0xad1ed1]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6112: mov    rdi,rax
    0x23c6115: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c611a: lea    rsi,[rip+0xad2fcf]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c6121: mov    rdi,rax
    0x23c6124: pop    rbx
    0x23c6125: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23c60a0);
}

// XP2 pending 0x23c6480
// XP2 pending 0x23c6560
PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    /* XP2 assembly
    0x23c6480: push   r15
    0x23c6482: push   r14
    0x23c6484: push   r13
    0x23c6486: push   r12
    0x23c6488: push   rbx
    0x23c6489: mov    r13,rdi
    0x23c648c: mov    rax,QWORD PTR [rip+0x174e8ed]        # 3b14d80 <vtable for GameEffects::Requirements::PlotDistrictTagMatches+0xdf720>
    0x23c6493: add    rax,0x10
    0x23c6497: mov    QWORD PTR [r13+0x0],rax
    0x23c649b: lea    r14,[r13+0xc0]
    0x23c64a2: mov    rdi,r14
    0x23c64a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64aa: lea    r15,[r13+0xd0]
    0x23c64b1: mov    rdi,r15
    0x23c64b4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64b9: lea    r12,[r13+0xe0]
    0x23c64c0: mov    rdi,r12
    0x23c64c3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64c8: lea    rbx,[r13+0xf0]
    0x23c64cf: mov    rdi,rbx
    0x23c64d2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64d7: mov    rdi,rbx
    0x23c64da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64df: mov    rdi,r12
    0x23c64e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64e7: mov    rdi,r15
    0x23c64ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64ef: mov    rdi,r14
    0x23c64f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64f7: lea    rdi,[r13+0xa0]
    0x23c64fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c6503: mov    rdi,r13
    0x23c6506: pop    rbx
    0x23c6507: pop    r12
    0x23c6509: pop    r13
    0x23c650b: pop    r14
    0x23c650d: pop    r15
    0x23c650f: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6514: mov    rbx,rax
    0x23c6517: lea    rdi,[r13+0xf0]
    0x23c651e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6523: lea    rdi,[r13+0xe0]
    0x23c652a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c652f: lea    rdi,[r13+0xd0]
    0x23c6536: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c653b: mov    rdi,r14
    0x23c653e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6543: lea    rdi,[r13+0xa0]
    0x23c654a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c654f: mov    rdi,r13
    0x23c6552: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6557: mov    rdi,rbx
    0x23c655a: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c6560: push   rbx
    0x23c6561: mov    rbx,rdi
    0x23c6564: call   1f7a0a0 <GameEffects::Requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches()@plt>
    0x23c6569: mov    rdi,rbx
    0x23c656c: pop    rbx
    0x23c656d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c6480);
}

} // namespace xp2::GameEffects::Requirements
