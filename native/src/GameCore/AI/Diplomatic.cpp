#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "GameCore/IndexList.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "FAutoArchive.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/DealItemEval.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/ProposeDealEvaluator.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_YieldChange.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x208ea70
void GameCore::AI::Diplomatic::SetTradeWithHuman(bool trade) {
    this->m_tradeWithHuman = trade;
}

// Linux XP2 RVA 0x208ebe0
bool GameCore::AI::Diplomatic::GetTradeWithHuman() const {
    return m_tradeWithHuman;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x205d390
void Diplomatic::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_DIPLOMACY}.GetBits()
        : UINT32_MAX);

    using LogString = String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::Encoding::ASCII>;
    LogString log("Game Turn, Player, Action, ");
    LogString player;
    for (int i = 0; i < 64; ++i) {
        if (Context::Globals::GetConfiguration()->GetPlayerConfiguration(i).IsParticipant()) {
            player.Format(", %d", i);
            log += player;
        }
    }
    Context::Globals::GetLogging()->SetLogFileName(0x63048aa5u, L"AI_Diplomacy.csv", 0, log.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(
        0x63048aa5u, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Context::Globals::GetLogging()->SetTypeLevel(
        0x63048aa5u, Context::Globals::GetLogging()->GetTypeLevel(0xddb0b817u));
}

// Linux XP2 RVA 0x205e620
void Diplomatic::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    InitArchive();

    m_diplomaticScores.edit().clear();
    m_diplomaticScores.edit().assign(64, FixedPoint{0});
    m_baseDiploScores.edit().clear();
    m_baseDiploScores.edit().assign(64, FixedPoint{0});
    m_visibleScores.edit().clear();
    m_visibleScores.edit().resize(5);
    for (int i = 0; i < 5; ++i)
        m_visibleScores.edit()[i].assign(64, FixedPoint{0});

    m_diploActionEvaluator.edit().Initialize(64);
    m_diplomaticStates.edit().Initialize(64);
    m_partnerActionPreference.edit().clear();
    m_partnerActionPreference.edit().resize(64);
    m_partnerActionWorth.edit().clear();
    m_partnerActionWorth.edit().resize(64);
    m_closedPartnerAction.edit().clear();
    m_closedPartnerAction.edit().resize(64);
    m_favoredAlliances.Initialize(DiplomaticPreference::NEUTRAL);
    m_numMajorsMet = 0;
    m_playerThreats.edit().clear();
    m_playerThreats.edit().assign(64, FixedPoint{0});
    m_playerMajorThreats.edit().assign(64, false);
    m_playerTrusts.edit().clear();
    m_playerTrusts.edit().assign(64, FixedPoint{0});
    m_requestedItems.edit().clear();
    m_excludedItems.edit().clear();
    m_favorTradedThisTurn = 0;

    Definitions::GetDiplomaticActionDefinitions().GetCount();
    for (int i = 0; i < 64; ++i) {
        m_diplomaticStates.edit()[i].Initialize(m_pPlayer->GetID(), PlayerTypes{i}, true);
        m_partnerActionPreference.edit()[i].Reset(0);
        m_partnerActionWorth.edit()[i].Reset(FixedPoint{0});
        m_closedPartnerAction.edit()[i].Reset(false);
    }

    if (!pPlayer->IsBarbarian() && GlobalAi::HasAiPersonality(pPlayer))
        InitializeLists(pPlayer);

    m_tradeWithHuman = false;
    m_doneOffTurn = false;
    m_canAcceptPeace = true;
    m_bestPotentialFriend = PlayerTypes{-1};
    m_minForceToNotice = FixedPoint{0};
    m_minTroublingForce = FixedPoint{0};
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x205c360
void Diplomatic::InitializeLists(const GameCore::Player::Instance * player) {
    m_doneOffTurn = false;
    if (!GlobalAi::HasAiPersonality(player) || player->IsBarbarian()) return;

    const auto type = GlobalAi::GetLeaderType(player);
    auto& allianceHandler = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
    auto& diploActionHandler = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
    auto& policyListReader = Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    (void)policyListReader;

    if (type != LeaderTypes{-1}) {
        const auto* leader = Definitions::GetLeaderDefinitions().At(static_cast<uint>(type));
        const char* leaderName = leader->GetLeaderType();
        allianceHandler.ExecuteLeaderQuery(m_favoredAlliances.edit(), leaderName,
            player->GetCivilizationType(), player->GetHandicap());
        diploActionHandler.ExecuteLeaderQuery(m_actionPreference.edit(), leaderName,
            player->GetCivilizationType(), player->GetHandicap());

        const GameEffects::DatabaseUtility& databaseUtility =
            Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
        const char* modifierQuery = databaseUtility.GetPlayerTraitModifiersSql();
        const auto playerMods = databaseUtility.GetModifierDefinitions(modifierQuery, leaderName);
        const GameEffects::RequirementSystem& requirementSystem =
            Context::Globals::GetGame()->GetGameEffects()->GetRequirementSystem();
        const GameCore::Tag::Repository* const tags = Context::Globals::GetTags();
        auto& effectAnalyzer = Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer();
        m_influenceModifiers.reserve(static_cast<uint>(playerMods.size()));
        for (const auto& mod : playerMods) {
            const auto subjectRequirementSet =
                requirementSystem.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId());
            if (subjectRequirementSet) {
                for (const auto& requirement : subjectRequirementSet->GetRequirements()) {
                    const auto requirementDef = requirementSystem.GetRequirementDefinition(requirement);
                    if (!requirementDef || !tags->HasTag(requirementDef->GetTypeId(), "INFLUENCE_REQUIREMENT"))
                        continue;
                    auto& analyzer = m_influenceModifiers.emplace_back();
                    effectAnalyzer.InitializeModifierAnalysis(mod, analyzer);
                    break;
                }
            }
        }
    } else {
        m_actionPreference.edit().assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), 0);
    }

    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;

    m_metPlayerSignal = Context::Globals::GetGame()->GetSignals().OnPlayersMet.Subscribe(
        Message::Slot(this, &Diplomatic::OnHasMet));
    m_warStartedSignal = Context::Globals::GetGame()->GetSignals().OnWarDeclared.Subscribe(
        Message::Slot(this, &Diplomatic::GoToWarWith));
    m_warEndedSignal = Context::Globals::GetGame()->GetSignals().OnPeaceDeclared.Subscribe(
        Message::Slot(this, &Diplomatic::MakePeaceWith));
    m_dealEnactedSignal = Context::Globals::GetGame()->GetSignals().OnDealEnacted.Subscribe(
        Message::Slot(this, &Diplomatic::OnDealEnacted));
    m_dealRenegedSignal = Context::Globals::GetGame()->GetSignals().OnDealItemReneged.Subscribe(
        Message::Slot(this, &Diplomatic::OnDealReneged));
    m_denouncementHandle = Context::Globals::GetGame()->GetSignals().OnPlayerDenounced.Subscribe(
        Message::Slot(this, &Diplomatic::OnDenounce));
    m_denouncementEndedHandle = Context::Globals::GetGame()->GetSignals().OnDenounceEnded.Subscribe(
        Message::Slot(this, &Diplomatic::OnDenounceEnded));
    m_declaredFriendHandle = Context::Globals::GetGame()->GetSignals().OnFriendshipDeclared.Subscribe(
        Message::Slot(this, &Diplomatic::OnDeclaredFriend));
    m_declaredFriendEndedHandle = Context::Globals::GetGame()->GetSignals().OnFriendshipEnded.Subscribe(
        Message::Slot(this, &Diplomatic::OnDeclaredFriendEnded));
    {
        auto allianceSlot = Message::Slot(this, &Diplomatic::OnAlliance);
        m_allianceHandle = Context::Globals::GetGame()->GetSignals().OnAllianceDeclared.Subscribe(
            [allianceSlot](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                           GameCore::AllianceTypes alliance) {
                allianceSlot(first, second, static_cast<uint>(alliance));
            });
    }
    {
        auto allianceEndedSlot = Message::Slot(this, &Diplomatic::OnAllianceEnded);
        m_allianceEndedHandle = Context::Globals::GetGame()->GetSignals().OnAllianceEnded.Subscribe(
            [allianceEndedSlot](const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                                GameCore::AllianceTypes alliance) {
                allianceEndedSlot(first, second, static_cast<uint>(alliance));
            });
    }
    m_playerRevivedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerRevived.Subscribe(
        Message::Slot(this, &Diplomatic::ReinitializeStates));
    m_playerIntroducedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Subscribe(
        Message::Slot(this, &Diplomatic::OnPlayerIntroduced));
    m_emergencyAllianceSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyAvailable.Subscribe(
        Message::Slot(this, &Diplomatic::OnEmergencyAllianceOffered));
    m_emergencyStartedSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyStarted.Subscribe(
        Message::Slot(this, &Diplomatic::OnEmergencyAllianceStarted));
    m_emergencyEndedSignal = Context::Globals::GetGame()->GetSignals().OnEmergencyEnded.Subscribe(
        Message::Slot(this, &Diplomatic::OnEmergencyAllianceEnded));

    m_turnActivatedSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Diplomatic::DoTurnActivate));
    m_startTurnSignal = m_pPlayer->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x2069a10
        [this](const Control::ControlPriority&) {
            m_diplomaticStates.edit().ResetTurn();
            m_diploActionEvaluator.edit().ResetTurn();
            m_doneOffTurn = false;
            return true;
        });
    m_offTurnSignal = m_pPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &Diplomatic::DoOffTurn));
    m_gaveInfluenceSignal = m_pPlayer->GetSignals().OnInfluenceGivenTo.Subscribe(
        // Linux XP2 RVA 0x2069b30
        [this](PlayerTypes other, int amount) {
            m_baseDiploScores.edit()[static_cast<int>(other)] += FixedPoint{amount};
        });
    m_receivedInfluenceSignal = m_pPlayer->GetSignals().OnInfluenceReceivedFrom.Subscribe(
        // Linux XP2 RVA 0x2069c50
        [this](PlayerTypes other, int amount) {
            m_baseDiploScores.edit()[static_cast<int>(other)] += FixedPoint{amount};
        });
    m_receivedContractSignal = m_pPlayer->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &Diplomatic::ReceiveContract));
    m_changedDiplomaticStateSignal = m_pPlayer->GetSignals().ChangedDiplomaticState.Subscribe(
        Message::Slot(this, &Diplomatic::OnChangedDiplomaticState));

    Database::IDatabaseConnection1* connection =
        Context::Globals::GetContext()->GetGameplayDatabase();
    m_modTagQuery.reset(connection->Query(
        "SELECT Tags.Type FROM TypeTags AS Tags INNER JOIN Types as ModifierTypes ON Tags.Type=ModifierTypes.Type "
        "WHERE Tags.Tag='DIPLOMACY_MODIFIER' AND ModifierTypes.Hash=?", -1));
}

