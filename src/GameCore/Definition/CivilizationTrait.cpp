#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0130
void CivilizationTrait::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x21f0170
void CivilizationTrait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
    m_TraitTypeHash = traitType ? GameCore::Utilities::MakeHash(traitType) : 0;
}

// Linux XP2 RVA 0x222a7f0
CivilizationTrait::CivilizationTrait() = default;

// Linux XP2 RVA 0x227a0f0
// Linux XP2 RVA 0x227a120
CivilizationTrait::~CivilizationTrait() = default;

// Linux XP2 RVA 0x231b430
void CivilizationTrait::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x263d5b0
const char* CivilizationTrait::GetTraitType() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d600
const char* CivilizationTrait::GetCivilizationType() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222a850
    void CivilizationTrait::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b8b20
    void CivilizationTrait::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x263d6a0
    [[nodiscard]] std::uint32_t CivilizationTrait::GetCivilizationTypeHash() const { return m_CivilizationTypeHash; }

    // Linux XP2 RVA 0x263d680
    [[nodiscard]] std::uint32_t CivilizationTrait::GetTraitTypeHash() const { return m_TraitTypeHash; }

}
