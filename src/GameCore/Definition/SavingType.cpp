#include "GameCore/Definition/SavingType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char* savingType) {
    m_SavingType = savingType ? savingType : "";
    m_SavingTypeHash = savingType ? GameCore::Utilities::MakeHash(savingType) : 0;
}

// Linux XP2 RVA 0x226dbc0
SavingType::SavingType() = default;

// Linux XP2 RVA 0x2280170
// Linux XP2 RVA 0x22801a0
SavingType::~SavingType() = default;

// Linux XP2 RVA 0x231e1c0
void SavingType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e1f0
const char* SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210d560
    [[nodiscard]] std::int32_t SavingType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226dc00
    void SavingType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x210d550
    [[nodiscard]] std::uint32_t SavingType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x23020d0
    void SavingType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x23025f0
    [[nodiscard]] std::uint32_t SavingType::GetTypeHash() const { return m_SavingTypeHash; }

}
