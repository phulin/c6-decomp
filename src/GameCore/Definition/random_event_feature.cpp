#include "GameCore/Definition/random_event_feature.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22090f0
void RandomEvent_Feature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? c6::initialization::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2209130
void RandomEvent_Feature::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2245d80
void RandomEvent_Feature::Construct() {
    /* XP2 assembly
    0x2245d80: push   r15
    0x2245d82: push   r14
    0x2245d84: push   rbx
    0x2245d85: mov    rbx,rdi
    0x2245d88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245d8d: mov    rax,QWORD PTR [rip+0x18c11e4]        # 3b06f78 <vtable for GameCore::Definition::RandomEvent_Feature+0xe0210>
    0x2245d94: add    rax,0x10
    0x2245d98: mov    QWORD PTR [rbx],rax
    0x2245d9b: lea    r14,[rbx+0x20]
    0x2245d9f: mov    rdi,r14
    0x2245da2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245da7: lea    rdi,[rbx+0x28]
    0x2245dab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245db0: pop    rbx
    0x2245db1: pop    r14
    0x2245db3: pop    r15
    0x2245db5: ret
    0x2245db6: mov    r15,rax
    0x2245db9: mov    rdi,r14
    0x2245dbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245dc1: jmp    2245dc6
    0x2245dc3: mov    r15,rax
    0x2245dc6: mov    rdi,rbx
    0x2245dc9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245dce: mov    rdi,r15
    0x2245dd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245d80);
}

// XP2 pending 0x227f630
// XP2 pending 0x227f660
void RandomEvent_Feature::Destruct() {
    /* XP2 assembly
    0x227f630: push   rbx
    0x227f631: mov    rbx,rdi
    0x227f634: mov    rax,QWORD PTR [rip+0x188793d]        # 3b06f78 <vtable for GameCore::Definition::RandomEvent_Feature+0xe0210>
    0x227f63b: add    rax,0x10
    0x227f63f: mov    QWORD PTR [rbx],rax
    0x227f642: lea    rdi,[rbx+0x28]
    0x227f646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f64b: lea    rdi,[rbx+0x20]
    0x227f64f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f654: mov    rdi,rbx
    0x227f657: pop    rbx
    0x227f658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f660: push   rbx
    0x227f661: mov    rbx,rdi
    0x227f664: call   1e3b750 <GameCore::Definition::RandomEvent_Feature::~RandomEvent_Feature()@plt>
    0x227f669: mov    rdi,rbx
    0x227f66c: pop    rbx
    0x227f66d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f630);
}

// XP2 pending 0x231da80
void RandomEvent_Feature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da80: ret
    */
    ::xp2::unimplemented(0x231da80);
}

} // namespace GameCore::Definition
