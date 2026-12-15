#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char* civUniqueDistrictType) {
    m_CivUniqueDistrictType = civUniqueDistrictType ? civUniqueDistrictType : "";
    m_CivUniqueDistrictTypeHash = civUniqueDistrictType ? GameCore::Utilities::MakeHash(civUniqueDistrictType) : 0;
}

// Linux XP2 RVA 0x21f5360
void DistrictReplace::SetReplacesDistrictType(const char* replacesDistrictType) {
    m_ReplacesDistrictType = replacesDistrictType ? replacesDistrictType : "";
}

// Linux XP2 RVA 0x222ffb0
DistrictReplace::DistrictReplace() = default;

// Linux XP2 RVA 0x227b0a0
// Linux XP2 RVA 0x227b0d0
DistrictReplace::~DistrictReplace() = default;

// Linux XP2 RVA 0x231bb40
void DistrictReplace::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb70
const char* DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228f240
    [[nodiscard]] std::int32_t DistrictReplace::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2230010
    void DistrictReplace::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c4d90
    void DistrictReplace::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x228f9d0
    void DistrictReplace::SetBaseDistrictReference(const District* baseDistrictReference) { m_BaseDistrictReference = baseDistrictReference; }

    // Linux XP2 RVA 0x228fa00
    void DistrictReplace::SetReplacementDistrictReference(const District* replacementDistrictReference) { m_ReplacementDistrictReference = replacementDistrictReference; }

    // Linux XP2 RVA 0x20dd960
    [[nodiscard]] const District* DistrictReplace::GetBaseDistrictReference() const { return m_BaseDistrictReference; }

    // Linux XP2 RVA 0x20f32b0
    [[nodiscard]] const District* DistrictReplace::GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }

    // Linux XP2 RVA 0x2baaff0
    [[nodiscard]] const char* DistrictReplace::GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }

    // Linux XP2 RVA 0x2939440
    [[nodiscard]] std::uint32_t DistrictReplace::GetCivUniqueDistrictTypeHash() const { return m_CivUniqueDistrictTypeHash; }

    // Linux XP2 RVA 0x22c52c0
    [[nodiscard]] std::uint32_t DistrictReplace::GetTypeHash() const { return m_CivUniqueDistrictTypeHash; }

}
