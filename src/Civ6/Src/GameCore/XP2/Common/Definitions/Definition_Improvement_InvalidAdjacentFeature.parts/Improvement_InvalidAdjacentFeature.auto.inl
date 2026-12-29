#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_InvalidAdjacentFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_InvalidAdjacentFeature::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_InvalidAdjacentFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
    } else {
        m_FeatureType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeature::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeature::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_InvalidAdjacentFeature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Feature * Improvement_InvalidAdjacentFeature::GetFeatureReference() const { return m_FeatureReference; }
}
namespace GameCore::Definition {
}
