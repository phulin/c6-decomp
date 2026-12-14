#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/IDiplomatic.hpp"

namespace xp2::GameCore::AI {

class Diplomatic : public GameCore::AI::IDiplomatic {
public:
    // XP2 declaration 0x1fe5120
    bool HasAnalyzedDiplomaticRelations() const;
private:
    // XP2 declaration 0x205c360
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x205d390
    void InitArchive();
public:
    // XP2 declaration 0x205d5a0
    Diplomatic();
    // XP2 declaration 0x205e370
    // XP2 declaration 0x205e600
    virtual ~Diplomatic();
    // XP2 declaration 0x205e620
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x205eab0
    void Uninitialize();
    // XP2 declaration 0x205ef60
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x205fd60
    void AdjustAllianceCosts();
public:
    // XP2 declaration 0x2060290
    GameCore::AI::DiplomaticPreference GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
private:
    // XP2 declaration 0x20602e0
    void LogDiplomaticScores();
    // XP2 declaration 0x20605d0
    void LogActionScores();
    // XP2 declaration 0x2060870
    void AnalyzeDiplomaticPartners();
    // XP2 declaration 0x2060b70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2060e10
    void CalculateThreatAndTrust();
    // XP2 declaration 0x20612d0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
public:
    // XP2 declaration 0x2061330
    void OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2);
    // XP2 declaration 0x2061510
    void ReinitializeStates(const GameCore::Player::Instance * revivedPlayer);
    // XP2 declaration 0x20617f0
    // DWARF: virtual std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    virtual xp2::Type<"std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > >"> GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
private:
    // XP2 declaration 0x2061e30
    void GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar);
    // XP2 declaration 0x2061ef0
    void MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second);
    // XP2 declaration 0x2061fb0
    void OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &);
    // XP2 declaration 0x2062020
    void OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &);
    // XP2 declaration 0x2062070
    void OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x20620f0
    void OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x2062170
    void OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x2062230
    void OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x20622b0
    void OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int c);
    // XP2 declaration 0x2062330
    void OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int c);
    // XP2 declaration 0x20623f0
    void OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState);
    // XP2 declaration 0x2062500
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x2062510
    void OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    // XP2 declaration 0x2062670
    void OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
public:
    // XP2 declaration 0x20628c0
    void SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference);
    // XP2 declaration 0x20629e0
    void ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount);
private:
    // XP2 declaration 0x2062a30
    void OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
public:
    // XP2 declaration 0x2062b50
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062b70
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062b90
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount);
    // XP2 declaration 0x2062c10
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x2062ca0
    GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x2062cb0
    bool WillUseNukesAgainst(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062d80
    void MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2063120
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063190
    GameCore::FixedPoint DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063230
    void ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value);
    // XP2 declaration 0x2063290
    GameCore::FixedPoint GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x20632e0
    bool GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2063310
    void ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close);
    // XP2 declaration 0x2063350
    GameCore::PlayerTypes GetGreatestThreat() const;
    // XP2 declaration 0x20633f0
    int GetThreatRanking(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x20634c0
    GameCore::FixedPoint GetTradeDiscountValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x20635a0
    GameCore::AI::DiplomaticThreat GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063660
    GameCore::AI::DiplomaticTrust GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063730
    bool IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const;
    // XP2 declaration 0x20637c0
    void ClearExcludedItem(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype);
    // XP2 declaration 0x2063900
    void SetExcludedItem(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype);
    // XP2 declaration 0x2063960
    GameCore::AI::CityDisposition DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const;
    // XP2 declaration 0x2063bc0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    // XP2 declaration 0x2063c40
    void InitializePostLoad();
    // XP2 declaration 0x2063c90
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2063d50
    static GameCore::AI::DiplomaticActions ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action);
    // XP2 declaration 0x2063e00
    // DWARF: GameCore::AI::DiplomaticActions GetBestAction(const Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
    GameCore::AI::DiplomaticActions GetBestAction(const xp2::Type<"Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> >"> & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
    // XP2 declaration 0x2063f10
    // DWARF: GameCore::FixedPoint EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int, eastl::allocator> * invalidDealItems) const;
    GameCore::FixedPoint EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, xp2::Type<"eastl::vector<int, eastl::allocator>"> * invalidDealItems) const;
    // XP2 declaration 0x20641a0
    GameCore::FixedPoint EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const;
    // XP2 declaration 0x20642b0
    GameCore::FixedPoint EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, unsigned int & dealSecondParam, bool isEmergency) const;
    // XP2 declaration 0x2064fb0
    GameCore::AI::TradeItemDesirability EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const;
private:
    // XP2 declaration 0x2065630
    GameCore::Diplomacy::Deal::ItemArray GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const;
