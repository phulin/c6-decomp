#include "Data/TypedVariantManager.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/Unit/ScriptParameters.hpp"
#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d0c0
bool ExecuteScript::Register(Simulation::UnitOperations::Registry& registry, Lua::Host& host, const Simulation::Initialization::Initializer& game) {
    return registry.Register(Create(host, game));
}

// Linux XP2 RVA 0x2d9d0f0
std::unique_ptr<ExecuteScript> ExecuteScript::Create(Lua::Host& host, const Simulation::Initialization::Initializer& game) {
    return std::make_unique<ExecuteScript>(host, game);
}

// XP2 pending 0x2d9d130
GameCore::UnitOperationTypes ExecuteScript::GetOperationType() {
    /* XP2 assembly
    0x2d9d130: push   r14
    0x2d9d132: push   rbx
    0x2d9d133: push   rax
    0x2d9d134: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9d139: mov    rbx,rax
    0x2d9d13c: mov    rax,QWORD PTR [rbx]
    0x2d9d13f: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9d146: call   1f690c0 <GameCore::Unit::Operations::ExecuteScript::GetOperationHash()@plt>
    0x2d9d14b: mov    rdi,rbx
    0x2d9d14e: mov    esi,eax
    0x2d9d150: mov    rax,r14
    0x2d9d153: add    rsp,0x8
    0x2d9d157: pop    rbx
    0x2d9d158: pop    r14
    0x2d9d15a: jmp    rax
    */
    xp2::unimplemented(0x2d9d130);
}

// Linux XP2 RVA 0x2d9d210
ExecuteScript::ExecuteScript(Lua::Host& host, const Simulation::Initialization::Initializer& game)
    : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), host(host), game(game) {}

// Linux XP2 RVA 0x2d9d240
bool ExecuteScript::CanStart(const GameCore::Unit::Operations::Manager* actor, const Simulation::SkipTurn::Operation&,
                             std::optional<Simulation::PlotCoord>, bool) const {
    if (!actor || !actor->formation) return false;
    if (actor->context.unit_human && actor->unit.activity != Simulation::SkipTurn::awake) return false;
    return actor->unit.CanMove();
}

// Linux XP2 RVA 0x2d9d280
void ExecuteScript::Start(GameCore::Unit::Operations::Manager& actor, const Node& node,
                          Simulation::SkipTurn::StartData& data) const {
    m_iTurnDuration = m_iTurnsActive = -1;
    const auto copy = GetParameters(node.parameters.get())->kParameters;
    const auto it = copy.find(GameCore::Utilities::MakeHash("TurnDuration"));
    if (it != copy.end()) {
        m_iTurnDuration = it->second.AsInt();
        m_iTurnsActive = 0;
    }
    TryScriptCallback(actor, node, "OnStart");
    GameCore::Unit::Operations::BaseHandler::Start(actor, node, data);
}

// Linux XP2 RVA 0x2d9d360
bool ExecuteScript::TryScriptCallback(GameCore::Unit::Operations::Manager& actor, const Node& node,
                                      const char* key) const {
    const auto& parameters = GetParameters(node.parameters.get())->kParameters;
    const auto name = Lua::FunctionName(parameters, GameCore::Utilities::MakeHash(key));
    if (name.empty()) return false;
    auto& scripts = host.GetScriptSystem();
    auto* args = scripts.CreateArgs();
    args->Push(actor.context.owner);
    args->Push(static_cast<int>(actor.context.unit_id));
    args->Push(parameters);
    bool result = false;
    if (scripts.CallHook(name.c_str(), args, result) && game.ObserverCanSeePlayer(actor.context.owner)) {
        actor.Send({static_cast<Simulation::SkipTurn::EventType>(0xb6b48d9c), 0, {}, {},
                    actor.operations.location});
    }
    scripts.DestroyArgs(args);
    return result;
}

// Linux XP2 RVA 0x2d9d4f0
bool ExecuteScript::Update(GameCore::Unit::Operations::Manager& actor, const Node& node,
                           Simulation::SkipTurn::ProcessingData& data) const {
    TryScriptCallback(actor, node, "OnUpdate");
    return GameCore::Unit::Operations::BaseHandler::Update(actor, node, data);
}

// Linux XP2 RVA 0x2d9d530
bool ExecuteScript::CheckComplete(GameCore::Unit::Operations::Manager& actor, const Node& node,
                                  Simulation::SkipTurn::ProcessingData& data) const {
    if (m_iTurnDuration <= 0 || m_iTurnsActive < m_iTurnDuration) {
        data.done = false;
        data.segment_done = true;
    } else {
        data.done = true;
        TryScriptCallback(actor, node, "OnTurnsComplete");
        actor.SetActivityType(Simulation::SkipTurn::awake);
    }
    return false;
}

// Linux XP2 RVA 0x2d9d580
bool ExecuteScript::TurnStartCheck(GameCore::Unit::Operations::Manager*) const {
    if (m_iTurnDuration > 0)
        m_iTurnsActive = static_cast<int>(static_cast<std::uint32_t>(m_iTurnsActive) + 1);
    return false;
}

// Linux XP2 RVA 0x2d9d590
std::shared_ptr<Simulation::SkipTurn::Parameters> ExecuteScript::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// Linux XP2 RVA 0x2d9d630
std::uint32_t ExecuteScript::GetOperationHash() { return 0xa590ba46; }

