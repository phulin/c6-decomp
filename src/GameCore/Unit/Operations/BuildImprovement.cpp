#include "GameCore/Unit/Operations/BuildImprovement.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "Serialization/MapResources.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Unit::Operations {
namespace ops = Simulation::SkipTurn;
namespace wire = Simulation::MessageStream;
using Simulation::Builder::Id;
using Simulation::Builder::Hash;

// Linux XP2 RVA 0x2d970e0
bool BuildImprovement::Register(Simulation::UnitOperations::Registry& registry, World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d97110
std::unique_ptr<BuildImprovement> BuildImprovement::Create(World& world) {
    return std::make_unique<BuildImprovement>(world);
}

// Linux XP2 RVA 0x2d97150
Id BuildImprovement::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(Hash(GetOperationHash()));
}

// Linux XP2 RVA 0x2d972c0
BuildImprovement::BuildImprovement(World& world) : GameCore::Unit::Operations::BaseHandler(Hash(GetOperationHash())), world(world) {}

// Linux XP2 RVA 0x2d98520
Id BuildImprovement::GetRequestImprovementType(const ops::Request& request) {
    return request.parameters ? request.parameters->improvement : -1;
}

// Linux XP2 RVA 0x2d98540
void BuildImprovement::SetAsRequestImprovementType(ops::Request* request, Id type) const {
    if (!request) return;
    if (!request->parameters) request->parameters = MakeParameters();
    request->parameters->improvement = type;
}

// Linux XP2 RVA 0x2d98690
std::shared_ptr<ops::Parameters> BuildImprovement::MakeParameters() const {
    return std::make_shared<ClassParameters>(world);
}

// Linux XP2 RVA 0x2d98940
BuildImprovement::ClassParameters* BuildImprovement::EditParameters(ops::Parameters* parameters) {
    return static_cast<ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x2d98950
const BuildImprovement::ClassParameters* BuildImprovement::GetParameters(const ops::Parameters* parameters) {
    return static_cast<const ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x2d97180
void BuildImprovement::ClassParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Id{1});
    wire::Write(out, modifiers);
    Simulation::WriteImprovement(out, definitions, improvement);
}

// Linux XP2 RVA 0x2d971c0
void BuildImprovement::ClassParameters::ReadStream(std::istream& in) {
    Id version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    improvement = Simulation::ReadImprovement(in, definitions);
}

// Linux XP2 RVA 0x2d97200
bool BuildImprovement::ClassParameters::Read(const Simulation::UnitOperations::Arguments& args) {
    const auto it = args.find(Simulation::UnitOperations::Key::improvement);
    improvement = it == args.end() ? -1 : definitions.GetIndex(it->second);
    return true;
}

// Linux XP2 RVA 0x2d97240
bool BuildImprovement::ClassParameters::Write(::Data::TypedVariantMap& values) const {
    values.SetVariant(Simulation::UnitOperations::Key::improvement, Hash(improvement));
    return true;
}

// Linux XP2 RVA 0x2d98870
BuildImprovement::ClassParameters::ClassParameters(const World& world) : definitions{world} {
    improvement = 0;
}

// Linux XP2 RVA 0x2d98900
BuildImprovement::ClassParameters::~ClassParameters() = default;

// Linux XP2 RVA 0x2d98720
GameCore::Unit::Operations::Types::TypeHash BuildImprovement::GetOperationHash() {
    return Types::TypeHash::BUILD_IMPROVEMENT;
}

// Linux XP2 RVA 0x2d98920
BuildImprovement::~BuildImprovement() = default;

// Linux XP2 RVA 0x2d97260
std::string BuildImprovement::ClassParameters::toString() const {
    const auto& rows = definitions.world.definitions;
    const Id index = definitions.GetIndex(improvement);
    const char* name = Hash(index) < rows.size() ? rows[index].GetTypeName() : "";
    return "improvement type: " + std::to_string(improvement) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

} // namespace GameCore::Unit::Operations
