
#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2
// XP2 pending 0x222c580
GameCore::Definition::DiplomaticAction_XP2::DiplomaticAction_XP2() {
    /* XP2 assembly
    0x222c580: push   r15
    0x222c582: push   r14
    0x222c584: push   r12
    0x222c586: push   rbx
    0x222c587: push   rax
    0x222c588: mov    rbx,rdi
    0x222c58b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c590: mov    rax,QWORD PTR [rip+0x18ec2f9]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x222c597: add    rax,0x10
    0x222c59b: mov    QWORD PTR [rbx],rax
    0x222c59e: lea    r14,[rbx+0x38]
    0x222c5a2: mov    rdi,r14
    0x222c5a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c5aa: lea    r12,[rbx+0x40]
    0x222c5ae: mov    rdi,r12
    0x222c5b1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5b6: lea    rdi,[rbx+0x50]
    0x222c5ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5bf: add    rsp,0x8
    0x222c5c3: pop    rbx
    0x222c5c4: pop    r12
    0x222c5c6: pop    r14
    0x222c5c8: pop    r15
    0x222c5ca: ret
    0x222c5cb: mov    r15,rax
    0x222c5ce: mov    rdi,r12
    0x222c5d1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c5d6: jmp    222c5db
    0x222c5d8: mov    r15,rax
    0x222c5db: mov    rdi,r14
    0x222c5de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c5e3: jmp    222c5e8
    0x222c5e5: mov    r15,rax
    0x222c5e8: mov    rdi,rbx
    0x222c5eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c5f0: mov    rdi,r15
    0x222c5f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x222c580";
}
// XP2 pending 0x227a780
GameCore::Definition::DiplomaticAction_XP2::~DiplomaticAction_XP2() {
    /* XP2 assembly
    0x227a780: push   rbx
    0x227a781: mov    rbx,rdi
    0x227a784: mov    rax,QWORD PTR [rip+0x189e105]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x227a78b: add    rax,0x10
    0x227a78f: mov    QWORD PTR [rbx],rax
    0x227a792: lea    rdi,[rbx+0x50]
    0x227a796: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a79b: lea    rdi,[rbx+0x40]
    0x227a79f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a7a4: lea    rdi,[rbx+0x38]
    0x227a7a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a7ad: mov    rdi,rbx
    0x227a7b0: pop    rbx
    0x227a7b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227a780";
}
// XP2 pending 0x227a7c0
GameCore::Definition::DiplomaticAction_XP2::~DiplomaticAction_XP2() {
    /* XP2 assembly
    0x227a7c0: push   rbx
    0x227a7c1: mov    rbx,rdi
    0x227a7c4: call   1f0cd50 <GameCore::Definition::DiplomaticAction_XP2::~DiplomaticAction_XP2()@plt>
    0x227a7c9: mov    rdi,rbx
    0x227a7cc: pop    rbx
    0x227a7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227a7c0";
}
// XP2 pending 0x222c600
void GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x222c600: mov    DWORD PTR [rdi+0x10],esi
    0x222c603: ret
    */
    throw "TODO: reconstruct 0x222c600";
}
// XP2 pending 0x22bebc0
void GameCore::Definition::DiplomaticAction_XP2::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22bebc0: mov    DWORD PTR [rdi+0x14],esi
    0x22bebc3: ret
    */
    throw "TODO: reconstruct 0x22bebc0";
}
// XP2 pending 0x231b890
const char * GameCore::Definition::DiplomaticAction_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b890: add    rdi,0x38
    0x231b894: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231b890";
}
// XP2 pending 0x21f2fe0
void GameCore::Definition::DiplomaticAction_XP2::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2fe0: push   r14
    0x21f2fe2: push   rbx
    0x21f2fe3: push   rax
    0x21f2fe4: mov    rbx,rsi
    0x21f2fe7: mov    r14,rdi
    0x21f2fea: lea    rdi,[r14+0x38]
    0x21f2fee: test   rbx,rbx
    0x21f2ff1: je     21f3005
    0x21f2ff3: mov    rsi,rbx
    0x21f2ff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f2ffb: mov    rdi,rbx
    0x21f2ffe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3003: jmp    21f300c
    0x21f3005: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f300a: xor    eax,eax
    0x21f300c: mov    DWORD PTR [r14+0x18],eax
    0x21f3010: add    rsp,0x8
    0x21f3014: pop    rbx
    0x21f3015: pop    r14
    0x21f3017: ret
    */
    throw "TODO: reconstruct 0x21f2fe0";
}
// XP2 pending 0x222c610
void GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int32 favorCost) {
    /* XP2 assembly
    0x222c610: mov    DWORD PTR [rdi+0x24],esi
    0x222c613: ret
    */
    throw "TODO: reconstruct 0x222c610";
}
// XP2 pending 0x222c620
void GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int32 grievanceCost) {
    /* XP2 assembly
    0x222c620: mov    DWORD PTR [rdi+0x28],esi
    0x222c623: ret
    */
    throw "TODO: reconstruct 0x222c620";
}
// XP2 pending 0x222c630
void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int32 grievancesForRefusal) {
    /* XP2 assembly
    0x222c630: mov    DWORD PTR [rdi+0x2c],esi
    0x222c633: ret
    */
    throw "TODO: reconstruct 0x222c630";
}
// XP2 pending 0x222c640
void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int32 grievancesPerIncursion) {
    /* XP2 assembly
    0x222c640: mov    DWORD PTR [rdi+0x30],esi
    0x222c643: ret
    */
    throw "TODO: reconstruct 0x222c640";
}
// XP2 pending 0x21f3020
void GameCore::Definition::DiplomaticAction_XP2::SetPromiseType(const char * promiseType) {
    /* XP2 assembly
    0x21f3020: push   r15
    0x21f3022: push   r14
    0x21f3024: push   rbx
    0x21f3025: sub    rsp,0x10
    0x21f3029: mov    rbx,rsi
    0x21f302c: mov    r14,rdi
    0x21f302f: test   rbx,rbx
    0x21f3032: je     21f3064
    0x21f3034: lea    r15,[rsp+0x8]
    0x21f3039: mov    rdi,r15
    0x21f303c: mov    rsi,rbx
    0x21f303f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f3044: lea    rdi,[r14+0x40]
    0x21f3048: mov    rsi,r15
    0x21f304b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f3050: lea    rdi,[rsp+0x8]
    0x21f3055: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f305a: mov    rdi,rbx
    0x21f305d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3062: jmp    21f306f
    0x21f3064: lea    rdi,[r14+0x40]
    0x21f3068: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f306d: xor    eax,eax
    0x21f306f: mov    DWORD PTR [r14+0x1c],eax
    0x21f3073: add    rsp,0x10
    0x21f3077: pop    rbx
    0x21f3078: pop    r14
    0x21f307a: pop    r15
    0x21f307c: ret
    0x21f307d: mov    rbx,rax
    0x21f3080: lea    rdi,[rsp+0x8]
    0x21f3085: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f308a: mov    rdi,rbx
    0x21f308d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3020";
}
// XP2 pending 0x21f30a0
void GameCore::Definition::DiplomaticAction_XP2::SetRequiredPromise(const char * requiredPromise) {
    /* XP2 assembly
    0x21f30a0: push   r15
    0x21f30a2: push   r14
    0x21f30a4: push   rbx
    0x21f30a5: sub    rsp,0x10
    0x21f30a9: mov    rbx,rsi
    0x21f30ac: mov    r14,rdi
    0x21f30af: test   rbx,rbx
    0x21f30b2: je     21f30e4
    0x21f30b4: lea    r15,[rsp+0x8]
    0x21f30b9: mov    rdi,r15
    0x21f30bc: mov    rsi,rbx
    0x21f30bf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f30c4: lea    rdi,[r14+0x50]
    0x21f30c8: mov    rsi,r15
    0x21f30cb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f30d0: lea    rdi,[rsp+0x8]
    0x21f30d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f30da: mov    rdi,rbx
    0x21f30dd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f30e2: jmp    21f30ef
    0x21f30e4: lea    rdi,[r14+0x50]
    0x21f30e8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f30ed: xor    eax,eax
    0x21f30ef: mov    DWORD PTR [r14+0x20],eax
    0x21f30f3: add    rsp,0x10
    0x21f30f7: pop    rbx
    0x21f30f8: pop    r14
    0x21f30fa: pop    r15
    0x21f30fc: ret
    0x21f30fd: mov    rbx,rax
    0x21f3100: lea    rdi,[rsp+0x8]
    0x21f3105: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f310a: mov    rdi,rbx
    0x21f310d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f30a0";
}
// XP2 pending 0x231b860
void GameCore::Definition::DiplomaticAction_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b860: push   r14
    0x231b862: push   rbx
    0x231b863: push   rax
    0x231b864: mov    r14,rsi
    0x231b867: mov    rbx,rdi
    0x231b86a: call   1f3fcf0 <GameCore::Definition::DiplomaticAction_XP2::GetTypeName() const@plt>
    0x231b86f: mov    rdi,rbx
    0x231b872: mov    rsi,r14
    0x231b875: mov    rdx,rax
    0x231b878: add    rsp,0x8
    0x231b87c: pop    rbx
    0x231b87d: pop    r14
    0x231b87f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231b860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2CollectionBuilder
// XP2 pending 0x21f3120
GameCore::Definition::DiplomaticAction_XP2 * GameCore::Definition::DiplomaticAction_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f3120: push   r14
    0x21f3122: push   rbx
    0x21f3123: push   rax
    0x21f3124: mov    rbx,rdi
    0x21f3127: mov    edi,0x60
    0x21f312c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3131: mov    r14,rax
    0x21f3134: xorps  xmm0,xmm0
    0x21f3137: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f313c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f3141: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3146: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f314b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f3150: movaps XMMWORD PTR [r14],xmm0
    0x21f3154: mov    rdi,r14
    0x21f3157: call   1f341c0 <GameCore::Definition::DiplomaticAction_XP2::DiplomaticAction_XP2()@plt>
    0x21f315c: mov    rax,QWORD PTR [rbx]
    0x21f315f: xor    esi,esi
    0x21f3161: mov    rdi,rbx
    0x21f3164: call   QWORD PTR [rax+0xf8]
    0x21f316a: mov    rdi,r14
    0x21f316d: mov    esi,eax
    0x21f316f: call   1ead620 <GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int)@plt>
    0x21f3174: mov    rax,QWORD PTR [rbx]
    0x21f3177: mov    esi,0x1
    0x21f317c: mov    rdi,rbx
    0x21f317f: call   QWORD PTR [rax+0xe8]
    0x21f3185: mov    rdi,r14
    0x21f3188: mov    rsi,rax
    0x21f318b: call   1ea6410 <GameCore::Definition::DiplomaticAction_XP2::SetDiplomaticActionType(char const*)@plt>
    0x21f3190: mov    rax,QWORD PTR [rbx]
    0x21f3193: mov    esi,0x2
    0x21f3198: mov    rdi,rbx
    0x21f319b: call   QWORD PTR [rax+0xf8]
    0x21f31a1: mov    rdi,r14
    0x21f31a4: mov    esi,eax
    0x21f31a6: call   1f31e80 <GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int)@plt>
    0x21f31ab: mov    rax,QWORD PTR [rbx]
    0x21f31ae: mov    esi,0x3
    0x21f31b3: mov    rdi,rbx
    0x21f31b6: call   QWORD PTR [rax+0xf8]
    0x21f31bc: mov    rdi,r14
    0x21f31bf: mov    esi,eax
    0x21f31c1: call   1e0a880 <GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int)@plt>
    0x21f31c6: mov    rax,QWORD PTR [rbx]
    0x21f31c9: mov    esi,0x4
    0x21f31ce: mov    rdi,rbx
    0x21f31d1: call   QWORD PTR [rax+0xf8]
    0x21f31d7: mov    rdi,r14
    0x21f31da: mov    esi,eax
    0x21f31dc: call   1e7c700 <GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int)@plt>
    0x21f31e1: mov    rax,QWORD PTR [rbx]
    0x21f31e4: mov    esi,0x5
    0x21f31e9: mov    rdi,rbx
    0x21f31ec: call   QWORD PTR [rax+0xf8]
    0x21f31f2: mov    rdi,r14
    0x21f31f5: mov    esi,eax
    0x21f31f7: call   1ee60b0 <GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int)@plt>
    0x21f31fc: mov    rax,QWORD PTR [rbx]
    0x21f31ff: mov    esi,0x6
    0x21f3204: mov    rdi,rbx
    0x21f3207: call   QWORD PTR [rax+0xd0]
    0x21f320d: cmp    eax,0x5
    0x21f3210: jne    21f3219
    0x21f3212: xor    esi,esi
    0x21f3214: mov    rdi,r14
    0x21f3217: jmp    21f3230
    0x21f3219: mov    rax,QWORD PTR [rbx]
    0x21f321c: mov    esi,0x6
    0x21f3221: mov    rdi,rbx
    0x21f3224: call   QWORD PTR [rax+0xe8]
    0x21f322a: mov    rdi,r14
    0x21f322d: mov    rsi,rax
    0x21f3230: call   1e3e680 <GameCore::Definition::DiplomaticAction_XP2::SetPromiseType(char const*)@plt>
    0x21f3235: mov    rax,QWORD PTR [rbx]
    0x21f3238: mov    esi,0x7
    0x21f323d: mov    rdi,rbx
    0x21f3240: call   QWORD PTR [rax+0xd0]
    0x21f3246: cmp    eax,0x5
    0x21f3249: jne    21f3252
    0x21f324b: xor    esi,esi
    0x21f324d: mov    rdi,r14
    0x21f3250: jmp    21f3269
    0x21f3252: mov    rax,QWORD PTR [rbx]
    0x21f3255: mov    esi,0x7
    0x21f325a: mov    rdi,rbx
    0x21f325d: call   QWORD PTR [rax+0xe8]
    0x21f3263: mov    rdi,r14
    0x21f3266: mov    rsi,rax
    0x21f3269: call   1efe760 <GameCore::Definition::DiplomaticAction_XP2::SetRequiredPromise(char const*)@plt>
    0x21f326e: mov    rax,r14
    0x21f3271: add    rsp,0x8
    0x21f3275: pop    rbx
    0x21f3276: pop    r14
    0x21f3278: ret
    0x21f3279: mov    rbx,rax
    0x21f327c: mov    rdi,r14
    0x21f327f: call   1e79f60 <operator delete(void*)@plt>
    0x21f3284: mov    rdi,rbx
    0x21f3287: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f3120";
}
// XP2 pending 0x21f3290
const char * GameCore::Definition::DiplomaticAction_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3290: lea    rax,[rip+0xc45e53]        # 2e390ea <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x34ca>
    0x21f3297: ret
    */
    throw "TODO: reconstruct 0x21f3290";
}
// XP2 pending 0x21f32a0
const char * GameCore::Definition::DiplomaticAction_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f32a0: lea    rax,[rip+0xc45e6e]        # 2e39115 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x34f5>
    0x21f32a7: ret
    */
    throw "TODO: reconstruct 0x21f32a0";
}
#endif // XP2 scaffold
