#pragma once

#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::AI { struct Religious; }
namespace GameCore::Map::Player::Visibility { struct Manager; struct Instance; }
namespace GameEffects::Objects { struct ModifierObject; }
namespace Simulation { struct ImprovementCapture; struct PlayerTurn; struct PlayerUpkeep; }
namespace Simulation::CityTransfer { struct Roster; }
namespace Simulation::FoundCity { struct Player; }

namespace Simulation::Initialization {

struct Initializer;

struct StartingValues {
    PlotCoord location;
    StartingValues();
    void Initialize();
    void Uninitialize();
    [[nodiscard]] PlotCoord GetLocation() const noexcept;
};

struct PlayerModifiers {
    Id tiles = 0, pillage_district = 0, pillage_improvement = 0;
    Id district_percent = 0, project_percent = 0, wonder_percent = 0;
    std::array<Id, 3> scenario_scores{};
    Id levy_tokens = 0, golden_age_routes = 0, foreign_continent_routes = 0;
    Id ignore_strategic_resource_levied = 0, healing_from_dispersal = 0;
};

struct EventManager;
struct GrantPlayer;
struct Effects;

struct MinorCivBonuses {
    std::map<Hash, std::string> leader_bonus; // Leader_XP2 rows keyed by the base leader hash.
    std::map<std::string, Id> indices;
};

} // namespace Simulation::Initialization

namespace GameCore::Player {

struct Instance : IInstance, Simulation::Initialization::StartingValues {
    Instance() = default;
    Instance(Instance&&) = default;
    Instance& operator=(Instance&&) = default;
    [[nodiscard]] bool IsAI(const GameCore::Configuration::Game::Instance&) const;
    bool initialized = false, ever_alive = false;
    Simulation::Initialization::Id difficulty = -1, era = -1;
    Simulation::Initialization::Id game_era = -1; // World era at the end of the last Player::Eras activation.
    std::vector<Simulation::Initialization::Id> city_order;
    // External starting objects. The host resolves Units::Find(UNIT_SETTLER).
    std::optional<Simulation::PlotCoord> capital, settler, first_unit;
    std::vector<bool> encountered_units{}, revealed_features{}, found_continents{};
    bool circumnavigated = false;

    bool scratch = false, observer = false, in_use = false;
    Simulation::Initialization::Id id = -1, score = 0, move_capital_district = -1, move_capital_project = -1;
    bool military_combat_adjacency = false;
    std::uint64_t archive_id = Simulation::Initialization::none;
    Simulation::Initialization::PlayerModifiers modifiers{};
    std::vector<Simulation::Initialization::Id> terrain_work_impassable, random_event_no_unit_damage, opposing_damage;
    std::vector<Simulation::Initialization::Id> agendas, agenda_visibility, allowed_projects, hut_replacements;
    int allowed_project_fallback = 0;
    std::vector<Simulation::Initialization::Id> allowed_improvements, avoided_events;
    ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>> foreign_continent_units;
    ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>> naval_districts;
    std::array<Simulation::Initialization::Id, 4> co2_reductions{};
    struct Chop { Simulation::Initialization::Id feature; bool ban; Simulation::Initialization::Id yield, amount; };
    struct Pillage { Simulation::Initialization::Id plunder, improvement, district, amount; };
    std::vector<Chop> chop_behaviors;
    std::vector<Pillage> additional_pillage;

    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    Simulation::PlotYield::PropertyMap properties{};
    // Optional archive view. The host owns the set and clears it between deltas.
    std::set<const Simulation::PlotYield::PropertyMap*>* dirty_properties = nullptr;
    // Borrow the same components used by activation. A missing binding returns
    // null, and read access never constructs a player or fills a manager slot.
    Simulation::CityTransfer::Roster* roster = nullptr;
    Districts* districts = nullptr;

