#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_RangeAttack.cpp)", "Shared/Base/UnitOperations/Unit_Operations_RangeAttack.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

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

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6c20
void RangeAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da6c50
RangeAttack * RangeAttack::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        27, 51, 0) RangeAttack();
}

// Linux XP2 RVA 0x2da6c90
UnitOperationTypes RangeAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da6cc0
RangeAttack::RangeAttack() {
    m_uiOperationTypeHash = GetOperationHash();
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

    if (pkUnit->GetRangedCombat() > 0 || pkUnit->GetBombardCombat() > 0) {
        if (bIsExclusionTest) {
            return true;
        } else {
            const auto & units = Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
            if (Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), units, false) >
                Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) return false;

            const Map::Instance * pkMap = Context::Globals::GetMap();
            const PlotCoord origin = pkUnit->GetLocation();
            const auto owner = pkUnit->GetOwner();
            const int range = pkUnit->GetRange();
            const auto & visibility = Context::Globals::GetPlayerVisibility(owner);
            bool indirectFire = false;
            if (range >= 3) {
                indirectFire = true;
            }

            const PlotCoord target = kRequest.pkParameters ? GetParameters(kRequest.pkParameters.get())->AsLocation() : PlotCoord();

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
                                    const auto * plot = pkMap->GetPlot(entry->m_uiIndex);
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
            if (pkMap->GetPlotDistance(origin, target) <= range) {
                if (HasNecessaryVisionOfPlot(pkUnit, visibility, owner, origin, target, range, indirectFire)) {
                    if (Combat::Manager::TestRangedAttackInto(pkUnit, target)) {
                        if (modifiers == 16) {
                            const auto & targetUnits = pkMap->GetUnits().GetUnits(target, pkUnit->GetLocationLayer());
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
        }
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
        kSourceFile,
        230, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
