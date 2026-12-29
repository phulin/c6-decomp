#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
// These private templates are instantiated here with test types.
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.cpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.cpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <cassert>
#include <cstdlib>

namespace {
using namespace GameCore;

struct Row {
    unsigned index, hash;
    const char* name;
    unsigned GetCollectionIndex() const { return index; }
    unsigned GetTypeHash() const { return hash; }
    const char* GetTypeName() const { return name; }
    const char* GetName() const { return "display"; }
    const char* GetDescription() const { return "description"; }
};

void definitionMap() {
    using Entry = std::pair<const std::string, std::shared_ptr<int>>;
    std::MSVC2012::unordered_map<std::string, std::shared_ptr<int>, std::MSVC2012::hash<std::string>,
                                 std::equal_to<std::string>, std::allocator<Entry>> definitions;
    const auto& view = definitions;
    assert(view.find("absent") == view.end());
    auto first = definitions.emplace("first", std::make_shared<int>(7));
    assert(first.second);
    const auto* original = &*first.first;
    for (int i = 0; i < 140; ++i) {
        auto inserted = definitions.emplace(std::to_string(i), std::make_shared<int>(i));
        assert(inserted.second);
    }
    definitions.reserve(500);
    auto duplicate = definitions.emplace("first", std::make_shared<int>(9));
    assert(!duplicate.second && &*duplicate.first == original && *original->second == 7);
    assert(view.size() == 141);
    for (int i = 0; i < 140; ++i) {
        auto it = view.find(std::to_string(i));
        assert(it != view.end() && *it->second == i);
    }
    definitions.clear();
    assert(view.size() == 0 && view.find("first") == view.end());
    definitions.emplace("first", std::make_shared<int>(11));
    assert(*definitions.find("first")->second == 11);
}

void definitions() {
    Definition::DefinitionCollectionWithTypeIndex<Row> rows;
    rows.push_back(new Row{5, 4096, "A"});
    rows.push_back(new Row{8, 4096, "B"});
    rows.push_back(new Row{6, 8192, "A"});
    using namespace Exports;
    assert(GetTypeHashT(rows, 0) == 4096 && GetTypeHashT(rows, 2047) == UINT32_MAX);
    assert(GetTypeHashT(rows, 2048) == 2048 && GetTypeIndexT(rows, 4096) == 0);
    assert(GetTypeIndexT(rows, 3) == UINT32_MAX && GetTypeIndexT(rows, 2) == 2);
    assert(std::string(GetTypeNameT(rows, 4096)) == "B");
    assert(std::string(GetTypeDisplayNameT(rows, 1)) == "display");
    assert(std::string(GetTypeDisplayDescriptionT(rows, 8192)) == "description");
    assert(!*GetTypeNameT(rows, 2048));

    GameEffects::ArgumentList args;
    args.emplace_back("row", "A");
    args.emplace_back("list", " B ,, bad,A , B");
    // Each A matches two rows. Sixteen occurrences fill all 32 output slots.
    std::string repeated = "A";
    for (int i = 1; i < 16; ++i) repeated += ",A";
    args.emplace_back("full", repeated);
    GameEffects::ArgumentProcessor processor(args, {});
    assert(processor.GetDefinitionIndex({"row!", 3}, rows, 4) == 5);
    assert(processor.GetDefinitionHash("row", rows, 4) == 4096);
    assert(processor.GetDefinitionHash("absent", rows, UINT64_MAX) == UINT64_MAX);
    assert(processor.GetDefinitionIndex("absent", rows, 4) == 4);
    std::array<unsigned, 32> indices{};
    assert(processor.GetDefinitionIndices("list", rows, indices) == indices.begin() + 4);
    assert(indices[0] == 8 && indices[1] == 5 && indices[2] == 6 && indices[3] == 8);
    assert(processor.GetDefinitionIndices("full", rows, indices) == indices.end());
    for (std::size_t i = 0; i < indices.size(); i += 2)
        assert(indices[i] == 5 && indices[i + 1] == 6);
}

void registration() {
    struct Base { virtual ~Base() = default; };
    struct Derived : Base {};
    AutoRegister<Base, Derived> first, second;
    auto& types = StaticRegistry<Base>::GetTypes();
    assert(types.size() == 2 && types[0] != types[1]);
    types.clear();
    Game::DiplomaticRelationship<int> relationship;
    assert(relationship.GameTurn == -1);
    std::weak_ptr<unsigned> retained;
    {
        GameEffects::FactoryRepository<unsigned, std::shared_ptr<unsigned>> repo;
        assert(!repo.Find(0) && !repo.Register(0, {}));
        for (unsigned i = 0; i < 1025; ++i)
            assert(repo.Register(i, std::make_shared<unsigned>(i)));
        retained = repo.Find(0);
        assert(!repo.Register(0, std::make_shared<unsigned>(3)));
        for (unsigned i = 0; i < 1025; ++i) assert(*repo.Find(i) == i);
        assert(!retained.expired() && !repo.Find(1025));
    }
    assert(retained.expired());
}

struct Engine : Interfaces::IEngineUtility1 {
    int depth = 0;
    void* QueryInterface(::Types::GUID) override { return nullptr; }
    void Destroy() override {}
    Interfaces::IScriptSystem1* GetScriptSystem() override { return nullptr; }
    Interfaces::ILoggingManager1* GetLoggingManager() override { return nullptr; }
    Interfaces::IAchievements1* GetAchievements() override { return nullptr; }
    Interfaces::IHallofFame1* GetHallofFame() override { return nullptr; }
    bool HasGameCoreLock() override { return depth != 0; }
    void GetGameCoreLock() override { ++depth; }
    void ReleaseGameCoreLock() override { --depth; }
    bool TryGameCoreLock() override { std::abort(); }
    bool IsGameCoreThread() override { std::abort(); }
    bool IsGameCoreExecuting() override { std::abort(); }
    bool IsAppThread() override { std::abort(); }
    bool RequestTurnUnready(PlayerTypes, Events::TurnRequest::RequestSubTypes) override { std::abort(); }
    int SendMessage(unsigned int) override { std::abort(); }
    int SendMessage(Serialization::MemoryOStream&) override { std::abort(); }
    int SendMessageToLocal(unsigned int) override { std::abort(); }
    int SendMessageToLocal(Serialization::MemoryOStream&) override { std::abort(); }
    void RegisterEvent(unsigned int) override { std::abort(); }
    void RegisterEventParameter(unsigned int, unsigned int, unsigned int) override { std::abort(); }
    int SendEvent(unsigned int, Serialization::OStream&) override { std::abort(); }
    int SendEvent(unsigned int, const Data::TypedVariantMap&) override { std::abort(); }
    int SendCacheUpdate(unsigned int, unsigned int, Events::CacheEventStreamID) override { std::abort(); }
    int SendCacheUpdate(unsigned int, Events::CacheEventStreamID) override { std::abort(); }
    int SendStatus(unsigned int, PlayerTypes, const Data::TypedVariantMap&) override { std::abort(); }
    int SendNotification(unsigned int, PlayerTypes, const Data::TypedVariantMap&) override { std::abort(); }
    PlayerTypes GetNetworkLocalPlayerID() override { std::abort(); }
    void GetPathList(const char*, ::Types::Vector<::String::BufferIOPath<260>, ::Types::LinearAlloc::Default<1, 0>>&) override { std::abort(); }
    bool GetFolder(const char*, ::String::BufferIOPath<260>&) const override { std::abort(); }
    void BeginReportingBlock(unsigned int) override { std::abort(); }
    void EndReportingBlock(unsigned int) override { std::abort(); }
    unsigned int GetTypeHash(PlayerColorTypes) override { std::abort(); }
    const char* GetTypeName(PlayerColorTypes) override { std::abort(); }
    FGameSyncInterface* GetGameSyncManager() const override { std::abort(); }
    FAutoArchiveFactory* GetAutoArchiveFactory() const override { std::abort(); }
    void ActionProcessed(ActionTypes) const override { std::abort(); }
    bool IsRequestingPlayerReactivation(PlayerTypes) const override { std::abort(); }
    void SetConfiguration(const Data::TypedVariantMap&) override { std::abort(); }
    int SendConfigurationEvent(unsigned int, const Data::TypedVariantVectorMap&, Data::TypedVariantMap*) override { std::abort(); }
    const char* GetGameplayDatabaseUri() const override { std::abort(); }
    const char* GetConfigurationDatabaseUri() const override { std::abort(); }
    bool IsModPath(const wchar_t*) const override { std::abort(); }
    bool ResolveModPath(const wchar_t*, ::String::BufferIOPath<260>&) const override { std::abort(); }
    const LocalOptions::MapType& GetLocalOptions() override { std::abort(); }
    const LocalOptions::MapType& GetLocalOptions(unsigned int) override { std::abort(); }
    AllowanceTypes GetCapabilityAllowance(PlayerTypes, unsigned int) const override { std::abort(); }
};

void execution() {
    struct Binding : Context::Globals { using Globals::ms_pkEngineUtility; };
    Engine engine;
    Binding::ms_pkEngineUtility = &engine;
    ExecuteGameCore([&] {
        assert(engine.depth == 1);
        ExecuteGameCore([&] { assert(engine.depth == 2); });
        assert(engine.depth == 1);
    });
    assert(!engine.depth);
    Binding::ms_pkEngineUtility = nullptr;
}

void collectors() {
    using Signals = Player::Signals;
    using Status = AI::OffTurnProcessingStatus;
    decltype(Signals::OnOffTurnProcessing) turn;
    assert(!turn.Dispatch({}));
    auto skip = turn.Subscribe([](auto) { return Status::NOT_PROCESSED; });
    assert(!turn.Dispatch({}));
    auto stop = turn.Subscribe([](auto) { return Status::PROCESSED_STOP; });
    auto after = turn.Subscribe([](auto) { assert(false); return Status::PROCESSED_CONTINUE; });
    assert(turn.Dispatch({}));

    decltype(Signals::RequestCampLocation) camp;
    assert(!camp.Dispatch({}, 0).IsValid());
    auto bad = camp.Subscribe([](auto, int) { return PlotCoord(-9999, 1); });
    auto good = camp.Subscribe([](auto, int) { return PlotCoord(3, 1); });
    int calls = 0;
    auto later = camp.Subscribe([&](auto, int) { ++calls; return PlotCoord(4, 2); });
    assert(camp.Dispatch({}, 0).x == 3 && calls == 1);

    decltype(Signals::OnRequestUnits) units;
    using Units = decltype(units.Dispatch({}, 0, false, 0));
    auto callback = [](auto, int, bool, unsigned id) {
        Units values;
        values.push_back(id + 1);
        values.push_back(id + 2);
        return Units(values);
    };
    auto first = units.Subscribe(callback);
    auto second = units.Subscribe(callback);
    auto result = units.Dispatch({}, 0, false, 7);
    assert(result.size() == 4 && result[0] == 8 && result[1] == 9 && result[2] == 8 && result[3] == 9);
}
} // namespace

int main() {
    definitionMap();
    definitions();
    registration();
    execution();
    collectors();
}
