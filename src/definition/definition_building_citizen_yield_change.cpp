
#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChange
// XP2 pending 0x2226f30
GameCore::Definition::Building_CitizenYieldChange::Building_CitizenYieldChange() {
    /* XP2 assembly
    0x2226f30: push   r15
    0x2226f32: push   r14
    0x2226f34: push   rbx
    0x2226f35: mov    rbx,rdi
    0x2226f38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226f3d: mov    rax,QWORD PTR [rip+0x18ee994]        # 3b158d8 <vtable for GameCore::Definition::Building_CitizenYieldChange+0xf1c70>
    0x2226f44: add    rax,0x10
    0x2226f48: mov    QWORD PTR [rbx],rax
    0x2226f4b: lea    r14,[rbx+0x28]
    0x2226f4f: mov    rdi,r14
    0x2226f52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226f57: lea    rdi,[rbx+0x30]
    0x2226f5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226f60: pop    rbx
    0x2226f61: pop    r14
    0x2226f63: pop    r15
    0x2226f65: ret
    0x2226f66: mov    r15,rax
    0x2226f69: mov    rdi,r14
    0x2226f6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226f71: jmp    2226f76
    0x2226f73: mov    r15,rax
    0x2226f76: mov    rdi,rbx
    0x2226f79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226f7e: mov    rdi,r15
    0x2226f81: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2226f30";
}
// XP2 pending 0x22794f0
GameCore::Definition::Building_CitizenYieldChange::~Building_CitizenYieldChange() {
    /* XP2 assembly
    0x22794f0: push   rbx
    0x22794f1: mov    rbx,rdi
    0x22794f4: mov    rax,QWORD PTR [rip+0x189c3dd]        # 3b158d8 <vtable for GameCore::Definition::Building_CitizenYieldChange+0xf1c70>
    0x22794fb: add    rax,0x10
    0x22794ff: mov    QWORD PTR [rbx],rax
    0x2279502: lea    rdi,[rbx+0x30]
    0x2279506: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227950b: lea    rdi,[rbx+0x28]
    0x227950f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279514: mov    rdi,rbx
    0x2279517: pop    rbx
    0x2279518: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x22794f0";
}
// XP2 pending 0x2279520
GameCore::Definition::Building_CitizenYieldChange::~Building_CitizenYieldChange() {
    /* XP2 assembly
    0x2279520: push   rbx
    0x2279521: mov    rbx,rdi
    0x2279524: call   1e97a90 <GameCore::Definition::Building_CitizenYieldChange::~Building_CitizenYieldChange()@plt>
    0x2279529: mov    rdi,rbx
    0x227952c: pop    rbx
    0x227952d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2279520";
}
// XP2 pending 0x2284700
int32 GameCore::Definition::Building_CitizenYieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284700: mov    eax,DWORD PTR [rdi+0x10]
    0x2284703: ret
    */
    throw "TODO: reconstruct 0x2284700";
}
// XP2 pending 0x2226f90
void GameCore::Definition::Building_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2226f90: mov    DWORD PTR [rdi+0x10],esi
    0x2226f93: ret
    */
    throw "TODO: reconstruct 0x2226f90";
}
// XP2 pending 0x22b14d0
void GameCore::Definition::Building_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22b14d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b14d3: ret
    */
    throw "TODO: reconstruct 0x22b14d0";
}
// XP2 pending 0x21edb80
void GameCore::Definition::Building_CitizenYieldChange::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21edb80: push   r14
    0x21edb82: push   rbx
    0x21edb83: push   rax
    0x21edb84: mov    rbx,rsi
    0x21edb87: mov    r14,rdi
    0x21edb8a: lea    rdi,[r14+0x28]
    0x21edb8e: test   rbx,rbx
    0x21edb91: je     21edba5
    0x21edb93: mov    rsi,rbx
    0x21edb96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edb9b: mov    rdi,rbx
    0x21edb9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21edba3: jmp    21edbac
    0x21edba5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21edbaa: xor    eax,eax
    0x21edbac: mov    DWORD PTR [r14+0x18],eax
    0x21edbb0: add    rsp,0x8
    0x21edbb4: pop    rbx
    0x21edbb5: pop    r14
    0x21edbb7: ret
    */
    throw "TODO: reconstruct 0x21edb80";
}
// XP2 pending 0x2226fa0
void GameCore::Definition::Building_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    /* XP2 assembly
    0x2226fa0: mov    DWORD PTR [rdi+0x20],esi
    0x2226fa3: ret
    */
    throw "TODO: reconstruct 0x2226fa0";
}
// XP2 pending 0x21edbc0
void GameCore::Definition::Building_CitizenYieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21edbc0: push   r14
    0x21edbc2: push   rbx
    0x21edbc3: push   rax
    0x21edbc4: mov    rbx,rsi
    0x21edbc7: mov    r14,rdi
    0x21edbca: lea    rdi,[r14+0x30]
    0x21edbce: test   rbx,rbx
    0x21edbd1: je     21edbe5
    0x21edbd3: mov    rsi,rbx
    0x21edbd6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edbdb: mov    rdi,rbx
    0x21edbde: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21edbe3: jmp    21edbec
    0x21edbe5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21edbea: xor    eax,eax
    0x21edbec: mov    DWORD PTR [r14+0x1c],eax
    0x21edbf0: add    rsp,0x8
    0x21edbf4: pop    rbx
    0x21edbf5: pop    r14
    0x21edbf7: ret
    */
    throw "TODO: reconstruct 0x21edbc0";
}
// XP2 pending 0x22875c0
void GameCore::Definition::Building_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22875c0: mov    QWORD PTR [rdi+0x38],rsi
    0x22875c4: ret
    */
    throw "TODO: reconstruct 0x22875c0";
}
// XP2 pending 0x231b000
void GameCore::Definition::Building_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b000: ret
    */
    throw "TODO: reconstruct 0x231b000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder
// XP2 pending 0x21edc00
GameCore::Definition::Building_CitizenYieldChange * GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21edc00: push   r14
    0x21edc02: push   rbx
    0x21edc03: push   rax
    0x21edc04: mov    r14,rdi
    0x21edc07: mov    edi,0x40
    0x21edc0c: call   1e72570 <operator new(unsigned long)@plt>
    0x21edc11: mov    rbx,rax
    0x21edc14: xorps  xmm0,xmm0
    0x21edc17: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21edc1b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21edc1f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21edc23: movaps XMMWORD PTR [rbx],xmm0
    0x21edc26: mov    rdi,rbx
    0x21edc29: call   1f040e0 <GameCore::Definition::Building_CitizenYieldChange::Building_CitizenYieldChange()@plt>
    0x21edc2e: mov    rax,QWORD PTR [r14]
    0x21edc31: xor    esi,esi
    0x21edc33: mov    rdi,r14
    0x21edc36: call   QWORD PTR [rax+0xf8]
    0x21edc3c: mov    rdi,rbx
    0x21edc3f: mov    esi,eax
    0x21edc41: call   1fb1b20 <GameCore::Definition::Building_CitizenYieldChange::SetDatabaseRowId(int)@plt>
    0x21edc46: mov    rax,QWORD PTR [r14]
    0x21edc49: mov    esi,0x1
    0x21edc4e: mov    rdi,r14
    0x21edc51: call   QWORD PTR [rax+0xe8]
    0x21edc57: mov    rdi,rbx
    0x21edc5a: mov    rsi,rax
    0x21edc5d: call   1f10840 <GameCore::Definition::Building_CitizenYieldChange::SetBuildingType(char const*)@plt>
    0x21edc62: mov    rax,QWORD PTR [r14]
    0x21edc65: mov    esi,0x2
    0x21edc6a: mov    rdi,r14
    0x21edc6d: call   QWORD PTR [rax+0xf8]
    0x21edc73: mov    rdi,rbx
    0x21edc76: mov    esi,eax
    0x21edc78: call   1f69670 <GameCore::Definition::Building_CitizenYieldChange::SetYieldChange(int)@plt>
    0x21edc7d: mov    rax,QWORD PTR [r14]
    0x21edc80: mov    esi,0x3
    0x21edc85: mov    rdi,r14
    0x21edc88: call   QWORD PTR [rax+0xe8]
    0x21edc8e: mov    rdi,rbx
    0x21edc91: mov    rsi,rax
    0x21edc94: call   1e06ef0 <GameCore::Definition::Building_CitizenYieldChange::SetYieldType(char const*)@plt>
    0x21edc99: mov    rax,rbx
    0x21edc9c: add    rsp,0x8
    0x21edca0: pop    rbx
    0x21edca1: pop    r14
    0x21edca3: ret
    0x21edca4: mov    r14,rax
    0x21edca7: mov    rdi,rbx
    0x21edcaa: call   1e79f60 <operator delete(void*)@plt>
    0x21edcaf: mov    rdi,r14
    0x21edcb2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21edc00";
}
// XP2 pending 0x21edcc0
const char * GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21edcc0: lea    rax,[rip+0xc49920]        # 2e375e7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19c7>
    0x21edcc7: ret
    */
    throw "TODO: reconstruct 0x21edcc0";
}
// XP2 pending 0x21edcd0
const char * GameCore::Definition::Building_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21edcd0: lea    rax,[rip+0xc49942]        # 2e37619 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19f9>
    0x21edcd7: ret
    */
    throw "TODO: reconstruct 0x21edcd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder
// XP2 pending 0x2287580
const char * GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2287580: lea    rax,[rip+0xbbf9a3]        # 2e46f2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1130a>
    0x2287587: ret
    */
    throw "TODO: reconstruct 0x2287580";
}
// XP2 pending 0x22875b0
void GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x22875b0: jmp    1f118c0 <GameCore::Definition::Building_CitizenYieldChange::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    throw "TODO: reconstruct 0x22875b0";
}
#endif // XP2 scaffold
