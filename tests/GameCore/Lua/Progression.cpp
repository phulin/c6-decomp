#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "UnitOwnerFixture.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/XP1/IPlayerCulture.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Map/River/Manager.hpp"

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
    check(lua_gettop(L) == 0, "Lua stack balance");
}

struct Progression : Fixture {
    std::string balances;
    void BalanceSignal(Id id, Id amount) override {
        check(id == 2 && faith.players[2].GetFaithBalance() == amount, "faith before signal");
        balances += 'F';
    }
    void Report(Id id, Simulation::Religion::FaithReport report) override {
        check(id == 2 && report == Simulation::Religion::FaithReport::balance, "faith report");
        balances += 'f';
    }
};

void exercise() {
    Progression f;
    f.techs.definitions = {{20}, {40}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}});
    f.techs.boosts = {{1, 40}};
    f.culture.definitions = {{20}, {40}};
    Simulation::Test::SetResearchNodes(f.culture, {{0}, {1}});
    f.policies.policies = {{.type=0, .explicit_unlock=true}};
    f.policies.governments = {{{{0, 1}}, 1}, {}};
    f.policies.allows_any = {false};
    f.policies.buildings = {{true}};
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(2);
    f.game.AllocateInstance(3);
    f.game.grants = &f.grants;
    auto& state = f.grants.State(2);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep active{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, resources};
    f.game.GetPlayer(2)->upkeep = &active;
    active.science.tokens_q8 = 512;
    active.gold.tokens_q8 = 640;
    active.faith.emplace(FaithUpkeep{state.religion, f.religions, {f.faith}, f});
    active.faith->inputs.tokens = 192;
    f.faith.pantheon_player = 2;
    Policies::Context context{f.policies, f.culture, state.culture, f.techs, state.techs, 17};
    auto& turn = active.culture_turn;
    turn.policies = &state.policies;
    turn.context = &context;
    turn.yield.tokens_q8 = 512;
    std::vector<Policies::Signal> changes;
    turn.policy_signal = [&](const auto&, auto signal, int) { changes.push_back(signal); };
    std::vector<Simulation::Civics::Report> reports;
    turn.report = [&](auto report, int) { reports.push_back(report); };
    std::vector<Research::Report> science;
    active.research_effects.report = [&](auto report, int) { science.push_back(report); };
    std::vector<int> boosts;
    active.research_effects.boost = [&](auto, int, int, int source) { boosts.push_back(source); };
    std::vector<int> gold;
    state.treasury.gold_report = [&](int id) {
        check(id == 2, "gold owner");
        f.balances += 'g';
    };
    state.treasury.gold_signal = [&](int id, int whole) {
        check(id == 2 && (state.treasury.GetGoldBalance() >> 8) == whole, "gold before signal");
        f.balances += 'G';
        gold.push_back(whole);
    };
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::XP1::IPlayerCulture::Register(L);
    lua::XP1::IPlayer::Register(L);
    const auto rng = f.gameplay;
    run(L, R"(
        p = Players[2]
        assert(select('#', Players[1]:GetTechs()) == 0)
        assert(select('#', Players[3]:GetTechs()) == 1 and Players[3]:GetTechs() == nil)
        assert(select('#', Players[1]:GetTreasury()) == 0 and Players[3]:GetTreasury() == nil)
        assert(select('#', Players[1]:GetCulture()) == 0 and Players[3]:GetCulture() == nil)
        assert(select('#', Players[1]:GetReligion()) == 0 and Players[3]:GetReligion() == nil)
        t, c, g, r = p:GetTechs(), p:GetCulture(), p:GetTreasury(), p:GetReligion()
        assert(t == p:GetTechs() and c == p:GetCulture() and g == p:GetTreasury() and r == p:GetReligion())
        assert(not pcall(t.SetTech, c, 0, true) and not pcall(c.UnlockPolicy, t, 0))
        assert(not pcall(g.SetGoldBalance, r, 10) and not pcall(r.ChangeFaithBalance, g, 10))
        assert(not pcall(p.GetCulture, 2))
        local rows = {0, true, '1', {}, 1, [7] = 99}
        assert(t:SetResearchingTech(rows) == rows)
    )");
    check(state.techs.queue == std::vector<int>{0, int(GameCore::Utilities::MakeHash("1")), 1}, "number or hash array");
    check(science == std::vector{Research::Report::progress_changed, Research::Report::queue_changed},
          "queue report order");
    lua::Utility::NumberOrHashArray values{42};
    lua_pushinteger(L, 3);
    check(!lua::Utility::GetNumberOrHashArray(L, 1, values) && values.size() == 1 && lua_gettop(L) == 1,
          "non-table is rejected");
    lua_settop(L, 0);
    run(L, R"(
        assert(t:SetResearchingTech({0,1},0,'last') == 'last')
        local step, self = t:ResearchQueue()
        assert(self == t and step(self) == 0)
        local step2, self2 = t:ResearchQueue()
        assert(step2(self2) == 0 and step(self) == 1 and select('#',step(self)) == 0)
        assert(t:SetResearchingTech({}) and t:GetResearchingTech() == 0)
        assert(t:SetResearchingTech('1', 1) == 1 and t:IsResearchingTech(1))
        assert(t:SetResearchingTech(0) == 0 and t:GetResearchingTech() == 0)
        assert(t:SetResearchingTech(1, 99) == 99 and t:GetResearchingTech() == 0)
        assert(t:GetScienceYield() == 2 and t:CanResearch(0) and t:GetResearchCost(0) == 20)
        assert(t:GetTurnsLeft() == 10 and t:GetTurnsToResearch(1) == 20)
        assert(not t:SetResearchProgress(-1,500) and not t:SetResearchProgress(0,'1.25'))
        assert(not t:ChangeCurrentResearchProgress(0.5) and t:GetResearchProgress(0) == 1.75)
        t:TriggerBoost(1, 7)
        assert(t:HasBoostBeenTriggered(1))
        t:ReverseBoost(1)
        assert(not t:HasBoostBeenTriggered(1))
        assert(select('#', t:SetTech(1,0)) == 0 and t:HasTech(1))
        t:SetTech(1)
        assert(not t:HasTech(1))
        assert(c:SetProgressingCivic({0,1},0,'tail') == 'tail')
        assert(c:SetProgressingCivic('0') == '0' and c:GetProgressingCivic() == 0)
        assert(c:GetCultureCost(0) == 20 and c:GetCultureYield() == 2)
        assert(c:GetTurnsLeftOnCurrentCivic() == 10)
        assert(not c:SetCulturalProgress(0,1.5) and not c:ChangeCurrentCulturalProgress(0.25))
        c:TriggerBoost(1, 8)
        assert(c:HasBoostBeenTriggered(1))
        c:ReverseBoost(1)
        assert(not c:HasBoostBeenTriggered(1))
        c:SetCivic(1,0)
        assert(c:HasCivic(1))
        c:SetCivic(1,false)
        assert(not c:HasCivic(1))
        assert(not c:CivicCompletedThisTurn() and c:GetCivicCompletedThisTurn() == -1)
        c:SetCivicCompletedThisTurn(0)
        assert(c:CivicCompletedThisTurn() and not c:IsDominantOver(3))
        assert(not c:IsGovernmentUnlocked(0) and not c:IsPolicyUnlocked(0))
        c:UnlockGovernment(0)
        c:UnlockPolicy(0)
        assert(c:IsGovernmentUnlocked(0) and c:IsPolicyUnlocked(0) and not c:IsPolicyObsolete(0))
        assert(not c:SetCurrentGovernment(-1) and c:GetAnarchyTurns(0) == 0)
        assert(c:SetCurrentGovernment(0) and c:GetNumPolicySlots() == 1 and c:GetAnarchyTurns(0) == 3)
    )");
    check(boosts == std::vector<int>{7, 7}, "technology boost source");
    check(changes == std::vector{Policies::Signal::SlotsBuilt, Policies::Signal::GovernmentAdded}
          && state.policies.adopted == 17, "government signal and adoption");
    check(state.policies.SlotPolicy(context, 0, 0), "prepare active policy");
    f.policies.governments[0].policy_to_unlock = 0;
    run(L, R"(
        assert(c:GetPolicyToUnlock(0) == -1)
        assert(c:IsPolicyActive(0) and c:GetSlotPolicy(0) == 0)
        assert(not c:ClearPolicySlot(-1) and c:ClearPolicySlot(0) and not c:ClearPolicySlot(0))
        assert(not c:IsPolicyActive(0) and c:GetSlotPolicy(0) == -1)
        assert(g:GetGoldYield() == 2.5 and g:GetTotalMaintenance() == 0)
        assert(g:GetUnitMaintenance() == 0 and g:GetWMDMaintenance() == 0)
        assert(select('#',g:SetGoldBalance('9.5')) == 0)
        g:SetGoldBalance(9.5)
        g:ChangeGoldBalance(0.5)
        g:ChangeGoldBalanceByPercentage(50.8)
        assert(g:GetGoldBalance() == 15)
        assert(not r:HasLaunchedInquisition() and r:GetPantheon() == -1 and r:GetFaithYield() == 0.75)
        assert(r:GetReligionInMajorityOfCities() == -1 and r:GetReligionTypeCreated() == -1)
        assert(not r:CanCreatePantheon(true) and r:CanCreatePantheon(false))
        r:SetFaithBalance(25.25)
        r:SetFaithBalance(25.25)
        r:ChangeFaithBalance(-0.25)
        assert(r:GetFaithBalance() == 25 and r:CanCreatePantheon(true))
        assert(select('#', p:GrantYield(-1, 20)) == 0)
        p:GrantYield(2, -2.9)
        p:GrantYield(3, 2)
        p:GrantYield(4, 2)
        p:GrantYield(5, '2')
        assert(g:GetGoldBalance() == 13 and r:GetFaithBalance() == 27 and t:GetResearchProgress(0) == 3.75)
    )");
    check(state.culture.GetCulturalProgress(f.culture, 0) == 960, "civic progress and grant");
    check(changes.back() == Policies::Signal::PolicyRemoved && reports.back() == Simulation::Civics::Report::policy_changed,
          "policy removal signal and report");
    check(f.balances == "gGgGgGFfFfgGFf" && gold == std::vector<int>{9,10,15,13}, "balance signal order");
    run(L, R"(
        assert(t:SetResearchProgress(0, 20) and t:HasTech(0))
        assert(c:SetCulturalProgress(0, 20) and c:HasCivic(0))
        assert(select('#', c:Reset()) == 0 and not c:HasCivic(0) and not c:IsPolicyUnlocked(0))
        assert(c:GetProgressingCivic() == -1 and c:GetNumPolicySlots() == 0)
    )");
    run(L, R"(
        assert(not pcall(r.ChangeNumBeliefsEarned, r, 1))
        assert(not pcall(r.SetHolyCity, r, nil))
    )");
    struct Founding : owner_tests::Fixture {
        void ReportHolyCity(const GameCore::City::Religion&) override { trace += "holy "; }
    } founding;
    active.faith.emplace(FaithUpkeep{state.religion, f.religions, {f.faith}, founding});
    py::Player mapped;
    f.yields.players.slots[2] = {2, &mapped};
    auto& city = f.cities.players[2].cities.try_emplace(65538, WorkerCityID{2, 65538}, state.religion).first->second;
    city.view.location = {3, 1};
    city.faith.Initialize(city.view);
    lua::ICity::Push(L, &city);
    lua_setfield(L, lua::detail::globals, "city");
    run(L, R"(
        assert(select('#', r:SetHolyCity(city)) == 0)
        r:SetHolyCity({player=2,type=1,id=65538})
        r:SetHolyCity({player=2,type=2,id=65539})
        assert(not pcall(r.SetHolyCity, r, {TypeName='City'}))
        r:SetHolyCity({player=2,type=2,id=65538})
        r:ChangeNumBeliefsEarned('2.9')
    )");
    check(state.religion.Values().holy_city == PlotCoord{3, 1} && state.religion.GetNumBeliefsEarned() == 2
          && founding.trace == "holy holy earned earned count choose ", "city resolution and founding signals");
    check(f.gameplay == rng && f.gameplay.GetCallCount() == rng.GetCallCount(), "gameplay RNG unchanged");
}
} // namespace

int main() {
    try { exercise(); }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
