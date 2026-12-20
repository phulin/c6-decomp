#include "GameCore/Unit/ScriptParameters.hpp"
#include "GameCore/Unit/Commands/ExecuteScript.hpp"

#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Unit::Commands {

// XP2 pending 0x2702e90
ExecuteScript::ClassParameters * ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    /* XP2 assembly
    0x2702e90: mov    rax,QWORD PTR [rdi]
    0x2702e93: ret
    */
    xp2::unimplemented(0x2702e90);
}

// Linux XP2 RVA 0x2d80610
void ExecuteScript::Register(Manager& manager, Lua::Host& host) {
    manager.Register(Create(host));
}

// Linux XP2 RVA 0x2d80690
std::unique_ptr<ExecuteScript> ExecuteScript::Create(Lua::Host& host) {
    return std::make_unique<ExecuteScript>(host);
}

// Linux XP2 RVA 0x2d80810
ExecuteScript::ExecuteScript(Lua::Host& host) : GameCore::Unit::Commands::BaseHandler(0x4d75cf01), host(host) {}

// Linux XP2 RVA 0x2d80830
bool ExecuteScript::CanStart(const Simulation::UnitCommands::Actor* actor, const Command&, bool,
                             Simulation::UnitCommands::Values*) {
    return actor && actor->operations.formation;
}

// Linux XP2 RVA 0x2d80850
void ExecuteScript::Start(Simulation::UnitCommands::Actor* actor, const Command& command) {
    if (!actor) return;
    const auto name = static_cast<const ClassParameters&>(*command.parameters).sFunctionName;
    if (name.empty()) return;
    auto& scripts = host.GetScriptSystem();
    auto* args = scripts.CreateArgs();
    args->Push(actor->unit.owner);
    args->Push(static_cast<int>(actor->unit.id));
    args->Push(static_cast<const ClassParameters&>(*command.parameters).kParameters);
    bool result = false;
    if (Lua::Utility::CallHook(host, scripts, name.c_str(), args, result)) {
        const auto& values = static_cast<const ClassParameters&>(*command.parameters).kParameters.values;
        const auto it = values.find(0x4e0f1ae7);
        const auto number = it == values.end() ? 0 : Simulation::Messages::GetNumberOrHash(&it->second);
        actor->operations.Send({Simulation::UnitCommands::command_started, GetHash(), result,
                                static_cast<int>(number)});
    }
    scripts.DestroyArgs(args);
}

// XP2 pending 0x2d809c0
bool ExecuteScript::MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d809c0: push   rbx
    0x2d809c1: mov    rbx,rsi
    0x2d809c4: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d809c9: mov    rcx,QWORD PTR [rax]
    0x2d809cc: mov    esi,0x4d75cf01
    0x2d809d1: mov    rdi,rax
    0x2d809d4: call   QWORD PTR [rcx+0x90]
    0x2d809da: mov    DWORD PTR [rbx],eax
    0x2d809dc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d809e1: mov    rcx,QWORD PTR [rax]
    0x2d809e4: mov    rdi,rax
    0x2d809e7: mov    rsi,rbx
    0x2d809ea: call   QWORD PTR [rcx+0xa0]
    0x2d809f0: mov    al,0x1
    0x2d809f2: pop    rbx
    0x2d809f3: ret
    */
    xp2::unimplemented(0x2d809c0);
}

// XP2 pending 0x2d80a00
bool ExecuteScript::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d80a00: push   rbx
    0x2d80a01: mov    rbx,rdx
    0x2d80a04: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80a09: mov    rcx,QWORD PTR [rax]
    0x2d80a0c: mov    esi,0x4d75cf01
    0x2d80a11: mov    rdi,rax
    0x2d80a14: call   QWORD PTR [rcx+0x90]
    0x2d80a1a: mov    DWORD PTR [rbx],eax
    0x2d80a1c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80a21: mov    rcx,QWORD PTR [rax]
    0x2d80a24: mov    rdi,rax
    0x2d80a27: mov    rsi,rbx
    0x2d80a2a: call   QWORD PTR [rcx+0xa0]
    0x2d80a30: mov    al,0x1
    0x2d80a32: pop    rbx
    0x2d80a33: ret
    */
    xp2::unimplemented(0x2d80a00);
}

// Linux XP2 RVA 0x2d80a40
std::shared_ptr<Simulation::UnitCommands::Parameters> ExecuteScript::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// XP2 pending 0x2d80ae0
GameCore::UnitCommandTypes ExecuteScript::GetCommandType() {
    /* XP2 assembly
    0x2d80ae0: push   rax
    0x2d80ae1: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d80ae6: mov    rcx,QWORD PTR [rax]
    0x2d80ae9: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d80af0: mov    esi,0x4d75cf01
    0x2d80af5: mov    rdi,rax
    0x2d80af8: pop    rax
    0x2d80af9: jmp    rcx
    */
    xp2::unimplemented(0x2d80ae0);
}

// Linux XP2 RVA 0x2d80c20
ExecuteScript::~ExecuteScript() = default;