// Linux XP2 RVA 0x2063c40
void Diplomatic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x2061fb0
void Diplomatic::OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &) {
    if (m_pPlayer->GetID() == a || m_pPlayer->GetID() == b)
        AdjustTrustValue(m_pPlayer->GetID() == a ? b : a, 2);
}

// Linux XP2 RVA 0x2062020
void Diplomatic::OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &) {
    if (m_pPlayer->GetID() == b) AdjustTrustValue(a, -10);
}

// Linux XP2 RVA 0x2062500
void Diplomatic::OnPlayerIntroduced(const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes) {}

// Linux XP2 RVA 0x20629e0
void Diplomatic::ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount) {
    if (action != DiplomaticActions{-1})
        m_partnerActionWorth.edit()[static_cast<int>(opponent)][static_cast<int>(action)] += amount;
}

// Linux XP2 RVA 0x2063230
void Diplomatic::ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value) {
    if (action == DiplomaticActions{-1}) return;
    m_diploActionEvaluator.edit()[static_cast<int>(opponent)].ChangeDesirability(action, value);
}

// Linux XP2 RVA 0x2063310
void Diplomatic::ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close) {
    if (action != DiplomaticActions{-1}) m_closedPartnerAction.edit()[int(opponent)][int(action)] = close;
}

// Linux XP2 RVA 0x20637c0
void Diplomatic::ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) {
    // Linux XP2 RVA 0x2069920
    const auto matches = [=](const TradeItem& item) {
        return item.OtherPlayer == otherPlayer && item.ItemType == itemType && item.ItemSubType == itemSubtype;
    };
    auto& items = m_excludedItems.edit();
    const auto tail = std::remove_if(m_excludedItems.edit().begin(), m_excludedItems.edit().end(), matches);
    items.erase(tail, m_excludedItems.edit().end());
}

