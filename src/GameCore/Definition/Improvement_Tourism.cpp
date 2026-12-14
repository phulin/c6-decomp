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
