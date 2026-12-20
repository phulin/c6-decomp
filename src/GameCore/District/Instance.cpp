#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Validation.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace GameCore::District {

// Linux XP2 RVA 0x28bcfc0
::FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x291e300
Instance::~Instance() {
    if (auto* game = Context::Globals::GetGame(); game && game->effects)
        GameEffects::Validation(*game->effects).Check_NoDistrictReferences(this);
}

// Linux XP2 RVA 0x291e680
bool Instance::IsBarbarian() const {
    if (!world) throw std::logic_error("district has no player context");
    const auto& builder = world->terrain.builder;
    return builder.game.grants.game.IsBarbarian(work.GetOwner(builder.yields));
}

// Linux XP2 RVA 0x291f320
void Instance::ChangeGreatPersonPointChange(GreatPersonClassTypes type, FixedPoint delta) {
    const int index = static_cast<int>(type);
    if (index < 0 || index >= static_cast<int>(PointChanges().size())) return;
    m_aGreatPersonPointChanges.edit()[index] += delta;
}

// Linux XP2 RVA 0x291f370
FixedPoint Instance::GetGreatPersonPointChange(GreatPersonClassTypes type) const {
    const int index = static_cast<int>(type);
    if (index < 0 || index >= static_cast<int>(PointChanges().size())) return FixedPoint(0);
    return PointChanges()[index];
}

// Linux XP2 RVA 0x2428860
void Instance::ChangeGreatPersonPointMultiplier(FixedPoint delta) {
    m_iGreatPersonPointMultiplier.edit() = static_cast<int>(static_cast<unsigned>(m_iGreatPersonPointMultiplier.m_value) + delta.AsInt());
}

// Linux XP2 RVA 0x2b14620
int Instance::GetGreatPersonPointMultiplier() const {
    return m_iGreatPersonPointMultiplier.m_value;
}

// Linux XP2 RVA 0x24288a0
void Instance::ChangeGreatPersonPointAdjuster(FixedPoint delta) {
    m_iGreatPersonPointAdder.edit() = static_cast<int>(static_cast<unsigned>(m_iGreatPersonPointAdder.m_value) + delta.AsInt());
}

// Linux XP2 RVA 0x2b14610
int Instance::GetGreatPersonPointAdjuster() const {
    return m_iGreatPersonPointAdder.m_value;
}

// Linux XP2 RVA 0x291f2d0
void Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(PointChanges().size())) return;
    m_aGreatPersonPointChanges.edit()[index] = xValue;
}

