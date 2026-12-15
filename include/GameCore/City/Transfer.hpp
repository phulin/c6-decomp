#pragma once

#include "GameCore/AI/TradeItem.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/StateVector.hpp"
#include "GameCore/AI/ActionEvalVector.hpp"
#include "GameCore/Message/Handle.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include "Localization/String.hpp"
#include "FixedPointT.hpp"

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Turn.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include <set>
#include <vector>

namespace Simulation { struct FreeCityTransfer; }
namespace Simulation::DistrictConstruction { struct World; }
namespace GameCore::FreeCities { struct Manager; }
namespace GameCore::City { struct Placement; }
namespace Simulation::FoundCity { struct Player; }
namespace Simulation { struct PlayerBuildingProduction; struct BuildingDefinition; }
namespace Simulation::CityCommandRequests { struct Parameters; struct Destroy; }
namespace Simulation { struct CityCommandContext; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::UnitPillage { struct World; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Game { struct Eras; }

namespace Simulation::CityTransfer {

using Int = std::int32_t;
using Hash = std::uint32_t;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

// Ownership changes snapshot coordinates and component identities before erasing the source.
struct DistrictEntry {
    PlotCoord location;
    Int type = -1;
    bool complete = false, pillaged = false;
    Int garrison = 0, outer = 0, cost = 0;
    GameCore::Player::ComponentID id;
    DistrictEntry();
    DistrictEntry(DistrictEntry&&) noexcept;
};

// The temporary copy has separate, initially empty yield vectors. It outlives
// the old city and does not retain references to its live slot manager.
struct BuildingEntry {
    GameCore::City::Buildings buildings;
    std::vector<GameCore::City::GreatWorkBuilding> works;
    std::vector<Relics::Extra> extra;
    std::vector<BuildingAdjustment> modifiers{}, adjustments{};

    BuildingEntry(GameCore::City::Instance&, const Relics::Buildings&);
};

struct ImprovementEntry {
    PlotCoord location;
    Int type = -1;
    GameCore::Player::ComponentID id;
    bool pillaged = false;
    ImprovementEntry();
    ImprovementEntry(ImprovementEntry&&) noexcept;
    ImprovementEntry& operator=(ImprovementEntry&&) noexcept;
    static void MoveBackward(ImprovementEntry* first, ImprovementEntry* last, ImprovementEntry* end);
    static ImprovementEntry* UninitializedMove(ImprovementEntry* first, ImprovementEntry* last,
                                               ImprovementEntry* destination);
};

struct Rules {
    Int start = 100, by_culture = 100, liberated = 100;
    Int conquered = 50, original = 50, before_occupation = 50;
    bool occupied_forever = false, raze_any_city = false;
    Int captured_damage_percent = 50, center_hit_points = 200;
    float conquest_population_loss = 0.25f;
    Hash plot_unit_limit = 1;
};

struct CityRules {
    Int population_after_conquest = 0;
    PlayerBuildingProduction* buildings = nullptr;
    GameCore::Player::Governors* governors = nullptr;
    std::vector<Int> banned_projects{};
    std::uint64_t archive_id = Initialization::none;
    std::function<void(Hash, Int owner, Int value)> report{};
    std::function<void(GameCore::City::BuildQueue&, Int kind, Int removed)> report_order{};
    void Reset(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&);
    bool initialized = false;
    using LockHandler = std::function<void(bool)>;
    using Disconnect = std::function<void()>;
    Disconnect unsubscribe{};
    static void Clear(FoundCity::Player&);
    void Initialize(GameCore::Player::Instance&, FoundCity::Player&, std::span<const BuildingDefinition>,
                    const BuildingTraits&, const std::function<Disconnect(LockHandler)>& subscribe);
    void Uninitialize(FoundCity::Player&, std::span<const BuildingDefinition>, const BuildingTraits&,
                      const std::function<void(GameCore::City::Instance&)>& before_clear = {});
    static void OnGameStateLocked(FoundCity::Player&, bool locked);
    void SetCityUrbanDefenses(const FoundCity::Player&, Int value);
    void SetProjectProductionBanned(FoundCity::Player&, Int project, bool ban);
    [[nodiscard]] bool IsProjectProductionBanned(Int project) const;
    void SetDistrictProductionBanned(FoundCity::Player&, Int district, bool ban);
    bool JustRemoveDistrict(GameCore::City::Instance&, Int district);
    bool RemoveDistrict(GameCore::City::Instance&, Int district);
    void RemoveDistrict(GameCore::City::Instance&, DistrictWork*);
    void OnDistrictRemoved(GameCore::City::Instance&, DistrictWork*);
    void SetPopulationAfterConquest(Int percent);
    [[nodiscard]] Int CityPopulationAfterConquest(Int population, const Rules&) const;
};

}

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
    AllianceIndexType<DiplomaticPreference> m_favoredAlliances; // 0x6048
    FAutoVariable<int, Diplomatic> m_numMajorsMet; // 0x6068
    FAutoVariable<::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerThreats; // 0x6080
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerMajorThreats; // 0x60a8
    FAutoVariable<::Types::Vector<FixedPoint, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_playerTrusts; // 0x60d0
    FAutoVariable<::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>, Diplomatic> m_requestedItems; // 0x60f8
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
    std::array<Simulation::CityTransfer::Int, 64> liberated{}, razed{};

