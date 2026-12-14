#include "xp2/GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbed80
xp2::Type<"Localization::String"> SpyNeutralizeGovernor::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbed80: push   rbp
    0x2dbed81: push   r15
    0x2dbed83: push   r14
    0x2dbed85: push   rbx
    0x2dbed86: sub    rsp,0x108
    0x2dbed8d: mov    r14,rdx
    0x2dbed90: mov    rbp,rsi
    0x2dbed93: mov    r15,rdi
    0x2dbed96: lea    rsi,[rip+0x1daa7f]        # 2f9981c <typeinfo name for GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor+0xac>
    0x2dbed9d: lea    rdi,[rsp+0x88]
    0x2dbeda5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbedaa: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbedaf: mov    rbx,rax
    0x2dbedb2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbedb6: mov    rdi,rbp
    0x2dbedb9: call   QWORD PTR [rax+0x10]
    0x2dbedbc: mov    ebp,eax
    0x2dbedbe: lea    rdi,[rsp+0x8]
    0x2dbedc3: lea    rsi,[rsp+0x88]
    0x2dbedcb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbedd0: lea    r8,[rsp+0x8]
    0x2dbedd5: mov    rdi,r15
    0x2dbedd8: mov    rsi,rbx
    0x2dbeddb: mov    edx,ebp
    0x2dbeddd: mov    rcx,r14
    0x2dbede0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbede5: lea    rdi,[rsp+0x8]
    0x2dbedea: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbedef: lea    rdi,[rsp+0x88]
    0x2dbedf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbedfc: mov    rax,r15
    0x2dbedff: add    rsp,0x108
    0x2dbee06: pop    rbx
    0x2dbee07: pop    r14
    0x2dbee09: pop    r15
    0x2dbee0b: pop    rbp
    0x2dbee0c: ret
    0x2dbee0d: mov    rbx,rax
    0x2dbee10: lea    rdi,[rsp+0x8]
    0x2dbee15: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee1a: jmp    2dbee1f
    0x2dbee1c: mov    rbx,rax
    0x2dbee1f: lea    rdi,[rsp+0x88]
    0x2dbee27: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee2c: mov    rdi,rbx
    0x2dbee2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbed80);
}

// XP2 pending 0x2dbee40
xp2::Type<"Localization::String"> SpyNeutralizeGovernor::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbee40: push   rbp
    0x2dbee41: push   rbx
    0x2dbee42: push   rax
    0x2dbee43: mov    rbx,rdi
    0x2dbee46: mov    rax,QWORD PTR [rsi]
    0x2dbee49: mov    rdi,rsi
    0x2dbee4c: mov    rsi,rdx
    0x2dbee4f: call   QWORD PTR [rax+0xe0]
    0x2dbee55: mov    ebp,eax
    0x2dbee57: lea    rsi,[rip+0x1da9e7]        # 2f99845 <typeinfo name for GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor+0xd5>
    0x2dbee5e: mov    rdi,rbx
    0x2dbee61: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbee66: mov    rdi,rbx
    0x2dbee69: mov    esi,ebp
    0x2dbee6b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbee70: mov    rax,rbx
    0x2dbee73: add    rsp,0x8
    0x2dbee77: pop    rbx
    0x2dbee78: pop    rbp
    0x2dbee79: ret
    0x2dbee7a: mov    rbp,rax
    0x2dbee7d: mov    rdi,rbx
    0x2dbee80: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbee85: mov    rdi,rbp
    0x2dbee88: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbee40);
}

// XP2 pending 0x2dbf9c0
SpyNeutralizeGovernor::~SpyNeutralizeGovernor() {
    /* XP2 assembly
    0x2dbf9c0: push   rbx
    0x2dbf9c1: mov    rbx,rdi
    0x2dbf9c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbf9c9: mov    rdi,rbx
    0x2dbf9cc: pop    rbx
    0x2dbf9cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbf9c0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
