#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameCore/Definition/GameSpeed.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9a50
void GameSpeed::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f9af0
void GameSpeed::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GameSpeedCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9b50
GameSpeed * GameSpeedCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22350a0
    auto* row = new GameSpeed();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicUnlockMaxCost(query->GetInt(1));
    row->SetCivicUnlockMinCost(query->GetInt(2));
    row->SetCivicUnlockPerTurnDrop(query->GetInt(3));
    row->SetCostMultiplier(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(5));
    }
    row->SetGameSpeedType(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(7));
    }
    return row;
}

} // namespace GameCore::Definition
