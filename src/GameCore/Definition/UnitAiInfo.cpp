#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char* aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? GameCore::Utilities::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x221c560
void UnitAiInfo::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x2275480
UnitAiInfo::UnitAiInfo() = default;

// Linux XP2 RVA 0x2281530
// Linux XP2 RVA 0x2281560
UnitAiInfo::~UnitAiInfo() = default;

// Linux XP2 RVA 0x231eef0
void UnitAiInfo::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2702be0
const char* UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2323900
    [[nodiscard]] std::int32_t UnitAiInfo::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22754e0
    void UnitAiInfo::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2312870
    void UnitAiInfo::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x216a5e0
    [[nodiscard]] std::uint32_t UnitAiInfo::GetAiTypeHash() const { return m_AiTypeHash; }

    // Linux XP2 RVA 0x21c0ff0
    [[nodiscard]] const UnitAiType* UnitAiInfo::GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }

    // Linux XP2 RVA 0x2324da0
    void UnitAiInfo::SetUnitAiTypeReference(const UnitAiType* unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }

}
