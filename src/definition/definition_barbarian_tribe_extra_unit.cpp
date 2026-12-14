
#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_ExtraUnit
// XP2 pending 0x2222910
GameCore::Definition::BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit() {
    /* XP2 assembly
    0x2222910: push   r15
    0x2222912: push   r14
    0x2222914: push   rbx
    0x2222915: mov    rbx,rdi
    0x2222918: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222291d: mov    rax,QWORD PTR [rip+0x18f2a64]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x2222924: add    rax,0x10
    0x2222928: mov    QWORD PTR [rbx],rax
    0x222292b: lea    r14,[rbx+0x28]
    0x222292f: mov    rdi,r14
    0x2222932: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222937: lea    rdi,[rbx+0x30]
    0x222293b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222940: pop    rbx
    0x2222941: pop    r14
    0x2222943: pop    r15
    0x2222945: ret
    0x2222946: mov    r15,rax
    0x2222949: mov    rdi,r14
    0x222294c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222951: jmp    2222956
    0x2222953: mov    r15,rax
    0x2222956: mov    rdi,rbx
    0x2222959: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222295e: mov    rdi,r15
    0x2222961: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2222910";
}
// XP2 pending 0x22789c0
GameCore::Definition::BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() {
    /* XP2 assembly
    0x22789c0: push   rbx
    0x22789c1: mov    rbx,rdi
    0x22789c4: mov    rax,QWORD PTR [rip+0x189c9bd]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x22789cb: add    rax,0x10
    0x22789cf: mov    QWORD PTR [rbx],rax
    0x22789d2: lea    rdi,[rbx+0x30]
    0x22789d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789db: lea    rdi,[rbx+0x28]
    0x22789df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789e4: mov    rdi,rbx
    0x22789e7: pop    rbx
    0x22789e8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22789c0";
}
// XP2 pending 0x22789f0
GameCore::Definition::BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit() {
    /* XP2 assembly
    0x22789f0: push   rbx
    0x22789f1: mov    rbx,rdi
    0x22789f4: call   1f65e30 <GameCore::Definition::BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit()@plt>
    0x22789f9: mov    rdi,rbx
    0x22789fc: pop    rbx
    0x22789fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22789f0";
}
// XP2 pending 0x2222970
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2222970: mov    DWORD PTR [rdi+0x10],esi
    0x2222973: ret
    */
    throw "TODO: reconstruct 0x2222970";
}
// XP2 pending 0x22ac900
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ac900: mov    DWORD PTR [rdi+0x14],esi
    0x22ac903: ret
    */
    throw "TODO: reconstruct 0x22ac900";
}
// XP2 pending 0x2222980
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int32 number) {
    /* XP2 assembly
    0x2222980: mov    DWORD PTR [rdi+0x20],esi
    0x2222983: ret
    */
    throw "TODO: reconstruct 0x2222980";
}
// XP2 pending 0x21ea630
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21ea630: push   r14
    0x21ea632: push   rbx
    0x21ea633: push   rax
    0x21ea634: mov    rbx,rsi
    0x21ea637: mov    r14,rdi
    0x21ea63a: lea    rdi,[r14+0x28]
    0x21ea63e: test   rbx,rbx
    0x21ea641: je     21ea655
    0x21ea643: mov    rsi,rbx
    0x21ea646: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea64b: mov    rdi,rbx
    0x21ea64e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea653: jmp    21ea65c
    0x21ea655: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea65a: xor    eax,eax
    0x21ea65c: mov    DWORD PTR [r14+0x18],eax
    0x21ea660: add    rsp,0x8
    0x21ea664: pop    rbx
    0x21ea665: pop    r14
    0x21ea667: ret
    */
    throw "TODO: reconstruct 0x21ea630";
}
// XP2 pending 0x21ea670
void GameCore::Definition::BarbarianTribe_ExtraUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21ea670: push   r14
    0x21ea672: push   rbx
    0x21ea673: push   rax
    0x21ea674: mov    rbx,rsi
    0x21ea677: mov    r14,rdi
    0x21ea67a: lea    rdi,[r14+0x30]
    0x21ea67e: test   rbx,rbx
    0x21ea681: je     21ea695
    0x21ea683: mov    rsi,rbx
    0x21ea686: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea68b: mov    rdi,rbx
    0x21ea68e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea693: jmp    21ea69c
    0x21ea695: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea69a: xor    eax,eax
    0x21ea69c: mov    DWORD PTR [r14+0x1c],eax
    0x21ea6a0: add    rsp,0x8
    0x21ea6a4: pop    rbx
    0x21ea6a5: pop    r14
    0x21ea6a7: ret
    */
    throw "TODO: reconstruct 0x21ea670";
}
// XP2 pending 0x231ad60
void GameCore::Definition::BarbarianTribe_ExtraUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ad60: ret
    */
    throw "TODO: reconstruct 0x231ad60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder
// XP2 pending 0x21ea6b0
GameCore::Definition::BarbarianTribe_ExtraUnit * GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea6b0: push   r14
    0x21ea6b2: push   rbx
    0x21ea6b3: push   rax
    0x21ea6b4: mov    r14,rdi
    0x21ea6b7: mov    edi,0x38
    0x21ea6bc: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea6c1: mov    rbx,rax
    0x21ea6c4: xorps  xmm0,xmm0
    0x21ea6c7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21ea6cb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21ea6cf: movaps XMMWORD PTR [rbx],xmm0
    0x21ea6d2: mov    QWORD PTR [rbx+0x30],0x0
    0x21ea6da: mov    rdi,rbx
    0x21ea6dd: call   1e40a40 <GameCore::Definition::BarbarianTribe_ExtraUnit::BarbarianTribe_ExtraUnit()@plt>
    0x21ea6e2: mov    rax,QWORD PTR [r14]
    0x21ea6e5: xor    esi,esi
    0x21ea6e7: mov    rdi,r14
    0x21ea6ea: call   QWORD PTR [rax+0xf8]
    0x21ea6f0: mov    rdi,rbx
    0x21ea6f3: mov    esi,eax
    0x21ea6f5: call   1e23d50 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetDatabaseRowId(int)@plt>
    0x21ea6fa: mov    rax,QWORD PTR [r14]
    0x21ea6fd: mov    esi,0x1
    0x21ea702: mov    rdi,r14
    0x21ea705: call   QWORD PTR [rax+0xf8]
    0x21ea70b: mov    rdi,rbx
    0x21ea70e: mov    esi,eax
    0x21ea710: call   1e8ea00 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetNumber(int)@plt>
    0x21ea715: mov    rax,QWORD PTR [r14]
    0x21ea718: mov    esi,0x2
    0x21ea71d: mov    rdi,r14
    0x21ea720: call   QWORD PTR [rax+0xe8]
    0x21ea726: mov    rdi,rbx
    0x21ea729: mov    rsi,rax
    0x21ea72c: call   1e12fa0 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetTribeType(char const*)@plt>
    0x21ea731: mov    rax,QWORD PTR [r14]
    0x21ea734: mov    esi,0x3
    0x21ea739: mov    rdi,r14
    0x21ea73c: call   QWORD PTR [rax+0xe8]
    0x21ea742: mov    rdi,rbx
    0x21ea745: mov    rsi,rax
    0x21ea748: call   1e4c2e0 <GameCore::Definition::BarbarianTribe_ExtraUnit::SetUnitType(char const*)@plt>
    0x21ea74d: mov    rax,rbx
    0x21ea750: add    rsp,0x8
    0x21ea754: pop    rbx
    0x21ea755: pop    r14
    0x21ea757: ret
    0x21ea758: mov    r14,rax
    0x21ea75b: mov    rdi,rbx
    0x21ea75e: call   1e79f60 <operator delete(void*)@plt>
    0x21ea763: mov    rdi,r14
    0x21ea766: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ea6b0";
}
// XP2 pending 0x21ea770
const char * GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea770: lea    rax,[rip+0xc4c20a]        # 2e36981 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd61>
    0x21ea777: ret
    */
    throw "TODO: reconstruct 0x21ea770";
}
// XP2 pending 0x21ea780
const char * GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea780: lea    rax,[rip+0xc4c229]        # 2e369b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd90>
    0x21ea787: ret
    */
    throw "TODO: reconstruct 0x21ea780";
}
#endif // XP2 scaffold
