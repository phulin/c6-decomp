#include "Serialization/GameQuestStream.hpp"

#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "Serialization/ArrayStream.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

namespace Serialization {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Simulation::Initialization::ReadPlayerID;
using Simulation::Initialization::WritePlayerID;

void require_version(std::istream& in, int expected) {
    int version;
    Read(in, version);
    if (version != expected) throw std::runtime_error("unexpected XP2 quest or emergency version");
}

void write_sequence(std::ostream& out, const auto& rows, auto emit) {
    Write(out, std::uint32_t(rows.size()));
    for (const auto& row : rows) emit(row);
}

void read_sequence(std::istream& in, auto& rows, auto next) {
    std::uint32_t count;
    Read(in, count);
    rows.clear();
    while (count--) next();
}

template<class T>
void read_values(std::istream& in, std::vector<T>& rows) {
    read_sequence(in, rows, [&] {
        T value;
        Read(in, value);
        rows.push_back(value);
    });
}

GameCore::Quests::Logic::BaseQuest& parameter_logic(const GameCore::Quests::Manager& manager,
                                                    GameCore::QuestTypes type) {
    const auto& logic = manager.logic.at(int(type));
    if (!logic) throw std::logic_error("missing quest parameter logic");
    return *logic;
}
} // namespace

// Linux XP2 RVA 0x2c9a940
OStream& operator<<(OStream& out, const GameCore::Quests::QuestData& q) {
    Write(out.bytes, 2);
    Write(out.bytes, q.m_eState);
    WritePlayerID(out.bytes, int(q.m_eClient));
    WritePlayerID(out.bytes, int(q.m_eActor));
    out << q.m_eType;
    Write(out.bytes, q.m_iID);
    Write(out.bytes, q.m_iTurnStarted);
    Write(out.bytes, q.m_iTurnCompleted);
    return out;
}

// Linux XP2 RVA 0x2c9a9c0
IStream& operator>>(IStream& in, GameCore::Quests::QuestData& q) {
    require_version(in.bytes, 2);
    Read(in.bytes, q.m_eState);
    int id;
    ReadPlayerID(in.bytes, id);
    q.m_eClient = GameCore::PlayerTypes(id);
    ReadPlayerID(in.bytes, id);
    q.m_eActor = GameCore::PlayerTypes(id);
    in >> q.m_eType;
    Read(in.bytes, q.m_iID);
    Read(in.bytes, q.m_iTurnStarted);
    Read(in.bytes, q.m_iTurnCompleted);
    return in;
}

// Linux XP2 RVA 0x26a6c00
OStream& operator<<(OStream& out, const GameCore::Quests::Manager& manager) {
    Write(out.bytes, 2);
    Write(out.bytes, manager.assigned);
    for (const auto* rows : {&manager.current, &manager.completed})
        write_sequence(out.bytes, *rows, [&](const auto& q) { out << q; });
    // The two parameter runs follow both vectors of fixed-size quest data.
    for (const auto* rows : {&manager.current, &manager.completed})
        for (const auto& q : *rows)
            if (q.m_eType != GameCore::QuestTypes(-1))
                parameter_logic(manager, q.m_eType).WriteParameterData(out, q);
    return out;
}

// Linux XP2 RVA 0x26a6d20
IStream& operator>>(IStream& in, GameCore::Quests::Manager& manager) {
    require_version(in.bytes, 2);
    Read(in.bytes, manager.assigned);
    for (auto* rows : {&manager.current, &manager.completed})
        read_sequence(in.bytes, *rows, [&] { in >> rows->emplace_back(); });
    for (auto* rows : {&manager.current, &manager.completed})
        for (auto& q : *rows)
            if (q.m_eType != GameCore::QuestTypes(-1))
                parameter_logic(manager, q.m_eType).ReadParameterData(in, q);
    return in;
}

