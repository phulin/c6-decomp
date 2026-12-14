
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedDistrict
// XP2 pending 0x2246040
GameCore::Definition::RandomEvent_PillagedDistrict::RandomEvent_PillagedDistrict() {
    /* XP2 assembly
    0x2246040: push   r15
    0x2246042: push   r14
    0x2246044: push   rbx
    0x2246045: mov    rbx,rdi
    0x2246048: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224604d: mov    rax,QWORD PTR [rip+0x18c048c]        # 3b064e0 <vtable for GameCore::Definition::RandomEvent_PillagedDistrict+0xdf638>
    0x2246054: add    rax,0x10
    0x2246058: mov    QWORD PTR [rbx],rax
    0x224605b: lea    r14,[rbx+0x20]
    0x224605f: mov    rdi,r14
    0x2246062: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246067: lea    rdi,[rbx+0x28]
    0x224606b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2246070: pop    rbx
    0x2246071: pop    r14
    0x2246073: pop    r15
    0x2246075: ret
    0x2246076: mov    r15,rax
    0x2246079: mov    rdi,r14
    0x224607c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2246081: jmp    2246086
    0x2246083: mov    r15,rax
    0x2246086: mov    rdi,rbx
    0x2246089: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224608e: mov    rdi,r15
    0x2246091: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2246040";
}
// XP2 pending 0x227f7d0
GameCore::Definition::RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict() {
    /* XP2 assembly
    0x227f7d0: push   rbx
    0x227f7d1: mov    rbx,rdi
    0x227f7d4: mov    rax,QWORD PTR [rip+0x1886d05]        # 3b064e0 <vtable for GameCore::Definition::RandomEvent_PillagedDistrict+0xdf638>
    0x227f7db: add    rax,0x10
    0x227f7df: mov    QWORD PTR [rbx],rax
    0x227f7e2: lea    rdi,[rbx+0x28]
    0x227f7e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7eb: lea    rdi,[rbx+0x20]
    0x227f7ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f7f4: mov    rdi,rbx
    0x227f7f7: pop    rbx
    0x227f7f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f7d0";
}
// XP2 pending 0x227f800
GameCore::Definition::RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict() {
    /* XP2 assembly
    0x227f800: push   rbx
    0x227f801: mov    rbx,rdi
    0x227f804: call   1e522f0 <GameCore::Definition::RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict()@plt>
    0x227f809: mov    rdi,rbx
    0x227f80c: pop    rbx
    0x227f80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f800";
}
// XP2 pending 0x22460a0
void GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x22460a0: mov    DWORD PTR [rdi+0x10],esi
    0x22460a3: ret
    */
    throw "TODO: reconstruct 0x22460a0";
}
// XP2 pending 0x22fa540
void GameCore::Definition::RandomEvent_PillagedDistrict::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fa540: mov    DWORD PTR [rdi+0x14],esi
    0x22fa543: ret
    */
    throw "TODO: reconstruct 0x22fa540";
}
// XP2 pending 0x2209900
void GameCore::Definition::RandomEvent_PillagedDistrict::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x2209900: push   r14
    0x2209902: push   rbx
    0x2209903: push   rax
    0x2209904: mov    rbx,rsi
    0x2209907: mov    r14,rdi
    0x220990a: lea    rdi,[r14+0x20]
    0x220990e: test   rbx,rbx
    0x2209911: je     2209925
    0x2209913: mov    rsi,rbx
    0x2209916: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220991b: mov    rdi,rbx
    0x220991e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209923: jmp    220992c
    0x2209925: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220992a: xor    eax,eax
    0x220992c: mov    DWORD PTR [r14+0x18],eax
    0x2209930: add    rsp,0x8
    0x2209934: pop    rbx
    0x2209935: pop    r14
    0x2209937: ret
    */
    throw "TODO: reconstruct 0x2209900";
}
// XP2 pending 0x2209940
void GameCore::Definition::RandomEvent_PillagedDistrict::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209940: push   r14
    0x2209942: push   rbx
    0x2209943: push   rax
    0x2209944: mov    rbx,rsi
    0x2209947: mov    r14,rdi
    0x220994a: lea    rdi,[r14+0x28]
    0x220994e: test   rbx,rbx
    0x2209951: je     2209965
    0x2209953: mov    rsi,rbx
    0x2209956: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220995b: mov    rdi,rbx
    0x220995e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209963: jmp    220996c
    0x2209965: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220996a: xor    eax,eax
    0x220996c: mov    DWORD PTR [r14+0x1c],eax
    0x2209970: add    rsp,0x8
    0x2209974: pop    rbx
    0x2209975: pop    r14
    0x2209977: ret
    */
    throw "TODO: reconstruct 0x2209940";
}
// XP2 pending 0x231db70
void GameCore::Definition::RandomEvent_PillagedDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db70: ret
    */
    throw "TODO: reconstruct 0x231db70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder
