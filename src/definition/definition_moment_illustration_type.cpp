
#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustrationType
// XP2 pending 0x223f430
GameCore::Definition::MomentIllustrationType::MomentIllustrationType() {
    /* XP2 assembly
    0x223f430: push   r14
    0x223f432: push   rbx
    0x223f433: push   rax
    0x223f434: mov    rbx,rdi
    0x223f437: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f43c: mov    rax,QWORD PTR [rip+0x18cd89d]        # 3b0cce0 <vtable for GameCore::Definition::MomentIllustrationType+0xe6bb8>
    0x223f443: add    rax,0x10
    0x223f447: mov    QWORD PTR [rbx],rax
    0x223f44a: lea    rdi,[rbx+0x20]
    0x223f44e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f453: add    rsp,0x8
    0x223f457: pop    rbx
    0x223f458: pop    r14
    0x223f45a: ret
    0x223f45b: mov    r14,rax
    0x223f45e: mov    rdi,rbx
    0x223f461: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f466: mov    rdi,r14
    0x223f469: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223f430";
}
// XP2 pending 0x227e0e0
GameCore::Definition::MomentIllustrationType::~MomentIllustrationType() {
    /* XP2 assembly
    0x227e0e0: push   rbx
    0x227e0e1: mov    rbx,rdi
    0x227e0e4: mov    rax,QWORD PTR [rip+0x188ebf5]        # 3b0cce0 <vtable for GameCore::Definition::MomentIllustrationType+0xe6bb8>
    0x227e0eb: add    rax,0x10
    0x227e0ef: mov    QWORD PTR [rbx],rax
    0x227e0f2: lea    rdi,[rbx+0x20]
    0x227e0f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e0fb: mov    rdi,rbx
    0x227e0fe: pop    rbx
    0x227e0ff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e0e0";
}
// XP2 pending 0x227e110
GameCore::Definition::MomentIllustrationType::~MomentIllustrationType() {
    /* XP2 assembly
    0x227e110: push   rbx
    0x227e111: mov    rbx,rdi
    0x227e114: call   1ec94c0 <GameCore::Definition::MomentIllustrationType::~MomentIllustrationType()@plt>
    0x227e119: mov    rdi,rbx
    0x227e11c: pop    rbx
    0x227e11d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e110";
}
// XP2 pending 0x223f470
void GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223f470: mov    DWORD PTR [rdi+0x10],esi
    0x223f473: ret
    */
    throw "TODO: reconstruct 0x223f470";
}
// XP2 pending 0x22e77f0
void GameCore::Definition::MomentIllustrationType::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e77f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e77f3: ret
    */
    throw "TODO: reconstruct 0x22e77f0";
}
// XP2 pending 0x22e7d20
uint32 GameCore::Definition::MomentIllustrationType::GetTypeHash() const {
    /* XP2 assembly
    0x22e7d20: mov    eax,DWORD PTR [rdi+0x18]
    0x22e7d23: ret
    */
    throw "TODO: reconstruct 0x22e7d20";
}
// XP2 pending 0x231d060
const char * GameCore::Definition::MomentIllustrationType::GetTypeName() const {
    /* XP2 assembly
    0x231d060: add    rdi,0x20
    0x231d064: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d060";
}
// XP2 pending 0x2203300
void GameCore::Definition::MomentIllustrationType::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x2203300: push   r14
    0x2203302: push   rbx
    0x2203303: push   rax
    0x2203304: mov    rbx,rsi
    0x2203307: mov    r14,rdi
    0x220330a: lea    rdi,[r14+0x20]
    0x220330e: test   rbx,rbx
    0x2203311: je     2203325
    0x2203313: mov    rsi,rbx
    0x2203316: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220331b: mov    rdi,rbx
    0x220331e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203323: jmp    220332c
    0x2203325: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220332a: xor    eax,eax
    0x220332c: mov    DWORD PTR [r14+0x18],eax
    0x2203330: add    rsp,0x8
    0x2203334: pop    rbx
    0x2203335: pop    r14
    0x2203337: ret
    */
    throw "TODO: reconstruct 0x2203300";
}
// XP2 pending 0x231d030
void GameCore::Definition::MomentIllustrationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d030: push   r14
    0x231d032: push   rbx
    0x231d033: push   rax
    0x231d034: mov    r14,rsi
    0x231d037: mov    rbx,rdi
    0x231d03a: call   1ebdf40 <GameCore::Definition::MomentIllustrationType::GetTypeName() const@plt>
    0x231d03f: mov    rdi,rbx
    0x231d042: mov    rsi,r14
    0x231d045: mov    rdx,rax
    0x231d048: add    rsp,0x8
    0x231d04c: pop    rbx
    0x231d04d: pop    r14
    0x231d04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentIllustrationTypeCollectionBuilder
// XP2 pending 0x2203340
GameCore::Definition::MomentIllustrationType * GameCore::Definition::MomentIllustrationTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203340: push   r14
    0x2203342: push   rbx
    0x2203343: push   rax
    0x2203344: mov    r14,rdi
    0x2203347: mov    edi,0x28
    0x220334c: call   1e72570 <operator new(unsigned long)@plt>
    0x2203351: mov    rbx,rax
    0x2203354: xorps  xmm0,xmm0
    0x2203357: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220335b: movaps XMMWORD PTR [rbx],xmm0
    0x220335e: mov    QWORD PTR [rbx+0x20],0x0
    0x2203366: mov    rdi,rbx
    0x2203369: call   1f6f890 <GameCore::Definition::MomentIllustrationType::MomentIllustrationType()@plt>
    0x220336e: mov    rax,QWORD PTR [r14]
    0x2203371: xor    esi,esi
    0x2203373: mov    rdi,r14
    0x2203376: call   QWORD PTR [rax+0xf8]
    0x220337c: mov    rdi,rbx
    0x220337f: mov    esi,eax
    0x2203381: call   1f76cd0 <GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int)@plt>
    0x2203386: mov    rax,QWORD PTR [r14]
    0x2203389: mov    esi,0x1
    0x220338e: mov    rdi,r14
    0x2203391: call   QWORD PTR [rax+0xe8]
    0x2203397: mov    rdi,rbx
    0x220339a: mov    rsi,rax
    0x220339d: call   1f1ed40 <GameCore::Definition::MomentIllustrationType::SetMomentIllustrationType(char const*)@plt>
    0x22033a2: mov    rax,rbx
    0x22033a5: add    rsp,0x8
    0x22033a9: pop    rbx
    0x22033aa: pop    r14
    0x22033ac: ret
    0x22033ad: mov    r14,rax
    0x22033b0: mov    rdi,rbx
    0x22033b3: call   1e79f60 <operator delete(void*)@plt>
    0x22033b8: mov    rdi,r14
    0x22033bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2203340";
}
// XP2 pending 0x22033c0
const char * GameCore::Definition::MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22033c0: lea    rax,[rip+0xc3af0f]        # 2e3e2d6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x86b6>
    0x22033c7: ret
    */
    throw "TODO: reconstruct 0x22033c0";
}
// XP2 pending 0x22033d0
const char * GameCore::Definition::MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22033d0: lea    rax,[rip+0xc3af2c]        # 2e3e303 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x86e3>
    0x22033d7: ret
    */
    throw "TODO: reconstruct 0x22033d0";
}
#endif // XP2 scaffold
