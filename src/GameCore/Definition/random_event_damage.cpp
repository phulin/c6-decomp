#include "GameCore/Definition/random_event_damage.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char* damageType) {
    m_DamageType = damageType ? damageType : "";
    m_DamageTypeHash = damageType ? c6::initialization::MakeHash(damageType) : 0;
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? c6::initialization::MakeHash(randomEventType) : 0;
}

// XP2 pending 0x2245b00
void RandomEvent_Damage::Construct() {
    /* XP2 assembly
    0x2245b00: push   r15
    0x2245b02: push   r14
    0x2245b04: push   rbx
    0x2245b05: mov    rbx,rdi
    0x2245b08: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245b0d: mov    rax,QWORD PTR [rip+0x18cd83c]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x2245b14: add    rax,0x10
    0x2245b18: mov    QWORD PTR [rbx],rax
    0x2245b1b: lea    rdi,[rbx+0x34]
    0x2245b1f: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b24: lea    rdi,[rbx+0x3c]
    0x2245b28: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b2d: lea    rdi,[rbx+0x44]
    0x2245b31: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b36: lea    r14,[rbx+0x50]
    0x2245b3a: mov    rdi,r14
    0x2245b3d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b42: lea    rdi,[rbx+0x58]
    0x2245b46: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b4b: pop    rbx
    0x2245b4c: pop    r14
    0x2245b4e: pop    r15
    0x2245b50: ret
    0x2245b51: mov    r15,rax
    0x2245b54: mov    rdi,r14
    0x2245b57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245b5c: jmp    2245b61
    0x2245b5e: mov    r15,rax
    0x2245b61: mov    rdi,rbx
    0x2245b64: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245b69: mov    rdi,r15
    0x2245b6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245b00);
}

// XP2 pending 0x227f590
// XP2 pending 0x227f5c0
void RandomEvent_Damage::Destruct() {
    /* XP2 assembly
    0x227f590: push   rbx
    0x227f591: mov    rbx,rdi
    0x227f594: mov    rax,QWORD PTR [rip+0x1893db5]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x227f59b: add    rax,0x10
    0x227f59f: mov    QWORD PTR [rbx],rax
    0x227f5a2: lea    rdi,[rbx+0x58]
    0x227f5a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5ab: lea    rdi,[rbx+0x50]
    0x227f5af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5b4: mov    rdi,rbx
    0x227f5b7: pop    rbx
    0x227f5b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f5c0: push   rbx
    0x227f5c1: mov    rbx,rdi
    0x227f5c4: call   1e875a0 <GameCore::Definition::RandomEvent_Damage::~RandomEvent_Damage()@plt>
    0x227f5c9: mov    rdi,rbx
    0x227f5cc: pop    rbx
    0x227f5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f590);
}

// XP2 pending 0x231da20
void RandomEvent_Damage::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da20: ret
    */
    ::xp2::unimplemented(0x231da20);
}

} // namespace GameCore::Definition
