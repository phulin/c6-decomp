#include "GameCore/Definition/Improvement_ValidFeature.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2298dc0
    [[nodiscard]] std::int32_t Improvement_ValidFeature::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223cb70
    void Improvement_ValidFeature::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e02f0
    void Improvement_ValidFeature::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2298de0
    void Improvement_ValidFeature::SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }

    // Linux XP2 RVA 0x2298e10
    void Improvement_ValidFeature::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2298e40
    void Improvement_ValidFeature::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x2a3e500
    [[nodiscard]] const char* Improvement_ValidFeature::GetFeatureType() const { return m_FeatureType.c_str(); }

    // Linux XP2 RVA 0x2a3e510
    [[nodiscard]] const char* Improvement_ValidFeature::GetImprovementType() const { return m_ImprovementType.c_str(); }

    // Linux XP2 RVA 0x2a3e540
    [[nodiscard]] const char* Improvement_ValidFeature::GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a3e520
    [[nodiscard]] const Civic* Improvement_ValidFeature::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2a3e570
    [[nodiscard]] const char* Improvement_ValidFeature::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a3e530
    [[nodiscard]] const Technology* Improvement_ValidFeature::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2a3e4f0
    [[nodiscard]] std::uint32_t Improvement_ValidFeature::GetCollectionIndex() const { return m_CollectionIndex; }

}
