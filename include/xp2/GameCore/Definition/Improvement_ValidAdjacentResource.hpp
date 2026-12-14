#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentResource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200540
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200560
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223c470
    Improvement_ValidAdjacentResource();
    // XP2 declaration 0x223c4d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d7d0
    // XP2 declaration 0x227d800
    virtual ~Improvement_ValidAdjacentResource();
    // XP2 declaration 0x2297870
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298c80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298cb0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22df9f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_ResourceType;  // 0x20
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x28
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