    // When no activation roster exists yet, the host may attach upkeep directly.
    Simulation::PlayerUpkeep* upkeep = nullptr;
    std::unique_ptr<GameCore::Player::Signals> player_signals{};
    // Owned only outside the registered XP2 player AI array. Release before signals.
    std::unique_ptr<GameCore::AI::PlayerComponent> owned_governors_ai{};
    GameCore::AI::Control::Manager* ai_control = nullptr;
    GameCore::AI::Planning::Manager* unit_planning = nullptr;
    GameCore::AI::BehaviorTree::Manager* behavior_trees = nullptr;
    GameCore::AI::InfluenceMap* influence_map = nullptr;
    struct AiSystems;
    struct DeleteAiSystems { void operator()(AiSystems*) const noexcept; };
    std::unique_ptr<AiSystems, DeleteAiSystems> owned_ai_systems{};
    void BindAiSystems();
    struct DeleteCityManager { void operator()(GameCore::AI::CityManager*) const noexcept; };
    std::unique_ptr<GameCore::AI::CityManager, DeleteCityManager> owned_city_ai{};
    GameCore::AI::CityManager* m_pkCityAIManager = nullptr; // 0x658
    GameCore::AI::Diplomatic* m_pkDiplomaticAi = nullptr; // 0x668, borrowed from the roster world
    GameCore::AI::Homeland* m_pkHomelandAI = nullptr; // 0x680
    struct DeleteWMDs { void operator()(WMDs*) const noexcept; };
    std::unique_ptr<WMDs, DeleteWMDs> owned_wmds{};
    WMDs* m_pkWMDs = nullptr; // 0x760
    Heroes* m_pkHeroes = nullptr; // 0x770, borrowed from the game hero manager
    GameCore::AI::Military* military_ai = nullptr;
    GameCore::AI::Tactical* m_pkTacticalAI = nullptr;
    GameCore::AI::GrandStrategic* grand_strategic_ai = nullptr;
    GameCore::AI::CultureAi* culture_ai = nullptr;
    GameCore::AI::Research* research_ai = nullptr;
    [[nodiscard]] Simulation::PlayerUpkeep* active_upkeep() const;
    Simulation::Initialization::Initializer* game = nullptr;
    std::shared_ptr<Simulation::Initialization::EventManager> events{};
    [[nodiscard]] Simulation::Initialization::EventManager* EditEvents();
    void InitializeListeners(Simulation::Initialization::Effects&);
    void InitializePostLoad();
    void InitializeCivilization();
    void EditUnitModifiedDistrictPercent(int);
    void EditUnitModifiedProjectPercent(int);
    void EditUnitModifiedWonderPercent(int);
    [[nodiscard]] int GetUnitModifiedDistrictPercent() const;
    [[nodiscard]] int GetUnitModifiedProjectPercent() const;
    [[nodiscard]] int GetUnitModifiedWonderPercent() const;
    [[nodiscard]] Simulation::Initialization::Id GetID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLevel(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] bool IsFreeCities(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetMinorCivBonus(const GameCore::Configuration::Game::Instance&, const Simulation::Initialization::MinorCivBonuses&) const;
    [[nodiscard]] bool HasCombatAdjacency() const noexcept;
    [[nodiscard]] bool HasFoundAnyNewContinent() const noexcept;
    [[nodiscard]] const std::vector<Simulation::Initialization::Id>& GetAgendas() const noexcept;
    [[nodiscard]] Simulation::Initialization::Id GetVisibilityForAgenda(Simulation::Initialization::Id agenda) const;
    [[nodiscard]] bool IsAgendaAllowed(Simulation::Initialization::Id agenda) const;
    bool AddAgenda(Simulation::Initialization::Id agenda, Simulation::Initialization::Id visibility);
    void InitializeAgenda(Simulation::Initialization::Id agenda);
    [[nodiscard]] const GameCore::Map::Player::Visibility::Instance& GetVisibility(const GameCore::Map::Player::Visibility::Manager&) const;
    [[nodiscard]] GameCore::Map::Player::Visibility::Instance& EditVisibility(GameCore::Map::Player::Visibility::Manager&);
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;

    GameCore::AI::Targets* external_targets = nullptr; // Borrowed from the external provider.
    [[nodiscard]] GameCore::AI::Targets* EditTargets();
    [[nodiscard]] Goody_Hut* EditGoodyHut();
    [[nodiscard]] const Goody_Hut* GetGoodyHut() const;
    [[nodiscard]] CulturalIdentity* EditCulturalIdentity();
    [[nodiscard]] const CulturalIdentity* GetCulturalIdentity() const;
    [[nodiscard]] GameCore::AI::CityManager* GetCityManager();
    [[nodiscard]] std::string_view GetCivilizationAdjective(const GameCore::Configuration::Game::Instance&) const;
    [[nodiscard]] const Simulation::FoundCity::Player* GetCities() const;
    [[nodiscard]] Simulation::FoundCity::Player* EditCities();
    [[nodiscard]] const Simulation::Initialization::GrantPlayer* GetUnits() const;
    [[nodiscard]] Simulation::Initialization::GrantPlayer* EditUnits();
    void ChangeNumberOfModifiedCityTiles(int amount);
    void ChangePillageDistrictModifiers(int amount);
    void ChangePillageImprovementModifiers(int amount);
    void ChangeHealingFromDispersal(int amount);
    void ChangeFoundForeignContinentCityTradeRoute(int amount);
    void ChangeGoldenAgeAddTradeRoute(int amount);
    void ChangeModifiedLevyTokens(int amount);
    [[nodiscard]] int GetNumberOfModifiedCityTiles() const;
    [[nodiscard]] int GetPillageDistrictModifiers() const;
    [[nodiscard]] int GetPillageImprovementModifiers() const;
    void SetCombatAdjacency(bool enable);
    void SetMoveCapitalDistrict(DistrictTypes district);
    void SetMoveCapitalProject(ProjectTypes project);
    [[nodiscard]] ProjectTypes GetMoveCapitalProject() const;
    [[nodiscard]] DistrictTypes GetMoveCapitalDistict() const;
    void ChangeIgnoreStrategicResourceLevied(int amount);
    [[nodiscard]] bool GetIgnoreStrategicResourceLevied() const;
    using Formations = GameCore::Player::Formations;
    [[nodiscard]] const Formations* GetFormations() const;
    [[nodiscard]] Formations* EditFormations();
    [[nodiscard]] const Districts* GetDistricts() const;
    [[nodiscard]] Districts* EditDistricts();
    [[nodiscard]] const Simulation::ImprovementCapture* GetImprovements() const;
    [[nodiscard]] Simulation::ImprovementCapture* EditImprovements();
    [[nodiscard]] TurnManager* EditTurnManager();
    [[nodiscard]] const Eras* GetEras() const;
    [[nodiscard]] Eras* EditEras();
    [[nodiscard]] Simulation::Initialization::Id GetEra() const;

    [[nodiscard]] const Trade* GetTrade() const;
    [[nodiscard]] Trade* EditTrade();
    [[nodiscard]] const Techs* GetTechs() const;
    [[nodiscard]] Techs* EditTechs();
    [[nodiscard]] const Resources* GetResources() const;
    [[nodiscard]] Resources* EditResources();
    [[nodiscard]] const Stats* GetStats() const;
    [[nodiscard]] Stats* EditStats();
    [[nodiscard]] const Culture* GetCulture() const;
    [[nodiscard]] Culture* EditCulture();
    [[nodiscard]] const Religion* GetReligion() const;
    [[nodiscard]] Religion* EditReligion();
    [[nodiscard]] const Diplomacy* GetDiplomacy() const;
    [[nodiscard]] Diplomacy* EditDiplomacy();
    [[nodiscard]] const Espionage* GetEspionage() const;
    [[nodiscard]] Espionage* EditEspionage();
    [[nodiscard]] const Treasury* GetTreasury() const;
    [[nodiscard]] Treasury* EditTreasury();
    [[nodiscard]] const Influence* GetInfluence() const;
    [[nodiscard]] Influence* EditInfluence();
    [[nodiscard]] const GreatPeoplePoints* GetGreatPeoplePoints() const;
    [[nodiscard]] GreatPeoplePoints* EditGreatPeoplePoints();
    [[nodiscard]] const Quests* GetQuests() const;
    [[nodiscard]] Quests* EditQuests();
    [[nodiscard]] Scoring* EditScoring();
    [[nodiscard]] Simulation::Initialization::Id GetFavor(const GameCore::Congress::Manager&) const;
    [[nodiscard]] Simulation::Initialization::Id GetYieldRate(Simulation::Initialization::Hash yield, const GameCore::AI::ValueManager&) const;
    void ChangeYieldRate(GameCore::YieldTypes type, int delta);

    [[nodiscard]] const Simulation::Initialization::StartingValues& GetStartingValues() const noexcept;
    [[nodiscard]] Simulation::Initialization::StartingValues& EditStartingValues() noexcept;
    [[nodiscard]] bool IsParticipant() const noexcept;
    [[nodiscard]] bool IsInitialized() const noexcept;
    [[nodiscard]] bool IsObserver() const noexcept;
    // Explicit lifetime of a slot in the fixed player table.
    void Construct(Simulation::Initialization::Initializer&, Simulation::Initialization::Id);
    void Destroy();
    bool Reset();
    void SharedClears(Simulation::PlayerTurn&);
    [[nodiscard]] Simulation::Initialization::Id GetCivilizationType(const GameCore::Configuration::Game::Instance&) const;
    [[nodiscard]] bool IsValid(const GameCore::Configuration::Game::Instance&) const;
    void ChangeTerrainWorkImpassable(Simulation::Initialization::Id amount, Simulation::Initialization::Id terrain);
    void ChangeCO2GenerationReduction(Simulation::Initialization::Id usage, Simulation::Initialization::Id amount);
    [[nodiscard]] bool GetAvoidedRandomEvents(RandomEventTypes type) const;
    void SetAvoidedRandomEvents(RandomEventTypes);
    void RemoveAvoidedRandomEvents(RandomEventTypes);
    void AddSpecialAllowedImprovement(ImprovementTypes improvement);
    void RemoveSpecialAllowedImprovement(ImprovementTypes improvement);
    [[nodiscard]] bool GetSpecialAllowedImprovement(ImprovementTypes improvement) const;
    void SetModifiedGoody(ImprovementTypes improvement, ImprovementTypes hut);
    void RemoveModifiedGoody(ImprovementTypes improvement);
    [[nodiscard]] bool IsChopBanned(int feature) const;
    [[nodiscard]] int GetChopExtraYield(int feature, int yield) const;
    [[nodiscard]] std::vector<int> GetAdditionalPillagingAmountImprovement(int improvement, int kind) const;
    [[nodiscard]] std::vector<int> GetAdditionalPillagingAmountDistrict(int district, int kind) const;
    void AddChopFeatureBehavior(FeatureTypes feature, bool banned, YieldTypes yield, int amount);
    void RemoveChopFeatureBehavior(FeatureTypes feature, bool banned, YieldTypes yield);
    void AddAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement, DistrictTypes district, int amount);
    void RemoveAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement, DistrictTypes district, int amount);
    [[nodiscard]] ImprovementTypes GetModifiedGoody(ImprovementTypes improvement) const;
    void AddSpecialAllowedProject(ProjectTypes);
    void RemoveSpecialAllowedProject(ProjectTypes);
    [[nodiscard]] bool GetSpecialAllowedProject(ProjectTypes) const;
    [[nodiscard]] ::Types::Vector<UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0>>
        GetFoundForeignContinentCityAddUnitClasses() const;
    void SetFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes);
    void RemoveFoundForeignContinentCityAddUnitClasses(UnitPromotionClassTypes);
    [[nodiscard]] ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>
        GetDistrictAddNavalUnitsArray() const;
    [[nodiscard]] bool GetDistrictAddNavalUnits(DistrictTypes) const;
    void SetDistrictAddNavalUnits(DistrictTypes);
    void RemoveDistrictAddNavalUnits(DistrictTypes);
    // Accept both raw event hashes and already resolved indices.
    using EventIndex = std::function<Simulation::Initialization::Id(Simulation::Initialization::Id)>;
    [[nodiscard]] bool GetRandomEventNoUnitDamage(Simulation::Initialization::Id event, const EventIndex& = {}) const;
    void ChangeRandomEventNoUnitDamage(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& = {});
    [[nodiscard]] Simulation::Initialization::Id GetRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id event, const EventIndex& = {}) const;
    void ChangeRandomEventModifiedDamageOpposingPlayer(Simulation::Initialization::Id amount, Simulation::Initialization::Id event, const EventIndex& = {});
    [[nodiscard]] bool WasEverAlive() const noexcept;
    [[nodiscard]] bool IsScratch() const noexcept;
    [[nodiscard]] bool HasEncountered(Simulation::Initialization::Id unit) const;
    void SetHasEncountered(Simulation::Initialization::Id unit, bool value);
    [[nodiscard]] bool HasFoundContinent(Simulation::Initialization::Id continent) const;
    void SetHasFoundContinent(Simulation::Initialization::Id continent, bool value);
    [[nodiscard]] bool GetRevealedFeature(Simulation::Initialization::Id feature) const;
    void SetRevealedFeature(Simulation::Initialization::Id feature, bool value);
    [[nodiscard]] bool HasCircumnavigatedWorld() const;
    void SetHasCircumnavigatedWorld(bool value);

