#include "GameCore/Definition/civilization_level.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char* civilizationLevelType) {
    m_CivilizationLevelType = civilizationLevelType ? civilizationLevelType : "";
    m_CivilizationLevelTypeHash = civilizationLevelType ? c6::initialization::MakeHash(civilizationLevelType) : 0;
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

// Linux XP2 RVA 0x231b400
const char* CivilizationLevel::GetTypeName() const {
    return m_CivilizationLevelType.c_str();
}

} // namespace GameCore::Definition
