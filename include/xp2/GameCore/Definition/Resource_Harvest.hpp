#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resource_Harvest : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d6810
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2215dc0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2215e20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2215e40
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226c960
    Resource_Harvest();
    // XP2 declaration 0x226c9e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226c9f0
    void SetAmount(int32_t amount);
    // XP2 declaration 0x227fe40
    // XP2 declaration 0x227fe80
    virtual ~Resource_Harvest();
    // XP2 declaration 0x22fe7f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x231f910
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320540
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2320570
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_YieldTypeHash;  // 0x18
    int32_t m_Amount;  // 0x1c
    String::Basic m_ResourceType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x30
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x40
    const GameCore::Definition::Yield * m_YieldReference;  // 0x48
};

} // namespace xp2::GameCore::Definition
