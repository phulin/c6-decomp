#include "GameCore/Reporting/Status/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Cache/Entry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "Localization/String.hpp"
#include "DefinitionContext.hpp"
#include <cstring>
#include <stdexcept>
#include <utility>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using GameCore::Cache::Dispatcher;
using GameCore::Cache::Entry;
using GameCore::Events::EventData1;
using GameCore::Reporting::Value;
using namespace GameCore::Reporting::Event;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Services : GameCore::Context::Globals {
    using Globals::ms_pkEngineUtility;
};

struct Engine : GameCore::Interfaces::IEngineUtility1 {
    void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override { throw std::logic_error("unexpected cache event"); }
    void BeginEventBlock(unsigned) override { throw std::logic_error("unexpected block"); }
    void EndEventBlock(unsigned) override { throw std::logic_error("unexpected block"); }
    bool HasGameCoreLock() override { return false; }
    void GetGameCoreLock() override {}
    void ReleaseGameCoreLock() override {}
    std::string order;
    Data::TypedVariantMap last;
    Data::TypedVariantMap* root = nullptr;
    int SendConfigurationEvent(unsigned event, const Data::TypedVariantVectorMap& values,
                               Data::TypedVariantMap* target) override {
        check(event == 77 && target == root && values.GetVariant(0xa1e5a149).AsUnsigned() == 99,
              "configuration type, subtype and original root");
        if (values.GetSize() == 2) {
            check(values.GetVariant(0xf06a2af2).AsInt() == -1, "signed configuration player");
            order += 'P';
        } else {
            check(values.GetSize() == 1, "configuration subtype only");
            order += 'G';
        }
        return 31;
    }
    int SendStatus(unsigned event, PlayerTypes player, const Data::TypedVariantMap& map) override {
        check(event == 42 && player == PlayerTypes(-1), "status parent event and recipient");
        order += 'S';
        last = map;
        return 0;
    }
    int SendEvent(unsigned event, const Data::TypedVariantMap& map) override {
        check(event == 42, "event hash");
        order += 'E';
        last = map;
        return 91;
    }
};

template<class T>
void array_value(T first, T second, unsigned type) {
    T source[] = {first, second};
    GameCore::Reporting::Value v(72, source, 2);
    source[0] = second;
    const auto& typed = v.GetValue();
    check(v.GetKey() == 72 && typed.type == type && typed.flags == 0x21000002 &&
          typed.element_size == sizeof(T) && typed.bytes.size() == sizeof(source) &&
          std::memcmp(typed.bytes.data(), &first, sizeof(T)) == 0, "typed array ownership");
}

void values() {
    check(bool(Value(1, true).GetValue()) && GameCore::Reporting::Value(1, -2).GetValue().AsInt() == -2 &&
          GameCore::Reporting::Value(1, UINT32_MAX).GetValue().AsUnsigned() == UINT32_MAX, "scalar kinds");
    check(float(Value(1, -0.25f).GetValue()) == -0.25f &&
          int64_t(Value(1, INT64_MIN).GetValue()) == INT64_MIN &&
          uint64_t(Value(1, UINT64_MAX).GetValue()) == UINT64_MAX, "wide scalar kinds");
    check(GameCore::Reporting::Value(1, "abc").GetValue().bytes == std::string("abc", 4) &&
          bool(Value(1, u"").GetValue()) && !bool(Value(1, static_cast<const char16_t*>(nullptr)).GetValue()),
          "XP2 char16 constructor tests pointer presence");
    array_value(true, false, 1);
    array_value(-1, 2, 2);
    array_value(1u, 2u, 3);
    array_value(1.5f, 2.5f, 4);
    array_value(INT64_MIN, INT64_MAX, 20);
    array_value(UINT64_MAX, uint64_t(0), 21);
    Data::TypedVariant source;
    source.Set("a non-inline payload for move and copy");
    GameCore::Reporting::Value copy(1, source);
    GameCore::Reporting::Value moved(2, &source);
    check(!source.type && source.bytes.empty() && moved.value.bytes == copy.value.bytes &&
          !GameCore::Reporting::Value(3, static_cast<Data::TypedVariant*>(nullptr)).value.type, "transfer clears source");
    source.entries = std::make_shared<Data::TypedVariantMap>();
    source.type = 10;
    std::weak_ptr<Data::TypedVariantMap> lifetime = source.entries;
    {
        GameCore::Reporting::Value owner(1, &source);
        check(!source.entries && !lifetime.expired(), "move nested map");
    }
    check(lifetime.expired(), "value destructor releases map");
}

