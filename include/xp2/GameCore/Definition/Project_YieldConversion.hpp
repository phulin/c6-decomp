#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_YieldConversion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2207400
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2207420
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2243df0
    Project_YieldConversion();
    // XP2 declaration 0x2243e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243e60
    void SetPercentOfProductionRate(int32_t percentOfProductionRate);
    // XP2 declaration 0x227ef00
    // XP2 declaration 0x227ef30
    virtual ~Project_YieldConversion();
    // XP2 declaration 0x229b4f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229be60
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x229be90
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22f3ab0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PercentOfProductionRate;  // 0x18
    String::Basic m_ProjectType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Project * m_ProjectReference;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
