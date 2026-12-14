#include "GameCore/Definition/unit.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221af40
void Unit::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x221af40: push   r14
    0x221af42: push   rbx
    0x221af43: push   rax
    0x221af44: mov    rbx,rdi
    0x221af47: test   rsi,rsi
    0x221af4a: je     221af79
    0x221af4c: mov    r14,rsp
    0x221af4f: mov    rdi,r14
    0x221af52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221af57: add    rbx,0xb8
    0x221af5e: mov    rdi,rbx
    0x221af61: mov    rsi,r14
    0x221af64: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221af69: mov    rdi,rsp
    0x221af6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221af71: add    rsp,0x8
    0x221af75: pop    rbx
    0x221af76: pop    r14
    0x221af78: ret
    0x221af79: add    rbx,0xb8
    0x221af80: mov    rdi,rbx
    0x221af83: add    rsp,0x8
    0x221af87: pop    rbx
    0x221af88: pop    r14
    0x221af8a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221af8f: mov    rbx,rax
    0x221af92: mov    rdi,rsp
    0x221af95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221af9a: mov    rdi,rbx
    0x221af9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221af40);
}

// XP2 pending 0x221afb0
void Unit::SetCostProgressionModel(const char * costProgressionModel) {
    /* XP2 assembly
    0x221afb0: push   r14
    0x221afb2: push   rbx
    0x221afb3: push   rax
    0x221afb4: mov    rbx,rsi
    0x221afb7: mov    r14,rdi
    0x221afba: lea    rdi,[r14+0x90]
    0x221afc1: test   rbx,rbx
    0x221afc4: je     221afd8
    0x221afc6: mov    rsi,rbx
    0x221afc9: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221afce: mov    rdi,rbx
    0x221afd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221afd6: jmp    221afdf
    0x221afd8: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221afdd: xor    eax,eax
    0x221afdf: mov    DWORD PTR [r14+0x18],eax
    0x221afe3: add    rsp,0x8
    0x221afe7: pop    rbx
    0x221afe8: pop    r14
    0x221afea: ret
    */
    ::xp2::unimplemented(0x221afb0);
}

// XP2 pending 0x221aff0
void Unit::SetDescription(const char * description) {
    /* XP2 assembly
    0x221aff0: push   r14
    0x221aff2: push   rbx
    0x221aff3: push   rax
    0x221aff4: mov    rbx,rdi
    0x221aff7: test   rsi,rsi
    0x221affa: je     221b029
    0x221affc: mov    r14,rsp
    0x221afff: mov    rdi,r14
    0x221b002: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b007: add    rbx,0xc8
    0x221b00e: mov    rdi,rbx
    0x221b011: mov    rsi,r14
    0x221b014: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b019: mov    rdi,rsp
    0x221b01c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b021: add    rsp,0x8
    0x221b025: pop    rbx
    0x221b026: pop    r14
    0x221b028: ret
    0x221b029: add    rbx,0xc8
    0x221b030: mov    rdi,rbx
    0x221b033: add    rsp,0x8
    0x221b037: pop    rbx
    0x221b038: pop    r14
    0x221b03a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b03f: mov    rbx,rax
    0x221b042: mov    rdi,rsp
    0x221b045: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b04a: mov    rdi,rbx
    0x221b04d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221aff0);
}

// XP2 pending 0x221b060
void Unit::SetDomain(const char * domain) {
    /* XP2 assembly
    0x221b060: push   r14
    0x221b062: push   rbx
    0x221b063: push   rax
    0x221b064: mov    rbx,rsi
    0x221b067: mov    r14,rdi
    0x221b06a: lea    rdi,[r14+0x98]
    0x221b071: test   rbx,rbx
    0x221b074: je     221b088
    0x221b076: mov    rsi,rbx
    0x221b079: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b07e: mov    rdi,rbx
    0x221b081: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b086: jmp    221b08f
    0x221b088: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b08d: xor    eax,eax
    0x221b08f: mov    DWORD PTR [r14+0x1c],eax
    0x221b093: add    rsp,0x8
    0x221b097: pop    rbx
    0x221b098: pop    r14
    0x221b09a: ret
    */
    ::xp2::unimplemented(0x221b060);
}

// XP2 pending 0x221b0a0
void Unit::SetFlavor(const char * flavor) {
    /* XP2 assembly
    0x221b0a0: push   r14
    0x221b0a2: push   rbx
    0x221b0a3: push   rax
    0x221b0a4: mov    rbx,rdi
    0x221b0a7: test   rsi,rsi
    0x221b0aa: je     221b0d9
    0x221b0ac: mov    r14,rsp
    0x221b0af: mov    rdi,r14
    0x221b0b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b0b7: add    rbx,0xd8
    0x221b0be: mov    rdi,rbx
    0x221b0c1: mov    rsi,r14
    0x221b0c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b0c9: mov    rdi,rsp
    0x221b0cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b0d1: add    rsp,0x8
    0x221b0d5: pop    rbx
    0x221b0d6: pop    r14
    0x221b0d8: ret
    0x221b0d9: add    rbx,0xd8
    0x221b0e0: mov    rdi,rbx
    0x221b0e3: add    rsp,0x8
    0x221b0e7: pop    rbx
    0x221b0e8: pop    r14
    0x221b0ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b0ef: mov    rbx,rax
    0x221b0f2: mov    rdi,rsp
    0x221b0f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b0fa: mov    rdi,rbx
    0x221b0fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b0a0);
}

// XP2 pending 0x221b110
void Unit::SetFormationClass(const char * formationClass) {
    /* XP2 assembly
    0x221b110: push   r14
    0x221b112: push   rbx
    0x221b113: push   rax
    0x221b114: mov    rbx,rsi
    0x221b117: mov    r14,rdi
    0x221b11a: lea    rdi,[r14+0xa0]
    0x221b121: test   rbx,rbx
    0x221b124: je     221b138
    0x221b126: mov    rsi,rbx
    0x221b129: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b12e: mov    rdi,rbx
    0x221b131: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b136: jmp    221b13f
    0x221b138: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b13d: xor    eax,eax
    0x221b13f: mov    DWORD PTR [r14+0x20],eax
    0x221b143: add    rsp,0x8
    0x221b147: pop    rbx
    0x221b148: pop    r14
    0x221b14a: ret
    */
    ::xp2::unimplemented(0x221b110);
}

// XP2 pending 0x221b150
void Unit::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x221b150: push   r14
    0x221b152: push   rbx
    0x221b153: push   rax
    0x221b154: mov    rbx,rdi
    0x221b157: test   rsi,rsi
    0x221b15a: je     221b189
    0x221b15c: mov    r14,rsp
    0x221b15f: mov    rdi,r14
    0x221b162: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b167: add    rbx,0xe8
    0x221b16e: mov    rdi,rbx
    0x221b171: mov    rsi,r14
    0x221b174: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b179: mov    rdi,rsp
    0x221b17c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b181: add    rsp,0x8
    0x221b185: pop    rbx
    0x221b186: pop    r14
    0x221b188: ret
    0x221b189: add    rbx,0xe8
    0x221b190: mov    rdi,rbx
    0x221b193: add    rsp,0x8
    0x221b197: pop    rbx
    0x221b198: pop    r14
    0x221b19a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b19f: mov    rbx,rax
    0x221b1a2: mov    rdi,rsp
    0x221b1a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b1aa: mov    rdi,rbx
    0x221b1ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b150);
}

// XP2 pending 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    /* XP2 assembly
    0x221b1c0: push   r14
    0x221b1c2: push   rbx
    0x221b1c3: push   rax
    0x221b1c4: mov    rbx,rdi
    0x221b1c7: test   rsi,rsi
    0x221b1ca: je     221b1f9
    0x221b1cc: mov    r14,rsp
    0x221b1cf: mov    rdi,r14
    0x221b1d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b1d7: add    rbx,0xf8
    0x221b1de: mov    rdi,rbx
    0x221b1e1: mov    rsi,r14
    0x221b1e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b1e9: mov    rdi,rsp
    0x221b1ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b1f1: add    rsp,0x8
    0x221b1f5: pop    rbx
    0x221b1f6: pop    r14
    0x221b1f8: ret
    0x221b1f9: add    rbx,0xf8
    0x221b200: mov    rdi,rbx
    0x221b203: add    rsp,0x8
    0x221b207: pop    rbx
    0x221b208: pop    r14
    0x221b20a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b20f: mov    rbx,rax
    0x221b212: mov    rdi,rsp
    0x221b215: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b21a: mov    rdi,rbx
    0x221b21d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b1c0);
}

