#pragma once

#include "GameCore/AI/TradeItem.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/Message/Handle.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include "Localization/String.hpp"
#include "FixedPointT.hpp"

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

#include <array>
#include <vector>

namespace Simulation { struct ActivationCity; }

namespace Types::LinearAlloc {

// Each of these XP2 inline vectors has room for a full row and 16 bytes of alignment.
template<class T, unsigned N>
    requires ((std::is_same_v<T, FixedPointT<8>> && N == 64) ||
              (std::is_same_v<T, Types::InlineVector<FixedPointT<8>, 64>> && N == 5))
struct DefaultInlineStatic<T, N, Platform::StaticHeapAllocator<1, 0>> {
    static constexpr unsigned inline_capacity = N;
    T* inline_data() {
        void* storage = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        return static_cast<T*>(std::align(16, sizeof(T) * N, storage, room));
    }
private:
    unsigned char m_aInlineBuffer[sizeof(T) * N + 16];
};
}

namespace GameCore {
template<>
struct IndexListStorage<bool, Definition::DiplomaticActionCollection> {
    using type = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
};

template<>
struct IndexListStorage<AI::DiplomaticPreference, Definition::AllianceCollection> {
    using type = ::Types::Vector<AI::DiplomaticPreference, ::Types::LinearAlloc::Default<1, 0>>;
};
}

namespace GameCore::AI {

const Game::DiplomaticRelations* DiplomaticRelationsFor(const Player::Instance& player);

template<class T>
using AllianceIndexType = IndexList<T, Definition::AllianceCollection, &Definitions::GetAllianceDefinitions>;

enum class DiplomaticPreference : int { DISFAVORED = -1, NEUTRAL = 0, FAVORED = 1 };

struct Diplomatic {
private:
    FAutoArchiveClassContainer<Diplomatic> m_syncArchive{*this, "AI::Diplomatic"}; // 0x8
    GameCore::Player::Instance* m_pPlayer = nullptr; // 0xa0
    FAutoVariable<Control::ControlPriority, Diplomatic> m_priority; // 0xa8
    GameCore::Message::Handle m_metPlayerSignal; // 0xc0
    GameCore::Message::Handle m_turnActivatedSignal; // 0xd0
    GameCore::Message::Handle m_startTurnSignal; // 0xe0
    GameCore::Message::Handle m_offTurnSignal; // 0xf0
    GameCore::Message::Handle m_warStartedSignal; // 0x120
    GameCore::Message::Handle m_warEndedSignal; // 0x130
    GameCore::Message::Handle m_denouncementHandle; // 0x160
    GameCore::Message::Handle m_denouncementEndedHandle; // 0x170
    GameCore::Message::Handle m_playerRevivedSignal; // 0x1d0
    GameCore::Message::Handle m_changedDiplomaticStateSignal; // 0x1f0
    FAutoVariable<bool, Diplomatic> m_doneOffTurn; // 0x230
    using Scores = ::Types::InlineVector<FixedPoint, 64>;
    FAutoVariable<Scores, Diplomatic> m_diplomaticScores; // 0x248
    FAutoVariable<Scores, Diplomatic> m_baseDiploScores; // 0x380
    FAutoVariable<::Types::InlineVector<Scores, 5>, Diplomatic> m_visibleScores; // 0x4b8
    FAutoVariable<ActionEvalVector, Diplomatic> m_diploActionEvaluator; // 0xac0
    FAutoVariable<StateVector, Diplomatic> m_diplomaticStates; // 0x2d28
    using Preferences = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    template<class T>
    using PartnerActions = ::Types::Vector<
        IndexList<T, Definition::DiplomaticActionCollection, &Definitions::GetDiplomaticActionDefinitions>,
        ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<Preferences, Diplomatic> m_actionPreference; // 0x5fa8
    FAutoVariable<PartnerActions<int>, Diplomatic> m_partnerActionPreference; // 0x5fd0
    FAutoVariable<PartnerActions<FixedPoint>, Diplomatic> m_partnerActionWorth; // 0x5ff8
    FAutoVariable<PartnerActions<bool>, Diplomatic> m_closedPartnerAction; // 0x6020
    AllianceIndexType<DiplomaticPreference> m_favoredAlliances; // 0x6048
    FAutoVariable<int, Diplomatic> m_numMajorsMet; // 0x6068
    FAutoVariable<::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerThreats; // 0x6080
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerMajorThreats; // 0x60a8
    FAutoVariable<::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerTrusts; // 0x60d0
    FAutoVariable<::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_requestedItems; // 0x60f8
    FAutoVariable<::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_excludedItems; // 0x6120
    FAutoVariable<int, Diplomatic> m_favorTradedThisTurn; // 0x6148
    FAutoVariable<::Types::Vector<Control::Handle, ::Types::LinearAlloc::Default<1, 0>>, Research> m_managedContracts; // 0x6160
    FAutoVariable<PlayerTypes, Diplomatic> m_bestPotentialFriend = [] {
        FAutoVariable<PlayerTypes, Diplomatic> value;
        value.m_value = PlayerTypes{-1};
        return value;
    }(); // 0x6188
    FAutoVariable<FixedPoint, Diplomatic> m_minForceToNotice; // 0x61b8
    FAutoVariable<FixedPoint, Diplomatic> m_minTroublingForce; // 0x61d0
    bool m_tradeWithHuman = false; // 0x61e8
    TreeModifierList m_influenceModifiers; // 0x61f0
public:
    const GameCore::Player::Diplomacy* relations = nullptr;
    std::array<bool, 64> permanent{}, occupying{};
    bool no_penalties = false, enforce_borders = false;
    std::array<std::int32_t, 64> liberated{}, razed{};

