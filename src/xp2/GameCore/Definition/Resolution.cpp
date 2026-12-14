#include "xp2/GameCore/Definition/Resolution.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2037af0
uint32_t Resolution::GetAITargetChooserHash() const {
    /* XP2 assembly
    0x2037af0: mov    eax,DWORD PTR [rdi+0x20]
    0x2037af3: ret
    */
    xp2::unimplemented(0x2037af0);
}

// XP2 pending 0x210e420
int32_t Resolution::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e420: mov    eax,DWORD PTR [rdi+0x10]
    0x210e423: ret
    */
    xp2::unimplemented(0x210e420);
}

// XP2 pending 0x2214980
void Resolution::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    /* XP2 assembly
    0x2214980: push   r14
    0x2214982: push   rbx
    0x2214983: push   rax
    0x2214984: mov    rbx,rdi
    0x2214987: test   rsi,rsi
    0x221498a: je     22149b6
    0x221498c: mov    r14,rsp
    0x221498f: mov    rdi,r14
    0x2214992: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214997: add    rbx,0x48
    0x221499b: mov    rdi,rbx
    0x221499e: mov    rsi,r14
    0x22149a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22149a6: mov    rdi,rsp
    0x22149a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22149ae: add    rsp,0x8
    0x22149b2: pop    rbx
    0x22149b3: pop    r14
    0x22149b5: ret
    0x22149b6: add    rbx,0x48
    0x22149ba: mov    rdi,rbx
    0x22149bd: add    rsp,0x8
    0x22149c1: pop    rbx
    0x22149c2: pop    r14
    0x22149c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22149c9: mov    rbx,rax
    0x22149cc: mov    rdi,rsp
    0x22149cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22149d4: mov    rdi,rbx
    0x22149d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214980);
}

// XP2 pending 0x22149e0
void Resolution::SetAITargetChooser(const char * aITargetChooser) {
    /* XP2 assembly
    0x22149e0: push   r15
    0x22149e2: push   r14
    0x22149e4: push   rbx
    0x22149e5: sub    rsp,0x10
    0x22149e9: mov    rbx,rsi
    0x22149ec: mov    r14,rdi
    0x22149ef: test   rbx,rbx
    0x22149f2: je     2214a24
    0x22149f4: lea    r15,[rsp+0x8]
    0x22149f9: mov    rdi,r15
    0x22149fc: mov    rsi,rbx
    0x22149ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214a04: lea    rdi,[r14+0x58]
    0x2214a08: mov    rsi,r15
    0x2214a0b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214a10: lea    rdi,[rsp+0x8]
    0x2214a15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a1a: mov    rdi,rbx
    0x2214a1d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214a22: jmp    2214a2f
    0x2214a24: lea    rdi,[r14+0x58]
    0x2214a28: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214a2d: xor    eax,eax
    0x2214a2f: mov    DWORD PTR [r14+0x20],eax
    0x2214a33: add    rsp,0x10
    0x2214a37: pop    rbx
    0x2214a38: pop    r14
    0x2214a3a: pop    r15
    0x2214a3c: ret
    0x2214a3d: mov    rbx,rax
    0x2214a40: lea    rdi,[rsp+0x8]
    0x2214a45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a4a: mov    rdi,rbx
    0x2214a4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22149e0);
}

// XP2 pending 0x2214a60
void Resolution::SetEarliestEra(const char * earliestEra) {
    /* XP2 assembly
    0x2214a60: push   r15
    0x2214a62: push   r14
    0x2214a64: push   rbx
    0x2214a65: sub    rsp,0x10
    0x2214a69: mov    rbx,rsi
    0x2214a6c: mov    r14,rdi
    0x2214a6f: test   rbx,rbx
    0x2214a72: je     2214aa4
    0x2214a74: lea    r15,[rsp+0x8]
    0x2214a79: mov    rdi,r15
    0x2214a7c: mov    rsi,rbx
    0x2214a7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214a84: lea    rdi,[r14+0x68]
    0x2214a88: mov    rsi,r15
    0x2214a8b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214a90: lea    rdi,[rsp+0x8]
    0x2214a95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a9a: mov    rdi,rbx
    0x2214a9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214aa2: jmp    2214aaf
    0x2214aa4: lea    rdi,[r14+0x68]
    0x2214aa8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214aad: xor    eax,eax
    0x2214aaf: mov    DWORD PTR [r14+0x24],eax
    0x2214ab3: add    rsp,0x10
    0x2214ab7: pop    rbx
    0x2214ab8: pop    r14
    0x2214aba: pop    r15
    0x2214abc: ret
    0x2214abd: mov    rbx,rax
    0x2214ac0: lea    rdi,[rsp+0x8]
    0x2214ac5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214aca: mov    rdi,rbx
    0x2214acd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214a60);
}

// XP2 pending 0x2214ae0
void Resolution::SetEffect1Description(const char * effect1Description) {
    /* XP2 assembly
    0x2214ae0: push   r14
    0x2214ae2: push   rbx
    0x2214ae3: push   rax
    0x2214ae4: mov    rbx,rdi
    0x2214ae7: test   rsi,rsi
    0x2214aea: je     2214b16
    0x2214aec: mov    r14,rsp
    0x2214aef: mov    rdi,r14
    0x2214af2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214af7: add    rbx,0x78
    0x2214afb: mov    rdi,rbx
    0x2214afe: mov    rsi,r14
    0x2214b01: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214b06: mov    rdi,rsp
    0x2214b09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b0e: add    rsp,0x8
    0x2214b12: pop    rbx
    0x2214b13: pop    r14
    0x2214b15: ret
    0x2214b16: add    rbx,0x78
    0x2214b1a: mov    rdi,rbx
    0x2214b1d: add    rsp,0x8
    0x2214b21: pop    rbx
    0x2214b22: pop    r14
    0x2214b24: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214b29: mov    rbx,rax
    0x2214b2c: mov    rdi,rsp
    0x2214b2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b34: mov    rdi,rbx
    0x2214b37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214ae0);
}

// XP2 pending 0x2214b40
void Resolution::SetEffect2Description(const char * effect2Description) {
    /* XP2 assembly
    0x2214b40: push   r14
    0x2214b42: push   rbx
    0x2214b43: push   rax
    0x2214b44: mov    rbx,rdi
    0x2214b47: test   rsi,rsi
    0x2214b4a: je     2214b79
    0x2214b4c: mov    r14,rsp
    0x2214b4f: mov    rdi,r14
    0x2214b52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214b57: add    rbx,0x88
    0x2214b5e: mov    rdi,rbx
    0x2214b61: mov    rsi,r14
    0x2214b64: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214b69: mov    rdi,rsp
    0x2214b6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b71: add    rsp,0x8
    0x2214b75: pop    rbx
    0x2214b76: pop    r14
    0x2214b78: ret
    0x2214b79: add    rbx,0x88
    0x2214b80: mov    rdi,rbx
    0x2214b83: add    rsp,0x8
    0x2214b87: pop    rbx
    0x2214b88: pop    r14
    0x2214b8a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214b8f: mov    rbx,rax
    0x2214b92: mov    rdi,rsp
    0x2214b95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b9a: mov    rdi,rbx
    0x2214b9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214b40);
}

// XP2 pending 0x2214bb0
void Resolution::SetLatestEra(const char * latestEra) {
    /* XP2 assembly
    0x2214bb0: push   r15
    0x2214bb2: push   r14
    0x2214bb4: push   rbx
    0x2214bb5: sub    rsp,0x10
    0x2214bb9: mov    rbx,rsi
    0x2214bbc: mov    r14,rdi
    0x2214bbf: test   rbx,rbx
    0x2214bc2: je     2214bf7
    0x2214bc4: lea    r15,[rsp+0x8]
    0x2214bc9: mov    rdi,r15
    0x2214bcc: mov    rsi,rbx
    0x2214bcf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214bd4: lea    rdi,[r14+0x98]
    0x2214bdb: mov    rsi,r15
    0x2214bde: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214be3: lea    rdi,[rsp+0x8]
    0x2214be8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214bed: mov    rdi,rbx
    0x2214bf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214bf5: jmp    2214c05
    0x2214bf7: lea    rdi,[r14+0x98]
    0x2214bfe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214c03: xor    eax,eax
    0x2214c05: mov    DWORD PTR [r14+0x28],eax
    0x2214c09: add    rsp,0x10
    0x2214c0d: pop    rbx
    0x2214c0e: pop    r14
    0x2214c10: pop    r15
    0x2214c12: ret
    0x2214c13: mov    rbx,rax
    0x2214c16: lea    rdi,[rsp+0x8]
    0x2214c1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214c20: mov    rdi,rbx
    0x2214c23: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214bb0);
}

// XP2 pending 0x2214c30
void Resolution::SetName(const char * name) {
    /* XP2 assembly
    0x2214c30: add    rdi,0x30
    0x2214c34: test   rsi,rsi
    0x2214c37: je     2214c3e
    0x2214c39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214c3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2214c30);
}

// XP2 pending 0x2214c50
void Resolution::SetResolutionType(const char * resolutionType) {
    /* XP2 assembly
    0x2214c50: push   r14
    0x2214c52: push   rbx
    0x2214c53: push   rax
    0x2214c54: mov    rbx,rsi
    0x2214c57: mov    r14,rdi
    0x2214c5a: lea    rdi,[r14+0x38]
    0x2214c5e: test   rbx,rbx
    0x2214c61: je     2214c75
    0x2214c63: mov    rsi,rbx
    0x2214c66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214c6b: mov    rdi,rbx
    0x2214c6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214c73: jmp    2214c7c
    0x2214c75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2214c7a: xor    eax,eax
    0x2214c7c: mov    DWORD PTR [r14+0x18],eax
    0x2214c80: add    rsp,0x8
    0x2214c84: pop    rbx
    0x2214c85: pop    r14
    0x2214c87: ret
    */
    xp2::unimplemented(0x2214c50);
}

