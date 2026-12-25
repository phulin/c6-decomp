#include "DecisionPolicy.hpp"

#include <algorithm>
#include <stdexcept>

#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Orders.hpp"
#include "View.hpp"
#include "policies/Science.hpp"
#include "policies/Simple.hpp"

namespace Play {

using namespace GameCore;
using GameCore::Types::GetName;
using Policies::Option;
using Unit::Operations::Types::TypeHash;

namespace {

// How many orders one unit gets in one turn before it must stop.
constexpr int MAX_ORDERS = 8;
// How many times to ask about one thing in one turn.
constexpr int MAX_ROUNDS = 16;
// How many orders the heuristic strategy gets in one turn.
constexpr int MAX_HEURISTIC_ORDERS = 1000;
// How far from a city to look for places to build or attack.
constexpr int CITY_REACH = 3;
// Tells a move to attack what is there.
constexpr int ATTACK = 0x10;

struct Order {
    const char* name;
    TypeHash type;
};
// Orders to a unit about the place it stands on.
constexpr Order HERE[] = {
    {"found_city", TypeHash::FOUND_CITY}, {"FORTIFY", TypeHash::FORTIFY}, {"HEAL", TypeHash::HEAL},
    {"REST_REPAIR", TypeHash::REST_REPAIR}, {"REMOVE_FEATURE", TypeHash::REMOVE_FEATURE},
    {"HARVEST_RESOURCE", TypeHash::HARVEST_RESOURCE}, {"REPAIR", TypeHash::REPAIR}, {"REPAIR_ROUTE", TypeHash::REPAIR_ROUTE},
    {"BUILD_ROUTE", TypeHash::BUILD_ROUTE}, {"PILLAGE", TypeHash::PILLAGE}, {"SPREAD_RELIGION", TypeHash::SPREAD_RELIGION},
    {"FOUND_RELIGION", TypeHash::FOUND_RELIGION}, {"EXCAVATE", TypeHash::EXCAVATE},
    {"DESIGNATE_PARK", TypeHash::DESIGNATE_PARK}, {"COUNTERSPY", TypeHash::SPY_COUNTERSPY}, {"SKIP", TypeHash::SKIP_TURN},
};

struct Command {
    const char* name;
    UnitCommands::TypeHash type;
};
constexpr Command COMMANDS[] = {
    {"UPGRADE", UnitCommands::UPGRADE}, {"ACTIVATE_GREAT_PERSON", UnitCommands::ACTIVATE_GREAT_PERSON},
    {"DISTRICT_PRODUCTION", UnitCommands::DISTRICT_PRODUCTION}, {"BUILDING_PRODUCTION", UnitCommands::WONDER_PRODUCTION},
};

std::unique_ptr<Policies::Policy> MakePolicy(const std::string& name) {
    // For the heuristic strategy, this answers what it does not cover.
    if (name == "science" || name == "heuristic") return std::make_unique<Policies::Science>();
    if (name == "peaceful") return std::make_unique<Policies::Peaceful>();
    if (name == "settle") return std::make_unique<Policies::Settle>();
    if (name == "any") return std::make_unique<Policies::Random>();
    throw std::invalid_argument("no policy is called " + name);
}

const Map::Instance& World() { return *Context::Globals::GetMap(); }

const Map::Player::Visibility::Instance& Sight(const Player::Instance& player) {
    return Context::Globals::GetPlayerVisibility(player.GetID());
}

// Calls visit(x, y) for each real tile at most `reach` away.
template<class Visit>
void Around(const PlotCoord& center, int reach, Visit visit) {
    for (int y = center.y - reach; y <= center.y + reach; ++y)
        for (int x = center.x - reach; x <= center.x + reach; ++x)
            if (World().IsPlot(x, y) && World().GetPlotDistance(center, PlotCoord(x, y)) <= reach) visit(x, y);
}

int Hidden(const Player::Instance& player, int x, int y) {
    int count = 0;
    Around(PlotCoord(x, y), 1, [&](int i, int j) { count += !Sight(player).IsRevealed(i, j); });
    return count;
}

// A unit or city here that this player can see and is at war with. Sets the
// health of a unit.
bool FindEnemy(const Player::Instance& player, int x, int y, Policies::Number& health) {
    const PlotCoord place(x, y);
    const auto& diplomacy = player.GetDiplomacy();
    if (!Sight(player).IsVisible(place)) return false;
    for (const auto& id : World().GetUnits().GetUnits(place)) {
        if (id.GetOwner() == player.GetID() || !diplomacy.IsAtWarWith(id.GetOwner())) continue;
        const auto* unit = Context::Globals::GetPlayer(id.GetOwner()).GetUnits().Find(IDType(id.GetID()));
        if (!unit || unit->IsDead() || !Sight(player).IsVisible(unit)) continue;
        health = unit->GetMaxDamage() - unit->GetDamage();
        return true;
    }
    const auto* plot = World().GetPlot(place);
    return plot->GetCityAttributes().IsCity() && plot->GetOwner() != player.GetID() && diplomacy.IsAtWarWith(plot->GetOwner());
}

template<class Type>
int CountOf(const Type& definitions) { return static_cast<int>(definitions.GetCount()); }

} // namespace

struct DecisionPolicy::Question {
    explicit Question(const char* kind) { decision.kind = kind; }

