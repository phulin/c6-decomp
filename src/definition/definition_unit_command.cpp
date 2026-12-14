
#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommand
// XP2 pending 0x22757f0
GameCore::Definition::UnitCommand::UnitCommand() {
    /* XP2 assembly
    0x22757f0: push   rbp
    0x22757f1: push   r15
    0x22757f3: push   r14
    0x22757f5: push   r13
    0x22757f7: push   r12
    0x22757f9: push   rbx
    0x22757fa: sub    rsp,0x38
    0x22757fe: mov    r15,rdi
    0x2275801: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275806: mov    rax,QWORD PTR [rip+0x1891343]        # 3b06b50 <vtable for GameCore::Definition::UnitCommand+0xdebe8>
    0x227580d: add    rax,0x10
    0x2275811: mov    QWORD PTR [r15],rax
    0x2275814: lea    r14,[r15+0x20]
    0x2275818: mov    rdi,r14
    0x227581b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275820: lea    rbp,[r15+0x28]
    0x2275824: mov    rdi,rbp
    0x2275827: mov    QWORD PTR [rsp+0x30],r14
    0x227582c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275831: lea    r12,[r15+0x30]
    0x2275835: mov    rdi,r12
    0x2275838: mov    QWORD PTR [rsp+0x28],rbp
    0x227583d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275842: lea    rbx,[r15+0x38]
    0x2275846: mov    rdi,rbx
    0x2275849: mov    QWORD PTR [rsp+0x20],r12
    0x227584e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275853: lea    rbp,[r15+0x48]
    0x2275857: mov    rdi,rbp
    0x227585a: mov    QWORD PTR [rsp+0x18],rbx
    0x227585f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275864: lea    r14,[r15+0x58]
    0x2275868: mov    rdi,r14
    0x227586b: mov    QWORD PTR [rsp+0x10],rbp
    0x2275870: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275875: lea    rbx,[r15+0x68]
    0x2275879: mov    rdi,rbx
    0x227587c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275881: lea    r12,[r15+0x78]
    0x2275885: mov    rdi,r12
    0x2275888: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227588d: lea    r13,[r15+0x88]
    0x2275894: mov    rdi,r13
    0x2275897: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227589c: lea    rbp,[r15+0x98]
    0x22758a3: mov    rdi,rbp
    0x22758a6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22758ab: lea    rdi,[r15+0xa8]
    0x22758b2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22758b7: add    rsp,0x38
    0x22758bb: pop    rbx
    0x22758bc: pop    r12
    0x22758be: pop    r13
    0x22758c0: pop    r14
    0x22758c2: pop    r15
    0x22758c4: pop    rbp
    0x22758c5: ret
    0x22758c6: mov    QWORD PTR [rsp+0x8],rax
    0x22758cb: mov    rdi,rbp
    0x22758ce: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758d3: jmp    22758da
    0x22758d5: mov    QWORD PTR [rsp+0x8],rax
    0x22758da: mov    rdi,r13
    0x22758dd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758e2: jmp    22758e9
    0x22758e4: mov    QWORD PTR [rsp+0x8],rax
    0x22758e9: mov    rdi,r12
    0x22758ec: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22758f1: jmp    22758f8
    0x22758f3: mov    QWORD PTR [rsp+0x8],rax
    0x22758f8: mov    rdi,rbx
    0x22758fb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275900: jmp    2275907
    0x2275902: mov    QWORD PTR [rsp+0x8],rax
    0x2275907: mov    rdi,r14
    0x227590a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227590f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2275914: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275919: mov    rdi,QWORD PTR [rsp+0x18]
    0x227591e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275923: mov    rdi,QWORD PTR [rsp+0x20]
    0x2275928: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227592d: mov    rdi,QWORD PTR [rsp+0x28]
    0x2275932: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275937: mov    rdi,QWORD PTR [rsp+0x30]
    0x227593c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275941: mov    rdi,r15
    0x2275944: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2275949: mov    rdi,QWORD PTR [rsp+0x8]
    0x227594e: call   1f76d40 <_Unwind_Resume@plt>
    0x2275953: mov    QWORD PTR [rsp+0x8],rax
    0x2275958: jmp    227590f
    0x227595a: mov    QWORD PTR [rsp+0x8],rax
    0x227595f: jmp    2275919
    0x2275961: mov    QWORD PTR [rsp+0x8],rax
    0x2275966: jmp    2275923
    0x2275968: mov    QWORD PTR [rsp+0x8],rax
    0x227596d: jmp    227592d
    0x227596f: mov    QWORD PTR [rsp+0x8],rax
    0x2275974: jmp    2275937
    0x2275976: mov    QWORD PTR [rsp+0x8],rax
    0x227597b: jmp    2275941
    */
    throw "TODO: reconstruct 0x22757f0";
}
// XP2 pending 0x2281620
GameCore::Definition::UnitCommand::~UnitCommand() {
    /* XP2 assembly
    0x2281620: push   rbx
    0x2281621: mov    rbx,rdi
    0x2281624: mov    rax,QWORD PTR [rip+0x1885525]        # 3b06b50 <vtable for GameCore::Definition::UnitCommand+0xdebe8>
    0x228162b: add    rax,0x10
    0x228162f: mov    QWORD PTR [rbx],rax
    0x2281632: lea    rdi,[rbx+0xa8]
    0x2281639: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228163e: lea    rdi,[rbx+0x98]
    0x2281645: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228164a: lea    rdi,[rbx+0x88]
    0x2281651: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281656: lea    rdi,[rbx+0x78]
    0x228165a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228165f: lea    rdi,[rbx+0x68]
    0x2281663: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281668: lea    rdi,[rbx+0x58]
    0x228166c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281671: lea    rdi,[rbx+0x48]
    0x2281675: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228167a: lea    rdi,[rbx+0x38]
    0x228167e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281683: lea    rdi,[rbx+0x30]
    0x2281687: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228168c: lea    rdi,[rbx+0x28]
    0x2281690: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281695: lea    rdi,[rbx+0x20]
    0x2281699: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228169e: mov    rdi,rbx
    0x22816a1: pop    rbx
    0x22816a2: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2281620";
}
// XP2 pending 0x22816b0
GameCore::Definition::UnitCommand::~UnitCommand() {
    /* XP2 assembly
    0x22816b0: push   rbx
    0x22816b1: mov    rbx,rdi
    0x22816b4: call   1fa8e80 <GameCore::Definition::UnitCommand::~UnitCommand()@plt>
    0x22816b9: mov    rdi,rbx
    0x22816bc: pop    rbx
    0x22816bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22816b0";
}
// XP2 pending 0x2296c50
int32 GameCore::Definition::UnitCommand::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296c50: mov    eax,DWORD PTR [rdi+0x10]
    0x2296c53: ret
    */
    throw "TODO: reconstruct 0x2296c50";
}
// XP2 pending 0x2275980
void GameCore::Definition::UnitCommand::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2275980: mov    DWORD PTR [rdi+0x10],esi
    0x2275983: ret
    */
    throw "TODO: reconstruct 0x2275980";
}
// XP2 pending 0x295cb60
uint32 GameCore::Definition::UnitCommand::GetCollectionIndex() const {
    /* XP2 assembly
    0x295cb60: mov    eax,DWORD PTR [rdi+0x14]
    0x295cb63: ret
    */
    throw "TODO: reconstruct 0x295cb60";
}
// XP2 pending 0x23136a0
void GameCore::Definition::UnitCommand::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23136a0: mov    DWORD PTR [rdi+0x14],esi
    0x23136a3: ret
    */
    throw "TODO: reconstruct 0x23136a0";
}
// XP2 pending 0x231efe0
const char * GameCore::Definition::UnitCommand::GetTypeName() const {
    /* XP2 assembly
    0x231efe0: add    rdi,0x20
    0x231efe4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231efe0";
}
// XP2 pending 0x221c8f0
void GameCore::Definition::UnitCommand::SetCategoryInUI(const char * categoryInUI) {
    /* XP2 assembly
    0x221c8f0: push   r14
    0x221c8f2: push   rbx
    0x221c8f3: push   rax
    0x221c8f4: mov    rbx,rdi
    0x221c8f7: test   rsi,rsi
    0x221c8fa: je     221c926
    0x221c8fc: mov    r14,rsp
    0x221c8ff: mov    rdi,r14
    0x221c902: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c907: add    rbx,0x38
    0x221c90b: mov    rdi,rbx
    0x221c90e: mov    rsi,r14
    0x221c911: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c916: mov    rdi,rsp
    0x221c919: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c91e: add    rsp,0x8
    0x221c922: pop    rbx
    0x221c923: pop    r14
    0x221c925: ret
    0x221c926: add    rbx,0x38
    0x221c92a: mov    rdi,rbx
    0x221c92d: add    rsp,0x8
    0x221c931: pop    rbx
    0x221c932: pop    r14
    0x221c934: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c939: mov    rbx,rax
    0x221c93c: mov    rdi,rsp
    0x221c93f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c944: mov    rdi,rbx
    0x221c947: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c8f0";
}
// XP2 pending 0x221c950
void GameCore::Definition::UnitCommand::SetCommandType(const char * commandType) {
    /* XP2 assembly
    0x221c950: push   r14
    0x221c952: push   rbx
    0x221c953: push   rax
    0x221c954: mov    rbx,rsi
    0x221c957: mov    r14,rdi
    0x221c95a: lea    rdi,[r14+0x20]
    0x221c95e: test   rbx,rbx
    0x221c961: je     221c975
    0x221c963: mov    rsi,rbx
    0x221c966: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c96b: mov    rdi,rbx
    0x221c96e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c973: jmp    221c97c
    0x221c975: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c97a: xor    eax,eax
    0x221c97c: mov    DWORD PTR [r14+0x18],eax
    0x221c980: add    rsp,0x8
    0x221c984: pop    rbx
    0x221c985: pop    r14
    0x221c987: ret
    */
    throw "TODO: reconstruct 0x221c950";
}
// XP2 pending 0x295cb70
const char * GameCore::Definition::UnitCommand::GetDescription() const {
    /* XP2 assembly
    0x295cb70: add    rdi,0x28
    0x295cb74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295cb70";
}
// XP2 pending 0x221c990
void GameCore::Definition::UnitCommand::SetDescription(const char * description) {
    /* XP2 assembly
    0x221c990: add    rdi,0x28
    0x221c994: test   rsi,rsi
    0x221c997: je     221c99e
    0x221c999: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c99e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221c990";
}
// XP2 pending 0x221c9b0
void GameCore::Definition::UnitCommand::SetDisabledHelp(const char * disabledHelp) {
    /* XP2 assembly
    0x221c9b0: push   r14
    0x221c9b2: push   rbx
    0x221c9b3: push   rax
    0x221c9b4: mov    rbx,rdi
    0x221c9b7: test   rsi,rsi
    0x221c9ba: je     221c9e6
    0x221c9bc: mov    r14,rsp
    0x221c9bf: mov    rdi,r14
    0x221c9c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c9c7: add    rbx,0x48
    0x221c9cb: mov    rdi,rbx
    0x221c9ce: mov    rsi,r14
    0x221c9d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c9d6: mov    rdi,rsp
    0x221c9d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c9de: add    rsp,0x8
    0x221c9e2: pop    rbx
    0x221c9e3: pop    r14
    0x221c9e5: ret
    0x221c9e6: add    rbx,0x48
    0x221c9ea: mov    rdi,rbx
    0x221c9ed: add    rsp,0x8
    0x221c9f1: pop    rbx
    0x221c9f2: pop    r14
    0x221c9f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c9f9: mov    rbx,rax
    0x221c9fc: mov    rdi,rsp
    0x221c9ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ca04: mov    rdi,rbx
    0x221ca07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221c9b0";
}
// XP2 pending 0x221ca10
void GameCore::Definition::UnitCommand::SetHelp(const char * help) {
    /* XP2 assembly
    0x221ca10: push   r14
    0x221ca12: push   rbx
    0x221ca13: push   rax
    0x221ca14: mov    rbx,rdi
    0x221ca17: test   rsi,rsi
    0x221ca1a: je     221ca46
    0x221ca1c: mov    r14,rsp
    0x221ca1f: mov    rdi,r14
    0x221ca22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221ca27: add    rbx,0x58
    0x221ca2b: mov    rdi,rbx
    0x221ca2e: mov    rsi,r14
    0x221ca31: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ca36: mov    rdi,rsp
    0x221ca39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ca3e: add    rsp,0x8
    0x221ca42: pop    rbx
    0x221ca43: pop    r14
    0x221ca45: ret
    0x221ca46: add    rbx,0x58
    0x221ca4a: mov    rdi,rbx
    0x221ca4d: add    rsp,0x8
    0x221ca51: pop    rbx
    0x221ca52: pop    r14
    0x221ca54: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221ca59: mov    rbx,rax
    0x221ca5c: mov    rdi,rsp
    0x221ca5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ca64: mov    rdi,rbx
    0x221ca67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ca10";
}
// XP2 pending 0x2275990
void GameCore::Definition::UnitCommand::SetIsHoldCycling(bool holdCycling) {
    /* XP2 assembly
    0x2275990: mov    al,BYTE PTR [rdi+0xb8]
    0x2275996: and    al,0xfe
    0x2275998: or     al,sil
    0x227599b: mov    BYTE PTR [rdi+0xb8],al
    0x22759a1: ret
    */
    throw "TODO: reconstruct 0x2275990";
}
// XP2 pending 0x221ca70
void GameCore::Definition::UnitCommand::SetHotkeyId(const char * hotkeyId) {
    /* XP2 assembly
    0x221ca70: push   r14
    0x221ca72: push   rbx
    0x221ca73: push   rax
    0x221ca74: mov    rbx,rdi
    0x221ca77: test   rsi,rsi
    0x221ca7a: je     221caa6
    0x221ca7c: mov    r14,rsp
    0x221ca7f: mov    rdi,r14
    0x221ca82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221ca87: add    rbx,0x68
    0x221ca8b: mov    rdi,rbx
    0x221ca8e: mov    rsi,r14
    0x221ca91: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221ca96: mov    rdi,rsp
    0x221ca99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221ca9e: add    rsp,0x8
    0x221caa2: pop    rbx
    0x221caa3: pop    r14
    0x221caa5: ret
    0x221caa6: add    rbx,0x68
    0x221caaa: mov    rdi,rbx
    0x221caad: add    rsp,0x8
    0x221cab1: pop    rbx
    0x221cab2: pop    r14
    0x221cab4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221cab9: mov    rbx,rax
    0x221cabc: mov    rdi,rsp
    0x221cabf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cac4: mov    rdi,rbx
    0x221cac7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221ca70";
}
// XP2 pending 0x221cad0
void GameCore::Definition::UnitCommand::SetIcon(const char * icon) {
    /* XP2 assembly
    0x221cad0: add    rdi,0x30
    0x221cad4: test   rsi,rsi
    0x221cad7: je     221cade
    0x221cad9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221cade: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x221cad0";
}
// XP2 pending 0x221caf0
void GameCore::Definition::UnitCommand::SetInterfaceMode(const char * interfaceMode) {
    /* XP2 assembly
    0x221caf0: push   r14
    0x221caf2: push   rbx
    0x221caf3: push   rax
    0x221caf4: mov    rbx,rdi
    0x221caf7: test   rsi,rsi
    0x221cafa: je     221cb26
    0x221cafc: mov    r14,rsp
    0x221caff: mov    rdi,r14
    0x221cb02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cb07: add    rbx,0x78
    0x221cb0b: mov    rdi,rbx
    0x221cb0e: mov    rsi,r14
    0x221cb11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221cb16: mov    rdi,rsp
    0x221cb19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cb1e: add    rsp,0x8
    0x221cb22: pop    rbx
    0x221cb23: pop    r14
    0x221cb25: ret
    0x221cb26: add    rbx,0x78
    0x221cb2a: mov    rdi,rbx
    0x221cb2d: add    rsp,0x8
    0x221cb31: pop    rbx
    0x221cb32: pop    r14
    0x221cb34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221cb39: mov    rbx,rax
    0x221cb3c: mov    rdi,rsp
    0x221cb3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cb44: mov    rdi,rbx
    0x221cb47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221caf0";
}
// XP2 pending 0x22759b0
void GameCore::Definition::UnitCommand::SetMaxEra(int32 maxEra) {
    /* XP2 assembly
    0x22759b0: mov    DWORD PTR [rdi+0x1c],esi
    0x22759b3: ret
    */
    throw "TODO: reconstruct 0x22759b0";
}
// XP2 pending 0x221cb50
void GameCore::Definition::UnitCommand::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x221cb50: push   r14
    0x221cb52: push   rbx
    0x221cb53: push   rax
    0x221cb54: mov    rbx,rdi
    0x221cb57: test   rsi,rsi
    0x221cb5a: je     221cb89
    0x221cb5c: mov    r14,rsp
    0x221cb5f: mov    rdi,r14
    0x221cb62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cb67: add    rbx,0x88
    0x221cb6e: mov    rdi,rbx
    0x221cb71: mov    rsi,r14
    0x221cb74: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221cb79: mov    rdi,rsp
    0x221cb7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cb81: add    rsp,0x8
    0x221cb85: pop    rbx
    0x221cb86: pop    r14
    0x221cb88: ret
    0x221cb89: add    rbx,0x88
    0x221cb90: mov    rdi,rbx
    0x221cb93: add    rsp,0x8
    0x221cb97: pop    rbx
    0x221cb98: pop    r14
    0x221cb9a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221cb9f: mov    rbx,rax
    0x221cba2: mov    rdi,rsp
    0x221cba5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cbaa: mov    rdi,rbx
    0x221cbad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221cb50";
}
// XP2 pending 0x221cbc0
void GameCore::Definition::UnitCommand::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x221cbc0: push   r14
    0x221cbc2: push   rbx
    0x221cbc3: push   rax
    0x221cbc4: mov    rbx,rdi
    0x221cbc7: test   rsi,rsi
    0x221cbca: je     221cbf9
    0x221cbcc: mov    r14,rsp
    0x221cbcf: mov    rdi,r14
    0x221cbd2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cbd7: add    rbx,0x98
    0x221cbde: mov    rdi,rbx
    0x221cbe1: mov    rsi,r14
    0x221cbe4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221cbe9: mov    rdi,rsp
    0x221cbec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cbf1: add    rsp,0x8
    0x221cbf5: pop    rbx
    0x221cbf6: pop    r14
    0x221cbf8: ret
    0x221cbf9: add    rbx,0x98
    0x221cc00: mov    rdi,rbx
    0x221cc03: add    rsp,0x8
    0x221cc07: pop    rbx
    0x221cc08: pop    r14
    0x221cc0a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221cc0f: mov    rbx,rax
    0x221cc12: mov    rdi,rsp
    0x221cc15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cc1a: mov    rdi,rbx
    0x221cc1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221cbc0";
}
// XP2 pending 0x221cc30
void GameCore::Definition::UnitCommand::SetSound(const char * sound) {
    /* XP2 assembly
    0x221cc30: push   r14
    0x221cc32: push   rbx
    0x221cc33: push   rax
    0x221cc34: mov    rbx,rdi
    0x221cc37: test   rsi,rsi
    0x221cc3a: je     221cc69
    0x221cc3c: mov    r14,rsp
    0x221cc3f: mov    rdi,r14
    0x221cc42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221cc47: add    rbx,0xa8
    0x221cc4e: mov    rdi,rbx
    0x221cc51: mov    rsi,r14
    0x221cc54: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221cc59: mov    rdi,rsp
    0x221cc5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cc61: add    rsp,0x8
    0x221cc65: pop    rbx
    0x221cc66: pop    r14
    0x221cc68: ret
    0x221cc69: add    rbx,0xa8
    0x221cc70: mov    rdi,rbx
    0x221cc73: add    rsp,0x8
    0x221cc77: pop    rbx
    0x221cc78: pop    r14
    0x221cc7a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221cc7f: mov    rbx,rax
    0x221cc82: mov    rdi,rsp
    0x221cc85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221cc8a: mov    rdi,rbx
    0x221cc8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221cc30";
}
// XP2 pending 0x22759c0
void GameCore::Definition::UnitCommand::SetIsVisibleInUI(bool visibleInUI) {
    /* XP2 assembly
    0x22759c0: mov    al,BYTE PTR [rdi+0xb8]
    0x22759c6: add    sil,sil
    0x22759c9: and    al,0xfd
    0x22759cb: or     al,sil
    0x22759ce: mov    BYTE PTR [rdi+0xb8],al
    0x22759d4: ret
    */
    throw "TODO: reconstruct 0x22759c0";
}
// XP2 pending 0x2324e00
void GameCore::Definition::UnitCommand::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324e00: mov    QWORD PTR [rdi+0xc0],rsi
    0x2324e07: ret
    */
    throw "TODO: reconstruct 0x2324e00";
}
// XP2 pending 0x2324e30
void GameCore::Definition::UnitCommand::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324e30: mov    QWORD PTR [rdi+0xc8],rsi
    0x2324e37: ret
    */
    throw "TODO: reconstruct 0x2324e30";
}
// XP2 pending 0x231efb0
void GameCore::Definition::UnitCommand::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231efb0: push   r14
    0x231efb2: push   rbx
    0x231efb3: push   rax
    0x231efb4: mov    r14,rsi
    0x231efb7: mov    rbx,rdi
    0x231efba: call   1f06d50 <GameCore::Definition::UnitCommand::GetTypeName() const@plt>
    0x231efbf: mov    rdi,rbx
    0x231efc2: mov    rsi,r14
    0x231efc5: mov    rdx,rax
    0x231efc8: add    rsp,0x8
    0x231efcc: pop    rbx
    0x231efcd: pop    r14
    0x231efcf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231efb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandCollectionBuilder
// XP2 pending 0x221cca0
GameCore::Definition::UnitCommand * GameCore::Definition::UnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221cca0: push   r14
    0x221cca2: push   rbx
    0x221cca3: push   rax
    0x221cca4: mov    rbx,rdi
    0x221cca7: mov    edi,0xd0
    0x221ccac: call   1e72570 <operator new(unsigned long)@plt>
    0x221ccb1: mov    r14,rax
    0x221ccb4: xorps  xmm0,xmm0
    0x221ccb7: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x221ccbf: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x221ccc7: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x221cccf: movaps XMMWORD PTR [r14+0x90],xmm0
    0x221ccd7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x221ccdf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x221cce4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221cce9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221ccee: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ccf3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ccf8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221ccfd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221cd02: movaps XMMWORD PTR [r14],xmm0
    0x221cd06: mov    rdi,r14
    0x221cd09: call   1e9c500 <GameCore::Definition::UnitCommand::UnitCommand()@plt>
    0x221cd0e: mov    rax,QWORD PTR [rbx]
    0x221cd11: xor    esi,esi
    0x221cd13: mov    rdi,rbx
    0x221cd16: call   QWORD PTR [rax+0xf8]
    0x221cd1c: mov    rdi,r14
    0x221cd1f: mov    esi,eax
    0x221cd21: call   1f644f0 <GameCore::Definition::UnitCommand::SetDatabaseRowId(int)@plt>
    0x221cd26: mov    rax,QWORD PTR [rbx]
    0x221cd29: mov    esi,0x1
    0x221cd2e: mov    rdi,rbx
    0x221cd31: call   QWORD PTR [rax+0xd0]
    0x221cd37: cmp    eax,0x5
    0x221cd3a: jne    221cd43
    0x221cd3c: xor    esi,esi
    0x221cd3e: mov    rdi,r14
    0x221cd41: jmp    221cd5a
    0x221cd43: mov    rax,QWORD PTR [rbx]
    0x221cd46: mov    esi,0x1
    0x221cd4b: mov    rdi,rbx
    0x221cd4e: call   QWORD PTR [rax+0xe8]
    0x221cd54: mov    rdi,r14
    0x221cd57: mov    rsi,rax
    0x221cd5a: call   1e0a7f0 <GameCore::Definition::UnitCommand::SetCategoryInUI(char const*)@plt>
    0x221cd5f: mov    rax,QWORD PTR [rbx]
    0x221cd62: mov    esi,0x2
    0x221cd67: mov    rdi,rbx
    0x221cd6a: call   QWORD PTR [rax+0xe8]
    0x221cd70: mov    rdi,r14
    0x221cd73: mov    rsi,rax
    0x221cd76: call   1eda350 <GameCore::Definition::UnitCommand::SetCommandType(char const*)@plt>
    0x221cd7b: mov    rax,QWORD PTR [rbx]
    0x221cd7e: mov    esi,0x3
    0x221cd83: mov    rdi,rbx
    0x221cd86: call   QWORD PTR [rax+0xe8]
    0x221cd8c: mov    rdi,r14
    0x221cd8f: mov    rsi,rax
    0x221cd92: call   1f30140 <GameCore::Definition::UnitCommand::SetDescription(char const*)@plt>
    0x221cd97: mov    rax,QWORD PTR [rbx]
    0x221cd9a: mov    esi,0x4
    0x221cd9f: mov    rdi,rbx
    0x221cda2: call   QWORD PTR [rax+0xd0]
    0x221cda8: cmp    eax,0x5
    0x221cdab: jne    221cdb4
    0x221cdad: xor    esi,esi
    0x221cdaf: mov    rdi,r14
    0x221cdb2: jmp    221cdcb
    0x221cdb4: mov    rax,QWORD PTR [rbx]
    0x221cdb7: mov    esi,0x4
    0x221cdbc: mov    rdi,rbx
    0x221cdbf: call   QWORD PTR [rax+0xe8]
    0x221cdc5: mov    rdi,r14
    0x221cdc8: mov    rsi,rax
    0x221cdcb: call   1f9a190 <GameCore::Definition::UnitCommand::SetDisabledHelp(char const*)@plt>
    0x221cdd0: mov    rax,QWORD PTR [rbx]
    0x221cdd3: mov    esi,0x5
    0x221cdd8: mov    rdi,rbx
    0x221cddb: call   QWORD PTR [rax+0xd0]
    0x221cde1: cmp    eax,0x5
    0x221cde4: jne    221cded
    0x221cde6: xor    esi,esi
    0x221cde8: mov    rdi,r14
    0x221cdeb: jmp    221ce04
    0x221cded: mov    rax,QWORD PTR [rbx]
    0x221cdf0: mov    esi,0x5
    0x221cdf5: mov    rdi,rbx
    0x221cdf8: call   QWORD PTR [rax+0xe8]
    0x221cdfe: mov    rdi,r14
    0x221ce01: mov    rsi,rax
    0x221ce04: call   1e416f0 <GameCore::Definition::UnitCommand::SetHelp(char const*)@plt>
    0x221ce09: mov    rax,QWORD PTR [rbx]
    0x221ce0c: mov    esi,0x6
    0x221ce11: mov    rdi,rbx
    0x221ce14: call   QWORD PTR [rax+0xf0]
    0x221ce1a: movzx  esi,al
    0x221ce1d: mov    rdi,r14
    0x221ce20: call   1f7a2e0 <GameCore::Definition::UnitCommand::SetIsHoldCycling(bool)@plt>
    0x221ce25: mov    rax,QWORD PTR [rbx]
    0x221ce28: mov    esi,0x7
    0x221ce2d: mov    rdi,rbx
    0x221ce30: call   QWORD PTR [rax+0xd0]
    0x221ce36: cmp    eax,0x5
    0x221ce39: jne    221ce42
    0x221ce3b: xor    esi,esi
    0x221ce3d: mov    rdi,r14
    0x221ce40: jmp    221ce59
    0x221ce42: mov    rax,QWORD PTR [rbx]
    0x221ce45: mov    esi,0x7
    0x221ce4a: mov    rdi,rbx
    0x221ce4d: call   QWORD PTR [rax+0xe8]
    0x221ce53: mov    rdi,r14
    0x221ce56: mov    rsi,rax
    0x221ce59: call   1e3b110 <GameCore::Definition::UnitCommand::SetHotkeyId(char const*)@plt>
    0x221ce5e: mov    rax,QWORD PTR [rbx]
    0x221ce61: mov    esi,0x8
    0x221ce66: mov    rdi,rbx
    0x221ce69: call   QWORD PTR [rax+0xe8]
    0x221ce6f: mov    rdi,r14
    0x221ce72: mov    rsi,rax
    0x221ce75: call   1f65550 <GameCore::Definition::UnitCommand::SetIcon(char const*)@plt>
    0x221ce7a: mov    rax,QWORD PTR [rbx]
    0x221ce7d: mov    esi,0x9
    0x221ce82: mov    rdi,rbx
    0x221ce85: call   QWORD PTR [rax+0xd0]
    0x221ce8b: cmp    eax,0x5
    0x221ce8e: jne    221ce97
    0x221ce90: xor    esi,esi
    0x221ce92: mov    rdi,r14
    0x221ce95: jmp    221ceae
    0x221ce97: mov    rax,QWORD PTR [rbx]
    0x221ce9a: mov    esi,0x9
    0x221ce9f: mov    rdi,rbx
    0x221cea2: call   QWORD PTR [rax+0xe8]
    0x221cea8: mov    rdi,r14
    0x221ceab: mov    rsi,rax
    0x221ceae: call   1e1e1e0 <GameCore::Definition::UnitCommand::SetInterfaceMode(char const*)@plt>
    0x221ceb3: mov    rax,QWORD PTR [rbx]
    0x221ceb6: mov    esi,0xa
    0x221cebb: mov    rdi,rbx
    0x221cebe: call   QWORD PTR [rax+0xf8]
    0x221cec4: mov    rdi,r14
    0x221cec7: mov    esi,eax
    0x221cec9: call   1f6be50 <GameCore::Definition::UnitCommand::SetMaxEra(int)@plt>
    0x221cece: mov    rax,QWORD PTR [rbx]
    0x221ced1: mov    esi,0xb
    0x221ced6: mov    rdi,rbx
    0x221ced9: call   QWORD PTR [rax+0xd0]
    0x221cedf: cmp    eax,0x5
    0x221cee2: jne    221ceeb
    0x221cee4: xor    esi,esi
    0x221cee6: mov    rdi,r14
    0x221cee9: jmp    221cf02
    0x221ceeb: mov    rax,QWORD PTR [rbx]
    0x221ceee: mov    esi,0xb
    0x221cef3: mov    rdi,rbx
    0x221cef6: call   QWORD PTR [rax+0xe8]
    0x221cefc: mov    rdi,r14
    0x221ceff: mov    rsi,rax
    0x221cf02: call   1eccdb0 <GameCore::Definition::UnitCommand::SetPrereqCivic(char const*)@plt>
    0x221cf07: mov    rax,QWORD PTR [rbx]
    0x221cf0a: mov    esi,0xc
    0x221cf0f: mov    rdi,rbx
    0x221cf12: call   QWORD PTR [rax+0xd0]
    0x221cf18: cmp    eax,0x5
    0x221cf1b: jne    221cf24
    0x221cf1d: xor    esi,esi
    0x221cf1f: mov    rdi,r14
    0x221cf22: jmp    221cf3b
    0x221cf24: mov    rax,QWORD PTR [rbx]
    0x221cf27: mov    esi,0xc
    0x221cf2c: mov    rdi,rbx
    0x221cf2f: call   QWORD PTR [rax+0xe8]
    0x221cf35: mov    rdi,r14
    0x221cf38: mov    rsi,rax
    0x221cf3b: call   1e4e930 <GameCore::Definition::UnitCommand::SetPrereqTech(char const*)@plt>
    0x221cf40: mov    rax,QWORD PTR [rbx]
    0x221cf43: mov    esi,0xd
    0x221cf48: mov    rdi,rbx
    0x221cf4b: call   QWORD PTR [rax+0xd0]
    0x221cf51: cmp    eax,0x5
    0x221cf54: jne    221cf5d
    0x221cf56: xor    esi,esi
    0x221cf58: mov    rdi,r14
    0x221cf5b: jmp    221cf74
    0x221cf5d: mov    rax,QWORD PTR [rbx]
    0x221cf60: mov    esi,0xd
    0x221cf65: mov    rdi,rbx
    0x221cf68: call   QWORD PTR [rax+0xe8]
    0x221cf6e: mov    rdi,r14
    0x221cf71: mov    rsi,rax
    0x221cf74: call   1e46040 <GameCore::Definition::UnitCommand::SetSound(char const*)@plt>
    0x221cf79: mov    rax,QWORD PTR [rbx]
    0x221cf7c: mov    esi,0xe
    0x221cf81: mov    rdi,rbx
    0x221cf84: call   QWORD PTR [rax+0xf0]
    0x221cf8a: movzx  esi,al
    0x221cf8d: mov    rdi,r14
    0x221cf90: call   1f084b0 <GameCore::Definition::UnitCommand::SetIsVisibleInUI(bool)@plt>
    0x221cf95: mov    rax,r14
    0x221cf98: add    rsp,0x8
    0x221cf9c: pop    rbx
    0x221cf9d: pop    r14
    0x221cf9f: ret
    0x221cfa0: mov    rbx,rax
    0x221cfa3: mov    rdi,r14
    0x221cfa6: call   1e79f60 <operator delete(void*)@plt>
    0x221cfab: mov    rdi,rbx
    0x221cfae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221cca0";
}
// XP2 pending 0x221cfc0
const char * GameCore::Definition::UnitCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221cfc0: lea    rax,[rip+0xc25ea2]        # 2e42e69 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd249>
    0x221cfc7: ret
    */
    throw "TODO: reconstruct 0x221cfc0";
}
// XP2 pending 0x221cfd0
const char * GameCore::Definition::UnitCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221cfd0: lea    rax,[rip+0xc25eb4]        # 2e42e8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd26b>
    0x221cfd7: ret
    */
    throw "TODO: reconstruct 0x221cfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2324de0
const char * GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324de0: lea    rax,[rip+0xb3356a]        # 2e58351 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22731>
    0x2324de7: ret
    */
    throw "TODO: reconstruct 0x2324de0";
}
// XP2 pending 0x2324df0
void GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324df0: jmp    1ec6f20 <GameCore::Definition::UnitCommand::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2324df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder
// XP2 pending 0x2324e10
const char * GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324e10: lea    rax,[rip+0xb335cc]        # 2e583e3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x227c3>
    0x2324e17: ret
    */
    throw "TODO: reconstruct 0x2324e10";
}
// XP2 pending 0x2324e20
void GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2324e20: jmp    1e989e0 <GameCore::Definition::UnitCommand::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2324e20";
}
#endif // XP2 scaffold
