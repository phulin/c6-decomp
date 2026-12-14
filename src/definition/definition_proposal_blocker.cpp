
#if 0 // XP2 scaffold
// GameCore::Definition::ProposalBlocker
// XP2 pending 0x2244070
GameCore::Definition::ProposalBlocker::ProposalBlocker() {
    /* XP2 assembly
    0x2244070: push   r15
    0x2244072: push   r14
    0x2244074: push   rbx
    0x2244075: mov    rbx,rdi
    0x2244078: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224407d: mov    rax,QWORD PTR [rip+0x18c9414]        # 3b0d498 <vtable for GameCore::Definition::ProposalBlocker+0xe6a70>
    0x2244084: add    rax,0x10
    0x2244088: mov    QWORD PTR [rbx],rax
    0x224408b: lea    r14,[rbx+0x20]
    0x224408f: mov    rdi,r14
    0x2244092: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244097: lea    rdi,[rbx+0x28]
    0x224409b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22440a0: pop    rbx
    0x22440a1: pop    r14
    0x22440a3: pop    r15
    0x22440a5: ret
    0x22440a6: mov    r15,rax
    0x22440a9: mov    rdi,r14
    0x22440ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22440b1: jmp    22440b6
    0x22440b3: mov    r15,rax
    0x22440b6: mov    rdi,rbx
    0x22440b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22440be: mov    rdi,r15
    0x22440c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244070";
}
// XP2 pending 0x227ef50
GameCore::Definition::ProposalBlocker::~ProposalBlocker() {
    /* XP2 assembly
    0x227ef50: push   rbx
    0x227ef51: mov    rbx,rdi
    0x227ef54: mov    rax,QWORD PTR [rip+0x188e53d]        # 3b0d498 <vtable for GameCore::Definition::ProposalBlocker+0xe6a70>
    0x227ef5b: add    rax,0x10
    0x227ef5f: mov    QWORD PTR [rbx],rax
    0x227ef62: lea    rdi,[rbx+0x28]
    0x227ef66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef6b: lea    rdi,[rbx+0x20]
    0x227ef6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ef74: mov    rdi,rbx
    0x227ef77: pop    rbx
    0x227ef78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ef50";
}
// XP2 pending 0x227ef80
GameCore::Definition::ProposalBlocker::~ProposalBlocker() {
    /* XP2 assembly
    0x227ef80: push   rbx
    0x227ef81: mov    rbx,rdi
    0x227ef84: call   1e81220 <GameCore::Definition::ProposalBlocker::~ProposalBlocker()@plt>
    0x227ef89: mov    rdi,rbx
    0x227ef8c: pop    rbx
    0x227ef8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ef80";
}
// XP2 pending 0x22440d0
void GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22440d0: mov    DWORD PTR [rdi+0x10],esi
    0x22440d3: ret
    */
    throw "TODO: reconstruct 0x22440d0";
}
// XP2 pending 0x22f40d0
void GameCore::Definition::ProposalBlocker::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f40d0: mov    DWORD PTR [rdi+0x14],esi
    0x22f40d3: ret
    */
    throw "TODO: reconstruct 0x22f40d0";
}
// XP2 pending 0x22f4600
uint32 GameCore::Definition::ProposalBlocker::GetTypeHash() const {
    /* XP2 assembly
    0x22f4600: mov    eax,DWORD PTR [rdi+0x18]
    0x22f4603: ret
    */
    throw "TODO: reconstruct 0x22f4600";
}
// XP2 pending 0x231d730
const char * GameCore::Definition::ProposalBlocker::GetTypeName() const {
    /* XP2 assembly
    0x231d730: add    rdi,0x28
    0x231d734: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d730";
}
// XP2 pending 0x2207540
void GameCore::Definition::ProposalBlocker::SetDescription(const char * description) {
    /* XP2 assembly
    0x2207540: add    rdi,0x20
    0x2207544: test   rsi,rsi
    0x2207547: je     220754e
    0x2207549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220754e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207540";
}
// XP2 pending 0x2207560
void GameCore::Definition::ProposalBlocker::SetProposalBlockerType(const char * proposalBlockerType) {
    /* XP2 assembly
    0x2207560: push   r14
    0x2207562: push   rbx
    0x2207563: push   rax
    0x2207564: mov    rbx,rsi
    0x2207567: mov    r14,rdi
    0x220756a: lea    rdi,[r14+0x28]
    0x220756e: test   rbx,rbx
    0x2207571: je     2207585
    0x2207573: mov    rsi,rbx
    0x2207576: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220757b: mov    rdi,rbx
    0x220757e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2207583: jmp    220758c
    0x2207585: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220758a: xor    eax,eax
    0x220758c: mov    DWORD PTR [r14+0x18],eax
    0x2207590: add    rsp,0x8
    0x2207594: pop    rbx
    0x2207595: pop    r14
    0x2207597: ret
    */
    throw "TODO: reconstruct 0x2207560";
}
// XP2 pending 0x231d700
void GameCore::Definition::ProposalBlocker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d700: push   r14
    0x231d702: push   rbx
    0x231d703: push   rax
    0x231d704: mov    r14,rsi
    0x231d707: mov    rbx,rdi
    0x231d70a: call   1e76230 <GameCore::Definition::ProposalBlocker::GetTypeName() const@plt>
    0x231d70f: mov    rdi,rbx
    0x231d712: mov    rsi,r14
    0x231d715: mov    rdx,rax
    0x231d718: add    rsp,0x8
    0x231d71c: pop    rbx
    0x231d71d: pop    r14
    0x231d71f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProposalBlockerCollectionBuilder
// XP2 pending 0x22075a0
GameCore::Definition::ProposalBlocker * GameCore::Definition::ProposalBlockerCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22075a0: push   r14
    0x22075a2: push   rbx
    0x22075a3: push   rax
    0x22075a4: mov    r14,rdi
    0x22075a7: mov    edi,0x30
    0x22075ac: call   1e72570 <operator new(unsigned long)@plt>
    0x22075b1: mov    rbx,rax
    0x22075b4: xorps  xmm0,xmm0
    0x22075b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x22075bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x22075bf: movaps XMMWORD PTR [rbx],xmm0
    0x22075c2: mov    rdi,rbx
    0x22075c5: call   1e63670 <GameCore::Definition::ProposalBlocker::ProposalBlocker()@plt>
    0x22075ca: mov    rax,QWORD PTR [r14]
    0x22075cd: xor    esi,esi
    0x22075cf: mov    rdi,r14
    0x22075d2: call   QWORD PTR [rax+0xf8]
    0x22075d8: mov    rdi,rbx
    0x22075db: mov    esi,eax
    0x22075dd: call   1eab490 <GameCore::Definition::ProposalBlocker::SetDatabaseRowId(int)@plt>
    0x22075e2: mov    rax,QWORD PTR [r14]
    0x22075e5: mov    esi,0x1
    0x22075ea: mov    rdi,r14
    0x22075ed: call   QWORD PTR [rax+0xe8]
    0x22075f3: mov    rdi,rbx
    0x22075f6: mov    rsi,rax
    0x22075f9: call   1e19250 <GameCore::Definition::ProposalBlocker::SetDescription(char const*)@plt>
    0x22075fe: mov    rax,QWORD PTR [r14]
    0x2207601: mov    esi,0x2
    0x2207606: mov    rdi,r14
    0x2207609: call   QWORD PTR [rax+0xe8]
    0x220760f: mov    rdi,rbx
    0x2207612: mov    rsi,rax
    0x2207615: call   1eebdd0 <GameCore::Definition::ProposalBlocker::SetProposalBlockerType(char const*)@plt>
    0x220761a: mov    rax,rbx
    0x220761d: add    rsp,0x8
    0x2207621: pop    rbx
    0x2207622: pop    r14
    0x2207624: ret
    0x2207625: mov    r14,rax
    0x2207628: mov    rdi,rbx
    0x220762b: call   1e79f60 <operator delete(void*)@plt>
    0x2207630: mov    rdi,r14
    0x2207633: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22075a0";
}
// XP2 pending 0x2207640
const char * GameCore::Definition::ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2207640: lea    rax,[rip+0xc38148]        # 2e3f78f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b6f>
    0x2207647: ret
    */
    throw "TODO: reconstruct 0x2207640";
}
// XP2 pending 0x2207650
const char * GameCore::Definition::ProposalBlockerCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2207650: lea    rax,[rip+0xc3815e]        # 2e3f7b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9b95>
    0x2207657: ret
    */
    throw "TODO: reconstruct 0x2207650";
}
#endif // XP2 scaffold
