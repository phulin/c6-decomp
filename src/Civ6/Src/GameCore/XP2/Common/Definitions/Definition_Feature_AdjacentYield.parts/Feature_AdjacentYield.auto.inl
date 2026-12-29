#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Feature_AdjacentYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_AdjacentYield::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Feature_AdjacentYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_AdjacentYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Feature_AdjacentYield::GetYieldChange() const {
    return m_YieldChange;
}
namespace GameCore::Definition {
inline void Feature_AdjacentYield::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Feature_AdjacentYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Feature_AdjacentYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Feature_AdjacentYield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Feature_AdjacentYield::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
}
