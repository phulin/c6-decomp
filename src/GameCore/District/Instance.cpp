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
    /* XP2 assembly
    0x291e300: push   r14
    0x291e302: push   rbx
    0x291e303: push   rax
    0x291e304: mov    rbx,rdi
    0x291e307: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x291e30c: mov    rdi,rax
    0x291e30f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x291e314: test   rax,rax
    0x291e317: je     291e337
    0x291e319: mov    rdi,rsp
    0x291e31c: mov    rsi,rax
    0x291e31f: call   1f891f0 <GameEffects::Validation::Validation(GameEffects::Instance&)@plt>
    0x291e324: mov    rdi,rsp
    0x291e327: mov    rsi,rbx
    0x291e32a: call   1f93210 <GameEffects::Validation::Check_NoDistrictReferences(GameCore::District::Instance*)@plt>
    0x291e32f: mov    rdi,rsp
    0x291e332: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e337: lea    rdi,[rbx+0x468]
    0x291e33e: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e343: lea    rdi,[rbx+0x450]
    0x291e34a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e34f: lea    rdi,[rbx+0x438]
    0x291e356: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e35b: lea    rdi,[rbx+0x420]
    0x291e362: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e367: lea    rdi,[rbx+0x408]
    0x291e36e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e373: lea    rdi,[rbx+0x3f0]
    0x291e37a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e37f: lea    rdi,[rbx+0x3d8]
    0x291e386: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e38b: lea    rdi,[rbx+0x370]
    0x291e392: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e397: lea    rdi,[rbx+0x358]
    0x291e39e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3a3: lea    rdi,[rbx+0x340]
    0x291e3aa: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3af: lea    rdi,[rbx+0x328]
    0x291e3b6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3bb: lea    rdi,[rbx+0x310]
    0x291e3c2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3c7: lea    rdi,[rbx+0x2e0]
    0x291e3ce: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3d3: lea    rdi,[rbx+0x2b0]
    0x291e3da: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3df: lea    rdi,[rbx+0x298]
    0x291e3e6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3eb: lea    rdi,[rbx+0x280]
    0x291e3f2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3f7: lea    rdi,[rbx+0x268]
    0x291e3fe: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e403: lea    rdi,[rbx+0x250]
    0x291e40a: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e40f: lea    rdi,[rbx+0x238]
    0x291e416: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e41b: lea    rdi,[rbx+0x220]
    0x291e422: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e427: lea    rdi,[rbx+0x1f0]
    0x291e42e: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e433: lea    rdi,[rbx+0x1c0]
    0x291e43a: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e43f: lea    rdi,[rbx+0x190]
    0x291e446: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e44b: lea    rdi,[rbx+0x160]
    0x291e452: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e457: lea    rdi,[rbx+0x130]
    0x291e45e: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e463: lea    rdi,[rbx+0x100]
    0x291e46a: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e46f: lea    rdi,[rbx+0xe8]
    0x291e476: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e47b: lea    rdi,[rbx+0xd0]
    0x291e482: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e487: lea    rdi,[rbx+0xb8]
    0x291e48e: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e493: lea    rdi,[rbx+0x98]
    0x291e49a: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e49f: mov    rdi,rbx
    0x291e4a2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e4a7: add    rsp,0x8
    0x291e4ab: pop    rbx
    0x291e4ac: pop    r14
    0x291e4ae: ret
    0x291e4af: mov    r14,rax
    0x291e4b2: mov    rdi,rsp
    0x291e4b5: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e4ba: jmp    291e4c1
    0x291e4bc: jmp    291e4be
    0x291e4be: mov    r14,rax
    0x291e4c1: lea    rdi,[rbx+0x468]
    0x291e4c8: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e4cd: lea    rdi,[rbx+0x450]
    0x291e4d4: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4d9: lea    rdi,[rbx+0x438]
    0x291e4e0: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4e5: lea    rdi,[rbx+0x420]
    0x291e4ec: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4f1: lea    rdi,[rbx+0x408]
    0x291e4f8: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4fd: lea    rdi,[rbx+0x3f0]
    0x291e504: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e509: lea    rdi,[rbx+0x3d8]
    0x291e510: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e515: lea    rdi,[rbx+0x370]
    0x291e51c: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e521: lea    rdi,[rbx+0x358]
    0x291e528: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e52d: lea    rdi,[rbx+0x340]
    0x291e534: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e539: lea    rdi,[rbx+0x328]
    0x291e540: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e545: lea    rdi,[rbx+0x310]
    0x291e54c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e551: lea    rdi,[rbx+0x2e0]
    0x291e558: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e55d: lea    rdi,[rbx+0x2b0]
    0x291e564: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e569: lea    rdi,[rbx+0x298]
    0x291e570: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e575: lea    rdi,[rbx+0x280]
    0x291e57c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e581: lea    rdi,[rbx+0x268]
    0x291e588: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e58d: lea    rdi,[rbx+0x250]
    0x291e594: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e599: lea    rdi,[rbx+0x238]
    0x291e5a0: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5a5: lea    rdi,[rbx+0x220]
    0x291e5ac: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5b1: lea    rdi,[rbx+0x1f0]
    0x291e5b8: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5bd: lea    rdi,[rbx+0x1c0]
    0x291e5c4: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5c9: lea    rdi,[rbx+0x190]
    0x291e5d0: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5d5: lea    rdi,[rbx+0x160]
    0x291e5dc: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5e1: lea    rdi,[rbx+0x130]
    0x291e5e8: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5ed: lea    rdi,[rbx+0x100]
    0x291e5f4: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5f9: lea    rdi,[rbx+0xe8]
    0x291e600: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e605: lea    rdi,[rbx+0xd0]
    0x291e60c: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e611: lea    rdi,[rbx+0xb8]
    0x291e618: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e61d: lea    rdi,[rbx+0x98]
    0x291e624: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e629: mov    rdi,rbx
    0x291e62c: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e631: mov    rdi,r14
    0x291e634: call   1fcd1f0 <__clang_call_terminate>
    */
    // Member destruction releases the registered fields before the archive.
    // GameEffects::Validation::Check_NoDistrictReferences is still pending.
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

// XP2 pending 0x2920a90
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2920a90: push   rax
    0x2920a91: call   1f017b0 <GameCore::District::Instance::GetDefinition() const@plt>
    0x2920a96: test   rax,rax
    0x2920a99: je     2920aa4
    0x2920a9b: mov    rdi,rax
    0x2920a9e: pop    rax
    0x2920a9f: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2920aa4: lea    rax,[rip+0x584844]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x2920aab: pop    rcx
    0x2920aac: ret
    */
    xp2::unimplemented(0x2920a90);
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
