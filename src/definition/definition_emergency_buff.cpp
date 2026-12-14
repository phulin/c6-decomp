
#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuff
// XP2 pending 0x2231980
GameCore::Definition::EmergencyBuff::EmergencyBuff() {
    /* XP2 assembly
    0x2231980: push   r15
    0x2231982: push   r14
    0x2231984: push   r12
    0x2231986: push   rbx
    0x2231987: push   rax
    0x2231988: mov    rbx,rdi
    0x223198b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231990: mov    rax,QWORD PTR [rip+0x18e3c21]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x2231997: add    rax,0x10
    0x223199b: mov    QWORD PTR [rbx],rax
    0x223199e: lea    r14,[rbx+0x20]
    0x22319a2: mov    rdi,r14
    0x22319a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319aa: lea    r12,[rbx+0x28]
    0x22319ae: mov    rdi,r12
    0x22319b1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319b6: lea    rdi,[rbx+0x30]
    0x22319ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22319bf: add    rsp,0x8
    0x22319c3: pop    rbx
    0x22319c4: pop    r12
    0x22319c6: pop    r14
    0x22319c8: pop    r15
    0x22319ca: ret
    0x22319cb: mov    r15,rax
    0x22319ce: mov    rdi,r12
    0x22319d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319d6: jmp    22319db
    0x22319d8: mov    r15,rax
    0x22319db: mov    rdi,r14
    0x22319de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319e3: jmp    22319e8
    0x22319e5: mov    r15,rax
    0x22319e8: mov    rdi,rbx
    0x22319eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22319f0: mov    rdi,r15
    0x22319f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2231980";
}
// XP2 pending 0x227b530
GameCore::Definition::EmergencyBuff::~EmergencyBuff() {
    /* XP2 assembly
    0x227b530: push   rbx
    0x227b531: mov    rbx,rdi
    0x227b534: mov    rax,QWORD PTR [rip+0x189a07d]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x227b53b: add    rax,0x10
    0x227b53f: mov    QWORD PTR [rbx],rax
    0x227b542: lea    rdi,[rbx+0x30]
    0x227b546: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b54b: lea    rdi,[rbx+0x28]
    0x227b54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b554: lea    rdi,[rbx+0x20]
    0x227b558: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b55d: mov    rdi,rbx
    0x227b560: pop    rbx
    0x227b561: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227b530";
}
// XP2 pending 0x227b570
GameCore::Definition::EmergencyBuff::~EmergencyBuff() {
    /* XP2 assembly
    0x227b570: push   rbx
    0x227b571: mov    rbx,rdi
    0x227b574: call   1f4ae80 <GameCore::Definition::EmergencyBuff::~EmergencyBuff()@plt>
    0x227b579: mov    rdi,rbx
    0x227b57c: pop    rbx
    0x227b57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227b570";
}
// XP2 pending 0x228fd70
int32 GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228fd70: mov    eax,DWORD PTR [rdi+0x10]
    0x228fd73: ret
    */
    throw "TODO: reconstruct 0x228fd70";
}
// XP2 pending 0x2231a00
void GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2231a00: mov    DWORD PTR [rdi+0x10],esi
    0x2231a03: ret
    */
    throw "TODO: reconstruct 0x2231a00";
}
// XP2 pending 0x22c65e0
void GameCore::Definition::EmergencyBuff::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22c65e0: mov    DWORD PTR [rdi+0x14],esi
    0x22c65e3: ret
    */
    throw "TODO: reconstruct 0x22c65e0";
}
// XP2 pending 0x272e920
const char * GameCore::Definition::EmergencyBuff::GetDescription() const {
    /* XP2 assembly
    0x272e920: push   rbx
    0x272e921: mov    rbx,rdi
    0x272e924: add    rbx,0x30
    0x272e928: mov    rdi,rbx
    0x272e92b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x272e930: test   al,al
    0x272e932: je     272e945
    0x272e934: mov    rdi,rbx
    0x272e937: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x272e93c: mov    rdi,rax
    0x272e93f: pop    rbx
    0x272e940: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x272e945: xor    eax,eax
    0x272e947: pop    rbx
    0x272e948: ret
    */
    throw "TODO: reconstruct 0x272e920";
}
// XP2 pending 0x21f65b0
void GameCore::Definition::EmergencyBuff::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f65b0: push   r14
    0x21f65b2: push   rbx
    0x21f65b3: push   rax
    0x21f65b4: mov    rbx,rdi
    0x21f65b7: test   rsi,rsi
    0x21f65ba: je     21f65e6
    0x21f65bc: mov    r14,rsp
    0x21f65bf: mov    rdi,r14
    0x21f65c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f65c7: add    rbx,0x30
    0x21f65cb: mov    rdi,rbx
    0x21f65ce: mov    rsi,r14
    0x21f65d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f65d6: mov    rdi,rsp
    0x21f65d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f65de: add    rsp,0x8
    0x21f65e2: pop    rbx
    0x21f65e3: pop    r14
    0x21f65e5: ret
    0x21f65e6: add    rbx,0x30
    0x21f65ea: mov    rdi,rbx
    0x21f65ed: add    rsp,0x8
    0x21f65f1: pop    rbx
    0x21f65f2: pop    r14
    0x21f65f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f65f9: mov    rbx,rax
    0x21f65fc: mov    rdi,rsp
    0x21f65ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f6604: mov    rdi,rbx
    0x21f6607: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f65b0";
}
// XP2 pending 0x21f6610
void GameCore::Definition::EmergencyBuff::SetEmergencyType(const char * emergencyType) {
    /* XP2 assembly
    0x21f6610: push   r14
    0x21f6612: push   rbx
    0x21f6613: push   rax
    0x21f6614: mov    rbx,rsi
    0x21f6617: mov    r14,rdi
    0x21f661a: lea    rdi,[r14+0x20]
    0x21f661e: test   rbx,rbx
    0x21f6621: je     21f6635
    0x21f6623: mov    rsi,rbx
    0x21f6626: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f662b: mov    rdi,rbx
    0x21f662e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6633: jmp    21f663c
    0x21f6635: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f663a: xor    eax,eax
    0x21f663c: mov    DWORD PTR [r14+0x18],eax
    0x21f6640: add    rsp,0x8
    0x21f6644: pop    rbx
    0x21f6645: pop    r14
    0x21f6647: ret
    */
    throw "TODO: reconstruct 0x21f6610";
}
// XP2 pending 0x21f6650
void GameCore::Definition::EmergencyBuff::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21f6650: push   r14
    0x21f6652: push   rbx
    0x21f6653: push   rax
    0x21f6654: mov    rbx,rsi
    0x21f6657: mov    r14,rdi
    0x21f665a: lea    rdi,[r14+0x28]
    0x21f665e: test   rbx,rbx
    0x21f6661: je     21f6675
    0x21f6663: mov    rsi,rbx
    0x21f6666: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f666b: mov    rdi,rbx
    0x21f666e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f6673: jmp    21f667c
    0x21f6675: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f667a: xor    eax,eax
    0x21f667c: mov    DWORD PTR [r14+0x1c],eax
    0x21f6680: add    rsp,0x8
    0x21f6684: pop    rbx
    0x21f6685: pop    r14
    0x21f6687: ret
    */
    throw "TODO: reconstruct 0x21f6650";
}
// XP2 pending 0x2290c30
void GameCore::Definition::EmergencyBuff::SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef) {
    /* XP2 assembly
    0x2290c30: mov    QWORD PTR [rdi+0x40],rsi
    0x2290c34: ret
    */
    throw "TODO: reconstruct 0x2290c30";
}
// XP2 pending 0x231bc20
void GameCore::Definition::EmergencyBuff::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bc20: ret
    */
    throw "TODO: reconstruct 0x231bc20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuffCollectionBuilder
