
#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPoint
// XP2 pending 0x2230910
GameCore::Definition::District_GreatPersonPoint::District_GreatPersonPoint() {
    /* XP2 assembly
    0x2230910: push   r15
    0x2230912: push   r14
    0x2230914: push   rbx
    0x2230915: mov    rbx,rdi
    0x2230918: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223091d: mov    rax,QWORD PTR [rip+0x18d8a54]        # 3b09378 <vtable for GameCore::Definition::District_GreatPersonPoint+0xe49d0>
    0x2230924: add    rax,0x10
    0x2230928: mov    QWORD PTR [rbx],rax
    0x223092b: lea    r14,[rbx+0x20]
    0x223092f: mov    rdi,r14
    0x2230932: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230937: lea    rdi,[rbx+0x28]
    0x223093b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230940: pop    rbx
    0x2230941: pop    r14
    0x2230943: pop    r15
    0x2230945: ret
    0x2230946: mov    r15,rax
    0x2230949: mov    rdi,r14
    0x223094c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230951: jmp    2230956
    0x2230953: mov    r15,rax
    0x2230956: mov    rdi,rbx
    0x2230959: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223095e: mov    rdi,r15
    0x2230961: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2230910";
}
// XP2 pending 0x227b230
GameCore::Definition::District_GreatPersonPoint::~District_GreatPersonPoint() {
    /* XP2 assembly
    0x227b230: push   rbx
    0x227b231: mov    rbx,rdi
    0x227b234: mov    rax,QWORD PTR [rip+0x188e13d]        # 3b09378 <vtable for GameCore::Definition::District_GreatPersonPoint+0xe49d0>
    0x227b23b: add    rax,0x10
    0x227b23f: mov    QWORD PTR [rbx],rax
    0x227b242: lea    rdi,[rbx+0x28]
    0x227b246: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b24b: lea    rdi,[rbx+0x20]
    0x227b24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b254: mov    rdi,rbx
    0x227b257: pop    rbx
    0x227b258: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b230";
}
// XP2 pending 0x227b260
GameCore::Definition::District_GreatPersonPoint::~District_GreatPersonPoint() {
    /* XP2 assembly
    0x227b260: push   rbx
    0x227b261: mov    rbx,rdi
    0x227b264: call   1f88c80 <GameCore::Definition::District_GreatPersonPoint::~District_GreatPersonPoint()@plt>
    0x227b269: mov    rdi,rbx
    0x227b26c: pop    rbx
    0x227b26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b260";
}
// XP2 pending 0x228e7c0
int32 GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228e7c0: mov    eax,DWORD PTR [rdi+0x10]
    0x228e7c3: ret
    */
    throw "TODO: reconstruct 0x228e7c0";
}
// XP2 pending 0x2230970
void GameCore::Definition::District_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2230970: mov    DWORD PTR [rdi+0x10],esi
    0x2230973: ret
    */
    throw "TODO: reconstruct 0x2230970";
}
// XP2 pending 0x22c3f50
void GameCore::Definition::District_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c3f50: mov    DWORD PTR [rdi+0x14],esi
    0x22c3f53: ret
    */
    throw "TODO: reconstruct 0x22c3f50";
}
// XP2 pending 0x21f5930
void GameCore::Definition::District_GreatPersonPoint::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5930: add    rdi,0x20
    0x21f5934: test   rsi,rsi
    0x21f5937: je     21f593e
    0x21f5939: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f593e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5930";
}
// XP2 pending 0x21f5950
void GameCore::Definition::District_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f5950: add    rdi,0x28
    0x21f5954: test   rsi,rsi
    0x21f5957: je     21f595e
    0x21f5959: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f595e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21f5950";
}
// XP2 pending 0x2230980
void GameCore::Definition::District_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    /* XP2 assembly
    0x2230980: mov    DWORD PTR [rdi+0x18],esi
    0x2230983: ret
    */
    throw "TODO: reconstruct 0x2230980";
}
// XP2 pending 0x228fbf0
void GameCore::Definition::District_GreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fbf0: mov    QWORD PTR [rdi+0x30],rsi
    0x228fbf4: ret
    */
    throw "TODO: reconstruct 0x228fbf0";
}
// XP2 pending 0x228fc20
void GameCore::Definition::District_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fc20: mov    QWORD PTR [rdi+0x38],rsi
    0x228fc24: ret
    */
    throw "TODO: reconstruct 0x228fc20";
}
// XP2 pending 0x231bac0
void GameCore::Definition::District_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bac0: ret
    */
    throw "TODO: reconstruct 0x231bac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointCollectionBuilder
// XP2 pending 0x21f5970
GameCore::Definition::District_GreatPersonPoint * GameCore::Definition::District_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f5970: push   r14
    0x21f5972: push   rbx
    0x21f5973: push   rax
    0x21f5974: mov    r14,rdi
    0x21f5977: mov    edi,0x40
    0x21f597c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f5981: mov    rbx,rax
    0x21f5984: xorps  xmm0,xmm0
    0x21f5987: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f598b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f598f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f5993: movaps XMMWORD PTR [rbx],xmm0
    0x21f5996: mov    rdi,rbx
    0x21f5999: call   1f67680 <GameCore::Definition::District_GreatPersonPoint::District_GreatPersonPoint()@plt>
    0x21f599e: mov    rax,QWORD PTR [r14]
    0x21f59a1: xor    esi,esi
    0x21f59a3: mov    rdi,r14
    0x21f59a6: call   QWORD PTR [rax+0xf8]
    0x21f59ac: mov    rdi,rbx
    0x21f59af: mov    esi,eax
    0x21f59b1: call   1f18970 <GameCore::Definition::District_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x21f59b6: mov    rax,QWORD PTR [r14]
    0x21f59b9: mov    esi,0x1
    0x21f59be: mov    rdi,r14
    0x21f59c1: call   QWORD PTR [rax+0xe8]
    0x21f59c7: mov    rdi,rbx
    0x21f59ca: mov    rsi,rax
    0x21f59cd: call   1e12180 <GameCore::Definition::District_GreatPersonPoint::SetDistrictType(char const*)@plt>
    0x21f59d2: mov    rax,QWORD PTR [r14]
    0x21f59d5: mov    esi,0x2
    0x21f59da: mov    rdi,r14
    0x21f59dd: call   QWORD PTR [rax+0xe8]
    0x21f59e3: mov    rdi,rbx
    0x21f59e6: mov    rsi,rax
    0x21f59e9: call   1fb6190 <GameCore::Definition::District_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x21f59ee: mov    rax,QWORD PTR [r14]
    0x21f59f1: mov    esi,0x3
    0x21f59f6: mov    rdi,r14
    0x21f59f9: call   QWORD PTR [rax+0xf8]
    0x21f59ff: mov    rdi,rbx
    0x21f5a02: mov    esi,eax
    0x21f5a04: call   1e0bfd0 <GameCore::Definition::District_GreatPersonPoint::SetPointsPerTurn(int)@plt>
    0x21f5a09: mov    rax,rbx
    0x21f5a0c: add    rsp,0x8
    0x21f5a10: pop    rbx
    0x21f5a11: pop    r14
    0x21f5a13: ret
    0x21f5a14: mov    r14,rax
    0x21f5a17: mov    rdi,rbx
    0x21f5a1a: call   1e79f60 <operator delete(void*)@plt>
    0x21f5a1f: mov    rdi,r14
    0x21f5a22: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f5970";
}
// XP2 pending 0x21f5a30
const char * GameCore::Definition::District_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f5a30: lea    rax,[rip+0xc443ff]        # 2e39e36 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4216>
    0x21f5a37: ret
    */
    throw "TODO: reconstruct 0x21f5a30";
}
// XP2 pending 0x21f5a40
const char * GameCore::Definition::District_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f5a40: lea    rax,[rip+0xc4441f]        # 2e39e66 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4246>
    0x21f5a47: ret
    */
    throw "TODO: reconstruct 0x21f5a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder
// XP2 pending 0x228fbb0
const char * GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fbb0: lea    rax,[rip+0xbbb623]        # 2e4b1da <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x155ba>
    0x228fbb7: ret
    */
    throw "TODO: reconstruct 0x228fbb0";
}
// XP2 pending 0x228fbe0
void GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fbe0: jmp    1f2ba30 <GameCore::Definition::District_GreatPersonPoint::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    throw "TODO: reconstruct 0x228fbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder
// XP2 pending 0x228fc00
const char * GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fc00: lea    rax,[rip+0xbbb67a]        # 2e4b281 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15661>
    0x228fc07: ret
    */
    throw "TODO: reconstruct 0x228fc00";
}
// XP2 pending 0x228fc10
void GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fc10: jmp    1efb6f0 <GameCore::Definition::District_GreatPersonPoint::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    throw "TODO: reconstruct 0x228fc10";
}
#endif // XP2 scaffold
