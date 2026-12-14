#include "GameCore/Definition/random_event_yield.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x2209c80: push   r14
    0x2209c82: push   rbx
    0x2209c83: push   rax
    0x2209c84: mov    rbx,rsi
    0x2209c87: mov    r14,rdi
    0x2209c8a: lea    rdi,[r14+0x38]
    0x2209c8e: test   rbx,rbx
    0x2209c91: je     2209ca5
    0x2209c93: mov    rsi,rbx
    0x2209c96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209c9b: mov    rdi,rbx
    0x2209c9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209ca3: jmp    2209cac
    0x2209ca5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209caa: xor    eax,eax
    0x2209cac: mov    DWORD PTR [r14+0x18],eax
    0x2209cb0: add    rsp,0x8
    0x2209cb4: pop    rbx
    0x2209cb5: pop    r14
    0x2209cb7: ret
    */
    ::xp2::unimplemented(0x2209c80);
}

// XP2 pending 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209cc0: push   r14
    0x2209cc2: push   rbx
    0x2209cc3: push   rax
    0x2209cc4: mov    rbx,rsi
    0x2209cc7: mov    r14,rdi
    0x2209cca: lea    rdi,[r14+0x40]
    0x2209cce: test   rbx,rbx
    0x2209cd1: je     2209ce5
    0x2209cd3: mov    rsi,rbx
    0x2209cd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209cdb: mov    rdi,rbx
    0x2209cde: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209ce3: jmp    2209cec
    0x2209ce5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209cea: xor    eax,eax
    0x2209cec: mov    DWORD PTR [r14+0x1c],eax
    0x2209cf0: add    rsp,0x8
    0x2209cf4: pop    rbx
    0x2209cf5: pop    r14
    0x2209cf7: ret
    */
    ::xp2::unimplemented(0x2209cc0);
}

// XP2 pending 0x2209d00
void RandomEvent_Yield::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2209d00: push   r14
    0x2209d02: push   rbx
    0x2209d03: push   rax
    0x2209d04: mov    rbx,rsi
    0x2209d07: mov    r14,rdi
    0x2209d0a: lea    rdi,[r14+0x48]
    0x2209d0e: test   rbx,rbx
    0x2209d11: je     2209d25
    0x2209d13: mov    rsi,rbx
    0x2209d16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2209d1b: mov    rdi,rbx
    0x2209d1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209d23: jmp    2209d2c
    0x2209d25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2209d2a: xor    eax,eax
    0x2209d2c: mov    DWORD PTR [r14+0x20],eax
    0x2209d30: add    rsp,0x8
    0x2209d34: pop    rbx
    0x2209d35: pop    r14
    0x2209d37: ret
    */
    ::xp2::unimplemented(0x2209d00);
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

// XP2 pending 0x2246220
void RandomEvent_Yield::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2246220: mov    DWORD PTR [rdi+0x10],esi
    0x2246223: ret
    */
    ::xp2::unimplemented(0x2246220);
}

// XP2 pending 0x2246230
void RandomEvent_Yield::SetAmount(int32_t amount) {
    /* XP2 assembly
    0x2246230: mov    DWORD PTR [rdi+0x24],esi
    0x2246233: ret
    */
    ::xp2::unimplemented(0x2246230);
}

// XP2 pending 0x2246240
void RandomEvent_Yield::SetPercentage(int32_t percentage) {
    /* XP2 assembly
    0x2246240: mov    DWORD PTR [rdi+0x28],esi
    0x2246243: ret
    */
    ::xp2::unimplemented(0x2246240);
}

// XP2 pending 0x2246250
void RandomEvent_Yield::SetIsReplaceFeature(bool replaceFeature) {
    /* XP2 assembly
    0x2246250: mov    al,BYTE PTR [rdi+0x50]
    0x2246253: and    al,0xfe
    0x2246255: or     al,sil
    0x2246258: mov    BYTE PTR [rdi+0x50],al
    0x224625b: ret
    */
    ::xp2::unimplemented(0x2246250);
}

// XP2 pending 0x2246260
void RandomEvent_Yield::SetTurn(const ::xp2::Type<"GameCore::Optional<int>"> & turn) {
    /* XP2 assembly
    0x2246260: add    rdi,0x2c
    0x2246264: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2246260);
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

// XP2 pending 0x229d6c0
int32_t RandomEvent_Yield::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229d6c0: mov    eax,DWORD PTR [rdi+0x10]
    0x229d6c3: ret
    */
    ::xp2::unimplemented(0x229d6c0);
}

// XP2 pending 0x22fae40
void RandomEvent_Yield::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fae40: mov    DWORD PTR [rdi+0x14],esi
    0x22fae43: ret
    */
    ::xp2::unimplemented(0x22fae40);
}

// XP2 pending 0x231dc00
void RandomEvent_Yield::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dc00: ret
    */
    ::xp2::unimplemented(0x231dc00);
}

} // namespace GameCore::Definition
