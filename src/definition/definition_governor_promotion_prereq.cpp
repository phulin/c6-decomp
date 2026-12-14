
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereq
// XP2 pending 0x22372f0
GameCore::Definition::GovernorPromotionPrereq::GovernorPromotionPrereq() {
    /* XP2 assembly
    0x22372f0: push   r15
    0x22372f2: push   r14
    0x22372f4: push   rbx
    0x22372f5: mov    rbx,rdi
    0x22372f8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22372fd: mov    rax,QWORD PTR [rip+0x18cf774]        # 3b06a78 <vtable for GameCore::Definition::GovernorPromotionPrereq+0xe1550>
    0x2237304: add    rax,0x10
    0x2237308: mov    QWORD PTR [rbx],rax
    0x223730b: lea    r14,[rbx+0x18]
    0x223730f: mov    rdi,r14
    0x2237312: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237317: lea    rdi,[rbx+0x20]
    0x223731b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237320: pop    rbx
    0x2237321: pop    r14
    0x2237323: pop    r15
    0x2237325: ret
    0x2237326: mov    r15,rax
    0x2237329: mov    rdi,r14
    0x223732c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237331: jmp    2237336
    0x2237333: mov    r15,rax
    0x2237336: mov    rdi,rbx
    0x2237339: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223733e: mov    rdi,r15
    0x2237341: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22372f0";
}
// XP2 pending 0x227ca40
GameCore::Definition::GovernorPromotionPrereq::~GovernorPromotionPrereq() {
    /* XP2 assembly
    0x227ca40: push   rbx
    0x227ca41: mov    rbx,rdi
    0x227ca44: mov    rax,QWORD PTR [rip+0x188a02d]        # 3b06a78 <vtable for GameCore::Definition::GovernorPromotionPrereq+0xe1550>
    0x227ca4b: add    rax,0x10
    0x227ca4f: mov    QWORD PTR [rbx],rax
    0x227ca52: lea    rdi,[rbx+0x20]
    0x227ca56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca5b: lea    rdi,[rbx+0x18]
    0x227ca5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca64: mov    rdi,rbx
    0x227ca67: pop    rbx
    0x227ca68: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227ca40";
}
// XP2 pending 0x227ca70
GameCore::Definition::GovernorPromotionPrereq::~GovernorPromotionPrereq() {
    /* XP2 assembly
    0x227ca70: push   rbx
    0x227ca71: mov    rbx,rdi
    0x227ca74: call   1fb2f00 <GameCore::Definition::GovernorPromotionPrereq::~GovernorPromotionPrereq()@plt>
    0x227ca79: mov    rdi,rbx
    0x227ca7c: pop    rbx
    0x227ca7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227ca70";
}
// XP2 pending 0x2237350
void GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2237350: mov    DWORD PTR [rdi+0x10],esi
    0x2237353: ret
    */
    throw "TODO: reconstruct 0x2237350";
}
// XP2 pending 0x22d6ef0
void GameCore::Definition::GovernorPromotionPrereq::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d6ef0: mov    DWORD PTR [rdi+0x14],esi
    0x22d6ef3: ret
    */
    throw "TODO: reconstruct 0x22d6ef0";
}
// XP2 pending 0x21fbde0
void GameCore::Definition::GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbde0: add    rdi,0x18
    0x21fbde4: test   rsi,rsi
    0x21fbde7: je     21fbdee
    0x21fbde9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbdee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbde0";
}
// XP2 pending 0x21fbe00
void GameCore::Definition::GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    /* XP2 assembly
    0x21fbe00: add    rdi,0x20
    0x21fbe04: test   rsi,rsi
    0x21fbe07: je     21fbe0e
    0x21fbe09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbe0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fbe00";
}
// XP2 pending 0x231c680
void GameCore::Definition::GovernorPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c680: ret
    */
    throw "TODO: reconstruct 0x231c680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionPrereqCollectionBuilder
// XP2 pending 0x21fbe20
GameCore::Definition::GovernorPromotionPrereq * GameCore::Definition::GovernorPromotionPrereqCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fbe20: push   r14
    0x21fbe22: push   rbx
    0x21fbe23: push   rax
    0x21fbe24: mov    r14,rdi
    0x21fbe27: mov    edi,0x28
    0x21fbe2c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fbe31: mov    rbx,rax
    0x21fbe34: xorps  xmm0,xmm0
    0x21fbe37: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fbe3b: movaps XMMWORD PTR [rbx],xmm0
    0x21fbe3e: mov    QWORD PTR [rbx+0x20],0x0
    0x21fbe46: mov    rdi,rbx
    0x21fbe49: call   1f9d2f0 <GameCore::Definition::GovernorPromotionPrereq::GovernorPromotionPrereq()@plt>
    0x21fbe4e: mov    rax,QWORD PTR [r14]
    0x21fbe51: xor    esi,esi
    0x21fbe53: mov    rdi,r14
    0x21fbe56: call   QWORD PTR [rax+0xf8]
    0x21fbe5c: mov    rdi,rbx
    0x21fbe5f: mov    esi,eax
    0x21fbe61: call   1f2fd30 <GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int)@plt>
    0x21fbe66: mov    rax,QWORD PTR [r14]
    0x21fbe69: mov    esi,0x1
    0x21fbe6e: mov    rdi,r14
    0x21fbe71: call   QWORD PTR [rax+0xe8]
    0x21fbe77: mov    rdi,rbx
    0x21fbe7a: mov    rsi,rax
    0x21fbe7d: call   1e02090 <GameCore::Definition::GovernorPromotionPrereq::SetGovernorPromotionType(char const*)@plt>
    0x21fbe82: mov    rax,QWORD PTR [r14]
    0x21fbe85: mov    esi,0x2
    0x21fbe8a: mov    rdi,r14
    0x21fbe8d: call   QWORD PTR [rax+0xe8]
    0x21fbe93: mov    rdi,rbx
    0x21fbe96: mov    rsi,rax
    0x21fbe99: call   1e41ef0 <GameCore::Definition::GovernorPromotionPrereq::SetPrereqGovernorPromotion(char const*)@plt>
    0x21fbe9e: mov    rax,rbx
    0x21fbea1: add    rsp,0x8
    0x21fbea5: pop    rbx
    0x21fbea6: pop    r14
    0x21fbea8: ret
    0x21fbea9: mov    r14,rax
    0x21fbeac: mov    rdi,rbx
    0x21fbeaf: call   1e79f60 <operator delete(void*)@plt>
    0x21fbeb4: mov    rdi,r14
    0x21fbeb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fbe20";
}
// XP2 pending 0x21fbec0
const char * GameCore::Definition::GovernorPromotionPrereqCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fbec0: lea    rax,[rip+0xc3fef6]        # 2e3bdbd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x619d>
    0x21fbec7: ret
    */
    throw "TODO: reconstruct 0x21fbec0";
}
// XP2 pending 0x21fbed0
const char * GameCore::Definition::GovernorPromotionPrereqCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fbed0: lea    rax,[rip+0xc3ff14]        # 2e3bdeb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x61cb>
    0x21fbed7: ret
    */
    throw "TODO: reconstruct 0x21fbed0";
}
#endif // XP2 scaffold
