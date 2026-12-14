#include "c6/unit_operations/unit_operations.hpp"

#include "c6/builder/builder_operations.hpp"
#include "c6/message_stream/message_stream.hpp"
#include "c6/builder/resource_stream.hpp"
#include "c6/trade_operations/trade_operations.hpp"
#include "c6/unit_commands/unit_commands.hpp"

#include <stdexcept>

namespace c6::skip_turn {
namespace wire = message_stream;

// Linux XP2 RVA 0x2d28970
UnitOperation::UnitOperation() : type(0x8c0f3f36), name(GetInstanceName()) {}

// Linux XP2 RVA 0x2d28cc0
std::string_view UnitOperation::GetInstanceName() { return "UnitOperation"; }

// Linux XP2 RVA 0x2d28d90
std::unique_ptr<UnitOperation> UnitOperation::CreateMessage() {
    return std::make_unique<UnitOperation>();
}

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

// Linux XP2 RVA 0x2d965a0
bool BaseHandler::Write(std::ostream& out, const Node& node) const {
    wire::Write(out, std::int32_t{2});
    WriteSavedDirective(out, node.directive);
    wire::Write(out, node.flags);
    wire::Write(out, node.push_turn);
    WriteActivity(out, node.previous_activity);
    WriteAutomation(out, node.previous_automation);
    if (node.parameters) node.parameters->WriteStream(out);
    else wire::Write(out, std::int32_t{0});
    return true;
}

// Linux XP2 RVA 0x2d96630
bool BaseHandler::Read(std::istream& in, Node& node) const {
    std::int32_t version;
    wire::Read(in, version);
    node.directive = ReadSavedDirective(in);
    wire::Read(in, node.flags);
    wire::Read(in, node.push_turn);
    node.previous_activity = version >= 2 ? ReadActivity(in) : UINT32_MAX;
    node.previous_automation = version >= 2 ? ReadAutomation(in) : -1;
    node.parameters = MakeParameters();
    if (node.parameters) node.parameters->ReadStream(in);
    else {
        std::int32_t unused;
        wire::Read(in, unused);
    }
    return true;
}
} // namespace c6::skip_turn

namespace c6::unit_operations {
namespace wire = message_stream;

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
void Codec::PutInBufferBody(std::ostream& out, const ops::UnitOperation& message) const {
    wire::Write(out, NotificationTarget{static_cast<std::int16_t>(message.owner),
                                        message.component_type, message.unit});
    WriteRequest(out, message.request);
    WriteMode(out, message.mode);
}

// Linux XP2 RVA 0x2d28af0
void Codec::SetFromBufferBody(std::istream& in, ops::UnitOperation& message) const {
    NotificationTarget component;
    wire::Read(in, component);
    message.owner = component.owner;
    message.component_type = component.type;
    message.unit = component.id;
    ReadRequest(in, message.request);
    message.mode = ReadMode(in);
}

// Linux XP2 RVA 0x2da66b0
void Codec::WriteQueue(std::ostream& out, const std::vector<ops::Node>& queue) const {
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
void Codec::ReadQueue(std::istream& in, std::vector<ops::Node>& queue) const {
    Id version;
    Hash count;
    wire::Read(in, version);
    wire::Read(in, count);
    for (Hash i = 0; i < count; ++i) {
        Hash hash;
        wire::Read(in, hash);
        const auto* handler = registry.GetHandlerFromHash(hash);
        if (!handler) continue;
        ops::Node next;
        next.runtime_id = registry.GetHandlerIDFromHash(hash);
        if (handler->Read(in, next)) queue.push_back(std::move(next));
    }
}

void SingleLocation::WriteStream(std::ostream& out) const {
    unit_commands::Codec::WriteLocation(out, target, modifiers);
}

void SingleLocation::ReadStream(std::istream& in) {
    unit_commands::Codec::ReadLocation(in, target, modifiers);
}
} // namespace c6::unit_operations

namespace c6 {
namespace {
namespace wire = message_stream;
using Index = std::int32_t;
using Key = std::uint32_t;

template<class Table, class Rows>
Key definition_hash(const Table& table, const Rows& rows, Index value) {
    if (Key(value) < rows.size()) return rows[value].hash;
    return table.GetTypeIndex(Key(value)) == -1 ? UINT32_MAX : Key(value);
}

} // namespace

// Linux XP2 RVA 0x2d4ee10
void WriteImprovement(std::ostream& out, const unit_operations::Improvements& table, Index index) {
    wire::Write(out, definition_hash(table, table.world.yields.defs.improvements, index));
}

// Linux XP2 RVA 0x2d4ee40
Index ReadImprovement(std::istream& in, const unit_operations::Improvements& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2d4f5e0
void WriteRoute(std::ostream& out, const builder::Routes& table, Index index) {
    wire::Write(out, definition_hash(table, table.definitions, index));
}

// Linux XP2 RVA 0x2d4f610
Index ReadRoute(std::istream& in, const builder::Routes& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2d4ee80
void WriteResource(std::ostream& out, const trade_operations::Resources& table, Index index) {
    wire::Write(out, definition_hash(table, table.definitions.resources, index));
}

// Linux XP2 RVA 0x2d4eeb0
Index ReadResource(std::istream& in, const trade_operations::Resources& table) {
    Key hash;
    wire::Read(in, hash);
    return table.GetTypeIndex(hash);
}

// Linux XP2 RVA 0x2dc20c0
void unit_operations::BuildParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2dc2100
void unit_operations::BuildParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2da5280
void unit_operations::PillageParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2da52c0
void unit_operations::PillageParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2daa160
void unit_operations::RepairParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2daa1a0
void unit_operations::RepairParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2dc3b50
void builder::AdjacentParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteImprovement(out, definitions, improvement);
    wire::Write(out, target);
}

// Linux XP2 RVA 0x2dc3ba0
void builder::AdjacentParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = ReadImprovement(in, definitions);
    wire::Read(in, target);
}

// Linux XP2 RVA 0x2d98d30
void builder::RouteParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    WriteRoute(out, routes, route);
}

// Linux XP2 RVA 0x2d98d70
void builder::RouteParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    route = ReadRoute(in, routes);
}

// Linux XP2 RVA 0x2da04c0
void trade_operations::MakeTradeRoute::ClassParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Index{1});
    wire::Write(out, modifiers);
    wire::Write(out, target);
    wire::Write(out, origin);
    WriteResource(out, resources, attached);
}

// Linux XP2 RVA 0x2da0520
void trade_operations::MakeTradeRoute::ClassParameters::ReadStream(std::istream& in) {
    Index version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    wire::Read(in, target);
    wire::Read(in, origin);
    attached = ReadResource(in, resources);
}
} // namespace c6
