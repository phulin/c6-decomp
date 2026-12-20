#include "GameEffects/Instance.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/ObjectStream.hpp"
#include "GameCore/Player/Trade.hpp"

#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "EffectPoolFixture.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Serialization/RequirementStream.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameEffects/Serialization/Functions.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/ModifierStream.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"

#include <sstream>

namespace {
namespace col = Modifiers::Collections;
using Stream = ev::ObjectStream;

std::string words(std::initializer_list<std::uint32_t> values) {
    std::string bytes;
    for (auto value : values)
        for (int i = 0; i < 4; ++i) bytes += char(value >> (8 * i));
    return bytes;
}

struct Streams : OwnerFixture {
    Stream codec{objects};

    template<class T, class... Args>
    void write(const std::shared_ptr<T>& object, const std::string& bytes, const Args&... args) {
        std::ostringstream out;
        check(&codec.Write(out, object, args...) == &out && out.str() == bytes, "object wire bytes");
    }

    template<class T, class... Args>
    void read(std::shared_ptr<T>& object, const std::string& bytes, const Args&... args) {
        std::istringstream in(bytes + "!");
        check(&codec.Read(in, object, args...) == &in && in.get() == '!', "object read boundary");
    }
};

void object_vectors() {
    Streams f;
    const Types::guid_t guid{0xc7d95be2, 0x48e2, 0x443a, {0x87,0x49,0x6d,0x91,0xf9,0x29,0xce,0xed}};
    const auto encoded = words({0xc7d95be2,0x443a48e2,0x916d4987,0xedce29f9});
    const auto game = ev::MakeGameObject(f.objects, 9, -16);
    GameEffects::ModifierObjectReferenceList objects{game, {}, game};
    std::ostringstream out;
    Serialization::OStream writer{.bytes=out, .definitions=f.defs, .yields={}, .objects=&f.codec};
    const auto record = std::string(2, 1) + encoded + words({2,9,0xfffffff0});
    check(&(writer << guid << objects) == &writer && out.str() == encoded + words({2}) + record + record,
          "guid field order and filtered reference count preserve duplicates");
    std::istringstream bytes(out.str() + words({2}) + char(0) + std::string(2,1) + std::string(16,0) +
                             words({0}) + "!");
    Serialization::IStream reader{.bytes=bytes, .definitions=f.defs, .yields={}, .objects=&f.codec};
    Types::guid_t decoded{};
    check(&(reader >> decoded >> objects) == &reader && decoded == guid &&
          objects.size() == 2 && objects[0] == game && objects[1] == game, "pooled vector identity");
    reader >> objects;
    check(objects.size() == 2 && !objects[0] && objects[1] == game,
          "absent clears, unmatched guid leaves prior slot intact");
    reader >> objects;
    check(objects.empty() && bytes.get() == '!', "empty vector clears destination");
}

void object_pool() {
    Streams f;
    f.game.player_to_index[0] = 0;
    GameEffects::Instance effects{f.objects.pool};
    const auto bytes = words({12}) + "GAME_EFFECTS" + char(4) + words({2, 337}) +
        std::string("\1\1\x36\xbc\x60\x6b\xae\x26\x3a\x42\xbc\x40\x22\x8a\x8c\x7b\x0d\x4d", 18) +
        words({2,0,0,0,676}) +
        std::string("\1\1\x84\x97\x76\x8f\xd1\x3a\x5f\x4d\xa5\x56\xc7\x21\xef\x97\x17\x60", 18) +
        words({2,0,65536,0,0});
    std::istringstream in(bytes + "!");
    Serialization::IStream reader{.bytes=in, .definitions=f.defs, .yields={}, .objects=&f.codec};
    auto refs = Serialization::ReadObjectPool(reader, effects);
    check(refs.size() == 2 && refs[0] == effects.pool().FindObject(337) &&
          refs[1] == effects.pool().FindObject(676) && refs[1] == f.objects.MakeObject(&f.city, 0, 0) &&
          effects.pool().GetNextInstanceId() == 677 && in.get() == '!', "sparse effect IDs and owner reuse");
    std::ostringstream out;
    Serialization::OStream writer{.bytes=out, .definitions=f.defs, .yields={}, .objects=&f.codec};
    auto retained = Serialization::WriteObjectPool(writer, effects);
    refs.clear();
    check(retained.size() == 2 && retained[0] == effects.pool().FindObject(337) &&
          out.str() == bytes, "retained and ordered GameEffects pool");
    retained.clear();
    effects.pool().Trim();
    check(effects.pool().GetObjects().empty(), "release pool references");
}


void captured_pool() {
    auto f = std::make_unique<EffectPoolFixture>();
    f->bind(std::cin);
    Serialization::IStream reader{.bytes=std::cin, .definitions=f->defs, .yields={}, .objects=&f->codec};
    const auto refs = Serialization::ReadObjectPool(reader, f->effects);
    auto& pool = f->effects.pool();
    check(refs.size() == 10211 && pool.GetObjects().size() == refs.size(), "captured pool cardinality");
    for (const auto& ref : refs)
        check(ref == pool.FindObject(ref->GetInstanceId()), "reference must resolve to its pooled owner");
    check(std::cin.get() == 3, "requirement version");
    unsigned count;
    MessageStream::Read(std::cin, count);
    check(count == 28304, "requirement count");
    Serialization::OStream writer{.bytes=std::cout, .definitions=f->defs, .yields={}, .objects=&f->codec};
    check(Serialization::WriteObjectPool(writer, f->effects) == refs, "object order");
}

void governor_object() {
    Streams f;
    f.game.player_to_index[0] = 0;
    GameCore::Player::Governors manager;
    manager.player.id = 0;
    auto* governor = manager.instances.AddAt(65536);
    governor->id = 65536;
    governor->owner = 0;
    governor->assigned = {0, 65536};
    f.codec.governors = [&](int owner) { return owner == 0 ? &manager : nullptr; };
    std::istringstream in(words({1,0,65536,4,5, 1,0,65537,4,5, 2,0,65536,1,9}));
    Serialization::IStream reader{.bytes=in, .definitions=f.defs, .yields={}, .objects=&f.codec};
    namespace tags = GameEffects::Serialization;
    GameEffects::ModifierObjectReference ref;
    check(tags::Load(reader, ref, tags::GovernorObject_t{}) &&
          ref == ev::MakeObject(f.objects, manager, governor, 4, 5), "governor component and subtype");
    std::ostringstream out;
    Serialization::OStream writer{.bytes=out, .definitions=f.defs, .yields={}, .objects=&f.codec};
    check(tags::Save(writer, ref, tags::GovernorObject_t{}) && out.str() == words({1,0,65536,4,5}),
          "governor component bytes");
    check(!tags::Load(reader, ref, tags::GovernorObject_t{}) && !ref, "missing governor clears reference");
    check(tags::Load(reader, ref, tags::CityObject_t{}) &&
          ref == ev::MakeObject(f.objects, manager, governor, 0, 0), "assigned governor via city subtype");
}

void register_leaf(GameEffects::RequirementSystem& system, const std::string& name) {
    system.leaf_types[4].create = [] { return std::make_shared<GameEffects::Requirements::ConstRequirement>(); };
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(name, 4));
}