// Linux XP2 RVA 0x2929f00
OStream& operator<<(OStream& out, const GameCore::Emergency::Instance& e) {
    auto& bytes = out.bytes;
    Write(bytes, 10);
    WritePlayerID(bytes, e.target);
    out << GameCore::EmergencyTypes(e.type);
    Write(bytes, e.start);
    Write(bytes, e.end);
    Write(bytes, e.complete);
    Write(bytes, e.expired);
    write_sequence(bytes, e.members, [&](int id) { WritePlayerID(bytes, id); });
    Simulation::MessageStream::WriteArray(bytes, e.data);
    write_sequence(bytes, e.goals, [&](bool value) { Write(bytes, value); });
    Write(bytes, std::uint32_t(e.data_type));
    write_sequence(bytes, e.examined, [&](bool value) { Write(bytes, value); });
    write_sequence(bytes, e.strings, [&](const auto& text) { Simulation::MessageStream::WriteString(bytes, text); });
    Write(bytes, e.failed);
    Simulation::MessageStream::WriteArray(bytes, e.scores);
    return out;
}

// Linux XP2 RVA 0x2929fe0
IStream& operator>>(IStream& in, GameCore::Emergency::Instance& e) {
    auto& bytes = in.bytes;
    require_version(bytes, 10);
    ReadPlayerID(bytes, e.target);
    GameCore::EmergencyTypes type;
    in >> type;
    e.type = int(type);
    Read(bytes, e.start);
    Read(bytes, e.end);
    Read(bytes, e.complete);
    Read(bytes, e.expired);
    read_sequence(bytes, e.members, [&] { ReadPlayerID(bytes, e.members.emplace_back()); });
    read_values(bytes, e.data);
    read_values(bytes, e.goals);
    Read(bytes, e.data_type);
    // HasPlayerExamined (0x292f2af) tests each byte against zero. The
    // archived invitee list includes noncanonical true representations.
    read_sequence(bytes, e.examined, [&] {
        std::uint8_t value;
        Read(bytes, value);
        e.examined.push_back(value != 0);
    });
    read_sequence(bytes, e.strings, [&] { Simulation::MessageStream::ReadString(bytes, e.strings.emplace_back()); });
    Read(bytes, e.failed);
    e.scores.fill(0);
    if (Simulation::MessageStream::ReadArray(bytes, e.scores) != e.scores.size())
        throw std::runtime_error("unexpected emergency score slot count");
    return in;
}

// Linux XP2 RVA 0x292a200
OStream& operator<<(OStream& out, const GameCore::Emergency::EmergencySignal& signal) {
    Write(out.bytes, 1);
    WritePlayerID(out.bytes, int(signal.player));
    out << signal.type;
    WritePlayerID(out.bytes, int(signal.target));
    Write(out.bytes, signal.start);
    Write(out.bytes, int(signal.event));
    return out;
}

// Linux XP2 RVA 0x292a270
IStream& operator>>(IStream& in, GameCore::Emergency::EmergencySignal& signal) {
    require_version(in.bytes, 1);
    int id;
    ReadPlayerID(in.bytes, id);
    signal.player = GameCore::PlayerTypes(id);
    in >> signal.type;
    ReadPlayerID(in.bytes, id);
    signal.target = GameCore::PlayerTypes(id);
    Read(in.bytes, signal.start);
    Read(in.bytes, signal.event);
    return in;
}

// Linux XP2 RVA 0x292a2e0
OStream& operator<<(OStream& out, const GameCore::Emergency::Manager& manager) {
    Write(out.bytes, 3);
    write_sequence(out.bytes, manager.Session().emergencies.entries, [&](const auto& e) { out << e; });
    write_sequence(out.bytes, manager.signals, [&](const auto& signal) { out << signal; });
    return out;
}

// Linux XP2 RVA 0x292a320
IStream& operator>>(IStream& in, GameCore::Emergency::Manager& manager) {
    require_version(in.bytes, 3);
    auto& entries = manager.Session().emergencies.entries;
    read_sequence(in.bytes, entries, [&] {
        auto& e = entries.emplace_back();
        in >> e;
        manager.ConfigureInstance(e);
    });
    read_sequence(in.bytes, manager.signals, [&] {
        GameCore::Emergency::EmergencySignal signal;
        in >> signal;
        manager.signals.push_back(signal);
    });
    return in;
}

} // namespace Serialization