// Linux XP2 RVA 0x2063bc0
void Diplomatic::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitArchive();
    m_pPlayer = owner;
}

// Linux XP2 RVA 0x2067ec0
bool Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) {
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requestedItems;
    const bool canMakeDeal = CanBuildDeal(deal, allowedDelta, requestedItems, baseWorth,
                                          isEmergencyDeal, noChange, goldChangeOnly);
    if (canMakeDeal && noChange == PlayerTypes{-1} && requestedItems.size() != 0) {
        auto item = requestedItems.begin();
        const auto end = requestedItems.end();
        auto& history = m_requestedItems.edit();
        while (item != end) {
            history.push_back(*item);
            ++item;
        }
    }
    return canMakeDeal;
}

// Linux XP2 RVA 0x206e300
const GameCore::Player::Instance * Diplomatic::GetPlayer() const {
    return m_pPlayer;
}

// Linux XP2 RVA 0x208eb70
GameCore::AI::DiplomaticPreference Diplomatic::GetAllianceDesirability(GameCore::AllianceTypes alliance) const {
    return alliance == AllianceTypes{-1} ? DiplomaticPreference::NEUTRAL : m_favoredAlliances[int(alliance)];
}

// Linux XP2 RVA 0x208ec00
void Diplomatic::ClearRequestedItems() {
    m_requestedItems.edit().clear();
}

