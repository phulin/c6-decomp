#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereq.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
inline void GameCore::Definition::TechnologyPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TechnologyPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetPrereqTech(const char * value) {
    if (value) {
        m_PrereqTech = value;
    } else {
        m_PrereqTech.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetTechnology(const char * value) {
    if (value) {
        m_Technology = value;
    } else {
        m_Technology.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TechnologyPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void TechnologyPrereq::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) { m_TechnologyReference = technologyReference; }
}
namespace GameCore::Definition {
}
