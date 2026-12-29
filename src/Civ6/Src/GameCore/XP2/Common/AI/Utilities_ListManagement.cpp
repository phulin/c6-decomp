#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/AI/Lists/Functions.hpp"
#include "Reconstruction/src/GameCore/AI/Lists/QueryValue.hpp"

namespace GameCore::AI::Lists {

// Linux XP2 RVA 0x21c2b80
::Database::QueryPtr Factory::MakeLeaderQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    ::String::Basic sql;
    sql.Format(
        "WITH Leader_Traits(Leader_Name, Trait_Name) AS ( SELECT Leaders.LeaderType, LeaderTraits.TraitType "
        "FROM Leaders LEFT OUTER JOIN LeaderTraits ON LeaderTraits.LeaderType = Leaders.LeaderType WHERE "
        "Leaders.LeaderType = ? UNION ALL SELECT traits.LeaderType, traits.TraitType FROM LeaderTraits "
        "traits, Leader_Traits INNER JOIN Leaders parent ON parent.LeaderType = Leader_Traits.Leader_Name "
        "WHERE traits.LeaderType = parent.InheritFrom ) SELECT indexer.rowid, item.Item, item.Favored, "
        "item.Value, item.StringVal, item.rowid, minDifficulty.rowid, maxDifficulty.rowid, "
        "item.TooltipString FROM AiFavoredItems item INNER JOIN AiLists list ON item.ListType = "
        "list.ListType INNER JOIN %s indexer ON item.Item = indexer.%s LEFT OUTER JOIN Difficulties "
        "minDifficulty ON minDifficulty.DifficultyType = list.MinDifficulty LEFT OUTER JOIN Difficulties "
        "maxDifficulty ON maxDifficulty.DifficultyType = list.MaxDifficulty WHERE list.System = \"%s\" AND "
        "list.LeaderType IN (SELECT Leader_Traits.Trait_Name FROM Leader_Traits WHERE "
        "Leader_Traits.Trait_Name IS NOT NULL) ORDER BY indexer.rowid",
        itemTable, itemColumn, systemName);
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    ::Database::QueryPtr query(connection->Query(sql.c_str(), -1));
    return query;
}

// Linux XP2 RVA 0x21c2c30
::Database::QueryPtr Factory::MakeCivilizationQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    ::String::Basic sql;
    sql.Format(
        "SELECT indexer.rowid, item.Item, item.Favored, item.Value, item.StringVal, item.rowid, "
        "minDifficulty.rowid, maxDifficulty.rowid, item.TooltipString FROM AiFavoredItems item INNER JOIN "
        "AiLists list ON item.ListType = list.ListType INNER JOIN %s indexer ON item.Item = indexer.%s LEFT "
        "OUTER JOIN Difficulties minDifficulty ON minDifficulty.DifficultyType = list.MinDifficulty LEFT "
        "OUTER JOIN Difficulties maxDifficulty ON maxDifficulty.DifficultyType = list.MaxDifficulty WHERE "
        "list.System = \"%s\" AND list.LeaderType IN ( SELECT TraitType FROM CivilizationTraits WHERE "
        "CivilizationType = ? )",
        itemTable, itemColumn, systemName);
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    ::Database::QueryPtr query(connection->Query(sql.c_str(), -1));
    return query;
}

// Linux XP2 RVA 0x21c2ce0
::Database::QueryPtr Factory::MakeAgendaQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    ::String::Basic sql;
    sql.Format(
        "SELECT indexer.rowid, item.Item, item.Favored, item.Value, item.StringVal, item.rowid, "
        "minDifficulty.rowid, maxDifficulty.rowid, item.TooltipString FROM AiFavoredItems item INNER JOIN "
        "AiLists list ON item.ListType = list.ListType INNER JOIN %s indexer ON item.Item = indexer.%s LEFT "
        "OUTER JOIN Difficulties minDifficulty ON minDifficulty.DifficultyType = list.MinDifficulty LEFT "
        "OUTER JOIN Difficulties maxDifficulty ON maxDifficulty.DifficultyType = list.MaxDifficulty WHERE "
        "list.System = \"%s\" AND list.AgendaType IN ( SELECT TraitType FROM AgendaTraits WHERE AgendaType = ? "
        ")",
        itemTable, itemColumn, systemName);
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    ::Database::QueryPtr query(connection->Query(sql.c_str(), -1));
    return query;
}

// Linux XP2 RVA 0x21c2d90
::Database::QueryPtr Factory::MakeListQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    ::String::Basic sql;
    sql.Format(
        "SELECT indexer.rowid, item.Item, item.Favored, item.Value, item.StringVal, item.rowid, "
        "minDifficulty.rowid, maxDifficulty.rowid, item.TooltipString FROM AiFavoredItems item INNER JOIN "
        "AiLists list ON item.ListType = list.ListType INNER JOIN %s indexer ON item.Item = indexer.%s LEFT "
        "OUTER JOIN Difficulties minDifficulty ON minDifficulty.DifficultyType = list.MinDifficulty LEFT "
        "OUTER JOIN Difficulties maxDifficulty ON maxDifficulty.DifficultyType = list.MaxDifficulty WHERE "
        "list.System = \"%s\" AND list.ListType = ?",
        itemTable, itemColumn, systemName);
    auto* connection = Context::Globals::GetContext()->GetGameplayDatabase();
    ::Database::QueryPtr query(connection->Query(sql.c_str(), -1));
    return query;
}

// Linux XP2 RVA 0x21c2e40
template<>
bool GetQueryVal<bool>(::Database::IDatabaseQuery1* query) {
    return query->GetBool(2);
}

// Linux XP2 RVA 0x21c2e60
template<>
int GetQueryVal<int>(::Database::IDatabaseQuery1* query) {
    return query->GetInt(3);
}

// Linux XP2 RVA 0x21c2e80
template<>
::String::Basic GetQueryVal<::String::Basic>(::Database::IDatabaseQuery1* query) {
    return ::String::Basic(query->GetText(4));
}

// Linux XP2 RVA 0x21c2eb0
::String::Basic GetTooltipString(::Database::IDatabaseQuery1 * query) {
    return String::Basic(query->GetText(8));
}

} // namespace GameCore::AI::Lists