    Option& Add(const char* name, std::function<void()> act) {
        decision.options.emplace_back();
        decision.options.back().name = name;
        actions.push_back(std::move(act));
        return decision.options.back();
    }
    bool IsEmpty() const { return actions.empty(); }

    Policies::Decision decision;
    std::vector<std::function<void()>> actions;
};

DecisionPolicy::DecisionPolicy(const std::string& names, unsigned long long seed, WriteLine write)
    : m_state(seed), m_write(write) {
    for (std::size_t start = 0; start <= names.size();) {
        const std::size_t end = std::min(names.find(',', start), names.size());
        m_names.push_back(names.substr(start, end - start));
        MakePolicy(m_names.back());
        start = end + 1;
    }
}

std::unique_ptr<Policy> CreatePolicy(const std::string& names, unsigned long long seed, WriteLine write) {
    if (names == "random") return std::make_unique<RandomPolicy>(seed, write);
    return std::make_unique<DecisionPolicy>(names, seed, write);
}

const std::string& DecisionPolicy::NameFor(const Player::Instance& player) const {
    return m_names[std::min(static_cast<std::size_t>(player.GetID()), m_names.size() - 1)];
}

std::size_t DecisionPolicy::Ask(Player::Instance& player, Question& question) {
    auto& decision = question.decision;
    const int id = static_cast<int>(player.GetID());
    auto& policy = m_policies[id];
    if (!policy) policy = MakePolicy(NameFor(player));
    decision.owner = id;
    decision.observation = Observe(player);
    // splitmix64
    unsigned long long z = m_state += 0x9e3779b97f4a7c15ull;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    decision.random = static_cast<std::size_t>((z ^ (z >> 31)) % decision.options.size());

    const Policies::Answer answer = policy->Choose(decision);
    const Option& option = decision.options.at(answer.option);
    const auto text = [](const Policies::Number& n) { return n ? " " + std::to_string(static_cast<long>(*n)) : std::string(" -"); };
    m_write(("decide " + decision.kind + " " + option.name + " by" + text(option.actor) + " value" + text(option.value) + " at" +
             text(option.x) + text(option.y) + " of " + std::to_string(decision.options.size()) + " because " + answer.reason)
                .c_str());
    question.actions[answer.option]();
    return answer.option;
}

void DecisionPolicy::ChooseResearch(Player::Instance& player) {
    const auto& techs = player.EditTechs();
    if (techs.GetResearchingTech() == TechTypes(-1)) {
        Question question("research");
        const int count = CountOf(Definitions::GetTechnologyDefinitions());
        for (int i = 0; i < count; ++i) {
            const auto tech = TechTypes(i);
            if (!techs.CanResearch(tech)) continue;
            auto& option = question.Add(GetName(tech), [&player, i] { Operate(player, PlayerOperations::RESEARCH, {{TECH, i}}); });
            option.value = i;
            option.boosted = techs.HasBoostBeenTriggered(tech);
            option.turns_to_complete = techs.GetTurnsLeft(tech);
        }
        if (!question.IsEmpty()) Ask(player, question);
    }
    const auto& culture = player.EditCulture();
    if (culture.GetProgressingCivic() == CivicTypes(-1)) {
        Question question("civic");
        const int count = CountOf(Definitions::GetCivicDefinitions());
        for (int i = 0; i < count; ++i) {
            const auto civic = CivicTypes(i);
            if (!culture.CanProgress(civic)) continue;
            auto& option = question.Add(GetName(civic), [&player, i] { Operate(player, PlayerOperations::PROGRESS_CIVIC, {{CIVIC, i}}); });
            option.value = i;
            option.boosted = culture.HasBoostBeenTriggered(civic);
            option.turns_to_complete = culture.GetTurnsLeft(civic);
        }
        if (!question.IsEmpty()) Ask(player, question);
    }
}

void DecisionPolicy::ChooseGovernment(Player::Instance& player) {
    using Messages::CivicsCommand;
    const auto& culture = player.EditCulture();
    if (culture.CanChangeGovernmentAtAll()) {
        const auto current = culture.GetCurrentGovernment();
        const bool first = current == GovernmentTypes(-1) || culture.GetNumPolicySlots() == 0;
        Question question(first ? "government" : "government_optional");
        const int count = CountOf(Definitions::GetGovernmentDefinitions());
        for (int i = 0; i < count; ++i) {
            const auto government = GovernmentTypes(i);
            if (government == current || !culture.IsGovernmentUnlocked(government) || !culture.CanChangeGovernment(government)) continue;
            auto& option = question.Add(first ? GetName(government) : "CHANGE_GOVERNMENT", [&player, i] {
                Send(player, CivicsCommand(player.GetID(), CivicsCommand::CHANGE_GOVERNMENT, i, -1));
            });
            option.value = i;
            option.anarchy_turns = culture.GetAnarchyTurns(government);
            option.government_name = GetName(government);
            if (current != GovernmentTypes(-1)) option.current_government_name = GetName(current);
        }
        if (!question.IsEmpty()) {
            if (!first) question.Add("PASS", [] {});
            Ask(player, question);
        }
    }
    const int policies = CountOf(Definitions::GetPolicyDefinitions());
    for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
        if (culture.GetSlotPolicy(slot) != PolicyTypes(-1)) continue;
        Question question("policy");
        for (int i = 0; i < policies; ++i) {
            if (!culture.IsPolicyUnlocked(PolicyTypes(i)) || !culture.CanSlotPolicy(PolicyTypes(i), slot)) continue;
            auto& option = question.Add(GetName(PolicyTypes(i)), [&player, i, slot] {
                Send(player, CivicsCommand(player.GetID(), CivicsCommand::ENACT_POLICY, i, slot));
            });
            option.actor = slot;
            option.value = i;
        }
        if (!question.IsEmpty()) Ask(player, question);
    }
}

