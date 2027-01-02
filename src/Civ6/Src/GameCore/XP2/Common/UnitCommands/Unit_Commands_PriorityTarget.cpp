#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\UnitCommands\Unit_Commands_PriorityTarget.cpp)", "XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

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

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8ea90
PriorityTarget* PriorityTarget::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        31, 51, 0) PriorityTarget();
}

// Linux XP2 RVA 0x2d8ead0
PriorityTarget::PriorityTarget() {
    m_uiCommandTypeHash = Types::PRIORITY_TARGET;
}

// Linux XP2 RVA 0x2d8eaf0
bool PriorityTarget::CanStart(const GameCore::Unit::Instance* pkUnit,
                              const Command& kRequest, bool bIsExclusionTest,
                              ResultsType* pkResults) {
    if (!pkUnit->GetFormation()) return false;
    if (pkUnit->GetMovesRemaining() <= GameCore::FixedPoint(0)) return false;
    if (!pkUnit->GetCanAttackAfterMoving() && pkUnit->HasMoved()) {
        return false;
    }
    if (pkUnit->GetDomain() == static_cast<GameCore::DomainTypes>(2) && pkUnit->IsEmbarked() &&
        !pkUnit->GetCombatModifiers().CanFightWhileEmbarked()) {
        return false;
    }
    if (!pkUnit->GetCombatModifiers().CanBypassCombatUnits()) {
        return false;
    }
    if (pkUnit->GetRangedCombat() > 0 || pkUnit->GetBombardCombat() > 0) {
        if (bIsExclusionTest) return true;
        const auto& units = Context::Globals::GetMap()->GetUnits().GetUnits(
            pkUnit->GetLayeredLocation());
        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit->GetFormation(), units, false) >
            Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
            return false;
        }

        const auto* map = Context::Globals::GetMap();
        const PlotCoord origin(pkUnit->GetLocation());
        const auto owner = pkUnit->GetOwner();
        const int range = pkUnit->GetRange();
        Context::Globals::GetPlayer(owner);
        const auto& visibility = Context::Globals::GetPlayerVisibility(owner);
        bool rangeGreaterThanTwo = false;
        if (range >= 3) rangeGreaterThanTwo = true;
        PlotCoord target;
        if (kRequest.pkParameters) {
            target = GetParameters(kRequest.pkParameters)->AsLocation();
        }

        if (!target.IsValid()) {
            if (pkResults != nullptr) {
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
                bool any = false;

                // Linux XP2 RVA 0x2d8f2a0
                const auto visit = [pkUnit, &plotIndices, &attackTypes, map, range, rangeGreaterThanTwo,
                                    &origin, &visibility, &any](const Map::Plot::Instance* plot) {
                    if (!visibility.IsVisible(plot->GetLocation())) {
                        return;
                    }
                    if (!rangeGreaterThanTwo &&
                        !Unit::Sight::Manager::CanSeePlot(pkUnit, pkUnit->GetOwner(), range,
                                                          origin, plot->GetLocation())) {
                        return;
                    }
                    if (map->GetPlotDistance(origin, plot->GetLocation()) > range) {
                        return;
                    }

                    plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
                    if (Combat::Manager::TestPriorityTargetAttackInto(pkUnit, plot->GetLocation())) {
                        attackTypes.push_back(0x34fec04du);
                        any |= attackTypes.back() != 0;
                    } else {
                        attackTypes.push_back(0u);
                    }
                };
                map->IterateNeighbors(origin, range, visit);

                if (plotIndices.size() != 0) {
                    pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
                    pkResults->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
                }
                return any;
            }
            return true;
        } else {
            if (map->GetPlotDistance(origin, target) <= range &&
                visibility.GetRevealedState(target) == GameCore::RevealedState::VISIBLE &&
                (rangeGreaterThanTwo || Unit::Sight::Manager::CanSeePlot(pkUnit, owner, range, origin, target))) {
                if (Combat::Manager::TestPriorityTargetAttackInto(pkUnit, target)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d8efd0
void PriorityTarget::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (Combat::Manager::TestPriorityTargetAttackInto(
            pkUnit, GetParameters(kCommand.pkParameters)->AsLocation())) {
        Combat::Manager::PriorityTargetAttackInto(
            pkUnit, GetParameters(kCommand.pkParameters)->AsLocation());
    }
    pkUnit->FinishMoves();
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d8f0d0
Request PriorityTarget::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    return request;
}

// Linux XP2 RVA 0x2d8f120
SharedParameters::InstanceRef PriorityTarget::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        185, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
