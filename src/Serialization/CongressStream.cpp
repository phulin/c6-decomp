#include "Serialization/CongressStream.hpp"
#include "Serialization/Stream.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Simulation/Congress/TypedResolutionTarget.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/PlayerID.hpp"

namespace Serialization {
namespace {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;
using Simulation::Initialization::ReadPlayerID;
using Simulation::Initialization::WritePlayerID;

const GameCore::Definition::ResolutionCollection& resolution_rows() {
    // A simulation with no repository has no resolution history slots.
    static const GameCore::Definition::ResolutionCollection empty;
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return empty;
    return GameCore::Definitions::GetResolutionDefinitions();
}

void congress_version(IStream& in, int expected) {
    int version;
    Read(in.bytes, version);
    if (version != expected) throw std::invalid_argument("unexpected Congress record version");
}

template<class T>
void write_ballots(OStream& out, const std::vector<T>& ballots) {
    if (ballots.size() > UINT32_MAX) throw std::length_error("too many Congress ballots");
    Write(out.bytes, std::uint32_t(ballots.size()));
    for (const auto& ballot : ballots) out << ballot;
}

template<class T>
void read_ballots(IStream& in, std::vector<T>& ballots) {
    ballots.clear();
    std::uint32_t count;
    Read(in.bytes, count);
    for (std::uint32_t i = 0; i < count; ++i) in >> ballots.emplace_back();
}

} // namespace

// Linux XP2 RVA 0x2c496e0
OStream& operator<<(OStream& out, const GameCore::Congress::Manager& manager) {
    Write(out.bytes, 11);
    Write(out.bytes, manager.accumulate_start_votes);
    Write(out.bytes, manager.last_regular);
    Write(out.bytes, manager.last_special);
    Write(out.bytes, manager.established_turns);
    write_ballots(out, manager.resolutions);
    write_ballots(out, manager.discussions);
    write_ballots(out, manager.resolutions_for_injection);

    const auto& rows = resolution_rows();
    std::vector<GameCore::Congress::Resolution> history(rows.GetCount());
    for (const auto& [id, resolution] : manager.history) history.at(id) = resolution;
    WriteIndexHashArray(out.bytes, history.data(), rows,
                        [&](std::ostream&, const auto& resolution) { out << resolution; });
    return out;
}

// Linux XP2 RVA 0x2c49780
IStream& operator>>(IStream& in, GameCore::Congress::Manager& manager) {
    congress_version(in, 11);
    Read(in.bytes, manager.accumulate_start_votes);
    Read(in.bytes, manager.last_regular);
    Read(in.bytes, manager.last_special);
    Read(in.bytes, manager.established_turns);
    read_ballots(in, manager.resolutions);
    read_ballots(in, manager.discussions);
    read_ballots(in, manager.resolutions_for_injection);

    const auto& rows = resolution_rows();
    std::vector<GameCore::Congress::Resolution> history(rows.GetCount());
    ReadIndexHashArray(in.bytes, history.data(), rows,
                       [&](std::istream&, auto& resolution) { in >> resolution; });
    manager.history.clear();
    for (std::uint32_t i = 0; i < rows.GetCount(); ++i) manager.history.emplace(i, std::move(history[i]));
    return in;
}

// Linux XP2 RVA 0x2c49a10
OStream& operator<<(OStream& out, const GameCore::Congress::Discussion& discussion) {
    Write(out.bytes, 6);
    Write(out.bytes, discussion.target);
    for (int votes : discussion.votes) Write(out.bytes, votes);
    WritePlayerID(out.bytes, discussion.proposer);
    out << GameCore::DiscussionTypes(discussion.type);
    if (discussion.choices.size() > UINT32_MAX) throw std::length_error("too many discussion choices");
    Write(out.bytes, std::uint32_t(discussion.choices.size()));
    for (int choice : discussion.choices) out << GameCore::DiscussionTypes(choice);
    Write(out.bytes, discussion.passed);
    Write(out.bytes, discussion.applied_turn);
    return out;
}

// Linux XP2 RVA 0x2c49aa0
IStream& operator>>(IStream& in, GameCore::Congress::Discussion& discussion) {
    congress_version(in, 6);
    Read(in.bytes, discussion.target);
    for (int& votes : discussion.votes) Read(in.bytes, votes);
    ReadPlayerID(in.bytes, discussion.proposer);
    GameCore::DiscussionTypes type;
    in >> type;
    discussion.type = int(type);
    discussion.choices.clear();
    std::uint32_t count;
    Read(in.bytes, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        in >> type;
        discussion.choices.push_back(int(type));
    }
    Read(in.bytes, discussion.passed);
    Read(in.bytes, discussion.applied_turn);
    return in;
}

// Linux XP2 RVA 0x2c55a20
OStream& operator<<(OStream& out, const GameCore::Congress::Resolution& resolution) {
    Write(out.bytes, 7);
    for (int votes : resolution.votes) Write(out.bytes, votes);
    const auto& rows = resolution_rows();
    WriteIndexToHash(out.bytes, resolution.type, rows);
    if (resolution.type != -1 && std::uint32_t(resolution.type) >= rows.GetCount())
        throw std::invalid_argument("invalid resolution index");
    Write(out.bytes, resolution.type == -1 ? UINT32_MAX : rows.At(resolution.type)->GetTargetKindHash());
    WritePlayerID(out.bytes, resolution.winner);
    for (int option : resolution.options) Write(out.bytes, option);
    if (resolution.target) out << *resolution.target;
    return out;
}

// Linux XP2 RVA 0x2c55b00
IStream& operator>>(IStream& in, GameCore::Congress::Resolution& resolution) {
    congress_version(in, 7);
    for (int& votes : resolution.votes) Read(in.bytes, votes);
    const auto& rows = resolution_rows();
    resolution.type = ReadHashToIndex(in.bytes, rows);
    std::uint32_t kind;
    Read(in.bytes, kind);
    ReadPlayerID(in.bytes, resolution.winner);
    for (int& option : resolution.options) Read(in.bytes, option);
    resolution.target.reset();
    resolution.definition_kind = resolution.type == -1 ? Simulation::Congress::TargetKind::unspecified
                                                       : rows.At(resolution.type)->kind;
    resolution.InitializeTarget(Simulation::Congress::TargetKind(kind));
    if (resolution.target) in >> *resolution.target;
    return in;
}

// Linux XP2 RVA 0x2c55ac0
OStream& operator<<(OStream& out, const GameCore::Congress::ResolutionTarget& target) {
    Write(out.bytes, 1);
    return target.Write(out);
}

// Linux XP2 RVA 0x2c564f0
IStream& operator>>(IStream& in, GameCore::Congress::ResolutionTarget& target) {
    congress_version(in, 1);
    return target.Read(in);
}

} // namespace Serialization

