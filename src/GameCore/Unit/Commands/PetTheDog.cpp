#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/UnitRules.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8de90
void PetTheDog::Register(GameCore::XP2::Unit::Commands::Manager& manager) {
    auto handler = Create();
    handler->rules = manager.worlds.unit_rules;
    manager.Register(std::move(handler));
}

// Linux XP2 RVA 0x2d8df10
std::unique_ptr<PetTheDog> PetTheDog::Create() { return std::make_unique<PetTheDog>(); }

// Linux XP2 RVA 0x2d8df50
PetTheDog::PetTheDog() : BaseHandler(Simulation::UnitCommands::pet_the_dog),
    m_eValidUnit(GameCore::UnitTypes(-1)), m_bCheckedForCat(false), m_bCatEnabled(false) {}

// Linux XP2 RVA 0x2d8e340
PetTheDog::~PetTheDog() = default;

// Linux XP2 RVA 0x2d8df80
bool PetTheDog::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&, bool preview,
                         Simulation::UnitCommands::Values* results) {
    const auto& ops = actor.operations;
    if (!ops.formation || !ops.unit.formation || !ops.context.has_plot || !ops.unit.CanMove()) return false;
    if (ops.FormationFriendlyCount() > ops.context.plot_unit_limit || !rules) return false;
    if (m_eValidUnit == GameCore::UnitTypes(-1)) {
        const auto* scout = rules->units.Find("UNIT_SCOUT");
        if (!scout) return false;
        m_eValidUnit = GameCore::UnitTypes(scout->GetCollectionIndex());
        if (m_eValidUnit == GameCore::UnitTypes(-1)) return false;
    }
    if (m_eValidUnit != GameCore::UnitTypes(actor.unit.GetType())) return false;
    if (preview) return true;
    if (!m_bCheckedForCat && rules->enabled_mods) {
        m_bCatEnabled = std::ranges::find(*rules->enabled_mods, "0c0c1169-cc34-44a6-9db9-52ca4499a2cf")
                        != rules->enabled_mods->end();
        m_bCheckedForCat = true;
    }
    if (m_bCatEnabled && results)
        results->strings[0x87150719].push_back("LOC_UNITCOMMAND_PET_THE_CAT_DESCRIPTION");
    return !m_bCatEnabled;
}

// Linux XP2 RVA 0x2d8e190
void PetTheDog::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    using Simulation::SkipTurn::EventType;
    auto& ops = actor.operations;
    const auto& location = actor.unit.operations.location;
    if (rules->local_observer == actor.unit.owner || rules->local_observer == 1000)
        ops.Send({EventType(0xb6b48d9c), 0, location.x, location.y});
    if (rules->local_visibility && rules->local_visibility->IsVisible(location))
        ops.Send({EventType(0x981a9186), 0xe8cb814e, rules->local_visibility->IsVisible(location)});
    BaseHandler::Start(actor, command);
}

// XP2 pending 0x2d8e2f0
GameCore::Unit::Commands::Request PetTheDog::MakeRequest() {
    /* XP2 assembly
    0x2d8e2f0: push   r14
    0x2d8e2f2: push   rbx
    0x2d8e2f3: push   rax
    0x2d8e2f4: mov    rbx,rdi
    0x2d8e2f7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d8e2fc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d8e301: mov    rcx,QWORD PTR [rax]
    0x2d8e304: mov    esi,0xba044881
    0x2d8e309: mov    rdi,rax
    0x2d8e30c: call   QWORD PTR [rcx+0x90]
    0x2d8e312: mov    DWORD PTR [rbx],eax
    0x2d8e314: mov    rax,rbx
    0x2d8e317: add    rsp,0x8
    0x2d8e31b: pop    rbx
    0x2d8e31c: pop    r14
    0x2d8e31e: ret
    0x2d8e31f: mov    r14,rax
    0x2d8e322: mov    rdi,rbx
    0x2d8e325: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d8e32a: mov    rdi,r14
    0x2d8e32d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d8e2f0);
}

} // namespace GameCore::Unit::Commands