// XP2 pending 0x2214c90
void Resolution::SetTargetKind(const char * targetKind) {
    /* XP2 assembly
    0x2214c90: push   r14
    0x2214c92: push   rbx
    0x2214c93: push   rax
    0x2214c94: mov    rbx,rsi
    0x2214c97: mov    r14,rdi
    0x2214c9a: lea    rdi,[r14+0x40]
    0x2214c9e: test   rbx,rbx
    0x2214ca1: je     2214cb5
    0x2214ca3: mov    rsi,rbx
    0x2214ca6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214cab: mov    rdi,rbx
    0x2214cae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214cb3: jmp    2214cbc
    0x2214cb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2214cba: xor    eax,eax
    0x2214cbc: mov    DWORD PTR [r14+0x1c],eax
    0x2214cc0: add    rsp,0x8
    0x2214cc4: pop    rbx
    0x2214cc5: pop    r14
    0x2214cc7: ret
    */
    xp2::unimplemented(0x2214c90);
}

// XP2 pending 0x2214cd0
void Resolution::SetValidationLua(const char * validationLua) {
    /* XP2 assembly
    0x2214cd0: push   r14
    0x2214cd2: push   rbx
    0x2214cd3: push   rax
    0x2214cd4: mov    rbx,rdi
    0x2214cd7: test   rsi,rsi
    0x2214cda: je     2214d09
    0x2214cdc: mov    r14,rsp
    0x2214cdf: mov    rdi,r14
    0x2214ce2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214ce7: add    rbx,0xa8
    0x2214cee: mov    rdi,rbx
    0x2214cf1: mov    rsi,r14
    0x2214cf4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214cf9: mov    rdi,rsp
    0x2214cfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214d01: add    rsp,0x8
    0x2214d05: pop    rbx
    0x2214d06: pop    r14
    0x2214d08: ret
    0x2214d09: add    rbx,0xa8
    0x2214d10: mov    rdi,rbx
    0x2214d13: add    rsp,0x8
    0x2214d17: pop    rbx
    0x2214d18: pop    r14
    0x2214d1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214d1f: mov    rbx,rax
    0x2214d22: mov    rdi,rsp
    0x2214d25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214d2a: mov    rdi,rbx
    0x2214d2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2214cd0);
}

// XP2 pending 0x226b060
Resolution::Resolution() {
    /* XP2 assembly
    0x226b060: push   rbp
    0x226b061: push   r15
    0x226b063: push   r14
    0x226b065: push   r13
    0x226b067: push   r12
    0x226b069: push   rbx
    0x226b06a: sub    rsp,0x28
    0x226b06e: mov    rbx,rdi
    0x226b071: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b076: mov    rax,QWORD PTR [rip+0x18b0a4b]        # 3b1bac8 <vtable for GameCore::Definition::Resolution+0xf4aa0>
    0x226b07d: add    rax,0x10
    0x226b081: mov    QWORD PTR [rbx],rax
    0x226b084: lea    r14,[rbx+0x30]
    0x226b088: mov    rdi,r14
    0x226b08b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b090: lea    rbp,[rbx+0x38]
    0x226b094: mov    rdi,rbp
    0x226b097: mov    QWORD PTR [rsp+0x20],r14
    0x226b09c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b0a1: lea    r15,[rbx+0x40]
    0x226b0a5: mov    rdi,r15
    0x226b0a8: mov    QWORD PTR [rsp+0x18],rbp
    0x226b0ad: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b0b2: lea    r12,[rbx+0x48]
    0x226b0b6: mov    rdi,r12
    0x226b0b9: mov    QWORD PTR [rsp+0x10],r15
    0x226b0be: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0c3: lea    rbp,[rbx+0x58]
    0x226b0c7: mov    rdi,rbp
    0x226b0ca: mov    QWORD PTR [rsp+0x8],r12
    0x226b0cf: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0d4: lea    r14,[rbx+0x68]
    0x226b0d8: mov    rdi,r14
    0x226b0db: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0e0: lea    r15,[rbx+0x78]
    0x226b0e4: mov    rdi,r15
    0x226b0e7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0ec: lea    r12,[rbx+0x88]
    0x226b0f3: mov    rdi,r12
    0x226b0f6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0fb: lea    r13,[rbx+0x98]
    0x226b102: mov    rdi,r13
    0x226b105: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b10a: lea    rdi,[rbx+0xa8]
    0x226b111: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b116: lea    rdi,[rbx+0xc0]
    0x226b11d: call   1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x226b122: add    rbx,0xd8
    0x226b129: mov    rdi,rbx
    0x226b12c: add    rsp,0x28
    0x226b130: pop    rbx
    0x226b131: pop    r12
    0x226b133: pop    r13
    0x226b135: pop    r14
    0x226b137: pop    r15
    0x226b139: pop    rbp
    0x226b13a: jmp    1eb6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::DefinitionReferenceCollection()@plt>
    0x226b13f: mov    QWORD PTR [rsp],rax
    0x226b143: mov    rdi,r13
    0x226b146: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b14b: jmp    226b151
    0x226b14d: mov    QWORD PTR [rsp],rax
    0x226b151: mov    rdi,r12
    0x226b154: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b159: jmp    226b15f
    0x226b15b: mov    QWORD PTR [rsp],rax
    0x226b15f: mov    rdi,r15
    0x226b162: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b167: jmp    226b16d
    0x226b169: mov    QWORD PTR [rsp],rax
    0x226b16d: mov    rdi,r14
    0x226b170: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b175: jmp    226b17b
    0x226b177: mov    QWORD PTR [rsp],rax
    0x226b17b: mov    rdi,rbp
    0x226b17e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b183: mov    rdi,QWORD PTR [rsp+0x8]
    0x226b188: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b18d: mov    rdi,QWORD PTR [rsp+0x10]
    0x226b192: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b197: mov    rdi,QWORD PTR [rsp+0x18]
    0x226b19c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b1a1: mov    rdi,QWORD PTR [rsp+0x20]
    0x226b1a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b1ab: mov    rdi,rbx
    0x226b1ae: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b1b3: mov    rdi,QWORD PTR [rsp]
    0x226b1b7: call   1f76d40 <_Unwind_Resume@plt>
    0x226b1bc: mov    QWORD PTR [rsp],rax
    0x226b1c0: jmp    226b183
    0x226b1c2: mov    QWORD PTR [rsp],rax
    0x226b1c6: jmp    226b18d
    0x226b1c8: mov    QWORD PTR [rsp],rax
    0x226b1cc: jmp    226b197
    0x226b1ce: mov    QWORD PTR [rsp],rax
    0x226b1d2: jmp    226b1a1
    0x226b1d4: mov    QWORD PTR [rsp],rax
    0x226b1d8: jmp    226b1ab
    */
    xp2::unimplemented(0x226b060);
}