namespace Simulation::Congress {
namespace {
template<TargetKind Kind>
const auto& target_rows() {
    using namespace GameCore::Definitions;
    if constexpr (Kind == TargetKind::building) return GetBuildingDefinitions();
    if constexpr (Kind == TargetKind::district) return GetDistrictDefinitions();
    if constexpr (Kind == TargetKind::feature) return GetFeatureDefinitions();
    if constexpr (Kind == TargetKind::government) return GetGovernmentDefinitions();
    if constexpr (Kind == TargetKind::governor) return GetGovernorDefinitions();
    if constexpr (Kind == TargetKind::great_person_class) return GetGreatPersonClassDefinitions();
    if constexpr (Kind == TargetKind::great_work_object) return GetGreatWorkObjectTypeDefinitions();
    if constexpr (Kind == TargetKind::minor_civ_bonus) return GetMinorCivBonusDefinitions();
    if constexpr (Kind == TargetKind::policy) return GetPolicyDefinitions();
    if constexpr (Kind == TargetKind::project) return GetProjectDefinitions();
    if constexpr (Kind == TargetKind::religion) return GetReligionDefinitions();
    if constexpr (Kind == TargetKind::resource) return GetResourceDefinitions();
    if constexpr (Kind == TargetKind::unit_operation) return GetUnitOperationDefinitions();
    if constexpr (Kind == TargetKind::promotion_class) return GetUnitPromotionClassDefinitions();
    if constexpr (Kind == TargetKind::yield) return GetYieldDefinitions();

}

// XP2 looks up the final Unit Operation in Units. Its ballot entries
// use UnitOperations. Yield and Great Work Object ballot entries are raw.
template<TargetKind Kind, bool Final, class T>
void write_choice(std::ostream& out, T value) {
    if constexpr (Kind == TargetKind::player ||
                  (!Final && (Kind == TargetKind::yield || Kind == TargetKind::great_work_object)))
        MessageStream::Write(out, int(value));
    else if constexpr (Final && Kind == TargetKind::unit_operation)
        Serialization::WriteIndexToHash(out, std::uint32_t(value), GameCore::Definitions::GetUnitDefinitions());
    else
        Serialization::WriteIndexToHash(out, std::uint32_t(value), target_rows<Kind>());
}

template<TargetKind Kind, bool Final, class T>
T read_choice(std::istream& in) {
    if constexpr (Kind == TargetKind::player ||
                  (!Final && (Kind == TargetKind::yield || Kind == TargetKind::great_work_object))) {
        int value;
        MessageStream::Read(in, value);
        return T(value);
    } else if constexpr (Final && Kind == TargetKind::unit_operation)
        return T(Serialization::ReadHashToIndex(in, GameCore::Definitions::GetUnitDefinitions()));
    else
        return T(Serialization::ReadHashToIndex(in, target_rows<Kind>()));
}

template<TargetKind Kind>
constexpr int target_version = Kind == TargetKind::player || Kind == TargetKind::religion ||
                               Kind == TargetKind::resource ? 2 : 3;
} // namespace

template<class T, TargetKind Kind>
Serialization::OStream& TypedResolutionTarget<T, Kind>::WriteTarget(Serialization::OStream& out) const {
    MessageStream::Write(out.bytes, target_version<Kind>);
    write_choice<Kind, true>(out.bytes, m_finalTarget);
    for (const auto& options : m_possibleTargets) {
        MessageStream::Write(out.bytes, std::uint32_t(options.size()));
        for (T value : options) write_choice<Kind, false>(out.bytes, value);
    }
    for (T value : m_chosenTargets) write_choice<Kind, false>(out.bytes, value);
    return out;
}

template<class T, TargetKind Kind>
Serialization::IStream& TypedResolutionTarget<T, Kind>::ReadTarget(Serialization::IStream& in) {
    int version;
    MessageStream::Read(in.bytes, version);
    if (version != target_version<Kind>) throw std::invalid_argument("unexpected Congress target version");
    m_finalTarget = read_choice<Kind, true, T>(in.bytes);
    for (auto& options : m_possibleTargets) {
        options.clear();
        std::uint32_t count;
        MessageStream::Read(in.bytes, count);
        for (std::uint32_t i = 0; i < count; ++i) options.emplace_back(read_choice<Kind, false, T>(in.bytes));
    }
    for (T& value : m_chosenTargets) value = read_choice<Kind, false, T>(in.bytes);
    return in;
}

template class TypedResolutionTarget<GameCore::BuildingTypes, TargetKind::building>;
template class TypedResolutionTarget<GameCore::DistrictTypes, TargetKind::district>;
template class TypedResolutionTarget<GameCore::FeatureTypes, TargetKind::feature>;
template class TypedResolutionTarget<GameCore::GovernmentTypes, TargetKind::government>;
template class TypedResolutionTarget<GameCore::GovernorTypes, TargetKind::governor>;
template class TypedResolutionTarget<GameCore::GreatPersonClassTypes, TargetKind::great_person_class>;
template class TypedResolutionTarget<GameCore::GreatWorkObjectTypes, TargetKind::great_work_object>;
template class TypedResolutionTarget<GameCore::MinorCivBonusTypes, TargetKind::minor_civ_bonus>;
template class TypedResolutionTarget<GameCore::PlayerTypes, TargetKind::player>;
template class TypedResolutionTarget<GameCore::PolicyTypes, TargetKind::policy>;
template class TypedResolutionTarget<GameCore::ProjectTypes, TargetKind::project>;
template class TypedResolutionTarget<GameCore::ReligionTypes, TargetKind::religion>;
template class TypedResolutionTarget<GameCore::ResourceTypes, TargetKind::resource>;
template class TypedResolutionTarget<GameCore::UnitOperationTypes, TargetKind::unit_operation>;
template class TypedResolutionTarget<GameCore::UnitPromotionClassTypes, TargetKind::promotion_class>;
template class TypedResolutionTarget<GameCore::YieldTypes, TargetKind::yield>;

} // namespace Simulation::Congress
