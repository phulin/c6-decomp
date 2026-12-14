#include "GameCore/Definition/religion.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a070
void Religion::SetColor(const char* color) {
    m_Color = color ? color : "";
}

// Linux XP2 RVA 0x220a090
void Religion::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x220a0b0
void Religion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char* religionType) {
    m_ReligionType = religionType ? religionType : "";
    m_ReligionTypeHash = religionType ? c6::initialization::MakeHash(religionType) : 0;
}

// XP2 pending 0x2246310
void Religion::Construct() {
    /* XP2 assembly
    0x2246310: push   r15
    0x2246312: push   r14
    0x2246314: push   r13
    0x2246316: push   r12
    0x2246318: push   rbx
    0x2246319: mov    rbx,rdi
    0x224631c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2246321: mov    rax,QWORD PTR [rip+0x18ce6c0]        # 3b149e8 <vtable for GameCore::Definition::Religion+0xeda00>
    0x2246328: add    rax,0x10
    0x224632c: mov    QWORD PTR [rbx],rax
    0x224632f: lea    r14,[rbx+0x20]
    0x2246333: mov    rdi,r14
    0x2246336: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224633b: lea    r15,[rbx+0x28]
    0x224633f: mov    rdi,r15
    0x2246342: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246347: lea    r13,[rbx+0x30]
    0x224634b: mov    rdi,r13
    0x224634e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246353: lea    rdi,[rbx+0x38]
    0x2246357: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224635c: pop    rbx
    0x224635d: pop    r12
    0x224635f: pop    r13
    0x2246361: pop    r14
    0x2246363: pop    r15
    0x2246365: ret
    0x2246366: mov    r12,rax
    0x2246369: mov    rdi,r13
    0x224636c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246371: jmp    2246376
    0x2246373: mov    r12,rax
    0x2246376: mov    rdi,r15
    0x2246379: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224637e: jmp    2246383
    0x2246380: mov    r12,rax
    0x2246383: mov    rdi,r14
    0x2246386: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224638b: jmp    2246390
    0x224638d: mov    r12,rax
    0x2246390: mov    rdi,rbx
    0x2246393: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2246398: mov    rdi,r12
    0x224639b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2246310);
}

// XP2 pending 0x227f970
// XP2 pending 0x227f9b0
void Religion::Destruct() {
    /* XP2 assembly
    0x227f970: push   rbx
    0x227f971: mov    rbx,rdi
    0x227f974: mov    rax,QWORD PTR [rip+0x189506d]        # 3b149e8 <vtable for GameCore::Definition::Religion+0xeda00>
    0x227f97b: add    rax,0x10
    0x227f97f: mov    QWORD PTR [rbx],rax
    0x227f982: lea    rdi,[rbx+0x38]
    0x227f986: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f98b: lea    rdi,[rbx+0x30]
    0x227f98f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f994: lea    rdi,[rbx+0x28]
    0x227f998: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f99d: lea    rdi,[rbx+0x20]
    0x227f9a1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f9a6: mov    rdi,rbx
    0x227f9a9: pop    rbx
    0x227f9aa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f9b0: push   rbx
    0x227f9b1: mov    rbx,rdi
    0x227f9b4: call   1efc520 <GameCore::Definition::Religion::~Religion()@plt>
    0x227f9b9: mov    rdi,rbx
    0x227f9bc: pop    rbx
    0x227f9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f970);
}

// XP2 pending 0x231dc90
void Religion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dc90: push   r14
    0x231dc92: push   rbx
    0x231dc93: push   rax
    0x231dc94: mov    r14,rsi
    0x231dc97: mov    rbx,rdi
    0x231dc9a: call   1eb4bc0 <GameCore::Definition::Religion::GetTypeName() const@plt>
    0x231dc9f: mov    rdi,rbx
    0x231dca2: mov    rsi,r14
    0x231dca5: mov    rdx,rax
    0x231dca8: add    rsp,0x8
    0x231dcac: pop    rbx
    0x231dcad: pop    r14
    0x231dcaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231dc90);
}

} // namespace GameCore::Definition
