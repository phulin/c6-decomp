
#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType_XP2
// XP2 pending 0x2235ba0
GameCore::Definition::GoodyHutSubType_XP2::GoodyHutSubType_XP2() {
    /* XP2 assembly
    0x2235ba0: push   r14
    0x2235ba2: push   rbx
    0x2235ba3: push   rax
    0x2235ba4: mov    rbx,rdi
    0x2235ba7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235bac: mov    rax,QWORD PTR [rip+0x18d709d]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x2235bb3: add    rax,0x10
    0x2235bb7: mov    QWORD PTR [rbx],rax
    0x2235bba: lea    rdi,[rbx+0x20]
    0x2235bbe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235bc3: add    rsp,0x8
    0x2235bc7: pop    rbx
    0x2235bc8: pop    r14
    0x2235bca: ret
    0x2235bcb: mov    r14,rax
    0x2235bce: mov    rdi,rbx
    0x2235bd1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235bd6: mov    rdi,r14
    0x2235bd9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2235ba0";
}
// XP2 pending 0x227c410
GameCore::Definition::GoodyHutSubType_XP2::~GoodyHutSubType_XP2() {
    /* XP2 assembly
    0x227c410: push   rbx
    0x227c411: mov    rbx,rdi
    0x227c414: mov    rax,QWORD PTR [rip+0x1890835]        # 3b0cc50 <vtable for GameCore::Definition::GoodyHutSubType_XP2+0xe7aa8>
    0x227c41b: add    rax,0x10
    0x227c41f: mov    QWORD PTR [rbx],rax
    0x227c422: lea    rdi,[rbx+0x20]
    0x227c426: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c42b: mov    rdi,rbx
    0x227c42e: pop    rbx
    0x227c42f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c410";
}
// XP2 pending 0x227c440
GameCore::Definition::GoodyHutSubType_XP2::~GoodyHutSubType_XP2() {
    /* XP2 assembly
    0x227c440: push   rbx
    0x227c441: mov    rbx,rdi
    0x227c444: call   1e682c0 <GameCore::Definition::GoodyHutSubType_XP2::~GoodyHutSubType_XP2()@plt>
    0x227c449: mov    rdi,rbx
    0x227c44c: pop    rbx
    0x227c44d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c440";
}
// XP2 pending 0x2235be0
void GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2235be0: mov    DWORD PTR [rdi+0x10],esi
    0x2235be3: ret
    */
    throw "TODO: reconstruct 0x2235be0";
}
// XP2 pending 0x22d0470
void GameCore::Definition::GoodyHutSubType_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d0470: mov    DWORD PTR [rdi+0x14],esi
    0x22d0473: ret
    */
    throw "TODO: reconstruct 0x22d0470";
}
// XP2 pending 0x231c290
const char * GameCore::Definition::GoodyHutSubType_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c290: add    rdi,0x20
    0x231c294: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c290";
}
// XP2 pending 0x2235bf0
void GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool cityState) {
    /* XP2 assembly
    0x2235bf0: mov    al,BYTE PTR [rdi+0x28]
    0x2235bf3: and    al,0xfe
    0x2235bf5: or     al,sil
    0x2235bf8: mov    BYTE PTR [rdi+0x28],al
    0x2235bfb: ret
    */
    throw "TODO: reconstruct 0x2235bf0";
}
// XP2 pending 0x2235c00
void GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) {
    /* XP2 assembly
    0x2235c00: mov    al,BYTE PTR [rdi+0x28]
    0x2235c03: add    sil,sil
    0x2235c06: and    al,0xfd
    0x2235c08: or     al,sil
    0x2235c0b: mov    BYTE PTR [rdi+0x28],al
    0x2235c0e: ret
    */
    throw "TODO: reconstruct 0x2235c00";
}
// XP2 pending 0x21fa560
void GameCore::Definition::GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    /* XP2 assembly
    0x21fa560: push   r14
    0x21fa562: push   rbx
    0x21fa563: push   rax
    0x21fa564: mov    rbx,rsi
    0x21fa567: mov    r14,rdi
    0x21fa56a: lea    rdi,[r14+0x20]
    0x21fa56e: test   rbx,rbx
    0x21fa571: je     21fa585
    0x21fa573: mov    rsi,rbx
    0x21fa576: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa57b: mov    rdi,rbx
    0x21fa57e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa583: jmp    21fa58c
    0x21fa585: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa58a: xor    eax,eax
    0x21fa58c: mov    DWORD PTR [r14+0x18],eax
    0x21fa590: add    rsp,0x8
    0x21fa594: pop    rbx
    0x21fa595: pop    r14
    0x21fa597: ret
    */
    throw "TODO: reconstruct 0x21fa560";
}
// XP2 pending 0x231c260
void GameCore::Definition::GoodyHutSubType_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c260: push   r14
    0x231c262: push   rbx
    0x231c263: push   rax
    0x231c264: mov    r14,rsi
    0x231c267: mov    rbx,rdi
    0x231c26a: call   1ef4d30 <GameCore::Definition::GoodyHutSubType_XP2::GetTypeName() const@plt>
    0x231c26f: mov    rdi,rbx
    0x231c272: mov    rsi,r14
    0x231c275: mov    rdx,rax
    0x231c278: add    rsp,0x8
    0x231c27c: pop    rbx
    0x231c27d: pop    r14
    0x231c27f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder
// XP2 pending 0x21fa5a0
GameCore::Definition::GoodyHutSubType_XP2 * GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fa5a0: push   r14
    0x21fa5a2: push   rbx
    0x21fa5a3: push   rax
    0x21fa5a4: mov    r14,rdi
    0x21fa5a7: mov    edi,0x30
    0x21fa5ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21fa5b1: mov    rbx,rax
    0x21fa5b4: xorps  xmm0,xmm0
    0x21fa5b7: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fa5bb: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fa5bf: movaps XMMWORD PTR [rbx],xmm0
    0x21fa5c2: mov    rdi,rbx
    0x21fa5c5: call   1e0f9a0 <GameCore::Definition::GoodyHutSubType_XP2::GoodyHutSubType_XP2()@plt>
    0x21fa5ca: mov    rax,QWORD PTR [r14]
    0x21fa5cd: xor    esi,esi
    0x21fa5cf: mov    rdi,r14
    0x21fa5d2: call   QWORD PTR [rax+0xf8]
    0x21fa5d8: mov    rdi,rbx
    0x21fa5db: mov    esi,eax
    0x21fa5dd: call   1f18880 <GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int)@plt>
    0x21fa5e2: mov    rax,QWORD PTR [r14]
    0x21fa5e5: mov    esi,0x1
    0x21fa5ea: mov    rdi,r14
    0x21fa5ed: call   QWORD PTR [rax+0xf0]
    0x21fa5f3: movzx  esi,al
    0x21fa5f6: mov    rdi,rbx
    0x21fa5f9: call   1e3eec0 <GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool)@plt>
    0x21fa5fe: mov    rax,QWORD PTR [r14]
    0x21fa601: mov    esi,0x2
    0x21fa606: mov    rdi,r14
    0x21fa609: call   QWORD PTR [rax+0xf0]
    0x21fa60f: movzx  esi,al
    0x21fa612: mov    rdi,rbx
    0x21fa615: call   1ed3080 <GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool)@plt>
    0x21fa61a: mov    rax,QWORD PTR [r14]
    0x21fa61d: mov    esi,0x3
    0x21fa622: mov    rdi,r14
    0x21fa625: call   QWORD PTR [rax+0xe8]
    0x21fa62b: mov    rdi,rbx
    0x21fa62e: mov    rsi,rax
    0x21fa631: call   1f4eee0 <GameCore::Definition::GoodyHutSubType_XP2::SetSubTypeGoodyHut(char const*)@plt>
    0x21fa636: mov    rax,rbx
    0x21fa639: add    rsp,0x8
    0x21fa63d: pop    rbx
    0x21fa63e: pop    r14
    0x21fa640: ret
    0x21fa641: mov    r14,rax
    0x21fa644: mov    rdi,rbx
    0x21fa647: call   1e79f60 <operator delete(void*)@plt>
    0x21fa64c: mov    rdi,r14
    0x21fa64f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fa5a0";
}
// XP2 pending 0x21fa660
const char * GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fa660: lea    rax,[rip+0xc40ee5]        # 2e3b54c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x592c>
    0x21fa667: ret
    */
    throw "TODO: reconstruct 0x21fa660";
}
// XP2 pending 0x21fa670
const char * GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fa670: lea    rax,[rip+0xc40eff]        # 2e3b576 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5956>
    0x21fa677: ret
    */
    throw "TODO: reconstruct 0x21fa670";
}
#endif // XP2 scaffold
