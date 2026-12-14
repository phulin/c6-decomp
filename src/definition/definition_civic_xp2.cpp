
#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2
// XP2 pending 0x2279cd0
GameCore::Definition::Civic_XP2::~Civic_XP2() {
    /* XP2 assembly
    0x2279cd0: push   rbx
    0x2279cd1: mov    rbx,rdi
    0x2279cd4: mov    rax,QWORD PTR [rip+0x189504d]        # 3b0ed28 <vtable for GameCore::Definition::Civic_XP2+0xeacc0>
    0x2279cdb: add    rax,0x10
    0x2279cdf: mov    QWORD PTR [rbx],rax
    0x2279ce2: lea    rdi,[rbx+0x20]
    0x2279ce6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279ceb: mov    rdi,rbx
    0x2279cee: pop    rbx
    0x2279cef: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2279cd0";
}
// XP2 pending 0x2279d00
GameCore::Definition::Civic_XP2::~Civic_XP2() {
    /* XP2 assembly
    0x2279d00: push   rbx
    0x2279d01: mov    rbx,rdi
    0x2279d04: call   1ee64f0 <GameCore::Definition::Civic_XP2::~Civic_XP2()@plt>
    0x2279d09: mov    rdi,rbx
    0x2279d0c: pop    rbx
    0x2279d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279d00";
}
// XP2 pending 0x22b66d0
void GameCore::Definition::Civic_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b66d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b66d3: ret
    */
    throw "TODO: reconstruct 0x22b66d0";
}
// XP2 pending 0x231b300
const char * GameCore::Definition::Civic_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b300: add    rdi,0x20
    0x231b304: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b300";
}
// XP2 pending 0x231b2d0
void GameCore::Definition::Civic_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b2d0: push   r14
    0x231b2d2: push   rbx
    0x231b2d3: push   rax
    0x231b2d4: mov    r14,rsi
    0x231b2d7: mov    rbx,rdi
    0x231b2da: call   1e51e60 <GameCore::Definition::Civic_XP2::GetTypeName() const@plt>
    0x231b2df: mov    rdi,rbx
    0x231b2e2: mov    rsi,r14
    0x231b2e5: mov    rdx,rax
    0x231b2e8: add    rsp,0x8
    0x231b2ec: pop    rbx
    0x231b2ed: pop    r14
    0x231b2ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2CollectionBuilder
// XP2 pending 0x21ef910
const char * GameCore::Definition::Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ef910: lea    rax,[rip+0xc486f6]        # 2e3800d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23ed>
    0x21ef917: ret
    */
    throw "TODO: reconstruct 0x21ef910";
}
// XP2 pending 0x21ef920
const char * GameCore::Definition::Civic_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ef920: lea    rax,[rip+0xc48706]        # 2e3802d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x240d>
    0x21ef927: ret
    */
    throw "TODO: reconstruct 0x21ef920";
}
#endif // XP2 scaffold