void DecisionPolicy::ChooseBeliefs(Player::Instance& player) {
    const auto& religion = Game::Religion::Get();
    if (!player.GetReligion().CanCreatePantheon(true) || !religion.CanFoundPantheonThisTurn(player.GetID())) return;
    Question question("religion");
    const auto& beliefs = Definitions::GetBeliefDefinitions();
    for (int i = 0; i < CountOf(beliefs); ++i) {
        if (beliefs.At(static_cast<unsigned>(i))->GetBeliefClassTypeHash() != PANTHEON || religion.IsInSomePantheon(BeliefTypes(i))) continue;
        question.Add(GetName(BeliefTypes(i)), [&player, i] { Operate(player, PlayerOperations::FOUND_PANTHEON, {{BELIEF, i}}); })
            .value = i;
    }
    if (!question.IsEmpty()) Ask(player, question);
}

void DecisionPolicy::ChooseGovernors(Player::Instance& player) {
    const auto& governors = Player::Governors::Get(player.GetID());
    const int count = CountOf(Definitions::GetGovernorDefinitions());
    const int promotions = CountOf(Definitions::GetGovernorPromotionDefinitions());
    // Each round spends a title or sends a governor to a city.
    for (int round = 0; round < MAX_ROUNDS; ++round) {
        Question question("governor");
        for (int i = 0; i < count; ++i) {
            const auto governor = GovernorTypes(i);
            if (governors.CanAppoint() && governors.CanAppointGovernor(governor)) {
                auto& option = question.Add(GetName(governor), [&player, i] {
                    Operate(player, PlayerOperations::APPOINT_GOVERNOR, {{GOVERNOR, i}});
                });
                option.actor = option.value = i;
            }
            if (!governors.HasGovernor(governor)) continue;
            if (governors.CanPromote() && governors.CanPromoteGovernor(governor))
                for (int j = 0; j < promotions; ++j) {
                    if (!governors.CanEarnPromotion(governor, GovernorPromotionTypes(j))) continue;
                    auto& option = question.Add(GetName(GovernorPromotionTypes(j)), [&player, i, j] {
                        Operate(player, PlayerOperations::PROMOTE_GOVERNOR, {{GOVERNOR, i}, {GOVERNOR_PROMOTION, j}});
                    });
                    option.actor = i;
                    option.value = j;
                }
            const auto* held = governors.GetGovernor(governor);
            if (held && governors.GetAssignedCity(held)) continue;
            for (const auto& city : player.GetCities()) {
                if (!governors.CanAssignGovernor(governor, Player::CityID(player.GetID(), city.GetID()), nullptr)) continue;
                const int id = static_cast<int>(city.GetID());
                auto& option = question.Add("ASSIGN_GOVERNOR", [&player, i, id] {
                    Operate(player, PlayerOperations::ASSIGN_GOVERNOR, {{GOVERNOR, i}, {PLAYER, static_cast<int>(player.GetID())}, {CITY, id}});
                });
                option.actor = i;
                option.value = id;
                option.x = city.GetX();
                option.y = city.GetY();
            }
        }
        if (question.IsEmpty()) return;
        Ask(player, question);
    }
}

