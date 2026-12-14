#include "map/fixture.hpp"
#include "c6/diplomacy/state.hpp"
#include "c6/rivers.hpp"
#include "GameCore/Lua/IGame.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/XP2/IGameDiplomacy.hpp"
#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"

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

void run(lua_State* L, const char* chunk) {
    if (luaL_loadstring(L, chunk) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "Lua stack balance");
}

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    diplomacy::PlayerDiplomacy players[2];
    diplomacy::Manager sessions;
    diplomacy::DiplomaticRelations relations{2};
    contact::Manager contacts{f.game, relations, sessions, 4, &f.sight};
    Treasury money{0};
    TreasuryInputs gold;
    PlayerResources stock{Economic{100}, {}};
    deals::Treaties terms{relations};
    deals::Context context;
    diplomacy::WarContext wars{context};
    diplomacy::ProposalEffects proposals{wars};
    diplomacy::DiplomacyState state{contacts, proposals};
    context.treaties = &terms;
    f.processor.turn = context.turn = 12;
    for (int i : {0, 1}) {
        f.config.slots[i].SetAsHuman();
        f.config.slots[i].level = init::major;
        auto* player = f.game.AllocateInstance(i);
        player->ever_alive = true;
        player->era = i + 3;
        f.processor.players[i].alive = true;
        relations.players[i] = &players[i];
        sessions.players[i].ai = false;
        context.players.emplace(i, deals::Player{money, gold, stock});
        context.players.at(i).major = true;
    }
    f.game.InitializeLists();
    f.sight.Initialize(5, 4, false, false);
    terms.alive = f.game.lists.alive;
    state.Bind();
    diplomacy::PlayerDiploInitParameters params;
    params.serialization = true;
    for (int i : {0, 1}) players[i].Initialize(i, state, params);

    map_turn::RiverManager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "VM");
    luaL_openlibs(L);
    host.Bind(L);
    run(L, "GameCoreState = true");
    lua::XP2::IPlayerDiplomacy::Register(L);
    lua::XP2::IGameDiplomacy::Register(L);
    lua::IGame::Register(L);
    lua::IPlayer::Register(L);
    lua::IPlayerVisibility::Register(L);
    lua::IMap::Register(L);
    std::vector<unsigned> events;
    contacts.report = [&](unsigned event, NotificationTarget source, int a, int b) {
        check(a == 0 && b == 1 && !source.IsValid() && players[1].HasMet(0, relations), "contact report");
        events.push_back(event);
    };
    contacts.players_met = [&](int, int) {
        check(players[0].met_era.at(1) == 3 && players[1].met_era.at(0) == 4, "meeting signals");
        events.push_back(1);
    };
    run(L, R"(
        assert(select('#', Players[2]:GetDiplomacy()) == 0)
        a, b = Players[0]:GetDiplomacy(), Players[1]:GetDiplomacy()
        assert(a == Players[0]:GetDiplomacy() and a ~= b and type(a.GetFavor) == 'function')
        assert(not a:HasMet(-1) and not a:CanMakePeaceWith(nil))
        assert(not a:HasMet(1) and a:GetMetTurn(1) == -1)
        assert(a:SetHasMet(1) == 1 and b:HasMet(0) and b:GetMetTurn(0) == 12)
        assert(a:SetHasMet(1, 'last') == 'last')
        assert(a:SetHasMet(0) == 0 and not a:HasMet(0))
        Game.GetGameDiplomacy():SetAlliesShareVisFlag(false)
        assert(not pcall(a.HasMet, {}, 1))
    )");
    check(events == std::vector<unsigned>{0x133d411c, 1} && !relations.GetAlliesShareVisFlag(),
          "single first contact and share flag");
    contacts.sources.push_back({.index = 7, .delegate = true});
    run(L, R"(
        assert(select('#', a:SetHasDelegationAt(1, 0)) == 0)
        assert(a:HasDelegationAt(1) and not b:HasDelegationAt(0))
        a:SetVisibilityOn(1, 9)
        assert(a:GetVisibilityOn(1) == 4)
        a:RecheckVisibilityOn(1)
        assert(a:GetVisibilityOn(1) == 1)
        a:SetHasDelegationAt(1, false)
        a:SetHasEmbassyAt(1, true)
        assert(a:HasEmbassyAt(1) and not a:HasDelegationAt(1))
        a:SetHasEmbassyAt(1, false)
        a:RecheckVisibilityOnAll()
        assert(a:GetVisibilityOn(1) == 0)
        a:SetHasDeclaredFriendship(1, true)
        assert(b:HasDeclaredFriendship(0))
        a:SetHasAllied(1, 2)
        assert(b:HasAllied(0))
    )");
    check(players[0].GetAllianceType(1, relations) == 2 &&
          relations.GetDeclaredAllianceTurn(1, 0) == 12, "alliance type and turn");
    run(L, "a:SetHasAllied(1,-1) assert(not a:HasAllied(1))");
    events.clear();
    relations.effects.report = [&](unsigned event, int, int, int) { events.push_back(event); };
    terms.SetAtWar(context, 0, 1, 42);
    run(L, R"(
        assert(a:IsAtWarWith(1) and b:IsAtWarWithHumans())
        assert(not a:CanMakePeaceWith(1, 1) and a:CanMakePeaceWith('1', true))
        a:MakePeaceWith(1, false)
        assert(b:IsAtWarWith(0))
        a:MakePeaceWith(1, true)
        assert(not a:IsAtWarWith(1) and not b:IsAtWarWith(0))
        a:SetPermanentAlliance(1)
    )");
    check(events == std::vector<unsigned>{0x41d2c9c0, 0x8654469f, 0x450c5dde},
          "peace, friendship, permanent alliance reports");
    check(players[1].HasPermanentAlliance(0, relations), "permanent alliance");
    run(L, R"(
        local v, w = PlayersVisibility[0], PlayersVisibility[1]
        assert(select('#', PlayersVisibility[2]:IsVisible(1)) == 0)
        assert(select('#', v:GetVisibilityCount()) == 0 and v:GetVisibilityCount(-1) == 0)
        assert(not v:IsRevealed(1) and not v:IsVisible(1))
        v:ChangeVisibilityCount(1)
        assert(v:GetVisibilityCount(1) == 0)
        local plot = Map.GetPlot(1, 0)
        -- XP2 leaves the argument cursor on a plot instance, converting it to a zero delta.
        v:ChangeVisibilityCount(plot, 2)
        assert(v:IsRevealed(plot) and v:GetVisibilityCount(plot) == 0)
        v:ChangeVisibilityCount(1, 0, 2)
        assert(v:IsVisible(1) and v:GetVisibilityCount(1) == 2 and v:GetState(1, 0) == 2)
        assert(not v:AddOutgoingVisibility(Players[1]) and w:IsVisible(1))
        v:RemoveOutgoingVisibility(1)
        assert(not w:IsVisible(1))
        v:ChangeVisibilityCount(1, -3)
        assert(v:IsRevealed(1) and not v:IsVisible(1) and v:GetState(1) == 1)
        assert(v:GetNumRevealedHexes() == 1)
        v:RevealAllPlots()
        assert(v:GetNumRevealedHexes() == 20)
    )");
    for (auto& player : players) player.Uninitialize();
}
} // namespace

int main() {
    exercise();
}
