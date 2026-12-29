#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResourceCorporation.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::ResourceCorporation::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ResourceCorporation::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ResourceCorporation::GetTypeHash() const {
    return m_ResourceTypeHash;
}
namespace GameCore::Definition {
inline void ResourceCorporation::SetResourceEffect(const char * resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.Clear();
}
}
namespace GameCore::Definition {
inline void ResourceCorporation::SetResourceEffectTExt(const char * resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.Clear();
}
}
namespace GameCore::Definition {
inline void ResourceCorporation::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void ResourceCorporation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * ResourceCorporation::GetResourceEffectTExt() const {
    return m_ResourceEffectTExt.IsValid() ? m_ResourceEffectTExt.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
