#include "GameCore/Exports/UnitExperience.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f40
void UnitExperience::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c93f50
void* UnitExperience::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c93f60
UnitExperience::UnitExperience(GameCore::Unit::Experience * pkExperience)
    : m_pkExperience(pkExperience), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c93f90
UnitExperience::~UnitExperience() = default;

// Linux XP2 RVA 0x2c93fa0
void * UnitExperience::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitExperience1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitExperience1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c94000
void UnitExperience::Destroy() {
    DecrementReference();
}

// XP2 pending 0x2c94010
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94010: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94014: jmp    1e488b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Constants1*)@plt>
    */
    xp2::unimplemented(0x2c94010);
}

// XP2 pending 0x2c94020
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94020: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94024: jmp    1f377b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Variants1*)@plt>
    */
    xp2::unimplemented(0x2c94020);
}

// XP2 pending 0x2c94030
unsigned int UnitExperience::GetPromotionListSize() {
    /* XP2 assembly
    0x2c94030: mov    rax,QWORD PTR [rdi+0x8]
    0x2c94034: mov    eax,DWORD PTR [rax+0x48]
    0x2c94037: ret
    */
    xp2::unimplemented(0x2c94030);
}

// XP2 pending 0x2c94040
void UnitExperience::GetPromotionList(bool * pkBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2c94040: push   rbp
    0x2c94041: push   r15
    0x2c94043: push   r14
    0x2c94045: push   rbx
    0x2c94046: push   rax
    0x2c94047: mov    ebx,edx
    0x2c94049: mov    r14,rsi
    0x2c9404c: mov    r15,rdi
    0x2c9404f: call   1e082c0 <GameCore::Exports::UnitExperience::GetPromotionListSize()@plt>
    0x2c94054: mov    ebp,eax
    0x2c94056: cmp    ebp,ebx
    0x2c94058: cmova  ebp,ebx
    0x2c9405b: test   ebp,ebp
    0x2c9405d: je     2c94083
    0x2c9405f: mov    rdi,QWORD PTR [r15+0x8]
    0x2c94063: add    rdi,0x30
    0x2c94067: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x2c9406c: mov    edx,ebp
    0x2c9406e: mov    rdi,r14
    0x2c94071: mov    rsi,rax
    0x2c94074: add    rsp,0x8
    0x2c94078: pop    rbx
    0x2c94079: pop    r14
    0x2c9407b: pop    r15
    0x2c9407d: pop    rbp
    0x2c9407e: jmp    1e25e30 <memcpy@plt>
    0x2c94083: add    rsp,0x8
    0x2c94087: pop    rbx
    0x2c94088: pop    r14
    0x2c9408a: pop    r15
    0x2c9408c: pop    rbp
    0x2c9408d: ret
    */
    xp2::unimplemented(0x2c94040);
}

// Linux XP2 RVA 0x2c940d0
unsigned int UnitExperience::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c940e0
unsigned int UnitExperience::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
