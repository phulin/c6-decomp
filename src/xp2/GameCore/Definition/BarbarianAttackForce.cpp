#include "xp2/GameCore/Definition/BarbarianAttackForce.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e9410
void BarbarianAttackForce::SetAttackForceType(const char * attackForceType) {
    /* XP2 assembly
    0x21e9410: push   r14
    0x21e9412: push   rbx
    0x21e9413: push   rax
    0x21e9414: mov    rbx,rsi
    0x21e9417: mov    r14,rdi
    0x21e941a: lea    rdi,[r14+0x30]
    0x21e941e: test   rbx,rbx
    0x21e9421: je     21e9435
    0x21e9423: mov    rsi,rbx
    0x21e9426: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e942b: mov    rdi,rbx
    0x21e942e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e9433: jmp    21e943c
    0x21e9435: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e943a: xor    eax,eax
    0x21e943c: mov    DWORD PTR [r14+0x18],eax
    0x21e9440: add    rsp,0x8
    0x21e9444: pop    rbx
    0x21e9445: pop    r14
    0x21e9447: ret
    */
    xp2::unimplemented(0x21e9410);
}

// XP2 pending 0x21e9450
void BarbarianAttackForce::SetMaxTargetDifficulty(const char * maxTargetDifficulty) {
    /* XP2 assembly
    0x21e9450: push   r14
    0x21e9452: push   rbx
    0x21e9453: push   rax
    0x21e9454: mov    rbx,rdi
    0x21e9457: test   rsi,rsi
    0x21e945a: je     21e9486
    0x21e945c: mov    r14,rsp
    0x21e945f: mov    rdi,r14
    0x21e9462: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9467: add    rbx,0x38
    0x21e946b: mov    rdi,rbx
    0x21e946e: mov    rsi,r14
    0x21e9471: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9476: mov    rdi,rsp
    0x21e9479: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e947e: add    rsp,0x8
    0x21e9482: pop    rbx
    0x21e9483: pop    r14
    0x21e9485: ret
    0x21e9486: add    rbx,0x38
    0x21e948a: mov    rdi,rbx
    0x21e948d: add    rsp,0x8
    0x21e9491: pop    rbx
    0x21e9492: pop    r14
    0x21e9494: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9499: mov    rbx,rax
    0x21e949c: mov    rdi,rsp
    0x21e949f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e94a4: mov    rdi,rbx
    0x21e94a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9450);
}

// XP2 pending 0x21e94b0
void BarbarianAttackForce::SetMeleeTag(const char * meleeTag) {
    /* XP2 assembly
    0x21e94b0: push   r14
    0x21e94b2: push   rbx
    0x21e94b3: push   rax
    0x21e94b4: mov    rbx,rdi
    0x21e94b7: test   rsi,rsi
    0x21e94ba: je     21e94e6
    0x21e94bc: mov    r14,rsp
    0x21e94bf: mov    rdi,r14
    0x21e94c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e94c7: add    rbx,0x48
    0x21e94cb: mov    rdi,rbx
    0x21e94ce: mov    rsi,r14
    0x21e94d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e94d6: mov    rdi,rsp
    0x21e94d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e94de: add    rsp,0x8
    0x21e94e2: pop    rbx
    0x21e94e3: pop    r14
    0x21e94e5: ret
    0x21e94e6: add    rbx,0x48
    0x21e94ea: mov    rdi,rbx
    0x21e94ed: add    rsp,0x8
    0x21e94f1: pop    rbx
    0x21e94f2: pop    r14
    0x21e94f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e94f9: mov    rbx,rax
    0x21e94fc: mov    rdi,rsp
    0x21e94ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9504: mov    rdi,rbx
    0x21e9507: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e94b0);
}

// XP2 pending 0x21e9510
void BarbarianAttackForce::SetMinTargetDifficulty(const char * minTargetDifficulty) {
    /* XP2 assembly
    0x21e9510: push   r14
    0x21e9512: push   rbx
    0x21e9513: push   rax
    0x21e9514: mov    rbx,rdi
    0x21e9517: test   rsi,rsi
    0x21e951a: je     21e9546
    0x21e951c: mov    r14,rsp
    0x21e951f: mov    rdi,r14
    0x21e9522: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9527: add    rbx,0x58
    0x21e952b: mov    rdi,rbx
    0x21e952e: mov    rsi,r14
    0x21e9531: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9536: mov    rdi,rsp
    0x21e9539: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e953e: add    rsp,0x8
    0x21e9542: pop    rbx
    0x21e9543: pop    r14
    0x21e9545: ret
    0x21e9546: add    rbx,0x58
    0x21e954a: mov    rdi,rbx
    0x21e954d: add    rsp,0x8
    0x21e9551: pop    rbx
    0x21e9552: pop    r14
    0x21e9554: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9559: mov    rbx,rax
    0x21e955c: mov    rdi,rsp
    0x21e955f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9564: mov    rdi,rbx
    0x21e9567: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9510);
}

// XP2 pending 0x21e9570
void BarbarianAttackForce::SetRangeTag(const char * rangeTag) {
    /* XP2 assembly
    0x21e9570: push   r14
    0x21e9572: push   rbx
    0x21e9573: push   rax
    0x21e9574: mov    rbx,rdi
    0x21e9577: test   rsi,rsi
    0x21e957a: je     21e95a6
    0x21e957c: mov    r14,rsp
    0x21e957f: mov    rdi,r14
    0x21e9582: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9587: add    rbx,0x68
    0x21e958b: mov    rdi,rbx
    0x21e958e: mov    rsi,r14
    0x21e9591: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9596: mov    rdi,rsp
    0x21e9599: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e959e: add    rsp,0x8
    0x21e95a2: pop    rbx
    0x21e95a3: pop    r14
    0x21e95a5: ret
    0x21e95a6: add    rbx,0x68
    0x21e95aa: mov    rdi,rbx
    0x21e95ad: add    rsp,0x8
    0x21e95b1: pop    rbx
    0x21e95b2: pop    r14
    0x21e95b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e95b9: mov    rbx,rax
    0x21e95bc: mov    rdi,rsp
    0x21e95bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e95c4: mov    rdi,rbx
    0x21e95c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9570);
}

// XP2 pending 0x21e95d0
void BarbarianAttackForce::SetSiegeTag(const char * siegeTag) {
    /* XP2 assembly
    0x21e95d0: push   r14
    0x21e95d2: push   rbx
    0x21e95d3: push   rax
    0x21e95d4: mov    rbx,rdi
    0x21e95d7: test   rsi,rsi
    0x21e95da: je     21e9606
    0x21e95dc: mov    r14,rsp
    0x21e95df: mov    rdi,r14
    0x21e95e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e95e7: add    rbx,0x78
    0x21e95eb: mov    rdi,rbx
    0x21e95ee: mov    rsi,r14
    0x21e95f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e95f6: mov    rdi,rsp
    0x21e95f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e95fe: add    rsp,0x8
    0x21e9602: pop    rbx
    0x21e9603: pop    r14
    0x21e9605: ret
    0x21e9606: add    rbx,0x78
    0x21e960a: mov    rdi,rbx
    0x21e960d: add    rsp,0x8
    0x21e9611: pop    rbx
    0x21e9612: pop    r14
    0x21e9614: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9619: mov    rbx,rax
    0x21e961c: mov    rdi,rsp
    0x21e961f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9624: mov    rdi,rbx
    0x21e9627: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e95d0);
}

// XP2 pending 0x21e9630
void BarbarianAttackForce::SetSupportTag(const char * supportTag) {
    /* XP2 assembly
    0x21e9630: push   r14
    0x21e9632: push   rbx
    0x21e9633: push   rax
    0x21e9634: mov    rbx,rdi
    0x21e9637: test   rsi,rsi
    0x21e963a: je     21e9669
    0x21e963c: mov    r14,rsp
    0x21e963f: mov    rdi,r14
    0x21e9642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9647: add    rbx,0x88
    0x21e964e: mov    rdi,rbx
    0x21e9651: mov    rsi,r14
    0x21e9654: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9659: mov    rdi,rsp
    0x21e965c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9661: add    rsp,0x8
    0x21e9665: pop    rbx
    0x21e9666: pop    r14
    0x21e9668: ret
    0x21e9669: add    rbx,0x88
    0x21e9670: mov    rdi,rbx
    0x21e9673: add    rsp,0x8
    0x21e9677: pop    rbx
    0x21e9678: pop    r14
    0x21e967a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e967f: mov    rbx,rax
    0x21e9682: mov    rdi,rsp
    0x21e9685: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e968a: mov    rdi,rbx
    0x21e968d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9630);
}

// XP2 pending 0x2221bc0
BarbarianAttackForce::BarbarianAttackForce() {
    /* XP2 assembly
    0x2221bc0: push   rbp
    0x2221bc1: push   r15
    0x2221bc3: push   r14
    0x2221bc5: push   r13
    0x2221bc7: push   r12
    0x2221bc9: push   rbx
    0x2221bca: sub    rsp,0x18
    0x2221bce: mov    rbx,rdi
    0x2221bd1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221bd6: mov    rax,QWORD PTR [rip+0x18eb793]        # 3b0d370 <vtable for GameCore::Definition::BarbarianAttackForce+0xe9c08>
    0x2221bdd: add    rax,0x10
    0x2221be1: mov    QWORD PTR [rbx],rax
    0x2221be4: lea    r14,[rbx+0x30]
    0x2221be8: mov    rdi,r14
    0x2221beb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221bf0: lea    rbp,[rbx+0x38]
    0x2221bf4: mov    rdi,rbp
    0x2221bf7: mov    QWORD PTR [rsp+0x10],r14
    0x2221bfc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c01: lea    r12,[rbx+0x48]
    0x2221c05: mov    rdi,r12
    0x2221c08: mov    QWORD PTR [rsp+0x8],rbp
    0x2221c0d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c12: lea    r15,[rbx+0x58]
    0x2221c16: mov    rdi,r15
    0x2221c19: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c1e: lea    r13,[rbx+0x68]
    0x2221c22: mov    rdi,r13
    0x2221c25: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c2a: lea    r14,[rbx+0x78]
    0x2221c2e: mov    rdi,r14
    0x2221c31: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c36: lea    rdi,[rbx+0x88]
    0x2221c3d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221c42: add    rsp,0x18
    0x2221c46: pop    rbx
    0x2221c47: pop    r12
    0x2221c49: pop    r13
    0x2221c4b: pop    r14
    0x2221c4d: pop    r15
    0x2221c4f: pop    rbp
    0x2221c50: ret
    0x2221c51: mov    rbp,rax
    0x2221c54: mov    rdi,r14
    0x2221c57: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221c5c: jmp    2221c61
    0x2221c5e: mov    rbp,rax
    0x2221c61: mov    rdi,r13
    0x2221c64: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221c69: jmp    2221c6e
    0x2221c6b: mov    rbp,rax
    0x2221c6e: mov    rdi,r15
    0x2221c71: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221c76: jmp    2221c7b
    0x2221c78: mov    rbp,rax
    0x2221c7b: mov    rdi,r12
    0x2221c7e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221c83: jmp    2221c88
    0x2221c85: mov    rbp,rax
    0x2221c88: mov    rdi,QWORD PTR [rsp+0x8]
    0x2221c8d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2221c92: mov    rdi,QWORD PTR [rsp+0x10]
    0x2221c97: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221c9c: mov    rdi,rbx
    0x2221c9f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221ca4: mov    rdi,rbp
    0x2221ca7: call   1f76d40 <_Unwind_Resume@plt>
    0x2221cac: mov    rbp,rax
    0x2221caf: jmp    2221c92
    0x2221cb1: mov    rbp,rax
    0x2221cb4: jmp    2221c9c
    */
    xp2::unimplemented(0x2221bc0);
}

