#include "GameCore/Definition/ai_scout_use.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char* scoutUseType) {
    m_ScoutUseType = scoutUseType ? scoutUseType : "";
    m_ScoutUseTypeHash = scoutUseType ? c6::initialization::MakeHash(scoutUseType) : 0;
}

// XP2 pending 0x2221810
void AiScoutUse::Construct() {
    /* XP2 assembly
    0x2221810: push   r14
    0x2221812: push   rbx
    0x2221813: push   rax
    0x2221814: mov    rbx,rdi
    0x2221817: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222181c: mov    rax,QWORD PTR [rip+0x18f14ad]        # 3b12cd0 <vtable for GameCore::Definition::AiScoutUse+0xef6a8>
    0x2221823: add    rax,0x10
    0x2221827: mov    QWORD PTR [rbx],rax
    0x222182a: lea    rdi,[rbx+0x20]
    0x222182e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221833: add    rsp,0x8
    0x2221837: pop    rbx
    0x2221838: pop    r14
    0x222183a: ret
    0x222183b: mov    r14,rax
    0x222183e: mov    rdi,rbx
    0x2221841: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221846: mov    rdi,r14
    0x2221849: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2221810);
}

// XP2 pending 0x2278510
// XP2 pending 0x2278540
void AiScoutUse::Destruct() {
    /* XP2 assembly
    0x2278510: push   rbx
    0x2278511: mov    rbx,rdi
    0x2278514: mov    rax,QWORD PTR [rip+0x189a7b5]        # 3b12cd0 <vtable for GameCore::Definition::AiScoutUse+0xef6a8>
    0x227851b: add    rax,0x10
    0x227851f: mov    QWORD PTR [rbx],rax
    0x2278522: lea    rdi,[rbx+0x20]
    0x2278526: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227852b: mov    rdi,rbx
    0x227852e: pop    rbx
    0x227852f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278540: push   rbx
    0x2278541: mov    rbx,rdi
    0x2278544: call   1eab840 <GameCore::Definition::AiScoutUse::~AiScoutUse()@plt>
    0x2278549: mov    rdi,rbx
    0x227854c: pop    rbx
    0x227854d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278510);
}

// XP2 pending 0x231ab50
void AiScoutUse::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ab50: push   r14
    0x231ab52: push   rbx
    0x231ab53: push   rax
    0x231ab54: mov    r14,rsi
    0x231ab57: mov    rbx,rdi
    0x231ab5a: call   1e05520 <GameCore::Definition::AiScoutUse::GetTypeName() const@plt>
    0x231ab5f: mov    rdi,rbx
    0x231ab62: mov    rsi,r14
    0x231ab65: mov    rdx,rax
    0x231ab68: add    rsp,0x8
    0x231ab6c: pop    rbx
    0x231ab6d: pop    r14
    0x231ab6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ab50);
}

// Linux XP2 RVA 0x231ab80
const char* AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}

} // namespace GameCore::Definition
