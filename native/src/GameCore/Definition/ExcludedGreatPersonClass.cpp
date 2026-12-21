#include "String/BasicT.inl"
#include "GameCore/Definition/ExcludedGreatPersonClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Trait.hpp"

// Linux XP2 RVA 0x22332f0
void GameCore::Definition::ExcludedGreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22928d0
int32 GameCore::Definition::ExcludedGreatPersonClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ca2e0
void GameCore::Definition::ExcludedGreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8510
void ExcludedGreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x21f8530
void ExcludedGreatPersonClass::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x22928f0
void ExcludedGreatPersonClass::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x231beb0
void ExcludedGreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x29d3cf0
const GameCore::Definition::Trait * ExcludedGreatPersonClass::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2233290
ExcludedGreatPersonClass::ExcludedGreatPersonClass() = default;

// Linux XP2 RVA 0x227bba0
// Linux XP2 RVA 0x227bbd0
ExcludedGreatPersonClass::~ExcludedGreatPersonClass() = default;

} // namespace GameCore::Definition
