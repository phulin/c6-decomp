#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI {

// XP2 pending 0x20afff0
AutoVariableString EspionageCityAnalysis::toString() const {
    /* XP2 assembly
    0x20afff0: push   rbp
    0x20afff1: push   r15
    0x20afff3: push   r14
    0x20afff5: push   rbx
    0x20afff6: push   rax
    0x20afff7: mov    rbx,rsi
    0x20afffa: mov    r14,rdi
    0x20afffd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20b0002: mov    esi,0x40
    0x20b0007: mov    rdi,r14
    0x20b000a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20b000f: mov    rdi,rbx
    0x20b0012: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20b0017: mov    ebp,eax
    0x20b0019: mov    rdi,rbx
    0x20b001c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x20b0021: mov    ecx,eax
    0x20b0023: lea    rsi,[rip+0xd59f39]        # 2e09f63 <typeinfo name for GameCore::AI::Espionage::InitializeSignals()::$_9+0x33>
    0x20b002a: xor    eax,eax
    0x20b002c: mov    rdi,r14
    0x20b002f: mov    edx,ebp
    0x20b0031: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20b0036: add    rbx,0x8
    0x20b003a: xor    ebp,ebp
    0x20b003c: lea    r15,[rip+0xd7c721]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x20b0043: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20b0050: test   rbp,rbp
    0x20b0053: je     20b0060
    0x20b0055: mov    rdi,r14
    0x20b0058: mov    rsi,r15
    0x20b005b: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20b0060: mov    rdi,r14
    0x20b0063: mov    rsi,rbx
    0x20b0066: call   1e51ec0 <operator<<(AutoVariableString&, FixedPointT<8u> const&)@plt>
    0x20b006b: add    rbp,0x1
    0x20b006f: add    rbx,0x4
    0x20b0073: cmp    rbp,0xb
    0x20b0077: jb     20b0050
    0x20b0079: mov    rax,r14
    0x20b007c: add    rsp,0x8
    0x20b0080: pop    rbx
    0x20b0081: pop    r14
    0x20b0083: pop    r15
    0x20b0085: pop    rbp
    0x20b0086: ret
    0x20b0087: jmp    20b0089
    0x20b0089: mov    rbx,rax
    0x20b008c: mov    rdi,r14
    0x20b008f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20b0094: mov    rdi,rbx
    0x20b0097: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20afff0);
}

// Linux XP2 RVA 0x20b00a0
EspionageCityAnalysis::EspionageCityAnalysis() = default;

// Linux XP2 RVA 0x20b00e0
void EspionageCityAnalysis::Initialize(GameCore::Player::CityID cityId, int numCaptures) {
    m_cityId = cityId;
    for (auto& value : m_actionValues) value = FixedPoint{-9999};
    m_numCaptures = numCaptures;
}

// Linux XP2 RVA 0x20b3da0
const GameCore::Player::CityID & EspionageCityAnalysis::GetCity() const {
    return m_cityId;
}

// Linux XP2 RVA 0x20b42a0
GameCore::FixedPoint EspionageCityAnalysis::GetBaseScoreFor(GameCore::AI::EspionageAct action) const {
    return m_actionValues[static_cast<int>(action)];
}

// Linux XP2 RVA 0x20b42d0
GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::begin() const {
    return std::begin(m_actionValues);
}

// Linux XP2 RVA 0x20b42e0
GameCore::AI::EspionageCityAnalysis::const_iterator EspionageCityAnalysis::end() const {
    return std::end(m_actionValues);
}

// Linux XP2 RVA 0x20b6680
EspionageCityAnalysis::EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&) = default;

} // namespace GameCore::AI
