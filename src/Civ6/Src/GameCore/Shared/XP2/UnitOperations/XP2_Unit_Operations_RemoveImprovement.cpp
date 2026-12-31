#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc78e0
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc79e0
bool RemoveImprovement::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType *) const {
    if (!pkUnit || !pkPlot) {
        return false;
    }
    if (pkUnit->GetBuildCharges() <= 0) {
        return false;
    }
    if (pkUnit->IsGreatPerson()) {
        return false;
    }
    if (!pkUnit->CanMove()) {
        return false;
    }
    if (pkUnit->IsGreatPerson()) {
        return false;
    }
    if (pkPlot->GetImprovementType() == static_cast<GameCore::ImprovementTypes>(-1)) {
        return false;
    }
    const auto * const pkImprovementInfo = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<uint>(pkPlot->GetImprovementType()));
    if (!pkImprovementInfo->IsRemovable()) {
        return false;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex())) {
        return false;
    }
    const bool bFlooded = GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex());
    if (bFlooded) {
        return false;
    }
    bool bFriendlyTerritory = false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) {
        bFriendlyTerritory = true;
    } else if (pkPlot->GetImprovementOwner() == pkUnit->GetOwner()) {
        bFriendlyTerritory = true;
    } else if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto & kPlotOwner = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
        if (kPlotOwner.GetInfluence().GetSuzerain() == pkUnit->GetOwner()) {
            bFriendlyTerritory = true;
        }
    }
    return bFriendlyTerritory;
}

// Linux XP2 RVA 0x2dc7910
RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\XP2\UnitOperations\XP2_Unit_Operations_RemoveImprovement.cpp)", "Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveImprovement.cpp"),
        32, 51, 0) RemoveImprovement();
}

// Linux XP2 RVA 0x2dc7980
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
