#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    if (improvementOnRemove) {
        m_ImprovementOnRemove = improvementOnRemove;
        m_ImprovementOnRemoveHash = GameCore::Utilities::MakeHash(improvementOnRemove);
    } else {
        m_ImprovementOnRemove.Clear();
        m_ImprovementOnRemoveHash = 0;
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
    if (yieldFromAppeal) {
        m_YieldFromAppeal = yieldFromAppeal;
        m_YieldFromAppealHash = GameCore::Utilities::MakeHash(yieldFromAppeal);
    } else {
        m_YieldFromAppeal.Clear();
        m_YieldFromAppealHash = 0;
    }
}

// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480

} // namespace GameCore::Definition

namespace GameCore::Definition {

void Improvement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

} // namespace GameCore::Definition
