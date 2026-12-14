#include "c6/world_effects.hpp"

#include "c6/archaeology.hpp"
#include "c6/climate.hpp"
#include "c6/diplomacy.hpp"
#include "c6/production_commands.hpp"
#include "c6/terrain.hpp"

#include <stdexcept>

namespace c6::modifiers {

std::optional<EffectFactory> WorldBindings::Factory(std::uint32_t type, std::string_view name) {
    if (name == TriggerGameMechanic::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<TriggerGameMechanic>(*this); });
    if (name == AdjustPlayerUnitDistrictPercent::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<AdjustPlayerUnitDistrictPercent>(*this); });
    if (name == PlayerAdjustYieldFromDelegations::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<PlayerAdjustYieldFromDelegations>(*this); });
    if (name == PlayerAdjustYieldFromEmbassies::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<PlayerAdjustYieldFromEmbassies>(*this); });
    if (name == ExploreEntireMap::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<ExploreEntireMap>(*this); });
    if (name == AddSequesteredCarbon::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<AddSequesteredCarbon>(*this); });
    if (name == MapRemoveCliffsInDirection::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<MapRemoveCliffsInDirection>(*this); });
    return {};
}

// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const Object& object) {
    auto* game = data_.archaeology(object);
    return game && Apply(*game);
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const Object& object) {
    auto* game = data_.archaeology(object);
    return game && Remove(*game);
}

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2371a60
std::string_view TriggerGameMechanic::GetTypeName() { return "EFFECT_TRIGGER_GAME_MECHANIC"; }