    [[nodiscard]] bool CanEnforceBorders() const;
    void SetOccupyingOriginalCity(Simulation::CityTransfer::Int other, bool);
    void ChangeNumCitiesLiberated(Simulation::CityTransfer::Int other, Simulation::CityTransfer::Int delta);
    void ChangeNumCitiesRazed(Simulation::CityTransfer::Int other, Simulation::CityTransfer::Int delta);
    [[nodiscard]] Simulation::CityTransfer::Int GetNumCitiesLiberated(Simulation::CityTransfer::Int other) const;
    [[nodiscard]] Simulation::CityTransfer::Int GetNumCitiesRazed(Simulation::CityTransfer::Int other) const;

    void SetNoOccupationPenalties(bool value);
    [[nodiscard]] bool IsNoOccupationPenalties() const;
    [[nodiscard]] bool IsOccupyingOriginalCity(Simulation::CityTransfer::Int other) const;
    [[nodiscard]] Simulation::CityTransfer::Int DisposeOfRebelledCity(const Simulation::ActivationCity&) const;

public:
    bool HasAnalyzedDiplomaticRelations() const;
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x205d390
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
    // XP2 declaration 0x20632e0
    bool GetPartnerActionClosed(GameCore::PlayerTypes opponent, GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2063310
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
    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> excluded_items{};
    void SetExcludedItem(Simulation::CityTransfer::Int other, Simulation::CityTransfer::Hash type, Simulation::CityTransfer::Hash subtype);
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
    // XP2 declaration 0x206e300
    const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x206f310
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
    // XP2 declaration 0x2c70430
    void TrackTradedFavor(int favorAmt);
};

} // namespace GameCore::AI

namespace Simulation::CityTransfer {

struct State {
    ActivationCity activation{-1, -1};
    Int garrison_damage = 0, outer_damage = 0;
    bool destroying = false, transferring = false;
    std::optional<Relics::Buildings> works{}; // Local slots when no production view is bound.

