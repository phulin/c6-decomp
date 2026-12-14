
#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAlliance
// XP2 pending 0x2230ed0
GameCore::Definition::EmergencyAlliance::EmergencyAlliance() {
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
    throw "TODO: reconstruct 0x2230ed0";
}
// XP2 pending 0x227b340
GameCore::Definition::EmergencyAlliance::~EmergencyAlliance() {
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
    throw "TODO: reconstruct 0x227b340";
}
// XP2 pending 0x227b3c0
GameCore::Definition::EmergencyAlliance::~EmergencyAlliance() {
    /* XP2 assembly
    0x227b3c0: push   rbx
    0x227b3c1: mov    rbx,rdi
    0x227b3c4: call   1fabf40 <GameCore::Definition::EmergencyAlliance::~EmergencyAlliance()@plt>
    0x227b3c9: mov    rdi,rbx
    0x227b3cc: pop    rbx
    0x227b3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b3c0";
}
// XP2 pending 0x228d1c0
int32 GameCore::Definition::EmergencyAlliance::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d1c0: mov    eax,DWORD PTR [rdi+0x10]
    0x228d1c3: ret
    */
    throw "TODO: reconstruct 0x228d1c0";
}
// XP2 pending 0x2231000
void GameCore::Definition::EmergencyAlliance::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2231000: mov    DWORD PTR [rdi+0x10],esi
    0x2231003: ret
    */
    throw "TODO: reconstruct 0x2231000";
}
// XP2 pending 0x22c55c0
void GameCore::Definition::EmergencyAlliance::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c55c0: mov    DWORD PTR [rdi+0x14],esi
    0x22c55c3: ret
    */
    throw "TODO: reconstruct 0x22c55c0";
}
// XP2 pending 0x2231010
void GameCore::Definition::EmergencyAlliance::SetDuration(int32 duration) {
    /* XP2 assembly
    0x2231010: mov    DWORD PTR [rdi+0x2c],esi
    0x2231013: ret
    */
    throw "TODO: reconstruct 0x2231010";
}
// XP2 pending 0x21f5d50
void GameCore::Definition::EmergencyAlliance::SetEmergencyText(const char * emergencyText) {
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
    throw "TODO: reconstruct 0x21f5d50";
}
// XP2 pending 0x21f5d90
void GameCore::Definition::EmergencyAlliance::SetEmergencyType(const char * emergencyType) {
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
    throw "TODO: reconstruct 0x21f5d90";
}
// XP2 pending 0x21f5dd0
void GameCore::Definition::EmergencyAlliance::SetGoalText(const char * goalText) {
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
    throw "TODO: reconstruct 0x21f5dd0";
}
// XP2 pending 0x21f5e10
void GameCore::Definition::EmergencyAlliance::SetGoalTrigger(const char * goalTrigger) {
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
    throw "TODO: reconstruct 0x21f5e10";
}
// XP2 pending 0x2231020
void GameCore::Definition::EmergencyAlliance::SetIsInformTarget(bool informTarget) {
    /* XP2 assembly
    0x2231020: mov    al,BYTE PTR [rdi+0x88]
    0x2231026: and    al,0xfe
    0x2231028: or     al,sil
    0x223102b: mov    BYTE PTR [rdi+0x88],al
    0x2231031: ret
    */
    throw "TODO: reconstruct 0x2231020";
}
// XP2 pending 0x2231040
void GameCore::Definition::EmergencyAlliance::SetIsKillFriendship(bool killFriendship) {
    /* XP2 assembly
    0x2231040: mov    al,BYTE PTR [rdi+0x88]
    0x2231046: add    sil,sil
    0x2231049: and    al,0xfd
    0x223104b: or     al,sil
    0x223104e: mov    BYTE PTR [rdi+0x88],al
    0x2231054: ret
    */
    throw "TODO: reconstruct 0x2231040";
}
// XP2 pending 0x2231060
void GameCore::Definition::EmergencyAlliance::SetLockoutTime(int32 lockoutTime) {
    /* XP2 assembly
    0x2231060: mov    DWORD PTR [rdi+0x30],esi
    0x2231063: ret
    */
    throw "TODO: reconstruct 0x2231060";
}
// XP2 pending 0x21f5e50
void GameCore::Definition::EmergencyAlliance::SetMemberRequirementSet(const char * memberRequirementSet) {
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
    throw "TODO: reconstruct 0x21f5e50";
}
// XP2 pending 0x21f5eb0
void GameCore::Definition::EmergencyAlliance::SetName(const char * name) {
    /* XP2 assembly
    0x21f5eb0: add    rdi,0x58
    0x21f5eb4: test   rsi,rsi
    0x21f5eb7: je     21f5ebe
    0x21f5eb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f5ebe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5eb0";
}
// XP2 pending 0x2231070
void GameCore::Definition::EmergencyAlliance::SetIsOpenBorders(bool openBorders) {
    /* XP2 assembly
    0x2231070: mov    al,BYTE PTR [rdi+0x88]
    0x2231076: shl    sil,0x2
    0x223107a: and    al,0xfb
    0x223107c: or     al,sil
    0x223107f: mov    BYTE PTR [rdi+0x88],al
    0x2231085: ret
    */
    throw "TODO: reconstruct 0x2231070";
}
// XP2 pending 0x2231090
void GameCore::Definition::EmergencyAlliance::SetIsRemovesWarState(bool removesWarState) {
    /* XP2 assembly
    0x2231090: mov    al,BYTE PTR [rdi+0x88]
    0x2231096: shl    sil,0x3
    0x223109a: and    al,0xf7
    0x223109c: or     al,sil
    0x223109f: mov    BYTE PTR [rdi+0x88],al
    0x22310a5: ret
    */
    throw "TODO: reconstruct 0x2231090";
}
// XP2 pending 0x22310b0
void GameCore::Definition::EmergencyAlliance::SetIsShareVis(bool shareVis) {
    /* XP2 assembly
    0x22310b0: mov    al,BYTE PTR [rdi+0x88]
    0x22310b6: shl    sil,0x4
    0x22310ba: and    al,0xef
    0x22310bc: or     al,sil
    0x22310bf: mov    BYTE PTR [rdi+0x88],al
    0x22310c5: ret
    */
    throw "TODO: reconstruct 0x22310b0";
}
// XP2 pending 0x21f5ed0
void GameCore::Definition::EmergencyAlliance::SetTargetRequirementSet(const char * targetRequirementSet) {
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
    throw "TODO: reconstruct 0x21f5ed0";
}
// XP2 pending 0x21f5f30
void GameCore::Definition::EmergencyAlliance::SetTrigger(const char * trigger) {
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
    throw "TODO: reconstruct 0x21f5f30";
}
// XP2 pending 0x22310d0
void GameCore::Definition::EmergencyAlliance::SetIsWarOnTarget(bool warOnTarget) {
    /* XP2 assembly
    0x22310d0: mov    al,BYTE PTR [rdi+0x88]
    0x22310d6: shl    sil,0x5
    0x22310da: and    al,0xdf
    0x22310dc: or     al,sil
    0x22310df: mov    BYTE PTR [rdi+0x88],al
    0x22310e5: ret
    */
    throw "TODO: reconstruct 0x22310d0";
}
// XP2 pending 0x228ffb0
void GameCore::Definition::EmergencyAlliance::SetEffects(GameCore::Definition::EmergencyBuffReferenceCollection && effects) {
    /* XP2 assembly
    0x228ffb0: add    rdi,0x90
    0x228ffb7: jmp    1eeff70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ffb0";
}
// XP2 pending 0x272ea30
const GameCore::Definition::EmergencyText * GameCore::Definition::EmergencyAlliance::GetEmergencyTextBlock() const {
    /* XP2 assembly
    0x272ea30: mov    rax,QWORD PTR [rdi+0xa8]
    0x272ea37: ret
    */
    throw "TODO: reconstruct 0x272ea30";
}
// XP2 pending 0x22900d0
void GameCore::Definition::EmergencyAlliance::SetEmergencyTextBlock(const GameCore::Definition::EmergencyText * emergencyTextBlock) {
    /* XP2 assembly
    0x22900d0: mov    QWORD PTR [rdi+0xa8],rsi
    0x22900d7: ret
    */
    throw "TODO: reconstruct 0x22900d0";
}
// XP2 pending 0x272eaa0
const GameCore::Definition::EmergencyGoalText * GameCore::Definition::EmergencyAlliance::GetGoalTextBlock() const {
    /* XP2 assembly
    0x272eaa0: mov    rax,QWORD PTR [rdi+0xb0]
    0x272eaa7: ret
    */
    throw "TODO: reconstruct 0x272eaa0";
}
// XP2 pending 0x2290160
void GameCore::Definition::EmergencyAlliance::SetGoalTextBlock(const GameCore::Definition::EmergencyGoalText * goalTextBlock) {
    /* XP2 assembly
    0x2290160: mov    QWORD PTR [rdi+0xb0],rsi
    0x2290167: ret
    */
    throw "TODO: reconstruct 0x2290160";
}
// XP2 pending 0x2290450
void GameCore::Definition::EmergencyAlliance::SetRewards(GameCore::Definition::EmergencyRewardReferenceCollection && rewards) {
    /* XP2 assembly
    0x2290450: add    rdi,0xb8
    0x2290457: jmp    1f2bc50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>&&)@plt>
    */
    throw "TODO: reconstruct 0x2290450";
}
// XP2 pending 0x231bb80
void GameCore::Definition::EmergencyAlliance::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231bb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceCollectionBuilder
// XP2 pending 0x21f5f70
GameCore::Definition::EmergencyAlliance * GameCore::Definition::EmergencyAllianceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5f70: push   r14
    0x21f5f72: push   rbx
    0x21f5f73: push   rax
    0x21f5f74: mov    rbx,rdi
    0x21f5f77: mov    edi,0xd0
    0x21f5f7c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5f81: mov    r14,rax
    0x21f5f84: xorps  xmm0,xmm0
    0x21f5f87: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x21f5f8f: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21f5f97: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21f5f9f: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21f5fa7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f5faf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f5fb4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f5fb9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f5fbe: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f5fc3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f5fc8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f5fcd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f5fd2: movaps XMMWORD PTR [r14],xmm0
    0x21f5fd6: mov    rdi,r14
    0x21f5fd9: call   1f361c0 <GameCore::Definition::EmergencyAlliance::EmergencyAlliance()@plt>
    0x21f5fde: mov    rax,QWORD PTR [rbx]
    0x21f5fe1: xor    esi,esi
    0x21f5fe3: mov    rdi,rbx
    0x21f5fe6: call   QWORD PTR [rax+0xf8]
    0x21f5fec: mov    rdi,r14
    0x21f5fef: mov    esi,eax
    0x21f5ff1: call   1fb4840 <GameCore::Definition::EmergencyAlliance::SetDatabaseRowId(int)@plt>
    0x21f5ff6: mov    rax,QWORD PTR [rbx]
    0x21f5ff9: mov    esi,0x1
    0x21f5ffe: mov    rdi,rbx
    0x21f6001: call   QWORD PTR [rax+0xf8]
    0x21f6007: mov    rdi,r14
    0x21f600a: mov    esi,eax
    0x21f600c: call   1f598a0 <GameCore::Definition::EmergencyAlliance::SetDuration(int)@plt>
    0x21f6011: mov    rax,QWORD PTR [rbx]
    0x21f6014: mov    esi,0x2
    0x21f6019: mov    rdi,rbx
    0x21f601c: call   QWORD PTR [rax+0xe8]
    0x21f6022: mov    rdi,r14
    0x21f6025: mov    rsi,rax
    0x21f6028: call   1e95460 <GameCore::Definition::EmergencyAlliance::SetEmergencyText(char const*)@plt>
    0x21f602d: mov    rax,QWORD PTR [rbx]
    0x21f6030: mov    esi,0x3
    0x21f6035: mov    rdi,rbx
    0x21f6038: call   QWORD PTR [rax+0xe8]
    0x21f603e: mov    rdi,r14
    0x21f6041: mov    rsi,rax
    0x21f6044: call   1f602c0 <GameCore::Definition::EmergencyAlliance::SetEmergencyType(char const*)@plt>
    0x21f6049: mov    rax,QWORD PTR [rbx]
    0x21f604c: mov    esi,0x4
    0x21f6051: mov    rdi,rbx
    0x21f6054: call   QWORD PTR [rax+0xe8]
    0x21f605a: mov    rdi,r14
    0x21f605d: mov    rsi,rax
    0x21f6060: call   1f943e0 <GameCore::Definition::EmergencyAlliance::SetGoalText(char const*)@plt>
    0x21f6065: mov    rax,QWORD PTR [rbx]
    0x21f6068: mov    esi,0x5
    0x21f606d: mov    rdi,rbx
    0x21f6070: call   QWORD PTR [rax+0xe8]
    0x21f6076: mov    rdi,r14
    0x21f6079: mov    rsi,rax
    0x21f607c: call   1f8df70 <GameCore::Definition::EmergencyAlliance::SetGoalTrigger(char const*)@plt>
    0x21f6081: mov    rax,QWORD PTR [rbx]
    0x21f6084: mov    esi,0x6
    0x21f6089: mov    rdi,rbx
    0x21f608c: call   QWORD PTR [rax+0xf0]
    0x21f6092: movzx  esi,al
    0x21f6095: mov    rdi,r14
    0x21f6098: call   1fb40a0 <GameCore::Definition::EmergencyAlliance::SetIsInformTarget(bool)@plt>
    0x21f609d: mov    rax,QWORD PTR [rbx]
    0x21f60a0: mov    esi,0x7
    0x21f60a5: mov    rdi,rbx
    0x21f60a8: call   QWORD PTR [rax+0xf0]
    0x21f60ae: movzx  esi,al
    0x21f60b1: mov    rdi,r14
    0x21f60b4: call   1f00120 <GameCore::Definition::EmergencyAlliance::SetIsKillFriendship(bool)@plt>
    0x21f60b9: mov    rax,QWORD PTR [rbx]
    0x21f60bc: mov    esi,0x8
    0x21f60c1: mov    rdi,rbx
    0x21f60c4: call   QWORD PTR [rax+0xf8]
    0x21f60ca: mov    rdi,r14
    0x21f60cd: mov    esi,eax
    0x21f60cf: call   1e71c90 <GameCore::Definition::EmergencyAlliance::SetLockoutTime(int)@plt>
    0x21f60d4: mov    rax,QWORD PTR [rbx]
    0x21f60d7: mov    esi,0x9
    0x21f60dc: mov    rdi,rbx
    0x21f60df: call   QWORD PTR [rax+0xd0]
    0x21f60e5: cmp    eax,0x5
    0x21f60e8: jne    21f60f1
    0x21f60ea: xor    esi,esi
    0x21f60ec: mov    rdi,r14
    0x21f60ef: jmp    21f6108
    0x21f60f1: mov    rax,QWORD PTR [rbx]
    0x21f60f4: mov    esi,0x9
    0x21f60f9: mov    rdi,rbx
    0x21f60fc: call   QWORD PTR [rax+0xe8]
    0x21f6102: mov    rdi,r14
    0x21f6105: mov    rsi,rax
    0x21f6108: call   1eb72b0 <GameCore::Definition::EmergencyAlliance::SetMemberRequirementSet(char const*)@plt>
    0x21f610d: mov    rax,QWORD PTR [rbx]
    0x21f6110: mov    esi,0xa
    0x21f6115: mov    rdi,rbx
    0x21f6118: call   QWORD PTR [rax+0xe8]
    0x21f611e: mov    rdi,r14
    0x21f6121: mov    rsi,rax
    0x21f6124: call   1e4ee30 <GameCore::Definition::EmergencyAlliance::SetName(char const*)@plt>
    0x21f6129: mov    rax,QWORD PTR [rbx]
    0x21f612c: mov    esi,0xb
    0x21f6131: mov    rdi,rbx
    0x21f6134: call   QWORD PTR [rax+0xf0]
    0x21f613a: movzx  esi,al
    0x21f613d: mov    rdi,r14
    0x21f6140: call   1e8f670 <GameCore::Definition::EmergencyAlliance::SetIsOpenBorders(bool)@plt>
    0x21f6145: mov    rax,QWORD PTR [rbx]
    0x21f6148: mov    esi,0xc
    0x21f614d: mov    rdi,rbx
    0x21f6150: call   QWORD PTR [rax+0xf0]
    0x21f6156: movzx  esi,al
    0x21f6159: mov    rdi,r14
    0x21f615c: call   1e731b0 <GameCore::Definition::EmergencyAlliance::SetIsRemovesWarState(bool)@plt>
    0x21f6161: mov    rax,QWORD PTR [rbx]
    0x21f6164: mov    esi,0xd
    0x21f6169: mov    rdi,rbx
    0x21f616c: call   QWORD PTR [rax+0xf0]
    0x21f6172: movzx  esi,al
    0x21f6175: mov    rdi,r14
    0x21f6178: call   1ee3550 <GameCore::Definition::EmergencyAlliance::SetIsShareVis(bool)@plt>
    0x21f617d: mov    rax,QWORD PTR [rbx]
    0x21f6180: mov    esi,0xe
    0x21f6185: mov    rdi,rbx
    0x21f6188: call   QWORD PTR [rax+0xd0]
    0x21f618e: cmp    eax,0x5
    0x21f6191: jne    21f619a
    0x21f6193: xor    esi,esi
    0x21f6195: mov    rdi,r14
    0x21f6198: jmp    21f61b1
    0x21f619a: mov    rax,QWORD PTR [rbx]
    0x21f619d: mov    esi,0xe
    0x21f61a2: mov    rdi,rbx
    0x21f61a5: call   QWORD PTR [rax+0xe8]
    0x21f61ab: mov    rdi,r14
    0x21f61ae: mov    rsi,rax
    0x21f61b1: call   1e3be60 <GameCore::Definition::EmergencyAlliance::SetTargetRequirementSet(char const*)@plt>
    0x21f61b6: mov    rax,QWORD PTR [rbx]
    0x21f61b9: mov    esi,0xf
    0x21f61be: mov    rdi,rbx
    0x21f61c1: call   QWORD PTR [rax+0xe8]
    0x21f61c7: mov    rdi,r14
    0x21f61ca: mov    rsi,rax
    0x21f61cd: call   1f0f640 <GameCore::Definition::EmergencyAlliance::SetTrigger(char const*)@plt>
    0x21f61d2: mov    rax,QWORD PTR [rbx]
    0x21f61d5: mov    esi,0x10
    0x21f61da: mov    rdi,rbx
    0x21f61dd: call   QWORD PTR [rax+0xf0]
    0x21f61e3: movzx  esi,al
    0x21f61e6: mov    rdi,r14
    0x21f61e9: call   1e118d0 <GameCore::Definition::EmergencyAlliance::SetIsWarOnTarget(bool)@plt>
    0x21f61ee: mov    rax,r14
    0x21f61f1: add    rsp,0x8
    0x21f61f5: pop    rbx
    0x21f61f6: pop    r14
    0x21f61f8: ret
    0x21f61f9: mov    rbx,rax
    0x21f61fc: mov    rdi,r14
    0x21f61ff: call   1e79f60 <operator delete(void*)@plt>
    0x21f6204: mov    rdi,rbx
    0x21f6207: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5f70";
}
// XP2 pending 0x21f6210
const char * GameCore::Definition::EmergencyAllianceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6210: lea    rax,[rip+0xc43e41]        # 2e3a058 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4438>
    0x21f6217: ret
    */
    throw "TODO: reconstruct 0x21f6210";
}
// XP2 pending 0x21f6220
const char * GameCore::Definition::EmergencyAllianceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6220: lea    rax,[rip+0xc43e59]        # 2e3a080 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4460>
    0x21f6227: ret
    */
    throw "TODO: reconstruct 0x21f6220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder
// XP2 pending 0x228fcb0
const char * GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fcb0: lea    rax,[rip+0xbbb7cd]        # 2e4b484 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15864>
    0x228fcb7: ret
    */
    throw "TODO: reconstruct 0x228fcb0";
}
// XP2 pending 0x228fd60
void GameCore::Definition::EmergencyAllianceEffectsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects) {
    /* XP2 assembly
    0x228fd60: jmp    1e02a10 <GameCore::Definition::EmergencyAlliance::SetEffects(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>&&)@plt>
    */
    throw "TODO: reconstruct 0x228fd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder
// XP2 pending 0x2290050
const char * GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290050: lea    rax,[rip+0xbbb4cb]        # 2e4b522 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15902>
    0x2290057: ret
    */
    throw "TODO: reconstruct 0x2290050";
}
// XP2 pending 0x22900b0
void GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock) {
    /* XP2 assembly
    0x22900b0: jmp    1fb4a90 <GameCore::Definition::EmergencyAlliance::SetEmergencyTextBlock(GameCore::Definition::EmergencyText const*)@plt>
    */
    throw "TODO: reconstruct 0x22900b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder
// XP2 pending 0x22900e0
const char * GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22900e0: lea    rax,[rip+0xbbb4d8]        # 2e4b5bf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1599f>
    0x22900e7: ret
    */
    throw "TODO: reconstruct 0x22900e0";
}
// XP2 pending 0x2290140
void GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock) {
    /* XP2 assembly
    0x2290140: jmp    1e06370 <GameCore::Definition::EmergencyAlliance::SetGoalTextBlock(GameCore::Definition::EmergencyGoalText const*)@plt>
    */
    throw "TODO: reconstruct 0x2290140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder
// XP2 pending 0x2290170
const char * GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290170: lea    rax,[rip+0xbbb4e8]        # 2e4b65f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15a3f>
    0x2290177: ret
    */
    throw "TODO: reconstruct 0x2290170";
}
// XP2 pending 0x2290200
void GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards) {
    /* XP2 assembly
    0x2290200: jmp    1efdfe0 <GameCore::Definition::EmergencyAlliance::SetRewards(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>&&)@plt>
    */
    throw "TODO: reconstruct 0x2290200";
}
#endif // XP2 scaffold
