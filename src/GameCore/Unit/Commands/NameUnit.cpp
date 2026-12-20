#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Commands/UnitRules.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8c9b0
void NameUnit::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    auto handler = Create();
    handler->rules = manager.worlds.unit_rules;
    manager.Register(std::move(handler));
}

// Linux XP2 RVA 0x2d8ca30
std::unique_ptr<NameUnit> NameUnit::Create() { return std::make_unique<NameUnit>(); }

// Linux XP2 RVA 0x2d8cb50
NameUnit::NameUnit() : BaseHandler(Simulation::UnitCommands::name_unit) {}

// Linux XP2 RVA 0x2d8cf70
NameUnit::~NameUnit() = default;

bool NameUnit::EligibleClass(const GameCore::Unit::Instance& unit) const {
    if (unit.IsCombat()) return true;
    const auto* row = rules->units.At(unit.GetType());
    const char* promotion = row ? row->GetPromotionClass() : nullptr;
    return !promotion || std::string_view(promotion) == "PROMOTION_CLASS_MONK";
}

bool NameUnit::ImmediatelyName(const GameCore::Unit::Instance& unit) const {
    const auto* row = rules->units.Find(unit.GetType());
    return row && row->IsImmediatelyName();
}

const GameCore::Unit::Experience& NameUnit::ExperienceOf(const Simulation::UnitCommands::Actor& actor) {
    return actor.promotions ? actor.promotions->xp : actor.unit.GetExperience();
}

// Linux XP2 RVA 0x2d8cb70
bool NameUnit::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool,
                        Simulation::UnitCommands::Values*) {
    if (!rules || !rules->commands.Find(GetHash()) || !EligibleClass(actor.unit)) return false;
    if (ImmediatelyName(actor.unit)) return true;
    const auto& xp = ExperienceOf(actor);
    return xp.GetVeteranName() == -1 && actor.unit.veteran_name.empty() &&
           xp.GetLevel() > rules->parameters.UNIT_EXPERIENCE_LEVEL_FOR_CUSTOM_NAME();
}

// Linux XP2 RVA 0x2d8cc60
void NameUnit::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    const String::BasicU8 name(static_cast<const ClassParameters&>(*command.parameters).sName);
    auto& xp = actor.promotions ? actor.promotions->xp : actor.unit.EditExperience();
    xp.unit.veteran_name.assign(name.c_str(), name.GetLength());
    xp.SetVeteranName(-1);
    rules->signals.unit_named.Emit(&actor.unit);
    BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d8cdb0
std::shared_ptr<Simulation::UnitCommands::Parameters> NameUnit::MakeParameters() const {
    return std::make_shared<ClassParameters>();
}

// Linux XP2 RVA 0x2d8ce70
NameUnit::ClassParameters::ClassParameters() = default;

// Linux XP2 RVA 0x2d8cf20
// Linux XP2 RVA 0x2d8cf50
NameUnit::ClassParameters::~ClassParameters() = default;

// Linux XP2 RVA 0x2d8ca70
bool NameUnit::ClassParameters::Write(std::ostream& out) const {
    Simulation::MessageStream::Write(out, std::int32_t{1});
    Simulation::MessageStream::Write(out, modifiers);
    Simulation::MessageStream::WriteString(out, {sName.c_str(), sName.GetLength()});
    return true;
}

// Linux XP2 RVA 0x2d8cab0
bool NameUnit::ClassParameters::Read(std::istream& in) {
    std::int32_t version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, modifiers);
    std::string value(sName.c_str(), sName.GetLength());
    Simulation::MessageStream::ReadString(in, value);
    sName.Assign(value.data(), value.size());
    return true;
}

// Linux XP2 RVA 0x2d8caf0
bool NameUnit::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    if (const auto* value = parameters.FindVariant(Simulation::UnitCommands::name_key))
        sName = value->GetAs<const char>();
    return true;
}

bool NameUnit::ClassParameters::Read(const Simulation::UnitCommands::Values& values) {
    ::Data::TypedVariantMap fields;
    const auto it = values.strings.find(Simulation::UnitCommands::name_key);
    if (it != values.strings.end() && !it->second.empty()) {
        const std::string name(it->second.front());
        fields.SetVariant(it->first, name.c_str());
        return Read(fields);
    }
    return Read(fields);
}

void NameUnit::ClassParameters::WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec&) const {
    Write(out);
}

void NameUnit::ClassParameters::ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec&) {
    Read(in);
}

// XP2 pending 0x2d8cb30
GameCore::UnitCommandTypes NameUnit::GetCommandType() {
    /* XP2 assembly
    0x2d8cb30: push   rax
    0x2d8cb31: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cb36: mov    rcx,QWORD PTR [rax]
    0x2d8cb39: mov    rcx,QWORD PTR [rcx+0x90]
    0x2d8cb40: mov    esi,0xad2ecad4
    0x2d8cb45: mov    rdi,rax
    0x2d8cb48: pop    rax
    0x2d8cb49: jmp    rcx
    */
    xp2::unimplemented(0x2d8cb30);
}
// XP2 pending 0x2d8cd30
bool NameUnit::MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d8cd30: push   rbx
    0x2d8cd31: mov    rbx,rsi
    0x2d8cd34: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd39: mov    rcx,QWORD PTR [rax]
    0x2d8cd3c: mov    esi,0xad2ecad4
    0x2d8cd41: mov    rdi,rax
    0x2d8cd44: call   QWORD PTR [rcx+0x90]
    0x2d8cd4a: mov    DWORD PTR [rbx],eax
    0x2d8cd4c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd51: mov    rcx,QWORD PTR [rax]
    0x2d8cd54: mov    rdi,rax
    0x2d8cd57: mov    rsi,rbx
    0x2d8cd5a: call   QWORD PTR [rcx+0xa0]
    0x2d8cd60: mov    al,0x1
    0x2d8cd62: pop    rbx
    0x2d8cd63: ret
    */
    xp2::unimplemented(0x2d8cd30);
}
// XP2 pending 0x2d8cd70
bool NameUnit::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request) {
    /* XP2 assembly
    0x2d8cd70: push   rbx
    0x2d8cd71: mov    rbx,rdx
    0x2d8cd74: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd79: mov    rcx,QWORD PTR [rax]
    0x2d8cd7c: mov    esi,0xad2ecad4
    0x2d8cd81: mov    rdi,rax
    0x2d8cd84: call   QWORD PTR [rcx+0x90]
    0x2d8cd8a: mov    DWORD PTR [rbx],eax
    0x2d8cd8c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8cd91: mov    rcx,QWORD PTR [rax]
    0x2d8cd94: mov    rdi,rax
    0x2d8cd97: mov    rsi,rbx
    0x2d8cd9a: call   QWORD PTR [rcx+0xa0]
    0x2d8cda0: mov    al,0x1
    0x2d8cda2: pop    rbx
    0x2d8cda3: ret
    */
    xp2::unimplemented(0x2d8cd70);
}

} // namespace GameCore::Unit::Commands