// Linux XP2 RVA 0x208ec30
const ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::GetInfluenceModifiers() const {
    return m_influenceModifiers;
}

// Linux XP2 RVA 0x20a09a0
GameCore::AI::ActionEvalVector & Diplomatic::EditDiploActionEvaluators() {
    return m_diploActionEvaluator.edit();
}

// Linux XP2 RVA 0x2112ed0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::EditDiplomaticPreferences() {
    return m_actionPreference.edit();
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2112e60
GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> & GameCore::AI::Diplomatic::EditAlliancePreferences() { return m_favoredAlliances; }

// Linux XP2 RVA 0x208c540
int GameCore::AI::Diplomatic::GetNumMajorsMet() const { return m_numMajorsMet.get(); }

// Linux XP2 RVA 0x206f310
int GameCore::AI::Diplomatic::GetFavorTradedThisTurn() const { return m_favorTradedThisTurn.get(); }

// Linux XP2 RVA 0x206de90
const GameCore::AI::ActionEvalVector & GameCore::AI::Diplomatic::GetDiploActionEvaluators() const { return m_diploActionEvaluator.get(); }

// Linux XP2 RVA 0x1fe5120
bool GameCore::AI::Diplomatic::HasAnalyzedDiplomaticRelations() const { return m_doneOffTurn.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x2063c90
void Diplomatic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& alliances = Context::Globals::GetGame()->GetGlobalAi().GetAllianceHandler();
    auto& actions = Context::Globals::GetGame()->GetGlobalAi().GetDiploActionHandler();
    Context::Globals::GetGame()->GetGlobalAi().GetPoliciesHandler();
    alliances.ExecuteAgendaQuery(m_favoredAlliances.edit(), agenda, m_pPlayer->GetHandicap());
    actions.ExecuteAgendaQuery(m_actionPreference.edit(), agenda, m_pPlayer->GetHandicap());
}

// Linux XP2 RVA 0x2062ca0
GameCore::PlayerTypes Diplomatic::GetPlayerId() const {
    return m_pPlayer->GetID();
}

} // namespace GameCore::AI

#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/WarKnowledge.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
extern PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY;
}

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;

// Linux XP2 RVA 0x2061330
void Diplomatic::OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2) {
    if (m_pPlayer == player1 && !m_diplomaticStates.get()[static_cast<int>(player2->GetID())].IsValid()) {
        if (!player2->IsBarbarian() && !player2->IsFreeCities()) {
            m_diploActionEvaluator.edit()[static_cast<int>(player2->GetID())].Initialize(m_pPlayer->GetID(), player2->GetID());
            m_diploActionEvaluator.edit()[static_cast<int>(player2->GetID())].Execute(0);
        }
        m_diplomaticStates.edit()[static_cast<int>(player2->GetID())].Activate(true);
        return;
    }
    if (m_pPlayer == player2 && !m_diplomaticStates.get()[static_cast<int>(player1->GetID())].IsValid()) {
        if (!player1->IsBarbarian() && !player1->IsFreeCities()) {
            m_diploActionEvaluator.edit()[static_cast<int>(player1->GetID())].Initialize(m_pPlayer->GetID(), player1->GetID());
            m_diploActionEvaluator.edit()[static_cast<int>(player1->GetID())].Execute(0);
        }
        m_diplomaticStates.edit()[static_cast<int>(player1->GetID())].Activate(true);
    }
}

