#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::StartBiasResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasResource::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasResource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void StartBiasResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartBiasResource::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartBiasResource::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}
namespace GameCore::Definition {
inline void StartBiasResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
}
