#include "xp2/GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbb2e0
xp2::Type<"Localization::String"> SpyFabricateScandal::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbb2e0: push   rbp
    0x2dbb2e1: push   r15
    0x2dbb2e3: push   r14
    0x2dbb2e5: push   rbx
    0x2dbb2e6: sub    rsp,0x108
    0x2dbb2ed: mov    r14,rdx
    0x2dbb2f0: mov    rbp,rsi
    0x2dbb2f3: mov    r15,rdi
    0x2dbb2f6: lea    rsi,[rip+0x1ddf3b]        # 2f99238 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFabricateScandal+0xa8>
    0x2dbb2fd: lea    rdi,[rsp+0x88]
    0x2dbb305: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbb30a: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbb30f: mov    rbx,rax
    0x2dbb312: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbb316: mov    rdi,rbp
    0x2dbb319: call   QWORD PTR [rax+0x10]
    0x2dbb31c: mov    ebp,eax
    0x2dbb31e: lea    rdi,[rsp+0x8]
    0x2dbb323: lea    rsi,[rsp+0x88]
    0x2dbb32b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbb330: lea    r8,[rsp+0x8]
    0x2dbb335: mov    rdi,r15
    0x2dbb338: mov    rsi,rbx
    0x2dbb33b: mov    edx,ebp
    0x2dbb33d: mov    rcx,r14
    0x2dbb340: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbb345: lea    rdi,[rsp+0x8]
    0x2dbb34a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb34f: lea    rdi,[rsp+0x88]
    0x2dbb357: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb35c: mov    rax,r15
    0x2dbb35f: add    rsp,0x108
    0x2dbb366: pop    rbx
    0x2dbb367: pop    r14
    0x2dbb369: pop    r15
    0x2dbb36b: pop    rbp
    0x2dbb36c: ret
    0x2dbb36d: mov    rbx,rax
    0x2dbb370: lea    rdi,[rsp+0x8]
    0x2dbb375: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb37a: jmp    2dbb37f
    0x2dbb37c: mov    rbx,rax
    0x2dbb37f: lea    rdi,[rsp+0x88]
    0x2dbb387: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb38c: mov    rdi,rbx
    0x2dbb38f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbb2e0);
}

// XP2 pending 0x2dbb3a0
xp2::Type<"Localization::String"> SpyFabricateScandal::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbb3a0: push   r15
    0x2dbb3a2: push   r14
    0x2dbb3a4: push   rbx
    0x2dbb3a5: mov    rbx,rdx
    0x2dbb3a8: mov    r14,rdi
    0x2dbb3ab: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbb3b0: mov    rdi,rax
    0x2dbb3b3: call   1f72800 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_BASE_ENVOYS_REMOVED() const@plt>
    0x2dbb3b8: mov    r15d,eax
    0x2dbb3bb: mov    rdi,rbx
    0x2dbb3be: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2dbb3c3: mov    rdi,rax
    0x2dbb3c6: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2dbb3cb: mov    ebx,eax
    0x2dbb3cd: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbb3d2: mov    rdi,rax
    0x2dbb3d5: call   1f749a0 <GameCore::Game::GlobalParameters::ESPIONAGE_FABRICATE_SCANDAL_LEVEL_ENVOYS_REMOVED() const@plt>
    0x2dbb3da: imul   eax,ebx
    0x2dbb3dd: lea    ebx,[rax+r15*1]
    0x2dbb3e1: lea    rsi,[rip+0x1dde77]        # 2f9925f <typeinfo name for GameCore::Unit::Operations::XP1::SpyFabricateScandal+0xcf>
    0x2dbb3e8: mov    rdi,r14
    0x2dbb3eb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbb3f0: mov    rdi,r14
    0x2dbb3f3: mov    esi,ebx
    0x2dbb3f5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbb3fa: mov    rax,r14
    0x2dbb3fd: pop    rbx
    0x2dbb3fe: pop    r14
    0x2dbb400: pop    r15
    0x2dbb402: ret
    0x2dbb403: mov    rbx,rax
    0x2dbb406: mov    rdi,r14
    0x2dbb409: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbb40e: mov    rdi,rbx
    0x2dbb411: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbb3a0);
}

// XP2 pending 0x2dbce40
SpyFabricateScandal::~SpyFabricateScandal() {
    /* XP2 assembly
    0x2dbce40: push   rbx
    0x2dbce41: mov    rbx,rdi
    0x2dbce44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbce49: mov    rdi,rbx
    0x2dbce4c: pop    rbx
    0x2dbce4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbce40);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
