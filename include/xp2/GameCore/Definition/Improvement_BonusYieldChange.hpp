#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Improvement_BonusYieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ffd70
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21ffd90
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21ffdf0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21ffe50
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223b920
    Improvement_BonusYieldChange();
    // XP2 declaration 0x223b9b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223b9c0
    void SetBonusYieldChange(int32_t bonusYieldChange);
    // XP2 declaration 0x223b9d0
    void SetId(int32_t id);
    // XP2 declaration 0x227d670
    // XP2 declaration 0x227d6b0
    virtual ~Improvement_BonusYieldChange();
    // XP2 declaration 0x22970b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298a70
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298aa0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2298ad0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2298b00
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22de390
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_BonusYieldChange;  // 0x18
    int32_t m_Id;  // 0x1c
    String::Basic m_ImprovementType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x40
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0x50
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x58
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x60
    const GameCore::Definition::Yield * m_YieldReference;  // 0x68
};

} // namespace xp2::GameCore::Definition
