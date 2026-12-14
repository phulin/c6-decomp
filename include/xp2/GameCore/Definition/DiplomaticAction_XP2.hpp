#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticAction_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f2fe0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x21f3020
    void SetPromiseType(const char * promiseType);
    // XP2 declaration 0x21f30a0
    void SetRequiredPromise(const char * requiredPromise);
    // XP2 declaration 0x222c580
    DiplomaticAction_XP2();
    // XP2 declaration 0x222c600
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222c610
    void SetFavorCost(int32_t favorCost);
    // XP2 declaration 0x222c620
    void SetGrievanceCost(int32_t grievanceCost);
    // XP2 declaration 0x222c630
    void SetGrievancesForRefusal(int32_t grievancesForRefusal);
    // XP2 declaration 0x222c640
    void SetGrievancesPerIncursion(int32_t grievancesPerIncursion);
    // XP2 declaration 0x227a780
    // XP2 declaration 0x227a7c0
    virtual ~DiplomaticAction_XP2();
    // XP2 declaration 0x22bebc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b890
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DiplomaticActionTypeHash;  // 0x18
    uint32_t m_PromiseTypeHash;  // 0x1c
    uint32_t m_RequiredPromiseHash;  // 0x20
    int32_t m_FavorCost;  // 0x24
    int32_t m_GrievanceCost;  // 0x28
    int32_t m_GrievancesForRefusal;  // 0x2c
    int32_t m_GrievancesPerIncursion;  // 0x30
    String::Basic m_DiplomaticActionType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PromiseType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiredPromise;  // 0x50
};

} // namespace xp2::GameCore::Definition
