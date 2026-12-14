
#if 0 // XP2 scaffold
// GameCore::Definition::Map_XP2
// XP2 pending 0x223ec10
GameCore::Definition::Map_XP2::Map_XP2() {
    /* XP2 assembly
    0x223ec10: push   r14
    0x223ec12: push   rbx
    0x223ec13: push   rax
    0x223ec14: mov    rbx,rdi
    0x223ec17: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ec1c: mov    rax,QWORD PTR [rip+0x18cbc7d]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x223ec23: add    rax,0x10
    0x223ec27: mov    QWORD PTR [rbx],rax
    0x223ec2a: lea    rdi,[rbx+0x38]
    0x223ec2e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ec33: add    rsp,0x8
    0x223ec37: pop    rbx
    0x223ec38: pop    r14
    0x223ec3a: ret
    0x223ec3b: mov    r14,rax
    0x223ec3e: mov    rdi,rbx
    0x223ec41: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223ec46: mov    rdi,r14
    0x223ec49: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223ec10";
}
// XP2 pending 0x227dee0
GameCore::Definition::Map_XP2::~Map_XP2() {
    /* XP2 assembly
    0x227dee0: push   rbx
    0x227dee1: mov    rbx,rdi
    0x227dee4: mov    rax,QWORD PTR [rip+0x188c9b5]        # 3b0a8a0 <vtable for GameCore::Definition::Map_XP2+0xe48b8>
    0x227deeb: add    rax,0x10
    0x227deef: mov    QWORD PTR [rbx],rax
    0x227def2: lea    rdi,[rbx+0x38]
    0x227def6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227defb: mov    rdi,rbx
    0x227defe: pop    rbx
    0x227deff: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227dee0";
}
// XP2 pending 0x227df10
GameCore::Definition::Map_XP2::~Map_XP2() {
    /* XP2 assembly
    0x227df10: push   rbx
    0x227df11: mov    rbx,rdi
    0x227df14: call   1eacbf0 <GameCore::Definition::Map_XP2::~Map_XP2()@plt>
    0x227df19: mov    rdi,rbx
    0x227df1c: pop    rbx
    0x227df1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227df10";
}
// XP2 pending 0x223ec50
void GameCore::Definition::Map_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223ec50: mov    DWORD PTR [rdi+0x10],esi
    0x223ec53: ret
    */
    throw "TODO: reconstruct 0x223ec50";
}
// XP2 pending 0x22e4c20
void GameCore::Definition::Map_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e4c20: mov    DWORD PTR [rdi+0x14],esi
    0x22e4c23: ret
    */
    throw "TODO: reconstruct 0x22e4c20";
}
// XP2 pending 0x231ce70
const char * GameCore::Definition::Map_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231ce70: add    rdi,0x38
    0x231ce74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ce70";
}
// XP2 pending 0x223ec60
void GameCore::Definition::Map_XP2::SetCO2For1DegreeTempRise(int32 cO2For1DegreeTempRise) {
    /* XP2 assembly
    0x223ec60: mov    DWORD PTR [rdi+0x1c],esi
    0x223ec63: ret
    */
    throw "TODO: reconstruct 0x223ec60";
}
// XP2 pending 0x223ec70
void GameCore::Definition::Map_XP2::SetDesertPlotCountToLabel(int32 desertPlotCountToLabel) {
    /* XP2 assembly
    0x223ec70: mov    DWORD PTR [rdi+0x20],esi
    0x223ec73: ret
    */
    throw "TODO: reconstruct 0x223ec70";
}
// XP2 pending 0x223ec80
void GameCore::Definition::Map_XP2::SetLakePlotCountToLabel(int32 lakePlotCountToLabel) {
    /* XP2 assembly
    0x223ec80: mov    DWORD PTR [rdi+0x24],esi
    0x223ec83: ret
    */
    throw "TODO: reconstruct 0x223ec80";
}
// XP2 pending 0x22025b0
void GameCore::Definition::Map_XP2::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x22025b0: push   r14
    0x22025b2: push   rbx
    0x22025b3: push   rax
    0x22025b4: mov    rbx,rsi
    0x22025b7: mov    r14,rdi
    0x22025ba: lea    rdi,[r14+0x38]
    0x22025be: test   rbx,rbx
    0x22025c1: je     22025d5
    0x22025c3: mov    rsi,rbx
    0x22025c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22025cb: mov    rdi,rbx
    0x22025ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22025d3: jmp    22025dc
    0x22025d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22025da: xor    eax,eax
    0x22025dc: mov    DWORD PTR [r14+0x18],eax
    0x22025e0: add    rsp,0x8
    0x22025e4: pop    rbx
    0x22025e5: pop    r14
    0x22025e7: ret
    */
    throw "TODO: reconstruct 0x22025b0";
}
// XP2 pending 0x223ec90
void GameCore::Definition::Map_XP2::SetMountainPlotCountToLabel(int32 mountainPlotCountToLabel) {
    /* XP2 assembly
    0x223ec90: mov    DWORD PTR [rdi+0x28],esi
    0x223ec93: ret
    */
    throw "TODO: reconstruct 0x223ec90";
}
// XP2 pending 0x223eca0
void GameCore::Definition::Map_XP2::SetOceanPlotCountToLabel(int32 oceanPlotCountToLabel) {
    /* XP2 assembly
    0x223eca0: mov    DWORD PTR [rdi+0x2c],esi
    0x223eca3: ret
    */
    throw "TODO: reconstruct 0x223eca0";
}
// XP2 pending 0x223ecb0
void GameCore::Definition::Map_XP2::SetSeaPlotCountToLabel(int32 seaPlotCountToLabel) {
    /* XP2 assembly
    0x223ecb0: mov    DWORD PTR [rdi+0x30],esi
    0x223ecb3: ret
    */
    throw "TODO: reconstruct 0x223ecb0";
}
// XP2 pending 0x231ce40
void GameCore::Definition::Map_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ce40: push   r14
    0x231ce42: push   rbx
    0x231ce43: push   rax
    0x231ce44: mov    r14,rsi
    0x231ce47: mov    rbx,rdi
    0x231ce4a: call   1fb6f90 <GameCore::Definition::Map_XP2::GetTypeName() const@plt>
    0x231ce4f: mov    rdi,rbx
    0x231ce52: mov    rsi,r14
    0x231ce55: mov    rdx,rax
    0x231ce58: add    rsp,0x8
    0x231ce5c: pop    rbx
    0x231ce5d: pop    r14
    0x231ce5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231ce40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Map_XP2CollectionBuilder
