#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ResourceIndustry : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2215760
    void SetResourceEffect(const char * resourceEffect);
    // XP2 declaration 0x22157c0
    void SetResourceEffectTExt(const char * resourceEffectTExt);
    // XP2 declaration 0x2215820
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c420
    ResourceIndustry();
    // XP2 declaration 0x226c4a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227fd20
    // XP2 declaration 0x227fd60
    virtual ~ResourceIndustry();
    // XP2 declaration 0x2300240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e070
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResourceTypeHash;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceEffect;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceEffectTExt;  // 0x38
};

} // namespace xp2::GameCore::Definition
