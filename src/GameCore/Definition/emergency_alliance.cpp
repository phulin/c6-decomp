#include "GameCore/Definition/emergency_alliance.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
    /* XP2 assembly
    0x21f5d50: push   r14
    0x21f5d52: push   rbx
    0x21f5d53: push   rax
    0x21f5d54: mov    rbx,rsi
    0x21f5d57: mov    r14,rdi
    0x21f5d5a: lea    rdi,[r14+0x38]
    0x21f5d5e: test   rbx,rbx
    0x21f5d61: je     21f5d75
    0x21f5d63: mov    rsi,rbx
    0x21f5d66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5d6b: mov    rdi,rbx
    0x21f5d6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5d73: jmp    21f5d7c
    0x21f5d75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5d7a: xor    eax,eax
    0x21f5d7c: mov    DWORD PTR [r14+0x18],eax
    0x21f5d80: add    rsp,0x8
    0x21f5d84: pop    rbx
    0x21f5d85: pop    r14
    0x21f5d87: ret
    */
    ::xp2::unimplemented(0x21f5d50);
}

// XP2 pending 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f5d90: push   r14
    0x21f5d92: push   rbx
    0x21f5d93: push   rax
    0x21f5d94: mov    rbx,rsi
    0x21f5d97: mov    r14,rdi
    0x21f5d9a: lea    rdi,[r14+0x40]
    0x21f5d9e: test   rbx,rbx
    0x21f5da1: je     21f5db5
    0x21f5da3: mov    rsi,rbx
    0x21f5da6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5dab: mov    rdi,rbx
    0x21f5dae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5db3: jmp    21f5dbc
    0x21f5db5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5dba: xor    eax,eax
    0x21f5dbc: mov    DWORD PTR [r14+0x1c],eax
    0x21f5dc0: add    rsp,0x8
    0x21f5dc4: pop    rbx
    0x21f5dc5: pop    r14
    0x21f5dc7: ret
    */
    ::xp2::unimplemented(0x21f5d90);
}

// XP2 pending 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char * goalText) {
    /* XP2 assembly
    0x21f5dd0: push   r14
    0x21f5dd2: push   rbx
    0x21f5dd3: push   rax
    0x21f5dd4: mov    rbx,rsi
    0x21f5dd7: mov    r14,rdi
    0x21f5dda: lea    rdi,[r14+0x48]
    0x21f5dde: test   rbx,rbx
    0x21f5de1: je     21f5df5
    0x21f5de3: mov    rsi,rbx
    0x21f5de6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5deb: mov    rdi,rbx
    0x21f5dee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5df3: jmp    21f5dfc
    0x21f5df5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5dfa: xor    eax,eax
    0x21f5dfc: mov    DWORD PTR [r14+0x20],eax
    0x21f5e00: add    rsp,0x8
    0x21f5e04: pop    rbx
    0x21f5e05: pop    r14
    0x21f5e07: ret
    */
    ::xp2::unimplemented(0x21f5dd0);
}

// XP2 pending 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
    /* XP2 assembly
    0x21f5e10: push   r14
    0x21f5e12: push   rbx
    0x21f5e13: push   rax
    0x21f5e14: mov    rbx,rsi
    0x21f5e17: mov    r14,rdi
    0x21f5e1a: lea    rdi,[r14+0x50]
    0x21f5e1e: test   rbx,rbx
    0x21f5e21: je     21f5e35
    0x21f5e23: mov    rsi,rbx
    0x21f5e26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5e2b: mov    rdi,rbx
    0x21f5e2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5e33: jmp    21f5e3c
    0x21f5e35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5e3a: xor    eax,eax
    0x21f5e3c: mov    DWORD PTR [r14+0x24],eax
    0x21f5e40: add    rsp,0x8
    0x21f5e44: pop    rbx
    0x21f5e45: pop    r14
    0x21f5e47: ret
    */
    ::xp2::unimplemented(0x21f5e10);
}

