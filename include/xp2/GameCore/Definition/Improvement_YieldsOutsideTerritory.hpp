#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_YieldsOutsideTerritory : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201190
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223d8b0
    Improvement_YieldsOutsideTerritory();
    // XP2 declaration 0x223d8f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227da70
    // XP2 declaration 0x227daa0
    virtual ~Improvement_YieldsOutsideTerritory();
    // XP2 declaration 0x22e1740
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e1c70
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cc20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cc50
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ImprovementTypeHash;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
};

} // namespace xp2::GameCore::Definition