// XP2 pending 0x2221cc0
void BarbarianAttackForce::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221cc0: mov    DWORD PTR [rdi+0x10],esi
    0x2221cc3: ret
    */
    xp2::unimplemented(0x2221cc0);
}

// XP2 pending 0x2221cd0
void BarbarianAttackForce::SetNumMeleeUnits(int32_t numMeleeUnits) {
    /* XP2 assembly
    0x2221cd0: mov    DWORD PTR [rdi+0x1c],esi
    0x2221cd3: ret
    */
    xp2::unimplemented(0x2221cd0);
}

// XP2 pending 0x2221ce0
void BarbarianAttackForce::SetNumRangeUnits(int32_t numRangeUnits) {
    /* XP2 assembly
    0x2221ce0: mov    DWORD PTR [rdi+0x20],esi
    0x2221ce3: ret
    */
    xp2::unimplemented(0x2221ce0);
}

// XP2 pending 0x2221cf0
void BarbarianAttackForce::SetNumSiegeUnits(int32_t numSiegeUnits) {
    /* XP2 assembly
    0x2221cf0: mov    DWORD PTR [rdi+0x24],esi
    0x2221cf3: ret
    */
    xp2::unimplemented(0x2221cf0);
}

// XP2 pending 0x2221d00
void BarbarianAttackForce::SetNumSupportUnits(int32_t numSupportUnits) {
    /* XP2 assembly
    0x2221d00: mov    DWORD PTR [rdi+0x28],esi
    0x2221d03: ret
    */
    xp2::unimplemented(0x2221d00);
}

