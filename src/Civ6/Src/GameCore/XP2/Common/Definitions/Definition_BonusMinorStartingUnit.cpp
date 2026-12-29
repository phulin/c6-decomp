#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BonusMinorStartingUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BonusMinorStartingUnit.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb3f0
GameCore::Definition::BonusMinorStartingUnit * BonusMinorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2223150
    auto* row = new BonusMinorStartingUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDifficultyDelta(query->GetFloat(1));
    row->SetDistrict(query->GetText(2));
    row->SetEra(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(4));
    }
    row->SetIsOnDistrictCreated(query->GetBool(5));
    row->SetQuantity(query->GetInt(6));
    row->SetUnit(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition
