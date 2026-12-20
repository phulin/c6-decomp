#include "GameCoreLock.hpp"
#include "GameCore/Lua/IGameEffects.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameEffects/Functions.hpp"
#include "Database/Sqlite.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Instance.hpp"
#include "DefinitionContext.hpp"
#include "EffectOwnerFixture.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace {
using GameCore::Lua::IGameEffects;

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "Lua stack balance");
}

void dispatch() {
    int visits = 0;
    GameCore::ExecuteGameCore([&] { GameCore::ExecuteGameCore([&] { ++visits; }); });
    check(visits == 1, "nested standalone dispatch");

    Simulation::Test::LockedEngine engine;
    auto read = [counter = 0, &engine, &visits]() mutable {
        check(++counter == 1 && engine.depth == 1, "by-value dispatch under engine lock");
        GameCore::ExecuteGameCore([&] {
            check(engine.depth == 2, "recursive engine acquisition");
            ++visits;
        });
        check(engine.depth == 1, "inner release");
    };
    GameCore::ExecuteGameCore(read);
    GameCore::ExecuteGameCore(read);
    check(engine.depth == 0 && engine.acquisitions == 4 && visits == 3, "balanced dispatch");
    struct Interrupted {};
    try {
        GameCore::ExecuteGameCore([] { throw Interrupted{}; });
        check(false, "exception must propagate");
    } catch (Interrupted&) {
        check(engine.depth == 0 && engine.acquisitions == 5, "release during C++ unwind");
    }
}

