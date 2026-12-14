#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f6260
WMDs::WMDs(GameCore::Cache::Player::Instance* pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27f6270
WMDs::~WMDs() = default;

// XP2 pending 0x27f6280
void WMDs::Initialize(const GameCore::Player::WMDs * pkPlayerWMDs) {
    /* XP2 assembly
    0x27f6280: xor    edx,edx
    0x27f6282: xor    ecx,ecx
    0x27f6284: jmp    1e02a00 <GameCore::Cache::Player::WMDs::Update(GameCore::Player::WMDs const*, bool, bool)@plt>
    */
    xp2::unimplemented(0x27f6280);
}

// XP2 pending 0x27f6290
void WMDs::Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f6290: lea    rax,[rdi+0x8]
    0x27f6294: mov    rdi,rsi
    0x27f6297: mov    rsi,rax
    0x27f629a: jmp    1e1b800 <GameCore::Cache::Player::WMDs::Fill(GameCore::Player::WMDs const*, GameCore::Cache::Player::WMDs::Values&)@plt>
    */
    xp2::unimplemented(0x27f6290);
}

// Linux XP2 RVA 0x27f62a0
void WMDs::Uninitialize() {}

// XP2 pending 0x27f62b0
void WMDs::Fill(const GameCore::Player::WMDs * pkPlayerWMDs, WMDs::Values & kValues) {
    /* XP2 assembly
    0x27f62b0: push   rbp
    0x27f62b1: push   r14
    0x27f62b3: push   rbx
    0x27f62b4: mov    rbx,rsi
    0x27f62b7: mov    r14,rdi
    0x27f62ba: call   1f84460 <GameCore::Player::WMDs::GetWMDListSize() const@plt>
    0x27f62bf: mov    ebp,eax
    0x27f62c1: mov    esi,ebp
    0x27f62c3: mov    rdi,rbx
    0x27f62c6: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27f62cb: mov    rdi,rbx
    0x27f62ce: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27f62d3: mov    rdi,r14
    0x27f62d6: mov    rsi,rax
    0x27f62d9: mov    edx,ebp
    0x27f62db: pop    rbx
    0x27f62dc: pop    r14
    0x27f62de: pop    rbp
    0x27f62df: jmp    1f22a00 <GameCore::Player::WMDs::GetWMDCounts(int*, unsigned int) const@plt>
    */
    xp2::unimplemented(0x27f62b0);
}

// Linux XP2 RVA 0x27f62f0
void WMDs::Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry& kEventData) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27f6300
int WMDs::GetWeaponCount(GameCore::WMDTypes eType) const {
    const int index = static_cast<int>(eType);
    return index == -1 ? -1 : m_kValues.m_aiWMDs[index];
}

// Linux XP2 RVA 0x27f6320
bool WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    const int index = static_cast<int>(eWMD);
    return index != -1 && m_kValues.m_aiWMDs[index] > 0;
}

// Linux XP2 RVA 0x27f6340
WMDs::Values::Values() = default;

// Linux XP2 RVA 0x27f6350
WMDs::Values::~Values() = default;

// Linux XP2 RVA 0x27f6360
WMDs::Values& WMDs::Values::operator=(const WMDs::Values&) = default;

// Linux XP2 RVA 0x27f6d30
WMDs::Values::Values(WMDs::Values&&) = default;

// Linux XP2 RVA 0x27f7320
WMDs::Values::Values(const WMDs::Values&) = default;

} // namespace GameCore::Cache::Player
