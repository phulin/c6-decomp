
#if 0 // XP2 scaffold
// GameCore::Definition::Notification
// XP2 pending 0x2241040
GameCore::Definition::Notification::Notification() {
    /* XP2 assembly
    0x2241040: push   rbp
    0x2241041: push   r15
    0x2241043: push   r14
    0x2241045: push   r13
    0x2241047: push   r12
    0x2241049: push   rbx
    0x224104a: sub    rsp,0x18
    0x224104e: mov    rbx,rdi
    0x2241051: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241056: mov    rax,QWORD PTR [rip+0x18ddcb3]        # 3b1ed10 <vtable for GameCore::Definition::Notification+0xf8728>
    0x224105d: add    rax,0x10
    0x2241061: mov    QWORD PTR [rbx],rax
    0x2241064: lea    r14,[rbx+0x28]
    0x2241068: mov    rdi,r14
    0x224106b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241070: lea    rbp,[rbx+0x30]
    0x2241074: mov    rdi,rbp
    0x2241077: mov    QWORD PTR [rsp+0x10],r14
    0x224107c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241081: lea    r12,[rbx+0x40]
    0x2241085: mov    rdi,r12
    0x2241088: mov    QWORD PTR [rsp+0x8],rbp
    0x224108d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241092: lea    r15,[rbx+0x50]
    0x2241096: mov    rdi,r15
    0x2241099: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224109e: lea    r13,[rbx+0x60]
    0x22410a2: mov    rdi,r13
    0x22410a5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410aa: lea    r14,[rbx+0x70]
    0x22410ae: mov    rdi,r14
    0x22410b1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410b6: mov    rdi,rbx
    0x22410b9: sub    rdi,0xffffffffffffff80
    0x22410bd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410c2: add    rsp,0x18
    0x22410c6: pop    rbx
    0x22410c7: pop    r12
    0x22410c9: pop    r13
    0x22410cb: pop    r14
    0x22410cd: pop    r15
    0x22410cf: pop    rbp
    0x22410d0: ret
    0x22410d1: mov    rbp,rax
    0x22410d4: mov    rdi,r14
    0x22410d7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410dc: jmp    22410e1
    0x22410de: mov    rbp,rax
    0x22410e1: mov    rdi,r13
    0x22410e4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410e9: jmp    22410ee
    0x22410eb: mov    rbp,rax
    0x22410ee: mov    rdi,r15
    0x22410f1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410f6: jmp    22410fb
    0x22410f8: mov    rbp,rax
    0x22410fb: mov    rdi,r12
    0x22410fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241103: jmp    2241108
    0x2241105: mov    rbp,rax
    0x2241108: mov    rdi,QWORD PTR [rsp+0x8]
    0x224110d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241112: mov    rdi,QWORD PTR [rsp+0x10]
    0x2241117: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224111c: mov    rdi,rbx
    0x224111f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241124: mov    rdi,rbp
    0x2241127: call   1f76d40 <_Unwind_Resume@plt>
    0x224112c: mov    rbp,rax
    0x224112f: jmp    2241112
    0x2241131: mov    rbp,rax
    0x2241134: jmp    224111c
    */
    throw "TODO: reconstruct 0x2241040";
}
// XP2 pending 0x227e740
GameCore::Definition::Notification::~Notification() {
    /* XP2 assembly
    0x227e740: push   rbx
    0x227e741: mov    rbx,rdi
    0x227e744: mov    rax,QWORD PTR [rip+0x18a05c5]        # 3b1ed10 <vtable for GameCore::Definition::Notification+0xf8728>
    0x227e74b: add    rax,0x10
    0x227e74f: mov    QWORD PTR [rbx],rax
    0x227e752: sub    rdi,0xffffffffffffff80
    0x227e756: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e75b: lea    rdi,[rbx+0x70]
    0x227e75f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e764: lea    rdi,[rbx+0x60]
    0x227e768: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e76d: lea    rdi,[rbx+0x50]
    0x227e771: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e776: lea    rdi,[rbx+0x40]
    0x227e77a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e77f: lea    rdi,[rbx+0x30]
    0x227e783: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e788: lea    rdi,[rbx+0x28]
    0x227e78c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e791: mov    rdi,rbx
    0x227e794: pop    rbx
    0x227e795: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e740";
}
// XP2 pending 0x227e7a0
GameCore::Definition::Notification::~Notification() {
    /* XP2 assembly
    0x227e7a0: push   rbx
    0x227e7a1: mov    rbx,rdi
    0x227e7a4: call   1ecc650 <GameCore::Definition::Notification::~Notification()@plt>
    0x227e7a9: mov    rdi,rbx
    0x227e7ac: pop    rbx
    0x227e7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e7a0";
}
// XP2 pending 0x2241140
void GameCore::Definition::Notification::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241140: mov    DWORD PTR [rdi+0x10],esi
    0x2241143: ret
    */
    throw "TODO: reconstruct 0x2241140";
}
// XP2 pending 0x22ee4d0
void GameCore::Definition::Notification::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ee4d0: mov    DWORD PTR [rdi+0x14],esi
    0x22ee4d3: ret
    */
    throw "TODO: reconstruct 0x22ee4d0";
}
// XP2 pending 0x231d3d0
const char * GameCore::Definition::Notification::GetTypeName() const {
    /* XP2 assembly
    0x231d3d0: add    rdi,0x28
    0x231d3d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231d3d0";
}
// XP2 pending 0x2241150
void GameCore::Definition::Notification::SetIsAutoActivate(bool autoActivate) {
    /* XP2 assembly
    0x2241150: mov    al,BYTE PTR [rdi+0x90]
    0x2241156: and    al,0xfe
    0x2241158: or     al,sil
    0x224115b: mov    BYTE PTR [rdi+0x90],al
    0x2241161: ret
    */
    throw "TODO: reconstruct 0x2241150";
}
// XP2 pending 0x2241170
void GameCore::Definition::Notification::SetIsAutoNotify(bool autoNotify) {
    /* XP2 assembly
    0x2241170: mov    al,BYTE PTR [rdi+0x90]
    0x2241176: add    sil,sil
    0x2241179: and    al,0xfd
    0x224117b: or     al,sil
    0x224117e: mov    BYTE PTR [rdi+0x90],al
    0x2241184: ret
    */
    throw "TODO: reconstruct 0x2241170";
}
// XP2 pending 0x2241190
void GameCore::Definition::Notification::SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn) {
    /* XP2 assembly
    0x2241190: mov    al,BYTE PTR [rdi+0x90]
    0x2241196: shl    sil,0x2
    0x224119a: and    al,0xfb
    0x224119c: or     al,sil
    0x224119f: mov    BYTE PTR [rdi+0x90],al
    0x22411a5: ret
    */
    throw "TODO: reconstruct 0x2241190";
}
// XP2 pending 0x22411b0
void GameCore::Definition::Notification::SetIsExpiresEndOfTurn(bool expiresEndOfTurn) {
    /* XP2 assembly
    0x22411b0: mov    al,BYTE PTR [rdi+0x90]
    0x22411b6: shl    sil,0x3
    0x22411ba: and    al,0xf7
    0x22411bc: or     al,sil
    0x22411bf: mov    BYTE PTR [rdi+0x90],al
    0x22411c5: ret
    */
    throw "TODO: reconstruct 0x22411b0";
}
// XP2 pending 0x22048d0
void GameCore::Definition::Notification::SetGroupType(const char * groupType) {
    /* XP2 assembly
    0x22048d0: push   r15
    0x22048d2: push   r14
    0x22048d4: push   rbx
    0x22048d5: sub    rsp,0x10
    0x22048d9: mov    rbx,rsi
    0x22048dc: mov    r14,rdi
    0x22048df: test   rbx,rbx
    0x22048e2: je     2204914
    0x22048e4: lea    r15,[rsp+0x8]
    0x22048e9: mov    rdi,r15
    0x22048ec: mov    rsi,rbx
    0x22048ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22048f4: lea    rdi,[r14+0x30]
    0x22048f8: mov    rsi,r15
    0x22048fb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204900: lea    rdi,[rsp+0x8]
    0x2204905: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220490a: mov    rdi,rbx
    0x220490d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204912: jmp    220491f
    0x2204914: lea    rdi,[r14+0x30]
    0x2204918: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220491d: xor    eax,eax
    0x220491f: mov    DWORD PTR [r14+0x1c],eax
    0x2204923: add    rsp,0x10
    0x2204927: pop    rbx
    0x2204928: pop    r14
    0x220492a: pop    r15
    0x220492c: ret
    0x220492d: mov    rbx,rax
    0x2204930: lea    rdi,[rsp+0x8]
    0x2204935: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220493a: mov    rdi,rbx
    0x220493d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22048d0";
}
// XP2 pending 0x2cd0340
const char * GameCore::Definition::Notification::GetIcon() const {
    /* XP2 assembly
    0x2cd0340: push   rbx
    0x2cd0341: mov    rbx,rdi
    0x2cd0344: add    rbx,0x40
    0x2cd0348: mov    rdi,rbx
    0x2cd034b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2cd0350: test   al,al
    0x2cd0352: je     2cd0365
    0x2cd0354: mov    rdi,rbx
    0x2cd0357: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2cd035c: mov    rdi,rax
    0x2cd035f: pop    rbx
    0x2cd0360: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cd0365: xor    eax,eax
    0x2cd0367: pop    rbx
    0x2cd0368: ret
    */
    throw "TODO: reconstruct 0x2cd0340";
}
// XP2 pending 0x2204950
void GameCore::Definition::Notification::SetIcon(const char * icon) {
    /* XP2 assembly
    0x2204950: push   r14
    0x2204952: push   rbx
    0x2204953: push   rax
    0x2204954: mov    rbx,rdi
    0x2204957: test   rsi,rsi
    0x220495a: je     2204986
    0x220495c: mov    r14,rsp
    0x220495f: mov    rdi,r14
    0x2204962: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204967: add    rbx,0x40
    0x220496b: mov    rdi,rbx
    0x220496e: mov    rsi,r14
    0x2204971: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204976: mov    rdi,rsp
    0x2204979: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220497e: add    rsp,0x8
    0x2204982: pop    rbx
    0x2204983: pop    r14
    0x2204985: ret
    0x2204986: add    rbx,0x40
    0x220498a: mov    rdi,rbx
    0x220498d: add    rsp,0x8
    0x2204991: pop    rbx
    0x2204992: pop    r14
    0x2204994: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204999: mov    rbx,rax
    0x220499c: mov    rdi,rsp
    0x220499f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22049a4: mov    rdi,rbx
    0x22049a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204950";
}
// XP2 pending 0x22049b0
void GameCore::Definition::Notification::SetMessage(const char * message) {
    /* XP2 assembly
    0x22049b0: push   r14
    0x22049b2: push   rbx
    0x22049b3: push   rax
    0x22049b4: mov    rbx,rdi
    0x22049b7: test   rsi,rsi
    0x22049ba: je     22049e6
    0x22049bc: mov    r14,rsp
    0x22049bf: mov    rdi,r14
    0x22049c2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22049c7: add    rbx,0x50
    0x22049cb: mov    rdi,rbx
    0x22049ce: mov    rsi,r14
    0x22049d1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22049d6: mov    rdi,rsp
    0x22049d9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22049de: add    rsp,0x8
    0x22049e2: pop    rbx
    0x22049e3: pop    r14
    0x22049e5: ret
    0x22049e6: add    rbx,0x50
    0x22049ea: mov    rdi,rbx
    0x22049ed: add    rsp,0x8
    0x22049f1: pop    rbx
    0x22049f2: pop    r14
    0x22049f4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22049f9: mov    rbx,rax
    0x22049fc: mov    rdi,rsp
    0x22049ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204a04: mov    rdi,rbx
    0x2204a07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22049b0";
}
// XP2 pending 0x2204a10
void GameCore::Definition::Notification::SetNotificationType(const char * notificationType) {
    /* XP2 assembly
    0x2204a10: push   r14
    0x2204a12: push   rbx
    0x2204a13: push   rax
    0x2204a14: mov    rbx,rsi
    0x2204a17: mov    r14,rdi
    0x2204a1a: lea    rdi,[r14+0x28]
    0x2204a1e: test   rbx,rbx
    0x2204a21: je     2204a35
    0x2204a23: mov    rsi,rbx
    0x2204a26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2204a2b: mov    rdi,rbx
    0x2204a2e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204a33: jmp    2204a3c
    0x2204a35: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2204a3a: xor    eax,eax
    0x2204a3c: mov    DWORD PTR [r14+0x18],eax
    0x2204a40: add    rsp,0x8
    0x2204a44: pop    rbx
    0x2204a45: pop    r14
    0x2204a47: ret
    */
    throw "TODO: reconstruct 0x2204a10";
}
// XP2 pending 0x2204a50
void GameCore::Definition::Notification::SetSeverityType(const char * severityType) {
    /* XP2 assembly
    0x2204a50: push   r15
    0x2204a52: push   r14
    0x2204a54: push   rbx
    0x2204a55: sub    rsp,0x10
    0x2204a59: mov    rbx,rsi
    0x2204a5c: mov    r14,rdi
    0x2204a5f: test   rbx,rbx
    0x2204a62: je     2204a94
    0x2204a64: lea    r15,[rsp+0x8]
    0x2204a69: mov    rdi,r15
    0x2204a6c: mov    rsi,rbx
    0x2204a6f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204a74: lea    rdi,[r14+0x60]
    0x2204a78: mov    rsi,r15
    0x2204a7b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204a80: lea    rdi,[rsp+0x8]
    0x2204a85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204a8a: mov    rdi,rbx
    0x2204a8d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204a92: jmp    2204a9f
    0x2204a94: lea    rdi,[r14+0x60]
    0x2204a98: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204a9d: xor    eax,eax
    0x2204a9f: mov    DWORD PTR [r14+0x20],eax
    0x2204aa3: add    rsp,0x10
    0x2204aa7: pop    rbx
    0x2204aa8: pop    r14
    0x2204aaa: pop    r15
    0x2204aac: ret
    0x2204aad: mov    rbx,rax
    0x2204ab0: lea    rdi,[rsp+0x8]
    0x2204ab5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204aba: mov    rdi,rbx
    0x2204abd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204a50";
}
// XP2 pending 0x22411d0
void GameCore::Definition::Notification::SetIsShowIconSinglePlayer(bool showIconSinglePlayer) {
    /* XP2 assembly
    0x22411d0: mov    al,BYTE PTR [rdi+0x90]
    0x22411d6: shl    sil,0x4
    0x22411da: and    al,0xef
    0x22411dc: or     al,sil
    0x22411df: mov    BYTE PTR [rdi+0x90],al
    0x22411e5: ret
    */
    throw "TODO: reconstruct 0x22411d0";
}
// XP2 pending 0x2204ad0
void GameCore::Definition::Notification::SetSubType(const char * subType) {
    /* XP2 assembly
    0x2204ad0: push   r15
    0x2204ad2: push   r14
    0x2204ad4: push   rbx
    0x2204ad5: sub    rsp,0x10
    0x2204ad9: mov    rbx,rsi
    0x2204adc: mov    r14,rdi
    0x2204adf: test   rbx,rbx
    0x2204ae2: je     2204b14
    0x2204ae4: lea    r15,[rsp+0x8]
    0x2204ae9: mov    rdi,r15
    0x2204aec: mov    rsi,rbx
    0x2204aef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204af4: lea    rdi,[r14+0x70]
    0x2204af8: mov    rsi,r15
    0x2204afb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204b00: lea    rdi,[rsp+0x8]
    0x2204b05: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204b0a: mov    rdi,rbx
    0x2204b0d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2204b12: jmp    2204b1f
    0x2204b14: lea    rdi,[r14+0x70]
    0x2204b18: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204b1d: xor    eax,eax
    0x2204b1f: mov    DWORD PTR [r14+0x24],eax
    0x2204b23: add    rsp,0x10
    0x2204b27: pop    rbx
    0x2204b28: pop    r14
    0x2204b2a: pop    r15
    0x2204b2c: ret
    0x2204b2d: mov    rbx,rax
    0x2204b30: lea    rdi,[rsp+0x8]
    0x2204b35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204b3a: mov    rdi,rbx
    0x2204b3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204ad0";
}
// XP2 pending 0x2204b50
void GameCore::Definition::Notification::SetSummary(const char * summary) {
    /* XP2 assembly
    0x2204b50: push   r14
    0x2204b52: push   rbx
    0x2204b53: push   rax
    0x2204b54: mov    rbx,rdi
    0x2204b57: test   rsi,rsi
    0x2204b5a: je     2204b86
    0x2204b5c: mov    r14,rsp
    0x2204b5f: mov    rdi,r14
    0x2204b62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2204b67: sub    rbx,0xffffffffffffff80
    0x2204b6b: mov    rdi,rbx
    0x2204b6e: mov    rsi,r14
    0x2204b71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2204b76: mov    rdi,rsp
    0x2204b79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204b7e: add    rsp,0x8
    0x2204b82: pop    rbx
    0x2204b83: pop    r14
    0x2204b85: ret
    0x2204b86: sub    rbx,0xffffffffffffff80
    0x2204b8a: mov    rdi,rbx
    0x2204b8d: add    rsp,0x8
    0x2204b91: pop    rbx
    0x2204b92: pop    r14
    0x2204b94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2204b99: mov    rbx,rax
    0x2204b9c: mov    rdi,rsp
    0x2204b9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2204ba4: mov    rdi,rbx
    0x2204ba7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204b50";
}
// XP2 pending 0x2d2e8c0
bool GameCore::Definition::Notification::IsVisibleInUI() const {
    /* XP2 assembly
    0x2d2e8c0: mov    al,BYTE PTR [rdi+0x90]
    0x2d2e8c6: and    al,0x20
    0x2d2e8c8: shr    al,0x5
    0x2d2e8cb: ret
    */
    throw "TODO: reconstruct 0x2d2e8c0";
}
// XP2 pending 0x22411f0
void GameCore::Definition::Notification::SetIsVisibleInUI(bool visibleInUI) {
    /* XP2 assembly
    0x22411f0: mov    al,BYTE PTR [rdi+0x90]
    0x22411f6: shl    sil,0x5
    0x22411fa: and    al,0xdf
    0x22411fc: or     al,sil
    0x22411ff: mov    BYTE PTR [rdi+0x90],al
    0x2241205: ret
    */
    throw "TODO: reconstruct 0x22411f0";
}
// XP2 pending 0x231d3a0
void GameCore::Definition::Notification::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d3a0: push   r14
    0x231d3a2: push   rbx
    0x231d3a3: push   rax
    0x231d3a4: mov    r14,rsi
    0x231d3a7: mov    rbx,rdi
    0x231d3aa: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x231d3af: mov    rdi,rbx
    0x231d3b2: mov    rsi,r14
    0x231d3b5: mov    rdx,rax
    0x231d3b8: add    rsp,0x8
    0x231d3bc: pop    rbx
    0x231d3bd: pop    r14
    0x231d3bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NotificationCollectionBuilder