void dynamic_archive() {
    Streams f;
    f.game.player_to_index[0] = 0;
    GameEffects::Instance effects{f.objects.pool};
    auto& system = effects.GetModifierSystem();
    Modifiers::ModifierRegistry registry;
    using Native = GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>;
    Modifiers::BindFactory(registry, effects, std::make_shared<Native>());
    registry.rows.push_back({system.GetLibrary().owner_type, registry.effects.front()->type, 42});
    system.Initialize(registry);
    GameEffects::ModifierObjectReference owner = f.objects.MakeObject(&f.game.players[0]);
    GameCore::Game::Instance game;
    game.effects = &effects;
    auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game);
    FAutoArchiveHeader header{999, "DynamicModifier"};
    const auto player = std::string("\1\1\x36\xbc\x60\x6b\xae\x26\x3a\x42\xbc\x40\x22\x8a\x8c\x7b\x0d\x4d", 18) +
                        words({2,0,0,0});
    auto restore = [&](unsigned id, unsigned type, bool hasOwner) {
        const auto embedded = words({0x0045ffff, 900}) + char(7) + words({15}) + "DynamicModifier";
        const auto definition = char(3) + words({6}) + "loaded" + words({type}) + std::string(20, 0);
        const auto fields = words({id}) + std::string("\1\1\0", 3) + (hasOwner ? player : std::string(1,0)) +
                            definition + words({1}) + player;
        std::istringstream bytes(embedded + fields + "!");
        Serialization::IStream in{.bytes=bytes, .definitions=f.defs, .yields={}, .objects=&f.codec};
        auto* archive = GameEffects::ModifierSystem::CreateDynamicModifier(header, in);
        check(bytes.get() == '!', "archive consumes seven logical fields");
        return archive;
    };
    auto* archive = restore(71, 42, true);
    auto live = system.GetModifier(71);
    check(live && archive == &live->GetAutoArchive() && live->GetOwner() == owner &&
          live->GetDefinition()->GetId() == "loaded" && live->IsActivated() && live->WasActivated() &&
          live->GetSubjects().size() == 1 && live->GetSubjects().front() == owner &&
          archive->GetID() == 0x470045ffffULL && header.GetID() == 999, "field ID supersedes both header IDs");
    check(!restore(72, 43, true) && !system.GetModifier(72), "unregistered modifier type rejects archive");
    check(!restore(73, 42, false) && !system.GetModifier(73), "absent owner rejects archive");
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
}

