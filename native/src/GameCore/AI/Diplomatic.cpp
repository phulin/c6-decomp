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
