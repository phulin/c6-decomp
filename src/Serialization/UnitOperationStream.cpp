#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/MapResources.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include <stdexcept>
#include <type_traits>

namespace Simulation::SkipTurn {
namespace wire = MessageStream;

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28970
UnitOperation::UnitOperation() : BaseMessage(type, GetInstanceName()) {}

// Linux XP2 RVA 0x2d28cc0
const char* UnitOperation::GetInstanceName() { return "UnitOperation"; }

// Linux XP2 RVA 0x2d28d90
BaseMessage* UnitOperation::CreateMessage() { return new UnitOperation(); }

} // namespace GameCore::Messages

namespace Simulation::SkipTurn {

void Parameters::WriteStream(std::ostream&) const {
    throw std::invalid_argument("unsupported unit operation parameters");
}

void Parameters::ReadStream(std::istream&) {
    throw std::invalid_argument("unsupported unit operation parameters");
}

namespace {
// The saved node uses ordinary enum operators. Requests use EnumToStream.
// Linux XP2 RVA 0x2d4fed0
void WriteSavedDirective(std::ostream& out, std::int32_t value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d4ff00
std::int32_t ReadSavedDirective(std::istream& in) {
    std::int32_t value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2d4fdb0
void WriteActivity(std::ostream& out, std::uint32_t value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d4fde0
std::uint32_t ReadActivity(std::istream& in) {
    std::uint32_t value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2d4fe10
void WriteAutomation(std::ostream& out, std::int32_t value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d4fe40
std::int32_t ReadAutomation(std::istream& in) {
    std::int32_t value;
    wire::Read(in, value);
    return value;
}

} // namespace

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d965a0
bool BaseHandler::Write(std::ostream& out, const Node& node) const {
    Simulation::MessageStream::Write(out, std::int32_t{2});
    Simulation::SkipTurn::WriteSavedDirective(out, node.directive);
    Simulation::MessageStream::Write(out, node.flags);
    Simulation::MessageStream::Write(out, node.push_turn);
    Simulation::SkipTurn::WriteActivity(out, node.previous_activity);
    Simulation::SkipTurn::WriteAutomation(out, node.previous_automation);
    if (node.parameters) node.parameters->WriteStream(out);
    else Simulation::MessageStream::Write(out, std::int32_t{0});
    return true;
}

// Linux XP2 RVA 0x2d96630
bool BaseHandler::Read(std::istream& in, Node& node) const {
    std::int32_t version;
    Simulation::MessageStream::Read(in, version);
    node.directive = Simulation::SkipTurn::ReadSavedDirective(in);
    Simulation::MessageStream::Read(in, node.flags);
    Simulation::MessageStream::Read(in, node.push_turn);
    node.previous_activity = version >= 2 ? Simulation::SkipTurn::ReadActivity(in) : UINT32_MAX;
    node.previous_automation = version >= 2 ? Simulation::SkipTurn::ReadAutomation(in) : -1;
    node.parameters = MakeParameters();
    if (node.parameters) node.parameters->ReadStream(in);
    else {
        std::int32_t unused;
        Simulation::MessageStream::Read(in, unused);
    }
    return true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::UnitOperations {
namespace wire = MessageStream;

// Linux XP2 RVA 0x2d28c40
void Codec::WriteType(std::ostream& out, Id value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d28c80
Id Codec::ReadType(std::istream& in) {
    Id value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2d28c60
void Codec::WriteDirective(std::ostream& out, Id value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d28ca0
Id Codec::ReadDirective(std::istream& in) {
    Id value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2d28cd0
void Codec::WriteMode(std::ostream& out, ops::InsertMode value) {
    wire::Write(out, value);
}

// Linux XP2 RVA 0x2d28cf0
ops::InsertMode Codec::ReadMode(std::istream& in) {
    ops::InsertMode value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2d28880
void Codec::WriteRequest(std::ostream& out, const ops::Request& order) {
    WriteType(out, order.runtime_id);
    WriteDirective(out, order.directive);
    wire::Write(out, order.flags);
    if (order.parameters) order.parameters->WriteStream(out);
}

// Linux XP2 RVA 0x2d288d0
void Codec::ReadRequest(std::istream& in, ops::Request& order) const {
    order.runtime_id = ReadType(in);
    order.directive = ReadDirective(in);
    wire::Read(in, order.flags);
    order.parameters = registry.MakeParameters(order.runtime_id);
    if (order.parameters) order.parameters->ReadStream(in);
}

// Linux XP2 RVA 0x2d28ab0
void Codec::PutInBufferBody(std::ostream& out, const GameCore::Messages::UnitOperation& message) const {
    wire::Write(out, GameCore::Player::ComponentID{GameCore::PlayerTypes(message.owner), message.unit, GameCore::Player::ComponentID::Type(message.component_type)});
    WriteRequest(out, message.request);
    WriteMode(out, message.mode);
}

// Linux XP2 RVA 0x2d28af0
void Codec::SetFromBufferBody(std::istream& in, GameCore::Messages::UnitOperation& message) const {
    GameCore::Player::ComponentID component;
    wire::Read(in, component);
    message.owner = int(component.GetOwner());
    message.component_type = component.GetType();
    message.unit = component.GetID();
    ReadRequest(in, message.request);
    message.mode = ReadMode(in);
}

// Linux XP2 RVA 0x2da66b0
void Codec::WriteQueue(std::ostream& out, const std::vector<GameCore::Unit::Operations::Node>& queue) const {
    wire::Write(out, Id{1});
    wire::Write(out, Hash(queue.size()));
    for (const auto& node : queue) {
        const auto* handler = registry.GetHandler(node.runtime_id);
        if (!handler) continue;
        wire::Write(out, handler->GetHash());
        handler->Write(out, node);
    }
}

// Linux XP2 RVA 0x2da6780
void Codec::ReadQueue(std::istream& in, std::vector<GameCore::Unit::Operations::Node>& queue) const {
    Id version;
    Hash count;
    wire::Read(in, version);
    wire::Read(in, count);
    for (Hash i = 0; i < count; ++i) {
        Hash hash;
        wire::Read(in, hash);
        const auto* handler = registry.GetHandlerFromHash(hash);
        if (!handler) continue;
        GameCore::Unit::Operations::Node next;
        next.runtime_id = registry.GetHandlerIDFromHash(hash);
        if (handler->Read(in, next)) queue.push_back(std::move(next));
    }
}

}

namespace GameCore::SharedParameters {

void SingleLocation::WriteStream(std::ostream& out) const {
    Simulation::UnitCommands::Codec::WriteLocation(out, target, modifiers);
}

void SingleLocation::ReadStream(std::istream& in) {
    Simulation::UnitCommands::Codec::ReadLocation(in, target, modifiers);
}

} // namespace GameCore::SharedParameters

namespace Simulation {
namespace {
namespace wire = MessageStream;
using Index = std::int32_t;
using Key = std::uint32_t;

template<class Table, class Rows>
Key definition_hash(const Table& table, const Rows& rows, Index value) {
    if (Key(value) < rows.size()) {
        if constexpr (std::is_pointer_v<typename Rows::value_type>) return rows[value]->GetTypeHash();
        else return rows[value].hash;
    }
    return table.GetTypeIndex(Key(value)) == -1 ? UINT32_MAX : Key(value);
}

} // namespace

// Linux XP2 RVA 0x2d4ee10
void WriteImprovement(std::ostream& out, const UnitOperations::Improvements& table, Index index) {
    wire::Write(out, definition_hash(table, table.world.yields.defs.improvements, index));
}

// Linux XP2 RVA 0x2d4ee40
Index ReadImprovement(std::istream& in, const UnitOperations::Improvements& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2d4f5e0
void WriteRoute(std::ostream& out, const GameCore::Map::Route::Builder& table, Index index) {
    wire::Write(out, definition_hash(table, table.definitions, index));
}

// Linux XP2 RVA 0x2d4f610
Index ReadRoute(std::istream& in, const GameCore::Map::Route::Builder& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2d4ee80
void WriteResource(std::ostream& out, const TradeOperations::Resources& table, Index index) {
    wire::Write(out, definition_hash(table, table.definitions.resources, index));
}

// Linux XP2 RVA 0x2d4eeb0
Index ReadResource(std::istream& in, const TradeOperations::Resources& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2dc20c0
void UnitOperations::BuildParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2dc2100
void UnitOperations::BuildParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2da5280
void UnitOperations::PillageParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2da52c0
void UnitOperations::PillageParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2daa160
void UnitOperations::RepairParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2daa1a0
void UnitOperations::RepairParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2dc3b50
void Builder::AdjacentParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
    wire::Write(out, target);
}

// Linux XP2 RVA 0x2dc3ba0
void Builder::AdjacentParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
    wire::Read(in, target);
}

// Linux XP2 RVA 0x2d98d30
void Builder::RouteParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteRoute(out, routes, route);
}

// Linux XP2 RVA 0x2d98d70
void Builder::RouteParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    route = ReadRoute(in, routes);
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da04c0
void MakeTradeRoute::ClassParameters::WriteStream(std::ostream& out) const {
    Simulation::MessageStream::Write(out, Simulation::Index{1});
    Simulation::MessageStream::Write(out, modifiers);
    Simulation::MessageStream::Write(out, target);
    Simulation::MessageStream::Write(out, origin);
    Simulation::WriteResource(out, resources, attached);
}

// Linux XP2 RVA 0x2da0520
void MakeTradeRoute::ClassParameters::ReadStream(std::istream& in) {
    Simulation::Index version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, modifiers);
    Simulation::MessageStream::Read(in, target);
    Simulation::MessageStream::Read(in, origin);
    attached = Simulation::ReadResource(in, resources);
}

} // namespace GameCore::Unit::Operations