void effects_envelope() {
    Streams f;
    f.game.player_to_index[0] = 0;
    GameEffects::Instance effects{f.objects.pool};
    auto& requirements = effects.GetRequirementSystem();
    auto& modifiers = effects.GetModifierSystem();
    register_leaf(requirements, "gate");
    auto set = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    set->id = "owner";
    set->type = 5;
    set->members = {"gate"};
    requirements.set_types[5] = [] { return std::make_shared<GameEffects::RequirementSets::TestAll>(); };
    requirements.AddRequirementSetDefinition(set);
    auto factory = std::make_shared<Modifiers::EffectFactory>();
    factory->type = 23;
    bool created = false;
    factory->create = [&](const auto&, const auto& owner) {
        const auto leaf = requirements.GetRequirement(1);
        check(leaf && leaf->GetState() == GameEffects::RequirementState::Met &&
              leaf->GetContext() == owner && leaf->GetSubject() == owner &&
              owner == effects.pool().FindObject(337), "restore leaf before attachment");
        created = true;
        Modifiers::Effect effect;
        effect.remove = [](const auto&, int) { return true; };
        effect.apply = [](const auto&, int) -> bool { throw std::runtime_error("unexpected effect replay"); };
        return effect;
    };
    modifiers.Initialize({requirements.Resolver(), {}, {factory}, {{modifiers.GetLibrary().owner_type, 23, 42}}});
    const auto marker = words({12}) + "GAME_EFFECTS";
    const auto player = words({337}) +
        std::string("\1\1\x36\xbc\x60\x6b\xae\x26\x3a\x42\xbc\x40\x22\x8a\x8c\x7b\x0d\x4d", 18) +
        words({2,0,0,0});
    const auto bytes = marker + char(4) + words({1}) + player +
        char(3) + words({1,4}) + "gate" + words({337,337}) + char(0) +
        char(5) + words({66789,1}) + char(3) + words({5}) + "bonus" + words({42}) +
        std::string(2,0) + words({5}) + "owner" + words({0,0}) + std::string(6,0) +
        words({1,337,0,1,337}) + std::string(2,1) + words({309,1,337,0}) + marker;
    std::istringstream in(bytes + "!");
    GameEffects::ObjectPool foreign;
    GameEffects::Instance unrelated{foreign};
    Serialization::IStream reader{.bytes=in, .definitions=f.defs, .yields={}, .objects=&f.codec};
    try {
        reader >> unrelated;
        throw std::runtime_error("accepted a different object pool");
    } catch (const std::logic_error&) {
        check(in.tellg() == 0, "reject unrelated object pool before reading");
    }
    check(&(reader >> effects) == &reader && in.get() == '!' && created, "effects read boundary");
    {
        auto modifier = modifiers.GetModifier(309);
        check(modifier && modifier->GetOwnerRequirementSet() &&
              modifier->GetOwnerRequirementSet()->GetRequirements().at(0) == requirements.GetRequirement(1) &&
              modifier->GetOwner() == effects.pool().FindObject(337) &&
              modifier->GetSubjects() == Modifiers::Objects{modifier->GetOwner()} &&
              modifier->GetTrackedObjects() == Modifiers::Objects{modifier->GetOwner()},
              "shared requirement, owner and pooled subject lookups");
        std::ostringstream out;
        Serialization::OStream writer{.bytes=out, .definitions=f.defs, .yields={}, .objects=&f.codec};
        check(&(writer << effects) == &writer && out.str() == bytes, "effects round trip");
    }
    modifiers.ClearModifier(309);
    f.game.players[0].SetModifierObject({});
    check(!requirements.GetRequirement(1) && !effects.pool().FindObject(337), "temporary references released");
    // XP2 consumes both strings without comparing them.
    const auto unowned = words({1}) + "a" + char(4) + words({1}) + player +
        char(3) + words({1,4}) + "gate" + words({337,337}) + char(1) +
        char(5) + words({99,0,0,1}) + "b";
    in.str(unowned + "!");
    reader >> effects;
    check(in.get() == '!' && requirements.GetAllRequirements().empty() &&
          effects.pool().GetObjects().empty() && modifiers.GetNextModifierId() == 99,
          "release unclaimed requirements before pool trim");
}

