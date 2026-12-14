
#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPoint
// XP2 pending 0x2230410
GameCore::Definition::District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint() {
    /* XP2 assembly
    0x2230410: push   r15
    0x2230412: push   r14
    0x2230414: push   rbx
    0x2230415: mov    rbx,rdi
    0x2230418: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223041d: mov    rax,QWORD PTR [rip+0x18d5bf4]        # 3b06018 <vtable for GameCore::Definition::District_CitizenGreatPersonPoint+0xe16f0>
    0x2230424: add    rax,0x10
    0x2230428: mov    QWORD PTR [rbx],rax
    0x223042b: lea    r14,[rbx+0x20]
    0x223042f: mov    rdi,r14
    0x2230432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230437: lea    rdi,[rbx+0x28]
    0x223043b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230440: pop    rbx
    0x2230441: pop    r14
    0x2230443: pop    r15
    0x2230445: ret
    0x2230446: mov    r15,rax
    0x2230449: mov    rdi,r14
    0x223044c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230451: jmp    2230456
    0x2230453: mov    r15,rax
    0x2230456: mov    rdi,rbx
    0x2230459: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223045e: mov    rdi,r15
    0x2230461: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230410";
}
// XP2 pending 0x227b190
GameCore::Definition::District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() {
    /* XP2 assembly
    0x227b190: push   rbx
    0x227b191: mov    rbx,rdi
    0x227b194: mov    rax,QWORD PTR [rip+0x188ae7d]        # 3b06018 <vtable for GameCore::Definition::District_CitizenGreatPersonPoint+0xe16f0>
    0x227b19b: add    rax,0x10
    0x227b19f: mov    QWORD PTR [rbx],rax
    0x227b1a2: lea    rdi,[rbx+0x28]
    0x227b1a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1ab: lea    rdi,[rbx+0x20]
    0x227b1af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1b4: mov    rdi,rbx
    0x227b1b7: pop    rbx
    0x227b1b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b190";
}
// XP2 pending 0x227b1c0
GameCore::Definition::District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() {
    /* XP2 assembly
    0x227b1c0: push   rbx
    0x227b1c1: mov    rbx,rdi
    0x227b1c4: call   1f34cd0 <GameCore::Definition::District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint()@plt>
    0x227b1c9: mov    rdi,rbx
    0x227b1cc: pop    rbx
    0x227b1cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b1c0";
}
// XP2 pending 0x228dd40
int32 GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228dd40: mov    eax,DWORD PTR [rdi+0x10]
    0x228dd43: ret
    */
    throw "TODO: reconstruct 0x228dd40";
}
// XP2 pending 0x2230470
void GameCore::Definition::District_CitizenGreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230470: mov    DWORD PTR [rdi+0x10],esi
    0x2230473: ret
    */
    throw "TODO: reconstruct 0x2230470";
}
// XP2 pending 0x22c3950
void GameCore::Definition::District_CitizenGreatPersonPoint::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c3950: mov    DWORD PTR [rdi+0x14],esi
    0x22c3953: ret
    */
    throw "TODO: reconstruct 0x22c3950";
}
// XP2 pending 0x21f5690
void GameCore::Definition::District_CitizenGreatPersonPoint::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5690: add    rdi,0x20
    0x21f5694: test   rsi,rsi
    0x21f5697: je     21f569e
    0x21f5699: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f569e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5690";
}
// XP2 pending 0x21f56b0
void GameCore::Definition::District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f56b0: add    rdi,0x28
    0x21f56b4: test   rsi,rsi
    0x21f56b7: je     21f56be
    0x21f56b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f56be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f56b0";
}
// XP2 pending 0x2230480
void GameCore::Definition::District_CitizenGreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    /* XP2 assembly
    0x2230480: mov    DWORD PTR [rdi+0x18],esi
    0x2230483: ret
    */
    throw "TODO: reconstruct 0x2230480";
}
// XP2 pending 0x228faf0
void GameCore::Definition::District_CitizenGreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228faf0: mov    QWORD PTR [rdi+0x30],rsi
    0x228faf4: ret
    */
    throw "TODO: reconstruct 0x228faf0";
}
// XP2 pending 0x228fb20
void GameCore::Definition::District_CitizenGreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fb20: mov    QWORD PTR [rdi+0x38],rsi
    0x228fb24: ret
    */
    throw "TODO: reconstruct 0x228fb20";
}
// XP2 pending 0x231baa0
void GameCore::Definition::District_CitizenGreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231baa0: ret
    */
    throw "TODO: reconstruct 0x231baa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder
