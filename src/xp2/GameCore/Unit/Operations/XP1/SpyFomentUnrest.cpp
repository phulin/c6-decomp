#include "xp2/GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbd2c0
xp2::Type<"Localization::String"> SpyFomentUnrest::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dbd2c0: push   rbp
    0x2dbd2c1: push   r15
    0x2dbd2c3: push   r14
    0x2dbd2c5: push   rbx
    0x2dbd2c6: sub    rsp,0x108
    0x2dbd2cd: mov    r14,rdx
    0x2dbd2d0: mov    rbp,rsi
    0x2dbd2d3: mov    r15,rdi
    0x2dbd2d6: lea    rsi,[rip+0x1dc163]        # 2f99440 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFomentUnrest+0xa0>
    0x2dbd2dd: lea    rdi,[rsp+0x88]
    0x2dbd2e5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbd2ea: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dbd2ef: mov    rbx,rax
    0x2dbd2f2: mov    rax,QWORD PTR [rbp+0x0]
    0x2dbd2f6: mov    rdi,rbp
    0x2dbd2f9: call   QWORD PTR [rax+0x10]
    0x2dbd2fc: mov    ebp,eax
    0x2dbd2fe: lea    rdi,[rsp+0x8]
    0x2dbd303: lea    rsi,[rsp+0x88]
    0x2dbd30b: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2dbd310: lea    r8,[rsp+0x8]
    0x2dbd315: mov    rdi,r15
    0x2dbd318: mov    rsi,rbx
    0x2dbd31b: mov    edx,ebp
    0x2dbd31d: mov    rcx,r14
    0x2dbd320: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2dbd325: lea    rdi,[rsp+0x8]
    0x2dbd32a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd32f: lea    rdi,[rsp+0x88]
    0x2dbd337: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd33c: mov    rax,r15
    0x2dbd33f: add    rsp,0x108
    0x2dbd346: pop    rbx
    0x2dbd347: pop    r14
    0x2dbd349: pop    r15
    0x2dbd34b: pop    rbp
    0x2dbd34c: ret
    0x2dbd34d: mov    rbx,rax
    0x2dbd350: lea    rdi,[rsp+0x8]
    0x2dbd355: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd35a: jmp    2dbd35f
    0x2dbd35c: mov    rbx,rax
    0x2dbd35f: lea    rdi,[rsp+0x88]
    0x2dbd367: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd36c: mov    rdi,rbx
    0x2dbd36f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbd2c0);
}

// XP2 pending 0x2dbd380
xp2::Type<"Localization::String"> SpyFomentUnrest::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dbd380: push   rbp
    0x2dbd381: push   r15
    0x2dbd383: push   r14
    0x2dbd385: push   rbx
    0x2dbd386: push   rax
    0x2dbd387: mov    r14,rdx
    0x2dbd38a: mov    rbx,rdi
    0x2dbd38d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbd392: mov    rdi,rax
    0x2dbd395: call   1f2bdb0 <GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE() const@plt>
    0x2dbd39a: mov    r15d,eax
    0x2dbd39d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dbd3a2: mov    rdi,rax
    0x2dbd3a5: call   1ef0460 <GameCore::Game::GlobalParameters::ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE() const@plt>
    0x2dbd3aa: mov    ebp,eax
    0x2dbd3ac: mov    rdi,r14
    0x2dbd3af: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2dbd3b4: mov    rdi,rax
    0x2dbd3b7: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2dbd3bc: imul   eax,ebp
    0x2dbd3bf: lea    esi,[rax+r15*1]
    0x2dbd3c3: mov    rbp,rsp
    0x2dbd3c6: mov    rdi,rbp
    0x2dbd3c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2dbd3ce: lea    rsi,[rip+0x1dc08e]        # 2f99463 <typeinfo name for GameCore::Unit::Operations::XP1::SpyFomentUnrest+0xc3>
    0x2dbd3d5: mov    rdi,rbx
    0x2dbd3d8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dbd3dd: mov    rdi,rbp
    0x2dbd3e0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2dbd3e5: mov    rdi,rbx
    0x2dbd3e8: mov    esi,eax
    0x2dbd3ea: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dbd3ef: mov    rax,rbx
    0x2dbd3f2: add    rsp,0x8
    0x2dbd3f6: pop    rbx
    0x2dbd3f7: pop    r14
    0x2dbd3f9: pop    r15
    0x2dbd3fb: pop    rbp
    0x2dbd3fc: ret
    0x2dbd3fd: mov    rbp,rax
    0x2dbd400: mov    rdi,rbx
    0x2dbd403: call   1e2f960 <Localization::String::~String()@plt>
    0x2dbd408: mov    rdi,rbp
    0x2dbd40b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dbd380);
}

// XP2 pending 0x2dbde70
SpyFomentUnrest::~SpyFomentUnrest() {
    /* XP2 assembly
    0x2dbde70: push   rbx
    0x2dbde71: mov    rbx,rdi
    0x2dbde74: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbde79: mov    rdi,rbx
    0x2dbde7c: pop    rbx
    0x2dbde7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbde70);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
