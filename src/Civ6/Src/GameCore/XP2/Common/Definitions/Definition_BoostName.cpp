#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af90
const char * BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

// Linux XP2 RVA 0x21ec5b0
GameCore::Definition::BoostName * BoostNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22245e0
    auto* row = new BoostName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBoostType(query->GetText(1));
    row->SetBoostValue(query->GetInt(2));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.parts/BoostName.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char * boostType) {
    if (boostType) {
        m_BoostType = boostType;
        m_BoostTypeHash = GameCore::Utilities::MakeHash(boostType);
    } else {
        m_BoostType.Empty();
        m_BoostTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ec650
const char * BoostNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostNames";
}

// Linux XP2 RVA 0x21ec660
const char * BoostNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BoostType, BoostValue FROM BoostNames ORDER BY rowid";
}

} // namespace GameCore::Definition
