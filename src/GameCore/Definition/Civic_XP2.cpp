#include "GameCore/Definition/Civic_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22298e0
Civic_XP2::Civic_XP2() = default;

// Linux XP2 RVA 0x2279cd0
// Linux XP2 RVA 0x2279d00
Civic_XP2::~Civic_XP2() = default;

// Linux XP2 RVA 0x231b2d0
void Civic_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b300
const char* Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22b66d0
    void Civic_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21ef810
    void Civic_XP2::SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
        m_CivicTypeHash = value ? GameCore::Utilities::MakeHash(m_CivicType.c_str()) : 0;
    }

    // Linux XP2 RVA 0x2229930
    void Civic_XP2::SetIsHiddenUntilPrereqComplete(bool value) { m_HiddenUntilPrereqComplete = value; }

    // Linux XP2 RVA 0x2229940
    void Civic_XP2::SetIsRandomPrereqs(bool value) { m_RandomPrereqs = value; }

    // Linux XP2 RVA 0x2a81130
    [[nodiscard]] bool Civic_XP2::IsHiddenUntilPrereqComplete() const { return m_HiddenUntilPrereqComplete; }

    // Linux XP2 RVA 0x297af70
    [[nodiscard]] bool Civic_XP2::IsRandomPrereqs() const { return m_RandomPrereqs; }

    // Linux XP2 RVA 0x22b6c00
    [[nodiscard]] std::uint32_t Civic_XP2::GetTypeHash() const { return m_CivicTypeHash; }

    // Linux XP2 RVA 0x2229920
    void Civic_XP2::SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

}