// Linux XP2 RVA 0x2371aa0
bool TriggerGameMechanic::Initialize(const Definition& def) {
    name_ = ArgumentProcessor(def, context).GetStringValue("MechanicName", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2371b50
bool TriggerGameMechanic::Apply(Game& game) {
    if (name_ == "GenerateLandAntiquities") game.GenerateLandSites();
    else if (name_ == "GenerateSeaAntiquities") game.GenerateNavalSites();
    else return false;
    return true;
}

// Linux XP2 RVA 0x2371bc0
bool TriggerGameMechanic::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2371bd0
bool TriggerGameMechanic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const Object& object) {
    const auto* player = data_.player(object);
    return player && Apply(*player);
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const Object& object) {
    const auto* player = data_.player(object);
    return player && Remove(*player);
}

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(const Player&) { return false; }

// Linux XP2 RVA 0x2351da0
std::string_view AdjustPlayerUnitDistrictPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_DISTRICT_PERCENT"; }

// Linux XP2 RVA 0x2351dc0
bool AdjustPlayerUnitDistrictPercent::Initialize(const Definition& def) {
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2351e40
bool AdjustPlayerUnitDistrictPercent::Apply(const Player& player) {
    if (!data_.production) throw std::logic_error("unbound production commands");
    data_.production->players[player.GetID()].EditUnitModifiedDistrictPercent(amount_);
    return true;
}

// Linux XP2 RVA 0x2351e60
bool AdjustPlayerUnitDistrictPercent::Remove(const Player& player) {
    if (!data_.production) throw std::logic_error("unbound production commands");
    data_.production->players[player.GetID()].EditUnitModifiedDistrictPercent(-amount_);
    return true;
}

namespace {
diplomacy::PlayerDiplomacy& diplomacy_for(WorldBindings& bindings, const initialization::Player& player) {
    auto& game = bindings.terrain.world.build.game.grants.game;
    auto* diplomacy = game.players.at(player.GetID()).EditDiplomacy();
    if (!diplomacy) throw std::logic_error("unbound diplomacy");
    return *diplomacy;
}
} // namespace

// Linux XP2 RVA 0x2370340
std::string_view PlayerAdjustYieldFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x2370360
bool PlayerAdjustYieldFromDelegations::Initialize(const Definition& def) {
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    yield_ = args.GetYieldIndex("YieldType", data_.yield_types, -1);
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2370420
bool PlayerAdjustYieldFromDelegations::Apply(const Player& player) {
    diplomacy_for(data_, player).ChangeYieldPerDelegation(amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370440
bool PlayerAdjustYieldFromDelegations::Remove(const Player& player) {
    diplomacy_for(data_, player).ChangeYieldPerDelegation(-amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370460
std::string_view PlayerAdjustYieldFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x2370480
bool PlayerAdjustYieldFromEmbassies::Initialize(const Definition& def) {
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    yield_ = args.GetYieldIndex("YieldType", data_.yield_types, -1);
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2370540
bool PlayerAdjustYieldFromEmbassies::Apply(const Player& player) {
    diplomacy_for(data_, player).ChangeYieldPerEmbassy(amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370560
bool PlayerAdjustYieldFromEmbassies::Remove(const Player& player) {
    diplomacy_for(data_, player).ChangeYieldPerEmbassy(-amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2369810
std::string_view ExploreEntireMap::GetTypeName() { return "EFFECT_EXPLORE_ENTIRE_MAP"; }

// Linux XP2 RVA 0x2369830
bool ExploreEntireMap::Apply(const Player& player) {
    data_.terrain.world.visibility.RevealAllPlots(player.GetID());
    return false;
}

// Linux XP2 RVA 0x2369860
bool ExploreEntireMap::Remove(const Player&) { return false; }

// Linux XP2 RVA 0x2369870
bool ExploreEntireMap::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23ccbd0
std::string_view AddSequesteredCarbon::GetTypeName() { return "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON"; }

// Linux XP2 RVA 0x23ccbf0
bool AddSequesteredCarbon::Initialize(const Definition& def) {
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ccc70
bool AddSequesteredCarbon::Apply(const Player& player) {
    const Id id = player.GetID();
    data_.climate.SequesterCarbon(id, amount_, data_.terrain.world.build.game.grants.game.IsMajor(id));
    return true;
}

// Linux XP2 RVA 0x23cccb0
bool AddSequesteredCarbon::Remove(const Player&) { return false; }

// Linux XP2 RVA 0x236fc00
PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y) {
    const Id q = Hexspace::PlotXToX(origin) + Hexspace::Direction::X(direction) * distance;
    const Id y = origin.y + Hexspace::Direction::Y(direction) * distance;
    return {Map::CoordRange(Hexspace::XToPlotX(q, y), width, wrap_x), Map::CoordRange(y, height, wrap_y)};
}

// Linux XP2 RVA 0x236f940
std::string_view MapRemoveCliffsInDirection::GetTypeName() { return "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION"; }

// Linux XP2 RVA 0x236f960
bool MapRemoveCliffsInDirection::Initialize(const Definition& def) {
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    radius_ = args.GetNumericValue("Radius", 0) >> 8;
    directions_ = 0x3f;
    return true;
}

// Linux XP2 RVA 0x236f9f0
bool MapRemoveCliffsInDirection::Apply(const Object& object) {
    const auto* origin = data_.plot(object);
    if (!origin) return true;
    auto& builder = data_.terrain;
    const auto& rules = builder.world.build.yields;
    const auto& map = rules.map;
    const auto first_land = [&](Id direction) -> const Map::Plot* {
        for (Id distance = 1; distance <= radius_; ++distance) {
            const auto coord = GetAdjacentPlotAtDistance(origin->GetLocation(), direction, distance,
                map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
            const auto* plot = map.GetPlot(coord);
            if (!plot || !rules.plots.at(plot->index).IsWater(rules.defs)) return plot;
        }
        return nullptr;
    };
    for (Id direction = 0; direction < 6; ++direction) {
        if (!(directions_ & (1u << direction))) continue;
        const Id back = Hexspace::Direction::TurnAround(direction);
        const auto* bank = first_land(direction);
        if (!bank) continue;
        const auto it = builder.edges.find(bank->index);
        if (it == builder.edges.end() || !(it->second.cliff_crossings & (1 << back))) continue;
        if (first_land(back)) builder.SetCliffOnEdge(bank, back, false);
    }
    return true;
}

// Linux XP2 RVA 0x236fc90
bool MapRemoveCliffsInDirection::Remove(const Object&) { return false; }

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::AddSequesteredCarbon
// XP2 pending 0x24372e0
c6::modifiers::AddSequesteredCarbon::~AddSequesteredCarbon() {
    /* XP2 assembly
    0x24372e0: push   rbx
    0x24372e1: mov    rbx,rdi
    0x24372e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24372e9: mov    rdi,rbx
    0x24372ec: pop    rbx
    0x24372ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24372e0";
}
// XP2 pending 0x25e23a0
c6::modifiers::AddSequesteredCarbon::AddSequesteredCarbon() {
    /* XP2 assembly
    0x25e23a0: push   rbx
    0x25e23a1: mov    rbx,rdi
    0x25e23a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e23a9: mov    rax,QWORD PTR [rip+0x152b620]        # 3b0d9d0 <vtable for GameEffects::Effects::AddSequesteredCarbon+0xb5e38>
    0x25e23b0: add    rax,0x10
    0x25e23b4: mov    QWORD PTR [rbx],rax
    0x25e23b7: pop    rbx
    0x25e23b8: ret
    */
    throw "TODO: reconstruct 0x25e23a0";
}
// XP2 pending 0x23ccbe0
void c6::modifiers::AddSequesteredCarbon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccbe0: ret
    */
    throw "TODO: reconstruct 0x23ccbe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ExploreEntireMap
// XP2 pending 0x2434300
c6::modifiers::ExploreEntireMap::~ExploreEntireMap() {
    /* XP2 assembly
    0x2434300: push   rbx
    0x2434301: mov    rbx,rdi
    0x2434304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434309: mov    rdi,rbx
    0x243430c: pop    rbx
    0x243430d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434300";
}
// XP2 pending 0x24e1440
c6::modifiers::ExploreEntireMap::ExploreEntireMap() {
    /* XP2 assembly
    0x24e1440: push   rbx
    0x24e1441: mov    rbx,rdi
    0x24e1444: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e1449: mov    rax,QWORD PTR [rip+0x162d6c0]        # 3b0eb10 <vtable for GameEffects::Effects::ExploreEntireMap+0xc7148>
    0x24e1450: add    rax,0x10
    0x24e1454: mov    QWORD PTR [rbx],rax
    0x24e1457: pop    rbx
    0x24e1458: ret
    */
    throw "TODO: reconstruct 0x24e1440";
}
// XP2 pending 0x2369820
void c6::modifiers::ExploreEntireMap::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369820: ret
    */
    throw "TODO: reconstruct 0x2369820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GameEffect
// XP2 pending 0x248d020
c6::modifiers::GameEffect::GameEffect() {
    /* XP2 assembly
    0x248d020: push   rbx
    0x248d021: mov    rbx,rdi
    0x248d024: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x248d029: mov    rax,QWORD PTR [rip+0x168b758]        # 3b18788 <vtable for GameEffects::Effects::GameEffect+0xd0d20>
    0x248d030: add    rax,0x10
    0x248d034: mov    QWORD PTR [rbx],rax
    0x248d037: pop    rbx
    0x248d038: ret
    */
    throw "TODO: reconstruct 0x248d020";
}
// XP2 pending 0x2434320
c6::modifiers::GameEffect::~GameEffect() {
    /* XP2 assembly
    0x2434320: ud2
    */
    throw "TODO: reconstruct 0x2434320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::MapRemoveCliffsInDirection
// XP2 pending 0x24f4bb0
c6::modifiers::MapRemoveCliffsInDirection::MapRemoveCliffsInDirection() {
    /* XP2 assembly
    0x24f4bb0: push   rbx
    0x24f4bb1: mov    rbx,rdi
    0x24f4bb4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24f4bb9: mov    rax,QWORD PTR [rip+0x1613860]        # 3b08420 <vtable for GameEffects::Effects::MapRemoveCliffsInDirection+0xbe698>
    0x24f4bc0: add    rax,0x10
    0x24f4bc4: mov    QWORD PTR [rbx],rax
    0x24f4bc7: pop    rbx
    0x24f4bc8: ret
    */
    throw "TODO: reconstruct 0x24f4bb0";
}
// XP2 pending 0x2434b40
c6::modifiers::MapRemoveCliffsInDirection::~MapRemoveCliffsInDirection() {
    /* XP2 assembly
    0x2434b40: push   rbx
    0x2434b41: mov    rbx,rdi
    0x2434b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b49: mov    rdi,rbx
    0x2434b4c: pop    rbx
    0x2434b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434b40";
}
// XP2 pending 0x236f950
void c6::modifiers::MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f950: ret
    */
    throw "TODO: reconstruct 0x236f950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerEffect
// XP2 pending 0x2468a90
c6::modifiers::PlayerEffect::PlayerEffect() {
    /* XP2 assembly
    0x2468a90: push   rbx
    0x2468a91: mov    rbx,rdi
    0x2468a94: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468a99: mov    rax,QWORD PTR [rip+0x16b4048]        # 3b1cae8 <vtable for GameEffects::Effects::PlayerEffect+0xd24b0>
    0x2468aa0: add    rax,0x10
    0x2468aa4: mov    QWORD PTR [rbx],rax
    0x2468aa7: pop    rbx
    0x2468aa8: ret
    */
    throw "TODO: reconstruct 0x2468a90";
}
// XP2 pending 0x2434d00
c6::modifiers::PlayerEffect::~PlayerEffect() {
    /* XP2 assembly
    0x2434d00: ud2
    */
    throw "TODO: reconstruct 0x2434d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TriggerGameMechanic
// XP2 pending 0x2434de0
c6::modifiers::TriggerGameMechanic::~TriggerGameMechanic() {
    /* XP2 assembly
    0x2434de0: push   rbx
    0x2434de1: mov    rbx,rdi
    0x2434de4: mov    rax,QWORD PTR [rip+0x16d75d5]        # 3b0c3c0 <vtable for GameEffects::Effects::TriggerGameMechanic+0xc19e8>
    0x2434deb: add    rax,0x10
    0x2434def: mov    QWORD PTR [rbx],rax
    0x2434df2: lea    rdi,[rbx+0x8]
    0x2434df6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2434dfb: mov    rdi,rbx
    0x2434dfe: pop    rbx
    0x2434dff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2434de0";
}
// XP2 pending 0x2434e10
c6::modifiers::TriggerGameMechanic::~TriggerGameMechanic() {
    /* XP2 assembly
    0x2434e10: push   rbx
    0x2434e11: mov    rbx,rdi
    0x2434e14: call   1f910c0 <GameEffects::Effects::TriggerGameMechanic::~TriggerGameMechanic()@plt>
    0x2434e19: mov    rdi,rbx
    0x2434e1c: pop    rbx
    0x2434e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434e10";
}
// XP2 pending 0x24fb2f0
c6::modifiers::TriggerGameMechanic::TriggerGameMechanic() {
    /* XP2 assembly
    0x24fb2f0: push   r14
    0x24fb2f2: push   rbx
    0x24fb2f3: push   rax
    0x24fb2f4: mov    rbx,rdi
    0x24fb2f7: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x24fb2fc: mov    rax,QWORD PTR [rip+0x16110bd]        # 3b0c3c0 <vtable for GameEffects::Effects::TriggerGameMechanic+0xc19e8>
    0x24fb303: add    rax,0x10
    0x24fb307: mov    QWORD PTR [rbx],rax
    0x24fb30a: lea    rdi,[rbx+0x8]
    0x24fb30e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x24fb313: add    rsp,0x8
    0x24fb317: pop    rbx
    0x24fb318: pop    r14
    0x24fb31a: ret
    0x24fb31b: mov    r14,rax
    0x24fb31e: mov    rdi,rbx
    0x24fb321: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24fb326: mov    rdi,r14
    0x24fb329: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24fb2f0";
}
// XP2 pending 0x2371a70
void c6::modifiers::TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2371a70: push   rax
    0x2371a71: lea    rsi,[rip+0xb29e5f]        # 2e9b8d7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x61a7>
    0x2371a78: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2371a7d: lea    rsi,[rip+0xc0dfd9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x2371a84: mov    rdi,rax
    0x2371a87: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2371a8c: mov    rdi,rax
    0x2371a8f: pop    rax
    0x2371a90: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2371a70";
}
#endif // XP2 scaffold
