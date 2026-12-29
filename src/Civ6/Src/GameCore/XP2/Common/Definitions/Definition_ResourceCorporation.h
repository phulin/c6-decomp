#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ResourceCorporation final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResourceTypeHash;
    ::String::Basic m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceEffect;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceEffectTExt;
public:
    // XP2 declaration 0x226c390
    ResourceCorporation() = default;
    // XP2 declaration 0x227fcc0
    // XP2 declaration 0x227fd00
    ResourceCorporation(const GameCore::Definition::ResourceCorporation &);
    ResourceCorporation(GameCore::Definition::ResourceCorporation &&);
    GameCore::Definition::ResourceCorporation & operator=(const GameCore::Definition::ResourceCorporation &);
    GameCore::Definition::ResourceCorporation & operator=(GameCore::Definition::ResourceCorporation &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c410
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ffa10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22fff40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e010
    const char * GetTypeName() const;
    const char * GetResourceEffect() const;
    // XP2 declaration 0x2215540
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x2d98840
    const char * GetResourceEffectTExt() const;
    // XP2 declaration 0x22155a0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    const char * GetResourceType() const;
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215600
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231dfe0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResourceCorporation; }

namespace GameCore::Definition {

class ResourceCorporationCollectionBuilder {
public:
    // XP2 declaration 0x2215640
    static GameCore::Definition::ResourceCorporation * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215750
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