// XP2 pending 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
    /* XP2 assembly
    0x21f5e50: push   r14
    0x21f5e52: push   rbx
    0x21f5e53: push   rax
    0x21f5e54: mov    rbx,rdi
    0x21f5e57: test   rsi,rsi
    0x21f5e5a: je     21f5e86
    0x21f5e5c: mov    r14,rsp
    0x21f5e5f: mov    rdi,r14
    0x21f5e62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f5e67: add    rbx,0x68
    0x21f5e6b: mov    rdi,rbx
    0x21f5e6e: mov    rsi,r14
    0x21f5e71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f5e76: mov    rdi,rsp
    0x21f5e79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f5e7e: add    rsp,0x8
    0x21f5e82: pop    rbx
    0x21f5e83: pop    r14
    0x21f5e85: ret
    0x21f5e86: add    rbx,0x68
    0x21f5e8a: mov    rdi,rbx
    0x21f5e8d: add    rsp,0x8
    0x21f5e91: pop    rbx
    0x21f5e92: pop    r14
    0x21f5e94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f5e99: mov    rbx,rax
    0x21f5e9c: mov    rdi,rsp
    0x21f5e9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f5ea4: mov    rdi,rbx
    0x21f5ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f5e50);
}

// XP2 pending 0x21f5eb0
void EmergencyAlliance::SetName(const char * name) {
    /* XP2 assembly
    0x21f5eb0: add    rdi,0x58
    0x21f5eb4: test   rsi,rsi
    0x21f5eb7: je     21f5ebe
    0x21f5eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f5eb0);
}

// XP2 pending 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
    /* XP2 assembly
    0x21f5ed0: push   r14
    0x21f5ed2: push   rbx
    0x21f5ed3: push   rax
    0x21f5ed4: mov    rbx,rdi
    0x21f5ed7: test   rsi,rsi
    0x21f5eda: je     21f5f06
    0x21f5edc: mov    r14,rsp
    0x21f5edf: mov    rdi,r14
    0x21f5ee2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f5ee7: add    rbx,0x78
    0x21f5eeb: mov    rdi,rbx
    0x21f5eee: mov    rsi,r14
    0x21f5ef1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f5ef6: mov    rdi,rsp
    0x21f5ef9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f5efe: add    rsp,0x8
    0x21f5f02: pop    rbx
    0x21f5f03: pop    r14
    0x21f5f05: ret
    0x21f5f06: add    rbx,0x78
    0x21f5f0a: mov    rdi,rbx
    0x21f5f0d: add    rsp,0x8
    0x21f5f11: pop    rbx
    0x21f5f12: pop    r14
    0x21f5f14: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f5f19: mov    rbx,rax
    0x21f5f1c: mov    rdi,rsp
    0x21f5f1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f5f24: mov    rdi,rbx
    0x21f5f27: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f5ed0);
}

// XP2 pending 0x21f5f30
void EmergencyAlliance::SetTrigger(const char * trigger) {
    /* XP2 assembly
    0x21f5f30: push   r14
    0x21f5f32: push   rbx
    0x21f5f33: push   rax
    0x21f5f34: mov    rbx,rsi
    0x21f5f37: mov    r14,rdi
    0x21f5f3a: lea    rdi,[r14+0x60]
    0x21f5f3e: test   rbx,rbx
    0x21f5f41: je     21f5f55
    0x21f5f43: mov    rsi,rbx
    0x21f5f46: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5f4b: mov    rdi,rbx
    0x21f5f4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5f53: jmp    21f5f5c
    0x21f5f55: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f5f5a: xor    eax,eax
    0x21f5f5c: mov    DWORD PTR [r14+0x28],eax
    0x21f5f60: add    rsp,0x8
    0x21f5f64: pop    rbx
    0x21f5f65: pop    r14
    0x21f5f67: ret
    */
    ::xp2::unimplemented(0x21f5f30);
}

