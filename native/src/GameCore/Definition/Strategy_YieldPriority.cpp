#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x21dd580
int32 GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const {
    return m_PercentageDelta;
}

// Linux XP2 RVA 0x2270750
void GameCore::Definition::Strategy_YieldPriority::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2270760
void GameCore::Definition::Strategy_YieldPriority::SetPercentageDelta(int32 percentageDelta) {
    this->m_PercentageDelta = percentageDelta;
}

// Linux XP2 RVA 0x2309040
void GameCore::Definition::Strategy_YieldPriority::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2321b60
int32 GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd570
const GameCore::Definition::Yield * Strategy_YieldPriority::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21dd590
const GameCore::Definition::PseudoYield * Strategy_YieldPriority::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x2219160
void Strategy_YieldPriority::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x22191c0
void Strategy_YieldPriority::SetStrategyType(const char * strategyType) {
    if (strategyType) m_StrategyType = strategyType;
    else m_StrategyType.Clear();
}

// Linux XP2 RVA 0x2219220
void Strategy_YieldPriority::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}

// Linux XP2 RVA 0x231e7a0
void Strategy_YieldPriority::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321e90
void Strategy_YieldPriority::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

// Linux XP2 RVA 0x2321ec0
void Strategy_YieldPriority::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x22706d0
Strategy_YieldPriority::Strategy_YieldPriority() = default;

// Linux XP2 RVA 0x22809b0
// Linux XP2 RVA 0x22809f0
Strategy_YieldPriority::~Strategy_YieldPriority() = default;

} // namespace GameCore::Definition
