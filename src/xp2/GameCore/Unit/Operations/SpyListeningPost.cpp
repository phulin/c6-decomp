#include "xp2/GameCore/Unit/Operations/SpyListeningPost.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db1a90
xp2::Type<"Localization::String"> SpyListeningPost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db1a90: push   rbp
    0x2db1a91: push   r14
    0x2db1a93: push   rbx
    0x2db1a94: mov    r14,rdx
    0x2db1a97: mov    rbx,rdi
    0x2db1a9a: mov    rax,QWORD PTR [rsi]
    0x2db1a9d: mov    rdi,rsi
    0x2db1aa0: call   QWORD PTR [rax+0x10]
    0x2db1aa3: mov    ebp,eax
    0x2db1aa5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db1aaa: mov    rdi,rax
    0x2db1aad: mov    esi,ebp
    0x2db1aaf: mov    rdx,r14
    0x2db1ab2: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db1ab7: mov    ebp,eax
    0x2db1ab9: lea    rsi,[rip+0x1e65f5]        # 2f980b5 <typeinfo name for GameCore::Unit::Operations::SpyGreatWorkHeist+0x265>
    0x2db1ac0: mov    rdi,rbx
    0x2db1ac3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db1ac8: mov    rdi,rbx
    0x2db1acb: mov    esi,ebp
    0x2db1acd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db1ad2: mov    rax,rbx
    0x2db1ad5: pop    rbx
    0x2db1ad6: pop    r14
    0x2db1ad8: pop    rbp
    0x2db1ad9: ret
    0x2db1ada: mov    rbp,rax
    0x2db1add: mov    rdi,rbx
    0x2db1ae0: call   1e2f960 <Localization::String::~String()@plt>
    0x2db1ae5: mov    rdi,rbp
    0x2db1ae8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db1a90);
}

// XP2 pending 0x2db1af0
xp2::Type<"Localization::String"> SpyListeningPost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db1af0: push   rbx
    0x2db1af1: mov    rbx,rdi
    0x2db1af4: lea    rsi,[rip+0x4b257]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db1afb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db1b00: mov    rax,rbx
    0x2db1b03: pop    rbx
    0x2db1b04: ret
    */
    xp2::unimplemented(0x2db1af0);
}

// XP2 pending 0x2db1c20
SpyListeningPost::~SpyListeningPost() {
    /* XP2 assembly
    0x2db1c20: push   rbx
    0x2db1c21: mov    rbx,rdi
    0x2db1c24: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db1c29: mov    rdi,rbx
    0x2db1c2c: pop    rbx
    0x2db1c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db1c20);
}

} // namespace xp2::GameCore::Unit::Operations
