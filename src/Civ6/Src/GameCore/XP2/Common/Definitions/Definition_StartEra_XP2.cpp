#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartEra_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22183e0
void StartEra_XP2::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Clear();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e5d0
const char * StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/StartEra_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218460
GameCore::Definition::StartEra_XP2 * StartEra_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f080
    auto* row = new StartEra_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiploVP(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraType(nullptr);
    } else {
        row->SetEraType(query->GetText(2));
    }
    return row;
}

} // namespace GameCore::Definition
