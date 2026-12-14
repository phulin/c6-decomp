#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2705d70
CityBuild::CityBuild(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2705d80
CityBuild::~CityBuild() = default;

// XP2 pending 0x2705d90
void CityBuild::Initialize(const GameCore::AI::CityBuild * pkCityAi, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x2705d90: xor    edx,edx
    0x2705d92: jmp    1ea0fa0 <GameCore::Cache::AI::CityBuild::Update(GameCore::AI::CityBuild const*, bool)@plt>
    */
    xp2::unimplemented(0x2705d90);
}

// XP2 pending 0x2705da0
void CityBuild::Update(const GameCore::AI::CityBuild * pkCityAi, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2705da0: lea    rax,[rdi+0x8]
    0x2705da4: mov    rdi,rsi
    0x2705da7: mov    rsi,rax
    0x2705daa: jmp    1ee6f50 <GameCore::Cache::AI::CityBuild::Fill(GameCore::AI::CityBuild const*, GameCore::Cache::AI::CityBuild::Values&)@plt>
    */
    xp2::unimplemented(0x2705da0);
}

// Linux XP2 RVA 0x2705db0
void CityBuild::Uninitialize() {}

// XP2 pending 0x2705dc0
void CityBuild::Fill(const GameCore::AI::CityBuild * pkCityAi, CityBuild::Values & kValues) {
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
    xp2::unimplemented(0x2705dc0);
}

// Linux XP2 RVA 0x2705e60
void CityBuild::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kCityAi.m_kValues;
}

// Linux XP2 RVA 0x276d640
const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetBuildUnits() const {
    return m_kValues.m_kVariants.BuildUnitHashes;
}

// Linux XP2 RVA 0x276d650
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetBuilderIndices() const {
    return m_kValues.m_kVariants.BuilderStartingIndices;
}

// Linux XP2 RVA 0x276d660
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetRecommendedImprovementScores() const {
    return m_kValues.m_kVariants.BestImprovementScores;
}

// Linux XP2 RVA 0x276d670
const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetRecommendedImprovements() const {
    return m_kValues.m_kVariants.BestImprovementHashes;
}

// Linux XP2 RVA 0x276d680
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetRecommendedImprovementSpots() const {
    return m_kValues.m_kVariants.BestImprovementSpots;
}

// Linux XP2 RVA 0x276d6c0
const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetBuildRecommendationScores() const {
    return m_kValues.m_kVariants.BuildRecommendationScores;
}

// Linux XP2 RVA 0x276d6d0
const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> & CityBuild::GetBuildRecommendations() const {
    return m_kValues.m_kVariants.BuildRecommendationHashes;
}

} // namespace GameCore::Cache::AI