void decoding() {
    GameCore::Events::EventData base(4);
    GameCore::Player::UnitID unit;
    GameCore::Player::CityID city;
    GameCore::Player::DistrictID district;
    EventData1 data;
    check(base.hType == 4 && data.hType == 0x6447c33d && unit.GetType() == 1 && city.GetType() == 2 &&
          district.GetType() == 3 && data.kUnit1.IsInvalid() && !data.pszMessage, "default event");
    Data::TypedVariantMap fields;
    AddIDs({PlayerTypes(4), 3, ComponentID::UNIT}, {PlayerTypes(5), 8, ComponentID::UNIT}, fields);
    AddIDs({PlayerTypes(6), 9, ComponentID::CITY}, {PlayerTypes(7), 10, ComponentID::CITY}, fields);
    AddIDs({PlayerTypes(8), 11, ComponentID::DISTRICT}, {PlayerTypes(9), 12, ComponentID::DISTRICT}, fields);
    AddIDs({PlayerTypes(10), 13, ComponentID::IMPROVEMENT}, {PlayerTypes(1), 4, ComponentID::PLAYER_NOTIFICATION}, fields);
    AddID({PlayerTypes(3), 2, ComponentID::PLAYER_NOTIFICATION}, fields);
    AddID({PlayerTypes(1), 8, ComponentID::FORMATION}, fields);
    AddID({PlayerTypes(1), 8, ComponentID::GAME_GREATPEOPLE}, fields);
    AddLocation({3, 6}, fields);
    AddLocation({-1, 0}, 20, fields);
    GameCore::Cache::GetEventData(fields, data);
    check(fields.size() == 11 && fields.contains(0xeab69e5a) && fields.contains(0xb4f9542d) &&
          fields.at(20).type == 0 && data.kLocation == Simulation::PlotCoord{3, 6}, "component keys and location");
    check(data.kUnit1.GetID() == 3 && data.kUnit2.GetID() == 8 && data.kCity1.GetID() == 9 && data.kCity2.GetID() == 10 &&
          data.kDistrict1.GetID() == 11 && data.kDistrict2.GetID() == 12 && data.kComponentID1.GetType() == 0x46 &&
          data.kComponentID1.GetID() == 13, "repeated component types");
    fields.clear();
    int next = 0;
    for (unsigned key : {0xd6ee6f87u, 0x1a446f19u, 0x438a2440u, 0xfb364325u, 0x3fefdf17u,
                         0xf345df89u, 0x7b21f796u, 0xc39d90f3u, 0x65677463u, 0xa9cd74fdu,
                         0x949929e4u, 0x2c254e81u, 0x82dc566du, 0x4a1faafbu, 0x53777b05u, 0x4a6c4a44u})
        fields.SetVariant(key, ++next);
    GameCore::Cache::GetEventData(fields, data);
    check(int(data.kUnit1.GetOwner()) == 1 && int(data.kUnit2.GetOwner()) == 2 && data.kUnit1.GetID() == 3 && data.kUnit2.GetID() == 4 &&
          int(data.kCity1.GetOwner()) == 5 && int(data.kCity2.GetOwner()) == 6 && data.kCity1.GetID() == 7 && data.kCity2.GetID() == 8 &&
          int(data.kDistrict1.GetOwner()) == 9 && int(data.kDistrict2.GetOwner()) == 10 && data.kDistrict1.GetID() == 11 &&
          data.kDistrict2.GetID() == 12 && int(data.kComponentID1.GetOwner()) == 13 && data.kComponentID1.GetID() == 14 &&
          data.kLocation == Simulation::PlotCoord{15, 16}, "split owner and id parameters");
}