// Use the real harvest effect and a constant requirement factory for the
// captured leaf IDs. The fixture supplies component identities and hashes.
void captured_effects(bool complete) {
    auto f = std::make_unique<EffectPoolFixture>();
    f->bind(std::cin);
    auto& effects = f->effects;
    auto& pool = effects.pool();
    auto& requirements = effects.GetRequirementSystem();
    auto& modifiers = effects.GetModifierSystem();
    for (int i = 0; i < 157; ++i) {
        std::string name;
        check(bool(std::getline(std::cin, name)), "missing captured requirement name");
        register_leaf(requirements, name);
    }

    // Native pool ID 348 denotes player 11 in both saves.
    auto* player = f->game.GetPlayer(11);
    auto& grants = f->grants.State(11);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f->techs, grants.techs, grants.treasury, f->culture, grants.culture, influence, resources};
    check(player && !player->GetModifierObject(), "fresh archived player");
    player->upkeep = &upkeep;
    resources.ChangePreventHarvestResource(1);

    Modifiers::ModifierRegistry registry;
    registry.resolve = requirements.Resolver();
    const auto type = GameCore::Utilities::MakeHash("MODIFIER_PLAYER_ADJUST_PREVENT_HARVEST_RESOURCE");
    registry.rows.push_back({modifiers.GetLibrary().owner_type,
        GameCore::Utilities::MakeHash("EFFECT_ADJUST_PLAYER_PREVENT_HARVEST_RESOURCE"), type});
    Modifiers::RegisterEffects(registry, effects);
    modifiers.Initialize(registry);
    auto factory = modifiers.GetLibrary().GetModifierFactoryByType(type);
    check(factory && factory->m_GameEffects == &effects, "live harvest factory");
    Serialization::OStream writer{.bytes=std::cout, .definitions=f->defs, .yields={}, .objects=&f->codec};
    bool attaching = false;
    factory->extend_arguments = [&](const auto& definition) {
        check(!attaching && definition->GetId() == "TRAIT_MAORI_PREVENT_HARVEST", "archived harvest definition");
        attaching = true;
        check(pool.GetObjects().size() == (complete ? 10211u : 1u) &&
              requirements.GetAllRequirements().size() == (complete ? 28304u : 0u),
              "objects and requirements held through attachment");
        // Serialize the live prefix while temporaries are still valid.
        // No test references to the graph escape this callback.
        if (complete) {
            const auto leaf = requirements.GetRequirement(1);
            check(leaf && leaf->GetContext() == pool.FindObject(337) && leaf->GetSubject() == pool.FindObject(339),
                  "first archived requirement uses pooled players");
            Serialization::WriteObjectPool(writer, effects);
            writer << requirements;
        }
    };
    Serialization::IStream reader{.bytes=std::cin, .definitions=f->defs, .yields={}, .objects=&f->codec};
    reader >> effects;
    factory->extend_arguments = {};
    check(std::cin.get() == '!' && attaching && modifiers.GetNextModifierId() == 66789 &&
          modifiers.GetAllModifiers().size() == 1, "captured envelope end and single supported attachment");
    check(requirements.GetAllRequirements().empty() && pool.GetObjects().size() == 1 &&
          !pool.FindObject(337), "release unclaimed objects and requirements before trimming");
    {
        auto owner = pool.FindObject(348);
        auto modifier = modifiers.GetModifier(1152);
        check(owner && owner == player->GetModifierObject() && modifier && modifier->GetOwner() == owner &&
              modifier->GetSubjects() == Modifiers::Objects{owner} &&
              modifier->GetTrackedObjects() == Modifiers::Objects{owner} && modifier->GetIgnoredObjects().empty() &&
              modifier->IsActivated() && modifier->WasActivated() && resources.IsPreventHarvestResource(),
              "restored harvest ban uses the cached primary player");
    }
    writer << effects;
    modifiers.ClearModifier(1152);
    check(!resources.IsPreventHarvestResource() && player->GetModifierObject()->GetOwnedModifiers().empty(),
          "releasing the modifier removes the ban exactly once");
    player->SetModifierObject({});
    pool.Trim();
    check(pool.GetObjects().empty(), "no retained stream ownership after releasing player cache");
    player->upkeep = nullptr;
}