// XP2 pending 0x2230ed0
void EmergencyAlliance::Construct() {
    /* XP2 assembly
    0x2230ed0: push   rbp
    0x2230ed1: push   r15
    0x2230ed3: push   r14
    0x2230ed5: push   r13
    0x2230ed7: push   r12
    0x2230ed9: push   rbx
    0x2230eda: sub    rsp,0x18
    0x2230ede: mov    rbx,rdi
    0x2230ee1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230ee6: mov    rax,QWORD PTR [rip+0x18e917b]        # 3b1a068 <vtable for GameCore::Definition::EmergencyAlliance+0xf5600>
    0x2230eed: add    rax,0x10
    0x2230ef1: mov    QWORD PTR [rbx],rax
    0x2230ef4: lea    r14,[rbx+0x38]
    0x2230ef8: mov    rdi,r14
    0x2230efb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f00: lea    rbp,[rbx+0x40]
    0x2230f04: mov    rdi,rbp
    0x2230f07: mov    QWORD PTR [rsp+0x10],r14
    0x2230f0c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f11: lea    r12,[rbx+0x48]
    0x2230f15: mov    rdi,r12
    0x2230f18: mov    QWORD PTR [rsp+0x8],rbp
    0x2230f1d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f22: lea    r13,[rbx+0x50]
    0x2230f26: mov    rdi,r13
    0x2230f29: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f2e: lea    rbp,[rbx+0x58]
    0x2230f32: mov    rdi,rbp
    0x2230f35: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f3a: lea    r14,[rbx+0x60]
    0x2230f3e: mov    rdi,r14
    0x2230f41: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f46: lea    r15,[rbx+0x68]
    0x2230f4a: mov    rdi,r15
    0x2230f4d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2230f52: lea    rdi,[rbx+0x78]
    0x2230f56: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2230f5b: lea    rdi,[rbx+0x90]
    0x2230f62: call   1f78f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::DefinitionReferenceCollection()@plt>
    0x2230f67: add    rbx,0xb8
    0x2230f6e: mov    rdi,rbx
    0x2230f71: add    rsp,0x18
    0x2230f75: pop    rbx
    0x2230f76: pop    r12
    0x2230f78: pop    r13
    0x2230f7a: pop    r14
    0x2230f7c: pop    r15
    0x2230f7e: pop    rbp
    0x2230f7f: jmp    1f086f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::DefinitionReferenceCollection()@plt>
    0x2230f84: mov    QWORD PTR [rsp],rax
    0x2230f88: mov    rdi,r15
    0x2230f8b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2230f90: jmp    2230f96
    0x2230f92: mov    QWORD PTR [rsp],rax
    0x2230f96: mov    rdi,r14
    0x2230f99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230f9e: jmp    2230fa4
    0x2230fa0: mov    QWORD PTR [rsp],rax
    0x2230fa4: mov    rdi,rbp
    0x2230fa7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fac: jmp    2230fb2
    0x2230fae: mov    QWORD PTR [rsp],rax
    0x2230fb2: mov    rdi,r13
    0x2230fb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fba: jmp    2230fc0
    0x2230fbc: mov    QWORD PTR [rsp],rax
    0x2230fc0: mov    rdi,r12
    0x2230fc3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fc8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2230fcd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fd2: mov    rdi,QWORD PTR [rsp+0x10]
    0x2230fd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fdc: mov    rdi,rbx
    0x2230fdf: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230fe4: mov    rdi,QWORD PTR [rsp]
    0x2230fe8: call   1f76d40 <_Unwind_Resume@plt>
    0x2230fed: mov    QWORD PTR [rsp],rax
    0x2230ff1: jmp    2230fc8
    0x2230ff3: mov    QWORD PTR [rsp],rax
    0x2230ff7: jmp    2230fd2
    0x2230ff9: mov    QWORD PTR [rsp],rax
    0x2230ffd: jmp    2230fdc
    */
    ::xp2::unimplemented(0x2230ed0);
}

// XP2 pending 0x2231000
void EmergencyAlliance::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2231000: mov    DWORD PTR [rdi+0x10],esi
    0x2231003: ret
    */
    ::xp2::unimplemented(0x2231000);
}

// XP2 pending 0x2231010
void EmergencyAlliance::SetDuration(int32_t duration) {
    /* XP2 assembly
    0x2231010: mov    DWORD PTR [rdi+0x2c],esi
    0x2231013: ret
    */
    ::xp2::unimplemented(0x2231010);
}

