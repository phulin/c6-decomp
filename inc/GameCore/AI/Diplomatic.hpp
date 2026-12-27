#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
class FAutoArchive;
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::AI { class Research; }
namespace GameCore::AI { struct TradeItem; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Alliance; }
namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Diplomacy::Action { class Instance; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/AI/CityDisposition.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/DiplomaticPreference.hpp"
#include "GameCore/AI/DiplomaticThreat.hpp"
#include "GameCore/AI/DiplomaticTrust.hpp"
#include "GameCore/AI/IDiplomatic.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/TradeItemDesirability.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/AllianceTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetAllianceDefinitions.hpp"
#include "GameCore/Definitions/GetDiplomaticActionDefinitions.hpp"
#include "GameCore/Diplomacy/Deal/Item/ActionTypes.hpp"
#include "GameCore/Diplomacy/Deal/ItemArray.hpp"
#include "GameCore/Diplomacy/Deal/ProposalAction.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerIntroductionTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Diplomatic &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Diplomatic &);
}

namespace GameCore::AI {

class Diplomatic : public GameCore::AI::IDiplomatic {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Diplomatic &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Diplomatic &);
    static const int AI_GOVERNMENT_POLICIES = -1141586331;
    static const uint AI_DIPLOMATIC_MODIFIERS = 1661242021;
    static const int DIPLOMATIC_ACTION_LOG_ID = -575621097;
    FAutoArchiveClassContainer<GameCore::AI::Diplomatic> m_syncArchive;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Diplomatic> m_priority;
    GameCore::Message::Handle m_metPlayerSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_gaveInfluenceSignal;
    GameCore::Message::Handle m_receivedInfluenceSignal;
    GameCore::Message::Handle m_warStartedSignal;
    GameCore::Message::Handle m_warEndedSignal;
    GameCore::Message::Handle m_dealEnactedSignal;
    GameCore::Message::Handle m_dealRenegedSignal;
    GameCore::Message::Handle m_denouncementHandle;
    GameCore::Message::Handle m_denouncementEndedHandle;
    GameCore::Message::Handle m_declaredFriendHandle;
    GameCore::Message::Handle m_declaredFriendEndedHandle;
    GameCore::Message::Handle m_allianceHandle;
    GameCore::Message::Handle m_allianceEndedHandle;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_playerRevivedSignal;
    GameCore::Message::Handle m_playerIntroducedSignal;
    GameCore::Message::Handle m_changedDiplomaticStateSignal;
    GameCore::Message::Handle m_emergencyAllianceSignal;
    GameCore::Message::Handle m_emergencyStartedSignal;
    GameCore::Message::Handle m_emergencyEndedSignal;
    FAutoVariable<bool, GameCore::AI::Diplomatic> m_doneOffTurn;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, GameCore::AI::Diplomatic> m_diplomaticScores;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, GameCore::AI::Diplomatic> m_baseDiploScores;
    FAutoVariable<::Types::Vector<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, ::Types::LinearAlloc::DefaultInline<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 64, 1, 0> >, 5, 1, 0> >, GameCore::AI::Diplomatic> m_visibleScores;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_modTagQuery;
    FAutoVariable<GameCore::AI::ActionEvalVector, GameCore::AI::Diplomatic> m_diploActionEvaluator;
    FAutoVariable<GameCore::AI::StateVector, GameCore::AI::Diplomatic> m_diplomaticStates;
    FAutoVariable<bool, GameCore::AI::Diplomatic> m_canAcceptPeace;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_actionPreference;
    FAutoVariable<::Types::Vector<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_partnerActionPreference;
    FAutoVariable<::Types::Vector<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_partnerActionWorth;
    FAutoVariable<::Types::Vector<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_closedPartnerAction;
    GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> m_favoredAlliances;
    FAutoVariable<int, GameCore::AI::Diplomatic> m_numMajorsMet;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_playerThreats;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_playerMajorThreats;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_playerTrusts;
    FAutoVariable<::Types::Vector<GameCore::AI::TradeItem, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_requestedItems;
    FAutoVariable<::Types::Vector<GameCore::AI::TradeItem, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Diplomatic> m_excludedItems;
    FAutoVariable<int, GameCore::AI::Diplomatic> m_favorTradedThisTurn;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_managedContracts;
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Diplomatic> m_bestPotentialFriend;
    std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > m_toolTipStrings;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Diplomatic> m_minForceToNotice;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Diplomatic> m_minTroublingForce;
    bool m_tradeWithHuman;
    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > m_influenceModifiers;
public:
    // XP2 declaration 0x205d5a0
    Diplomatic();
    // XP2 declaration 0x205e370
    // XP2 declaration 0x205e600
    virtual ~Diplomatic() = default;
    Diplomatic(const GameCore::AI::Diplomatic &);
    GameCore::AI::Diplomatic & operator=(const GameCore::AI::Diplomatic &);
    // XP2 declaration 0x205e620
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2063c40
    void InitializePostLoad();
    // XP2 declaration 0x2063c90
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x205eab0
    void Uninitialize();
    // XP2 declaration 0x2061330
    void OnHasMet(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2);
    // XP2 declaration 0x2061510
    void ReinitializeStates(const GameCore::Player::Instance * revivedPlayer);
    // XP2 declaration 0x206f9e0
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const;
    // XP2 declaration 0x206fa00
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const;
    // XP2 declaration 0x2062b50
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062b70
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2062b90
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount);
    // XP2 declaration 0x2062c10
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x206fa20
    virtual int GetDiplomaticScore(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x206f9a0
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const;
    // XP2 declaration 0x2112e60
    GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void> & EditAlliancePreferences();
    // XP2 declaration 0x208eb70
    GameCore::AI::DiplomaticPreference GetAllianceDesirability(GameCore::AllianceTypes alliance) const;
    // XP2 declaration 0x2112ed0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditDiplomaticPreferences();
    // XP2 declaration 0x206d9b0
    GameCore::AI::DiplomaticPreference GetActionDesirability(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2062ca0
    GameCore::PlayerTypes GetPlayerId() const;
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x206e300
    const GameCore::Player::Instance * GetPlayer() const;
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
    // XP2 declaration 0x206f9d0
    virtual bool WantsToBefriend(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2060290
    GameCore::AI::DiplomaticPreference GetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x20628c0
    void SetPartnerActionPreference(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::AI::DiplomaticPreference preference);
    // XP2 declaration 0x2063290
    GameCore::FixedPoint GetPartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x20629e0
    void ChangePartnerActionWorth(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, GameCore::FixedPoint amount);
    // XP2 declaration 0x20632e0
    bool GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2063310
    void ChangePartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action, bool close);
    // XP2 declaration 0x206f370
    bool IsMajorThreat(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x208c510
    GameCore::FixedPoint GetThreatValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063350
    GameCore::PlayerTypes GetGreatestThreat() const;
    // XP2 declaration 0x20633f0
    int GetThreatRanking(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x208c540
    int GetNumMajorsMet() const;
    // XP2 declaration 0x206e1c0
    GameCore::FixedPoint GetTrustValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x206dcd0
    void AdjustTrustValue(GameCore::PlayerTypes opponent, GameCore::FixedPoint value);
    // XP2 declaration 0x20634c0
    GameCore::FixedPoint GetTradeDiscountValue(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2c70430
    void TrackTradedFavor(int favorAmt);
    // XP2 declaration 0x206f310
    int GetFavorTradedThisTurn() const;
    // XP2 declaration 0x20635a0
    GameCore::AI::DiplomaticThreat GetOpponentThreatRatingOfMe(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x2063660
    GameCore::AI::DiplomaticTrust GetOpponentTrustRatingOfMe(GameCore::PlayerTypes opponent) const;
    // XP2 declaration 0x206de90
    const GameCore::AI::ActionEvalVector & GetDiploActionEvaluators() const;
    // XP2 declaration 0x20a09a0
    GameCore::AI::ActionEvalVector & EditDiploActionEvaluators();
    // XP2 declaration 0x1fe5120
    bool HasAnalyzedDiplomaticRelations() const;
    // XP2 declaration 0x208ea70
    void SetTradeWithHuman(bool trade);
    // XP2 declaration 0x208ebe0
    bool GetTradeWithHuman() const;
    // XP2 declaration 0x208ec00
    void ClearRequestedItems();
    // XP2 declaration 0x2063730
    bool IsItemExcluded(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype) const;
    // XP2 declaration 0x20637c0
    void ClearExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype);
    // XP2 declaration 0x2063900
    void SetExcludedItem(GameCore::PlayerTypes otherPlayer, uint itemType, uint itemSubtype);
    // XP2 declaration 0x2063960
    GameCore::AI::CityDisposition DisposeOfCapturedCity(const GameCore::City::Instance * capturedCity) const;
    // XP2 declaration 0x2063b50
    GameCore::AI::CityDisposition DisposeOfRebelledCity(const GameCore::City::Instance * rebelledCity) const;
    // XP2 declaration 0x2063d50
    static GameCore::AI::DiplomaticActions ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action);
    // XP2 declaration 0x2065eb0
    bool CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, ::Types::Vector<GameCore::AI::TradeItem, ::Types::LinearAlloc::Default<1, 0> > & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const;
    // XP2 declaration 0x2067ec0
    bool TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly);
    // XP2 declaration 0x2067fd0
    GameCore::Diplomacy::Deal::ProposalAction ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation);
    // XP2 declaration 0x20692e0
    GameCore::Diplomacy::Deal::ProposalAction ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2069740
    void ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult);
    // XP2 declaration 0x208ec30
    const ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > & GetInfluenceModifiers() const;
    // XP2 declaration 0x2063e00
    GameCore::AI::DiplomaticActions GetBestAction(const ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
    // XP2 declaration 0x2063f10
    GameCore::FixedPoint EvaluateDeal(const GameCore::Diplomacy::Deal::Instance & deal, eastl::vector<int, eastl::allocator> * invalidDealItems) const;
    // XP2 declaration 0x20641a0
    GameCore::FixedPoint EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance & item, bool isEmergency) const;
    // XP2 declaration 0x20642b0
    GameCore::FixedPoint EvaluateDealItemConst(const GameCore::Diplomacy::Deal::Item::Instance & item, int & dealValueItem, uint & dealSecondParam, bool isEmergency) const;
    // XP2 declaration 0x2064fb0
    GameCore::AI::TradeItemDesirability EvaluateDealItemDesirability(const GameCore::Diplomacy::Deal::Item::Instance & item) const;
    // XP2 declaration 0x205ef60
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2063bc0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    // XP2 declaration 0x20617f0
    virtual std::vector<std::pair<FixedPointT<8>, Localization::String>, std::allocator<std::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;
private:
    // XP2 declaration 0x205d390
    void InitArchive();
    // XP2 declaration 0x205c360
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2060b70
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20612d0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2060870
    void AnalyzeDiplomaticPartners();
    // XP2 declaration 0x2060e10
    void CalculateThreatAndTrust();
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
    void OnAlliance(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c);
    // XP2 declaration 0x2062330
    void OnAllianceEnded(const GameCore::Player::Instance * first, const GameCore::Player::Instance * second, uint c);
    // XP2 declaration 0x20623f0
    void OnChangedDiplomaticState(GameCore::PlayerTypes opponent, int oldState, int newState);
    // XP2 declaration 0x2062500
    void OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x2062510
    void OnEmergencyAllianceOffered(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    // XP2 declaration 0x2062670
    void OnEmergencyAllianceStarted(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    // XP2 declaration 0x2062a30
    void OnEmergencyAllianceEnded(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergencyType, int turn);
    // XP2 declaration 0x205fd60
    void AdjustAllianceCosts();
    // XP2 declaration 0x2065630
    GameCore::Diplomacy::Deal::ItemArray GetGoldToBalance(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, GameCore::Diplomacy::Deal::Instance & currentDeal, GameCore::FixedPoint goldNeeded, bool requireItem, bool isEmergency) const;
    // XP2 declaration 0x20602e0
    void LogDiplomaticScores();
    // XP2 declaration 0x20605d0
    void LogActionScores();
};

} // namespace GameCore::AI