// XP2 pending 0x2221d10
void BarbarianAttackForce::SetIsRaidingForce(bool raidingForce) {
    /* XP2 assembly
    0x2221d10: mov    al,BYTE PTR [rdi+0x98]
    0x2221d16: and    al,0xfe
    0x2221d18: or     al,sil
    0x2221d1b: mov    BYTE PTR [rdi+0x98],al
    0x2221d21: ret
    */
    xp2::unimplemented(0x2221d10);
}

// XP2 pending 0x2221d30
void BarbarianAttackForce::SetSpawnRate(int32_t spawnRate) {
    /* XP2 assembly
    0x2221d30: mov    DWORD PTR [rdi+0x2c],esi
    0x2221d33: ret
    */
    xp2::unimplemented(0x2221d30);
}

// XP2 pending 0x22786f0
// XP2 pending 0x2278750
BarbarianAttackForce::~BarbarianAttackForce() {
    /* XP2 assembly
    0x22786f0: push   rbx
    0x22786f1: mov    rbx,rdi
    0x22786f4: mov    rax,QWORD PTR [rip+0x1894c75]        # 3b0d370 <vtable for GameCore::Definition::BarbarianAttackForce+0xe9c08>
    0x22786fb: add    rax,0x10
    0x22786ff: mov    QWORD PTR [rbx],rax
    0x2278702: lea    rdi,[rbx+0x88]
    0x2278709: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227870e: lea    rdi,[rbx+0x78]
    0x2278712: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278717: lea    rdi,[rbx+0x68]
    0x227871b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278720: lea    rdi,[rbx+0x58]
    0x2278724: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278729: lea    rdi,[rbx+0x48]
    0x227872d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278732: lea    rdi,[rbx+0x38]
    0x2278736: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227873b: lea    rdi,[rbx+0x30]
    0x227873f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278744: mov    rdi,rbx
    0x2278747: pop    rbx
    0x2278748: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278750: push   rbx
    0x2278751: mov    rbx,rdi
    0x2278754: call   1e362c0 <GameCore::Definition::BarbarianAttackForce::~BarbarianAttackForce()@plt>
    0x2278759: mov    rdi,rbx
    0x227875c: pop    rbx
    0x227875d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22786f0);
}

// XP2 pending 0x2283310
int32_t BarbarianAttackForce::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283310: mov    eax,DWORD PTR [rdi+0x10]
    0x2283313: ret
    */
    xp2::unimplemented(0x2283310);
}

