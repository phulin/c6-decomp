#include "GameCore/Definition/feature_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9800
void Feature_YieldChange::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x21f9840
void Feature_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x2234ed0
void Feature_YieldChange::Construct() {
    /* XP2 assembly
    0x2234ed0: push   r15
    0x2234ed2: push   r14
    0x2234ed4: push   rbx
    0x2234ed5: mov    rbx,rdi
    0x2234ed8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234edd: mov    rax,QWORD PTR [rip+0x18eb92c]        # 3b20810 <vtable for GameCore::Definition::Feature_YieldChange+0xfb868>
    0x2234ee4: add    rax,0x10
    0x2234ee8: mov    QWORD PTR [rbx],rax
    0x2234eeb: lea    r14,[rbx+0x28]
    0x2234eef: mov    rdi,r14
    0x2234ef2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234ef7: lea    rdi,[rbx+0x30]
    0x2234efb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234f00: pop    rbx
    0x2234f01: pop    r14
    0x2234f03: pop    r15
    0x2234f05: ret
    0x2234f06: mov    r15,rax
    0x2234f09: mov    rdi,r14
    0x2234f0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2234f11: jmp    2234f16
    0x2234f13: mov    r15,rax
    0x2234f16: mov    rdi,rbx
    0x2234f19: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234f1e: mov    rdi,r15
    0x2234f21: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2234ed0);
}

// XP2 pending 0x227c040
// XP2 pending 0x227c070
void Feature_YieldChange::Destruct() {
    /* XP2 assembly
    0x227c040: push   rbx
    0x227c041: mov    rbx,rdi
    0x227c044: mov    rax,QWORD PTR [rip+0x18a47c5]        # 3b20810 <vtable for GameCore::Definition::Feature_YieldChange+0xfb868>
    0x227c04b: add    rax,0x10
    0x227c04f: mov    QWORD PTR [rbx],rax
    0x227c052: lea    rdi,[rbx+0x30]
    0x227c056: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c05b: lea    rdi,[rbx+0x28]
    0x227c05f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c064: mov    rdi,rbx
    0x227c067: pop    rbx
    0x227c068: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c070: push   rbx
    0x227c071: mov    rbx,rdi
    0x227c074: call   1e9a270 <GameCore::Definition::Feature_YieldChange::~Feature_YieldChange()@plt>
    0x227c079: mov    rdi,rbx
    0x227c07c: pop    rbx
    0x227c07d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c040);
}

// XP2 pending 0x231c070
void Feature_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c070: ret
    */
    ::xp2::unimplemented(0x231c070);
}

} // namespace GameCore::Definition
