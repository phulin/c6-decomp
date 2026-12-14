#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::ObjectPairing {

// Linux XP2 RVA 0x2696570
Manager::Manager() = default;

// Linux XP2 RVA 0x2696440
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.pairing_index));
}

// Linux XP2 RVA 0x2696460
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.pairing_index));
}

// Linux XP2 RVA 0x2696740
void Manager::Initialize(Simulation::Components::Game* parent) { game = parent; }

// Linux XP2 RVA 0x2696760
void Manager::Reset() {
    children.clear();
    parents.clear();
}

// Linux XP2 RVA 0x2696790
void Manager::DoTurn() noexcept {}

// Linux XP2 RVA 0x26967b0
bool Manager::AddChild(Key parent, Key child) {
    if (parent == invalid || child == invalid) return false;
    auto& list = children[parent.GetBits()];
    if (std::ranges::find(list, child) != list.end()) return false;
    list.push_back(child);
    parents[child.GetBits()] = parent;
    if (report) report(GameCore::ObjectPairing::Manager::added, parent, child);
    return true;
}

// Linux XP2 RVA 0x26969d0
bool Manager::RemoveChild(Key parent, Key child) {
    if (parent == invalid || child == invalid) return false;
    auto row = children.find(parent.GetBits());
    if (row == children.end()) return false;
    auto& list = row->second;
    const auto it = std::ranges::find(list, child);
    if (it == list.end()) return false;
    list.erase(it);
    parents.erase(child.GetBits());
    if (report) report(GameCore::ObjectPairing::Manager::removed, parent, child);
    return true;
}

// Linux XP2 RVA 0x2696b40
bool Manager::MoveChild(Key parent, Key child) {
    const auto previous = GetParent(child);
    if (previous == parent) return false;
    RemoveChild(previous, child);
    return AddChild(parent, child);
}

// Linux XP2 RVA 0x2696bb0
Manager::Key Manager::GetParent(Key child) const {
    if (child == invalid) return invalid;
    const auto it = parents.find(child.GetBits());
    return it == parents.end() ? invalid : it->second;
}

// Linux XP2 RVA 0x2696c70
const std::vector<Manager::Key>& Manager::GetChildren(Key parent) const {
    static const std::vector<Key> empty;
    if (parent == invalid) return empty;
    const auto it = children.find(parent.GetBits());
    return it == children.end() ? empty : it->second;
}

// Linux XP2 RVA 0x2696d60
std::int32_t Manager::GetNumChildren(Key parent) const {
    return static_cast<std::int32_t>(GetChildren(parent).size());
}

} // namespace GameCore::ObjectPairing

namespace Simulation {

// Linux XP2 RVA 0x20bcfa0
bool CaptureDistrict::IsMarkedForDelete() const noexcept {
    return marked_for_delete;
}

// Linux XP2 RVA 0x291f5a0
std::int32_t CaptureDistrict::GetAirSlots() const noexcept {
    const auto modifier = district ? district->air_slots_modifier : extra_air_slots;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(air_slots) + modifier);
}

// Linux XP2 RVA 0x26b11a0
std::int32_t CaptureDefinition::GetAirSlots() const noexcept {
    return air_slots;
}

// Linux XP2 RVA 0x26b11b0
GameCore::Player::ComponentID CapturePlot::GetImprovementID(std::int32_t index) const noexcept {
    return {static_cast<std::int16_t>(improvement_owner), 0x46, static_cast<std::uint32_t>(index)};
}

// Linux XP2 RVA 0x20e0990
std::span<const ImprovementCapture::Id> ImprovementCapture::GetImprovementPlots() const noexcept {
    return improvements ? improvements->improved : improvement_plots;
}

void ImprovementCapture::BindUnits(GameCore::Unit::Manager& manager) {
    if (&map != manager.world.grants.game.map || &pairing != &manager.pairings)
        throw std::invalid_argument("capture requires the unit manager's map and pairings");
    units = &manager;
}

