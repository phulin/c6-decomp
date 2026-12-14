
#if 0 // XP2 scaffold
// GameCore::Definition::Policy
// XP2 pending 0x2241660
GameCore::Definition::Policy::Policy() {
    /* XP2 assembly
    0x2241660: push   rbp
    0x2241661: push   r15
    0x2241663: push   r14
    0x2241665: push   r13
    0x2241667: push   r12
    0x2241669: push   rbx
    0x224166a: push   rax
    0x224166b: mov    rbx,rdi
    0x224166e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241673: mov    rax,QWORD PTR [rip+0x18d84b6]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x224167a: add    rax,0x10
    0x224167e: mov    QWORD PTR [rbx],rax
    0x2241681: lea    r14,[rbx+0x20]
    0x2241685: mov    rdi,r14
    0x2241688: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224168d: lea    r15,[rbx+0x28]
    0x2241691: mov    rdi,r15
    0x2241694: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241699: lea    r12,[rbx+0x30]
    0x224169d: mov    rdi,r12
    0x22416a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22416a5: lea    rbp,[rbx+0x38]
    0x22416a9: mov    rdi,rbp
    0x22416ac: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416b1: lea    r13,[rbx+0x48]
    0x22416b5: mov    rdi,r13
    0x22416b8: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416bd: lea    rdi,[rbx+0x58]
    0x22416c1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416c6: lea    rdi,[rbx+0x69]
    0x22416ca: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22416cf: add    rbx,0x70
    0x22416d3: mov    rdi,rbx
    0x22416d6: add    rsp,0x8
    0x22416da: pop    rbx
    0x22416db: pop    r12
    0x22416dd: pop    r13
    0x22416df: pop    r14
    0x22416e1: pop    r15
    0x22416e3: pop    rbp
    0x22416e4: jmp    1f8bed0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::DefinitionReferenceCollection()@plt>
    0x22416e9: mov    QWORD PTR [rsp],rax
    0x22416ed: mov    rdi,r13
    0x22416f0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22416f5: jmp    22416fb
    0x22416f7: mov    QWORD PTR [rsp],rax
    0x22416fb: mov    rdi,rbp
    0x22416fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241703: jmp    2241709
    0x2241705: mov    QWORD PTR [rsp],rax
    0x2241709: mov    rdi,r12
    0x224170c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241711: jmp    2241717
    0x2241713: mov    QWORD PTR [rsp],rax
    0x2241717: mov    rdi,r15
    0x224171a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224171f: jmp    2241725
    0x2241721: mov    QWORD PTR [rsp],rax
    0x2241725: mov    rdi,r14
    0x2241728: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224172d: mov    rdi,rbx
    0x2241730: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241735: mov    rdi,QWORD PTR [rsp]
    0x2241739: call   1f76d40 <_Unwind_Resume@plt>
    0x224173e: mov    QWORD PTR [rsp],rax
    0x2241742: jmp    224172d
    */
    throw "TODO: reconstruct 0x2241660";
}
// XP2 pending 0x227e890
GameCore::Definition::Policy::~Policy() {
    /* XP2 assembly
    0x227e890: push   rbx
    0x227e891: mov    rbx,rdi
    0x227e894: mov    rax,QWORD PTR [rip+0x189b295]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x227e89b: add    rax,0x10
    0x227e89f: mov    QWORD PTR [rbx],rax
    0x227e8a2: lea    rdi,[rbx+0x70]
    0x227e8a6: call   1f5c340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::~DefinitionReferenceCollection()@plt>
    0x227e8ab: lea    rdi,[rbx+0x58]
    0x227e8af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8b4: lea    rdi,[rbx+0x48]
    0x227e8b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8bd: lea    rdi,[rbx+0x38]
    0x227e8c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8c6: lea    rdi,[rbx+0x30]
    0x227e8ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8cf: lea    rdi,[rbx+0x28]
    0x227e8d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8d8: lea    rdi,[rbx+0x20]
    0x227e8dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8e1: mov    rdi,rbx
    0x227e8e4: pop    rbx
    0x227e8e5: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227e890";
}
// XP2 pending 0x227e8f0
GameCore::Definition::Policy::~Policy() {
    /* XP2 assembly
    0x227e8f0: push   rbx
    0x227e8f1: mov    rbx,rdi
    0x227e8f4: call   1f99ad0 <GameCore::Definition::Policy::~Policy()@plt>
    0x227e8f9: mov    rdi,rbx
    0x227e8fc: pop    rbx
    0x227e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227e8f0";
}
// XP2 pending 0x210c7d0
int32 GameCore::Definition::Policy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210c7d0: mov    eax,DWORD PTR [rdi+0x10]
    0x210c7d3: ret
    */
    throw "TODO: reconstruct 0x210c7d0";
}
// XP2 pending 0x2241750
void GameCore::Definition::Policy::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2241750: mov    DWORD PTR [rdi+0x10],esi
    0x2241753: ret
    */
    throw "TODO: reconstruct 0x2241750";
}
// XP2 pending 0x22ef820
void GameCore::Definition::Policy::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22ef820: mov    DWORD PTR [rdi+0x14],esi
    0x22ef823: ret
    */
    throw "TODO: reconstruct 0x22ef820";
}
// XP2 pending 0x2205320
void GameCore::Definition::Policy::SetDescription(const char * description) {
    /* XP2 assembly
    0x2205320: push   r14
    0x2205322: push   rbx
    0x2205323: push   rax
    0x2205324: mov    rbx,rdi
    0x2205327: test   rsi,rsi
    0x220532a: je     2205356
    0x220532c: mov    r14,rsp
    0x220532f: mov    rdi,r14
    0x2205332: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205337: add    rbx,0x38
    0x220533b: mov    rdi,rbx
    0x220533e: mov    rsi,r14
    0x2205341: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205346: mov    rdi,rsp
    0x2205349: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220534e: add    rsp,0x8
    0x2205352: pop    rbx
    0x2205353: pop    r14
    0x2205355: ret
    0x2205356: add    rbx,0x38
    0x220535a: mov    rdi,rbx
    0x220535d: add    rsp,0x8
    0x2205361: pop    rbx
    0x2205362: pop    r14
    0x2205364: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205369: mov    rbx,rax
    0x220536c: mov    rdi,rsp
    0x220536f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205374: mov    rdi,rbx
    0x2205377: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205320";
}
// XP2 pending 0x2241760
void GameCore::Definition::Policy::SetIsExplicitUnlock(bool explicitUnlock) {
    /* XP2 assembly
    0x2241760: mov    al,BYTE PTR [rdi+0x68]
    0x2241763: and    al,0xfe
    0x2241765: or     al,sil
    0x2241768: mov    BYTE PTR [rdi+0x68],al
    0x224176b: ret
    */
    throw "TODO: reconstruct 0x2241760";
}
// XP2 pending 0x2849c90
const char * GameCore::Definition::Policy::GetGovernmentSlotType() const {
    /* XP2 assembly
    0x2849c90: add    rdi,0x20
    0x2849c94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2849c90";
}
// XP2 pending 0x2205380
void GameCore::Definition::Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x2205380: add    rdi,0x20
    0x2205384: test   rsi,rsi
    0x2205387: je     220538e
    0x2205389: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220538e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2205380";
}
// XP2 pending 0x295ba60
const char * GameCore::Definition::Policy::GetName() const {
    /* XP2 assembly
    0x295ba60: add    rdi,0x28
    0x295ba64: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295ba60";
}
// XP2 pending 0x22053a0
void GameCore::Definition::Policy::SetName(const char * name) {
    /* XP2 assembly
    0x22053a0: add    rdi,0x28
    0x22053a4: test   rsi,rsi
    0x22053a7: je     22053ae
    0x22053a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22053ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22053a0";
}
// XP2 pending 0x22053c0
void GameCore::Definition::Policy::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x22053c0: push   r14
    0x22053c2: push   rbx
    0x22053c3: push   rax
    0x22053c4: mov    rbx,rsi
    0x22053c7: mov    r14,rdi
    0x22053ca: lea    rdi,[r14+0x30]
    0x22053ce: test   rbx,rbx
    0x22053d1: je     22053e5
    0x22053d3: mov    rsi,rbx
    0x22053d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22053db: mov    rdi,rbx
    0x22053de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22053e3: jmp    22053ec
    0x22053e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22053ea: xor    eax,eax
    0x22053ec: mov    DWORD PTR [r14+0x18],eax
    0x22053f0: add    rsp,0x8
    0x22053f4: pop    rbx
    0x22053f5: pop    r14
    0x22053f7: ret
    */
    throw "TODO: reconstruct 0x22053c0";
}
// XP2 pending 0x2205400
void GameCore::Definition::Policy::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2205400: push   r14
    0x2205402: push   rbx
    0x2205403: push   rax
    0x2205404: mov    rbx,rdi
    0x2205407: test   rsi,rsi
    0x220540a: je     2205436
    0x220540c: mov    r14,rsp
    0x220540f: mov    rdi,r14
    0x2205412: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205417: add    rbx,0x48
    0x220541b: mov    rdi,rbx
    0x220541e: mov    rsi,r14
    0x2205421: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205426: mov    rdi,rsp
    0x2205429: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220542e: add    rsp,0x8
    0x2205432: pop    rbx
    0x2205433: pop    r14
    0x2205435: ret
    0x2205436: add    rbx,0x48
    0x220543a: mov    rdi,rbx
    0x220543d: add    rsp,0x8
    0x2205441: pop    rbx
    0x2205442: pop    r14
    0x2205444: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205449: mov    rbx,rax
    0x220544c: mov    rdi,rsp
    0x220544f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205454: mov    rdi,rbx
    0x2205457: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205400";
}
// XP2 pending 0x2205460
void GameCore::Definition::Policy::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2205460: push   r14
    0x2205462: push   rbx
    0x2205463: push   rax
    0x2205464: mov    rbx,rdi
    0x2205467: test   rsi,rsi
    0x220546a: je     2205496
    0x220546c: mov    r14,rsp
    0x220546f: mov    rdi,r14
    0x2205472: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205477: add    rbx,0x58
    0x220547b: mov    rdi,rbx
    0x220547e: mov    rsi,r14
    0x2205481: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205486: mov    rdi,rsp
    0x2205489: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220548e: add    rsp,0x8
    0x2205492: pop    rbx
    0x2205493: pop    r14
    0x2205495: ret
    0x2205496: add    rbx,0x58
    0x220549a: mov    rdi,rbx
    0x220549d: add    rsp,0x8
    0x22054a1: pop    rbx
    0x22054a2: pop    r14
    0x22054a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22054a9: mov    rbx,rax
    0x22054ac: mov    rdi,rsp
    0x22054af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22054b4: mov    rdi,rbx
    0x22054b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2205460";
}
// XP2 pending 0x2241770
void GameCore::Definition::Policy::SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock) {
    /* XP2 assembly
    0x2241770: add    rdi,0x69
    0x2241774: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    throw "TODO: reconstruct 0x2241770";
}
// XP2 pending 0x229aa20
void GameCore::Definition::Policy::SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    /* XP2 assembly
    0x229aa20: add    rdi,0x70
    0x229aa24: jmp    1f0f040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x229aa20";
}
// XP2 pending 0x229aae0
void GameCore::Definition::Policy::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229aae0: mov    QWORD PTR [rdi+0x88],rsi
    0x229aae7: ret
    */
    throw "TODO: reconstruct 0x229aae0";
}
// XP2 pending 0x229ab10
void GameCore::Definition::Policy::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229ab10: mov    QWORD PTR [rdi+0x90],rsi
    0x229ab17: ret
    */
    throw "TODO: reconstruct 0x229ab10";
}
// XP2 pending 0x229ab40
void GameCore::Definition::Policy::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x229ab40: mov    QWORD PTR [rdi+0x98],rsi
    0x229ab47: ret
    */
    throw "TODO: reconstruct 0x229ab40";
}
// XP2 pending 0x231d450
void GameCore::Definition::Policy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d450: push   r14
    0x231d452: push   rbx
    0x231d453: push   rax
    0x231d454: mov    r14,rsi
    0x231d457: mov    rbx,rdi
    0x231d45a: call   1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x231d45f: mov    rdi,rbx
    0x231d462: mov    rsi,r14
    0x231d465: mov    rdx,rax
    0x231d468: add    rsp,0x8
    0x231d46c: pop    rbx
    0x231d46d: pop    r14
    0x231d46f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyCollectionBuilder
// XP2 pending 0x22054c0
GameCore::Definition::Policy * GameCore::Definition::PolicyCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22054c0: push   r14
    0x22054c2: push   rbx
    0x22054c3: sub    rsp,0x28
    0x22054c7: mov    rbx,rdi
    0x22054ca: mov    edi,0xa0
    0x22054cf: call   1e72570 <operator new(unsigned long)@plt>
    0x22054d4: mov    r14,rax
    0x22054d7: xorps  xmm0,xmm0
    0x22054da: movaps XMMWORD PTR [r14+0x90],xmm0
    0x22054e2: movaps XMMWORD PTR [r14+0x80],xmm0
    0x22054ea: movaps XMMWORD PTR [r14+0x70],xmm0
    0x22054ef: movaps XMMWORD PTR [r14+0x60],xmm0
    0x22054f4: movaps XMMWORD PTR [r14+0x50],xmm0
    0x22054f9: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22054fe: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2205503: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2205508: movaps XMMWORD PTR [r14+0x10],xmm0
    0x220550d: movaps XMMWORD PTR [r14],xmm0
    0x2205511: mov    rdi,r14
    0x2205514: call   1e61be0 <GameCore::Definition::Policy::Policy()@plt>
    0x2205519: mov    rax,QWORD PTR [rbx]
    0x220551c: xor    esi,esi
    0x220551e: mov    rdi,rbx
    0x2205521: call   QWORD PTR [rax+0xf8]
    0x2205527: mov    rdi,r14
    0x220552a: mov    esi,eax
    0x220552c: call   1f4e610 <GameCore::Definition::Policy::SetDatabaseRowId(int)@plt>
    0x2205531: mov    rax,QWORD PTR [rbx]
    0x2205534: mov    esi,0x1
    0x2205539: mov    rdi,rbx
    0x220553c: call   QWORD PTR [rax+0xd0]
    0x2205542: cmp    eax,0x5
    0x2205545: jne    220554e
    0x2205547: xor    esi,esi
    0x2205549: mov    rdi,r14
    0x220554c: jmp    2205565
    0x220554e: mov    rax,QWORD PTR [rbx]
    0x2205551: mov    esi,0x1
    0x2205556: mov    rdi,rbx
    0x2205559: call   QWORD PTR [rax+0xe8]
    0x220555f: mov    rdi,r14
    0x2205562: mov    rsi,rax
    0x2205565: call   1f76630 <GameCore::Definition::Policy::SetDescription(char const*)@plt>
    0x220556a: mov    rax,QWORD PTR [rbx]
    0x220556d: mov    esi,0x2
    0x2205572: mov    rdi,rbx
    0x2205575: call   QWORD PTR [rax+0xf0]
    0x220557b: movzx  esi,al
    0x220557e: mov    rdi,r14
    0x2205581: call   1dff4c0 <GameCore::Definition::Policy::SetIsExplicitUnlock(bool)@plt>
    0x2205586: mov    rax,QWORD PTR [rbx]
    0x2205589: mov    esi,0x3
    0x220558e: mov    rdi,rbx
    0x2205591: call   QWORD PTR [rax+0xe8]
    0x2205597: mov    rdi,r14
    0x220559a: mov    rsi,rax
    0x220559d: call   1f44380 <GameCore::Definition::Policy::SetGovernmentSlotType(char const*)@plt>
    0x22055a2: mov    rax,QWORD PTR [rbx]
    0x22055a5: mov    esi,0x4
    0x22055aa: mov    rdi,rbx
    0x22055ad: call   QWORD PTR [rax+0xe8]
    0x22055b3: mov    rdi,r14
    0x22055b6: mov    rsi,rax
    0x22055b9: call   1e7d760 <GameCore::Definition::Policy::SetName(char const*)@plt>
    0x22055be: mov    rax,QWORD PTR [rbx]
    0x22055c1: mov    esi,0x5
    0x22055c6: mov    rdi,rbx
    0x22055c9: call   QWORD PTR [rax+0xe8]
    0x22055cf: mov    rdi,r14
    0x22055d2: mov    rsi,rax
    0x22055d5: call   1e4c3c0 <GameCore::Definition::Policy::SetPolicyType(char const*)@plt>
    0x22055da: mov    rax,QWORD PTR [rbx]
    0x22055dd: mov    esi,0x6
    0x22055e2: mov    rdi,rbx
    0x22055e5: call   QWORD PTR [rax+0xd0]
    0x22055eb: cmp    eax,0x5
    0x22055ee: jne    22055f7
    0x22055f0: xor    esi,esi
    0x22055f2: mov    rdi,r14
    0x22055f5: jmp    220560e
    0x22055f7: mov    rax,QWORD PTR [rbx]
    0x22055fa: mov    esi,0x6
    0x22055ff: mov    rdi,rbx
    0x2205602: call   QWORD PTR [rax+0xe8]
    0x2205608: mov    rdi,r14
    0x220560b: mov    rsi,rax
    0x220560e: call   1f39af0 <GameCore::Definition::Policy::SetPrereqCivic(char const*)@plt>
    0x2205613: mov    rax,QWORD PTR [rbx]
    0x2205616: mov    esi,0x7
    0x220561b: mov    rdi,rbx
    0x220561e: call   QWORD PTR [rax+0xd0]
    0x2205624: cmp    eax,0x5
    0x2205627: jne    2205630
    0x2205629: xor    esi,esi
    0x220562b: mov    rdi,r14
    0x220562e: jmp    2205647
    0x2205630: mov    rax,QWORD PTR [rbx]
    0x2205633: mov    esi,0x7
    0x2205638: mov    rdi,rbx
    0x220563b: call   QWORD PTR [rax+0xe8]
    0x2205641: mov    rdi,r14
    0x2205644: mov    rsi,rax
    0x2205647: call   1e23cb0 <GameCore::Definition::Policy::SetPrereqTech(char const*)@plt>
    0x220564c: mov    rax,QWORD PTR [rbx]
    0x220564f: mov    esi,0x8
    0x2205654: mov    rdi,rbx
    0x2205657: call   QWORD PTR [rax+0xd0]
    0x220565d: cmp    eax,0x5
    0x2205660: jne    220567f
    0x2205662: mov    QWORD PTR [rsp+0x20],0x0
    0x220566b: lea    rbx,[rsp+0x18]
    0x2205670: lea    rsi,[rsp+0x20]
    0x2205675: mov    rdi,rbx
    0x2205678: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x220567d: jmp    22056a6
    0x220567f: mov    rax,QWORD PTR [rbx]
    0x2205682: mov    esi,0x8
    0x2205687: mov    rdi,rbx
    0x220568a: call   QWORD PTR [rax+0xf0]
    0x2205690: mov    BYTE PTR [rsp+0xf],al
    0x2205694: lea    rbx,[rsp+0x10]
    0x2205699: lea    rsi,[rsp+0xf]
    0x220569e: mov    rdi,rbx
    0x22056a1: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x22056a6: mov    rdi,r14
    0x22056a9: mov    rsi,rbx
    0x22056ac: call   1f54660 <GameCore::Definition::Policy::SetIsRequiresGovernmentUnlock(GameCore::Optional<bool> const&)@plt>
    0x22056b1: mov    rax,r14
    0x22056b4: add    rsp,0x28
    0x22056b8: pop    rbx
    0x22056b9: pop    r14
    0x22056bb: ret
    0x22056bc: mov    rbx,rax
    0x22056bf: mov    rdi,r14
    0x22056c2: call   1e79f60 <operator delete(void*)@plt>
    0x22056c7: mov    rdi,rbx
    0x22056ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22054c0";
}
// XP2 pending 0x22056d0
const char * GameCore::Definition::PolicyCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22056d0: lea    rax,[rip+0xc39749]        # 2e3ee20 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x9200>
    0x22056d7: ret
    */
    throw "TODO: reconstruct 0x22056d0";
}
// XP2 pending 0x22056e0
const char * GameCore::Definition::PolicyCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22056e0: lea    rax,[rip+0xc39757]        # 2e3ee3e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x921e>
    0x22056e7: ret
    */
    throw "TODO: reconstruct 0x22056e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPolicyModifiersPropertyBuilder
