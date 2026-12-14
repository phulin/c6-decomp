#include "GameCore/Definition/moment.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char* backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.reset();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char* commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.reset();
}

// Linux XP2 RVA 0x2202920
void Moment::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char* iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.reset();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char* instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.reset();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char* momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.reset();
}

// Linux XP2 RVA 0x2202b40
void Moment::SetMomentType(const char* momentType) {
    m_MomentType = momentType ? momentType : "";
    m_MomentTypeHash = momentType ? c6::initialization::MakeHash(momentType) : 0;
}

// Linux XP2 RVA 0x2202b80
void Moment::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char* obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.reset();
}

// XP2 pending 0x223ed30
void Moment::Construct() {
    /* XP2 assembly
    0x223ed30: push   rbp
    0x223ed31: push   r15
    0x223ed33: push   r14
    0x223ed35: push   r13
    0x223ed37: push   r12
    0x223ed39: push   rbx
    0x223ed3a: sub    rsp,0x38
    0x223ed3e: mov    rbx,rdi
    0x223ed41: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ed46: mov    rax,QWORD PTR [rip+0x18ded2b]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x223ed4d: add    rax,0x10
    0x223ed51: mov    QWORD PTR [rbx],rax
    0x223ed54: lea    rdi,[rbx+0x20]
    0x223ed58: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed5d: lea    rdi,[rbx+0x28]
    0x223ed61: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed66: lea    r14,[rbx+0x30]
    0x223ed6a: mov    rdi,r14
    0x223ed6d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ed72: lea    rbp,[rbx+0x38]
    0x223ed76: mov    rdi,rbp
    0x223ed79: mov    QWORD PTR [rsp+0x30],r14
    0x223ed7e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed83: lea    r15,[rbx+0x48]
    0x223ed87: mov    rdi,r15
    0x223ed8a: mov    QWORD PTR [rsp+0x28],rbp
    0x223ed8f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed94: lea    r12,[rbx+0x58]
    0x223ed98: mov    rdi,r12
    0x223ed9b: mov    QWORD PTR [rsp+0x20],r15
    0x223eda0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223eda5: lea    rbp,[rbx+0x68]
    0x223eda9: mov    rdi,rbp
    0x223edac: mov    QWORD PTR [rsp+0x18],r12
    0x223edb1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edb6: lea    r14,[rbx+0x78]
    0x223edba: mov    rdi,r14
    0x223edbd: mov    QWORD PTR [rsp+0x10],rbp
    0x223edc2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edc7: lea    r15,[rbx+0x88]
    0x223edce: mov    rdi,r15
    0x223edd1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edd6: lea    r12,[rbx+0x98]
    0x223eddd: mov    rdi,r12
    0x223ede0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ede5: lea    r13,[rbx+0xa8]
    0x223edec: mov    rdi,r13
    0x223edef: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223edf4: lea    rbp,[rbx+0xb0]
    0x223edfb: mov    rdi,rbp
    0x223edfe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ee03: lea    rdi,[rbx+0xb8]
    0x223ee0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ee0f: add    rsp,0x38
    0x223ee13: pop    rbx
    0x223ee14: pop    r12
    0x223ee16: pop    r13
    0x223ee18: pop    r14
    0x223ee1a: pop    r15
    0x223ee1c: pop    rbp
    0x223ee1d: ret
    0x223ee1e: mov    QWORD PTR [rsp+0x8],rax
    0x223ee23: mov    rdi,rbp
    0x223ee26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee2b: jmp    223ee32
    0x223ee2d: mov    QWORD PTR [rsp+0x8],rax
    0x223ee32: mov    rdi,r13
    0x223ee35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee3a: jmp    223ee41
    0x223ee3c: mov    QWORD PTR [rsp+0x8],rax
    0x223ee41: mov    rdi,r12
    0x223ee44: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee49: jmp    223ee50
    0x223ee4b: mov    QWORD PTR [rsp+0x8],rax
    0x223ee50: mov    rdi,r15
    0x223ee53: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee58: jmp    223ee5f
    0x223ee5a: mov    QWORD PTR [rsp+0x8],rax
    0x223ee5f: mov    rdi,r14
    0x223ee62: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee67: mov    rdi,QWORD PTR [rsp+0x10]
    0x223ee6c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee71: mov    rdi,QWORD PTR [rsp+0x18]
    0x223ee76: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee7b: mov    rdi,QWORD PTR [rsp+0x20]
    0x223ee80: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee85: mov    rdi,QWORD PTR [rsp+0x28]
    0x223ee8a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee8f: mov    rdi,QWORD PTR [rsp+0x30]
    0x223ee94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee99: mov    rdi,rbx
    0x223ee9c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223eea1: mov    rdi,QWORD PTR [rsp+0x8]
    0x223eea6: call   1f76d40 <_Unwind_Resume@plt>
    0x223eeab: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb0: jmp    223ee67
    0x223eeb2: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb7: jmp    223ee71
    0x223eeb9: mov    QWORD PTR [rsp+0x8],rax
    0x223eebe: jmp    223ee7b
    0x223eec0: mov    QWORD PTR [rsp+0x8],rax
    0x223eec5: jmp    223ee85
    0x223eec7: mov    QWORD PTR [rsp+0x8],rax
    0x223eecc: jmp    223ee8f
    0x223eece: mov    QWORD PTR [rsp+0x8],rax
    0x223eed3: jmp    223ee99
    */
    ::xp2::unimplemented(0x223ed30);
}

