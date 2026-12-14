#include "xp2/GameCore/Unit/Operations/SpyGainSources.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dafb90
xp2::Type<"Localization::String"> SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dafb90: push   rbp
    0x2dafb91: push   r15
    0x2dafb93: push   r14
    0x2dafb95: push   rbx
    0x2dafb96: push   rax
    0x2dafb97: mov    rbp,rdx
    0x2dafb9a: mov    r15,rdi
    0x2dafb9d: mov    rax,QWORD PTR [rsi]
    0x2dafba0: mov    rdi,rsi
    0x2dafba3: call   QWORD PTR [rax+0x10]
    0x2dafba6: mov    ebx,eax
    0x2dafba8: call   1f9ecd0 <GameCore::Rules::Espionage::Get()@plt>
    0x2dafbad: mov    rdi,rax
    0x2dafbb0: mov    esi,ebx
    0x2dafbb2: mov    rdx,rbp
    0x2dafbb5: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2dafbba: mov    r14d,eax
    0x2dafbbd: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2dafbc2: mov    rdi,rax
    0x2dafbc5: mov    esi,ebx
    0x2dafbc7: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2dafbcc: test   rax,rax
    0x2dafbcf: je     2dafc24
    0x2dafbd1: mov    rdi,rax
    0x2dafbd4: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x2dafbd9: mov    ebx,eax
    0x2dafbdb: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafbe0: mov    rdi,rax
    0x2dafbe3: call   1f4aa40 <GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const@plt>
    0x2dafbe8: mov    ebp,eax
    0x2dafbea: imul   ebp,ebx
    0x2dafbed: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2dafbf2: mov    rdi,rax
    0x2dafbf5: mov    esi,ebp
    0x2dafbf7: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2dafbfc: mov    ebp,eax
    0x2dafbfe: lea    rsi,[rip+0x1e813e]        # 2f97d43 <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x1f3>
    0x2dafc05: mov    rdi,r15
    0x2dafc08: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dafc0d: mov    rdi,r15
    0x2dafc10: mov    esi,r14d
    0x2dafc13: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafc18: mov    rdi,r15
    0x2dafc1b: mov    esi,ebp
    0x2dafc1d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafc22: jmp    2dafc2c
    0x2dafc24: mov    rdi,r15
    0x2dafc27: call   1eeb740 <Localization::String::String()@plt>
    0x2dafc2c: mov    rax,r15
    0x2dafc2f: add    rsp,0x8
    0x2dafc33: pop    rbx
    0x2dafc34: pop    r14
    0x2dafc36: pop    r15
    0x2dafc38: pop    rbp
    0x2dafc39: ret
    0x2dafc3a: mov    rbx,rax
    0x2dafc3d: mov    rdi,r15
    0x2dafc40: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafc45: mov    rdi,rbx
    0x2dafc48: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dafb90);
}

// XP2 pending 0x2dafc50
xp2::Type<"Localization::String"> SpyGainSources::GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2dafc50: push   rbp
    0x2dafc51: push   r15
    0x2dafc53: push   r14
    0x2dafc55: push   rbx
    0x2dafc56: sub    rsp,0x88
    0x2dafc5d: mov    rbp,rsi
    0x2dafc60: mov    r15,rdi
    0x2dafc63: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2dafc68: mov    rbx,rax
    0x2dafc6b: mov    rax,QWORD PTR [rbp+0x0]
    0x2dafc6f: mov    rdi,rbp
    0x2dafc72: call   QWORD PTR [rax+0x10]
    0x2dafc75: mov    rdi,rbx
    0x2dafc78: mov    esi,eax
    0x2dafc7a: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2dafc7f: mov    rbp,rax
    0x2dafc82: test   rbp,rbp
    0x2dafc85: je     2dafd0f
    0x2dafc8b: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafc90: mov    rdi,rax
    0x2dafc93: call   1e2d3a0 <GameCore::Game::GlobalParameters::ESPIONAGE_BONUS_GAIN_SOURCES() const@plt>
    0x2dafc98: mov    r14d,eax
    0x2dafc9b: mov    rdi,rbp
    0x2dafc9e: call   1e278c0 <GameCore::Definition::UnitOperation::GetTurns() const@plt>
    0x2dafca3: mov    ebx,eax
    0x2dafca5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2dafcaa: mov    rdi,rax
    0x2dafcad: call   1f4aa40 <GameCore::Game::GlobalParameters::ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER() const@plt>
    0x2dafcb2: mov    ebp,eax
    0x2dafcb4: imul   ebp,ebx
    0x2dafcb7: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x2dafcbc: mov    rdi,rax
    0x2dafcbf: mov    esi,ebp
    0x2dafcc1: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x2dafcc6: mov    ebp,eax
    0x2dafcc8: mov    rdi,r15
    0x2dafccb: call   1eeb740 <Localization::String::String()@plt>
    0x2dafcd0: lea    rsi,[rip+0x1e8087]        # 2f97d5e <typeinfo name for GameCore::Unit::Operations::SpyDisruptRocketry+0x20e>
    0x2dafcd7: lea    rdi,[rsp+0x8]
    0x2dafcdc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dafce1: lea    rsi,[rsp+0x8]
    0x2dafce6: mov    rdi,r15
    0x2dafce9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dafcee: lea    rdi,[rsp+0x8]
    0x2dafcf3: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafcf8: mov    rdi,r15
    0x2dafcfb: mov    esi,r14d
    0x2dafcfe: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafd03: mov    rdi,r15
    0x2dafd06: mov    esi,ebp
    0x2dafd08: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dafd0d: jmp    2dafd17
    0x2dafd0f: mov    rdi,r15
    0x2dafd12: call   1eeb740 <Localization::String::String()@plt>
    0x2dafd17: mov    rax,r15
    0x2dafd1a: add    rsp,0x88
    0x2dafd21: pop    rbx
    0x2dafd22: pop    r14
    0x2dafd24: pop    r15
    0x2dafd26: pop    rbp
    0x2dafd27: ret
    0x2dafd28: mov    rbp,rax
    0x2dafd2b: lea    rdi,[rsp+0x8]
    0x2dafd30: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafd35: jmp    2dafd3c
    0x2dafd37: jmp    2dafd39
    0x2dafd39: mov    rbp,rax
    0x2dafd3c: mov    rdi,r15
    0x2dafd3f: call   1e2f960 <Localization::String::~String()@plt>
    0x2dafd44: mov    rdi,rbp
    0x2dafd47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dafc50);
}

// XP2 pending 0x2db00a0
SpyGainSources::~SpyGainSources() {
    /* XP2 assembly
    0x2db00a0: push   rbx
    0x2db00a1: mov    rbx,rdi
    0x2db00a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db00a9: mov    rdi,rbx
    0x2db00ac: pop    rbx
    0x2db00ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db00a0);
}

} // namespace xp2::GameCore::Unit::Operations
