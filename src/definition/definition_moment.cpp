
#if 0 // XP2 scaffold
// GameCore::Definition::Moment
// XP2 pending 0x223ed30
GameCore::Definition::Moment::Moment() {
    /* XP2 assembly
    0x223ed30: push   rbp
    0x223ed31: push   r15
    0x223ed33: push   r14
    0x223ed35: push   r13
    0x223ed37: push   r12
    0x223ed39: push   rbx
    0x223ed3a: sub    rsp,0x38
    0x223ed3e: mov    rbx,rdi
    0x223ed41: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ed46: mov    rax,QWORD PTR [rip+0x18ded2b]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x223ed4d: add    rax,0x10
    0x223ed51: mov    QWORD PTR [rbx],rax
    0x223ed54: lea    rdi,[rbx+0x20]
    0x223ed58: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed5d: lea    rdi,[rbx+0x28]
    0x223ed61: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed66: lea    r14,[rbx+0x30]
    0x223ed6a: mov    rdi,r14
    0x223ed6d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ed72: lea    rbp,[rbx+0x38]
    0x223ed76: mov    rdi,rbp
    0x223ed79: mov    QWORD PTR [rsp+0x30],r14
    0x223ed7e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed83: lea    r15,[rbx+0x48]
    0x223ed87: mov    rdi,r15
    0x223ed8a: mov    QWORD PTR [rsp+0x28],rbp
    0x223ed8f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed94: lea    r12,[rbx+0x58]
    0x223ed98: mov    rdi,r12
    0x223ed9b: mov    QWORD PTR [rsp+0x20],r15
    0x223eda0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223eda5: lea    rbp,[rbx+0x68]
    0x223eda9: mov    rdi,rbp
    0x223edac: mov    QWORD PTR [rsp+0x18],r12
    0x223edb1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edb6: lea    r14,[rbx+0x78]
    0x223edba: mov    rdi,r14
    0x223edbd: mov    QWORD PTR [rsp+0x10],rbp
    0x223edc2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edc7: lea    r15,[rbx+0x88]
    0x223edce: mov    rdi,r15
    0x223edd1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edd6: lea    r12,[rbx+0x98]
    0x223eddd: mov    rdi,r12
    0x223ede0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ede5: lea    r13,[rbx+0xa8]
    0x223edec: mov    rdi,r13
    0x223edef: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223edf4: lea    rbp,[rbx+0xb0]
    0x223edfb: mov    rdi,rbp
    0x223edfe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ee03: lea    rdi,[rbx+0xb8]
    0x223ee0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ee0f: add    rsp,0x38
    0x223ee13: pop    rbx
    0x223ee14: pop    r12
    0x223ee16: pop    r13
    0x223ee18: pop    r14
    0x223ee1a: pop    r15
    0x223ee1c: pop    rbp
    0x223ee1d: ret
    0x223ee1e: mov    QWORD PTR [rsp+0x8],rax
    0x223ee23: mov    rdi,rbp
    0x223ee26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee2b: jmp    223ee32
    0x223ee2d: mov    QWORD PTR [rsp+0x8],rax
    0x223ee32: mov    rdi,r13
    0x223ee35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee3a: jmp    223ee41
    0x223ee3c: mov    QWORD PTR [rsp+0x8],rax
    0x223ee41: mov    rdi,r12
    0x223ee44: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee49: jmp    223ee50
    0x223ee4b: mov    QWORD PTR [rsp+0x8],rax
    0x223ee50: mov    rdi,r15
    0x223ee53: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee58: jmp    223ee5f
    0x223ee5a: mov    QWORD PTR [rsp+0x8],rax
    0x223ee5f: mov    rdi,r14
    0x223ee62: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee67: mov    rdi,QWORD PTR [rsp+0x10]
    0x223ee6c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee71: mov    rdi,QWORD PTR [rsp+0x18]
    0x223ee76: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee7b: mov    rdi,QWORD PTR [rsp+0x20]
    0x223ee80: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee85: mov    rdi,QWORD PTR [rsp+0x28]
    0x223ee8a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee8f: mov    rdi,QWORD PTR [rsp+0x30]
    0x223ee94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee99: mov    rdi,rbx
    0x223ee9c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223eea1: mov    rdi,QWORD PTR [rsp+0x8]
    0x223eea6: call   1f76d40 <_Unwind_Resume@plt>
    0x223eeab: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb0: jmp    223ee67
    0x223eeb2: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb7: jmp    223ee71
    0x223eeb9: mov    QWORD PTR [rsp+0x8],rax
    0x223eebe: jmp    223ee7b
    0x223eec0: mov    QWORD PTR [rsp+0x8],rax
    0x223eec5: jmp    223ee85
    0x223eec7: mov    QWORD PTR [rsp+0x8],rax
    0x223eecc: jmp    223ee8f
    0x223eece: mov    QWORD PTR [rsp+0x8],rax
    0x223eed3: jmp    223ee99
    */
    throw "TODO: reconstruct 0x223ed30";
}
// XP2 pending 0x227df80
GameCore::Definition::Moment::~Moment() {
    /* XP2 assembly
    0x227df80: push   rbx
    0x227df81: mov    rbx,rdi
    0x227df84: mov    rax,QWORD PTR [rip+0x189faed]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x227df8b: add    rax,0x10
    0x227df8f: mov    QWORD PTR [rbx],rax
    0x227df92: lea    rdi,[rbx+0xb8]
    0x227df99: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227df9e: lea    rdi,[rbx+0xb0]
    0x227dfa5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfaa: lea    rdi,[rbx+0xa8]
    0x227dfb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfb6: lea    rdi,[rbx+0x98]
    0x227dfbd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfc2: lea    rdi,[rbx+0x88]
    0x227dfc9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfce: lea    rdi,[rbx+0x78]
    0x227dfd2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfd7: lea    rdi,[rbx+0x68]
    0x227dfdb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe0: lea    rdi,[rbx+0x58]
    0x227dfe4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe9: lea    rdi,[rbx+0x48]
    0x227dfed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dff2: lea    rdi,[rbx+0x38]
    0x227dff6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dffb: lea    rdi,[rbx+0x30]
    0x227dfff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e004: mov    rdi,rbx
    0x227e007: pop    rbx
    0x227e008: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227df80";
}
// XP2 pending 0x227e010
GameCore::Definition::Moment::~Moment() {
    /* XP2 assembly
    0x227e010: push   rbx
    0x227e011: mov    rbx,rdi
    0x227e014: call   1f0a0e0 <GameCore::Definition::Moment::~Moment()@plt>
    0x227e019: mov    rdi,rbx
    0x227e01c: pop    rbx
    0x227e01d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e010";
}
// XP2 pending 0x2299d30
int32 GameCore::Definition::Moment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2299d33: ret
    */
    throw "TODO: reconstruct 0x2299d30";
}
// XP2 pending 0x223eee0
void GameCore::Definition::Moment::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x223eee0: mov    DWORD PTR [rdi+0x10],esi
    0x223eee3: ret
    */
    throw "TODO: reconstruct 0x223eee0";
}
// XP2 pending 0x295be90
uint32 GameCore::Definition::Moment::GetCollectionIndex() const {
    /* XP2 assembly
    0x295be90: mov    eax,DWORD PTR [rdi+0x14]
    0x295be93: ret
    */
    throw "TODO: reconstruct 0x295be90";
}
// XP2 pending 0x22e6490
void GameCore::Definition::Moment::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22e6490: mov    DWORD PTR [rdi+0x14],esi
    0x22e6493: ret
    */
    throw "TODO: reconstruct 0x22e6490";
}
// XP2 pending 0x231cf70
const char * GameCore::Definition::Moment::GetTypeName() const {
    /* XP2 assembly
    0x231cf70: add    rdi,0x30
    0x231cf74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231cf70";
}
// XP2 pending 0x2202860
void GameCore::Definition::Moment::SetBackgroundTexture(const char * backgroundTexture) {
    /* XP2 assembly
    0x2202860: push   r14
    0x2202862: push   rbx
    0x2202863: push   rax
    0x2202864: mov    rbx,rdi
    0x2202867: test   rsi,rsi
    0x220286a: je     2202896
    0x220286c: mov    r14,rsp
    0x220286f: mov    rdi,r14
    0x2202872: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202877: add    rbx,0x38
    0x220287b: mov    rdi,rbx
    0x220287e: mov    rsi,r14
    0x2202881: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202886: mov    rdi,rsp
    0x2202889: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220288e: add    rsp,0x8
    0x2202892: pop    rbx
    0x2202893: pop    r14
    0x2202895: ret
    0x2202896: add    rbx,0x38
    0x220289a: mov    rdi,rbx
    0x220289d: add    rsp,0x8
    0x22028a1: pop    rbx
    0x22028a2: pop    r14
    0x22028a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22028a9: mov    rbx,rax
    0x22028ac: mov    rdi,rsp
    0x22028af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22028b4: mov    rdi,rbx
    0x22028b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202860";
}
// XP2 pending 0x242fb40
const char * GameCore::Definition::Moment::GetCommemorationType() const {
    /* XP2 assembly
    0x242fb40: push   rbx
    0x242fb41: mov    rbx,rdi
    0x242fb44: add    rbx,0x48
    0x242fb48: mov    rdi,rbx
    0x242fb4b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x242fb50: test   al,al
    0x242fb52: je     242fb65
    0x242fb54: mov    rdi,rbx
    0x242fb57: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x242fb5c: mov    rdi,rax
    0x242fb5f: pop    rbx
    0x242fb60: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x242fb65: xor    eax,eax
    0x242fb67: pop    rbx
    0x242fb68: ret
    */
    throw "TODO: reconstruct 0x242fb40";
}
// XP2 pending 0x22028c0
void GameCore::Definition::Moment::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x22028c0: push   r14
    0x22028c2: push   rbx
    0x22028c3: push   rax
    0x22028c4: mov    rbx,rdi
    0x22028c7: test   rsi,rsi
    0x22028ca: je     22028f6
    0x22028cc: mov    r14,rsp
    0x22028cf: mov    rdi,r14
    0x22028d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22028d7: add    rbx,0x48
    0x22028db: mov    rdi,rbx
    0x22028de: mov    rsi,r14
    0x22028e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22028e6: mov    rdi,rsp
    0x22028e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22028ee: add    rsp,0x8
    0x22028f2: pop    rbx
    0x22028f3: pop    r14
    0x22028f5: ret
    0x22028f6: add    rbx,0x48
    0x22028fa: mov    rdi,rbx
    0x22028fd: add    rsp,0x8
    0x2202901: pop    rbx
    0x2202902: pop    r14
    0x2202904: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202909: mov    rbx,rax
    0x220290c: mov    rdi,rsp
    0x220290f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202914: mov    rdi,rbx
    0x2202917: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22028c0";
}
// XP2 pending 0x2202920
void GameCore::Definition::Moment::SetDescription(const char * description) {
    /* XP2 assembly
    0x2202920: add    rdi,0xa8
    0x2202927: test   rsi,rsi
    0x220292a: je     2202931
    0x220292c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202931: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202920";
}
// XP2 pending 0x223eef0
void GameCore::Definition::Moment::SetEraScore(const GameCore::Optional<int> & eraScore) {
    /* XP2 assembly
    0x223eef0: add    rdi,0x20
    0x223eef4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223eef0";
}
// XP2 pending 0x2202940
void GameCore::Definition::Moment::SetIconTexture(const char * iconTexture) {
    /* XP2 assembly
    0x2202940: push   r14
    0x2202942: push   rbx
    0x2202943: push   rax
    0x2202944: mov    rbx,rdi
    0x2202947: test   rsi,rsi
    0x220294a: je     2202976
    0x220294c: mov    r14,rsp
    0x220294f: mov    rdi,r14
    0x2202952: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202957: add    rbx,0x58
    0x220295b: mov    rdi,rbx
    0x220295e: mov    rsi,r14
    0x2202961: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202966: mov    rdi,rsp
    0x2202969: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220296e: add    rsp,0x8
    0x2202972: pop    rbx
    0x2202973: pop    r14
    0x2202975: ret
    0x2202976: add    rbx,0x58
    0x220297a: mov    rdi,rbx
    0x220297d: add    rsp,0x8
    0x2202981: pop    rbx
    0x2202982: pop    r14
    0x2202984: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202989: mov    rbx,rax
    0x220298c: mov    rdi,rsp
    0x220298f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202994: mov    rdi,rbx
    0x2202997: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202940";
}
// XP2 pending 0x22029a0
void GameCore::Definition::Moment::SetInstanceDescription(const char * instanceDescription) {
    /* XP2 assembly
    0x22029a0: push   r14
    0x22029a2: push   rbx
    0x22029a3: push   rax
    0x22029a4: mov    rbx,rdi
    0x22029a7: test   rsi,rsi
    0x22029aa: je     22029d9
    0x22029ac: mov    r14,rsp
    0x22029af: mov    rdi,r14
    0x22029b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22029b7: add    rbx,0xb8
    0x22029be: mov    rdi,rbx
    0x22029c1: mov    rsi,r14
    0x22029c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22029c9: mov    rdi,rsp
    0x22029cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22029d1: add    rsp,0x8
    0x22029d5: pop    rbx
    0x22029d6: pop    r14
    0x22029d8: ret
    0x22029d9: add    rbx,0xb8
    0x22029e0: mov    rdi,rbx
    0x22029e3: add    rsp,0x8
    0x22029e7: pop    rbx
    0x22029e8: pop    r14
    0x22029ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22029ef: mov    rbx,rax
    0x22029f2: mov    rdi,rsp
    0x22029f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22029fa: mov    rdi,rbx
    0x22029fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22029a0";
}
// XP2 pending 0x2792100
int32 GameCore::Definition::Moment::GetInterestLevel() const {
    /* XP2 assembly
    0x2792100: mov    eax,DWORD PTR [rdi+0x1c]
    0x2792103: ret
    */
    throw "TODO: reconstruct 0x2792100";
}
// XP2 pending 0x223ef00
void GameCore::Definition::Moment::SetInterestLevel(int32 interestLevel) {
    /* XP2 assembly
    0x223ef00: mov    DWORD PTR [rdi+0x1c],esi
    0x223ef03: ret
    */
    throw "TODO: reconstruct 0x223ef00";
}
// XP2 pending 0x2202a10
void GameCore::Definition::Moment::SetMaximumGameEra(const char * maximumGameEra) {
    /* XP2 assembly
    0x2202a10: push   r14
    0x2202a12: push   rbx
    0x2202a13: push   rax
    0x2202a14: mov    rbx,rdi
    0x2202a17: test   rsi,rsi
    0x2202a1a: je     2202a46
    0x2202a1c: mov    r14,rsp
    0x2202a1f: mov    rdi,r14
    0x2202a22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202a27: add    rbx,0x68
    0x2202a2b: mov    rdi,rbx
    0x2202a2e: mov    rsi,r14
    0x2202a31: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202a36: mov    rdi,rsp
    0x2202a39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a3e: add    rsp,0x8
    0x2202a42: pop    rbx
    0x2202a43: pop    r14
    0x2202a45: ret
    0x2202a46: add    rbx,0x68
    0x2202a4a: mov    rdi,rbx
    0x2202a4d: add    rsp,0x8
    0x2202a51: pop    rbx
    0x2202a52: pop    r14
    0x2202a54: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202a59: mov    rbx,rax
    0x2202a5c: mov    rdi,rsp
    0x2202a5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a64: mov    rdi,rbx
    0x2202a67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202a10";
}
// XP2 pending 0x2202a70
void GameCore::Definition::Moment::SetMinimumGameEra(const char * minimumGameEra) {
    /* XP2 assembly
    0x2202a70: push   r14
    0x2202a72: push   rbx
    0x2202a73: push   rax
    0x2202a74: mov    rbx,rdi
    0x2202a77: test   rsi,rsi
    0x2202a7a: je     2202aa6
    0x2202a7c: mov    r14,rsp
    0x2202a7f: mov    rdi,r14
    0x2202a82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202a87: add    rbx,0x78
    0x2202a8b: mov    rdi,rbx
    0x2202a8e: mov    rsi,r14
    0x2202a91: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202a96: mov    rdi,rsp
    0x2202a99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a9e: add    rsp,0x8
    0x2202aa2: pop    rbx
    0x2202aa3: pop    r14
    0x2202aa5: ret
    0x2202aa6: add    rbx,0x78
    0x2202aaa: mov    rdi,rbx
    0x2202aad: add    rsp,0x8
    0x2202ab1: pop    rbx
    0x2202ab2: pop    r14
    0x2202ab4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202ab9: mov    rbx,rax
    0x2202abc: mov    rdi,rsp
    0x2202abf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202ac4: mov    rdi,rbx
    0x2202ac7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202a70";
}
// XP2 pending 0x2202ad0
void GameCore::Definition::Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x2202ad0: push   r14
    0x2202ad2: push   rbx
    0x2202ad3: push   rax
    0x2202ad4: mov    rbx,rdi
    0x2202ad7: test   rsi,rsi
    0x2202ada: je     2202b09
    0x2202adc: mov    r14,rsp
    0x2202adf: mov    rdi,r14
    0x2202ae2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202ae7: add    rbx,0x88
    0x2202aee: mov    rdi,rbx
    0x2202af1: mov    rsi,r14
    0x2202af4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202af9: mov    rdi,rsp
    0x2202afc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202b01: add    rsp,0x8
    0x2202b05: pop    rbx
    0x2202b06: pop    r14
    0x2202b08: ret
    0x2202b09: add    rbx,0x88
    0x2202b10: mov    rdi,rbx
    0x2202b13: add    rsp,0x8
    0x2202b17: pop    rbx
    0x2202b18: pop    r14
    0x2202b1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202b1f: mov    rbx,rax
    0x2202b22: mov    rdi,rsp
    0x2202b25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202b2a: mov    rdi,rbx
    0x2202b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202ad0";
}
// XP2 pending 0x2792530
const char * GameCore::Definition::Moment::GetMomentType() const {
    /* XP2 assembly
    0x2792530: add    rdi,0x30
    0x2792534: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2792530";
}
// XP2 pending 0x2202b40
void GameCore::Definition::Moment::SetMomentType(const char * momentType) {
    /* XP2 assembly
    0x2202b40: push   r14
    0x2202b42: push   rbx
    0x2202b43: push   rax
    0x2202b44: mov    rbx,rsi
    0x2202b47: mov    r14,rdi
    0x2202b4a: lea    rdi,[r14+0x30]
    0x2202b4e: test   rbx,rbx
    0x2202b51: je     2202b65
    0x2202b53: mov    rsi,rbx
    0x2202b56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202b5b: mov    rdi,rbx
    0x2202b5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2202b63: jmp    2202b6c
    0x2202b65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2202b6a: xor    eax,eax
    0x2202b6c: mov    DWORD PTR [r14+0x18],eax
    0x2202b70: add    rsp,0x8
    0x2202b74: pop    rbx
    0x2202b75: pop    r14
    0x2202b77: ret
    */
    throw "TODO: reconstruct 0x2202b40";
}
// XP2 pending 0x2202b80
void GameCore::Definition::Moment::SetName(const char * name) {
    /* XP2 assembly
    0x2202b80: add    rdi,0xb0
    0x2202b87: test   rsi,rsi
    0x2202b8a: je     2202b91
    0x2202b8c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202b91: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2202b80";
}
// XP2 pending 0x2202ba0
void GameCore::Definition::Moment::SetObsoleteEra(const char * obsoleteEra) {
    /* XP2 assembly
    0x2202ba0: push   r14
    0x2202ba2: push   rbx
    0x2202ba3: push   rax
    0x2202ba4: mov    rbx,rdi
    0x2202ba7: test   rsi,rsi
    0x2202baa: je     2202bd9
    0x2202bac: mov    r14,rsp
    0x2202baf: mov    rdi,r14
    0x2202bb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202bb7: add    rbx,0x98
    0x2202bbe: mov    rdi,rbx
    0x2202bc1: mov    rsi,r14
    0x2202bc4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202bc9: mov    rdi,rsp
    0x2202bcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202bd1: add    rsp,0x8
    0x2202bd5: pop    rbx
    0x2202bd6: pop    r14
    0x2202bd8: ret
    0x2202bd9: add    rbx,0x98
    0x2202be0: mov    rdi,rbx
    0x2202be3: add    rsp,0x8
    0x2202be7: pop    rbx
    0x2202be8: pop    r14
    0x2202bea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202bef: mov    rbx,rax
    0x2202bf2: mov    rdi,rsp
    0x2202bf5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202bfa: mov    rdi,rbx
    0x2202bfd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202ba0";
}
// XP2 pending 0x223ef10
void GameCore::Definition::Moment::SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown) {
    /* XP2 assembly
    0x223ef10: add    rdi,0x28
    0x223ef14: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x223ef10";
}
// XP2 pending 0x2299d50
void GameCore::Definition::Moment::SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference) {
    /* XP2 assembly
    0x2299d50: mov    QWORD PTR [rdi+0xc8],rsi
    0x2299d57: ret
    */
    throw "TODO: reconstruct 0x2299d50";
}
// XP2 pending 0x2299d80
void GameCore::Definition::Moment::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x2299d80: mov    QWORD PTR [rdi+0xd0],rsi
    0x2299d87: ret
    */
    throw "TODO: reconstruct 0x2299d80";
}
// XP2 pending 0x2299db0
void GameCore::Definition::Moment::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x2299db0: mov    QWORD PTR [rdi+0xd8],rsi
    0x2299db7: ret
    */
    throw "TODO: reconstruct 0x2299db0";
}
// XP2 pending 0x2299de0
void GameCore::Definition::Moment::SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference) {
    /* XP2 assembly
    0x2299de0: mov    QWORD PTR [rdi+0xe0],rsi
    0x2299de7: ret
    */
    throw "TODO: reconstruct 0x2299de0";
}
// XP2 pending 0x231cf40
void GameCore::Definition::Moment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cf40: push   r14
    0x231cf42: push   rbx
    0x231cf43: push   rax
    0x231cf44: mov    r14,rsi
    0x231cf47: mov    rbx,rdi
    0x231cf4a: call   1eaf450 <GameCore::Definition::Moment::GetTypeName() const@plt>
    0x231cf4f: mov    rdi,rbx
    0x231cf52: mov    rsi,r14
    0x231cf55: mov    rdx,rax
    0x231cf58: add    rsp,0x8
    0x231cf5c: pop    rbx
    0x231cf5d: pop    r14
    0x231cf5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231cf40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentCollectionBuilder
