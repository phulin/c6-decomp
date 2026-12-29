#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Heal.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9fba0
void Heal::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9fc10
UnitOperationTypes Heal::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fc70
bool Heal::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (pkUnit->GetDamage() <= 0 || !pkUnit->GetFormation()) {
        return false;
    }

    if (pkUnit->IsHuman() && pkUnit->GetFortifyTurns() == 0) {
        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const auto * formation = pkUnit->GetFormation();
        if (Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) > Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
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
    const auto territory = Rules::Movement::Get().GetDiplomaticTerritory(pkUnit->GetOwner(), pkUnit->GetPlot());
    if (territory == TerritoryTypes::ENEMY_TERRITORY) {
        if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits().IsNoForeignHeal()) {
            return true;
        }
    } else if (territory == TerritoryTypes::NEUTRAL_TERRITORY) {
        if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits().IsNoNeutralHeal()) {
            return true;
        }
    }
    return false;
}

} // namespace GameCore::Unit::Operations
