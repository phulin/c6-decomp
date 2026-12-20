#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include <vector>

namespace GameCore::Diplomacy::Deal { struct Instance; }
namespace GameCore::Diplomacy::Deal::Item { struct Instance; }
namespace Simulation::Combat { struct ProposedCombat; struct MeleeUnit; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Player { struct Stats; }

namespace Simulation::Emergency {

using Congress::Int;
using Congress::Hash;
using Instance = GameCore::Emergency::Instance;
using City = GameCore::City::Instance;

struct Reward {
    bool success;
    std::string modifier;
};

struct Definition {
    Int duration = 0, lockout = 0;
    Hash trigger = 0, goal_trigger = 0;
    std::optional<bool> hostile{}; // Absent for a missing XP2 row.
    bool no_congress = false;
    bool peace = false, war = false, end_friendship = false;
    bool open_borders = false, shared_visibility = false;
    std::vector<std::string> buffs{};
    std::vector<Reward> rewards{};
    std::string target_requirements{}, member_requirements{};
    Hash hash = UINT32_MAX;
};

enum class Relation { peace, end_friendship, end_alliance, war, borders, visibility };
enum class Signal { started, ended, rejected, member_lost };
inline constexpr Hash start_event = 0x5a1081ff, member_end = 0x697de853,
                      target_end = 0xe0e14d36, update_event = 0x219c09b6;

}

namespace GameCore::Emergency {

struct EmergencySignal {
    GameCore::PlayerTypes target;
    GameCore::EmergencyTypes type;
    int start;
    GameCore::PlayerTypes player;
    GameCore::Events::EventTypes event;
    EmergencySignal(Simulation::Emergency::Int player, const Simulation::Emergency::Instance&, Simulation::Emergency::Hash event);

public:
    // XP2 declaration 0x293a520
    EmergencySignal();
};

} // namespace GameCore::Emergency

namespace Simulation::Emergency {

struct Modifier {
    Hash id;
    std::string name;
};

struct Effects {
    // Attach requests use the native true flag. The modifier system owns
    // the resulting instances and supplies the snapshot used for removal.
    std::function<void(const Instance&, const std::string&, bool)> attach{};
    std::function<std::vector<Modifier>(const Instance&)> owned{};
    std::function<void(Hash id)> clear{};
    std::function<void(Relation, Int from, Int to, bool enable)> relation{};
    std::function<void(Signal, const Instance&)> dispatch{};
    std::function<void(Int player, Hash kind, const Instance&, Int reason)> notify{};
    std::function<void(Hash kind, Int target, Int type, Int start)> report{};
    std::function<bool(const Instance&, Int player, const std::string&)> requirements{};
};

struct UnitView {
    const Simulation::Movement::Unit& unit;
    const SkipTurn::Operations& operations;
};

struct ScoreSource {
    Int type, amount; // Resolved emergency collection index and score amount.
    std::optional<Int> source{}; // Resolved building or district index.
    std::vector<Int> replacements{};
};

struct ScoreRule {
    ScoreSource score;
    bool military = false, religious_units = false, gold = false;
    bool killed = false, city_attack = false, religion_attack = false;
    bool favor = false, co2 = false;
    std::optional<Hash> project{}, great_person{};
    std::optional<ScoreSource> building{}, district{};
    bool religious = false, war = false, bad_co2 = false, sacrifice = false;
};

struct CombatResult {
    const Combat::ProposedCombat& participants;
    Hash versus;
    bool city_center = false;
};

struct Events {
    Requirements::Signal<Int, const City*> occupied, liberated, captured;
    Requirements::Signal<const City*, bool> built;
    Requirements::Signal<const City*, Int, Int> converted;
    Requirements::Signal<Int, Int> spying;
    Requirements::Signal<const GameCore::Player::Instance*, const PlotCoord&, GameCore::WMDTypes> nuclear;
    Requirements::Signal<Int> destroyed, player_turn;
    Requirements::Signal<Int, Int, Hash, bool> declaration;
    Requirements::Signal<Hash, Int, Hash, Hash, Hash> damage;
    Requirements::Signal<> congress;
    Requirements::Signal<Hash> turn;
    Requirements::Signal<const City&, std::optional<Hash>> project;
    Requirements::Signal<Int, Int, const GameCore::Diplomacy::Deal::Instance&> gift;
    Requirements::Signal<Int, Int, const GameCore::Diplomacy::Deal::Item::Instance&> reneged;
    Requirements::Signal<const CombatResult&> combat;
    Requirements::Signal<Int, std::optional<Hash>, Int, Int> points;
    Requirements::Signal<const Combat::MeleeUnit&> sacrificed;
    Requirements::Signal<Int, Int, Int> offered, started, ended;
    const Initialization::Initializer* game = nullptr; // Live roster and map for city selection.
};

}

namespace GameCore::Emergency {

struct Manager final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent(GameCore::Diplomacy::Manager& diplomacy);
    static Manager* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Game::IInstance*) override;
    void DoTurn() override;
    ~Manager() override;