// XP2 pending 0x226b1e0
void Resolution::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226b1e0: mov    DWORD PTR [rdi+0x10],esi
    0x226b1e3: ret
    */
    xp2::unimplemented(0x226b1e0);
}

// XP2 pending 0x226b1f0
void Resolution::SetIsInjectionOnly(bool injectionOnly) {
    /* XP2 assembly
    0x226b1f0: mov    al,BYTE PTR [rdi+0xb8]
    0x226b1f6: and    al,0xfe
    0x226b1f8: or     al,sil
    0x226b1fb: mov    BYTE PTR [rdi+0xb8],al
    0x226b201: ret
    */
    xp2::unimplemented(0x226b1f0);
}

// XP2 pending 0x227f9e0
// XP2 pending 0x227fa80
Resolution::~Resolution() {
    /* XP2 assembly
    0x227f9e0: push   rbx
    0x227f9e1: mov    rbx,rdi
    0x227f9e4: mov    rax,QWORD PTR [rip+0x189c0dd]        # 3b1bac8 <vtable for GameCore::Definition::Resolution+0xf4aa0>
    0x227f9eb: add    rax,0x10
    0x227f9ef: mov    QWORD PTR [rbx],rax
    0x227f9f2: lea    rdi,[rbx+0xd8]
    0x227f9f9: call   1e262b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::~DefinitionReferenceCollection()@plt>
    0x227f9fe: lea    rdi,[rbx+0xc0]
    0x227fa05: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x227fa0a: lea    rdi,[rbx+0xa8]
    0x227fa11: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa16: lea    rdi,[rbx+0x98]
    0x227fa1d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa22: lea    rdi,[rbx+0x88]
    0x227fa29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa2e: lea    rdi,[rbx+0x78]
    0x227fa32: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa37: lea    rdi,[rbx+0x68]
    0x227fa3b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa40: lea    rdi,[rbx+0x58]
    0x227fa44: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa49: lea    rdi,[rbx+0x48]
    0x227fa4d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa52: lea    rdi,[rbx+0x40]
    0x227fa56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa5b: lea    rdi,[rbx+0x38]
    0x227fa5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa64: lea    rdi,[rbx+0x30]
    0x227fa68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa6d: mov    rdi,rbx
    0x227fa70: pop    rbx
    0x227fa71: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fa80: push   rbx
    0x227fa81: mov    rbx,rdi
    0x227fa84: call   1e5e110 <GameCore::Definition::Resolution::~Resolution()@plt>
    0x227fa89: mov    rdi,rbx
    0x227fa8c: pop    rbx
    0x227fa8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227f9e0);
}

// XP2 pending 0x22fc1a0
void Resolution::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fc1a0: mov    DWORD PTR [rdi+0x14],esi
    0x22fc1a3: ret
    */
    xp2::unimplemented(0x22fc1a0);
}

