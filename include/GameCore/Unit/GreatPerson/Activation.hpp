#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace Simulation::GreatPeople {

using Unit = GameCore::Unit::Instance;
using Hash = Initialization::Hash;
inline constexpr Hash activate_great_person = 0x165502d8;

// Additional GreatPersonIndividuals columns, indexed like GreatPeople::individuals.
// References are resolved collection indices, including null (-1) Great Works.
struct Action {
    Hash type = Initialization::none;
    std::vector<Int> works{};
    std::optional<Int> gold{};
    bool owned = false, unowned = false, enemy = false, non_hostile = false;
    bool city_state = false, suzerain = false, adjacent_owned = false;
    bool incomplete_wonder = false, space_project = false, visible_luxury = false;
    Int district = none;
    std::optional<Int> military_domain{}, military_formation{};
    bool gain_experience = false, no_military = false, adjacent_barbarian = false;
    std::optional<Hash> tag_a{}, tag_b{};
    std::optional<Int> land_range{}, enemy_range{};
    bool adjacent_mountain = false, natural_wonder = false;
    std::optional<Int> feature{}, work_object{};
    bool relic_slot = false;
    Int missing_building = none;
};

struct ActivationResults {
    bool allowed = false, hidden = false, no_pantheon = false;
    bool owned = false, unowned = false, enemy = false, non_hostile = false;
    bool city_state = false, suzerain = false, adjacent_owned = false;
    bool incomplete_wonder = false, space_project = false, visible_luxury = false;
    Int district = none;
    Q8 gold_shortfall = 0;
    bool military = false, experience = false, no_military = false, adjacent_barbarian = false;
    Int domain = none, formation = none;
    bool nearby = false, mountain = false, natural_wonder = false;
    Int feature = none, work_object = none, building = none;
    bool relic_slot = false, work_slot = false;
};

struct ActivationCity {
    GameCore::City::Instance& city;
    [[nodiscard]] Int GetExpendedGreatPersonTiles() const;
    void ChangeExpendedGreatPersonTiles(Int delta);
    void OnGreatPersonExpended(GameCore::City::Placement&, const Unit&, Int person);
    void OnActivation(GameCore::City::Placement&, const Unit*, Int person);
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430e90
struct AddExpendedGreatPersonTiles {
    Simulation::GreatPeople::Int amount = 0;
    bool Initialize(std::optional<Simulation::GreatPeople::Q8> amount_q8);
    bool Apply(Simulation::GreatPeople::ActivationCity&) const;
    bool Remove(Simulation::GreatPeople::ActivationCity&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2469ab0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::GreatPeople {

struct ActivationSite {
    const DistrictWork* district = nullptr;
    Int wonder = none;
    bool wonder_complete = false, mountain = false, natural_wonder = false;
};

struct ActivationUnitType {
    bool found_religion = false, can_form = true, max_melee_trained = false;
    std::set<Hash> tags{};
};

// Bind live managers and the same roster as people.grants. Supply the extra
// definition columns before dispatch. Cities listen through the game signals.
struct GreatActivation {
    GameCore::Game::GreatPeople& people;
    GameCore::City::Placement& world;
    Relics::Culture& culture;
    std::vector<Action> actions{};
    std::vector<ActivationUnitType> types{};
    std::map<Int, ActivationSite> sites{}; // Plot index
    std::map<Int, const GameCore::Player::Districts*> districts{};
    std::map<Int, const Relics::Player*> relic_players{};
    Int wonder_district = none, holy_site = none;
    const GameCore::Unit::Operations::FoundReligion* founding = nullptr;
    std::set<Int> space_projects{};
    std::function<bool(Int player, Int other)> at_war{};
    std::function<Int(Int minor)> suzerain{};
    std::function<bool(Int player, Int plot)> visible_luxury{};
    std::function<bool(const Unit&)> can_earn_experience{};
    std::function<std::string(const Unit&)> unit_name{};
    std::function<void(Unit&, Int person)> activated{};
    std::function<bool(Int player)> observer_can_see{};
    std::function<bool(PlotCoord)> visible_to_local{};

    [[nodiscard]] static Int GetIndividual(const Unit&);
    [[nodiscard]] static Int GetClass(const Unit&);
    [[nodiscard]] const Individual* GetIndividualDefinition(const Unit&) const;
    [[nodiscard]] const PersonClass* GetClassDefinition(const Unit&) const;

    [[nodiscard]] bool CanAddGreatWork(Int person) const;
    [[nodiscard]] Int GetFreeGreatWorkForSlot(Int person, Int slot, Int object = none) const;
    [[nodiscard]] bool HasGreatWorkInTile(const Relics::Buildings&, Int person, PlotCoord) const;
    [[nodiscard]] bool CanAddGreatWorkToBuilding(const Relics::Buildings&, Int person, PlotCoord) const;
    Int AddGreatWorkToBuilding(Relics::Buildings&, Int person, PlotCoord, Int& building);
    [[nodiscard]] bool CanAddGreatWorkToTile(Int player, Int person, PlotCoord) const;
    void AddGreatWorkToTile(const Unit&, Int person, PlotCoord);

    void InspectOwner(const GameCore::Map::IInstance::Plot*, Int player, bool& found) const;
    void InspectTagA(const GameCore::Map::IInstance::Plot&, Int player, Hash tag, bool& found) const;
    void InspectTagB(const GameCore::Map::IInstance::Plot&, Int player, Hash tag, bool& found) const;
    void InspectLandUnit(const GameCore::Map::IInstance::Plot&, Int player, bool& found) const;
    void InspectEnemy(const GameCore::Map::IInstance::Plot&, Int player, bool& found) const;
    [[nodiscard]] bool CanActivate(Int person, Int player, bool founder, PlotCoord, ActivationResults&) const;
    [[nodiscard]] bool CanActivate(const Unit&, PlotCoord, ActivationResults&) const;
    void InspectActivationPlot(const GameCore::Map::IInstance::Plot*, Int person, Int player, bool founder,
                               ActivationResults&, std::vector<Hash>& out) const;
    void GetActivationPlots(Int person, Int player, std::vector<Hash>& out) const;
};

}

namespace GameCore::Unit::Commands {

struct ActivateGreatPerson final : BaseHandler {
    Simulation::GreatPeople::GreatActivation& game;
    explicit ActivateGreatPerson(Simulation::GreatPeople::GreatActivation&);
    static std::unique_ptr<ActivateGreatPerson> Create(Simulation::GreatPeople::GreatActivation&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::GreatPeople::GreatActivation&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview,
                  Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

    using BaseHandler::MakeRequest;
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    ~ActivateGreatPerson() override;
};

} // namespace GameCore::Unit::Commands
