#include "GameCore/AI/Lists/Handler.hpp"

#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Player/Instance.hpp"

#include <stdexcept>
#include <utility>
#include <vector>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace {

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

} // namespace

void test_handler_add_list_directly_triggered_trees() {
    sqlite3* raw{};
    check(sqlite3_open(":memory:", &raw) == 0, "open triggered tree database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(sqlite3_exec(raw, R"(
        CREATE TABLE Leaders(LeaderType TEXT PRIMARY KEY, Name TEXT NOT NULL, InheritFrom TEXT);
        CREATE TABLE LeaderTraits(LeaderType TEXT, TraitType TEXT, PRIMARY KEY(LeaderType,TraitType));
        CREATE TABLE CivilizationTraits(CivilizationType TEXT, TraitType TEXT, PRIMARY KEY(CivilizationType,TraitType));
        CREATE TABLE AgendaTraits(AgendaType TEXT, TraitType TEXT, PRIMARY KEY(AgendaType,TraitType));
        CREATE TABLE Difficulties(DifficultyType TEXT PRIMARY KEY, Name TEXT NOT NULL);
        INSERT INTO Difficulties VALUES ('DIFFICULTY_SETTLER','Settler'),
                                        ('DIFFICULTY_CHIEFTAIN','Chieftain'),
                                        ('DIFFICULTY_WARLORD','Warlord');
        CREATE TABLE TriggeredBehaviorTrees(TriggerType TEXT PRIMARY KEY);
        INSERT INTO TriggeredBehaviorTrees(rowid, TriggerType) VALUES (10, 'TREE_A'), (20, 'TREE_B');
        CREATE TABLE AiLists(ListType TEXT NOT NULL, LeaderType TEXT, AgendaType TEXT, System TEXT NOT NULL,
            MinDifficulty TEXT, MaxDifficulty TEXT);
        CREATE TABLE AiFavoredItems(ListType TEXT, Item TEXT NOT NULL, Favored BOOLEAN NOT NULL DEFAULT 1,
            Value INTEGER NOT NULL DEFAULT 0, StringVal TEXT, TooltipString TEXT);
        INSERT INTO AiLists VALUES
            ('TreeList', NULL, NULL, 'TriggeredTrees', NULL, NULL),
            ('TreeListMin', NULL, NULL, 'TriggeredTrees', 'DIFFICULTY_CHIEFTAIN', NULL),
            ('TreeListMax', NULL, NULL, 'TriggeredTrees', NULL, 'DIFFICULTY_WARLORD');
        INSERT INTO AiFavoredItems(rowid, ListType, Item, Favored, Value, StringVal) VALUES
            (1, 'TreeList', 'TREE_A', 1, 5, 'OP_A'),
            (2, 'TreeList', 'TREE_B', 1, 9, 'OP_B'),
            (3, 'TreeList', 'TREE_MISSING', 1, 1, 'OP_X'),
            (4, 'TreeListMin', 'TREE_A', 1, 5, 'OP_A'),
            (5, 'TreeListMax', 'TREE_B', 1, 9, 'OP_B');
    )", nullptr, nullptr, nullptr) == 0, "seed triggered tree list");

    auto* prevContext = GameCore::Context::Globals::GetContext();
    Simulation::Test::DefinitionContext fixture;
    struct RestoreContext {
        GameCore::Context::Instance* prev;
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = prev; }
    } restore{prevContext};

    fixture.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    fixture.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();

    using Handler = GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>;
    Handler::LIST playerTrees;
    playerTrees.push_back(GameCore::AI::TriggeredTreeInfo{});
    playerTrees.push_back(GameCore::AI::TriggeredTreeInfo{});
    Handler handler;
    std::vector<int> applied;
    handler.Initialize(
        "TriggeredBehaviorTrees", "TriggerType", "TriggeredTrees",
        GameCore::AI::TriggeredTreeInfo{},
        [] { return 2; },
        [](int row) { return row == 10 ? 0 : 1; },
        [](Handler::LIST&) {},
        [&](Database::IDatabaseQuery1* query, GameCore::AI::TriggeredTreeInfo&, bool remove) {
            applied.push_back((remove ? -1 : 1) * query->GetInt(0));
        },
        [&](GameCore::Player::Instance&) -> Handler::LIST& { return playerTrees; });

    auto& player = fixture.game.players[0];
    handler.AddListDirectly(nullptr, player, GameCore::HandicapTypes{1}, false);
    check(applied.empty(), "null list name ignored");

    handler.AddListDirectly("TreeList", player, GameCore::HandicapTypes{1}, false);
    check(applied == (std::vector<int>{10, 20}), "AddListDirectly applies matching rows and skips unknown");

    applied.clear();
    handler.AddListDirectly("TreeList", player, GameCore::HandicapTypes{1}, true);
    check(applied == (std::vector<int>{-10, -20}), "AddListDirectly forwards remove flag");

    applied.clear();
    handler.AddListDirectly("TreeListMin", player, GameCore::HandicapTypes{0}, false);
    check(applied.empty(), "AddListDirectly skips rows above player handicap MinDifficulty");
    handler.AddListDirectly("TreeListMin", player, GameCore::HandicapTypes{1}, false);
    check(applied == (std::vector<int>{10}), "AddListDirectly applies rows meeting MinDifficulty");

    applied.clear();
    handler.AddListDirectly("TreeListMax", player, GameCore::HandicapTypes{3}, false);
    check(applied.empty(), "AddListDirectly skips rows at or above MaxDifficulty");
    handler.AddListDirectly("TreeListMax", player, GameCore::HandicapTypes{2}, false);
    check(applied == (std::vector<int>{20}), "AddListDirectly applies rows below MaxDifficulty");

    applied.clear();
    playerTrees.clear();
    handler.AddListDirectly("TreeList", player, GameCore::HandicapTypes{1}, false);
    check(applied.empty(), "empty target list returns early");
}
