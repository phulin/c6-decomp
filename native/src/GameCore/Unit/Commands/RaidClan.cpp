#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90480
void RaidClan::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90500
RaidClan* RaidClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.cpp",
        32, 51, 0) RaidClan();
}

// Linux XP2 RVA 0x2d90c40
Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}

// Linux XP2 RVA 0x2d90570
RaidClan::RaidClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_RAID;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
}

// Linux XP2 RVA 0x2d905d0
bool RaidClan::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;
    if (!pkUnit->CanMove()) return false;
    if (!pkUnit->IsCombat()) return false;

    const PlotCoord location = pkUnit->GetLocation();
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto* plot = map->GetPlot(location);
    if (!plot) return false;
    const auto improvement = plot->GetImprovementType();
    if (improvement == ImprovementTypes{-1} || improvement != m_eBarbCampImprovement) return false;

    eastl::vector<Localization::String, eastl::allocator> failureTexts;
    auto* tribe = Barbarian::Manager::Edit().GetTribeByCampLocation(location);
    if (!tribe) return false;

    const auto* tribeDefinition = Definitions::GetBarbarianTribeDefinitions().At(
        static_cast<uint32_t>(tribe->GetTribeType()));
    if (!tribeDefinition) return false;

    const int raidInterval = static_cast<int>(tribeDefinition->GetProperty(0xbe5fbb29u));
    bool canStart = true;
    if (raidInterval > 0) {
        const auto owner = pkUnit->GetOwner();
        const int lastTurn = tribe->GetStats(owner).m_iLastTurnRaided;
        if (lastTurn >= 0) {
            const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
            const int turnsSinceLastRaid = currentTurn - lastTurn;
            const int turnsRemaining = raidInterval - turnsSinceLastRaid;
            if (turnsRemaining > 0) {
                Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_RECENTLY_RAIDED");
                text << turnsRemaining;
                failureTexts.push_back(text);
                canStart = false;
            }
        }
    }

    if (pkResults) {
        const Localization::String helpText = GetCommandHelpText(pkUnit->GetOwner(), pkUnit);
        Reporting::AddString(*pkResults, 0xa3540d8du, helpText);
    }
    if (pkResults && !canStart && failureTexts.size()) {
        auto error = failureTexts.begin();
        const auto end = failureTexts.end();
        for (; error != end; ++error) {
            Localization::String text(*error);
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }
    return canStart || bIsExclusionTest;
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
    Reporting::Event::Send(Reporting::Event::Type(0x35ee54b9u), location,
        tribe->GetTribeIndex(), static_cast<int>(owner));
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
