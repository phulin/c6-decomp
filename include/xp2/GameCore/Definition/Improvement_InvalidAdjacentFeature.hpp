#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_InvalidAdjacentFeature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2200030
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2200050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223bde0
    Improvement_InvalidAdjacentFeature();
    // XP2 declaration 0x223be40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d6d0
    // XP2 declaration 0x227d700
    virtual ~Improvement_InvalidAdjacentFeature();
    // XP2 declaration 0x2297430
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298b50
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2298b80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x22de690
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_FeatureType;  // 0x18
    String::Basic m_ImprovementType;  // 0x20
    const GameCore::Definition::Feature * m_FeatureReference;  // 0x28
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
