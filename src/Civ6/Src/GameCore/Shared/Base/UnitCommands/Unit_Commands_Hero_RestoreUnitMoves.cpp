#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitCommands\Unit_Commands_Hero_RestoreUnitMoves.cpp)", "Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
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
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

bool HeroRestoreUnitMoves::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                              const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto location = kPlot.GetLocation();
    const auto& units = unitContainer.GetUnits(location, layer);
    auto unit = units.begin();
    const auto end = units.end();
    for (; unit != end; ++unit) {
        if (unit->GetOwner() != pkUnit->GetOwner()) continue;
        if (unit->GetID() == pkUnit->GetID()) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
        if (target && target->HasMoved()) return true;
    }
    return false;
}

SharedParameters::InstanceRef HeroRestoreUnitMoves::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        166, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d893e0
void HeroRestoreUnitMoves::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d89460
HeroRestoreUnitMoves* HeroRestoreUnitMoves::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        35, 51, 0) HeroRestoreUnitMoves();
}

// Linux XP2 RVA 0x2d894d0
HeroRestoreUnitMoves::HeroRestoreUnitMoves() : m_iRange(1) {
    m_uiCommandTypeHash = Types::RESTORE_UNIT_MOVES;
    m_iChargesRequired = 0;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d89560
bool HeroRestoreUnitMoves::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                    bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    bool bValidTarget = false;
    GameCore::PlotCoord kSourceLocation(pkUnit->GetLocation());
    if (!kSourceLocation.IsValid()) return false;
    const auto* pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    pkMap->GetUnits();

    GameCore::PlotCoord kTargetLocation;
    if (kRequest.pkParameters) {
        kTargetLocation = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    if (!kTargetLocation.IsValid()) {
        eastl::vector<unsigned int> aTargetPlots;
        aTargetPlots.reserve(32);

        auto iterateLocalPlotsFcn = [pkUnit, &aTargetPlots](const GameCore::Map::Plot::Instance* plot) {
            if (plot && PlotHasValidTarget(pkUnit, *plot)) {
                aTargetPlots.push_back(plot->GetIndex());
            }
        };
        pkMap->IterateNeighbors(kSourceLocation, m_iRange, iterateLocalPlotsFcn);

        if (aTargetPlots.size() > 0) {
            if (pkResults) {
                pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            }
            return true;
        }
    } else {
        bValidTarget = true;
        const auto* pTargetPlot = pkMap->GetPlot(kTargetLocation);
        if (!pTargetPlot || !PlotHasValidTarget(pkUnit, *pTargetPlot)) {
            bValidTarget = false;
        }
        if (pkMap->GetPlotDistance(pkUnit->GetLocation(), kTargetLocation) > m_iRange) {
            bValidTarget = false;
        }
    }

    if (!bValidTarget && pkResults) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        Reporting::AddString(*pkResults, 0x87150719u, error);
    }
    return bValidTarget || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d89910
void HeroRestoreUnitMoves::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto owner = pkUnit->GetOwner();
    const auto& location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    const auto& units = map->GetUnits().GetUnits(location);
    for (const auto& unitID : units) {
        if (unitID.GetOwner() != owner) continue;

        auto* unit = GameCore::Unit::CManager::EditUnit(unitID);
        if (!unit) continue;

        GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(unit);
        GameCore::Unit::Manager::Edit().RestoreMovement(unit->EditFormation());
        Reporting::Event::Send(0x1a542b65u, unit->GetLocation(),
                               unit->GetX(), unit->GetY());
    }

    Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d89bb0
bool HeroRestoreUnitMoves::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::RESTORE_UNIT_MOVES);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

} // namespace GameCore::Unit::Commands