// XP2 pending 0x22025f0
GameCore::Definition::Map_XP2 * GameCore::Definition::Map_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22025f0: push   r14
    0x22025f2: push   rbx
    0x22025f3: push   rax
    0x22025f4: mov    rbx,rdi
    0x22025f7: mov    edi,0x40
    0x22025fc: call   1e72570 <operator new(unsigned long)@plt>
    0x2202601: mov    r14,rax
    0x2202604: xorps  xmm0,xmm0
    0x2202607: movaps XMMWORD PTR [r14+0x30],xmm0
    0x220260c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202611: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202616: movaps XMMWORD PTR [r14],xmm0
    0x220261a: mov    rdi,r14
    0x220261d: call   1ecf8f0 <GameCore::Definition::Map_XP2::Map_XP2()@plt>
    0x2202622: mov    rax,QWORD PTR [rbx]
    0x2202625: xor    esi,esi
    0x2202627: mov    rdi,rbx
    0x220262a: call   QWORD PTR [rax+0xf8]
    0x2202630: mov    rdi,r14
    0x2202633: mov    esi,eax
    0x2202635: call   1e38460 <GameCore::Definition::Map_XP2::SetDatabaseRowId(int)@plt>
    0x220263a: mov    rax,QWORD PTR [rbx]
    0x220263d: mov    esi,0x1
    0x2202642: mov    rdi,rbx
    0x2202645: call   QWORD PTR [rax+0xf8]
    0x220264b: mov    rdi,r14
    0x220264e: mov    esi,eax
    0x2202650: call   1ed8630 <GameCore::Definition::Map_XP2::SetCO2For1DegreeTempRise(int)@plt>
    0x2202655: mov    rax,QWORD PTR [rbx]
    0x2202658: mov    esi,0x2
    0x220265d: mov    rdi,rbx
    0x2202660: call   QWORD PTR [rax+0xf8]
    0x2202666: mov    rdi,r14
    0x2202669: mov    esi,eax
    0x220266b: call   1e93440 <GameCore::Definition::Map_XP2::SetDesertPlotCountToLabel(int)@plt>
    0x2202670: mov    rax,QWORD PTR [rbx]
    0x2202673: mov    esi,0x3
    0x2202678: mov    rdi,rbx
    0x220267b: call   QWORD PTR [rax+0xf8]
    0x2202681: mov    rdi,r14
    0x2202684: mov    esi,eax
    0x2202686: call   1ea5020 <GameCore::Definition::Map_XP2::SetLakePlotCountToLabel(int)@plt>
    0x220268b: mov    rax,QWORD PTR [rbx]
    0x220268e: mov    esi,0x4
    0x2202693: mov    rdi,rbx
    0x2202696: call   QWORD PTR [rax+0xe8]
    0x220269c: mov    rdi,r14
    0x220269f: mov    rsi,rax
    0x22026a2: call   1f0aa70 <GameCore::Definition::Map_XP2::SetMapSizeType(char const*)@plt>
    0x22026a7: mov    rax,QWORD PTR [rbx]
    0x22026aa: mov    esi,0x5
    0x22026af: mov    rdi,rbx
    0x22026b2: call   QWORD PTR [rax+0xf8]
    0x22026b8: mov    rdi,r14
    0x22026bb: mov    esi,eax
    0x22026bd: call   1f77560 <GameCore::Definition::Map_XP2::SetMountainPlotCountToLabel(int)@plt>
    0x22026c2: mov    rax,QWORD PTR [rbx]
    0x22026c5: mov    esi,0x6
    0x22026ca: mov    rdi,rbx
    0x22026cd: call   QWORD PTR [rax+0xf8]
    0x22026d3: mov    rdi,r14
    0x22026d6: mov    esi,eax
    0x22026d8: call   1f56060 <GameCore::Definition::Map_XP2::SetOceanPlotCountToLabel(int)@plt>
    0x22026dd: mov    rax,QWORD PTR [rbx]
    0x22026e0: mov    esi,0x7
    0x22026e5: mov    rdi,rbx
    0x22026e8: call   QWORD PTR [rax+0xf8]
    0x22026ee: mov    rdi,r14
    0x22026f1: mov    esi,eax
    0x22026f3: call   1f68980 <GameCore::Definition::Map_XP2::SetSeaPlotCountToLabel(int)@plt>
    0x22026f8: mov    rax,r14
    0x22026fb: add    rsp,0x8
    0x22026ff: pop    rbx
    0x2202700: pop    r14
    0x2202702: ret
    0x2202703: mov    rbx,rax
    0x2202706: mov    rdi,r14
    0x2202709: call   1e79f60 <operator delete(void*)@plt>
    0x220270e: mov    rdi,rbx
    0x2202711: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22025f0";
}
// XP2 pending 0x2202720
const char * GameCore::Definition::Map_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202720: lea    rax,[rip+0xc3b838]        # 2e3df5f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x833f>
    0x2202727: ret
    */
    throw "TODO: reconstruct 0x2202720";
}
// XP2 pending 0x2202730
const char * GameCore::Definition::Map_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202730: lea    rax,[rip+0xc3b846]        # 2e3df7d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x835d>
    0x2202737: ret
    */
    throw "TODO: reconstruct 0x2202730";
}
#endif // XP2 scaffold
