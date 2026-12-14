#include "GameCore/Definition/random_event_improvement_placement.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209390
void RandomEvent_ImprovementPlacement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? c6::initialization::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x22093d0
void RandomEvent_ImprovementPlacement::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2245e70
void RandomEvent_ImprovementPlacement::Construct() {
    /* XP2 assembly
    0x2245e70: push   r15
    0x2245e72: push   r14
    0x2245e74: push   rbx
    0x2245e75: mov    rbx,rdi
    0x2245e78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245e7d: mov    rax,QWORD PTR [rip+0x18c8264]        # 3b0e0e8 <vtable for GameCore::Definition::RandomEvent_ImprovementPlacement+0xe7300>
    0x2245e84: add    rax,0x10
    0x2245e88: mov    QWORD PTR [rbx],rax
    0x2245e8b: lea    r14,[rbx+0x20]
    0x2245e8f: mov    rdi,r14
    0x2245e92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245e97: lea    rdi,[rbx+0x28]
    0x2245e9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245ea0: pop    rbx
    0x2245ea1: pop    r14
    0x2245ea3: pop    r15
    0x2245ea5: ret
    0x2245ea6: mov    r15,rax
    0x2245ea9: mov    rdi,r14
    0x2245eac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245eb1: jmp    2245eb6
    0x2245eb3: mov    r15,rax
    0x2245eb6: mov    rdi,rbx
    0x2245eb9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245ebe: mov    rdi,r15
    0x2245ec1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245e70);
}

// XP2 pending 0x227f6d0
// XP2 pending 0x227f700
void RandomEvent_ImprovementPlacement::Destruct() {
    /* XP2 assembly
    0x227f6d0: push   rbx
    0x227f6d1: mov    rbx,rdi
    0x227f6d4: mov    rax,QWORD PTR [rip+0x188ea0d]        # 3b0e0e8 <vtable for GameCore::Definition::RandomEvent_ImprovementPlacement+0xe7300>
    0x227f6db: add    rax,0x10
    0x227f6df: mov    QWORD PTR [rbx],rax
    0x227f6e2: lea    rdi,[rbx+0x28]
    0x227f6e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6eb: lea    rdi,[rbx+0x20]
    0x227f6ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f6f4: mov    rdi,rbx
    0x227f6f7: pop    rbx
    0x227f6f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f700: push   rbx
    0x227f701: mov    rbx,rdi
    0x227f704: call   1fb2570 <GameCore::Definition::RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement()@plt>
    0x227f709: mov    rdi,rbx
    0x227f70c: pop    rbx
    0x227f70d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f6d0);
}

// XP2 pending 0x231dae0
void RandomEvent_ImprovementPlacement::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dae0: ret
    */
    ::xp2::unimplemented(0x231dae0);
}

} // namespace GameCore::Definition