    GameCore::Congress::Manager* congress = nullptr;
    GameCore::Congress::Manager& Session() const;
    GameCore::Diplomacy::Manager& diplomacy;
    bool enabled = true;
    Simulation::Eras::Speed speed{};
    std::map<Simulation::Emergency::Int, Simulation::Emergency::Definition> definitions{};
    std::map<Simulation::Emergency::Int, GameCore::Player::Diplomacy*> relations{};
    std::set<std::pair<Simulation::Emergency::Int, Simulation::Emergency::Int>> friendships{};
    std::map<Simulation::Emergency::Int, GameCore::Player::Stats*> stats{};
    std::map<Simulation::Emergency::Int, const Simulation::Score::Player*> scores{};
    std::map<Simulation::Emergency::Int, Simulation::Emergency::Int> teams{};
    std::function<const GameCore::City::Instance*(Simulation::Emergency::Hash plot)> city_at{};
    std::function<std::optional<Simulation::Emergency::Hash>(Simulation::Emergency::Int player)> capital_plot{};
    std::function<Simulation::Emergency::Int(Simulation::Emergency::Int player)> religion_created{};
    std::set<Simulation::Emergency::Int> minors{};
    std::function<const Simulation::Emergency::City*(Simulation::Emergency::Int player)> holy_city{};
    std::function<std::string(Simulation::Emergency::Int player)> player_name{}, religion_name{};
    const GameCore::Game::DiplomaticRelations* diplomatic_relations = nullptr;
    Simulation::Emergency::Int aid_damage_min = 4;
    std::optional<Simulation::Emergency::Int> military_aid_min{};
    std::list<EmergencySignal> signals{};
    Simulation::Emergency::Effects effects{};
    Simulation::Emergency::Events* events = nullptr;
    // Subscriptions borrow the loaded rules and the event source until disconnected.
    std::list<Simulation::Emergency::ScoreRule> score_rules{};
    std::map<Simulation::Emergency::Int, std::vector<Simulation::Emergency::UnitView>> units{};
    std::function<std::optional<Simulation::Emergency::Int>(Simulation::PlotCoord)> plot_owner{};
    std::function<const Simulation::Emergency::City*(Simulation::PlotCoord)> owning_city{};
    std::function<Simulation::Emergency::Int()> worst_last_turn{};
    std::function<void(Simulation::Emergency::Hash, Simulation::Emergency::Int, Simulation::Emergency::Int)> project_report{};
    std::vector<Simulation::Requirements::Unsubscribe> triggers{}, score_handles{};
    Simulation::Requirements::Unsubscribe destroyed{}, player_turn{};

