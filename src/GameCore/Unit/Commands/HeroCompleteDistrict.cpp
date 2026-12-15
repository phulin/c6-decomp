#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

#include "HeroCommandState.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84650
void HeroCompleteDistrict::Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state) {
    registry.Register(Create(state));
}

// Linux XP2 RVA 0x2d846d0
std::unique_ptr<HeroCompleteDistrict> HeroCompleteDistrict::Create(HeroCommands& state) {
    return std::make_unique<HeroCompleteDistrict>(state);
}

// Linux XP2 RVA 0x2d84740
HeroCompleteDistrict::HeroCompleteDistrict(HeroCommands& state)
    : HeroBaseHandler(state, 0xcc3352ac) {
    m_iChargesRequired = 2;
    Initialize();
}

// Linux XP2 RVA 0x2d84790
bool HeroCompleteDistrict::CanStart(const Actor& actor, const Command& command, bool preview, Values* results) {
    if (!HeroBaseHandler::CanStart(actor, command, preview, results)) return false;
    const auto* plot = current(actor);
    if (!plot) return false;
    const int owner = state.manager.world->cities.plots.at(plot->index).owner;
    if (owner != -1 && state.relations.IsAtWar(actor.unit.owner, owner))
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_DISTRICT_AT_WAR") || preview;
    const auto* record = city(*plot);
    const auto* districts = record ? record->queue.effects.districts : nullptr;
    const auto* district = districts ? districts->GetDistrictAt(plot->index) : nullptr;
    if (!district || district->IsComplete())
        return failure(results, "LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_INCOMPLETE_DISTRICT") || preview;
    return true;
}

// Linux XP2 RVA 0x2d84980
void HeroCompleteDistrict::Start(Actor& actor, const Command& command) {
    const auto* plot = current(actor);
    auto* record = plot ? city(*plot) : nullptr;
    if (!record || !record->queue.effects.districts) return;
    const auto* district = record->queue.effects.districts->GetDistrictAt(plot->index);
    if (!district || district->GetType() == -1) return;
    record->EditBuildQueue().CreateDistrict(district->GetType(), plot->index, 100);
    finish(actor, command);
}

// XP2 pending 0x2d84af0
GameCore::Unit::Commands::Request HeroCompleteDistrict::MakeRequest() {
    /* XP2 assembly
    0x2d84af0: push   r14
    0x2d84af2: push   rbx
    0x2d84af3: push   rax
    0x2d84af4: mov    rbx,rdi
    0x2d84af7: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d84afc: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d84b01: mov    rcx,QWORD PTR [rax]
    0x2d84b04: mov    esi,0xcc3352ac
    0x2d84b09: mov    rdi,rax
    0x2d84b0c: call   QWORD PTR [rcx+0x90]
    0x2d84b12: mov    DWORD PTR [rbx],eax
    0x2d84b14: mov    rax,rbx
    0x2d84b17: add    rsp,0x8
    0x2d84b1b: pop    rbx
    0x2d84b1c: pop    r14
    0x2d84b1e: ret
    0x2d84b1f: mov    r14,rax
    0x2d84b22: mov    rdi,rbx
    0x2d84b25: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d84b2a: mov    rdi,r14
    0x2d84b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d84af0);
}

// Linux XP2 RVA 0x2d84b40
HeroCompleteDistrict::~HeroCompleteDistrict() = default;

} // namespace GameCore::Unit::Commands