// XP2 pending 0x2283330
void BarbarianAttackForce::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) {
    /* XP2 assembly
    0x2283330: mov    QWORD PTR [rdi+0xa0],rsi
    0x2283337: ret
    */
    xp2::unimplemented(0x2283330);
}

// XP2 pending 0x2283360
void BarbarianAttackForce::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) {
    /* XP2 assembly
    0x2283360: mov    QWORD PTR [rdi+0xa8],rsi
    0x2283367: ret
    */
    xp2::unimplemented(0x2283360);
}

// XP2 pending 0x22ab8c0
void BarbarianAttackForce::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ab8c0: mov    DWORD PTR [rdi+0x14],esi
    0x22ab8c3: ret
    */
    xp2::unimplemented(0x22ab8c0);
}

// XP2 pending 0x22abdf0
uint32_t BarbarianAttackForce::GetTypeHash() const {
    /* XP2 assembly
    0x22abdf0: mov    eax,DWORD PTR [rdi+0x18]
    0x22abdf3: ret
    */
    xp2::unimplemented(0x22abdf0);
}

// XP2 pending 0x231acc0
void BarbarianAttackForce::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231acc0: push   r14
    0x231acc2: push   rbx
    0x231acc3: push   rax
    0x231acc4: mov    r14,rsi
    0x231acc7: mov    rbx,rdi
    0x231acca: call   1e75f50 <GameCore::Definition::BarbarianAttackForce::GetTypeName() const@plt>
    0x231accf: mov    rdi,rbx
    0x231acd2: mov    rsi,r14
    0x231acd5: mov    rdx,rax
    0x231acd8: add    rsp,0x8
    0x231acdc: pop    rbx
    0x231acdd: pop    r14
    0x231acdf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231acc0);
}

