#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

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

RaidClan* RaidClan::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_RaidClan.cpp"),
        32, 51, 0) RaidClan();
}

// Linux XP2 RVA 0x2d90480
void RaidClan::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90570
RaidClan::RaidClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_RAID;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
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

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90c40
Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}

} // namespace GameCore::Unit::Commands
