#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x221ae60
GameCore::Definition::Type * TypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22732b0
    auto* row = new Type();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHash(query->GetInt(1));
    row->SetKind(query->GetText(2));
    row->SetType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221ae00
void Type::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}

// Linux XP2 RVA 0x221ae20
void Type::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}

// Linux XP2 RVA 0x221af20
const char * TypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Types";
}

// Linux XP2 RVA 0x221af30
const char * TypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind, Type FROM Types ORDER BY rowid";
}

} // namespace GameCore::Definition
