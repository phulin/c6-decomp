#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb2e0
void Government_XP2::SetGovernmentType(const char* governmentType) {
    m_GovernmentType = governmentType ? governmentType : "";
    m_GovernmentTypeHash = governmentType ? GameCore::Utilities::MakeHash(governmentType) : 0;
}

// Linux XP2 RVA 0x22367f0
Government_XP2::Government_XP2() = default;

// Linux XP2 RVA 0x227c6f0
// Linux XP2 RVA 0x227c720
Government_XP2::~Government_XP2() = default;

// Linux XP2 RVA 0x231c370
void Government_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c3a0
const char* Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2236830
    void Government_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d1fe0
    void Government_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2236840
    void Government_XP2::SetFavor(std::int32_t favor) { m_Favor = favor; }

    // Linux XP2 RVA 0x21d5bf0
    [[nodiscard]] std::int32_t Government_XP2::GetFavor() const { return m_Favor; }

    // Linux XP2 RVA 0x21d6fc0
    [[nodiscard]] std::uint32_t Government_XP2::GetTypeHash() const { return m_GovernmentTypeHash; }

}
