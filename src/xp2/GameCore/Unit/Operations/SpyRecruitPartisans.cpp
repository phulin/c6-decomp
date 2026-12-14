#include "xp2/GameCore/Unit/Operations/SpyRecruitPartisans.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db2210
xp2::Type<"Localization::String"> SpyRecruitPartisans::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db2210: push   rbp
    0x2db2211: push   r15
    0x2db2213: push   r14
    0x2db2215: push   rbx
    0x2db2216: sub    rsp,0x108
    0x2db221d: mov    r14,rdx
    0x2db2220: mov    rbp,rsi
    0x2db2223: mov    r15,rdi
    0x2db2226: lea    rsi,[rip+0x1e5f51]        # 2f9817e <typeinfo name for GameCore::Unit::Operations::SpyListeningPost+0x9e>
    0x2db222d: lea    rdi,[rsp+0x88]
    0x2db2235: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db223a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db223f: mov    rbx,rax
    0x2db2242: mov    rax,QWORD PTR [rbp+0x0]
    0x2db2246: mov    rdi,rbp
    0x2db2249: call   QWORD PTR [rax+0x10]
    0x2db224c: mov    ebp,eax
    0x2db224e: lea    rdi,[rsp+0x8]
    0x2db2253: lea    rsi,[rsp+0x88]
    0x2db225b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db2260: lea    r8,[rsp+0x8]
    0x2db2265: mov    rdi,r15
    0x2db2268: mov    rsi,rbx
    0x2db226b: mov    edx,ebp
    0x2db226d: mov    rcx,r14
    0x2db2270: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db2275: lea    rdi,[rsp+0x8]
    0x2db227a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db227f: lea    rdi,[rsp+0x88]
    0x2db2287: call   1e2f960 <Localization::String::~String()@plt>
    0x2db228c: mov    rax,r15
    0x2db228f: add    rsp,0x108
    0x2db2296: pop    rbx
    0x2db2297: pop    r14
    0x2db2299: pop    r15
    0x2db229b: pop    rbp
    0x2db229c: ret
    0x2db229d: mov    rbx,rax
    0x2db22a0: lea    rdi,[rsp+0x8]
    0x2db22a5: call   1e2f960 <Localization::String::~String()@plt>
    0x2db22aa: jmp    2db22af
    0x2db22ac: mov    rbx,rax
    0x2db22af: lea    rdi,[rsp+0x88]
    0x2db22b7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db22bc: mov    rdi,rbx
    0x2db22bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db2210);
}

// XP2 pending 0x2db22d0
xp2::Type<"Localization::String"> SpyRecruitPartisans::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db22d0: push   rbx
    0x2db22d1: mov    rbx,rdi
    0x2db22d4: lea    rsi,[rip+0x4aa77]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db22db: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db22e0: mov    rax,rbx
    0x2db22e3: pop    rbx
    0x2db22e4: ret
    */
    xp2::unimplemented(0x2db22d0);
}

// XP2 pending 0x2db2490
SpyRecruitPartisans::~SpyRecruitPartisans() {
    /* XP2 assembly
    0x2db2490: push   rbx
    0x2db2491: mov    rbx,rdi
    0x2db2494: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db2499: mov    rdi,rbx
    0x2db249c: pop    rbx
    0x2db249d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db2490);
}

} // namespace xp2::GameCore::Unit::Operations
