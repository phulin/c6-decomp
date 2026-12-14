
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionSet
// XP2 pending 0x2237360
GameCore::Definition::GovernorPromotionSet::GovernorPromotionSet() {
    /* XP2 assembly
    0x2237360: push   r15
    0x2237362: push   r14
    0x2237364: push   rbx
    0x2237365: mov    rbx,rdi
    0x2237368: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223736d: mov    rax,QWORD PTR [rip+0x18dd734]        # 3b14aa8 <vtable for GameCore::Definition::GovernorPromotionSet+0xef540>
    0x2237374: add    rax,0x10
    0x2237378: mov    QWORD PTR [rbx],rax
    0x223737b: lea    r14,[rbx+0x18]
    0x223737f: mov    rdi,r14
    0x2237382: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237387: lea    rdi,[rbx+0x20]
    0x223738b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237390: pop    rbx
    0x2237391: pop    r14
    0x2237393: pop    r15
    0x2237395: ret
    0x2237396: mov    r15,rax
    0x2237399: mov    rdi,r14
    0x223739c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22373a1: jmp    22373a6
    0x22373a3: mov    r15,rax
    0x22373a6: mov    rdi,rbx
    0x22373a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22373ae: mov    rdi,r15
    0x22373b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2237360";
}
// XP2 pending 0x227ca90
GameCore::Definition::GovernorPromotionSet::~GovernorPromotionSet() {
    /* XP2 assembly
    0x227ca90: push   rbx
    0x227ca91: mov    rbx,rdi
    0x227ca94: mov    rax,QWORD PTR [rip+0x189800d]        # 3b14aa8 <vtable for GameCore::Definition::GovernorPromotionSet+0xef540>
    0x227ca9b: add    rax,0x10
    0x227ca9f: mov    QWORD PTR [rbx],rax
    0x227caa2: lea    rdi,[rbx+0x20]
    0x227caa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227caab: lea    rdi,[rbx+0x18]
    0x227caaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cab4: mov    rdi,rbx
    0x227cab7: pop    rbx
    0x227cab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ca90";
}
// XP2 pending 0x227cac0
GameCore::Definition::GovernorPromotionSet::~GovernorPromotionSet() {
    /* XP2 assembly
    0x227cac0: push   rbx
    0x227cac1: mov    rbx,rdi
    0x227cac4: call   1f79c50 <GameCore::Definition::GovernorPromotionSet::~GovernorPromotionSet()@plt>
    0x227cac9: mov    rdi,rbx
    0x227cacc: pop    rbx
    0x227cacd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227cac0";
}
// XP2 pending 0x22373c0
void GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22373c0: mov    DWORD PTR [rdi+0x10],esi
    0x22373c3: ret
    */
    throw "TODO: reconstruct 0x22373c0";
}
// XP2 pending 0x22d71f0
void GameCore::Definition::GovernorPromotionSet::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d71f0: mov    DWORD PTR [rdi+0x14],esi
    0x22d71f3: ret
    */
    throw "TODO: reconstruct 0x22d71f0";
}
// XP2 pending 0x21fbee0
void GameCore::Definition::GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    /* XP2 assembly
    0x21fbee0: add    rdi,0x18
    0x21fbee4: test   rsi,rsi
    0x21fbee7: je     21fbeee
    0x21fbee9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbeee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbee0";
}
// XP2 pending 0x21fbf00
void GameCore::Definition::GovernorPromotionSet::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fbf00: add    rdi,0x20
    0x21fbf04: test   rsi,rsi
    0x21fbf07: je     21fbf0e
    0x21fbf09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbf0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbf00";
}
// XP2 pending 0x231c6b0
void GameCore::Definition::GovernorPromotionSet::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6b0: ret
    */
    throw "TODO: reconstruct 0x231c6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionSetCollectionBuilder
// XP2 pending 0x21fbf20
GameCore::Definition::GovernorPromotionSet * GameCore::Definition::GovernorPromotionSetCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbf20: push   r14
    0x21fbf22: push   rbx
    0x21fbf23: push   rax
    0x21fbf24: mov    r14,rdi
    0x21fbf27: mov    edi,0x28
    0x21fbf2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbf31: mov    rbx,rax
    0x21fbf34: xorps  xmm0,xmm0
    0x21fbf37: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbf3b: movaps XMMWORD PTR [rbx],xmm0
    0x21fbf3e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fbf46: mov    rdi,rbx
    0x21fbf49: call   1e00e70 <GameCore::Definition::GovernorPromotionSet::GovernorPromotionSet()@plt>
    0x21fbf4e: mov    rax,QWORD PTR [r14]
    0x21fbf51: xor    esi,esi
    0x21fbf53: mov    rdi,r14
    0x21fbf56: call   QWORD PTR [rax+0xf8]
    0x21fbf5c: mov    rdi,rbx
    0x21fbf5f: mov    esi,eax
    0x21fbf61: call   1e69f70 <GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int)@plt>
    0x21fbf66: mov    rax,QWORD PTR [r14]
    0x21fbf69: mov    esi,0x1
    0x21fbf6e: mov    rdi,r14
    0x21fbf71: call   QWORD PTR [rax+0xe8]
    0x21fbf77: mov    rdi,rbx
    0x21fbf7a: mov    rsi,rax
    0x21fbf7d: call   1e20a40 <GameCore::Definition::GovernorPromotionSet::SetGovernorPromotion(char const*)@plt>
    0x21fbf82: mov    rax,QWORD PTR [r14]
    0x21fbf85: mov    esi,0x2
    0x21fbf8a: mov    rdi,r14
    0x21fbf8d: call   QWORD PTR [rax+0xe8]
    0x21fbf93: mov    rdi,rbx
    0x21fbf96: mov    rsi,rax
    0x21fbf99: call   1f50d70 <GameCore::Definition::GovernorPromotionSet::SetGovernorType(char const*)@plt>
    0x21fbf9e: mov    rax,rbx
    0x21fbfa1: add    rsp,0x8
    0x21fbfa5: pop    rbx
    0x21fbfa6: pop    r14
    0x21fbfa8: ret
    0x21fbfa9: mov    r14,rax
    0x21fbfac: mov    rdi,rbx
    0x21fbfaf: call   1e79f60 <operator delete(void*)@plt>
    0x21fbfb4: mov    rdi,r14
    0x21fbfb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fbf20";
}
// XP2 pending 0x21fbfc0
const char * GameCore::Definition::GovernorPromotionSetCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbfc0: lea    rax,[rip+0xc3fe8e]        # 2e3be55 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6235>
    0x21fbfc7: ret
    */
    throw "TODO: reconstruct 0x21fbfc0";
}
// XP2 pending 0x21fbfd0
const char * GameCore::Definition::GovernorPromotionSetCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbfd0: lea    rax,[rip+0xc3fea9]        # 2e3be80 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6260>
    0x21fbfd7: ret
    */
    throw "TODO: reconstruct 0x21fbfd0";
}
#endif // XP2 scaffold
