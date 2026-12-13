#pragma once

#include "c6/congress.hpp"
#include "c6/diplomacy.hpp"
#include "c6/eras.hpp"
#include "c6/skip_turn.hpp"
#include "c6/requirements.hpp"

namespace c6::deals { struct Instance; struct Item; }
namespace c6::combat { struct ProposedCombat; struct MeleeUnit; }

namespace c6::found_city { struct Record; }
namespace c6::stats { struct Stats; }

namespace c6::emergency {

using congress::Int;
using congress::Hash;
using Instance = congress::Emergency;
using City = found_city::Record;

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

struct EmergencySignal {
    Int target, type, start, player;
    Hash event;
    EmergencySignal(Int player, const Instance&, Hash event);

#if 0 // XP2 scaffold
// GameCore::Emergency::EmergencySignal
public:
    // XP2 declaration 0x293a520
    EmergencySignal();
#endif // XP2 scaffold
};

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
    const movement::Unit& unit;
    const skip_turn::Operations& operations;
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
    const combat::ProposedCombat& participants;
    Hash versus;
    bool city_center = false;
};

struct Events {
    requirements::Signal<Int, const City*> occupied, liberated, captured;
    requirements::Signal<const City*, bool> built;
    requirements::Signal<const City*, Int, Int> converted;
    requirements::Signal<Int, Int> spying;
    requirements::Signal<Int> external_start, destroyed, player_turn;
    requirements::Signal<Int, Int, Hash, bool> declaration;
    requirements::Signal<Hash, Int, Hash, Hash, Hash> damage;
    requirements::Signal<> congress;
    requirements::Signal<Hash> turn;
    requirements::Signal<const City&, std::optional<Hash>> project;
    requirements::Signal<Int, Int, const deals::Instance&> gift;
    requirements::Signal<Int, Int, const deals::Item&> reneged;
    requirements::Signal<const CombatResult&> combat;
    requirements::Signal<Int, std::optional<Hash>, Int, Int> points;
    requirements::Signal<const combat::MeleeUnit&> sacrificed;
    requirements::Signal<Int, Int, Int> started, ended;
};

struct Manager {
    congress::Manager& congress;
    diplomacy::Manager& diplomacy;
    bool enabled = true;
    eras::Speed speed{};
    std::map<Int, Definition> definitions{};
    std::map<Int, diplomacy::PlayerDiplomacy*> relations{};
    std::set<std::pair<Int, Int>> friendships{};
    std::map<Int, stats::Stats*> stats{};
    std::map<Int, const score::Player*> scores{};
    std::map<Int, Int> teams{};
    std::function<const found_city::Record*(Hash plot)> city_at{};
    std::function<std::optional<Hash>(Int player)> capital_plot{};
    std::function<Int(Int player)> religion_created{};
    std::set<Int> minors{};
    std::function<const City*(Int player)> holy_city{};
    std::function<std::string(Int player)> player_name{}, religion_name{};
    const diplomacy::DiplomaticRelations* diplomatic_relations = nullptr;
    Int aid_damage_min = 4;
    std::optional<Int> military_aid_min{};
    std::list<EmergencySignal> signals{};
    Effects effects{};
    Events* events = nullptr;
    // Subscriptions borrow the loaded rules and the event source until disconnected.
    std::list<ScoreRule> score_rules{};
    std::map<Int, std::vector<UnitView>> units{};
    std::function<std::optional<Int>(PlotCoord)> plot_owner{};
    std::function<const City*(PlotCoord)> owning_city{};
    std::function<Int()> worst_last_turn{};
    std::function<void(Hash, Int, Int)> project_report{};
    std::function<void(Int player, Int type)> external_start{};
    std::vector<requirements::Unsubscribe> triggers{}, score_handles{};
    requirements::Unsubscribe destroyed{}, player_turn{};

    // Keep both referenced managers at stable addresses throughout the binding.
    Manager(congress::Manager&, diplomacy::Manager&);
    ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;

