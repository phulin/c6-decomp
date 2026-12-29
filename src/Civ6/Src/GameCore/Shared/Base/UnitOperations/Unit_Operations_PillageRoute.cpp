#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PillageRoute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/PillageRoute.cpp.h"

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

} // namespace GameCore::Unit::Operations
