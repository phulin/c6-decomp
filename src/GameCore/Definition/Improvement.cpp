#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/ImprovementDefense.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Improvement.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement.cpp.h"































































































































namespace GameCore::Definition {







// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}



// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    if (improvementOnRemove) m_ImprovementOnRemove = improvementOnRemove;
    else m_ImprovementOnRemove.Clear();
    m_ImprovementOnRemoveHash = improvementOnRemove ? GameCore::Utilities::MakeHash(improvementOnRemove) : 0;
}

// Linux XP2 RVA 0x21ff1b0
void Improvement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}



// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    if (yieldFromAppeal) m_YieldFromAppeal = yieldFromAppeal;
    else m_YieldFromAppeal.Clear();
    m_YieldFromAppealHash = yieldFromAppeal ? GameCore::Utilities::MakeHash(yieldFromAppeal) : 0;
}























// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480
Improvement::~Improvement() = default;































































} // namespace GameCore::Definition
