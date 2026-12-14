#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Feature_Remove : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9430
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21f9450
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2234b40
    Feature_Remove();
    // XP2 declaration 0x2234ba0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2234bb0
    void SetYield(int32_t yield);
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    virtual ~Feature_Remove();
    // XP2 declaration 0x2292e60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22939c0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x22939f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22cbf20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bfa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Yield;  // 0x18
    String::Basic m_FeatureType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Feature * m_FeatureReference;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
