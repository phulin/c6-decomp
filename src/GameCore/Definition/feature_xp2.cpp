#include "GameCore/Definition/feature_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// XP2 pending 0x2234e30
void Feature_XP2::Construct() {
    /* XP2 assembly
    0x2234e30: push   r14
    0x2234e32: push   rbx
    0x2234e33: push   rax
    0x2234e34: mov    rbx,rdi
    0x2234e37: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234e3c: mov    rax,QWORD PTR [rip+0x18d8ecd]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x2234e43: add    rax,0x10
    0x2234e47: mov    QWORD PTR [rbx],rax
    0x2234e4a: lea    rdi,[rbx+0x20]
    0x2234e4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234e53: add    rsp,0x8
    0x2234e57: pop    rbx
    0x2234e58: pop    r14
    0x2234e5a: ret
    0x2234e5b: mov    r14,rax
    0x2234e5e: mov    rdi,rbx
    0x2234e61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234e66: mov    rdi,r14
    0x2234e69: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2234e30);
}

// XP2 pending 0x227bff0
// XP2 pending 0x227c020
void Feature_XP2::Destruct() {
    /* XP2 assembly
    0x227bff0: push   rbx
    0x227bff1: mov    rbx,rdi
    0x227bff4: mov    rax,QWORD PTR [rip+0x1891d15]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x227bffb: add    rax,0x10
    0x227bfff: mov    QWORD PTR [rbx],rax
    0x227c002: lea    rdi,[rbx+0x20]
    0x227c006: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c00b: mov    rdi,rbx
    0x227c00e: pop    rbx
    0x227c00f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c020: push   rbx
    0x227c021: mov    rbx,rdi
    0x227c024: call   1f728d0 <GameCore::Definition::Feature_XP2::~Feature_XP2()@plt>
    0x227c029: mov    rdi,rbx
    0x227c02c: pop    rbx
    0x227c02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bff0);
}

// XP2 pending 0x231c030
void Feature_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c030: push   r14
    0x231c032: push   rbx
    0x231c033: push   rax
    0x231c034: mov    r14,rsi
    0x231c037: mov    rbx,rdi
    0x231c03a: call   1e00d10 <GameCore::Definition::Feature_XP2::GetTypeName() const@plt>
    0x231c03f: mov    rdi,rbx
    0x231c042: mov    rsi,r14
    0x231c045: mov    rdx,rax
    0x231c048: add    rsp,0x8
    0x231c04c: pop    rbx
    0x231c04d: pop    r14
    0x231c04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c030);
}

// Linux XP2 RVA 0x231c060
const char* Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
