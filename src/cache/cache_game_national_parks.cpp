
#if 0 // XP2 scaffold
// GameCore::Cache::Game::NationalParks
// XP2 pending 0x27641f0
GameCore::Cache::Game::NationalParks::NationalParks() {
    /* XP2 assembly
    0x27641f0: jmp    1f33ac0 <GameCore::Cache::Game::NationalParks::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27641f0";
}
// XP2 pending 0x2764200
GameCore::Cache::Game::NationalParks::~NationalParks() {
    /* XP2 assembly
    0x2764200: jmp    1f2d520 <GameCore::Cache::Game::NationalParks::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2764200";
}
// XP2 pending 0x2764210
void GameCore::Cache::Game::NationalParks::Initialize(const GameCore::Game::NationalParks * pkGameNationalParks, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2764210: mov    rax,rdi
    0x2764213: xor    edx,edx
    0x2764215: mov    rdi,rsi
    0x2764218: mov    rsi,rax
    0x276421b: jmp    1f32c60 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::NationalParks const*, GameCore::Cache::Game::NationalParks::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x2764210";
}
// XP2 pending 0x2764290
void GameCore::Cache::Game::NationalParks::Uninitialize() {
    /* XP2 assembly
    0x2764290: ret
    */
    throw "TODO: reconstruct 0x2764290";
}
// XP2 pending 0x27642a0
void GameCore::Cache::Game::NationalParks::Update(const GameCore::Game::NationalParks * pkGameNationalParks, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27642a0: push   r14
    0x27642a2: push   rbx
    0x27642a3: push   rax
    0x27642a4: mov    rbx,rsi
    0x27642a7: mov    r14,rdi
    0x27642aa: test   ecx,ecx
    0x27642ac: je     27642b6
    0x27642ae: mov    rdi,rbx
    0x27642b1: call   1fa3520 <GameCore::Cache::Game::NationalParks::Check(GameCore::Game::NationalParks const*, GameCore::Cache::Game::NationalParks::Values const&)@plt>
    0x27642b6: xor    edx,edx
    0x27642b8: mov    rdi,rbx
    0x27642bb: mov    rsi,r14
    0x27642be: add    rsp,0x8
    0x27642c2: pop    rbx
    0x27642c3: pop    r14
    0x27642c5: jmp    1f32c60 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::NationalParks const*, GameCore::Cache::Game::NationalParks::Values&, bool)@plt>
    */
    throw "TODO: reconstruct 0x27642a0";
}
// XP2 pending 0x2764320
void GameCore::Cache::Game::NationalParks::Update(const GameCore::Cache::Game::NationalParks::ParkList & vParkList) {
    /* XP2 assembly
    0x2764320: jmp    1f282d0 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::operator=(eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2764320";
}
// XP2 pending 0x2764450
bool GameCore::Cache::Game::NationalParks::IsNationalPark(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2764450: push   r14
    0x2764452: push   rbx
    0x2764453: push   rax
    0x2764454: mov    rbx,rdi
    0x2764457: mov    r14,rsp
    0x276445a: mov    rdi,r14
    0x276445d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2764462: mov    rdi,rbx
    0x2764465: mov    rsi,r14
    0x2764468: call   1e29a40 <GameCore::Cache::Game::NationalParks::FindPark(GameCore::PlotCoord) const@plt>
    0x276446d: test   rax,rax
    0x2764470: setne  al
    0x2764473: add    rsp,0x8
    0x2764477: pop    rbx
    0x2764478: pop    r14
    0x276447a: ret
    */
    throw "TODO: reconstruct 0x2764450";
}
// XP2 pending 0x2764480
Localization::String GameCore::Cache::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2764480: push   r15
    0x2764482: push   r14
    0x2764484: push   rbx
    0x2764485: sub    rsp,0x10
    0x2764489: mov    rbx,rsi
    0x276448c: mov    r14,rdi
    0x276448f: lea    r15,[rsp+0x8]
    0x2764494: mov    rdi,r15
    0x2764497: mov    rsi,rdx
    0x276449a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x276449f: mov    rdi,rbx
    0x27644a2: mov    rsi,r15
    0x27644a5: call   1e29a40 <GameCore::Cache::Game::NationalParks::FindPark(GameCore::PlotCoord) const@plt>
    0x27644aa: test   rax,rax
    0x27644ad: je     27644c3
    0x27644af: add    rax,0x30
    0x27644b3: mov    rdi,rax
    0x27644b6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x27644bb: mov    rdi,r14
    0x27644be: mov    rsi,rax
    0x27644c1: jmp    27644cd
    0x27644c3: lea    rsi,[rip+0x698888]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x27644ca: mov    rdi,r14
    0x27644cd: call   1f58800 <Localization::String::String(char const*)@plt>
    0x27644d2: mov    rax,r14
    0x27644d5: add    rsp,0x10
    0x27644d9: pop    rbx
    0x27644da: pop    r14
    0x27644dc: pop    r15
    0x27644de: ret
    */
    throw "TODO: reconstruct 0x2764480";
}
// XP2 pending 0x27644e0
uint GameCore::Cache::Game::NationalParks::GetCount() const {
    /* XP2 assembly
    0x27644e0: jmp    1e70d00 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::size() const@plt>
    */
    throw "TODO: reconstruct 0x27644e0";
}
// XP2 pending 0x27644f0
const GameCore::Cache::Game::NationalParks::ParkData * GameCore::Cache::Game::NationalParks::GetAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x27644f0: push   rbp
    0x27644f1: push   rbx
    0x27644f2: push   rax
    0x27644f3: mov    ebp,esi
    0x27644f5: mov    rbx,rdi
    0x27644f8: call   1e70d00 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::size() const@plt>
    0x27644fd: cmp    eax,ebp
    0x27644ff: jbe    276450d
    0x2764501: mov    rdi,rbx
    0x2764504: mov    esi,ebp
    0x2764506: call   1f1e070 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::operator[](unsigned int) const@plt>
    0x276450b: jmp    276450f
    0x276450d: xor    eax,eax
    0x276450f: add    rsp,0x8
    0x2764513: pop    rbx
    0x2764514: pop    rbp
    0x2764515: ret
    */
    throw "TODO: reconstruct 0x27644f0";
}
// XP2 pending 0x2764520
const GameCore::Cache::Game::NationalParks::ParkData * GameCore::Cache::Game::NationalParks::GetAtLocation(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2764520: push   r14
    0x2764522: push   rbx
    0x2764523: push   rax
    0x2764524: mov    rbx,rdi
    0x2764527: mov    r14,rsp
    0x276452a: mov    rdi,r14
    0x276452d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2764532: mov    rdi,rbx
    0x2764535: mov    rsi,r14
    0x2764538: call   1e29a40 <GameCore::Cache::Game::NationalParks::FindPark(GameCore::PlotCoord) const@plt>
    0x276453d: add    rsp,0x8
    0x2764541: pop    rbx
    0x2764542: pop    r14
    0x2764544: ret
    */
    throw "TODO: reconstruct 0x2764520";
}
// XP2 pending 0x2764550
const GameCore::Cache::Game::NationalParks::ParkData * GameCore::Cache::Game::NationalParks::FindParkID(GameCore::NationalParkID kID) const {
    /* XP2 assembly
    0x2764550: push   r15
    0x2764552: push   r14
    0x2764554: push   rbx
    0x2764555: mov    r14,rsi
    0x2764558: mov    r15,rdi
    0x276455b: mov    rdi,r14
    0x276455e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2764563: test   al,al
    0x2764565: je     27645a9
    0x2764567: mov    rdi,r15
    0x276456a: call   1f009d0 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::begin() const@plt>
    0x276456f: mov    rbx,rax
    0x2764572: mov    rdi,r15
    0x2764575: call   1e4a480 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::end() const@plt>
    0x276457a: mov    r15,rax
    0x276457d: cmp    rbx,r15
    0x2764580: je     27645a9
    0x2764582: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2764590: lea    rdi,[rbx+0x28]
    0x2764594: mov    rsi,r14
    0x2764597: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x276459c: test   al,al
    0x276459e: jne    27645ab
    0x27645a0: add    rbx,0x38
    0x27645a4: cmp    r15,rbx
    0x27645a7: jne    2764590
    0x27645a9: xor    ebx,ebx
    0x27645ab: mov    rax,rbx
    0x27645ae: pop    rbx
    0x27645af: pop    r14
    0x27645b1: pop    r15
    0x27645b3: ret
    */
    throw "TODO: reconstruct 0x2764550";
}
// XP2 pending 0x27645c0
eastl::vector<int, eastl::allocator> GameCore::Cache::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27645c0: push   rbp
    0x27645c1: push   rbx
    0x27645c2: push   rax
    0x27645c3: mov    ebp,edx
    0x27645c5: mov    rbx,rdi
    0x27645c8: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x27645cd: mov    rdi,rbx
    0x27645d0: mov    rsi,rax
    0x27645d3: mov    edx,ebp
    0x27645d5: call   1f56680 <GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const@plt>
    0x27645da: mov    rax,rbx
    0x27645dd: add    rsp,0x8
    0x27645e1: pop    rbx
    0x27645e2: pop    rbp
    0x27645e3: ret
    */
    throw "TODO: reconstruct 0x27645c0";
}
// XP2 pending 0x2764220
void GameCore::Cache::Game::NationalParks::Fill(const GameCore::Game::NationalParks * pkGameNationalParks, GameCore::Cache::Game::NationalParks::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2764220: push   rbp
    0x2764221: push   r15
    0x2764223: push   r14
    0x2764225: push   rbx
    0x2764226: push   rax
    0x2764227: mov    rbx,rsi
    0x276422a: mov    r14,rdi
    0x276422d: add    r14,0xc0
    0x2764234: mov    rdi,r14
    0x2764237: call   1f69150 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::size() const@plt>
    0x276423c: mov    r15d,eax
    0x276423f: mov    rdi,rbx
    0x2764242: mov    esi,r15d
    0x2764245: call   1eb9910 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::resize(unsigned int)@plt>
    0x276424a: mov    rdi,rbx
    0x276424d: call   1f9f680 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::data()@plt>
    0x2764252: mov    rbx,rax
    0x2764255: test   r15d,r15d
    0x2764258: je     2764283
    0x276425a: xor    ebp,ebp
    0x276425c: nop    DWORD PTR [rax+0x0]
    0x2764260: mov    rdi,r14
    0x2764263: mov    esi,ebp
    0x2764265: call   1eeb590 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::operator[](unsigned int) const@plt>
    0x276426a: xor    edx,edx
    0x276426c: mov    rdi,rax
    0x276426f: mov    rsi,rbx
    0x2764272: call   1f2a8c0 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::ParkData const*, GameCore::GameNationalParks::Reflection::ParkData1&, bool)@plt>
    0x2764277: add    rbx,0x38
    0x276427b: add    ebp,0x1
    0x276427e: cmp    r15d,ebp
    0x2764281: jne    2764260
    0x2764283: add    rsp,0x8
    0x2764287: pop    rbx
    0x2764288: pop    r14
    0x276428a: pop    r15
    0x276428c: pop    rbp
    0x276428d: ret
    */
    throw "TODO: reconstruct 0x2764220";
}
// XP2 pending 0x2764330
void GameCore::Cache::Game::NationalParks::Fill(const GameCore::Game::ParkData * pkPark, GameCore::Cache::Game::NationalParks::ParkData & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2764330: push   r15
    0x2764332: push   r14
    0x2764334: push   rbx
    0x2764335: sub    rsp,0x10
    0x2764339: mov    r14,rsi
    0x276433c: mov    rbx,rdi
    0x276433f: mov    eax,DWORD PTR [rbx]
    0x2764341: mov    DWORD PTR [r14],eax
    0x2764344: mov    eax,DWORD PTR [rbx+0x4]
    0x2764347: mov    DWORD PTR [r14+0x4],eax
    0x276434b: lea    rsi,[rbx+0x8]
    0x276434f: lea    rdi,[r14+0x8]
    0x2764353: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2764358: lea    rsi,[rbx+0x28]
    0x276435c: lea    rdi,[r14+0x30]
    0x2764360: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2764365: lea    r15,[rsp+0x8]
    0x276436a: mov    rdi,r15
    0x276436d: mov    rsi,rbx
    0x2764370: call   1e24ac0 <GameCore::Game::ParkData::GetID() const@plt>
    0x2764375: lea    rdi,[r14+0x28]
    0x2764379: mov    rsi,r15
    0x276437c: call   1e8ebb0 <GameCore::NationalParkID::operator=(GameCore::NationalParkID&&)@plt>
    0x2764381: add    rsp,0x10
    0x2764385: pop    rbx
    0x2764386: pop    r14
    0x2764388: pop    r15
    0x276438a: ret
    */
    throw "TODO: reconstruct 0x2764330";
}
// XP2 pending 0x27642d0
void GameCore::Cache::Game::NationalParks::Check(const GameCore::Game::NationalParks * pkGameNationalParks, const GameCore::Cache::Game::NationalParks::Values & kValues) {
    /* XP2 assembly
    0x27642d0: push   r14
    0x27642d2: push   rbx
    0x27642d3: sub    rsp,0x28
    0x27642d7: mov    rbx,rdi
    0x27642da: lea    r14,[rsp+0x8]
    0x27642df: mov    rdi,r14
    0x27642e2: call   1f33ac0 <GameCore::Cache::Game::NationalParks::Values::Values()@plt>
    0x27642e7: xor    edx,edx
    0x27642e9: mov    rdi,rbx
    0x27642ec: mov    rsi,r14
    0x27642ef: call   1f32c60 <GameCore::Cache::Game::NationalParks::Fill(GameCore::Game::NationalParks const*, GameCore::Cache::Game::NationalParks::Values&, bool)@plt>
    0x27642f4: lea    rdi,[rsp+0x8]
    0x27642f9: call   1f2d520 <GameCore::Cache::Game::NationalParks::Values::~Values()@plt>
    0x27642fe: add    rsp,0x28
    0x2764302: pop    rbx
    0x2764303: pop    r14
    0x2764305: ret
    0x2764306: mov    rbx,rax
    0x2764309: lea    rdi,[rsp+0x8]
    0x276430e: call   1f2d520 <GameCore::Cache::Game::NationalParks::Values::~Values()@plt>
    0x2764313: mov    rdi,rbx
    0x2764316: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27642d0";
}
// XP2 pending 0x2764390
const GameCore::Cache::Game::NationalParks::ParkData * GameCore::Cache::Game::NationalParks::FindPark(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x2764390: push   r15
    0x2764392: push   r14
    0x2764394: push   r13
    0x2764396: push   r12
    0x2764398: push   rbx
    0x2764399: sub    rsp,0x10
    0x276439d: mov    rbx,rsi
    0x27643a0: mov    r14,rdi
    0x27643a3: mov    rdi,rbx
    0x27643a6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27643ab: test   al,al
    0x27643ad: je     276442e
    0x27643af: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x27643b4: mov    rdi,rax
    0x27643b7: mov    rsi,rbx
    0x27643ba: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x27643bf: mov    DWORD PTR [rsp+0xc],eax
    0x27643c3: test   eax,eax
    0x27643c5: js     276442e
    0x27643c7: mov    rdi,r14
    0x27643ca: call   1f009d0 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::begin() const@plt>
    0x27643cf: mov    rbx,rax
    0x27643d2: mov    rdi,r14
    0x27643d5: call   1e4a480 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::end() const@plt>
    0x27643da: mov    r14,rax
    0x27643dd: cmp    rbx,r14
    0x27643e0: je     276442e
    0x27643e2: lea    r15,[rsp+0xc]
    0x27643e7: nop    WORD PTR [rax+rax*1+0x0]
    0x27643f0: lea    r12,[rbx+0x8]
    0x27643f4: mov    rdi,r12
    0x27643f7: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x27643fc: mov    r13,rax
    0x27643ff: mov    rdi,r12
    0x2764402: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2764407: mov    rdi,r13
    0x276440a: mov    rsi,rax
    0x276440d: mov    rdx,r15
    0x2764410: call   1e67fa0 <int const* eastl::find<int const*, int>(int const*, int const*, int const&)@plt>
    0x2764415: mov    r13,rax
    0x2764418: mov    rdi,r12
    0x276441b: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x2764420: cmp    r13,rax
    0x2764423: jne    2764430
    0x2764425: add    rbx,0x38
    0x2764429: cmp    r14,rbx
    0x276442c: jne    27643f0
    0x276442e: xor    ebx,ebx
    0x2764430: mov    rax,rbx
    0x2764433: add    rsp,0x10
    0x2764437: pop    rbx
    0x2764438: pop    r12
    0x276443a: pop    r13
    0x276443c: pop    r14
    0x276443e: pop    r15
    0x2764440: ret
    */
    throw "TODO: reconstruct 0x2764390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::NationalParks::Values
// XP2 pending 0x27645f0
GameCore::Cache::Game::NationalParks::Values::Values() {
    /* XP2 assembly
    0x27645f0: jmp    1eb1c10 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x27645f0";
}
// XP2 pending 0x2764600
GameCore::Cache::Game::NationalParks::Values::~Values() {
    /* XP2 assembly
    0x2764600: jmp    1e8afd0 <eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2764600";
}
#endif // XP2 scaffold
