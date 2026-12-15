#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae50
void GovernmentBonusName::SetGovernmentBonusType(const char* governmentBonusType) {
    m_GovernmentBonusType = governmentBonusType ? governmentBonusType : "";
    m_GovernmentBonusTypeHash = governmentBonusType ? GameCore::Utilities::MakeHash(governmentBonusType) : 0;
}

// Linux XP2 RVA 0x2236300
GovernmentBonusName::GovernmentBonusName() = default;

// Linux XP2 RVA 0x227c5b0
// Linux XP2 RVA 0x227c5e0
GovernmentBonusName::~GovernmentBonusName() = default;

// Linux XP2 RVA 0x231c3d0
void GovernmentBonusName::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c400
const char* GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2236340
    void GovernmentBonusName::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d2800
    void GovernmentBonusName::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x295c9c0
    [[nodiscard]] std::uint32_t GovernmentBonusName::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22d2d30
    [[nodiscard]] std::uint32_t GovernmentBonusName::GetTypeHash() const { return m_GovernmentBonusTypeHash; }

}
