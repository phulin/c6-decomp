#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ResourceCorporation : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2215540
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x22155a0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // XP2 declaration 0x2215600
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c390
    ResourceCorporation();
    // XP2 declaration 0x226c410
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227fcc0
    // XP2 declaration 0x227fd00
    virtual ~ResourceCorporation();
    // XP2 declaration 0x22ffa10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22fff40
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231dfe0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e010
    const char * GetTypeName() const;
    // XP2 declaration 0x2d98840
    const char * GetResourceEffectTExt() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResourceTypeHash;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceEffect;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceEffectTExt;  // 0x38
};

} // namespace xp2::GameCore::Definition
