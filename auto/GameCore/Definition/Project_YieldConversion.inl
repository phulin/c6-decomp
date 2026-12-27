#pragma once
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int32 percentOfProductionRate) {
    this->m_PercentOfProductionRate = percentOfProductionRate;
}
inline int32 GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_YieldConversion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Project_YieldConversion::GetPercentOfProductionRate() const {
    return m_PercentOfProductionRate;
}
namespace GameCore::Definition {
inline void Project_YieldConversion::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Project_YieldConversion::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Project_YieldConversion::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_YieldConversion::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void Project_YieldConversion::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Project_YieldConversion::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline Project_YieldConversion::~Project_YieldConversion() = default;
}
