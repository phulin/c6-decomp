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
    virtual ~ResourceCorporation();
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
