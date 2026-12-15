#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221efb0
void Visibility::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char* visibilityType) {
    m_VisibilityType = visibilityType ? visibilityType : "";
    m_VisibilityTypeHash = visibilityType ? GameCore::Utilities::MakeHash(visibilityType) : 0;
}

// Linux XP2 RVA 0x2277750
Visibility::Visibility() = default;

// Linux XP2 RVA 0x2281cb0
// Linux XP2 RVA 0x2281ce0
Visibility::~Visibility() = default;

// Linux XP2 RVA 0x231f2c0
void Visibility::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f2f0
const char* Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c650
    [[nodiscard]] std::int32_t Visibility::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22777b0
    void Visibility::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23178b0
    void Visibility::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2317de0
    [[nodiscard]] std::uint32_t Visibility::GetTypeHash() const { return m_VisibilityTypeHash; }

    // Linux XP2 RVA 0x22777c0
    void Visibility::SetIsRevealAgendas(bool revealAgendas) { m_RevealAgendas = revealAgendas; }

    // Linux XP2 RVA 0x29fba50
    [[nodiscard]] std::uint32_t Visibility::GetCollectionIndex() const { return m_CollectionIndex; }

}
