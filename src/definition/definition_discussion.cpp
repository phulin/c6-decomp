
#if 0 // XP2 scaffold
// GameCore::Definition::Discussion
// XP2 pending 0x222e170
GameCore::Definition::Discussion::Discussion() {
    /* XP2 assembly
    0x222e170: push   rbp
    0x222e171: push   r15
    0x222e173: push   r14
    0x222e175: push   r13
    0x222e177: push   r12
    0x222e179: push   rbx
    0x222e17a: push   rax
    0x222e17b: mov    rbx,rdi
    0x222e17e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e183: mov    rax,QWORD PTR [rip+0x18ec3fe]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x222e18a: add    rax,0x10
    0x222e18e: mov    QWORD PTR [rbx],rax
    0x222e191: lea    r14,[rbx+0x28]
    0x222e195: mov    rdi,r14
    0x222e198: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e19d: lea    r15,[rbx+0x30]
    0x222e1a1: mov    rdi,r15
    0x222e1a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1a9: lea    r13,[rbx+0x38]
    0x222e1ad: mov    rdi,r13
    0x222e1b0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1b5: lea    rbp,[rbx+0x40]
    0x222e1b9: mov    rdi,rbp
    0x222e1bc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1c1: lea    rdi,[rbx+0x48]
    0x222e1c5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e1ca: add    rbx,0x58
    0x222e1ce: mov    rdi,rbx
    0x222e1d1: add    rsp,0x8
    0x222e1d5: pop    rbx
    0x222e1d6: pop    r12
    0x222e1d8: pop    r13
    0x222e1da: pop    r14
    0x222e1dc: pop    r15
    0x222e1de: pop    rbp
    0x222e1df: jmp    1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x222e1e4: mov    r12,rax
    0x222e1e7: mov    rdi,rbp
    0x222e1ea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1ef: jmp    222e1f4
    0x222e1f1: mov    r12,rax
    0x222e1f4: mov    rdi,r13
    0x222e1f7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1fc: jmp    222e201
    0x222e1fe: mov    r12,rax
    0x222e201: mov    rdi,r15
    0x222e204: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e209: jmp    222e20e
    0x222e20b: mov    r12,rax
    0x222e20e: mov    rdi,r14
    0x222e211: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e216: jmp    222e21b
    0x222e218: mov    r12,rax
    0x222e21b: mov    rdi,rbx
    0x222e21e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e223: mov    rdi,r12
    0x222e226: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222e170";
}
// XP2 pending 0x227abc0
GameCore::Definition::Discussion::~Discussion() {
    /* XP2 assembly
    0x227abc0: push   rbx
    0x227abc1: mov    rbx,rdi
    0x227abc4: mov    rax,QWORD PTR [rip+0x189f9bd]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x227abcb: add    rax,0x10
    0x227abcf: mov    QWORD PTR [rbx],rax
    0x227abd2: lea    rdi,[rbx+0x58]
    0x227abd6: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x227abdb: lea    rdi,[rbx+0x48]
    0x227abdf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227abe4: lea    rdi,[rbx+0x40]
    0x227abe8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abed: lea    rdi,[rbx+0x38]
    0x227abf1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abf6: lea    rdi,[rbx+0x30]
    0x227abfa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abff: lea    rdi,[rbx+0x28]
    0x227ac03: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ac08: mov    rdi,rbx
    0x227ac0b: pop    rbx
    0x227ac0c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227abc0";
}
// XP2 pending 0x227ac20
GameCore::Definition::Discussion::~Discussion() {
    /* XP2 assembly
    0x227ac20: push   rbx
    0x227ac21: mov    rbx,rdi
    0x227ac24: call   1ea6da0 <GameCore::Definition::Discussion::~Discussion()@plt>
    0x227ac29: mov    rdi,rbx
    0x227ac2c: pop    rbx
    0x227ac2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ac20";
}
// XP2 pending 0x210e4b0
int32 GameCore::Definition::Discussion::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e4b0: mov    eax,DWORD PTR [rdi+0x10]
    0x210e4b3: ret
    */
    throw "TODO: reconstruct 0x210e4b0";
}
// XP2 pending 0x222e230
void GameCore::Definition::Discussion::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222e230: mov    DWORD PTR [rdi+0x10],esi
    0x222e233: ret
    */
    throw "TODO: reconstruct 0x222e230";
}
// XP2 pending 0x22c2350
void GameCore::Definition::Discussion::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c2350: mov    DWORD PTR [rdi+0x14],esi
    0x22c2353: ret
    */
    throw "TODO: reconstruct 0x22c2350";
}
// XP2 pending 0x231ba20
const char * GameCore::Definition::Discussion::GetTypeName() const {
    /* XP2 assembly
    0x231ba20: add    rdi,0x30
    0x231ba24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ba20";
}
// XP2 pending 0x27ba8d0
const char * GameCore::Definition::Discussion::GetDescription() const {
    /* XP2 assembly
    0x27ba8d0: add    rdi,0x28
    0x27ba8d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x27ba8d0";
}
// XP2 pending 0x21f45b0
void GameCore::Definition::Discussion::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f45b0: add    rdi,0x28
    0x21f45b4: test   rsi,rsi
    0x21f45b7: je     21f45be
    0x21f45b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f45be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f45b0";
}
// XP2 pending 0x2c4feb0
const char * GameCore::Definition::Discussion::GetDiscussionType() const {
    /* XP2 assembly
    0x2c4feb0: add    rdi,0x30
    0x2c4feb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2c4feb0";
}
// XP2 pending 0x21f45d0
void GameCore::Definition::Discussion::SetDiscussionType(const char * discussionType) {
    /* XP2 assembly
    0x21f45d0: push   r14
    0x21f45d2: push   rbx
    0x21f45d3: push   rax
    0x21f45d4: mov    rbx,rsi
    0x21f45d7: mov    r14,rdi
    0x21f45da: lea    rdi,[r14+0x30]
    0x21f45de: test   rbx,rbx
    0x21f45e1: je     21f45f5
    0x21f45e3: mov    rsi,rbx
    0x21f45e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f45eb: mov    rdi,rbx
    0x21f45ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f45f3: jmp    21f45fc
    0x21f45f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f45fa: xor    eax,eax
    0x21f45fc: mov    DWORD PTR [r14+0x18],eax
    0x21f4600: add    rsp,0x8
    0x21f4604: pop    rbx
    0x21f4605: pop    r14
    0x21f4607: ret
    */
    throw "TODO: reconstruct 0x21f45d0";
}
// XP2 pending 0x21f4610
void GameCore::Definition::Discussion::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f4610: push   r15
    0x21f4612: push   r14
    0x21f4614: push   rbx
    0x21f4615: sub    rsp,0x10
    0x21f4619: mov    rbx,rsi
    0x21f461c: mov    r14,rdi
    0x21f461f: test   rbx,rbx
    0x21f4622: je     21f4654
    0x21f4624: lea    r15,[rsp+0x8]
    0x21f4629: mov    rdi,r15
    0x21f462c: mov    rsi,rbx
    0x21f462f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4634: lea    rdi,[r14+0x48]
    0x21f4638: mov    rsi,r15
    0x21f463b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4640: lea    rdi,[rsp+0x8]
    0x21f4645: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f464a: mov    rdi,rbx
    0x21f464d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f4652: jmp    21f465f
    0x21f4654: lea    rdi,[r14+0x48]
    0x21f4658: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f465d: xor    eax,eax
    0x21f465f: mov    DWORD PTR [r14+0x20],eax
    0x21f4663: add    rsp,0x10
    0x21f4667: pop    rbx
    0x21f4668: pop    r14
    0x21f466a: pop    r15
    0x21f466c: ret
    0x21f466d: mov    rbx,rax
    0x21f4670: lea    rdi,[rsp+0x8]
    0x21f4675: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f467a: mov    rdi,rbx
    0x21f467d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f4610";
}
// XP2 pending 0x27ba8b0
const char * GameCore::Definition::Discussion::GetName() const {
    /* XP2 assembly
    0x27ba8b0: add    rdi,0x38
    0x27ba8b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x27ba8b0";
}
// XP2 pending 0x21f4690
void GameCore::Definition::Discussion::SetName(const char * name) {
    /* XP2 assembly
    0x21f4690: add    rdi,0x38
    0x21f4694: test   rsi,rsi
    0x21f4697: je     21f469e
    0x21f4699: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f469e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f4690";
}
// XP2 pending 0x27ba890
uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    /* XP2 assembly
    0x27ba890: mov    eax,DWORD PTR [rdi+0x1c]
    0x27ba893: ret
    */
    throw "TODO: reconstruct 0x27ba890";
}
// XP2 pending 0x21f46b0
void GameCore::Definition::Discussion::SetProposalType(const char * proposalType) {
    /* XP2 assembly
    0x21f46b0: push   r14
    0x21f46b2: push   rbx
    0x21f46b3: push   rax
    0x21f46b4: mov    rbx,rsi
    0x21f46b7: mov    r14,rdi
    0x21f46ba: lea    rdi,[r14+0x40]
    0x21f46be: test   rbx,rbx
    0x21f46c1: je     21f46d5
    0x21f46c3: mov    rsi,rbx
    0x21f46c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f46cb: mov    rdi,rbx
    0x21f46ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f46d3: jmp    21f46dc
    0x21f46d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f46da: xor    eax,eax
    0x21f46dc: mov    DWORD PTR [r14+0x1c],eax
    0x21f46e0: add    rsp,0x8
    0x21f46e4: pop    rbx
    0x21f46e5: pop    r14
    0x21f46e7: ret
    */
    throw "TODO: reconstruct 0x21f46b0";
}
// XP2 pending 0x203bba0
const GameCore::Definition::CongressAiChangeReferenceCollection & GameCore::Definition::Discussion::GetAiChangeCollectionReference() const {
    /* XP2 assembly
    0x203bba0: lea    rax,[rdi+0x58]
    0x203bba4: ret
    */
    throw "TODO: reconstruct 0x203bba0";
}
// XP2 pending 0x228d0b0
void GameCore::Definition::Discussion::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x228d0b0: add    rdi,0x58
    0x228d0b4: jmp    1e7c4f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x228d0b0";
}
// XP2 pending 0x2038dd0
const GameCore::Definition::EmergencyAlliance * GameCore::Definition::Discussion::GetEmergencyReference() const {
    /* XP2 assembly
    0x2038dd0: mov    rax,QWORD PTR [rdi+0x70]
    0x2038dd4: ret
    */
    throw "TODO: reconstruct 0x2038dd0";
}
// XP2 pending 0x228d1d0
void GameCore::Definition::Discussion::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x228d1d0: mov    QWORD PTR [rdi+0x70],rsi
    0x228d1d4: ret
    */
    throw "TODO: reconstruct 0x228d1d0";
}
// XP2 pending 0x231b9f0
void GameCore::Definition::Discussion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b9f0: push   r14
    0x231b9f2: push   rbx
    0x231b9f3: push   rax
    0x231b9f4: mov    r14,rsi
    0x231b9f7: mov    rbx,rdi
    0x231b9fa: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x231b9ff: mov    rdi,rbx
    0x231ba02: mov    rsi,r14
    0x231ba05: mov    rdx,rax
    0x231ba08: add    rsp,0x8
    0x231ba0c: pop    rbx
    0x231ba0d: pop    r14
    0x231ba0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b9f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder
// XP2 pending 0x228cdc0
const char * GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cdc0: lea    rax,[rip+0xbbd203]        # 2e49fca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x143aa>
    0x228cdc7: ret
    */
    throw "TODO: reconstruct 0x228cdc0";
}
// XP2 pending 0x228ce70
void GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x228ce70: jmp    1e00070 <GameCore::Definition::Discussion::SetAiChangeCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x228ce70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionCollectionBuilder
// XP2 pending 0x21f46f0
GameCore::Definition::Discussion * GameCore::Definition::DiscussionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f46f0: push   r14
    0x21f46f2: push   rbx
    0x21f46f3: push   rax
    0x21f46f4: mov    r14,rdi
    0x21f46f7: mov    edi,0x78
    0x21f46fc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f4701: mov    rbx,rax
    0x21f4704: xorps  xmm0,xmm0
    0x21f4707: movaps XMMWORD PTR [rbx+0x60],xmm0
    0x21f470b: movaps XMMWORD PTR [rbx+0x50],xmm0
    0x21f470f: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x21f4713: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f4717: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f471b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f471f: movaps XMMWORD PTR [rbx],xmm0
    0x21f4722: mov    QWORD PTR [rbx+0x70],0x0
    0x21f472a: mov    rdi,rbx
    0x21f472d: call   1ed87b0 <GameCore::Definition::Discussion::Discussion()@plt>
    0x21f4732: mov    rax,QWORD PTR [r14]
    0x21f4735: xor    esi,esi
    0x21f4737: mov    rdi,r14
    0x21f473a: call   QWORD PTR [rax+0xf8]
    0x21f4740: mov    rdi,rbx
    0x21f4743: mov    esi,eax
    0x21f4745: call   1f16b30 <GameCore::Definition::Discussion::SetDatabaseRowId(int)@plt>
    0x21f474a: mov    rax,QWORD PTR [r14]
    0x21f474d: mov    esi,0x1
    0x21f4752: mov    rdi,r14
    0x21f4755: call   QWORD PTR [rax+0xe8]
    0x21f475b: mov    rdi,rbx
    0x21f475e: mov    rsi,rax
    0x21f4761: call   1f00920 <GameCore::Definition::Discussion::SetDescription(char const*)@plt>
    0x21f4766: mov    rax,QWORD PTR [r14]
    0x21f4769: mov    esi,0x2
    0x21f476e: mov    rdi,r14
    0x21f4771: call   QWORD PTR [rax+0xe8]
    0x21f4777: mov    rdi,rbx
    0x21f477a: mov    rsi,rax
    0x21f477d: call   1f76cb0 <GameCore::Definition::Discussion::SetDiscussionType(char const*)@plt>
    0x21f4782: mov    rax,QWORD PTR [r14]
    0x21f4785: mov    esi,0x3
    0x21f478a: mov    rdi,r14
    0x21f478d: call   QWORD PTR [rax+0xd0]
    0x21f4793: cmp    eax,0x5
    0x21f4796: jne    21f479f
    0x21f4798: xor    esi,esi
    0x21f479a: mov    rdi,rbx
    0x21f479d: jmp    21f47b6
    0x21f479f: mov    rax,QWORD PTR [r14]
    0x21f47a2: mov    esi,0x3
    0x21f47a7: mov    rdi,r14
    0x21f47aa: call   QWORD PTR [rax+0xe8]
    0x21f47b0: mov    rdi,rbx
    0x21f47b3: mov    rsi,rax
    0x21f47b6: call   1ed7af0 <GameCore::Definition::Discussion::SetEmergencyType(char const*)@plt>
    0x21f47bb: mov    rax,QWORD PTR [r14]
    0x21f47be: mov    esi,0x4
    0x21f47c3: mov    rdi,r14
    0x21f47c6: call   QWORD PTR [rax+0xe8]
    0x21f47cc: mov    rdi,rbx
    0x21f47cf: mov    rsi,rax
    0x21f47d2: call   1e364c0 <GameCore::Definition::Discussion::SetName(char const*)@plt>
    0x21f47d7: mov    rax,QWORD PTR [r14]
    0x21f47da: mov    esi,0x5
    0x21f47df: mov    rdi,r14
    0x21f47e2: call   QWORD PTR [rax+0xe8]
    0x21f47e8: mov    rdi,rbx
    0x21f47eb: mov    rsi,rax
    0x21f47ee: call   1e4c490 <GameCore::Definition::Discussion::SetProposalType(char const*)@plt>
    0x21f47f3: mov    rax,rbx
    0x21f47f6: add    rsp,0x8
    0x21f47fa: pop    rbx
    0x21f47fb: pop    r14
    0x21f47fd: ret
    0x21f47fe: mov    r14,rax
    0x21f4801: mov    rdi,rbx
    0x21f4804: call   1e79f60 <operator delete(void*)@plt>
    0x21f4809: mov    rdi,r14
    0x21f480c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f46f0";
}
// XP2 pending 0x21f4820
const char * GameCore::Definition::DiscussionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f4820: lea    rax,[rip+0xc45013]        # 2e3983a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3c1a>
    0x21f4827: ret
    */
    throw "TODO: reconstruct 0x21f4820";
}
// XP2 pending 0x21f4830
const char * GameCore::Definition::DiscussionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f4830: lea    rax,[rip+0xc45024]        # 2e3985b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x3c3b>
    0x21f4837: ret
    */
    throw "TODO: reconstruct 0x21f4830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder
// XP2 pending 0x228d150
const char * GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228d150: lea    rax,[rip+0xbbcf0f]        # 2e4a066 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14446>
    0x228d157: ret
    */
    throw "TODO: reconstruct 0x228d150";
}
// XP2 pending 0x228d1b0
void GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x228d1b0: jmp    1f41870 <GameCore::Definition::Discussion::SetEmergencyReference(GameCore::Definition::EmergencyAlliance const*)@plt>
    */
    throw "TODO: reconstruct 0x228d1b0";
}
#endif // XP2 scaffold
