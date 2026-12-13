#pragma once

#include "c6/diplomacy.hpp"
#include "c6/found_city.hpp"
#include "c6/npc.hpp"
#include "c6/relics.hpp"

namespace c6 { struct CityCommandContext; }
namespace c6::builder { struct World; }
namespace c6::unit_pillage { struct World; }
namespace c6::unit_lifetime { struct Manager; }
namespace c6::eras { struct GameEras; }

namespace c6::city_transfer {

using Int = std::int32_t;
using Hash = std::uint32_t;
using found_city::Record;

inline constexpr Hash cultural = 0xd3fb88ac, rejected = 0x9368ee51;
inline constexpr Hash combat = 0xba0d34de, liberation = 0x1586d03c;

// Ownership changes snapshot coordinates and component identities before erasing the source.
struct DistrictEntry {
    PlotCoord location;
    Int type = -1;
    bool complete = false, pillaged = false;
    Int garrison = 0, outer = 0, cost = 0;
    NotificationTarget id;
    DistrictEntry();
    DistrictEntry(DistrictEntry&&) noexcept;
};

// The temporary copy has separate, initially empty yield vectors. It outlives
// the old city and does not retain references to its live slot manager.
struct BuildingEntry {
    CityBuildings buildings;
    std::vector<relics::GreatWorkBuilding> works;
    std::vector<relics::Extra> extra;
    std::vector<BuildingAdjustment> modifiers{}, adjustments{};

    BuildingEntry(const Record&, const relics::Buildings&);
};

struct ImprovementEntry {
    PlotCoord location;
    Int type = -1;
    NotificationTarget id;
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
    governors::Governors* governors = nullptr;
    std::vector<Int> banned_projects{};
    std::uint64_t archive_id = initialization::none;
    std::function<void(Hash, Int owner, Int value)> report{};
    std::function<void(CityBuildQueue&, Int kind, Int removed)> report_order{};
    void Reset(found_city::Player&, std::span<const BuildingDefinition>, const BuildingTraits&);
    bool initialized = false;
    using LockHandler = std::function<void(bool)>;
    using Disconnect = std::function<void()>;
    Disconnect unsubscribe{};
    static void Clear(found_city::Player&);
    void Initialize(initialization::Player&, found_city::Player&, std::span<const BuildingDefinition>,
                    const BuildingTraits&, const std::function<Disconnect(LockHandler)>& subscribe);
    void Uninitialize(found_city::Player&, std::span<const BuildingDefinition>, const BuildingTraits&,
                      const std::function<void(Record&)>& before_clear = {});
    static void OnGameStateLocked(found_city::Player&, bool locked);
    void SetCityUrbanDefenses(const found_city::Player&, Int value);
    void SetProjectProductionBanned(found_city::Player&, Int project, bool ban);
    [[nodiscard]] bool IsProjectProductionBanned(Int project) const;
    void SetDistrictProductionBanned(found_city::Player&, Int district, bool ban);
    bool JustRemoveDistrict(Record&, Int district);
    bool RemoveDistrict(Record&, Int district);
    void RemoveDistrict(Record&, DistrictWork*);
    void OnDistrictRemoved(Record&, DistrictWork*);
    void SetPopulationAfterConquest(Int percent);
    [[nodiscard]] Int CityPopulationAfterConquest(Int population, const Rules&) const;
};

struct Diplomacy {
    const diplomacy::PlayerDiplomacy* relations = nullptr;
    std::array<bool, 64> permanent{}, occupying{};
    bool no_penalties = false, enforce_borders = false;
    std::array<Int, 64> liberated{}, razed{};

    [[nodiscard]] bool CanEnforceBorders() const;
    void SetOccupyingOriginalCity(Int other, bool);
    void ChangeNumCitiesLiberated(Int other, Int delta);
    void ChangeNumCitiesRazed(Int other, Int delta);
    [[nodiscard]] Int GetNumCitiesLiberated(Int other) const;
    [[nodiscard]] Int GetNumCitiesRazed(Int other) const;

