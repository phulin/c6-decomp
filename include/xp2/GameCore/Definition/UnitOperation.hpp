#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitOperation : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221cfe0
    void SetCategoryInUI(const char * categoryInUI);
    // XP2 declaration 0x221d040
    void SetDescription(const char * description);
    // XP2 declaration 0x221d060
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x221d0c0
    void SetHelp(const char * help);
    // XP2 declaration 0x221d120
    void SetHotkeyId(const char * hotkeyId);
    // XP2 declaration 0x221d180
    void SetIcon(const char * icon);
    // XP2 declaration 0x221d1a0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x221d210
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x221d250
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x221d2c0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x221d330
    void SetSound(const char * sound);
    // XP2 declaration 0x221d3a0
    void SetTargetDistrict(const char * targetDistrict);
    // XP2 declaration 0x2275be0
    UnitOperation();
    // XP2 declaration 0x2275d90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2275da0
    void SetBaseProbability(int32_t baseProbability);
    // XP2 declaration 0x2275db0
    void SetEnemyLevelProbChange(int32_t enemyLevelProbChange);
    // XP2 declaration 0x2275dc0
    void SetEnemyProbChange(int32_t enemyProbChange);
    // XP2 declaration 0x2275dd0
    void SetIsHoldCycling(bool holdCycling);
    // XP2 declaration 0x2275df0
    void SetLevelProbChange(int32_t levelProbChange);
    // XP2 declaration 0x2275e00
    void SetIsOffensive(bool offensive);
    // XP2 declaration 0x2275e20
    void SetTurns(int32_t turns);
    // XP2 declaration 0x2275e30
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x22816d0
    // XP2 declaration 0x2281770
    virtual ~UnitOperation();
    // XP2 declaration 0x2313ed0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f010
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2324e50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324e70
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2324ea0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2324ed0
    void SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference);
    // XP2 declaration 0x295c910
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_OperationTypeHash;  // 0x18
    int32_t m_BaseProbability;  // 0x1c
    int32_t m_EnemyLevelProbChange;  // 0x20
    int32_t m_EnemyProbChange;  // 0x24
    int32_t m_LevelProbChange;  // 0x28
    int32_t m_Turns;  // 0x2c
    String::Basic m_Description;  // 0x30
    String::Basic m_Icon;  // 0x38
    String::Basic m_OperationType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CategoryInUI;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DisabledHelp;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Help;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_HotkeyId;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InterfaceMode;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Sound;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetDistrict;  // 0xc8
    bool m_HoldCycling;  // 0xd8
    bool m_Offensive;  // 0xd8
    bool m_VisibleInUI;  // 0xd8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0xe0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0xe8
    const GameCore::Definition::District * m_TargetDistrictReference;  // 0xf0
};

} // namespace xp2::GameCore::Definition
