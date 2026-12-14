#include "xp2/GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238a540
void PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238a540: push   rbx
    0x238a541: mov    rbx,rdi
    0x238a544: lea    rsi,[rip+0xb1293a]        # 2e9ce85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7755>
    0x238a54b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238a550: mov    rdi,rbx
    0x238a553: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x238a558: lea    rsi,[rip+0xbfec32]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x238a55f: mov    rdi,rbx
    0x238a562: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238a567: lea    rsi,[rip+0xb1297a]        # 2e9cee8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77b8>
    0x238a56e: mov    rdi,rax
    0x238a571: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238a576: lea    rsi,[rip+0xbf54e0]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x238a57d: mov    rdi,rax
    0x238a580: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238a585: mov    rdi,rax
    0x238a588: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x238a58d: lea    rsi,[rip+0xb1296e]        # 2e9cf02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77d2>
    0x238a594: mov    rdi,rbx
    0x238a597: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238a59c: lea    rsi,[rip+0xb1296d]        # 2e9cf10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77e0>
    0x238a5a3: mov    rdi,rax
    0x238a5a6: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238a5ab: lea    rsi,[rip+0xb0da31]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x238a5b2: mov    rdi,rax
    0x238a5b5: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238a5ba: lea    rsi,[rip+0xb12979]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x238a5c1: mov    rdi,rax
    0x238a5c4: pop    rbx
    0x238a5c5: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x238a540);
}

// XP2 pending 0x238a860
// XP2 pending 0x238a8d0
PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x238a860: push   r15
    0x238a862: push   r14
    0x238a864: push   rbx
    0x238a865: mov    rbx,rdi
    0x238a868: mov    rax,QWORD PTR [rip+0x178cad9]        # 3b17348 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches+0xe90f8>
    0x238a86f: add    rax,0x10
    0x238a873: mov    QWORD PTR [rbx],rax
    0x238a876: lea    r14,[rbx+0xa8]
    0x238a87d: mov    rdi,r14
    0x238a880: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a885: mov    rdi,r14
    0x238a888: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a88d: lea    rdi,[rbx+0x88]
    0x238a894: call   1eba290 <std::__1::vector<bool, std::__1::allocator<bool> >::~vector()@plt>
    0x238a899: mov    rdi,rbx
    0x238a89c: pop    rbx
    0x238a89d: pop    r14
    0x238a89f: pop    r15
    0x238a8a1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238a8a6: mov    r15,rax
    0x238a8a9: mov    rdi,r14
    0x238a8ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a8b1: lea    rdi,[rbx+0x88]
    0x238a8b8: call   1eba290 <std::__1::vector<bool, std::__1::allocator<bool> >::~vector()@plt>
    0x238a8bd: mov    rdi,rbx
    0x238a8c0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238a8c5: mov    rdi,r15
    0x238a8c8: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238a8d0: push   rbx
    0x238a8d1: mov    rbx,rdi
    0x238a8d4: call   1e8fda0 <GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches()@plt>
    0x238a8d9: mov    rdi,rbx
    0x238a8dc: pop    rbx
    0x238a8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238a860);
}

} // namespace xp2::GameEffects::Requirements
