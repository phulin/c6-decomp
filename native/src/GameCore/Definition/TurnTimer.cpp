#include "String/BasicT.inl"
#include "GameCore/Definition/TurnTimer.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22732a0
void GameCore::Definition::TurnTimer::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x230e680
void GameCore::Definition::TurnTimer::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230ebb0
uint32 GameCore::Definition::TurnTimer::GetTypeHash() const {
    return m_TurnTimerTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aca0
void TurnTimer::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221acc0
void TurnTimer::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221ace0
void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    if (turnTimerType) {
        m_TurnTimerType = turnTimerType;
        m_TurnTimerTypeHash = GameCore::Utilities::MakeHash(turnTimerType);
    } else {
        m_TurnTimerType.Empty();
        m_TurnTimerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ebe0
void TurnTimer::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ec10
const char * TurnTimer::GetTypeName() const {
    return m_TurnTimerType.c_str();
}

// Linux XP2 RVA 0x2c85530
const char * TurnTimer::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2273220
TurnTimer::TurnTimer() = default;

// Linux XP2 RVA 0x22810e0
// Linux XP2 RVA 0x2281120
TurnTimer::~TurnTimer() = default;

} // namespace GameCore::Definition
