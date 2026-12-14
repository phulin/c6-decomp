
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction
// XP2 pending 0x222b850
GameCore::Definition::DiplomaticAction::DiplomaticAction() {
    /* XP2 assembly
    0x222b850: push   rbp
    0x222b851: push   r15
    0x222b853: push   r14
    0x222b855: push   r13
    0x222b857: push   r12
    0x222b859: push   rbx
    0x222b85a: sub    rsp,0x28
    0x222b85e: mov    rbx,rdi
    0x222b861: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b866: mov    rax,QWORD PTR [rip+0x18ddb23]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x222b86d: add    rax,0x10
    0x222b871: mov    QWORD PTR [rbx],rax
    0x222b874: lea    r14,[rbx+0x38]
    0x222b878: mov    rdi,r14
    0x222b87b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b880: lea    rbp,[rbx+0x40]
    0x222b884: mov    rdi,rbp
    0x222b887: mov    QWORD PTR [rsp+0x20],r14
    0x222b88c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b891: lea    r15,[rbx+0x50]
    0x222b895: mov    rdi,r15
    0x222b898: mov    QWORD PTR [rsp+0x18],rbp
    0x222b89d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8a2: lea    r12,[rbx+0x60]
    0x222b8a6: mov    rdi,r12
    0x222b8a9: mov    QWORD PTR [rsp+0x10],r15
    0x222b8ae: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8b3: lea    rbp,[rbx+0x70]
    0x222b8b7: mov    rdi,rbp
    0x222b8ba: mov    QWORD PTR [rsp+0x8],r12
    0x222b8bf: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8c4: mov    r14,rbx
    0x222b8c7: sub    r14,0xffffffffffffff80
    0x222b8cb: mov    rdi,r14
    0x222b8ce: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8d3: lea    r15,[rbx+0x90]
    0x222b8da: mov    rdi,r15
    0x222b8dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8e2: lea    r12,[rbx+0xa0]
    0x222b8e9: mov    rdi,r12
    0x222b8ec: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8f1: lea    r13,[rbx+0xb0]
    0x222b8f8: mov    rdi,r13
    0x222b8fb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b900: lea    rdi,[rbx+0xc0]
    0x222b907: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b90c: add    rbx,0x100
    0x222b913: mov    rdi,rbx
    0x222b916: add    rsp,0x28
    0x222b91a: pop    rbx
    0x222b91b: pop    r12
    0x222b91d: pop    r13
    0x222b91f: pop    r14
    0x222b921: pop    r15
    0x222b923: pop    rbp
    0x222b924: jmp    1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222b929: mov    QWORD PTR [rsp],rax
    0x222b92d: mov    rdi,r13
    0x222b930: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b935: jmp    222b93b
    0x222b937: mov    QWORD PTR [rsp],rax
    0x222b93b: mov    rdi,r12
    0x222b93e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b943: jmp    222b949
    0x222b945: mov    QWORD PTR [rsp],rax
    0x222b949: mov    rdi,r15
    0x222b94c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b951: jmp    222b957
    0x222b953: mov    QWORD PTR [rsp],rax
    0x222b957: mov    rdi,r14
    0x222b95a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b95f: jmp    222b965
    0x222b961: mov    QWORD PTR [rsp],rax
    0x222b965: mov    rdi,rbp
    0x222b968: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b96d: mov    rdi,QWORD PTR [rsp+0x8]
    0x222b972: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b977: mov    rdi,QWORD PTR [rsp+0x10]
    0x222b97c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b981: mov    rdi,QWORD PTR [rsp+0x18]
    0x222b986: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b98b: mov    rdi,QWORD PTR [rsp+0x20]
    0x222b990: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b995: mov    rdi,rbx
    0x222b998: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b99d: mov    rdi,QWORD PTR [rsp]
    0x222b9a1: call   1f76d40 <_Unwind_Resume@plt>
    0x222b9a6: mov    QWORD PTR [rsp],rax
    0x222b9aa: jmp    222b96d
    0x222b9ac: mov    QWORD PTR [rsp],rax
    0x222b9b0: jmp    222b977
    0x222b9b2: mov    QWORD PTR [rsp],rax
    0x222b9b6: jmp    222b981
    0x222b9b8: mov    QWORD PTR [rsp],rax
    0x222b9bc: jmp    222b98b
    0x222b9be: mov    QWORD PTR [rsp],rax
    0x222b9c2: jmp    222b995
    */
    throw "TODO: reconstruct 0x222b850";
}
// XP2 pending 0x227a640
GameCore::Definition::DiplomaticAction::~DiplomaticAction() {
    /* XP2 assembly
    0x227a640: push   rbx
    0x227a641: mov    rbx,rdi
    0x227a644: mov    rax,QWORD PTR [rip+0x188ed45]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x227a64b: add    rax,0x10
    0x227a64f: mov    QWORD PTR [rbx],rax
    0x227a652: lea    rdi,[rbx+0x100]
    0x227a659: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x227a65e: lea    rdi,[rbx+0xc0]
    0x227a665: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a66a: lea    rdi,[rbx+0xb0]
    0x227a671: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a676: lea    rdi,[rbx+0xa0]
    0x227a67d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a682: lea    rdi,[rbx+0x90]
    0x227a689: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a68e: mov    rdi,rbx
    0x227a691: sub    rdi,0xffffffffffffff80
    0x227a695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a69a: lea    rdi,[rbx+0x70]
    0x227a69e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6a3: lea    rdi,[rbx+0x60]
    0x227a6a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6ac: lea    rdi,[rbx+0x50]
    0x227a6b0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6b5: lea    rdi,[rbx+0x40]
    0x227a6b9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6be: lea    rdi,[rbx+0x38]
    0x227a6c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a6c7: mov    rdi,rbx
    0x227a6ca: pop    rbx
    0x227a6cb: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a640";
}
// XP2 pending 0x227a6d0
GameCore::Definition::DiplomaticAction::~DiplomaticAction() {
    /* XP2 assembly
    0x227a6d0: push   rbx
    0x227a6d1: mov    rbx,rdi
    0x227a6d4: call   1ec0fb0 <GameCore::Definition::DiplomaticAction::~DiplomaticAction()@plt>
    0x227a6d9: mov    rdi,rbx
    0x227a6dc: pop    rbx
    0x227a6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a6d0";
}
// XP2 pending 0x2112ec0
int32 GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2112ec0: mov    eax,DWORD PTR [rdi+0x10]
    0x2112ec3: ret
    */
    throw "TODO: reconstruct 0x2112ec0";
}
// XP2 pending 0x222b9d0
void GameCore::Definition::DiplomaticAction::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222b9d0: mov    DWORD PTR [rdi+0x10],esi
    0x222b9d3: ret
    */
    throw "TODO: reconstruct 0x222b9d0";
}
// XP2 pending 0x22bdb90
void GameCore::Definition::DiplomaticAction::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bdb90: mov    DWORD PTR [rdi+0x14],esi
    0x22bdb93: ret
    */
    throw "TODO: reconstruct 0x22bdb90";
}
// XP2 pending 0x222b9e0
void GameCore::Definition::DiplomaticAction::SetIsAgreement(bool agreement) {
    /* XP2 assembly
    0x222b9e0: mov    eax,DWORD PTR [rdi+0xd0]
    0x222b9e6: and    eax,0xfffffffe
    0x222b9e9: or     eax,esi
    0x222b9eb: mov    DWORD PTR [rdi+0xd0],eax
    0x222b9f1: ret
    */
    throw "TODO: reconstruct 0x222b9e0";
}
// XP2 pending 0x222ba00
void GameCore::Definition::DiplomaticAction::SetCaptureWarmongerPercent(int32 captureWarmongerPercent) {
    /* XP2 assembly
    0x222ba00: mov    DWORD PTR [rdi+0x1c],esi
    0x222ba03: ret
    */
    throw "TODO: reconstruct 0x222ba00";
}
// XP2 pending 0x21f23a0
void GameCore::Definition::DiplomaticAction::SetCivilopediaKey(const char * civilopediaKey) {
    /* XP2 assembly
    0x21f23a0: push   r14
    0x21f23a2: push   rbx
    0x21f23a3: push   rax
    0x21f23a4: mov    rbx,rdi
    0x21f23a7: test   rsi,rsi
    0x21f23aa: je     21f23d6
    0x21f23ac: mov    r14,rsp
    0x21f23af: mov    rdi,r14
    0x21f23b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f23b7: add    rbx,0x40
    0x21f23bb: mov    rdi,rbx
    0x21f23be: mov    rsi,r14
    0x21f23c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f23c6: mov    rdi,rsp
    0x21f23c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f23ce: add    rsp,0x8
    0x21f23d2: pop    rbx
    0x21f23d3: pop    r14
    0x21f23d5: ret
    0x21f23d6: add    rbx,0x40
    0x21f23da: mov    rdi,rbx
    0x21f23dd: add    rsp,0x8
    0x21f23e1: pop    rbx
    0x21f23e2: pop    r14
    0x21f23e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f23e9: mov    rbx,rax
    0x21f23ec: mov    rdi,rsp
    0x21f23ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f23f4: mov    rdi,rbx
    0x21f23f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f23a0";
}
// XP2 pending 0x222ba10
void GameCore::Definition::DiplomaticAction::SetCost(int32 cost) {
    /* XP2 assembly
    0x222ba10: mov    DWORD PTR [rdi+0x20],esi
    0x222ba13: ret
    */
    throw "TODO: reconstruct 0x222ba10";
}
// XP2 pending 0x222ba20
void GameCore::Definition::DiplomaticAction::SetDenouncementTurnsRequired(int32 denouncementTurnsRequired) {
    /* XP2 assembly
    0x222ba20: mov    DWORD PTR [rdi+0x24],esi
    0x222ba23: ret
    */
    throw "TODO: reconstruct 0x222ba20";
}
// XP2 pending 0x21f2400
void GameCore::Definition::DiplomaticAction::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f2400: push   r14
    0x21f2402: push   rbx
    0x21f2403: push   rax
    0x21f2404: mov    rbx,rdi
    0x21f2407: test   rsi,rsi
    0x21f240a: je     21f2436
    0x21f240c: mov    r14,rsp
    0x21f240f: mov    rdi,r14
    0x21f2412: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2417: add    rbx,0x50
    0x21f241b: mov    rdi,rbx
    0x21f241e: mov    rsi,r14
    0x21f2421: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2426: mov    rdi,rsp
    0x21f2429: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f242e: add    rsp,0x8
    0x21f2432: pop    rbx
    0x21f2433: pop    r14
    0x21f2435: ret
    0x21f2436: add    rbx,0x50
    0x21f243a: mov    rdi,rbx
    0x21f243d: add    rsp,0x8
    0x21f2441: pop    rbx
    0x21f2442: pop    r14
    0x21f2444: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2449: mov    rbx,rax
    0x21f244c: mov    rdi,rsp
    0x21f244f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2454: mov    rdi,rbx
    0x21f2457: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2400";
}
// XP2 pending 0x206f030
const char * GameCore::Definition::DiplomaticAction::GetDiplomaticActionType() const {
    /* XP2 assembly
    0x206f030: add    rdi,0x38
    0x206f034: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x206f030";
}
// XP2 pending 0x21f2460
void GameCore::Definition::DiplomaticAction::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2460: push   r14
    0x21f2462: push   rbx
    0x21f2463: push   rax
    0x21f2464: mov    rbx,rsi
    0x21f2467: mov    r14,rdi
    0x21f246a: lea    rdi,[r14+0x38]
    0x21f246e: test   rbx,rbx
    0x21f2471: je     21f2485
    0x21f2473: mov    rsi,rbx
    0x21f2476: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f247b: mov    rdi,rbx
    0x21f247e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f2483: jmp    21f248c
    0x21f2485: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f248a: xor    eax,eax
    0x21f248c: mov    DWORD PTR [r14+0x18],eax
    0x21f2490: add    rsp,0x8
    0x21f2494: pop    rbx
    0x21f2495: pop    r14
    0x21f2497: ret
    */
    throw "TODO: reconstruct 0x21f2460";
}
// XP2 pending 0x222ba30
void GameCore::Definition::DiplomaticAction::SetDuration(int32 duration) {
    /* XP2 assembly
    0x222ba30: mov    DWORD PTR [rdi+0x28],esi
    0x222ba33: ret
    */
    throw "TODO: reconstruct 0x222ba30";
}
// XP2 pending 0x21f24a0
void GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic) {
    /* XP2 assembly
    0x21f24a0: push   r14
    0x21f24a2: push   rbx
    0x21f24a3: push   rax
    0x21f24a4: mov    rbx,rdi
    0x21f24a7: test   rsi,rsi
    0x21f24aa: je     21f24d6
    0x21f24ac: mov    r14,rsp
    0x21f24af: mov    rdi,r14
    0x21f24b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f24b7: add    rbx,0x60
    0x21f24bb: mov    rdi,rbx
    0x21f24be: mov    rsi,r14
    0x21f24c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f24c6: mov    rdi,rsp
    0x21f24c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f24ce: add    rsp,0x8
    0x21f24d2: pop    rbx
    0x21f24d3: pop    r14
    0x21f24d5: ret
    0x21f24d6: add    rbx,0x60
    0x21f24da: mov    rdi,rbx
    0x21f24dd: add    rsp,0x8
    0x21f24e1: pop    rbx
    0x21f24e2: pop    r14
    0x21f24e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f24e9: mov    rbx,rax
    0x21f24ec: mov    rdi,rsp
    0x21f24ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f24f4: mov    rdi,rbx
    0x21f24f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f24a0";
}
// XP2 pending 0x21f2500
void GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivic(const char * initiatorPrereqCivic) {
    /* XP2 assembly
    0x21f2500: push   r14
    0x21f2502: push   rbx
    0x21f2503: push   rax
    0x21f2504: mov    rbx,rdi
    0x21f2507: test   rsi,rsi
    0x21f250a: je     21f2536
    0x21f250c: mov    r14,rsp
    0x21f250f: mov    rdi,r14
    0x21f2512: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2517: add    rbx,0x70
    0x21f251b: mov    rdi,rbx
    0x21f251e: mov    rsi,r14
    0x21f2521: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2526: mov    rdi,rsp
    0x21f2529: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f252e: add    rsp,0x8
    0x21f2532: pop    rbx
    0x21f2533: pop    r14
    0x21f2535: ret
    0x21f2536: add    rbx,0x70
    0x21f253a: mov    rdi,rbx
    0x21f253d: add    rsp,0x8
    0x21f2541: pop    rbx
    0x21f2542: pop    r14
    0x21f2544: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2549: mov    rbx,rax
    0x21f254c: mov    rdi,rsp
    0x21f254f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2554: mov    rdi,rbx
    0x21f2557: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2500";
}
// XP2 pending 0x21f2560
void GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTech(const char * initiatorPrereqTech) {
    /* XP2 assembly
    0x21f2560: push   r14
    0x21f2562: push   rbx
    0x21f2563: push   rax
    0x21f2564: mov    rbx,rdi
    0x21f2567: test   rsi,rsi
    0x21f256a: je     21f2596
    0x21f256c: mov    r14,rsp
    0x21f256f: mov    rdi,r14
    0x21f2572: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2577: sub    rbx,0xffffffffffffff80
    0x21f257b: mov    rdi,rbx
    0x21f257e: mov    rsi,r14
    0x21f2581: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2586: mov    rdi,rsp
    0x21f2589: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f258e: add    rsp,0x8
    0x21f2592: pop    rbx
    0x21f2593: pop    r14
    0x21f2595: ret
    0x21f2596: sub    rbx,0xffffffffffffff80
    0x21f259a: mov    rdi,rbx
    0x21f259d: add    rsp,0x8
    0x21f25a1: pop    rbx
    0x21f25a2: pop    r14
    0x21f25a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f25a9: mov    rbx,rax
    0x21f25ac: mov    rdi,rsp
    0x21f25af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f25b4: mov    rdi,rbx
    0x21f25b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2560";
}
// XP2 pending 0x21f25c0
void GameCore::Definition::DiplomaticAction::SetName(const char * name) {
    /* XP2 assembly
    0x21f25c0: push   r14
    0x21f25c2: push   rbx
    0x21f25c3: push   rax
    0x21f25c4: mov    rbx,rdi
    0x21f25c7: test   rsi,rsi
    0x21f25ca: je     21f25f9
    0x21f25cc: mov    r14,rsp
    0x21f25cf: mov    rdi,r14
    0x21f25d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f25d7: add    rbx,0x90
    0x21f25de: mov    rdi,rbx
    0x21f25e1: mov    rsi,r14
    0x21f25e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f25e9: mov    rdi,rsp
    0x21f25ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f25f1: add    rsp,0x8
    0x21f25f5: pop    rbx
    0x21f25f6: pop    r14
    0x21f25f8: ret
    0x21f25f9: add    rbx,0x90
    0x21f2600: mov    rdi,rbx
    0x21f2603: add    rsp,0x8
    0x21f2607: pop    rbx
    0x21f2608: pop    r14
    0x21f260a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f260f: mov    rbx,rax
    0x21f2612: mov    rdi,rsp
    0x21f2615: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f261a: mov    rdi,rbx
    0x21f261d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f25c0";
}
// XP2 pending 0x222ba40
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact) {
    /* XP2 assembly
    0x222ba40: mov    eax,DWORD PTR [rdi+0xd0]
    0x222ba46: and    eax,0xfffffffd
    0x222ba49: lea    eax,[rax+rsi*2]
    0x222ba4c: mov    DWORD PTR [rdi+0xd0],eax
    0x222ba52: ret
    */
    throw "TODO: reconstruct 0x222ba40";
}
// XP2 pending 0x222ba60
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDelegation(bool noCurrentDelegation) {
    /* XP2 assembly
    0x222ba60: mov    eax,DWORD PTR [rdi+0xd0]
    0x222ba66: and    eax,0xfffffffb
    0x222ba69: lea    eax,[rax+rsi*4]
    0x222ba6c: mov    DWORD PTR [rdi+0xd0],eax
    0x222ba72: ret
    */
    throw "TODO: reconstruct 0x222ba60";
}
// XP2 pending 0x222ba80
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDenunciation(bool noCurrentDenunciation) {
    /* XP2 assembly
    0x222ba80: mov    eax,DWORD PTR [rdi+0xd0]
    0x222ba86: and    eax,0xfffffff7
    0x222ba89: lea    eax,[rax+rsi*8]
    0x222ba8c: mov    DWORD PTR [rdi+0xd0],eax
    0x222ba92: ret
    */
    throw "TODO: reconstruct 0x222ba80";
}
// XP2 pending 0x222baa0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDOF(bool noCurrentDOF) {
    /* XP2 assembly
    0x222baa0: mov    eax,DWORD PTR [rdi+0xd0]
    0x222baa6: shl    esi,0x4
    0x222baa9: and    eax,0xffffffef
    0x222baac: or     eax,esi
    0x222baae: mov    DWORD PTR [rdi+0xd0],eax
    0x222bab4: ret
    */
    throw "TODO: reconstruct 0x222baa0";
}
// XP2 pending 0x222bac0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentEmbassy(bool noCurrentEmbassy) {
    /* XP2 assembly
    0x222bac0: mov    eax,DWORD PTR [rdi+0xd0]
    0x222bac6: shl    esi,0x5
    0x222bac9: and    eax,0xffffffdf
    0x222bacc: or     eax,esi
    0x222bace: mov    DWORD PTR [rdi+0xd0],eax
    0x222bad4: ret
    */
    throw "TODO: reconstruct 0x222bac0";
}
// XP2 pending 0x222bae0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders) {
    /* XP2 assembly
    0x222bae0: mov    eax,DWORD PTR [rdi+0xd0]
    0x222bae6: shl    esi,0x6
    0x222bae9: and    eax,0xffffffbf
    0x222baec: or     eax,esi
    0x222baee: mov    DWORD PTR [rdi+0xd0],eax
    0x222baf4: ret
    */
    throw "TODO: reconstruct 0x222bae0";
}
// XP2 pending 0x222bb00
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement) {
    /* XP2 assembly
    0x222bb00: mov    eax,0xffffff7f
    0x222bb05: and    eax,DWORD PTR [rdi+0xd0]
    0x222bb0b: shl    esi,0x7
    0x222bb0e: or     eax,esi
    0x222bb10: mov    DWORD PTR [rdi+0xd0],eax
    0x222bb16: ret
    */
    throw "TODO: reconstruct 0x222bb00";
}
// XP2 pending 0x222bb20
void GameCore::Definition::DiplomaticAction::SetRazeWarmongerPercent(int32 razeWarmongerPercent) {
    /* XP2 assembly
    0x222bb20: mov    DWORD PTR [rdi+0x2c],esi
    0x222bb23: ret
    */
    throw "TODO: reconstruct 0x222bb20";
}
// XP2 pending 0x222bb30
void GameCore::Definition::DiplomaticAction::SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires) {
    /* XP2 assembly
    0x222bb30: mov    eax,0xfffffeff
    0x222bb35: and    eax,DWORD PTR [rdi+0xd0]
    0x222bb3b: shl    esi,0x8
    0x222bb3e: or     eax,esi
    0x222bb40: mov    DWORD PTR [rdi+0xd0],eax
    0x222bb46: ret
    */
    throw "TODO: reconstruct 0x222bb30";
}
// XP2 pending 0x222bb50
void GameCore::Definition::DiplomaticAction::SetIsRequiresAlliance(bool requiresAlliance) {
    /* XP2 assembly
    0x222bb50: mov    eax,0xfffffdff
    0x222bb55: and    eax,DWORD PTR [rdi+0xd0]
    0x222bb5b: shl    esi,0x9
    0x222bb5e: or     eax,esi
    0x222bb60: mov    DWORD PTR [rdi+0xd0],eax
    0x222bb66: ret
    */
    throw "TODO: reconstruct 0x222bb50";
}
// XP2 pending 0x222bb70
void GameCore::Definition::DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion) {
    /* XP2 assembly
    0x222bb70: mov    eax,0xfffffbff
    0x222bb75: and    eax,DWORD PTR [rdi+0xd0]
    0x222bb7b: shl    esi,0xa
    0x222bb7e: or     eax,esi
    0x222bb80: mov    DWORD PTR [rdi+0xd0],eax
    0x222bb86: ret
    */
    throw "TODO: reconstruct 0x222bb70";
}
// XP2 pending 0x222bb90
void GameCore::Definition::DiplomaticAction::SetIsRequiresCapitalPath(bool requiresCapitalPath) {
    /* XP2 assembly
    0x222bb90: mov    eax,0xfffff7ff
    0x222bb95: and    eax,DWORD PTR [rdi+0xd0]
    0x222bb9b: shl    esi,0xb
    0x222bb9e: or     eax,esi
    0x222bba0: mov    DWORD PTR [rdi+0xd0],eax
    0x222bba6: ret
    */
    throw "TODO: reconstruct 0x222bb90";
}
// XP2 pending 0x222bbb0
void GameCore::Definition::DiplomaticAction::SetIsRequiresConvertedCity(bool requiresConvertedCity) {
    /* XP2 assembly
    0x222bbb0: mov    eax,0xffffefff
    0x222bbb5: and    eax,DWORD PTR [rdi+0xd0]
    0x222bbbb: shl    esi,0xc
    0x222bbbe: or     eax,esi
    0x222bbc0: mov    DWORD PTR [rdi+0xd0],eax
    0x222bbc6: ret
    */
    throw "TODO: reconstruct 0x222bbb0";
}
// XP2 pending 0x222bbd0
void GameCore::Definition::DiplomaticAction::SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion) {
    /* XP2 assembly
    0x222bbd0: mov    eax,0xffffdfff
    0x222bbd5: and    eax,DWORD PTR [rdi+0xd0]
    0x222bbdb: shl    esi,0xd
    0x222bbde: or     eax,esi
    0x222bbe0: mov    DWORD PTR [rdi+0xd0],eax
    0x222bbe6: ret
    */
    throw "TODO: reconstruct 0x222bbd0";
}
// XP2 pending 0x222bbf0
void GameCore::Definition::DiplomaticAction::SetRequiresLeadXEras(int32 requiresLeadXEras) {
    /* XP2 assembly
    0x222bbf0: mov    DWORD PTR [rdi+0x30],esi
    0x222bbf3: ret
    */
    throw "TODO: reconstruct 0x222bbf0";
}
// XP2 pending 0x222bc00
void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedCity(bool requiresOccupiedCity) {
    /* XP2 assembly
    0x222bc00: mov    eax,0xffffbfff
    0x222bc05: and    eax,DWORD PTR [rdi+0xd0]
    0x222bc0b: shl    esi,0xe
    0x222bc0e: or     eax,esi
    0x222bc10: mov    DWORD PTR [rdi+0xd0],eax
    0x222bc16: ret
    */
    throw "TODO: reconstruct 0x222bc00";
}
// XP2 pending 0x222bc20
void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity) {
    /* XP2 assembly
    0x222bc20: mov    eax,0xffff7fff
    0x222bc25: and    eax,DWORD PTR [rdi+0xd0]
    0x222bc2b: shl    esi,0xf
    0x222bc2e: or     eax,esi
    0x222bc30: mov    DWORD PTR [rdi+0xd0],eax
    0x222bc36: ret
    */
    throw "TODO: reconstruct 0x222bc20";
}
// XP2 pending 0x222bc40
void GameCore::Definition::DiplomaticAction::SetIsRequiresTeamMembership(bool requiresTeamMembership) {
    /* XP2 assembly
    0x222bc40: mov    eax,0xfffeffff
    0x222bc45: and    eax,DWORD PTR [rdi+0xd0]
    0x222bc4b: shl    esi,0x10
    0x222bc4e: or     eax,esi
    0x222bc50: mov    DWORD PTR [rdi+0xd0],eax
    0x222bc56: ret
    */
    throw "TODO: reconstruct 0x222bc40";
}
// XP2 pending 0x222bc60
void GameCore::Definition::DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState) {
    /* XP2 assembly
    0x222bc60: mov    eax,0xfffdffff
    0x222bc65: and    eax,DWORD PTR [rdi+0xd0]
    0x222bc6b: shl    esi,0x11
    0x222bc6e: or     eax,esi
    0x222bc70: mov    DWORD PTR [rdi+0xd0],eax
    0x222bc76: ret
    */
    throw "TODO: reconstruct 0x222bc60";
}
// XP2 pending 0x21f2630
void GameCore::Definition::DiplomaticAction::SetTargetPrereqCivic(const char * targetPrereqCivic) {
    /* XP2 assembly
    0x21f2630: push   r14
    0x21f2632: push   rbx
    0x21f2633: push   rax
    0x21f2634: mov    rbx,rdi
    0x21f2637: test   rsi,rsi
    0x21f263a: je     21f2669
    0x21f263c: mov    r14,rsp
    0x21f263f: mov    rdi,r14
    0x21f2642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2647: add    rbx,0xa0
    0x21f264e: mov    rdi,rbx
    0x21f2651: mov    rsi,r14
    0x21f2654: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2659: mov    rdi,rsp
    0x21f265c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2661: add    rsp,0x8
    0x21f2665: pop    rbx
    0x21f2666: pop    r14
    0x21f2668: ret
    0x21f2669: add    rbx,0xa0
    0x21f2670: mov    rdi,rbx
    0x21f2673: add    rsp,0x8
    0x21f2677: pop    rbx
    0x21f2678: pop    r14
    0x21f267a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f267f: mov    rbx,rax
    0x21f2682: mov    rdi,rsp
    0x21f2685: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f268a: mov    rdi,rbx
    0x21f268d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2630";
}
// XP2 pending 0x21f26a0
void GameCore::Definition::DiplomaticAction::SetTargetPrereqTech(const char * targetPrereqTech) {
    /* XP2 assembly
    0x21f26a0: push   r14
    0x21f26a2: push   rbx
    0x21f26a3: push   rax
    0x21f26a4: mov    rbx,rdi
    0x21f26a7: test   rsi,rsi
    0x21f26aa: je     21f26d9
    0x21f26ac: mov    r14,rsp
    0x21f26af: mov    rdi,r14
    0x21f26b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f26b7: add    rbx,0xb0
    0x21f26be: mov    rdi,rbx
    0x21f26c1: mov    rsi,r14
    0x21f26c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f26c9: mov    rdi,rsp
    0x21f26cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f26d1: add    rsp,0x8
    0x21f26d5: pop    rbx
    0x21f26d6: pop    r14
    0x21f26d8: ret
    0x21f26d9: add    rbx,0xb0
    0x21f26e0: mov    rdi,rbx
    0x21f26e3: add    rsp,0x8
    0x21f26e7: pop    rbx
    0x21f26e8: pop    r14
    0x21f26ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f26ef: mov    rbx,rax
    0x21f26f2: mov    rdi,rsp
    0x21f26f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f26fa: mov    rdi,rbx
    0x21f26fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f26a0";
}
// XP2 pending 0x21f2710
void GameCore::Definition::DiplomaticAction::SetUIGroup(const char * uIGroup) {
    /* XP2 assembly
    0x21f2710: push   r14
    0x21f2712: push   rbx
    0x21f2713: push   rax
    0x21f2714: mov    rbx,rdi
    0x21f2717: test   rsi,rsi
    0x21f271a: je     21f2749
    0x21f271c: mov    r14,rsp
    0x21f271f: mov    rdi,r14
    0x21f2722: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2727: add    rbx,0xc0
    0x21f272e: mov    rdi,rbx
    0x21f2731: mov    rsi,r14
    0x21f2734: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2739: mov    rdi,rsp
    0x21f273c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2741: add    rsp,0x8
    0x21f2745: pop    rbx
    0x21f2746: pop    r14
    0x21f2748: ret
    0x21f2749: add    rbx,0xc0
    0x21f2750: mov    rdi,rbx
    0x21f2753: add    rsp,0x8
    0x21f2757: pop    rbx
    0x21f2758: pop    r14
    0x21f275a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f275f: mov    rbx,rax
    0x21f2762: mov    rdi,rsp
    0x21f2765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f276a: mov    rdi,rbx
    0x21f276d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2710";
}
// XP2 pending 0x222bc80
void GameCore::Definition::DiplomaticAction::SetWarmongerPercent(int32 warmongerPercent) {
    /* XP2 assembly
    0x222bc80: mov    DWORD PTR [rdi+0x34],esi
    0x222bc83: ret
    */
    throw "TODO: reconstruct 0x222bc80";
}
// XP2 pending 0x228bc10
void GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference) {
    /* XP2 assembly
    0x228bc10: mov    QWORD PTR [rdi+0xd8],rsi
    0x228bc17: ret
    */
    throw "TODO: reconstruct 0x228bc10";
}
// XP2 pending 0x228bc40
void GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference) {
    /* XP2 assembly
    0x228bc40: mov    QWORD PTR [rdi+0xe0],rsi
    0x228bc47: ret
    */
    throw "TODO: reconstruct 0x228bc40";
}
// XP2 pending 0x228bc70
void GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference) {
    /* XP2 assembly
    0x228bc70: mov    QWORD PTR [rdi+0xe8],rsi
    0x228bc77: ret
    */
    throw "TODO: reconstruct 0x228bc70";
}
// XP2 pending 0x228bca0
void GameCore::Definition::DiplomaticAction::SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference) {
    /* XP2 assembly
    0x228bca0: mov    QWORD PTR [rdi+0xf0],rsi
    0x228bca7: ret
    */
    throw "TODO: reconstruct 0x228bca0";
}
// XP2 pending 0x228bcd0
void GameCore::Definition::DiplomaticAction::SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference) {
    /* XP2 assembly
    0x228bcd0: mov    QWORD PTR [rdi+0xf8],rsi
    0x228bcd7: ret
    */
    throw "TODO: reconstruct 0x228bcd0";
}
// XP2 pending 0x2096f30
const GameCore::Definition::DiplomaticStateReferenceCollection & GameCore::Definition::DiplomaticAction::GetValidStates() const {
    /* XP2 assembly
    0x2096f30: lea    rax,[rdi+0x100]
    0x2096f37: ret
    */
    throw "TODO: reconstruct 0x2096f30";
}
// XP2 pending 0x228bfc0
void GameCore::Definition::DiplomaticAction::SetValidStates(GameCore::Definition::DiplomaticStateReferenceCollection && validStates) {
    /* XP2 assembly
    0x228bfc0: add    rdi,0x100
    0x228bfc7: jmp    1e2ca60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228bfc0";
}
// XP2 pending 0x231b7c0
void GameCore::Definition::DiplomaticAction::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b7c0: push   r14
    0x231b7c2: push   rbx
    0x231b7c3: push   rax
    0x231b7c4: mov    r14,rsi
    0x231b7c7: mov    rbx,rdi
    0x231b7ca: call   1e85fe0 <GameCore::Definition::DiplomaticAction::GetTypeName() const@plt>
    0x231b7cf: mov    rdi,rbx
    0x231b7d2: mov    rsi,r14
    0x231b7d5: mov    rdx,rax
    0x231b7d8: add    rsp,0x8
    0x231b7dc: pop    rbx
    0x231b7dd: pop    r14
    0x231b7df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionCollectionBuilder
// XP2 pending 0x21f2780
GameCore::Definition::DiplomaticAction * GameCore::Definition::DiplomaticActionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f2780: push   r14
    0x21f2782: push   rbx
    0x21f2783: push   rax
    0x21f2784: mov    rbx,rdi
    0x21f2787: mov    edi,0x118
    0x21f278c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f2791: mov    r14,rax
    0x21f2794: xor    esi,esi
    0x21f2796: mov    edx,0x118
    0x21f279b: mov    rdi,r14
    0x21f279e: call   1f59c70 <memset@plt>
    0x21f27a3: mov    rdi,r14
    0x21f27a6: call   1f28170 <GameCore::Definition::DiplomaticAction::DiplomaticAction()@plt>
    0x21f27ab: mov    rax,QWORD PTR [rbx]
    0x21f27ae: xor    esi,esi
    0x21f27b0: mov    rdi,rbx
    0x21f27b3: call   QWORD PTR [rax+0xf8]
    0x21f27b9: mov    rdi,r14
    0x21f27bc: mov    esi,eax
    0x21f27be: call   1ebbca0 <GameCore::Definition::DiplomaticAction::SetDatabaseRowId(int)@plt>
    0x21f27c3: mov    rax,QWORD PTR [rbx]
    0x21f27c6: mov    esi,0x1
    0x21f27cb: mov    rdi,rbx
    0x21f27ce: call   QWORD PTR [rax+0xf0]
    0x21f27d4: movzx  esi,al
    0x21f27d7: mov    rdi,r14
    0x21f27da: call   1ea9680 <GameCore::Definition::DiplomaticAction::SetIsAgreement(bool)@plt>
    0x21f27df: mov    rax,QWORD PTR [rbx]
    0x21f27e2: mov    esi,0x2
    0x21f27e7: mov    rdi,rbx
    0x21f27ea: call   QWORD PTR [rax+0xf8]
    0x21f27f0: mov    rdi,r14
    0x21f27f3: mov    esi,eax
    0x21f27f5: call   1f351b0 <GameCore::Definition::DiplomaticAction::SetCaptureWarmongerPercent(int)@plt>
    0x21f27fa: mov    rax,QWORD PTR [rbx]
    0x21f27fd: mov    esi,0x3
    0x21f2802: mov    rdi,rbx
    0x21f2805: call   QWORD PTR [rax+0xd0]
    0x21f280b: cmp    eax,0x5
    0x21f280e: jne    21f2817
    0x21f2810: xor    esi,esi
    0x21f2812: mov    rdi,r14
    0x21f2815: jmp    21f282e
    0x21f2817: mov    rax,QWORD PTR [rbx]
    0x21f281a: mov    esi,0x3
    0x21f281f: mov    rdi,rbx
    0x21f2822: call   QWORD PTR [rax+0xe8]
    0x21f2828: mov    rdi,r14
    0x21f282b: mov    rsi,rax
    0x21f282e: call   1f23a60 <GameCore::Definition::DiplomaticAction::SetCivilopediaKey(char const*)@plt>
    0x21f2833: mov    rax,QWORD PTR [rbx]
    0x21f2836: mov    esi,0x4
    0x21f283b: mov    rdi,rbx
    0x21f283e: call   QWORD PTR [rax+0xf8]
    0x21f2844: mov    rdi,r14
    0x21f2847: mov    esi,eax
    0x21f2849: call   1e4d990 <GameCore::Definition::DiplomaticAction::SetCost(int)@plt>
    0x21f284e: mov    rax,QWORD PTR [rbx]
    0x21f2851: mov    esi,0x5
    0x21f2856: mov    rdi,rbx
    0x21f2859: call   QWORD PTR [rax+0xf8]
    0x21f285f: mov    rdi,r14
    0x21f2862: mov    esi,eax
    0x21f2864: call   1e904e0 <GameCore::Definition::DiplomaticAction::SetDenouncementTurnsRequired(int)@plt>
    0x21f2869: mov    rax,QWORD PTR [rbx]
    0x21f286c: mov    esi,0x6
    0x21f2871: mov    rdi,rbx
    0x21f2874: call   QWORD PTR [rax+0xd0]
    0x21f287a: cmp    eax,0x5
    0x21f287d: jne    21f2886
    0x21f287f: xor    esi,esi
    0x21f2881: mov    rdi,r14
    0x21f2884: jmp    21f289d
    0x21f2886: mov    rax,QWORD PTR [rbx]
    0x21f2889: mov    esi,0x6
    0x21f288e: mov    rdi,rbx
    0x21f2891: call   QWORD PTR [rax+0xe8]
    0x21f2897: mov    rdi,r14
    0x21f289a: mov    rsi,rax
    0x21f289d: call   1faf760 <GameCore::Definition::DiplomaticAction::SetDescription(char const*)@plt>
    0x21f28a2: mov    rax,QWORD PTR [rbx]
    0x21f28a5: mov    esi,0x7
    0x21f28aa: mov    rdi,rbx
    0x21f28ad: call   QWORD PTR [rax+0xe8]
    0x21f28b3: mov    rdi,r14
    0x21f28b6: mov    rsi,rax
    0x21f28b9: call   1efa2f0 <GameCore::Definition::DiplomaticAction::SetDiplomaticActionType(char const*)@plt>
    0x21f28be: mov    rax,QWORD PTR [rbx]
    0x21f28c1: mov    esi,0x8
    0x21f28c6: mov    rdi,rbx
    0x21f28c9: call   QWORD PTR [rax+0xf8]
    0x21f28cf: mov    rdi,r14
    0x21f28d2: mov    esi,eax
    0x21f28d4: call   1e87690 <GameCore::Definition::DiplomaticAction::SetDuration(int)@plt>
    0x21f28d9: mov    rax,QWORD PTR [rbx]
    0x21f28dc: mov    esi,0x9
    0x21f28e1: mov    rdi,rbx
    0x21f28e4: call   QWORD PTR [rax+0xd0]
    0x21f28ea: cmp    eax,0x5
    0x21f28ed: jne    21f28f6
    0x21f28ef: xor    esi,esi
    0x21f28f1: mov    rdi,r14
    0x21f28f4: jmp    21f290d
    0x21f28f6: mov    rax,QWORD PTR [rbx]
    0x21f28f9: mov    esi,0x9
    0x21f28fe: mov    rdi,rbx
    0x21f2901: call   QWORD PTR [rax+0xe8]
    0x21f2907: mov    rdi,r14
    0x21f290a: mov    rsi,rax
    0x21f290d: call   1e6bc00 <GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivic(char const*)@plt>
    0x21f2912: mov    rax,QWORD PTR [rbx]
    0x21f2915: mov    esi,0xa
    0x21f291a: mov    rdi,rbx
    0x21f291d: call   QWORD PTR [rax+0xd0]
    0x21f2923: cmp    eax,0x5
    0x21f2926: jne    21f292f
    0x21f2928: xor    esi,esi
    0x21f292a: mov    rdi,r14
    0x21f292d: jmp    21f2946
    0x21f292f: mov    rax,QWORD PTR [rbx]
    0x21f2932: mov    esi,0xa
    0x21f2937: mov    rdi,rbx
    0x21f293a: call   QWORD PTR [rax+0xe8]
    0x21f2940: mov    rdi,r14
    0x21f2943: mov    rsi,rax
    0x21f2946: call   1fb26f0 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivic(char const*)@plt>
    0x21f294b: mov    rax,QWORD PTR [rbx]
    0x21f294e: mov    esi,0xb
    0x21f2953: mov    rdi,rbx
    0x21f2956: call   QWORD PTR [rax+0xd0]
    0x21f295c: cmp    eax,0x5
    0x21f295f: jne    21f2968
    0x21f2961: xor    esi,esi
    0x21f2963: mov    rdi,r14
    0x21f2966: jmp    21f297f
    0x21f2968: mov    rax,QWORD PTR [rbx]
    0x21f296b: mov    esi,0xb
    0x21f2970: mov    rdi,rbx
    0x21f2973: call   QWORD PTR [rax+0xe8]
    0x21f2979: mov    rdi,r14
    0x21f297c: mov    rsi,rax
    0x21f297f: call   1f4b260 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTech(char const*)@plt>
    0x21f2984: mov    rax,QWORD PTR [rbx]
    0x21f2987: mov    esi,0xc
    0x21f298c: mov    rdi,rbx
    0x21f298f: call   QWORD PTR [rax+0xd0]
    0x21f2995: cmp    eax,0x5
    0x21f2998: jne    21f29a1
    0x21f299a: xor    esi,esi
    0x21f299c: mov    rdi,r14
    0x21f299f: jmp    21f29b8
    0x21f29a1: mov    rax,QWORD PTR [rbx]
    0x21f29a4: mov    esi,0xc
    0x21f29a9: mov    rdi,rbx
    0x21f29ac: call   QWORD PTR [rax+0xe8]
    0x21f29b2: mov    rdi,r14
    0x21f29b5: mov    rsi,rax
    0x21f29b8: call   1e2e600 <GameCore::Definition::DiplomaticAction::SetName(char const*)@plt>
    0x21f29bd: mov    rax,QWORD PTR [rbx]
    0x21f29c0: mov    esi,0xd
    0x21f29c5: mov    rdi,rbx
    0x21f29c8: call   QWORD PTR [rax+0xf0]
    0x21f29ce: movzx  esi,al
    0x21f29d1: mov    rdi,r14
    0x21f29d4: call   1f75df0 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDefensivePact(bool)@plt>
    0x21f29d9: mov    rax,QWORD PTR [rbx]
    0x21f29dc: mov    esi,0xe
    0x21f29e1: mov    rdi,rbx
    0x21f29e4: call   QWORD PTR [rax+0xf0]
    0x21f29ea: movzx  esi,al
    0x21f29ed: mov    rdi,r14
    0x21f29f0: call   1eed150 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDelegation(bool)@plt>
    0x21f29f5: mov    rax,QWORD PTR [rbx]
    0x21f29f8: mov    esi,0xf
    0x21f29fd: mov    rdi,rbx
    0x21f2a00: call   QWORD PTR [rax+0xf0]
    0x21f2a06: movzx  esi,al
    0x21f2a09: mov    rdi,r14
    0x21f2a0c: call   1eea930 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDenunciation(bool)@plt>
    0x21f2a11: mov    rax,QWORD PTR [rbx]
    0x21f2a14: mov    esi,0x10
    0x21f2a19: mov    rdi,rbx
    0x21f2a1c: call   QWORD PTR [rax+0xf0]
    0x21f2a22: movzx  esi,al
    0x21f2a25: mov    rdi,r14
    0x21f2a28: call   1e00b40 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentDOF(bool)@plt>
    0x21f2a2d: mov    rax,QWORD PTR [rbx]
    0x21f2a30: mov    esi,0x11
    0x21f2a35: mov    rdi,rbx
    0x21f2a38: call   QWORD PTR [rax+0xf0]
    0x21f2a3e: movzx  esi,al
    0x21f2a41: mov    rdi,r14
    0x21f2a44: call   1fa46a0 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentEmbassy(bool)@plt>
    0x21f2a49: mov    rax,QWORD PTR [rbx]
    0x21f2a4c: mov    esi,0x12
    0x21f2a51: mov    rdi,rbx
    0x21f2a54: call   QWORD PTR [rax+0xf0]
    0x21f2a5a: movzx  esi,al
    0x21f2a5d: mov    rdi,r14
    0x21f2a60: call   1eaf990 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentOpenBorders(bool)@plt>
    0x21f2a65: mov    rax,QWORD PTR [rbx]
    0x21f2a68: mov    esi,0x13
    0x21f2a6d: mov    rdi,rbx
    0x21f2a70: call   QWORD PTR [rax+0xf0]
    0x21f2a76: movzx  esi,al
    0x21f2a79: mov    rdi,r14
    0x21f2a7c: call   1e99500 <GameCore::Definition::DiplomaticAction::SetIsNoCurrentResearchAgreement(bool)@plt>
    0x21f2a81: mov    rax,QWORD PTR [rbx]
    0x21f2a84: mov    esi,0x14
    0x21f2a89: mov    rdi,rbx
    0x21f2a8c: call   QWORD PTR [rax+0xf8]
    0x21f2a92: mov    rdi,r14
    0x21f2a95: mov    esi,eax
    0x21f2a97: call   1ef9c80 <GameCore::Definition::DiplomaticAction::SetRazeWarmongerPercent(int)@plt>
    0x21f2a9c: mov    rax,QWORD PTR [rbx]
    0x21f2a9f: mov    esi,0x15
    0x21f2aa4: mov    rdi,rbx
    0x21f2aa7: call   QWORD PTR [rax+0xf0]
    0x21f2aad: movzx  esi,al
    0x21f2ab0: mov    rdi,r14
    0x21f2ab3: call   1e8bf90 <GameCore::Definition::DiplomaticAction::SetIsRequiresAdjacentEmpires(bool)@plt>
    0x21f2ab8: mov    rax,QWORD PTR [rbx]
    0x21f2abb: mov    esi,0x16
    0x21f2ac0: mov    rdi,rbx
    0x21f2ac3: call   QWORD PTR [rax+0xf0]
    0x21f2ac9: movzx  esi,al
    0x21f2acc: mov    rdi,r14
    0x21f2acf: call   1e92ce0 <GameCore::Definition::DiplomaticAction::SetIsRequiresAlliance(bool)@plt>
    0x21f2ad4: mov    rax,QWORD PTR [rbx]
    0x21f2ad7: mov    esi,0x17
    0x21f2adc: mov    rdi,rbx
    0x21f2adf: call   QWORD PTR [rax+0xf0]
    0x21f2ae5: movzx  esi,al
    0x21f2ae8: mov    rdi,r14
    0x21f2aeb: call   1f704a0 <GameCore::Definition::DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool)@plt>
    0x21f2af0: mov    rax,QWORD PTR [rbx]
    0x21f2af3: mov    esi,0x18
    0x21f2af8: mov    rdi,rbx
    0x21f2afb: call   QWORD PTR [rax+0xf0]
    0x21f2b01: movzx  esi,al
    0x21f2b04: mov    rdi,r14
    0x21f2b07: call   1e83d00 <GameCore::Definition::DiplomaticAction::SetIsRequiresCapitalPath(bool)@plt>
    0x21f2b0c: mov    rax,QWORD PTR [rbx]
    0x21f2b0f: mov    esi,0x19
    0x21f2b14: mov    rdi,rbx
    0x21f2b17: call   QWORD PTR [rax+0xf0]
    0x21f2b1d: movzx  esi,al
    0x21f2b20: mov    rdi,r14
    0x21f2b23: call   1f554c0 <GameCore::Definition::DiplomaticAction::SetIsRequiresConvertedCity(bool)@plt>
    0x21f2b28: mov    rax,QWORD PTR [rbx]
    0x21f2b2b: mov    esi,0x1a
    0x21f2b30: mov    rdi,rbx
    0x21f2b33: call   QWORD PTR [rax+0xf0]
    0x21f2b39: movzx  esi,al
    0x21f2b3c: mov    rdi,r14
    0x21f2b3f: call   1fa7010 <GameCore::Definition::DiplomaticAction::SetIsRequiresEspionageIntrusion(bool)@plt>
    0x21f2b44: mov    rax,QWORD PTR [rbx]
    0x21f2b47: mov    esi,0x1b
    0x21f2b4c: mov    rdi,rbx
    0x21f2b4f: call   QWORD PTR [rax+0xf8]
    0x21f2b55: mov    rdi,r14
    0x21f2b58: mov    esi,eax
    0x21f2b5a: call   1f9dfe0 <GameCore::Definition::DiplomaticAction::SetRequiresLeadXEras(int)@plt>
    0x21f2b5f: mov    rax,QWORD PTR [rbx]
    0x21f2b62: mov    esi,0x1c
    0x21f2b67: mov    rdi,rbx
    0x21f2b6a: call   QWORD PTR [rax+0xf0]
    0x21f2b70: movzx  esi,al
    0x21f2b73: mov    rdi,r14
    0x21f2b76: call   1f1eb40 <GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedCity(bool)@plt>
    0x21f2b7b: mov    rax,QWORD PTR [rbx]
    0x21f2b7e: mov    esi,0x1d
    0x21f2b83: mov    rdi,rbx
    0x21f2b86: call   QWORD PTR [rax+0xf0]
    0x21f2b8c: movzx  esi,al
    0x21f2b8f: mov    rdi,r14
    0x21f2b92: call   1f0c060 <GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool)@plt>
    0x21f2b97: mov    rax,QWORD PTR [rbx]
    0x21f2b9a: mov    esi,0x1e
    0x21f2b9f: mov    rdi,rbx
    0x21f2ba2: call   QWORD PTR [rax+0xf0]
    0x21f2ba8: movzx  esi,al
    0x21f2bab: mov    rdi,r14
    0x21f2bae: call   1eb9660 <GameCore::Definition::DiplomaticAction::SetIsRequiresTeamMembership(bool)@plt>
    0x21f2bb3: mov    rax,QWORD PTR [rbx]
    0x21f2bb6: mov    esi,0x1f
    0x21f2bbb: mov    rdi,rbx
    0x21f2bbe: call   QWORD PTR [rax+0xf0]
    0x21f2bc4: movzx  esi,al
    0x21f2bc7: mov    rdi,r14
    0x21f2bca: call   1e52080 <GameCore::Definition::DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool)@plt>
    0x21f2bcf: mov    rax,QWORD PTR [rbx]
    0x21f2bd2: mov    esi,0x20
    0x21f2bd7: mov    rdi,rbx
    0x21f2bda: call   QWORD PTR [rax+0xd0]
    0x21f2be0: cmp    eax,0x5
    0x21f2be3: jne    21f2bec
    0x21f2be5: xor    esi,esi
    0x21f2be7: mov    rdi,r14
    0x21f2bea: jmp    21f2c03
    0x21f2bec: mov    rax,QWORD PTR [rbx]
    0x21f2bef: mov    esi,0x20
    0x21f2bf4: mov    rdi,rbx
    0x21f2bf7: call   QWORD PTR [rax+0xe8]
    0x21f2bfd: mov    rdi,r14
    0x21f2c00: mov    rsi,rax
    0x21f2c03: call   1f34cb0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqCivic(char const*)@plt>
    0x21f2c08: mov    rax,QWORD PTR [rbx]
    0x21f2c0b: mov    esi,0x21
    0x21f2c10: mov    rdi,rbx
    0x21f2c13: call   QWORD PTR [rax+0xd0]
    0x21f2c19: cmp    eax,0x5
    0x21f2c1c: jne    21f2c25
    0x21f2c1e: xor    esi,esi
    0x21f2c20: mov    rdi,r14
    0x21f2c23: jmp    21f2c3c
    0x21f2c25: mov    rax,QWORD PTR [rbx]
    0x21f2c28: mov    esi,0x21
    0x21f2c2d: mov    rdi,rbx
    0x21f2c30: call   QWORD PTR [rax+0xe8]
    0x21f2c36: mov    rdi,r14
    0x21f2c39: mov    rsi,rax
    0x21f2c3c: call   1f407b0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqTech(char const*)@plt>
    0x21f2c41: mov    rax,QWORD PTR [rbx]
    0x21f2c44: mov    esi,0x22
    0x21f2c49: mov    rdi,rbx
    0x21f2c4c: call   QWORD PTR [rax+0xd0]
    0x21f2c52: cmp    eax,0x5
    0x21f2c55: jne    21f2c5e
    0x21f2c57: xor    esi,esi
    0x21f2c59: mov    rdi,r14
    0x21f2c5c: jmp    21f2c75
    0x21f2c5e: mov    rax,QWORD PTR [rbx]
    0x21f2c61: mov    esi,0x22
    0x21f2c66: mov    rdi,rbx
    0x21f2c69: call   QWORD PTR [rax+0xe8]
    0x21f2c6f: mov    rdi,r14
    0x21f2c72: mov    rsi,rax
    0x21f2c75: call   1e14990 <GameCore::Definition::DiplomaticAction::SetUIGroup(char const*)@plt>
    0x21f2c7a: mov    rax,QWORD PTR [rbx]
    0x21f2c7d: mov    esi,0x23
    0x21f2c82: mov    rdi,rbx
    0x21f2c85: call   QWORD PTR [rax+0xf8]
    0x21f2c8b: mov    rdi,r14
    0x21f2c8e: mov    esi,eax
    0x21f2c90: call   1f90450 <GameCore::Definition::DiplomaticAction::SetWarmongerPercent(int)@plt>
    0x21f2c95: mov    rax,r14
    0x21f2c98: add    rsp,0x8
    0x21f2c9c: pop    rbx
    0x21f2c9d: pop    r14
    0x21f2c9f: ret
    0x21f2ca0: mov    rbx,rax
    0x21f2ca3: mov    rdi,r14
    0x21f2ca6: call   1e79f60 <operator delete(void*)@plt>
    0x21f2cab: mov    rdi,rbx
    0x21f2cae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f2780";
}
// XP2 pending 0x21f2cc0
const char * GameCore::Definition::DiplomaticActionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f2cc0: lea    rax,[rip+0xc46007]        # 2e38cce <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x30ae>
    0x21f2cc7: ret
    */
    throw "TODO: reconstruct 0x21f2cc0";
}
// XP2 pending 0x21f2cd0
const char * GameCore::Definition::DiplomaticActionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f2cd0: lea    rax,[rip+0xc4601e]        # 2e38cf5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x30d5>
    0x21f2cd7: ret
    */
    throw "TODO: reconstruct 0x21f2cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder
// XP2 pending 0x228bbd0
const char * GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bbd0: lea    rax,[rip+0xbbd059]        # 2e48c30 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13010>
    0x228bbd7: ret
    */
    throw "TODO: reconstruct 0x228bbd0";
}
// XP2 pending 0x228bc00
void GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference) {
    /* XP2 assembly
    0x228bc00: jmp    1f79090 <GameCore::Definition::DiplomaticAction::SetInitiatorObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x228bc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder
// XP2 pending 0x228bc20
const char * GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc20: lea    rax,[rip+0xbbd0ab]        # 2e48cd2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x130b2>
    0x228bc27: ret
    */
    throw "TODO: reconstruct 0x228bc20";
}
// XP2 pending 0x228bc30
void GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference) {
    /* XP2 assembly
    0x228bc30: jmp    1ef1cd0 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x228bc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder
// XP2 pending 0x228bc50
const char * GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc50: lea    rax,[rip+0xbbd11b]        # 2e48d72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13152>
    0x228bc57: ret
    */
    throw "TODO: reconstruct 0x228bc50";
}
// XP2 pending 0x228bc60
void GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference) {
    /* XP2 assembly
    0x228bc60: jmp    1f50e80 <GameCore::Definition::DiplomaticAction::SetInitiatorPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x228bc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder
// XP2 pending 0x228bc80
const char * GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bc80: lea    rax,[rip+0xbbd195]        # 2e48e1c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x131fc>
    0x228bc87: ret
    */
    throw "TODO: reconstruct 0x228bc80";
}
// XP2 pending 0x228bc90
void GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference) {
    /* XP2 assembly
    0x228bc90: jmp    1f36ad0 <GameCore::Definition::DiplomaticAction::SetTargetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x228bc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder
// XP2 pending 0x228bcb0
const char * GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bcb0: lea    rax,[rip+0xbbd202]        # 2e48eb9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13299>
    0x228bcb7: ret
    */
    throw "TODO: reconstruct 0x228bcb0";
}
// XP2 pending 0x228bcc0
void GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference) {
    /* XP2 assembly
    0x228bcc0: jmp    1ec3950 <GameCore::Definition::DiplomaticAction::SetTargetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x228bcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder
// XP2 pending 0x228bce0
const char * GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228bce0: lea    rax,[rip+0xbbd279]        # 2e48f60 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x13340>
    0x228bce7: ret
    */
    throw "TODO: reconstruct 0x228bce0";
}
// XP2 pending 0x228bd70
void GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates) {
    /* XP2 assembly
    0x228bd70: jmp    1e70670 <GameCore::Definition::DiplomaticAction::SetValidStates(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>&&)@plt>
    */
    throw "TODO: reconstruct 0x228bd70";
}
#endif // XP2 scaffold
