
#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyText
// XP2 pending 0x2231fb0
GameCore::Definition::EmergencyText::EmergencyText() {
    /* XP2 assembly
    0x2231fb0: push   rbp
    0x2231fb1: push   r15
    0x2231fb3: push   r14
    0x2231fb5: push   r13
    0x2231fb7: push   r12
    0x2231fb9: push   rbx
    0x2231fba: sub    rsp,0x18
    0x2231fbe: mov    rbx,rdi
    0x2231fc1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231fc6: mov    rax,QWORD PTR [rip+0x18eea53]        # 3b20a20 <vtable for GameCore::Definition::EmergencyText+0xfbe38>
    0x2231fcd: add    rax,0x10
    0x2231fd1: mov    QWORD PTR [rbx],rax
    0x2231fd4: lea    r14,[rbx+0x20]
    0x2231fd8: mov    rdi,r14
    0x2231fdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231fe0: lea    rbp,[rbx+0x28]
    0x2231fe4: mov    rdi,rbp
    0x2231fe7: mov    QWORD PTR [rsp+0x10],r14
    0x2231fec: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231ff1: lea    r12,[rbx+0x38]
    0x2231ff5: mov    rdi,r12
    0x2231ff8: mov    QWORD PTR [rsp+0x8],rbp
    0x2231ffd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232002: lea    r15,[rbx+0x48]
    0x2232006: mov    rdi,r15
    0x2232009: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223200e: lea    r13,[rbx+0x58]
    0x2232012: mov    rdi,r13
    0x2232015: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223201a: lea    r14,[rbx+0x68]
    0x223201e: mov    rdi,r14
    0x2232021: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232026: lea    rdi,[rbx+0x78]
    0x223202a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223202f: add    rsp,0x18
    0x2232033: pop    rbx
    0x2232034: pop    r12
    0x2232036: pop    r13
    0x2232038: pop    r14
    0x223203a: pop    r15
    0x223203c: pop    rbp
    0x223203d: ret
    0x223203e: mov    rbp,rax
    0x2232041: mov    rdi,r14
    0x2232044: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2232049: jmp    223204e
    0x223204b: mov    rbp,rax
    0x223204e: mov    rdi,r13
    0x2232051: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2232056: jmp    223205b
    0x2232058: mov    rbp,rax
    0x223205b: mov    rdi,r15
    0x223205e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2232063: jmp    2232068
    0x2232065: mov    rbp,rax
    0x2232068: mov    rdi,r12
    0x223206b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2232070: jmp    2232075
    0x2232072: mov    rbp,rax
    0x2232075: mov    rdi,QWORD PTR [rsp+0x8]
    0x223207a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223207f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2232084: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2232089: mov    rdi,rbx
    0x223208c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232091: mov    rdi,rbp
    0x2232094: call   1f76d40 <_Unwind_Resume@plt>
    0x2232099: mov    rbp,rax
    0x223209c: jmp    223207f
    0x223209e: mov    rbp,rax
    0x22320a1: jmp    2232089
    */
    throw "TODO: reconstruct 0x2231fb0";
}
// XP2 pending 0x227b6f0
GameCore::Definition::EmergencyText::~EmergencyText() {
    /* XP2 assembly
    0x227b6f0: push   rbx
    0x227b6f1: mov    rbx,rdi
    0x227b6f4: mov    rax,QWORD PTR [rip+0x18a5325]        # 3b20a20 <vtable for GameCore::Definition::EmergencyText+0xfbe38>
    0x227b6fb: add    rax,0x10
    0x227b6ff: mov    QWORD PTR [rbx],rax
    0x227b702: lea    rdi,[rbx+0x78]
    0x227b706: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b70b: lea    rdi,[rbx+0x68]
    0x227b70f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b714: lea    rdi,[rbx+0x58]
    0x227b718: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b71d: lea    rdi,[rbx+0x48]
    0x227b721: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b726: lea    rdi,[rbx+0x38]
    0x227b72a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b72f: lea    rdi,[rbx+0x28]
    0x227b733: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b738: lea    rdi,[rbx+0x20]
    0x227b73c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b741: mov    rdi,rbx
    0x227b744: pop    rbx
    0x227b745: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b6f0";
}
// XP2 pending 0x227b750
GameCore::Definition::EmergencyText::~EmergencyText() {
    /* XP2 assembly
    0x227b750: push   rbx
    0x227b751: mov    rbx,rdi
    0x227b754: call   1e2e050 <GameCore::Definition::EmergencyText::~EmergencyText()@plt>
    0x227b759: mov    rdi,rbx
    0x227b75c: pop    rbx
    0x227b75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b750";
}
// XP2 pending 0x22900c0
int32 GameCore::Definition::EmergencyText::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22900c0: mov    eax,DWORD PTR [rdi+0x10]
    0x22900c3: ret
    */
    throw "TODO: reconstruct 0x22900c0";
}
// XP2 pending 0x22320b0
void GameCore::Definition::EmergencyText::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22320b0: mov    DWORD PTR [rdi+0x10],esi
    0x22320b3: ret
    */
    throw "TODO: reconstruct 0x22320b0";
}
// XP2 pending 0x22c7c60
void GameCore::Definition::EmergencyText::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c7c60: mov    DWORD PTR [rdi+0x14],esi
    0x22c7c63: ret
    */
    throw "TODO: reconstruct 0x22c7c60";
}
// XP2 pending 0x22c8190
uint32 GameCore::Definition::EmergencyText::GetTypeHash() const {
    /* XP2 assembly
    0x22c8190: mov    eax,DWORD PTR [rdi+0x18]
    0x22c8193: ret
    */
    throw "TODO: reconstruct 0x22c8190";
}
// XP2 pending 0x231bd90
const char * GameCore::Definition::EmergencyText::GetTypeName() const {
    /* XP2 assembly
    0x231bd90: add    rdi,0x20
    0x231bd94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231bd90";
}
// XP2 pending 0x272ea40
const char * GameCore::Definition::EmergencyText::GetDescription() const {
    /* XP2 assembly
    0x272ea40: push   rbx
    0x272ea41: mov    rbx,rdi
    0x272ea44: add    rbx,0x28
    0x272ea48: mov    rdi,rbx
    0x272ea4b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ea50: test   al,al
    0x272ea52: je     272ea65
    0x272ea54: mov    rdi,rbx
    0x272ea57: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ea5c: mov    rdi,rax
    0x272ea5f: pop    rbx
    0x272ea60: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ea65: xor    eax,eax
    0x272ea67: pop    rbx
    0x272ea68: ret
    */
    throw "TODO: reconstruct 0x272ea40";
}
// XP2 pending 0x21f7570
void GameCore::Definition::EmergencyText::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f7570: push   r14
    0x21f7572: push   rbx
    0x21f7573: push   rax
    0x21f7574: mov    rbx,rdi
    0x21f7577: test   rsi,rsi
    0x21f757a: je     21f75a6
    0x21f757c: mov    r14,rsp
    0x21f757f: mov    rdi,r14
    0x21f7582: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7587: add    rbx,0x28
    0x21f758b: mov    rdi,rbx
    0x21f758e: mov    rsi,r14
    0x21f7591: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7596: mov    rdi,rsp
    0x21f7599: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f759e: add    rsp,0x8
    0x21f75a2: pop    rbx
    0x21f75a3: pop    r14
    0x21f75a5: ret
    0x21f75a6: add    rbx,0x28
    0x21f75aa: mov    rdi,rbx
    0x21f75ad: add    rsp,0x8
    0x21f75b1: pop    rbx
    0x21f75b2: pop    r14
    0x21f75b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f75b9: mov    rbx,rax
    0x21f75bc: mov    rdi,rsp
    0x21f75bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f75c4: mov    rdi,rbx
    0x21f75c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f7570";
}
// XP2 pending 0x272ea70
const char * GameCore::Definition::EmergencyText::GetDescriptionShorter() const {
    /* XP2 assembly
    0x272ea70: push   rbx
    0x272ea71: mov    rbx,rdi
    0x272ea74: add    rbx,0x38
    0x272ea78: mov    rdi,rbx
    0x272ea7b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ea80: test   al,al
    0x272ea82: je     272ea95
    0x272ea84: mov    rdi,rbx
    0x272ea87: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ea8c: mov    rdi,rax
    0x272ea8f: pop    rbx
    0x272ea90: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ea95: xor    eax,eax
    0x272ea97: pop    rbx
    0x272ea98: ret
    */
    throw "TODO: reconstruct 0x272ea70";
}
// XP2 pending 0x21f75d0
void GameCore::Definition::EmergencyText::SetDescriptionShorter(const char * descriptionShorter) {
    /* XP2 assembly
    0x21f75d0: push   r14
    0x21f75d2: push   rbx
    0x21f75d3: push   rax
    0x21f75d4: mov    rbx,rdi
    0x21f75d7: test   rsi,rsi
    0x21f75da: je     21f7606
    0x21f75dc: mov    r14,rsp
    0x21f75df: mov    rdi,r14
    0x21f75e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f75e7: add    rbx,0x38
    0x21f75eb: mov    rdi,rbx
    0x21f75ee: mov    rsi,r14
    0x21f75f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f75f6: mov    rdi,rsp
    0x21f75f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f75fe: add    rsp,0x8
    0x21f7602: pop    rbx
    0x21f7603: pop    r14
    0x21f7605: ret
    0x21f7606: add    rbx,0x38
    0x21f760a: mov    rdi,rbx
    0x21f760d: add    rsp,0x8
    0x21f7611: pop    rbx
    0x21f7612: pop    r14
    0x21f7614: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7619: mov    rbx,rax
    0x21f761c: mov    rdi,rsp
    0x21f761f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7624: mov    rdi,rbx
    0x21f7627: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f75d0";
}
// XP2 pending 0x272ec00
const char * GameCore::Definition::EmergencyText::GetExtraEffects() const {
    /* XP2 assembly
    0x272ec00: push   rbx
    0x272ec01: mov    rbx,rdi
    0x272ec04: add    rbx,0x48
    0x272ec08: mov    rdi,rbx
    0x272ec0b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ec10: test   al,al
    0x272ec12: je     272ec25
    0x272ec14: mov    rdi,rbx
    0x272ec17: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ec1c: mov    rdi,rax
    0x272ec1f: pop    rbx
    0x272ec20: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ec25: xor    eax,eax
    0x272ec27: pop    rbx
    0x272ec28: ret
    */
    throw "TODO: reconstruct 0x272ec00";
}
// XP2 pending 0x21f7630
void GameCore::Definition::EmergencyText::SetExtraEffects(const char * extraEffects) {
    /* XP2 assembly
    0x21f7630: push   r14
    0x21f7632: push   rbx
    0x21f7633: push   rax
    0x21f7634: mov    rbx,rdi
    0x21f7637: test   rsi,rsi
    0x21f763a: je     21f7666
    0x21f763c: mov    r14,rsp
    0x21f763f: mov    rdi,r14
    0x21f7642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7647: add    rbx,0x48
    0x21f764b: mov    rdi,rbx
    0x21f764e: mov    rsi,r14
    0x21f7651: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7656: mov    rdi,rsp
    0x21f7659: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f765e: add    rsp,0x8
    0x21f7662: pop    rbx
    0x21f7663: pop    r14
    0x21f7665: ret
    0x21f7666: add    rbx,0x48
    0x21f766a: mov    rdi,rbx
    0x21f766d: add    rsp,0x8
    0x21f7671: pop    rbx
    0x21f7672: pop    r14
    0x21f7674: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7679: mov    rbx,rax
    0x21f767c: mov    rdi,rsp
    0x21f767f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7684: mov    rdi,rbx
    0x21f7687: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f7630";
}
// XP2 pending 0x21f7690
void GameCore::Definition::EmergencyText::SetExtraFailureRewards(const char * extraFailureRewards) {
    /* XP2 assembly
    0x21f7690: push   r14
    0x21f7692: push   rbx
    0x21f7693: push   rax
    0x21f7694: mov    rbx,rdi
    0x21f7697: test   rsi,rsi
    0x21f769a: je     21f76c6
    0x21f769c: mov    r14,rsp
    0x21f769f: mov    rdi,r14
    0x21f76a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f76a7: add    rbx,0x58
    0x21f76ab: mov    rdi,rbx
    0x21f76ae: mov    rsi,r14
    0x21f76b1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f76b6: mov    rdi,rsp
    0x21f76b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f76be: add    rsp,0x8
    0x21f76c2: pop    rbx
    0x21f76c3: pop    r14
    0x21f76c5: ret
    0x21f76c6: add    rbx,0x58
    0x21f76ca: mov    rdi,rbx
    0x21f76cd: add    rsp,0x8
    0x21f76d1: pop    rbx
    0x21f76d2: pop    r14
    0x21f76d4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f76d9: mov    rbx,rax
    0x21f76dc: mov    rdi,rsp
    0x21f76df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f76e4: mov    rdi,rbx
    0x21f76e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f7690";
}
// XP2 pending 0x272ec30
const char * GameCore::Definition::EmergencyText::GetExtraRewards() const {
    /* XP2 assembly
    0x272ec30: push   rbx
    0x272ec31: mov    rbx,rdi
    0x272ec34: add    rbx,0x68
    0x272ec38: mov    rdi,rbx
    0x272ec3b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ec40: test   al,al
    0x272ec42: je     272ec55
    0x272ec44: mov    rdi,rbx
    0x272ec47: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ec4c: mov    rdi,rax
    0x272ec4f: pop    rbx
    0x272ec50: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ec55: xor    eax,eax
    0x272ec57: pop    rbx
    0x272ec58: ret
    */
    throw "TODO: reconstruct 0x272ec30";
}
// XP2 pending 0x21f76f0
void GameCore::Definition::EmergencyText::SetExtraRewards(const char * extraRewards) {
    /* XP2 assembly
    0x21f76f0: push   r14
    0x21f76f2: push   rbx
    0x21f76f3: push   rax
    0x21f76f4: mov    rbx,rdi
    0x21f76f7: test   rsi,rsi
    0x21f76fa: je     21f7726
    0x21f76fc: mov    r14,rsp
    0x21f76ff: mov    rdi,r14
    0x21f7702: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7707: add    rbx,0x68
    0x21f770b: mov    rdi,rbx
    0x21f770e: mov    rsi,r14
    0x21f7711: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7716: mov    rdi,rsp
    0x21f7719: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f771e: add    rsp,0x8
    0x21f7722: pop    rbx
    0x21f7723: pop    r14
    0x21f7725: ret
    0x21f7726: add    rbx,0x68
    0x21f772a: mov    rdi,rbx
    0x21f772d: add    rsp,0x8
    0x21f7731: pop    rbx
    0x21f7732: pop    r14
    0x21f7734: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7739: mov    rbx,rax
    0x21f773c: mov    rdi,rsp
    0x21f773f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7744: mov    rdi,rbx
    0x21f7747: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f76f0";
}
// XP2 pending 0x272ebd0
const char * GameCore::Definition::EmergencyText::GetFlavor() const {
    /* XP2 assembly
    0x272ebd0: push   rbx
    0x272ebd1: mov    rbx,rdi
    0x272ebd4: add    rbx,0x78
    0x272ebd8: mov    rdi,rbx
    0x272ebdb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272ebe0: test   al,al
    0x272ebe2: je     272ebf5
    0x272ebe4: mov    rdi,rbx
    0x272ebe7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272ebec: mov    rdi,rax
    0x272ebef: pop    rbx
    0x272ebf0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272ebf5: xor    eax,eax
    0x272ebf7: pop    rbx
    0x272ebf8: ret
    */
    throw "TODO: reconstruct 0x272ebd0";
}
// XP2 pending 0x21f7750
void GameCore::Definition::EmergencyText::SetFlavor(const char * flavor) {
    /* XP2 assembly
    0x21f7750: push   r14
    0x21f7752: push   rbx
    0x21f7753: push   rax
    0x21f7754: mov    rbx,rdi
    0x21f7757: test   rsi,rsi
    0x21f775a: je     21f7786
    0x21f775c: mov    r14,rsp
    0x21f775f: mov    rdi,r14
    0x21f7762: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7767: add    rbx,0x78
    0x21f776b: mov    rdi,rbx
    0x21f776e: mov    rsi,r14
    0x21f7771: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7776: mov    rdi,rsp
    0x21f7779: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f777e: add    rsp,0x8
    0x21f7782: pop    rbx
    0x21f7783: pop    r14
    0x21f7785: ret
    0x21f7786: add    rbx,0x78
    0x21f778a: mov    rdi,rbx
    0x21f778d: add    rsp,0x8
    0x21f7791: pop    rbx
    0x21f7792: pop    r14
    0x21f7794: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7799: mov    rbx,rax
    0x21f779c: mov    rdi,rsp
    0x21f779f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f77a4: mov    rdi,rbx
    0x21f77a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f7750";
}
// XP2 pending 0x21f77b0
void GameCore::Definition::EmergencyText::SetType(const char * type) {
    /* XP2 assembly
    0x21f77b0: push   r14
    0x21f77b2: push   rbx
    0x21f77b3: push   rax
    0x21f77b4: mov    rbx,rsi
    0x21f77b7: mov    r14,rdi
    0x21f77ba: lea    rdi,[r14+0x20]
    0x21f77be: test   rbx,rbx
    0x21f77c1: je     21f77d5
    0x21f77c3: mov    rsi,rbx
    0x21f77c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f77cb: mov    rdi,rbx
    0x21f77ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f77d3: jmp    21f77dc
    0x21f77d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f77da: xor    eax,eax
    0x21f77dc: mov    DWORD PTR [r14+0x18],eax
    0x21f77e0: add    rsp,0x8
    0x21f77e4: pop    rbx
    0x21f77e5: pop    r14
    0x21f77e7: ret
    */
    throw "TODO: reconstruct 0x21f77b0";
}
// XP2 pending 0x231bd60
void GameCore::Definition::EmergencyText::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bd60: push   r14
    0x231bd62: push   rbx
    0x231bd63: push   rax
    0x231bd64: mov    r14,rsi
    0x231bd67: mov    rbx,rdi
    0x231bd6a: call   1ef4390 <GameCore::Definition::EmergencyText::GetTypeName() const@plt>
    0x231bd6f: mov    rdi,rbx
    0x231bd72: mov    rsi,r14
    0x231bd75: mov    rdx,rax
    0x231bd78: add    rsp,0x8
    0x231bd7c: pop    rbx
    0x231bd7d: pop    r14
    0x231bd7f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231bd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyTextCollectionBuilder
// XP2 pending 0x21f77f0
GameCore::Definition::EmergencyText * GameCore::Definition::EmergencyTextCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f77f0: push   r14
    0x21f77f2: push   rbx
    0x21f77f3: push   rax
    0x21f77f4: mov    rbx,rdi
    0x21f77f7: mov    edi,0x88
    0x21f77fc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f7801: mov    r14,rax
    0x21f7804: xorps  xmm0,xmm0
    0x21f7807: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f780c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f7811: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f7816: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f781b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f7820: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f7825: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f782a: movaps XMMWORD PTR [r14],xmm0
    0x21f782e: mov    QWORD PTR [r14+0x80],0x0
    0x21f7839: mov    rdi,r14
    0x21f783c: call   1e0a6e0 <GameCore::Definition::EmergencyText::EmergencyText()@plt>
    0x21f7841: mov    rax,QWORD PTR [rbx]
    0x21f7844: xor    esi,esi
    0x21f7846: mov    rdi,rbx
    0x21f7849: call   QWORD PTR [rax+0xf8]
    0x21f784f: mov    rdi,r14
    0x21f7852: mov    esi,eax
    0x21f7854: call   1fa2c00 <GameCore::Definition::EmergencyText::SetDatabaseRowId(int)@plt>
    0x21f7859: mov    rax,QWORD PTR [rbx]
    0x21f785c: mov    esi,0x1
    0x21f7861: mov    rdi,rbx
    0x21f7864: call   QWORD PTR [rax+0xd0]
    0x21f786a: cmp    eax,0x5
    0x21f786d: jne    21f7876
    0x21f786f: xor    esi,esi
    0x21f7871: mov    rdi,r14
    0x21f7874: jmp    21f788d
    0x21f7876: mov    rax,QWORD PTR [rbx]
    0x21f7879: mov    esi,0x1
    0x21f787e: mov    rdi,rbx
    0x21f7881: call   QWORD PTR [rax+0xe8]
    0x21f7887: mov    rdi,r14
    0x21f788a: mov    rsi,rax
    0x21f788d: call   1ea1640 <GameCore::Definition::EmergencyText::SetDescription(char const*)@plt>
    0x21f7892: mov    rax,QWORD PTR [rbx]
    0x21f7895: mov    esi,0x2
    0x21f789a: mov    rdi,rbx
    0x21f789d: call   QWORD PTR [rax+0xd0]
    0x21f78a3: cmp    eax,0x5
    0x21f78a6: jne    21f78af
    0x21f78a8: xor    esi,esi
    0x21f78aa: mov    rdi,r14
    0x21f78ad: jmp    21f78c6
    0x21f78af: mov    rax,QWORD PTR [rbx]
    0x21f78b2: mov    esi,0x2
    0x21f78b7: mov    rdi,rbx
    0x21f78ba: call   QWORD PTR [rax+0xe8]
    0x21f78c0: mov    rdi,r14
    0x21f78c3: mov    rsi,rax
    0x21f78c6: call   1e3e8c0 <GameCore::Definition::EmergencyText::SetDescriptionShorter(char const*)@plt>
    0x21f78cb: mov    rax,QWORD PTR [rbx]
    0x21f78ce: mov    esi,0x3
    0x21f78d3: mov    rdi,rbx
    0x21f78d6: call   QWORD PTR [rax+0xd0]
    0x21f78dc: cmp    eax,0x5
    0x21f78df: jne    21f78e8
    0x21f78e1: xor    esi,esi
    0x21f78e3: mov    rdi,r14
    0x21f78e6: jmp    21f78ff
    0x21f78e8: mov    rax,QWORD PTR [rbx]
    0x21f78eb: mov    esi,0x3
    0x21f78f0: mov    rdi,rbx
    0x21f78f3: call   QWORD PTR [rax+0xe8]
    0x21f78f9: mov    rdi,r14
    0x21f78fc: mov    rsi,rax
    0x21f78ff: call   1f48960 <GameCore::Definition::EmergencyText::SetExtraEffects(char const*)@plt>
    0x21f7904: mov    rax,QWORD PTR [rbx]
    0x21f7907: mov    esi,0x4
    0x21f790c: mov    rdi,rbx
    0x21f790f: call   QWORD PTR [rax+0xd0]
    0x21f7915: cmp    eax,0x5
    0x21f7918: jne    21f7921
    0x21f791a: xor    esi,esi
    0x21f791c: mov    rdi,r14
    0x21f791f: jmp    21f7938
    0x21f7921: mov    rax,QWORD PTR [rbx]
    0x21f7924: mov    esi,0x4
    0x21f7929: mov    rdi,rbx
    0x21f792c: call   QWORD PTR [rax+0xe8]
    0x21f7932: mov    rdi,r14
    0x21f7935: mov    rsi,rax
    0x21f7938: call   1ef0e00 <GameCore::Definition::EmergencyText::SetExtraFailureRewards(char const*)@plt>
    0x21f793d: mov    rax,QWORD PTR [rbx]
    0x21f7940: mov    esi,0x5
    0x21f7945: mov    rdi,rbx
    0x21f7948: call   QWORD PTR [rax+0xd0]
    0x21f794e: cmp    eax,0x5
    0x21f7951: jne    21f795a
    0x21f7953: xor    esi,esi
    0x21f7955: mov    rdi,r14
    0x21f7958: jmp    21f7971
    0x21f795a: mov    rax,QWORD PTR [rbx]
    0x21f795d: mov    esi,0x5
    0x21f7962: mov    rdi,rbx
    0x21f7965: call   QWORD PTR [rax+0xe8]
    0x21f796b: mov    rdi,r14
    0x21f796e: mov    rsi,rax
    0x21f7971: call   1ed6e40 <GameCore::Definition::EmergencyText::SetExtraRewards(char const*)@plt>
    0x21f7976: mov    rax,QWORD PTR [rbx]
    0x21f7979: mov    esi,0x6
    0x21f797e: mov    rdi,rbx
    0x21f7981: call   QWORD PTR [rax+0xd0]
    0x21f7987: cmp    eax,0x5
    0x21f798a: jne    21f7993
    0x21f798c: xor    esi,esi
    0x21f798e: mov    rdi,r14
    0x21f7991: jmp    21f79aa
    0x21f7993: mov    rax,QWORD PTR [rbx]
    0x21f7996: mov    esi,0x6
    0x21f799b: mov    rdi,rbx
    0x21f799e: call   QWORD PTR [rax+0xe8]
    0x21f79a4: mov    rdi,r14
    0x21f79a7: mov    rsi,rax
    0x21f79aa: call   1f7cc60 <GameCore::Definition::EmergencyText::SetFlavor(char const*)@plt>
    0x21f79af: mov    rax,QWORD PTR [rbx]
    0x21f79b2: mov    esi,0x7
    0x21f79b7: mov    rdi,rbx
    0x21f79ba: call   QWORD PTR [rax+0xe8]
    0x21f79c0: mov    rdi,r14
    0x21f79c3: mov    rsi,rax
    0x21f79c6: call   1f0fc50 <GameCore::Definition::EmergencyText::SetType(char const*)@plt>
    0x21f79cb: mov    rax,r14
    0x21f79ce: add    rsp,0x8
    0x21f79d2: pop    rbx
    0x21f79d3: pop    r14
    0x21f79d5: ret
    0x21f79d6: mov    rbx,rax
    0x21f79d9: mov    rdi,r14
    0x21f79dc: call   1e79f60 <operator delete(void*)@plt>
    0x21f79e1: mov    rdi,rbx
    0x21f79e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f77f0";
}
// XP2 pending 0x21f79f0
const char * GameCore::Definition::EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f79f0: lea    rax,[rip+0xc42c15]        # 2e3a60c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x49ec>
    0x21f79f7: ret
    */
    throw "TODO: reconstruct 0x21f79f0";
}
// XP2 pending 0x21f7a00
const char * GameCore::Definition::EmergencyTextCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f7a00: lea    rax,[rip+0xc42c29]        # 2e3a630 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4a10>
    0x21f7a07: ret
    */
    throw "TODO: reconstruct 0x21f7a00";
}
#endif // XP2 scaffold
