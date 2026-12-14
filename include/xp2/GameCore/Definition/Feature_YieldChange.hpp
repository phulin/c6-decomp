#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d6760
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x21f9800
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9840
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234ed0
    Feature_YieldChange();
    // XP2 declaration 0x2234f30
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234f40
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    virtual ~Feature_YieldChange();
    // XP2 declaration 0x2293650
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2293a40
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cd270
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c070
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    uint32_t m_YieldTypeHash;  // 0x1c
    int32_t m_YieldChange;  // 0x20
    String::Basic m_FeatureType;  // 0x28
    String::Basic m_YieldType;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
