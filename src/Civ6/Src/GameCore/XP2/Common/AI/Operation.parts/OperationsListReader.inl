#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationsListReader.hpp"

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Reconstruction/inc/GameCore/Definitions/GetTargetTypeDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

#include <algorithm>

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2169380
inline const char * OperationsListReader::GetListSizeQuery() {
    return "SELECT COUNT(*) AS NumberOfNodes FROM AllowedOperations WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693b0
inline const char * OperationsListReader::GetBaseListQuery() {
    return "SELECT BaseList FROM AiOperationLists WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693c0
inline const char * OperationsListReader::GetValueQuery() {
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
inline void OperationsListReader::Apply(Database::IDatabaseQuery1 * query, OperationDefList & curList) {
    const int nameHash = static_cast<int>(Utilities::MakeHash(query->GetText(0)));
    if (query->GetBool(1)) {
        // Linux XP2 RVA 0x2169aa0
        const auto matches = [&nameHash](const OperationDef & def) { return nameHash == def.NameHash; };
        auto * it = std::find_if(curList.begin(), curList.end(), matches);
        if (it != curList.end()) curList.erase(it);
        return;
    }

    const auto & targets = Definitions::GetTargetTypeDefinitions();
    const auto & targetDef = targets.Find(Utilities::MakeHash(query->GetText(2)));
    const AiTargetType targetType = targetDef
        ? static_cast<AiTargetType>(targetDef->GetCollectionIndex())
        : static_cast<AiTargetType>(-1);
    const char * name = query->GetText(0);
    curList.push_back(OperationDef(name, nameHash, targetType, query->GetText(3)));
    curList.back().Priority = static_cast<Control::ControlPriority>(query->GetInt(4));
    curList.back().MaxDistInRegion = query->GetInt(5);
    curList.back().MaxDistInArea = query->GetInt(6);
    curList.back().MaxDistInWorld = query->GetInt(7);
    curList.back().MaxTargetStrength = query->GetInt(8);
    curList.back().MaxTargetDefense = query->GetInt(9);
    curList.back().MinOddsOfSuccess = static_cast<float>(query->GetReal(10));
    curList.back().SelfStart = query->GetBool(11);
    curList.back().OpType = query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL
        ? -1
        : query->GetInt(12);
    curList.back().TargetParameter = query->GetInt(13);
    curList.back().UpdateTeamPoints = query->GetBool(14);
    curList.back().MustBeAtWar = query->GetBool(15);
    curList.back().MustHaveNukes = query->GetBool(16);
    curList.back().MustHaveMinUnits = query->GetInt(17);
    curList.back().EnemyType = query->GetText(18);
    curList.back().TargetLuaScript = query->GetText(19);
    curList.back().ActiveEmergency = query->GetText(20);
}

} // namespace GameCore::AI::Operation