// XP2 pending 0x221b230
void Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    /* XP2 assembly
    0x221b230: push   r14
    0x221b232: push   rbx
    0x221b233: push   rax
    0x221b234: mov    rbx,rdi
    0x221b237: test   rsi,rsi
    0x221b23a: je     221b269
    0x221b23c: mov    r14,rsp
    0x221b23f: mov    rdi,r14
    0x221b242: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b247: add    rbx,0x108
    0x221b24e: mov    rdi,rbx
    0x221b251: mov    rsi,r14
    0x221b254: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b259: mov    rdi,rsp
    0x221b25c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b261: add    rsp,0x8
    0x221b265: pop    rbx
    0x221b266: pop    r14
    0x221b268: ret
    0x221b269: add    rbx,0x108
    0x221b270: mov    rdi,rbx
    0x221b273: add    rsp,0x8
    0x221b277: pop    rbx
    0x221b278: pop    r14
    0x221b27a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b27f: mov    rbx,rax
    0x221b282: mov    rdi,rsp
    0x221b285: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b28a: mov    rdi,rbx
    0x221b28d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b230);
}

// XP2 pending 0x221b2a0
void Unit::SetName(const char * name) {
    /* XP2 assembly
    0x221b2a0: add    rdi,0xa8
    0x221b2a7: test   rsi,rsi
    0x221b2aa: je     221b2b1
    0x221b2ac: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b2b1: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x221b2a0);
}

// XP2 pending 0x221b2c0
void Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    /* XP2 assembly
    0x221b2c0: push   r14
    0x221b2c2: push   rbx
    0x221b2c3: push   rax
    0x221b2c4: mov    rbx,rdi
    0x221b2c7: test   rsi,rsi
    0x221b2ca: je     221b2f9
    0x221b2cc: mov    r14,rsp
    0x221b2cf: mov    rdi,r14
    0x221b2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b2d7: add    rbx,0x118
    0x221b2de: mov    rdi,rbx
    0x221b2e1: mov    rsi,r14
    0x221b2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b2e9: mov    rdi,rsp
    0x221b2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b2f1: add    rsp,0x8
    0x221b2f5: pop    rbx
    0x221b2f6: pop    r14
    0x221b2f8: ret
    0x221b2f9: add    rbx,0x118
    0x221b300: mov    rdi,rbx
    0x221b303: add    rsp,0x8
    0x221b307: pop    rbx
    0x221b308: pop    r14
    0x221b30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b30f: mov    rbx,rax
    0x221b312: mov    rdi,rsp
    0x221b315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b31a: mov    rdi,rbx
    0x221b31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b2c0);
}

// XP2 pending 0x221b330
void Unit::SetObsoleteTech(const char * obsoleteTech) {
    /* XP2 assembly
    0x221b330: push   r14
    0x221b332: push   rbx
    0x221b333: push   rax
    0x221b334: mov    rbx,rdi
    0x221b337: test   rsi,rsi
    0x221b33a: je     221b369
    0x221b33c: mov    r14,rsp
    0x221b33f: mov    rdi,r14
    0x221b342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b347: add    rbx,0x128
    0x221b34e: mov    rdi,rbx
    0x221b351: mov    rsi,r14
    0x221b354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b359: mov    rdi,rsp
    0x221b35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b361: add    rsp,0x8
    0x221b365: pop    rbx
    0x221b366: pop    r14
    0x221b368: ret
    0x221b369: add    rbx,0x128
    0x221b370: mov    rdi,rbx
    0x221b373: add    rsp,0x8
    0x221b377: pop    rbx
    0x221b378: pop    r14
    0x221b37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b37f: mov    rbx,rax
    0x221b382: mov    rdi,rsp
    0x221b385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b38a: mov    rdi,rbx
    0x221b38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b330);
}

// XP2 pending 0x221b3a0
void Unit::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x221b3a0: push   r14
    0x221b3a2: push   rbx
    0x221b3a3: push   rax
    0x221b3a4: mov    rbx,rdi
    0x221b3a7: test   rsi,rsi
    0x221b3aa: je     221b3d9
    0x221b3ac: mov    r14,rsp
    0x221b3af: mov    rdi,r14
    0x221b3b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b3b7: add    rbx,0x138
    0x221b3be: mov    rdi,rbx
    0x221b3c1: mov    rsi,r14
    0x221b3c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b3c9: mov    rdi,rsp
    0x221b3cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b3d1: add    rsp,0x8
    0x221b3d5: pop    rbx
    0x221b3d6: pop    r14
    0x221b3d8: ret
    0x221b3d9: add    rbx,0x138
    0x221b3e0: mov    rdi,rbx
    0x221b3e3: add    rsp,0x8
    0x221b3e7: pop    rbx
    0x221b3e8: pop    r14
    0x221b3ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b3ef: mov    rbx,rax
    0x221b3f2: mov    rdi,rsp
    0x221b3f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b3fa: mov    rdi,rbx
    0x221b3fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b3a0);
}

// XP2 pending 0x221b410
void Unit::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x221b410: push   r14
    0x221b412: push   rbx
    0x221b413: push   rax
    0x221b414: mov    rbx,rdi
    0x221b417: test   rsi,rsi
    0x221b41a: je     221b449
    0x221b41c: mov    r14,rsp
    0x221b41f: mov    rdi,r14
    0x221b422: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b427: add    rbx,0x148
    0x221b42e: mov    rdi,rbx
    0x221b431: mov    rsi,r14
    0x221b434: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b439: mov    rdi,rsp
    0x221b43c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b441: add    rsp,0x8
    0x221b445: pop    rbx
    0x221b446: pop    r14
    0x221b448: ret
    0x221b449: add    rbx,0x148
    0x221b450: mov    rdi,rbx
    0x221b453: add    rsp,0x8
    0x221b457: pop    rbx
    0x221b458: pop    r14
    0x221b45a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b45f: mov    rbx,rax
    0x221b462: mov    rdi,rsp
    0x221b465: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b46a: mov    rdi,rbx
    0x221b46d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b410);
}

// XP2 pending 0x221b480
void Unit::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x221b480: push   r14
    0x221b482: push   rbx
    0x221b483: push   rax
    0x221b484: mov    rbx,rdi
    0x221b487: test   rsi,rsi
    0x221b48a: je     221b4b9
    0x221b48c: mov    r14,rsp
    0x221b48f: mov    rdi,r14
    0x221b492: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b497: add    rbx,0x158
    0x221b49e: mov    rdi,rbx
    0x221b4a1: mov    rsi,r14
    0x221b4a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b4a9: mov    rdi,rsp
    0x221b4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b4b1: add    rsp,0x8
    0x221b4b5: pop    rbx
    0x221b4b6: pop    r14
    0x221b4b8: ret
    0x221b4b9: add    rbx,0x158
    0x221b4c0: mov    rdi,rbx
    0x221b4c3: add    rsp,0x8
    0x221b4c7: pop    rbx
    0x221b4c8: pop    r14
    0x221b4ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b4cf: mov    rbx,rax
    0x221b4d2: mov    rdi,rsp
    0x221b4d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b4da: mov    rdi,rbx
    0x221b4dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b480);
}

// XP2 pending 0x221b4f0
void Unit::SetPromotionClass(const char * promotionClass) {
    /* XP2 assembly
    0x221b4f0: push   r15
    0x221b4f2: push   r14
    0x221b4f4: push   rbx
    0x221b4f5: sub    rsp,0x10
    0x221b4f9: mov    rbx,rsi
    0x221b4fc: mov    r14,rdi
    0x221b4ff: test   rbx,rbx
    0x221b502: je     221b537
    0x221b504: lea    r15,[rsp+0x8]
    0x221b509: mov    rdi,r15
    0x221b50c: mov    rsi,rbx
    0x221b50f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b514: lea    rdi,[r14+0x168]
    0x221b51b: mov    rsi,r15
    0x221b51e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b523: lea    rdi,[rsp+0x8]
    0x221b528: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b52d: mov    rdi,rbx
    0x221b530: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b535: jmp    221b545
    0x221b537: lea    rdi,[r14+0x168]
    0x221b53e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b543: xor    eax,eax
    0x221b545: mov    DWORD PTR [r14+0x28],eax
    0x221b549: add    rsp,0x10
    0x221b54d: pop    rbx
    0x221b54e: pop    r14
    0x221b550: pop    r15
    0x221b552: ret
    0x221b553: mov    rbx,rax
    0x221b556: lea    rdi,[rsp+0x8]
    0x221b55b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b560: mov    rdi,rbx
    0x221b563: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b4f0);
}

// XP2 pending 0x221b570
void Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x221b570: push   r14
    0x221b572: push   rbx
    0x221b573: push   rax
    0x221b574: mov    rbx,rdi
    0x221b577: test   rsi,rsi
    0x221b57a: je     221b5a9
    0x221b57c: mov    r14,rsp
    0x221b57f: mov    rdi,r14
    0x221b582: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b587: add    rbx,0x178
    0x221b58e: mov    rdi,rbx
    0x221b591: mov    rsi,r14
    0x221b594: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b599: mov    rdi,rsp
    0x221b59c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b5a1: add    rsp,0x8
    0x221b5a5: pop    rbx
    0x221b5a6: pop    r14
    0x221b5a8: ret
    0x221b5a9: add    rbx,0x178
    0x221b5b0: mov    rdi,rbx
    0x221b5b3: add    rsp,0x8
    0x221b5b7: pop    rbx
    0x221b5b8: pop    r14
    0x221b5ba: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b5bf: mov    rbx,rax
    0x221b5c2: mov    rdi,rsp
    0x221b5c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b5ca: mov    rdi,rbx
    0x221b5cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b570);
}

// XP2 pending 0x221b5e0
void Unit::SetPurchaseYield(const char * purchaseYield) {
    /* XP2 assembly
    0x221b5e0: push   r15
    0x221b5e2: push   r14
    0x221b5e4: push   rbx
    0x221b5e5: sub    rsp,0x10
    0x221b5e9: mov    rbx,rsi
    0x221b5ec: mov    r14,rdi
    0x221b5ef: test   rbx,rbx
    0x221b5f2: je     221b627
    0x221b5f4: lea    r15,[rsp+0x8]
    0x221b5f9: mov    rdi,r15
    0x221b5fc: mov    rsi,rbx
    0x221b5ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b604: lea    rdi,[r14+0x188]
    0x221b60b: mov    rsi,r15
    0x221b60e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b613: lea    rdi,[rsp+0x8]
    0x221b618: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b61d: mov    rdi,rbx
    0x221b620: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b625: jmp    221b635
    0x221b627: lea    rdi,[r14+0x188]
    0x221b62e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b633: xor    eax,eax
    0x221b635: mov    DWORD PTR [r14+0x2c],eax
    0x221b639: add    rsp,0x10
    0x221b63d: pop    rbx
    0x221b63e: pop    r14
    0x221b640: pop    r15
    0x221b642: ret
    0x221b643: mov    rbx,rax
    0x221b646: lea    rdi,[rsp+0x8]
    0x221b64b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b650: mov    rdi,rbx
    0x221b653: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b5e0);
}

// XP2 pending 0x221b660
void Unit::SetStrategicResource(const char * strategicResource) {
    /* XP2 assembly
    0x221b660: push   r14
    0x221b662: push   rbx
    0x221b663: push   rax
    0x221b664: mov    rbx,rdi
    0x221b667: test   rsi,rsi
    0x221b66a: je     221b699
    0x221b66c: mov    r14,rsp
    0x221b66f: mov    rdi,r14
    0x221b672: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b677: add    rbx,0x198
    0x221b67e: mov    rdi,rbx
    0x221b681: mov    rsi,r14
    0x221b684: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b689: mov    rdi,rsp
    0x221b68c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b691: add    rsp,0x8
    0x221b695: pop    rbx
    0x221b696: pop    r14
    0x221b698: ret
    0x221b699: add    rbx,0x198
    0x221b6a0: mov    rdi,rbx
    0x221b6a3: add    rsp,0x8
    0x221b6a7: pop    rbx
    0x221b6a8: pop    r14
    0x221b6aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b6af: mov    rbx,rax
    0x221b6b2: mov    rdi,rsp
    0x221b6b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b6ba: mov    rdi,rbx
    0x221b6bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b660);
}

// XP2 pending 0x221b6d0
void Unit::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x221b6d0: push   r14
    0x221b6d2: push   rbx
    0x221b6d3: push   rax
    0x221b6d4: mov    rbx,rdi
    0x221b6d7: test   rsi,rsi
    0x221b6da: je     221b709
    0x221b6dc: mov    r14,rsp
    0x221b6df: mov    rdi,r14
    0x221b6e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221b6e7: add    rbx,0x1a8
    0x221b6ee: mov    rdi,rbx
    0x221b6f1: mov    rsi,r14
    0x221b6f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221b6f9: mov    rdi,rsp
    0x221b6fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b701: add    rsp,0x8
    0x221b705: pop    rbx
    0x221b706: pop    r14
    0x221b708: ret
    0x221b709: add    rbx,0x1a8
    0x221b710: mov    rdi,rbx
    0x221b713: add    rsp,0x8
    0x221b717: pop    rbx
    0x221b718: pop    r14
    0x221b71a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221b71f: mov    rbx,rax
    0x221b722: mov    rdi,rsp
    0x221b725: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221b72a: mov    rdi,rbx
    0x221b72d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221b6d0);
}

// XP2 pending 0x221b740
void Unit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221b740: push   r14
    0x221b742: push   rbx
    0x221b743: push   rax
    0x221b744: mov    rbx,rsi
    0x221b747: mov    r14,rdi
    0x221b74a: lea    rdi,[r14+0xb0]
    0x221b751: test   rbx,rbx
    0x221b754: je     221b768
    0x221b756: mov    rsi,rbx
    0x221b759: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221b75e: mov    rdi,rbx
    0x221b761: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221b766: jmp    221b76f
    0x221b768: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221b76d: xor    eax,eax
    0x221b76f: mov    DWORD PTR [r14+0x24],eax
    0x221b773: add    rsp,0x8
    0x221b777: pop    rbx
    0x221b778: pop    r14
    0x221b77a: ret
    */
    ::xp2::unimplemented(0x221b740);
}

