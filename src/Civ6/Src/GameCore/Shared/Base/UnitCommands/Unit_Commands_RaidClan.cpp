#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/RaidClan.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d905d0
bool RaidClan::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;

    PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto* plot = map->GetPlot(location);
    if (!plot) return false;
    const auto improvement = plot->GetImprovementType();
    if (improvement == static_cast<ImprovementTypes>(-1) || improvement != m_eBarbCampImprovement) return false;

    eastl::vector<Localization::String, eastl::allocator> failureTexts;
    bool canStart = true;
    bool canView = true;
    auto* tribe = Barbarian::Manager::Edit().GetTribeByCampLocation(location);
    if (!tribe) return false;

    const auto* const tribeDefinition = Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint32_t>(tribe->GetTribeType()));
    if (!tribeDefinition) return false;

    int raidInterval = tribeDefinition->GetProperty(0xbe5fbb29u);
    if (raidInterval > 0) {
        int lastTurn = tribe->GetStats(pkUnit->GetOwner()).m_iLastTurnRaided;
        if (lastTurn >= 0) {
            int turnsSinceLastRaid = Context::Globals::GetGame()->GetCurrentGameTurn() - lastTurn;
            if (turnsSinceLastRaid < raidInterval) {
                canStart = false;
                Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_RECENTLY_RAIDED");
                text << (raidInterval - turnsSinceLastRaid);
                failureTexts.push_back(text);
            }
        }
    }

    if (canView && pkResults) {
        Localization::String helpText = GetCommandHelpText(pkUnit->GetOwner(), pkUnit);
        Reporting::AddString(*pkResults, 0xa3540d8du, helpText);
    }
    if (!canStart && pkResults) {
        if (failureTexts.size() > 0) {
            for (Localization::String text : failureTexts) {
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    }
    return bIsExclusionTest ? canView : canStart;
}

// Linux XP2 RVA 0x2d90890
void RaidClan::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;
    const PlotCoord location = pkUnit->GetLocation();
    if (!location.IsValid()) return;

    const auto owner = pkUnit->GetOwner();
    auto& player = Context::Globals::EditPlayer(owner);
    auto& manager = Barbarian::Manager::Edit();
    auto* tribe = manager.GetTribeByCampLocation(location);
    if (!tribe) return;

    const auto* tribeDefinition = Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint32_t>(tribe->GetTribeType()));
    if (!tribeDefinition) return;

    pkUnit->FinishMoves();
    auto& clansManager = manager.GetClansManager();
    const int tribeIndex = tribe->GetTribeIndex();
    const int reward = clansManager.GetRaidClanGoldReward(tribeIndex, owner);
    if (reward) {
        player.EditTreasury().ChangeGoldBalance(FixedPointT<8>(reward));
        Localization::String floater = Localization::Lookup("LOC_BARB_CAMP_DISPERSAL_DESCRIPTION");
        floater << reward;
        Reporting::Event::Send(
            Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_GOLD)),
            pkUnit->GetComponentID(), pkUnit->GetLocation(), floater);
    }

    const int conversionPoints = static_cast<int>(tribeDefinition->GetProperty(0xcce287cbu));
    if (conversionPoints) tribe->ChangeConversionPoints(conversionPoints);

    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    tribe->EditDynamicProperties().SetVariant(0x2e7b14d7u, currentTurn);
    ++tribe->EditStats(owner).m_iRaidCount;
    tribe->EditStats(owner).m_iLastTurnRaided = currentTurn;

    Context::Globals::GetGame()->GetSignals().OnBarbarianTribeRaided.Dispatch(tribe, owner);
    Reporting::Event::Send(0x35ee54b9u, location,
        tribe->GetTribeIndex(), static_cast<int>(owner));
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

RaidClan* RaidClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_RaidClan.cpp"),
        32, 51, 0) RaidClan();
}

} // namespace GameCore::Unit::Commands
