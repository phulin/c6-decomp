#include "String/BasicT.inl"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222a850
void GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b8b20
void GameCore::Definition::CivilizationTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x263d680
uint32 GameCore::Definition::CivilizationTrait::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}

// Linux XP2 RVA 0x263d6a0
uint32 GameCore::Definition::CivilizationTrait::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0130
void CivilizationTrait::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0170
void CivilizationTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231b430
void CivilizationTrait::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x263d5b0
const char * CivilizationTrait::GetTraitType() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x263d600
const char * CivilizationTrait::GetCivilizationType() const {
    return m_CivilizationType.c_str();
}

// Linux XP2 RVA 0x222a7f0
CivilizationTrait::CivilizationTrait() = default;

// Linux XP2 RVA 0x227a0f0
// Linux XP2 RVA 0x227a120
CivilizationTrait::~CivilizationTrait() = default;

} // namespace GameCore::Definition
