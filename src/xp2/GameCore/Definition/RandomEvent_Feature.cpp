#include "xp2/GameCore/Definition/RandomEvent_Feature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22090f0
void RandomEvent_Feature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x22090f0: push   r14
    0x22090f2: push   rbx
    0x22090f3: push   rax
    0x22090f4: mov    rbx,rsi
    0x22090f7: mov    r14,rdi
    0x22090fa: lea    rdi,[r14+0x20]
    0x22090fe: test   rbx,rbx
    0x2209101: je     2209115
    0x2209103: mov    rsi,rbx
    0x2209106: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220910b: mov    rdi,rbx
    0x220910e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209113: jmp    220911c
    0x2209115: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220911a: xor    eax,eax
    0x220911c: mov    DWORD PTR [r14+0x18],eax
    0x2209120: add    rsp,0x8
    0x2209124: pop    rbx
    0x2209125: pop    r14
    0x2209127: ret
    */
    xp2::unimplemented(0x22090f0);
}

// XP2 pending 0x2209130
void RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209130: push   r14
    0x2209132: push   rbx
    0x2209133: push   rax
    0x2209134: mov    rbx,rsi
    0x2209137: mov    r14,rdi
    0x220913a: lea    rdi,[r14+0x28]
    0x220913e: test   rbx,rbx
    0x2209141: je     2209155
    0x2209143: mov    rsi,rbx
    0x2209146: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220914b: mov    rdi,rbx
    0x220914e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209153: jmp    220915c
    0x2209155: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220915a: xor    eax,eax
    0x220915c: mov    DWORD PTR [r14+0x1c],eax
    0x2209160: add    rsp,0x8
    0x2209164: pop    rbx
    0x2209165: pop    r14
    0x2209167: ret
    */
    xp2::unimplemented(0x2209130);
}

// XP2 pending 0x2245d80
RandomEvent_Feature::RandomEvent_Feature() {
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
    xp2::unimplemented(0x2245d80);
}

// XP2 pending 0x2245de0
void RandomEvent_Feature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2245de0: mov    DWORD PTR [rdi+0x10],esi
    0x2245de3: ret
    */
    xp2::unimplemented(0x2245de0);
}

// XP2 pending 0x227f630
// XP2 pending 0x227f660
RandomEvent_Feature::~RandomEvent_Feature() {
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
    xp2::unimplemented(0x227f630);
}

// XP2 pending 0x22f9640
void RandomEvent_Feature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f9640: mov    DWORD PTR [rdi+0x14],esi
    0x22f9643: ret
    */
    xp2::unimplemented(0x22f9640);
}

// XP2 pending 0x231da80
void RandomEvent_Feature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da80: ret
    */
    xp2::unimplemented(0x231da80);
}

} // namespace xp2::GameCore::Definition