// XP2 pending 0x2209980
GameCore::Definition::RandomEvent_PillagedDistrict * GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209980: push   r14
    0x2209982: push   rbx
    0x2209983: push   rax
    0x2209984: mov    r14,rdi
    0x2209987: mov    edi,0x30
    0x220998c: call   1e72570 <operator new(unsigned long)@plt>
    0x2209991: mov    rbx,rax
    0x2209994: xorps  xmm0,xmm0
    0x2209997: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x220999b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x220999f: movaps XMMWORD PTR [rbx],xmm0
    0x22099a2: mov    rdi,rbx
    0x22099a5: call   1ed4f70 <GameCore::Definition::RandomEvent_PillagedDistrict::RandomEvent_PillagedDistrict()@plt>
    0x22099aa: mov    rax,QWORD PTR [r14]
    0x22099ad: xor    esi,esi
    0x22099af: mov    rdi,r14
    0x22099b2: call   QWORD PTR [rax+0xf8]
    0x22099b8: mov    rdi,rbx
    0x22099bb: mov    esi,eax
    0x22099bd: call   1f43520 <GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int)@plt>
    0x22099c2: mov    rax,QWORD PTR [r14]
    0x22099c5: mov    esi,0x1
    0x22099ca: mov    rdi,r14
    0x22099cd: call   QWORD PTR [rax+0xe8]
    0x22099d3: mov    rdi,rbx
    0x22099d6: mov    rsi,rax
    0x22099d9: call   1f0a6f0 <GameCore::Definition::RandomEvent_PillagedDistrict::SetDistrictType(char const*)@plt>
    0x22099de: mov    rax,QWORD PTR [r14]
    0x22099e1: mov    esi,0x2
    0x22099e6: mov    rdi,r14
    0x22099e9: call   QWORD PTR [rax+0xe8]
    0x22099ef: mov    rdi,rbx
    0x22099f2: mov    rsi,rax
    0x22099f5: call   1f17ff0 <GameCore::Definition::RandomEvent_PillagedDistrict::SetRandomEventType(char const*)@plt>
    0x22099fa: mov    rax,rbx
    0x22099fd: add    rsp,0x8
    0x2209a01: pop    rbx
    0x2209a02: pop    r14
    0x2209a04: ret
    0x2209a05: mov    r14,rax
    0x2209a08: mov    rdi,rbx
    0x2209a0b: call   1e79f60 <operator delete(void*)@plt>
    0x2209a10: mov    rdi,r14
    0x2209a13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209980";
}
// XP2 pending 0x2209a20
const char * GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2209a20: lea    rax,[rip+0xc368ae]        # 2e402d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa6b5>
    0x2209a27: ret
    */
    throw "TODO: reconstruct 0x2209a20";
}
// XP2 pending 0x2209a30
const char * GameCore::Definition::RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2209a30: lea    rax,[rip+0xc368d1]        # 2e40308 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa6e8>
    0x2209a37: ret
    */
    throw "TODO: reconstruct 0x2209a30";
}
#endif // XP2 scaffold