public:
    // XP2 declaration 0x2065eb0
    // DWARF: bool CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> > & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const;
    bool CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, xp2::Type<"Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> >"> & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const;
    // XP2 declaration 0x2067ec0
    bool TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly);
    // XP2 declaration 0x2067fd0
    GameCore::Diplomacy::Deal::ProposalAction ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation);
    // XP2 declaration 0x20692e0
    GameCore::Diplomacy::Deal::ProposalAction ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2069740
    void ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult);
    // XP2 declaration 0x206d9b0
    GameCore::AI::DiplomaticPreference GetActionDesirability(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x206dcd0
    void AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value);
    // XP2 declaration 0x206de90
    const GameCore::AI::ActionEvalVector & GetDiploActionEvaluators() const;
    // XP2 declaration 0x206e1c0
    GameCore::FixedPoint GetTrustValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x206e300
    const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x206f310
    int GetFavorTradedThisTurn() const;
    // XP2 declaration 0x206f370
    bool IsMajorThreat(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x206f9a0
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const;
    // XP2 declaration 0x206f9d0
    virtual bool WantsToBefriend(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x206f9e0
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const;
    // XP2 declaration 0x206fa00
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const;
    // XP2 declaration 0x206fa20
    virtual int GetDiplomaticScore(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x208c510
    GameCore::FixedPoint GetThreatValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x208c540
    int GetNumMajorsMet() const;
    // XP2 declaration 0x208ea70
    void SetTradeWithHuman(bool trade);
    // XP2 declaration 0x208eb70
    GameCore::AI::DiplomaticPreference GetAllianceDesirability(GameCore::AllianceTypes alliance) const;
    // XP2 declaration 0x208ebe0
    bool GetTradeWithHuman() const;
    // XP2 declaration 0x208ec00
    void ClearRequestedItems();
    // XP2 declaration 0x208ec30
    // DWARF: const Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > & GetInfluenceModifiers() const;
    const xp2::Type<"Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >"> & GetInfluenceModifiers() const;
    // XP2 declaration 0x20a09a0
    GameCore::AI::ActionEvalVector & EditDiploActionEvaluators();
    // XP2 declaration 0x2112e60
    // DWARF: GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference> & EditAlliancePreferences();
    xp2::Type<"GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference>"> & EditAlliancePreferences();
    // XP2 declaration 0x2112ed0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDiplomaticPreferences();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & EditDiplomaticPreferences();
    // XP2 declaration 0x2c70430
    void TrackTradedFavor(int favorAmt);
private:
    xp2::Type<"const int"> AI_GOVERNMENT_POLICIES;
    xp2::Type<"const uint"> AI_DIPLOMATIC_MODIFIERS;
    xp2::Type<"const int"> DIPLOMATIC_ACTION_LOG_ID;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Diplomatic>"> m_syncArchive;  // 0x8
    GameCore::Player::Instance * m_pPlayer;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic>"> m_priority;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_metPlayerSignal;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_gaveInfluenceSignal;  // 0x100
    xp2::Type<"GameCore::Message::Handle"> m_receivedInfluenceSignal;  // 0x110
    xp2::Type<"GameCore::Message::Handle"> m_warStartedSignal;  // 0x120
    xp2::Type<"GameCore::Message::Handle"> m_warEndedSignal;  // 0x130
    xp2::Type<"GameCore::Message::Handle"> m_dealEnactedSignal;  // 0x140
    xp2::Type<"GameCore::Message::Handle"> m_dealRenegedSignal;  // 0x150
    xp2::Type<"GameCore::Message::Handle"> m_denouncementHandle;  // 0x160
    xp2::Type<"GameCore::Message::Handle"> m_denouncementEndedHandle;  // 0x170
    xp2::Type<"GameCore::Message::Handle"> m_declaredFriendHandle;  // 0x180
    xp2::Type<"GameCore::Message::Handle"> m_declaredFriendEndedHandle;  // 0x190
    xp2::Type<"GameCore::Message::Handle"> m_allianceHandle;  // 0x1a0
    xp2::Type<"GameCore::Message::Handle"> m_allianceEndedHandle;  // 0x1b0
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0x1c0
    xp2::Type<"GameCore::Message::Handle"> m_playerRevivedSignal;  // 0x1d0
    xp2::Type<"GameCore::Message::Handle"> m_playerIntroducedSignal;  // 0x1e0
    xp2::Type<"GameCore::Message::Handle"> m_changedDiplomaticStateSignal;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_emergencyAllianceSignal;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_emergencyStartedSignal;  // 0x210
    xp2::Type<"GameCore::Message::Handle"> m_emergencyEndedSignal;  // 0x220
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Diplomatic>"> m_doneOffTurn;  // 0x230
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, GameCore::AI::Diplomatic>"> m_diplomaticScores;  // 0x248
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, GameCore::AI::Diplomatic>"> m_baseDiploScores;  // 0x380
    xp2::Type<"FAutoVariable<Types::Vector<Types::Vector<FixedPointT<8>, Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, Types::LinearAlloc::DefaultInline<Types::Vector<FixedPointT<8>, Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, 5, 1, 0> >, GameCore::AI::Diplomatic>"> m_visibleScores;  // 0x4b8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_modTagQuery;  // 0xab8
    xp2::Type<"FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic>"> m_diploActionEvaluator;  // 0xac0
    xp2::Type<"FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic>"> m_diplomaticStates;  // 0x2d28
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Diplomatic>"> m_canAcceptPeace;  // 0x5f90
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_actionPreference;  // 0x5fa8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_partnerActionPreference;  // 0x5fd0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_partnerActionWorth;  // 0x5ff8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_closedPartnerAction;  // 0x6020
    xp2::Type<"GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference>"> m_favoredAlliances;  // 0x6048
    xp2::Type<"FAutoVariable<int, GameCore::AI::Diplomatic>"> m_numMajorsMet;  // 0x6068
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_playerThreats;  // 0x6080
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_playerMajorThreats;  // 0x60a8
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_playerTrusts;  // 0x60d0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_requestedItems;  // 0x60f8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic>"> m_excludedItems;  // 0x6120
    xp2::Type<"FAutoVariable<int, GameCore::AI::Diplomatic>"> m_favorTradedThisTurn;  // 0x6148
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research>"> m_managedContracts;  // 0x6160
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic>"> m_bestPotentialFriend;  // 0x6188
    xp2::Type<"std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > >"> m_toolTipStrings;  // 0x61a0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Diplomatic>"> m_minForceToNotice;  // 0x61b8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Diplomatic>"> m_minTroublingForce;  // 0x61d0
    bool m_tradeWithHuman;  // 0x61e8
    xp2::Type<"Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >"> m_influenceModifiers;  // 0x61f0
};

} // namespace xp2::GameCore::AI