// XP2 pending 0x21f56d0
GameCore::Definition::District_CitizenGreatPersonPoint * GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f56d0: push   r14
    0x21f56d2: push   rbx
    0x21f56d3: push   rax
    0x21f56d4: mov    r14,rdi
    0x21f56d7: mov    edi,0x40
    0x21f56dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f56e1: mov    rbx,rax
    0x21f56e4: xorps  xmm0,xmm0
    0x21f56e7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f56eb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f56ef: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f56f3: movaps XMMWORD PTR [rbx],xmm0
    0x21f56f6: mov    rdi,rbx
    0x21f56f9: call   1e95c80 <GameCore::Definition::District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint()@plt>
    0x21f56fe: mov    rax,QWORD PTR [r14]
    0x21f5701: xor    esi,esi
    0x21f5703: mov    rdi,r14
    0x21f5706: call   QWORD PTR [rax+0xf8]
    0x21f570c: mov    rdi,rbx
    0x21f570f: mov    esi,eax
    0x21f5711: call   1e447d0 <GameCore::Definition::District_CitizenGreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21f5716: mov    rax,QWORD PTR [r14]
    0x21f5719: mov    esi,0x1
    0x21f571e: mov    rdi,r14
    0x21f5721: call   QWORD PTR [rax+0xe8]
    0x21f5727: mov    rdi,rbx
    0x21f572a: mov    rsi,rax
    0x21f572d: call   1f76700 <GameCore::Definition::District_CitizenGreatPersonPoint::SetDistrictType(char const*)@plt>
    0x21f5732: mov    rax,QWORD PTR [r14]
    0x21f5735: mov    esi,0x2
    0x21f573a: mov    rdi,r14
    0x21f573d: call   QWORD PTR [rax+0xe8]
    0x21f5743: mov    rdi,rbx
    0x21f5746: mov    rsi,rax
    0x21f5749: call   1ee37f0 <GameCore::Definition::District_CitizenGreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21f574e: mov    rax,QWORD PTR [r14]
    0x21f5751: mov    esi,0x3
    0x21f5756: mov    rdi,r14
    0x21f5759: call   QWORD PTR [rax+0xf8]
    0x21f575f: mov    rdi,rbx
    0x21f5762: mov    esi,eax
    0x21f5764: call   1ec7a50 <GameCore::Definition::District_CitizenGreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21f5769: mov    rax,rbx
    0x21f576c: add    rsp,0x8
    0x21f5770: pop    rbx
    0x21f5771: pop    r14
    0x21f5773: ret
    0x21f5774: mov    r14,rax
    0x21f5777: mov    rdi,rbx
    0x21f577a: call   1e79f60 <operator delete(void*)@plt>
    0x21f577f: mov    rdi,r14
    0x21f5782: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f56d0";
}
// XP2 pending 0x21f5790
const char * GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5790: lea    rax,[rip+0xc4455c]        # 2e39cf3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x40d3>
    0x21f5797: ret
    */
    throw "TODO: reconstruct 0x21f5790";
}
// XP2 pending 0x21f57a0
const char * GameCore::Definition::District_CitizenGreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f57a0: lea    rax,[rip+0xc44583]        # 2e39d2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x410a>
    0x21f57a7: ret
    */
    throw "TODO: reconstruct 0x21f57a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder
// XP2 pending 0x228fab0
const char * GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fab0: lea    rax,[rip+0xbbb465]        # 2e4af1c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x152fc>
    0x228fab7: ret
    */
    throw "TODO: reconstruct 0x228fab0";
}
// XP2 pending 0x228fae0
void GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fae0: jmp    1f35510 <GameCore::Definition::District_CitizenGreatPersonPoint::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228fae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x228fb00
const char * GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fb00: lea    rax,[rip+0xbbb4c3]        # 2e4afca <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x153aa>
    0x228fb07: ret
    */
    throw "TODO: reconstruct 0x228fb00";
}
// XP2 pending 0x228fb10
void GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fb10: jmp    1ebf440 <GameCore::Definition::District_CitizenGreatPersonPoint::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x228fb10";
}
#endif // XP2 scaffold
