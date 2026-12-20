#include "Serialization/TypeHelpers.hpp"
#include <EASTL/vector.h>
#include "Serialization/GamePeopleReligionStream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

#include "GameCore/Game/Religion.hpp"
#include <algorithm>
#include <stdexcept>

namespace GameCore::Game {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Simulation::Initialization::ReadPlayerID;
using Simulation::Initialization::WritePlayerID;
using Serialization::ReadHashToIndex;
using Serialization::WriteIndexToHash;
using Simulation::GreatPeople::Entry;
using Simulation::GreatPeople::Rejection;
using Simulation::GreatPeople::GuaranteeEntry;

constexpr int people_version = 5, religion_version = 7;

void version(std::istream& in, int expected) {
    int saved;
    Read(in, saved);
    if (saved != expected) throw std::runtime_error("unsupported Great People or Religion record version");
}

bool have_definitions() {
    return Context::Globals::GetContext() && Context::Globals::GetDefinitions();
}

void require_definitions() {
    if (!have_definitions()) throw std::logic_error("missing Game definitions");
}

void write_rows(std::ostream& out, const auto& rows, auto write) {
    if (rows.size() > UINT32_MAX) throw std::length_error("too many game records");
    Write(out, std::uint32_t(rows.size()));
    for (const auto& row : rows) write(out, row);
}

void read_rows(std::istream& in, auto& rows, auto read) {
    std::uint32_t count;
    Read(in, count);
    if (count > INT32_MAX) throw std::runtime_error("invalid game record count");
    rows.clear();
    for (; count; --count) read(in, rows.emplace_back());
}

// Linux XP2 RVA 0x29cdd50
std::ostream& write_entry(std::ostream& out, const Entry& row) {
    Write(out, people_version);
    require_definitions();
    WriteIndexToHash(out, row.individual, Definitions::GetGreatPersonIndividualDefinitions());
    WriteIndexToHash(out, row.person_class, Definitions::GetGreatPersonClassDefinitions());
    WriteIndexToHash(out, row.era, Definitions::GetEraDefinitions());
    Write(out, row.cost);
    WritePlayerID(out, row.player);
    return Write(out, row.turn);
}

// Linux XP2 RVA 0x29cddc0
std::istream& read_entry(std::istream& in, Entry& row) {
    version(in, people_version);
    require_definitions();
    row.individual = ReadHashToIndex(in, Definitions::GetGreatPersonIndividualDefinitions());
    row.person_class = ReadHashToIndex(in, Definitions::GetGreatPersonClassDefinitions());
    row.era = ReadHashToIndex(in, Definitions::GetEraDefinitions());
    Read(in, row.cost);
    ReadPlayerID(in, row.player);
    return Read(in, row.turn);
}

// Linux XP2 RVA 0x29cde50
std::ostream& write_rejection(std::ostream& out, const Rejection& row) {
    Write(out, people_version);
    require_definitions();
    WriteIndexToHash(out, row.individual, Definitions::GetGreatPersonIndividualDefinitions());
    return WritePlayerID(out, row.player);
}

// Linux XP2 RVA 0x29cde90
std::istream& read_rejection(std::istream& in, Rejection& row) {
    version(in, people_version);
    require_definitions();
    row.individual = ReadHashToIndex(in, Definitions::GetGreatPersonIndividualDefinitions());
    return ReadPlayerID(in, row.player);
}

// Linux XP2 RVA 0x29cded0
std::ostream& write_guarantee(std::ostream& out, const GuaranteeEntry& row) {
    Write(out, people_version);
    require_definitions();
    WriteIndexToHash(out, row.person_class, Definitions::GetGreatPersonClassDefinitions());
    WritePlayerID(out, row.player);
    WriteIndexToHash(out, row.era, Definitions::GetEraDefinitions());
    return out;
}

// Linux XP2 RVA 0x29cdf20
std::istream& read_guarantee(std::istream& in, GuaranteeEntry& row) {
    version(in, people_version);
    require_definitions();
    row.person_class = ReadHashToIndex(in, Definitions::GetGreatPersonClassDefinitions());
    ReadPlayerID(in, row.player);
    row.era = ReadHashToIndex(in, Definitions::GetEraDefinitions());
    return in;
}

void write_types(std::ostream& out, const auto& values, const auto& catalog) {
    write_rows(out, values, [&](auto& stream, auto value) { WriteIndexToHash(stream, int(value), catalog); });
}

template<class Type>
eastl::vector<Type> read_types(std::istream& in, const auto& catalog) {
    eastl::vector<Type> values;
    read_rows(in, values, [&](auto& stream, Type& value) { value = Type(ReadHashToIndex(stream, catalog)); });
    return values;
}

void install_types(auto& destination, auto& values) {
    Serialization::RemoveNullTypes(values);
    destination = std::move(values);
}
} // namespace

