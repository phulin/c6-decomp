#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource_XP1.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char * tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.Clear();
}

// Linux XP2 RVA 0x231b9e0
const char * DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource_XP1CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f44c0
GameCore::Definition::DiplomaticVisibilitySource_XP1 * DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222e000
    auto* row = new DiplomaticVisibilitySource_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTradePostTrait(nullptr);
    } else {
        row->SetTradePostTrait(query->GetText(1));
    }
    row->SetVisibilitySourceType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
