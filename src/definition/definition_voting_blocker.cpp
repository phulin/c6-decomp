
#if 0 // XP2 scaffold
// GameCore::Definition::VotingBlocker
// XP2 pending 0x2277840
GameCore::Definition::VotingBlocker::VotingBlocker() {
    /* XP2 assembly
    0x2277840: push   r15
    0x2277842: push   r14
    0x2277844: push   rbx
    0x2277845: mov    rbx,rdi
    0x2277848: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227784d: mov    rax,QWORD PTR [rip+0x1896804]        # 3b0e058 <vtable for GameCore::Definition::VotingBlocker+0xe5cb0>
    0x2277854: add    rax,0x10
    0x2277858: mov    QWORD PTR [rbx],rax
    0x227785b: lea    r14,[rbx+0x20]
    0x227785f: mov    rdi,r14
    0x2277862: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277867: lea    rdi,[rbx+0x28]
    0x227786b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277870: pop    rbx
    0x2277871: pop    r14
    0x2277873: pop    r15
    0x2277875: ret
    0x2277876: mov    r15,rax
    0x2277879: mov    rdi,r14
    0x227787c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277881: jmp    2277886
    0x2277883: mov    r15,rax
    0x2277886: mov    rdi,rbx
    0x2277889: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227788e: mov    rdi,r15
    0x2277891: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2277840";
}
// XP2 pending 0x2281d50
GameCore::Definition::VotingBlocker::~VotingBlocker() {
    /* XP2 assembly
    0x2281d50: push   rbx
    0x2281d51: mov    rbx,rdi
    0x2281d54: mov    rax,QWORD PTR [rip+0x188c2fd]        # 3b0e058 <vtable for GameCore::Definition::VotingBlocker+0xe5cb0>
    0x2281d5b: add    rax,0x10
    0x2281d5f: mov    QWORD PTR [rbx],rax
    0x2281d62: lea    rdi,[rbx+0x28]
    0x2281d66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281d6b: lea    rdi,[rbx+0x20]
    0x2281d6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281d74: mov    rdi,rbx
    0x2281d77: pop    rbx
    0x2281d78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281d50";
}
// XP2 pending 0x2281d80
GameCore::Definition::VotingBlocker::~VotingBlocker() {
    /* XP2 assembly
    0x2281d80: push   rbx
    0x2281d81: mov    rbx,rdi
    0x2281d84: call   1ed3c00 <GameCore::Definition::VotingBlocker::~VotingBlocker()@plt>
    0x2281d89: mov    rdi,rbx
    0x2281d8c: pop    rbx
    0x2281d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2281d80";
}
// XP2 pending 0x22778a0
void GameCore::Definition::VotingBlocker::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22778a0: mov    DWORD PTR [rdi+0x10],esi
    0x22778a3: ret
    */
    throw "TODO: reconstruct 0x22778a0";
}
// XP2 pending 0x2318910
void GameCore::Definition::VotingBlocker::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2318910: mov    DWORD PTR [rdi+0x14],esi
    0x2318913: ret
    */
    throw "TODO: reconstruct 0x2318910";
}
// XP2 pending 0x2051360
uint32 GameCore::Definition::VotingBlocker::GetTypeHash() const {
    /* XP2 assembly
    0x2051360: mov    eax,DWORD PTR [rdi+0x18]
    0x2051363: ret
    */
    throw "TODO: reconstruct 0x2051360";
}
// XP2 pending 0x231f3b0
const char * GameCore::Definition::VotingBlocker::GetTypeName() const {
    /* XP2 assembly
    0x231f3b0: add    rdi,0x28
    0x231f3b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231f3b0";
}
// XP2 pending 0x221f210
void GameCore::Definition::VotingBlocker::SetDescription(const char * description) {
    /* XP2 assembly
    0x221f210: add    rdi,0x20
    0x221f214: test   rsi,rsi
    0x221f217: je     221f21e
    0x221f219: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f21e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221f210";
}
// XP2 pending 0x2038ed0
bool GameCore::Definition::VotingBlocker::IsNoDownvote() const {
    /* XP2 assembly
    0x2038ed0: mov    al,BYTE PTR [rdi+0x30]
    0x2038ed3: and    al,0x1
    0x2038ed5: ret
    */
    throw "TODO: reconstruct 0x2038ed0";
}
// XP2 pending 0x22778b0
void GameCore::Definition::VotingBlocker::SetIsNoDownvote(bool noDownvote) {
    /* XP2 assembly
    0x22778b0: mov    al,BYTE PTR [rdi+0x30]
    0x22778b3: and    al,0xfe
    0x22778b5: or     al,sil
    0x22778b8: mov    BYTE PTR [rdi+0x30],al
    0x22778bb: ret
    */
    throw "TODO: reconstruct 0x22778b0";
}
// XP2 pending 0x2038ee0
bool GameCore::Definition::VotingBlocker::IsNoUpvote() const {
    /* XP2 assembly
    0x2038ee0: mov    al,BYTE PTR [rdi+0x30]
    0x2038ee3: and    al,0x2
    0x2038ee5: shr    al,1
    0x2038ee7: ret
    */
    throw "TODO: reconstruct 0x2038ee0";
}
// XP2 pending 0x22778c0
void GameCore::Definition::VotingBlocker::SetIsNoUpvote(bool noUpvote) {
    /* XP2 assembly
    0x22778c0: mov    al,BYTE PTR [rdi+0x30]
    0x22778c3: add    sil,sil
    0x22778c6: and    al,0xfd
    0x22778c8: or     al,sil
    0x22778cb: mov    BYTE PTR [rdi+0x30],al
    0x22778ce: ret
    */
    throw "TODO: reconstruct 0x22778c0";
}
// XP2 pending 0x221f230
void GameCore::Definition::VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    /* XP2 assembly
    0x221f230: push   r14
    0x221f232: push   rbx
    0x221f233: push   rax
    0x221f234: mov    rbx,rsi
    0x221f237: mov    r14,rdi
    0x221f23a: lea    rdi,[r14+0x28]
    0x221f23e: test   rbx,rbx
    0x221f241: je     221f255
    0x221f243: mov    rsi,rbx
    0x221f246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f24b: mov    rdi,rbx
    0x221f24e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f253: jmp    221f25c
    0x221f255: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f25a: xor    eax,eax
    0x221f25c: mov    DWORD PTR [r14+0x18],eax
    0x221f260: add    rsp,0x8
    0x221f264: pop    rbx
    0x221f265: pop    r14
    0x221f267: ret
    */
    throw "TODO: reconstruct 0x221f230";
}
// XP2 pending 0x231f380
void GameCore::Definition::VotingBlocker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f380: push   r14
    0x231f382: push   rbx
    0x231f383: push   rax
    0x231f384: mov    r14,rsi
    0x231f387: mov    rbx,rdi
    0x231f38a: call   1f861b0 <GameCore::Definition::VotingBlocker::GetTypeName() const@plt>
    0x231f38f: mov    rdi,rbx
    0x231f392: mov    rsi,r14
    0x231f395: mov    rdx,rax
    0x231f398: add    rsp,0x8
    0x231f39c: pop    rbx
    0x231f39d: pop    r14
    0x231f39f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231f380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::VotingBlockerCollectionBuilder
