#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2201070
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223d630
    Improvement_YieldChange();
    // XP2 declaration 0x223d690
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223d6a0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    virtual ~Improvement_YieldChange();
    // XP2 declaration 0x22986d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299000
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2299030
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22e1420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cbf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_YieldChange;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
