#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Duration.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration> > {
public:
    // XP2 declaration 0x2294180
    static const char * GetPropertySql();
    // XP2 declaration 0x2294230
    static void AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
};

inline const char * GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Durations as T1 "
           "inner join GameSpeed_Scalings as T2 on T2.GameSpeedScalingType = T1.GameSpeedScalingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::AssignProperty(GameSpeed_Scaling * gameSpeed_Scaling, GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection) {
    gameSpeed_Scaling->SetGameSpeedDurationCollection(std::move(gameSpeedDurationCollection));
}

// Linux XP2 RVA 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}

// Linux XP2 RVA 0x21f9ec0
GameCore::Definition::GameSpeed_Scaling * GameSpeed_ScalingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235450
    auto* row = new GameSpeed_Scaling();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultCostMultiplier(query->GetInt(1));
    row->SetGameSpeedScalingType(query->GetText(2));
    row->SetGameSpeedType(query->GetText(3));
    row->SetScalingType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f9fc0
void ResolveReferences_GameSpeed_ScalingGameSpeedDurationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_ScalingCollection & rows, const GameCore::Definition::GameSpeed_DurationCollection & targets) {
    GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9e20
void GameSpeed_Scaling::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
        m_GameSpeedScalingTypeHash = GameCore::Utilities::MakeHash(gameSpeedScalingType);
    } else {
        m_GameSpeedScalingType.Empty();
        m_GameSpeedScalingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9e60
void GameSpeed_Scaling::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
    } else {
        m_GameSpeedType.Empty();
    }
}

// Linux XP2 RVA 0x21f9e80
void GameSpeed_Scaling::SetScalingType(const char * scalingType) {
    if (scalingType) {
        m_ScalingType = scalingType;
        m_ScalingTypeHash = GameCore::Utilities::MakeHash(scalingType);
    } else {
        m_ScalingType.Empty();
        m_ScalingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9fa0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeed_Scalings";
}

// Linux XP2 RVA 0x21f9fb0
const char * GameSpeed_ScalingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultCostMultiplier, GameSpeedScalingType, GameSpeedType, ScalingType FROM "
           "GameSpeed_Scalings ORDER BY rowid";
}

} // namespace GameCore::Definition
