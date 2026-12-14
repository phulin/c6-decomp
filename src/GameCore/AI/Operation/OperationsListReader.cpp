#include "GameCore/AI/Operation/OperationsListReader.hpp"

#include "Database/Interfaces.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Types/Vector.hpp"

#include <algorithm>

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2169380
const char* OperationsListReader::GetListSizeQuery() {
    return "SELECT COUNT(*) AS NumberOfNodes FROM AllowedOperations WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693b0
const char* OperationsListReader::GetBaseListQuery() {
    return "SELECT BaseList FROM AiOperationLists WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693c0
const char* OperationsListReader::GetValueQuery() {
    return "SELECT OP.OperationDef, OP.RemoveRef, DEF.TargetType, DEF.BehaviorTree, DEF.Priority, "
           "DEF.MaxTargetDistInRegion, DEF.MaxTargetDistInArea, DEF.MaxTargetDistInWorld, "
           "DEF.MaxTargetStrength, DEF.MaxTargetDefense, DEF.MinOddsOfSuccess, DEF.SelfStart, "
           "OPTYPE.Value, DEF.TargetParameter, DEF.AllowTargetUpdate, DEF.MustBeATWar, DEF.MustHaveNukes, "
           "DEF.MustHaveUnits, DEF.EnemyType, DEF.TargetLuaScript, DEF.ActiveEmergency "
           "FROM AllowedOperations OP INNER JOIN AiOperationDefs DEF ON OP.OperationDef = DEF.OperationName "
           "INNER JOIN TargetTypes TARGET ON DEF.TargetType = TARGET.TargetType "
           "LEFT JOIN AiOperationTypes OPTYPE ON DEF.OperationType = OPTYPE.OperationType "
           "WHERE OP.ListType = ? ORDER BY OP.rowid";
}

// Linux XP2 RVA 0x21693d0
void OperationsListReader::Apply(Database::IDatabaseQuery1* query, OperationDefList& curList) {
    const int nameHash = static_cast<int>(Utilities::MakeHash(query->GetText(0)));
    if (query->GetBool(1)) {
        // Linux XP2 RVA 0x2169aa0
        const auto matches = [&nameHash](const OperationDef& def) { return def.NameHash == nameHash; };
        auto* found = std::find_if(curList.begin(), curList.end(), matches);
        if (found != curList.end()) curList.erase(found);
        return;
    }

    const auto& targets = Definitions::GetTargetTypeDefinitions();
    const auto* target = targets.Find(Utilities::MakeHash(query->GetText(2)));
    const auto type = target ? static_cast<AiTargetType>(target->GetCollectionIndex()) : AiTargetType{-1};
    const char* name = query->GetText(0);
    curList.push_back(OperationDef(name, nameHash, type, query->GetText(3)));
    auto& def = curList.back();
    def.Priority = static_cast<Control::ControlPriority>(query->GetInt(4));
    def.MaxDistInRegion = query->GetInt(5);
    def.MaxDistInArea = query->GetInt(6);
    def.MaxDistInWorld = query->GetInt(7);
    def.MaxTargetStrength = query->GetInt(8);
    def.MaxTargetDefense = query->GetInt(9);
    def.MinOddsOfSuccess = query->GetFloat(10);
    def.SelfStart = query->GetBool(11);
    def.OpType = query->ColumnType(12) == Database::Null ? -1 : query->GetInt(12);
    def.TargetParameter = query->GetInt(13);
    def.UpdateTeamPoints = query->GetBool(14);
    def.MustBeAtWar = query->GetBool(15);
    def.MustHaveNukes = query->GetBool(16);
    def.MustHaveMinUnits = query->GetInt(17);
    auto text = [query](int column) {
        const char* value = query->GetText(column);
        return value ? value : "";
    };
    def.EnemyType = text(18);
    def.TargetLuaScript = text(19);
    def.ActiveEmergency = text(20);
}

} // namespace GameCore::AI::Operation
