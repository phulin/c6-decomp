#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"

// Linux XP2 RVA 0x21143b0
int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ab20
const char * AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x21e8c30
GameCore::Definition::AiOperationType * AiOperationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22217b0
    auto* row = new AiOperationType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetOperationType(query->GetText(1));
    row->SetValue(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21e8bf0
void AiOperationType::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e8cd0
const char * AiOperationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AiOperationTypes";
}

// Linux XP2 RVA 0x21e8ce0
const char * AiOperationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, OperationType, Value FROM AiOperationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
