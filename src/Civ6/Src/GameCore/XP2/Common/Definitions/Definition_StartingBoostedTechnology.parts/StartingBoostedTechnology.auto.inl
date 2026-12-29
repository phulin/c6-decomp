#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::StartingBoostedTechnology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingBoostedTechnology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetTechnology(const char * technology) {
    if (technology) {
        m_Technology = technology;
    } else {
        m_Technology.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void StartingBoostedTechnology::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * StartingBoostedTechnology::GetTechnologyReference() const { return m_TechnologyReference; }
}
namespace GameCore::Definition {
}
