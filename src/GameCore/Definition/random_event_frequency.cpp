#include "GameCore/Definition/random_event_frequency.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209230
void RandomEvent_Frequency::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209270
void RandomEvent_Frequency::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? c6::initialization::MakeHash(realismSettingType) : 0;
}

// XP2 pending 0x2245df0
void RandomEvent_Frequency::Construct() {
    /* XP2 assembly
    0x2245df0: push   r15
    0x2245df2: push   r14
    0x2245df4: push   rbx
    0x2245df5: mov    rbx,rdi
    0x2245df8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245dfd: mov    rax,QWORD PTR [rip+0x18d4dd4]        # 3b1abd8 <vtable for GameCore::Definition::RandomEvent_Frequency+0xf3e30>
    0x2245e04: add    rax,0x10
    0x2245e08: mov    QWORD PTR [rbx],rax
    0x2245e0b: lea    r14,[rbx+0x28]
    0x2245e0f: mov    rdi,r14
    0x2245e12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e17: lea    rdi,[rbx+0x30]
    0x2245e1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e20: pop    rbx
    0x2245e21: pop    r14
    0x2245e23: pop    r15
    0x2245e25: ret
    0x2245e26: mov    r15,rax
    0x2245e29: mov    rdi,r14
    0x2245e2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245e31: jmp    2245e36
    0x2245e33: mov    r15,rax
    0x2245e36: mov    rdi,rbx
    0x2245e39: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245e3e: mov    rdi,r15
    0x2245e41: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245df0);
}

// XP2 pending 0x227f680
// XP2 pending 0x227f6b0
void RandomEvent_Frequency::Destruct() {
    /* XP2 assembly
    0x227f680: push   rbx
    0x227f681: mov    rbx,rdi
    0x227f684: mov    rax,QWORD PTR [rip+0x189b54d]        # 3b1abd8 <vtable for GameCore::Definition::RandomEvent_Frequency+0xf3e30>
    0x227f68b: add    rax,0x10
    0x227f68f: mov    QWORD PTR [rbx],rax
    0x227f692: lea    rdi,[rbx+0x30]
    0x227f696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f69b: lea    rdi,[rbx+0x28]
    0x227f69f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6a4: mov    rdi,rbx
    0x227f6a7: pop    rbx
    0x227f6a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f6b0: push   rbx
    0x227f6b1: mov    rbx,rdi
    0x227f6b4: call   1f027b0 <GameCore::Definition::RandomEvent_Frequency::~RandomEvent_Frequency()@plt>
    0x227f6b9: mov    rdi,rbx
    0x227f6bc: pop    rbx
    0x227f6bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f680);
}

// XP2 pending 0x231dab0
void RandomEvent_Frequency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dab0: ret
    */
    ::xp2::unimplemented(0x231dab0);
}

} // namespace GameCore::Definition
