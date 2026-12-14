#include "GameCore/Definition/random_event_damaged_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x2245d10
void RandomEvent_DamagedUnit::Construct() {
    /* XP2 assembly
    0x2245d10: push   r15
    0x2245d12: push   r14
    0x2245d14: push   rbx
    0x2245d15: mov    rbx,rdi
    0x2245d18: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245d1d: mov    rax,QWORD PTR [rip+0x18c574c]        # 3b0b470 <vtable for GameCore::Definition::RandomEvent_DamagedUnit+0xe4748>
    0x2245d24: add    rax,0x10
    0x2245d28: mov    QWORD PTR [rbx],rax
    0x2245d2b: lea    r14,[rbx+0x20]
    0x2245d2f: mov    rdi,r14
    0x2245d32: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245d37: lea    rdi,[rbx+0x28]
    0x2245d3b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245d40: pop    rbx
    0x2245d41: pop    r14
    0x2245d43: pop    r15
    0x2245d45: ret
    0x2245d46: mov    r15,rax
    0x2245d49: mov    rdi,r14
    0x2245d4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245d51: jmp    2245d56
    0x2245d53: mov    r15,rax
    0x2245d56: mov    rdi,rbx
    0x2245d59: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245d5e: mov    rdi,r15
    0x2245d61: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245d10);
}

// XP2 pending 0x227f5e0
// XP2 pending 0x227f610
void RandomEvent_DamagedUnit::Destruct() {
    /* XP2 assembly
    0x227f5e0: push   rbx
    0x227f5e1: mov    rbx,rdi
    0x227f5e4: mov    rax,QWORD PTR [rip+0x188be85]        # 3b0b470 <vtable for GameCore::Definition::RandomEvent_DamagedUnit+0xe4748>
    0x227f5eb: add    rax,0x10
    0x227f5ef: mov    QWORD PTR [rbx],rax
    0x227f5f2: lea    rdi,[rbx+0x28]
    0x227f5f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5fb: lea    rdi,[rbx+0x20]
    0x227f5ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f604: mov    rdi,rbx
    0x227f607: pop    rbx
    0x227f608: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f610: push   rbx
    0x227f611: mov    rbx,rdi
    0x227f614: call   1e6d400 <GameCore::Definition::RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit()@plt>
    0x227f619: mov    rdi,rbx
    0x227f61c: pop    rbx
    0x227f61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f5e0);
}

// XP2 pending 0x231da50
void RandomEvent_DamagedUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da50: ret
    */
    ::xp2::unimplemented(0x231da50);
}

} // namespace GameCore::Definition
