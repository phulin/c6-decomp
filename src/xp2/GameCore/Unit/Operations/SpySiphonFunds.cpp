#include "xp2/GameCore/Unit/Operations/SpySiphonFunds.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db3c60
xp2::Type<"Localization::String"> SpySiphonFunds::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db3c60: push   r15
    0x2db3c62: push   r14
    0x2db3c64: push   r12
    0x2db3c66: push   rbx
    0x2db3c67: sub    rsp,0x108
    0x2db3c6e: mov    r15,rdx
    0x2db3c71: mov    rbx,rsi
    0x2db3c74: mov    r14,rdi
    0x2db3c77: lea    rsi,[rip+0x1e47d9]        # 2f98457 <typeinfo name for GameCore::Unit::Operations::SpySiphonFunds+0x97>
    0x2db3c7e: lea    rdi,[rsp+0x8]
    0x2db3c83: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db3c88: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3c8d: mov    r12,rax
    0x2db3c90: mov    rax,QWORD PTR [rbx]
    0x2db3c93: mov    rdi,rbx
    0x2db3c96: call   QWORD PTR [rax+0x10]
    0x2db3c99: mov    rdi,r12
    0x2db3c9c: mov    esi,eax
    0x2db3c9e: mov    rdx,r15
    0x2db3ca1: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db3ca6: lea    rdi,[rsp+0x8]
    0x2db3cab: mov    esi,eax
    0x2db3cad: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db3cb2: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3cb7: mov    r12,rax
    0x2db3cba: mov    rax,QWORD PTR [rbx]
    0x2db3cbd: mov    rdi,rbx
    0x2db3cc0: call   QWORD PTR [rax+0x10]
    0x2db3cc3: mov    ebx,eax
    0x2db3cc5: lea    rdi,[rsp+0x88]
    0x2db3ccd: lea    rsi,[rsp+0x8]
    0x2db3cd2: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db3cd7: lea    r8,[rsp+0x88]
    0x2db3cdf: mov    rdi,r14
    0x2db3ce2: mov    rsi,r12
    0x2db3ce5: mov    edx,ebx
    0x2db3ce7: mov    rcx,r15
    0x2db3cea: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db3cef: lea    rdi,[rsp+0x88]
    0x2db3cf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3cfc: lea    rdi,[rsp+0x8]
    0x2db3d01: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d06: mov    rax,r14
    0x2db3d09: add    rsp,0x108
    0x2db3d10: pop    rbx
    0x2db3d11: pop    r12
    0x2db3d13: pop    r14
    0x2db3d15: pop    r15
    0x2db3d17: ret
    0x2db3d18: mov    rbx,rax
    0x2db3d1b: lea    rdi,[rsp+0x88]
    0x2db3d23: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d28: jmp    2db3d2d
    0x2db3d2a: mov    rbx,rax
    0x2db3d2d: lea    rdi,[rsp+0x8]
    0x2db3d32: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3d37: mov    rdi,rbx
    0x2db3d3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db3c60);
}

// XP2 pending 0x2db3d40
xp2::Type<"Localization::String"> SpySiphonFunds::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db3d40: push   rbp
    0x2db3d41: push   r15
    0x2db3d43: push   r14
    0x2db3d45: push   r12
    0x2db3d47: push   rbx
    0x2db3d48: sub    rsp,0x10
    0x2db3d4c: mov    rbp,rcx
    0x2db3d4f: mov    r14,rdx
    0x2db3d52: mov    r12,rdi
    0x2db3d55: test   rbp,rbp
    0x2db3d58: je     2db3de8
    0x2db3d5e: mov    rax,QWORD PTR [rsi]
    0x2db3d61: mov    rdi,rsi
    0x2db3d64: call   QWORD PTR [rax+0x10]
    0x2db3d67: mov    r15d,eax
    0x2db3d6a: mov    rax,QWORD PTR [rbp+0x0]
    0x2db3d6e: mov    rdi,rbp
    0x2db3d71: call   QWORD PTR [rax+0x38]
    0x2db3d74: lea    rbp,[rsp+0x8]
    0x2db3d79: mov    rdi,rbp
    0x2db3d7c: mov    rsi,rax
    0x2db3d7f: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db3d84: mov    rdi,rbp
    0x2db3d87: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2db3d8c: test   rax,rax
    0x2db3d8f: je     2db3de8
    0x2db3d91: mov    rcx,QWORD PTR [rip+0xd58c68]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x2db3d98: mov    edx,DWORD PTR [rcx]
    0x2db3d9a: mov    rbp,rsp
    0x2db3d9d: mov    rdi,rbp
    0x2db3da0: mov    rsi,rax
    0x2db3da3: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x2db3da8: mov    rdi,rbp
    0x2db3dab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2db3db0: mov    ebp,eax
    0x2db3db2: add    ebp,0x1
    0x2db3db5: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db3dba: mov    rdi,rax
    0x2db3dbd: mov    esi,r15d
    0x2db3dc0: mov    rdx,r14
    0x2db3dc3: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2db3dc8: mov    ebx,eax
    0x2db3dca: imul   ebx,ebp
    0x2db3dcd: lea    rsi,[rip+0x1e469f]        # 2f98473 <typeinfo name for GameCore::Unit::Operations::SpySiphonFunds+0xb3>
    0x2db3dd4: mov    rdi,r12
    0x2db3dd7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db3ddc: mov    rdi,r12
    0x2db3ddf: mov    esi,ebx
    0x2db3de1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db3de6: jmp    2db3df7
    0x2db3de8: lea    rsi,[rip+0x48f63]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db3def: mov    rdi,r12
    0x2db3df2: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db3df7: mov    rax,r12
    0x2db3dfa: add    rsp,0x10
    0x2db3dfe: pop    rbx
    0x2db3dff: pop    r12
    0x2db3e01: pop    r14
    0x2db3e03: pop    r15
    0x2db3e05: pop    rbp
    0x2db3e06: ret
    0x2db3e07: mov    rbx,rax
    0x2db3e0a: mov    rdi,r12
    0x2db3e0d: call   1e2f960 <Localization::String::~String()@plt>
    0x2db3e12: mov    rdi,rbx
    0x2db3e15: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db3d40);
}

// XP2 pending 0x2db4590
SpySiphonFunds::~SpySiphonFunds() {
    /* XP2 assembly
    0x2db4590: push   rbx
    0x2db4591: mov    rbx,rdi
    0x2db4594: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db4599: mov    rdi,rbx
    0x2db459c: pop    rbx
    0x2db459d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db4590);
}

} // namespace xp2::GameCore::Unit::Operations