    [[nodiscard]] bool IsTransferring() const;
};

enum class Step {
    losing, transferring, remove_governor, destroying, plot_yields, valid_domains,
    building, expel, spies, city_ai, monopolies, properties, rebelled, kept, command,
    occupied, last_occupied, liberated, razed, displace_spies, remove_parks
};

struct Effects {
    // Synchronous subscribers. The integer is the player, plot or definition
    // index for this step. No callback may invalidate the city.
    std::function<void(Step, GameCore::City::Instance&, Int)> signal{};
    std::function<void(Hash type, const GameCore::City::Instance&, Int previous)> report{};
    std::function<void(Int player, Hash type, const GameCore::City::Instance&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const GameCore::City::Instance&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(GameCore::Player::ComponentID)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
    std::function<bool(Int player, Int territory, Int reason, std::optional<PlotCoord>)> expel_territory{};
    std::function<void(Int player, Int reason, PlotCoord, bool)> expel_tile{};
    std::function<Hash(const GameCore::Unit::Instance&, std::span<const GameCore::Player::ComponentID>)>
        friendly_count{};
    std::function<void(Hash event, WorkerCityID, PlotCoord)> removed{};
    std::function<void(GameCore::Player::ComponentID, PlotCoord)> displace{};
    std::function<void(const std::string&)> release_name{};
    std::function<void(Int player, Hash type, PlotCoord)> capital_notice{};
    std::function<void(Hash event, PlotCoord, Int palace)> palace_placed{};
    std::function<void(Hash event, WorkerCityID source, WorkerCityID destination, Int work, Int palace)>
        moved_work{};
    std::function<DistrictWork*(GameCore::City::Instance&, PlotCoord, Int type, bool complete, bool notify)> create_district{};
    std::function<void(GameCore::City::Instance&, DistrictWork&)> place_district{};
    std::function<void(GameCore::City::Instance&, Int plot)> enable_canal{};
    std::function<void(GameCore::City::Instance&, Int plot)> destroy_district{};
    std::function<void(GameCore::City::Instance&, Hash type, bool begin)> report_block{};
    // Save while the source exists, apply to the new record after conquest.
    std::function<std::function<void(GameCore::City::Instance&)>(const GameCore::City::Instance&)> save_properties{};
};

struct World {
    GameCore::City::Placement& cities;
    GameCore::Game::Eras* eras = nullptr;
    GameCore::FreeCities::Manager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    // Each AI embeds 64 opponent slots. Keep the game-owned array off the stack.
    std::vector<GameCore::AI::Diplomatic> diplomacy{64};
    std::array<std::map<Hash, State>, 64> states{};
    Identity::Context pressure{};
    std::vector<GameCore::Player::CulturalIdentity> loyalty{}, inactive{};
    std::vector<const GameCore::City::CulturalIdentity*> identities{};
    std::vector<GameCore::City::Religion*> alive{}, ever_alive{};
    std::array<CityRules, 64> city_rules{};
    GameCore::Unit::Manager* lifetime = nullptr;
    bool world_builder = false;
    CityEndEffects* damage = nullptr;
    Relics::Culture* culture = nullptr;
    GameCore::Map::Improvement::Builder* improvements = nullptr;
    UnitPillage::World* pillage = nullptr;
    std::set<Int> capture_removes_district{};
    std::map<Int, Int> base_district{}; // First resolved DistrictReplace row.

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    GameCore::City::Instance* Find(WorkerCityID) const;
    State& state(const GameCore::City::Instance&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, GameCore::City::Instance&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const GameCore::City::Instance&, bool raw) const;
    void SetOccupied(GameCore::City::Instance&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    Relics::Buildings& GreatWorks(GameCore::City::Instance&);
    void MoveCapital(Int player, GameCore::City::Instance* destination);
    void FindandMovetoNewCapital(Int player, std::span<const GameCore::City::GreatWorkBuilding> saved = {},
                                std::vector<Int>* removed = nullptr);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(GameCore::City::Instance&, const std::vector<GameCore::City::PlayerIdentityPresence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    [[nodiscard]] bool CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const;
    [[nodiscard]] bool CanRaze(const GameCore::City::Instance&, Int player = -1) const;
    [[nodiscard]] std::span<const Int> GetAliveFreeCityIDs() const;
    bool ExpelForeignUnitsFromTerritory(Int player, Int reason) const;
    bool RemovePlotYields(GameCore::Map::Plot::CityAttributes&);
    void Clear(WorkerCityID);
    void RemoveAllBuildings(GameCore::City::Instance&);
    void DestroyAll(GameCore::City::Instance&);
    void Remove(GameCore::City::Instance&);
    void CheckSeaDestination(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&, PlotCoord&) const;
    void Destroy(GameCore::City::Instance* city, bool transferring = true);
    void DestroyCity(GameCore::City::Instance* city, bool transferring);
    void DestroyDistrict(DistrictConstruction::World&, DistrictWork*, bool transferring);
    bool DestroyCityAndMoveCapital(GameCore::City::Instance*, bool transferring);
    GameCore::City::Instance* Transfer(GameCore::City::Instance&, Int target, Hash type);
};

void TransferCityProperties(const PlotYield::PropertyMap& saved, GameCore::City::Instance& city);
[[nodiscard]] Int GetOriginalOwner(const GameCore::City::Instance&);
[[nodiscard]] bool IsOriginalCapital(const GameCore::City::Instance&);
[[nodiscard]] Int GetLiberator(const GameCore::City::Instance&);
void SetLiberator(GameCore::City::Instance&, Int player);
[[nodiscard]] Int GetOwnerBeforeOccupation(const GameCore::City::Instance&);
void SetOwnerBeforeOccupation(GameCore::City::Instance&, Int);
[[nodiscard]] Hash GetLastTransferType(const GameCore::City::Instance&);
void SetLastTransferType(GameCore::City::Instance&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const GameCore::City::Instance&);
void SetTurnCityFounded(GameCore::City::Instance&, Int turn);

// The registered XP1 Destroy handler supplies all five decisions in XP2.
struct Destroy {
    static const CityCommandRequests::Destroy* GetParameters(const CityCommandRequests::Parameters*);
    static CityCommandRequests::Destroy* EditParameters(CityCommandRequests::Parameters*);
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    [[nodiscard]] static bool BaseCanStart(const ActivationCity*, const Request&);
    void BaseStart(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
    static void SetParameters(Int directive, Request&);
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(GameCore::City::Instance&, const Request&, const CityCommandContext* = nullptr) const;
};

struct Player {
    World& world;
    Int owner;
    [[nodiscard]] GameCore::City::Instance* EditCapitalCity();
    [[nodiscard]] Hash GetNextCapturedCityID() const;
    [[nodiscard]] Hash GetNextRebelledCityID() const;
    [[nodiscard]] Int GetNumCapturedCityStates() const;
    [[nodiscard]] Int GetNumOriginalCities() const;
    void TransferCityByCulturalIdentity(Hash id, Int target);
};

// Local binding for an initialized player's cities, units and formations.
// The game owns the objects. Activation borrows the current IDs at each visit.
struct Roster final : ActivationEffects {
    Player& player;
    Initialization::GrantPlayer& grants;
    GameCore::Player::TurnManager manager;
    GameCore::AI::CityManager* city_manager = nullptr;
    std::function<CityTurnInputs(GameCore::City::Instance&, ActivationCity&)> city_inputs{};
    std::function<void(ActivationStep)> run{};
    std::function<void(bool)> score{}, ai{};
    std::function<void(Id)> unit_start{}, promote{}, processed{};
    std::function<void(Id, Int)> attacks{};

    explicit Roster(Player& owner);
    ~Roster() override;
    Roster(const Roster&) = delete;
    Roster& operator=(const Roster&) = delete;
    void Run(ActivationStep step) override;
    void CalculateScore(bool value) override;
    void ActivateAIControl(bool first) override;
    std::span<const Id> CityOrder() const override;
    ActivationCity* FindCity(Id key) override;
    void ActivateCity(Id key) override;
    void TransferCityByCulturalIdentity(Id key, Int target) override;
    std::span<const Id> UnitOrder() const override;
    void TurnStartCheck(Id key) override;
    void CheckPromoteNotification(Id key) override;
    bool& ProcessedTurn(Id key) override;
    void ReportAttacksRemaining(Id key, Int value) override;
    void ReportProcessedTurn(Id key) override;
    std::span<const Id> FormationOrder() const override;
    void Send(Simulation::Movement::Event event) override;
private:
    mutable std::vector<Id> cities, units, formations;
};

} // namespace Simulation::CityTransfer
