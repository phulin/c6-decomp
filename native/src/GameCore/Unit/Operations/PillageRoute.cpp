#include "GameCore/Unit/Operations/PillageRoute.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da5e30
void PillageRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da5e60
PillageRoute * PillageRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PillageRoute.cpp",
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
    const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
    const auto * parameters = Context::Globals::GetParameters();
    const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST() : parameters->PILLAGE_MOVEMENT_COST();
    if (!pkUnit->CanMove()) return false;
    if (pkPlot->GetRouteType() == RouteTypes::NO_ROUTE) return false;
    if (pkPlot->IsRoutePillaged()) return false;
    if (bIsExclusionTest) return false;

    const FixedPoint movesRemaining = pkUnit->GetMovesRemaining();
    const FixedPoint maxMoves(pkUnit->GetMaxMoves());
    if (movesRemaining < maxMoves) {
        const FixedPoint currentMoves = pkUnit->GetMovesRemaining();
        const FixedPoint pillageCost(movementCost);
        return !(currentMoves < pillageCost);
    }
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
