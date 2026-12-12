#pragma once

#include "c6/geometry.hpp"
#include "c6/great_people.hpp"
#include "c6/influence.hpp"
#include "c6/turn.hpp"

#include <bitset>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace c6::research { struct GameTechs; struct PlayerTechs; }
namespace c6::civics { struct GameCulture; struct PlayerCulture; }

namespace c6::quests {

using Id = std::int32_t;
using world::Quest;
inline constexpr Id none = -1;

struct PlayerQuests {
    const influence::Player* parent = nullptr;
    std::uint64_t archive_id = 0xffffffffu;

    void Initialize(const influence::Player& owner, bool participant);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const influence::Player& GetPlayer() const;
    void DoTurn();
    [[nodiscard]] bool CanProposeQuests() const;
    [[nodiscard]] bool CanCompleteQuests() const;
};

// Registration order. The position in Manager::definitions supplies the live type ID.
enum class Kind {
    conversion, trade_route, clear_camp, train_unit, district, tech_boost, civic_boost, great_person
};

struct Capital {
    PlotCoord location;
    Id majority = none;
};

struct Player {
    PlayerQuests quests{};
    influence::PlayerInfluence* influence = nullptr;
    std::bitset<64> met{}, at_war{}, blocked_from{};
    Id era = none;
    std::optional<Capital> capital{};
    bool created_religion = false;
    Id religion = none;
    const research::PlayerTechs* techs = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    const great_people::GreatPeoplePoints* points = nullptr;
    // Resolved CanEverTrain, CanEverZone and GetNumDistrictsOfType(true,true,true).
    std::vector<bool> trainable{}, zoneable{};
    std::vector<Id> district_counts{};
};

struct Unit {
    bool can_train;
    Id combat, ranged, bombard, prereq_era;
    Id tech = none, civic = none;
    std::vector<Id> upgrades{};
};

struct District {
    bool specialty;
    Id prereq_era;
    float max_per_player;
};

enum class EraSignal { disabled, game, player };

[[nodiscard]] Quest NewQuest();
Id RemoveAtRandom(std::vector<Id>& choices, Random& gameplay);

struct Manager {
    world::Quests& records;
    Random& gameplay;
    influence::EnvoyEffects& envoys;
    Id assigned = 0, turn = 0;
    std::vector<Kind> definitions{};
    std::map<Id, Player> players{};
    std::vector<Id> ever_alive{};
    bool meeting_signal = false;
    EraSignal era_signal = EraSignal::disabled;
    bool game_present = true, world_builder = false, game_eras = true;

    const research::GameTechs* techs = nullptr;
    const civics::GameCulture* culture = nullptr;
    const great_people::GreatPeople* people = nullptr;
    std::span<const great_people::Era> eras{};
    std::span<const Unit> units{};
    std::span<const District> districts{};
    const Map* map = nullptr;
    Id camp = none;
    std::span<const Id> improvements{}; // Indexed by plot
    std::function<Id(Id from, Id to)> outgoing_routes{};
    std::function<void(const Quest&)> report{}; // 0xd7111ffd
    std::function<void(const Quest&)> notify{}; // Start or completion

    void Initialize(std::vector<Kind> collection);
    void Reset();
    void SubscribeToSignals();
    [[nodiscard]] Id GetType(Kind) const;
    [[nodiscard]] bool HasActiveQuestFromPlayer(Id actor, Id client, Id type) const;
    [[nodiscard]] Id CountActiveQuestsFromPlayer(Id actor, Id client) const;
    void AttemptNewQuests(Id client, Id actor);
    void OnPlayersMet(Id first, Id second);
    void OnGameEraChanged(Id old_era, Id new_era);
    void OnPlayerChangeEra(Id actor, Id old_era, Id new_era);

    [[nodiscard]] bool IsValidToStartQuest(Kind, Id client, Id actor) const;
    void StartQuest(Kind, Quest&, Id client, Id actor, Id id);
    bool CompleteQuest(Quest&);
    void GiveQuestReward(const Quest&);
    void CancelQuest(Quest&);
    void OnWarDeclared(Kind, Id first, Id second);
    void OnPlayerDestroyed(Kind, Id player);

    [[nodiscard]] bool IsTradeRouteValid(Id client, Id actor) const;
    void OnTradeRouteStarted(Id origin_owner, Id destination_owner);
    [[nodiscard]] bool IsConversionValid(Id client, Id actor) const;
    void StartConversion(Quest&, Id actor) const;
    void OnCityChangesReligion(Id owner, bool capital, Id religion);
    [[nodiscard]] Id GetMaximumCampDistance() const;
    [[nodiscard]] PlotCoord GetClientLocation(Id client) const;
    [[nodiscard]] bool IsAnyCampNearClient(Id client) const;
    [[nodiscard]] bool IsCampNearClient(Id client, PlotCoord location) const;
    void OnImprovementDestroyedByUnit(Id improvement, Id owner, PlotCoord location);

    [[nodiscard]] bool IsTechBoostValid(Id actor, Id technology) const;
    [[nodiscard]] bool IsAnyTechBoostValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidTechBoosts(Id actor) const;
    void StartTechBoost(Quest&, Id actor);
    void OnTechnologyBoosted(Id actor, Id technology);
    void OnTechnologyResearched(Id actor, Id technology);
    [[nodiscard]] bool IsCivicBoostValid(Id actor, Id civic) const;
    [[nodiscard]] bool IsAnyCivicBoostValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidCivicBoosts(Id actor) const;
    void StartCivicBoost(Quest&, Id actor);
    void OnCivicBoosted(Id actor, Id civic);
    void OnCivicCulturevated(Id actor, Id civic);

    [[nodiscard]] bool IsUnitUpgradeAvailable(Id actor, Id unit) const;
    [[nodiscard]] bool IsUnitValid(Id actor, Id unit) const;
    [[nodiscard]] bool IsAnyUnitValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidUnits(Id actor) const;
    void StartTrainUnit(Quest&, Id actor);
    void OnUnitCreated(Id actor, Id unit);
    void OnTrainUnitTechnologyResearched(Id actor, Id technology);
    void OnTrainUnitCivicCulturevated(Id actor, Id civic);
    [[nodiscard]] bool IsDistrictValid(Id actor, Id district) const;
    [[nodiscard]] bool IsAnyDistrictValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidDistricts(Id actor) const;
    void StartDistrict(Quest&, Id actor);
    void OnDistrictConstructed(Id actor, Id district);
    [[nodiscard]] bool IsClassValid(Id actor, Id person_class) const;
    [[nodiscard]] bool IsAnyClassValid(Id actor) const;
    [[nodiscard]] std::vector<Id> FindValidClasses(Id actor) const;
    void StartGreatPerson(Quest&, Id actor);
    void OnGreatPersonCreated(Id owner, bool great_person, Id person_class);

private:
    void cancel_upgraded_units(Id actor);
};

} // namespace c6::quests