void listeners() {
    int seen = 0;
    Entry original([&](unsigned, const EventData1*, const Data::TypedVariantMap*) { ++seen; },
                   [&](const GameCore::Events::CacheEventData& event) { seen += event.kStreamID.uiID; });
    Entry copy(original), moved(std::move(copy));
    Entry assigned({}, {});
    assigned = std::move(moved);
    for (Entry* e : {&original, &copy, &moved, &assigned}) {
        e->m_kSendHandler(1, nullptr, nullptr);
        e->m_kCacheHandler({1, 2, {3, 10}});
    }
    check(seen == 44, "both move operations retain the source delegates");
    Dispatcher::Register(8, [&](unsigned event, const EventData1* data, const Data::TypedVariantMap* map) {
        check(event == 8 && !map && !data->hSubType && !data->iData1, "null map defaults");
        ++seen;
    }, {});
    Dispatcher::Send(8, nullptr);
    check(seen == 45, "cache send");
}

void configuration() {
    namespace Config = GameCore::Reporting::ConfigurationEvent;
    Engine engine;
    Data::TypedVariantMap root;
    engine.root = &root;
    Services::ms_pkEngineUtility = &engine;
    check(Config::IsEnabled() && !Config::IsSuspended() && Config::Send({77, 99}, root) == 31 &&
          Config::Send({77, 99}, PlayerTypes(-1), root) == 31 && engine.order == "GP",
          "configuration dispatch during load");
    check(Config::Enable(false) && !Config::IsEnabled() && Config::Send({77, 99}, root) == -1 &&
          Config::Send({77, 99}, PlayerTypes(0), root) == -1 && engine.order == "GP" &&
          !Config::Enable(true), "configuration reporting disabled independently");
    Services::ms_pkEngineUtility = nullptr;
}