    // Initialize a supplied emergency in insertion order, including duration
    // and hostility for the existing Congress ballot implementation.
    [[nodiscard]] Int FindEmergencyIndex(Hash value) const;
    Instance& add(Int target, Int type);
    void StartEmergency(Int target, Int type, Int turn, const std::function<void(Instance&)>& setup);
    void ExpandEmergencyInvitees(Instance*);
    void PrepareEmergencyForCongress(Int target, Int type);
    void RejectEmergency(Int player, Int target, Int type);
    void PlayerGlancedAtEmergency(Int player, Instance*);
    [[nodiscard]] bool GetNextEmergencyThatNeedsPlayerAttention(Int player, Int& target, Int& type) const;
    void DoTurn(Int turn);
    [[nodiscard]] Int ConfirmEmergency(const Instance*, bool check_goal) const;
    void FillEmergency(Instance*);
    void ApplyEmergency(Instance*);
    void RemoveEmergency(Instance*, bool success, Int turn);
    void ApplyBuffs(Instance*);
    void RemoveBuffs(Instance*);
    void ApplyRewards(Instance*, bool success);
    void ApplyPeace(Instance*);
    void ApplyWar(Instance*);
    void ApplyNotDeclaredFriends(Instance*);
    void ApplyOpenBorders(Instance*);
    void RemoveOpenBorders(Instance*);
    void ApplySharedVis(Instance*);
    void RemoveSharedVis(Instance*);
    void TargetNeedsToLookAtEmergency(Instance*);
    void MembersNeedToLookAtEmergency(Instance*);
    void OnPlayerTurnStarted(Int player);
    void OnPlayerDestroyed(Int player);
    void ApplyFunctionToMatchingEmergencies(Int type, const std::function<void(Instance&)>&);
    void CheckMilitaryAllianceStart(Int previous, Int owner, const City* city, Int type);
    void SetMilitaryData(Instance& e, const City& city);
    void CheckSettlementAllianceStart(const City* city, bool, Int type);
    void SetSettlementData(Instance& e, const City& city);
    void CheckCityStateStart(Int previous, const City* city, Int type);
    void SetCityStateData(Instance& e, const City& city);
    void CheckReligiousStart(const City* city, Int, Int next, Int type);
    void SetReligiousData(Instance& e, const City& city);
    void CheckSpyingStart(Int spy, Int victim, Int type);
    void SetSpyingData(Instance& e);
    void CheckBackstabStart(Int attacker, Int victim, Int type, Hash war);
    void SetBackstabData(Instance& e, Int victim);
    void CheckAidRequestStart(Int player, Hash first, Hash second, Hash third, Int type);
    void SetAidData(Instance& e, Int player);
    void CheckMilitaryAidStart(Int attacker, Int victim, Int type, Hash);
    void SetMilitaryAidData(Instance& e, Int victim);
    void CheckInjectionStart(Int type);
    void SetInjectionData(Instance& e);
    void CheckMilitaryAllianceGoal(Int previous, const City* city, Int type);
    void MarkMilitaryGoal(Instance& e, Int previous, const City& city);
    void CheckCityStateGoal(const City* city, Int type);
    void MarkCityStateGoal(Instance& e, const City& city);
    void CheckReligiousGoal(const City* city, Int previous, Int next, Int type);
    void MarkReligiousGoal(Instance& e, const City& city, Int previous, Int next);
    void Initialize(Events* parent);
    void OnOccupation(Int previous, const City& city, Int type);
    void OnDamage(Int player, Hash a, Hash b, Hash c, Int type);
    void OnOccupationGoal(Int previous, const City* city, Int type);
    void OnTurnStarted(Int player);
    void Uninitialize();
    void Reset();
    void DetachScoreListeners();
    void ScoreOnProjectComplete(const City& city, std::optional<Hash> project, const ScoreRule& rule);
    void ScoreOnAttackedEnemyCity(const CombatResult& result, const ScoreSource& source);
    void ScoreOnKilledEnemy(const CombatResult& result, const ScoreSource& source);
    void ScoreOnReligionAttack(const CombatResult& result, const ScoreSource& source);
    void ScoreOnReligionInEnemyTerritory(const ScoreSource& source);
    void ScoreOnGoldPerTurn(Int from, Int to, const deals::Instance& deal, const ScoreSource& source);
    void ScoreOnGoldPerTurnReneged(Int from, Int to, const deals::Item& item, const ScoreSource& source);
    void ScoreOnGoldFromDeal(Int, Int, const deals::Instance& deal, const ScoreSource& source);
    void ScoreOnAtWarPerTurn(const ScoreSource& source);
    void ScoreOnSacrificedUnit(const combat::MeleeUnit& unit, const ScoreSource& source);
    void ScoreOnGreatPersonPoints(Int player, std::optional<Hash> kind, Int amount, const ScoreRule& rule);
    void AttachScoreListeners();
    void OnMilitaryTurn(const ScoreSource& source, Hash);
    void OnBuildingTurn(const ScoreSource& source, Hash);
    void OnDistrictTurn(const ScoreSource& source, Hash);
    void CheckNewReligiousGoal(Int type, Hash event_turn, Int current_turn);
    void CheckReligiousProgress(Instance&, Hash event_turn, Int current_turn);
    void ChangePlayerScore(Int player, Int target, Int type, Int amount);
    void ChangePlayerScore(Int player, Int type, Int amount);
    void ScoreOnMilitaryInEnemyTerritory(const ScoreSource&,
        const std::map<Int, std::vector<UnitView>>& units,
        const std::function<std::optional<Int>(PlotCoord)>& plot_owner);
    void ScoreOnFavorPerTurn(const ScoreSource&);
    void ScoreOnCO2PerTurn(const ScoreSource&, Int worst_last_turn);
    void ScoreOnBadCO2PerTurn(const ScoreSource&);
    void ScoreFromBuilding(const ScoreSource&);
    void ScoreFromDistrict(const ScoreSource&);

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>
public:
    // XP2 declaration 0x2246980
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> &&);
    // XP2 declaration 0x2249510
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a0210
    void clear();
    // XP2 declaration 0x22c5590
    void reserve(uint32_t count);
    // XP2 declaration 0x22c55e0
    void push_back(GameCore::Definition::EmergencyAlliance * value);
    // XP2 declaration 0x228fcc0
    c6::emergency::Manager::iterator begin();
    // XP2 declaration 0x2621220
    c6::emergency::Manager::const_iterator begin() const;
    // No separate body
    c6::emergency::Manager::const_iterator cbegin() const;
    // XP2 declaration 0x228fcd0
    c6::emergency::Manager::iterator end();
    // XP2 declaration 0x2621230
    c6::emergency::Manager::const_iterator end() const;
    // No separate body
    c6::emergency::Manager::const_iterator cend() const;
    // XP2 declaration 0x203bad0  stock catalog-lookup
    const GameCore::Definition::EmergencyAlliance * At(uint32_t index) const;
    // XP2 declaration 0x228d160
    const GameCore::Definition::EmergencyAlliance * AtRow(int32_t rowid) const;
    // XP2 declaration 0x2159810  stock catalog-lookup
    const GameCore::Definition::EmergencyAlliance * Find(uint32_t uiHashOrIndex) const;
    // XP2 declaration 0x214f0b0
    const GameCore::Definition::EmergencyAlliance * Find(const char * t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22c55d0  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2938820  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Emergency::Manager
public:
    // XP2 declaration 0x292a390  stock game-access
    static const GameCore::Emergency::Manager & Get();
    // XP2 declaration 0x292a450
    static GameCore::Emergency::Manager * CreateComponent();
    // XP2 declaration 0x292a4c0  stock constructor
    Manager();
    // XP2 declaration 0x292a620
    // XP2 declaration 0x292a680
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x292d0c0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x292b2c0  stock game-access
    GameCore::Game::Instance * EditParent();
private:
    // XP2 declaration 0x2931400
    void CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29319a0
    void GetLowestLoyaltyCities(Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & sortedCities, uint numCities, GameCore::PlayerTypes ePlayer) const;
#endif // XP2 scaffold
};

} // namespace c6::emergency
