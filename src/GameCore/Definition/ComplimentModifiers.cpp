#include "GameCore/Definition/ComplimentModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0a90
void ComplimentModifiers::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
}

// Linux XP2 RVA 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x222af10
ComplimentModifiers::ComplimentModifiers() = default;

// Linux XP2 RVA 0x227a320
// Linux XP2 RVA 0x227a350
ComplimentModifiers::~ComplimentModifiers() = default;

// Linux XP2 RVA 0x231b530
void ComplimentModifiers::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228b7a0
    [[nodiscard]] std::int32_t ComplimentModifiers::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222af70
    void ComplimentModifiers::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ba170
    void ComplimentModifiers::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
