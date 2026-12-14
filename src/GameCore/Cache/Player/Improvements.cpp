#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Entry.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dc9d0
Improvements::Improvements(GameCore::Cache::Player::Instance* pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27dc9e0
Improvements::~Improvements() = default;

// XP2 pending 0x27dc9f0
void Improvements::Initialize(const GameCore::Player::Improvements * pkPlayerImprovements) {
    /* XP2 assembly
    0x27dc9f0: xor    edx,edx
    0x27dc9f2: xor    ecx,ecx
    0x27dc9f4: jmp    1e87c20 <GameCore::Cache::Player::Improvements::Update(GameCore::Player::Improvements const*, bool, bool)@plt>
    */
    xp2::unimplemented(0x27dc9f0);
}

// XP2 pending 0x27dca00
void Improvements::Update(const GameCore::Player::Improvements * pkPlayerImprovements, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27dca00: lea    rax,[rdi+0x8]
    0x27dca04: mov    rdi,rsi
    0x27dca07: mov    rsi,rax
    0x27dca0a: jmp    1f5f9b0 <GameCore::Cache::Player::Improvements::Fill(GameCore::Player::Improvements const*, GameCore::Cache::Player::Improvements::Values&)@plt>
    */
    xp2::unimplemented(0x27dca00);
}

// XP2 pending 0x27dca10
void Improvements::Uninitialize() {
    /* XP2 assembly
    0x27dca10: ret
    */
    xp2::unimplemented(0x27dca10);
}

// XP2 pending 0x27dca20
void Improvements::Fill(const GameCore::Player::Improvements * pkPlayerImprovements, Improvements::Values & kValues) {
    /* XP2 assembly
    0x27dca20: push   rbp
    0x27dca21: push   r14
    0x27dca23: push   rbx
    0x27dca24: mov    rbx,rsi
    0x27dca27: mov    r14,rdi
    0x27dca2a: call   1e11540 <GameCore::Player::Improvements::GetImprovementPlotListSize() const@plt>
    0x27dca2f: mov    ebp,eax
    0x27dca31: mov    esi,ebp
    0x27dca33: mov    rdi,rbx
    0x27dca36: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27dca3b: mov    rdi,rbx
    0x27dca3e: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27dca43: mov    rdi,r14
    0x27dca46: mov    rsi,rax
    0x27dca49: mov    edx,ebp
    0x27dca4b: pop    rbx
    0x27dca4c: pop    r14
    0x27dca4e: pop    rbp
    0x27dca4f: jmp    1f5be40 <GameCore::Player::Improvements::GetImprovementPlots(int*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x27dca20);
}

// Linux XP2 RVA 0x27dca60
void Improvements::Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry& kEventData) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27dca70
void Improvements::GetImprovementPlots(Improvements::ImprovementLocationArray& kImprovements) const {
    const auto& plots = m_kValues.m_aiImprovements;
    for (unsigned int i = 0; i < plots.size(); ++i)
        kImprovements.push_back(plots[i]);
}

// Linux XP2 RVA 0x27dcac0
Improvements::Values::Values() = default;

// Linux XP2 RVA 0x27dcad0
Improvements::Values::~Values() = default;

// Linux XP2 RVA 0x27dcae0
Improvements::Values& Improvements::Values::operator=(const Improvements::Values&) = default;

// Linux XP2 RVA 0x27dd4f0
Improvements::Values::Values(Improvements::Values&&) = default;

// Linux XP2 RVA 0x27ddae0
Improvements::Values::Values(const Improvements::Values&) = default;

} // namespace GameCore::Cache::Player
