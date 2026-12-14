#include "xp2/GameCore/Unit/Operations/SpySabotageProduction.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db2ac0
xp2::Type<"Localization::String"> SpySabotageProduction::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db2ac0: push   rbp
    0x2db2ac1: push   r15
    0x2db2ac3: push   r14
    0x2db2ac5: push   rbx
    0x2db2ac6: sub    rsp,0x108
    0x2db2acd: mov    r14,rdx
    0x2db2ad0: mov    rbp,rsi
    0x2db2ad3: mov    r15,rdi
    0x2db2ad6: lea    rsi,[rip+0x1e57c8]        # 2f982a5 <typeinfo name for GameCore::Unit::Operations::SpySabotageProduction+0xa5>
    0x2db2add: lea    rdi,[rsp+0x88]
    0x2db2ae5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db2aea: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db2aef: mov    rbx,rax
    0x2db2af2: mov    rax,QWORD PTR [rbp+0x0]
    0x2db2af6: mov    rdi,rbp
    0x2db2af9: call   QWORD PTR [rax+0x10]
    0x2db2afc: mov    ebp,eax
    0x2db2afe: lea    rdi,[rsp+0x8]
    0x2db2b03: lea    rsi,[rsp+0x88]
    0x2db2b0b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db2b10: lea    r8,[rsp+0x8]
    0x2db2b15: mov    rdi,r15
    0x2db2b18: mov    rsi,rbx
    0x2db2b1b: mov    edx,ebp
    0x2db2b1d: mov    rcx,r14
    0x2db2b20: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db2b25: lea    rdi,[rsp+0x8]
    0x2db2b2a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b2f: lea    rdi,[rsp+0x88]
    0x2db2b37: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b3c: mov    rax,r15
    0x2db2b3f: add    rsp,0x108
    0x2db2b46: pop    rbx
    0x2db2b47: pop    r14
    0x2db2b49: pop    r15
    0x2db2b4b: pop    rbp
    0x2db2b4c: ret
    0x2db2b4d: mov    rbx,rax
    0x2db2b50: lea    rdi,[rsp+0x8]
    0x2db2b55: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b5a: jmp    2db2b5f
    0x2db2b5c: mov    rbx,rax
    0x2db2b5f: lea    rdi,[rsp+0x88]
    0x2db2b67: call   1e2f960 <Localization::String::~String()@plt>
    0x2db2b6c: mov    rdi,rbx
    0x2db2b6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db2ac0);
}

// XP2 pending 0x2db2b80
xp2::Type<"Localization::String"> SpySabotageProduction::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db2b80: push   rbx
    0x2db2b81: mov    rbx,rdi
    0x2db2b84: lea    rsi,[rip+0x4a1c7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db2b8b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db2b90: mov    rax,rbx
    0x2db2b93: pop    rbx
    0x2db2b94: ret
    */
    xp2::unimplemented(0x2db2b80);
}

// XP2 pending 0x2db35a0
SpySabotageProduction::~SpySabotageProduction() {
    /* XP2 assembly
    0x2db35a0: push   rbx
    0x2db35a1: mov    rbx,rdi
    0x2db35a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db35a9: mov    rdi,rbx
    0x2db35ac: pop    rbx
    0x2db35ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db35a0);
}

} // namespace xp2::GameCore::Unit::Operations
