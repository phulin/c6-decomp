#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.parts/GameSpeed.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfo.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Turn.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling> > {
public:
    // XP2 declaration 0x2293a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2293b10
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};

inline const char * GameSpeedGameSpeedScalingCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Scalings as T1 "
           "inner join GameSpeeds as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GameSpeedGameSpeedScalingCollectionPropertyBuilder::AssignProperty(GameSpeed * gameSpeed, GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    gameSpeed->SetGameSpeedScalingCollection(std::move(gameSpeedScalingCollection));
}

class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn> > {
public:
    // XP2 declaration 0x2293e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293e90
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};

inline const char * GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GameSpeed_Turns as T1 "
           "inner join GameSpeeds as T2 on T2.GameSpeedType = T1.GameSpeedType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameSpeed * gameSpeed, GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    gameSpeed->SetGameSpeedTurnCollection(std::move(gameSpeedTurnCollection));
}

// Linux XP2 RVA 0x21f9a50
void GameSpeed::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f9af0
void GameSpeed::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}

// Linux XP2 RVA 0x21f9b50
GameSpeed * GameSpeedCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22350a0
    auto* row = new GameSpeed();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicUnlockMaxCost(query->GetInt(1));
    row->SetCivicUnlockMinCost(query->GetInt(2));
    row->SetCivicUnlockPerTurnDrop(query->GetInt(3));
    row->SetCostMultiplier(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(5));
    }
    row->SetGameSpeedType(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(7));
    }
    return row;
}

// Linux XP2 RVA 0x21f9d00
void ResolveReferences_GameSpeedGameSpeedScalingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_ScalingCollection & targets) {
    GameSpeedGameSpeedScalingCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9d10
void ResolveReferences_GameSpeedGameSpeedTurnCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeedCollection & rows, const GameCore::Definition::GameSpeed_TurnCollection & targets) {
    GameSpeedGameSpeedTurnCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f9ab0
void GameSpeed::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) {
        m_GameSpeedType = gameSpeedType;
        m_GameSpeedTypeHash = GameCore::Utilities::MakeHash(gameSpeedType);
    } else {
        m_GameSpeedType.Empty();
        m_GameSpeedTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9ce0
const char * GameSpeedCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GameSpeeds";
}

// Linux XP2 RVA 0x21f9cf0
const char * GameSpeedCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicUnlockMaxCost, CivicUnlockMinCost, CivicUnlockPerTurnDrop, CostMultiplier, "
           "Description, GameSpeedType, Name FROM GameSpeeds ORDER BY rowid";
}

} // namespace GameCore::Definition