    // Keep both referenced managers at stable addresses throughout the binding.
    Manager(GameCore::Congress::Manager&, GameCore::Diplomacy::Manager&);
    explicit Manager(GameCore::Diplomacy::Manager&);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    // Initialize a supplied emergency in insertion order, including duration
    // and hostility for the existing Congress ballot implementation.
    static const Manager* Get(const Simulation::Components::Game&);
    [[nodiscard]] Simulation::Components::Game* EditParent();
    [[nodiscard]] const Simulation::Emergency::Definition* At(Simulation::Emergency::Hash index) const;
    [[nodiscard]] const Simulation::Emergency::Definition* Find(Simulation::Emergency::Hash hash_or_index) const;
    [[nodiscard]] Simulation::Emergency::Hash size() const;
    [[nodiscard]] Simulation::Emergency::Hash GetCount() const;
    [[nodiscard]] Simulation::Emergency::Int FindEmergencyIndex(Simulation::Emergency::Hash value) const;
    void ConfigureInstance(Instance&) const;
    Simulation::Emergency::Instance& add(Simulation::Emergency::Int target, Simulation::Emergency::Int type);
    void StartEmergency(Simulation::Emergency::Int target, Simulation::Emergency::Int type, Simulation::Emergency::Int turn, const std::function<void(Simulation::Emergency::Instance&)>& setup);
    void ExpandEmergencyInvitees(Simulation::Emergency::Instance*);
    void PrepareEmergencyForCongress(Simulation::Emergency::Int target, Simulation::Emergency::Int type);
    void RejectEmergency(Simulation::Emergency::Int player, Simulation::Emergency::Int target, Simulation::Emergency::Int type);
    void PlayerGlancedAtEmergency(Simulation::Emergency::Int player, Simulation::Emergency::Instance*);
    [[nodiscard]] bool GetNextEmergencyThatNeedsPlayerAttention(Simulation::Emergency::Int player, Simulation::Emergency::Int& target, Simulation::Emergency::Int& type) const;
    void DoTurn(Simulation::Emergency::Int turn);
    [[nodiscard]] Simulation::Emergency::Int ConfirmEmergency(const Simulation::Emergency::Instance*, bool check_goal) const;
    void FillEmergency(Simulation::Emergency::Instance*);
    void ApplyEmergency(Simulation::Emergency::Instance*);
    void RemoveEmergency(Simulation::Emergency::Instance*, bool success, Simulation::Emergency::Int turn);
    void ApplyBuffs(Simulation::Emergency::Instance*);
    void RemoveBuffs(Simulation::Emergency::Instance*);
    void ApplyRewards(Simulation::Emergency::Instance*, bool success);
    void ApplyPeace(Simulation::Emergency::Instance*);
    void ApplyWar(Simulation::Emergency::Instance*);
    void ApplyNotDeclaredFriends(Simulation::Emergency::Instance*);
    void ApplyOpenBorders(Simulation::Emergency::Instance*);
    void RemoveOpenBorders(Simulation::Emergency::Instance*);
    void ApplySharedVis(Simulation::Emergency::Instance*);
    void RemoveSharedVis(Simulation::Emergency::Instance*);
    void TargetNeedsToLookAtEmergency(Simulation::Emergency::Instance*);
    void MembersNeedToLookAtEmergency(Simulation::Emergency::Instance*);
    void OnPlayerTurnStarted(Simulation::Emergency::Int player);
    void OnPlayerDestroyed(Simulation::Emergency::Int player);
    void ApplyFunctionToMatchingEmergencies(Simulation::Emergency::Int type, const std::function<void(Simulation::Emergency::Instance&)>&);
    void CheckMilitaryAllianceStart(Simulation::Emergency::Int previous, Simulation::Emergency::Int owner, const Simulation::Emergency::City* city, Simulation::Emergency::Int type);
    void SetMilitaryData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city);
    void CheckSettlementAllianceStart(const Simulation::Emergency::City* city, bool, Simulation::Emergency::Int type);
    void SetSettlementData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city);
    void CheckCityStateStart(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type);
    void SetCityStateData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city);
    void CheckReligiousStart(const Simulation::Emergency::City* city, Simulation::Emergency::Int, Simulation::Emergency::Int next, Simulation::Emergency::Int type);
    void SetReligiousData(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city);
    void CheckSpyingStart(Simulation::Emergency::Int spy, Simulation::Emergency::Int victim, Simulation::Emergency::Int type);
    void SetSpyingData(Simulation::Emergency::Instance& e);
    void CheckBackstabStart(Simulation::Emergency::Int attacker, Simulation::Emergency::Int victim, Simulation::Emergency::Int type, Simulation::Emergency::Hash war);
    void SetBackstabData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int victim);
    void CheckAidRequestStart(Simulation::Emergency::Int player, Simulation::Emergency::Hash first, Simulation::Emergency::Hash second, Simulation::Emergency::Hash third, Simulation::Emergency::Int type);
    void SetAidData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int player);
    void CheckMilitaryAidStart(Simulation::Emergency::Int attacker, Simulation::Emergency::Int victim, Simulation::Emergency::Int type, Simulation::Emergency::Hash);
    void SetMilitaryAidData(Simulation::Emergency::Instance& e, Simulation::Emergency::Int victim);
    void CheckInjectionStart(Simulation::Emergency::Int type);
    void SetInjectionData(Simulation::Emergency::Instance& e);
    void CheckMilitaryAllianceGoal(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type);
    void MarkMilitaryGoal(Simulation::Emergency::Instance& e, Simulation::Emergency::Int previous, const Simulation::Emergency::City& city);
    void CheckCityStateGoal(const Simulation::Emergency::City* city, Simulation::Emergency::Int type);
    void MarkCityStateGoal(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city);
    void CheckReligiousGoal(const Simulation::Emergency::City* city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next, Simulation::Emergency::Int type);
    void MarkReligiousGoal(Simulation::Emergency::Instance& e, const Simulation::Emergency::City& city, Simulation::Emergency::Int previous, Simulation::Emergency::Int next);
    void Initialize(Simulation::Emergency::Events* parent);
    void OnOccupation(Simulation::Emergency::Int previous, const Simulation::Emergency::City& city, Simulation::Emergency::Int type);
    void OnDamage(Simulation::Emergency::Int player, Simulation::Emergency::Hash a, Simulation::Emergency::Hash b, Simulation::Emergency::Hash c, Simulation::Emergency::Int type);
    void OnOccupationGoal(Simulation::Emergency::Int previous, const Simulation::Emergency::City* city, Simulation::Emergency::Int type);
    void OnTurnStarted(Simulation::Emergency::Int player);
    void Uninitialize() override;
    void Reset();
    void DetachScoreListeners();
    void ScoreOnProjectComplete(const Simulation::Emergency::City& city, std::optional<Simulation::Emergency::Hash> project, const Simulation::Emergency::ScoreRule& rule);
    void ScoreOnAttackedEnemyCity(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnKilledEnemy(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnReligionAttack(const Simulation::Emergency::CombatResult& result, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnReligionInEnemyTerritory(const Simulation::Emergency::ScoreSource& source);
    void ScoreOnGoldPerTurn(Simulation::Emergency::Int from, Simulation::Emergency::Int to, const GameCore::Diplomacy::Deal::Instance& deal, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnGoldPerTurnReneged(Simulation::Emergency::Int from, Simulation::Emergency::Int to, const GameCore::Diplomacy::Deal::Item::Instance& item, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnGoldFromDeal(Simulation::Emergency::Int, Simulation::Emergency::Int, const GameCore::Diplomacy::Deal::Instance& deal, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnAtWarPerTurn(const Simulation::Emergency::ScoreSource& source);
    void ScoreOnSacrificedUnit(const Simulation::Combat::MeleeUnit& unit, const Simulation::Emergency::ScoreSource& source);
    void ScoreOnGreatPersonPoints(Simulation::Emergency::Int player, std::optional<Simulation::Emergency::Hash> kind, Simulation::Emergency::Int amount, const Simulation::Emergency::ScoreRule& rule);
    void AttachScoreListeners();
    void OnMilitaryTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash);
    void OnBuildingTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash);
    void OnDistrictTurn(const Simulation::Emergency::ScoreSource& source, Simulation::Emergency::Hash);
    void CheckNewReligiousGoal(Simulation::Emergency::Int type, Simulation::Emergency::Hash event_turn, Simulation::Emergency::Int current_turn);
    void CheckReligiousProgress(Simulation::Emergency::Instance&, Simulation::Emergency::Hash event_turn, Simulation::Emergency::Int current_turn);
    void ChangePlayerScore(Simulation::Emergency::Int player, Simulation::Emergency::Int target, Simulation::Emergency::Int type, Simulation::Emergency::Int amount);
    void ChangePlayerScore(Simulation::Emergency::Int player, Simulation::Emergency::Int type, Simulation::Emergency::Int amount);
    void ScoreOnMilitaryInEnemyTerritory(const Simulation::Emergency::ScoreSource&,
        const std::map<Simulation::Emergency::Int, std::vector<Simulation::Emergency::UnitView>>& units,
        const std::function<std::optional<Simulation::Emergency::Int>(Simulation::PlotCoord)>& plot_owner);
    void ScoreOnFavorPerTurn(const Simulation::Emergency::ScoreSource&);
    void ScoreOnCO2PerTurn(const Simulation::Emergency::ScoreSource&, Simulation::Emergency::Int worst_last_turn);
    void ScoreOnBadCO2PerTurn(const Simulation::Emergency::ScoreSource&);
    void ScoreFromBuilding(const Simulation::Emergency::ScoreSource&);
    void ScoreFromDistrict(const Simulation::Emergency::ScoreSource&);

    [[nodiscard]] const Simulation::Components::Game* GetParent() const;
    void CheckNuclearStart(const GameCore::Player::Instance*, const Simulation::PlotCoord&, Simulation::Emergency::Int type);
    static void SetNuclearData(Simulation::Emergency::Instance&);
    static bool LowerLoyalty(const Simulation::Emergency::City*, const Simulation::Emergency::City*);
    void GetLowestLoyaltyCities(std::vector<Simulation::Emergency::Hash>& sortedCities, Simulation::Emergency::Hash numCities, GameCore::PlayerTypes player) const;
};

} // namespace GameCore::Emergency
