#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c640
void UnitAiType::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? GameCore::Utilities::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x22755f0
UnitAiType::UnitAiType() = default;

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

// Linux XP2 RVA 0x231ef20
void UnitAiType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ef50
const char* UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2324d90
    [[nodiscard]] std::int32_t UnitAiType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2275650
    void UnitAiType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x214f220
    [[nodiscard]] std::uint32_t UnitAiType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2312b80
    void UnitAiType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21a6270
    [[nodiscard]] std::uint32_t UnitAiType::GetTypeHash() const { return m_AiTypeHash; }

    // Linux XP2 RVA 0x2159a40
    [[nodiscard]] std::uint32_t UnitAiType::GetAiTypeHash() const { return m_AiTypeHash; }

    // Linux XP2 RVA 0x21c1410
    [[nodiscard]] std::optional<bool> UnitAiType::IsPriority() const { return m_Priority; }

    // Linux XP2 RVA 0x2275660
    void UnitAiType::SetIsPriority(const std::optional<bool>& priority) { m_Priority = priority; }

    // Linux XP2 RVA 0x2275670
    void UnitAiType::SetTypeValue(const std::optional<std::int32_t>& typeValue) { m_TypeValue = typeValue; }

}