// Linux XP2 RVA 0x2063960
GameCore::AI::CityDisposition Diplomatic::DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const {
    const int MINIMUM_LOYALTY_TO_KEEP = -10;
    CityDisposition defaultAction{0};
    if (Rules::Players::Get().CanRaze(capturedCity, m_pPlayer->GetID()) &&
        m_pPlayer->GetCities().GetCount() >= 3) {
        const auto loyalty = City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
            m_pPlayer->GetID(), capturedCity->GetLocation(), true);
        defaultAction = CityDisposition{3};
        if (!(loyalty < FixedPoint{MINIMUM_LOYALTY_TO_KEEP})) {
            defaultAction = CityDisposition{0};
            if (!capturedCity->GetPlot()->IsFreshWater() &&
                !capturedCity->GetPlot()->IsCoastalLand(-1))
                defaultAction = CityDisposition{3};
        }
    }

    const auto actionFavorability = GetActionDesirability(INDEX_DIPLOACTION_LIBERATE_CITY);
    if (actionFavorability == DiplomaticPreference::DISFAVORED) return defaultAction;

    if (capturedCity->GetOriginalOwner() != capturedCity->GetJustConqueredFrom()) {
        const auto & originalOwner = Player::Manager::GetInstance().GetPlayer(capturedCity->GetOriginalOwner());
        if (actionFavorability == DiplomaticPreference::FAVORED || !originalOwner.IsMajor() ||
            m_pPlayer->GetDiplomacy().HasAllied(originalOwner.GetID()))
            return CityDisposition{2};
    }

    if (capturedCity->GetOwnerBeforeOccupation() != capturedCity->GetJustConqueredFrom() &&
        (actionFavorability == DiplomaticPreference::FAVORED ||
         m_pPlayer->GetDiplomacy().HasAllied(capturedCity->GetOwnerBeforeOccupation())))
        return CityDisposition{1};
    return defaultAction;
}

// Linux XP2 RVA 0x2062d80
void Diplomatic::MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise) {
    const int targetPlayer = static_cast<int>(toPlayer);
    const auto * map = Context::Globals::GetMap();
    switch (static_cast<std::uint32_t>(promise)) {
    case 0xfadf5055u: {
        const int incursionDistance = Context::Globals::GetParameters()->CITY_MIN_DISTANCE_FOR_INCURSION();
        const auto & units = m_pPlayer->GetUnits();
        for (const auto& unit : units) {
            if (!unit.GetDefinition()->IsFoundCity()) continue;
            auto * behaviorTree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!behaviorTree || !behaviorTree->GetOperation()) continue;
            const PlotCoord operationGoal = behaviorTree->GetOperation()->GetTargetPoint();
            if (!operationGoal.IsValid()) continue;
            for (const auto& cityKnowledge : m_pPlayer->GetTargets().GetKnowledgeBase().GetKnownCities()) {
                if (static_cast<int>(cityKnowledge.GetOwner()) == targetPlayer &&
                    map->GetPlotDistance(cityKnowledge.GetLocation(), operationGoal) <= incursionDistance)
                    behaviorTree->MarkForDestroy();
            }
        }
        break;
    }
    case 0xc298a89cu: {
        auto & units = m_pPlayer->EditUnits();
        for (auto& unit : units) {
            if (unit.GetEspionage().GetOperation() == GameCore::UnitOperationTypes{-1}) continue;
            if (unit.GetPlot() && static_cast<int>(unit.GetPlot()->GetOwner()) == targetPlayer)
                Unit::Operations::Manager::Edit().Clear(&unit);
        }
        break;
    }
    case 0x1347b09fu: {
        const auto & units = m_pPlayer->GetUnits();
        for (const auto& unit : units) {
            if (!unit.GetDefinition()->IsExtractsArtifacts()) continue;
            auto * behaviorTree = m_pPlayer->GetBehaviorTreeManager().FindById(unit.GetAiController());
            if (!behaviorTree) continue;
            const auto * goalPlot = behaviorTree->GetTrigger().Plot;
            if (goalPlot && static_cast<int>(goalPlot->GetOwner()) == targetPlayer)
                behaviorTree->MarkForDestroy();
        }
        break;
    }
    default:
        break;
    }
}

