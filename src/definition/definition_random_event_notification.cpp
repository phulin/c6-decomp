
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Notification
// XP2 pending 0x2245ee0
GameCore::Definition::RandomEvent_Notification::RandomEvent_Notification() {
    /* XP2 assembly
    0x2245ee0: push   r15
    0x2245ee2: push   r14
    0x2245ee4: push   r13
    0x2245ee6: push   r12
    0x2245ee8: push   rbx
    0x2245ee9: mov    rbx,rdi
    0x2245eec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245ef1: mov    rax,QWORD PTR [rip+0x18dbc10]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x2245ef8: add    rax,0x10
    0x2245efc: mov    QWORD PTR [rbx],rax
    0x2245eff: lea    rdi,[rbx+0x20]
    0x2245f03: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f08: lea    rdi,[rbx+0x28]
    0x2245f0c: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f11: lea    rdi,[rbx+0x30]
    0x2245f15: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245f1a: lea    r14,[rbx+0x38]
    0x2245f1e: mov    rdi,r14
    0x2245f21: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f26: lea    r15,[rbx+0x40]
    0x2245f2a: mov    rdi,r15
    0x2245f2d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f32: lea    r13,[rbx+0x48]
    0x2245f36: mov    rdi,r13
    0x2245f39: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f3e: lea    rdi,[rbx+0x50]
    0x2245f42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245f47: pop    rbx
    0x2245f48: pop    r12
    0x2245f4a: pop    r13
    0x2245f4c: pop    r14
    0x2245f4e: pop    r15
    0x2245f50: ret
    0x2245f51: mov    r12,rax
    0x2245f54: mov    rdi,r13
    0x2245f57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f5c: jmp    2245f61
    0x2245f5e: mov    r12,rax
    0x2245f61: mov    rdi,r15
    0x2245f64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f69: jmp    2245f6e
    0x2245f6b: mov    r12,rax
    0x2245f6e: mov    rdi,r14
    0x2245f71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245f76: jmp    2245f7b
    0x2245f78: mov    r12,rax
    0x2245f7b: mov    rdi,rbx
    0x2245f7e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245f83: mov    rdi,r12
    0x2245f86: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2245ee0";
}
// XP2 pending 0x227f720
GameCore::Definition::RandomEvent_Notification::~RandomEvent_Notification() {
    /* XP2 assembly
    0x227f720: push   rbx
    0x227f721: mov    rbx,rdi
    0x227f724: mov    rax,QWORD PTR [rip+0x18a23dd]        # 3b21b08 <vtable for GameCore::Definition::RandomEvent_Notification+0xface0>
    0x227f72b: add    rax,0x10
    0x227f72f: mov    QWORD PTR [rbx],rax
    0x227f732: lea    rdi,[rbx+0x50]
    0x227f736: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f73b: lea    rdi,[rbx+0x48]
    0x227f73f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f744: lea    rdi,[rbx+0x40]
    0x227f748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f74d: lea    rdi,[rbx+0x38]
    0x227f751: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f756: mov    rdi,rbx
    0x227f759: pop    rbx
    0x227f75a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f720";
}
// XP2 pending 0x227f760
GameCore::Definition::RandomEvent_Notification::~RandomEvent_Notification() {
    /* XP2 assembly
    0x227f760: push   rbx
    0x227f761: mov    rbx,rdi
    0x227f764: call   1fa6070 <GameCore::Definition::RandomEvent_Notification::~RandomEvent_Notification()@plt>
    0x227f769: mov    rdi,rbx
    0x227f76c: pop    rbx
    0x227f76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f760";
}
// XP2 pending 0x2245f90
void GameCore::Definition::RandomEvent_Notification::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245f90: mov    DWORD PTR [rdi+0x10],esi
    0x2245f93: ret
    */
    throw "TODO: reconstruct 0x2245f90";
}
// XP2 pending 0x22f9f40
void GameCore::Definition::RandomEvent_Notification::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f9f40: mov    DWORD PTR [rdi+0x14],esi
    0x22f9f43: ret
    */
    throw "TODO: reconstruct 0x22f9f40";
}
// XP2 pending 0x2245fa0
void GameCore::Definition::RandomEvent_Notification::SetCompilationRadius(const GameCore::Optional<int> & compilationRadius) {
    /* XP2 assembly
    0x2245fa0: add    rdi,0x20
    0x2245fa4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245fa0";
}
// XP2 pending 0x2245fb0
void GameCore::Definition::RandomEvent_Notification::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    /* XP2 assembly
    0x2245fb0: add    rdi,0x28
    0x2245fb4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245fb0";
}
// XP2 pending 0x2245fc0
void GameCore::Definition::RandomEvent_Notification::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    /* XP2 assembly
    0x2245fc0: add    rdi,0x30
    0x2245fc4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2245fc0";
}
// XP2 pending 0x22094d0
void GameCore::Definition::RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    /* XP2 assembly
    0x22094d0: push   r14
    0x22094d2: push   rbx
    0x22094d3: push   rax
    0x22094d4: mov    rbx,rsi
    0x22094d7: mov    r14,rdi
    0x22094da: lea    rdi,[r14+0x38]
    0x22094de: test   rbx,rbx
    0x22094e1: je     22094f5
    0x22094e3: mov    rsi,rbx
    0x22094e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22094eb: mov    rdi,rbx
    0x22094ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22094f3: jmp    22094fc
    0x22094f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22094fa: xor    eax,eax
    0x22094fc: mov    DWORD PTR [r14+0x18],eax
    0x2209500: add    rsp,0x8
    0x2209504: pop    rbx
    0x2209505: pop    r14
    0x2209507: ret
    */
    throw "TODO: reconstruct 0x22094d0";
}
// XP2 pending 0x2209510
void GameCore::Definition::RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2209510: push   r14
    0x2209512: push   rbx
    0x2209513: push   rax
    0x2209514: mov    rbx,rsi
    0x2209517: mov    r14,rdi
    0x220951a: lea    rdi,[r14+0x40]
    0x220951e: test   rbx,rbx
    0x2209521: je     2209535
    0x2209523: mov    rsi,rbx
    0x2209526: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220952b: mov    rdi,rbx
    0x220952e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2209533: jmp    220953c
    0x2209535: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220953a: xor    eax,eax
    0x220953c: mov    DWORD PTR [r14+0x1c],eax
    0x2209540: add    rsp,0x8
    0x2209544: pop    rbx
    0x2209545: pop    r14
    0x2209547: ret
    */
    throw "TODO: reconstruct 0x2209510";
}
// XP2 pending 0x2209550
void GameCore::Definition::RandomEvent_Notification::SetSummary(const char * summary) {
    /* XP2 assembly
    0x2209550: add    rdi,0x48
    0x2209554: test   rsi,rsi
    0x2209557: je     220955e
    0x2209559: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220955e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2209550";
}
// XP2 pending 0x2209570
void GameCore::Definition::RandomEvent_Notification::SetTitle(const char * title) {
    /* XP2 assembly
    0x2209570: add    rdi,0x50
    0x2209574: test   rsi,rsi
    0x2209577: je     220957e
    0x2209579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220957e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2209570";
}
// XP2 pending 0x231db10
void GameCore::Definition::RandomEvent_Notification::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231db10: ret
    */
    throw "TODO: reconstruct 0x231db10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_NotificationCollectionBuilder
// XP2 pending 0x2209590
GameCore::Definition::RandomEvent_Notification * GameCore::Definition::RandomEvent_NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2209590: push   r15
    0x2209592: push   r14
    0x2209594: push   rbx
    0x2209595: sub    rsp,0x10
    0x2209599: mov    rbx,rdi
    0x220959c: mov    edi,0x58
    0x22095a1: call   1e72570 <operator new(unsigned long)@plt>
    0x22095a6: mov    r14,rax
    0x22095a9: xorps  xmm0,xmm0
    0x22095ac: movaps XMMWORD PTR [r14+0x40],xmm0
    0x22095b1: movaps XMMWORD PTR [r14+0x30],xmm0
    0x22095b6: movaps XMMWORD PTR [r14+0x20],xmm0
    0x22095bb: movaps XMMWORD PTR [r14+0x10],xmm0
    0x22095c0: movaps XMMWORD PTR [r14],xmm0
    0x22095c4: mov    QWORD PTR [r14+0x50],0x0
    0x22095cc: mov    rdi,r14
    0x22095cf: call   1fb8010 <GameCore::Definition::RandomEvent_Notification::RandomEvent_Notification()@plt>
    0x22095d4: mov    rax,QWORD PTR [rbx]
    0x22095d7: xor    esi,esi
    0x22095d9: mov    rdi,rbx
    0x22095dc: call   QWORD PTR [rax+0xf8]
    0x22095e2: mov    rdi,r14
    0x22095e5: mov    esi,eax
    0x22095e7: call   1ef72e0 <GameCore::Definition::RandomEvent_Notification::SetDatabaseRowId(int)@plt>
    0x22095ec: mov    rax,QWORD PTR [rbx]
    0x22095ef: mov    esi,0x1
    0x22095f4: mov    rdi,rbx
    0x22095f7: call   QWORD PTR [rax+0xd0]
    0x22095fd: cmp    eax,0x5
    0x2209600: jne    220961c
    0x2209602: mov    QWORD PTR [rsp],0x0
    0x220960a: lea    r15,[rsp+0x8]
    0x220960f: mov    rsi,rsp
    0x2209612: mov    rdi,r15
    0x2209615: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x220961a: jmp    2209640
    0x220961c: mov    rax,QWORD PTR [rbx]
    0x220961f: mov    esi,0x1
    0x2209624: mov    rdi,rbx
    0x2209627: call   QWORD PTR [rax+0xf8]
    0x220962d: mov    DWORD PTR [rsp],eax
    0x2209630: lea    r15,[rsp+0x8]
    0x2209635: mov    rsi,rsp
    0x2209638: mov    rdi,r15
    0x220963b: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x2209640: mov    rdi,r14
    0x2209643: mov    rsi,r15
    0x2209646: call   1f548d0 <GameCore::Definition::RandomEvent_Notification::SetCompilationRadius(GameCore::Optional<int> const&)@plt>
    0x220964b: mov    rax,QWORD PTR [rbx]
    0x220964e: mov    esi,0x2
    0x2209653: mov    rdi,rbx
    0x2209656: call   QWORD PTR [rax+0xd0]
    0x220965c: cmp    eax,0x5
    0x220965f: jne    220967b
    0x2209661: mov    QWORD PTR [rsp],0x0
    0x2209669: lea    r15,[rsp+0x8]
    0x220966e: mov    rsi,rsp
    0x2209671: mov    rdi,r15
    0x2209674: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2209679: jmp    220969f
    0x220967b: mov    rax,QWORD PTR [rbx]
    0x220967e: mov    esi,0x2
    0x2209683: mov    rdi,rbx
    0x2209686: call   QWORD PTR [rax+0xf8]
    0x220968c: mov    DWORD PTR [rsp],eax
    0x220968f: lea    r15,[rsp+0x8]
    0x2209694: mov    rsi,rsp
    0x2209697: mov    rdi,r15
    0x220969a: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220969f: mov    rdi,r14
    0x22096a2: mov    rsi,r15
    0x22096a5: call   1e60c60 <GameCore::Definition::RandomEvent_Notification::SetMaxTurn(GameCore::Optional<int> const&)@plt>
    0x22096aa: mov    rax,QWORD PTR [rbx]
    0x22096ad: mov    esi,0x3
    0x22096b2: mov    rdi,rbx
    0x22096b5: call   QWORD PTR [rax+0xd0]
    0x22096bb: cmp    eax,0x5
    0x22096be: jne    22096da
    0x22096c0: mov    QWORD PTR [rsp],0x0
    0x22096c8: lea    r15,[rsp+0x8]
    0x22096cd: mov    rsi,rsp
    0x22096d0: mov    rdi,r15
    0x22096d3: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x22096d8: jmp    22096fe
    0x22096da: mov    rax,QWORD PTR [rbx]
    0x22096dd: mov    esi,0x3
    0x22096e2: mov    rdi,rbx
    0x22096e5: call   QWORD PTR [rax+0xf8]
    0x22096eb: mov    DWORD PTR [rsp],eax
    0x22096ee: lea    r15,[rsp+0x8]
    0x22096f3: mov    rsi,rsp
    0x22096f6: mov    rdi,r15
    0x22096f9: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x22096fe: mov    rdi,r14
    0x2209701: mov    rsi,r15
    0x2209704: call   1e60c50 <GameCore::Definition::RandomEvent_Notification::SetMinTurn(GameCore::Optional<int> const&)@plt>
    0x2209709: mov    rax,QWORD PTR [rbx]
    0x220970c: mov    esi,0x4
    0x2209711: mov    rdi,rbx
    0x2209714: call   QWORD PTR [rax+0xe8]
    0x220971a: mov    rdi,r14
    0x220971d: mov    rsi,rax
    0x2209720: call   1e2d5b0 <GameCore::Definition::RandomEvent_Notification::SetNotificationType(char const*)@plt>
    0x2209725: mov    rax,QWORD PTR [rbx]
    0x2209728: mov    esi,0x5
    0x220972d: mov    rdi,rbx
    0x2209730: call   QWORD PTR [rax+0xe8]
    0x2209736: mov    rdi,r14
    0x2209739: mov    rsi,rax
    0x220973c: call   1ea2940 <GameCore::Definition::RandomEvent_Notification::SetRandomEventType(char const*)@plt>
    0x2209741: mov    rax,QWORD PTR [rbx]
    0x2209744: mov    esi,0x6
    0x2209749: mov    rdi,rbx
    0x220974c: call   QWORD PTR [rax+0xe8]
    0x2209752: mov    rdi,r14
    0x2209755: mov    rsi,rax
    0x2209758: call   1eab980 <GameCore::Definition::RandomEvent_Notification::SetSummary(char const*)@plt>
    0x220975d: mov    rax,QWORD PTR [rbx]
    0x2209760: mov    esi,0x7
    0x2209765: mov    rdi,rbx
    0x2209768: call   QWORD PTR [rax+0xe8]
    0x220976e: mov    rdi,r14
    0x2209771: mov    rsi,rax
    0x2209774: call   1e21a20 <GameCore::Definition::RandomEvent_Notification::SetTitle(char const*)@plt>
    0x2209779: mov    rax,r14
    0x220977c: add    rsp,0x10
    0x2209780: pop    rbx
    0x2209781: pop    r14
    0x2209783: pop    r15
    0x2209785: ret
    0x2209786: mov    rbx,rax
    0x2209789: mov    rdi,r14
    0x220978c: call   1e79f60 <operator delete(void*)@plt>
    0x2209791: mov    rdi,rbx
    0x2209794: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2209590";
}
// XP2 pending 0x22097a0
const char * GameCore::Definition::RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x22097a0: lea    rax,[rip+0xc369db]        # 2e40182 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa562>
    0x22097a7: ret
    */
    throw "TODO: reconstruct 0x22097a0";
}
// XP2 pending 0x22097b0
const char * GameCore::Definition::RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x22097b0: lea    rax,[rip+0xc369fa]        # 2e401b1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa591>
    0x22097b7: ret
    */
    throw "TODO: reconstruct 0x22097b0";
}
#endif // XP2 scaffold
