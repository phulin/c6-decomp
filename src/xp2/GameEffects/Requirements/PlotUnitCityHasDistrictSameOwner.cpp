#include "xp2/GameEffects/Requirements/PlotUnitCityHasDistrictSameOwner.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c8760
void PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8760: push   r14
    0x23c8762: push   rbx
    0x23c8763: push   rax
    0x23c8764: mov    rbx,rdi
    0x23c8767: lea    rsi,[rip+0xad8328]        # 2ea0a96 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb366>
    0x23c876e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c8773: mov    rdi,rbx
    0x23c8776: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c877b: mov    rdi,rbx
    0x23c877e: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23c8783: lea    rsi,[rip+0xb683fe]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23c878a: mov    rdi,rbx
    0x23c878d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8792: lea    rsi,[rip+0xad6f99]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23c8799: mov    rdi,rax
    0x23c879c: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c87a1: lea    rsi,[rip+0xacff35]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23c87a8: mov    rdi,rax
    0x23c87ab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c87b0: lea    rsi,[rip+0xad3033]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23c87b7: mov    rdi,rax
    0x23c87ba: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23c87bf: mov    rdi,rax
    0x23c87c2: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c87c7: lea    rsi,[rip+0xad6f8b]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23c87ce: mov    rdi,rbx
    0x23c87d1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c87d6: lea    rsi,[rip+0xad6f87]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23c87dd: mov    rdi,rax
    0x23c87e0: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c87e5: lea    r14,[rip+0xacf7f7]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c87ec: mov    rdi,rax
    0x23c87ef: mov    rsi,r14
    0x23c87f2: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c87f7: lea    rsi,[rip+0xad08f2]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c87fe: mov    rdi,rax
    0x23c8801: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23c8806: lea    rsi,[rip+0xad6fb2]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c880d: mov    rdi,rbx
    0x23c8810: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8815: lea    rsi,[rip+0xad80a5]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c881c: mov    rdi,rax
    0x23c881f: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c8824: mov    rdi,rax
    0x23c8827: mov    rsi,r14
    0x23c882a: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c882f: lea    rsi,[rip+0xad4704]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c8836: mov    rdi,rax
    0x23c8839: add    rsp,0x8
    0x23c883d: pop    rbx
    0x23c883e: pop    r14
    0x23c8840: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23c8760);
}

// XP2 pending 0x23c8b50
// XP2 pending 0x23c8c20
PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    /* XP2 assembly
    0x23c8b50: push   r15
    0x23c8b52: push   r14
    0x23c8b54: push   r13
    0x23c8b56: push   r12
    0x23c8b58: push   rbx
    0x23c8b59: mov    r13,rdi
    0x23c8b5c: mov    rax,QWORD PTR [rip+0x1745eb5]        # 3b0ea18 <vtable for GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner+0xd8db8>
    0x23c8b63: add    rax,0x10
    0x23c8b67: mov    QWORD PTR [r13+0x0],rax
    0x23c8b6b: lea    r14,[r13+0xa8]
    0x23c8b72: mov    rdi,r14
    0x23c8b75: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b7a: lea    r15,[r13+0xb8]
    0x23c8b81: mov    rdi,r15
    0x23c8b84: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b89: lea    r12,[r13+0xc8]
    0x23c8b90: mov    rdi,r12
    0x23c8b93: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b98: lea    rbx,[r13+0xd8]
    0x23c8b9f: mov    rdi,rbx
    0x23c8ba2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8ba7: mov    rdi,rbx
    0x23c8baa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8baf: mov    rdi,r12
    0x23c8bb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bb7: mov    rdi,r15
    0x23c8bba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bbf: mov    rdi,r14
    0x23c8bc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bc7: mov    rdi,r13
    0x23c8bca: pop    rbx
    0x23c8bcb: pop    r12
    0x23c8bcd: pop    r13
    0x23c8bcf: pop    r14
    0x23c8bd1: pop    r15
    0x23c8bd3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8bd8: mov    rbx,rax
    0x23c8bdb: lea    rdi,[r13+0xd8]
    0x23c8be2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8be7: lea    rdi,[r13+0xc8]
    0x23c8bee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bf3: lea    rdi,[r13+0xb8]
    0x23c8bfa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bff: mov    rdi,r14
    0x23c8c02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8c07: mov    rdi,r13
    0x23c8c0a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8c0f: mov    rdi,rbx
    0x23c8c12: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c8c20: push   rbx
    0x23c8c21: mov    rbx,rdi
    0x23c8c24: call   1e49fe0 <GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner()@plt>
    0x23c8c29: mov    rdi,rbx
    0x23c8c2c: pop    rbx
    0x23c8c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c8b50);
}

} // namespace xp2::GameEffects::Requirements
