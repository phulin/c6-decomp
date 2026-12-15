#include "Serialization/GameEconomyResearchStream.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"
#include "Serialization/CultureStream.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "Serialization/ResearchStream.hpp"
#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Research::Stream {
namespace {
using MessageStream::Read;
using MessageStream::Write;
using Int = std::int32_t;
using Hash = std::uint32_t;

Hash ReadCount(std::istream& in) {
    Hash size;
    Read(in, size);
    return size;
}

template<class Rows, class Emit>
void WriteList(std::ostream& out, const Rows& rows, Emit emit) {
    Write(out, static_cast<Hash>(rows.size()));
    for (const auto& row : rows) emit(row);
}

template<class Rows, class Extract>
void ReadList(std::istream& in, Rows& rows, Extract extract) {
    using T = typename Rows::value_type;
    rows.clear();
    for (auto left = ReadCount(in); left; --left) {
        T row{};
        extract(row);
        rows.push_back(std::move(row));
    }
}

template<class T, class Key>
bool WriteIndexed(std::ostream& out, std::size_t count, const std::vector<T>& values, Key key) {
    if (count != values.size()) throw std::invalid_argument("wrong definition array size");
    Write(out, static_cast<Hash>(count));
    for (std::size_t i = 0; i < count; ++i) {
        Write(out, key(i));
        Write(out, values[i]);
    }
    return true;
}

template<class T, class Lookup>
bool ReadIndexed(std::istream& in, std::vector<T>& values, Lookup lookup) {
    for (auto left = ReadCount(in); left; --left) {
        Hash key;
        Read(in, key);
        const auto id = lookup(key);
        T value;
        Read(in, value);
        if (id >= 0) values.at(id) = value;
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x2b8f680
std::ostream& WriteTechQueue(std::ostream& out, const GameCore::Game::Techs& game, std::span<const TechId> queue) {
    WriteList(out, queue, [&](TechId id) { WriteTechnology(out, game, id); });
    return out;
}

// Linux XP2 RVA 0x2b8f610
std::istream& ReadTechQueue(std::istream& in, const GameCore::Game::Techs& game, std::vector<TechId>& queue) {
    ReadList(in, queue, [&](TechId& id) { ReadTechnology(in, game, id); });
    return in;
}

// Linux XP2 RVA 0x218fe50
bool WriteTechFlags(std::ostream& out, const GameCore::Game::Techs& game, const std::vector<bool>& flags) {
    return WriteIndexed(out, game.definitions.size(), flags, [&](TechId id) { return IndexToHash(game, id); });
}

// Linux XP2 RVA 0x218fd60
bool ReadTechFlags(std::istream& in, const GameCore::Game::Techs& game, std::vector<bool>& flags) {
    return ReadIndexed(in, flags, [&](Hash h) { return HashToIndex(game, h); });
}

// Linux XP2 RVA 0x2b8dd50
bool WriteTechProgress(std::ostream& out, const GameCore::Game::Techs& game, const std::vector<Int>& progress) {
    return WriteIndexed(out, game.definitions.size(), progress, [&](TechId id) { return IndexToHash(game, id); });
}

// Linux XP2 RVA 0x2b8de60
bool ReadTechProgress(std::istream& in, const GameCore::Game::Techs& game, std::vector<Int>& progress) {
    return ReadIndexed(in, progress, [&](Hash h) { return HashToIndex(game, h); });
}

// Linux XP2 RVA 0x2ba09c0
std::istream& ReadTreeManagement(std::istream& in, Int& completed) {
    Int version;
    Read(in, version);
    return Read(in, completed);
}

// Linux XP2 RVA 0x2b89f90
std::ostream& WritePlayerTechs(std::ostream& out, const GameCore::Game::Techs& game, const GameCore::Player::Techs& player) {
    Write(out, 6);
    WriteTechQueue(out, game, player.queue);
    Write(out, player.overflow_q8);
    Write(out, player.science_rate_change_q8);
    Write(out, player.modified_boost);
    WriteTechFlags(out, game, player.acquired);
    WriteTechFlags(out, game, player.boost_triggered);
    WriteTechProgress(out, game, player.progress_q8);
    Write(out, player.free_boosts_on_new_era);
    Write(out, player.repeated);
    return Write(out, player.free_boost_wonder_era);
}

// Linux XP2 RVA 0x2b8a090
std::istream& ReadPlayerTechs(std::istream& in, const GameCore::Game::Techs& game, GameCore::Player::Techs& player) {
    Int version;
    Read(in, version);
    player.Reset(game);
    ReadTechQueue(in, game, player.queue);
    Read(in, player.overflow_q8);
    Read(in, player.science_rate_change_q8);
    if (version >= 3) Read(in, player.modified_boost);
    ReadTechFlags(in, game, player.acquired);
    ReadTechFlags(in, game, player.boost_triggered);
    ReadTechProgress(in, game, player.progress_q8);
    if (version >= 2) Read(in, player.free_boosts_on_new_era);
    if (version <= 4) {
        Int discarded;
        ReadTreeManagement(in, discarded);
    }
    if (version >= 4) Read(in, player.repeated);
    if (version >= 6) Read(in, player.free_boost_wonder_era);
    return in;
}

namespace {
using Simulation::Civics::CivicId;
using Policies::Rules;
constexpr Int culture_version = 6;
constexpr Int player_version = 45;

Hash Key(Hash hash) { return hash; }
Hash Key(const Policies::Government& row) { return row.hash; }
Hash Key(const Policies::Policy& row) { return row.hash; }

template<class Rows>
Int Find(const Rows& rows, Hash hash) {
    if (hash < rows.size()) return static_cast<Int>(hash);
    auto it = std::ranges::find_if(rows, [&](const auto& row) { return Key(row) == hash; });
    return it == rows.end() ? -1 : static_cast<Int>(it - rows.begin());
}

template<class Rows, class Id>
void WriteId(std::ostream& out, const Rows& rows, Id id) {
    const auto key = static_cast<Hash>(id);
    if (key < rows.size()) Write(out, Key(rows[key]));
    else Write(out, Find(rows, key) < 0 ? UINT32_MAX : key);
}

template<class Rows, class Id>
void ReadId(std::istream& in, const Rows& rows, Id& id) {
    Hash hash;
    Read(in, hash);
    id = static_cast<Id>(Find(rows, hash));
}

void WriteCivicList(std::ostream& out, const GameCore::Game::Culture& game, const auto& list) {
    WriteList(out, list, [&](auto id) { WriteCivic(out, game, static_cast<CivicId>(id)); });
}

template<class List>
void ReadCivicList(std::istream& in, const GameCore::Game::Culture& game, List& list) {
    ReadList(in, list, [&](auto& type) {
        CivicId id;
        ReadCivic(in, game, id);
        type = static_cast<typename List::value_type>(id);
    });
}
} // namespace

// Linux XP2 RVA 0x2017150
CivicId HashToIndex(const GameCore::Game::Culture& game, Hash hash) {
    const auto* row = game.FindCivic(hash);
    return row ? static_cast<CivicId>(row - game.definitions.data()) : Simulation::Civics::no_civic;
}

// Linux XP2 RVA 0x20173b0
Hash IndexToHash(const GameCore::Game::Culture& game, CivicId id) {
    const auto key = static_cast<Hash>(id);
    if (key < game.definitions.size()) {
        if (!game.definitions[key].present) throw std::invalid_argument("missing civic definition");
        return game.definitions[key].hash;
    }
    return game.FindCivic(key) ? key : UINT32_MAX;
}

// Linux XP2 RVA 0x2d4eb70
std::ostream& WriteCivic(std::ostream& out, const GameCore::Game::Culture& game, CivicId id) {
    return Write(out, IndexToHash(game, id));
}

// Linux XP2 RVA 0x2d4eba0
std::istream& ReadCivic(std::istream& in, const GameCore::Game::Culture& game, CivicId& id) {
    Hash hash;
    Read(in, hash);
    id = HashToIndex(game, hash);
    return in;
}

// Linux XP2 RVA 0x2976e00
std::ostream& WriteCivicNode(std::ostream& out, const GameCore::Game::Culture& game, const GameCore::Game::CivicNode& node) {
    Write(out, culture_version);
    WriteCivic(out, game, static_cast<CivicId>(node.GetType()));
    Write(out, node.m_bActive);
    Write(out, node.m_xCost.raw);
    WriteCivicList(out, game, node.m_vPrereqs);
    return out;
}

// Linux XP2 RVA 0x2976e60
std::istream& ReadCivicNode(std::istream& in, const GameCore::Game::Culture& game, GameCore::Game::CivicNode& node) {
    Int version;
    Read(in, version);
    CivicId id;
    ReadCivic(in, game, id);
    node.m_eType = GameCore::CivicTypes{id};
    Read(in, node.m_bActive);
    if (version >= 6) Read(in, node.m_xCost.raw);
    else node.m_xCost = -1;
    ReadCivicList(in, game, node.m_vPrereqs);
    return in;
}

std::ostream& WriteGreatWork(std::ostream& out, Hashes hashes, const GameCore::Game::GreatWork& work) {
    Write(out, culture_version);
    WriteId(out, hashes, work.type);
    Initialization::WritePlayerID(out, work.player);
    Write(out, work.turn);
    return MessageStream::WriteString(out, work.name);
}

std::istream& ReadGreatWork(std::istream& in, Hashes hashes, GameCore::Game::GreatWork& work) {
    Int version;
    Read(in, version);
    ReadId(in, hashes, work.type);
    if (version < 3) {
        if (version == 1 && work.type >= 165) work.type -= 14;
        if (work.type >= static_cast<Int>(hashes.size())) work.type = 0;
    }
    if (version == 3) {
        Int discarded;
        ReadId(in, hashes, discarded);
    }
    Initialization::ReadPlayerID(in, work.player);
    Read(in, work.turn);
    return MessageStream::ReadString(in, work.name);
}

namespace {
std::ostream& WriteCultureBody(std::ostream& out, const GameCore::Game::Culture& game, auto emit) {
    Write(out, culture_version);
    WriteList(out, game.nodes, [&](const auto& node) { WriteCivicNode(out, game, node); });
    WriteCivicList(out, game, game.GetActiveCivics());
    if (game.works)
        WriteList(out, game.works->works, emit);
    else Write(out, 0u);
    return out;
}

std::istream& ReadCultureBody(std::istream& in, GameCore::Game::Culture& game, auto extract) {
    Int version;
    Read(in, version);
    game.ClearCivics();
    if (version >= 5) {
        ReadList(in, game.nodes, [&](auto& node) { ReadCivicNode(in, game, node); });
        ReadCivicList(in, game, game.iteration);
    }
    if (game.works)
        ReadList(in, game.works->works, extract);
    else if (ReadCount(in)) throw std::invalid_argument("missing Great Work storage");
    game.ValidateCivics();
    return in;
}

} // namespace

std::ostream& WriteCulture(std::ostream& out, const GameCore::Game::Culture& game, Hashes hashes) {
    return WriteCultureBody(out, game, [&](const auto& work) { WriteGreatWork(out, hashes, work); });
}

std::istream& ReadCulture(std::istream& in, GameCore::Game::Culture& game, Hashes hashes) {
    return ReadCultureBody(in, game, [&](auto& work) { ReadGreatWork(in, hashes, work); });
}

// Linux XP2 RVA 0x2a8a7e0
std::ostream& WriteCivicQueue(std::ostream& out, const GameCore::Game::Culture& game, std::span<const CivicId> queue) {
    WriteCivicList(out, game, queue);
    return out;
}

// Linux XP2 RVA 0x2a8a770
std::istream& ReadCivicQueue(std::istream& in, const GameCore::Game::Culture& game, std::vector<CivicId>& queue) {
    ReadCivicList(in, game, queue);
    return in;
}

// Linux XP2 RVA 0x2a7e1d0
bool WriteCivicFlags(std::ostream& out, const GameCore::Game::Culture& game, const std::vector<bool>& flags) {
    return WriteIndexed(out, game.definitions.size(), flags, [&](CivicId id) { return IndexToHash(game, id); });
}

// Linux XP2 RVA 0x2a7ead0
bool ReadCivicFlags(std::istream& in, const GameCore::Game::Culture& game, std::vector<bool>& flags) {
    return ReadIndexed(in, flags, [&](Hash h) { return HashToIndex(game, h); });
}

// Linux XP2 RVA 0x2a7e260
bool WriteCivicProgress(std::ostream& out, const GameCore::Game::Culture& game, const std::vector<Int>& progress) {
    return WriteIndexed(out, game.definitions.size(), progress, [&](CivicId id) { return IndexToHash(game, id); });
}

// Linux XP2 RVA 0x2a7eb70
bool ReadCivicProgress(std::istream& in, const GameCore::Game::Culture& game, std::vector<Int>& progress) {
    return ReadIndexed(in, progress, [&](Hash h) { return HashToIndex(game, h); });
}

// Linux XP2 RVA 0x2a6dd30
std::ostream& WriteSlot(std::ostream& out, const Rules& rules, const Policies::Slot& slot) {
    WriteId(out, rules.policies, slot.policy);
    return Write(out, slot.type);
}

// Linux XP2 RVA 0x2a6dd60
std::istream& ReadSlot(std::istream& in, const Rules& rules, Policies::Slot& slot) {
    ReadId(in, rules.policies, slot.policy);
    return Read(in, slot.type);
}

// Linux XP2 RVA 0x2a7e160
bool WriteSlots(std::ostream& out, const Rules& rules, std::span<const Policies::Slot> slots) {
    WriteList(out, slots, [&](const auto& slot) { WriteSlot(out, rules, slot); });
    return true;
}

// Linux XP2 RVA 0x2a7ea50
Int ReadSlots(std::istream& in, const Rules& rules, std::span<Policies::Slot> slots) {
    const auto count = ReadCount(in);
    Policies::Slot discarded;
    for (Hash i = 0; i < count; ++i) ReadSlot(in, rules, i < slots.size() ? slots[i] : discarded);
    return static_cast<Int>(count);
}

// Linux XP2 RVA 0x2a6dd90
std::ostream& WriteReplacement(std::ostream& out, const Policies::SlotReplacement& row) {
    Write(out, player_version);
    Write(out, row.from);
    Write(out, row.to);
    return Write(out, row.all);
}

// Linux XP2 RVA 0x2a6dde0
std::istream& ReadReplacement(std::istream& in, Policies::SlotReplacement& row) {
    Int version;
    Read(in, version);
    Read(in, row.from);
    Read(in, row.to);
    if (version >= 27) Read(in, row.all);
    else row.all = false;
    return in;
}

// Linux XP2 RVA 0x2a6de50
std::ostream& WriteSlotModifier(std::ostream& out, const Rules& rules, const Policies::SlotModifier& row) {
    Write(out, player_version);
    WriteId(out, rules.governments, row.government);
    Write(out, row.type);
    return Write(out, row.delta);
}

// Linux XP2 RVA 0x2a6dea0
std::istream& ReadSlotModifier(std::istream& in, const Rules& rules, Policies::SlotModifier& row) {
    Int version;
    Read(in, version);
    ReadId(in, rules.governments, row.government);
    Read(in, row.type);
    return Read(in, row.delta);
}

// Linux XP2 RVA 0x2a6def0
std::ostream& WriteTourists(std::ostream& out, const GameCore::Player::TouristCount& row) {
    Write(out, row.m_ePlayerTouristsFrom);
    return Write(out, row.m_iTouristCount);
}

// Linux XP2 RVA 0x2a6df20
std::istream& ReadTourists(std::istream& in, GameCore::Player::TouristCount& row) {
    Read(in, row.m_ePlayerTouristsFrom);
    return Read(in, row.m_iTouristCount);
}

// Linux XP2 RVA 0x2a6df50
std::ostream& WriteLocation(std::ostream& out, const GameCore::Player::TourismLocation& row) {
    Write(out, row.m_iPlotIndex);
    Write(out, row.m_iLifetimeTourism);
    WriteList(out, row.m_aTouristCounts, [&](const auto& count) { WriteTourists(out, count); });
    return out;
}

// Linux XP2 RVA 0x2a6df90
std::istream& ReadLocation(std::istream& in, GameCore::Player::TourismLocation& row) {
    Read(in, row.m_iPlotIndex);
    Read(in, row.m_iLifetimeTourism);
    ReadList(in, row.m_aTouristCounts, [&](auto& count) { ReadTourists(in, count); });
    return in;
}

// Linux XP2 RVA 0x2a6dfd0
std::ostream& WriteTrigger(std::ostream& out, const CultureCatalog& defs, const GameCore::Player::CultureBombTrigger& row) {
    Write(out, player_version);
    WriteId(out, defs.buildings, row.m_eBuilding);
    WriteId(out, defs.districts, row.m_eDistrict);
    WriteId(out, defs.improvements, row.m_eImprovement);
    return Write(out, row.m_bCapturesOwnedTerritory);
}

// Linux XP2 RVA 0x2a6e030
std::istream& ReadTrigger(std::istream& in, const CultureCatalog& defs, GameCore::Player::CultureBombTrigger& row) {
    Int version;
    Read(in, version);
    ReadId(in, defs.buildings, row.m_eBuilding);
    ReadId(in, defs.districts, row.m_eDistrict);
    ReadId(in, defs.improvements, row.m_eImprovement);
    row.m_bCapturesOwnedTerritory = true;
    if (version >= 44) Read(in, row.m_bCapturesOwnedTerritory);
    return in;
}

// Linux XP2 RVA 0x2a6e090
std::ostream& WriteUnlock(std::ostream& out, const CultureCatalog& defs, const GameCore::Player::FeatureUnlock& row) {
    Write(out, player_version);
    WriteId(out, defs.features, row.m_eFeature);
    return WriteCivic(out, defs.game, static_cast<CivicId>(row.m_eCivic));
}

// Linux XP2 RVA 0x2a6e0d0
std::istream& ReadUnlock(std::istream& in, const CultureCatalog& defs, GameCore::Player::FeatureUnlock& row) {
    Int version;
    Read(in, version);
    ReadId(in, defs.features, row.m_eFeature);
    CivicId civic;
    ReadCivic(in, defs.game, civic);
    row.m_eCivic = GameCore::CivicTypes(civic);
    return in;
}

// Linux XP2 RVA 0x2a6e110
std::ostream& WriteTourismFavor(std::ostream& out, const GameCore::Player::TourismIntoFavor& row) {
    Write(out, player_version);
    Write(out, row.m_iTourism);
    return Write(out, row.m_iFavor);
}

// Linux XP2 RVA 0x2a6e150
std::istream& ReadTourismFavor(std::istream& in, GameCore::Player::TourismIntoFavor& row) {
    Int version;
    Read(in, version);
    Read(in, row.m_iTourism);
    return Read(in, row.m_iFavor);
}

// Linux XP2 RVA 0x2a6e190
std::ostream& WriteTourismModifier(std::ostream& out, const GameCore::Player::GreatWorkObjectTourismModifier& row) {
    Write(out, player_version);
    Write(out, row.type);
    Write(out, row.modifier);
    return Write(out, row.no_tourism);
}

// Linux XP2 RVA 0x2a6e1e0
std::istream& ReadTourismModifier(std::istream& in, GameCore::Player::GreatWorkObjectTourismModifier& row) {
    Int version;
    Read(in, version);
    Read(in, row.type);
    Read(in, row.modifier);
    return Read(in, row.no_tourism);
}

// Linux XP2 RVA 0x2a6e230
std::ostream& WritePolicyFavor(std::ostream& out, const Rules& rules, const GameCore::Player::PolicyFavor& row) {
    Write(out, player_version);
    WriteId(out, rules.policies, row.m_ePolicy);
    return Write(out, row.m_iFavorPerTurn);
}

// Linux XP2 RVA 0x2a6e270
std::istream& ReadPolicyFavor(std::istream& in, const Rules& rules, GameCore::Player::PolicyFavor& row) {
    Int version;
    Read(in, version);
    ReadId(in, rules.policies, row.m_ePolicy);
    return Read(in, row.m_iFavorPerTurn);
}

// Linux XP2 RVA 0x2a6e2b0
std::ostream& WriteBuildingFavor(std::ostream& out, Hashes buildings, const GameCore::Player::BuildingFavor& row) {
    Write(out, player_version);
    WriteId(out, buildings, row.m_eBuilding);
    return Write(out, row.m_iFavorPerTurn);
}

// Linux XP2 RVA 0x2a6e2f0
std::istream& ReadBuildingFavor(std::istream& in, Hashes buildings, GameCore::Player::BuildingFavor& row) {
    Int version;
    Read(in, version);
    ReadId(in, buildings, row.m_eBuilding);
    return Read(in, row.m_iFavorPerTurn);
}

namespace {
void WriteSlotList(std::ostream& out, const Rules& rules, std::span<const Policies::Slot> slots) {
    // The outer size reserves the destination. WriteArray supplies its own count.
    Write(out, static_cast<Int>(slots.size()));
    WriteSlots(out, rules, slots);
}

void WriteSlotChanges(std::ostream& out, const Rules& rules, std::span<const Int> changes) {
    std::vector<Policies::Slot> slots;
    for (auto type : changes) slots.push_back({type, Policies::none});
    WriteSlotList(out, rules, slots);
}

void ReadSlotList(std::istream& in, const Rules& rules, std::vector<Policies::Slot>& slots) {
    Int count;
    Read(in, count);
    if (count < 0) throw std::invalid_argument("negative policy slot count");
    slots.resize(count);
    ReadSlots(in, rules, slots);
}

void ReadSlotChanges(std::istream& in, const Rules& rules, std::vector<Int>& changes) {
    std::vector<Policies::Slot> slots;
    ReadSlotList(in, rules, slots);
    changes.clear();
    for (auto slot : slots) changes.push_back(slot.type);
}

template<class T>
void WritePlayers(std::ostream& out, const std::array<T, 64>& values) {
    WriteList(out, values, [&](T x) { Write(out, x); });
}

template<class T>
void ReadPlayers(std::istream& in, std::array<T, 64>& values) {
    if (ReadCount(in) != values.size()) throw std::invalid_argument("wrong tourism player count");
    for (auto& x : values) Read(in, x);
}
} // namespace

// Linux XP2 RVA 0x2a6e330
std::ostream& WritePlayerCulture(std::ostream& out, const CultureCatalog& defs,
                                 const GameCore::Player::Culture& p, const Policies::PlayerPolicies& state) {
    const auto& rules = defs.rules;
    const auto& game = defs.game;
    Write(out, player_version);
    WriteId(out, rules.governments, state.current);
    WriteId(out, rules.governments, state.pending);
    Write(out, state.anarchy_end);
    Write(out, state.adopted);
    Write(out, p.modified_boost);
    Write(out, p.government_change_considered);

    const auto government = [&](std::size_t i) { return rules.governments[i].hash; };
    WriteIndexed(out, rules.governments.size(), state.government_grants, government);
    WriteIndexed(out, rules.governments.size(), state.usage, government);
    if (defs.tiers.size() != state.by_tier.size()) throw std::invalid_argument("wrong government tier count");
    Write(out, static_cast<Hash>(defs.tiers.size()));
    for (std::size_t i = 0; i < defs.tiers.size(); ++i) {
        Write(out, defs.tiers[i]);
        WriteId(out, rules.governments, state.by_tier[i]);
    }
    for (auto* flags : {&state.grants, &state.purchased, &state.enacted, &state.active, &state.banned})
        WriteIndexed(out, rules.policies.size(), *flags, [&](std::size_t i) { return rules.policies[i].hash; });
    WriteSlotList(out, rules, state.slots);
    WriteSlotChanges(out, rules, state.additions);
    WriteSlotChanges(out, rules, state.removals);

    WriteCivicFlags(out, game, p.acquired);
    WriteCivicFlags(out, game, p.boost_triggered);
    WriteCivicProgress(out, game, p.progress_q8);
    WriteCivicQueue(out, game, p.queue);
    Write(out, p.overflow_q8);
    Write(out, p.culture_rate_change_q8);
    Write(out, p.completed_this_turn);
    WriteCivic(out, game, p.completed_civic);
    Write(out, state.policy_change_turn);
    Write(out, p.free_boosts_on_new_era);
    Write(out, p.free_civic_boost_wonder_era);

    WritePlayers(out, p.tourism_on_q8);
    WritePlayers(out, p.dominant_over);
    WritePlayers(out, p.turns_until_dominant);
    Write(out, p.tourism_modifier);
    Write(out, p.alliance_tourism_q8);
    Write(out, p.alliance_culture_q8);
    Write(out, p.religious_tourism_reduction);
    Write(out, p.overall_tourism_reduction);
    Write(out, p.always_full_religious_tourism);
    Write(out, p.lifetime_culture_q8);
    Write(out, p.staycationers);
    Write(out, p.last_turn_staycationers);
    Write(out, p.last_turn_tourists_to);
    WritePlayers(out, p.tourists_from);
    Write(out, p.extra_trade_route_modifier);
    WriteId(out, defs.buildings, p.auto_themed_building);
    WriteList(out, p.locations, [&](const auto& row) { WriteLocation(out, row); });
    WriteList(out, p.culture_bomb_triggers, [&](const auto& row) { WriteTrigger(out, defs, row); });
    WriteList(out, p.tourism_into_favor, [&](const auto& row) { WriteTourismFavor(out, row); });
    Write(out, p.culture_bomb_converts_city);
    WriteList(out, p.feature_unlocks, [&](const auto& row) { WriteUnlock(out, defs, row); });
    Write(out, p.national_park_tourism_modifier_q8);
    WriteList(out, p.great_work_tourism, [&](const auto& row) { WriteTourismModifier(out, row); });
    WriteList(out, state.policy_favor, [&](const auto& row) { WritePolicyFavor(out, rules, row); });
    WriteList(out, p.building_favor, [&](const auto& row) { WriteBuildingFavor(out, defs.buildings, row); });
    Write(out, p.other_government_intolerance_multiplier_q8);
    Write(out, p.other_government_intolerance_modifier);
    WriteSlotList(out, rules, state.previous);
    Write(out, p.repeated);
    Write(out, p.auto_themed_building_slots);
    Write(out, p.auto_themed_wonder_slots);
    Write(out, p.all_great_works_tourism_modifier);
    Write(out, p.all_great_works_yield_modifier);
    WriteList(out, state.replacements, [&](const auto& row) { WriteReplacement(out, row); });
    WriteList(out, state.modifiers, [&](const auto& row) { WriteSlotModifier(out, rules, row); });
    return out;
}

// Linux XP2 RVA 0x2a6e880
std::istream& ReadPlayerCulture(std::istream& in, const CultureCatalog& defs,
                                GameCore::Player::Culture& p, Policies::PlayerPolicies& state) {
    const auto& rules = defs.rules;
    const auto& game = defs.game;
    Int version;
    Read(in, version);
    p.Reset(game, state, rules);
    ReadId(in, rules.governments, state.current);
    if (version >= 10) ReadId(in, rules.governments, state.pending);
    if (version >= 14) Read(in, state.anarchy_end);
    Read(in, state.adopted);
    if (version >= 11) Read(in, p.modified_boost);
    if (version >= 8) Read(in, p.government_change_considered);

    const auto government = [&](Hash key) { return Find(rules.governments, key); };
    ReadIndexed(in, state.government_grants, government);
    if (version == 25) {
        std::vector<bool> discarded(rules.governments.size());
        ReadIndexed(in, discarded, government);
    }
    if (version >= 9) ReadIndexed(in, state.usage, government);
    if (version >= 26) {
        if (defs.tiers.size() != state.by_tier.size()) throw std::invalid_argument("wrong government tier count");
        for (auto left = ReadCount(in); left; --left) {
            Int tier, id;
            ReadId(in, defs.tiers, tier);
            ReadId(in, rules.governments, id);
            if (tier >= 0) state.by_tier.at(tier) = id;
        }
    }
    const auto policy = [&](Hash key) { return Find(rules.policies, key); };
    for (auto* flags : {&state.grants, &state.purchased, &state.enacted, &state.active})
        ReadIndexed(in, *flags, policy);
    if (version >= 37) ReadIndexed(in, state.banned, policy);
    else std::fill(state.banned.begin(), state.banned.end(), false);
    ReadSlotList(in, rules, state.slots);
    ReadSlotChanges(in, rules, state.additions);
    if (version >= 38) ReadSlotChanges(in, rules, state.removals);

    ReadCivicFlags(in, game, p.acquired);
    ReadCivicFlags(in, game, p.boost_triggered);
    ReadCivicProgress(in, game, p.progress_q8);
    ReadCivicQueue(in, game, p.queue);
    Read(in, p.overflow_q8);
    Read(in, p.culture_rate_change_q8);
    Read(in, p.completed_this_turn);
    if (version >= 3) ReadCivic(in, game, p.completed_civic);
    Read(in, state.policy_change_turn);
    if (version <= 30) {
        Int discarded;
        ReadTreeManagement(in, discarded);
    }
    if (version >= 2) Read(in, p.free_boosts_on_new_era);
    if (version >= 45) Read(in, p.free_civic_boost_wonder_era);

    if (version >= 4) ReadPlayers(in, p.tourism_on_q8);
    if (version >= 18) ReadPlayers(in, p.dominant_over);
    if (version >= 41) ReadPlayers(in, p.turns_until_dominant);
    if (version >= 5) Read(in, p.tourism_modifier);
    if (version >= 24) Read(in, p.alliance_tourism_q8);
    if (version >= 28) Read(in, p.alliance_culture_q8);
    if (version >= 6) Read(in, p.religious_tourism_reduction);
    if (version >= 35) Read(in, p.overall_tourism_reduction);
    if (version >= 6) Read(in, p.always_full_religious_tourism);
    if (version >= 7) Read(in, p.lifetime_culture_q8);
    if (version >= 7) Read(in, p.staycationers);
    if (version >= 41) Read(in, p.last_turn_staycationers);
    if (version >= 41) Read(in, p.last_turn_tourists_to);
    if (version >= 7) ReadPlayers(in, p.tourists_from);
    if (version >= 12) Read(in, p.extra_trade_route_modifier);
    if (version >= 19) ReadId(in, defs.buildings, p.auto_themed_building);
    if (version >= 20) ReadList(in, p.locations, [&](auto& row) { ReadLocation(in, row); });
    if (version >= 22) ReadList(in, p.culture_bomb_triggers, [&](auto& row) { ReadTrigger(in, defs, row); });
    if (version >= 34) ReadList(in, p.tourism_into_favor, [&](auto& row) { ReadTourismFavor(in, row); });
    if (version >= 23) Read(in, p.culture_bomb_converts_city);
    if (version >= 43) ReadList(in, p.feature_unlocks, [&](auto& row) { ReadUnlock(in, defs, row); });
    if (version >= 30) Read(in, p.national_park_tourism_modifier_q8);
    if (version >= 36) {
        ReadList(in, p.great_work_tourism, [&](auto& row) { ReadTourismModifier(in, row); });
        if (version <= 38) {
            p.great_work_tourism.clear();
            for (auto type : game.great_work_object_types) p.great_work_tourism.emplace_back().type = type;
        }
    }
    if (version >= 37) ReadList(in, state.policy_favor, [&](auto& row) { ReadPolicyFavor(in, rules, row); });
    if (version >= 42) ReadList(in, p.building_favor, [&](auto& row) { ReadBuildingFavor(in, defs.buildings, row); });
    if (version >= 15) Read(in, p.other_government_intolerance_multiplier_q8);
    if (version >= 15) Read(in, p.other_government_intolerance_modifier);
    if (version >= 13) ReadSlotList(in, rules, state.previous);
    if (version >= 17) Read(in, p.repeated);
    if (version >= 32) Read(in, p.auto_themed_building_slots);
    else p.auto_themed_building_slots = 0;
    if (version >= 40) Read(in, p.auto_themed_wonder_slots);
    if (version >= 33) Read(in, p.all_great_works_tourism_modifier);
    if (version >= 33) Read(in, p.all_great_works_yield_modifier);
    if (version >= 21) ReadList(in, state.replacements, [&](auto& row) { ReadReplacement(in, row); });
    if (version >= 38) ReadList(in, state.modifiers, [&](auto& row) { ReadSlotModifier(in, rules, row); });
    return in;
}

} // namespace Simulation::Research::Stream

namespace Serialization {
namespace {
const auto& work_definitions() {
    if (!GameCore::Context::Globals::GetContext() || !GameCore::Context::Globals::GetDefinitions())
        throw std::logic_error("missing Great Work definitions");
    return GameCore::Definitions::GetGreatWorkDefinitions();
}
} // namespace

// Linux XP2 RVA 0x2976ee0
OStream& operator<<(OStream& out, const GameCore::Game::GreatWork& work) {
    Simulation::MessageStream::Write(out.bytes, Simulation::Research::Stream::culture_version);
    WriteIndexToHash(out.bytes, work.type, work_definitions());
    Simulation::Initialization::WritePlayerID(out.bytes, work.player);
    Simulation::MessageStream::Write(out.bytes, work.turn);
    Simulation::MessageStream::WriteString(out.bytes, work.name);
    return out;
}

// Linux XP2 RVA 0x2976f40
IStream& operator>>(IStream& in, GameCore::Game::GreatWork& work) {
    int version;
    Simulation::MessageStream::Read(in.bytes, version);
    if (version != Simulation::Research::Stream::culture_version)
        throw std::runtime_error("unsupported Great Work version");
    work.type = ReadHashToIndexVersioned(in.bytes, work_definitions(), version, 3, -1);
    Simulation::Initialization::ReadPlayerID(in.bytes, work.player);
    Simulation::MessageStream::Read(in.bytes, work.turn);
    Simulation::MessageStream::ReadString(in.bytes, work.name);
    return in;
}

// Linux XP2 RVA 0x2977030
OStream& operator<<(OStream& out, const GameCore::Game::Culture& game) {
    Simulation::Research::Stream::WriteCultureBody(out.bytes, game, [&](const auto& work) { out << work; });
    return out;
}

// Linux XP2 RVA 0x2977090
IStream& operator>>(IStream& in, GameCore::Game::Culture& game) {
    Simulation::Research::Stream::ReadCultureBody(in.bytes, game, [&](auto& work) { in >> work; });
    return in;
}

// Linux XP2 RVA 0x2a2c1b0
OStream& operator<<(OStream& out, const GameCore::Game::Techs& game) {
    Simulation::Research::Stream::WriteTechs(out.bytes, game);
    return out;
}

// Linux XP2 RVA 0x2a2c200
IStream& operator>>(IStream& in, GameCore::Game::Techs& game) {
    Simulation::Research::Stream::ReadTechs(in.bytes, game);
    return in;
}

} // namespace Serialization