// XP2 pending 0x221f270
GameCore::Definition::VotingBlocker * GameCore::Definition::VotingBlockerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221f270: push   r14
    0x221f272: push   rbx
    0x221f273: push   rax
    0x221f274: mov    r14,rdi
    0x221f277: mov    edi,0x38
    0x221f27c: call   1e72570 <operator new(unsigned long)@plt>
    0x221f281: mov    rbx,rax
    0x221f284: xorps  xmm0,xmm0
    0x221f287: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221f28b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221f28f: movaps XMMWORD PTR [rbx],xmm0
    0x221f292: mov    QWORD PTR [rbx+0x30],0x0
    0x221f29a: mov    rdi,rbx
    0x221f29d: call   1e41410 <GameCore::Definition::VotingBlocker::VotingBlocker()@plt>
    0x221f2a2: mov    rax,QWORD PTR [r14]
    0x221f2a5: xor    esi,esi
    0x221f2a7: mov    rdi,r14
    0x221f2aa: call   QWORD PTR [rax+0xf8]
    0x221f2b0: mov    rdi,rbx
    0x221f2b3: mov    esi,eax
    0x221f2b5: call   1f89f10 <GameCore::Definition::VotingBlocker::SetDatabaseRowId(int)@plt>
    0x221f2ba: mov    rax,QWORD PTR [r14]
    0x221f2bd: mov    esi,0x1
    0x221f2c2: mov    rdi,r14
    0x221f2c5: call   QWORD PTR [rax+0xe8]
    0x221f2cb: mov    rdi,rbx
    0x221f2ce: mov    rsi,rax
    0x221f2d1: call   1e0da20 <GameCore::Definition::VotingBlocker::SetDescription(char const*)@plt>
    0x221f2d6: mov    rax,QWORD PTR [r14]
    0x221f2d9: mov    esi,0x2
    0x221f2de: mov    rdi,r14
    0x221f2e1: call   QWORD PTR [rax+0xf0]
    0x221f2e7: movzx  esi,al
    0x221f2ea: mov    rdi,rbx
    0x221f2ed: call   1fa6390 <GameCore::Definition::VotingBlocker::SetIsNoDownvote(bool)@plt>
    0x221f2f2: mov    rax,QWORD PTR [r14]
    0x221f2f5: mov    esi,0x3
    0x221f2fa: mov    rdi,r14
    0x221f2fd: call   QWORD PTR [rax+0xf0]
    0x221f303: movzx  esi,al
    0x221f306: mov    rdi,rbx
    0x221f309: call   1ea1170 <GameCore::Definition::VotingBlocker::SetIsNoUpvote(bool)@plt>
    0x221f30e: mov    rax,QWORD PTR [r14]
    0x221f311: mov    esi,0x4
    0x221f316: mov    rdi,r14
    0x221f319: call   QWORD PTR [rax+0xe8]
    0x221f31f: mov    rdi,rbx
    0x221f322: mov    rsi,rax
    0x221f325: call   1e837e0 <GameCore::Definition::VotingBlocker::SetVotingBlockerType(char const*)@plt>
    0x221f32a: mov    rax,rbx
    0x221f32d: add    rsp,0x8
    0x221f331: pop    rbx
    0x221f332: pop    r14
    0x221f334: ret
    0x221f335: mov    r14,rax
    0x221f338: mov    rdi,rbx
    0x221f33b: call   1e79f60 <operator delete(void*)@plt>
    0x221f340: mov    rdi,r14
    0x221f343: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221f270";
}
// XP2 pending 0x221f350
const char * GameCore::Definition::VotingBlockerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221f350: lea    rax,[rip+0xc24636]        # 2e4398d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd6d>
    0x221f357: ret
    */
    throw "TODO: reconstruct 0x221f350";
}
// XP2 pending 0x221f360
const char * GameCore::Definition::VotingBlockerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221f360: lea    rax,[rip+0xc2464a]        # 2e439b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdd91>
    0x221f367: ret
    */
    throw "TODO: reconstruct 0x221f360";
}
#endif // XP2 scaffold
