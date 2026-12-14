
#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereq
// XP2 pending 0x2242d60
GameCore::Definition::ProjectPrereq::ProjectPrereq() {
    /* XP2 assembly
    0x2242d60: push   r15
    0x2242d62: push   r14
    0x2242d64: push   rbx
    0x2242d65: mov    rbx,rdi
    0x2242d68: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2242d6d: mov    rax,QWORD PTR [rip+0x18c3cd4]        # 3b06a48 <vtable for GameCore::Definition::ProjectPrereq+0xe0220>
    0x2242d74: add    rax,0x10
    0x2242d78: mov    QWORD PTR [rbx],rax
    0x2242d7b: lea    r14,[rbx+0x20]
    0x2242d7f: mov    rdi,r14
    0x2242d82: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242d87: lea    rdi,[rbx+0x28]
    0x2242d8b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2242d90: pop    rbx
    0x2242d91: pop    r14
    0x2242d93: pop    r15
    0x2242d95: ret
    0x2242d96: mov    r15,rax
    0x2242d99: mov    rdi,r14
    0x2242d9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2242da1: jmp    2242da6
    0x2242da3: mov    r15,rax
    0x2242da6: mov    rdi,rbx
    0x2242da9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2242dae: mov    rdi,r15
    0x2242db1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2242d60";
}
// XP2 pending 0x227ec50
GameCore::Definition::ProjectPrereq::~ProjectPrereq() {
    /* XP2 assembly
    0x227ec50: push   rbx
    0x227ec51: mov    rbx,rdi
    0x227ec54: mov    rax,QWORD PTR [rip+0x1887ded]        # 3b06a48 <vtable for GameCore::Definition::ProjectPrereq+0xe0220>
    0x227ec5b: add    rax,0x10
    0x227ec5f: mov    QWORD PTR [rbx],rax
    0x227ec62: lea    rdi,[rbx+0x28]
    0x227ec66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ec6b: lea    rdi,[rbx+0x20]
    0x227ec6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ec74: mov    rdi,rbx
    0x227ec77: pop    rbx
    0x227ec78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ec50";
}
// XP2 pending 0x227ec80
GameCore::Definition::ProjectPrereq::~ProjectPrereq() {
    /* XP2 assembly
    0x227ec80: push   rbx
    0x227ec81: mov    rbx,rdi
    0x227ec84: call   1ecd310 <GameCore::Definition::ProjectPrereq::~ProjectPrereq()@plt>
    0x227ec89: mov    rdi,rbx
    0x227ec8c: pop    rbx
    0x227ec8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ec80";
}
// XP2 pending 0x229aca0
int32 GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229aca0: mov    eax,DWORD PTR [rdi+0x10]
    0x229aca3: ret
    */
    throw "TODO: reconstruct 0x229aca0";
}
// XP2 pending 0x2242dc0
void GameCore::Definition::ProjectPrereq::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2242dc0: mov    DWORD PTR [rdi+0x10],esi
    0x2242dc3: ret
    */
    throw "TODO: reconstruct 0x2242dc0";
}
// XP2 pending 0x22f3db0
void GameCore::Definition::ProjectPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f3db0: mov    DWORD PTR [rdi+0x14],esi
    0x22f3db3: ret
    */
    throw "TODO: reconstruct 0x22f3db0";
}
// XP2 pending 0x2242dd0
void GameCore::Definition::ProjectPrereq::SetMinimumPlayerInstances(int32 minimumPlayerInstances) {
    /* XP2 assembly
    0x2242dd0: mov    DWORD PTR [rdi+0x18],esi
    0x2242dd3: ret
    */
    throw "TODO: reconstruct 0x2242dd0";
}
// XP2 pending 0x2206700
void GameCore::Definition::ProjectPrereq::SetPrereqProjectType(const char * prereqProjectType) {
    /* XP2 assembly
    0x2206700: add    rdi,0x20
    0x2206704: test   rsi,rsi
    0x2206707: je     220670e
    0x2206709: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220670e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206700";
}
// XP2 pending 0x2206720
void GameCore::Definition::ProjectPrereq::SetProjectType(const char * projectType) {
    /* XP2 assembly
    0x2206720: add    rdi,0x28
    0x2206724: test   rsi,rsi
    0x2206727: je     220672e
    0x2206729: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220672e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2206720";
}
// XP2 pending 0x229b810
void GameCore::Definition::ProjectPrereq::SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference) {
    /* XP2 assembly
    0x229b810: mov    QWORD PTR [rdi+0x30],rsi
    0x229b814: ret
    */
    throw "TODO: reconstruct 0x229b810";
}
// XP2 pending 0x21d5fe0
const GameCore::Definition::Project * GameCore::Definition::ProjectPrereq::GetProjectReference() const {
    /* XP2 assembly
    0x21d5fe0: mov    rax,QWORD PTR [rdi+0x38]
    0x21d5fe4: ret
    */
    throw "TODO: reconstruct 0x21d5fe0";
}
// XP2 pending 0x229b840
void GameCore::Definition::ProjectPrereq::SetProjectReference(const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b840: mov    QWORD PTR [rdi+0x38],rsi
    0x229b844: ret
    */
    throw "TODO: reconstruct 0x229b840";
}
// XP2 pending 0x231d6d0
void GameCore::Definition::ProjectPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d6d0: ret
    */
    throw "TODO: reconstruct 0x231d6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqCollectionBuilder
