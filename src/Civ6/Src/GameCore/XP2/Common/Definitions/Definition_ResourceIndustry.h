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

class ResourceIndustry final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResourceTypeHash;
    ::String::Basic m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceEffect;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceEffectTExt;
public:
    // XP2 declaration 0x226c420
    ResourceIndustry() = default;
    // XP2 declaration 0x227fd20
    // XP2 declaration 0x227fd60
    ResourceIndustry(const GameCore::Definition::ResourceIndustry &);
    ResourceIndustry(GameCore::Definition::ResourceIndustry &&);
    GameCore::Definition::ResourceIndustry & operator=(const GameCore::Definition::ResourceIndustry &);
    GameCore::Definition::ResourceIndustry & operator=(GameCore::Definition::ResourceIndustry &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226c4a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2300240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2300770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e070
    const char * GetTypeName() const;
    const char * GetResourceEffect() const;
    // XP2 declaration 0x2215760
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x2d987a0
    const char * GetResourceEffectTExt() const;
    // XP2 declaration 0x22157c0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    const char * GetResourceType() const;
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x2215820
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231e040
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ResourceIndustry; }

namespace GameCore::Definition {

class ResourceIndustryCollectionBuilder {
public:
    // XP2 declaration 0x2215860
    static GameCore::Definition::ResourceIndustry * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::ResourceIndustry::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ResourceIndustry::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ResourceIndustry::GetTypeHash() const {
    return m_ResourceTypeHash;
}
namespace GameCore::Definition {
inline void ResourceIndustry::SetResourceEffect(const char * resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.Clear();
}
}
namespace GameCore::Definition {
inline void ResourceIndustry::SetResourceEffectTExt(const char * resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.Clear();
}
}
namespace GameCore::Definition {
inline void ResourceIndustry::SetResourceType(const char * resourceType) {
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
inline void ResourceIndustry::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * ResourceIndustry::GetResourceEffectTExt() const { return m_ResourceEffectTExt.IsValid() ? m_ResourceEffectTExt.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
