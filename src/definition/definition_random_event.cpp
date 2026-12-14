
#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent
// XP2 pending 0x2245100
GameCore::Definition::RandomEvent::RandomEvent() {
    /* XP2 assembly
    0x2245100: push   rbp
    0x2245101: push   r15
    0x2245103: push   r14
    0x2245105: push   r13
    0x2245107: push   r12
    0x2245109: push   rbx
    0x224510a: sub    rsp,0x28
    0x224510e: mov    rbx,rdi
    0x2245111: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245116: mov    rax,QWORD PTR [rip+0x18cb9b3]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x224511d: add    rax,0x10
    0x2245121: mov    QWORD PTR [rbx],rax
    0x2245124: lea    r14,[rbx+0x50]
    0x2245128: mov    rdi,r14
    0x224512b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245130: lea    rbp,[rbx+0x58]
    0x2245134: mov    rdi,rbp
    0x2245137: mov    QWORD PTR [rsp+0x20],r14
    0x224513c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245141: lea    r15,[rbx+0x60]
    0x2245145: mov    rdi,r15
    0x2245148: mov    QWORD PTR [rsp+0x18],rbp
    0x224514d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245152: lea    r13,[rbx+0x68]
    0x2245156: mov    rdi,r13
    0x2245159: mov    QWORD PTR [rsp+0x10],r15
    0x224515e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2245163: lea    rbp,[rbx+0x78]
    0x2245167: mov    rdi,rbp
    0x224516a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224516f: lea    r14,[rbx+0x88]
    0x2245176: mov    rdi,r14
    0x2245179: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224517e: lea    r15,[rbx+0x98]
    0x2245185: mov    rdi,r15
    0x2245188: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224518d: lea    r12,[rbx+0xa8]
    0x2245194: mov    rdi,r12
    0x2245197: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224519c: lea    rdi,[rbx+0xb8]
    0x22451a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22451a8: lea    rdi,[rbx+0xd0]
    0x22451af: call   1f0b9d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionReferenceCollection()@plt>
    0x22451b4: lea    rdi,[rbx+0xe8]
    0x22451bb: call   1eafcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionReferenceCollection()@plt>
    0x22451c0: lea    rdi,[rbx+0x108]
    0x22451c7: call   1f9b7d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionReferenceCollection()@plt>
    0x22451cc: lea    rdi,[rbx+0x120]
    0x22451d3: call   1e4ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionReferenceCollection()@plt>
    0x22451d8: add    rbx,0x138
    0x22451df: mov    rdi,rbx
    0x22451e2: add    rsp,0x28
    0x22451e6: pop    rbx
    0x22451e7: pop    r12
    0x22451e9: pop    r13
    0x22451eb: pop    r14
    0x22451ed: pop    r15
    0x22451ef: pop    rbp
    0x22451f0: jmp    1e58120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionReferenceCollection()@plt>
    0x22451f5: mov    QWORD PTR [rsp+0x8],rax
    0x22451fa: mov    rdi,r12
    0x22451fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245202: jmp    2245209
    0x2245204: mov    QWORD PTR [rsp+0x8],rax
    0x2245209: mov    rdi,r15
    0x224520c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245211: jmp    2245218
    0x2245213: mov    QWORD PTR [rsp+0x8],rax
    0x2245218: mov    rdi,r14
    0x224521b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245220: jmp    2245227
    0x2245222: mov    QWORD PTR [rsp+0x8],rax
    0x2245227: mov    rdi,rbp
    0x224522a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224522f: jmp    2245236
    0x2245231: mov    QWORD PTR [rsp+0x8],rax
    0x2245236: mov    rdi,r13
    0x2245239: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224523e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2245243: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245248: mov    rdi,QWORD PTR [rsp+0x18]
    0x224524d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245252: mov    rdi,QWORD PTR [rsp+0x20]
    0x2245257: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224525c: mov    rdi,rbx
    0x224525f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245264: mov    rdi,QWORD PTR [rsp+0x8]
    0x2245269: call   1f76d40 <_Unwind_Resume@plt>
    0x224526e: mov    QWORD PTR [rsp+0x8],rax
    0x2245273: jmp    224523e
    0x2245275: mov    QWORD PTR [rsp+0x8],rax
    0x224527a: jmp    2245248
    0x224527c: mov    QWORD PTR [rsp+0x8],rax
    0x2245281: jmp    2245252
    0x2245283: mov    QWORD PTR [rsp+0x8],rax
    0x2245288: jmp    224525c
    */
    throw "TODO: reconstruct 0x2245100";
}
// XP2 pending 0x227f3c0
GameCore::Definition::RandomEvent::~RandomEvent() {
    /* XP2 assembly
    0x227f3c0: push   rbx
    0x227f3c1: mov    rbx,rdi
    0x227f3c4: mov    rax,QWORD PTR [rip+0x1891705]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x227f3cb: add    rax,0x10
    0x227f3cf: mov    QWORD PTR [rbx],rax
    0x227f3d2: lea    rdi,[rbx+0x138]
    0x227f3d9: call   1f8fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionReferenceCollection()@plt>
    0x227f3de: lea    rdi,[rbx+0x120]
    0x227f3e5: call   1f138a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionReferenceCollection()@plt>
    0x227f3ea: lea    rdi,[rbx+0x108]
    0x227f3f1: call   1f87b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionReferenceCollection()@plt>
    0x227f3f6: lea    rdi,[rbx+0xe8]
    0x227f3fd: call   1e114c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionReferenceCollection()@plt>
    0x227f402: lea    rdi,[rbx+0xd0]
    0x227f409: call   1e94610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionReferenceCollection()@plt>
    0x227f40e: lea    rdi,[rbx+0xb8]
    0x227f415: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f41a: lea    rdi,[rbx+0xa8]
    0x227f421: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f426: lea    rdi,[rbx+0x98]
    0x227f42d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f432: lea    rdi,[rbx+0x88]
    0x227f439: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f43e: lea    rdi,[rbx+0x78]
    0x227f442: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f447: lea    rdi,[rbx+0x68]
    0x227f44b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f450: lea    rdi,[rbx+0x60]
    0x227f454: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f459: lea    rdi,[rbx+0x58]
    0x227f45d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f462: lea    rdi,[rbx+0x50]
    0x227f466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f46b: mov    rdi,rbx
    0x227f46e: pop    rbx
    0x227f46f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227f3c0";
}
// XP2 pending 0x227f480
GameCore::Definition::RandomEvent::~RandomEvent() {
    /* XP2 assembly
    0x227f480: push   rbx
    0x227f481: mov    rbx,rdi
    0x227f484: call   1ebe710 <GameCore::Definition::RandomEvent::~RandomEvent()@plt>
    0x227f489: mov    rdi,rbx
    0x227f48c: pop    rbx
    0x227f48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227f480";
}
// XP2 pending 0x229c7f0
int32 GameCore::Definition::RandomEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c7f0: mov    eax,DWORD PTR [rdi+0x10]
    0x229c7f3: ret
    */
    throw "TODO: reconstruct 0x229c7f0";
}
// XP2 pending 0x2245290
void GameCore::Definition::RandomEvent::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2245290: mov    DWORD PTR [rdi+0x10],esi
    0x2245293: ret
    */
    throw "TODO: reconstruct 0x2245290";
}
// XP2 pending 0x22f8830
void GameCore::Definition::RandomEvent::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22f8830: mov    DWORD PTR [rdi+0x14],esi
    0x22f8833: ret
    */
    throw "TODO: reconstruct 0x22f8830";
}
// XP2 pending 0x22452a0
void GameCore::Definition::RandomEvent::SetIsAvoidTerritory(bool avoidTerritory) {
    /* XP2 assembly
    0x22452a0: mov    al,BYTE PTR [rdi+0xc8]
    0x22452a6: and    al,0xfe
    0x22452a8: or     al,sil
    0x22452ab: mov    BYTE PTR [rdi+0xc8],al
    0x22452b1: ret
    */
    throw "TODO: reconstruct 0x22452a0";
}
// XP2 pending 0x22452c0
void GameCore::Definition::RandomEvent::SetChanceIncreasePerDegree(int32 chanceIncreasePerDegree) {
    /* XP2 assembly
    0x22452c0: mov    DWORD PTR [rdi+0x20],esi
    0x22452c3: ret
    */
    throw "TODO: reconstruct 0x22452c0";
}
// XP2 pending 0x22452d0
void GameCore::Definition::RandomEvent::SetClimateChangePoints(int32 climateChangePoints) {
    /* XP2 assembly
    0x22452d0: mov    DWORD PTR [rdi+0x24],esi
    0x22452d3: ret
    */
    throw "TODO: reconstruct 0x22452d0";
}
// XP2 pending 0x2208520
void GameCore::Definition::RandomEvent::SetDescription(const char * description) {
    /* XP2 assembly
    0x2208520: add    rdi,0x50
    0x2208524: test   rsi,rsi
    0x2208527: je     220852e
    0x2208529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220852e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2208520";
}
// XP2 pending 0x22452e0
void GameCore::Definition::RandomEvent::SetDuration(int32 duration) {
    /* XP2 assembly
    0x22452e0: mov    DWORD PTR [rdi+0x28],esi
    0x22452e3: ret
    */
    throw "TODO: reconstruct 0x22452e0";
}
// XP2 pending 0x2208540
void GameCore::Definition::RandomEvent::SetEffectOperatorType(const char * effectOperatorType) {
    /* XP2 assembly
    0x2208540: push   r15
    0x2208542: push   r14
    0x2208544: push   rbx
    0x2208545: sub    rsp,0x10
    0x2208549: mov    rbx,rsi
    0x220854c: mov    r14,rdi
    0x220854f: test   rbx,rbx
    0x2208552: je     2208584
    0x2208554: lea    r15,[rsp+0x8]
    0x2208559: mov    rdi,r15
    0x220855c: mov    rsi,rbx
    0x220855f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208564: lea    rdi,[r14+0x68]
    0x2208568: mov    rsi,r15
    0x220856b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208570: lea    rdi,[rsp+0x8]
    0x2208575: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220857a: mov    rdi,rbx
    0x220857d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208582: jmp    220858f
    0x2208584: lea    rdi,[r14+0x68]
    0x2208588: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220858d: xor    eax,eax
    0x220858f: mov    DWORD PTR [r14+0x1c],eax
    0x2208593: add    rsp,0x10
    0x2208597: pop    rbx
    0x2208598: pop    r14
    0x220859a: pop    r15
    0x220859c: ret
    0x220859d: mov    rbx,rax
    0x22085a0: lea    rdi,[rsp+0x8]
    0x22085a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22085aa: mov    rdi,rbx
    0x22085ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208540";
}
// XP2 pending 0x22085c0
void GameCore::Definition::RandomEvent::SetEffectString(const char * effectString) {
    /* XP2 assembly
    0x22085c0: push   r14
    0x22085c2: push   rbx
    0x22085c3: push   rax
    0x22085c4: mov    rbx,rdi
    0x22085c7: test   rsi,rsi
    0x22085ca: je     22085f6
    0x22085cc: mov    r14,rsp
    0x22085cf: mov    rdi,r14
    0x22085d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22085d7: add    rbx,0x78
    0x22085db: mov    rdi,rbx
    0x22085de: mov    rsi,r14
    0x22085e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22085e6: mov    rdi,rsp
    0x22085e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22085ee: add    rsp,0x8
    0x22085f2: pop    rbx
    0x22085f3: pop    r14
    0x22085f5: ret
    0x22085f6: add    rbx,0x78
    0x22085fa: mov    rdi,rbx
    0x22085fd: add    rsp,0x8
    0x2208601: pop    rbx
    0x2208602: pop    r14
    0x2208604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2208609: mov    rbx,rax
    0x220860c: mov    rdi,rsp
    0x220860f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208614: mov    rdi,rbx
    0x2208617: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x22085c0";
}
// XP2 pending 0x22452f0
void GameCore::Definition::RandomEvent::SetFertilityRemovalChance(int32 fertilityRemovalChance) {
    /* XP2 assembly
    0x22452f0: mov    DWORD PTR [rdi+0x2c],esi
    0x22452f3: ret
    */
    throw "TODO: reconstruct 0x22452f0";
}
// XP2 pending 0x2245300
void GameCore::Definition::RandomEvent::SetIsGlobal(bool global) {
    /* XP2 assembly
    0x2245300: mov    al,BYTE PTR [rdi+0xc8]
    0x2245306: add    sil,sil
    0x2245309: and    al,0xfd
    0x224530b: or     al,sil
    0x224530e: mov    BYTE PTR [rdi+0xc8],al
    0x2245314: ret
    */
    throw "TODO: reconstruct 0x2245300";
}
// XP2 pending 0x2245320
void GameCore::Definition::RandomEvent::SetIsHaltsFloodFertility(bool haltsFloodFertility) {
    /* XP2 assembly
    0x2245320: mov    al,BYTE PTR [rdi+0xc8]
    0x2245326: shl    sil,0x2
    0x224532a: and    al,0xfb
    0x224532c: or     al,sil
    0x224532f: mov    BYTE PTR [rdi+0xc8],al
    0x2245335: ret
    */
    throw "TODO: reconstruct 0x2245320";
}
// XP2 pending 0x2245340
void GameCore::Definition::RandomEvent::SetIsHaltsStormFertility(bool haltsStormFertility) {
    /* XP2 assembly
    0x2245340: mov    al,BYTE PTR [rdi+0xc8]
    0x2245346: shl    sil,0x3
    0x224534a: and    al,0xf7
    0x224534c: or     al,sil
    0x224534f: mov    BYTE PTR [rdi+0xc8],al
    0x2245355: ret
    */
    throw "TODO: reconstruct 0x2245340";
}
// XP2 pending 0x2245360
void GameCore::Definition::RandomEvent::SetHexes(int32 hexes) {
    /* XP2 assembly
    0x2245360: mov    DWORD PTR [rdi+0x30],esi
    0x2245363: ret
    */
    throw "TODO: reconstruct 0x2245360";
}
// XP2 pending 0x2245370
void GameCore::Definition::RandomEvent::SetIceLoss(int32 iceLoss) {
    /* XP2 assembly
    0x2245370: mov    DWORD PTR [rdi+0x34],esi
    0x2245373: ret
    */
    throw "TODO: reconstruct 0x2245370";
}
// XP2 pending 0x2208620
void GameCore::Definition::RandomEvent::SetIconLarge(const char * iconLarge) {
    /* XP2 assembly
    0x2208620: push   r14
    0x2208622: push   rbx
    0x2208623: push   rax
    0x2208624: mov    rbx,rdi
    0x2208627: test   rsi,rsi
    0x220862a: je     2208659
    0x220862c: mov    r14,rsp
    0x220862f: mov    rdi,r14
    0x2208632: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208637: add    rbx,0x88
    0x220863e: mov    rdi,rbx
    0x2208641: mov    rsi,r14
    0x2208644: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208649: mov    rdi,rsp
    0x220864c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208651: add    rsp,0x8
    0x2208655: pop    rbx
    0x2208656: pop    r14
    0x2208658: ret
    0x2208659: add    rbx,0x88
    0x2208660: mov    rdi,rbx
    0x2208663: add    rsp,0x8
    0x2208667: pop    rbx
    0x2208668: pop    r14
    0x220866a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220866f: mov    rbx,rax
    0x2208672: mov    rdi,rsp
    0x2208675: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220867a: mov    rdi,rbx
    0x220867d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208620";
}
// XP2 pending 0x2208690
void GameCore::Definition::RandomEvent::SetIconSmall(const char * iconSmall) {
    /* XP2 assembly
    0x2208690: push   r14
    0x2208692: push   rbx
    0x2208693: push   rax
    0x2208694: mov    rbx,rdi
    0x2208697: test   rsi,rsi
    0x220869a: je     22086c9
    0x220869c: mov    r14,rsp
    0x220869f: mov    rdi,r14
    0x22086a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22086a7: add    rbx,0x98
    0x22086ae: mov    rdi,rbx
    0x22086b1: mov    rsi,r14
    0x22086b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22086b9: mov    rdi,rsp
    0x22086bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22086c1: add    rsp,0x8
    0x22086c5: pop    rbx
    0x22086c6: pop    r14
    0x22086c8: ret
    0x22086c9: add    rbx,0x98
    0x22086d0: mov    rdi,rbx
    0x22086d3: add    rsp,0x8
    0x22086d7: pop    rbx
    0x22086d8: pop    r14
    0x22086da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22086df: mov    rbx,rax
    0x22086e2: mov    rdi,rsp
    0x22086e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22086ea: mov    rdi,rbx
    0x22086ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208690";
}
// XP2 pending 0x2208700
void GameCore::Definition::RandomEvent::SetLongDescription(const char * longDescription) {
    /* XP2 assembly
    0x2208700: push   r14
    0x2208702: push   rbx
    0x2208703: push   rax
    0x2208704: mov    rbx,rdi
    0x2208707: test   rsi,rsi
    0x220870a: je     2208739
    0x220870c: mov    r14,rsp
    0x220870f: mov    rdi,r14
    0x2208712: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208717: add    rbx,0xa8
    0x220871e: mov    rdi,rbx
    0x2208721: mov    rsi,r14
    0x2208724: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208729: mov    rdi,rsp
    0x220872c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208731: add    rsp,0x8
    0x2208735: pop    rbx
    0x2208736: pop    r14
    0x2208738: ret
    0x2208739: add    rbx,0xa8
    0x2208740: mov    rdi,rbx
    0x2208743: add    rsp,0x8
    0x2208747: pop    rbx
    0x2208748: pop    r14
    0x220874a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220874f: mov    rbx,rax
    0x2208752: mov    rdi,rsp
    0x2208755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220875a: mov    rdi,rbx
    0x220875d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208700";
}
// XP2 pending 0x2245380
void GameCore::Definition::RandomEvent::SetMinTurnAtRisk(int32 minTurnAtRisk) {
    /* XP2 assembly
    0x2245380: mov    DWORD PTR [rdi+0x38],esi
    0x2245383: ret
    */
    throw "TODO: reconstruct 0x2245380";
}
// XP2 pending 0x2245390
void GameCore::Definition::RandomEvent::SetMitigatedYieldReduction(int32 mitigatedYieldReduction) {
    /* XP2 assembly
    0x2245390: mov    DWORD PTR [rdi+0x3c],esi
    0x2245393: ret
    */
    throw "TODO: reconstruct 0x2245390";
}
// XP2 pending 0x22453a0
void GameCore::Definition::RandomEvent::SetMovement(int32 movement) {
    /* XP2 assembly
    0x22453a0: mov    DWORD PTR [rdi+0x40],esi
    0x22453a3: ret
    */
    throw "TODO: reconstruct 0x22453a0";
}
// XP2 pending 0x2208770
void GameCore::Definition::RandomEvent::SetName(const char * name) {
    /* XP2 assembly
    0x2208770: add    rdi,0x58
    0x2208774: test   rsi,rsi
    0x2208777: je     220877e
    0x2208779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220877e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2208770";
}
// XP2 pending 0x2208790
void GameCore::Definition::RandomEvent::SetNaturalWonder(const char * naturalWonder) {
    /* XP2 assembly
    0x2208790: push   r14
    0x2208792: push   rbx
    0x2208793: push   rax
    0x2208794: mov    rbx,rdi
    0x2208797: test   rsi,rsi
    0x220879a: je     22087c9
    0x220879c: mov    r14,rsp
    0x220879f: mov    rdi,r14
    0x22087a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22087a7: add    rbx,0xb8
    0x22087ae: mov    rdi,rbx
    0x22087b1: mov    rsi,r14
    0x22087b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22087b9: mov    rdi,rsp
    0x22087bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22087c1: add    rsp,0x8
    0x22087c5: pop    rbx
    0x22087c6: pop    r14
    0x22087c8: ret
    0x22087c9: add    rbx,0xb8
    0x22087d0: mov    rdi,rbx
    0x22087d3: add    rsp,0x8
    0x22087d7: pop    rbx
    0x22087d8: pop    r14
    0x22087da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22087df: mov    rbx,rax
    0x22087e2: mov    rdi,rsp
    0x22087e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22087ea: mov    rdi,rbx
    0x22087ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208790";
}
// XP2 pending 0x2208800
void GameCore::Definition::RandomEvent::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2208800: push   r14
    0x2208802: push   rbx
    0x2208803: push   rax
    0x2208804: mov    rbx,rsi
    0x2208807: mov    r14,rdi
    0x220880a: lea    rdi,[r14+0x60]
    0x220880e: test   rbx,rbx
    0x2208811: je     2208825
    0x2208813: mov    rsi,rbx
    0x2208816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220881b: mov    rdi,rbx
    0x220881e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208823: jmp    220882c
    0x2208825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220882a: xor    eax,eax
    0x220882c: mov    DWORD PTR [r14+0x18],eax
    0x2208830: add    rsp,0x8
    0x2208834: pop    rbx
    0x2208835: pop    r14
    0x2208837: ret
    */
    throw "TODO: reconstruct 0x2208800";
}
// XP2 pending 0x22453b0
void GameCore::Definition::RandomEvent::SetSeverity(int32 severity) {
    /* XP2 assembly
    0x22453b0: mov    DWORD PTR [rdi+0x44],esi
    0x22453b3: ret
    */
    throw "TODO: reconstruct 0x22453b0";
}
// XP2 pending 0x22453c0
void GameCore::Definition::RandomEvent::SetSpacing(int32 spacing) {
    /* XP2 assembly
    0x22453c0: mov    DWORD PTR [rdi+0x48],esi
    0x22453c3: ret
    */
    throw "TODO: reconstruct 0x22453c0";
}
// XP2 pending 0x22453d0
void GameCore::Definition::RandomEvent::SetIsTargetCities(bool targetCities) {
    /* XP2 assembly
    0x22453d0: mov    al,BYTE PTR [rdi+0xc8]
    0x22453d6: shl    sil,0x4
    0x22453da: and    al,0xef
    0x22453dc: or     al,sil
    0x22453df: mov    BYTE PTR [rdi+0xc8],al
    0x22453e5: ret
    */
    throw "TODO: reconstruct 0x22453d0";
}
// XP2 pending 0x22453f0
void GameCore::Definition::RandomEvent::SetIsUnitTriggered(bool unitTriggered) {
    /* XP2 assembly
    0x22453f0: mov    al,BYTE PTR [rdi+0xc8]
    0x22453f6: shl    sil,0x5
    0x22453fa: and    al,0xdf
    0x22453fc: or     al,sil
    0x22453ff: mov    BYTE PTR [rdi+0xc8],al
    0x2245405: ret
    */
    throw "TODO: reconstruct 0x22453f0";
}
// XP2 pending 0x229cad0
void GameCore::Definition::RandomEvent::SetDamageCollection(GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection) {
    /* XP2 assembly
    0x229cad0: add    rdi,0xd0
    0x229cad7: jmp    1e86700 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>&&)@plt>
    */
    throw "TODO: reconstruct 0x229cad0";
}
// XP2 pending 0x229ce50
void GameCore::Definition::RandomEvent::SetFrequencyCollection(GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    /* XP2 assembly
    0x229ce50: add    rdi,0xe8
    0x229ce57: jmp    1e11900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>&&)@plt>
    */
    throw "TODO: reconstruct 0x229ce50";
}
// XP2 pending 0x229cf10
void GameCore::Definition::RandomEvent::SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference) {
    /* XP2 assembly
    0x229cf10: mov    QWORD PTR [rdi+0x100],rsi
    0x229cf17: ret
    */
    throw "TODO: reconstruct 0x229cf10";
}
// XP2 pending 0x229d200
void GameCore::Definition::RandomEvent::SetPillagedImprovementCollection(GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    /* XP2 assembly
    0x229d200: add    rdi,0x108
    0x229d207: jmp    1f99350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&&)@plt>
    */
    throw "TODO: reconstruct 0x229d200";
}
// XP2 pending 0x229d580
void GameCore::Definition::RandomEvent::SetTerrainCollection(GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection) {
    /* XP2 assembly
    0x229d580: add    rdi,0x120
    0x229d587: jmp    1f1fa10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x229d580";
}
// XP2 pending 0x229d900
void GameCore::Definition::RandomEvent::SetYieldCollection(GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x229d900: add    rdi,0x138
    0x229d907: jmp    1ea09d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>&&)@plt>
    */
    throw "TODO: reconstruct 0x229d900";
}
// XP2 pending 0x231d9e0
void GameCore::Definition::RandomEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d9e0: push   r14
    0x231d9e2: push   rbx
    0x231d9e3: push   rax
    0x231d9e4: mov    r14,rsi
    0x231d9e7: mov    rbx,rdi
    0x231d9ea: call   1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x231d9ef: mov    rdi,rbx
    0x231d9f2: mov    rsi,r14
    0x231d9f5: mov    rdx,rax
    0x231d9f8: add    rsp,0x8
    0x231d9fc: pop    rbx
    0x231d9fd: pop    r14
    0x231d9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231d9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventCollectionBuilder
// XP2 pending 0x2208840
GameCore::Definition::RandomEvent * GameCore::Definition::RandomEventCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2208840: push   r14
    0x2208842: push   rbx
    0x2208843: push   rax
    0x2208844: mov    rbx,rdi
    0x2208847: mov    edi,0x150
    0x220884c: call   1e72570 <operator new(unsigned long)@plt>
    0x2208851: mov    r14,rax
    0x2208854: xor    esi,esi
    0x2208856: mov    edx,0x150
    0x220885b: mov    rdi,r14
    0x220885e: call   1f59c70 <memset@plt>
    0x2208863: mov    rdi,r14
    0x2208866: call   1e14c00 <GameCore::Definition::RandomEvent::RandomEvent()@plt>
    0x220886b: mov    rax,QWORD PTR [rbx]
    0x220886e: xor    esi,esi
    0x2208870: mov    rdi,rbx
    0x2208873: call   QWORD PTR [rax+0xf8]
    0x2208879: mov    rdi,r14
    0x220887c: mov    esi,eax
    0x220887e: call   1e14900 <GameCore::Definition::RandomEvent::SetDatabaseRowId(int)@plt>
    0x2208883: mov    rax,QWORD PTR [rbx]
    0x2208886: mov    esi,0x1
    0x220888b: mov    rdi,rbx
    0x220888e: call   QWORD PTR [rax+0xf0]
    0x2208894: movzx  esi,al
    0x2208897: mov    rdi,r14
    0x220889a: call   1e6cf30 <GameCore::Definition::RandomEvent::SetIsAvoidTerritory(bool)@plt>
    0x220889f: mov    rax,QWORD PTR [rbx]
    0x22088a2: mov    esi,0x2
    0x22088a7: mov    rdi,rbx
    0x22088aa: call   QWORD PTR [rax+0xf8]
    0x22088b0: mov    rdi,r14
    0x22088b3: mov    esi,eax
    0x22088b5: call   1f32af0 <GameCore::Definition::RandomEvent::SetChanceIncreasePerDegree(int)@plt>
    0x22088ba: mov    rax,QWORD PTR [rbx]
    0x22088bd: mov    esi,0x3
    0x22088c2: mov    rdi,rbx
    0x22088c5: call   QWORD PTR [rax+0xf8]
    0x22088cb: mov    rdi,r14
    0x22088ce: mov    esi,eax
    0x22088d0: call   1e29790 <GameCore::Definition::RandomEvent::SetClimateChangePoints(int)@plt>
    0x22088d5: mov    rax,QWORD PTR [rbx]
    0x22088d8: mov    esi,0x4
    0x22088dd: mov    rdi,rbx
    0x22088e0: call   QWORD PTR [rax+0xe8]
    0x22088e6: mov    rdi,r14
    0x22088e9: mov    rsi,rax
    0x22088ec: call   1f667f0 <GameCore::Definition::RandomEvent::SetDescription(char const*)@plt>
    0x22088f1: mov    rax,QWORD PTR [rbx]
    0x22088f4: mov    esi,0x5
    0x22088f9: mov    rdi,rbx
    0x22088fc: call   QWORD PTR [rax+0xf8]
    0x2208902: mov    rdi,r14
    0x2208905: mov    esi,eax
    0x2208907: call   1eabbc0 <GameCore::Definition::RandomEvent::SetDuration(int)@plt>
    0x220890c: mov    rax,QWORD PTR [rbx]
    0x220890f: mov    esi,0x6
    0x2208914: mov    rdi,rbx
    0x2208917: call   QWORD PTR [rax+0xd0]
    0x220891d: cmp    eax,0x5
    0x2208920: jne    2208929
    0x2208922: xor    esi,esi
    0x2208924: mov    rdi,r14
    0x2208927: jmp    2208940
    0x2208929: mov    rax,QWORD PTR [rbx]
    0x220892c: mov    esi,0x6
    0x2208931: mov    rdi,rbx
    0x2208934: call   QWORD PTR [rax+0xe8]
    0x220893a: mov    rdi,r14
    0x220893d: mov    rsi,rax
    0x2208940: call   1f8ebe0 <GameCore::Definition::RandomEvent::SetEffectOperatorType(char const*)@plt>
    0x2208945: mov    rax,QWORD PTR [rbx]
    0x2208948: mov    esi,0x7
    0x220894d: mov    rdi,rbx
    0x2208950: call   QWORD PTR [rax+0xd0]
    0x2208956: cmp    eax,0x5
    0x2208959: jne    2208962
    0x220895b: xor    esi,esi
    0x220895d: mov    rdi,r14
    0x2208960: jmp    2208979
    0x2208962: mov    rax,QWORD PTR [rbx]
    0x2208965: mov    esi,0x7
    0x220896a: mov    rdi,rbx
    0x220896d: call   QWORD PTR [rax+0xe8]
    0x2208973: mov    rdi,r14
    0x2208976: mov    rsi,rax
    0x2208979: call   1e0a330 <GameCore::Definition::RandomEvent::SetEffectString(char const*)@plt>
    0x220897e: mov    rax,QWORD PTR [rbx]
    0x2208981: mov    esi,0x8
    0x2208986: mov    rdi,rbx
    0x2208989: call   QWORD PTR [rax+0xf8]
    0x220898f: mov    rdi,r14
    0x2208992: mov    esi,eax
    0x2208994: call   1f14540 <GameCore::Definition::RandomEvent::SetFertilityRemovalChance(int)@plt>
    0x2208999: mov    rax,QWORD PTR [rbx]
    0x220899c: mov    esi,0x9
    0x22089a1: mov    rdi,rbx
    0x22089a4: call   QWORD PTR [rax+0xf0]
    0x22089aa: movzx  esi,al
    0x22089ad: mov    rdi,r14
    0x22089b0: call   1f0d3e0 <GameCore::Definition::RandomEvent::SetIsGlobal(bool)@plt>
    0x22089b5: mov    rax,QWORD PTR [rbx]
    0x22089b8: mov    esi,0xa
    0x22089bd: mov    rdi,rbx
    0x22089c0: call   QWORD PTR [rax+0xf0]
    0x22089c6: movzx  esi,al
    0x22089c9: mov    rdi,r14
    0x22089cc: call   1e5e1b0 <GameCore::Definition::RandomEvent::SetIsHaltsFloodFertility(bool)@plt>
    0x22089d1: mov    rax,QWORD PTR [rbx]
    0x22089d4: mov    esi,0xb
    0x22089d9: mov    rdi,rbx
    0x22089dc: call   QWORD PTR [rax+0xf0]
    0x22089e2: movzx  esi,al
    0x22089e5: mov    rdi,r14
    0x22089e8: call   1e67aa0 <GameCore::Definition::RandomEvent::SetIsHaltsStormFertility(bool)@plt>
    0x22089ed: mov    rax,QWORD PTR [rbx]
    0x22089f0: mov    esi,0xc
    0x22089f5: mov    rdi,rbx
    0x22089f8: call   QWORD PTR [rax+0xf8]
    0x22089fe: mov    rdi,r14
    0x2208a01: mov    esi,eax
    0x2208a03: call   1fa1c80 <GameCore::Definition::RandomEvent::SetHexes(int)@plt>
    0x2208a08: mov    rax,QWORD PTR [rbx]
    0x2208a0b: mov    esi,0xd
    0x2208a10: mov    rdi,rbx
    0x2208a13: call   QWORD PTR [rax+0xf8]
    0x2208a19: mov    rdi,r14
    0x2208a1c: mov    esi,eax
    0x2208a1e: call   1ebffc0 <GameCore::Definition::RandomEvent::SetIceLoss(int)@plt>
    0x2208a23: mov    rax,QWORD PTR [rbx]
    0x2208a26: mov    esi,0xe
    0x2208a2b: mov    rdi,rbx
    0x2208a2e: call   QWORD PTR [rax+0xd0]
    0x2208a34: cmp    eax,0x5
    0x2208a37: jne    2208a40
    0x2208a39: xor    esi,esi
    0x2208a3b: mov    rdi,r14
    0x2208a3e: jmp    2208a57
    0x2208a40: mov    rax,QWORD PTR [rbx]
    0x2208a43: mov    esi,0xe
    0x2208a48: mov    rdi,rbx
    0x2208a4b: call   QWORD PTR [rax+0xe8]
    0x2208a51: mov    rdi,r14
    0x2208a54: mov    rsi,rax
    0x2208a57: call   1e39890 <GameCore::Definition::RandomEvent::SetIconLarge(char const*)@plt>
    0x2208a5c: mov    rax,QWORD PTR [rbx]
    0x2208a5f: mov    esi,0xf
    0x2208a64: mov    rdi,rbx
    0x2208a67: call   QWORD PTR [rax+0xd0]
    0x2208a6d: cmp    eax,0x5
    0x2208a70: jne    2208a79
    0x2208a72: xor    esi,esi
    0x2208a74: mov    rdi,r14
    0x2208a77: jmp    2208a90
    0x2208a79: mov    rax,QWORD PTR [rbx]
    0x2208a7c: mov    esi,0xf
    0x2208a81: mov    rdi,rbx
    0x2208a84: call   QWORD PTR [rax+0xe8]
    0x2208a8a: mov    rdi,r14
    0x2208a8d: mov    rsi,rax
    0x2208a90: call   1f2f0a0 <GameCore::Definition::RandomEvent::SetIconSmall(char const*)@plt>
    0x2208a95: mov    rax,QWORD PTR [rbx]
    0x2208a98: mov    esi,0x10
    0x2208a9d: mov    rdi,rbx
    0x2208aa0: call   QWORD PTR [rax+0xd0]
    0x2208aa6: cmp    eax,0x5
    0x2208aa9: jne    2208ab2
    0x2208aab: xor    esi,esi
    0x2208aad: mov    rdi,r14
    0x2208ab0: jmp    2208ac9
    0x2208ab2: mov    rax,QWORD PTR [rbx]
    0x2208ab5: mov    esi,0x10
    0x2208aba: mov    rdi,rbx
    0x2208abd: call   QWORD PTR [rax+0xe8]
    0x2208ac3: mov    rdi,r14
    0x2208ac6: mov    rsi,rax
    0x2208ac9: call   1e9a4b0 <GameCore::Definition::RandomEvent::SetLongDescription(char const*)@plt>
    0x2208ace: mov    rax,QWORD PTR [rbx]
    0x2208ad1: mov    esi,0x11
    0x2208ad6: mov    rdi,rbx
    0x2208ad9: call   QWORD PTR [rax+0xf8]
    0x2208adf: mov    rdi,r14
    0x2208ae2: mov    esi,eax
    0x2208ae4: call   1e3ae10 <GameCore::Definition::RandomEvent::SetMinTurnAtRisk(int)@plt>
    0x2208ae9: mov    rax,QWORD PTR [rbx]
    0x2208aec: mov    esi,0x12
    0x2208af1: mov    rdi,rbx
    0x2208af4: call   QWORD PTR [rax+0xf8]
    0x2208afa: mov    rdi,r14
    0x2208afd: mov    esi,eax
    0x2208aff: call   1e4f950 <GameCore::Definition::RandomEvent::SetMitigatedYieldReduction(int)@plt>
    0x2208b04: mov    rax,QWORD PTR [rbx]
    0x2208b07: mov    esi,0x13
    0x2208b0c: mov    rdi,rbx
    0x2208b0f: call   QWORD PTR [rax+0xf8]
    0x2208b15: mov    rdi,r14
    0x2208b18: mov    esi,eax
    0x2208b1a: call   1e209e0 <GameCore::Definition::RandomEvent::SetMovement(int)@plt>
    0x2208b1f: mov    rax,QWORD PTR [rbx]
    0x2208b22: mov    esi,0x14
    0x2208b27: mov    rdi,rbx
    0x2208b2a: call   QWORD PTR [rax+0xe8]
    0x2208b30: mov    rdi,r14
    0x2208b33: mov    rsi,rax
    0x2208b36: call   1fa15b0 <GameCore::Definition::RandomEvent::SetName(char const*)@plt>
    0x2208b3b: mov    rax,QWORD PTR [rbx]
    0x2208b3e: mov    esi,0x15
    0x2208b43: mov    rdi,rbx
    0x2208b46: call   QWORD PTR [rax+0xd0]
    0x2208b4c: cmp    eax,0x5
    0x2208b4f: jne    2208b58
    0x2208b51: xor    esi,esi
    0x2208b53: mov    rdi,r14
    0x2208b56: jmp    2208b6f
    0x2208b58: mov    rax,QWORD PTR [rbx]
    0x2208b5b: mov    esi,0x15
    0x2208b60: mov    rdi,rbx
    0x2208b63: call   QWORD PTR [rax+0xe8]
    0x2208b69: mov    rdi,r14
    0x2208b6c: mov    rsi,rax
    0x2208b6f: call   1f246c0 <GameCore::Definition::RandomEvent::SetNaturalWonder(char const*)@plt>
    0x2208b74: mov    rax,QWORD PTR [rbx]
    0x2208b77: mov    esi,0x16
    0x2208b7c: mov    rdi,rbx
    0x2208b7f: call   QWORD PTR [rax+0xe8]
    0x2208b85: mov    rdi,r14
    0x2208b88: mov    rsi,rax
    0x2208b8b: call   1ec8910 <GameCore::Definition::RandomEvent::SetRandomEventType(char const*)@plt>
    0x2208b90: mov    rax,QWORD PTR [rbx]
    0x2208b93: mov    esi,0x17
    0x2208b98: mov    rdi,rbx
    0x2208b9b: call   QWORD PTR [rax+0xf8]
    0x2208ba1: mov    rdi,r14
    0x2208ba4: mov    esi,eax
    0x2208ba6: call   1ef9810 <GameCore::Definition::RandomEvent::SetSeverity(int)@plt>
    0x2208bab: mov    rax,QWORD PTR [rbx]
    0x2208bae: mov    esi,0x18
    0x2208bb3: mov    rdi,rbx
    0x2208bb6: call   QWORD PTR [rax+0xf8]
    0x2208bbc: mov    rdi,r14
    0x2208bbf: mov    esi,eax
    0x2208bc1: call   1e66e50 <GameCore::Definition::RandomEvent::SetSpacing(int)@plt>
    0x2208bc6: mov    rax,QWORD PTR [rbx]
    0x2208bc9: mov    esi,0x19
    0x2208bce: mov    rdi,rbx
    0x2208bd1: call   QWORD PTR [rax+0xf0]
    0x2208bd7: movzx  esi,al
    0x2208bda: mov    rdi,r14
    0x2208bdd: call   1fb7d70 <GameCore::Definition::RandomEvent::SetIsTargetCities(bool)@plt>
    0x2208be2: mov    rax,QWORD PTR [rbx]
    0x2208be5: mov    esi,0x1a
    0x2208bea: mov    rdi,rbx
    0x2208bed: call   QWORD PTR [rax+0xf0]
    0x2208bf3: movzx  esi,al
    0x2208bf6: mov    rdi,r14
    0x2208bf9: call   1f37370 <GameCore::Definition::RandomEvent::SetIsUnitTriggered(bool)@plt>
    0x2208bfe: mov    rax,r14
    0x2208c01: add    rsp,0x8
    0x2208c05: pop    rbx
    0x2208c06: pop    r14
    0x2208c08: ret
    0x2208c09: mov    rbx,rax
    0x2208c0c: mov    rdi,r14
    0x2208c0f: call   1e79f60 <operator delete(void*)@plt>
    0x2208c14: mov    rdi,rbx
    0x2208c17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2208840";
}
// XP2 pending 0x2208c20
const char * GameCore::Definition::RandomEventCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2208c20: lea    rax,[rip+0xc37065]        # 2e3fc8c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa06c>
    0x2208c27: ret
    */
    throw "TODO: reconstruct 0x2208c20";
}
// XP2 pending 0x2208c30
const char * GameCore::Definition::RandomEventCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2208c30: lea    rax,[rip+0xc37077]        # 2e3fcae <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xa08e>
    0x2208c37: ret
    */
    throw "TODO: reconstruct 0x2208c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventDamageCollectionPropertyBuilder
// XP2 pending 0x229c7c0
const char * GameCore::Definition::RandomEventDamageCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229c7c0: lea    rax,[rip+0xbb7465]        # 2e53c2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e00c>
    0x229c7c7: ret
    */
    throw "TODO: reconstruct 0x229c7c0";
}
// XP2 pending 0x229c880
void GameCore::Definition::RandomEventDamageCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection) {
    /* XP2 assembly
    0x229c880: jmp    1ebfee0 <GameCore::Definition::RandomEvent::SetDamageCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>&&)@plt>
    */
    throw "TODO: reconstruct 0x229c880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder
// XP2 pending 0x229cb70
const char * GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cb70: lea    rax,[rip+0xbb7156]        # 2e53ccd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e0ad>
    0x229cb77: ret
    */
    throw "TODO: reconstruct 0x229cb70";
}
// XP2 pending 0x229cc00
void GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    /* XP2 assembly
    0x229cc00: jmp    1fb6360 <GameCore::Definition::RandomEvent::SetFrequencyCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>&&)@plt>
    */
    throw "TODO: reconstruct 0x229cc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder
// XP2 pending 0x229cef0
const char * GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cef0: lea    rax,[rip+0xbb6e7b]        # 2e53d72 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e152>
    0x229cef7: ret
    */
    throw "TODO: reconstruct 0x229cef0";
}
// XP2 pending 0x229cf00
void GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference) {
    /* XP2 assembly
    0x229cf00: jmp    1e948b0 <GameCore::Definition::RandomEvent::SetNaturalWonderReference(GameCore::Definition::Feature const*)@plt>
    */
    throw "TODO: reconstruct 0x229cf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder
// XP2 pending 0x229cf20
const char * GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229cf20: lea    rax,[rip+0xbb6ee3]        # 2e53e0a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e1ea>
    0x229cf27: ret
    */
    throw "TODO: reconstruct 0x229cf20";
}
// XP2 pending 0x229cfb0
void GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    /* XP2 assembly
    0x229cfb0: jmp    1ee42d0 <GameCore::Definition::RandomEvent::SetPillagedImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&&)@plt>
    */
    throw "TODO: reconstruct 0x229cfb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder
// XP2 pending 0x229d2a0
const char * GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d2a0: lea    rax,[rip+0xbb6c11]        # 2e53eb8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e298>
    0x229d2a7: ret
    */
    throw "TODO: reconstruct 0x229d2a0";
}
// XP2 pending 0x229d330
void GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection) {
    /* XP2 assembly
    0x229d330: jmp    1fa8c70 <GameCore::Definition::RandomEvent::SetTerrainCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>&&)@plt>
    */
    throw "TODO: reconstruct 0x229d330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventYieldCollectionPropertyBuilder
// XP2 pending 0x229d620
const char * GameCore::Definition::RandomEventYieldCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229d620: lea    rax,[rip+0xbb6933]        # 2e53f5a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e33a>
    0x229d627: ret
    */
    throw "TODO: reconstruct 0x229d620";
}
// XP2 pending 0x229d6b0
void GameCore::Definition::RandomEventYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x229d6b0: jmp    1f9d780 <GameCore::Definition::RandomEvent::SetYieldCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>&&)@plt>
    */
    throw "TODO: reconstruct 0x229d6b0";
}
#endif // XP2 scaffold
