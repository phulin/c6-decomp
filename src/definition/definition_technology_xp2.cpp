
#if 0 // XP2 scaffold
// GameCore::Definition::Technology_XP2
// XP2 pending 0x2280c80
GameCore::Definition::Technology_XP2::~Technology_XP2() {
    /* XP2 assembly
    0x2280c80: push   rbx
    0x2280c81: mov    rbx,rdi
    0x2280c84: mov    rax,QWORD PTR [rip+0x1897a4d]        # 3b186d8 <vtable for GameCore::Definition::Technology_XP2+0xf0bb0>
    0x2280c8b: add    rax,0x10
    0x2280c8f: mov    QWORD PTR [rbx],rax
    0x2280c92: lea    rdi,[rbx+0x20]
    0x2280c96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280c9b: mov    rdi,rbx
    0x2280c9e: pop    rbx
    0x2280c9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280c80";
}
// XP2 pending 0x2280cb0
GameCore::Definition::Technology_XP2::~Technology_XP2() {
    /* XP2 assembly
    0x2280cb0: push   rbx
    0x2280cb1: mov    rbx,rdi
    0x2280cb4: call   1f531f0 <GameCore::Definition::Technology_XP2::~Technology_XP2()@plt>
    0x2280cb9: mov    rdi,rbx
    0x2280cbc: pop    rbx
    0x2280cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280cb0";
}
// XP2 pending 0x230a680
void GameCore::Definition::Technology_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x230a680: mov    DWORD PTR [rdi+0x14],esi
    0x230a683: ret
    */
    throw "TODO: reconstruct 0x230a680";
}
// XP2 pending 0x231e8f0
const char * GameCore::Definition::Technology_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231e8f0: add    rdi,0x20
    0x231e8f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e8f0";
}
// XP2 pending 0x231e8c0
void GameCore::Definition::Technology_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e8c0: push   r14
    0x231e8c2: push   rbx
    0x231e8c3: push   rax
    0x231e8c4: mov    r14,rsi
    0x231e8c7: mov    rbx,rdi
    0x231e8ca: call   1eafa40 <GameCore::Definition::Technology_XP2::GetTypeName() const@plt>
    0x231e8cf: mov    rdi,rbx
    0x231e8d2: mov    rsi,r14
    0x231e8d5: mov    rdx,rax
    0x231e8d8: add    rsp,0x8
    0x231e8dc: pop    rbx
    0x231e8dd: pop    r14
    0x231e8df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Technology_XP2CollectionBuilder
// XP2 pending 0x2219bc0
const char * GameCore::Definition::Technology_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2219bc0: lea    rax,[rip+0xc285dc]        # 2e421a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc583>
    0x2219bc7: ret
    */
    throw "TODO: reconstruct 0x2219bc0";
}
// XP2 pending 0x2219bd0
const char * GameCore::Definition::Technology_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2219bd0: lea    rax,[rip+0xc285f2]        # 2e421c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc5a9>
    0x2219bd7: ret
    */
    throw "TODO: reconstruct 0x2219bd0";
}
#endif // XP2 scaffold