// XP2 pending 0x2273330
void Unit::Construct() {
    /* XP2 assembly
    0x2273330: push   rbp
    0x2273331: push   r15
    0x2273333: push   r14
    0x2273335: push   r13
    0x2273337: push   r12
    0x2273339: push   rbx
    0x227333a: sub    rsp,0x88
    0x2273341: mov    rbx,rdi
    0x2273344: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2273349: mov    rax,QWORD PTR [rip+0x189bb08]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x2273350: add    rax,0x10
    0x2273354: mov    QWORD PTR [rbx],rax
    0x2273357: mov    rdi,rbx
    0x227335a: sub    rdi,0xffffffffffffff80
    0x227335e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2273363: lea    rdi,[rbx+0x88]
    0x227336a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x227336f: lea    r14,[rbx+0x90]
    0x2273376: mov    rdi,r14
    0x2273379: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227337e: lea    rbp,[rbx+0x98]
    0x2273385: mov    rdi,rbp
    0x2273388: mov    QWORD PTR [rsp+0x80],r14
    0x2273390: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2273395: lea    r15,[rbx+0xa0]
    0x227339c: mov    rdi,r15
    0x227339f: mov    QWORD PTR [rsp+0x78],rbp
    0x22733a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733a9: lea    r12,[rbx+0xa8]
    0x22733b0: mov    rdi,r12
    0x22733b3: mov    QWORD PTR [rsp+0x70],r15
    0x22733b8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733bd: lea    r13,[rbx+0xb0]
    0x22733c4: mov    rdi,r13
    0x22733c7: mov    QWORD PTR [rsp+0x68],r12
    0x22733cc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22733d1: lea    rdi,[rbx+0xb8]
    0x22733d8: mov    QWORD PTR [rsp+0x58],rdi
    0x22733dd: mov    QWORD PTR [rsp+0x60],r13
    0x22733e2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733e7: lea    rdi,[rbx+0xc8]
    0x22733ee: mov    QWORD PTR [rsp+0x50],rdi
    0x22733f3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22733f8: lea    rdi,[rbx+0xd8]
    0x22733ff: mov    QWORD PTR [rsp+0x48],rdi
    0x2273404: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273409: lea    rdi,[rbx+0xe8]
    0x2273410: mov    QWORD PTR [rsp+0x40],rdi
    0x2273415: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227341a: lea    rdi,[rbx+0xf8]
    0x2273421: mov    QWORD PTR [rsp+0x38],rdi
    0x2273426: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227342b: lea    rdi,[rbx+0x108]
    0x2273432: mov    QWORD PTR [rsp+0x30],rdi
    0x2273437: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227343c: lea    rdi,[rbx+0x118]
    0x2273443: mov    QWORD PTR [rsp+0x28],rdi
    0x2273448: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227344d: lea    rdi,[rbx+0x128]
    0x2273454: mov    QWORD PTR [rsp+0x20],rdi
    0x2273459: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227345e: lea    rdi,[rbx+0x138]
    0x2273465: mov    QWORD PTR [rsp+0x18],rdi
    0x227346a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227346f: lea    rbp,[rbx+0x148]
    0x2273476: mov    rdi,rbp
    0x2273479: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227347e: lea    r14,[rbx+0x158]
    0x2273485: mov    rdi,r14
    0x2273488: mov    QWORD PTR [rsp+0x10],rbp
    0x227348d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2273492: lea    r15,[rbx+0x168]
    0x2273499: mov    rdi,r15
    0x227349c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734a1: lea    r12,[rbx+0x178]
    0x22734a8: mov    rdi,r12
    0x22734ab: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734b0: lea    r13,[rbx+0x188]
    0x22734b7: mov    rdi,r13
    0x22734ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734bf: lea    rbp,[rbx+0x198]
    0x22734c6: mov    rdi,rbp
    0x22734c9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734ce: lea    rdi,[rbx+0x1a8]
    0x22734d5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22734da: lea    rdi,[rbx+0x1c0]
    0x22734e1: call   1e0d850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::DefinitionReferenceCollection()@plt>
    0x22734e6: lea    rdi,[rbx+0x1d8]
    0x22734ed: call   1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x22734f2: lea    rdi,[rbx+0x1f0]
    0x22734f9: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x22734fe: lea    rdi,[rbx+0x208]
    0x2273505: call   1e5e9a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::DefinitionReferenceCollection()@plt>
    0x227350a: lea    rdi,[rbx+0x220]
    0x2273511: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2273516: lea    rdi,[rbx+0x258]
    0x227351d: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2273522: lea    rdi,[rbx+0x298]
    0x2273529: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227352e: lea    rdi,[rbx+0x2b0]
    0x2273535: call   1f930b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::DefinitionReferenceCollection()@plt>
    0x227353a: add    rbx,0x2d8
    0x2273541: mov    rdi,rbx
    0x2273544: add    rsp,0x88
    0x227354b: pop    rbx
    0x227354c: pop    r12
    0x227354e: pop    r13
    0x2273550: pop    r14
    0x2273552: pop    r15
    0x2273554: pop    rbp
    0x2273555: jmp    1f308b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::DefinitionReferenceCollection()@plt>
    0x227355a: mov    QWORD PTR [rsp+0x8],rax
    0x227355f: mov    rdi,rbp
    0x2273562: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273567: jmp    227356e
    0x2273569: mov    QWORD PTR [rsp+0x8],rax
    0x227356e: mov    rdi,r13
    0x2273571: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273576: jmp    227357d
    0x2273578: mov    QWORD PTR [rsp+0x8],rax
    0x227357d: mov    rdi,r12
    0x2273580: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273585: jmp    227358c
    0x2273587: mov    QWORD PTR [rsp+0x8],rax
    0x227358c: mov    rdi,r15
    0x227358f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273594: jmp    227359b
    0x2273596: mov    QWORD PTR [rsp+0x8],rax
    0x227359b: mov    rdi,r14
    0x227359e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735a3: mov    rdi,QWORD PTR [rsp+0x10]
    0x22735a8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735ad: mov    rdi,QWORD PTR [rsp+0x18]
    0x22735b2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735b7: mov    rdi,QWORD PTR [rsp+0x20]
    0x22735bc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735c1: mov    rdi,QWORD PTR [rsp+0x28]
    0x22735c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735cb: mov    rdi,QWORD PTR [rsp+0x30]
    0x22735d0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735d5: mov    rdi,QWORD PTR [rsp+0x38]
    0x22735da: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735df: mov    rdi,QWORD PTR [rsp+0x40]
    0x22735e4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735e9: mov    rdi,QWORD PTR [rsp+0x48]
    0x22735ee: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735f3: mov    rdi,QWORD PTR [rsp+0x50]
    0x22735f8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22735fd: mov    rdi,QWORD PTR [rsp+0x58]
    0x2273602: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2273607: mov    rdi,QWORD PTR [rsp+0x60]
    0x227360c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273611: mov    rdi,QWORD PTR [rsp+0x68]
    0x2273616: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227361b: mov    rdi,QWORD PTR [rsp+0x70]
    0x2273620: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2273625: mov    rdi,QWORD PTR [rsp+0x78]
    0x227362a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227362f: mov    rdi,QWORD PTR [rsp+0x80]
    0x2273637: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227363c: mov    rdi,rbx
    0x227363f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2273644: mov    rdi,QWORD PTR [rsp+0x8]
    0x2273649: call   1f76d40 <_Unwind_Resume@plt>
    0x227364e: mov    QWORD PTR [rsp+0x8],rax
    0x2273653: jmp    22735a3
    0x2273658: mov    QWORD PTR [rsp+0x8],rax
    0x227365d: jmp    22735ad
    0x2273662: mov    QWORD PTR [rsp+0x8],rax
    0x2273667: jmp    22735b7
    0x227366c: mov    QWORD PTR [rsp+0x8],rax
    0x2273671: jmp    22735c1
    0x2273676: mov    QWORD PTR [rsp+0x8],rax
    0x227367b: jmp    22735cb
    0x2273680: mov    QWORD PTR [rsp+0x8],rax
    0x2273685: jmp    22735d5
    0x227368a: mov    QWORD PTR [rsp+0x8],rax
    0x227368f: jmp    22735df
    0x2273694: mov    QWORD PTR [rsp+0x8],rax
    0x2273699: jmp    22735e9
    0x227369e: mov    QWORD PTR [rsp+0x8],rax
    0x22736a3: jmp    22735f3
    0x22736a8: mov    QWORD PTR [rsp+0x8],rax
    0x22736ad: jmp    22735fd
    0x22736b2: mov    QWORD PTR [rsp+0x8],rax
    0x22736b7: jmp    2273607
    0x22736bc: mov    QWORD PTR [rsp+0x8],rax
    0x22736c1: jmp    2273611
    0x22736c6: mov    QWORD PTR [rsp+0x8],rax
    0x22736cb: jmp    227361b
    0x22736d0: mov    QWORD PTR [rsp+0x8],rax
    0x22736d5: jmp    2273625
    0x22736da: mov    QWORD PTR [rsp+0x8],rax
    0x22736df: jmp    227362f
    0x22736e4: mov    QWORD PTR [rsp+0x8],rax
    0x22736e9: jmp    227363c
    */
    ::xp2::unimplemented(0x2273330);
}

