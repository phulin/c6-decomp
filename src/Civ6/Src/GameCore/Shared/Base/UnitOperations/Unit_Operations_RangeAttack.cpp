#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RangeAttack.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6c20
void RangeAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da6cf0
bool RangeAttack::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    if (Combat::Manager::TestRangedAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation())) {
        Combat::Manager::RangedAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation());
        kCallerData.bDone = true;
    }
    return false;
}

// Linux XP2 RVA 0x2da6d80
bool RangeAttack::HasNecessaryVisionOfPlot(const Unit::Instance * pkUnit,
        const Map::Player::Visibility::Instance & kPlayerVis, PlayerTypes ePlayer,
        PlotCoord kLocation, PlotCoord kTargetLocation, int iRange, bool bIndirectFire) const {
    if (kPlayerVis.GetRevealedState(kTargetLocation) == RevealedState::VISIBLE) {
        if (bIndirectFire) return true;
        if (Unit::Sight::Manager::CanSeePlot(pkUnit, ePlayer, iRange,
                                             kLocation, kTargetLocation)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da6de0
bool RangeAttack::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
        const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit->GetFormation()) return false;
    if (!pkUnit->GetCanAttackAfterMoving() && pkUnit->HasMoved()) return false;
    if (!Rules::Combat::Get().CanFightWhileEmbarked(pkUnit, CombatTypes::COMBAT_RANGED)) return false;
    if (pkUnit->GetDomain() == static_cast<DomainTypes>(1)) return false;

    if (pkUnit->GetRangedCombat() <= 0 && pkUnit->GetBombardCombat() <= 0) return false;
    if (!bIsExclusionTest) {
        const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), units, false) >
            Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return false;

        const PlotCoord origin = pkUnit->GetLocation();
        const auto owner = pkUnit->GetOwner();
        const int range = pkUnit->GetRange();
        const auto & visibility = Context::Globals::GetPlayerVisibility(owner);
        const bool indirectFire = range > 2;
        PlotCoord target;
        if (kRequest.pkParameters) target = GetParameters(kRequest.pkParameters.get())->AsLocation();
        else target = PlotCoord();

        if (!target.IsValid()) {
            if (pkResults) {
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
                bool any = false;
                if (indirectFire) {
                    const auto & ringMap = Map::GetInstance();
                    for (int ring = 1; ring <= range; ++ring) {
                        // Linux XP2 RVA 0x2da76b0
                        ringMap.IterateRing(origin, static_cast<unsigned int>(ring),
                            [&plotIndices, &attackTypes, &any, &pkUnit, &visibility](
                                const Map::Plot::Instance * plot) {
                                if (!plot) return;
                                if (visibility.GetRevealedState(plot->GetLocation()) != RevealedState::VISIBLE) return;
                                plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
                                attackTypes.push_back(
                                    Combat::Manager::TestRangedAttackInto(pkUnit, plot->GetLocation())
                                        ? 0x34fec04du : 0u);
                                any |= attackTypes.back() != 0;
                            });
                    }
                } else {
                    Unit::Sight::PlotArray plots;
                    plots.reserve(64);
                    Unit::Sight::Manager::GetSightPlots(owner, range, origin.x, origin.y,
                            pkUnit->CanSeeThroughFeatures(), pkUnit->CanSeeThroughTerrain(), plots);
                    if (plots.size() != 0) {
                        plotIndices.reserve(plots.size());
                        attackTypes.reserve(plots.size());
                        for (Unit::Sight::PlotArray::const_iterator entry = plots.begin();
                                entry != plots.end(); ++entry) {
                            if (entry->m_iRing <= range) {
                                const auto * plot = Context::Globals::GetMap()->GetPlot(entry->m_uiIndex);
                                plotIndices.push_back(entry->m_uiIndex);
                                attackTypes.push_back(Combat::Manager::TestRangedAttackInto(pkUnit, plot->GetLocation())
                                    ? 0x34fec04du : 0u);
                                any |= attackTypes.back() != 0;
                            }
                        }
                    }
                }
                if (plotIndices.size() != 0) {
                    pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
                    pkResults->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
                }
                return any;
            }
            return true;
        }

        if (!kRequest.pkParameters) return false;
        const auto modifiers = kRequest.pkParameters->GetModifiers();
        if (Context::Globals::GetMap()->GetPlotDistance(origin, target) <= range) {
            if (HasNecessaryVisionOfPlot(pkUnit, visibility, owner, origin, target, range, indirectFire)) {
                if (Combat::Manager::TestRangedAttackInto(pkUnit, target)) {
                    if (modifiers == 16) {
                        const auto & targetUnits = Context::Globals::GetMap()->GetUnits().GetUnits(target, pkUnit->GetLocationLayer());
                        for (const auto & unitId : targetUnits) {
                            const auto * unit = Unit::CManager::GetUnit(unitId);
                            if (unit && unit->IsCombat()) return true;
                        }
                    } else {
                        return true;
                    }
                }
            }
        }
    } else {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da7470
bool RangeAttack::MakeRequest(const PlotCoord & kLocation, Request * pkRequest) {
    const auto *handler = static_cast<const RangeAttack *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kLocation);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2da7530
SharedParameters::InstanceRef RangeAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_RangeAttack.cpp"),
        230, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