// Linux XP2 RVA 0x2d806d0
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    /* XP2 assembly
    0x2d806d0: push   r14
    0x2d806d2: push   rbx
    0x2d806d3: push   rax
    0x2d806d4: mov    r14,rsi
    0x2d806d7: mov    rbx,rdi
    0x2d806da: lea    rsi,[rip+0x21152f]        # 2f91c10 <GameCore::Unit::Commands::CurrentVersion>
    0x2d806e1: mov    rdi,r14
    0x2d806e4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d806e9: lea    rsi,[rbx+0x8]
    0x2d806ed: mov    rdi,r14
    0x2d806f0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d806f5: lea    rsi,[rbx+0x10]
    0x2d806f9: mov    rdi,r14
    0x2d806fc: call   1ed3100 <Serialization::OStream& Serialization::operator<< <Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::OStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2d80701: add    rbx,0x18
    0x2d80705: mov    edx,0x1
    0x2d8070a: mov    rdi,rbx
    0x2d8070d: mov    rsi,r14
    0x2d80710: call   1eeaae0 <Data::TypedVariantMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d80715: mov    al,0x1
    0x2d80717: add    rsp,0x8
    0x2d8071b: pop    rbx
    0x2d8071c: pop    r14
    0x2d8071e: ret
    */
    WriteFields(out.bytes);
    return true;
}

// Linux XP2 RVA 0x2d80720
bool ExecuteScript::ClassParameters::Read(Serialization::IStream& in) {
    /* XP2 assembly
    0x2d80720: push   r14
    0x2d80722: push   rbx
    0x2d80723: push   rax
    0x2d80724: mov    r14,rsi
    0x2d80727: mov    rbx,rdi
    0x2d8072a: lea    rsi,[rsp+0x4]
    0x2d8072f: mov    rdi,r14
    0x2d80732: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d80737: lea    rsi,[rbx+0x8]
    0x2d8073b: mov    rdi,r14
    0x2d8073e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d80743: lea    rsi,[rbx+0x10]
    0x2d80747: mov    rdi,r14
    0x2d8074a: call   1f79eb0 <Serialization::IStream& Serialization::operator>><Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>(Serialization::IStream&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&)@plt>
    0x2d8074f: cmp    DWORD PTR [rsp+0x4],0x2
    0x2d80754: jl     2d80767
    0x2d80756: add    rbx,0x18
    0x2d8075a: xor    edx,edx
    0x2d8075c: mov    rdi,rbx
    0x2d8075f: mov    rsi,r14
    0x2d80762: call   1f927b0 <Data::TypedVariantKeyedContainer::Unserialize(Serialization::IStream&, Data::TypedVariantManager*)@plt>
    0x2d80767: mov    al,0x1
    0x2d80769: add    rsp,0x8
    0x2d8076d: pop    rbx
    0x2d8076e: pop    r14
    0x2d80770: ret
    */
    ReadFields(in.bytes);
    return true;
}

// Linux XP2 RVA 0x2d80780
bool ExecuteScript::ClassParameters::Read(const Lua::Parameters& input) {
    sFunctionName = Lua::FunctionName(input.values, 0xd98081f5); // PARAM_NAME
    if (sFunctionName.empty()) sFunctionName = Lua::FunctionName(input.values, 0x7ab4c6ad); // OnStart
    kParameters = input;
    return true;
}

// Linux XP2 RVA 0x2d80b00
ExecuteScript::ClassParameters::ClassParameters() = default;

// Linux XP2 RVA 0x2d80bd0
// Linux XP2 RVA 0x2d80c00
ExecuteScript::ClassParameters::~ClassParameters() = default;

bool ExecuteScript::ClassParameters::Read(const Simulation::UnitCommands::Values& input) {
    Lua::Parameters copy;
    copy.components = input.components;
    for (const auto& [key, value] : input.scalars)
        copy.values[key] = static_cast<std::uint32_t>(value);
    for (const auto& [key, array] : input.arrays)
        copy.values[key] = Simulation::PlayerOperations::Array(array.begin(), array.end());
    for (const auto& [key, strings] : input.strings) {
        if (strings.size() == 1) copy.values[key] = std::string(strings.front());
        else copy.strings[key].assign(strings.begin(), strings.end());
    }
    return Read(copy);
}

void ExecuteScript::ClassParameters::WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec&) const {
    WriteFields(out);
}

void ExecuteScript::ClassParameters::WriteFields(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 2);
    Simulation::MessageStream::Write(out, modifiers);
    Simulation::MessageStream::WriteString(out, sFunctionName);
    Simulation::UnitScript::WriteMap(out, kParameters);
}

void ExecuteScript::ClassParameters::ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec&) {
    ReadFields(in);
}

void ExecuteScript::ClassParameters::ReadFields(std::istream& in) {
    int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, modifiers);
    Simulation::MessageStream::ReadString(in, sFunctionName);
    if (version >= 2) Simulation::UnitScript::ReadMap(in, kParameters);
}

bool ExecuteScript::CanStart(const Simulation::UnitCommands::Actor& actor, const Command& cmd, bool preview,
              Simulation::UnitCommands::Values* out) {
    return CanStart(&actor, cmd, preview, out);
}

void ExecuteScript::Start(Simulation::UnitCommands::Actor& actor, const Command& cmd) { Start(&actor, cmd); }

} // namespace GameCore::Unit::Commands