void component_streams() {
    Streams f;
    f.game.player_to_index[0] = 0;
    f.config.slots[0].team = 4;
    std::shared_ptr<GameEffects::Objects::Congress> congress;
    f.read(congress, words({1}));
    check(congress == ev::MakeCongressObject(f.objects), "congress pool");
    f.write(congress, words({1}));
    std::shared_ptr<GameEffects::Objects::Game> game;
    f.read(game, words({2, 9, 0xfffffff0}));
    check(game == ev::MakeGameObject(f.objects, 9, -16), "game subtype");
    f.write(game, words({2, 9, 0xfffffff0}));
    std::shared_ptr<GameEffects::Objects::Team> team;
    f.game.lists.alive.clear();
    f.read(team, words({1, 4}));
    check(team == ev::MakeObject(f.objects, 4), "ever alive team");
    f.write(team, words({1, 4}));
    f.read(team, words({1, 3}));
    check(!team, "unknown team clears destination");

    std::shared_ptr<GameEffects::Objects::Player> player;
    std::shared_ptr<GameEffects::Objects::Unit> unit;
    std::shared_ptr<GameEffects::Objects::District> district;
    constexpr unsigned hash = 0x87654321;
    f.read(player, words({2, 0, 3, hash}));
    f.read(unit, words({2, 0, 42, 5, hash}));
    f.read(district, words({2, 0, 77, 7, hash}));
    check(player == f.objects.MakeObject(&f.game.players[0], 3, hash) &&
          unit == f.objects.MakeObject(&f.unit, 5, hash) &&
          district == f.objects.MakeObject(f.district.native, 7, hash), "component identity and subvalues");
    f.write(player, words({2, 0, 3, hash}));
    f.write(unit, words({2, 0, 42, 5, hash}));
    f.write(district, words({2, 0, 77, 7, hash}));
    f.game.player_to_index[0] = -1;
    f.write(unit, words({2, UINT32_MAX, UINT32_MAX, 5, hash}));
    f.write(district, words({2, 0, 77, 7, hash}));
    f.read(player, words({2, 0, 3, hash}));
    f.read(unit, words({2, 0, 42, 5, hash}));
    f.read(district, words({2, 0, 77, 7, hash}));
    check(!player && !unit && !district, "unmapped player clears all references");
    f.game.player_to_index[0] = 0;
    f.read(unit, words({2, 0, 43, 5, hash}));
    f.read(district, words({2, 0, 78, 7, hash}));
    check(!unit && !district, "missing components");
}

