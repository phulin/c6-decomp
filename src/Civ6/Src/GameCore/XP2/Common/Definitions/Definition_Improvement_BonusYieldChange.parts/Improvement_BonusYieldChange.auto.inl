#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_BonusYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetBonusYieldChange(int32 bonusYieldChange) {
    this->m_BonusYieldChange = bonusYieldChange;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetId(int32 id) {
    this->m_Id = id;
}
inline int32 GameCore::Definition::Improvement_BonusYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_BonusYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Improvement_BonusYieldChange::GetBonusYieldChange() const {
    return m_BonusYieldChange;
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Improvement_BonusYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Improvement_BonusYieldChange::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Improvement_BonusYieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Improvement_BonusYieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
}
