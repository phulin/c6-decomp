#include "GameCore/Unit/Operations/Heal.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace Localization { String Lookup(const char * key); }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9fba0
void Heal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9fbd0
Heal * Heal::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.cpp",
        25, 51, 0) Heal();
}

// Linux XP2 RVA 0x2d9fc10
UnitOperationTypes Heal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc40
Heal::Heal() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9fc70
bool Heal::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetDamage() <= 0 || !pkUnit->GetFormation()) {
        return false;
    }

    if (pkUnit->IsHuman() && pkUnit->GetFortifyTurns() == 0) {
        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const auto * formation = pkUnit->GetFormation();
        const auto unitCount = Placement::GetFriendlyUnitsOfTypeCount(formation, units, false);
        if (unitCount > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }
    }

    if (!pkUnit->IsFortifyable() || pkUnit->IsWaiting()) {
        return false;
    }
    const bool canStart = !pkUnit->IsEmbarked();
    if (!canStart || bIsExclusionTest) {
        return canStart;
    }
    if (CannotHealThisTerritory(pkUnit)) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_UNITOPERATIONS_CANNOT_REPAIR_BLOCKED_BY_POLICY");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9fdd0
bool Heal::Update(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (!pkUnit->HasMoved() && pkUnit->IsFortifyable() &&
        pkUnit->GetFortifyTurns() < Context::Globals::GetParameters()->FORTIFY_TURN_MAX()) {
        pkUnit->SetFortifyTurns(pkUnit->GetFortifyTurns() + 1);
    }
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2d9fe30
bool Heal::CheckComplete(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (pkUnit->GetDamage() <= 0 || CannotHealThisTerritory(pkUnit)) {
        kCallerData.bDone = true;
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        return false;
    }
    kCallerData.bDone = false;
    kCallerData.bSegmentDone = true;
    return true;
}

// Linux XP2 RVA 0x2d9fe90
bool Heal::TurnStartCheck(Unit::Instance * pkUnit) {
    if (pkUnit->GetDamage() > 0 && !CannotHealThisTerritory(pkUnit)) {
        return false;
    }
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    return true;
}

// Linux XP2 RVA 0x2d9fee0
bool Heal::CannotHealThisTerritory(const Unit::Instance * pkUnit) const {
    const auto & player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto & movement = Rules::Movement::Get();
    const auto territory = movement.GetDiplomaticTerritory(pkUnit->GetOwner(), pkUnit->GetPlot());
    bool cannotHeal = false;
    switch (territory) {
    case TerritoryTypes::ENEMY_TERRITORY:
        cannotHeal = player.GetUnits().IsNoForeignHeal();
        break;
    case TerritoryTypes::NEUTRAL_TERRITORY:
        cannotHeal = player.GetUnits().IsNoNeutralHeal();
        break;
    default:
        break;
    }
    return cannotHeal;
}

} // namespace GameCore::Unit::Operations