namespace {
// Both occupation queries read the live layer each time, including after rebase.
template<class Visitor>
bool visit_occupants(const ImprovementCapture& capture, std::int32_t index, Visitor visit) {
    const auto* plot = capture.map.GetPlot(index);
    if (!plot) return false;
    if (auto* manager = capture.units) {
        const auto& grants = manager->world.grants;
        for (auto key : grants.occupants.GetUnits(plot->location, 0)) {
            const auto* unit = manager->EditUnit(key);
            if (!unit || unit->health.delayed_death) continue;
            const auto& player = grants.players.at(unit->GetOwner());
            if (visit(unit->GetOwner(), player.movement.units.at(unit->GetID()))) return true;
        }
    } else if (auto it = capture.plots.find(index); it != capture.plots.end()) {
        for (const auto* unit : it->second.layer_zero) {
            if (unit && !unit->IsDelayedDeath() && visit(unit->health.owner, unit->movement)) return true;
        }
    }
    return false;
}
} // namespace

// Linux XP2 RVA 0x2bee850
bool ImprovementCapture::IsOccupiedByEnemy(Id index, bool major_only) const {
    return visit_occupants(*this, index, [&](Id owner, const Simulation::Movement::Unit& unit) {
        return Fortify::IsCombat(unit) && at_war(owner) && (!major_only || major);
    });
}

// Linux XP2 RVA 0x2b1d1d0
bool ImprovementCapture::IsOccupiedByEnemy(Id index) const {
    const bool owns = improvements ? improvements->OwnsImprovementAtPlot(index)
                                   : std::ranges::find(improvement_plots, index) != improvement_plots.end();
    return owns && IsOccupiedByEnemy(index, true);
}

// Linux XP2 RVA 0x2b1d270
ImprovementCapture::Id ImprovementCapture::GetOccupyingPlayer(Id index) const {
    Id result = -1;
    for (auto plot : GetImprovementPlots()) {
        if (plot != index) continue;
        visit_occupants(*this, index, [&](Id owner, const Simulation::Movement::Unit&) {
            result = owner;
            return false;
        });
    }
    return result;
}

// Linux XP2 RVA 0x2bebea0
void ImprovementCapture::HandleImprovementVisResets(Id) noexcept {}

// Linux XP2 RVA 0x2bef760
void ImprovementCapture::ExecuteForcedUnitRebase(std::span<const GameCore::Player::ComponentID> children,
                                                PlotCoord location) {
    for (auto child : children) {
        if (child.GetType() != 1) continue;
        auto* live = units ? units->EditUnit({child.owner, child.id}) : nullptr;
        if (units && !live) continue;
        auto* unit = find_unit(live ? UnitLifetime::GetComponentID(*live) : child);
        if (live && (!unit || &unit->health != &live->health || &unit->operations != &live->operations ||
                     &unit->movement != &units->world.grants.players.at(live->owner).movement.units.at(live->id)))
            throw std::invalid_argument("rebase requires the live child and its movement state");
        if (!unit) continue;
        const auto* plot = map.GetPlot(location);
        if (!plot) throw std::invalid_argument("invalid aircraft base location");
        if (try_rebase(*unit, *plot, true)) continue;
        notify(unit->health.owner, 0xf9daff70, location);
        if (live) {
            units->Kill(live, true, -1);
            unit->location = live->GetLocation();
            if (!unit->location.IsValid()) unit->plot = nullptr;
        } else {
            kill(*unit, true, -1);
        }
    }
}

// Linux XP2 RVA 0x2bef910
void ImprovementCapture::ExecuteForcedUnitRebase(GameCore::Player::ComponentID parent, PlotCoord location) {
    const auto snapshot = pairing.GetChildren(parent);
    ExecuteForcedUnitRebase(snapshot, location);
}