// XP2 pending 0x2231020
void EmergencyAlliance::SetIsInformTarget(bool informTarget) {
    /* XP2 assembly
    0x2231020: mov    al,BYTE PTR [rdi+0x88]
    0x2231026: and    al,0xfe
    0x2231028: or     al,sil
    0x223102b: mov    BYTE PTR [rdi+0x88],al
    0x2231031: ret
    */
    ::xp2::unimplemented(0x2231020);
}

// XP2 pending 0x2231040
void EmergencyAlliance::SetIsKillFriendship(bool killFriendship) {
    /* XP2 assembly
    0x2231040: mov    al,BYTE PTR [rdi+0x88]
    0x2231046: add    sil,sil
    0x2231049: and    al,0xfd
    0x223104b: or     al,sil
    0x223104e: mov    BYTE PTR [rdi+0x88],al
    0x2231054: ret
    */
    ::xp2::unimplemented(0x2231040);
}

// XP2 pending 0x2231060
void EmergencyAlliance::SetLockoutTime(int32_t lockoutTime) {
    /* XP2 assembly
    0x2231060: mov    DWORD PTR [rdi+0x30],esi
    0x2231063: ret
    */
    ::xp2::unimplemented(0x2231060);
}

// XP2 pending 0x2231070
void EmergencyAlliance::SetIsOpenBorders(bool openBorders) {
    /* XP2 assembly
    0x2231070: mov    al,BYTE PTR [rdi+0x88]
    0x2231076: shl    sil,0x2
    0x223107a: and    al,0xfb
    0x223107c: or     al,sil
    0x223107f: mov    BYTE PTR [rdi+0x88],al
    0x2231085: ret
    */
    ::xp2::unimplemented(0x2231070);
}

// XP2 pending 0x2231090
void EmergencyAlliance::SetIsRemovesWarState(bool removesWarState) {
    /* XP2 assembly
    0x2231090: mov    al,BYTE PTR [rdi+0x88]
    0x2231096: shl    sil,0x3
    0x223109a: and    al,0xf7
    0x223109c: or     al,sil
    0x223109f: mov    BYTE PTR [rdi+0x88],al
    0x22310a5: ret
    */
    ::xp2::unimplemented(0x2231090);
}

// XP2 pending 0x22310b0
void EmergencyAlliance::SetIsShareVis(bool shareVis) {
    /* XP2 assembly
    0x22310b0: mov    al,BYTE PTR [rdi+0x88]
    0x22310b6: shl    sil,0x4
    0x22310ba: and    al,0xef
    0x22310bc: or     al,sil
    0x22310bf: mov    BYTE PTR [rdi+0x88],al
    0x22310c5: ret
    */
    ::xp2::unimplemented(0x22310b0);
}

// XP2 pending 0x22310d0
void EmergencyAlliance::SetIsWarOnTarget(bool warOnTarget) {
    /* XP2 assembly
    0x22310d0: mov    al,BYTE PTR [rdi+0x88]
    0x22310d6: shl    sil,0x5
    0x22310da: and    al,0xdf
    0x22310dc: or     al,sil
    0x22310df: mov    BYTE PTR [rdi+0x88],al
    0x22310e5: ret
    */
    ::xp2::unimplemented(0x22310d0);
}