void sends() {
    Engine engine;
    Services::ms_pkEngineUtility = &engine;
    const Type type(42, 7);
    const ComponentID id{PlayerTypes(2), 25, ComponentID::CITY}, other{PlayerTypes(1), 42, ComponentID::DISTRICT};
    const Simulation::PlotCoord plot{-3, 8};
    Dispatcher::Register(42, [&](unsigned event, const EventData1* data, const Data::TypedVariantMap* map) {
        check(event == 42 && data->hSubType == map->GetVariant(0xa1e5a149).AsUnsigned(), "subtype");
        if (map->contains(0x23739f42)) check(data->kCity1 == id, "city listener");
        if (map->contains(0xf343dc5a)) check(data->kDistrict1 == other, "district listener");
        if (map->contains(0x8c468e3c)) check(data->kLocation == plot, "plot listener");
        if (map->contains(0xc4d568d1)) check(std::string(data->pszMessage) == "text", "message listener");
        if (auto* v = map->FindVariant(0xd6fcf3e4)) {
            if (v->type == 4) check(data->fData1 == -1.5f, "float data");
            else check(data->iData1 == -1, "signed data");
        }
        if (auto* v = map->FindVariant(0xa1fbc372)) {
            if (v->type == 4) check(data->fData2 == 2.5f, "float data 2");
            else check(data->iData2 == 2, "signed data 2");
        }
        if (map->contains(0x38f292c8)) check(map->at(0x38f292c8).AsInt() == 3, "third parameter");
        engine.order += 'A';
    }, {});
    Dispatcher::Register(42, {}, {});
    Dispatcher::Register(42, [&](unsigned, const EventData1*, const Data::TypedVariantMap*) {
        engine.order += 'B';
    }, {});
    check(IsEnabled() && Enable(false) && !IsEnabled() && Send(type) == -1 && engine.order.empty(),
          "disabled reporting");
    check(!Enable(true) && Dispatcher::EnableUpdates(false) && !Dispatcher::AreUpdatesEnabled() &&
          Send(type) == 91 && engine.order == "E" && !Dispatcher::EnableUpdates(true), "engine-only delivery");
    engine.order.clear();
    auto sent = [&](int result, unsigned count) {
        check(result == 91 && engine.order == "ABE" && engine.last.GetSize() == count, "ordered send");
        engine.order.clear();
    };
    sent(Send(Type(42)), 1);
    sent(Send(type, -1), 2);
    sent(Send(type, -1, 2), 3);
    sent(Send(type, -1, 2, 3), 4);
    sent(Send(type, id), 2);
    sent(Send(type, id, -1), 3);
    sent(Send(type, id, -1, 2), 4);
    sent(Send(type, id, -1, 2, 3), 5);
    sent(Send(type, id, -1.5f), 3);
    sent(Send(type, id, FixedPointT<8>::FromRaw(-384)), 3);
    sent(Send(type, plot), 2);
    sent(Send(type, plot, -1), 3);
    sent(Send(type, plot, -1, 2), 4);
    sent(Send(type, plot, -1, 2, 3), 5);
    sent(Send(type, id, plot), 3);
    sent(Send(type, id, plot, -1, 2), 5);
    sent(Send(type, id, plot, -1, 2, 3), 6);
    sent(Send(type, id, other), 3);
    sent(Send(type, id, other, -1, 2), 5);
    sent(Send(type, id, other, -1, 2, 3), 6);
    Localization::String message;
    message.composed.buffer.reset(new char[6]{'_', 't', 'e', 'x', 't', 0}, std::default_delete<char[]>());
    message.composed.offset = 1;
    message.composed.length = 4;
    namespace Status = GameCore::Reporting::Status;
    check(Status::IsEnabled() && !Status::IsSuspended() && Status::Enable(false), "initial status flags");
    Status::Send(42, PlayerTypes(-1), message);
    check(!Status::IsEnabled() && !Status::Enable(true) && Enable(false) &&
          Send(type, id, plot, message) == -1 && engine.order.empty(), "independent suppression");
    Status::Send(42, PlayerTypes(-1), message);
    check(engine.order == "S" && engine.last.size() == 3 && engine.last.at(0xf06a2af2).type == 3 &&
          engine.last.at(0xf06a2af2).AsUnsigned() == UINT32_MAX &&
          engine.last.at(0x0b7da8da).AsUnsigned() == 0x062f90ce &&
          engine.last.at(0xc4d568d1).bytes == std::string("text", 5), "direct status delivery without cache");
    engine.order.clear();
    Enable(true);
    sent(Send(type, id, plot, message), 4);
    message.composed.buffer.get()[1] = 'X';
    check(engine.last.at(0xc4d568d1).bytes == std::string("text", 5), "owned event message");
    message.composed.buffer.get()[1] = 't';
    sent(Send(type, id, plot, message, -1, 2), 6);
    sent(Send(type, id, plot, message, -1.5f, 2.5f), 6);
    const GameCore::Reporting::Value a(0xf06a2af2, 4), b(0xd6fcf3e4, UINT32_MAX), c(3, true), d(4, "owned"),
                e(5, 2.5f), f(6, id), g(7, plot);
    sent(Send(type, a), 2);
    sent(Send(type, a, b), 3);
    check(engine.last.at(b.key).type == 3 && engine.last.at(a.key).AsInt() == 4, "player property");
    sent(Send(type, a, b, c), 4);
    sent(Send(type, a, b, c, d), 5);
    sent(Send(type, a, b, c, d, e), 6);
    sent(Send(type, a, b, c, d, e, f), 7);
    sent(Send(type, a, b, c, d, e, f, g), 8);
    sent(Send(type, c, GameCore::Reporting::Value(c.key, 9)), 2);
    check(engine.last.at(3).AsInt() == 9, "later value replaces earlier value");
    Data::TypedVariantMap map;
    Data::TypedVariantVectorMap vector;
    vector.SetVariant(9, true);
    sent(Send(42, map), 0);
    sent(Send(42, vector), 1);
    check(engine.last.at(9).type == 1, "vector map conversion");
    Services::ms_pkEngineUtility = nullptr;
    check(Send(type) == -1 && engine.order == "AB", "unbound engine");
}