void catalogs() {
    Streams f;
    using namespace GameCore::Definition;
    Stream::Alliances alliances;
    Stream::Emergencies emergencies;
    Stream::Beliefs beliefs;
    Stream::Religions religions;
    auto a = std::make_unique<Alliance>();
    auto e = std::make_unique<EmergencyAlliance>();
    auto b = std::make_unique<Belief>();
    auto r = std::make_unique<GameCore::Definition::Religion>();
    a->m_AllianceTypeHash = 0xa1234567;
    e->m_EmergencyTypeHash = 0xb1234567;
    b->m_BeliefTypeHash = 0xc1234567;
    r->m_ReligionTypeHash = 0xd1234567;
    alliances.push_back(std::move(a));
    emergencies.push_back(std::move(e));
    beliefs.push_back(std::move(b));
    religions.push_back(std::move(r));

    std::shared_ptr<GameEffects::Objects::Alliance> alliance;
    f.read(alliance, words({1, 8, 1, 0xa1234567}), alliances);
    check(alliance->GetAlliance() == GameEffects::AllianceReference{GameCore::PlayerTypes(1), GameCore::PlayerTypes(8), GameCore::AllianceTypes(0)}, "normalized alliance");
    f.write(alliance, words({1, 1, 8, 0xa1234567}), alliances);
    f.read(alliance, words({1, 1, 8, 0xb1234567}), alliances);
    check(std::get<2>(alliance->GetAlliance()) == GameCore::AllianceTypes(-1), "unknown alliance");
    f.write(alliance, words({1, 1, 8, UINT32_MAX}), alliances);

    std::shared_ptr<GameEffects::Objects::Belief> belief;
    const auto faith = words({1, 0xc1234567, 2, 0xd1234567});
    f.read(belief, faith, beliefs, religions);
    check(belief->GetBelief() == GameEffects::BeliefReference{GameCore::BeliefTypes(0), {GameCore::PlayerTypes(2), GameCore::ReligionTypes(0)}}, "belief and founder");
    f.write(belief, faith, beliefs, religions);

    auto& world = f.mapInstance;
    Congress::EmergencyStore store;
    std::shared_ptr<GameEffects::Objects::Emergency> emergency;
    const auto event = words({1, 9, 0xb1234567, 85});
    f.read(emergency, event, emergencies, store, GameCore::City::CManager{world});
    check(emergency->GetEmergency() == GameEffects::EmergencyReference{GameCore::PlayerTypes(9), GameCore::EmergencyTypes(0), 85}, "emergency without live event");
    f.write(emergency, event, emergencies);
}

void snapshots() {
    Streams f;
    f.gameplay.Reset(412);
    auto expected = f.gameplay;
    const auto roll = expected.Get(100);
    std::shared_ptr<GameEffects::Objects::ArtifactExtraction> extraction;
    f.read(extraction, words({1, 31, 5, 6}));
    check(extraction->GetPlotLocation() == PlotCoord{5, 6} && extraction->GetRandomValue(0) == roll &&
          f.gameplay == expected, "turn before plot, one roll");
    f.write(extraction, words({1, 5, 6, 31}));
    auto first = extraction;
    expected.Get(100);
    f.read(extraction, words({1, 31, 5, 6}));
    check(extraction == first && f.gameplay == expected, "roll precedes interning");

    const std::uint32_t types[]{0xaabbccdd, 0x98989898}, sites[]{0xfedcba98};
    Stream::Units units{types};
    Stream::Districts districts{sites};
    std::shared_ptr<GameEffects::Objects::UnitDeath> death;
    const auto bytes = words({1, 1234, types[1], 4, 9, types[0], sites[0], 5, 6, 31});
    f.read(death, bytes, units, districts);
    check(death == ev::MakeObject(f.objects, nullptr, 1234) && death->GetVictimUnitType() == GameCore::UnitTypes(1) &&
          death->GetVictimPlayerType() == GameCore::PlayerTypes(4) && death->GetKillerPlayerType() == GameCore::PlayerTypes(9) &&
          death->GetKillerUnitType() == GameCore::UnitTypes(0) && death->GetKillerDistrictType() == GameCore::DistrictTypes(0) &&
          death->GetPlotLocation() == PlotCoord{5, 6} && death->GetTurnOfDeath() == 31 &&
          death->GetRandomValue(0) == 100 && f.gameplay == expected, "death snapshot without rolls");
    f.write(death, bytes, units, districts);
    std::istringstream partial(words({1, 1235, types[0], 7}));
    try {
        f.codec.Read(partial, death, units, districts);
    } catch (const std::runtime_error&) {
        check(death == ev::MakeObject(f.objects, nullptr, 1235) && death->GetVictimPlayerType() == GameCore::PlayerTypes(7) &&
              death->GetKillerPlayerType() == GameCore::PlayerTypes(-1), "identity published before truncated snapshot");
        return;
    }
    throw std::runtime_error("accepted truncated unit death");
}

