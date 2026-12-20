#include "Serialization/GameSummaryStream.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>
#include <stdexcept>

namespace Serialization {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Simulation::MessageStream::ReadString;
using Simulation::MessageStream::WriteString;
using GameCore::Shared::GameSummaryRepository;
using GameCore::GameSummary::InternedString;

void summary_marker(std::istream& in) {
    std::string marker;
    ReadString(in, marker);
    if (marker != "GAME_SUMMARY") throw std::runtime_error("invalid game summary marker");
}

unsigned summary_count(std::istream& in) {
    unsigned count;
    Read(in, count);
    return count;
}

void summary_version(std::istream& in, unsigned version) {
    if (summary_count(in) != version) throw std::runtime_error("unsupported game summary version");
}

void summary_count(std::ostream& out, std::size_t size) {
    if (size > UINT32_MAX) throw std::length_error("game summary count overflow");
    Write(out, static_cast<unsigned>(size));
}
} // namespace

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& out, const GameCore::GameSummary::Instance& summary) {
    Write(out.bytes, 4);
    return out << summary.m_OldRepository << summary.m_Repository;
}

// Linux XP2 RVA 0x2a1f660
IStream& operator>>(IStream& in, GameCore::GameSummary::Instance& summary) {
    summary_version(in.bytes, 4);
    in >> summary.m_OldRepository >> summary.m_Repository;
    summary.InternalUpdateDataSetReferences(false);
    return in;
}

// Linux XP2 RVA 0x2d3a900
OStream& operator<<(OStream& stream, const GameSummaryRepository& repo) {
    auto& out = stream.bytes;
    WriteString(out, "GAME_SUMMARY");
    Write(out, 3u);
    summary_count(out, repo.m_DataSets.size());
    for (const auto& [name, info, values] : repo.m_DataSets) {
        const auto& [label, description, visible, collection] = info;
        WriteString(out, name);
        WriteString(out, label);
        WriteString(out, description);
        Write(out, visible);
        Write(out, collection);
        summary_count(out, values.size());
        for (const auto& [player, turn, value] : values) {
            Write(out, player);
            Write(out, turn);
            Serialization::Write(out, value);
        }
    }
    summary_count(out, repo.m_Moments.size());
    for (const auto& moment : repo.m_Moments) {
        Write(out, moment.Turn);
        Write(out, moment.Type);
        Serialization::Write(out, moment.Text);
        Write(out, moment.Player1);
        Write(out, moment.Player2);
        Write(out, moment.PlotIndex);
        Write(out, moment.Data1);
        Write(out, moment.Data2);
    }
    summary_count(out, repo.m_PlotStates.size());
    for (const auto& [turn, plot, state] : repo.m_PlotStates) {
        Write(out, turn);
        Write(out, plot);
        Write(out, state.TerrainType);
        Write(out, state.FeatureType);
        Write(out, state.ResourceType);
        Write(out, state.ConstructionType);
        Write(out, state.OwnerId);
        Write(out, state.Pillaged);
    }
    WriteString(out, "GAME_SUMMARY");
    return stream;
}

// Linux XP2 RVA 0x2d3ac30
IStream& operator>>(IStream& stream, GameSummaryRepository& repo) {
    auto& in = stream.bytes;
    summary_marker(in);
    summary_version(in, 3);
    auto count = summary_count(in);
    repo.m_DataSets.clear();
    for (; count; --count) {
        std::string name;
        GameSummaryRepository::DisplayInfo info;
        auto& [label, description, visible, collection] = info;
        ReadString(in, name);
        ReadString(in, label);
        ReadString(in, description);
        Read(in, visible);
        Read(in, collection);
        GameSummaryRepository::DataSet values;
        for (auto n = summary_count(in); n; --n) {
            unsigned player, turn;
            GameCore::FixedPoint value;
            Read(in, player);
            Read(in, turn);
            Serialization::Read(in, value);
            values.emplace_back(player, turn, value);
        }
        repo.m_DataSets.emplace_back(std::move(name), std::move(info), std::move(values));
    }
    count = summary_count(in);
    repo.m_Moments.clear();
    for (; count; --count) {
        GameSummaryRepository::Moment moment;
        Read(in, moment.Turn);
        Read(in, moment.Type);
        Serialization::Read(in, moment.Text);
        Read(in, moment.Player1);
        Read(in, moment.Player2);
        Read(in, moment.PlotIndex);
        Read(in, moment.Data1);
        Read(in, moment.Data2);
        repo.m_Moments.push_back(std::move(moment));
    }
    count = summary_count(in);
    repo.m_PlotStates.clear();
    for (; count; --count) {
        unsigned turn, plot;
        GameSummaryRepository::PlotState state;
        Read(in, turn);
        Read(in, plot);
        Read(in, state.TerrainType);
        Read(in, state.FeatureType);
        Read(in, state.ResourceType);
        Read(in, state.ConstructionType);
        Read(in, state.OwnerId);
        Read(in, state.Pillaged);
        repo.m_PlotStates.emplace_back(turn, plot, state);
    }
    summary_marker(in);
    return stream;
}

