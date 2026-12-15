#include "GameCore/Definition/CommemorationModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
}

// Linux XP2 RVA 0x21f04b0
void CommemorationModifiers::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x222a920
CommemorationModifiers::CommemorationModifiers() = default;

// Linux XP2 RVA 0x227a1b0
// Linux XP2 RVA 0x227a1e0
CommemorationModifiers::~CommemorationModifiers() = default;

// Linux XP2 RVA 0x231b4c0
void CommemorationModifiers::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228b420
    [[nodiscard]] std::int32_t CommemorationModifiers::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222a980
    void CommemorationModifiers::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b9650
    void CommemorationModifiers::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