// XP2 pending 0x22811d0
// XP2 pending 0x2281360
void Unit::Destruct() {
    /* XP2 assembly
    0x22811d0: push   rbx
    0x22811d1: mov    rbx,rdi
    0x22811d4: mov    rax,QWORD PTR [rip+0x188dc7d]        # 3b0ee58 <vtable for GameCore::Definition::Unit+0xe7070>
    0x22811db: add    rax,0x10
    0x22811df: mov    QWORD PTR [rbx],rax
    0x22811e2: lea    rdi,[rbx+0x2d8]
    0x22811e9: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x22811ee: lea    rdi,[rbx+0x2b0]
    0x22811f5: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x22811fa: lea    rdi,[rbx+0x298]
    0x2281201: call   1e86e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::~DefinitionReferenceCollection()@plt>
    0x2281206: lea    rdi,[rbx+0x258]
    0x228120d: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2281212: lea    rdi,[rbx+0x220]
    0x2281219: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x228121e: lea    rdi,[rbx+0x208]
    0x2281225: call   1f33ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::~DefinitionReferenceCollection()@plt>
    0x228122a: lea    rdi,[rbx+0x1f0]
    0x2281231: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x2281236: lea    rdi,[rbx+0x1d8]
    0x228123d: call   1ea0240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::~DefinitionReferenceCollection()@plt>
    0x2281242: lea    rdi,[rbx+0x1c0]
    0x2281249: call   1e3eca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::~DefinitionReferenceCollection()@plt>
    0x228124e: lea    rdi,[rbx+0x1a8]
    0x2281255: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228125a: lea    rdi,[rbx+0x198]
    0x2281261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281266: lea    rdi,[rbx+0x188]
    0x228126d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281272: lea    rdi,[rbx+0x178]
    0x2281279: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228127e: lea    rdi,[rbx+0x168]
    0x2281285: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228128a: lea    rdi,[rbx+0x158]
    0x2281291: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281296: lea    rdi,[rbx+0x148]
    0x228129d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812a2: lea    rdi,[rbx+0x138]
    0x22812a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ae: lea    rdi,[rbx+0x128]
    0x22812b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ba: lea    rdi,[rbx+0x118]
    0x22812c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812c6: lea    rdi,[rbx+0x108]
    0x22812cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812d2: lea    rdi,[rbx+0xf8]
    0x22812d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812de: lea    rdi,[rbx+0xe8]
    0x22812e5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812ea: lea    rdi,[rbx+0xd8]
    0x22812f1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22812f6: lea    rdi,[rbx+0xc8]
    0x22812fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281302: lea    rdi,[rbx+0xb8]
    0x2281309: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228130e: lea    rdi,[rbx+0xb0]
    0x2281315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228131a: lea    rdi,[rbx+0xa8]
    0x2281321: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281326: lea    rdi,[rbx+0xa0]
    0x228132d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281332: lea    rdi,[rbx+0x98]
    0x2281339: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228133e: lea    rdi,[rbx+0x90]
    0x2281345: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228134a: mov    rdi,rbx
    0x228134d: pop    rbx
    0x228134e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281360: push   rbx
    0x2281361: mov    rbx,rdi
    0x2281364: call   1e9d1f0 <GameCore::Definition::Unit::~Unit()@plt>
    0x2281369: mov    rdi,rbx
    0x228136c: pop    rbx
    0x228136d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22811d0);
}

// XP2 pending 0x231eca0
void Unit::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231eca0: push   r14
    0x231eca2: push   rbx
    0x231eca3: push   rax
    0x231eca4: mov    r14,rsi
    0x231eca7: mov    rbx,rdi
    0x231ecaa: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x231ecaf: mov    rdi,rbx
    0x231ecb2: mov    rsi,r14
    0x231ecb5: mov    rdx,rax
    0x231ecb8: add    rsp,0x8
    0x231ecbc: pop    rbx
    0x231ecbd: pop    r14
    0x231ecbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231eca0);
}

// XP2 pending 0x29c75d0
const char * Unit::GetTraitType() const {
    /* XP2 assembly
    0x29c75d0: push   rbx
    0x29c75d1: mov    rbx,rdi
    0x29c75d4: add    rbx,0x1a8
    0x29c75db: mov    rdi,rbx
    0x29c75de: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29c75e3: test   al,al
    0x29c75e5: je     29c75f8
    0x29c75e7: mov    rdi,rbx
    0x29c75ea: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29c75ef: mov    rdi,rax
    0x29c75f2: pop    rbx
    0x29c75f3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29c75f8: xor    eax,eax
    0x29c75fa: pop    rbx
    0x29c75fb: ret
    */
    ::xp2::unimplemented(0x29c75d0);
}

} // namespace GameCore::Definition