public:
    GameCore::AI::GrandStrategic & GetGrandStrategicAI();
    GameCore::AI::Control::Manager & GetAiControlManager();
    GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager();
    GameCore::AI::Military & GetMilitaryAI();
    const GameCore::AI::Targets & GetTargets() const;
    GameCore::AI::CultureAi & GetCultureAI();
    GameCore::AI::Research & GetResearchAI();
    GameCore::Player::Signals & GetSignals();
    const GameCore::AI::GrandStrategic & GetGrandStrategicAI() const;
    const GameCore::AI::Research & GetResearchAI() const;
    const GameCore::AI::CultureAi & GetCultureAI() const;
    const GameCore::AI::Military & GetMilitaryAI() const;
    GameCore::AI::Economic & GetEconomicAI();
    const GameCore::AI::Diplomatic & GetDiplomaticAI() const;
    const GameCore::AI::Control::Manager & GetAiControlManager() const;
    GameCore::AI::Planning::Manager & EditUnitPlanning();
    GameCore::AI::Diplomatic & GetDiplomaticAI();
    GameCore::AI::Homeland & GetHomelandAI();
    GameCore::AI::Tactical & GetTacticalAI();
    const GameCore::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x208ea90
    const GameCore::AI::Economic & GetEconomicAI() const;
    const GameCore::AI::BehaviorTree::Manager & GetBehaviorTreeManager() const;
    const GameCore::AI::InfluenceMap & GetInfluenceMap() const;
    GameCore::Player::WMDs & EditWMDs();
    GameCore::Player::Heroes & EditHeroes();
    const GameCore::Player::Heroes & GetHeroes() const;
    // XP2 declaration 0x27a30a0
    const GameCore::Player::NameManager & GetNameManager() const;
    // XP2 declaration 0x2974bb0
    GameCore::Player::NameManager & EditNameManager();
    // XP2 declaration 0x2b2f4a0
    ~Instance() override;
    void InitializeAiSystems();
    // XP2 declaration 0x2b312f0
    bool RestoreVisualState();
    // XP2 declaration 0x2b31410
    bool RestoreVisibility();
    // XP2 declaration 0x2b31a90
    const char * GetName() const;
    // XP2 declaration 0x2b31ab0
    const char * GetCivilizationDescription() const;
    GameCore::AI::Espionage & GetEspionageAI();
    const GameCore::AI::Espionage & GetEspionageAI() const;
    GameCore::AI::Religious & GetReligiousAI();
    const GameCore::AI::Religious & GetReligiousAI() const;
    GameCore::Player::PlayerID GetComponentID() const;
};

} // namespace GameCore::Player
