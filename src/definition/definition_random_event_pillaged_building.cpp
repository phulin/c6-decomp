
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedBuilding
// XP2 pending 0x2245fd0
GameCore::Definition::RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding() {
    /* XP2 assembly
    0x2245fd0: push   r15
    0x2245fd2: push   r14
    0x2245fd4: push   rbx
    0x2245fd5: mov    rbx,rdi
    0x2245fd8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245fdd: mov    rax,QWORD PTR [rip+0x18c7734]        # 3b0d718 <vtable for GameCore::Definition::RandomEvent_PillagedBuilding+0xe68b0>
    0x2245fe4: add    rax,0x10
    0x2245fe8: mov    QWORD PTR [rbx],rax
    0x2245feb: lea    r14,[rbx+0x20]
    0x2245fef: mov    rdi,r14
    0x2245ff2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245ff7: lea    rdi,[rbx+0x28]
    0x2245ffb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246000: pop    rbx
    0x2246001: pop    r14
    0x2246003: pop    r15
    0x2246005: ret
    0x2246006: mov    r15,rax
    0x2246009: mov    rdi,r14
    0x224600c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246011: jmp    2246016
    0x2246013: mov    r15,rax
    0x2246016: mov    rdi,rbx
    0x2246019: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224601e: mov    rdi,r15
    0x2246021: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245fd0";
}
// XP2 pending 0x227f780
GameCore::Definition::RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() {
    /* XP2 assembly
    0x227f780: push   rbx
    0x227f781: mov    rbx,rdi
    0x227f784: mov    rax,QWORD PTR [rip+0x188df8d]        # 3b0d718 <vtable for GameCore::Definition::RandomEvent_PillagedBuilding+0xe68b0>
    0x227f78b: add    rax,0x10
    0x227f78f: mov    QWORD PTR [rbx],rax
    0x227f792: lea    rdi,[rbx+0x28]
    0x227f796: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f79b: lea    rdi,[rbx+0x20]
    0x227f79f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7a4: mov    rdi,rbx
    0x227f7a7: pop    rbx
    0x227f7a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f780";
}
// XP2 pending 0x227f7b0
GameCore::Definition::RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() {
    /* XP2 assembly
    0x227f7b0: push   rbx
    0x227f7b1: mov    rbx,rdi
    0x227f7b4: call   1f06370 <GameCore::Definition::RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding()@plt>
    0x227f7b9: mov    rdi,rbx
    0x227f7bc: pop    rbx
    0x227f7bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f7b0";
}
// XP2 pending 0x2246030
void GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2246030: mov    DWORD PTR [rdi+0x10],esi
    0x2246033: ret
    */
    throw "TODO: reconstruct 0x2246030";
}
// XP2 pending 0x22fa240
void GameCore::Definition::RandomEvent_PillagedBuilding::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fa240: mov    DWORD PTR [rdi+0x14],esi
    0x22fa243: ret
    */
    throw "TODO: reconstruct 0x22fa240";
}
// XP2 pending 0x22097c0
void GameCore::Definition::RandomEvent_PillagedBuilding::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x22097c0: push   r14
    0x22097c2: push   rbx
    0x22097c3: push   rax
    0x22097c4: mov    rbx,rsi
    0x22097c7: mov    r14,rdi
    0x22097ca: lea    rdi,[r14+0x20]
    0x22097ce: test   rbx,rbx
    0x22097d1: je     22097e5
    0x22097d3: mov    rsi,rbx
    0x22097d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22097db: mov    rdi,rbx
    0x22097de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22097e3: jmp    22097ec
    0x22097e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22097ea: xor    eax,eax
    0x22097ec: mov    DWORD PTR [r14+0x18],eax
    0x22097f0: add    rsp,0x8
    0x22097f4: pop    rbx
    0x22097f5: pop    r14
    0x22097f7: ret
    */
    throw "TODO: reconstruct 0x22097c0";
}
// XP2 pending 0x2209800
void GameCore::Definition::RandomEvent_PillagedBuilding::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209800: push   r14
    0x2209802: push   rbx
    0x2209803: push   rax
    0x2209804: mov    rbx,rsi
    0x2209807: mov    r14,rdi
    0x220980a: lea    rdi,[r14+0x28]
    0x220980e: test   rbx,rbx
    0x2209811: je     2209825
    0x2209813: mov    rsi,rbx
    0x2209816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220981b: mov    rdi,rbx
    0x220981e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209823: jmp    220982c
    0x2209825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220982a: xor    eax,eax
    0x220982c: mov    DWORD PTR [r14+0x1c],eax
    0x2209830: add    rsp,0x8
    0x2209834: pop    rbx
    0x2209835: pop    r14
    0x2209837: ret
    */
    throw "TODO: reconstruct 0x2209800";
}
// XP2 pending 0x231db40
void GameCore::Definition::RandomEvent_PillagedBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db40: ret
    */
    throw "TODO: reconstruct 0x231db40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder
// XP2 pending 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209840: push   r14
    0x2209842: push   rbx
    0x2209843: push   rax
    0x2209844: mov    r14,rdi
    0x2209847: mov    edi,0x30
    0x220984c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209851: mov    rbx,rax
    0x2209854: xorps  xmm0,xmm0
    0x2209857: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220985b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220985f: movaps XMMWORD PTR [rbx],xmm0
    0x2209862: mov    rdi,rbx
    0x2209865: call   1ee0a50 <GameCore::Definition::RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding()@plt>
    0x220986a: mov    rax,QWORD PTR [r14]
    0x220986d: xor    esi,esi
    0x220986f: mov    rdi,r14
    0x2209872: call   QWORD PTR [rax+0xf8]
    0x2209878: mov    rdi,rbx
    0x220987b: mov    esi,eax
    0x220987d: call   1e29b10 <GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int)@plt>
    0x2209882: mov    rax,QWORD PTR [r14]
    0x2209885: mov    esi,0x1
    0x220988a: mov    rdi,r14
    0x220988d: call   QWORD PTR [rax+0xe8]
    0x2209893: mov    rdi,rbx
    0x2209896: mov    rsi,rax
    0x2209899: call   1ecc980 <GameCore::Definition::RandomEvent_PillagedBuilding::SetBuildingType(char const*)@plt>
    0x220989e: mov    rax,QWORD PTR [r14]
    0x22098a1: mov    esi,0x2
    0x22098a6: mov    rdi,r14
    0x22098a9: call   QWORD PTR [rax+0xe8]
    0x22098af: mov    rdi,rbx
    0x22098b2: mov    rsi,rax
    0x22098b5: call   1f562b0 <GameCore::Definition::RandomEvent_PillagedBuilding::SetRandomEventType(char const*)@plt>
    0x22098ba: mov    rax,rbx
    0x22098bd: add    rsp,0x8
    0x22098c1: pop    rbx
    0x22098c2: pop    r14
    0x22098c4: ret
    0x22098c5: mov    r14,rax
    0x22098c8: mov    rdi,rbx
    0x22098cb: call   1e79f60 <operator delete(void*)@plt>
    0x22098d0: mov    rdi,r14
    0x22098d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209840";
}
// XP2 pending 0x22098e0
const char * GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22098e0: lea    rax,[rip+0xc3695d]        # 2e40244 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa624>
    0x22098e7: ret
    */
    throw "TODO: reconstruct 0x22098e0";
}
// XP2 pending 0x22098f0
const char * GameCore::Definition::RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22098f0: lea    rax,[rip+0xc36980]        # 2e40277 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa657>
    0x22098f7: ret
    */
    throw "TODO: reconstruct 0x22098f0";
}
#endif // XP2 scaffold