    [[nodiscard]] bool IsNoOccupationPenalties() const;
    [[nodiscard]] bool IsOccupyingOriginalCity(Int other) const;
    [[nodiscard]] Int DisposeOfRebelledCity(const ActivationCity&) const;

#if 0 // XP2 scaffold
// GameCore::AI::Diplomatic
public:
    // XP2 declaration 0x205d5a0
    Diplomacy();
    // XP2 declaration 0x205e370
    // XP2 declaration 0x205e600
    virtual ~Diplomacy();  // virtual slot 0
    // No separate body
    Diplomacy(const GameCore::AI::Diplomatic &);
    // No separate body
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
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWatch() const;  // virtual slot 9
    // XP2 declaration 0x206fa00
    virtual GameCore::FixedPoint GetMinimalForceStrengthToWorry() const;  // virtual slot 10
    // XP2 declaration 0x2062b50
    virtual const char * GetDiplomaticState(GameCore::PlayerTypes player) const;  // virtual slot 2
    // XP2 declaration 0x2062b70
    virtual int GetDiplomaticStateIndex(GameCore::PlayerTypes player) const;  // virtual slot 3
    // XP2 declaration 0x2062b90
    virtual void AdjustBaseDiplomacy(GameCore::PlayerTypes player, int amount);  // virtual slot 6
    // XP2 declaration 0x2062c10
    virtual void AdjustDiplomaticScore(GameCore::FixedPoint adjustment, GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes visibility);  // virtual slot 5
    // XP2 declaration 0x206fa20
    virtual int GetDiplomaticScore(GameCore::PlayerTypes player) const;  // virtual slot 11
    // XP2 declaration 0x206f9a0
    virtual int GetKnownDiplomaticScore(GameCore::PlayerTypes player, GameCore::DiplomaticVisibilityTypes vis) const;  // virtual slot 4
    // XP2 declaration 0x2112e60
    GameCore::AI::AllianceIndexType<GameCore::AI::DiplomaticPreference> & EditAlliancePreferences();
    // XP2 declaration 0x208eb70
    GameCore::AI::DiplomaticPreference GetAllianceDesirability(GameCore::AllianceTypes alliance) const;
    // XP2 declaration 0x2112ed0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDiplomaticPreferences();
    // XP2 declaration 0x206d9b0
    GameCore::AI::DiplomaticPreference GetActionDesirability(GameCore::AI::DiplomaticActions action) const;
    // XP2 declaration 0x2062ca0
    GameCore::PlayerTypes GetPlayerId() const;
    // No separate body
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
    virtual bool WantsToBefriend(GameCore::PlayerTypes player) const;  // virtual slot 7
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
    // XP2 declaration 0x2063d50
    static GameCore::AI::DiplomaticActions ConvertDealActionToDiplomaticAction(GameCore::Diplomacy::Deal::Item::ActionTypes action);
    // XP2 declaration 0x2065eb0
    bool CanBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1, 0> > & requestedItems, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly) const;
    // XP2 declaration 0x2067ec0
    bool TryBuildDeal(GameCore::Diplomacy::Deal::Instance & deal, GameCore::FixedPoint allowedDelta, GameCore::FixedPoint baseWorth, bool isEmergencyDeal, GameCore::PlayerTypes noChange, bool goldChangeOnly);
    // XP2 declaration 0x2067fd0
    GameCore::Diplomacy::Deal::ProposalAction ProcessDeal(GameCore::Diplomacy::Deal::ProposalAction eAction, const GameCore::Diplomacy::Deal::Instance & kDeal, bool bIsEvaluation);
    // XP2 declaration 0x20692e0
    GameCore::Diplomacy::Deal::ProposalAction ProcessAction(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2069740
    void ProcessActionResult(const GameCore::Diplomacy::Action::Instance & kAction, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::ProposalAction eResult);
    // XP2 declaration 0x208ec30
    const Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> > & GetInfluenceModifiers() const;
    // XP2 declaration 0x2063e00
    GameCore::AI::DiplomaticActions GetBestAction(const Types::Vector<GameCore::AI::DiplomaticActions, Types::LinearAlloc::Default<1, 0> > & choices, GameCore::PlayerTypes opponent, bool mustBeReady, bool mustBePrepped, GameCore::FixedPoint * bestScore) const;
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
    // No separate body
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x2063bc0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    // XP2 declaration 0x20617f0
    virtual std::__1::vector<std::__1::pair<FixedPointT<8>, Localization::String>, std::__1::allocator<std::__1::pair<FixedPointT<8>, Localization::String> > > GetDiplomaticModifiers(GameCore::PlayerTypes player) const;  // virtual slot 8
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
#endif // XP2 scaffold
};

struct State {
    ActivationCity activation{-1, -1};
    Int garrison_damage = 0, outer_damage = 0;
    bool destroying = false, transferring = false;
    std::optional<relics::Buildings> works{}; // Local slots when no production view is bound.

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
    std::function<void(Step, Record&, Int)> signal{};
    std::function<void(Hash type, const Record&, Int previous)> report{};
    std::function<void(Int player, Hash type, const Record&)> notify{};
    std::function<bool(Int player, PlotCoord)> revealed{};
    std::function<void(Int player)> update_blocking{};
    std::function<FreeCityTransfer(const Record&)> free_city{};
    std::function<bool(Int improvement, Int owner)> can_build{};
    std::function<bool(initialization::Occupant)> dominant{};
    std::function<void(WorkerCityID, Int reason)> placement{};
    std::function<bool(Int player, Int territory, Int reason, std::optional<PlotCoord>)> expel_territory{};
    std::function<void(Int player, Int reason, PlotCoord, bool)> expel_tile{};
    std::function<Hash(const initialization::StartingUnit&, std::span<const initialization::Occupant>)>
        friendly_count{};
    std::function<void(Hash event, WorkerCityID, PlotCoord)> removed{};
    std::function<void(NotificationTarget, PlotCoord)> displace{};
    std::function<void(const std::string&)> release_name{};
    std::function<void(Int player, Hash type, PlotCoord)> capital_notice{};
    std::function<void(Hash event, PlotCoord, Int palace)> palace_placed{};
    std::function<void(Hash event, WorkerCityID source, WorkerCityID destination, Int work, Int palace)>
        moved_work{};
    std::function<DistrictWork*(Record&, PlotCoord, Int type, bool complete, bool notify)> create_district{};
    std::function<void(Record&, DistrictWork&)> place_district{};
    std::function<void(Record&, Int plot)> enable_canal{};
    std::function<void(Record&, Int plot)> destroy_district{};
    std::function<void(Record&, Hash type, bool begin)> report_block{};
    // Save while the source exists, apply to the new record after conquest.
    std::function<std::function<void(Record&)>(const Record&)> save_properties{};
};

struct World {
    found_city::World& cities;
    eras::GameEras* eras = nullptr;
    FreeCitiesManager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    std::array<Diplomacy, 64> diplomacy{};
    std::array<std::map<Hash, State>, 64> states{};
    identity::Context pressure{};
    std::vector<identity::Player> loyalty{}, inactive{};
    std::vector<const identity::CulturalIdentity*> identities{};
    std::vector<religion::CityReligion*> alive{}, ever_alive{};
    std::array<CityRules, 64> city_rules{};
    unit_lifetime::Manager* lifetime = nullptr;
    bool world_builder = false;
    CityEndEffects* damage = nullptr;
    relics::Culture* culture = nullptr;
    builder::World* improvements = nullptr;
    unit_pillage::World* pillage = nullptr;
    std::set<Int> capture_removes_district{};
    std::map<Int, Int> base_district{}; // First resolved DistrictReplace row.

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    Record* Find(WorkerCityID) const;
    State& state(const Record&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, Record&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const Record&, bool raw) const;
    void SetOccupied(Record&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    relics::Buildings& GreatWorks(Record&);
    void MoveCapital(Int player, Record* destination);
    void FindandMovetoNewCapital(Int player, std::span<const relics::GreatWorkBuilding> saved = {},
                                std::vector<Int>* removed = nullptr);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(Record&, const std::vector<identity::Presence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    [[nodiscard]] bool CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const;
    [[nodiscard]] bool CanRaze(const Record&, Int player = -1) const;
    [[nodiscard]] std::span<const Int> GetAliveFreeCityIDs() const;
    bool ExpelForeignUnitsFromTerritory(Int player, Int reason) const;
    bool RemovePlotYields(found_city::Plot&);
    void Clear(WorkerCityID);
    void RemoveAllBuildings(Record&);
    void DestroyAll(Record&);
    void Remove(Record&);
    void CheckSeaDestination(const initialization::StartingUnit&, const Map::Plot&, PlotCoord&) const;
    void Destroy(Record* city, bool transferring = true);
    void DestroyCity(Record* city, bool transferring);
    void DestroyDistrict(district_placement::World&, DistrictWork*, bool transferring);
    bool DestroyCityAndMoveCapital(Record*, bool transferring);
    Record* Transfer(Record&, Int target, Hash type);
};

void TransferCityProperties(const plot_yield::PropertyMap& saved, Record& city);
[[nodiscard]] Int GetOriginalOwner(const Record&);
[[nodiscard]] bool IsOriginalCapital(const Record&);
[[nodiscard]] Int GetLiberator(const Record&);
void SetLiberator(Record&, Int player);
[[nodiscard]] Int GetOwnerBeforeOccupation(const Record&);
void SetOwnerBeforeOccupation(Record&, Int);
[[nodiscard]] Hash GetLastTransferType(const Record&);
void SetLastTransferType(Record&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const Record&);
void SetTurnCityFounded(Record&, Int turn);

// The registered XP1 Destroy handler supplies all five decisions in XP2.
struct Destroy {
    World& world;
    std::optional<Int> handler = 0; // Resolved type index of command 0x7b72d9ea.
    struct Request {
        Int type = -1;
        std::optional<Int> directive{};
    };
    [[nodiscard]] static bool BaseCanStart(const ActivationCity*, const Request&);
    void BaseStart(Record&, const Request&, const CityCommandContext* = nullptr) const;
    static void SetParameters(Int directive, Request&);
    bool MakeRequest(Int directive, Request&) const;
    [[nodiscard]] bool CanStart(const ActivationCity*, const Request&) const;
    [[nodiscard]] static bool UpdatesEndTurnBlockingState();
    void Start(Record&, const Request&, const CityCommandContext* = nullptr) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::Destroy
public:
    // XP2 declaration 0x281a550
    virtual ~Destroy();  // virtual slot 0
    // XP2 declaration 0x2819af0
    static void Register();
    // XP2 declaration 0x2819b20
    static GameCore::City::Commands::Destroy * Create();
    // XP2 declaration 0x2819b60
    Destroy();
    // XP2 declaration 0x281a580  stock game-access
    virtual c6::city_transfer::Destroy::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 8
    // XP2 declaration 0x281a590  stock game-access
    virtual const c6::city_transfer::Destroy::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 9
#endif // XP2 scaffold
};

struct Player {
    World& world;
    Int owner;
    [[nodiscard]] Record* EditCapitalCity();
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
    initialization::GrantPlayer& grants;
    PlayerTurnManager manager;
    ai_cities::CityManager* city_manager = nullptr;
    std::function<CityTurnInputs(Record&, ActivationCity&)> city_inputs{};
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
    void Send(movement::Event event) override;
private:
    mutable std::vector<Id> cities, units, formations;
};

} // namespace c6::city_transfer

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Commands::XP1::Destroy
namespace GameCore::City::Commands::XP1 {
class Destroy : public GameCore::City::Commands::Destroy {
public:
    // XP2 declaration 0x2820640
    virtual ~Destroy();  // virtual slot 0
    // XP2 declaration 0x281ff30
    static GameCore::City::Commands::XP1::Destroy * Create();
private:
    enum DirectiveTypes { LIBERATE_FOUNDER = 0, LIBERATE_PREVIOUS_OWNER = 1, KEEP = 2, RAZE = 3, REJECT = 4, HASH_LIBERATE_FOUNDER = 1686853129, HASH_LIBERATE_PREVIOUS_OWNER = 867017740, HASH_KEEP = 43670080, HASH_RAZE = -2012937988, HASH_REJECT = -1430102336, };
public:
    // XP2 declaration 0x281ffa0
    Destroy();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Manager
namespace GameCore::City {
class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28bc470
    static FAutoArchive * CreateCity(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc500
    static bool DestroyCity(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28bc600
    static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28ba220
    static uint GetNumOriginalAICities(bool neverHuman);
};
}
#endif // XP2 scaffold
