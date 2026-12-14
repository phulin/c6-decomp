#include "xp2/GameEffects/Requirements/PlotDistrictTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c6690
void PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c6690: push   r14
    0x23c6692: push   rbx
    0x23c6693: push   rax
    0x23c6694: mov    rbx,rdi
    0x23c6697: lea    rsi,[rip+0xada1b5]        # 2ea0853 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb123>
    0x23c669e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c66a3: mov    rdi,rbx
    0x23c66a6: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c66ab: lea    rsi,[rip+0xb6a4d6]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23c66b2: mov    rdi,rbx
    0x23c66b5: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c66ba: lea    rsi,[rip+0xad9071]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23c66c1: mov    rdi,rax
    0x23c66c4: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c66c9: lea    rsi,[rip+0xad200d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23c66d0: mov    rdi,rax
    0x23c66d3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c66d8: lea    rsi,[rip+0xad510b]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23c66df: mov    rdi,rax
    0x23c66e2: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23c66e7: mov    rdi,rax
    0x23c66ea: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c66ef: lea    rsi,[rip+0xad9063]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23c66f6: mov    rdi,rbx
    0x23c66f9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c66fe: lea    rsi,[rip+0xad905f]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23c6705: mov    rdi,rax
    0x23c6708: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c670d: lea    r14,[rip+0xad18cf]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6714: mov    rdi,rax
    0x23c6717: mov    rsi,r14
    0x23c671a: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c671f: lea    rsi,[rip+0xad29ca]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c6726: mov    rdi,rax
    0x23c6729: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23c672e: lea    rsi,[rip+0xad908a]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c6735: mov    rdi,rbx
    0x23c6738: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c673d: lea    rsi,[rip+0xada0db]        # 2ea081f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0ef>
    0x23c6744: mov    rdi,rax
    0x23c6747: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c674c: mov    rdi,rax
    0x23c674f: mov    rsi,r14
    0x23c6752: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c6757: lea    rsi,[rip+0xad67dc]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c675e: mov    rdi,rax
    0x23c6761: add    rsp,0x8
    0x23c6765: pop    rbx
    0x23c6766: pop    r14
    0x23c6768: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x23c6690);
}

// XP2 pending 0x23c6a60
// XP2 pending 0x23c6b30
PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    /* XP2 assembly
    0x23c6a60: push   r15
    0x23c6a62: push   r14
    0x23c6a64: push   r13
    0x23c6a66: push   r12
    0x23c6a68: push   rbx
    0x23c6a69: mov    r13,rdi
    0x23c6a6c: mov    rax,QWORD PTR [rip+0x1748165]        # 3b0ebd8 <vtable for GameEffects::Requirements::PlotDistrictTypeMatches+0xd9498>
    0x23c6a73: add    rax,0x10
    0x23c6a77: mov    QWORD PTR [r13+0x0],rax
    0x23c6a7b: lea    r14,[r13+0xa8]
    0x23c6a82: mov    rdi,r14
    0x23c6a85: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6a8a: lea    r15,[r13+0xb8]
    0x23c6a91: mov    rdi,r15
    0x23c6a94: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6a99: lea    r12,[r13+0xc8]
    0x23c6aa0: mov    rdi,r12
    0x23c6aa3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6aa8: lea    rbx,[r13+0xd8]
    0x23c6aaf: mov    rdi,rbx
    0x23c6ab2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6ab7: mov    rdi,rbx
    0x23c6aba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6abf: mov    rdi,r12
    0x23c6ac2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6ac7: mov    rdi,r15
    0x23c6aca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6acf: mov    rdi,r14
    0x23c6ad2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6ad7: mov    rdi,r13
    0x23c6ada: pop    rbx
    0x23c6adb: pop    r12
    0x23c6add: pop    r13
    0x23c6adf: pop    r14
    0x23c6ae1: pop    r15
    0x23c6ae3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6ae8: mov    rbx,rax
    0x23c6aeb: lea    rdi,[r13+0xd8]
    0x23c6af2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6af7: lea    rdi,[r13+0xc8]
    0x23c6afe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b03: lea    rdi,[r13+0xb8]
    0x23c6b0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b0f: mov    rdi,r14
    0x23c6b12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b17: mov    rdi,r13
    0x23c6b1a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6b1f: mov    rdi,rbx
    0x23c6b22: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c6b30: push   rbx
    0x23c6b31: mov    rbx,rdi
    0x23c6b34: call   1f172d0 <GameEffects::Requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches()@plt>
    0x23c6b39: mov    rdi,rbx
    0x23c6b3c: pop    rbx
    0x23c6b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c6a60);
}

} // namespace xp2::GameEffects::Requirements