// XP2 pending 0x231acf0
const char * BarbarianAttackForce::GetTypeName() const {
    /* XP2 assembly
    0x231acf0: add    rdi,0x30
    0x231acf4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231acf0);
}

// XP2 pending 0x26b32a0
const char * BarbarianAttackForce::GetMeleeTag() const {
    /* XP2 assembly
    0x26b32a0: push   rbx
    0x26b32a1: mov    rbx,rdi
    0x26b32a4: add    rbx,0x48
    0x26b32a8: mov    rdi,rbx
    0x26b32ab: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x26b32b0: test   al,al
    0x26b32b2: je     26b32c5
    0x26b32b4: mov    rdi,rbx
    0x26b32b7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x26b32bc: mov    rdi,rax
    0x26b32bf: pop    rbx
    0x26b32c0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b32c5: xor    eax,eax
    0x26b32c7: pop    rbx
    0x26b32c8: ret
    */
    xp2::unimplemented(0x26b32a0);
}

// XP2 pending 0x26b32d0
const char * BarbarianAttackForce::GetRangeTag() const {
    /* XP2 assembly
    0x26b32d0: push   rbx
    0x26b32d1: mov    rbx,rdi
    0x26b32d4: add    rbx,0x68
    0x26b32d8: mov    rdi,rbx
    0x26b32db: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x26b32e0: test   al,al
    0x26b32e2: je     26b32f5
    0x26b32e4: mov    rdi,rbx
    0x26b32e7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x26b32ec: mov    rdi,rax
    0x26b32ef: pop    rbx
    0x26b32f0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b32f5: xor    eax,eax
    0x26b32f7: pop    rbx
    0x26b32f8: ret
    */
    xp2::unimplemented(0x26b32d0);
}

