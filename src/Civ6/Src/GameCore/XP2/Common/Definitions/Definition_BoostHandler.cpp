#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.parts/BoostHandler.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BoostHandlerBoostTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BoostHandlerBoostTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2284560
    static const char * GetPropertySql();
    // XP2 declaration 0x2284590
    static void AssignProperty(GameCore::Definition::BoostHandler * boostHandler, const GameCore::Definition::BoostName * boostTypeReference);
};

inline const char * BoostHandlerBoostTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BoostNames as T1 "
           "inner join BoostHandlers as T2 on T2.TechBoostType = T1.BoostType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BoostHandlerBoostTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BoostHandler * row, const GameCore::Definition::BoostName * value) {
    row->SetBoostTypeReference(value);
}

// Linux XP2 RVA 0x21ec070
void BoostHandler::SetBehaviorTree(const char * behaviorTree) {
    if (behaviorTree) m_BehaviorTree = behaviorTree;
    else m_BehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ec0d0
void BoostHandler::SetHandlerId(const char * handlerId) {
    if (handlerId) m_HandlerId = handlerId;
    else m_HandlerId.Clear();
}

// Linux XP2 RVA 0x21ec130
void BoostHandler::SetLuaScript(const char * luaScript) {
    if (luaScript) m_LuaScript = luaScript;
    else m_LuaScript.Clear();
}

// Linux XP2 RVA 0x21ec190
void BoostHandler::SetOperationName(const char * operationName) {
    if (operationName) {
        m_OperationName = operationName;
        m_OperationNameHash = GameCore::Utilities::MakeHash(operationName);
    } else {
        m_OperationName.Clear();
        m_OperationNameHash = 0;
    }
}

// Linux XP2 RVA 0x21ec230
void BoostHandler::SetUniquenessTag(const char * uniquenessTag) {
    if (uniquenessTag) {
        m_UniquenessTag = uniquenessTag;
        m_UniquenessTagHash = GameCore::Utilities::MakeHash(uniquenessTag);
    } else {
        m_UniquenessTag.Clear();
        m_UniquenessTagHash = 0;
    }
}

// Linux XP2 RVA 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char * winnowFunction) {
    if (winnowFunction) {
        m_WinnowFunction = winnowFunction;
        m_WinnowFunctionHash = GameCore::Utilities::MakeHash(winnowFunction);
    } else {
        m_WinnowFunction.Clear();
        m_WinnowFunctionHash = 0;
    }
}

// Linux XP2 RVA 0x21ec330
GameCore::Definition::BoostHandler * BoostHandlerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22243d0
    auto* row = new BoostHandler();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBehaviorTree(nullptr);
    } else {
        row->SetBehaviorTree(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHandlerId(nullptr);
    } else {
        row->SetHandlerId(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLuaScript(nullptr);
    } else {
        row->SetLuaScript(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationName(nullptr);
    } else {
        row->SetOperationName(query->GetText(4));
    }
    row->SetTechBoostType(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetUniquenessTag(nullptr);
    } else {
        row->SetUniquenessTag(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetWinnowFunction(nullptr);
    } else {
        row->SetWinnowFunction(query->GetText(7));
    }
    return row;
}

// Linux XP2 RVA 0x21ec560
void ResolveReferences_BoostHandlerBoostTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BoostHandlerCollection & rows, const GameCore::Definition::BoostNameCollection & targets) {
    BoostHandlerBoostTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ec210
void BoostHandler::SetTechBoostType(const char * techBoostType) {
    if (techBoostType) {
        m_TechBoostType = techBoostType;
    } else {
        m_TechBoostType.Empty();
    }
}

// Linux XP2 RVA 0x21ec540
const char * BoostHandlerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostHandlers";
}

// Linux XP2 RVA 0x21ec550
const char * BoostHandlerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BehaviorTree, HandlerId, LuaScript, OperationName, TechBoostType, UniquenessTag, "
           "WinnowFunction FROM BoostHandlers ORDER BY rowid";
}

} // namespace GameCore::Definition
