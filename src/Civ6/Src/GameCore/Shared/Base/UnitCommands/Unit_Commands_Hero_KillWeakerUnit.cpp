#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.h"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitCommands\Unit_Commands_Hero_KillWeakerUnit.cpp)", "Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

void HeroKillWeakerUnit::Register() {
    Manager{}.Edit().Register(Create());
}

SharedParameters::InstanceRef HeroKillWeakerUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        196, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d874a0
HeroKillWeakerUnit* HeroKillWeakerUnit::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        37, 51, 0) HeroKillWeakerUnit();
}

// Linux XP2 RVA 0x2d87510
HeroKillWeakerUnit::HeroKillWeakerUnit() : m_iRange(1) {
    m_uiCommandTypeHash = Types::KILL_WEAKER_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d875a0
bool HeroKillWeakerUnit::CanStart(const GameCore::Unit::Instance* pkUnit,
                                  const Command& kRequest, bool bIsExclusionTest,
                                  ResultsType* pkResults) {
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

// Linux XP2 RVA 0x2d87850
bool HeroKillWeakerUnit::PlotHasValidTarget(
    const GameCore::Unit::Instance* pkUnit, const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& visibility = player.GetVisibility();
    {
        const GameCore::PlotCoord location(kPlot.GetLocation());
        if (!visibility.IsVisible(location)) return false;
    }

    const auto combat = pkUnit->GetCombat(true);
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;

    const auto& units = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& occupants = units.GetUnits(kPlot.GetLocation(), layer);
    auto unit = occupants.begin();
    const auto end = occupants.end();
    for (; unit != end; ++unit) {
        const auto& diplomacy = player.GetDiplomacy();
        if (!diplomacy.IsAtWarWith(unit->GetOwner())) continue;

        const auto& targetPlayer = GameCore::Context::Globals::GetPlayer(unit->GetOwner());
        const auto* target = targetPlayer.GetUnits().Find(unit->GetID());
        if (!target) continue;
        if (!target->IsCombat()) continue;
        if (target->GetCombat(true) < combat) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d879e0
void HeroKillWeakerUnit::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (pkUnit) {
        const auto owner = pkUnit->GetOwner();
        const auto combat = pkUnit->GetCombat(true);
        const auto& location = GetParameters(kCommand.pkParameters)->AsLocation();
        if (location.IsValid()) {
            const auto* map = GameCore::Context::Globals::GetMap();
            if (map) {
                const auto& kMapUnits = map->GetUnits();
                const auto& occupants = kMapUnits.GetUnits(location);
                GameCore::Player::ComponentID selected;
                for (const auto& unit : occupants) {
                    if (unit.GetOwner() != owner) {
                        const auto* target = GameCore::Unit::CManager::GetUnit(unit);
                        if (target) {
                            if (target->IsCombat()) {
                                if (target->GetCombat(true) < combat) {
                                    if (selected.IsInvalid()) selected = unit;
                                    if (target->GetDomain() == pkUnit->GetDomain()) {
                                        selected = unit;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }

                if (selected.IsValid()) {
                    auto& player = GameCore::Context::Globals::GetPlayer(selected.GetOwner());
                    auto& kPlayerUnits = player.EditUnits();
                    auto* target = kPlayerUnits.Find(selected.GetID());
                    if (target) {
                        GameCore::Reporting::Event::Send(0x58692e31u, target->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
                        player.EditUnits().DelayedDestroy(target);
                        GameCore::Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                            pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
                        HeroBaseHandler::Start(pkUnit, kCommand);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2d87d10
bool HeroKillWeakerUnit::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::KILL_WEAKER_UNIT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

} // namespace GameCore::Unit::Commands
