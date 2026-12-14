#include "xp2/GameCore/Unit/Operations/SpyDisruptRocketry.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2daec10
xp2::Type<"Localization::String"> SpyDisruptRocketry::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2daec10: push   rbp
    0x2daec11: push   r15
    0x2daec13: push   r14
    0x2daec15: push   rbx
    0x2daec16: sub    rsp,0x108
    0x2daec1d: mov    r14,rdx
    0x2daec20: mov    rbp,rsi
    0x2daec23: mov    r15,rdi
    0x2daec26: lea    rsi,[rip+0x1e8fc2]        # 2f97bef <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x9f>
    0x2daec2d: lea    rdi,[rsp+0x88]
    0x2daec35: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2daec3a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2daec3f: mov    rbx,rax
    0x2daec42: mov    rax,QWORD PTR [rbp+0x0]
    0x2daec46: mov    rdi,rbp
    0x2daec49: call   QWORD PTR [rax+0x10]
    0x2daec4c: mov    ebp,eax
    0x2daec4e: lea    rdi,[rsp+0x8]
    0x2daec53: lea    rsi,[rsp+0x88]
    0x2daec5b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2daec60: lea    r8,[rsp+0x8]
    0x2daec65: mov    rdi,r15
    0x2daec68: mov    rsi,rbx
    0x2daec6b: mov    edx,ebp
    0x2daec6d: mov    rcx,r14
    0x2daec70: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2daec75: lea    rdi,[rsp+0x8]
    0x2daec7a: call   1e2f960 <Localization::String::~String()@plt>
    0x2daec7f: lea    rdi,[rsp+0x88]
    0x2daec87: call   1e2f960 <Localization::String::~String()@plt>
    0x2daec8c: mov    rax,r15
    0x2daec8f: add    rsp,0x108
    0x2daec96: pop    rbx
    0x2daec97: pop    r14
    0x2daec99: pop    r15
    0x2daec9b: pop    rbp
    0x2daec9c: ret
    0x2daec9d: mov    rbx,rax
    0x2daeca0: lea    rdi,[rsp+0x8]
    0x2daeca5: call   1e2f960 <Localization::String::~String()@plt>
    0x2daecaa: jmp    2daecaf
    0x2daecac: mov    rbx,rax
    0x2daecaf: lea    rdi,[rsp+0x88]
    0x2daecb7: call   1e2f960 <Localization::String::~String()@plt>
    0x2daecbc: mov    rdi,rbx
    0x2daecbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2daec10);
}

// XP2 pending 0x2daecd0
xp2::Type<"Localization::String"> SpyDisruptRocketry::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2daecd0: push   rbx
    0x2daecd1: mov    rbx,rdi
    0x2daecd4: lea    rsi,[rip+0x4e077]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2daecdb: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2daece0: mov    rax,rbx
    0x2daece3: pop    rbx
    0x2daece4: ret
    */
    xp2::unimplemented(0x2daecd0);
}

// XP2 pending 0x2daf6f0
SpyDisruptRocketry::~SpyDisruptRocketry() {
    /* XP2 assembly
    0x2daf6f0: push   rbx
    0x2daf6f1: mov    rbx,rdi
    0x2daf6f4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daf6f9: mov    rdi,rbx
    0x2daf6fc: pop    rbx
    0x2daf6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daf6f0);
}

} // namespace xp2::GameCore::Unit::Operations
