#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GetMonthIncrement() const { return m_MonthIncrement; }
    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Turn
    // XP2 declaration 0x2235630
    GameSpeed_Turn();
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    virtual ~GameSpeed_Turn();  // virtual slot 0
    // No separate body
    GameSpeed_Turn(const GameCore::Definition::GameSpeed_Turn &);
    // No separate body
    GameSpeed_Turn(GameCore::Definition::GameSpeed_Turn &&);
    // No separate body
    GameCore::Definition::GameSpeed_Turn & operator=(const GameCore::Definition::GameSpeed_Turn &);
    // No separate body
    GameCore::Definition::GameSpeed_Turn & operator=(GameCore::Definition::GameSpeed_Turn &&);
    // XP2 declaration 0x2293ea0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235670
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cf0f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9fd0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2235680
    void SetMonthIncrement(int32 monthIncrement);
    // XP2 declaration 0x2235690
    void SetTurnsPerIncrement(int32 turnsPerIncrement);
    // No separate body
    const GameCore::Definition::GameSpeed * GetGameSpeedReference() const;
    // XP2 declaration 0x22945b0
    void SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference);
    // XP2 declaration 0x231c190
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GameSpeedType;  // offset 0x20
    const GameCore::Definition::GameSpeed * m_GameSpeedReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_TurnCollectionBuilder
namespace GameCore::Definition {
class GameSpeed_TurnCollectionBuilder {
public:
    // XP2 declaration 0x21f9ff0
    static GameCore::Definition::GameSpeed_Turn * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa0b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa0c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder
namespace GameCore::Definition {
class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294520
    static const char * GetPropertySql();
    // XP2 declaration 0x22945a0
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};
}
#endif // XP2 scaffold