void improvement() {
    Streams f;
    UnitOperations::Improvements rows{f.build};
    f.defs.improvements.resize(1);
    f.defs.improvements[0].hash = 0xf0123456;
    std::shared_ptr<GameEffects::Objects::Improvement> object;
    const auto bytes = words({3, unsigned(f.p.index), 0xf0123456, 0x00020007, 0x88776655, 8});
    f.read(object, bytes, rows);
    const GameEffects::ImprovementReference key({GameCore::PlayerTypes(7), 0x88776655, GameCore::Player::ComponentID::CITY}, &f.p, 0, 8);
    check(object->reference == key && key.plot == f.p.index && key.owner == 8, "explicit city and owner");
    f.write(object, bytes, rows);
    f.read(object, words({3, UINT32_MAX, 0xf0123456, 0x00020007, 0x88776655, 8}), rows);
    check(!object, "missing plot consumes owner and clears");
    const GameEffects::ImprovementReference missing({GameCore::PlayerTypes(-1), UINT32_MAX, GameCore::Player::ComponentID::CITY}, nullptr, 0, 4);
    f.write(std::make_shared<GameEffects::Objects::Improvement>(f.objects, missing),
            words({3, UINT32_MAX, 0xf0123456, 0x0002ffff, UINT32_MAX, 4}), rows);
}

void route_streams() {
    Streams f;
    GameCore::Trade::Manager manager(f.map);
    col::Roster roster;
    Congress::EmergencyStore store;
    GameCore::Game::DiplomaticRelations diplomacy{4};
    col::DiplomaticRoster groups{roster, store, diplomacy};
    col::TradeRoster routes{groups, manager};
    ev::BindRouteObjects(f.objects, routes, manager);
    const Trade::CityID from{1, 0x10001}, to{2, 0x20003};
    const auto bytes = words({1, 0x20001, from.id, 0x20002, to.id});
    auto preview = std::static_pointer_cast<GameEffects::Objects::PotentialTradeRoute>(routes.MakePotentialTradeRouteObject(from, to));
    f.write(preview, bytes);
    std::ostringstream filtered;
    Serialization::OStream writer{.bytes=filtered, .definitions=f.defs, .yields={}, .objects=&f.codec};
    writer << GameEffects::ModifierObjectReferenceList{preview, {}};
    check(filtered.str() == words({0}), "temporary route and null omitted from list");
    std::istringstream unmatched(std::string(2, 1) + words({0x46211e2a,0x4c46d4cc,0xffd129b9,0xbc83b3e4}) + bytes);
    Serialization::IStream reader{.bytes=unmatched, .definitions=f.defs, .yields={}, .objects=&f.codec};
    GameEffects::ModifierObjectReference prior = preview;
    reader >> prior;
    check(prior == preview && unmatched.tellg() == 18, "shared reader has no preview route branch");
    manager.CreateTempRoute(from, to, -1);
    std::shared_ptr<GameEffects::Objects::TradeRoute> active;
    f.read(active, bytes, routes);
    check(!active, "preview absent from active store");
    Modifiers::Object restored;
    std::istringstream in(bytes + "!");
    f.codec.ReadPotentialTradeRoute(in, restored, routes);
    check(restored && restored == routes.MakeTradeRouteObject(from, to) && restored != preview && in.get() == '!',
          "preview lookup uses active factory");
    GameCore::Trade::Route route;
    route.Initialize(4, 12, {}, from, to, 6);
    manager.graph.AddPath(from, to, {0, 1});
    manager.graph.AddRoute(from, to, route);
    f.read(active, bytes, routes);
    check(active == restored, "active lookup reuses endpoints");
    f.write(active, bytes);
    std::istringstream reversed(words({1, 0x20002, to.id, 0x20001, from.id}));
    f.codec.ReadPotentialTradeRoute(reversed, restored, routes);
    check(!restored, "missing reverse route clears");
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--pool") {
        captured_pool();
        return 0;
    }
    if (argc == 2 && (std::string_view(argv[1]) == "--effects" || std::string_view(argv[1]) == "--harvest")) {
        captured_effects(std::string_view(argv[1]) == "--effects");
        return 0;
    }
    governor_object();
    object_pool();
    object_vectors();
    dynamic_archive();
    effects_envelope();
    component_streams();
    catalogs();
    snapshots();
    improvement();
    route_streams();
}
