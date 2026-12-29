#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingReplace.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    if (civUniqueBuildingType) {
        m_CivUniqueBuildingType = civUniqueBuildingType;
        m_CivUniqueBuildingTypeHash = GameCore::Utilities::MakeHash(civUniqueBuildingType);
    } else {
        m_CivUniqueBuildingType.Empty();
        m_CivUniqueBuildingTypeHash = 0;
    }
}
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
}