// XP2 pending 0x227b340
// XP2 pending 0x227b3c0
void EmergencyAlliance::Destruct() {
    /* XP2 assembly
    0x227b340: push   rbx
    0x227b341: mov    rbx,rdi
    0x227b344: mov    rax,QWORD PTR [rip+0x189ed1d]        # 3b1a068 <vtable for GameCore::Definition::EmergencyAlliance+0xf5600>
    0x227b34b: add    rax,0x10
    0x227b34f: mov    QWORD PTR [rbx],rax
    0x227b352: lea    rdi,[rbx+0xb8]
    0x227b359: call   1f2bf10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::~DefinitionReferenceCollection()@plt>
    0x227b35e: lea    rdi,[rbx+0x90]
    0x227b365: call   1f7f2f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::~DefinitionReferenceCollection()@plt>
    0x227b36a: lea    rdi,[rbx+0x78]
    0x227b36e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b373: lea    rdi,[rbx+0x68]
    0x227b377: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b37c: lea    rdi,[rbx+0x60]
    0x227b380: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b385: lea    rdi,[rbx+0x58]
    0x227b389: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b38e: lea    rdi,[rbx+0x50]
    0x227b392: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b397: lea    rdi,[rbx+0x48]
    0x227b39b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3a0: lea    rdi,[rbx+0x40]
    0x227b3a4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3a9: lea    rdi,[rbx+0x38]
    0x227b3ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3b2: mov    rdi,rbx
    0x227b3b5: pop    rbx
    0x227b3b6: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b3c0: push   rbx
    0x227b3c1: mov    rbx,rdi
    0x227b3c4: call   1fabf40 <GameCore::Definition::EmergencyAlliance::~EmergencyAlliance()@plt>
    0x227b3c9: mov    rdi,rbx
    0x227b3cc: pop    rbx
    0x227b3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b340);
}

// XP2 pending 0x228d1c0
int32_t EmergencyAlliance::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d1c0: mov    eax,DWORD PTR [rdi+0x10]
    0x228d1c3: ret
    */
    ::xp2::unimplemented(0x228d1c0);
}

// XP2 pending 0x228ffb0
void EmergencyAlliance::SetEffects(GameCore::Definition::EmergencyBuffReferenceCollection && effects) {
    /* XP2 assembly
    0x228ffb0: add    rdi,0x90
    0x228ffb7: jmp    1eeff70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>&&)@plt>
    */
    ::xp2::unimplemented(0x228ffb0);
}

// XP2 pending 0x22900d0
void EmergencyAlliance::SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock) {
    /* XP2 assembly
    0x22900d0: mov    QWORD PTR [rdi+0xa8],rsi
    0x22900d7: ret
    */
    ::xp2::unimplemented(0x22900d0);
}

// XP2 pending 0x2290160
void EmergencyAlliance::SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock) {
    /* XP2 assembly
    0x2290160: mov    QWORD PTR [rdi+0xb0],rsi
    0x2290167: ret
    */
    ::xp2::unimplemented(0x2290160);
}

// XP2 pending 0x2290450
void EmergencyAlliance::SetRewards(GameCore::Definition::EmergencyRewardReferenceCollection && rewards) {
    /* XP2 assembly
    0x2290450: add    rdi,0xb8
    0x2290457: jmp    1f2bc50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>&&)@plt>
    */
    ::xp2::unimplemented(0x2290450);
}

// XP2 pending 0x22c55c0
void EmergencyAlliance::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c55c0: mov    DWORD PTR [rdi+0x14],esi
    0x22c55c3: ret
    */
    ::xp2::unimplemented(0x22c55c0);
}

// XP2 pending 0x231bb80
void EmergencyAlliance::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb80: push   r14
    0x231bb82: push   rbx
    0x231bb83: push   rax
    0x231bb84: mov    r14,rsi
    0x231bb87: mov    rbx,rdi
    0x231bb8a: call   1eb2900 <GameCore::Definition::EmergencyAlliance::GetTypeName() const@plt>
    0x231bb8f: mov    rdi,rbx
    0x231bb92: mov    rsi,r14
    0x231bb95: mov    rdx,rax
    0x231bb98: add    rsp,0x8
    0x231bb9c: pop    rbx
    0x231bb9d: pop    r14
    0x231bb9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bb80);
}

// XP2 pending 0x272ea30
const GameCore::Definition::EmergencyText * EmergencyAlliance::GetEmergencyTextBlock() const {
    /* XP2 assembly
    0x272ea30: mov    rax,QWORD PTR [rdi+0xa8]
    0x272ea37: ret
    */
    ::xp2::unimplemented(0x272ea30);
}

// XP2 pending 0x272eaa0
const GameCore::Definition::EmergencyGoalText * EmergencyAlliance::GetGoalTextBlock() const {
    /* XP2 assembly
    0x272eaa0: mov    rax,QWORD PTR [rdi+0xb0]
    0x272eaa7: ret
    */
    ::xp2::unimplemented(0x272eaa0);
}

} // namespace GameCore::Definition