// Linux XP2 RVA 0x2d34940
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Repository& repo) {
    auto& out = stream.bytes;
    std::string scratch;
    // Linux XP2 RVA 0x2d34e60
    auto string = [&](const InternedString& value) {
        scratch.clear();
        if (!value.empty()) scratch.assign(value.c_str());
        stream << scratch;
    };
    WriteString(out, "GAME_SUMMARY");
    Write(out, 0u);
    Write(out, repo.m_LastObjectId);
    summary_count(out, repo.m_RulesetTypes.size());
    for (const auto& rule : repo.m_RulesetTypes) {
        string(rule.Type);
        string(rule.Kind);
        string(rule.Name);
        string(rule.Icon);
    }
    summary_count(out, repo.m_Objects.size());
    for (const auto& object : repo.m_Objects) {
        Write(out, object.Id);
        Simulation::Initialization::WritePlayerID(out, int(object.OwnerPlayer));
        string(object.Type);
        string(object.Name);
        Write(out, object.ComponentId);
        Write(out, object.PlotIndex);
        string(object.ExtraData);
        string(object.Icon);
    }
    auto valid = [](const auto& slot) { return slot.IsValid(); };
    summary_count(out, std::ranges::count_if(repo.m_DataPoints, valid));
    for (const auto& slot : repo.m_DataPoints) {
        if (!slot) continue;
        const auto& point = slot.Get();
        string(point.Id);
        Write(out, point.ObjectId);
        Write(out, point.ValueObjectId);
        Write(out, point.ValueNumeric.IsValid());
        Write(out, point.ValueNumeric ? point.ValueNumeric.Get() : 0);
        string(point.ValueString);
        string(point.ValueType);
    }
    summary_count(out, std::ranges::count_if(repo.m_DataSets, valid));
    for (const auto& slot : repo.m_DataSets) {
        if (!slot) continue;
        const auto& set = slot.Get();
        string(set.Id);
        Write(out, set.ObjectId);
        string(set.Type);
        summary_count(out, set.Values.size());
        for (auto [x, y] : set.Values) {
            Write(out, x);
            Write(out, y);
        }
    }
    WriteString(out, "GAME_SUMMARY");
    return stream;
}

// Linux XP2 RVA 0x2d34ee0
IStream& operator>>(IStream& stream, GameCore::GameSummary::Repository& repo) {
    auto& in = stream.bytes;
    std::string scratch;
    // Linux XP2 RVA 0x2d35450
    auto string = [&](InternedString& value) {
        scratch.clear(); // XP2 clears the temporary even for a zero-length read.
        stream >> scratch;
        value = repo.PoolString(scratch.c_str());
    };
    summary_marker(in);
    summary_version(in, 0);
    Read(in, repo.m_LastObjectId);
    // XP2 appends to the current repository, unlike the shared vectors.
    for (auto n = summary_count(in); n; --n) {
        GameCore::GameSummary::RulesetType rule;
        string(rule.Type);
        string(rule.Kind);
        string(rule.Name);
        string(rule.Icon);
        repo.m_RulesetTypes.push_back(rule);
    }
    for (auto n = summary_count(in); n; --n) {
        GameCore::GameSummary::Object object;
        Read(in, object.Id);
        int owner;
        Simulation::Initialization::ReadPlayerID(in, owner);
        object.OwnerPlayer = GameCore::PlayerTypes(owner);
        string(object.Type);
        string(object.Name);
        Read(in, object.ComponentId);
        Read(in, object.PlotIndex);
        string(object.ExtraData);
        string(object.Icon);
        repo.m_Objects.push_back(std::move(object));
    }
    for (auto n = summary_count(in); n; --n) {
        GameCore::GameSummary::DataPoint point;
        string(point.Id);
        Read(in, point.ObjectId);
        Read(in, point.ValueObjectId);
        bool numeric;
        int value;
        Read(in, numeric);
        Read(in, value);
        string(point.ValueString);
        string(point.ValueType);
        if (numeric) point.ValueNumeric.Assign(value);
        repo.m_DataPoints.emplace_back(point);
    }
    for (auto n = summary_count(in); n; --n) {
        GameCore::GameSummary::DataSet set;
        string(set.Id);
        Read(in, set.ObjectId);
        string(set.Type);
        for (auto pairs = summary_count(in); pairs; --pairs) {
            int x, y;
            Read(in, x);
            Read(in, y);
            set.SetValue(x, y);
        }
        repo.m_DataSets.emplace_back(set);
    }
    summary_marker(in);
    return stream;
}

} // namespace Serialization
