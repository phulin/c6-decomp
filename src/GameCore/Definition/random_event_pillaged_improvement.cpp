#include "GameCore/Definition/random_event_pillaged_improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209a40
void RandomEvent_PillagedImprovement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2209a60
void RandomEvent_PillagedImprovement::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
}

// XP2 pending 0x22460b0
void RandomEvent_PillagedImprovement::Construct() {
    /* XP2 assembly
    0x22460b0: push   r15
    0x22460b2: push   r14
    0x22460b4: push   rbx
    0x22460b5: mov    rbx,rdi
    0x22460b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22460bd: mov    rax,QWORD PTR [rip+0x18c8a34]        # 3b0eaf8 <vtable for GameCore::Definition::RandomEvent_PillagedImprovement+0xe7c10>
    0x22460c4: add    rax,0x10
    0x22460c8: mov    QWORD PTR [rbx],rax
    0x22460cb: lea    r14,[rbx+0x18]
    0x22460cf: mov    rdi,r14
    0x22460d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22460d7: lea    rdi,[rbx+0x20]
    0x22460db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22460e0: pop    rbx
    0x22460e1: pop    r14
    0x22460e3: pop    r15
    0x22460e5: ret
    0x22460e6: mov    r15,rax
    0x22460e9: mov    rdi,r14
    0x22460ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22460f1: jmp    22460f6
    0x22460f3: mov    r15,rax
    0x22460f6: mov    rdi,rbx
    0x22460f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22460fe: mov    rdi,r15
    0x2246101: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22460b0);
}

// XP2 pending 0x227f820
// XP2 pending 0x227f850
void RandomEvent_PillagedImprovement::Destruct() {
    /* XP2 assembly
    0x227f820: push   rbx
    0x227f821: mov    rbx,rdi
    0x227f824: mov    rax,QWORD PTR [rip+0x188f2cd]        # 3b0eaf8 <vtable for GameCore::Definition::RandomEvent_PillagedImprovement+0xe7c10>
    0x227f82b: add    rax,0x10
    0x227f82f: mov    QWORD PTR [rbx],rax
    0x227f832: lea    rdi,[rbx+0x20]
    0x227f836: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f83b: lea    rdi,[rbx+0x18]
    0x227f83f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f844: mov    rdi,rbx
    0x227f847: pop    rbx
    0x227f848: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f850: push   rbx
    0x227f851: mov    rbx,rdi
    0x227f854: call   1ed4890 <GameCore::Definition::RandomEvent_PillagedImprovement::~RandomEvent_PillagedImprovement()@plt>
    0x227f859: mov    rdi,rbx
    0x227f85c: pop    rbx
    0x227f85d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f820);
}

// XP2 pending 0x231dba0
void RandomEvent_PillagedImprovement::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dba0: ret
    */
    ::xp2::unimplemented(0x231dba0);
}

} // namespace GameCore::Definition
