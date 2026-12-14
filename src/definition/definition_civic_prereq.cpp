
#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereq
// XP2 pending 0x2279c30
GameCore::Definition::CivicPrereq::~CivicPrereq() {
    /* XP2 assembly
    0x2279c30: push   rbx
    0x2279c31: mov    rbx,rdi
    0x2279c34: mov    rax,QWORD PTR [rip+0x18a06fd]        # 3b1a338 <vtable for GameCore::Definition::CivicPrereq+0xf6350>
    0x2279c3b: add    rax,0x10
    0x2279c3f: mov    QWORD PTR [rbx],rax
    0x2279c42: lea    rdi,[rbx+0x20]
    0x2279c46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c4b: lea    rdi,[rbx+0x18]
    0x2279c4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279c54: mov    rdi,rbx
    0x2279c57: pop    rbx
    0x2279c58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279c30";
}
// XP2 pending 0x2279c60
GameCore::Definition::CivicPrereq::~CivicPrereq() {
    /* XP2 assembly
    0x2279c60: push   rbx
    0x2279c61: mov    rbx,rdi
    0x2279c64: call   1fb08d0 <GameCore::Definition::CivicPrereq::~CivicPrereq()@plt>
    0x2279c69: mov    rdi,rbx
    0x2279c6c: pop    rbx
    0x2279c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279c60";
}
// XP2 pending 0x2288f60
int32 GameCore::Definition::CivicPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2288f60: mov    eax,DWORD PTR [rdi+0x10]
    0x2288f63: ret
    */
    throw "TODO: reconstruct 0x2288f60";
}
// XP2 pending 0x22b6ee0
void GameCore::Definition::CivicPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b6ee0: mov    DWORD PTR [rdi+0x14],esi
    0x22b6ee3: ret
    */
    throw "TODO: reconstruct 0x22b6ee0";
}
// XP2 pending 0x2289630
void GameCore::Definition::CivicPrereq::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2289630: mov    QWORD PTR [rdi+0x28],rsi
    0x2289634: ret
    */
    throw "TODO: reconstruct 0x2289630";
}
// XP2 pending 0x2289660
void GameCore::Definition::CivicPrereq::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2289660: mov    QWORD PTR [rdi+0x30],rsi
    0x2289664: ret
    */
    throw "TODO: reconstruct 0x2289660";
}
// XP2 pending 0x231b310
void GameCore::Definition::CivicPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b310: ret
    */
    throw "TODO: reconstruct 0x231b310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder
// XP2 pending 0x22895f0
const char * GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22895f0: lea    rax,[rip+0xbbe949]        # 2e47f40 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12320>
    0x22895f7: ret
    */
    throw "TODO: reconstruct 0x22895f0";
}
// XP2 pending 0x2289620
void GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2289620: jmp    1f06e60 <GameCore::Definition::CivicPrereq::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2289620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2289640
const char * GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289640: lea    rax,[rip+0xbbe985]        # 2e47fcc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x123ac>
    0x2289647: ret
    */
    throw "TODO: reconstruct 0x2289640";
}
// XP2 pending 0x2289650
void GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2289650: jmp    1e41cc0 <GameCore::Definition::CivicPrereq::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2289650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCollectionBuilder
// XP2 pending 0x21ef6e0
const char * GameCore::Definition::CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef6e0: lea    rax,[rip+0xc48859]        # 2e37f40 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2320>
    0x21ef6e7: ret
    */
    throw "TODO: reconstruct 0x21ef6e0";
}
// XP2 pending 0x21ef6f0
const char * GameCore::Definition::CivicPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef6f0: lea    rax,[rip+0xc4886b]        # 2e37f62 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2342>
    0x21ef6f7: ret
    */
    throw "TODO: reconstruct 0x21ef6f0";
}
#endif // XP2 scaffold
