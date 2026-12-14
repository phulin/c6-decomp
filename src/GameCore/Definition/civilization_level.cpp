#include "GameCore/Definition/civilization_level.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    /* XP2 assembly
    0x21eff10: push   r14
    0x21eff12: push   rbx
    0x21eff13: push   rax
    0x21eff14: mov    rbx,rsi
    0x21eff17: mov    r14,rdi
    0x21eff1a: lea    rdi,[r14+0x20]
    0x21eff1e: test   rbx,rbx
    0x21eff21: je     21eff35
    0x21eff23: mov    rsi,rbx
    0x21eff26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eff2b: mov    rdi,rbx
    0x21eff2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eff33: jmp    21eff3c
    0x21eff35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eff3a: xor    eax,eax
    0x21eff3c: mov    DWORD PTR [r14+0x18],eax
    0x21eff40: add    rsp,0x8
    0x21eff44: pop    rbx
    0x21eff45: pop    r14
    0x21eff47: ret
    */
    ::xp2::unimplemented(0x21eff10);
}

// XP2 pending 0x222a540
void CivilizationLevel::Construct() {
    /* XP2 assembly
    0x222a540: push   r14
    0x222a542: push   rbx
    0x222a543: push   rax
    0x222a544: mov    rbx,rdi
    0x222a547: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222a54c: mov    rax,QWORD PTR [rip+0x18e548d]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x222a553: add    rax,0x10
    0x222a557: mov    QWORD PTR [rbx],rax
    0x222a55a: lea    rdi,[rbx+0x20]
    0x222a55e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222a563: add    rbx,0x30
    0x222a567: mov    rdi,rbx
    0x222a56a: add    rsp,0x8
    0x222a56e: pop    rbx
    0x222a56f: pop    r14
    0x222a571: jmp    1ee6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::DefinitionReferenceCollection()@plt>
    0x222a576: mov    r14,rax
    0x222a579: mov    rdi,rbx
    0x222a57c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222a581: mov    rdi,r14
    0x222a584: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222a540);
}

// XP2 pending 0x227a070
// XP2 pending 0x227a0a0
void CivilizationLevel::Destruct() {
    /* XP2 assembly
    0x227a070: push   rbx
    0x227a071: mov    rbx,rdi
    0x227a074: mov    rax,QWORD PTR [rip+0x1895965]        # 3b0f9e0 <vtable for GameCore::Definition::CivilizationLevel+0xeb878>
    0x227a07b: add    rax,0x10
    0x227a07f: mov    QWORD PTR [rbx],rax
    0x227a082: lea    rdi,[rbx+0x30]
    0x227a086: call   1e2b8b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::~DefinitionReferenceCollection()@plt>
    0x227a08b: lea    rdi,[rbx+0x20]
    0x227a08f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a094: mov    rdi,rbx
    0x227a097: pop    rbx
    0x227a098: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a0a0: push   rbx
    0x227a0a1: mov    rbx,rdi
    0x227a0a4: call   1e9c410 <GameCore::Definition::CivilizationLevel::~CivilizationLevel()@plt>
    0x227a0a9: mov    rdi,rbx
    0x227a0ac: pop    rbx
    0x227a0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a070);
}

// XP2 pending 0x231b3d0
void CivilizationLevel::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b3d0: push   r14
    0x231b3d2: push   rbx
    0x231b3d3: push   rax
    0x231b3d4: mov    r14,rsi
    0x231b3d7: mov    rbx,rdi
    0x231b3da: call   1ec7b80 <GameCore::Definition::CivilizationLevel::GetTypeName() const@plt>
    0x231b3df: mov    rdi,rbx
    0x231b3e2: mov    rsi,r14
    0x231b3e5: mov    rdx,rax
    0x231b3e8: add    rsp,0x8
    0x231b3ec: pop    rbx
    0x231b3ed: pop    r14
    0x231b3ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b3d0);
}

// XP2 pending 0x231b400
const char * CivilizationLevel::GetTypeName() const {
    /* XP2 assembly
    0x231b400: add    rdi,0x20
    0x231b404: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b400);
}

} // namespace GameCore::Definition
