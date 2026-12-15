#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200270
void Improvement_Tourism::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2200310
void Improvement_Tourism::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2200370
void Improvement_Tourism::SetTourismSource(const char* tourismSource) {
    m_TourismSource = tourismSource ? tourismSource : "";
    m_TourismSourceHash = tourismSource ? GameCore::Utilities::MakeHash(tourismSource) : 0;
}

// Linux XP2 RVA 0x223c0c0
Improvement_Tourism::Improvement_Tourism() = default;

// Linux XP2 RVA 0x227d770
// Linux XP2 RVA 0x227d7b0
Improvement_Tourism::~Improvement_Tourism() = default;

// Linux XP2 RVA 0x231caf0
void Improvement_Tourism::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cb20
const char* Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2288860
    [[nodiscard]] std::int32_t Improvement_Tourism::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223c150
    void Improvement_Tourism::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22df1e0
    void Improvement_Tourism::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x21d5e70
    [[nodiscard]] std::int32_t Improvement_Tourism::GetScalingFactor() const { return m_ScalingFactor; }

    // Linux XP2 RVA 0x223c160
    void Improvement_Tourism::SetScalingFactor(std::int32_t scalingFactor) { m_ScalingFactor = scalingFactor; }

    // Linux XP2 RVA 0x21d6290
    [[nodiscard]] const Improvement* Improvement_Tourism::GetImprovementReference() const { return m_ImprovementReference; }

    // Linux XP2 RVA 0x2298bd0
    void Improvement_Tourism::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298c00
    void Improvement_Tourism::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2298c30
    void Improvement_Tourism::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x28831d0
    [[nodiscard]] const Civic* Improvement_Tourism::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x28831e0
    [[nodiscard]] const Technology* Improvement_Tourism::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x21d5e60
    [[nodiscard]] std::uint32_t Improvement_Tourism::GetTourismSourceHash() const { return m_TourismSourceHash; }

    // Linux XP2 RVA 0x22df710
    [[nodiscard]] std::uint32_t Improvement_Tourism::GetTypeHash() const { return m_ImprovementTypeHash; }

}
