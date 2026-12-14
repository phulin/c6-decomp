#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? GameCore::Utilities::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x21ff110
void Improvement::SetIcon(const char* icon) {
    m_Icon = icon ? icon : "";
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char* improvementOnRemove) {
    if (improvementOnRemove) m_ImprovementOnRemove = improvementOnRemove;
    else m_ImprovementOnRemove.reset();
    m_ImprovementOnRemoveHash = improvementOnRemove ? GameCore::Utilities::MakeHash(improvementOnRemove) : 0;
}

// Linux XP2 RVA 0x21ff1b0
void Improvement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21ff1f0
void Improvement::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? GameCore::Utilities::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char* yieldFromAppeal) {
    if (yieldFromAppeal) m_YieldFromAppeal = yieldFromAppeal;
    else m_YieldFromAppeal.reset();
    m_YieldFromAppealHash = yieldFromAppeal ? GameCore::Utilities::MakeHash(yieldFromAppeal) : 0;
}

// Linux XP2 RVA 0x223a0a0
Improvement::Improvement() = default;

// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480
Improvement::~Improvement() = default;

// Linux XP2 RVA 0x231ca30
void Improvement::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