// XP2 pending 0x229a720
const char * GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229a720: lea    rax,[rip+0xbb7b70]        # 2e52297 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c677>
    0x229a727: ret
    */
    throw "TODO: reconstruct 0x229a720";
}
// XP2 pending 0x229a7d0
void GameCore::Definition::PolicyPolicyModifiersPropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    /* XP2 assembly
    0x229a7d0: jmp    1f82ef0 <GameCore::Definition::Policy::SetPolicyModifiers(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>&&)@plt>
    */
    throw "TODO: reconstruct 0x229a7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder
// XP2 pending 0x229aac0
const char * GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229aac0: lea    rax,[rip+0xbb785f]        # 2e52326 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c706>
    0x229aac7: ret
    */
    throw "TODO: reconstruct 0x229aac0";
}
// XP2 pending 0x229aad0
void GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229aad0: jmp    1fab9b0 <GameCore::Definition::Policy::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x229aad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder
// XP2 pending 0x229aaf0
const char * GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229aaf0: lea    rax,[rip+0xbb78bd]        # 2e523b4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c794>
    0x229aaf7: ret
    */
    throw "TODO: reconstruct 0x229aaf0";
}
// XP2 pending 0x229ab00
void GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229ab00: jmp    1fb28c0 <GameCore::Definition::Policy::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x229ab00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicySlotReferencePropertyBuilder
// XP2 pending 0x229ab20
const char * GameCore::Definition::PolicySlotReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229ab20: lea    rax,[rip+0xbb7925]        # 2e5244c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1c82c>
    0x229ab27: ret
    */
    throw "TODO: reconstruct 0x229ab20";
}
// XP2 pending 0x229ab30
void GameCore::Definition::PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x229ab30: jmp    1f96a00 <GameCore::Definition::Policy::SetSlotReference(GameCore::Definition::GovernmentSlot const*)@plt>
    */
    throw "TODO: reconstruct 0x229ab30";
}
#endif // XP2 scaffold
