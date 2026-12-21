#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226e570
void GameCore::Definition::StartBiasFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226e580
void GameCore::Definition::StartBiasFeature::SetTier(int32 tier) {
    this->m_Tier = tier;
}

// Linux XP2 RVA 0x228a220
int32 GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x23054a0
void GameCore::Definition::StartBiasFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c00
void StartBiasFeature::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217c40
void StartBiasFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}

// Linux XP2 RVA 0x231e450
void StartBiasFeature::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2320f90
void StartBiasFeature::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }

// Linux XP2 RVA 0x2320fc0
void StartBiasFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }

// Linux XP2 RVA 0x226e510
StartBiasFeature::StartBiasFeature() = default;

// Linux XP2 RVA 0x2280450
// Linux XP2 RVA 0x2280480
StartBiasFeature::~StartBiasFeature() = default;

} // namespace GameCore::Definition
