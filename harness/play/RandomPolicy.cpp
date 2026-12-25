#include "Play.hpp"

#include <cstdio>
#include <vector>

#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace Play {
namespace {

using namespace GameCore;
using Unit::Operations::Types::TypeHash;

// How many orders one unit gets in one turn before it must stop.
constexpr int MAX_ORDERS = 8;

// Orders whose only setting is a place on the map.
constexpr TypeHash UNIT_ORDERS[] = {
    TypeHash::MOVE_TO, TypeHash::RANGE_ATTACK, TypeHash::PILLAGE, TypeHash::PILLAGE_ROUTE, TypeHash::COASTAL_RAID,
    TypeHash::HARVEST_RESOURCE, TypeHash::REMOVE_FEATURE, TypeHash::REPAIR, TypeHash::FORTIFY, TypeHash::HEAL,
    TypeHash::SKIP_TURN,
};

// Places to try, relative to the unit. Six of them touch it, depending on its row.
constexpr int NEAR[][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1}};

bool MakeOrder(const Unit::Instance& unit, TypeHash type, int x, int y, Unit::Operations::Request& request) {
    const auto& manager = Unit::Operations::Manager::Get();
    ::Data::TypedVariantMap place;
    place.SetVariant(0x53777b05u, x); // PARAM_X
    place.SetVariant(0x4a6c4a44u, y); // PARAM_Y
    return manager.MakeRequest(type, place, &request) && manager.CanStart(&unit, request, nullptr, false, nullptr);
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
    auto& techs = player.EditTechs();
    if (techs.GetResearchingTech() == TechTypes(-1)) {
        std::vector<TechTypes> choices;
        const int count = static_cast<int>(Definitions::GetTechnologyDefinitions().GetCount());
        for (int i = 0; i < count; ++i)
            if (techs.CanResearch(TechTypes(i))) choices.push_back(TechTypes(i));
        if (!choices.empty()) {
            const TechTypes tech = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order research %d of %zu", static_cast<int>(tech), choices.size());
            m_write(line);
            techs.SetResearchingTech(tech, Player::Techs::EXCLUSIVE);
        }
    }
    auto& culture = player.EditCulture();
    if (culture.GetProgressingCivic() == CivicTypes(-1)) {
        std::vector<CivicTypes> choices;
        const int count = static_cast<int>(Definitions::GetCivicDefinitions().GetCount());
        for (int i = 0; i < count; ++i)
            if (culture.CanProgress(CivicTypes(i))) choices.push_back(CivicTypes(i));
        if (!choices.empty()) {
            const CivicTypes civic = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order civic %d of %zu", static_cast<int>(civic), choices.size());
            m_write(line);
            culture.SetProgressingCivic(civic, Player::Culture::EXCLUSIVE);
        }
    }
}

void RandomPolicy::ChooseProduction(Player::Instance& player) {
    using City::Operations::Build;
    for (auto& city : player.EditCities()) {
        auto& queue = city.EditBuildQueue();
        if (!queue.IsEmpty()) continue;
        std::vector<City::Operations::Request> choices;
        const auto consider = [&](auto type) {
            City::Operations::Request request;
            if (Build::MakeRequest(type, &request) && queue.CanProduce(request, false, nullptr)) choices.push_back(request);
        };
        const int units = static_cast<int>(Definitions::GetUnitDefinitions().GetCount());
        for (int i = 0; i < units; ++i) consider(UnitTypes(i));
        const int buildings = static_cast<int>(Definitions::GetBuildingDefinitions().GetCount());
        for (int i = 0; i < buildings; ++i) consider(BuildingTypes(i));
        if (choices.empty()) continue;
        const unsigned choice = Pick(static_cast<unsigned>(choices.size()));
        const bool added = queue.Add(choices[choice]);
        char line[96];
        std::snprintf(line, sizeof line, "order build city %u builds %u of %zu result %d", city.GetID(),
                      queue.GetCurrentProductionTypeHash(), choices.size(), added);
        m_write(line);
    }
}

void RandomPolicy::OrderUnits(Player::Instance& player) {
    std::vector<unsigned> ids;
    for (const auto& unit : player.GetUnits()) ids.push_back(unit.GetID());
    auto& manager = Unit::Operations::Manager::Edit();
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
            const auto consider = [&](TypeHash type, int x, int y) {
                Choice choice{type, x, y, {}};
                if (MakeOrder(*unit, type, x, y, choice.request)) choices.push_back(choice);
            };
            const int x = unit->GetX(), y = unit->GetY();
            consider(TypeHash::FOUND_CITY, x, y);
            if (choices.empty() && order == MAX_ORDERS - 1) consider(TypeHash::SKIP_TURN, x, y);
            if (choices.empty())
                for (const TypeHash type : UNIT_ORDERS)
                    for (const auto& offset : NEAR) consider(type, x + offset[0], y + offset[1]);
            if (choices.empty()) break;
            const Choice& choice = choices[Pick(static_cast<unsigned>(choices.size()))];
            std::snprintf(line, sizeof line, "order unit %u does %u at %d %d of %zu", id, static_cast<unsigned>(choice.type),
                          choice.x, choice.y, choices.size());
            m_write(line);
            manager.Add(unit, choice.request, Unit::Operations::CLEAR);
        }
    }
}

void RandomPolicy::TakeTurn(Player::Instance& player) {
    ChooseResearch(player);
    OrderUnits(player);
    // Cities founded just now need something to build too.
    ChooseProduction(player);
}

} // namespace Play
