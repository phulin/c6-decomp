#pragma once
#include "GameCore/Definition/BuildingReplace.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BuildingReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BuildingReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BuildingReplace::GetCivUniqueBuildingTypeHash() const {
    return m_CivUniqueBuildingTypeHash;
}
namespace GameCore::Definition {
inline void BuildingReplace::SetReplacesBuildingType(const char * replacesBuildingType) {
    if (replacesBuildingType) {
        m_ReplacesBuildingType = replacesBuildingType;
    } else {
        m_ReplacesBuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BuildingReplace::SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference) { m_BaseBuildingReference = baseBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingReplace::SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference) { m_ReplacementBuildingReference = replacementBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingReplace::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * BuildingReplace::GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }
}
namespace GameCore::Definition {
inline BuildingReplace::~BuildingReplace() = default;
}
