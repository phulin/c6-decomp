#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyGoalText : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f67a0
    void SetGoalDescription(const char * goalDescription);
    // XP2 declaration 0x21f6800
    void SetGoalType(const char * goalType);
    // XP2 declaration 0x21f6840
    void SetListGoal(const char * listGoal);
    // XP2 declaration 0x21f68a0
    void SetShortGoalDescription(const char * shortGoalDescription);
    // XP2 declaration 0x21f6900
    void SetShortTargetGoalDescription(const char * shortTargetGoalDescription);
    // XP2 declaration 0x21f6960
    void SetTargetListGoal(const char * targetListGoal);
    // XP2 declaration 0x21f69c0
    void SetTentativeGoalDescription(const char * tentativeGoalDescription);
    // XP2 declaration 0x2231b10
    EmergencyGoalText();
    // XP2 declaration 0x2231c10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b590
    // XP2 declaration 0x227b5f0
    virtual ~EmergencyGoalText();
    // XP2 declaration 0x2290150
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22c6900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22c6e30
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231bc50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bc80
    const char * GetTypeName() const;
    // XP2 declaration 0x272eab0
    const char * GetGoalDescription() const;
    // XP2 declaration 0x272eae0
    const char * GetTentativeGoalDescription() const;
    // XP2 declaration 0x272eb10
    const char * GetShortGoalDescription() const;
    // XP2 declaration 0x272eb40
    const char * GetShortTargetGoalDescription() const;
    // XP2 declaration 0x272ec80
    const char * GetListGoal() const;
    // XP2 declaration 0x272ecb0
    const char * GetTargetListGoal() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GoalTypeHash;  // 0x18
    String::Basic m_GoalType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GoalDescription;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ListGoal;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ShortGoalDescription;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ShortTargetGoalDescription;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetListGoal;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TentativeGoalDescription;  // 0x78
};

} // namespace xp2::GameCore::Definition