void DecisionPolicy::ChooseCommemorations(Player::Instance& player) {
    const auto& eras = Game::Eras::Get();
    for (int round = 0; round < MAX_ROUNDS && eras.GetPlayerNumAllowedCommemorations(player.GetID()) > 0; ++round) {
        eastl::vector<CommemorationTypes, eastl::allocator> choices;
        eras.GetPlayerCommemorateChoices(player.GetID(), choices);
        Question question("commemoration");
        for (const auto choice : choices) {
            const int i = static_cast<int>(choice);
            Player::Operations::Request request;
            request.m_eType = PlayerOperations::COMMEMORATE;
            request.m_eInsertMode = Player::Operations::Request::EXCLUSIVE;
            request.EditParameters().SetVariant(COMMEMORATION, i);
            if (!Player::Operations::Manager::CanStart(player.GetID(), request, false, nullptr)) continue;
            question.Add(GetName(choice), [&player, i] { Operate(player, PlayerOperations::COMMEMORATE, {{COMMEMORATION, i}}); })
                .value = i;
        }
        if (question.IsEmpty()) return;
        Ask(player, question);
    }
}

void DecisionPolicy::ChooseActions(Player::Instance& player) {
    const auto& diplomacy = player.GetDiplomacy();
    const auto& people = Game::GreatPeople::Get();
    const auto& players = Context::Globals::GetPlayerManager();
    const int id = static_cast<int>(player.GetID());
    for (int round = 0; round < MAX_ROUNDS; ++round) {
        Question question("player_action");
        const auto consider = [&](const char* name, PlayerOperations::TypeHash type, int value, const Values& values) {
            question.Add(name, [&player, type, values] { Operate(player, type, values); }).value = value;
        };
        const int count = CountOf(Definitions::GetGreatPersonIndividualDefinitions());
        for (int i = 0; i < count; ++i)
            if (people.CanRecruitPerson(player.GetID(), GreatPersonIndividualTypes(i)))
                consider("RECRUIT_GREAT_PERSON", PlayerOperations::RECRUIT_GREAT_PERSON, i, {{PERSON, i}});
        for (const auto* other : players.GetAliveMinors())
            if (player.GetInfluence().GetTokensToGive() > 0 && player.GetInfluence().CanGiveTokensToPlayer(other->GetID()))
                consider("GIVE_INFLUENCE_TOKEN", PlayerOperations::GIVE_INFLUENCE_TOKEN, static_cast<int>(other->GetID()),
                         {{PLAYER, static_cast<int>(other->GetID())}});
        for (const auto* other : players.GetAliveMajors()) {
            const int target = static_cast<int>(other->GetID());
            // The heuristic strategy settles war and peace itself.
            if (target == id || m_strategists.count(id) || !diplomacy.HasMet(other->GetID())) continue;
            if (diplomacy.IsAtWarWith(other->GetID())) {
                if (!diplomacy.CanMakePeaceWith(other->GetID(), false, nullptr)) continue;
                // The heuristic strategy must agree to peace. The others always do.
                if (NameFor(*other) == "heuristic" && !m_offers.count({target, id})) {
                    if (!m_offers.count({id, target}))
                        question.Add("DIPLOMACY_MAKE_PEACE", [this, id, target] { m_offers.emplace(id, target); }).value = target;
                } else
                    consider("DIPLOMACY_MAKE_PEACE", PlayerOperations::MAKE_PEACE, target, {{PLAYER, id}, {PLAYER_TWO, target}});
            } else if (diplomacy.CanDeclareWarOn(other->GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr)) {
                consider("DIPLOMACY_DECLARE_WAR", PlayerOperations::DECLARE_WAR, target, {{PLAYER, id}, {PLAYER_TWO, target}});
            }
        }
        if (question.IsEmpty()) return;
        question.Add("PASS", [] {});
        if (Ask(player, question) + 1 == question.actions.size()) return;
    }
}

