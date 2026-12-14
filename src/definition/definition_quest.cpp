
#if 0 // XP2 scaffold
// GameCore::Definition::Quest
// XP2 pending 0x2244210
GameCore::Definition::Quest::Quest() {
    /* XP2 assembly
    0x2244210: push   rbp
    0x2244211: push   r15
    0x2244213: push   r14
    0x2244215: push   r13
    0x2244217: push   r12
    0x2244219: push   rbx
    0x224421a: sub    rsp,0x18
    0x224421e: mov    rbx,rdi
    0x2244221: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244226: mov    rax,QWORD PTR [rip+0x18d9773]        # 3b1d9a0 <vtable for GameCore::Definition::Quest+0xf6eb8>
    0x224422d: add    rax,0x10
    0x2244231: mov    QWORD PTR [rbx],rax
    0x2244234: lea    r14,[rbx+0x20]
    0x2244238: mov    rdi,r14
    0x224423b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244240: lea    rbp,[rbx+0x28]
    0x2244244: mov    rdi,rbp
    0x2244247: mov    QWORD PTR [rsp+0x10],r14
    0x224424c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244251: lea    r12,[rbx+0x30]
    0x2244255: mov    rdi,r12
    0x2244258: mov    QWORD PTR [rsp+0x8],rbp
    0x224425d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244262: lea    r13,[rbx+0x38]
    0x2244266: mov    rdi,r13
    0x2244269: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224426e: lea    rbp,[rbx+0x40]
    0x2244272: mov    rdi,rbp
    0x2244275: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224427a: lea    r14,[rbx+0x48]
    0x224427e: mov    rdi,r14
    0x2244281: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2244286: lea    r15,[rbx+0x58]
    0x224428a: mov    rdi,r15
    0x224428d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2244292: lea    rdi,[rbx+0x68]
    0x2244296: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224429b: add    rsp,0x18
    0x224429f: pop    rbx
    0x22442a0: pop    r12
    0x22442a2: pop    r13
    0x22442a4: pop    r14
    0x22442a6: pop    r15
    0x22442a8: pop    rbp
    0x22442a9: ret
    0x22442aa: mov    QWORD PTR [rsp],rax
    0x22442ae: mov    rdi,r15
    0x22442b1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22442b6: jmp    22442bc
    0x22442b8: mov    QWORD PTR [rsp],rax
    0x22442bc: mov    rdi,r14
    0x22442bf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22442c4: jmp    22442ca
    0x22442c6: mov    QWORD PTR [rsp],rax
    0x22442ca: mov    rdi,rbp
    0x22442cd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442d2: jmp    22442d8
    0x22442d4: mov    QWORD PTR [rsp],rax
    0x22442d8: mov    rdi,r13
    0x22442db: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442e0: jmp    22442e6
    0x22442e2: mov    QWORD PTR [rsp],rax
    0x22442e6: mov    rdi,r12
    0x22442e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442ee: mov    rdi,QWORD PTR [rsp+0x8]
    0x22442f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442f8: mov    rdi,QWORD PTR [rsp+0x10]
    0x22442fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244302: mov    rdi,rbx
    0x2244305: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224430a: mov    rdi,QWORD PTR [rsp]
    0x224430e: call   1f76d40 <_Unwind_Resume@plt>
    0x2244313: mov    QWORD PTR [rsp],rax
    0x2244317: jmp    22442ee
    0x2244319: mov    QWORD PTR [rsp],rax
    0x224431d: jmp    22442f8
    0x224431f: mov    QWORD PTR [rsp],rax
    0x2244323: jmp    2244302
    */
    throw "TODO: reconstruct 0x2244210";
}
// XP2 pending 0x227f050
GameCore::Definition::Quest::~Quest() {
    /* XP2 assembly
    0x227f050: push   rbx
    0x227f051: mov    rbx,rdi
    0x227f054: mov    rax,QWORD PTR [rip+0x189e945]        # 3b1d9a0 <vtable for GameCore::Definition::Quest+0xf6eb8>
    0x227f05b: add    rax,0x10
    0x227f05f: mov    QWORD PTR [rbx],rax
    0x227f062: lea    rdi,[rbx+0x68]
    0x227f066: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f06b: lea    rdi,[rbx+0x58]
    0x227f06f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f074: lea    rdi,[rbx+0x48]
    0x227f078: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f07d: lea    rdi,[rbx+0x40]
    0x227f081: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f086: lea    rdi,[rbx+0x38]
    0x227f08a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f08f: lea    rdi,[rbx+0x30]
    0x227f093: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f098: lea    rdi,[rbx+0x28]
    0x227f09c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f0a1: lea    rdi,[rbx+0x20]
    0x227f0a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f0aa: mov    rdi,rbx
    0x227f0ad: pop    rbx
    0x227f0ae: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f050";
}
// XP2 pending 0x227f0c0
GameCore::Definition::Quest::~Quest() {
    /* XP2 assembly
    0x227f0c0: push   rbx
    0x227f0c1: mov    rbx,rdi
    0x227f0c4: call   1f4c3c0 <GameCore::Definition::Quest::~Quest()@plt>
    0x227f0c9: mov    rdi,rbx
    0x227f0cc: pop    rbx
    0x227f0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f0c0";
}
// XP2 pending 0x2244330
void GameCore::Definition::Quest::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2244330: mov    DWORD PTR [rdi+0x10],esi
    0x2244333: ret
    */
    throw "TODO: reconstruct 0x2244330";
}
// XP2 pending 0x22f5940
void GameCore::Definition::Quest::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f5940: mov    DWORD PTR [rdi+0x14],esi
    0x22f5943: ret
    */
    throw "TODO: reconstruct 0x22f5940";
}
// XP2 pending 0x231d870
const char * GameCore::Definition::Quest::GetTypeName() const {
    /* XP2 assembly
    0x231d870: add    rdi,0x38
    0x231d874: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d870";
}
// XP2 pending 0x2c95770
const char * GameCore::Definition::Quest::GetDescription() const {
    /* XP2 assembly
    0x2c95770: add    rdi,0x20
    0x2c95774: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2c95770";
}
// XP2 pending 0x22079c0
void GameCore::Definition::Quest::SetDescription(const char * description) {
    /* XP2 assembly
    0x22079c0: add    rdi,0x20
    0x22079c4: test   rsi,rsi
    0x22079c7: je     22079ce
    0x22079c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22079ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22079c0";
}
// XP2 pending 0x22079e0
void GameCore::Definition::Quest::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x22079e0: add    rdi,0x28
    0x22079e4: test   rsi,rsi
    0x22079e7: je     22079ee
    0x22079e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22079ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22079e0";
}
// XP2 pending 0x2c970a0
const char * GameCore::Definition::Quest::GetInstanceDescription() const {
    /* XP2 assembly
    0x2c970a0: push   rbx
    0x2c970a1: mov    rbx,rdi
    0x2c970a4: add    rbx,0x48
    0x2c970a8: mov    rdi,rbx
    0x2c970ab: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2c970b0: test   al,al
    0x2c970b2: je     2c970c5
    0x2c970b4: mov    rdi,rbx
    0x2c970b7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2c970bc: mov    rdi,rax
    0x2c970bf: pop    rbx
    0x2c970c0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c970c5: xor    eax,eax
    0x2c970c7: pop    rbx
    0x2c970c8: ret
    */
    throw "TODO: reconstruct 0x2c970a0";
}
// XP2 pending 0x2207a00
void GameCore::Definition::Quest::SetInstanceDescription(const char * instanceDescription) {
    /* XP2 assembly
    0x2207a00: push   r14
    0x2207a02: push   rbx
    0x2207a03: push   rax
    0x2207a04: mov    rbx,rdi
    0x2207a07: test   rsi,rsi
    0x2207a0a: je     2207a36
    0x2207a0c: mov    r14,rsp
    0x2207a0f: mov    rdi,r14
    0x2207a12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2207a17: add    rbx,0x48
    0x2207a1b: mov    rdi,rbx
    0x2207a1e: mov    rsi,r14
    0x2207a21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2207a26: mov    rdi,rsp
    0x2207a29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207a2e: add    rsp,0x8
    0x2207a32: pop    rbx
    0x2207a33: pop    r14
    0x2207a35: ret
    0x2207a36: add    rbx,0x48
    0x2207a3a: mov    rdi,rbx
    0x2207a3d: add    rsp,0x8
    0x2207a41: pop    rbx
    0x2207a42: pop    r14
    0x2207a44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2207a49: mov    rbx,rax
    0x2207a4c: mov    rdi,rsp
    0x2207a4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207a54: mov    rdi,rbx
    0x2207a57: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207a00";
}
// XP2 pending 0x2207a60
void GameCore::Definition::Quest::SetInstanceName(const char * instanceName) {
    /* XP2 assembly
    0x2207a60: push   r14
    0x2207a62: push   rbx
    0x2207a63: push   rax
    0x2207a64: mov    rbx,rdi
    0x2207a67: test   rsi,rsi
    0x2207a6a: je     2207a96
    0x2207a6c: mov    r14,rsp
    0x2207a6f: mov    rdi,r14
    0x2207a72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2207a77: add    rbx,0x58
    0x2207a7b: mov    rdi,rbx
    0x2207a7e: mov    rsi,r14
    0x2207a81: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2207a86: mov    rdi,rsp
    0x2207a89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207a8e: add    rsp,0x8
    0x2207a92: pop    rbx
    0x2207a93: pop    r14
    0x2207a95: ret
    0x2207a96: add    rbx,0x58
    0x2207a9a: mov    rdi,rbx
    0x2207a9d: add    rsp,0x8
    0x2207aa1: pop    rbx
    0x2207aa2: pop    r14
    0x2207aa4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2207aa9: mov    rbx,rax
    0x2207aac: mov    rdi,rsp
    0x2207aaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207ab4: mov    rdi,rbx
    0x2207ab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207a60";
}
// XP2 pending 0x2207ac0
void GameCore::Definition::Quest::SetInstanceReward(const char * instanceReward) {
    /* XP2 assembly
    0x2207ac0: push   r14
    0x2207ac2: push   rbx
    0x2207ac3: push   rax
    0x2207ac4: mov    rbx,rdi
    0x2207ac7: test   rsi,rsi
    0x2207aca: je     2207af6
    0x2207acc: mov    r14,rsp
    0x2207acf: mov    rdi,r14
    0x2207ad2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2207ad7: add    rbx,0x68
    0x2207adb: mov    rdi,rbx
    0x2207ade: mov    rsi,r14
    0x2207ae1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2207ae6: mov    rdi,rsp
    0x2207ae9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207aee: add    rsp,0x8
    0x2207af2: pop    rbx
    0x2207af3: pop    r14
    0x2207af5: ret
    0x2207af6: add    rbx,0x68
    0x2207afa: mov    rdi,rbx
    0x2207afd: add    rsp,0x8
    0x2207b01: pop    rbx
    0x2207b02: pop    r14
    0x2207b04: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2207b09: mov    rbx,rax
    0x2207b0c: mov    rdi,rsp
    0x2207b0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2207b14: mov    rdi,rbx
    0x2207b17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207ac0";
}
// XP2 pending 0x2207b20
void GameCore::Definition::Quest::SetName(const char * name) {
    /* XP2 assembly
    0x2207b20: add    rdi,0x30
    0x2207b24: test   rsi,rsi
    0x2207b27: je     2207b2e
    0x2207b29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207b2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207b20";
}
// XP2 pending 0x2207b40
void GameCore::Definition::Quest::SetQuestType(const char * questType) {
    /* XP2 assembly
    0x2207b40: push   r14
    0x2207b42: push   rbx
    0x2207b43: push   rax
    0x2207b44: mov    rbx,rsi
    0x2207b47: mov    r14,rdi
    0x2207b4a: lea    rdi,[r14+0x38]
    0x2207b4e: test   rbx,rbx
    0x2207b51: je     2207b65
    0x2207b53: mov    rsi,rbx
    0x2207b56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207b5b: mov    rdi,rbx
    0x2207b5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207b63: jmp    2207b6c
    0x2207b65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2207b6a: xor    eax,eax
    0x2207b6c: mov    DWORD PTR [r14+0x18],eax
    0x2207b70: add    rsp,0x8
    0x2207b74: pop    rbx
    0x2207b75: pop    r14
    0x2207b77: ret
    */
    throw "TODO: reconstruct 0x2207b40";
}
// XP2 pending 0x2207b80
void GameCore::Definition::Quest::SetReward(const char * reward) {
    /* XP2 assembly
    0x2207b80: add    rdi,0x40
    0x2207b84: test   rsi,rsi
    0x2207b87: je     2207b8e
    0x2207b89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207b8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207b80";
}
// XP2 pending 0x231d840
void GameCore::Definition::Quest::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d840: push   r14
    0x231d842: push   rbx
    0x231d843: push   rax
    0x231d844: mov    r14,rsi
    0x231d847: mov    rbx,rdi
    0x231d84a: call   1e1eb00 <GameCore::Definition::Quest::GetTypeName() const@plt>
    0x231d84f: mov    rdi,rbx
    0x231d852: mov    rsi,r14
    0x231d855: mov    rdx,rax
    0x231d858: add    rsp,0x8
    0x231d85c: pop    rbx
    0x231d85d: pop    r14
    0x231d85f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::QuestCollectionBuilder
// XP2 pending 0x2207ba0
GameCore::Definition::Quest * GameCore::Definition::QuestCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ba0: push   r14
    0x2207ba2: push   rbx
    0x2207ba3: push   rax
    0x2207ba4: mov    rbx,rdi
    0x2207ba7: mov    edi,0x78
    0x2207bac: call   1e72570 <operator new(unsigned long)@plt>
    0x2207bb1: mov    r14,rax
    0x2207bb4: xorps  xmm0,xmm0
    0x2207bb7: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2207bbc: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2207bc1: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2207bc6: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2207bcb: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2207bd0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2207bd5: movaps XMMWORD PTR [r14],xmm0
    0x2207bd9: mov    QWORD PTR [r14+0x70],0x0
    0x2207be1: mov    rdi,r14
    0x2207be4: call   1e89940 <GameCore::Definition::Quest::Quest()@plt>
    0x2207be9: mov    rax,QWORD PTR [rbx]
    0x2207bec: xor    esi,esi
    0x2207bee: mov    rdi,rbx
    0x2207bf1: call   QWORD PTR [rax+0xf8]
    0x2207bf7: mov    rdi,r14
    0x2207bfa: mov    esi,eax
    0x2207bfc: call   1f60a10 <GameCore::Definition::Quest::SetDatabaseRowId(int)@plt>
    0x2207c01: mov    rax,QWORD PTR [rbx]
    0x2207c04: mov    esi,0x1
    0x2207c09: mov    rdi,rbx
    0x2207c0c: call   QWORD PTR [rax+0xe8]
    0x2207c12: mov    rdi,r14
    0x2207c15: mov    rsi,rax
    0x2207c18: call   1e93910 <GameCore::Definition::Quest::SetDescription(char const*)@plt>
    0x2207c1d: mov    rax,QWORD PTR [rbx]
    0x2207c20: mov    esi,0x2
    0x2207c25: mov    rdi,rbx
    0x2207c28: call   QWORD PTR [rax+0xe8]
    0x2207c2e: mov    rdi,r14
    0x2207c31: mov    rsi,rax
    0x2207c34: call   1e06980 <GameCore::Definition::Quest::SetIconString(char const*)@plt>
    0x2207c39: mov    rax,QWORD PTR [rbx]
    0x2207c3c: mov    esi,0x3
    0x2207c41: mov    rdi,rbx
    0x2207c44: call   QWORD PTR [rax+0xd0]
    0x2207c4a: cmp    eax,0x5
    0x2207c4d: jne    2207c56
    0x2207c4f: xor    esi,esi
    0x2207c51: mov    rdi,r14
    0x2207c54: jmp    2207c6d
    0x2207c56: mov    rax,QWORD PTR [rbx]
    0x2207c59: mov    esi,0x3
    0x2207c5e: mov    rdi,rbx
    0x2207c61: call   QWORD PTR [rax+0xe8]
    0x2207c67: mov    rdi,r14
    0x2207c6a: mov    rsi,rax
    0x2207c6d: call   1e783a0 <GameCore::Definition::Quest::SetInstanceDescription(char const*)@plt>
    0x2207c72: mov    rax,QWORD PTR [rbx]
    0x2207c75: mov    esi,0x4
    0x2207c7a: mov    rdi,rbx
    0x2207c7d: call   QWORD PTR [rax+0xd0]
    0x2207c83: cmp    eax,0x5
    0x2207c86: jne    2207c8f
    0x2207c88: xor    esi,esi
    0x2207c8a: mov    rdi,r14
    0x2207c8d: jmp    2207ca6
    0x2207c8f: mov    rax,QWORD PTR [rbx]
    0x2207c92: mov    esi,0x4
    0x2207c97: mov    rdi,rbx
    0x2207c9a: call   QWORD PTR [rax+0xe8]
    0x2207ca0: mov    rdi,r14
    0x2207ca3: mov    rsi,rax
    0x2207ca6: call   1f4fde0 <GameCore::Definition::Quest::SetInstanceName(char const*)@plt>
    0x2207cab: mov    rax,QWORD PTR [rbx]
    0x2207cae: mov    esi,0x5
    0x2207cb3: mov    rdi,rbx
    0x2207cb6: call   QWORD PTR [rax+0xd0]
    0x2207cbc: cmp    eax,0x5
    0x2207cbf: jne    2207cc8
    0x2207cc1: xor    esi,esi
    0x2207cc3: mov    rdi,r14
    0x2207cc6: jmp    2207cdf
    0x2207cc8: mov    rax,QWORD PTR [rbx]
    0x2207ccb: mov    esi,0x5
    0x2207cd0: mov    rdi,rbx
    0x2207cd3: call   QWORD PTR [rax+0xe8]
    0x2207cd9: mov    rdi,r14
    0x2207cdc: mov    rsi,rax
    0x2207cdf: call   1f01c00 <GameCore::Definition::Quest::SetInstanceReward(char const*)@plt>
    0x2207ce4: mov    rax,QWORD PTR [rbx]
    0x2207ce7: mov    esi,0x6
    0x2207cec: mov    rdi,rbx
    0x2207cef: call   QWORD PTR [rax+0xe8]
    0x2207cf5: mov    rdi,r14
    0x2207cf8: mov    rsi,rax
    0x2207cfb: call   1ee1380 <GameCore::Definition::Quest::SetName(char const*)@plt>
    0x2207d00: mov    rax,QWORD PTR [rbx]
    0x2207d03: mov    esi,0x7
    0x2207d08: mov    rdi,rbx
    0x2207d0b: call   QWORD PTR [rax+0xe8]
    0x2207d11: mov    rdi,r14
    0x2207d14: mov    rsi,rax
    0x2207d17: call   1ef6cf0 <GameCore::Definition::Quest::SetQuestType(char const*)@plt>
    0x2207d1c: mov    rax,QWORD PTR [rbx]
    0x2207d1f: mov    esi,0x8
    0x2207d24: mov    rdi,rbx
    0x2207d27: call   QWORD PTR [rax+0xe8]
    0x2207d2d: mov    rdi,r14
    0x2207d30: mov    rsi,rax
    0x2207d33: call   1e55660 <GameCore::Definition::Quest::SetReward(char const*)@plt>
    0x2207d38: mov    rax,r14
    0x2207d3b: add    rsp,0x8
    0x2207d3f: pop    rbx
    0x2207d40: pop    r14
    0x2207d42: ret
    0x2207d43: mov    rbx,rax
    0x2207d46: mov    rdi,r14
    0x2207d49: call   1e79f60 <operator delete(void*)@plt>
    0x2207d4e: mov    rdi,rbx
    0x2207d51: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207ba0";
}
// XP2 pending 0x2207d60
const char * GameCore::Definition::QuestCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207d60: lea    rax,[rip+0xc37b9c]        # 2e3f903 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9ce3>
    0x2207d67: ret
    */
    throw "TODO: reconstruct 0x2207d60";
}
// XP2 pending 0x2207d70
const char * GameCore::Definition::QuestCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207d70: lea    rax,[rip+0xc37ba8]        # 2e3f91f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9cff>
    0x2207d77: ret
    */
    throw "TODO: reconstruct 0x2207d70";
}
#endif // XP2 scaffold
