#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature_AdjacentYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9220
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9240
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234970
    Feature_AdjacentYield();
    // XP2 declaration 0x22349d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22349e0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227beb0
    // XP2 declaration 0x227bee0
    virtual ~Feature_AdjacentYield();
    // XP2 declaration 0x2292ae0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2293970
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cb3f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bf30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_YieldChange;  // 0x18
    String::Basic m_FeatureType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