// XP2 pending 0x2206740
GameCore::Definition::ProjectPrereq * GameCore::Definition::ProjectPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206740: push   r14
    0x2206742: push   rbx
    0x2206743: push   rax
    0x2206744: mov    r14,rdi
    0x2206747: mov    edi,0x40
    0x220674c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206751: mov    rbx,rax
    0x2206754: xorps  xmm0,xmm0
    0x2206757: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x220675b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220675f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206763: movaps XMMWORD PTR [rbx],xmm0
    0x2206766: mov    rdi,rbx
    0x2206769: call   1fa8190 <GameCore::Definition::ProjectPrereq::ProjectPrereq()@plt>
    0x220676e: mov    rax,QWORD PTR [r14]
    0x2206771: xor    esi,esi
    0x2206773: mov    rdi,r14
    0x2206776: call   QWORD PTR [rax+0xf8]
    0x220677c: mov    rdi,rbx
    0x220677f: mov    esi,eax
    0x2206781: call   1f61b60 <GameCore::Definition::ProjectPrereq::SetDatabaseRowId(int)@plt>
    0x2206786: mov    rax,QWORD PTR [r14]
    0x2206789: mov    esi,0x1
    0x220678e: mov    rdi,r14
    0x2206791: call   QWORD PTR [rax+0xf8]
    0x2206797: mov    rdi,rbx
    0x220679a: mov    esi,eax
    0x220679c: call   1e09d50 <GameCore::Definition::ProjectPrereq::SetMinimumPlayerInstances(int)@plt>
    0x22067a1: mov    rax,QWORD PTR [r14]
    0x22067a4: mov    esi,0x2
    0x22067a9: mov    rdi,r14
    0x22067ac: call   QWORD PTR [rax+0xe8]
    0x22067b2: mov    rdi,rbx
    0x22067b5: mov    rsi,rax
    0x22067b8: call   1eec7d0 <GameCore::Definition::ProjectPrereq::SetPrereqProjectType(char const*)@plt>
    0x22067bd: mov    rax,QWORD PTR [r14]
    0x22067c0: mov    esi,0x3
    0x22067c5: mov    rdi,r14
    0x22067c8: call   QWORD PTR [rax+0xe8]
    0x22067ce: mov    rdi,rbx
    0x22067d1: mov    rsi,rax
    0x22067d4: call   1e69190 <GameCore::Definition::ProjectPrereq::SetProjectType(char const*)@plt>
    0x22067d9: mov    rax,rbx
    0x22067dc: add    rsp,0x8
    0x22067e0: pop    rbx
    0x22067e1: pop    r14
    0x22067e3: ret
    0x22067e4: mov    r14,rax
    0x22067e7: mov    rdi,rbx
    0x22067ea: call   1e79f60 <operator delete(void*)@plt>
    0x22067ef: mov    rdi,r14
    0x22067f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2206740";
}
// XP2 pending 0x2206800
const char * GameCore::Definition::ProjectPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206800: lea    rax,[rip+0xc38a84]        # 2e3f28b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x966b>
    0x2206807: ret
    */
    throw "TODO: reconstruct 0x2206800";
}
// XP2 pending 0x2206810
const char * GameCore::Definition::ProjectPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206810: lea    rax,[rip+0xc38a98]        # 2e3f2af <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x968f>
    0x2206817: ret
    */
    throw "TODO: reconstruct 0x2206810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder
// XP2 pending 0x229b7d0
const char * GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b7d0: lea    rax,[rip+0xbb7421]        # 2e52bf8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1cfd8>
    0x229b7d7: ret
    */
    throw "TODO: reconstruct 0x229b7d0";
}
// XP2 pending 0x229b800
void GameCore::Definition::ProjectPrereqPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * prereqProjectReference) {
    /* XP2 assembly
    0x229b800: jmp    1e08050 <GameCore::Definition::ProjectPrereq::SetPrereqProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229b800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder
// XP2 pending 0x229b820
const char * GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229b820: lea    rax,[rip+0xbb746f]        # 2e52c96 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d076>
    0x229b827: ret
    */
    throw "TODO: reconstruct 0x229b820";
}
// XP2 pending 0x229b830
void GameCore::Definition::ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * projectPrereq, const GameCore::Definition::Project * projectReference) {
    /* XP2 assembly
    0x229b830: jmp    1f0a470 <GameCore::Definition::ProjectPrereq::SetProjectReference(GameCore::Definition::Project const*)@plt>
    */
    throw "TODO: reconstruct 0x229b830";
}
#endif // XP2 scaffold