// Linux XP2 RVA 0x2bef9a0
void ImprovementCapture::ExecuteForcedUnitRebase() {
    for (const auto& district : districts) {
        if (!district.complete || district.GetAirSlots() <= 0 || !district.has_city) continue;
        if (!district.pillaged && !IsOccupiedByEnemy(district.plot, true)) continue;
        ExecuteForcedUnitRebase(district.key, map.GetPlotXY(district.plot));
    }
    for (auto index : GetImprovementPlots()) {
        const auto* plot = map.GetPlot(index);
        auto it = plots.find(index);
        if (!plot || it == plots.end()) continue;
        const auto& site = it->second;
        const auto def = definitions.find(site.type);
        if (def == definitions.end() || def->second.GetAirSlots() <= 0) continue;
        if (!site.pillaged && !IsOccupiedByEnemy(index)) continue;
        const auto key = site.GetImprovementID(index);
        if (key != pairing.GetParent(key)) ExecuteForcedUnitRebase(key, plot->location);
    }
}

// Linux XP2 RVA 0x2beb930
void ImprovementCapture::ExecuteImprovementCaptures() {
    // XP2 saves the original end once. Builder writes can erase a plot and
    // shift the rest down. Reacquire the storage instead of reading past it.
    const auto count = GetImprovementPlots().size();
    for (std::size_t i = 0; i < count && i < GetImprovementPlots().size(); ++i) {
        const auto index = GetImprovementPlots()[i];
        const auto* plot = map.GetPlot(index);
        const auto it = plots.find(index);
        if (!plot || it == plots.end()) continue;
        auto& site = it->second;
        const Id type = site.type;
        const auto def = definitions.find(type);
        if (def == definitions.end() || !def->second.outside_territory ||
            !def->second.capturable || !IsOccupiedByEnemy(index)) continue;

        if (def->second.GetAirSlots() > 0) {
            const auto key = site.GetImprovementID(index);
            if (key != pairing.GetParent(key)) ExecuteForcedUnitRebase(key, plot->location);
        }
        const auto owner = GetOccupyingPlayer(index);
        if (site.has_owning_city || owner == -1) continue;
        site.type = site.improvement_owner = -1;
        if (set_improvement) set_improvement(plot->location, -1, -1, -1, false);
        site.type = type;
        site.improvement_owner = owner;
        if (set_improvement) set_improvement(plot->location, type, owner, -1, false);
    }
}

} // namespace Simulation

namespace GameCore::ObjectPairing {

// XP2 pending 0x2696480
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2696480: push   r15
    0x2696482: push   r14
    0x2696484: push   r12
    0x2696486: push   rbx
    0x2696487: sub    rsp,0x38
    0x269648b: mov    rbx,rsi
    0x269648e: mov    r14,rdi
    0x2696491: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2696496: mov    r15,rax
    0x2696499: mov    r12,rsp
    0x269649c: mov    rdi,r12
    0x269649f: mov    rsi,rbx
    0x26964a2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x26964a7: mov    rdi,r15
    0x26964aa: mov    rsi,r14
    0x26964ad: mov    rdx,r12
    0x26964b0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x26964b5: mov    rcx,QWORD PTR [rip+0x14799fc]        # 3b0feb8 <GameCore::ObjectPairing::Manager::ms_uiComponentIndex-0xefdfc>
    0x26964bc: mov    DWORD PTR [rcx],eax
    0x26964be: mov    rdi,rsp
    0x26964c1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x26964c6: mov    rdi,r14
    0x26964c9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26964ce: mov    rcx,QWORD PTR [rip+0x1477e6b]        # 3b0e340 <GameCore::ObjectPairing::Manager::ms_uiComponentID-0xf3328>
    0x26964d5: mov    DWORD PTR [rcx],eax
    0x26964d7: add    rsp,0x38
    0x26964db: pop    rbx
    0x26964dc: pop    r12
    0x26964de: pop    r14
    0x26964e0: pop    r15
    0x26964e2: ret
    0x26964e3: mov    rbx,rax
    0x26964e6: mov    rdi,rsp
    0x26964e9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x26964ee: mov    rdi,rbx
    0x26964f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2696480);
}

