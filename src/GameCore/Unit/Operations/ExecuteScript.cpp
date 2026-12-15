#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::Unit::Operations {

// XP2 pending 0x2d9d0c0
void ExecuteScript::Register() {
    /* XP2 assembly
    0x2d9d0c0: push   r14
    0x2d9d0c2: push   rbx
    0x2d9d0c3: push   rax
    0x2d9d0c4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2d9d0c9: mov    rbx,rax
    0x2d9d0cc: mov    rax,QWORD PTR [rbx]
    0x2d9d0cf: mov    r14,QWORD PTR [rax+0xb8]
    0x2d9d0d6: call   1e8be30 <GameCore::Unit::Operations::ExecuteScript::Create()@plt>
    0x2d9d0db: mov    rdi,rbx
    0x2d9d0de: mov    rsi,rax
    0x2d9d0e1: mov    rax,r14
    0x2d9d0e4: add    rsp,0x8
    0x2d9d0e8: pop    rbx
    0x2d9d0e9: pop    r14
    0x2d9d0eb: jmp    rax
    */
    xp2::unimplemented(0x2d9d0c0);
}

// XP2 pending 0x2d9d0f0
GameCore::Unit::Operations::ExecuteScript * ExecuteScript::Create() {
    /* XP2 assembly
    0x2d9d0f0: push   rbx
    0x2d9d0f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d9d0f6: lea    rdx,[rip+0x1f8ba2]        # 2f95c9f <typeinfo name for GameCore::Unit::Operations::EvangelizeBelief+0x2f>
    0x2d9d0fd: mov    edi,0x18
    0x2d9d102: mov    ecx,0x1e
    0x2d9d107: mov    r8d,0x33
    0x2d9d10d: xor    r9d,r9d
    0x2d9d110: mov    esi,eax
    0x2d9d112: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d9d117: mov    rbx,rax
    0x2d9d11a: mov    rdi,rbx
    0x2d9d11d: call   1e59e70 <GameCore::Unit::Operations::ExecuteScript::ExecuteScript()@plt>
    0x2d9d122: mov    rax,rbx
    0x2d9d125: pop    rbx
    0x2d9d126: ret
    */
    xp2::unimplemented(0x2d9d0f0);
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
    const auto it = copy.values.find(GameCore::Utilities::MakeHash("TurnDuration"));
    if (it != copy.values.end()) {
        m_iTurnDuration = static_cast<int>(std::get<std::uint32_t>(it->second));
        m_iTurnsActive = 0;
    }
    TryScriptCallback(actor, node, "OnStart");
    GameCore::Unit::Operations::BaseHandler::Start(actor, node, data);
}

// Linux XP2 RVA 0x2d9d360
bool ExecuteScript::TryScriptCallback(GameCore::Unit::Operations::Manager& actor, const Node& node,
                                      const char* key) const {
    const auto& parameters = GetParameters(node.parameters.get())->kParameters;
    const auto name = Lua::FunctionName(parameters.values, GameCore::Utilities::MakeHash(key));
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

// XP2 pending 0x2d9d160
bool ExecuteScript::ClassParameters::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2d9d160: push   r14
    0x2d9d162: push   rbx
    0x2d9d163: push   rax
    0x2d9d164: mov    r14,rsi
    0x2d9d167: mov    rbx,rdi
    0x2d9d16a: lea    rsi,[rip+0x1f8bbf]        # 2f95d30 <GameCore::Unit::Operations::CurrentVersion>
    0x2d9d171: mov    rdi,r14
    0x2d9d174: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2d9d179: lea    rsi,[rbx+0x8]
    0x2d9d17d: mov    rdi,r14
    0x2d9d180: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x2d9d185: add    rbx,0x10
    0x2d9d189: mov    edx,0x1
    0x2d9d18e: mov    rdi,rbx
    0x2d9d191: mov    rsi,r14
    0x2d9d194: call   1eeaae0 <Data::TypedVariantMap::Serialize(Serialization::OStream&, Data::VariantSerializationOptions) const@plt>
    0x2d9d199: mov    al,0x1
    0x2d9d19b: add    rsp,0x8
    0x2d9d19f: pop    rbx
    0x2d9d1a0: pop    r14
    0x2d9d1a2: ret
    */
    xp2::unimplemented(0x2d9d160);
}

// XP2 pending 0x2d9d1b0
bool ExecuteScript::ClassParameters::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2d9d1b0: push   r14
    0x2d9d1b2: push   rbx
    0x2d9d1b3: push   rax
    0x2d9d1b4: mov    r14,rsi
    0x2d9d1b7: mov    rbx,rdi
    0x2d9d1ba: lea    rsi,[rsp+0x4]
    0x2d9d1bf: mov    rdi,r14
    0x2d9d1c2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2d9d1c7: lea    rsi,[rbx+0x8]
    0x2d9d1cb: mov    rdi,r14
    0x2d9d1ce: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2d9d1d3: add    rbx,0x10
    0x2d9d1d7: xor    edx,edx
    0x2d9d1d9: mov    rdi,rbx
    0x2d9d1dc: mov    rsi,r14
    0x2d9d1df: call   1f927b0 <Data::TypedVariantKeyedContainer::Unserialize(Serialization::IStream&, Data::TypedVariantManager*)@plt>
    0x2d9d1e4: mov    al,0x1
    0x2d9d1e6: add    rsp,0x8
    0x2d9d1ea: pop    rbx
    0x2d9d1eb: pop    r14
    0x2d9d1ed: ret
    */
    xp2::unimplemented(0x2d9d1b0);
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
    for (const auto& [key, value] : input) copy.values[key] = value;
    return Read(copy);
}

void ExecuteScript::ClassParameters::WriteStream(std::ostream&) const {
    throw std::logic_error("ExecuteScript operation serialization unavailable");
}

void ExecuteScript::ClassParameters::ReadStream(std::istream&) {
    throw std::logic_error("ExecuteScript operation deserialization unavailable");
}

bool ExecuteScript::CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
              std::optional<Simulation::PlotCoord> plot, bool preview) const {
    return CanStart(&actor, order, plot, preview);
}

} // namespace GameCore::Unit::Operations
