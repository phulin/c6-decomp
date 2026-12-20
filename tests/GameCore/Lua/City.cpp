#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Lua/ICityManager.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/XP1/ICity.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
namespace lua = GameCore::Lua;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

struct Damage : CityEndEffects {
    std::vector<int> changes;
    void StartDestroy(Id, int) override { throw std::logic_error("unexpected destruction"); }
    std::span<const Id> DistrictOrder(Id) const override { return {}; }
    TurnDistrict* FindDistrict(int, Id) override { return nullptr; }
    void SignalBesieged(Id) override { throw std::logic_error("unexpected siege"); }
    void NotifyBesieged(int, Id, Id) override { throw std::logic_error("unexpected notice"); }
    int GarrisonHeal() const override { return 0; }
    bool IsMajor(int player) const override { return player != 7; }
    bool CanRaze(Id, int) const override { return false; }
    void ReportDamage(Id district, Id defense, int value, int previous) override {
        check(district == 65540 && defense == TurnDistrict::garrison, "damage target");
        check(previous == (changes.empty() ? 0 : changes.back()), "damage order");
        changes.push_back(value);
    }
};

void exercise() {
    Fixture f;
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    py::Player mapped;
    f.yields.players.slots[1] = {1, &mapped};
    GameCore::Player::Religion owner{1};
    auto& city = f.cities.players[1].cities.try_emplace(65538, WorkerCityID{1, 65538}, owner).first->second;
    city.identity.location = city.view.location = {1, 1};
    city.identity.always_loyal = 1;
    city.identity.loyalty_q8 = 90 * 256;
    city.citizens.Initialize(city, 2);
    city.faith.Initialize(city.view);
    city.gold.unit_faith.resize(2);
    city.gold.building_faith.resize(2);
    city.city.population = 2;
    f.cities.workers = [](GameCore::City::Instance& c) {
        return WorkerInputs{.city = c.key, .yields = c.citizens.focus, .food_surplus_q8 = [] { return 0; }};
    };
    CityTransfer::World transfers{f.cities};
    f.cities.transfers = &transfers;
    f.cities.identities = &transfers.pressure;
    Damage damage;
    transfers.damage = &damage;
    f.processor.turn = 37;
    std::vector<Hash> reports;
    f.cities.city_report = [&](Hash event, GameCore::Player::ComponentID target) {
        check(target.GetID() == city.GetID(), "report target");
        reports.push_back(event);
    };

    f.defs.districts = {{py::city_center}};
    py::DistrictState center{0, true}, state{0};
    auto& tile = f.yields.plots[6];
    tile.district = &center;
    tile.owner = 1;
    tile.city_id = city.GetID();
    int garrison = 0, outer = 0;
    TurnDistrict combat{65540, garrison, outer};
    combat.garrison_max = 100;
    combat.city_center = true;
    DistrictWork district{state, 7, 0, &combat};
    district.id = 65540;
    district.SetCity(city);
    f.cities.plots[7].district_id = district.id;
    f.yields.plots[7].owner = 1;
    std::array<ZoningDefinition, 1> definitions{{{.type = "test", .hash = 123, .cost = 10}}};
    GameCore::Player::Districts player{definitions, {10}};
    player.districts.emplace(district.id, &district);
    DistrictConstruction::World placement{f.land, definitions};
    placement.players[1] = &player;
    host.districts = &placement;
    GameCore::City::Districts production{player, f.yields, {&district}, 6, 25};
    city.queue.effects.districts = &production;
    city.queue.district_multipliers_q8.assign(1, 256);
    city.queue.districts_q8.assign(1, 512);
    city.queue.zoning_plots.assign(1, -1);

    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    lua::ICityManager::Register(L);
    lua::IGame::Register(L);
    lua::XP1::ICity::Register(L);
    lua::IMap::Register(L);
    host.Bind(L);
    run(L, R"(
        M = CityManager
        assert(select('#',M.GetCity()) == 0 and select('#',M.GetCity(1, -1)) == 0)
        assert(select('#',M.GetCityAt(0)) == 0 and select('#',M.GetDistrictAt()) == 0)
        assert(select('#',M.GetDistrict(1, 5)) == 0)
        local names = ''
        local key = setmetatable({}, {__index=function(_,k)
            names = names .. k
            return ({player=1,type=2,id=65538})[k]
        end})
        c = M.GetCity(key, 33)
        assert(names == 'playertypeid' and c == M.GetCity(1,65538))
        assert(c == M.GetCityAt(1,1) and c == M.GetCityAt(6) and c == M.GetCityAt(Map.GetPlot(1,1)))
        assert(c:GetID()==65538 and c:GetOwner()==1 and c:GetX()==1 and c:GetY()==1)
        assert(not pcall(c.GetPopulation, {}))
        assert(select('#', M.SetAsCapital({})) == 0 and select('#', M.SetAsOriginalCapital()) == 0)
        M.SetAsCapital(c,false)
        M.SetAsCapital(c)
        M.SetAsOriginalCapital(c)
        assert(c:GetPopulation()==2 and select('#', c:ChangePopulation(-2))==0 and c:GetPopulation()==2)
        c:ChangePopulation('3')
        assert(c:GetPopulation()==5)
        assert(not pcall(c.ChangeLoyalty,c,{}))
        assert(select('#', c:ChangeLoyalty(-4))==0)
        assert(c:AttachModifierByID('missing')==-1)
        c:SetUnitFaithPurchaseEnabled(0,0)
        c:SetUnitFaithPurchaseEnabled(0,true)
        c:SetUnitFaithPurchaseEnabled(0,false)
        assert(c:GetUnitFaithPurchaseEnabled(0) and not c:GetBuildingFaithPurchaseEnabled(0))
        c:SetBuildingFaithPurchaseEnabled(1,true)
        assert(c:GetBuildingFaithPurchaseEnabled(1))
        c:SetBuildingFaithPurchaseEnabled(1)
        assert(not c:GetBuildingFaithPurchaseEnabled(1) and not c:GetUnitFaithPurchaseEnabled(-1))
        assert(not pcall(c.SetUnitFaithPurchaseEnabled,c,22,true))
    )");
    check(city.city.population == 5 && city.citizens.unassigned == 3, "population and worker change");
    check(city.GetReligion().GetNumFollowers(-1) == 5, "population pressure");
    check(city.IsCapital() && city.original_capital && f.game.players[1].capital == city.identity.location,
          "capital state");
    check(reports == std::vector<Hash>{0x7bbbe6e0, 0x7bbbe6e0}, "capital changes only");
    check(city.identity.GetLoyalty() == 86 * 256 && city.gold.unit_faith[0] == 1, "loyalty and grants");
    run(L, R"(
        local a = c:GetCitizens()
        assert(a == c:GetCitizens() and not pcall(a.SetFavoredYield,c,1,true))
        a:SetFavoredYield(1,0)
        a:SetDisfavoredYield(0,true)
        assert(a:IsYieldFavored(1) and a:IsYieldDisfavored(0))
        assert(not pcall(a.SetFavoredYield,a,-1,true))
        r = c:GetReligion()
        assert(r == c:GetReligion() and not pcall(r.AddReligiousPressure, a, 0, 1, 2, 3))
        assert(select('#',r:SetAllCityToReligion(3))==0)
        assert(r:GetMajorityReligion()==3 and r:GetNumFollowers(3)==5)
        r:AddReligiousPressure(8,4,21.9,-1)
    )");
    check(city.citizens.focus[1].favored && city.citizens.focus[0].disfavored &&
          reports == std::vector<Hash>{0x7bbbe6e0, 0x7bbbe6e0, 0xe808a01e, 0xe808a01e}, "focus reports");
    check(city.faith.entries.size()==2 && city.faith.entries[1].m_xPressure.raw == 21 * 256, "integer Q8 pressure");
    run(L, R"(
        r:RemovePressureOneReligion(4,1,-1)
        r:AddOneFollower(4)
        r:RemoveOtherReligions(3,100,1)
        assert(select('#',M.GetDistrictAt(1,2,3))==0)
        d = M.GetDistrict({player=1,type=3,id=65540})
        assert(Game.GetObjectFromComponentID({player=1,type=2,id=65538}) == c)
        assert(Game.GetObjectFromComponentID({player=1,type=3,id=65540}) == d)
        assert(select('#',Game.GetObjectFromComponentID({player=1,type=3,id=5})) == 0)
        assert(select('#',Game.GetObjectFromComponentID({player=1,type=2,id=-1})) == 0)
        assert(d == M.GetDistrictAt(2,1) and d == M.GetDistrict(1,65540) and d:GetCity()==c)
        c:SetProperty("test", 19)
        d:SetProperty("test", 23)
        assert(d:GetCity():GetProperty("test") == 19 and M.GetDistrictAt(7):GetProperty("test") == 23)
        assert(d:GetX()==2 and d:GetY()==1 and d:GetOwner()==1 and d:GetID()==65540)
        assert(d:GetType()==0 and not d:IsComplete() and not d:IsPillaged())
        local q = c:GetBuildQueue()
        assert(q == c:GetBuildQueue() and not q:CreateDistrict(1,7) and not q:CreateDistrict(0))
        assert(not d:IsComplete() and q:CreateDistrict(0,Map.GetPlot(2,1)) and d:IsComplete())
        local g = 0x5e97d629
        assert(select('#',d:SetDamage(g,37))==0 and d:GetDamage(g)==37)
        d:ChangeDamage(g,80,7)
        assert(d:GetDamage(g)==99)
        d:ChangeDamage(g,8,1)
        assert(d:GetDamage(g)==100 and d:GetDamage(0)==0)
        d:SetDamage(g,-2)
    )");
    check(state.complete && city.queue.districts_q8[0] == 0 && f.yields.plots[7].district == &state,
          "district production completed");
    check(damage.changes == std::vector<int>{37,99,100,0} && combat.last_turn_damaged == 37 && !garrison,
          "damage cap and current turn");
    check(city.faith.entries.size() == 1 && city.faith.entries[0].m_eReligion == GameCore::ReligionTypes(3), "other religion removed");
    namespace mod = Simulation::Modifiers;
    f.game.turn_state(1).valid = true;
    f.game.player_to_index[1] = 1;
    mod::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto& modifiers = effects.GetModifierSystem();
    f.game.game_effects = &modifiers;
    host.objects = &objects;
    modifiers.SetNextModifierId(53);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "district_housing";
    definition->type = 20;
    definition->owner_limit = 1;
    definition->arguments = {{"Amount", "2"}};
    auto collection = std::make_shared<mod::CollectionFactory>();
    collection->type = 21;
    collection->create = [](const mod::Object& primary) {
        auto list = std::make_shared<GameEffects::Collections::Owner>();
        list->Initialize(primary);
        return list;
    };
    auto effect = std::make_shared<mod::EffectFactory>();
    effect->type = 22;
    effect->create = [&](const mod::Definition& def, const mod::Object& primary) {
        check(primary && primary == city.GetModifierObject(), "live modifier owner");
        GameEffects::EffectParameters params{effects, std::make_shared<mod::DefinitionRef>(def), primary};
        GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHousingPerDistrict> factory;
        auto housing = factory.Create(params);
        mod::Effect change;
        change.apply = [housing](const mod::Object& target, int id) { return housing->Apply(target, id); };
        change.remove = [housing](const mod::Object& target, int id) { return housing->Remove(target, id); };
        return change;
    };
    modifiers.GetLibrary().Register(20, std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        mod::Resolve{}, collection, effect));
    modifiers.AddModifierDefinition(definition);
    run(L, R"(
        assert(c:AttachModifierByID('missing') == -1)
        assert(c:AttachModifierByID('district_housing') == 53)
        assert(c:AttachModifierByID('district_housing') == -1)
    )");
    check(city.GetHousingPerDistrict() == 2 && modifiers.GetModifier(53), "active city modifier");
    modifiers.ClearModifier(53);
    check(!f.gameplay.calls, "gameplay RNG unchanged");
}
} // namespace

int main() {
    try { exercise(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
