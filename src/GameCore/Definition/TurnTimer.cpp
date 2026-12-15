#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aca0
void TurnTimer::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221acc0
void TurnTimer::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221ace0
void TurnTimer::SetTurnTimerType(const char* turnTimerType) {
    m_TurnTimerType = turnTimerType ? turnTimerType : "";
    m_TurnTimerTypeHash = turnTimerType ? GameCore::Utilities::MakeHash(turnTimerType) : 0;
}

// Linux XP2 RVA 0x2273220
TurnTimer::TurnTimer() = default;

// Linux XP2 RVA 0x22810e0
// Linux XP2 RVA 0x2281120
TurnTimer::~TurnTimer() = default;

// Linux XP2 RVA 0x231ebe0
void TurnTimer::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ec10
const char* TurnTimer::GetTypeName() const {
    return m_TurnTimerType.c_str();
}

// Linux XP2 RVA 0x2c85530
const char* TurnTimer::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22732a0
    void TurnTimer::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230e680
    void TurnTimer::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x230ebb0
    [[nodiscard]] std::uint32_t TurnTimer::GetTypeHash() const { return m_TurnTimerTypeHash; }

}
