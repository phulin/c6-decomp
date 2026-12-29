#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Improvement_Tourism::GetScalingFactor() const {
    return m_ScalingFactor;
}
inline void GameCore::Definition::Improvement_Tourism::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_Tourism::SetScalingFactor(int32 scalingFactor) {
    this->m_ScalingFactor = scalingFactor;
}
inline int32 GameCore::Definition::Improvement_Tourism::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_Tourism::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_Tourism::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Improvement_Tourism::GetImprovementReference() const { return m_ImprovementReference; }
}
namespace GameCore::Definition {
inline void Improvement_Tourism::SetImprovementType(const char * improvementType) {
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
inline void Improvement_Tourism::SetTourismSource(const char * tourismSource) {
    if (tourismSource) {
        m_TourismSource = tourismSource;
        m_TourismSourceHash = GameCore::Utilities::MakeHash(tourismSource);
    } else {
        m_TourismSource.Empty();
        m_TourismSourceHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Improvement_Tourism::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_Tourism::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement_Tourism::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement_Tourism::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
