#include "xp2/GameCore/Unit/Operations/SpyStealTechBoost.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db4c80
xp2::Type<"Localization::String"> SpyStealTechBoost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2db4c80: push   rbp
    0x2db4c81: push   r15
    0x2db4c83: push   r14
    0x2db4c85: push   rbx
    0x2db4c86: sub    rsp,0x108
    0x2db4c8d: mov    r14,rdx
    0x2db4c90: mov    rbp,rsi
    0x2db4c93: mov    r15,rdi
    0x2db4c96: lea    rsi,[rip+0x1e3995]        # 2f98632 <typeinfo name for GameCore::Unit::Operations::SpyStealTechBoost+0xc2>
    0x2db4c9d: lea    rdi,[rsp+0x88]
    0x2db4ca5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db4caa: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2db4caf: mov    rbx,rax
    0x2db4cb2: mov    rax,QWORD PTR [rbp+0x0]
    0x2db4cb6: mov    rdi,rbp
    0x2db4cb9: call   QWORD PTR [rax+0x10]
    0x2db4cbc: mov    ebp,eax
    0x2db4cbe: lea    rdi,[rsp+0x8]
    0x2db4cc3: lea    rsi,[rsp+0x88]
    0x2db4ccb: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2db4cd0: lea    r8,[rsp+0x8]
    0x2db4cd5: mov    rdi,r15
    0x2db4cd8: mov    rsi,rbx
    0x2db4cdb: mov    edx,ebp
    0x2db4cdd: mov    rcx,r14
    0x2db4ce0: call   1f210c0 <GameCore::Rules::Espionage::Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes, GameCore::Unit::Instance*, Localization::String)@plt>
    0x2db4ce5: lea    rdi,[rsp+0x8]
    0x2db4cea: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4cef: lea    rdi,[rsp+0x88]
    0x2db4cf7: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4cfc: mov    rax,r15
    0x2db4cff: add    rsp,0x108
    0x2db4d06: pop    rbx
    0x2db4d07: pop    r14
    0x2db4d09: pop    r15
    0x2db4d0b: pop    rbp
    0x2db4d0c: ret
    0x2db4d0d: mov    rbx,rax
    0x2db4d10: lea    rdi,[rsp+0x8]
    0x2db4d15: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4d1a: jmp    2db4d1f
    0x2db4d1c: mov    rbx,rax
    0x2db4d1f: lea    rdi,[rsp+0x88]
    0x2db4d27: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4d2c: mov    rdi,rbx
    0x2db4d2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db4c80);
}

// XP2 pending 0x2db4d40
xp2::Type<"Localization::String"> SpyStealTechBoost::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2db4d40: push   rbp
    0x2db4d41: push   r15
    0x2db4d43: push   r14
    0x2db4d45: push   r13
    0x2db4d47: push   r12
    0x2db4d49: push   rbx
    0x2db4d4a: sub    rsp,0x88
    0x2db4d51: mov    rbx,rcx
    0x2db4d54: mov    rbp,rdx
    0x2db4d57: mov    r13,rsi
    0x2db4d5a: mov    r15,rdi
    0x2db4d5d: test   rbx,rbx
    0x2db4d60: je     2db4e4e
    0x2db4d66: mov    rdi,rbp
    0x2db4d69: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db4d6e: mov    edi,eax
    0x2db4d70: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2db4d75: mov    r12,rax
    0x2db4d78: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2db4d7d: mov    QWORD PTR [rsp],rax
    0x2db4d81: mov    rax,QWORD PTR [rbx]
    0x2db4d84: mov    rdi,rbx
    0x2db4d87: call   QWORD PTR [rax+0x38]
    0x2db4d8a: lea    rbx,[rsp+0x8]
    0x2db4d8f: mov    rdi,rbx
    0x2db4d92: mov    rsi,rax
    0x2db4d95: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2db4d9a: mov    rdi,rbx
    0x2db4d9d: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2db4da2: mov    rbx,rax
    0x2db4da5: test   rbx,rbx
    0x2db4da8: je     2db4e4e
    0x2db4dae: mov    rdi,r12
    0x2db4db1: call   1f9f390 <GameCore::Player::Instance::GetEspionage() const@plt>
    0x2db4db6: mov    rdi,rax
    0x2db4db9: call   1f7f810 <GameCore::Player::Espionage::GetExtraStealTechBoosts() const@plt>
    0x2db4dbe: mov    r12d,eax
    0x2db4dc1: mov    rax,QWORD PTR [r13+0x0]
    0x2db4dc5: mov    r14,QWORD PTR [rax+0xc8]
    0x2db4dcc: mov    rdi,rbp
    0x2db4dcf: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2db4dd4: mov    ebp,eax
    0x2db4dd6: mov    rdi,rbx
    0x2db4dd9: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2db4dde: mov    rdi,r13
    0x2db4de1: mov    esi,ebp
    0x2db4de3: mov    edx,eax
    0x2db4de5: call   r14
    0x2db4de8: mov    ebx,eax
    0x2db4dea: cmp    ebx,0xffffffff
    0x2db4ded: je     2db4e4e
    0x2db4def: mov    rdi,r15
    0x2db4df2: call   1eeb740 <Localization::String::String()@plt>
    0x2db4df7: lea    rsi,[rip+0x1e384e]        # 2f9864c <typeinfo name for GameCore::Unit::Operations::SpyStealTechBoost+0xdc>
    0x2db4dfe: lea    rdi,[rsp+0x8]
    0x2db4e03: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2db4e08: lea    rsi,[rsp+0x8]
    0x2db4e0d: mov    rdi,r15
    0x2db4e10: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2db4e15: add    r12d,0x1
    0x2db4e19: lea    rdi,[rsp+0x8]
    0x2db4e1e: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e23: mov    rdi,r15
    0x2db4e26: mov    esi,r12d
    0x2db4e29: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2db4e2e: mov    rdi,QWORD PTR [rsp]
    0x2db4e32: mov    esi,ebx
    0x2db4e34: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2db4e39: mov    rdi,rax
    0x2db4e3c: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x2db4e41: mov    rdi,r15
    0x2db4e44: mov    rsi,rax
    0x2db4e47: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2db4e4c: jmp    2db4e5d
    0x2db4e4e: lea    rsi,[rip+0x47efd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2db4e55: mov    rdi,r15
    0x2db4e58: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2db4e5d: mov    rax,r15
    0x2db4e60: add    rsp,0x88
    0x2db4e67: pop    rbx
    0x2db4e68: pop    r12
    0x2db4e6a: pop    r13
    0x2db4e6c: pop    r14
    0x2db4e6e: pop    r15
    0x2db4e70: pop    rbp
    0x2db4e71: ret
    0x2db4e72: mov    rbx,rax
    0x2db4e75: lea    rdi,[rsp+0x8]
    0x2db4e7a: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e7f: jmp    2db4e86
    0x2db4e81: jmp    2db4e83
    0x2db4e83: mov    rbx,rax
    0x2db4e86: mov    rdi,r15
    0x2db4e89: call   1e2f960 <Localization::String::~String()@plt>
    0x2db4e8e: mov    rdi,rbx
    0x2db4e91: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2db4d40);
}

// XP2 pending 0x2db58d0
SpyStealTechBoost::~SpyStealTechBoost() {
    /* XP2 assembly
    0x2db58d0: push   rbx
    0x2db58d1: mov    rbx,rdi
    0x2db58d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db58d9: mov    rdi,rbx
    0x2db58dc: pop    rbx
    0x2db58dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db58d0);
}

} // namespace xp2::GameCore::Unit::Operations
