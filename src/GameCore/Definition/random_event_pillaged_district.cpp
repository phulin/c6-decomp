#include "GameCore/Definition/random_event_pillaged_district.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209900
void RandomEvent_PillagedDistrict::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? c6::initialization::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x2209940
void RandomEvent_PillagedDistrict::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2246040
void RandomEvent_PillagedDistrict::Construct() {
    /* XP2 assembly
    0x2246040: push   r15
    0x2246042: push   r14
    0x2246044: push   rbx
    0x2246045: mov    rbx,rdi
    0x2246048: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224604d: mov    rax,QWORD PTR [rip+0x18c048c]        # 3b064e0 <vtable for GameCore::Definition::RandomEvent_PillagedDistrict+0xdf638>
    0x2246054: add    rax,0x10
    0x2246058: mov    QWORD PTR [rbx],rax
    0x224605b: lea    r14,[rbx+0x20]
    0x224605f: mov    rdi,r14
    0x2246062: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246067: lea    rdi,[rbx+0x28]
    0x224606b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246070: pop    rbx
    0x2246071: pop    r14
    0x2246073: pop    r15
    0x2246075: ret
    0x2246076: mov    r15,rax
    0x2246079: mov    rdi,r14
    0x224607c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246081: jmp    2246086
    0x2246083: mov    r15,rax
    0x2246086: mov    rdi,rbx
    0x2246089: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224608e: mov    rdi,r15
    0x2246091: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2246040);
}

// XP2 pending 0x227f7d0
// XP2 pending 0x227f800
void RandomEvent_PillagedDistrict::Destruct() {
    /* XP2 assembly
    0x227f7d0: push   rbx
    0x227f7d1: mov    rbx,rdi
    0x227f7d4: mov    rax,QWORD PTR [rip+0x1886d05]        # 3b064e0 <vtable for GameCore::Definition::RandomEvent_PillagedDistrict+0xdf638>
    0x227f7db: add    rax,0x10
    0x227f7df: mov    QWORD PTR [rbx],rax
    0x227f7e2: lea    rdi,[rbx+0x28]
    0x227f7e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7eb: lea    rdi,[rbx+0x20]
    0x227f7ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7f4: mov    rdi,rbx
    0x227f7f7: pop    rbx
    0x227f7f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f800: push   rbx
    0x227f801: mov    rbx,rdi
    0x227f804: call   1e522f0 <GameCore::Definition::RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict()@plt>
    0x227f809: mov    rdi,rbx
    0x227f80c: pop    rbx
    0x227f80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f7d0);
}

// XP2 pending 0x231db70
void RandomEvent_PillagedDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db70: ret
    */
    ::xp2::unimplemented(0x231db70);
}

} // namespace GameCore::Definition
