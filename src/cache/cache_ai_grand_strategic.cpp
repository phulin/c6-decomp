
#if 0 // XP2 scaffold
// GameCore::Cache::AI::GrandStrategic
// XP2 pending 0x2706410
GameCore::Cache::AI::GrandStrategic::GrandStrategic(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x2706410: mov    QWORD PTR [rdi],rsi
    0x2706413: add    rdi,0x8
    0x2706417: jmp    1ee21f0 <GameCore::Cache::AI::GrandStrategic::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2706410";
}
// XP2 pending 0x2706420
GameCore::Cache::AI::GrandStrategic::~GrandStrategic() {
    /* XP2 assembly
    0x2706420: add    rdi,0x8
    0x2706424: jmp    1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2706420";
}
// XP2 pending 0x2706430
void GameCore::Cache::AI::GrandStrategic::Initialize(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2706430: xor    edx,edx
    0x2706432: jmp    1f7cc70 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::GrandStrategic const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2706430";
}
// XP2 pending 0x2706480
void GameCore::Cache::AI::GrandStrategic::Initialize(const GameCore::AI::CultureAi * pkCultureAI, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2706480: xor    edx,edx
    0x2706482: jmp    1f10780 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::CultureAi const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2706480";
}
// XP2 pending 0x27064d0
void GameCore::Cache::AI::GrandStrategic::Initialize(const GameCore::AI::Research * pkResearchAI, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27064d0: xor    edx,edx
    0x27064d2: jmp    1e8a3c0 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::Research const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x27064d0";
}
// XP2 pending 0x2706520
void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
    /* XP2 assembly
    0x2706520: ret
    */
    throw "TODO: reconstruct 0x2706520";
}
// XP2 pending 0x2706440
void GameCore::Cache::AI::GrandStrategic::Update(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2706440: push   r14
    0x2706442: push   rbx
    0x2706443: push   rax
    0x2706444: mov    r14,rsi
    0x2706447: mov    rbx,rdi
    0x270644a: mov    rdi,QWORD PTR [rbx]
    0x270644d: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x2706452: test   al,al
    0x2706454: je     270646c
    0x2706456: add    rbx,0x8
    0x270645a: mov    rdi,r14
    0x270645d: mov    rsi,rbx
    0x2706460: add    rsp,0x8
    0x2706464: pop    rbx
    0x2706465: pop    r14
    0x2706467: jmp    1f84200 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::GrandStrategic const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x270646c: add    rsp,0x8
    0x2706470: pop    rbx
    0x2706471: pop    r14
    0x2706473: ret
    */
    throw "TODO: reconstruct 0x2706440";
}
// XP2 pending 0x2706490
void GameCore::Cache::AI::GrandStrategic::Update(const GameCore::AI::CultureAi * pkCultureAI, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2706490: push   r14
    0x2706492: push   rbx
    0x2706493: push   rax
    0x2706494: mov    r14,rsi
    0x2706497: mov    rbx,rdi
    0x270649a: mov    rdi,QWORD PTR [rbx]
    0x270649d: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x27064a2: test   al,al
    0x27064a4: je     27064bc
    0x27064a6: add    rbx,0x8
    0x27064aa: mov    rdi,r14
    0x27064ad: mov    rsi,rbx
    0x27064b0: add    rsp,0x8
    0x27064b4: pop    rbx
    0x27064b5: pop    r14
    0x27064b7: jmp    1f9eae0 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::CultureAi const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x27064bc: add    rsp,0x8
    0x27064c0: pop    rbx
    0x27064c1: pop    r14
    0x27064c3: ret
    */
    throw "TODO: reconstruct 0x2706490";
}
// XP2 pending 0x27064e0
void GameCore::Cache::AI::GrandStrategic::Update(const GameCore::AI::Research * pkResearchAI, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27064e0: push   r14
    0x27064e2: push   rbx
    0x27064e3: push   rax
    0x27064e4: mov    r14,rsi
    0x27064e7: mov    rbx,rdi
    0x27064ea: mov    rdi,QWORD PTR [rbx]
    0x27064ed: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x27064f2: test   al,al
    0x27064f4: je     270650c
    0x27064f6: add    rbx,0x8
    0x27064fa: mov    rdi,r14
    0x27064fd: mov    rsi,rbx
    0x2706500: add    rsp,0x8
    0x2706504: pop    rbx
    0x2706505: pop    r14
    0x2706507: jmp    1e8a000 <GameCore::Cache::AI::GrandStrategic::Fill(GameCore::AI::Research const*, GameCore::Cache::AI::GrandStrategic::Values&)@plt>
    0x270650c: add    rsp,0x8
    0x2706510: pop    rbx
    0x2706511: pop    r14
    0x2706513: ret
    */
    throw "TODO: reconstruct 0x27064e0";
}
// XP2 pending 0x2706600
void GameCore::Cache::AI::GrandStrategic::Update(const GameCore::Cache::AiGrandStrategic::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2706600: add    rsi,0x8
    0x2706604: add    rdi,0x8
    0x2706608: jmp    1e26c60 <GameCore::Cache::AI::GrandStrategic::Values::operator=(GameCore::Cache::AI::GrandStrategic::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x2706600";
}
// XP2 pending 0x27065f0
void GameCore::Cache::AI::GrandStrategic::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27065f0: ret
    */
    throw "TODO: reconstruct 0x27065f0";
}
// XP2 pending 0x2706530
void GameCore::Cache::AI::GrandStrategic::Fill(const GameCore::AI::GrandStrategic * pkGrandStrategicAI, GameCore::Cache::AI::GrandStrategic::Values & kValues) {
    /* XP2 assembly
    0x2706530: push   r15
    0x2706532: push   r14
    0x2706534: push   rbx
    0x2706535: sub    rsp,0x10
    0x2706539: mov    rbx,rsi
    0x270653c: mov    r14,rdi
    0x270653f: lea    r15,[rsp+0x8]
    0x2706544: xor    esi,esi
    0x2706546: mov    rdi,r15
    0x2706549: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x270654e: mov    esi,0xf
    0x2706553: lea    r8,[rbx+0x18]
    0x2706557: mov    rdi,r14
    0x270655a: mov    rdx,r15
    0x270655d: mov    rcx,rbx
    0x2706560: call   1e68320 <GameCore::AI::GrandStrategic::GetBestSettleLocations(unsigned int, FixedPointT<8u>, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2706565: add    rsp,0x10
    0x2706569: pop    rbx
    0x270656a: pop    r14
    0x270656c: pop    r15
    0x270656e: ret
    */
    throw "TODO: reconstruct 0x2706530";
}
// XP2 pending 0x2706570
void GameCore::Cache::AI::GrandStrategic::Fill(const GameCore::AI::CultureAi * pkCultureAI, GameCore::Cache::AI::GrandStrategic::Values & kValues) {
    /* XP2 assembly
    0x2706570: push   r15
    0x2706572: push   r14
    0x2706574: push   rbx
    0x2706575: sub    rsp,0x10
    0x2706579: mov    rbx,rsi
    0x270657c: mov    r14,rdi
    0x270657f: lea    r15,[rsp+0x8]
    0x2706584: xor    esi,esi
    0x2706586: mov    rdi,r15
    0x2706589: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x270658e: lea    rcx,[rbx+0x60]
    0x2706592: lea    r8,[rbx+0x78]
    0x2706596: mov    esi,0x2
    0x270659b: mov    rdi,r14
    0x270659e: mov    rdx,r15
    0x27065a1: call   1f8de00 <GameCore::AI::CultureAi::GetBestCivicsToResearch(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27065a6: add    rsp,0x10
    0x27065aa: pop    rbx
    0x27065ab: pop    r14
    0x27065ad: pop    r15
    0x27065af: ret
    */
    throw "TODO: reconstruct 0x2706570";
}
// XP2 pending 0x27065b0
void GameCore::Cache::AI::GrandStrategic::Fill(const GameCore::AI::Research * pkResearchAI, GameCore::Cache::AI::GrandStrategic::Values & kValues) {
    /* XP2 assembly
    0x27065b0: push   r15
    0x27065b2: push   r14
    0x27065b4: push   rbx
    0x27065b5: sub    rsp,0x10
    0x27065b9: mov    rbx,rsi
    0x27065bc: mov    r14,rdi
    0x27065bf: lea    r15,[rsp+0x8]
    0x27065c4: xor    esi,esi
    0x27065c6: mov    rdi,r15
    0x27065c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27065ce: lea    rcx,[rbx+0x30]
    0x27065d2: lea    r8,[rbx+0x48]
    0x27065d6: mov    esi,0x2
    0x27065db: mov    rdi,r14
    0x27065de: mov    rdx,r15
    0x27065e1: call   1e13350 <GameCore::AI::Research::GetBestTechsToResearch(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27065e6: add    rsp,0x10
    0x27065ea: pop    rbx
    0x27065eb: pop    r14
    0x27065ed: pop    r15
    0x27065ef: ret
    */
    throw "TODO: reconstruct 0x27065b0";
}
// XP2 pending 0x276eee0
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedSettlingSpots() const {
    /* XP2 assembly
    0x276eee0: lea    rax,[rdi+0x8]
    0x276eee4: ret
    */
    throw "TODO: reconstruct 0x276eee0";
}
// XP2 pending 0x276eed0
const Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedSettlingScores() const {
    /* XP2 assembly
    0x276eed0: lea    rax,[rdi+0x20]
    0x276eed4: ret
    */
    throw "TODO: reconstruct 0x276eed0";
}
// XP2 pending 0x276ef50
const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedTechs() const {
    /* XP2 assembly
    0x276ef50: lea    rax,[rdi+0x38]
    0x276ef54: ret
    */
    throw "TODO: reconstruct 0x276ef50";
}
// XP2 pending 0x276ef40
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedTechScores() const {
    /* XP2 assembly
    0x276ef40: lea    rax,[rdi+0x50]
    0x276ef44: ret
    */
    throw "TODO: reconstruct 0x276ef40";
}
// XP2 pending 0x276ef30
const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedCivics() const {
    /* XP2 assembly
    0x276ef30: lea    rax,[rdi+0x68]
    0x276ef34: ret
    */
    throw "TODO: reconstruct 0x276ef30";
}
// XP2 pending 0x276ef20
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::GrandStrategic::GetRecommendedCivicScores() const {
    /* XP2 assembly
    0x276ef20: sub    rdi,0xffffffffffffff80
    0x276ef24: mov    rax,rdi
    0x276ef27: ret
    */
    throw "TODO: reconstruct 0x276ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AI::GrandStrategic::Values
// XP2 pending 0x2706610
GameCore::Cache::AI::GrandStrategic::Values::Values() {
    /* XP2 assembly
    0x2706610: jmp    1eb8aa0 <GameCore::AiGrandStrategic::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2706610";
}
// XP2 pending 0x2706620
GameCore::Cache::AI::GrandStrategic::Values::~Values() {
    /* XP2 assembly
    0x2706620: jmp    1f4b3f0 <GameCore::AiGrandStrategic::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2706620";
}
// XP2 pending 0x2706630
GameCore::Cache::AI::GrandStrategic::Values & GameCore::Cache::AI::GrandStrategic::Values::operator=(const GameCore::Cache::AI::GrandStrategic::Values &) {
    /* XP2 assembly
    0x2706630: push   rbx
    0x2706631: mov    rbx,rdi
    0x2706634: call   1f18920 <GameCore::AiGrandStrategic::Reflection::Variants1::operator=(GameCore::AiGrandStrategic::Reflection::Variants1 const&)@plt>
    0x2706639: mov    rax,rbx
    0x270663c: pop    rbx
    0x270663d: ret
    */
    throw "TODO: reconstruct 0x2706630";
}
// XP2 pending 0x27c7720
GameCore::Cache::AI::GrandStrategic::Values::Values(GameCore::Cache::AI::GrandStrategic::Values &&) {
    /* XP2 assembly
    0x27c7720: jmp    1f30630 <GameCore::AiGrandStrategic::Reflection::Variants1::Variants1(GameCore::AiGrandStrategic::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x27c7720";
}
// XP2 pending 0x27c81d0
GameCore::Cache::AI::GrandStrategic::Values::Values(const GameCore::Cache::AI::GrandStrategic::Values &) {
    /* XP2 assembly
    0x27c81d0: jmp    1e0e020 <GameCore::AiGrandStrategic::Reflection::Variants1::Variants1(GameCore::AiGrandStrategic::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27c81d0";
}
#endif // XP2 scaffold
