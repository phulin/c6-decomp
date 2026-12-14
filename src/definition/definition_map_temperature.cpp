
#if 0 // XP2 scaffold
// GameCore::Definition::MapTemperature
// XP2 pending 0x223e8d0
GameCore::Definition::MapTemperature::MapTemperature() {
    /* XP2 assembly
    0x223e8d0: push   r15
    0x223e8d2: push   r14
    0x223e8d4: push   r12
    0x223e8d6: push   rbx
    0x223e8d7: push   rax
    0x223e8d8: mov    rbx,rdi
    0x223e8db: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e8e0: mov    rax,QWORD PTR [rip+0x18dd5b1]        # 3b1be98 <vtable for GameCore::Definition::MapTemperature+0xf5f30>
    0x223e8e7: add    rax,0x10
    0x223e8eb: mov    QWORD PTR [rbx],rax
    0x223e8ee: lea    rdi,[rbx+0x1c]
    0x223e8f2: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x223e8f7: lea    rdi,[rbx+0x24]
    0x223e8fb: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x223e900: lea    r14,[rbx+0x30]
    0x223e904: mov    rdi,r14
    0x223e907: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e90c: lea    r12,[rbx+0x38]
    0x223e910: mov    rdi,r12
    0x223e913: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e918: lea    rdi,[rbx+0x40]
    0x223e91c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e921: add    rsp,0x8
    0x223e925: pop    rbx
    0x223e926: pop    r12
    0x223e928: pop    r14
    0x223e92a: pop    r15
    0x223e92c: ret
    0x223e92d: mov    r15,rax
    0x223e930: mov    rdi,r12
    0x223e933: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e938: jmp    223e93d
    0x223e93a: mov    r15,rax
    0x223e93d: mov    rdi,r14
    0x223e940: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e945: jmp    223e94a
    0x223e947: mov    r15,rax
    0x223e94a: mov    rdi,rbx
    0x223e94d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e952: mov    rdi,r15
    0x223e955: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x223e8d0";
}
// XP2 pending 0x227de30
GameCore::Definition::MapTemperature::~MapTemperature() {
    /* XP2 assembly
    0x227de30: push   rbx
    0x227de31: mov    rbx,rdi
    0x227de34: mov    rax,QWORD PTR [rip+0x189e05d]        # 3b1be98 <vtable for GameCore::Definition::MapTemperature+0xf5f30>
    0x227de3b: add    rax,0x10
    0x227de3f: mov    QWORD PTR [rbx],rax
    0x227de42: lea    rdi,[rbx+0x40]
    0x227de46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de4b: lea    rdi,[rbx+0x38]
    0x227de4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de54: lea    rdi,[rbx+0x30]
    0x227de58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227de5d: mov    rdi,rbx
    0x227de60: pop    rbx
    0x227de61: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227de30";
}
// XP2 pending 0x227de70
GameCore::Definition::MapTemperature::~MapTemperature() {
    /* XP2 assembly
    0x227de70: push   rbx
    0x227de71: mov    rbx,rdi
    0x227de74: call   1ebaff0 <GameCore::Definition::MapTemperature::~MapTemperature()@plt>
    0x227de79: mov    rdi,rbx
    0x227de7c: pop    rbx
    0x227de7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227de70";
}
// XP2 pending 0x223e960
void GameCore::Definition::MapTemperature::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223e960: mov    DWORD PTR [rdi+0x10],esi
    0x223e963: ret
    */
    throw "TODO: reconstruct 0x223e960";
}
// XP2 pending 0x22e5450
void GameCore::Definition::MapTemperature::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e5450: mov    DWORD PTR [rdi+0x14],esi
    0x22e5453: ret
    */
    throw "TODO: reconstruct 0x22e5450";
}
// XP2 pending 0x22e5980
uint32 GameCore::Definition::MapTemperature::GetTypeHash() const {
    /* XP2 assembly
    0x22e5980: mov    eax,DWORD PTR [rdi+0x18]
    0x22e5983: ret
    */
    throw "TODO: reconstruct 0x22e5980";
}
// XP2 pending 0x231ced0
const char * GameCore::Definition::MapTemperature::GetTypeName() const {
    /* XP2 assembly
    0x231ced0: add    rdi,0x38
    0x231ced4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ced0";
}
// XP2 pending 0x2973ec0
GameCore::Optional<float> GameCore::Definition::MapTemperature::GetAverageStartingTemperature() const {
    /* XP2 assembly
    0x2973ec0: push   rbx
    0x2973ec1: mov    rbx,rdi
    0x2973ec4: add    rsi,0x1c
    0x2973ec8: call   1f27fd0 <GameCore::Optional<float>::Optional(GameCore::Optional<float> const&)@plt>
    0x2973ecd: mov    rax,rbx
    0x2973ed0: pop    rbx
    0x2973ed1: ret
    */
    throw "TODO: reconstruct 0x2973ec0";
}
// XP2 pending 0x223e970
void GameCore::Definition::MapTemperature::SetAverageStartingTemperature(const GameCore::Optional<float> & averageStartingTemperature) {
    /* XP2 assembly
    0x223e970: add    rdi,0x1c
    0x223e974: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    throw "TODO: reconstruct 0x223e970";
}
// XP2 pending 0x22021f0
void GameCore::Definition::MapTemperature::SetDescription(const char * description) {
    /* XP2 assembly
    0x22021f0: add    rdi,0x30
    0x22021f4: test   rsi,rsi
    0x22021f7: je     22021fe
    0x22021f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22021fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22021f0";
}
// XP2 pending 0x2202210
void GameCore::Definition::MapTemperature::SetMapTemperatureType(const char * mapTemperatureType) {
    /* XP2 assembly
    0x2202210: push   r14
    0x2202212: push   rbx
    0x2202213: push   rax
    0x2202214: mov    rbx,rsi
    0x2202217: mov    r14,rdi
    0x220221a: lea    rdi,[r14+0x38]
    0x220221e: test   rbx,rbx
    0x2202221: je     2202235
    0x2202223: mov    rsi,rbx
    0x2202226: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220222b: mov    rdi,rbx
    0x220222e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2202233: jmp    220223c
    0x2202235: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220223a: xor    eax,eax
    0x220223c: mov    DWORD PTR [r14+0x18],eax
    0x2202240: add    rsp,0x8
    0x2202244: pop    rbx
    0x2202245: pop    r14
    0x2202247: ret
    */
    throw "TODO: reconstruct 0x2202210";
}
// XP2 pending 0x2202250
void GameCore::Definition::MapTemperature::SetName(const char * name) {
    /* XP2 assembly
    0x2202250: add    rdi,0x40
    0x2202254: test   rsi,rsi
    0x2202257: je     220225e
    0x2202259: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220225e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202250";
}
// XP2 pending 0x223e980
void GameCore::Definition::MapTemperature::SetScale(const GameCore::Optional<float> & scale) {
    /* XP2 assembly
    0x223e980: add    rdi,0x24
    0x223e984: jmp    1f11640 <GameCore::Optional<float>::operator=(GameCore::Optional<float> const&)@plt>
    */
    throw "TODO: reconstruct 0x223e980";
}
// XP2 pending 0x231cea0
void GameCore::Definition::MapTemperature::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cea0: push   r14
    0x231cea2: push   rbx
    0x231cea3: push   rax
    0x231cea4: mov    r14,rsi
    0x231cea7: mov    rbx,rdi
    0x231ceaa: call   1edbeb0 <GameCore::Definition::MapTemperature::GetTypeName() const@plt>
    0x231ceaf: mov    rdi,rbx
    0x231ceb2: mov    rsi,r14
    0x231ceb5: mov    rdx,rax
    0x231ceb8: add    rsp,0x8
    0x231cebc: pop    rbx
    0x231cebd: pop    r14
    0x231cebf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MapTemperatureCollectionBuilder
