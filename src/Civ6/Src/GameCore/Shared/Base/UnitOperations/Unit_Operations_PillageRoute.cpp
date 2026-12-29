#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PillageRoute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5e30
void PillageRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da5f00
bool PillageRoute::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit == nullptr || pkPlot == nullptr) return false;
    if (!Rules::Combat::Get().CanPillage(pkUnit)) return false;

    if (pkPlot->GetOwner() != PlayerTypes::NO_PLAYER) {
        const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!player.IsAtWarWith(pkPlot->GetOwner())) return false;
        if (pkUnit->IsBarbarian()) {
            const auto * tribe = Barbarian::Manager::Edit().GetTribe(pkUnit->GetBarbarianTribeIndex());
            if (tribe && tribe->GetPlayerBribeTurnsRemaining(pkPlot->GetOwner()) > 0 &&
                !Barbarian::Manager::Get().GetClansManager().IsClanExcludeUnitType(pkUnit->GetType()))
                return false;
        }
    }

    if (pkPlot->GetCityAttributes().GetDistrictType() != DistrictTypes::NO_DISTRICT) return false;
    int movementCost;
    if (pkUnit->GetCombatModifiers().GetAdvancedPillaging())
        movementCost = Context::Globals::GetParameters()->PILLAGE_ADVANCED_MOVEMENT_COST();
    else
        movementCost = Context::Globals::GetParameters()->PILLAGE_MOVEMENT_COST();

    if (!pkUnit->CanMove()) return false;
    const auto route = pkPlot->GetRouteType();
    if (route == RouteTypes::NO_ROUTE) return false;
    if (pkPlot->IsRoutePillaged()) return false;
    if (bIsExclusionTest) return true;

    if (pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves() &&
        pkUnit->GetMovesRemaining() < movementCost)
        return false;
    return true;
}

// Linux XP2 RVA 0x2da60e0
void PillageRoute::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    if (pkUnit->GetPlot() != nullptr && pkUnit->GetPlot()->IsRoute()) {
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), static_cast<int>(pkUnit->GetPlot()->GetRouteType()));
        Context::Globals::EditMap()->GetRouteBuilder().SetRoutePillaged(pkUnit->GetLocation(), true);
        const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
        const auto * parameters = Context::Globals::GetParameters();
        const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST() : parameters->PILLAGE_MOVEMENT_COST();
        pkUnit->ChangeMovesRemaining(FixedPoint(-movementCost));
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2da5e60
PillageRoute * PillageRoute::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_PillageRoute.cpp"),
        30, 51, 0) PillageRoute();
}

// Linux XP2 RVA 0x2da5ea0
UnitOperationTypes PillageRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da5ed0
PillageRoute::PillageRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
