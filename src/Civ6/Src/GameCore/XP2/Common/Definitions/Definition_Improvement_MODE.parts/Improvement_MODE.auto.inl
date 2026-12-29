#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Improvement_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_MODE::SetIsCorporation(bool corporation) {
    this->m_Corporation = corporation;
}
inline void GameCore::Definition::Improvement_MODE::SetIsIndustry(bool industry) {
    this->m_Industry = industry;
}
inline void GameCore::Definition::Improvement_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_MODE::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
namespace GameCore::Definition {
inline void Improvement_MODE::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Improvement_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