void DecisionPolicy::OrderCities(Player::Instance& player) {
    auto& manager = City::Commands::Manager::Edit();
    std::vector<unsigned> ids;
    for (const auto& city : player.GetCities()) ids.push_back(city.GetID());
    for (const unsigned id : ids) {
        if (const auto* city = player.EditCities().Find(IDType(id))) {
            Question question("city_combat");
            Around(city->GetLocation(), CITY_REACH, [&](int x, int y) {
                City::Commands::Request request;
                if (!manager.MakeRequest(CityCommands::RANGE_ATTACK, Settings({{X, x}, {Y, y}}), &request) ||
                    !manager.CanStart(city, nullptr, request, false, nullptr))
                    return;
                auto& option = question.Add("RANGED_ATTACK", [&player, city, request] {
                    Send(player, Messages::CityCommand(CityName(player, *city), request));
                });
                option.actor = option.city_id = id;
                option.x = x;
                option.y = y;
            });
            if (!question.IsEmpty()) {
                question.Add("PASS", [] {});
                Ask(player, question);
            }
        }
        Question question("city_economy");
        question.Add("OPEN_PURCHASES", [this, &player, id] { Purchase(player, id); }).actor = id;
        question.Add("PASS", [] {}).actor = id;
        Ask(player, question);
    }
}