// Linux XP2 RVA 0x20692e0
GameCore::Diplomacy::Deal::ProposalAction Diplomatic::ProcessAction(
    const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer) {
    using GameCore::Diplomacy::Deal::ProposalAction;
    int response = 1;
    DiplomaticActions proposedAction{-1};
    bool forceActionValidity = false;

    switch (static_cast<uint>(kAction.GetType())) {
    case 0xb4f9542du:
        proposedAction = INDEX_DIPLOACTION_OPEN_BORDERS;
        break;
    case 0xe7bac8f1u:
        proposedAction = INDEX_DIPLOACTION_RESIDENT_EMBASSY;
        break;
    case 0xc08d3473u:
        proposedAction = INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
        break;
    case 0xc0b4a8bfu:
        proposedAction = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
        break;
    case 0x7a5c1020u:
        switch (static_cast<uint>(kAction.GetSubType())) {
        case 0x9c55a0d8u:
            response = 2;
            break;
        case 0xc298a89cu:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
            break;
        case 0xef5ea8c1u:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
            break;
        case 0xfadf5055u:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
            break;
        case 0x1347b09fu:
            proposedAction = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
            break;
        default:
            break;
        }
        break;
    case 0x0f46727fu: {
        AllianceTypes currentAllianceType = Game::DiplomaticRelations::Get().GetAllianceType(m_pPlayer->GetID(), eFromPlayer);
        if (currentAllianceType != AllianceTypes{-1}) {
            forceActionValidity = true;
            const auto * alliance = Definitions::GetAllianceDefinitions().At(static_cast<uint>(currentAllianceType));
            for (const auto * const & actionRef : alliance->GetActionCollection()) {
                if (actionRef) {
                    proposedAction = DiplomaticActions{int(actionRef->GetCollectionIndex())};
                    break;
                }
            }
        }
        break;
    }
    default:
        break;
    }

    if (!m_diploActionEvaluator.get()[static_cast<int>(kAction.GetFromPlayer())].IsInitialized()) {
        m_diploActionEvaluator.edit()[static_cast<int>(kAction.GetFromPlayer())].Initialize(
            m_pPlayer->GetID(), kAction.GetFromPlayer());
        if (!m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())].IsValid()) {
            if (m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())].GetStateIndex() == -1)
                m_diplomaticStates.edit()[static_cast<int>(kAction.GetFromPlayer())].Initialize(
                    m_pPlayer->GetID(), kAction.GetFromPlayer(), true);
            m_diplomaticStates.edit()[static_cast<int>(kAction.GetFromPlayer())].Activate(true);
        }
        return static_cast<ProposalAction>(2);
    }

    if (proposedAction != DiplomaticActions{-1}) {
        const auto & currentState = m_diplomaticStates.get()[static_cast<int>(kAction.GetFromPlayer())];
        const auto & allowedActions = currentState.GetAllowedActions();
        bool isValidAction = std::find(allowedActions.begin(), allowedActions.end(), proposedAction) != allowedActions.end();
        if (!isValidAction) {
            const auto & responseActions = currentState.GetResponseActions();
            const bool isResponseAction =
                std::find(responseActions.begin(), responseActions.end(), proposedAction) != responseActions.end();
            isValidAction = forceActionValidity || isResponseAction;
        }
        if (!isValidAction || m_diploActionEvaluator.get()[static_cast<int>(kAction.GetFromPlayer())].Cost(
                proposedAction, nullptr, nullptr, DealDirection{1}) > FixedPoint{0})
            response = 2;
        ChangePartnerActionClosed(eFromPlayer, proposedAction, false);
    }
    return static_cast<ProposalAction>(response);
}

// Linux XP2 RVA 0x2069740
void Diplomatic::ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction,
                                    GameCore::PlayerTypes eToPlayer,
                                    GameCore::Diplomacy::Deal::ProposalAction eResult) {
    DiplomaticActions proposedAction{-1};
    switch (static_cast<uint>(kAction.GetType())) {
    case 0xb4f9542du:
        proposedAction = INDEX_DIPLOACTION_OPEN_BORDERS;
        break;
    case 0xc08d3473u:
        proposedAction = INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
        break;
    case 0xc0b4a8bfu:
        proposedAction = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
        break;
    case 0xe7bac8f1u:
        proposedAction = INDEX_DIPLOACTION_RESIDENT_EMBASSY;
        break;
    default:
        break;
    }

    const auto * deal = Definitions::GetDiplomaticActionDefinitions().At(static_cast<uint>(proposedAction));
    if (eResult != GameCore::Diplomacy::Deal::ProposalAction{1}) {
        if (deal && deal->GetCost() > 0)
            m_pPlayer->GetEconomicAI().Spend(FixedPoint{-deal->GetCost()}, Economic::SAVINGS_TYPE::EXPANSION_SAVING);
        if (eResult == GameCore::Diplomacy::Deal::ProposalAction{12} && proposedAction != DiplomaticActions{-1})
            ChangePartnerActionClosed(eToPlayer, proposedAction, true);
    }
    if (proposedAction != DiplomaticActions{-1})
        m_diploActionEvaluator.edit()[static_cast<int>(eToPlayer)].ClearAction(proposedAction);
}