// Linux XP2 RVA 0x2d9d740
ExecuteScript::~ExecuteScript() = default;

// Linux XP2 RVA 0x2d9d760
ExecuteScript::ClassParameters* ExecuteScript::EditParameters(Simulation::SkipTurn::Parameters* input) const {
    return static_cast<ClassParameters*>(input);
}

// Linux XP2 RVA 0x2d9d770
const ExecuteScript::ClassParameters* ExecuteScript::GetParameters(const Simulation::SkipTurn::Parameters* input) const {
    return static_cast<const ClassParameters*>(input);
}

// Linux XP2 RVA 0x2d9d160
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    Simulation::UnitScript::WriteFields(out, [&](auto& bytes) { WriteStream(bytes); });
    return true;
}

// Linux XP2 RVA 0x2d9d1b0
bool ExecuteScript::ClassParameters::Read(Serialization::IStream& in) {
    Simulation::UnitScript::ReadFields(in, [&](auto& bytes) { ReadStream(bytes); });
    return true;
}

// Linux XP2 RVA 0x2d9d1f0
bool ExecuteScript::ClassParameters::Read(const Lua::Parameters& input) {
    kParameters = input;
    return true;
}

// Linux XP2 RVA 0x2d9d640
ExecuteScript::ClassParameters::ClassParameters() = default;

// Linux XP2 RVA 0x2d9d6f0
// Linux XP2 RVA 0x2d9d720
ExecuteScript::ClassParameters::~ClassParameters() = default;

bool ExecuteScript::ClassParameters::Read(const Simulation::UnitOperations::Arguments& input) {
    Lua::Parameters copy;
    for (const auto& [key, value] : input) copy.SetVariant(key, value);
    return Read(copy);
}

void ExecuteScript::ClassParameters::WriteStream(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 1);
    Simulation::MessageStream::Write(out, modifiers);
    Simulation::UnitScript::WriteMap(out, kParameters);
}

void ExecuteScript::ClassParameters::ReadStream(std::istream& in) {
    int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, modifiers);
    Simulation::UnitScript::ReadMap(in, kParameters);
}

bool ExecuteScript::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
              std::optional<Simulation::PlotCoord> plot, bool preview) const {
    return CanStart(&actor, order, plot, preview);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Lua {

std::string FunctionName(const Parameters& map, std::uint32_t key) {
    const auto& value = map.GetVariant(key);
    const auto* data = value.AsString();
    if (!data) return {};
    return {data, std::find(data, data + value.GetElementCount(), '\0')};
}

} // namespace GameCore::Lua

namespace Simulation::UnitScript {
namespace {
void normalize_strings(GameCore::Lua::Parameters& map) {
    // Property saves preserve the original empty string wire representation.
    // The host's inline32 reader clears the array bit after consuming the word.
    for (auto& [key, value] : map) {
        if (value.entries) normalize_strings(*value.entries);
        if (value.type == 5 && value.flags == 0x20000000) {
            value.flags = 0;
            value.bits = 0;
        }
    }
}

// The message codecs consume exact spans and individual octets, with no read-ahead.
class OutputBuffer final : public std::streambuf {
    Serialization::OStream::Service& service;
public:
    explicit OutputBuffer(Serialization::OStream::Service& output) : service(output) {}
    std::streamsize xsputn(const char* data, std::streamsize size) override {
        service.Write(data, size);
        return size;
    }
    int_type overflow(int_type c) override {
        const char byte = traits_type::to_char_type(c);
        service.Write(&byte, 1);
        return c;
    }
};

class InputBuffer final : public std::streambuf {
    Serialization::IStream& input;
public:
    explicit InputBuffer(Serialization::IStream& source) : input(source) {}
    std::streamsize xsgetn(char* data, std::streamsize size) override {
        if (input.GetSizeLeft() < static_cast<std::size_t>(size)) return 0;
        const Serialization::IStream::ReadRequest request(size, 16);
        input.service->Read(request, data, size);
        input.service->Block();
        return size;
    }
    int_type uflow() override {
        char byte;
        return xsgetn(&byte, 1) ? traits_type::to_int_type(byte) : traits_type::eof();
    }
};
} // namespace

void WriteFields(Serialization::OStream& out, const std::function<void(std::ostream&)>& write) {
    if (!out.service) return write(out.bytes);
    OutputBuffer buffer(*out.service);
    std::ostream stream(&buffer);
    write(stream);
}

void ReadFields(Serialization::IStream& in, const std::function<void(std::istream&)>& read) {
    if (!in.service) return read(in.bytes);
    InputBuffer buffer(in);
    std::istream stream(&buffer);
    read(stream);
}

void WriteMap(std::ostream& out, const GameCore::Lua::Parameters& map) {
    // XP2 requests key names from the source container's manager.
    auto* manager = const_cast<GameCore::Lua::Parameters&>(map).GetManager();
    MessageStream::WriteProperties(out, map, MessageStream::PropertyKeys::names, {
        .find = [manager](std::uint32_t key) {
            if (!manager) return std::string{};
            const auto it = manager->names.find(key);
            return it == manager->names.end() ? std::string{} : it->second;
        }
    });
}

void ReadMap(std::istream& in, GameCore::Lua::Parameters& map) {
    MessageStream::ReadProperties(in, map, {
        .register_key = [manager = map.GetManager()](const char* name) {
            if (manager) manager->RegisterKey(name);
        }
    });
    normalize_strings(map);
}

} // namespace Simulation::UnitScript
