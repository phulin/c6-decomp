#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x213d7a0
const char* TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}

// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char* targetType) {
    m_TargetType = targetType ? targetType : "";
    m_TargetTypeHash = targetType ? GameCore::Utilities::MakeHash(targetType) : 0;
}

// Linux XP2 RVA 0x2270970
TargetType::TargetType() = default;

// Linux XP2 RVA 0x2280a10
// Linux XP2 RVA 0x2280a40
TargetType::~TargetType() = default;

// Linux XP2 RVA 0x231e800
void TargetType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e830
const char* TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22709b0
    void TargetType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2309660
    void TargetType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2169a20
    [[nodiscard]] std::uint32_t TargetType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2169c40
    [[nodiscard]] std::uint32_t TargetType::GetTypeHash() const { return m_TargetTypeHash; }

}
