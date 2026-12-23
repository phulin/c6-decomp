#include "GameCore/ParentPtr.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameAttribute.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentSlotCollection.hpp"
#include "GameCore/Definition/Government_XP2.hpp"
#include "GameCore/Definition/Government_XP2Collection.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a65ae0
GameCore::Player::Congress * Congress::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Congress.cpp",
        122, 51, 0) Congress();
}

// Linux XP2 RVA 0x2a664f0
void Congress::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x242ad30
int Congress::GetEmergencyMemberFavorModifier() const {
    return m_iEmergencyMemberFavorModifier.get();
}

// Linux XP2 RVA 0x242b8a0
void Congress::ChangeFavorFromGovernmentSlots(int iChange, GameCore::GovernmentSlotTypes eSlot) {
    m_iFavorFromGovernmentSlots.edit()[static_cast<size_t>(eSlot)] += iChange;
}

// Linux XP2 RVA 0x242c010
void Congress::ChangeAllianceFavorMultiplier(int iChange) {
    m_iAllianceFavorMultiplier = m_iAllianceFavorMultiplier.get() + iChange;
}

// Linux XP2 RVA 0x242c1b0
void Congress::ChangeBidCostModifier(int iChange) {
    m_iBidCostModifier = m_iBidCostModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c2e0
void Congress::ChangeEmergencyMemberFavorModifier(int iChange) {
    m_iEmergencyMemberFavorModifier = m_iEmergencyMemberFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c300
void Congress::ChangeEmergencyTargetFavorModifier(int iChange) {
    m_iEmergencyTargetFavorModifier = m_iEmergencyTargetFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c340
void Congress::ChangeExtraFavorPerTurn(int iChange) {
    m_iExtraFavorPerTurn = m_iExtraFavorPerTurn.get() + iChange;
}

// Linux XP2 RVA 0x242c4c0
void Congress::ChangGreatPersonFavorModifier(int iChange) {
    m_iGreatPersonFavorModifier = m_iGreatPersonFavorModifier.get() + iChange;
}

// Linux XP2 RVA 0x242c830
void Congress::ChangeSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiInfluenceTokenFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c870
void Congress::ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c8f0
void Congress::ChangeSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiSuzerainFavorByType.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x242c930
void Congress::ChangeSuzerainFavorMultiplier(int iChange) {
    m_iSuzerainFavorMultiplier = m_iSuzerainFavorMultiplier.get() + iChange;
}

// Linux XP2 RVA 0x242c9b0
void Congress::ChangeSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType, int iChange) {
    m_aiTradeRouteByTypeModifier.edit()[static_cast<size_t>(eType)] += iChange;
}

// Linux XP2 RVA 0x27e3610
int Congress::GetDiplomaticFavorEnteringCongress() const {
    return m_iPlayerFavorEnteringCongress.get();
}

// Linux XP2 RVA 0x2a677a0
int Congress::GetExtraFavorPerTurn() const {
    return m_iExtraFavorPerTurn.get();
}

// Linux XP2 RVA 0x2a677b0
int Congress::GetFavorFromGovernmentSlots(GameCore::GovernmentSlotTypes eSlot) const {
    return m_iFavorFromGovernmentSlots.get()[static_cast<size_t>(eSlot)];
}

// Linux XP2 RVA 0x2ab88b0
int Congress::GetAllianceFavorMultiplier() const {
    return m_iAllianceFavorMultiplier.get();
}

// Linux XP2 RVA 0x2b25b30
int Congress::GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiInfluenceTokenFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2b352b0
int Congress::GetGreatPersonFavorModifier() const {
    return m_iGreatPersonFavorModifier.get();
}

// Linux XP2 RVA 0x2b59780
void Congress::SetLastTurnConsideredCongress(int newTurn) {
    m_iLastTurnConsideredCongress = newTurn;
}

// Linux XP2 RVA 0x2b59790
void Congress::SetCongressCompletedTurn(int congressCompleted) {
    m_iCongressStageCompleted = congressCompleted;
}

// Linux XP2 RVA 0x2be5c60
int Congress::GetEmergencyTargetFavorModifier() const {
    return m_iEmergencyTargetFavorModifier.get();
}

// Linux XP2 RVA 0x2c0d770
int Congress::GetSendTradeRouteByBonusTypeModifier(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteByTypeModifier.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2c4f010
int Congress::GetSuzerainFavorMultiplier() const {
    return m_iSuzerainFavorMultiplier.get();
}

// Linux XP2 RVA 0x2c4f020
int Congress::GetSuzerainFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiSuzerainFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2d2af20
int Congress::GetCongressCompletedTurn() const {
    return m_iCongressStageCompleted;
}

// Linux XP2 RVA 0x2d2b2d0
int Congress::GetLastTurnConsideredCongress() const {
    return m_iLastTurnConsideredCongress;
}

// Linux XP2 RVA 0x2dc6c90
int Congress::GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes eType) const {
    return m_aiTradeRouteFavorByType.get()[static_cast<size_t>(eType)];
}

// Linux XP2 RVA 0x2a65990
const GameCore::Player::Congress & Congress::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Congress *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659c0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Congress *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a659e0
const GameCore::Player::Congress & Congress::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Congress *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a00
GameCore::Player::Congress & Congress::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Congress *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a30
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Congress *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a65a50
GameCore::Player::Congress & Congress::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Congress *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c4f0d0
void Congress::StoreDiplomaticFavorEnteringCongress() {
    CopyAssignment(m_iPlayerFavorEnteringCongress, m_iPlayerFavor.get());
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2037a80
int GameCore::Player::Congress::GetDiplomaticFavor() const { return m_iPlayerFavor.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a65a70
void Congress::Register(const char* name, CreateComponentFunc factory) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(name, factory);
}

// Linux XP2 RVA 0x2a65b50
Congress::Congress()
    : m_syncArchive(*this, "Player::Congress", AutoVariable::GetSyncManager()),
      m_iPlayerFavor("m_iPlayerFavor", m_syncArchive, 0, false),
      m_iLifetimeFavor("m_iLifetimeFavor", m_syncArchive, 0, false),
      m_iPlayerFavorEnteringCongress("m_iPlayerFavorEnteringCongress", m_syncArchive, 0, false),
      m_iExtraFavorPerTurn("m_iExtraFavorPerTurn", m_syncArchive, 0, false),
      m_iSuzerainFavorMultiplier("m_iSuzerainFavorMultiplier", m_syncArchive, 0, false),
      m_iAllianceFavorMultiplier("m_iAllianceFavorMultiplier", m_syncArchive, 0, false),
      m_aiSuzerainFavorByType("m_aiSuzerainFavorByType", m_syncArchive),
      m_aiInfluenceTokenFavorByType("m_aiInfluenceTokenFavorByType", m_syncArchive),
      m_aiTradeRouteFavorByType("m_aiTradeRouteFavorByType", m_syncArchive),
      m_iFavorFromGovernmentSlots("m_iFavorFromGovernmentSlots", m_syncArchive),
      m_aiTradeRouteByTypeModifier("m_aiTradeRouteByTypeModifier", m_syncArchive),
      m_iEmergencyTargetFavorModifier("m_iEmergencyTargetFavorModifier", m_syncArchive, 0, false),
      m_iEmergencyMemberFavorModifier("m_iEmergencyMemberFavorModifier", m_syncArchive, 0, false),
      m_iGreatPersonFavorModifier("m_iGreatPersonFavorModifier", m_syncArchive, 0, false),
      m_iBidCostModifier("m_iBidCostModifier", m_syncArchive, 0, false),
      m_vResolutionEffectRefunds("m_vResolutionEffectRefunds", m_syncArchive),
      m_bWantsCongresstoMeet("m_bWantsCongresstoMeet", m_syncArchive),
      m_iDiploVPLastTurn("m_iDiploVPLastTurn", m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2a66320
// Linux XP2 RVA 0x2a66430
Congress::~Congress() = default;

// Linux XP2 RVA 0x2a66450
void Congress::Initialize(GameCore::Player::IInstance* player) {
    m_pPlayer = ParentPtr<Instance>(static_cast<Instance*>(player));
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? ComponentID(m_pPlayer->GetID(), 0, ComponentID::PLAYER_CONGRESS).GetBits() : UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x2a66500
void Congress::Reset() {
    m_vResolutionEffectRefunds.edit().clear();
    m_aiSuzerainFavorByType.edit().clear();
    m_aiSuzerainFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiInfluenceTokenFavorByType.edit().clear();
    m_aiInfluenceTokenFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_aiTradeRouteFavorByType.edit().clear();
    m_aiTradeRouteFavorByType.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
    m_iFavorFromGovernmentSlots.edit().clear();
    m_iFavorFromGovernmentSlots.edit().resize(Definitions::GetGovernmentSlotDefinitions().GetCount(), 0);
    m_aiTradeRouteByTypeModifier.edit().clear();
    m_aiTradeRouteByTypeModifier.edit().resize(Definitions::GetMinorCivBonusDefinitions().GetCount(), 0);
}

// Linux XP2 RVA 0x2a66690
void Congress::DoTurn() {
    const int change = static_cast<int>(static_cast<uint32_t>(
        m_pPlayer->GetStats().GetDiplomaticVictoryPoints().Value().AsInt()) -
        static_cast<uint32_t>(m_iDiploVPLastTurn.get()));
    if (change == 0) return;

    Localization::String message = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_MESSAGE");
    Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_GAIN_DIPLO_POINTS_SUMMARY");
    summary << change;
    const GameCore::Reporting::Value value(0xd6fcf3e4, change);
    const GameCore::PlayerTypes player = m_pPlayer->GetID();
    GameCore::Reporting::Notification::Send(player,
        GameCore::Reporting::Notification::Type(0xbafc3368), message, summary, value);
    m_iDiploVPLastTurn = static_cast<int>(static_cast<uint32_t>(change) +
        static_cast<uint32_t>(m_iDiploVPLastTurn.get()));
}

// Linux XP2 RVA 0x2a668c0
GameAttribute Congress::GetDiplomaticFavorPerTurn(bool includeSteps) const {
    const int baseline = GameCore::Context::Globals::GetParameters()->WORLD_CONGRESS_BASELINE_FAVOR_PER_TURN();
    GameAttribute favor(includeSteps, 0, 0);
    favor.Base().AddStep(GameCore::FixedPoint(baseline),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_BASE");
    favor.Base().AddStep(GameCore::FixedPoint(GetExtraFavorPerTurn()),
        "LOC_PLAYER_YIELD_FAVOR_PER_TURN_EXTRA");

    {
        const int amount = GameCore::Congress::Manager::Get().CalculateSuzerainFavor(m_pPlayer->GetID());
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_SUZERAIN");
    }
    {
        const int amount = m_pPlayer->GetCulture().GetTourismIntoFavorCalculated();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TOURISM");
    }
    {
        const int amount = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentPolicies();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_POLICIES");
    }
    {
        const int amount = m_pPlayer->GetCulture().CalcFavorPerTurnFromCurrentBuildings();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_BUILDINGS");
    }
    {
        const int amount = GameCore::Congress::Manager::Get().CalculateCO2Favor(m_pPlayer->GetID());
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_CO2");
    }
    {
        const int amount = GameCore::Congress::Manager::Get().CalculateGrievancesFavor(m_pPlayer->GetID());
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GRIEVANCES");
    }
    {
        const int amount = GameCore::Congress::Manager::Get().CalculateOriginalCapitalFavor(m_pPlayer->GetID());
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ORIGINAL_CAPITALS");
    }

    const GameCore::GovernmentTypes government = m_pPlayer->GetCulture().GetCurrentGovernment();
    const bool inAnarchy = m_pPlayer->GetCulture().IsInAnarchy();
    if (!inAnarchy && government != static_cast<GameCore::GovernmentTypes>(-1)) {
        const GameCore::Definition::Government_XP2* definition =
            GameCore::Definitions::GetGovernment_XP2Definitions().Find(static_cast<uint32_t>(government));
        uint32_t governmentFavor = static_cast<uint32_t>(definition ? definition->GetFavor() : 0);
        const GameCore::Definition::GovernmentSlotCollection& slots = GameCore::Definitions::GetGovernmentSlotDefinitions();
        auto slot = slots.begin();
        const auto end = slots.end();
        for (; slot != end; ++slot) {
            const GameCore::GovernmentSlotTypes type =
                static_cast<GameCore::GovernmentSlotTypes>((*slot)->GetCollectionIndex());
            if (GetFavorFromGovernmentSlots(type) > 0) {
                const int slotFavor = GetFavorFromGovernmentSlots(type);
                governmentFavor += static_cast<uint32_t>(slotFavor) * static_cast<uint32_t>(
                    m_pPlayer->GetCulture().GetNumPolicySlotsSpecificType(type));
            }
        }
        const int totalGovernmentFavor = static_cast<int>(governmentFavor);
        if (totalGovernmentFavor > 0) {
            favor.Base().AddStep(GameCore::FixedPoint(totalGovernmentFavor),
                "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_GOVERNMENT");
        }
    }

    {
        const int amount = m_pPlayer->GetTrade().CalcFavorPerTurnFromTradePartners();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_TRADE_PARTNERS");
    }
    {
        const int amount = m_pPlayer->GetDiplomacy().CalcFavorPerTurnFromAlliances();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_FAVOR_PER_TURN_FROM_ALLIANCES");
    }
    {
        const int amount = m_pPlayer->GetDiplomacy().CalculateFavorPerDelegation();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_DELEGATIONS");
    }
    {
        const int amount = m_pPlayer->GetDiplomacy().CalculateFavorPerEmbassy();
        favor.Base().AddStep(GameCore::FixedPoint(amount),
            "LOC_PLAYER_YIELD_EMBASSIES");
    }
    return favor;
}

// Linux XP2 RVA 0x2a667f0
void Congress::ChangeDiplomaticFavor(int change, FavorChangeReason reason) {
    m_iPlayerFavor = static_cast<int>(static_cast<uint>(m_iPlayerFavor.get()) + change);
    m_iPlayerFavor = std::max(m_iPlayerFavor.get(), 0);
    if (change > 0) m_iLifetimeFavor = static_cast<int>(static_cast<uint>(m_iLifetimeFavor.get()) + change);
    Reporting::Event::Send(Reporting::Event::Type(0x68e7d3da), static_cast<int>(m_pPlayer->GetID()),
                           change, static_cast<int>(reason));
}

// Linux XP2 RVA 0x2a66e60
int Congress::GetResolutionEffectRefundPercent(ResolutionTypes resolution, int effect) const {
    uint total = 0;
    for (const auto& row : m_vResolutionEffectRefunds.get())
        if (row.eResolution == resolution && row.iWhichEffect == effect) total += row.iRefundPercent;
    return std::min(100, std::max(0, static_cast<int>(total)));
}

// Linux XP2 RVA 0x2a66ed0
void Congress::ChangeResolutionEffectRefundPercent(ResolutionTypes resolution, int effect, int change) {
    for (auto& row : m_vResolutionEffectRefunds.edit()) {
        if (row.eResolution == resolution && row.iWhichEffect == effect) {
            row.iRefundPercent = static_cast<int>(static_cast<uint>(row.iRefundPercent) + change);
            return;
        }
    }
    const ResolutionEffectRefund refund{resolution, effect, change};
    m_vResolutionEffectRefunds.edit().push_back(refund);
}

// Linux XP2 RVA 0x2a67120
void Congress::ChangeWantsCongressToMeet(bool wants) {
    m_bWantsCongresstoMeet = wants;
    Reporting::Event::Send(Reporting::Event::Type(0x23aceece));
}

} // namespace GameCore::Player
