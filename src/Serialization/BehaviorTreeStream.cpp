#include "Simulation/FoundCity/Player.hpp"
#include "Serialization/BehaviorTreeStream.hpp"

#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/PlayerID.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

#include <bit>

namespace Serialization {
namespace {
namespace trees = GameCore::AI::BehaviorTree;
using GameCore::Context::Globals;
using GameCore::AI::GameModifierAnalysis;
using GameCore::Player::ComponentID;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

void version(std::istream& in, int expected) {
    int saved;
    Read(in, saved);
    if (saved != expected) throw std::invalid_argument("unsupported XP2 behavior tree record");
}

template<class Trigger>
void triggerDefinitions(Trigger& t, auto field) {
    using namespace GameCore::Definitions;
    if (!Globals::GetContext() || !Globals::GetDefinitions())
        throw std::invalid_argument("missing XP2 trigger definitions");
    field(t.Belief, GetBeliefDefinitions());
    field(t.Building, GetBuildingDefinitions());
    field(t.Civic, GetCivicDefinitions());
    field(t.District, GetDistrictDefinitions());
    field(t.Feature, GetFeatureDefinitions());
    field(t.Handicap, GetDifficultyDefinitions());
    field(t.Improvement, GetImprovementDefinitions());
    field(t.MinorCivType, GetMinorCivBonusDefinitions());
    field(t.Technology, GetTechnologyDefinitions());
    field(t.Unit1, GetUnitDefinitions());
    field(t.Unit2, GetUnitDefinitions());
    field(t.Yield, GetYieldDefinitions());
    field(t.Resource, GetResourceDefinitions());
    field(t.GreatWorkObject, GetGreatWorkObjectTypeDefinitions());
    field(t.Policy, GetPolicyDefinitions());
    field(t.Governor, GetGovernorDefinitions());
    field(t.Government, GetGovernmentDefinitions());
    field(t.GovernmentSlot, GetGovernmentSlotDefinitions());
    field(t.Project, GetProjectDefinitions());
    field(t.GreatPersonClass, GetGreatPersonClassDefinitions());
    field(t.UnitOperation, GetUnitOperationDefinitions());
    field(t.UnitPromotionClass, GetUnitPromotionClassDefinitions());
}
} // namespace

// Linux XP2 RVA 0x20e3660
OStream& operator<<(OStream& stream, const GameModifierAnalysis& t) {
    auto& out = stream.bytes;
    Write(out, 17);
    triggerDefinitions(t, [&](auto value, const auto& rows) { WriteIndexToHash(out, unsigned(value), rows); });
    Write(out, t.Opponent);
    Write(out, t.Religion);
    Write(out, t.Count);
    Write(out, t.CityId);
    Write(out, t.StartTurn);
    Write(out, t.TimeHorizon);
    Write(out, std::bit_cast<unsigned>(t.DiscountRate));
    Write(out, t.ExpectedBonusValue);
    Write(out, t.ExpectedTurnsToMeet);
    Write(out, t.AnalysisDepth);
    if (t.UnitList.size() > UINT32_MAX) throw std::length_error("oversized trigger unit list");
    Write(out, unsigned(t.UnitList.size()));
    for (auto id : t.UnitList) Write(out, id);
    Write(out, t.BestImprovement);
    Write(out, t.CollectionIndex.FoundItem);
    Write(out, t.CollectionIndex.IteratorIndex);
    Write(out, t.City != nullptr);
    if (t.City) Write(out, t.City->GetComponentID());
    Write(out, t.DistrictInstance != nullptr);
    if (t.DistrictInstance) {
        const auto* map = Globals::GetMap();
        if (!map) throw std::invalid_argument("missing district trigger map");
        Write(out, t.DistrictInstance->GetComponentID(map->GetImprovementBuilder().yields));
    }
    Write(out, t.Player != nullptr);
    if (t.Player) Simulation::Initialization::WritePlayerID(out, t.Player->GetID());
    Write(out, t.Plot != nullptr);
    if (t.Plot) Write(out, t.Plot->plot.index);
    Write(out, t.Unit != nullptr);
    if (t.Unit) Write(out, Simulation::UnitLifetime::GetComponentID(*t.Unit));
    return stream;
}

// Linux XP2 RVA 0x20e3a50
IStream& operator>>(IStream& stream, GameModifierAnalysis& t) {
    auto& in = stream.bytes;
    version(in, 17);
    triggerDefinitions(t, [&]<class T>(T& value, const auto& rows) { value = T(ReadHashToIndex(in, rows)); });
    Read(in, t.Opponent);
    Read(in, t.Religion);
    Read(in, t.Count);
    Read(in, t.CityId);
    Read(in, t.StartTurn);
    Read(in, t.TimeHorizon);
    unsigned bits;
    Read(in, bits);
    t.DiscountRate = std::bit_cast<float>(bits);
    Read(in, t.ExpectedBonusValue);
    Read(in, t.ExpectedTurnsToMeet);
    Read(in, t.AnalysisDepth);
    Read(in, bits);
    t.UnitList.clear();
    for (unsigned i = 0; i < bits; ++i) Read(in, t.UnitList.emplace_back());
    Read(in, t.BestImprovement);
    Read(in, t.CollectionIndex.FoundItem);
    Read(in, t.CollectionIndex.IteratorIndex);

    ComponentID key;
    bool present;
    t.City = nullptr;
    Read(in, present);
    if (present) {
        Read(in, key);
        if (unsigned(key.GetOwner()) < 64) {
            const auto& owner = Globals::GetPlayer(key.GetOwner());
            if (const auto* cities = owner.GetCities(); owner.IsInitialized() && cities) {
                const auto& list = cities->GetList();
                auto city = list.find(key.GetID());
                if (city != list.end() && city->second.GetComponentID() == key) t.City = &city->second;
            }
        }
    }
    t.DistrictInstance = nullptr;
    Read(in, present);
    if (present) {
        Read(in, key);
        if (key.GetType() == ComponentID::DISTRICT && unsigned(key.GetOwner()) < 64) {
            if (const auto* districts = Globals::GetPlayer(key.GetOwner()).GetDistricts()) {
                auto row = districts->districts.find(key.GetID());
                if (row != districts->districts.end() && row->first == key.GetID() && row->second)
                    t.DistrictInstance = row->second->native;
            }
        }
    }
    t.Player = nullptr;
    Read(in, present);
    if (present) {
        int id;
        Simulation::Initialization::ReadPlayerID(in, id);
        if (unsigned(id) >= 64) throw std::invalid_argument("invalid XP2 trigger player");
        t.Player = &Globals::GetPlayer(GameCore::PlayerTypes{id});
    }
    t.Plot = nullptr;
    Read(in, present);
    if (present) {
        int index;
        Read(in, index);
        const auto* map = Globals::GetMap();
        if (!map) throw std::invalid_argument("missing XP2 trigger map");
        t.Plot = map->BorrowPlot(index);
    }
    t.Unit = nullptr;
    Read(in, present);
    if (present) {
        Read(in, key);
        if (unsigned(key.GetOwner()) < 64) {
            if (auto* units = Globals::GetPlayer(key.GetOwner()).EditUnits()) {
                const auto* unit = units->FindByID(key.GetID());
                if (unit && Simulation::UnitLifetime::GetComponentID(*unit) == key) t.Unit = unit;
            }
        }
    }
    return stream;
}

// Linux XP2 RVA 0x26e9e90
OStream& operator<<(OStream& stream, const trees::ACTION_STATE& state) {
    Write(stream.bytes, state);
    return stream;
}

// Linux XP2 RVA 0x26e9ea0
IStream& operator>>(IStream& stream, trees::ACTION_STATE& state) {
    Read(stream.bytes, state);
    return stream;
}

// Linux XP2 RVA 0x26e9eb0
OStream& operator<<(OStream& stream, const trees::DecisionState& state) {
    Write(stream.bytes, 1);
    Write(stream.bytes, state.FirstChild);
    Write(stream.bytes, state.Jump);
    Write(stream.bytes, state.LastChild);
    Write(stream.bytes, state.Parent);
    Write(stream.bytes, state.StartAt);
    return stream;
}

// Linux XP2 RVA 0x26e9f20
IStream& operator>>(IStream& stream, trees::DecisionState& state) {
    version(stream.bytes, 1);
    Read(stream.bytes, state.FirstChild);
    Read(stream.bytes, state.Jump);
    Read(stream.bytes, state.LastChild);
    Read(stream.bytes, state.Parent);
    Read(stream.bytes, state.StartAt);
    return stream;
}

// Linux XP2 RVA 0x26e9f80
OStream& operator<<(OStream& stream, const trees::NodeDefinition& node) {
    Write(stream.bytes, 3);
    Write(stream.bytes, node.NodeShape);
    const auto index = trees::Factory::Get().definitionIndex(node.NodeType);
    WriteIndexToHash(stream.bytes, unsigned(index), GameCore::Definitions::GetNodeDefinitionDefinitions());
    node.Data.WriteNodeData(stream, node.NodeType);
    Write(stream.bytes, node.NumSharedData);
    return stream;
}

// Linux XP2 RVA 0x26eaf70
IStream& operator>>(IStream& stream, trees::NodeDefinition& node) {
    version(stream.bytes, 3);
    trees::NodeDefinition loaded;
    Read(stream.bytes, loaded.NodeShape);
    const auto index = ReadHashToIndex(stream.bytes, GameCore::Definitions::GetNodeDefinitionDefinitions());
    loaded.NodeType = trees::Factory::Get().nodeType(index);
    loaded.Data.ReadNodeData(stream, loaded.NodeType);
    Read(stream.bytes, loaded.NumSharedData);
    loaded.validateSharedTypes();
    node = std::move(loaded);
    return stream;
}

// Linux XP2 RVA 0x26b38b0
OStream& operator<<(OStream& stream, const trees::BehaviorTree& tree) {
    tree.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26b3a40
IStream& operator>>(IStream& stream, trees::BehaviorTree& tree) {
    tree.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x26e4040
OStream& operator<<(OStream& stream, const trees::Manager& manager) {
    manager.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x26e40c0
IStream& operator>>(IStream& stream, trees::Manager& manager) {
    manager.Read(stream);
    return stream;
}

} // namespace Serialization
