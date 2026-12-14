#include "xp2/GameEffects/Requirements/CityTransferTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23779c0
void CityTransferTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23779c0: push   rbx
    0x23779c1: mov    rbx,rdi
    0x23779c4: lea    rsi,[rip+0xb242bc]        # 2e9bc87 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6557>
    0x23779cb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23779d0: mov    rdi,rbx
    0x23779d3: call   1e761a0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICityInterface>()@plt>
    0x23779d8: lea    rsi,[rip+0xb242c0]        # 2e9bc9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x656f>
    0x23779df: mov    rdi,rbx
    0x23779e2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23779e7: lea    rsi,[rip+0xbab4cb]        # 2f22eb9 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xa9>
    0x23779ee: mov    rdi,rbx
    0x23779f1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23779f6: lea    rsi,[rip+0xb242d6]        # 2e9bcd3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x65a3>
    0x23779fd: mov    rdi,rax
    0x2377a00: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2377a05: lea    rsi,[rip+0xc08051]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x2377a0c: mov    rdi,rax
    0x2377a0f: pop    rbx
    0x2377a10: jmp    1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    */
    xp2::unimplemented(0x23779c0);
}

// XP2 pending 0x2435000
CityTransferTypeMatches::~CityTransferTypeMatches() {
    /* XP2 assembly
    0x2435000: push   rbx
    0x2435001: mov    rbx,rdi
    0x2435004: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435009: mov    rdi,rbx
    0x243500c: pop    rbx
    0x243500d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435000);
}

// XP2 pending 0x2505970
CityTransferTypeMatches::CityTransferTypeMatches() {
    /* XP2 assembly
    0x2505970: push   rbx
    0x2505971: mov    rbx,rdi
    0x2505974: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2505979: mov    rax,QWORD PTR [rip+0x1608430]        # 3b0ddb0 <vtable for GameEffects::Requirements::CityTransferTypeMatches+0xc2b38>
    0x2505980: add    rax,0x10
    0x2505984: mov    QWORD PTR [rbx],rax
    0x2505987: pop    rbx
    0x2505988: ret
    */
    xp2::unimplemented(0x2505970);
}

} // namespace xp2::GameEffects::Requirements