// XP2 pending 0x2696500
GameCore::ObjectPairing::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2696500: push   rbp
    0x2696501: push   r14
    0x2696503: push   rbx
    0x2696504: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2696509: mov    ebp,eax
    0x269650b: lea    rdx,[rip+0x86bc61]        # 2f02173 <typeinfo name for GameCore::ObjectPairing::Manager+0x23>
    0x2696512: mov    edi,0x130
    0x2696517: mov    ecx,0x50
    0x269651c: mov    r8d,0x33
    0x2696522: xor    r9d,r9d
    0x2696525: mov    esi,ebp
    0x2696527: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x269652c: mov    rbx,rax
    0x269652f: mov    rdi,rbx
    0x2696532: call   1e60440 <GameCore::ObjectPairing::Manager::Manager()@plt>
    0x2696537: mov    rax,rbx
    0x269653a: pop    rbx
    0x269653b: pop    r14
    0x269653d: pop    rbp
    0x269653e: ret
    0x269653f: mov    r14,rax
    0x2696542: lea    rdx,[rip+0x86bc2a]        # 2f02173 <typeinfo name for GameCore::ObjectPairing::Manager+0x23>
    0x2696549: mov    ecx,0x50
    0x269654e: mov    r8d,0x33
    0x2696554: xor    r9d,r9d
    0x2696557: mov    rdi,rbx
    0x269655a: mov    esi,ebp
    0x269655c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2696561: mov    rdi,r14
    0x2696564: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2696500);
}

// XP2 pending 0x26966e0
// XP2 pending 0x2696720
void Manager::Destruct() {
    /* XP2 assembly
    0x26966e0: push   rbx
    0x26966e1: mov    rbx,rdi
    0x26966e4: mov    rax,QWORD PTR [rip+0x147fd3d]        # 3b16428 <vtable for GameCore::ObjectPairing::Manager+0x642e8>
    0x26966eb: add    rax,0x10
    0x26966ef: mov    QWORD PTR [rbx],rax
    0x26966f2: lea    rdi,[rbx+0xf0]
    0x26966f9: call   1e6ff90 <FAutoVariable<eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>::~FAutoVariable()@plt>
    0x26966fe: lea    rdi,[rbx+0xb0]
    0x2696705: call   1e71d10 <FAutoVariable<eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>, GameCore::ObjectPairing::Manager>::~FAutoVariable()@plt>
    0x269670a: lea    rdi,[rbx+0x18]
    0x269670e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2696713: mov    rdi,rbx
    0x2696716: pop    rbx
    0x2696717: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2696720: push   rbx
    0x2696721: mov    rbx,rdi
    0x2696724: call   1e39430 <GameCore::ObjectPairing::Manager::~Manager()@plt>
    0x2696729: mov    rdi,rbx
    0x269672c: pop    rbx
    0x269672d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x26966e0);
}

// XP2 pending 0x2696750
void Manager::Uninitialize(::xp2::NativeCall) {
    /* XP2 assembly
    0x2696750: mov    rax,QWORD PTR [rdi]
    0x2696753: jmp    QWORD PTR [rax+0x20]
    */
    ::xp2::unimplemented(0x2696750);
}

// XP2 pending 0x26967a0
GameCore::ObjectPairing::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x26967a0: push   rax
    0x26967a1: call   1e7ee70 <GameCore::ObjectPairing::Manager::Edit()@plt>
    0x26967a6: pop    rcx
    0x26967a7: ret
    */
    ::xp2::unimplemented(0x26967a0);
}

// XP2 pending 0x2696df0
AutoVariableString Manager::toString() const {
    /* XP2 assembly
    0x2696df0: push   rbx
    0x2696df1: mov    rbx,rdi
    0x2696df4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2696df9: mov    rax,rbx
    0x2696dfc: pop    rbx
    0x2696dfd: ret
    */
    ::xp2::unimplemented(0x2696df0);
}

} // namespace GameCore::ObjectPairing
