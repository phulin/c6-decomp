#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Interfaces/ICalendar1.hpp"
#include "GameCore/Interfaces/IDiplomacyManager1.hpp"
#include "GameCore/Exports/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/TurnTimer.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DealItem.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Techs.hpp"

#include <concepts>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace GameCore;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void construction(Exports::Definitions& api) {
    static_assert(sizeof(api) == 16);
    Interfaces::IDefinitions1& first = api;
    Interfaces::IDefinitions2& second = api;
    check(static_cast<void*>(&first) == &api &&
          reinterpret_cast<char*>(&second) - reinterpret_cast<char*>(&api) == 8, "interface offsets");
    check(!first.GetDefinition(FeatureTypes(0)) && !second.GetDefinition(FeatureTypes(-1)),
          "both feature interface slots return null");
}

enum class Mode { unbound, synthetic, stock };

template<class Enum, class Interface, class Row, class Display>
void catalog(Interface& api, unsigned int (Interface::*count)(),
             const Definition::DefinitionCollectionWithTypeIndex<Row>& (*get)(),
             Display display, Mode mode) {
    const auto zero = Enum(0);
    if (mode == Mode::unbound) {
        check((api.*count)() == 0 && api.GetTypeHash(zero) == UINT32_MAX &&
              api.GetTypeIndex(zero) == UINT32_MAX && !api.GetTypeName(zero) &&
              !api.GetTypeDisplayName(zero), "no repository");
        return;
    }
    const auto& rows = get();
    if (mode == Mode::synthetic) {
        check((api.*count)() == 0 && api.GetTypeHash(zero) == UINT32_MAX &&
              api.GetTypeIndex(zero) == UINT32_MAX && !*api.GetTypeName(zero) &&
              !*api.GetTypeDisplayName(zero), "empty catalog");
        // The fixture owns a mutable repository. Populate through its read-only getter.
        const_cast<Definition::DefinitionCollectionWithTypeIndex<Row>&>(rows).push_back(std::make_unique<Row>());
    }
    check((api.*count)() == rows.GetCount(), "visible row count");
    for (unsigned int i = 0; i < rows.size(); ++i) {
        const auto* row = rows.At(i);
        const auto key = Enum(i);
        const auto hash = row->GetTypeHash();
        check(api.GetTypeHash(key) == hash && api.GetTypeIndex(key) == i &&
              api.GetTypeName(key) == row->GetTypeName() && api.GetTypeDisplayName(key) == display(*row),
              "access through the interface");
        check(Exports::GetTypeHashT(rows, key) == hash && Exports::GetTypeIndexT(rows, key) == i &&
              Exports::GetTypeNameT(rows, key) == row->GetTypeName(), "typed helpers");
        if constexpr (std::same_as<Row, Definition::Continent> || std::same_as<Row, Definition::Moment> ||
                      std::same_as<Row, Definition::Gossip>)
            check(Exports::GetTypeDisplayDescriptionT(rows, key) == display(*row), "description");
        else if constexpr (requires { row->GetName(); })
            check(Exports::GetTypeDisplayNameT(rows, key) == display(*row), "display name");
        if (mode == Mode::stock) {
            const auto id = Enum(hash);
            check(api.GetTypeHash(id) == hash && api.GetTypeIndex(id) == i &&
                  api.GetTypeName(id) == row->GetTypeName() && api.GetTypeDisplayName(id) == display(*row),
                  "stock hash round trip");
        }
    }
}

