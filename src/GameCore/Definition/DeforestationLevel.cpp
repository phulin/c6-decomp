#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f20e0
void DeforestationLevel::SetDeforestationType(const char* deforestationType) {
    m_DeforestationType = deforestationType ? deforestationType : "";
    m_DeforestationTypeHash = deforestationType ? GameCore::Utilities::MakeHash(deforestationType) : 0;
}

// Linux XP2 RVA 0x21f2120
void DeforestationLevel::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f2140
void DeforestationLevel::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x222b730
DeforestationLevel::DeforestationLevel() = default;

// Linux XP2 RVA 0x227a580
// Linux XP2 RVA 0x227a5c0
DeforestationLevel::~DeforestationLevel() = default;

// Linux XP2 RVA 0x231b720
void DeforestationLevel::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b750
const char* DeforestationLevel::GetTypeName() const {
    return m_DeforestationType.c_str();
}

// Linux XP2 RVA 0x295e590
const char* DeforestationLevel::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222b7b0
    void DeforestationLevel::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bcb50
    void DeforestationLevel::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22bd080
    [[nodiscard]] std::uint32_t DeforestationLevel::GetTypeHash() const { return m_DeforestationTypeHash; }

    // Linux XP2 RVA 0x222b7c0
    void DeforestationLevel::SetDeforestationPointsPerTurn(std::int32_t deforestationPointsPerTurn) { m_DeforestationPointsPerTurn = deforestationPointsPerTurn; }

    // Linux XP2 RVA 0x222b7d0
    void DeforestationLevel::SetMaxDeforestationPercent(std::int32_t maxDeforestationPercent) { m_MaxDeforestationPercent = maxDeforestationPercent; }

    // Linux XP2 RVA 0x295e420
    [[nodiscard]] std::uint32_t DeforestationLevel::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2974510
    [[nodiscard]] std::int32_t DeforestationLevel::GetDeforestationPointsPerTurn() const { return m_DeforestationPointsPerTurn; }

    // Linux XP2 RVA 0x2974500
    [[nodiscard]] std::int32_t DeforestationLevel::GetMaxDeforestationPercent() const { return m_MaxDeforestationPercent; }

}
