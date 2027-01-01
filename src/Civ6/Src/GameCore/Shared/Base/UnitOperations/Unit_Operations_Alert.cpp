#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Alert.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95700
void Alert::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d95730
Alert * Alert::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_Alert.cpp)", "Shared/Base/UnitOperations/Unit_Operations_Alert.cpp"),
        24, 51, 0) Alert();
}

// Linux XP2 RVA 0x2d95770
UnitOperationTypes Alert::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d957a0
Alert::Alert() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d957d0
bool Alert::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType *) const {
    if (!pkUnit->GetFormation()) {
        return false;
    }

    if (pkUnit->IsHuman() && pkUnit->GetFortifyTurns() == 0) {
        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        const auto * formation = pkUnit->GetFormation();
        if (Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) >
                Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }
    }

    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->IsEmbarked()) return false;
    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT) return false;
    if (bIsExclusionTest) return true;
    return !IsEnemyVisible(pkUnit);
}

// Linux XP2 RVA 0x2d958d0
void Alert::Start(Unit::Instance * pkUnit, const Node &, StartData &) {
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID());
}

// Linux XP2 RVA 0x2d95920
bool Alert::Update(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    const int fortifyTurnMax = Context::Globals::GetParameters()->FORTIFY_TURN_MAX();
    if (pkUnit->IsFortifyable()) {
        if (pkUnit->GetFortifyTurns() < fortifyTurnMax) {
            pkUnit->SetFortifyTurns(pkUnit->GetFortifyTurns() + 1);
        } else {
            Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SENTRY);
        }
    }
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2d95990
bool Alert::CheckComplete(Unit::Instance * pkUnit, const Node &, ProcessingData & kCallerData) {
    if (pkUnit && IsEnemyVisible(pkUnit)) {
        kCallerData.bDone = true;
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    } else {
        kCallerData.bDone = false;
        kCallerData.bSegmentDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2d959e0
bool Alert::TurnStartCheck(Unit::Instance * pkUnit) {
    if (pkUnit && IsEnemyVisible(pkUnit)) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d95a20
bool Alert::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_SENTRY) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2d95a70
bool Alert::IsEnemyVisible(const Unit::Instance * pkUnit) const {
    const Map::Instance * pkMap = Context::Globals::GetMap();
    Unit::Sight::PlotArray aPlotArray;
    aPlotArray.reserve(64);
    aPlotArray = pkUnit->GetSightPlots();
    const Map::Player::Visibility::Instance * pkPlayerVis = pkUnit->GetOwner() != PlayerTypes::NO_PLAYER
        ? &Context::Globals::GetPlayerVisibility(pkUnit->GetOwner())
        : nullptr;
    const Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (aPlotArray.size() != 0) {
        for (Unit::Sight::PlotArray::const_iterator itr = aPlotArray.begin(); itr != aPlotArray.end(); ++itr) {
            const Map::Plot::Instance * pkPlot = pkMap->GetPlot(static_cast<int>(itr->m_uiIndex));
            if (pkPlot) {
                const auto & kPlotUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 0u);
                for (auto unitItr = kPlotUnits.begin(); unitItr != kPlotUnits.end(); ++unitItr) {
                    const Unit::Instance * pkLoopUnit = Unit::CManager::GetUnit(*unitItr);
                    if (pkLoopUnit && pkPlayerVis) {
                        if (pkPlayerVis->IsVisible(pkLoopUnit)) {
                            if (!pkLoopUnit->IsDelayedDeath()) {
                                if (pkLoopUnit->GetOwner() != pkUnit->GetOwner()) {
                                    if (kPlayer.IsAtWarWith(pkLoopUnit->GetOwner())) return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d95c70
Request Alert::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