// Linux XP2 RVA 0x20642b0
GameCore::FixedPoint Diplomatic::EvaluateDealItemConst(
    const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem,
    uint & dealSecondParam, bool isEmergency) const {
    FixedPoint value{0};
    PlayerTypes curPlayer = m_pPlayer->GetID();
    PlayerTypes otherPlayer = item.GetOtherPlayer(curPlayer);
    FixedPoint otherPlayerDiscount = GetTradeDiscountValue(otherPlayer);
    FixedPoint myDiscount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
    switch (item.GetType()) {
    case 0x89431d84u: {
        if (item.GetFromPlayer() == curPlayer) {
            if (int(unsigned(item.GetAmount()) + unsigned(GetFavorTradedThisTurn())) > 20) {
                value = ValueManager::INVALID_PV;
                break;
            }
            const int points = Player::Manager::GetInstance().GetPlayer(otherPlayer).GetStats()
                .GetDiplomaticVictoryPoints().Value().AsInt();
            if (points > Context::Globals::GetParameters()->DIPLOMATIC_VICTORY_POINTS_REQUIRED() / 2) {
                value = ValueManager::INVALID_PV;
                break;
            }
        }
        value = ValueManager::NormalizePseudoYields(
            FixedPoint{item.GetAmount()}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, m_pPlayer, PlayerTypes{-1});
        value = item.GetFromPlayer() == curPlayer ? -(value * FixedPoint{10}) : value * FixedPoint{5};
        break;
    }
    case 0xc03f9783u: {
        const bool outgoing = item.GetFromPlayer() == curPlayer;
        if (outgoing && !isEmergency && item.GetDuration() > 0 &&
            item.GetAmount() > m_pPlayer->GetTreasury().GetLastIncomeExcludingTrade().AsInt()) {
            value = ValueManager::INVALID_PV;
            break;
        }
        const auto normalized = ValueManager::NormalizeYields(
            FixedPoint{item.GetAmount()}, GameCore::YIELD_GOLD, m_pPlayer);
        value = ValueManager::DiscountTimedIncomeStream(
            normalized, outgoing ? myDiscount : otherPlayerDiscount, 0, item.GetDuration());
        if (outgoing) value = -value;
        break;
    }
    case 0x8bbf84ccu: {
        DiplomaticActions agreement = ConvertDealActionToDiplomaticAction(
            Diplomacy::Deal::Item::ActionTypes(static_cast<int>(item.GetSubType())));
        if (agreement != DiplomaticActions{-1}) {
            if (agreement == INDEX_DIPLOACTION_ALLIANCE) {
                const auto * alliance = Definitions::GetAllianceDefinitions().Find(static_cast<uint>(dealValueItem));
                if (alliance && alliance->GetActionCollection().GetCount() == 1)
                    agreement = DiplomaticActions{int((*alliance->GetActionCollection().begin())->GetCollectionIndex())};
            }
            const auto & handler = m_diploActionEvaluator.get()[static_cast<int>(otherPlayer)];
            value = item.GetFromPlayer() == curPlayer
                ? -handler.Cost(agreement, &dealValueItem, &dealSecondParam, DealDirection{0})
                : handler.Desirability(agreement, &dealValueItem, &dealSecondParam, DealDirection{1});
            if (item.IsBidirectional()) value *= FixedPoint{0.5f};
        }
        break;
    }
    case 0x9cadb110u: {
        const auto & otherPlayer = Player::Manager::GetInstance().GetPlayer(item.GetFromPlayer());
        const auto * pkSpy = otherPlayer.GetEspionage().GetCapturedSpy(
            item.GetToPlayer(), static_cast<int>(item.GetValueType()));
        if (pkSpy) {
            value = ValueManager::NormalizePseudoYields(
                FixedPoint{1}, GameCore::PSEUDOYIELD_UNIT_SPY, m_pPlayer, PlayerTypes{-1}) * FixedPoint{7.5f};
            value += FixedPoint{int(unsigned(pkSpy->m_iLevel) * 100u)};
            if (item.GetFromPlayer() == curPlayer) value = -value;
        }
        break;
    }
    case 0x5eb0df7u: {
        const bool outgoing = item.GetFromPlayer() == curPlayer;
        const GreatWorkListIndex greatWorkIndex{static_cast<int>(item.GetValueType())};
        if (outgoing && IsMajorThreat(otherPlayer) && !isEmergency) {
            value = ValueManager::INVALID_PV;
            break;
        }
        const auto & playerCulture = m_pPlayer->GetCultureAI();
        value = playerCulture.GetGreatWorkValue(greatWorkIndex, outgoing);
        if (outgoing) value = -value;
        break;
    }
    case 0xd384eeb7u: {
        const ResourceTypes resource{static_cast<int>(static_cast<uint>(item.GetValueType()))};
        const auto & stock = m_pPlayer->GetResources();
        const int turnsToNextCongress = Congress::Manager::Get().GetTurnsUntilNextNormalSession();
        int startTurn = turnsToNextCongress;
        if (!stock.IsBannedResource(resource)) startTurn = 0;
        const int duration = item.GetDuration();
        const PlayerTypes resourcePlayer = item.GetSubType() == 1 ? item.GetToPlayer() : item.GetFromPlayer();
        if (resourcePlayer != curPlayer) {
            if (duration && stock.GetAvailableResourceAmount(resource, true) && !stock.IsNoCapResource(resource) &&
                !(m_pPlayer->GetGrandStrategicAI().PseudoYieldBonus(GameCore::PSEUDOYIELD_RESOURCE_LUXURY) > FixedPoint{0}))
                break;
            value = ValueManager::GainResourceValue(*m_pPlayer, resource, item.GetAmount(),
                                                    otherPlayerDiscount, startTurn, duration);
            break;
        }
        FixedPoint resourceValue = ValueManager::GainResourceValue(
            *m_pPlayer, resource, -item.GetAmount(), myDiscount, startTurn, duration);
        const FixedPoint minValue{duration ? -25 : -5};
        resourceValue = resourceValue < minValue ? resourceValue : minValue;
        if (duration > 0 && !isEmergency &&
            stock.GetResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) == item.GetAmount())
            value = ValueManager::INVALID_PV;
        else
            value = resourceValue;
        break;
    }
    case 0x7b595c2du: {
        const PlayerTypes cityOwner = item.GetSubType() == 1 ? item.GetToPlayer() : item.GetFromPlayer();
        const auto & knowledge = m_pPlayer->GetTargets().GetKnowledgeBase();
        const Player::CityID cityId(cityOwner, static_cast<uint>(item.GetValueType()));
        const City::Instance * actualCity = nullptr;
        const CityKnowledge * city = knowledge.GetKnownCity(cityId);
        if (!city) {
            actualCity = City::CManager::GetCity(cityId);
            if (actualCity) {
                for (const auto district : actualCity->GetDistricts())
                    m_pPlayer->EditTargets().EditKnowledgeBase().UpdateCity(
                        Player::DistrictID{cityOwner, district});
            }
            city = knowledge.GetKnownCity(cityId);
            if (!city) break;
        }
        const bool outgoing = item.GetFromPlayer() == curPlayer;
        if (outgoing ? cityOwner != curPlayer : item.GetSubType() == 1) break;
        const bool occupied = outgoing && city->IsOccupied();
        if (outgoing && !occupied && !isEmergency) {
            value = ValueManager::INVALID_PV;
            break;
        }
        FixedPoint cityValue = ValueManager::CityValue(*city, m_pPlayer);
        if (!outgoing) {
            value = cityValue;
            break;
        }
        if (!occupied) {
            value = -(cityValue * FixedPoint{10});
            break;
        }
        cityValue = std::max(cityValue, FixedPoint{});
        int DEAL_CITY_VALUE_MULTIPLIER = 2;
        value = -(cityValue * FixedPoint{DEAL_CITY_VALUE_MULTIPLIER});
        if (knowledge.GetWarKnowledge(otherPlayer).CurrentWarScore() > FixedPoint{0}) value -= cityValue;
        break;
    }
    default:
        break;
    }
    return value;
}

} // namespace GameCore::AI
