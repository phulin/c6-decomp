#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294520
    static const char * GetPropertySql();
    // XP2 declaration 0x22945a0
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};

inline const char * GameSpeed_TurnGameSpeedReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeeds as T1 "
           "inner join GameSpeed_Turns as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GameSpeed_TurnGameSpeedReferencePropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed_Turn * row, const GameCore::Definition::GameSpeed * value) {
    row->SetGameSpeedReference(value);
}

// Linux XP2 RVA 0x21f9ff0
GameCore::Definition::GameSpeed_Turn * GameSpeed_TurnCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235630
    auto* row = new GameSpeed_Turn();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameSpeedType(query->GetText(1));
    row->SetMonthIncrement(query->GetInt(2));
    row->SetTurnsPerIncrement(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21fa0d0
void ResolveReferences_GameSpeed_TurnGameSpeedReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_TurnCollection & rows, const GameCore::Definition::GameSpeedCollection & targets) {
    GameSpeed_TurnGameSpeedReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9fd0
void GameSpeed_Turn::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}

// Linux XP2 RVA 0x21fa0b0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Turns";
}

// Linux XP2 RVA 0x21fa0c0
const char * GameSpeed_TurnCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameSpeedType, MonthIncrement, TurnsPerIncrement FROM GameSpeed_Turns ORDER BY rowid";
}

} // namespace GameCore::Definition