// XP2 pending 0x26b3300
const char * BarbarianAttackForce::GetSiegeTag() const {
    /* XP2 assembly
    0x26b3300: push   rbx
    0x26b3301: mov    rbx,rdi
    0x26b3304: add    rbx,0x78
    0x26b3308: mov    rdi,rbx
    0x26b330b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x26b3310: test   al,al
    0x26b3312: je     26b3325
    0x26b3314: mov    rdi,rbx
    0x26b3317: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x26b331c: mov    rdi,rax
    0x26b331f: pop    rbx
    0x26b3320: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b3325: xor    eax,eax
    0x26b3327: pop    rbx
    0x26b3328: ret
    */
    xp2::unimplemented(0x26b3300);
}

// XP2 pending 0x26b3330
const char * BarbarianAttackForce::GetSupportTag() const {
    /* XP2 assembly
    0x26b3330: push   rbx
    0x26b3331: mov    rbx,rdi
    0x26b3334: add    rbx,0x88
    0x26b333b: mov    rdi,rbx
    0x26b333e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x26b3343: test   al,al
    0x26b3345: je     26b3358
    0x26b3347: mov    rdi,rbx
    0x26b334a: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x26b334f: mov    rdi,rax
    0x26b3352: pop    rbx
    0x26b3353: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b3358: xor    eax,eax
    0x26b335a: pop    rbx
    0x26b335b: ret
    */
    xp2::unimplemented(0x26b3330);
}

// XP2 pending 0x26b35e0
int32_t BarbarianAttackForce::GetSpawnRate() const {
    /* XP2 assembly
    0x26b35e0: mov    eax,DWORD PTR [rdi+0x2c]
    0x26b35e3: ret
    */
    xp2::unimplemented(0x26b35e0);
}

// XP2 pending 0x28297d0
int32_t BarbarianAttackForce::GetNumMeleeUnits() const {
    /* XP2 assembly
    0x28297d0: mov    eax,DWORD PTR [rdi+0x1c]
    0x28297d3: ret
    */
    xp2::unimplemented(0x28297d0);
}

// XP2 pending 0x28297e0
int32_t BarbarianAttackForce::GetNumRangeUnits() const {
    /* XP2 assembly
    0x28297e0: mov    eax,DWORD PTR [rdi+0x20]
    0x28297e3: ret
    */
    xp2::unimplemented(0x28297e0);
}

// XP2 pending 0x28297f0
int32_t BarbarianAttackForce::GetNumSiegeUnits() const {
    /* XP2 assembly
    0x28297f0: mov    eax,DWORD PTR [rdi+0x24]
    0x28297f3: ret
    */
    xp2::unimplemented(0x28297f0);
}

// XP2 pending 0x2829800
int32_t BarbarianAttackForce::GetNumSupportUnits() const {
    /* XP2 assembly
    0x2829800: mov    eax,DWORD PTR [rdi+0x28]
    0x2829803: ret
    */
    xp2::unimplemented(0x2829800);
}

// XP2 pending 0x2829980
bool BarbarianAttackForce::IsRaidingForce() const {
    /* XP2 assembly
    0x2829980: mov    al,BYTE PTR [rdi+0x98]
    0x2829986: and    al,0x1
    0x2829988: ret
    */
    xp2::unimplemented(0x2829980);
}

// XP2 pending 0x2829990
const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMinDifficultyReference() const {
    /* XP2 assembly
    0x2829990: mov    rax,QWORD PTR [rdi+0xa8]
    0x2829997: ret
    */
    xp2::unimplemented(0x2829990);
}

// XP2 pending 0x28299a0
const GameCore::Definition::Difficulty * BarbarianAttackForce::GetMaxDifficultyReference() const {
    /* XP2 assembly
    0x28299a0: mov    rax,QWORD PTR [rdi+0xa0]
    0x28299a7: ret
    */
    xp2::unimplemented(0x28299a0);
}

} // namespace xp2::GameCore::Definition
