#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281c2f0
void NameCity::Register(Manager& manager) {
    manager.Register(Create());
}

// Linux XP2 RVA 0x281c320
std::unique_ptr<NameCity> NameCity::Create() {
    return std::make_unique<NameCity>();
}

// Linux XP2 RVA 0x281c360
NameCity::NameCity() { hash = Simulation::CityCommand::name_city; }

// Linux XP2 RVA 0x281c800
NameCity::~NameCity() = default;

bool NameCity::Supported() const { return true; }

// Linux XP2 RVA 0x281c490
bool NameCity::CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&,
                        bool, Simulation::CityCommandResults*) const {
    return true;
}

// Linux XP2 RVA 0x281c4a0
bool NameCity::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& command) const {
    const auto* name = std::get_if<String::BasicU8>(&command.parameters);
    const auto* context = manager.context;
    if (!name || !context) return false;

    auto& placement = context->world.cities;
    auto& city = context->city;
    const auto& owner = placement.players.at(city.GetOwner());
    String::BasicU8 candidate(*name);
    int suffix = 0;
    // Each collision restarts the scan, including the target city itself.
    for (;;) {
        const auto previous = suffix;
        for (const auto& [id, other] : owner.cities) {
            if (candidate == String::BasicU8(placement.GetName(&other).data())) {
                candidate = (std::string(name->c_str()) + " " + std::to_string(++suffix)).c_str();
                break;
            }
        }
        if (previous == suffix) break;
    }
    placement.SetName(city, candidate.c_str());
    context->BaseStart(GetHash());
    return true;
}

// Linux XP2 RVA 0x281c820
bool NameCity::UpdatesEndTurnBlockingState() const { return true; }

bool NameCity::UpdatesBlocking(const Simulation::CityCommandManager&) const {
    return UpdatesEndTurnBlockingState();
}

// Linux XP2 RVA 0x281c690
GameCore::SharedParameters::InstanceRef NameCity::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

std::shared_ptr<BaseHandler::Payload> NameCity::NewParameters() const {
    return std::static_pointer_cast<Payload>(MakeParameters());
}

// Linux XP2 RVA 0x281c830
NameCity::ClassParameters* NameCity::EditParameters(GameCore::SharedParameters::Instance* parameters) const {
    return static_cast<ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x281c840
const NameCity::ClassParameters* NameCity::GetParameters(const GameCore::SharedParameters::Instance* parameters) const {
    return static_cast<const ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x281c750
NameCity::ClassParameters::ClassParameters() = default;

// Linux XP2 RVA 0x281c850
// Linux XP2 RVA 0x281c880
NameCity::ClassParameters::~ClassParameters() = default;

// Linux XP2 RVA 0x281c380
bool NameCity::ClassParameters::Write(std::ostream& output) const {
    Simulation::MessageStream::Write(output, std::int32_t{1});
    Simulation::MessageStream::Write(output, modifiers);
    Simulation::MessageStream::WriteString(output, {sName.c_str(), sName.GetLength()});
    return true;
}

// Linux XP2 RVA 0x281c3c0
bool NameCity::ClassParameters::Read(std::istream& input) {
    std::int32_t version;
    Simulation::MessageStream::Read(input, version);
    Simulation::MessageStream::Read(input, modifiers);
    std::string value(sName.c_str(), sName.GetLength());
    Simulation::MessageStream::ReadString(input, value);
    sName.Assign(value.data(), value.size());
    return true;
}

// Linux XP2 RVA 0x281c400
bool NameCity::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* value = parameters.FindVariant(Simulation::CityCommandRequests::Key::name))
        sName = value->GetAs<const char>();
    return true;
}

bool NameCity::ClassParameters::Read(const Simulation::CityCommandRequests::Inputs& input) {
    return Read(input.args.fields);
}

Simulation::CityCommand::Payload NameCity::ClassParameters::Decode(const GameCore::Map::IInstance*) const {
    return sName;
}

// XP2 pending 0x281c440
std::string NameCity::ClassParameters::toString() const {
    /* XP2 assembly
    0x281c440: push   r14
    0x281c442: push   rbx
    0x281c443: push   rax
    0x281c444: mov    r14,rsi
    0x281c447: mov    rbx,rdi
    0x281c44a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281c44f: mov    esi,0x80
    0x281c454: mov    rdi,rbx
    0x281c457: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281c45c: mov    edx,DWORD PTR [r14+0x8]
    0x281c460: lea    rsi,[rip+0x778efe]        # 2f95365 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::BuildImprovement::ClassParameters>+0xd5>
    0x281c467: xor    eax,eax
    0x281c469: mov    rdi,rbx
    0x281c46c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281c471: mov    rax,rbx
    0x281c474: add    rsp,0x8
    0x281c478: pop    rbx
    0x281c479: pop    r14
    0x281c47b: ret
    0x281c47c: mov    r14,rax
    0x281c47f: mov    rdi,rbx
    0x281c482: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281c487: mov    rdi,r14
    0x281c48a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x281c440);
}

} // namespace GameCore::City::Commands
