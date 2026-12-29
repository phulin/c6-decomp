#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MajorStartingUnit.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/MajorStartingUnitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201c70
GameCore::Definition::MajorStartingUnit * MajorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e210
    auto* row = new MajorStartingUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiOnly(query->GetBool(1));
    row->SetDifficultyDelta(query->GetFloat(2));
    row->SetDistrict(query->GetText(3));
    row->SetEra(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(5));
    }
    row->SetIsNotStartTile(query->GetBool(6));
    row->SetIsOnDistrictCreated(query->GetBool(7));
    row->SetQuantity(query->GetInt(8));
    row->SetUnit(query->GetText(9));
    return row;
}

} // namespace GameCore::Definition
