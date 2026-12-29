#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_XP2.parts/Improvement_XP2.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/ImprovementInitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cbe0
const char * Improvement_XP2::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x2200f40
GameCore::Definition::Improvement_XP2 * Improvement_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d5a0
    auto* row = new Improvement_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowImpassableMovement(query->GetBool(1));
    row->SetIsBuildOnAdjacentPlot(query->GetBool(2));
    row->SetIsDisasterResistant(query->GetBool(3));
    row->SetImprovementType(query->GetText(4));
    row->SetIsPreventsDrought(query->GetBool(5));
    return row;
}

// Linux XP2 RVA 0x2200f00
void Improvement_XP2::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2201030
const char * Improvement_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements_XP2";
}

// Linux XP2 RVA 0x2201040
const char * Improvement_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowImpassableMovement, BuildOnAdjacentPlot, DisasterResistant, ImprovementType, "
           "PreventsDrought FROM Improvements_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
