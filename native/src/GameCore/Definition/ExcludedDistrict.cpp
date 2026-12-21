#include "String/BasicT.inl"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"

// Linux XP2 RVA 0x2233180
void GameCore::Definition::ExcludedDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228e440
int32 GameCore::Definition::ExcludedDistrict::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c9fe0
void GameCore::Definition::ExcludedDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8400
void ExcludedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f8420
void ExcludedDistrict::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x2292890
void ExcludedDistrict::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231bea0
void ExcludedDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2ae4820
const GameCore::Definition::Trait * ExcludedDistrict::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2233120
ExcludedDistrict::ExcludedDistrict() = default;

// Linux XP2 RVA 0x227bb50
// Linux XP2 RVA 0x227bb80
ExcludedDistrict::~ExcludedDistrict() = default;

} // namespace GameCore::Definition