void DecisionPolicy::Purchase(Player::Instance& player, unsigned id) {
    const auto* city = player.EditCities().Find(IDType(id));
    if (!city) return;
    auto& manager = City::Commands::Manager::Edit();
    Question question("city_purchases");
    const auto consider = [&](const char* name, Key kind, unsigned item, YieldTypes yield) {
        const int currency = static_cast<int>(Definitions::GetYieldDefinitions().At(static_cast<unsigned>(yield))->GetTypeHash());
        City::Commands::Request request;
        if (!manager.MakeRequest(CityCommands::PURCHASE, Settings({{kind, static_cast<int>(item)}, {YIELD, currency}}), &request) ||
            !manager.CanStart(city, nullptr, request, false, nullptr))
            return;
        auto& option = question.Add(name, [&player, city, request] {
            Send(player, Messages::CityCommand(CityName(player, *city), request));
        });
        option.actor = option.city_id = id;
        option.currency = yield == YieldTypes::OLD_YIELD_GOLD ? "gold" : "faith";
    };
    const auto& units = Definitions::GetUnitDefinitions();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (const auto yield : {YieldTypes::OLD_YIELD_GOLD, YieldTypes::OLD_YIELD_FAITH}) {
        for (unsigned i = 0; i < units.GetCount(); ++i) consider(GetName(UnitTypes(i)), UNIT, units.At(i)->GetTypeHash(), yield);
        for (unsigned i = 0; i < buildings.GetCount(); ++i)
            consider(GetName(BuildingTypes(i)), BUILDING, buildings.At(i)->GetTypeHash(), yield);
    }
    question.Add("BACK", [] {}).actor = id;
    Ask(player, question);
}

void DecisionPolicy::ChooseProduction(Player::Instance& player) {
    using City::Operations::Build;
    for (auto& city : player.EditCities()) {
        const auto& queue = city.EditBuildQueue();
        if (!queue.IsEmpty()) continue;
        Question question("production");
        const auto add = [&](const char* name, const City::Operations::Request& request) -> Option& {
            auto& option = question.Add(name, [&player, &city, request] {
                Send(player, Messages::CityOperation(CityName(player, city), request));
            });
            option.actor = option.city_id = city.GetID();
            option.origin_x = city.GetX();
            option.origin_y = city.GetY();
            return option;
        };
        const auto consider = [&](auto type) {
            City::Operations::Request request;
            if (!Build::MakeRequest(type, &request) || !CanBuild(queue, request)) return;
            add(GetName(type), request).value = static_cast<int>(type);
        };
        // One answer for each place it can go.
        const auto place = [&](auto type, auto describe) {
            Around(city.GetLocation(), CITY_REACH, [&](int x, int y) {
                City::Operations::Request request;
                if (!Build::MakeRequest(type, PlotCoord(x, y), &request) || !CanBuild(queue, request)) return;
                auto& option = add(GetName(type), request);
                option.value = static_cast<int>(type);
                option.x = x;
                option.y = y;
                describe(option, *World().GetPlot(x, y));
            });
        };
        const int units = CountOf(Definitions::GetUnitDefinitions());
        for (int i = 0; i < units; ++i) consider(UnitTypes(i));
        const auto& buildings = Definitions::GetBuildingDefinitions();
        for (int i = 0; i < CountOf(buildings); ++i) {
            if (buildings.At(static_cast<unsigned>(i))->IsRequiresPlacement()) place(BuildingTypes(i), [](Option&, const Map::Plot::Instance&) {});
            else consider(BuildingTypes(i));
        }
        const int districts = CountOf(Definitions::GetDistrictDefinitions());
        for (int i = 0; i < districts; ++i)
            place(DistrictTypes(i), [&](Option& option, const Map::Plot::Instance& plot) {
                int sum = 0;
                for (int yield = 0; yield < static_cast<int>(YieldTypes::OLD_NUM_YIELD_TYPES); ++yield)
                    sum += plot.GetAdjacencyYield(player.GetID(), IDType(city.GetID()), DistrictTypes(i), YieldTypes(yield));
                option.adjacency = sum;
            });
        const int projects = CountOf(Definitions::GetProjectDefinitions());
        for (int i = 0; i < projects; ++i) consider(ProjectTypes(i));
        if (!question.IsEmpty()) Ask(player, question);
    }
}

