#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAiInfo::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitAiType * UnitAiInfo::GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAiInfo::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }
}
namespace GameCore::Definition {
inline const char * UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}
}
namespace GameCore::Definition {
}
