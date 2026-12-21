#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d5e60
uint32 GameCore::Definition::Improvement_Tourism::GetTourismSourceHash() const {
    return m_TourismSourceHash;
}

// Linux XP2 RVA 0x21d5e70
int32 GameCore::Definition::Improvement_Tourism::GetScalingFactor() const {
    return m_ScalingFactor;
}

// Linux XP2 RVA 0x223c150
void GameCore::Definition::Improvement_Tourism::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223c160
void GameCore::Definition::Improvement_Tourism::SetScalingFactor(int32 scalingFactor) {
    this->m_ScalingFactor = scalingFactor;
}

// Linux XP2 RVA 0x2288860
int32 GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22df1e0
void GameCore::Definition::Improvement_Tourism::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22df710
uint32 GameCore::Definition::Improvement_Tourism::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6290
const GameCore::Definition::Improvement * Improvement_Tourism::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x2200270
void Improvement_Tourism::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200310
void Improvement_Tourism::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2200370
void Improvement_Tourism::SetTourismSource(const char * tourismSource) {
    if (tourismSource) {
        m_TourismSource = tourismSource;
        m_TourismSourceHash = GameCore::Utilities::MakeHash(tourismSource);
    } else {
        m_TourismSource.Empty();
        m_TourismSourceHash = 0;
    }
}

// Linux XP2 RVA 0x2298bd0
void Improvement_Tourism::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298c00
void Improvement_Tourism::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2298c30
void Improvement_Tourism::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x231caf0
void Improvement_Tourism::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cb20
const char * Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x28831d0
const GameCore::Definition::Civic * Improvement_Tourism::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x28831e0
const GameCore::Definition::Technology * Improvement_Tourism::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x223c0c0
Improvement_Tourism::Improvement_Tourism() = default;

// Linux XP2 RVA 0x227d770
// Linux XP2 RVA 0x227d7b0
Improvement_Tourism::~Improvement_Tourism() = default;

} // namespace GameCore::Definition