// XP2 pending 0x227df80
// XP2 pending 0x227e010
void Moment::Destruct() {
    /* XP2 assembly
    0x227df80: push   rbx
    0x227df81: mov    rbx,rdi
    0x227df84: mov    rax,QWORD PTR [rip+0x189faed]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x227df8b: add    rax,0x10
    0x227df8f: mov    QWORD PTR [rbx],rax
    0x227df92: lea    rdi,[rbx+0xb8]
    0x227df99: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227df9e: lea    rdi,[rbx+0xb0]
    0x227dfa5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfaa: lea    rdi,[rbx+0xa8]
    0x227dfb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfb6: lea    rdi,[rbx+0x98]
    0x227dfbd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfc2: lea    rdi,[rbx+0x88]
    0x227dfc9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfce: lea    rdi,[rbx+0x78]
    0x227dfd2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfd7: lea    rdi,[rbx+0x68]
    0x227dfdb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe0: lea    rdi,[rbx+0x58]
    0x227dfe4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe9: lea    rdi,[rbx+0x48]
    0x227dfed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dff2: lea    rdi,[rbx+0x38]
    0x227dff6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dffb: lea    rdi,[rbx+0x30]
    0x227dfff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e004: mov    rdi,rbx
    0x227e007: pop    rbx
    0x227e008: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e010: push   rbx
    0x227e011: mov    rbx,rdi
    0x227e014: call   1f0a0e0 <GameCore::Definition::Moment::~Moment()@plt>
    0x227e019: mov    rdi,rbx
    0x227e01c: pop    rbx
    0x227e01d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227df80);
}

// XP2 pending 0x231cf40
void Moment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cf40: push   r14
    0x231cf42: push   rbx
    0x231cf43: push   rax
    0x231cf44: mov    r14,rsi
    0x231cf47: mov    rbx,rdi
    0x231cf4a: call   1eaf450 <GameCore::Definition::Moment::GetTypeName() const@plt>
    0x231cf4f: mov    rdi,rbx
    0x231cf52: mov    rsi,r14
    0x231cf55: mov    rdx,rax
    0x231cf58: add    rsp,0x8
    0x231cf5c: pop    rbx
    0x231cf5d: pop    r14
    0x231cf5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cf40);
}

// Linux XP2 RVA 0x231cf70
const char* Moment::GetTypeName() const {
    return m_MomentType.c_str();
}

// Linux XP2 RVA 0x242fb40
const char* Moment::GetCommemorationType() const {
    return m_CommemorationType ? m_CommemorationType->c_str() : nullptr;
}

// Linux XP2 RVA 0x2792530
const char* Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

} // namespace GameCore::Definition
