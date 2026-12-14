#include "GameCore/Definition/StartBiasFeature.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217c00
void StartBiasFeature::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? c6::initialization::MakeHash(civilizationType) : 0;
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

// XP2 pending 0x231e450
void StartBiasFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e450: ret
    */
    xp2::unimplemented(0x231e450);
}

} // namespace GameCore::Definition