// XP2 pending 0x231dcf0
void Resolution::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dcf0: push   r14
    0x231dcf2: push   rbx
    0x231dcf3: push   rax
    0x231dcf4: mov    r14,rsi
    0x231dcf7: mov    rbx,rdi
    0x231dcfa: call   1e223a0 <GameCore::Definition::Resolution::GetTypeName() const@plt>
    0x231dcff: mov    rdi,rbx
    0x231dd02: mov    rsi,r14
    0x231dd05: mov    rdx,rax
    0x231dd08: add    rsp,0x8
    0x231dd0c: pop    rbx
    0x231dd0d: pop    r14
    0x231dd0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231dcf0);
}

// XP2 pending 0x231f4e0
void Resolution::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x231f4e0: add    rdi,0xc0
    0x231f4e7: jmp    1e7c4f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    xp2::unimplemented(0x231f4e0);
}

// XP2 pending 0x231f7d0
void Resolution::SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    /* XP2 assembly
    0x231f7d0: add    rdi,0xd8
    0x231f7d7: jmp    1eaf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    */
    xp2::unimplemented(0x231f7d0);
}

// XP2 pending 0x280cd30
uint32_t Resolution::GetResolutionTypeHash() const {
    /* XP2 assembly
    0x280cd30: mov    eax,DWORD PTR [rdi+0x18]
    0x280cd33: ret
    */
    xp2::unimplemented(0x280cd30);
}

