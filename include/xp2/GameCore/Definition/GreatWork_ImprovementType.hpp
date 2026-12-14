#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_ImprovementType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fdd20
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fdd60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21fdde0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x22392d0
    GreatWork_ImprovementType();
    // XP2 declaration 0x2239350
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cf90
    // XP2 declaration 0x227cfd0
    virtual ~GreatWork_ImprovementType();
    // XP2 declaration 0x22d9070
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22d95a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c7a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c7d0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cd90
    uint32_t GetResourceTypeHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkTypeHash;  // 0x18
    uint32_t m_ImprovementTypeHash;  // 0x1c
    uint32_t m_ResourceTypeHash;  // 0x20
    String::Basic m_GreatWorkType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ImprovementType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ResourceType;  // 0x40
};

} // namespace xp2::GameCore::Definition