// XP2 pending 0x2202c10
GameCore::Definition::Moment * GameCore::Definition::MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2202c10: push   r15
    0x2202c12: push   r14
    0x2202c14: push   rbx
    0x2202c15: sub    rsp,0x10
    0x2202c19: mov    rbx,rdi
    0x2202c1c: mov    edi,0xe8
    0x2202c21: call   1e72570 <operator new(unsigned long)@plt>
    0x2202c26: mov    r14,rax
    0x2202c29: xorps  xmm0,xmm0
    0x2202c2c: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x2202c34: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x2202c3c: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x2202c44: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x2202c4c: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2202c54: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2202c5c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2202c61: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2202c66: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2202c6b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2202c70: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2202c75: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2202c7a: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2202c7f: movaps XMMWORD PTR [r14],xmm0
    0x2202c83: mov    QWORD PTR [r14+0xe0],0x0
    0x2202c8e: mov    rdi,r14
    0x2202c91: call   1f6df80 <GameCore::Definition::Moment::Moment()@plt>
    0x2202c96: mov    rax,QWORD PTR [rbx]
    0x2202c99: xor    esi,esi
    0x2202c9b: mov    rdi,rbx
    0x2202c9e: call   QWORD PTR [rax+0xf8]
    0x2202ca4: mov    rdi,r14
    0x2202ca7: mov    esi,eax
    0x2202ca9: call   1e78eb0 <GameCore::Definition::Moment::SetDatabaseRowId(int)@plt>
    0x2202cae: mov    rax,QWORD PTR [rbx]
    0x2202cb1: mov    esi,0x1
    0x2202cb6: mov    rdi,rbx
    0x2202cb9: call   QWORD PTR [rax+0xd0]
    0x2202cbf: cmp    eax,0x5
    0x2202cc2: jne    2202ccb
    0x2202cc4: xor    esi,esi
    0x2202cc6: mov    rdi,r14
    0x2202cc9: jmp    2202ce2
    0x2202ccb: mov    rax,QWORD PTR [rbx]
    0x2202cce: mov    esi,0x1
    0x2202cd3: mov    rdi,rbx
    0x2202cd6: call   QWORD PTR [rax+0xe8]
    0x2202cdc: mov    rdi,r14
    0x2202cdf: mov    rsi,rax
    0x2202ce2: call   1e34960 <GameCore::Definition::Moment::SetBackgroundTexture(char const*)@plt>
    0x2202ce7: mov    rax,QWORD PTR [rbx]
    0x2202cea: mov    esi,0x2
    0x2202cef: mov    rdi,rbx
    0x2202cf2: call   QWORD PTR [rax+0xd0]
    0x2202cf8: cmp    eax,0x5
    0x2202cfb: jne    2202d04
    0x2202cfd: xor    esi,esi
    0x2202cff: mov    rdi,r14
    0x2202d02: jmp    2202d1b
    0x2202d04: mov    rax,QWORD PTR [rbx]
    0x2202d07: mov    esi,0x2
    0x2202d0c: mov    rdi,rbx
    0x2202d0f: call   QWORD PTR [rax+0xe8]
    0x2202d15: mov    rdi,r14
    0x2202d18: mov    rsi,rax
    0x2202d1b: call   1f72e00 <GameCore::Definition::Moment::SetCommemorationType(char const*)@plt>
    0x2202d20: mov    rax,QWORD PTR [rbx]
    0x2202d23: mov    esi,0x3
    0x2202d28: mov    rdi,rbx
    0x2202d2b: call   QWORD PTR [rax+0xe8]
    0x2202d31: mov    rdi,r14
    0x2202d34: mov    rsi,rax
    0x2202d37: call   1f5e6b0 <GameCore::Definition::Moment::SetDescription(char const*)@plt>
    0x2202d3c: mov    rax,QWORD PTR [rbx]
    0x2202d3f: mov    esi,0x4
    0x2202d44: mov    rdi,rbx
    0x2202d47: call   QWORD PTR [rax+0xd0]
    0x2202d4d: cmp    eax,0x5
    0x2202d50: jne    2202d6c
    0x2202d52: mov    QWORD PTR [rsp],0x0
    0x2202d5a: lea    r15,[rsp+0x8]
    0x2202d5f: mov    rsi,rsp
    0x2202d62: mov    rdi,r15
    0x2202d65: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202d6a: jmp    2202d90
    0x2202d6c: mov    rax,QWORD PTR [rbx]
    0x2202d6f: mov    esi,0x4
    0x2202d74: mov    rdi,rbx
    0x2202d77: call   QWORD PTR [rax+0xf8]
    0x2202d7d: mov    DWORD PTR [rsp],eax
    0x2202d80: lea    r15,[rsp+0x8]
    0x2202d85: mov    rsi,rsp
    0x2202d88: mov    rdi,r15
    0x2202d8b: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2202d90: mov    rdi,r14
    0x2202d93: mov    rsi,r15
    0x2202d96: call   1f4bd60 <GameCore::Definition::Moment::SetEraScore(GameCore::Optional<int> const&)@plt>
    0x2202d9b: mov    rax,QWORD PTR [rbx]
    0x2202d9e: mov    esi,0x5
    0x2202da3: mov    rdi,rbx
    0x2202da6: call   QWORD PTR [rax+0xd0]
    0x2202dac: cmp    eax,0x5
    0x2202daf: jne    2202db8
    0x2202db1: xor    esi,esi
    0x2202db3: mov    rdi,r14
    0x2202db6: jmp    2202dcf
    0x2202db8: mov    rax,QWORD PTR [rbx]
    0x2202dbb: mov    esi,0x5
    0x2202dc0: mov    rdi,rbx
    0x2202dc3: call   QWORD PTR [rax+0xe8]
    0x2202dc9: mov    rdi,r14
    0x2202dcc: mov    rsi,rax
    0x2202dcf: call   1f26830 <GameCore::Definition::Moment::SetIconTexture(char const*)@plt>
    0x2202dd4: mov    rax,QWORD PTR [rbx]
    0x2202dd7: mov    esi,0x6
    0x2202ddc: mov    rdi,rbx
    0x2202ddf: call   QWORD PTR [rax+0xd0]
    0x2202de5: cmp    eax,0x5
    0x2202de8: jne    2202df1
    0x2202dea: xor    esi,esi
    0x2202dec: mov    rdi,r14
    0x2202def: jmp    2202e08
    0x2202df1: mov    rax,QWORD PTR [rbx]
    0x2202df4: mov    esi,0x6
    0x2202df9: mov    rdi,rbx
    0x2202dfc: call   QWORD PTR [rax+0xe8]
    0x2202e02: mov    rdi,r14
    0x2202e05: mov    rsi,rax
    0x2202e08: call   1e90c80 <GameCore::Definition::Moment::SetInstanceDescription(char const*)@plt>
    0x2202e0d: mov    rax,QWORD PTR [rbx]
    0x2202e10: mov    esi,0x7
    0x2202e15: mov    rdi,rbx
    0x2202e18: call   QWORD PTR [rax+0xf8]
    0x2202e1e: mov    rdi,r14
    0x2202e21: mov    esi,eax
    0x2202e23: call   1fb32a0 <GameCore::Definition::Moment::SetInterestLevel(int)@plt>
    0x2202e28: mov    rax,QWORD PTR [rbx]
    0x2202e2b: mov    esi,0x8
    0x2202e30: mov    rdi,rbx
    0x2202e33: call   QWORD PTR [rax+0xd0]
    0x2202e39: cmp    eax,0x5
    0x2202e3c: jne    2202e45
    0x2202e3e: xor    esi,esi
    0x2202e40: mov    rdi,r14
    0x2202e43: jmp    2202e5c
    0x2202e45: mov    rax,QWORD PTR [rbx]
    0x2202e48: mov    esi,0x8
    0x2202e4d: mov    rdi,rbx
    0x2202e50: call   QWORD PTR [rax+0xe8]
    0x2202e56: mov    rdi,r14
    0x2202e59: mov    rsi,rax
    0x2202e5c: call   1e0cda0 <GameCore::Definition::Moment::SetMaximumGameEra(char const*)@plt>
    0x2202e61: mov    rax,QWORD PTR [rbx]
    0x2202e64: mov    esi,0x9
    0x2202e69: mov    rdi,rbx
    0x2202e6c: call   QWORD PTR [rax+0xd0]
    0x2202e72: cmp    eax,0x5
    0x2202e75: jne    2202e7e
    0x2202e77: xor    esi,esi
    0x2202e79: mov    rdi,r14
    0x2202e7c: jmp    2202e95
    0x2202e7e: mov    rax,QWORD PTR [rbx]
    0x2202e81: mov    esi,0x9
    0x2202e86: mov    rdi,rbx
    0x2202e89: call   QWORD PTR [rax+0xe8]
    0x2202e8f: mov    rdi,r14
    0x2202e92: mov    rsi,rax
    0x2202e95: call   1f86ff0 <GameCore::Definition::Moment::SetMinimumGameEra(char const*)@plt>
    0x2202e9a: mov    rax,QWORD PTR [rbx]
    0x2202e9d: mov    esi,0xa
    0x2202ea2: mov    rdi,rbx
    0x2202ea5: call   QWORD PTR [rax+0xd0]
    0x2202eab: cmp    eax,0x5
    0x2202eae: jne    2202eb7
    0x2202eb0: xor    esi,esi
    0x2202eb2: mov    rdi,r14
    0x2202eb5: jmp    2202ece
    0x2202eb7: mov    rax,QWORD PTR [rbx]
    0x2202eba: mov    esi,0xa
    0x2202ebf: mov    rdi,rbx
    0x2202ec2: call   QWORD PTR [rax+0xe8]
    0x2202ec8: mov    rdi,r14
    0x2202ecb: mov    rsi,rax
    0x2202ece: call   1faee00 <GameCore::Definition::Moment::SetMomentIllustrationType(char const*)@plt>
    0x2202ed3: mov    rax,QWORD PTR [rbx]
    0x2202ed6: mov    esi,0xb
    0x2202edb: mov    rdi,rbx
    0x2202ede: call   QWORD PTR [rax+0xe8]
    0x2202ee4: mov    rdi,r14
    0x2202ee7: mov    rsi,rax
    0x2202eea: call   1ecd5d0 <GameCore::Definition::Moment::SetMomentType(char const*)@plt>
    0x2202eef: mov    rax,QWORD PTR [rbx]
    0x2202ef2: mov    esi,0xc
    0x2202ef7: mov    rdi,rbx
    0x2202efa: call   QWORD PTR [rax+0xe8]
    0x2202f00: mov    rdi,r14
    0x2202f03: mov    rsi,rax
    0x2202f06: call   1f533c0 <GameCore::Definition::Moment::SetName(char const*)@plt>
    0x2202f0b: mov    rax,QWORD PTR [rbx]
    0x2202f0e: mov    esi,0xd
    0x2202f13: mov    rdi,rbx
    0x2202f16: call   QWORD PTR [rax+0xd0]
    0x2202f1c: cmp    eax,0x5
    0x2202f1f: jne    2202f28
    0x2202f21: xor    esi,esi
    0x2202f23: mov    rdi,r14
    0x2202f26: jmp    2202f3f
    0x2202f28: mov    rax,QWORD PTR [rbx]
    0x2202f2b: mov    esi,0xd
    0x2202f30: mov    rdi,rbx
    0x2202f33: call   QWORD PTR [rax+0xe8]
    0x2202f39: mov    rdi,r14
    0x2202f3c: mov    rsi,rax
    0x2202f3f: call   1e2cd60 <GameCore::Definition::Moment::SetObsoleteEra(char const*)@plt>
    0x2202f44: mov    rax,QWORD PTR [rbx]
    0x2202f47: mov    esi,0xe
    0x2202f4c: mov    rdi,rbx
    0x2202f4f: call   QWORD PTR [rax+0xd0]
    0x2202f55: cmp    eax,0x5
    0x2202f58: jne    2202f74
    0x2202f5a: mov    QWORD PTR [rsp],0x0
    0x2202f62: lea    rbx,[rsp+0x8]
    0x2202f67: mov    rsi,rsp
    0x2202f6a: mov    rdi,rbx
    0x2202f6d: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2202f72: jmp    2202f98
    0x2202f74: mov    rax,QWORD PTR [rbx]
    0x2202f77: mov    esi,0xe
    0x2202f7c: mov    rdi,rbx
    0x2202f7f: call   QWORD PTR [rax+0xf8]
    0x2202f85: mov    DWORD PTR [rsp],eax
    0x2202f88: lea    rbx,[rsp+0x8]
    0x2202f8d: mov    rsi,rsp
    0x2202f90: mov    rdi,rbx
    0x2202f93: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2202f98: mov    rdi,r14
    0x2202f9b: mov    rsi,rbx
    0x2202f9e: call   1fa8f80 <GameCore::Definition::Moment::SetRepeatTurnCooldown(GameCore::Optional<int> const&)@plt>
    0x2202fa3: mov    rax,r14
    0x2202fa6: add    rsp,0x10
    0x2202faa: pop    rbx
    0x2202fab: pop    r14
    0x2202fad: pop    r15
    0x2202faf: ret
    0x2202fb0: mov    rbx,rax
    0x2202fb3: mov    rdi,r14
    0x2202fb6: call   1e79f60 <operator delete(void*)@plt>
    0x2202fbb: mov    rdi,rbx
    0x2202fbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2202c10";
}
// XP2 pending 0x2202fd0
const char * GameCore::Definition::MomentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2202fd0: lea    rax,[rip+0xc3b0d7]        # 2e3e0ae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x848e>
    0x2202fd7: ret
    */
    throw "TODO: reconstruct 0x2202fd0";
}
// XP2 pending 0x2202fe0
const char * GameCore::Definition::MomentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2202fe0: lea    rax,[rip+0xc3b0e4]        # 2e3e0cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x84ab>
    0x2202fe7: ret
    */
    throw "TODO: reconstruct 0x2202fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentCommemorationReferencePropertyBuilder
// XP2 pending 0x2299d00
const char * GameCore::Definition::MomentCommemorationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d00: lea    rax,[rip+0xbb7361]        # 2e51068 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b448>
    0x2299d07: ret
    */
    throw "TODO: reconstruct 0x2299d00";
}
// XP2 pending 0x2299d40
void GameCore::Definition::MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference) {
    /* XP2 assembly
    0x2299d40: jmp    1eb2cb0 <GameCore::Definition::Moment::SetCommemorationReference(GameCore::Definition::CommemorationType const*)@plt>
    */
    throw "TODO: reconstruct 0x2299d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder
// XP2 pending 0x2299d60
const char * GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d60: lea    rax,[rip+0xbb73a8]        # 2e5110f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b4ef>
    0x2299d67: ret
    */
    throw "TODO: reconstruct 0x2299d60";
}
// XP2 pending 0x2299d70
void GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x2299d70: jmp    1e311c0 <GameCore::Definition::Moment::SetMaximumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2299d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder
// XP2 pending 0x2299d90
const char * GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299d90: lea    rax,[rip+0xbb7404]        # 2e5119b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b57b>
    0x2299d97: ret
    */
    throw "TODO: reconstruct 0x2299d90";
}
// XP2 pending 0x2299da0
void GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x2299da0: jmp    1ef9fc0 <GameCore::Definition::Moment::SetMinimumGameEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2299da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder
// XP2 pending 0x2299dc0
const char * GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299dc0: lea    rax,[rip+0xbb7460]        # 2e51227 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b607>
    0x2299dc7: ret
    */
    throw "TODO: reconstruct 0x2299dc0";
}
// XP2 pending 0x2299dd0
void GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference) {
    /* XP2 assembly
    0x2299dd0: jmp    1e9d1e0 <GameCore::Definition::Moment::SetObsoleteEraReference(GameCore::Definition::Era const*)@plt>
    */
    throw "TODO: reconstruct 0x2299dd0";
}
#endif // XP2 scaffold