// Linux XP2 RVA 0x29cdf90
std::ostream& operator<<(std::ostream& out, const GreatPeople& people) {
    Write(out, people_version);
    Write(out, people.timeline_initialized);
    write_rows(out, people.past.timeline, write_entry);
    if (!have_definitions() && people.present.empty()) {
        Write(out, 0u);
    } else {
        require_definitions();
        const auto& classes = Definitions::GetGreatPersonClassDefinitions();
        if (people.present.size() != classes.GetCount())
            throw std::logic_error("Great People timeline and class catalog differ in size");
        Serialization::WriteIndexHashArray(out, people.present.data(), classes, write_entry);
    }
    write_rows(out, people.rejections, write_rejection);
    write_rows(out, people.guarantees, write_guarantee);
    return out;
}

// Linux XP2 RVA 0x29ce020
std::istream& operator>>(std::istream& in, GreatPeople& people) {
    version(in, people_version);
    Read(in, people.timeline_initialized);
    read_rows(in, people.past.timeline, read_entry);
    std::uint32_t count;
    Read(in, count);
    // Reset already installed one default per live class. Consume removed classes
    // without disturbing those defaults, even when the saved class order differs.
    for (; count; --count) {
        require_definitions();
        const int index = ReadHashToIndex(in, Definitions::GetGreatPersonClassDefinitions());
        Entry discarded;
        read_entry(in, index < 0 ? discarded : people.present.at(index));
    }
    read_rows(in, people.rejections, read_rejection);
    read_rows(in, people.guarantees, read_guarantee);
    return in;
}

// Linux XP2 RVA 0x2a15560
std::ostream& operator<<(std::ostream& out, const ReligionData& row) {
    Write(out, religion_version);
    require_definitions();
    WriteIndexToHash(out, row.type, Definitions::GetReligionDefinitions());
    WritePlayerID(out, row.founder);
    Write(out, row.founded_turn);
    Write(out, row.holy_city);
    Simulation::MessageStream::WriteString(out, std::string(row.custom_name.c_str(), row.custom_name.GetLength()));
    write_types(out, row.beliefs, Definitions::GetBeliefDefinitions());
    write_types(out, row.enabled_buildings, Definitions::GetBuildingDefinitions());
    write_types(out, row.enabled_units, Definitions::GetUnitDefinitions());
    Write(out, row.anyone_condemns_favor);
    Write(out, row.condemn_prohibited);
    Write(out, row.auto_spreads);
    Write(out, row.awards_envoy);
    return Write(out, row.envoy_pressure);
}

// Linux XP2 RVA 0x2a15630
std::istream& operator>>(std::istream& in, ReligionData& row) {
    version(in, religion_version);
    require_definitions();
    row.type = ReadHashToIndex(in, Definitions::GetReligionDefinitions());
    ReadPlayerID(in, row.founder);
    Read(in, row.founded_turn);
    Read(in, row.holy_city);
    std::string name;
    Simulation::MessageStream::ReadString(in, name);
    row.custom_name.Assign(name.data(), name.size());
    auto beliefs = read_types<BeliefTypes>(in, Definitions::GetBeliefDefinitions());
    auto buildings = read_types<BuildingTypes>(in, Definitions::GetBuildingDefinitions());
    install_types(row.beliefs, beliefs);
    install_types(row.enabled_buildings, buildings);
    auto units = read_types<UnitTypes>(in, Definitions::GetUnitDefinitions());
    install_types(row.enabled_units, units);
    Read(in, row.anyone_condemns_favor);
    Read(in, row.condemn_prohibited);
    Read(in, row.auto_spreads);
    Read(in, row.awards_envoy);
    return Read(in, row.envoy_pressure);
}

// Linux XP2 RVA 0x2a157c0
std::ostream& operator<<(std::ostream& out, const Religion& religion) {
    if (!religion.world) throw std::logic_error("unbound world religion");
    Write(out, religion_version);
    Write(out, religion.world->pantheon_player);
    Write(out, religion.minimum_faith_next_pantheon);
    write_rows(out, religion.GetReligions(), [](auto& stream, const ReligionData& row) { stream << row; });
    return out;
}

// Linux XP2 RVA 0x2a15820
std::istream& operator>>(std::istream& in, Religion& religion) {
    if (!religion.world) throw std::logic_error("unbound world religion");
    version(in, religion_version);
    Read(in, religion.world->pantheon_player);
    Read(in, religion.minimum_faith_next_pantheon);
    read_rows(in, religion.religions.Edit(), [](auto& stream, ReligionData& row) { stream >> row; });
    return in;
}
} // namespace GameCore::Game