int Instance::CollectAirUnits(ComponentIDArray* out) const {
    if (!world || !world->pairing) throw std::logic_error("district requires object pairing");
    auto& builder = world->terrain.builder;
    const auto key = work.GetComponentID(builder.yields);
    int count = 0;
    for (const auto& child : world->pairing->GetChildren(key)) {
        if (child.GetType() != 1) continue;
        // XP2 looks up the child's slot on the district owner, even for a foreign key.
        auto& roster = builder.game.grants.players.at(work.GetOwner(builder.yields));
        const auto* unit = roster.FindByID(child.GetID());
        if (!unit || roster.movement.units.at(unit->id).GetDomain() != 1) continue;
        if (out) out->push_back(Simulation::UnitLifetime::GetComponentID(*unit));
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x29207a0
int Instance::GetAirUnitCount() const {
    return CollectAirUnits(nullptr);
}

// Linux XP2 RVA 0x2920880
bool Instance::GetAirUnits(ComponentIDArray & kUnitList) const {
    CollectAirUnits(&kUnitList);
    return kUnitList.size() != 0;
}

// XP2 pending 0x2920990
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2920990: push   rbp
    0x2920991: push   r14
    0x2920993: push   rbx
    0x2920994: sub    rsp,0x10
    0x2920998: mov    rbx,rdi
    0x292099b: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x29209a0: mov    ebp,0x64
    0x29209a5: test   al,al
    0x29209a7: jne    29209d0
    0x29209a9: mov    rdi,rbx
    0x29209ac: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x29209b1: mov    rdi,rax
    0x29209b4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x29209b9: mov    rbp,rax
    0x29209bc: mov    rdi,rbx
    0x29209bf: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x29209c4: mov    rdi,rbp
    0x29209c7: mov    esi,eax
    0x29209c9: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x29209ce: mov    ebp,eax
    0x29209d0: mov    rdi,rsp
    0x29209d3: mov    esi,0xc3183902
    0x29209d8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x29209dd: lea    r14,[rsp+0x8]
    0x29209e2: mov    rdi,r14
    0x29209e5: mov    rsi,rbx
    0x29209e8: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29209ed: mov    rdi,rbx
    0x29209f0: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x29209f5: mov    rdi,QWORD PTR [rsp]
    0x29209f9: xor    r8d,r8d
    0x29209fc: mov    rsi,r14
    0x29209ff: mov    rdx,rax
    0x2920a02: mov    ecx,ebp
    0x2920a04: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2920a09: mov    rdi,rbx
    0x2920a0c: call   1f69450 <GameCore::District::Instance::RestoreVisibility()@plt>
    0x2920a11: mov    al,0x1
    0x2920a13: add    rsp,0x10
    0x2920a17: pop    rbx
    0x2920a18: pop    r14
    0x2920a1a: pop    rbp
    0x2920a1b: ret
    */
    xp2::unimplemented(0x2920990);
}

// XP2 pending 0x2920a20
bool Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2920a20: push   rbp
    0x2920a21: push   r14
    0x2920a23: push   rbx
    0x2920a24: sub    rsp,0x10
    0x2920a28: mov    rbx,rdi
    0x2920a2b: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2920a30: mov    rbp,rax
    0x2920a33: mov    rdi,rbx
    0x2920a36: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2920a3b: mov    rdi,rbp
    0x2920a3e: mov    rsi,rax
    0x2920a41: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2920a46: mov    ebp,eax
    0x2920a48: test   ebp,ebp
    0x2920a4a: je     2920a77
    0x2920a4c: mov    rdi,rsp
    0x2920a4f: mov    esi,0x28d6ebbe
    0x2920a54: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2920a59: lea    r14,[rsp+0x8]
    0x2920a5e: mov    rdi,r14
    0x2920a61: mov    rsi,rbx
    0x2920a64: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2920a69: mov    rdi,QWORD PTR [rsp]
    0x2920a6d: mov    rsi,r14
    0x2920a70: mov    edx,ebp
    0x2920a72: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2920a77: mov    al,0x1
    0x2920a79: add    rsp,0x10
    0x2920a7d: pop    rbx
    0x2920a7e: pop    r14
    0x2920a80: pop    rbp
    0x2920a81: ret
    */
    xp2::unimplemented(0x2920a20);
}

// Linux XP2 RVA 0x2920a90
const char * Instance::GetName() const {
    const auto* definition = GameCore::Definitions::GetDistrictDefinitions().At(GetType());
    return definition ? definition->GetName() : "Unknown Unit";
}

Instance::Instance(Simulation::DistrictWork& work, Simulation::DistrictConstruction::World* world)
    : work(work), world(world) {}

const eastl::vector<FixedPointT<8>>& Instance::PointChanges() const { return m_aGreatPersonPointChanges.m_value; }

void Instance::ResetPointChanges(unsigned count) { m_aGreatPersonPointChanges.m_value.assign(count, FixedPoint{}); }

GameCore::Player::ComponentID Instance::GetComponentID(const GameCore::Map::Improvement::Yields& plots) const { return work.GetComponentID(plots); }

unsigned Instance::GetCityID() const { return work.GetCityID(); }

int Instance::GetType() const { return work.GetType(); }

int Instance::GetOwner(const GameCore::Map::Improvement::Yields& plots) const { return work.GetOwner(plots); }

const GameCore::Map::IInstance::Plot* Instance::GetPlot(const GameCore::Map::IInstance& map) const { return work.GetPlot(map); }

std::size_t Instance::YieldCount() const { return m_aYieldChanges.m_value.values.size(); }

const eastl::vector<AdjacencyBonusMirror>& Instance::AdjacencyMirrors() const { return m_aYieldAdjacencyMirrors.m_value; }

} // namespace GameCore::District
