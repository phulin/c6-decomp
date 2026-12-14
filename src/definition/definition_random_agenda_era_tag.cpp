
#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaEraTag
// XP2 pending 0x2244650
GameCore::Definition::RandomAgendaEraTag::RandomAgendaEraTag() {
    /* XP2 assembly
    0x2244650: push   r15
    0x2244652: push   r14
    0x2244654: push   rbx
    0x2244655: mov    rbx,rdi
    0x2244658: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224465d: mov    rax,QWORD PTR [rip+0x18d3494]        # 3b17af8 <vtable for GameCore::Definition::RandomAgendaEraTag+0xf0f50>
    0x2244664: add    rax,0x10
    0x2244668: mov    QWORD PTR [rbx],rax
    0x224466b: lea    r14,[rbx+0x18]
    0x224466f: mov    rdi,r14
    0x2244672: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244677: lea    rdi,[rbx+0x20]
    0x224467b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244680: pop    rbx
    0x2244681: pop    r14
    0x2244683: pop    r15
    0x2244685: ret
    0x2244686: mov    r15,rax
    0x2244689: mov    rdi,r14
    0x224468c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244691: jmp    2244696
    0x2244693: mov    r15,rax
    0x2244696: mov    rdi,rbx
    0x2244699: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224469e: mov    rdi,r15
    0x22446a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2244650";
}
// XP2 pending 0x227f1c0
GameCore::Definition::RandomAgendaEraTag::~RandomAgendaEraTag() {
    /* XP2 assembly
    0x227f1c0: push   rbx
    0x227f1c1: mov    rbx,rdi
    0x227f1c4: mov    rax,QWORD PTR [rip+0x189892d]        # 3b17af8 <vtable for GameCore::Definition::RandomAgendaEraTag+0xf0f50>
    0x227f1cb: add    rax,0x10
    0x227f1cf: mov    QWORD PTR [rbx],rax
    0x227f1d2: lea    rdi,[rbx+0x20]
    0x227f1d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f1db: lea    rdi,[rbx+0x18]
    0x227f1df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f1e4: mov    rdi,rbx
    0x227f1e7: pop    rbx
    0x227f1e8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f1c0";
}
// XP2 pending 0x227f1f0
GameCore::Definition::RandomAgendaEraTag::~RandomAgendaEraTag() {
    /* XP2 assembly
    0x227f1f0: push   rbx
    0x227f1f1: mov    rbx,rdi
    0x227f1f4: call   1eca7e0 <GameCore::Definition::RandomAgendaEraTag::~RandomAgendaEraTag()@plt>
    0x227f1f9: mov    rdi,rbx
    0x227f1fc: pop    rbx
    0x227f1fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f1f0";
}
// XP2 pending 0x22446b0
void GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22446b0: mov    DWORD PTR [rdi+0x10],esi
    0x22446b3: ret
    */
    throw "TODO: reconstruct 0x22446b0";
}
// XP2 pending 0x22f74b0
void GameCore::Definition::RandomAgendaEraTag::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f74b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f74b3: ret
    */
    throw "TODO: reconstruct 0x22f74b0";
}
// XP2 pending 0x2207fb0
void GameCore::Definition::RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x2207fb0: add    rdi,0x18
    0x2207fb4: test   rsi,rsi
    0x2207fb7: je     2207fbe
    0x2207fb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207fb0";
}
// XP2 pending 0x2207fd0
void GameCore::Definition::RandomAgendaEraTag::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x2207fd0: add    rdi,0x20
    0x2207fd4: test   rsi,rsi
    0x2207fd7: je     2207fde
    0x2207fd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2207fd0";
}
// XP2 pending 0x231d950
void GameCore::Definition::RandomAgendaEraTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d950: ret
    */
    throw "TODO: reconstruct 0x231d950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomAgendaEraTagCollectionBuilder
// XP2 pending 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * GameCore::Definition::RandomAgendaEraTagCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2207ff0: push   r14
    0x2207ff2: push   rbx
    0x2207ff3: push   rax
    0x2207ff4: mov    r14,rdi
    0x2207ff7: mov    edi,0x28
    0x2207ffc: call   1e72570 <operator new(unsigned long)@plt>
    0x2208001: mov    rbx,rax
    0x2208004: xorps  xmm0,xmm0
    0x2208007: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220800b: movaps XMMWORD PTR [rbx],xmm0
    0x220800e: mov    QWORD PTR [rbx+0x20],0x0
    0x2208016: mov    rdi,rbx
    0x2208019: call   1f78930 <GameCore::Definition::RandomAgendaEraTag::RandomAgendaEraTag()@plt>
    0x220801e: mov    rax,QWORD PTR [r14]
    0x2208021: xor    esi,esi
    0x2208023: mov    rdi,r14
    0x2208026: call   QWORD PTR [rax+0xf8]
    0x220802c: mov    rdi,rbx
    0x220802f: mov    esi,eax
    0x2208031: call   1e6bc70 <GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int)@plt>
    0x2208036: mov    rax,QWORD PTR [r14]
    0x2208039: mov    esi,0x1
    0x220803e: mov    rdi,r14
    0x2208041: call   QWORD PTR [rax+0xe8]
    0x2208047: mov    rdi,rbx
    0x220804a: mov    rsi,rax
    0x220804d: call   1f4ba60 <GameCore::Definition::RandomAgendaEraTag::SetAgendaTag(char const*)@plt>
    0x2208052: mov    rax,QWORD PTR [r14]
    0x2208055: mov    esi,0x2
    0x220805a: mov    rdi,r14
    0x220805d: call   QWORD PTR [rax+0xe8]
    0x2208063: mov    rdi,rbx
    0x2208066: mov    rsi,rax
    0x2208069: call   1f5d9a0 <GameCore::Definition::RandomAgendaEraTag::SetEraType(char const*)@plt>
    0x220806e: mov    rax,rbx
    0x2208071: add    rsp,0x8
    0x2208075: pop    rbx
    0x2208076: pop    r14
    0x2208078: ret
    0x2208079: mov    r14,rax
    0x220807c: mov    rdi,rbx
    0x220807f: call   1e79f60 <operator delete(void*)@plt>
    0x2208084: mov    rdi,r14
    0x2208087: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2207ff0";
}
// XP2 pending 0x2208090
const char * GameCore::Definition::RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208090: lea    rax,[rip+0xc379f6]        # 2e3fa8d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e6d>
    0x2208097: ret
    */
    throw "TODO: reconstruct 0x2208090";
}
// XP2 pending 0x22080a0
const char * GameCore::Definition::RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22080a0: lea    rax,[rip+0xc37a0f]        # 2e3fab6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9e96>
    0x22080a7: ret
    */
    throw "TODO: reconstruct 0x22080a0";
}
#endif // XP2 scaffold
