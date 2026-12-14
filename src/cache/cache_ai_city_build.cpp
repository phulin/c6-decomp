
#if 0 // XP2 scaffold
// GameCore::Cache::AI::CityBuild
// XP2 pending 0x2705d70
GameCore::Cache::AI::CityBuild::CityBuild(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2705d70: mov    QWORD PTR [rdi],rsi
    0x2705d73: add    rdi,0x8
    0x2705d77: jmp    1e208d0 <GameCore::Cache::AI::CityBuild::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2705d70";
}
// XP2 pending 0x2705d80
GameCore::Cache::AI::CityBuild::~CityBuild() {
    /* XP2 assembly
    0x2705d80: add    rdi,0x8
    0x2705d84: jmp    1e1a930 <GameCore::Cache::AI::CityBuild::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2705d80";
}
// XP2 pending 0x2705d90
void GameCore::Cache::AI::CityBuild::Initialize(const GameCore::AI::CityBuild * pkCityAi, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2705d90: xor    edx,edx
    0x2705d92: jmp    1ea0fa0 <GameCore::Cache::AI::CityBuild::Update(GameCore::AI::CityBuild const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2705d90";
}
// XP2 pending 0x2705db0
void GameCore::Cache::AI::CityBuild::Uninitialize() {
    /* XP2 assembly
    0x2705db0: ret
    */
    throw "TODO: reconstruct 0x2705db0";
}
// XP2 pending 0x2705da0
void GameCore::Cache::AI::CityBuild::Update(const GameCore::AI::CityBuild * pkCityAi, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2705da0: lea    rax,[rdi+0x8]
    0x2705da4: mov    rdi,rsi
    0x2705da7: mov    rsi,rax
    0x2705daa: jmp    1ee6f50 <GameCore::Cache::AI::CityBuild::Fill(GameCore::AI::CityBuild const*, GameCore::Cache::AI::CityBuild::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2705da0";
}
// XP2 pending 0x2705e60
void GameCore::Cache::AI::CityBuild::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2705e60: add    rsi,0x428
    0x2705e67: add    rdi,0x8
    0x2705e6b: jmp    1f7dcc0 <GameCore::Cache::AI::CityBuild::Values::operator=(GameCore::Cache::AI::CityBuild::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x2705e60";
}
// XP2 pending 0x2705dc0
void GameCore::Cache::AI::CityBuild::Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues) {
    /* XP2 assembly
    0x2705dc0: push   r15
    0x2705dc2: push   r14
    0x2705dc4: push   rbx
    0x2705dc5: sub    rsp,0x10
    0x2705dc9: mov    rbx,rsi
    0x2705dcc: mov    r14,rdi
    0x2705dcf: test   r14,r14
    0x2705dd2: je     2705e4e
    0x2705dd4: mov    rdi,r14
    0x2705dd7: call   1e809c0 <GameCore::AI::CityBuild::GetCity() const@plt>
    0x2705ddc: mov    rdi,rax
    0x2705ddf: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2705de4: mov    DWORD PTR [rbx],eax
    0x2705de6: lea    r15,[rsp+0x8]
    0x2705deb: xor    esi,esi
    0x2705ded: mov    rdi,r15
    0x2705df0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2705df5: lea    rcx,[rbx+0x8]
    0x2705df9: lea    r8,[rbx+0x20]
    0x2705dfd: lea    r9,[rbx+0x38]
    0x2705e01: lea    r10,[rbx+0x50]
    0x2705e05: lea    rax,[rbx+0x68]
    0x2705e09: mov    esi,0x3
    0x2705e0e: mov    rdi,r14
    0x2705e11: mov    rdx,r15
    0x2705e14: push   rax
    0x2705e15: push   r10
    0x2705e17: call   1f26010 <GameCore::AI::CityBuild::GetBestImprovements(int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2705e1c: add    rsp,0x10
    0x2705e20: mov    r15,rsp
    0x2705e23: xor    esi,esi
    0x2705e25: mov    rdi,r15
    0x2705e28: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2705e2d: mov    rcx,rbx
    0x2705e30: sub    rcx,0xffffffffffffff80
    0x2705e34: add    rbx,0x98
    0x2705e3b: mov    esi,0x3
    0x2705e40: mov    rdi,r14
    0x2705e43: mov    rdx,r15
    0x2705e46: mov    r8,rbx
    0x2705e49: call   1f097d0 <GameCore::AI::CityBuild::GetBestQueueItems(unsigned int, FixedPointT<8u>, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2705e4e: add    rsp,0x10
    0x2705e52: pop    rbx
    0x2705e53: pop    r14
    0x2705e55: pop    r15
    0x2705e57: ret
    */
    throw "TODO: reconstruct 0x2705dc0";
}
// XP2 pending 0x276d640
const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetBuildUnits() const {
    /* XP2 assembly
    0x276d640: lea    rax,[rdi+0x10]
    0x276d644: ret
    */
    throw "TODO: reconstruct 0x276d640";
}
// XP2 pending 0x276d650
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetBuilderIndices() const {
    /* XP2 assembly
    0x276d650: lea    rax,[rdi+0x28]
    0x276d654: ret
    */
    throw "TODO: reconstruct 0x276d650";
}
// XP2 pending 0x276d680
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetRecommendedImprovementSpots() const {
    /* XP2 assembly
    0x276d680: lea    rax,[rdi+0x40]
    0x276d684: ret
    */
    throw "TODO: reconstruct 0x276d680";
}
// XP2 pending 0x276d670
const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetRecommendedImprovements() const {
    /* XP2 assembly
    0x276d670: lea    rax,[rdi+0x58]
    0x276d674: ret
    */
    throw "TODO: reconstruct 0x276d670";
}
// XP2 pending 0x276d660
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetRecommendedImprovementScores() const {
    /* XP2 assembly
    0x276d660: lea    rax,[rdi+0x70]
    0x276d664: ret
    */
    throw "TODO: reconstruct 0x276d660";
}
// XP2 pending 0x276d6d0
const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetBuildRecommendations() const {
    /* XP2 assembly
    0x276d6d0: lea    rax,[rdi+0x88]
    0x276d6d7: ret
    */
    throw "TODO: reconstruct 0x276d6d0";
}
// XP2 pending 0x276d6c0
const Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::Cache::AI::CityBuild::GetBuildRecommendationScores() const {
    /* XP2 assembly
    0x276d6c0: lea    rax,[rdi+0xa0]
    0x276d6c7: ret
    */
    throw "TODO: reconstruct 0x276d6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::AI::CityBuild::Values
// XP2 pending 0x2705e70
GameCore::Cache::AI::CityBuild::Values::Values() {
    /* XP2 assembly
    0x2705e70: jmp    1f95b40 <GameCore::AiCityBuild::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2705e70";
}
// XP2 pending 0x2705e80
GameCore::Cache::AI::CityBuild::Values::~Values() {
    /* XP2 assembly
    0x2705e80: jmp    1f13ea0 <GameCore::AiCityBuild::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2705e80";
}
// XP2 pending 0x2705e90
GameCore::Cache::AI::CityBuild::Values & GameCore::Cache::AI::CityBuild::Values::operator=(const GameCore::Cache::AI::CityBuild::Values &) {
    /* XP2 assembly
    0x2705e90: push   rbx
    0x2705e91: mov    rbx,rdi
    0x2705e94: call   1f74e60 <GameCore::AiCityBuild::Reflection::Variants1::operator=(GameCore::AiCityBuild::Reflection::Variants1 const&)@plt>
    0x2705e99: mov    rax,rbx
    0x2705e9c: pop    rbx
    0x2705e9d: ret
    */
    throw "TODO: reconstruct 0x2705e90";
}
// XP2 pending 0x27c7340
GameCore::Cache::AI::CityBuild::Values::Values(GameCore::Cache::AI::CityBuild::Values &&) {
    /* XP2 assembly
    0x27c7340: jmp    1f5c080 <GameCore::AiCityBuild::Reflection::Variants1::Variants1(GameCore::AiCityBuild::Reflection::Variants1&&)@plt>
    */
    throw "TODO: reconstruct 0x27c7340";
}
// XP2 pending 0x27c8400
GameCore::Cache::AI::CityBuild::Values::Values(const GameCore::Cache::AI::CityBuild::Values &) {
    /* XP2 assembly
    0x27c8400: jmp    1e9c820 <GameCore::AiCityBuild::Reflection::Variants1::Variants1(GameCore::AiCityBuild::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x27c8400";
}
#endif // XP2 scaffold
