#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ResourceIndustry();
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