void catalogs(Exports::Definitions& api, Mode mode) {
    using First = Interfaces::IDefinitions1;
    using Second = Interfaces::IDefinitions2;
    First& first = api;
    Second& second = api;
    auto name = [](const auto& row) { return row.GetName(); };
    auto type = [](const auto& row) { return row.GetTypeName(); };
    auto description = [](const auto& row) { return row.GetDescription(); };
    catalog<UnitTypes>(first, &First::GetTypeCount_Units,
        Definitions::GetUnitDefinitions, name, mode);
    catalog<BuildingTypes>(first, &First::GetTypeCount_Buildings,
        Definitions::GetBuildingDefinitions, name, mode);
    catalog<CivilizationTypes>(first, &First::GetTypeCount_Civilizations,
        Definitions::GetCivilizationDefinitions, name, mode);
    catalog<LeaderTypes>(first, &First::GetTypeCount_Leaders,
        Definitions::GetLeaderDefinitions, name, mode);
    catalog<ImprovementTypes>(first, &First::GetTypeCount_Improvements,
        Definitions::GetImprovementDefinitions, name, mode);
    catalog<FeatureTypes>(first, &First::GetTypeCount_Features,
        Definitions::GetFeatureDefinitions, name, mode);
    catalog<ResourceTypes>(first, &First::GetTypeCount_Resources,
        Definitions::GetResourceDefinitions, name, mode);
    catalog<YieldTypes>(first, &First::GetTypeCount_Yields,
        Definitions::GetYieldDefinitions, name, mode);
    catalog<PolicyTypes>(first, &First::GetTypeCount_Policies,
        Definitions::GetPolicyDefinitions, name, mode);
    catalog<DistrictTypes>(first, &First::GetTypeCount_Districts,
        Definitions::GetDistrictDefinitions, name, mode);
    catalog<TerrainTypes>(first, &First::GetTypeCount_Terrain,
        Definitions::GetTerrainDefinitions, name, mode);
    catalog<TerrainClassTypes>(first, &First::GetTypeCount_TerrainClass,
        Definitions::GetTerrainClassDefinitions, name, mode);
    catalog<EraTypes>(first, &First::GetTypeCount_Eras,
        Definitions::GetEraDefinitions, name, mode);
    catalog<GoodyHutTypes>(first, &First::GetTypeCount_GoodyHuts,
        Definitions::GetGoodyHutDefinitions, type, mode);
    catalog<GameSpeedTypes>(first, &First::GetTypeCount_GameSpeeds,
        Definitions::GetGameSpeedDefinitions, name, mode);
    catalog<MapSizeTypes>(first, &First::GetTypeCount_MapSizes,
        Definitions::GetMapDefinitions, name, mode);
    catalog<RouteTypes>(first, &First::GetTypeCount_Routes,
        Definitions::GetRouteDefinitions, name, mode);
    catalog<Notifications::Types>(first, &First::GetTypeCount_Notifications,
        Definitions::GetNotificationDefinitions, type, mode);
    catalog<UnitPromotionTypes>(first, &First::GetTypeCount_UnitPromotions,
        Definitions::GetUnitPromotionDefinitions, name, mode);
    catalog<HandicapTypes>(first, &First::GetTypeCount_Handicaps,
        Definitions::GetDifficultyDefinitions, name, mode);
    catalog<VictoryTypes>(first, &First::GetTypeCount_Victories,
        Definitions::GetVictoryDefinitions, name, mode);
    catalog<AgendaTypes>(first, &First::GetTypeCount_Agendas,
        Definitions::GetAgendaDefinitions, name, mode);
    catalog<Diplomacy::Deal::Item::Types>(first, &First::GetTypeCount_DealItems,
        Definitions::GetDealItemDefinitions, name, mode);
    catalog<GossipTypes>(first, &First::GetTypeCount_Gossips,
        Definitions::GetGossipDefinitions, description, mode);
    catalog<MomentTypes>(first, &First::GetTypeCount_Moments,
        Definitions::GetMomentDefinitions, description, mode);
    catalog<WMDTypes>(first, &First::GetTypeCount_WMDs,
        Definitions::GetWMDDefinitions, name, mode);
    catalog<ContinentTypes>(first, &First::GetTypeCount_Continents,
        Definitions::GetContinentDefinitions, description, mode);
    catalog<GovernmentTypes>(first, &First::GetTypeCount_Governments,
        Definitions::GetGovernmentDefinitions, name, mode);
    catalog<CivicTypes>(first, &First::GetTypeCount_Civics,
        Definitions::GetCivicDefinitions, name, mode);
    catalog<TechTypes>(first, &First::GetTypeCount_Techs,
        Definitions::GetTechnologyDefinitions, name, mode);
    catalog<ReligionTypes>(first, &First::GetTypeCount_Religions,
        Definitions::GetReligionDefinitions, name, mode);
    catalog<BeliefTypes>(first, &First::GetTypeCount_Beliefs,
        Definitions::GetBeliefDefinitions, name, mode);
    catalog<ProjectTypes>(first, &First::GetTypeCount_Projects,
        Definitions::GetProjectDefinitions, name, mode);
    catalog<GreatPersonIndividualTypes>(first, &First::GetTypeCount_GreatPersonIndividuals,
        Definitions::GetGreatPersonIndividualDefinitions, name, mode);
    catalog<TurnTimerTypes>(first, &First::GetTypeCount_TurnTimers,
        Definitions::GetTurnTimerDefinitions, name, mode);
    catalog<RandomEventTypes>(first, &First::GetTypeCount_RandomEvents,
        Definitions::GetRandomEventDefinitions, name, mode);
    catalog<UnitAbilityTypes>(second, &Second::GetTypeCount_UnitAbilityTypes,
        Definitions::GetUnitAbilityDefinitions, name, mode);
}

