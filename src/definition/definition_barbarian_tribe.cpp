
#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe
// XP2 pending 0x2221f40
GameCore::Definition::BarbarianTribe::BarbarianTribe() {
    /* XP2 assembly
    0x2221f40: push   rbp
    0x2221f41: push   r15
    0x2221f43: push   r14
    0x2221f45: push   r13
    0x2221f47: push   r12
    0x2221f49: push   rbx
    0x2221f4a: sub    rsp,0x38
    0x2221f4e: mov    rbx,rdi
    0x2221f51: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221f56: mov    rax,QWORD PTR [rip+0x18f729b]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x2221f5d: add    rax,0x10
    0x2221f61: mov    QWORD PTR [rbx],rax
    0x2221f64: lea    rbp,[rbx+0x30]
    0x2221f68: mov    rdi,rbp
    0x2221f6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f70: lea    r15,[rbx+0x38]
    0x2221f74: mov    rdi,r15
    0x2221f77: mov    QWORD PTR [rsp+0x30],rbp
    0x2221f7c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f81: lea    r12,[rbx+0x40]
    0x2221f85: mov    rdi,r12
    0x2221f88: mov    QWORD PTR [rsp+0x28],r15
    0x2221f8d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f92: lea    r14,[rbx+0x48]
    0x2221f96: mov    rdi,r14
    0x2221f99: mov    QWORD PTR [rsp+0x20],r12
    0x2221f9e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fa3: lea    r13,[rbx+0x50]
    0x2221fa7: mov    rdi,r13
    0x2221faa: mov    QWORD PTR [rsp+0x18],r14
    0x2221faf: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fb4: lea    rbp,[rbx+0x58]
    0x2221fb8: mov    rdi,rbp
    0x2221fbb: mov    QWORD PTR [rsp+0x10],r13
    0x2221fc0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fc5: mov    QWORD PTR [rsp+0x8],rbp
    0x2221fca: lea    rbp,[rbx+0x60]
    0x2221fce: mov    rdi,rbp
    0x2221fd1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fd6: lea    r12,[rbx+0x68]
    0x2221fda: mov    rdi,r12
    0x2221fdd: mov    QWORD PTR [rsp],rbp
    0x2221fe1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fe6: lea    r13,[rbx+0x70]
    0x2221fea: mov    rdi,r13
    0x2221fed: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221ff2: lea    rbp,[rbx+0x78]
    0x2221ff6: mov    rdi,rbp
    0x2221ff9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221ffe: lea    r14,[rbx+0x88]
    0x2222005: mov    rdi,r14
    0x2222008: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222200d: lea    rdi,[rbx+0x98]
    0x2222014: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2222019: lea    rdi,[rbx+0xb0]
    0x2222020: call   1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x2222025: add    rbx,0xd0
    0x222202c: mov    rdi,rbx
    0x222202f: add    rsp,0x38
    0x2222033: pop    rbx
    0x2222034: pop    r12
    0x2222036: pop    r13
    0x2222038: pop    r14
    0x222203a: pop    r15
    0x222203c: pop    rbp
    0x222203d: jmp    1e6c470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::DefinitionReferenceCollection()@plt>
    0x2222042: mov    r15,rax
    0x2222045: mov    rdi,r14
    0x2222048: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222204d: jmp    2222052
    0x222204f: mov    r15,rax
    0x2222052: mov    rdi,rbp
    0x2222055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222205a: jmp    222205f
    0x222205c: mov    r15,rax
    0x222205f: mov    rdi,r13
    0x2222062: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222067: jmp    222206c
    0x2222069: mov    r15,rax
    0x222206c: mov    rdi,r12
    0x222206f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222074: jmp    2222079
    0x2222076: mov    r15,rax
    0x2222079: mov    rdi,QWORD PTR [rsp]
    0x222207d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222082: mov    rdi,QWORD PTR [rsp+0x8]
    0x2222087: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222208c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2222091: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222096: mov    rdi,QWORD PTR [rsp+0x18]
    0x222209b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220a0: mov    rdi,QWORD PTR [rsp+0x20]
    0x22220a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220aa: mov    rdi,QWORD PTR [rsp+0x28]
    0x22220af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220b4: mov    rdi,QWORD PTR [rsp+0x30]
    0x22220b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220be: mov    rdi,rbx
    0x22220c1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22220c6: mov    rdi,r15
    0x22220c9: call   1f76d40 <_Unwind_Resume@plt>
    0x22220ce: mov    r15,rax
    0x22220d1: jmp    2222082
    0x22220d3: mov    r15,rax
    0x22220d6: jmp    222208c
    0x22220d8: mov    r15,rax
    0x22220db: jmp    2222096
    0x22220dd: mov    r15,rax
    0x22220e0: jmp    22220a0
    0x22220e2: mov    r15,rax
    0x22220e5: jmp    22220aa
    0x22220e7: mov    r15,rax
    0x22220ea: jmp    22220b4
    0x22220ec: mov    r15,rax
    0x22220ef: jmp    22220be
    */
    throw "TODO: reconstruct 0x2221f40";
}
// XP2 pending 0x2278790
GameCore::Definition::BarbarianTribe::~BarbarianTribe() {
    /* XP2 assembly
    0x2278790: push   rbx
    0x2278791: mov    rbx,rdi
    0x2278794: mov    rax,QWORD PTR [rip+0x18a0a5d]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x227879b: add    rax,0x10
    0x227879f: mov    QWORD PTR [rbx],rax
    0x22787a2: lea    rdi,[rbx+0xd0]
    0x22787a9: call   1fa1cc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::~DefinitionReferenceCollection()@plt>
    0x22787ae: lea    rdi,[rbx+0xb0]
    0x22787b5: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x22787ba: lea    rdi,[rbx+0x98]
    0x22787c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787c6: lea    rdi,[rbx+0x88]
    0x22787cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787d2: lea    rdi,[rbx+0x78]
    0x22787d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787db: lea    rdi,[rbx+0x70]
    0x22787df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787e4: lea    rdi,[rbx+0x68]
    0x22787e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ed: lea    rdi,[rbx+0x60]
    0x22787f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787f6: lea    rdi,[rbx+0x58]
    0x22787fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ff: lea    rdi,[rbx+0x50]
    0x2278803: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278808: lea    rdi,[rbx+0x48]
    0x227880c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278811: lea    rdi,[rbx+0x40]
    0x2278815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227881a: lea    rdi,[rbx+0x38]
    0x227881e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278823: lea    rdi,[rbx+0x30]
    0x2278827: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227882c: mov    rdi,rbx
    0x227882f: pop    rbx
    0x2278830: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278790";
}
// XP2 pending 0x2278840
GameCore::Definition::BarbarianTribe::~BarbarianTribe() {
    /* XP2 assembly
    0x2278840: push   rbx
    0x2278841: mov    rbx,rdi
    0x2278844: call   1e745c0 <GameCore::Definition::BarbarianTribe::~BarbarianTribe()@plt>
    0x2278849: mov    rdi,rbx
    0x227884c: pop    rbx
    0x227884d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278840";
}
// XP2 pending 0x22833a0
int32 GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22833a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22833a3: ret
    */
    throw "TODO: reconstruct 0x22833a0";
}
// XP2 pending 0x2222100
void GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2222100: mov    DWORD PTR [rdi+0x10],esi
    0x2222103: ret
    */
    throw "TODO: reconstruct 0x2222100";
}
// XP2 pending 0x22ac0f0
void GameCore::Definition::BarbarianTribe::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ac0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ac0f3: ret
    */
    throw "TODO: reconstruct 0x22ac0f0";
}
// XP2 pending 0x22ac620
uint32 GameCore::Definition::BarbarianTribe::GetTypeHash() const {
    /* XP2 assembly
    0x22ac620: mov    eax,DWORD PTR [rdi+0x18]
    0x22ac623: ret
    */
    throw "TODO: reconstruct 0x22ac620";
}
// XP2 pending 0x231ad30
const char * GameCore::Definition::BarbarianTribe::GetTypeName() const {
    /* XP2 assembly
    0x231ad30: add    rdi,0x70
    0x231ad34: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ad30";
}
// XP2 pending 0x2222110
void GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int32 cityAttackBoldness) {
    /* XP2 assembly
    0x2222110: mov    DWORD PTR [rdi+0x1c],esi
    0x2222113: ret
    */
    throw "TODO: reconstruct 0x2222110";
}
// XP2 pending 0x2829940
const char * GameCore::Definition::BarbarianTribe::GetCityAttackOperation() const {
    /* XP2 assembly
    0x2829940: add    rdi,0x30
    0x2829944: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2829940";
}
// XP2 pending 0x21e9990
void GameCore::Definition::BarbarianTribe::SetCityAttackOperation(const char * cityAttackOperation) {
    /* XP2 assembly
    0x21e9990: add    rdi,0x30
    0x21e9994: test   rsi,rsi
    0x21e9997: je     21e999e
    0x21e9999: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e999e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9990";
}
// XP2 pending 0x21e99b0
void GameCore::Definition::BarbarianTribe::SetDefenderTag(const char * defenderTag) {
    /* XP2 assembly
    0x21e99b0: add    rdi,0x38
    0x21e99b4: test   rsi,rsi
    0x21e99b7: je     21e99be
    0x21e99b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e99be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e99b0";
}
// XP2 pending 0x2222120
void GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool isCoastal) {
    /* XP2 assembly
    0x2222120: mov    al,BYTE PTR [rdi+0xa8]
    0x2222126: and    al,0xfe
    0x2222128: or     al,sil
    0x222212b: mov    BYTE PTR [rdi+0xa8],al
    0x2222131: ret
    */
    throw "TODO: reconstruct 0x2222120";
}
// XP2 pending 0x21e99d0
void GameCore::Definition::BarbarianTribe::SetMeleeTag(const char * meleeTag) {
    /* XP2 assembly
    0x21e99d0: add    rdi,0x40
    0x21e99d4: test   rsi,rsi
    0x21e99d7: je     21e99de
    0x21e99d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e99de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e99d0";
}
// XP2 pending 0x21e99f0
void GameCore::Definition::BarbarianTribe::SetName(const char * name) {
    /* XP2 assembly
    0x21e99f0: push   r14
    0x21e99f2: push   rbx
    0x21e99f3: push   rax
    0x21e99f4: mov    rbx,rdi
    0x21e99f7: test   rsi,rsi
    0x21e99fa: je     21e9a26
    0x21e99fc: mov    r14,rsp
    0x21e99ff: mov    rdi,r14
    0x21e9a02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9a07: add    rbx,0x78
    0x21e9a0b: mov    rdi,rbx
    0x21e9a0e: mov    rsi,r14
    0x21e9a11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9a16: mov    rdi,rsp
    0x21e9a19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9a1e: add    rsp,0x8
    0x21e9a22: pop    rbx
    0x21e9a23: pop    r14
    0x21e9a25: ret
    0x21e9a26: add    rbx,0x78
    0x21e9a2a: mov    rdi,rbx
    0x21e9a2d: add    rsp,0x8
    0x21e9a31: pop    rbx
    0x21e9a32: pop    r14
    0x21e9a34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9a39: mov    rbx,rax
    0x21e9a3c: mov    rdi,rsp
    0x21e9a3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9a44: mov    rdi,rbx
    0x21e9a47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e99f0";
}
// XP2 pending 0x2222140
void GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int32 percentRangedUnits) {
    /* XP2 assembly
    0x2222140: mov    DWORD PTR [rdi+0x20],esi
    0x2222143: ret
    */
    throw "TODO: reconstruct 0x2222140";
}
// XP2 pending 0x2829920
const char * GameCore::Definition::BarbarianTribe::GetRaidingBehaviorTree() const {
    /* XP2 assembly
    0x2829920: add    rdi,0x48
    0x2829924: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2829920";
}
// XP2 pending 0x21e9a50
void GameCore::Definition::BarbarianTribe::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    /* XP2 assembly
    0x21e9a50: add    rdi,0x48
    0x21e9a54: test   rsi,rsi
    0x21e9a57: je     21e9a5e
    0x21e9a59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9a5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9a50";
}
// XP2 pending 0x2222150
void GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int32 raidingBoldness) {
    /* XP2 assembly
    0x2222150: mov    DWORD PTR [rdi+0x24],esi
    0x2222153: ret
    */
    throw "TODO: reconstruct 0x2222150";
}
// XP2 pending 0x21e9a70
void GameCore::Definition::BarbarianTribe::SetRangedTag(const char * rangedTag) {
    /* XP2 assembly
    0x21e9a70: add    rdi,0x50
    0x21e9a74: test   rsi,rsi
    0x21e9a77: je     21e9a7e
    0x21e9a79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9a7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9a70";
}
// XP2 pending 0x21e9a90
void GameCore::Definition::BarbarianTribe::SetRequiredResource(const char * requiredResource) {
    /* XP2 assembly
    0x21e9a90: push   r14
    0x21e9a92: push   rbx
    0x21e9a93: push   rax
    0x21e9a94: mov    rbx,rdi
    0x21e9a97: test   rsi,rsi
    0x21e9a9a: je     21e9ac9
    0x21e9a9c: mov    r14,rsp
    0x21e9a9f: mov    rdi,r14
    0x21e9aa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9aa7: add    rbx,0x88
    0x21e9aae: mov    rdi,rbx
    0x21e9ab1: mov    rsi,r14
    0x21e9ab4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9ab9: mov    rdi,rsp
    0x21e9abc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9ac1: add    rsp,0x8
    0x21e9ac5: pop    rbx
    0x21e9ac6: pop    r14
    0x21e9ac8: ret
    0x21e9ac9: add    rbx,0x88
    0x21e9ad0: mov    rdi,rbx
    0x21e9ad3: add    rsp,0x8
    0x21e9ad7: pop    rbx
    0x21e9ad8: pop    r14
    0x21e9ada: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9adf: mov    rbx,rax
    0x21e9ae2: mov    rdi,rsp
    0x21e9ae5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9aea: mov    rdi,rbx
    0x21e9aed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9a90";
}
// XP2 pending 0x2222160
void GameCore::Definition::BarbarianTribe::SetResourceRange(int32 resourceRange) {
    /* XP2 assembly
    0x2222160: mov    DWORD PTR [rdi+0x28],esi
    0x2222163: ret
    */
    throw "TODO: reconstruct 0x2222160";
}
// XP2 pending 0x2829790
const char * GameCore::Definition::BarbarianTribe::GetScoutingBehaviorTree() const {
    /* XP2 assembly
    0x2829790: add    rdi,0x58
    0x2829794: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2829790";
}
// XP2 pending 0x21e9b00
void GameCore::Definition::BarbarianTribe::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    /* XP2 assembly
    0x21e9b00: add    rdi,0x58
    0x21e9b04: test   rsi,rsi
    0x21e9b07: je     21e9b0e
    0x21e9b09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9b00";
}
// XP2 pending 0x21e9b20
void GameCore::Definition::BarbarianTribe::SetScoutTag(const char * scoutTag) {
    /* XP2 assembly
    0x21e9b20: add    rdi,0x60
    0x21e9b24: test   rsi,rsi
    0x21e9b27: je     21e9b2e
    0x21e9b29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9b20";
}
// XP2 pending 0x21e9b40
void GameCore::Definition::BarbarianTribe::SetSiegeTag(const char * siegeTag) {
    /* XP2 assembly
    0x21e9b40: add    rdi,0x68
    0x21e9b44: test   rsi,rsi
    0x21e9b47: je     21e9b4e
    0x21e9b49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21e9b40";
}
// XP2 pending 0x21e9b60
void GameCore::Definition::BarbarianTribe::SetSupportTag(const char * supportTag) {
    /* XP2 assembly
    0x21e9b60: push   r14
    0x21e9b62: push   rbx
    0x21e9b63: push   rax
    0x21e9b64: mov    rbx,rdi
    0x21e9b67: test   rsi,rsi
    0x21e9b6a: je     21e9b99
    0x21e9b6c: mov    r14,rsp
    0x21e9b6f: mov    rdi,r14
    0x21e9b72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9b77: add    rbx,0x98
    0x21e9b7e: mov    rdi,rbx
    0x21e9b81: mov    rsi,r14
    0x21e9b84: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9b89: mov    rdi,rsp
    0x21e9b8c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9b91: add    rsp,0x8
    0x21e9b95: pop    rbx
    0x21e9b96: pop    r14
    0x21e9b98: ret
    0x21e9b99: add    rbx,0x98
    0x21e9ba0: mov    rdi,rbx
    0x21e9ba3: add    rsp,0x8
    0x21e9ba7: pop    rbx
    0x21e9ba8: pop    r14
    0x21e9baa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9baf: mov    rbx,rax
    0x21e9bb2: mov    rdi,rsp
    0x21e9bb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9bba: mov    rdi,rbx
    0x21e9bbd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9b60";
}
// XP2 pending 0x21e9bd0
void GameCore::Definition::BarbarianTribe::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21e9bd0: push   r14
    0x21e9bd2: push   rbx
    0x21e9bd3: push   rax
    0x21e9bd4: mov    rbx,rsi
    0x21e9bd7: mov    r14,rdi
    0x21e9bda: lea    rdi,[r14+0x70]
    0x21e9bde: test   rbx,rbx
    0x21e9be1: je     21e9bf5
    0x21e9be3: mov    rsi,rbx
    0x21e9be6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9beb: mov    rdi,rbx
    0x21e9bee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e9bf3: jmp    21e9bfc
    0x21e9bf5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e9bfa: xor    eax,eax
    0x21e9bfc: mov    DWORD PTR [r14+0x18],eax
    0x21e9c00: add    rsp,0x8
    0x21e9c04: pop    rbx
    0x21e9c05: pop    r14
    0x21e9c07: ret
    */
    throw "TODO: reconstruct 0x21e9bd0";
}
// XP2 pending 0x2222170
void GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn) {
    /* XP2 assembly
    0x2222170: mov    DWORD PTR [rdi+0x2c],esi
    0x2222173: ret
    */
    throw "TODO: reconstruct 0x2222170";
}
// XP2 pending 0x28299b0
const GameCore::Definition::BarbarianAttackForceReferenceCollection & GameCore::Definition::BarbarianTribe::GetAttackCollection() const {
    /* XP2 assembly
    0x28299b0: lea    rax,[rdi+0xb0]
    0x28299b7: ret
    */
    throw "TODO: reconstruct 0x28299b0";
}
// XP2 pending 0x2283670
void GameCore::Definition::BarbarianTribe::SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283670: add    rdi,0xb0
    0x2283677: jmp    1ebf370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283670";
}
// XP2 pending 0x2283790
void GameCore::Definition::BarbarianTribe::SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference) {
    /* XP2 assembly
    0x2283790: mov    QWORD PTR [rdi+0xc8],rsi
    0x2283797: ret
    */
    throw "TODO: reconstruct 0x2283790";
}
// XP2 pending 0x2283a80
void GameCore::Definition::BarbarianTribe::SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames) {
    /* XP2 assembly
    0x2283a80: add    rdi,0xd0
    0x2283a87: jmp    1fa5890 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283a80";
}
// XP2 pending 0x231ad00
void GameCore::Definition::BarbarianTribe::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ad00: push   r14
    0x231ad02: push   rbx
    0x231ad03: push   rax
    0x231ad04: mov    r14,rsi
    0x231ad07: mov    rbx,rdi
    0x231ad0a: call   1f57140 <GameCore::Definition::BarbarianTribe::GetTypeName() const@plt>
    0x231ad0f: mov    rdi,rbx
    0x231ad12: mov    rsi,r14
    0x231ad15: mov    rdx,rax
    0x231ad18: add    rsp,0x8
    0x231ad1c: pop    rbx
    0x231ad1d: pop    r14
    0x231ad1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ad00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder
// XP2 pending 0x2283370
const char * GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283370: lea    rax,[rip+0xbc187f]        # 2e44bf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xefd6>
    0x2283377: ret
    */
    throw "TODO: reconstruct 0x2283370";
}
// XP2 pending 0x2283430
void GameCore::Definition::BarbarianTribeAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283430: jmp    1f5bfd0 <GameCore::Definition::BarbarianTribe::SetAttackCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeCollectionBuilder
// XP2 pending 0x21e9c10
GameCore::Definition::BarbarianTribe * GameCore::Definition::BarbarianTribeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e9c10: push   r14
    0x21e9c12: push   rbx
    0x21e9c13: push   rax
    0x21e9c14: mov    rbx,rdi
    0x21e9c17: mov    edi,0xe8
    0x21e9c1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e9c21: mov    r14,rax
    0x21e9c24: xorps  xmm0,xmm0
    0x21e9c27: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x21e9c2f: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x21e9c37: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21e9c3f: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21e9c47: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21e9c4f: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21e9c57: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21e9c5c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21e9c61: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21e9c66: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e9c6b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e9c70: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e9c75: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e9c7a: movaps XMMWORD PTR [r14],xmm0
    0x21e9c7e: mov    QWORD PTR [r14+0xe0],0x0
    0x21e9c89: mov    rdi,r14
    0x21e9c8c: call   1e88040 <GameCore::Definition::BarbarianTribe::BarbarianTribe()@plt>
    0x21e9c91: mov    rax,QWORD PTR [rbx]
    0x21e9c94: xor    esi,esi
    0x21e9c96: mov    rdi,rbx
    0x21e9c99: call   QWORD PTR [rax+0xf8]
    0x21e9c9f: mov    rdi,r14
    0x21e9ca2: mov    esi,eax
    0x21e9ca4: call   1f6cf20 <GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int)@plt>
    0x21e9ca9: mov    rax,QWORD PTR [rbx]
    0x21e9cac: mov    esi,0x1
    0x21e9cb1: mov    rdi,rbx
    0x21e9cb4: call   QWORD PTR [rax+0xf8]
    0x21e9cba: mov    rdi,r14
    0x21e9cbd: mov    esi,eax
    0x21e9cbf: call   1e4e1c0 <GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int)@plt>
    0x21e9cc4: mov    rax,QWORD PTR [rbx]
    0x21e9cc7: mov    esi,0x2
    0x21e9ccc: mov    rdi,rbx
    0x21e9ccf: call   QWORD PTR [rax+0xe8]
    0x21e9cd5: mov    rdi,r14
    0x21e9cd8: mov    rsi,rax
    0x21e9cdb: call   1f55600 <GameCore::Definition::BarbarianTribe::SetCityAttackOperation(char const*)@plt>
    0x21e9ce0: mov    rax,QWORD PTR [rbx]
    0x21e9ce3: mov    esi,0x3
    0x21e9ce8: mov    rdi,rbx
    0x21e9ceb: call   QWORD PTR [rax+0xe8]
    0x21e9cf1: mov    rdi,r14
    0x21e9cf4: mov    rsi,rax
    0x21e9cf7: call   1ecf790 <GameCore::Definition::BarbarianTribe::SetDefenderTag(char const*)@plt>
    0x21e9cfc: mov    rax,QWORD PTR [rbx]
    0x21e9cff: mov    esi,0x4
    0x21e9d04: mov    rdi,rbx
    0x21e9d07: call   QWORD PTR [rax+0xf0]
    0x21e9d0d: movzx  esi,al
    0x21e9d10: mov    rdi,r14
    0x21e9d13: call   1e6cb60 <GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool)@plt>
    0x21e9d18: mov    rax,QWORD PTR [rbx]
    0x21e9d1b: mov    esi,0x5
    0x21e9d20: mov    rdi,rbx
    0x21e9d23: call   QWORD PTR [rax+0xe8]
    0x21e9d29: mov    rdi,r14
    0x21e9d2c: mov    rsi,rax
    0x21e9d2f: call   1dff210 <GameCore::Definition::BarbarianTribe::SetMeleeTag(char const*)@plt>
    0x21e9d34: mov    rax,QWORD PTR [rbx]
    0x21e9d37: mov    esi,0x6
    0x21e9d3c: mov    rdi,rbx
    0x21e9d3f: call   QWORD PTR [rax+0xd0]
    0x21e9d45: cmp    eax,0x5
    0x21e9d48: jne    21e9d51
    0x21e9d4a: xor    esi,esi
    0x21e9d4c: mov    rdi,r14
    0x21e9d4f: jmp    21e9d68
    0x21e9d51: mov    rax,QWORD PTR [rbx]
    0x21e9d54: mov    esi,0x6
    0x21e9d59: mov    rdi,rbx
    0x21e9d5c: call   QWORD PTR [rax+0xe8]
    0x21e9d62: mov    rdi,r14
    0x21e9d65: mov    rsi,rax
    0x21e9d68: call   1f89d60 <GameCore::Definition::BarbarianTribe::SetName(char const*)@plt>
    0x21e9d6d: mov    rax,QWORD PTR [rbx]
    0x21e9d70: mov    esi,0x7
    0x21e9d75: mov    rdi,rbx
    0x21e9d78: call   QWORD PTR [rax+0xf8]
    0x21e9d7e: mov    rdi,r14
    0x21e9d81: mov    esi,eax
    0x21e9d83: call   1e29c20 <GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int)@plt>
    0x21e9d88: mov    rax,QWORD PTR [rbx]
    0x21e9d8b: mov    esi,0x8
    0x21e9d90: mov    rdi,rbx
    0x21e9d93: call   QWORD PTR [rax+0xe8]
    0x21e9d99: mov    rdi,r14
    0x21e9d9c: mov    rsi,rax
    0x21e9d9f: call   1f61d90 <GameCore::Definition::BarbarianTribe::SetRaidingBehaviorTree(char const*)@plt>
    0x21e9da4: mov    rax,QWORD PTR [rbx]
    0x21e9da7: mov    esi,0x9
    0x21e9dac: mov    rdi,rbx
    0x21e9daf: call   QWORD PTR [rax+0xf8]
    0x21e9db5: mov    rdi,r14
    0x21e9db8: mov    esi,eax
    0x21e9dba: call   1e2f940 <GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int)@plt>
    0x21e9dbf: mov    rax,QWORD PTR [rbx]
    0x21e9dc2: mov    esi,0xa
    0x21e9dc7: mov    rdi,rbx
    0x21e9dca: call   QWORD PTR [rax+0xe8]
    0x21e9dd0: mov    rdi,r14
    0x21e9dd3: mov    rsi,rax
    0x21e9dd6: call   1eb9c90 <GameCore::Definition::BarbarianTribe::SetRangedTag(char const*)@plt>
    0x21e9ddb: mov    rax,QWORD PTR [rbx]
    0x21e9dde: mov    esi,0xb
    0x21e9de3: mov    rdi,rbx
    0x21e9de6: call   QWORD PTR [rax+0xd0]
    0x21e9dec: cmp    eax,0x5
    0x21e9def: jne    21e9df8
    0x21e9df1: xor    esi,esi
    0x21e9df3: mov    rdi,r14
    0x21e9df6: jmp    21e9e0f
    0x21e9df8: mov    rax,QWORD PTR [rbx]
    0x21e9dfb: mov    esi,0xb
    0x21e9e00: mov    rdi,rbx
    0x21e9e03: call   QWORD PTR [rax+0xe8]
    0x21e9e09: mov    rdi,r14
    0x21e9e0c: mov    rsi,rax
    0x21e9e0f: call   1f57420 <GameCore::Definition::BarbarianTribe::SetRequiredResource(char const*)@plt>
    0x21e9e14: mov    rax,QWORD PTR [rbx]
    0x21e9e17: mov    esi,0xc
    0x21e9e1c: mov    rdi,rbx
    0x21e9e1f: call   QWORD PTR [rax+0xf8]
    0x21e9e25: mov    rdi,r14
    0x21e9e28: mov    esi,eax
    0x21e9e2a: call   1efc780 <GameCore::Definition::BarbarianTribe::SetResourceRange(int)@plt>
    0x21e9e2f: mov    rax,QWORD PTR [rbx]
    0x21e9e32: mov    esi,0xd
    0x21e9e37: mov    rdi,rbx
    0x21e9e3a: call   QWORD PTR [rax+0xe8]
    0x21e9e40: mov    rdi,r14
    0x21e9e43: mov    rsi,rax
    0x21e9e46: call   1f3c1f0 <GameCore::Definition::BarbarianTribe::SetScoutingBehaviorTree(char const*)@plt>
    0x21e9e4b: mov    rax,QWORD PTR [rbx]
    0x21e9e4e: mov    esi,0xe
    0x21e9e53: mov    rdi,rbx
    0x21e9e56: call   QWORD PTR [rax+0xe8]
    0x21e9e5c: mov    rdi,r14
    0x21e9e5f: mov    rsi,rax
    0x21e9e62: call   1f46960 <GameCore::Definition::BarbarianTribe::SetScoutTag(char const*)@plt>
    0x21e9e67: mov    rax,QWORD PTR [rbx]
    0x21e9e6a: mov    esi,0xf
    0x21e9e6f: mov    rdi,rbx
    0x21e9e72: call   QWORD PTR [rax+0xe8]
    0x21e9e78: mov    rdi,r14
    0x21e9e7b: mov    rsi,rax
    0x21e9e7e: call   1f9f8e0 <GameCore::Definition::BarbarianTribe::SetSiegeTag(char const*)@plt>
    0x21e9e83: mov    rax,QWORD PTR [rbx]
    0x21e9e86: mov    esi,0x10
    0x21e9e8b: mov    rdi,rbx
    0x21e9e8e: call   QWORD PTR [rax+0xd0]
    0x21e9e94: cmp    eax,0x5
    0x21e9e97: jne    21e9ea0
    0x21e9e99: xor    esi,esi
    0x21e9e9b: mov    rdi,r14
    0x21e9e9e: jmp    21e9eb7
    0x21e9ea0: mov    rax,QWORD PTR [rbx]
    0x21e9ea3: mov    esi,0x10
    0x21e9ea8: mov    rdi,rbx
    0x21e9eab: call   QWORD PTR [rax+0xe8]
    0x21e9eb1: mov    rdi,r14
    0x21e9eb4: mov    rsi,rax
    0x21e9eb7: call   1f773d0 <GameCore::Definition::BarbarianTribe::SetSupportTag(char const*)@plt>
    0x21e9ebc: mov    rax,QWORD PTR [rbx]
    0x21e9ebf: mov    esi,0x11
    0x21e9ec4: mov    rdi,rbx
    0x21e9ec7: call   QWORD PTR [rax+0xe8]
    0x21e9ecd: mov    rdi,r14
    0x21e9ed0: mov    rsi,rax
    0x21e9ed3: call   1e98880 <GameCore::Definition::BarbarianTribe::SetTribeType(char const*)@plt>
    0x21e9ed8: mov    rax,QWORD PTR [rbx]
    0x21e9edb: mov    esi,0x12
    0x21e9ee0: mov    rdi,rbx
    0x21e9ee3: call   QWORD PTR [rax+0xf8]
    0x21e9ee9: mov    rdi,r14
    0x21e9eec: mov    esi,eax
    0x21e9eee: call   1f72cb0 <GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int)@plt>
    0x21e9ef3: mov    rax,r14
    0x21e9ef6: add    rsp,0x8
    0x21e9efa: pop    rbx
    0x21e9efb: pop    r14
    0x21e9efd: ret
    0x21e9efe: mov    rbx,rax
    0x21e9f01: mov    rdi,r14
    0x21e9f04: call   1e79f60 <operator delete(void*)@plt>
    0x21e9f09: mov    rdi,rbx
    0x21e9f0c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e9c10";
}
// XP2 pending 0x21e9f20
const char * GameCore::Definition::BarbarianTribeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e9f20: lea    rax,[rip+0xc4c761]        # 2e36688 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa68>
    0x21e9f27: ret
    */
    throw "TODO: reconstruct 0x21e9f20";
}
// XP2 pending 0x21e9f30
const char * GameCore::Definition::BarbarianTribeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9f30: lea    rax,[rip+0xc4c776]        # 2e366ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa8d>
    0x21e9f37: ret
    */
    throw "TODO: reconstruct 0x21e9f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder
// XP2 pending 0x2283710
const char * GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283710: lea    rax,[rip+0xbc15ca]        # 2e44ce1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf0c1>
    0x2283717: ret
    */
    throw "TODO: reconstruct 0x2283710";
}
// XP2 pending 0x2283770
void GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference) {
    /* XP2 assembly
    0x2283770: jmp    1f66650 <GameCore::Definition::BarbarianTribe::SetRequiredResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x2283770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder
// XP2 pending 0x22837a0
const char * GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22837a0: lea    rax,[rip+0xbc15da]        # 2e44d81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf161>
    0x22837a7: ret
    */
    throw "TODO: reconstruct 0x22837a0";
}
// XP2 pending 0x2283830
void GameCore::Definition::BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames) {
    /* XP2 assembly
    0x2283830: jmp    1e3aa60 <GameCore::Definition::BarbarianTribe::SetTribeNames(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283830";
}
#endif // XP2 scaffold
