#include "GameCore/Definition/War.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f5b0
void War::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221f610
void War::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x221f670
void War::SetWarType(const char* warType) {
    m_WarType = warType ? warType : "";
    m_WarTypeHash = warType ? GameCore::Utilities::MakeHash(warType) : 0;
}

// Linux XP2 RVA 0x22779e0
War::War() = default;

// Linux XP2 RVA 0x2281df0
// Linux XP2 RVA 0x2281e30
War::~War() = default;

// Linux XP2 RVA 0x231f3e0
void War::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f410
const char* War::GetTypeName() const {
    return m_WarType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2277a60
    void War::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295d020
    [[nodiscard]] std::uint32_t War::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2319130
    void War::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2319660
    [[nodiscard]] std::uint32_t War::GetTypeHash() const { return m_WarTypeHash; }

    // Linux XP2 RVA 0x2c6db10
    [[nodiscard]] std::uint32_t War::GetWarTypeHash() const { return m_WarTypeHash; }

}
