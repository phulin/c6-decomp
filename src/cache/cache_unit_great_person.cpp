
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::GreatPerson
// XP2 pending 0x27f4610
GameCore::Cache::Unit::GreatPerson::~GreatPerson() {
    /* XP2 assembly
    0x27f4610: add    rdi,0x8
    0x27f4614: jmp    1f51fb0 <GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27f4610";
}
// XP2 pending 0x2803100
GameCore::Cache::Unit::GreatPerson::GreatPerson(GameCore::Cache::Unit::Instance * pkParent) {
    /* XP2 assembly
    0x2803100: mov    QWORD PTR [rdi],rsi
    0x2803103: add    rdi,0x8
    0x2803107: jmp    1edd150 <GameCore::UnitGreatPerson::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2803100";
}
// XP2 pending 0x2803110
void GameCore::Cache::Unit::GreatPerson::Initialize(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2803110: xor    edx,edx
    0x2803112: xor    ecx,ecx
    0x2803114: jmp    1f0d560 <GameCore::Cache::Unit::GreatPerson::Update(GameCore::Unit::GreatPerson const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2803110";
}
// XP2 pending 0x2803120
void GameCore::Cache::Unit::GreatPerson::Update(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2803120: push   r15
    0x2803122: push   r14
    0x2803124: push   rbx
    0x2803125: sub    rsp,0x20
    0x2803129: mov    r14,rsi
    0x280312c: mov    rbx,rdi
    0x280312f: test   ecx,ecx
    0x2803131: je     2803151
    0x2803133: mov    r15,rsp
    0x2803136: mov    rdi,r15
    0x2803139: call   1edd150 <GameCore::UnitGreatPerson::Reflection::Variants1::Variants1()@plt>
    0x280313e: mov    rdi,r14
    0x2803141: mov    rsi,r15
    0x2803144: call   1f9dc20 <GameCore::Cache::Unit::GreatPerson::Fill(GameCore::Unit::GreatPerson const*, GameCore::UnitGreatPerson::Reflection::Variants1*)@plt>
    0x2803149: mov    rdi,rsp
    0x280314c: call   1f51fb0 <GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1()@plt>
    0x2803151: add    rbx,0x8
    0x2803155: mov    rdi,r14
    0x2803158: mov    rsi,rbx
    0x280315b: call   1f9dc20 <GameCore::Cache::Unit::GreatPerson::Fill(GameCore::Unit::GreatPerson const*, GameCore::UnitGreatPerson::Reflection::Variants1*)@plt>
    0x2803160: add    rsp,0x20
    0x2803164: pop    rbx
    0x2803165: pop    r14
    0x2803167: pop    r15
    0x2803169: ret
    0x280316a: mov    rbx,rax
    0x280316d: mov    rdi,rsp
    0x2803170: call   1f51fb0 <GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1()@plt>
    0x2803175: mov    rdi,rbx
    0x2803178: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2803120";
}
// XP2 pending 0x28031e0
void GameCore::Cache::Unit::GreatPerson::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x28031e0: add    rsi,0x8
    0x28031e4: add    rdi,0x8
    0x28031e8: jmp    1f5a110 <GameCore::UnitGreatPerson::Reflection::Variants1::operator=(GameCore::UnitGreatPerson::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x28031e0";
}
// XP2 pending 0x2803430
bool GameCore::Cache::Unit::GreatPerson::IsGreatPerson() const {
    /* XP2 assembly
    0x2803430: cmp    DWORD PTR [rdi+0x8],0xffffffff
    0x2803434: je     280343e
    0x2803436: cmp    DWORD PTR [rdi+0xc],0xffffffff
    0x280343a: setne  al
    0x280343d: ret
    0x280343e: xor    eax,eax
    0x2803440: ret
    */
    throw "TODO: reconstruct 0x2803430";
}
// XP2 pending 0x28031f0
GameCore::GreatPersonIndividualTypes GameCore::Cache::Unit::GreatPerson::GetIndividual() const {
    /* XP2 assembly
    0x28031f0: mov    eax,DWORD PTR [rdi+0x8]
    0x28031f3: ret
    */
    throw "TODO: reconstruct 0x28031f0";
}
// XP2 pending 0x2803200
GameCore::GreatPersonClassTypes GameCore::Cache::Unit::GreatPerson::GetClass() const {
    /* XP2 assembly
    0x2803200: mov    eax,DWORD PTR [rdi+0xc]
    0x2803203: ret
    */
    throw "TODO: reconstruct 0x2803200";
}
// XP2 pending 0x2803210
int GameCore::Cache::Unit::GreatPerson::GetActionCharges() const {
    /* XP2 assembly
    0x2803210: mov    eax,DWORD PTR [rdi+0x10]
    0x2803213: ret
    */
    throw "TODO: reconstruct 0x2803210";
}
// XP2 pending 0x2803450
GameCore::Definition::GreatPersonIndividualReference GameCore::Cache::Unit::GreatPerson::GetIndividualDefinition() const {
    /* XP2 assembly
    0x2803450: push   r14
    0x2803452: push   rbx
    0x2803453: push   rax
    0x2803454: mov    rbx,rdi
    0x2803457: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x280345c: mov    r14,rax
    0x280345f: mov    rdi,rbx
    0x2803462: call   1fb8e08 <GameCore::Cache::Unit::GreatPerson::GetIndividual() const@plt>
    0x2803467: mov    rdi,r14
    0x280346a: mov    esi,eax
    0x280346c: add    rsp,0x8
    0x2803470: pop    rbx
    0x2803471: pop    r14
    0x2803473: jmp    1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2803450";
}
// XP2 pending 0x2803480
GameCore::Definition::GreatPersonClassReference GameCore::Cache::Unit::GreatPerson::GetClassDefinition() const {
    /* XP2 assembly
    0x2803480: push   r14
    0x2803482: push   rbx
    0x2803483: push   rax
    0x2803484: mov    rbx,rdi
    0x2803487: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x280348c: mov    r14,rax
    0x280348f: mov    rdi,rbx
    0x2803492: call   1fb95f0 <GameCore::Cache::Unit::GreatPerson::GetClass() const@plt>
    0x2803497: mov    rdi,r14
    0x280349a: mov    esi,eax
    0x280349c: add    rsp,0x8
    0x28034a0: pop    rbx
    0x28034a1: pop    r14
    0x28034a3: jmp    1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2803480";
}
// XP2 pending 0x2803220
bool GameCore::Cache::Unit::GreatPerson::HasPassiveEffect() const {
    /* XP2 assembly
    0x2803220: mov    al,BYTE PTR [rdi+0x14]
    0x2803223: ret
    */
    throw "TODO: reconstruct 0x2803220";
}
// XP2 pending 0x2803230
String::Basic GameCore::Cache::Unit::GreatPerson::GetPassiveNameText() const {
    /* XP2 assembly
    0x2803230: push   rbx
    0x2803231: mov    rbx,rdi
    0x2803234: add    rsi,0x18
    0x2803238: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x280323d: mov    rax,rbx
    0x2803240: pop    rbx
    0x2803241: ret
    */
    throw "TODO: reconstruct 0x2803230";
}
// XP2 pending 0x2803250
String::Basic GameCore::Cache::Unit::GreatPerson::GetPassiveEffectText() const {
    /* XP2 assembly
    0x2803250: push   rbx
    0x2803251: mov    rbx,rdi
    0x2803254: add    rsi,0x20
    0x2803258: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x280325d: mov    rax,rbx
    0x2803260: pop    rbx
    0x2803261: ret
    */
    throw "TODO: reconstruct 0x2803250";
}
// XP2 pending 0x2803270
void GameCore::Cache::Unit::GreatPerson::GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const {
    /* XP2 assembly
    0x2803270: push   rbp
    0x2803271: push   r14
    0x2803273: push   rbx
    0x2803274: sub    rsp,0x10
    0x2803278: mov    r14d,edx
    0x280327b: mov    rbx,rsi
    0x280327e: call   1ec3870 <GameCore::Cache::Unit::GreatPerson::GetUnit() const@plt>
    0x2803283: lea    rbp,[rsp+0x8]
    0x2803288: mov    rdi,rbp
    0x280328b: mov    rsi,rax
    0x280328e: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2803293: mov    rdi,rbp
    0x2803296: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x280329b: test   rax,rax
    0x280329e: je     28032b6
    0x28032a0: mov    rdi,rax
    0x28032a3: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x28032a8: mov    rdi,rax
    0x28032ab: mov    rsi,rbx
    0x28032ae: mov    edx,r14d
    0x28032b1: call   1f2c4b0 <GameCore::Unit::GreatPerson::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x28032b6: add    rsp,0x10
    0x28032ba: pop    rbx
    0x28032bb: pop    r14
    0x28032bd: pop    rbp
    0x28032be: ret
    */
    throw "TODO: reconstruct 0x2803270";
}
// XP2 pending 0x28032d0
void GameCore::Cache::Unit::GreatPerson::GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const {
    /* XP2 assembly
    0x28032d0: push   rbp
    0x28032d1: push   r15
    0x28032d3: push   r14
    0x28032d5: push   r13
    0x28032d7: push   r12
    0x28032d9: push   rbx
    0x28032da: sub    rsp,0x28
    0x28032de: mov    QWORD PTR [rsp+0x8],rsi
    0x28032e3: mov    rbp,rdi
    0x28032e6: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x28032eb: mov    rbx,rax
    0x28032ee: mov    rdi,rbp
    0x28032f1: call   1fb8e08 <GameCore::Cache::Unit::GreatPerson::GetIndividual() const@plt>
    0x28032f6: mov    rdi,rbx
    0x28032f9: mov    esi,eax
    0x28032fb: call   1f45670 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::At(unsigned int) const@plt>
    0x2803300: mov    rbx,rax
    0x2803303: mov    QWORD PTR [rsp+0x18],rbp
    0x2803308: mov    rdi,rbp
    0x280330b: call   1ec3870 <GameCore::Cache::Unit::GreatPerson::GetUnit() const@plt>
    0x2803310: test   rbx,rbx
    0x2803313: je     2803412
    0x2803319: test   rax,rax
    0x280331c: je     2803412
    0x2803322: lea    rbp,[rsp+0x10]
    0x2803327: mov    rdi,rbp
    0x280332a: mov    rsi,rbx
    0x280332d: call   1f87f40 <GameCore::Definition::GreatPersonIndividual::GetAreaHighlightRadius() const@plt>
    0x2803332: mov    rdi,rbp
    0x2803335: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x280333a: test   al,al
    0x280333c: je     2803412
    0x2803342: mov    rdi,QWORD PTR [rsp+0x8]
    0x2803347: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x280334c: lea    rbp,[rsp+0x10]
    0x2803351: mov    rdi,rbp
    0x2803354: mov    rsi,rbx
    0x2803357: call   1f87f40 <GameCore::Definition::GreatPersonIndividual::GetAreaHighlightRadius() const@plt>
    0x280335c: mov    rdi,rbp
    0x280335f: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2803364: mov    ebp,DWORD PTR [rax]
    0x2803366: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x280336b: mov    r12,rax
    0x280336e: mov    eax,ebp
    0x2803370: neg    eax
    0x2803372: mov    DWORD PTR [rsp],eax
    0x2803375: cmp    ebp,eax
    0x2803377: jl     2803412
    0x280337d: mov    eax,ebp
    0x280337f: not    eax
    0x2803381: mov    DWORD PTR [rsp+0x4],eax
    0x2803385: lea    rbx,[rsp+0x20]
    0x280338a: lea    r13,[rsp+0x10]
    0x280338f: mov    eax,DWORD PTR [rsp]
    0x2803392: mov    r14d,eax
    0x2803395: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28033a0: mov    r15d,DWORD PTR [rsp+0x4]
    0x28033a5: cmp    ebp,DWORD PTR [rsp]
    0x28033a8: jl     2803406
    0x28033aa: nop    WORD PTR [rax+rax*1+0x0]
    0x28033b0: add    r15d,0x1
    0x28033b4: mov    rdi,QWORD PTR [rsp+0x18]
    0x28033b9: call   1ec3870 <GameCore::Cache::Unit::GreatPerson::GetUnit() const@plt>
    0x28033be: mov    rdi,rbx
    0x28033c1: mov    rsi,rax
    0x28033c4: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x28033c9: mov    rdi,r12
    0x28033cc: mov    rsi,rbx
    0x28033cf: mov    edx,r14d
    0x28033d2: mov    ecx,r15d
    0x28033d5: mov    r8d,ebp
    0x28033d8: call   1eec2c0 <GameCore::Cache::Map::Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x28033dd: test   rax,rax
    0x28033e0: je     2803401
    0x28033e2: mov    rdi,rax
    0x28033e5: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x28033ea: mov    rdi,r13
    0x28033ed: mov    esi,eax
    0x28033ef: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x28033f4: mov    rdi,QWORD PTR [rsp+0x8]
    0x28033f9: mov    rsi,r13
    0x28033fc: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x2803401: cmp    r15d,ebp
    0x2803404: jl     28033b0
    0x2803406: lea    eax,[r14+0x1]
    0x280340a: cmp    r14d,ebp
    0x280340d: mov    r14d,eax
    0x2803410: jl     28033a0
    0x2803412: add    rsp,0x28
    0x2803416: pop    rbx
    0x2803417: pop    r12
    0x2803419: pop    r13
    0x280341b: pop    r14
    0x280341d: pop    r15
    0x280341f: pop    rbp
    0x2803420: ret
    */
    throw "TODO: reconstruct 0x28032d0";
}
// XP2 pending 0x28032c0
GameCore::Cache::Unit::Instance * GameCore::Cache::Unit::GreatPerson::GetUnit() const {
    /* XP2 assembly
    0x28032c0: mov    rax,QWORD PTR [rdi]
    0x28032c3: ret
    */
    throw "TODO: reconstruct 0x28032c0";
}
// XP2 pending 0x2803180
void GameCore::Cache::Unit::GreatPerson::Fill(const GameCore::Unit::GreatPerson * pkUnitGreatPerson, GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2803180: push   r14
    0x2803182: push   rbx
    0x2803183: push   rax
    0x2803184: mov    rbx,rsi
    0x2803187: mov    r14,rdi
    0x280318a: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x280318f: mov    DWORD PTR [rbx],eax
    0x2803191: mov    rdi,r14
    0x2803194: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x2803199: mov    DWORD PTR [rbx+0x4],eax
    0x280319c: mov    rdi,r14
    0x280319f: call   1fb9430 <GameCore::Unit::GreatPerson::GetActionCharges() const@plt>
    0x28031a4: mov    DWORD PTR [rbx+0x8],eax
    0x28031a7: mov    rdi,r14
    0x28031aa: call   1f49300 <GameCore::Unit::GreatPerson::HasPassiveEffect() const@plt>
    0x28031af: mov    BYTE PTR [rbx+0xc],al
    0x28031b2: lea    rsi,[rbx+0x10]
    0x28031b6: mov    rdi,r14
    0x28031b9: call   1e9a8d0 <GameCore::Unit::GreatPerson::GetPassiveNameText(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x28031be: add    rbx,0x18
    0x28031c2: mov    rdi,r14
    0x28031c5: mov    rsi,rbx
    0x28031c8: add    rsp,0x8
    0x28031cc: pop    rbx
    0x28031cd: pop    r14
    0x28031cf: jmp    1f6ecd0 <GameCore::Unit::GreatPerson::GetPassiveEffectText(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    */
    throw "TODO: reconstruct 0x2803180";
}
#endif // XP2 scaffold
