#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement_Tourism.cpp.h"













namespace GameCore::Definition {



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









// Linux XP2 RVA 0x231cb20
const char * Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}



} // namespace GameCore::Definition
