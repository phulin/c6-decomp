#include "GameCore/Definition/Strategy.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ddea0
const char* Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}

// Linux XP2 RVA 0x2218bc0
void Strategy::SetStrategyType(const char* strategyType) {
    m_StrategyType = strategyType ? strategyType : "";
    m_StrategyTypeHash = strategyType ? c6::initialization::MakeHash(strategyType) : 0;
}

// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char* victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.reset();
}

// Linux XP2 RVA 0x226ff60
Strategy::Strategy() = default;

// Linux XP2 RVA 0x2280800
// Linux XP2 RVA 0x2280850
Strategy::~Strategy() = default;

// XP2 pending 0x231e710
void Strategy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e710: push   r14
    0x231e712: push   rbx
    0x231e713: push   rax
    0x231e714: mov    r14,rsi
    0x231e717: mov    rbx,rdi
    0x231e71a: call   1f6db10 <GameCore::Definition::Strategy::GetTypeName() const@plt>
    0x231e71f: mov    rdi,rbx
    0x231e722: mov    rsi,r14
    0x231e725: mov    rdx,rax
    0x231e728: add    rsp,0x8
    0x231e72c: pop    rbx
    0x231e72d: pop    r14
    0x231e72f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e710);
}

// Linux XP2 RVA 0x231e740
const char* Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

} // namespace GameCore::Definition