void DecisionPolicy::OrderUnit(Player::Instance& player, unsigned id) {
    auto* unit = player.EditUnits().Find(IDType(id));
    const PlotCoord origin = unit->GetLocation();
    const auto name = Player::ComponentID(player.GetID(), id, Player::ComponentID::UNIT);
    Question question("unit");
    const auto add = [&](const char* title, const Unit::Operations::Request& request) -> Option& {
        auto& option = question.Add(title, [&player, name, request] {
            Messages::UnitOperation message;
            message.Init(name, request, Unit::Operations::CLEAR);
            Send(player, message);
        });
        option.actor = id;
        option.origin_x = origin.x;
        option.origin_y = origin.y;
        return option;
    };
    const auto at = [](Option& option, int x, int y) {
        option.x = x;
        option.y = y;
    };

    for (const auto& order : HERE) {
        Unit::Operations::Request request;
        if (!MakeOrder(*unit, order.type, {{X, origin.x}, {Y, origin.y}}, request)) continue;
        auto& option = add(order.name, request);
        if (order.type == TypeHash::FOUND_CITY) option.fresh_water = World().GetPlot(origin)->IsFreshWater();
    }
    const auto& operations = Unit::Operations::Manager::Get();
    Around(origin, 1, [&](int x, int y) {
        if (PlotCoord(x, y) == origin) return;
        Unit::Operations::Request request;
        if (MakeOrder(*unit, TypeHash::MOVE_TO, {{X, x}, {Y, y}}, request)) {
            auto& option = add("move", request);
            at(option, x, y);
            option.unrevealed_neighbors = Hidden(player, x, y);
            const auto improvement = World().GetPlot(x, y)->GetImprovementType();
            option.goody_hut = improvement != ImprovementTypes(-1) && Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement))->IsGoody();
        }
        Policies::Number health;
        if (unit->GetCombat(false) <= 0 || !FindEnemy(player, x, y, health)) return;
        const auto attack = Unit::Operations::MoveTo::MakeRequest(x, y, ATTACK);
        if (!operations.CanStart(unit, attack, nullptr, false, nullptr)) return;
        auto& option = add("ATTACK", attack);
        at(option, x, y);
        option.target_health = health;
    });
    if (unit->GetRange() > 0)
        Around(origin, unit->GetRange(), [&](int x, int y) {
            Unit::Operations::Request request;
            Policies::Number health;
            if (!FindEnemy(player, x, y, health) || !MakeOrder(*unit, TypeHash::RANGE_ATTACK, {{X, x}, {Y, y}}, request)) return;
            auto& option = add("RANGED_ATTACK", request);
            at(option, x, y);
            option.target_health = health;
        });
    if (unit->GetBuildCharges() > 0) {
        const auto& improvements = Definitions::GetImprovementDefinitions();
        for (unsigned i = 0; i < improvements.GetCount(); ++i) {
            Unit::Operations::Request request;
            if (!MakeOrder(*unit, TypeHash::BUILD_IMPROVEMENT,
                           {{X, origin.x}, {Y, origin.y}, {IMPROVEMENT, static_cast<int>(improvements.At(i)->GetTypeHash())}}, request))
                continue;
            auto& option = add("BUILD_IMPROVEMENT", request);
            option.value = i;
            at(option, origin.x, origin.y);
        }
    }
    if (unit->GetDefinition()->IsMakeTradeRoute())
        for (const auto* other : Context::Globals::GetPlayerManager().GetAlive())
            for (const auto& city : other->GetCities()) {
                Unit::Operations::Request request;
                if (MakeOrder(*unit, TypeHash::MAKE_TRADE_ROUTE,
                              {{X, city.GetX()}, {Y, city.GetY()}, {X1, origin.x}, {Y1, origin.y}}, request))
                    at(add("MAKE_TRADE_ROUTE", request), city.GetX(), city.GetY());
            }

    auto& commands = Unit::Commands::Manager::Edit();
    const auto command = [&](const char* title, UnitCommands::TypeHash type, int value, const Values& values) {
        Unit::Commands::Request request;
        if (!commands.MakeRequest(type, Settings(values), &request) || !commands.CanStart(unit, request, false, nullptr)) return;
        auto& option = question.Add(title, [&player, name, request] {
            Messages::UnitCommand message;
            message.Init(name, request);
            Send(player, message);
        });
        option.actor = id;
        option.value = value;
    };
    const int promotions = CountOf(Definitions::GetUnitPromotionDefinitions());
    for (int i = 0; i < promotions; ++i) command("PROMOTE", UnitCommands::PROMOTE, i, {{PROMOTION, i}});
    for (const auto& entry : COMMANDS) command(entry.name, entry.type, -1, {});
    if (!question.IsEmpty()) Ask(player, question);
}

