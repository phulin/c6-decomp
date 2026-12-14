#include "GameCore/Definition/improvement_valid_feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22008d0
void Improvement_ValidFeature::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x22008f0
void Improvement_ValidFeature::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x223cae0
Improvement_ValidFeature::Improvement_ValidFeature() = default;

// Linux XP2 RVA 0x227d8c0
// Linux XP2 RVA 0x227d900
Improvement_ValidFeature::~Improvement_ValidFeature() = default;

// Linux XP2 RVA 0x231cb60
void Improvement_ValidFeature::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