// XP2 pending 0x21f6690
GameCore::Definition::EmergencyBuff * GameCore::Definition::EmergencyBuffCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f6690: push   r14
    0x21f6692: push   rbx
    0x21f6693: push   rax
    0x21f6694: mov    r14,rdi
    0x21f6697: mov    edi,0x48
    0x21f669c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f66a1: mov    rbx,rax
    0x21f66a4: xorps  xmm0,xmm0
    0x21f66a7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21f66ab: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21f66af: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21f66b3: movaps XMMWORD PTR [rbx],xmm0
    0x21f66b6: mov    QWORD PTR [rbx+0x40],0x0
    0x21f66be: mov    rdi,rbx
    0x21f66c1: call   1f47be0 <GameCore::Definition::EmergencyBuff::EmergencyBuff()@plt>
    0x21f66c6: mov    rax,QWORD PTR [r14]
    0x21f66c9: xor    esi,esi
    0x21f66cb: mov    rdi,r14
    0x21f66ce: call   QWORD PTR [rax+0xf8]
    0x21f66d4: mov    rdi,rbx
    0x21f66d7: mov    esi,eax
    0x21f66d9: call   1f75600 <GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int)@plt>
    0x21f66de: mov    rax,QWORD PTR [r14]
    0x21f66e1: mov    esi,0x1
    0x21f66e6: mov    rdi,r14
    0x21f66e9: call   QWORD PTR [rax+0xd0]
    0x21f66ef: cmp    eax,0x5
    0x21f66f2: jne    21f66fb
    0x21f66f4: xor    esi,esi
    0x21f66f6: mov    rdi,rbx
    0x21f66f9: jmp    21f6712
    0x21f66fb: mov    rax,QWORD PTR [r14]
    0x21f66fe: mov    esi,0x1
    0x21f6703: mov    rdi,r14
    0x21f6706: call   QWORD PTR [rax+0xe8]
    0x21f670c: mov    rdi,rbx
    0x21f670f: mov    rsi,rax
    0x21f6712: call   1e73b50 <GameCore::Definition::EmergencyBuff::SetDescription(char const*)@plt>
    0x21f6717: mov    rax,QWORD PTR [r14]
    0x21f671a: mov    esi,0x2
    0x21f671f: mov    rdi,r14
    0x21f6722: call   QWORD PTR [rax+0xe8]
    0x21f6728: mov    rdi,rbx
    0x21f672b: mov    rsi,rax
    0x21f672e: call   1f90ec0 <GameCore::Definition::EmergencyBuff::SetEmergencyType(char const*)@plt>
    0x21f6733: mov    rax,QWORD PTR [r14]
    0x21f6736: mov    esi,0x3
    0x21f673b: mov    rdi,r14
    0x21f673e: call   QWORD PTR [rax+0xe8]
    0x21f6744: mov    rdi,rbx
    0x21f6747: mov    rsi,rax
    0x21f674a: call   1f97e20 <GameCore::Definition::EmergencyBuff::SetModifierID(char const*)@plt>
    0x21f674f: mov    rax,rbx
    0x21f6752: add    rsp,0x8
    0x21f6756: pop    rbx
    0x21f6757: pop    r14
    0x21f6759: ret
    0x21f675a: mov    r14,rax
    0x21f675d: mov    rdi,rbx
    0x21f6760: call   1e79f60 <operator delete(void*)@plt>
    0x21f6765: mov    rdi,r14
    0x21f6768: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f6690";
}
// XP2 pending 0x21f6770
const char * GameCore::Definition::EmergencyBuffCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6770: lea    rax,[rip+0xc43ab7]        # 2e3a22e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x460e>
    0x21f6777: ret
    */
    throw "TODO: reconstruct 0x21f6770";
}
// XP2 pending 0x21f6780
const char * GameCore::Definition::EmergencyBuffCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6780: lea    rax,[rip+0xc43acb]        # 2e3a252 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4632>
    0x21f6787: ret
    */
    throw "TODO: reconstruct 0x21f6780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder
// XP2 pending 0x2290bf0
const char * GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290bf0: lea    rax,[rip+0xbbace9]        # 2e4b8e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15cc0>
    0x2290bf7: ret
    */
    throw "TODO: reconstruct 0x2290bf0";
}
// XP2 pending 0x2290c20
void GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef) {
    /* XP2 assembly
    0x2290c20: jmp    1f68cd0 <GameCore::Definition::EmergencyBuff::SetEmergencyRef(GameCore::Definition::EmergencyAlliance const*)@plt>
    */
    throw "TODO: reconstruct 0x2290c20";
}
#endif // XP2 scaffold