void DecisionPolicy::OrderUnits(Player::Instance& player) {
    std::map<unsigned, int> orders;
    for (;;) {
        Question question("unit_selection");
        std::vector<unsigned> ids;
        // An order can remove any unit.
        for (const auto& unit : player.GetUnits()) {
            const unsigned id = unit.GetID();
            if (unit.IsDead() || unit.IsDelayedDeath() || !unit.IsReadyToMove() || orders[id] == MAX_ORDERS) continue;
            auto& option = question.Add(GetName(unit.GetType()), [] {});
            option.actor = id;
            option.x = unit.GetX();
            option.y = unit.GetY();
            ids.push_back(id);
        }
        if (ids.empty()) return;
        const unsigned id = ids[Ask(player, question)];
        ++orders[id];
        OrderUnit(player, id);
    }
}

void DecisionPolicy::TakeHeuristicTurn(Player::Instance& player) {
    using Policies::Heuristic::Command;
    const int id = static_cast<int>(player.GetID());
    const unsigned long long seed = m_state + static_cast<unsigned long long>(id);
    auto& strategist = m_strategists.try_emplace(id, Strategist{Policies::Heuristic::Player(seed), {}}).first->second;
    ChooseBeliefs(player);
    ChooseGovernors(player);
    ChooseCommemorations(player);
    ChooseActions(player);
    bool left = false;
    for (int count = 0; count < MAX_HEURISTIC_ORDERS; ++count) {
        const HeuristicView view(player, strategist.memory, m_offers);
        const auto command = strategist.strategy.Choose(view);
        if (!command || command->kind == Command::END_TURN) return;
        const bool other = command->kind == Command::OTHER;
        // Stop if nothing here can settle what it left.
        if (other && left) return;
        left = other;
        if (other) {
            ChooseResearch(player);
            ChooseGovernment(player);
            ChooseProduction(player);
            continue;
        }
        const auto number = [](int value) { return " " + std::to_string(value); };
        m_write(("order" + number(command->kind) + " by" + number(command->actor) + " at" + number(command->plot) + " on" +
                 number(command->target)).c_str());
        view.Give(*command);
        const int enemy = strategist.strategy.GetNextEnemy();
        if (enemy != Policies::Heuristic::NONE && view.Denounce(enemy)) m_write(("denounce" + number(enemy)).c_str());
    }
}

void DecisionPolicy::TakeTurn(Player::Instance& player) {
    // An offer of peace stands until the next turn of the player who made it.
    const int id = static_cast<int>(player.GetID());
    m_offers.erase(m_offers.lower_bound({id, 0}), m_offers.lower_bound({id + 1, 0}));
    if (NameFor(player) == "heuristic") return TakeHeuristicTurn(player);
    ChooseResearch(player);
    ChooseGovernment(player);
    ChooseBeliefs(player);
    ChooseGovernors(player);
    ChooseCommemorations(player);
    ChooseActions(player);
    OrderCities(player);
    OrderUnits(player);
    // Cities founded just now need something to build too.
    ChooseProduction(player);
}

} // namespace Play
