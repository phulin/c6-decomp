#include "GameCore/PlotCoordOperations.inl"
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
#include "GameCore/Reporting/Event/Type.inl"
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
    Reporting::Event::Send(Reporting::Event::Type(0x35ee54b9u), location,
        tribe->GetTribeIndex(), static_cast<int>(owner));
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d90b00
Localization::String RaidClan::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    if (kLocation.IsValid()) {
        auto & barbarians = Barbarian::Manager::Edit();
        if (const Barbarian::Instance * pkTribe = barbarians.GetTribeByCampLocation(kLocation)) {
            const auto * pkDefinition = Definitions::GetBarbarianTribeDefinitions().At(
                static_cast<uint>(pkTribe->GetTribeType()));
            if (pkDefinition) {
                int iInterval, iPoints;
                iInterval = pkDefinition->GetProperty(0xbe5fbb29u);
                iPoints = pkDefinition->GetProperty(0xcce287cbu);
                const int iGold = barbarians.GetClansManager().GetRaidClanGoldReward(pkTribe->GetTribeIndex(), ePlayer);
                text << iGold;
                text << std::abs(iPoints);
                text << iInterval;
            }
        }
    }
    return text;
}

} // namespace GameCore::Unit::Commands
