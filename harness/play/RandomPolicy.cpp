#include "Play.hpp"

#include <cstdio>
#include <initializer_list>
#include <utility>
#include <vector>

#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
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
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace Play {
namespace {

using namespace GameCore;
using Unit::Operations::Types::TypeHash;
namespace CityCommands = City::Commands::Types;
namespace PlayerOperations = Player::Operations::Types;
namespace UnitCommands = Unit::Commands::Types;

// How many orders one unit gets in one turn before it must stop.
constexpr int MAX_ORDERS = 8;
// How far from a city to look for places to build or attack.
constexpr int CITY_REACH = 3;

// Names of the values in an order, as GameCore hashes them.
enum Key : unsigned {
    X = 0x53777b05u,
    Y = 0x4a6c4a44u,
    X1 = 0x24704b93u,
    Y1 = 0x3d6b7ad2u,
    IMPROVEMENT = 0xcbcb6fb5u,
    PROMOTION = 0xc8b78a39u,
    BUILDING = 0xb5361112u,
    UNIT = 0x8ec26d13u,
    YIELD = 0x2b8aba02u,
    TECH = 0x14b7f8a8u,
    CIVIC = 0xa60f82f4u,
    BELIEF = 0xa44b2907u,
    PLAYER = 0x0483191cu,
    PLAYER_TWO = 0x6f25158bu,
    PERSON = 0x385fc342u,
    GOVERNOR = 0xaf5e1625u,
    GOVERNOR_PROMOTION = 0x6d4bd4eau,
    CITY = 0xe5f2cf9bu,
};
using Values = std::vector<std::pair<Key, int>>;

// The hash of BELIEF_CLASS_PANTHEON.
constexpr unsigned PANTHEON = 0x7fa7256eu;

// Orders whose only setting is a place on the map.
constexpr TypeHash UNIT_ORDERS[] = {
    TypeHash::MOVE_TO, TypeHash::RANGE_ATTACK, TypeHash::PILLAGE, TypeHash::PILLAGE_ROUTE, TypeHash::COASTAL_RAID,
    TypeHash::HARVEST_RESOURCE, TypeHash::REMOVE_FEATURE, TypeHash::PLANT_FOREST, TypeHash::REPAIR, TypeHash::REPAIR_ROUTE,
    TypeHash::BUILD_ROUTE, TypeHash::FORTIFY, TypeHash::HEAL, TypeHash::ALERT, TypeHash::SKIP_TURN,
    TypeHash::SWAP_UNITS, TypeHash::CONVERT_BARBARIANS, TypeHash::SPREAD_RELIGION, TypeHash::REMOVE_HERESY,
    TypeHash::LAUNCH_INQUISITION, TypeHash::EVANGELIZE_BELIEF, TypeHash::RELIGIOUS_HEAL, TypeHash::FOUND_RELIGION,
    TypeHash::EXCAVATE, TypeHash::DESIGNATE_PARK, TypeHash::AIR_ATTACK, TypeHash::REST_REPAIR,
    TypeHash::CLEAR_CONTAMINATION, TypeHash::TOURISM_BOMB, TypeHash::SPY_COUNTERSPY,
};

// Orders to a unit that need no setting.
constexpr UnitCommands::TypeHash UNIT_COMMANDS[] = {
    UnitCommands::UPGRADE, UnitCommands::ACTIVATE_GREAT_PERSON, UnitCommands::PLUNDER_TRADE_ROUTE,
    UnitCommands::DISTRICT_PRODUCTION, UnitCommands::WONDER_PRODUCTION, UnitCommands::CONDEMN_HERETIC,
};

// Places to try, relative to the unit. Six of them touch it, depending on its row.
constexpr int NEAR[][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

::Data::TypedVariantMap Settings(const Values& values) {
    ::Data::TypedVariantMap settings;
    for (const auto& value : values) settings.SetVariant(value.first, value.second);
    return settings;
}

bool MakeOrder(const Unit::Instance& unit, TypeHash type, const Values& values, Unit::Operations::Request& request) {
    const auto& manager = Unit::Operations::Manager::Get();
    return manager.MakeRequest(type, Settings(values), &request) && manager.CanStart(&unit, request, nullptr, false, nullptr);
}

void Operate(Player::Instance& player, PlayerOperations::TypeHash type, const Values& values) {
    Player::Operations::Request request;
    request.m_eType = type;
    request.m_eInsertMode = Player::Operations::Request::EXCLUSIVE;
    for (const auto& value : values) request.EditParameters().SetVariant(value.first, value.second);
    Send(player, Messages::PlayerOperation(player.GetID(), request));
}

Player::ComponentID Name(const Player::Instance& player, const City::Instance& city) {
    return Player::ComponentID(player.GetID(), city.GetID(), Player::ComponentID::CITY);
}

} // namespace

unsigned RandomPolicy::Pick(unsigned count) {
    // splitmix64
    unsigned long long z = m_state += 0x9e3779b97f4a7c15ull;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    return static_cast<unsigned>((z ^ (z >> 31)) % count);
}

void RandomPolicy::ChooseResearch(Player::Instance& player) {
    char line[96];
    const auto& techs = player.EditTechs();
    if (techs.GetResearchingTech() == TechTypes(-1)) {
        std::vector<int> choices;
        const int count = static_cast<int>(Definitions::GetTechnologyDefinitions().GetCount());
        for (int i = 0; i < count; ++i)
            if (techs.CanResearch(TechTypes(i))) choices.push_back(i);
        if (!choices.empty()) {
            const int tech = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order research %d of %zu", tech, choices.size());
            m_write(line);
            Operate(player, PlayerOperations::RESEARCH, {{TECH, tech}});
        }
    }
    const auto& culture = player.EditCulture();
    if (culture.GetProgressingCivic() == CivicTypes(-1)) {
        std::vector<int> choices;
        const int count = static_cast<int>(Definitions::GetCivicDefinitions().GetCount());
        for (int i = 0; i < count; ++i)
            if (culture.CanProgress(CivicTypes(i))) choices.push_back(i);
        if (!choices.empty()) {
            const int civic = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order civic %d of %zu", civic, choices.size());
            m_write(line);
            Operate(player, PlayerOperations::PROGRESS_CIVIC, {{CIVIC, civic}});
        }
    }
}

void RandomPolicy::ChooseGovernment(Player::Instance& player) {
    using Messages::CivicsCommand;
    const auto& culture = player.EditCulture();
    char line[96];
    std::vector<int> choices;
    if (culture.CanChangeGovernmentAtAll()) {
        const int count = static_cast<int>(Definitions::GetGovernmentDefinitions().GetCount());
        for (int i = 0; i < count; ++i)
            if (GovernmentTypes(i) != culture.GetCurrentGovernment() && culture.IsGovernmentUnlocked(GovernmentTypes(i)) &&
                culture.CanChangeGovernment(GovernmentTypes(i)))
                choices.push_back(i);
        // One time in four, so that a government lasts a while.
        if (!choices.empty() && (culture.GetNumPolicySlots() == 0 || Pick(4) == 0)) {
            const int government = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order government %d of %zu", government, choices.size());
            m_write(line);
            Send(player, CivicsCommand(player.GetID(), CivicsCommand::CHANGE_GOVERNMENT, government, -1));
        }
    }
    const int policies = static_cast<int>(Definitions::GetPolicyDefinitions().GetCount());
    for (int slot = 0; slot < culture.GetNumPolicySlots(); ++slot) {
        if (culture.GetSlotPolicy(slot) != PolicyTypes(-1)) continue;
        choices.clear();
        for (int i = 0; i < policies; ++i)
            if (culture.IsPolicyUnlocked(PolicyTypes(i)) && culture.CanSlotPolicy(PolicyTypes(i), slot)) choices.push_back(i);
        if (choices.empty()) continue;
        const int policy = choices[Pick(static_cast<unsigned>(choices.size()))];
        std::snprintf(line, sizeof line, "order policy %d slot %d of %zu", policy, slot, choices.size());
        m_write(line);
        Send(player, CivicsCommand(player.GetID(), CivicsCommand::ENACT_POLICY, policy, slot));
    }
}

void RandomPolicy::ChooseBeliefs(Player::Instance& player) {
    const auto& religion = Game::Religion::Get();
    if (!player.GetReligion().CanCreatePantheon(true) || !religion.CanFoundPantheonThisTurn(player.GetID())) return;
    std::vector<int> choices;
    const auto& beliefs = Definitions::GetBeliefDefinitions();
    for (unsigned i = 0; i < beliefs.GetCount(); ++i)
        if (beliefs.At(i)->GetBeliefClassTypeHash() == PANTHEON && !religion.IsInSomePantheon(BeliefTypes(i)))
            choices.push_back(static_cast<int>(i));
    if (choices.empty()) return;
    const int belief = choices[Pick(static_cast<unsigned>(choices.size()))];
    char line[96];
    std::snprintf(line, sizeof line, "order pantheon %d of %zu", belief, choices.size());
    m_write(line);
    Operate(player, PlayerOperations::FOUND_PANTHEON, {{BELIEF, belief}});
}

void RandomPolicy::ChooseGovernors(Player::Instance& player) {
    struct Choice {
        PlayerOperations::TypeHash type;
        Values values;
    };
    const auto& governors = Player::Governors::Get(player.GetID());
    const int count = static_cast<int>(Definitions::GetGovernorDefinitions().GetCount());
    const int promotions = static_cast<int>(Definitions::GetGovernorPromotionDefinitions().GetCount());
    // Each round spends a title or sends a governor to a city.
    for (int round = 0; round < 3; ++round) {
        std::vector<Choice> choices;
        for (int i = 0; i < count; ++i) {
            const auto governor = GovernorTypes(i);
            if (governors.CanAppoint() && governors.CanAppointGovernor(governor))
                choices.push_back({PlayerOperations::APPOINT_GOVERNOR, {{GOVERNOR, i}}});
            if (!governors.HasGovernor(governor)) continue;
            if (governors.CanPromote() && governors.CanPromoteGovernor(governor))
                for (int j = 0; j < promotions; ++j)
                    if (governors.CanEarnPromotion(governor, GovernorPromotionTypes(j)))
                        choices.push_back({PlayerOperations::PROMOTE_GOVERNOR, {{GOVERNOR, i}, {GOVERNOR_PROMOTION, j}}});
            const auto* held = governors.GetGovernor(governor);
            if (held && governors.GetAssignedCity(held)) continue;
            for (const auto& city : player.GetCities())
                if (governors.CanAssignGovernor(governor, Player::CityID(player.GetID(), city.GetID()), nullptr))
                    choices.push_back({PlayerOperations::ASSIGN_GOVERNOR,
                                       {{GOVERNOR, i}, {PLAYER, static_cast<int>(player.GetID())}, {CITY, static_cast<int>(city.GetID())}}});
        }
        if (choices.empty()) return;
        const Choice& choice = choices[Pick(static_cast<unsigned>(choices.size()))];
        char line[128];
        std::snprintf(line, sizeof line, "order governor %d does %u with %d of %zu", choice.values[0].second,
                      static_cast<unsigned>(choice.type), choice.values.back().second, choices.size());
        m_write(line);
        Operate(player, choice.type, choice.values);
    }
}

void RandomPolicy::ChooseGreatPeople(Player::Instance& player) {
    const auto& people = Game::GreatPeople::Get();
    const int count = static_cast<int>(Definitions::GetGreatPersonIndividualDefinitions().GetCount());
    for (int i = 0; i < count; ++i) {
        const auto person = GreatPersonIndividualTypes(i);
        if (!people.CanRecruitPerson(player.GetID(), person)) continue;
        const bool reject = people.CanRejectPerson(player.GetID(), person) && Pick(4) == 0;
        char line[96];
        std::snprintf(line, sizeof line, "order person %d %s", i, reject ? "reject" : "recruit");
        m_write(line);
        Operate(player, reject ? PlayerOperations::REJECT_GREAT_PERSON : PlayerOperations::RECRUIT_GREAT_PERSON, {{PERSON, i}});
    }
}

void RandomPolicy::ChooseDiplomacy(Player::Instance& player) {
    const auto& diplomacy = player.GetDiplomacy();
    const int id = static_cast<int>(player.GetID());
    char line[96];
    for (const auto* other : Context::Globals::GetPlayerManager().GetAliveMinors()) {
        if (!player.GetInfluence().CanGiveTokensToPlayer(other->GetID())) continue;
        std::snprintf(line, sizeof line, "order envoy to %d", static_cast<int>(other->GetID()));
        m_write(line);
        Operate(player, PlayerOperations::GIVE_INFLUENCE_TOKEN, {{PLAYER, static_cast<int>(other->GetID())}});
    }
    for (const auto* other : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        const int target = static_cast<int>(other->GetID());
        if (target == id || !diplomacy.HasMet(other->GetID()) || Pick(20) != 0) continue;
        const bool war = diplomacy.IsAtWarWith(other->GetID());
        if (war ? !diplomacy.CanMakePeaceWith(other->GetID(), false, nullptr)
                : !diplomacy.CanDeclareWarOn(other->GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr))
            continue;
        std::snprintf(line, sizeof line, "order %s with %d", war ? "peace" : "war", target);
        m_write(line);
        Operate(player, war ? PlayerOperations::MAKE_PEACE : PlayerOperations::DECLARE_WAR, {{PLAYER, id}, {PLAYER_TWO, target}});
    }
}

void RandomPolicy::ChooseProduction(Player::Instance& player) {
    using City::Operations::Build;
    using Requests = std::vector<City::Operations::Request>;
    const auto& map = *Context::Globals::GetMap();
    for (auto& city : player.EditCities()) {
        const auto& queue = city.EditBuildQueue();
        if (!queue.IsEmpty()) continue;
        // One entry for each thing to build, with every place it can go.
        std::vector<Requests> choices;
        const auto consider = [&](auto type) {
            City::Operations::Request request;
            if (Build::MakeRequest(type, &request) && queue.CanProduce(request, false, nullptr)) choices.push_back({request});
        };
        const auto place = [&](auto type) {
            Requests requests;
            for (int y = city.GetY() - CITY_REACH; y <= city.GetY() + CITY_REACH; ++y)
                for (int x = city.GetX() - CITY_REACH; x <= city.GetX() + CITY_REACH; ++x) {
                    City::Operations::Request request;
                    if (map.IsPlot(x, y) && Build::MakeRequest(type, PlotCoord(x, y), &request) &&
                        queue.CanProduce(request, false, nullptr))
                        requests.push_back(request);
                }
            if (!requests.empty()) choices.push_back(requests);
        };
        const int units = static_cast<int>(Definitions::GetUnitDefinitions().GetCount());
        for (int i = 0; i < units; ++i) consider(UnitTypes(i));
        const auto& buildings = Definitions::GetBuildingDefinitions();
        for (unsigned i = 0; i < buildings.GetCount(); ++i) {
            if (buildings.At(i)->IsRequiresPlacement()) place(BuildingTypes(i));
            else consider(BuildingTypes(i));
        }
        const int districts = static_cast<int>(Definitions::GetDistrictDefinitions().GetCount());
        for (int i = 0; i < districts; ++i) place(DistrictTypes(i));
        const int projects = static_cast<int>(Definitions::GetProjectDefinitions().GetCount());
        for (int i = 0; i < projects; ++i) consider(ProjectTypes(i));
        if (choices.empty()) continue;
        const Requests& places = choices[Pick(static_cast<unsigned>(choices.size()))];
        const auto& request = places[places.size() == 1 ? 0 : Pick(static_cast<unsigned>(places.size()))];
        Send(player, Messages::CityOperation(Name(player, city), request));
        char line[96];
        std::snprintf(line, sizeof line, "order build city %u builds %u of %zu in %zu places", city.GetID(),
                      queue.GetCurrentProductionTypeHash(), choices.size(), places.size());
        m_write(line);
    }
}

void RandomPolicy::OrderCities(Player::Instance& player) {
    auto& manager = City::Commands::Manager::Edit();
    const auto& map = *Context::Globals::GetMap();
    std::vector<unsigned> ids;
    for (const auto& city : player.GetCities()) ids.push_back(city.GetID());
    for (const unsigned id : ids) {
        const auto* city = player.EditCities().Find(IDType(id));
        if (!city) continue;
        struct Choice {
            const char* name;
            int what, where;
            City::Commands::Request request;
        };
        std::vector<Choice> choices;
        const auto consider = [&](const char* name, CityCommands::TypeHash type, int what, int where, const Values& values) {
            Choice choice{name, what, where, {}};
            if (manager.MakeRequest(type, Settings(values), &choice.request) &&
                manager.CanStart(city, nullptr, choice.request, false, nullptr))
                choices.push_back(choice);
        };
        for (int y = city->GetY() - CITY_REACH; y <= city->GetY() + CITY_REACH; ++y)
            for (int x = city->GetX() - CITY_REACH; x <= city->GetX() + CITY_REACH; ++x)
                if (map.IsPlot(x, y)) consider("attacks", CityCommands::RANGE_ATTACK, x, y, {{X, x}, {Y, y}});
        // Buying everything at once would leave no gold for upkeep.
        if (choices.empty() && Pick(4) == 0) {
            const auto& units = Definitions::GetUnitDefinitions();
            const auto& buildings = Definitions::GetBuildingDefinitions();
            for (const auto yield : {YieldTypes::OLD_YIELD_GOLD, YieldTypes::OLD_YIELD_FAITH}) {
                const int currency = static_cast<int>(Definitions::GetYieldDefinitions().At(static_cast<unsigned>(yield))->GetTypeHash());
                for (unsigned i = 0; i < units.GetCount(); ++i)
                    consider("buys", CityCommands::PURCHASE, static_cast<int>(i), static_cast<int>(yield),
                             {{UNIT, static_cast<int>(units.At(i)->GetTypeHash())}, {YIELD, currency}});
                for (unsigned i = 0; i < buildings.GetCount(); ++i)
                    consider("buys building", CityCommands::PURCHASE, static_cast<int>(i), static_cast<int>(yield),
                             {{BUILDING, static_cast<int>(buildings.At(i)->GetTypeHash())}, {YIELD, currency}});
            }
        }
        if (choices.empty()) continue;
        const Choice& choice = choices[Pick(static_cast<unsigned>(choices.size()))];
        char line[128];
        std::snprintf(line, sizeof line, "order city %u %s %d %d of %zu", id, choice.name, choice.what, choice.where, choices.size());
        m_write(line);
        Send(player, Messages::CityCommand(Name(player, *city), choice.request));
    }
}

void RandomPolicy::CommandUnits(Player::Instance& player) {
    auto& manager = Unit::Commands::Manager::Edit();
    const auto& promotions = Definitions::GetUnitPromotionDefinitions();
    std::vector<unsigned> ids;
    for (const auto& unit : player.GetUnits()) ids.push_back(unit.GetID());
    for (const unsigned id : ids) {
        const auto* unit = player.EditUnits().Find(IDType(id));
        if (!unit || unit->IsDead()) continue;
        struct Choice {
            UnitCommands::TypeHash type;
            int setting;
            Unit::Commands::Request request;
        };
        std::vector<Choice> choices;
        const auto consider = [&](UnitCommands::TypeHash type, int setting, const Values& values) {
            Choice choice{type, setting, {}};
            if (manager.MakeRequest(type, Settings(values), &choice.request) &&
                manager.CanStart(unit, choice.request, false, nullptr))
                choices.push_back(choice);
        };
        for (unsigned i = 0; i < promotions.GetCount(); ++i)
            consider(UnitCommands::PROMOTE, static_cast<int>(i), {{PROMOTION, static_cast<int>(i)}});
        for (const auto type : UNIT_COMMANDS) consider(type, -1, {});
        if (choices.empty()) continue;
        const Choice& choice = choices[Pick(static_cast<unsigned>(choices.size()))];
        char line[128];
        std::snprintf(line, sizeof line, "order unit %u commands %u setting %d of %zu", id, static_cast<unsigned>(choice.type),
                      choice.setting, choices.size());
        m_write(line);
        Messages::UnitCommand message;
        message.Init(Player::ComponentID(player.GetID(), id, Player::ComponentID::UNIT), choice.request);
        Send(player, message);
    }
}

void RandomPolicy::OrderUnits(Player::Instance& player) {
    const auto& improvements = Definitions::GetImprovementDefinitions();
    std::vector<unsigned> ids;
    for (const auto& unit : player.GetUnits()) ids.push_back(unit.GetID());
    char line[96];
    for (const unsigned id : ids) {
        for (int order = 0; order < MAX_ORDERS; ++order) {
            // An order can remove the unit.
            auto* unit = player.EditUnits().Find(IDType(id));
            if (!unit || unit->IsDead() || !unit->IsReadyToMove()) break;
            struct Choice {
                TypeHash type;
                int x, y;
                Unit::Operations::Request request;
            };
            std::vector<Choice> choices;
            const auto consider = [&](TypeHash type, int x, int y, const Values& values) {
                Choice choice{type, x, y, {}};
                if (MakeOrder(*unit, type, values, choice.request)) choices.push_back(choice);
            };
            const auto consider_place = [&](TypeHash type, int x, int y) { consider(type, x, y, {{X, x}, {Y, y}}); };
            const int x = unit->GetX(), y = unit->GetY();
            consider_place(TypeHash::FOUND_CITY, x, y);
            if (choices.empty() && order == MAX_ORDERS - 1) consider_place(TypeHash::SKIP_TURN, x, y);
            if (choices.empty() && unit->GetBuildCharges() > 0)
                for (unsigned i = 0; i < improvements.GetCount(); ++i)
                    consider(TypeHash::BUILD_IMPROVEMENT, static_cast<int>(i), 0,
                             {{X, x}, {Y, y}, {IMPROVEMENT, static_cast<int>(improvements.At(i)->GetTypeHash())}});
            if (choices.empty())
                for (const auto* other : Context::Globals::GetPlayerManager().GetAlive())
                    for (const auto& city : other->GetCities()) {
                        consider(TypeHash::MAKE_TRADE_ROUTE, city.GetX(), city.GetY(),
                                 {{X, city.GetX()}, {Y, city.GetY()}, {X1, x}, {Y1, y}});
                        consider_place(TypeHash::SPY_TRAVEL_NEW_CITY, city.GetX(), city.GetY());
                    }
            if (choices.empty())
                for (const TypeHash type : UNIT_ORDERS)
                    for (const auto& offset : NEAR) consider_place(type, x + offset[0], y + offset[1]);
            if (choices.empty()) break;
            const Choice& choice = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order unit %u does %u at %d %d of %zu", id, static_cast<unsigned>(choice.type),
                          choice.x, choice.y, choices.size());
            m_write(line);
            Messages::UnitOperation message;
            message.Init(Player::ComponentID(player.GetID(), id, Player::ComponentID::UNIT), choice.request, Unit::Operations::CLEAR);
            Send(player, message);
        }
    }
}

void RandomPolicy::TakeTurn(Player::Instance& player) {
    ChooseResearch(player);
    ChooseGovernment(player);
    ChooseBeliefs(player);
    ChooseGovernors(player);
    ChooseGreatPeople(player);
    ChooseDiplomacy(player);
    OrderCities(player);
    CommandUnits(player);
    OrderUnits(player);
    // Cities founded just now need something to build too.
    ChooseProduction(player);
}

} // namespace Play
