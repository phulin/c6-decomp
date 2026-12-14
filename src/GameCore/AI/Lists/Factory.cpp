#include "GameCore/AI/Lists/Factory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"

#include <string>

namespace GameCore::AI::Lists {
namespace {

using Query = std::unique_ptr<Database::IDatabaseQuery1>;

// The four format strings in XP2 share the projection and difficulty joins.
// Keep item.rowid distinct from indexer.rowid. Both are used for moves.
Query makeQuery(const char* table, const char* column, const char* system,
                const char* filter, const char* prefix = "") {
    std::string sql(prefix);
    sql += "SELECT indexer.rowid, item.Item, item.Favored, item.Value, item.StringVal, item.rowid, "
           "minDifficulty.rowid, maxDifficulty.rowid, item.TooltipString FROM AiFavoredItems item "
           "INNER JOIN AiLists list ON item.ListType = list.ListType INNER JOIN ";
    sql += table;
    sql += " indexer ON item.Item = indexer.";
    sql += column;
    sql += " LEFT OUTER JOIN Difficulties minDifficulty ON minDifficulty.DifficultyType = list.MinDifficulty "
           "LEFT OUTER JOIN Difficulties maxDifficulty ON maxDifficulty.DifficultyType = list.MaxDifficulty "
           "WHERE list.System = \"";
    sql += system;
    sql += "\" AND ";
    sql += filter;
    return Query(Context::Globals::GetContext()->GetGameplayDatabase()->Query(sql.c_str(), -1));
}

} // namespace

// Linux XP2 RVA 0x21c2b80
Query Factory::MakeLeaderQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    return makeQuery(itemTable, itemColumn, systemName,
        "list.LeaderType IN (SELECT Leader_Traits.Trait_Name FROM Leader_Traits "
        "WHERE Leader_Traits.Trait_Name IS NOT NULL) ORDER BY indexer.rowid",
        "WITH Leader_Traits(Leader_Name, Trait_Name) AS ( SELECT Leaders.LeaderType, LeaderTraits.TraitType "
        "FROM Leaders LEFT OUTER JOIN LeaderTraits ON LeaderTraits.LeaderType = Leaders.LeaderType "
        "WHERE Leaders.LeaderType = ? UNION ALL SELECT traits.LeaderType, traits.TraitType "
        "FROM LeaderTraits traits, Leader_Traits INNER JOIN Leaders parent ON parent.LeaderType = Leader_Traits.Leader_Name "
        "WHERE traits.LeaderType = parent.InheritFrom ) ");
}

// Linux XP2 RVA 0x21c2c30
Query Factory::MakeCivilizationQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    return makeQuery(itemTable, itemColumn, systemName,
        "list.LeaderType IN ( SELECT TraitType FROM CivilizationTraits WHERE CivilizationType = ? )");
}

// Linux XP2 RVA 0x21c2ce0
Query Factory::MakeAgendaQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    return makeQuery(itemTable, itemColumn, systemName,
        "list.AgendaType IN ( SELECT TraitType FROM AgendaTraits WHERE AgendaType = ? )");
}

// Linux XP2 RVA 0x21c2d90
Query Factory::MakeListQuery(const char* itemTable, const char* itemColumn, const char* systemName) {
    return makeQuery(itemTable, itemColumn, systemName, "list.ListType = ?");
}

} // namespace GameCore::AI::Lists
