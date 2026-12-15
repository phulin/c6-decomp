#include "GameCore/Definition/MomentDataType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char* momentDataType) {
    m_MomentDataType = momentDataType ? momentDataType : "";
    m_MomentDataTypeHash = momentDataType ? GameCore::Utilities::MakeHash(momentDataType) : 0;
}

// Linux XP2 RVA 0x223f320
MomentDataType::MomentDataType() = default;

// Linux XP2 RVA 0x227e030
// Linux XP2 RVA 0x227e060
MomentDataType::~MomentDataType() = default;

// Linux XP2 RVA 0x231cfa0
void MomentDataType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cfd0
const char* MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223f370
    void MomentDataType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e6cc0
    void MomentDataType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22e71f0
    [[nodiscard]] std::uint32_t MomentDataType::GetTypeHash() const { return m_MomentDataTypeHash; }

    // Linux XP2 RVA 0x223f380
    void MomentDataType::SetName(const std::optional<std::int32_t>& name) { m_Name = name; }

}
