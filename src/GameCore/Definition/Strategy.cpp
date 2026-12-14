#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ddea0
const char* Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}

// Linux XP2 RVA 0x2218bc0
void Strategy::SetStrategyType(const char* strategyType) {
    m_StrategyType = strategyType ? strategyType : "";
    m_StrategyTypeHash = strategyType ? GameCore::Utilities::MakeHash(strategyType) : 0;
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

// Linux XP2 RVA 0x231e710
void Strategy::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e740
const char* Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

} // namespace GameCore::Definition