// XP2 pending 0x280cd60
const char * Resolution::GetEffect1Description() const {
    /* XP2 assembly
    0x280cd60: push   rbx
    0x280cd61: mov    rbx,rdi
    0x280cd64: add    rbx,0x78
    0x280cd68: mov    rdi,rbx
    0x280cd6b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x280cd70: test   al,al
    0x280cd72: je     280cd85
    0x280cd74: mov    rdi,rbx
    0x280cd77: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x280cd7c: mov    rdi,rax
    0x280cd7f: pop    rbx
    0x280cd80: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280cd85: xor    eax,eax
    0x280cd87: pop    rbx
    0x280cd88: ret
    */
    xp2::unimplemented(0x280cd60);
}

// XP2 pending 0x280cd90
const char * Resolution::GetEffect2Description() const {
    /* XP2 assembly
    0x280cd90: push   rbx
    0x280cd91: mov    rbx,rdi
    0x280cd94: add    rbx,0x88
    0x280cd9b: mov    rdi,rbx
    0x280cd9e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x280cda3: test   al,al
    0x280cda5: je     280cdb8
    0x280cda7: mov    rdi,rbx
    0x280cdaa: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x280cdaf: mov    rdi,rax
    0x280cdb2: pop    rbx
    0x280cdb3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280cdb8: xor    eax,eax
    0x280cdba: pop    rbx
    0x280cdbb: ret
    */
    xp2::unimplemented(0x280cd90);
}

// XP2 pending 0x295e110
const char * Resolution::GetName() const {
    /* XP2 assembly
    0x295e110: add    rdi,0x30
    0x295e114: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295e110);
}

} // namespace xp2::GameCore::Definition
