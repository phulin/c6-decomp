#include "GameCore/Definition/random_event_yield.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209d00
void RandomEvent_Yield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x2246190
void RandomEvent_Yield::Construct() {
    /* XP2 assembly
    0x2246190: push   r15
    0x2246192: push   r14
    0x2246194: push   r12
    0x2246196: push   rbx
    0x2246197: push   rax
    0x2246198: mov    rbx,rdi
    0x224619b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22461a0: mov    rax,QWORD PTR [rip+0x18c5301]        # 3b0b4a8 <vtable for GameCore::Definition::RandomEvent_Yield+0xe4540>
    0x22461a7: add    rax,0x10
    0x22461ab: mov    QWORD PTR [rbx],rax
    0x22461ae: lea    rdi,[rbx+0x2c]
    0x22461b2: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22461b7: lea    r14,[rbx+0x38]
    0x22461bb: mov    rdi,r14
    0x22461be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22461c3: lea    r12,[rbx+0x40]
    0x22461c7: mov    rdi,r12
    0x22461ca: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22461cf: lea    rdi,[rbx+0x48]
    0x22461d3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22461d8: add    rsp,0x8
    0x22461dc: pop    rbx
    0x22461dd: pop    r12
    0x22461df: pop    r14
    0x22461e1: pop    r15
    0x22461e3: ret
    0x22461e4: mov    r15,rax
    0x22461e7: mov    rdi,r12
    0x22461ea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22461ef: jmp    22461f4
    0x22461f1: mov    r15,rax
    0x22461f4: mov    rdi,r14
    0x22461f7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22461fc: jmp    2246201
    0x22461fe: mov    r15,rax
    0x2246201: mov    rdi,rbx
    0x2246204: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2246209: mov    rdi,r15
    0x224620c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2246190);
}

// XP2 pending 0x227f8c0
// XP2 pending 0x227f900
void RandomEvent_Yield::Destruct() {
    /* XP2 assembly
    0x227f8c0: push   rbx
    0x227f8c1: mov    rbx,rdi
    0x227f8c4: mov    rax,QWORD PTR [rip+0x188bbdd]        # 3b0b4a8 <vtable for GameCore::Definition::RandomEvent_Yield+0xe4540>
    0x227f8cb: add    rax,0x10
    0x227f8cf: mov    QWORD PTR [rbx],rax
    0x227f8d2: lea    rdi,[rbx+0x48]
    0x227f8d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f8db: lea    rdi,[rbx+0x40]
    0x227f8df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f8e4: lea    rdi,[rbx+0x38]
    0x227f8e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f8ed: mov    rdi,rbx
    0x227f8f0: pop    rbx
    0x227f8f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f900: push   rbx
    0x227f901: mov    rbx,rdi
    0x227f904: call   1e7a420 <GameCore::Definition::RandomEvent_Yield::~RandomEvent_Yield()@plt>
    0x227f909: mov    rdi,rbx
    0x227f90c: pop    rbx
    0x227f90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f8c0);
}

// XP2 pending 0x231dc00
void RandomEvent_Yield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dc00: ret
    */
    ::xp2::unimplemented(0x231dc00);
}

} // namespace GameCore::Definition