void worldBuilderStrings() {
    namespace Mod = GameCore::WorldBuilder::Mod;
    static_assert(sizeof(Mod::MetaData) == 0x48);
    static_assert(sizeof(Mod::MapSettings) == 0x20);
    static_assert(sizeof(Mod::WorldBuilderSettings) == 0x10);
    static_assert(sizeof(Mod::LocalizationStringTable) == 0x20);
    static_assert(sizeof(Mod::Manager) == 0x98);

    String::BasicU8 value("Montréal");
    check(value.GetLength() == 9 && value.GetAllocSize() == 10, "UTF-8 byte count and terminator");
    String::BasicU8 copy(value);
    check(copy == value && copy.c_str() != value.c_str(), "independent string copy");
    auto* storage = copy.c_str();
    copy = "";
    check(copy.IsEmpty() && copy.GetLength() == 0 && copy.c_str() == storage, "reuse allocated string");
    copy = "map";
    String::BasicU8 moved(std::move(copy));
    check(copy.IsEmpty() && moved.c_str() == storage && moved == "map", "transfer string storage");
    value = std::move(moved);
    check(value == "map" && moved == "Montréal", "move assignment swaps buffers");
    value.Empty();
    check(value.GetAllocSize() == 0 && value.c_str() == String::Basic{}.c_str(), "shared empty string");
}

void worldBuilderLifetime() {
    using namespace Simulation;
    for (int pass = 0; pass < 2; ++pass) {
        {
            GameCore::WorldBuilder::Manager manager;
            check(&manager == &GameCore::WorldBuilder::Manager::GetInstance() && !manager.IsUnserializing() &&
                  !Services::IsUnserializing() && !IsSuspended(), "world builder startup");
            const auto& mod = manager.GetModManager();
            const auto& metadata = mod.GetMetaData();
            check(metadata.GetID() == ::Types::GUID{} && metadata.GetVersion() == 1 &&
                  metadata.GetType() == "WorldBuilderMap", "default map metadata");
            check(metadata.GetTitle().IsEmpty() && metadata.GetTeaser().IsEmpty() &&
                  metadata.GetDescription().IsEmpty() && metadata.GetAuthors().IsEmpty() &&
                  metadata.GetSpecialThanks().IsEmpty() && mod.GetLocalizationStrings().GetLanguages().empty(),
                  "empty map text and localization");
            auto& commands = manager.GetCommandManager();
            check(!commands.CanUndo() && !commands.CanRedo(), "empty command history");
            commands.Uninitialize();
            manager.GetCityManager().Uninitialize();
            check(!commands.CanUndo() && !commands.CanRedo(), "repeated command cleanup");
        }
        check(!GameCore::WorldBuilder::Manager::ms_pkInstance, "world builder detach");
    }
}
} // namespace

int main() {
    using namespace Simulation;
    worldBuilderStrings();
    worldBuilderLifetime();
    Test::DefinitionContext fixture;
    auto& context = fixture.context;
    context.SetLoadingState(true);
    configuration();
    Engine loadingEngine;
    Services::ms_pkEngineUtility = &loadingEngine;
    Localization::String message;
    GameCore::Reporting::Status::Send(42, PlayerTypes(-1), message);
    check(GameCore::Reporting::Status::IsSuspended() && loadingEngine.order.empty() &&
          Send(GameCore::Reporting::Event::Type(42), ComponentID{}, PlotCoord{}, message) == -1,
          "loading suppresses status and message events");
    Services::ms_pkEngineUtility = nullptr;
    check(IsSuspended() && Send(GameCore::Reporting::Event::Type(42)) == -1, "loading suspends events");
    context.SetLoadingState(false);
    check(!IsSuspended(), "loading ended");
    values();
    decoding();
    listeners();
    sends();
}
