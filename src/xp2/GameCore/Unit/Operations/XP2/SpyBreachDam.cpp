#include "xp2/GameCore/Unit/Operations/XP2/SpyBreachDam.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc9290
xp2::Type<"Localization::String"> SpyBreachDam::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dc9290: push   rbp
    0x2dc9291: push   r15
    0x2dc9293: push   r14
    0x2dc9295: push   rbx
    0x2dc9296: sub    rsp,0x108
    0x2dc929d: mov    r14,rdx
    0x2dc92a0: mov    rbp,rsi
    0x2dc92a3: mov    r15,rdi
    0x2dc92a6: lea    rsi,[rip+0x1d196d]        # 2f9ac1a <typeinfo name for GameCore::Unit::Operations::XP2::SpyBreachDam+0x9a>
    0x2dc92ad: lea    rdi,[rsp+0x88]
    0x2dc92b5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dc92ba: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dc92bf: mov    rbx,rax
    0x2dc92c2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dc92c6: mov    rdi,rbp
    0x2dc92c9: call   QWORD PTR [rax+0x10]
    0x2dc92cc: mov    ebp,eax
    0x2dc92ce: lea    rdi,[rsp+0x8]
    0x2dc92d3: lea    rsi,[rsp+0x88]
    0x2dc92db: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dc92e0: lea    r8,[rsp+0x8]
    0x2dc92e5: mov    rdi,r15
    0x2dc92e8: mov    rsi,rbx
    0x2dc92eb: mov    edx,ebp
    0x2dc92ed: mov    rcx,r14
    0x2dc92f0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dc92f5: lea    rdi,[rsp+0x8]
    0x2dc92fa: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc92ff: lea    rdi,[rsp+0x88]
    0x2dc9307: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc930c: mov    rax,r15
    0x2dc930f: add    rsp,0x108
    0x2dc9316: pop    rbx
    0x2dc9317: pop    r14
    0x2dc9319: pop    r15
    0x2dc931b: pop    rbp
    0x2dc931c: ret
    0x2dc931d: mov    rbx,rax
    0x2dc9320: lea    rdi,[rsp+0x8]
    0x2dc9325: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc932a: jmp    2dc932f
    0x2dc932c: mov    rbx,rax
    0x2dc932f: lea    rdi,[rsp+0x88]
    0x2dc9337: call   1e2f960 <Localization::String::~String()@plt>
    0x2dc933c: mov    rdi,rbx
    0x2dc933f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dc9290);
}

// XP2 pending 0x2dc9350
xp2::Type<"Localization::String"> SpyBreachDam::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dc9350: push   rbx
    0x2dc9351: mov    rbx,rdi
    0x2dc9354: lea    rsi,[rip+0x339f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2dc935b: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2dc9360: mov    rax,rbx
    0x2dc9363: pop    rbx
    0x2dc9364: ret
    */
    xp2::unimplemented(0x2dc9350);
}

// XP2 pending 0x2dc9ef0
SpyBreachDam::~SpyBreachDam() {
    /* XP2 assembly
    0x2dc9ef0: push   rbx
    0x2dc9ef1: mov    rbx,rdi
    0x2dc9ef4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc9ef9: mov    rdi,rbx
    0x2dc9efc: pop    rbx
    0x2dc9efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc9ef0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