void duplicate_hashes(Interfaces::IDefinitions1& api) {
    auto& rows = const_cast<Definition::UnitCollection&>(Definitions::GetUnitDefinitions());
    rows.clear();
    rows.m_Definitions.emplace_back(nullptr);
    auto add = [&](unsigned hash, const char* key) {
        auto row = std::make_unique<Definition::Unit>();
        row->m_CollectionIndex = 77;
        row->m_UnitTypeHash = hash;
        row->m_UnitType = key;
        row->m_Name = key;
        rows.push_back(std::move(row));
    };
    add(2048, "FIRST");
    add(2048, "LAST");
    add(2047, "SMALL");
    add(UINT32_MAX, "INVALID");
    check(api.GetTypeIndex(UnitTypes(2048)) == 1 &&
          api.GetTypeName(UnitTypes(2048)) == rows.At(2)->GetTypeName() &&
          api.GetTypeDisplayName(UnitTypes(2048)) == rows.At(2)->GetName(), "primary scan vs secondary view");
    check(api.GetTypeHash(UnitTypes(2047)) == UINT32_MAX &&
          api.GetTypeIndex(UnitTypes(2047)) == UINT32_MAX && !*api.GetTypeName(UnitTypes(2047)),
          "small keys cannot fall through to hashes");
    check(api.GetTypeHash(UnitTypes(2049)) == 2049 && api.GetTypeIndex(UnitTypes(2049)) == UINT32_MAX &&
          !*api.GetTypeDisplayName(UnitTypes(2049)), "missing hash");
    check(api.GetTypeIndex(UnitTypes(-1)) == 4, "all ones is a hash");
    rows.m_Definitions.resize(2049);
    check(api.GetTypeIndex(UnitTypes(2048)) == 2048 && api.GetTypeHash(UnitTypes(2048)) == UINT32_MAX &&
          !*api.GetTypeName(UnitTypes(2048)), "null primary slot suppresses fallback");
}
} // namespace

int main(int argc, char** argv) {
    Simulation::Test::DefinitionContext fixture;
    Simulation::Messages::Manager manager;
    Exports::Context context{manager, fixture.processor, fixture};
    using namespace Interfaces;
    auto* calendar = context.GetCalendar();
    auto* diplomacy = context.GetDiplomacyManager();
    check(calendar->QueryInterface(ICalendar1::GetInterfaceId()) == calendar &&
          diplomacy->QueryInterface(IDiplomacyManager1::GetInterfaceId()) == diplomacy,
          "context factories return the requested interfaces");
    for (int i = 0; i < 2; ++i) {
        ICvUnknown::operator delete(calendar);
        ICvUnknown::operator delete(diplomacy);
    }

    auto* first = context.GetDefinitions();
    auto* second = static_cast<IDefinitions2*>(first->QueryInterface(IDefinitions2::GetInterfaceId()));
    check(second && second->QueryInterface(ICvUnknown::GetInterfaceId()) == first &&
          second->QueryInterface(IDefinitions1::GetInterfaceId()) == first &&
          second->QueryInterface(IDefinitions2::GetInterfaceId()) == second &&
          !first->QueryInterface({}), "catalog interfaces alias the same allocation");
    auto* other = context.GetDefinitions();
    check(other != first, "each request allocates a separate catalog");
    ICvUnknown::operator delete(other);
    auto& api = *static_cast<Exports::Definitions*>(first);
    construction(api);
    catalogs(api, Mode::unbound);
    auto& repo = fixture.context.m_pkDefinitions;
    repo = std::make_unique<Definition::Repository>();
    catalogs(api, Mode::synthetic);
    duplicate_hashes(api);
    repo.reset();
    catalogs(api, Mode::unbound);
    if (argc == 2) {
        sqlite3* raw = nullptr;
        constexpr int read_only = 1;
        check(sqlite3_open_v2(argv[1], &raw, read_only, nullptr) == 0, "open stock database");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        Database::SQLiteConnection connection(db.get());
        repo = std::make_unique<Definition::Repository>();
        repo->Initialize(&connection);
        check(api.GetTypeCount_Units() > 0, "stock units");
        catalogs(api, Mode::stock);
        check(second->GetTypeCount_UnitAbilityTypes() == Definitions::GetUnitAbilityDefinitions().GetCount(),
              "secondary interface sees the stock catalog");
    }
    ICvUnknown::operator delete(second);
}
