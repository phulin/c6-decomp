#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include <sstream>
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Lua/IDeal.hpp"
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

void dealChecks(lua_State* L, Deals::Context& context) {
    GameCore::Diplomacy::Deal::Instance deal(context, 0, 1);
    deal.SetIsDemand(true);
    lua::IDeal::Push(L, &deal);
    lua_setfield(L, lua::detail::globals, "offer");
    lua_pushinteger(L, GameCore::Diplomacy::Deal::Item::Gold::type);
    lua_setfield(L, lua::detail::globals, "goldType");
    run(L, R"(
        local d, g = offer, goldType
        assert(d:GetPlayer1ID() == 0 and d:GetPlayer2ID() == 1)
        assert(d:GetOtherPlayerID(0) == 1 and d:GetOtherPlayerID(1) == 0)
        assert(d:IsDemand() and not d:IsGift() and d:GetItemCount() == 0)
        assert(not pcall(d.GetItemCount, {}))
        assert(select('#', d:AddItemOfType('unknown')) == 0)
        local it, state = d:Items()
        assert(state == d and select('#', it(state)) == 0)
        local a = d:AddItemOfType(g)
        assert(a:GetFromPlayerID() == 0 and a:GetToPlayerID() == 1)
        assert(a:GetType() == g and a:GetValueCategory() == g)
        assert(not a:HasPossibleValues() and a:HasPossibleAmounts() and a:HasPossibleDurations())
        a:SetFromPlayerID(1)
        a:SetToPlayerID(0)
        local x, y = a:GetPlayerIDs()
        assert(x == 1 and y == 0)
        assert(select('#', a:SetPlayerIDs(0, 1)) == 0)
        assert(a:GetEnactedTurn() == -1 and a:GetDuration() == 0 and a:IsExpired())
        a:SetDuration(30)
        assert(a:GetEndTurn() == 29 and not a:IsExpired())
        a:SetDuration(0)
        assert(a:GetMinAmount() == 0 and a:GetMaxAmount() == 0)
        a:SetAmount(9)
        assert(a:GetAmount() == 9)
        local ok, result = a:IsValid(d, false)
        assert(not ok and result == 0)
        ok, result = d:IsValid()
        assert(not ok and result == 0 and d:Validate() == 0)
        local failures = -2028665063 -- 0x87150719 as a signed Lua integer
        assert(select('#', d:IsValid(false)) == 2 and select('#', a:IsValid(d)) == 2)
        assert(select('#', a:IsValid(d, false)) == 2 and select('#', a:IsValid(true)) == 3)
        local valid, status, info = a:IsValid(d, true)
        assert(not valid and status == 0 and next(info) == failures)
        assert(#info[failures] == 1 and info[failures][1] == 'LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY')
        info[failures][1] = 'changed'
        valid, status, info = d:IsValid(0)
        assert(not valid and status == 0 and info[failures][1] == 'LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY')
        a:SetPlayerIDs(0, 0)
        valid, status, info = a:IsValid(true)
        assert(valid and status == 1 and info[failures][1] == 'LOC_DEAL_INVALID_PLAYER')
        valid, status, info = d:IsValid(true)
        assert(valid and status == 1 and info[failures][1] == 'LOC_DEAL_INVALID_PLAYER')
        a:SetPlayerIDs(0, 1)
        a:SetAmount(0)
        valid, status, info = a:IsValid(true)
        assert(valid and status == 1 and next(info) == nil)
        assert(select('#', d:IsValid(true)) == 3 and d:Validate() == 1)
        assert(not a:IsLocked())
        a:SetLocked(0)
        assert(a:IsLocked())
        a:SetLocked(false)
        a:SetSubType(7)
        assert(a:GetSubType() == 7 and a:GetValueType() == -1)
        assert(a:SetValueType(42) == 42 and a:GetValueType() == 42)
        assert(a:GetParameterValue("Value") == 42)
        a:SetParameterValue("Value", -7)
        assert(a:GetValueType() == -7)
        a:SetParameterValue("Value", nil)
        assert(select('#', a:GetParameterValue("Value")) == 0)
        a:SetParameterValue(0, 8)
        a:SetParameterValue(9)
        assert(select('#', a:GetParameterValue(0)) == 0 and select('#', a:GetParameterValue()) == 0)
        assert(a:SetValueType(1.5, "top") == "top" and a:GetValueType() == 1.5)
        assert(a:SetValueType("12") == "12" and a:GetValueType() == 12)
        assert(a:SetValueType(false) == false and a:GetValueType() == false)
        assert(a:SetValueType("name") == "name" and a:GetValueType() == "name")
        assert(a:SetValueType(nil) == nil and a:GetParameterValue("Value") == 0)
        assert(a:SetValueType() == a and a:GetValueType() == 0)
        local t = {answer = "42", child = {[3] = true, nested = 3.5}, ignored = print}
        assert(a:SetValueType(t) == t)
        assert(select('#', a:SetParameterValue(9, t)) == 0)
        t.answer, t.child[3] = 99, false
        local value = a:GetValueType()
        assert(value.answer == "42" and value.child[3] and value.child.nested == 3.5 and not value.ignored)
        a:SetParameterValue(9, print)
        assert(a:GetParameterValue(9).child[3] and a:GetParameterValue(9).answer == "42")
        a:SetParameterValue(10, print)
        assert(a:GetParameterValue(10) == 0)
        a:SetParameterValue(10, nil)
        assert(select('#', a:GetParameterValue(10)) == 0)
        a:SetParameterValue("11", "12.5")
        assert(a:GetParameterValue(11) == 12.5)
        a:SetParameterValue(-1, false)
        assert(a:GetParameterValue(-1) == false)
        a:SetParameterValue(12, "owned")
        a:SetParameterValue(13, 2147483648)
        assert(a:GetParameterValue(13) == 2147483648)
        a:SetValueType(42)
        local b = d:AddItemOfType(g, 1)
        assert(b:GetFromPlayerID() == 1 and b:GetToPlayerID() == 0)
        a:SetAmount(1)
        b:SetDuration(30)
        b:SetAmount(1)
        valid, status, info = d:IsValid(true)
        assert(not valid and status == 0 and #info[failures] == 2)
        assert(info[failures][1] == 'LOC_DEAL_GOLD_NOT_ENOUGH_IN_TREASURY')
        assert(info[failures][2] == 'LOC_DEAL_GOLD_NOT_ENOUGH_YIELD')
        a:SetAmount(0)
        b:SetAmount(0)
        b:SetDuration(0)
        b:SetValueType(42)
        local c = d:AddItemOfType(g, 0, 1, 8, 19)
        assert(c:GetSubType() == 8 and c:GetValueType() == 19)
        assert(d:GetItemCount() == 3 and d:GetItemCount(0) == 0 and d:GetItemCount(0, 1) == 2)
        assert(d:GetItemCount(1, 0, g) == 1 and d:GetItemCount(0, 1, g, 19) == 1)
        assert(d:GetItemCount(0, 1, g, 19, 1) == 0)
        local list = d:FindItemsByType(g, 0, 0, 99)
        assert(#list == 2 and list[1] == a and list[2] == c)
        assert(d:FindItemByType(g) == a and d:FindItemByType(g, 0, 1) == b)
        assert(d:FindItemByType(g, 8, 0, 1) == c and select('#', d:FindItemByType(g, 8, 0, 99)) == 0)
        list = d:FindItemsByValueType(g, 0, 42, 99, 99)
        assert(#list == 2 and list[1] == a and list[2] == b)
        assert(d:FindItemByValueType(g, 0, 42, 1) == b)
        assert(d:FindItemByValueType(g, 7, 42) == a and d:FindItemByValueType(g, 8, 19, 0, 1) == c)
        assert(select('#', d:FindItemsByType(g, 99)) == 0 and select('#', d:FindItemsByValueType(g, 7, 19)) == 0)
        assert(d:FindItemByID(c:GetID()) == c and select('#', d:FindItemByID(-1)) == 0)
        assert(not a:IsChild() and select('#', d:GetItemParent(a)) == 0)
        local order = {}
        for i in d:Items() do order[#order + 1] = i end
        assert(#order == 3 and order[1] == a and order[2] == b and order[3] == c)
        assert(not d:HasUnacceptableItems())
        d:SetUnacceptableItem(0)
        d:SetUnacceptableItemByID(c:GetID())
        assert(d:HasUnacceptableItems() and a:IsUnacceptable() and not b:IsUnacceptable() and c:IsUnacceptable())
    )");
    auto& items = deal.GetItems();
    check(items.size() == 3 && items.front()->GetValueType().bits == 42 &&
          items[1]->GetFromPlayer() == 1 && items[2]->IsUnacceptable(), "Lua edits the owning deal");
    const auto& parameters = items.front()->GetParameters();
    const auto child = GameCore::Utilities::MakeHash("child");
    check(parameters.at(9).flags == 0x05000000 && parameters.at(11).type == 4 &&
          parameters.at(13).type == 4 && context.parameter_manager.names.at(child) == "child" &&
          !lua::ScriptMapBindings::Get(L).propertyNames.names.contains(child), "deal key registry and float tags");
    std::stringstream stream;
    items.front()->WriteParameters(stream);
    GameCore::Diplomacy::Deal::Item::Gold loaded(context);
    loaded.ReadParameters(stream);
    check(loaded.parameters == parameters && stream.peek() == EOF, "Lua variants survive the parameter stream");
    GameCore::Diplomacy::Deal::Item::Gold copy(context);
    copy.Assign(*items.front());
    copy.parameters.at(9).AsMap()->at(child).AsMap()->SetVariant(3, false);
    check(bool(parameters.at(9).AsMap()->at(child).AsMap()->at(3)), "nested assignment owns its children");
    std::weak_ptr<Data::TypedVariantMap> previous = parameters.at(9).entries;
    run(L, R"(
        local a = offer:FindItemByType(goldType, 7)
        a:SetParameterValue(9, "replacement")
        assert(a:GetParameterValue(9) == "replacement")
        a:SetParameterValue(9, nil)
        assert(select('#', a:GetParameterValue(9)) == 0)
    )");
    check(previous.expired(), "replacing a table releases the old map");
    items[2]->SetParent(items[0].get());
    run(L, R"(
        local d, g = offer, goldType
        local parent, child = d:FindItemByType(g, 7), d:FindItemByType(g, 8)
        assert(child:IsChild() and child:GetParentID() == parent:GetID())
        assert(d:GetItemParent(child) == parent and d:GetItemParent(child:GetID()) == parent)
        d:ClearItemsByValue(0, 1, g, 8)
        d:ClearItemsByType(0)
        assert(d:GetItemCount() == 3)
        d:ClearItemsByValue(0, 1, g, 8, 19)
        assert(d:GetItemCount() == 2)
        d:RemoveItem(parent)
        assert(d:GetItemCount() == 1)
        d:RemoveItem(0)
        assert(d:GetItemCount() == 0)
        local id = d:AddItemOfType(g):GetID()
        assert(d:RemoveItemByID(id) and not d:RemoveItemByID(id))
        d:AddItemOfType(g, 0, 1, 8)
        d:AddItemOfType(g)
        d:AddItemOfType(g, 1)
        d:ClearItemsByType(0, 1, g, 8)
        assert(d:GetItemCount() == 2)
        d:ClearItemsByType(1, 0, g)
        assert(d:GetItemCount() == 1)
        d:ClearItemsByType(0, 1)
        assert(d:GetItemCount() == 0)
        d:ClearItemsByType()
        assert(not d:IsDemand())
        offer, goldType = nil, nil
    )");
    check(items.empty() && !deal.IsDemand(), "Lua clears deal state");
}

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    GameCore::Player::Diplomacy players[2];
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{2};
    Contact::Manager contacts{f.game, relations, sessions, 4, &f.sight};
    GameCore::Player::Treasury money{0};
    TreasuryInputs gold;
    GameCore::Player::Resources stock{Economic{100}, {}};
    Deals::Treaties terms{relations};
    Deals::Context context;
    Diplomacy::WarContext wars{context};
    Diplomacy::ProposalEffects proposals{wars};
    Diplomacy::DiplomacyState state{contacts, proposals};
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
        context.players.emplace(i, Deals::Player{money, gold, stock});
        context.players.at(i).major = true;
    }
    f.game.InitializeLists();
    f.sight.Initialize(5, 4, false, false);
    terms.alive = f.game.lists.alive;
    state.Bind();
    Diplomacy::PlayerDiploInitParameters params;
    params.serialization = true;
    for (int i : {0, 1}) players[i].Initialize(i, state, params);

    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    check(L, "VM");
    luaL_openlibs(L);
    host.Bind(L);
    dealChecks(L, context);
    run(L, "GameCoreState = true");
    lua::XP2::IPlayerDiplomacy::Register(L);
    lua::XP2::IGameDiplomacy::Register(L);
    lua::IGame::Register(L);
    lua::IPlayer::Register(L);
    lua::IPlayerVisibility::Register(L);
    lua::IMap::Register(L);
    std::vector<unsigned> events;
    contacts.report = [&](unsigned event, GameCore::Player::ComponentID source, int a, int b) {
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
