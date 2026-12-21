#include "GameCore/Unit/Commands/PriorityTarget.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "FixedPointT.inl"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8ea90
PriorityTarget* PriorityTarget::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp",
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
    if (!pkUnit->GetFormation() || pkUnit->GetMovesRemaining() <= GameCore::FixedPoint(0)) {
        return false;
    }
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
    if (pkUnit->GetRangedCombat() <= 0 && pkUnit->GetBombardCombat() <= 0) {
        return false;
    }
    if (bIsExclusionTest) {
        return true;
    }

    const auto& units = Context::Globals::GetMap()->GetUnits().GetUnits(
        pkUnit->GetLayeredLocation());
    const auto* formation = pkUnit->GetFormation();
    if (Unit::Placement::GetFriendlyUnitsOfTypeCount(formation, units, false) >
        Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
        return false;
    }

    const auto* map = Context::Globals::GetMap();
    const PlotCoord origin(pkUnit->GetLocation());
    const auto owner = pkUnit->GetOwner();
    const int range = pkUnit->GetRange();
    Context::Globals::GetPlayer(owner);
    const auto& visibility = Context::Globals::GetPlayerVisibility(owner);
    PlotCoord target;
    if (kRequest.pkParameters) {
        target = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    bool canStart = false;
    if (target.IsValid()) {
        if (map->GetPlotDistance(origin, target) <= range &&
            visibility.GetRevealedState(target) == GameCore::RevealedState::VISIBLE &&
            (range > 2 || Unit::Sight::Manager::CanSeePlot(pkUnit, owner, range, origin, target))) {
            canStart = Combat::Manager::TestPriorityTargetAttackInto(pkUnit, target);
        }
    } else if (!pkResults) {
        canStart = true;
    } else {
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
        ::Types::Vector<unsigned int,
            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
        bool any = false;
        const bool rangeGreaterThanTwo = range > 2;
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
            canStart = any;
        }
    }
    return canStart;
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

// Linux XP2 RVA 0x2d8f120
SharedParameters::InstanceRef PriorityTarget::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp",
        185, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8f0d0
Request PriorityTarget::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    return request;
}

// Linux XP2 RVA 0x2d8f3d0
const PriorityTarget::ClassParameters* PriorityTarget::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