// XP2 pending 0x2204bb0
GameCore::Definition::Notification * GameCore::Definition::NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204bb0: push   r14
    0x2204bb2: push   rbx
    0x2204bb3: push   rax
    0x2204bb4: mov    rbx,rdi
    0x2204bb7: mov    edi,0x98
    0x2204bbc: call   1e72570 <operator new(unsigned long)@plt>
    0x2204bc1: mov    r14,rax
    0x2204bc4: xorps  xmm0,xmm0
    0x2204bc7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2204bcf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2204bd4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2204bd9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2204bde: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2204be3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2204be8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2204bed: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2204bf2: movaps XMMWORD PTR [r14],xmm0
    0x2204bf6: mov    QWORD PTR [r14+0x90],0x0
    0x2204c01: mov    rdi,r14
    0x2204c04: call   1ee03f0 <GameCore::Definition::Notification::Notification()@plt>
    0x2204c09: mov    rax,QWORD PTR [rbx]
    0x2204c0c: xor    esi,esi
    0x2204c0e: mov    rdi,rbx
    0x2204c11: call   QWORD PTR [rax+0xf8]
    0x2204c17: mov    rdi,r14
    0x2204c1a: mov    esi,eax
    0x2204c1c: call   1f913d0 <GameCore::Definition::Notification::SetDatabaseRowId(int)@plt>
    0x2204c21: mov    rax,QWORD PTR [rbx]
    0x2204c24: mov    esi,0x1
    0x2204c29: mov    rdi,rbx
    0x2204c2c: call   QWORD PTR [rax+0xf0]
    0x2204c32: movzx  esi,al
    0x2204c35: mov    rdi,r14
    0x2204c38: call   1f042d0 <GameCore::Definition::Notification::SetIsAutoActivate(bool)@plt>
    0x2204c3d: mov    rax,QWORD PTR [rbx]
    0x2204c40: mov    esi,0x2
    0x2204c45: mov    rdi,rbx
    0x2204c48: call   QWORD PTR [rax+0xf0]
    0x2204c4e: movzx  esi,al
    0x2204c51: mov    rdi,r14
    0x2204c54: call   1e68d60 <GameCore::Definition::Notification::SetIsAutoNotify(bool)@plt>
    0x2204c59: mov    rax,QWORD PTR [rbx]
    0x2204c5c: mov    esi,0x3
    0x2204c61: mov    rdi,rbx
    0x2204c64: call   QWORD PTR [rax+0xf0]
    0x2204c6a: movzx  esi,al
    0x2204c6d: mov    rdi,r14
    0x2204c70: call   1e8f710 <GameCore::Definition::Notification::SetIsExpiresEndOfNextTurn(bool)@plt>
    0x2204c75: mov    rax,QWORD PTR [rbx]
    0x2204c78: mov    esi,0x4
    0x2204c7d: mov    rdi,rbx
    0x2204c80: call   QWORD PTR [rax+0xf0]
    0x2204c86: movzx  esi,al
    0x2204c89: mov    rdi,r14
    0x2204c8c: call   1f2d1f0 <GameCore::Definition::Notification::SetIsExpiresEndOfTurn(bool)@plt>
    0x2204c91: mov    rax,QWORD PTR [rbx]
    0x2204c94: mov    esi,0x5
    0x2204c99: mov    rdi,rbx
    0x2204c9c: call   QWORD PTR [rax+0xd0]
    0x2204ca2: cmp    eax,0x5
    0x2204ca5: jne    2204cae
    0x2204ca7: xor    esi,esi
    0x2204ca9: mov    rdi,r14
    0x2204cac: jmp    2204cc5
    0x2204cae: mov    rax,QWORD PTR [rbx]
    0x2204cb1: mov    esi,0x5
    0x2204cb6: mov    rdi,rbx
    0x2204cb9: call   QWORD PTR [rax+0xe8]
    0x2204cbf: mov    rdi,r14
    0x2204cc2: mov    rsi,rax
    0x2204cc5: call   1eb6ce0 <GameCore::Definition::Notification::SetGroupType(char const*)@plt>
    0x2204cca: mov    rax,QWORD PTR [rbx]
    0x2204ccd: mov    esi,0x6
    0x2204cd2: mov    rdi,rbx
    0x2204cd5: call   QWORD PTR [rax+0xd0]
    0x2204cdb: cmp    eax,0x5
    0x2204cde: jne    2204ce7
    0x2204ce0: xor    esi,esi
    0x2204ce2: mov    rdi,r14
    0x2204ce5: jmp    2204cfe
    0x2204ce7: mov    rax,QWORD PTR [rbx]
    0x2204cea: mov    esi,0x6
    0x2204cef: mov    rdi,rbx
    0x2204cf2: call   QWORD PTR [rax+0xe8]
    0x2204cf8: mov    rdi,r14
    0x2204cfb: mov    rsi,rax
    0x2204cfe: call   1f41d60 <GameCore::Definition::Notification::SetIcon(char const*)@plt>
    0x2204d03: mov    rax,QWORD PTR [rbx]
    0x2204d06: mov    esi,0x7
    0x2204d0b: mov    rdi,rbx
    0x2204d0e: call   QWORD PTR [rax+0xd0]
    0x2204d14: cmp    eax,0x5
    0x2204d17: jne    2204d20
    0x2204d19: xor    esi,esi
    0x2204d1b: mov    rdi,r14
    0x2204d1e: jmp    2204d37
    0x2204d20: mov    rax,QWORD PTR [rbx]
    0x2204d23: mov    esi,0x7
    0x2204d28: mov    rdi,rbx
    0x2204d2b: call   QWORD PTR [rax+0xe8]
    0x2204d31: mov    rdi,r14
    0x2204d34: mov    rsi,rax
    0x2204d37: call   1dfe550 <GameCore::Definition::Notification::SetMessage(char const*)@plt>
    0x2204d3c: mov    rax,QWORD PTR [rbx]
    0x2204d3f: mov    esi,0x8
    0x2204d44: mov    rdi,rbx
    0x2204d47: call   QWORD PTR [rax+0xe8]
    0x2204d4d: mov    rdi,r14
    0x2204d50: mov    rsi,rax
    0x2204d53: call   1f4e000 <GameCore::Definition::Notification::SetNotificationType(char const*)@plt>
    0x2204d58: mov    rax,QWORD PTR [rbx]
    0x2204d5b: mov    esi,0x9
    0x2204d60: mov    rdi,rbx
    0x2204d63: call   QWORD PTR [rax+0xd0]
    0x2204d69: cmp    eax,0x5
    0x2204d6c: jne    2204d75
    0x2204d6e: xor    esi,esi
    0x2204d70: mov    rdi,r14
    0x2204d73: jmp    2204d8c
    0x2204d75: mov    rax,QWORD PTR [rbx]
    0x2204d78: mov    esi,0x9
    0x2204d7d: mov    rdi,rbx
    0x2204d80: call   QWORD PTR [rax+0xe8]
    0x2204d86: mov    rdi,r14
    0x2204d89: mov    rsi,rax
    0x2204d8c: call   1f7a710 <GameCore::Definition::Notification::SetSeverityType(char const*)@plt>
    0x2204d91: mov    rax,QWORD PTR [rbx]
    0x2204d94: mov    esi,0xa
    0x2204d99: mov    rdi,rbx
    0x2204d9c: call   QWORD PTR [rax+0xf0]
    0x2204da2: movzx  esi,al
    0x2204da5: mov    rdi,r14
    0x2204da8: call   1ec0440 <GameCore::Definition::Notification::SetIsShowIconSinglePlayer(bool)@plt>
    0x2204dad: mov    rax,QWORD PTR [rbx]
    0x2204db0: mov    esi,0xb
    0x2204db5: mov    rdi,rbx
    0x2204db8: call   QWORD PTR [rax+0xd0]
    0x2204dbe: cmp    eax,0x5
    0x2204dc1: jne    2204dca
    0x2204dc3: xor    esi,esi
    0x2204dc5: mov    rdi,r14
    0x2204dc8: jmp    2204de1
    0x2204dca: mov    rax,QWORD PTR [rbx]
    0x2204dcd: mov    esi,0xb
    0x2204dd2: mov    rdi,rbx
    0x2204dd5: call   QWORD PTR [rax+0xe8]
    0x2204ddb: mov    rdi,r14
    0x2204dde: mov    rsi,rax
    0x2204de1: call   1f9b750 <GameCore::Definition::Notification::SetSubType(char const*)@plt>
    0x2204de6: mov    rax,QWORD PTR [rbx]
    0x2204de9: mov    esi,0xc
    0x2204dee: mov    rdi,rbx
    0x2204df1: call   QWORD PTR [rax+0xd0]
    0x2204df7: cmp    eax,0x5
    0x2204dfa: jne    2204e03
    0x2204dfc: xor    esi,esi
    0x2204dfe: mov    rdi,r14
    0x2204e01: jmp    2204e1a
    0x2204e03: mov    rax,QWORD PTR [rbx]
    0x2204e06: mov    esi,0xc
    0x2204e0b: mov    rdi,rbx
    0x2204e0e: call   QWORD PTR [rax+0xe8]
    0x2204e14: mov    rdi,r14
    0x2204e17: mov    rsi,rax
    0x2204e1a: call   1ed2100 <GameCore::Definition::Notification::SetSummary(char const*)@plt>
    0x2204e1f: mov    rax,QWORD PTR [rbx]
    0x2204e22: mov    esi,0xd
    0x2204e27: mov    rdi,rbx
    0x2204e2a: call   QWORD PTR [rax+0xf0]
    0x2204e30: movzx  esi,al
    0x2204e33: mov    rdi,r14
    0x2204e36: call   1dff4b0 <GameCore::Definition::Notification::SetIsVisibleInUI(bool)@plt>
    0x2204e3b: mov    rax,r14
    0x2204e3e: add    rsp,0x8
    0x2204e42: pop    rbx
    0x2204e43: pop    r14
    0x2204e45: ret
    0x2204e46: mov    rbx,rax
    0x2204e49: mov    rdi,r14
    0x2204e4c: call   1e79f60 <operator delete(void*)@plt>
    0x2204e51: mov    rdi,rbx
    0x2204e54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2204bb0";
}
// XP2 pending 0x2204e60
const char * GameCore::Definition::NotificationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204e60: lea    rax,[rip+0xc39d71]        # 2e3ebd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8fb8>
    0x2204e67: ret
    */
    throw "TODO: reconstruct 0x2204e60";
}
// XP2 pending 0x2204e70
const char * GameCore::Definition::NotificationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204e70: lea    rax,[rip+0xc39d84]        # 2e3ebfb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8fdb>
    0x2204e77: ret
    */
    throw "TODO: reconstruct 0x2204e70";
}
#endif // XP2 scaffold
