#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x223b9b0
void GameCore::Definition::Improvement_BonusYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223b9c0
void GameCore::Definition::Improvement_BonusYieldChange::SetBonusYieldChange(int32 bonusYieldChange) {
    this->m_BonusYieldChange = bonusYieldChange;
}

// Linux XP2 RVA 0x223b9d0
void GameCore::Definition::Improvement_BonusYieldChange::SetId(int32 id) {
    this->m_Id = id;
}

// Linux XP2 RVA 0x22970b0
int32 GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22de390
void GameCore::Definition::Improvement_BonusYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a41510
int32 GameCore::Definition::Improvement_BonusYieldChange::GetBonusYieldChange() const {
    return m_BonusYieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ffd70
void Improvement_BonusYieldChange::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x21ffd90
void Improvement_BonusYieldChange::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21ffdf0
void Improvement_BonusYieldChange::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ffe50
void Improvement_BonusYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2298a70
void Improvement_BonusYieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298aa0
void Improvement_BonusYieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2298ad0
void Improvement_BonusYieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x2298b00
void Improvement_BonusYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231ca70
void Improvement_BonusYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a414f0
const GameCore::Definition::Yield * Improvement_BonusYieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2a41500
const GameCore::Definition::Technology * Improvement_BonusYieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2a41520
const GameCore::Definition::Civic * Improvement_BonusYieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x223b920
Improvement_BonusYieldChange::Improvement_BonusYieldChange() = default;

// Linux XP2 RVA 0x227d670
// Linux XP2 RVA 0x227d6b0
Improvement_BonusYieldChange::~Improvement_BonusYieldChange() = default;

} // namespace GameCore::Definition
