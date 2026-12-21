#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Technology.hpp"

// Linux XP2 RVA 0x223cb70
void GameCore::Definition::Improvement_ValidFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2298dc0
int32 GameCore::Definition::Improvement_ValidFeature::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e02f0
void GameCore::Definition::Improvement_ValidFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a3e4f0
uint32 GameCore::Definition::Improvement_ValidFeature::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22008d0
void Improvement_ValidFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x22008f0
void Improvement_ValidFeature::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2298de0
void Improvement_ValidFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }

// Linux XP2 RVA 0x2298e10
void Improvement_ValidFeature::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2298e40
void Improvement_ValidFeature::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x231cb60
void Improvement_ValidFeature::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a3e500
const char * Improvement_ValidFeature::GetFeatureType() const { return m_FeatureType.c_str(); }

// Linux XP2 RVA 0x2a3e510
const char * Improvement_ValidFeature::GetImprovementType() const { return m_ImprovementType.c_str(); }

// Linux XP2 RVA 0x2a3e520
const GameCore::Definition::Civic * Improvement_ValidFeature::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x2a3e530
const GameCore::Definition::Technology * Improvement_ValidFeature::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2a3e540
const char * Improvement_ValidFeature::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a3e570
const char * Improvement_ValidFeature::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x223cae0
Improvement_ValidFeature::Improvement_ValidFeature() = default;

// Linux XP2 RVA 0x227d8c0
// Linux XP2 RVA 0x227d900
Improvement_ValidFeature::~Improvement_ValidFeature() = default;

} // namespace GameCore::Definition