    [[nodiscard]] bool CanEnforceBorders() const;
    void SetOccupyingOriginalCity(std::int32_t other, bool);
    void ChangeNumCitiesLiberated(std::int32_t other, std::int32_t delta);
    void ChangeNumCitiesRazed(std::int32_t other, std::int32_t delta);
    [[nodiscard]] std::int32_t GetNumCitiesLiberated(std::int32_t other) const;
    [[nodiscard]] std::int32_t GetNumCitiesRazed(std::int32_t other) const;

    void SetNoOccupationPenalties(bool value);
    [[nodiscard]] bool IsNoOccupationPenalties() const;
    [[nodiscard]] bool IsOccupyingOriginalCity(std::int32_t other) const;
    [[nodiscard]] std::int32_t DisposeOfRebelledCity(const Simulation::ActivationCity&) const;

public:
    void Write(Serialization::OStream&) const;
    void Read(Serialization::IStream&);
    bool HasAnalyzedDiplomaticRelations() const;
    void InitializeLists(const GameCore::Player::Instance * player);
    void InitArchive();
    // XP2 declaration 0x205d5a0
    static void Construct();
    // XP2 declaration 0x205e370
    // XP2 declaration 0x205e600
    void Destruct();
    void Initialize(GameCore::Player::Instance * pPlayer);
    void Uninitialize();
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    void AdjustAllianceCosts();
    GameCore::AI::DiplomaticPreference GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x20602e0
    void LogDiplomaticScores();
    // XP2 declaration 0x20605d0
    void LogActionScores();
    void AnalyzeDiplomaticPartners();
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    void CalculateThreatAndTrust();
    // XP2 declaration 0x20612d0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    void OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2);
    void ReinitializeStates(const GameCore::Player::Instance * revivedPlayer);
    // XP2 declaration 0x20617f0
    // DWARF: virtual std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    std::vector<std::pair<FixedPointT<8>, Localization::String>> GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
    void GoToWarWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second, GameCore::WarTypes war, bool bIsJointWar);
    void MakePeaceWith(GameCore::Player::Instance * first, GameCore::Player::Instance * second);
    // XP2 declaration 0x2061fb0
    void OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance &);
    // XP2 declaration 0x2062020
    void OnDealReneged(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Item::Instance &);
    void OnDenounce(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    void OnDenounceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x2062170
    void OnDeclaredFriend(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x2062230
    void OnDeclaredFriendEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second);
    // XP2 declaration 0x20622b0
    void OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int c);
    // XP2 declaration 0x2062330
    void OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, unsigned int c);
    void OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState);
    // XP2 declaration 0x2062500
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x2062510
    void OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    // XP2 declaration 0x2062670
    void OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    void SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference);
    void ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount);
    // XP2 declaration 0x2062a30
    void OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    const char * GetDiplomaticState(GameCore::PlayerTypes player) const;
    int GetDiplomaticStateIndex(GameCore::PlayerTypes player) const;
    void AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount);
    void AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility);
    GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x2062cb0
    bool WillUseNukesAgainst(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062d80
    void MakePromise(GameCore::PlayerTypes toPlayer, GameCore::PromiseTypes promise);
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield, GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063190
    GameCore::FixedPoint DealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063230
    void ChangeDealValue(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes opponent, GameCore::FixedPoint value);
    GameCore::FixedPoint GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    bool GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    void ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close);
    // XP2 declaration 0x2063350
    GameCore::PlayerTypes GetGreatestThreat() const;
    int GetThreatRanking(GameCore::PlayerTypes opponent) const;
    GameCore::FixedPoint GetTradeDiscountValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x20635a0
    GameCore::AI::DiplomaticThreat GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063660
    GameCore::AI::DiplomaticTrust GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const;
    bool IsItemExcluded(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype) const;
    // XP2 declaration 0x20637c0
    void ClearExcludedItem(GameCore::PlayerTypes otherPlayer, unsigned int itemType, unsigned int itemSubtype);
    const ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>& excludedItems() const;
    void SetExcludedItem(std::int32_t other, std::uint32_t type, std::uint32_t subtype);
    // XP2 declaration 0x2063960
    GameCore::AI::CityDisposition DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const;
    // XP2 declaration 0x2063bc0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    void InitializePostLoad();
    // XP2 declaration 0x2063c90
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2063d50
    static GameCore::AI::DiplomaticActions ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action);
    // XP2 declaration 0x2063e00
    // DWARF: GameCore::AI::DiplomaticActions GetBestAction(const Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
    GameCore::AI::DiplomaticActions GetBestAction(const std::vector<GameCore::AI::DiplomaticActions> & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
    // XP2 declaration 0x2063f10
    // DWARF: GameCore::FixedPoint EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int, eastl::allocator> * invalidDealItems) const;
    GameCore::FixedPoint EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int> * invalidDealItems) const;
    GameCore::FixedPoint EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const;
    GameCore::FixedPoint EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, unsigned int & dealSecondParam, bool isEmergency) const;
    // XP2 declaration 0x2064fb0
    GameCore::AI::TradeItemDesirability EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const;
    // XP2 declaration 0x2065630
    GameCore::Diplomacy::Deal::ItemArray GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const;
    // XP2 declaration 0x2065eb0
    bool CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const;
    // XP2 declaration 0x2067ec0
    bool TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly);
    // XP2 declaration 0x2067fd0
    GameCore::Diplomacy::Deal::ProposalAction ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation);
    // XP2 declaration 0x20692e0
    GameCore::Diplomacy::Deal::ProposalAction ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2069740
    void ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult);
    GameCore::AI::DiplomaticPreference GetActionDesirability(GameCore::AI::DiplomaticActions action) const;
    void AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value);
    const GameCore::AI::ActionEvalVector & GetDiploActionEvaluators() const;
    GameCore::FixedPoint GetTrustValue(GameCore::PlayerTypes opponent) const;
    const GameCore::Player::Instance * GetPlayer() const;
    int GetFavorTradedThisTurn() const;
    bool IsMajorThreat(GameCore::PlayerTypes opponent) const;
    int GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const;
    bool WantsToBefriend(GameCore::PlayerTypes player) const;
    GameCore::FixedPoint GetMinimalForceStrengthToWatch() const;
    GameCore::FixedPoint GetMinimalForceStrengthToWorry() const;
    int GetDiplomaticScore(GameCore::PlayerTypes player) const;
    GameCore::FixedPoint GetThreatValue(GameCore::PlayerTypes opponent) const;
    int GetNumMajorsMet() const;
    void SetTradeWithHuman(bool trade);
    GameCore::AI::DiplomaticPreference GetAllianceDesirability(GameCore::AllianceTypes alliance) const;
    bool GetTradeWithHuman() const;
    void ClearRequestedItems();
    const TreeModifierList& GetInfluenceModifiers() const;
    GameCore::AI::ActionEvalVector & EditDiploActionEvaluators();
    // DWARF: GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference> & EditAlliancePreferences();
    AllianceIndexType<DiplomaticPreference> & EditAlliancePreferences();
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDiplomaticPreferences();
    Preferences& EditDiplomaticPreferences();
    void TrackTradedFavor(int favorAmt);
};

} // namespace GameCore::AI
