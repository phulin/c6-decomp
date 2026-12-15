#include "GameCore/Definition/StartBiasFeature.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c00
void StartBiasFeature::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x2217c40
void StartBiasFeature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x226e510
StartBiasFeature::StartBiasFeature() = default;

// Linux XP2 RVA 0x2280450
// Linux XP2 RVA 0x2280480
StartBiasFeature::~StartBiasFeature() = default;

// Linux XP2 RVA 0x231e450
void StartBiasFeature::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228a220
    [[nodiscard]] std::int32_t StartBiasFeature::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226e570
    void StartBiasFeature::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23054a0
    void StartBiasFeature::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226e580
    void StartBiasFeature::SetTier(std::int32_t tier) { m_Tier = tier; }

    // Linux XP2 RVA 0x2320f90
    void StartBiasFeature::SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }

    // Linux XP2 RVA 0x2320fc0
    void StartBiasFeature::SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }

    [[nodiscard]] const Civilization* StartBiasFeature::civilization_reference() const { return m_CivilizationReference; }

    [[nodiscard]] const Feature* StartBiasFeature::feature_reference() const { return m_FeatureReference; }

}
