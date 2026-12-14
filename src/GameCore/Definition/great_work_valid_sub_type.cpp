#include "GameCore/Definition/great_work_valid_sub_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? c6::initialization::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? c6::initialization::MakeHash(greatWorkSlotType) : 0;
}

// XP2 pending 0x22393d0
void GreatWork_ValidSubType::Construct() {
    /* XP2 assembly
    0x22393d0: push   r15
    0x22393d2: push   r14
    0x22393d4: push   rbx
    0x22393d5: mov    rbx,rdi
    0x22393d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22393dd: mov    rax,QWORD PTR [rip+0x18dec5c]        # 3b18040 <vtable for GameCore::Definition::GreatWork_ValidSubType+0xf2818>
    0x22393e4: add    rax,0x10
    0x22393e8: mov    QWORD PTR [rbx],rax
    0x22393eb: lea    r14,[rbx+0x20]
    0x22393ef: mov    rdi,r14
    0x22393f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22393f7: lea    rdi,[rbx+0x28]
    0x22393fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239400: pop    rbx
    0x2239401: pop    r14
    0x2239403: pop    r15
    0x2239405: ret
    0x2239406: mov    r15,rax
    0x2239409: mov    rdi,r14
    0x223940c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239411: jmp    2239416
    0x2239413: mov    r15,rax
    0x2239416: mov    rdi,rbx
    0x2239419: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223941e: mov    rdi,r15
    0x2239421: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22393d0);
}

// XP2 pending 0x227d040
// XP2 pending 0x227d070
void GreatWork_ValidSubType::Destruct() {
    /* XP2 assembly
    0x227d040: push   rbx
    0x227d041: mov    rbx,rdi
    0x227d044: mov    rax,QWORD PTR [rip+0x189aff5]        # 3b18040 <vtable for GameCore::Definition::GreatWork_ValidSubType+0xf2818>
    0x227d04b: add    rax,0x10
    0x227d04f: mov    QWORD PTR [rbx],rax
    0x227d052: lea    rdi,[rbx+0x28]
    0x227d056: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d05b: lea    rdi,[rbx+0x20]
    0x227d05f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d064: mov    rdi,rbx
    0x227d067: pop    rbx
    0x227d068: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d070: push   rbx
    0x227d071: mov    rbx,rdi
    0x227d074: call   1f7db30 <GameCore::Definition::GreatWork_ValidSubType::~GreatWork_ValidSubType()@plt>
    0x227d079: mov    rdi,rbx
    0x227d07c: pop    rbx
    0x227d07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d040);
}

// XP2 pending 0x231c840
void GreatWork_ValidSubType::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c840: ret
    */
    ::xp2::unimplemented(0x231c840);
}

} // namespace GameCore::Definition