void exercise() {
    Simulation::Test::LockedEngine engine;
    OwnerFixture f;
    init::MinorCivBonuses bonuses;
    Modifiers::AttachmentBindings bindings{nullptr, f.grants, bonuses, {}, {}};
    GameEffects::Instance game(f.objects.pool);
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    IGameEffects::Register(L);
    check(!IGameEffects::GetInstance(L, 0), "initially unbound");
    run(L, R"(
        g = GameEffects
        function none(...) assert(select('#', ...) == 0) end
        assert(g.GetModifierCount(7) == 0 and #g.GetModifiers() == 0)
        assert(g.GetRequirementCount() == 0 and g.GetRequirementSetCount() == 0)
        none(g.GetRequirements())
        none(g.GetRequirementSets())
        local ok, message = pcall(g.GetModifierTrackedOjectRequirementSet, 1)
        assert(not ok and message:find("Expected 2 - modifier_instance, object_instance", 1, true))
        assert(not pcall(g.GetModifierActive, {}))
        assert(not pcall(g.GetRequirementTextKey, false, "x"))
        assert(not pcall(g.GetModifierArgumentString, 1, false))
    )");
    check(engine.depth == 0 && engine.acquisitions == 6, "invalid arguments rejected before dispatch");
    IGameEffects::Bind(L, &game);
    run(L, "assert(g.GetModifierCount() == 0)");
    check(engine.depth == 0 && engine.acquisitions == 7, "bound gameplay lookup");
    check(IGameEffects::GetInstance(L, 99) == &game && GameEffects::GetObjectPool(game) == &f.objects.pool,
          "borrowed instance and object pool");
    auto city = f.objects.MakeObject(&f.city);
    const int owner = city->GetInstanceId();
    check(GameEffects::GetModifierObject(game, owner) == city, "live object identity");
    auto transient = f.objects.pool.Share(std::make_shared<GameEffects::Objects::ModifierObject>());
    const int expired = transient->GetInstanceId();
    transient.reset();
    check(!GameEffects::GetModifierObject(game, expired), "expired object");
    auto& rules = game.GetRequirementSystem();
    auto leafDef = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    leafDef->id = "eligible";
    leafDef->type = 11;
    leafDef->likeliness = -13;
    leafDef->arguments = {{"X", "a"}, {"X", "b"}};
    auto setDef = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    setDef->id = "gate";
    setDef->type = 12;
    setDef->members = {"eligible"};
    struct NestedRequirement final : GameEffects::Requirements::ConstRequirement {
        std::vector<GameEffects::RequirementReference> children;
        std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> sets;
        std::vector<GameEffects::RequirementReference> GetInnerRequirements() const override { return children; }
        std::vector<std::shared_ptr<Simulation::Requirements::RequirementSet>> GetInnerRequirementSets() const override {
            return sets;
        }
    };
    rules.leaf_types[11] = {[] { return std::make_shared<NestedRequirement>(); }, {}};
    rules.set_types[12] = [] { return std::make_shared<GameEffects::RequirementSets::TestAll>(); };
    rules.AddRequirementDefinition(leafDef);
    rules.AddRequirementSetDefinition(setDef);
    auto leaf = rules.GetRequirement(city, city, "eligible");
    leaf->ForceState(GameEffects::RequirementState::Met);
    auto& system = game.GetModifierSystem();
    auto effect = bindings.Factory(42, "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL");
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->type = 0xfffffffe;
    def->id = "level";
    def->arguments = {{"Amount", "3"}, {"Text", "VALUE"}};
    def->owner_set = def->subject_set = "gate";
    system.GetLibrary().Register(def->type,
        std::make_shared<GameEffects::Factories::DynamicModifierFactory>(rules.Resolver(), nullptr,
            std::make_shared<Modifiers::EffectFactory>(effect.value())));
    system.AddModifierDefinition(def);
    const auto previous = f.city.max_unit_level;
    auto mod = system.AttachModifier(city, def, true).modifier;
    check(mod && f.city.max_unit_level == previous + 3, "real modifier applied");
    auto set = mod->GetTrackedObjectRequirementSet(city);
    check(set && set == mod->GetOwnerRequirementSet(), "shared set");
    auto number = [L](const char* name, int value) {
        lua_pushinteger(L, value);
        lua_setfield(L, GameCore::Lua::detail::globals, name);
    };
    number("owner", owner);
    number("id", mod->GetInstanceId());
    number("s", set->GetInstanceId());
    number("r", leaf->GetInstanceId());
    number("mc", mod.use_count() + 1);
    number("oc", city.use_count() + 1);
    number("rc", leaf.use_count() + 1);
    number("sc", set.use_count() + 1);
    run(L, R"(
        assert(g.GetModifierCount() == 1 and g.GetModifiers()[1] == id)
        assert(g.GetModifierActive(tostring(id)) == true and g.GetModifierActive(-99) == false)
        assert(g.GetModifierReferenceCount(id) == mc and g.GetObjectReferenceCount(owner) == oc)
        assert(g.GetRequirementReferenceCount(r) == rc and g.GetRequirementSetReferenceCount(s) == sc)
        assert(g.GetModifierOwner(id) == owner and g.GetObjectsPlayerId(owner) == 0)
        assert(g.GetModifierOwnerRequirementSet(id) == s)
        assert(g.GetModifierSubjectCount(id) == 1 and g.GetModifierSubjects(id)[1] == owner)
        assert(g.GetModifierTrackedObjectCount(id) == 1)
        none(g.GetModifierTrackedObjects(id))
        assert(g.GetModifierTrackedOjectRequirementSet(id, owner) == s)
        none(g.GetModifierTrackedOjectRequirementSet(id, -99))
        none(g.GetModifierTrackedOjectRequirementSet(-99, owner))
        none(g.GetModifierOwner(-99))
        none(g.GetObjectsPlayerId(-99))
        local m = g.GetModifierDefinition(id)
        assert(m.Id == "level" and m.Type == -2 and m.IsPermanent == false and m.IsRunOnce == false)
        assert(m.OwnerRequirementSetId == "gate" and m.SubjectRequirementSetId == "gate")
        assert(m.Arguments.Amount == "3" and g.GetModifierArgumentString(id, "Text") == "VALUE")
        none(g.GetModifierArgumentString(id, "missing"))
        assert(g.GetRequirementCount() == 1 and g.GetRequirements()[1] == r)
        assert(g.GetRequirementSetCount() == 1 and g.GetRequirementSets()[1] == s)
        local req = g.GetRequirementDefinition(r)
        assert(req.Id == "eligible" and req.Type == 11 and req.Arguments.X == "b")
        assert(req.IsInverse == false and req.Triggered == 0 and req.Likeliness == -13)
        local gate = g.GetRequirementSetDefinition(s)
        assert(gate.Id == "gate" and gate.Type == 12 and gate.Requirements[1] == "eligible")
        assert(g.GetRequirementContext(r) == owner and g.GetRequirementSubject(r) == owner)
        assert(g.GetRequirementSetContext(s) == owner and g.GetRequirementSetSubject(s) == owner)
        assert(g.GetRequirementSetInnerRequirements(s)[1] == r)
        none(g.GetRequirementInnerRequirements(r))
        none(g.GetRequirementInnerRequirementSets(r))
        assert(g.GetRequirementState(r) == "Met" and g.GetRequirementSetState(s) == "Met")
        assert(g.GetRequirementContext(-99) == 0 and g.GetRequirementSetReferenceCount(-99) == 0)
        none(g.GetRequirementDefinition(-99))
        none(g.GetRequirementSetDefinition(-99))
        none(g.GetRequirementState(-99))
        none(g.GetModifierTextKey(id, "test"))
    )");
    auto unit = f.objects.MakeObject(&f.unit);
    mod->OnCollectionItemAddedOrRemoved(unit, true);
    auto unitSet = mod->GetTrackedObjectRequirementSet(unit);
    check(unitSet && unitSet != set, "independent tracked subject requirement");
    auto& nested = dynamic_cast<NestedRequirement&>(*leaf);
    nested.children = unitSet->GetRequirements();
    nested.sets = {unitSet, nullptr, set};
    number("child", nested.children.at(0)->GetInstanceId());
    number("unit", unit->GetInstanceId());
    number("unitSet", unitSet->GetInstanceId());
    number("first", mod->GetTrackedObjects().front()->GetInstanceId());
    run(L, R"(
        local nested = g.GetRequirementInnerRequirementSets(r)
        assert(#nested == 2 and nested[1] == unitSet and nested[2] == s)
        assert(g.GetRequirementInnerRequirements(r)[1] == child)
        none(g.GetRequirementInnerRequirements(-99))
        none(g.GetRequirementInnerRequirementSets(-99))
        none(g.GetRequirementSetInnerRequirements(-99))
        assert(g.GetRequirementSubject(-99) == 0 and g.GetRequirementSetSubject(-99) == 0)
        assert(g.GetRequirementSetContext(-99) == 0)
        none(g.GetRequirementSetState(-99))
        local objects = g.GetModifierTrackedObjects(id)
        assert(#objects == 2 and objects[1] == first and objects[2] ~= first)
        assert(g.GetModifierTrackedOjectRequirementSet(id, unit) == unitSet)
        assert(g.GetRequirementSetContext(unitSet) == owner and g.GetRequirementSetSubject(unitSet) == unit)
        assert(g.GetRequirementSetState(unitSet) == "NotMet")
        assert(g.GetModifierSubjectCount(id) == 1)
    )");
    nested.sets.clear();
    nested.children.clear();
    mod->OnCollectionItemAddedOrRemoved(unit, false);
    run(L, "none(g.GetModifierTrackedOjectRequirementSet(id, unit))");
    sqlite3* raw = nullptr;
    check(!sqlite3_open(":memory:", &raw), "open catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    Test::DefinitionContext fixture;
    fixture.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE ModifierStrings(ModifierId, Context, Text);
        CREATE TABLE RequirementStrings(RequirementId, Context, Text);
        INSERT INTO ModifierStrings VALUES ('level','test','LEVEL'), ('eligible','test','OTHER');
        INSERT INTO RequirementStrings VALUES ('eligible','test','REQUIREMENT');
    )", nullptr, nullptr, nullptr), "text keys");
    run(L, R"(
        assert(g.GetModifierTextKey("level", "test") == "LEVEL")
        assert(g.GetModifierTextKey(id, "test", 1) == "LEVEL")
        assert(g.GetRequirementTextKey("eligible", "test") == "OTHER")
        assert(g.GetRequirementTextKey(r, "test") == "REQUIREMENT")
        none(g.GetRequirementTextKey(r, "missing"))
    )");
    check(system.ClearModifier(mod->GetInstanceId()), "clear modifier");
    mod.reset();
    check(f.city.max_unit_level == previous, "effect removed");
    run(L, "none(g.GetModifierDefinition(id)) assert(g.GetModifierCount() == 0)");
    IGameEffects::Bind(L, nullptr);
    run(L, "assert(g.GetRequirementCount() == 0)");
}
} // namespace

int main() { dispatch(); exercise(); }