// XP2 pending 0x2202270
GameCore::Definition::MapTemperature * GameCore::Definition::MapTemperatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202270: push   r15
    0x2202272: push   r14
    0x2202274: push   rbx
    0x2202275: sub    rsp,0x10
    0x2202279: mov    rbx,rdi
    0x220227c: mov    edi,0x48
    0x2202281: call   1e72570 <operator new(unsigned long)@plt>
    0x2202286: mov    r14,rax
    0x2202289: xorps  xmm0,xmm0
    0x220228c: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2202291: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202296: movaps XMMWORD PTR [r14+0x10],xmm0
    0x220229b: movaps XMMWORD PTR [r14],xmm0
    0x220229f: mov    QWORD PTR [r14+0x40],0x0
    0x22022a7: mov    rdi,r14
    0x22022aa: call   1f80500 <GameCore::Definition::MapTemperature::MapTemperature()@plt>
    0x22022af: mov    rax,QWORD PTR [rbx]
    0x22022b2: xor    esi,esi
    0x22022b4: mov    rdi,rbx
    0x22022b7: call   QWORD PTR [rax+0xf8]
    0x22022bd: mov    rdi,r14
    0x22022c0: mov    esi,eax
    0x22022c2: call   1e7de20 <GameCore::Definition::MapTemperature::SetDatabaseRowId(int)@plt>
    0x22022c7: mov    rax,QWORD PTR [rbx]
    0x22022ca: mov    esi,0x1
    0x22022cf: mov    rdi,rbx
    0x22022d2: call   QWORD PTR [rax+0xd0]
    0x22022d8: cmp    eax,0x5
    0x22022db: jne    22022f7
    0x22022dd: mov    QWORD PTR [rsp],0x0
    0x22022e5: lea    r15,[rsp+0x8]
    0x22022ea: mov    rsi,rsp
    0x22022ed: mov    rdi,r15
    0x22022f0: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x22022f5: jmp    220231d
    0x22022f7: mov    rax,QWORD PTR [rbx]
    0x22022fa: mov    esi,0x1
    0x22022ff: mov    rdi,rbx
    0x2202302: call   QWORD PTR [rax+0x118]
    0x2202308: movss  DWORD PTR [rsp],xmm0
    0x220230d: lea    r15,[rsp+0x8]
    0x2202312: mov    rsi,rsp
    0x2202315: mov    rdi,r15
    0x2202318: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x220231d: mov    rdi,r14
    0x2202320: mov    rsi,r15
    0x2202323: call   1e02b20 <GameCore::Definition::MapTemperature::SetAverageStartingTemperature(GameCore::Optional<float> const&)@plt>
    0x2202328: mov    rax,QWORD PTR [rbx]
    0x220232b: mov    esi,0x2
    0x2202330: mov    rdi,rbx
    0x2202333: call   QWORD PTR [rax+0xe8]
    0x2202339: mov    rdi,r14
    0x220233c: mov    rsi,rax
    0x220233f: call   1f56d50 <GameCore::Definition::MapTemperature::SetDescription(char const*)@plt>
    0x2202344: mov    rax,QWORD PTR [rbx]
    0x2202347: mov    esi,0x3
    0x220234c: mov    rdi,rbx
    0x220234f: call   QWORD PTR [rax+0xe8]
    0x2202355: mov    rdi,r14
    0x2202358: mov    rsi,rax
    0x220235b: call   1e47f70 <GameCore::Definition::MapTemperature::SetMapTemperatureType(char const*)@plt>
    0x2202360: mov    rax,QWORD PTR [rbx]
    0x2202363: mov    esi,0x4
    0x2202368: mov    rdi,rbx
    0x220236b: call   QWORD PTR [rax+0xe8]
    0x2202371: mov    rdi,r14
    0x2202374: mov    rsi,rax
    0x2202377: call   1f9b1e0 <GameCore::Definition::MapTemperature::SetName(char const*)@plt>
    0x220237c: mov    rax,QWORD PTR [rbx]
    0x220237f: mov    esi,0x5
    0x2202384: mov    rdi,rbx
    0x2202387: call   QWORD PTR [rax+0xd0]
    0x220238d: cmp    eax,0x5
    0x2202390: jne    22023ac
    0x2202392: mov    QWORD PTR [rsp],0x0
    0x220239a: lea    rbx,[rsp+0x8]
    0x220239f: mov    rsi,rsp
    0x22023a2: mov    rdi,rbx
    0x22023a5: call   1e33100 <GameCore::Optional<float>::Optional(decltype(nullptr) const&)@plt>
    0x22023aa: jmp    22023d2
    0x22023ac: mov    rax,QWORD PTR [rbx]
    0x22023af: mov    esi,0x5
    0x22023b4: mov    rdi,rbx
    0x22023b7: call   QWORD PTR [rax+0x118]
    0x22023bd: movss  DWORD PTR [rsp],xmm0
    0x22023c2: lea    rbx,[rsp+0x8]
    0x22023c7: mov    rsi,rsp
    0x22023ca: mov    rdi,rbx
    0x22023cd: call   1f04080 <GameCore::Optional<float>::Optional(float const&)@plt>
    0x22023d2: mov    rdi,r14
    0x22023d5: mov    rsi,rbx
    0x22023d8: call   1e97c20 <GameCore::Definition::MapTemperature::SetScale(GameCore::Optional<float> const&)@plt>
    0x22023dd: mov    rax,r14
    0x22023e0: add    rsp,0x10
    0x22023e4: pop    rbx
    0x22023e5: pop    r14
    0x22023e7: pop    r15
    0x22023e9: ret
    0x22023ea: mov    rbx,rax
    0x22023ed: mov    rdi,r14
    0x22023f0: call   1e79f60 <operator delete(void*)@plt>
    0x22023f5: mov    rdi,rbx
    0x22023f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202270";
}
// XP2 pending 0x2202400
const char * GameCore::Definition::MapTemperatureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202400: lea    rax,[rip+0xc3ba1e]        # 2e3de25 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8205>
    0x2202407: ret
    */
    throw "TODO: reconstruct 0x2202400";
}
// XP2 pending 0x2202410
const char * GameCore::Definition::MapTemperatureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202410: lea    rax,[rip+0xc3ba33]        # 2e3de4a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x822a>
    0x2202417: ret
    */
    throw "TODO: reconstruct 0x2202410";
}
#endif // XP2 scaffold
