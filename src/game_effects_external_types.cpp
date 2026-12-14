#include "c6/game_effects_external_types.hpp"

#include "c6/game_effects_objects_alliance.hpp"
#include "c6/game_effects_objects_congress.hpp"
#include "c6/game_effects_objects_emergency.hpp"
#include "c6/game_effects_objects_game.hpp"
#include "c6/game_effects_objects_potential_trade_route.hpp"
#include "c6/governor_effects.hpp"
#include "c6/trade_collections.hpp"

#include <stdexcept>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23ddae0
Object MakeGameObject(Objects& objects, Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<GameObject>(objects, subtype, value));
}

// Linux XP2 RVA 0x23ddea0
Object MakeCongressObject(Objects& objects) {
    return objects.pool.Share(std::make_shared<CongressObject>(objects));
}

// Linux XP2 RVA 0x233ef40
Object MakeObject(Objects& objects, Id team) {
    return objects.pool.Share(std::make_shared<TeamObject>(objects, team));
}

// Linux XP2 RVA 0x2341a20
Object MakeObject(Objects& objects, const ImprovementReference& key) {
    return objects.pool.Share(std::make_shared<ImprovementObject>(objects, key));
}

// Linux XP2 RVA 0x239e330
Object MakeObject(Objects& objects, const collections::AllianceReference& key) {
    return objects.pool.Share(std::make_shared<AllianceObject>(objects, key));
}

// Linux XP2 RVA 0x239f940
Object MakeObject(Objects& objects, governors::Governors& manager, const governors::Instance* governor,
                  Id subtype, Id value) {
    return objects.pool.Share(std::make_shared<governors::GovernorObject>(manager, governor, subtype, value));
}

// Linux XP2 RVA 0x23dde90
Object MakeObject(Objects& objects, const congress::EmergencyStore& store, map::CityManager cities,
                  congress::EmergencyStore::Key key) {
    return objects.pool.Share(std::make_shared<EmergencyObject>(objects, store, cities, key));
}

// Linux XP2 RVA 0x2938ea0
congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start) {
    return {target, type, start};
}

void BindGameObjects(EventRules& rules) {
    rules.game_object = [&objects = rules.objects](Id subtype, Id value) {
        return MakeGameObject(objects, subtype, value);
    };
}

void BindCongressObjects(EventRules& rules, congress::Manager& manager) {
    auto& objects = rules.objects;
    auto& system = rules.system;
    manager.attach_modifier = [&objects, &system](const std::string& name, const char* key,
                                                 const std::string& value, bool activate) {
        system.AttachModifier(MakeCongressObject(objects), name,
                              ModifierArguments{{key ? key : "", value}}, activate);
    };
    manager.destroy_congress_object = [&objects, &system] {
        system.ObjectDestroyed(MakeCongressObject(objects));
    };
}

void BindAllianceObjects(Objects& objects, AllianceEffects& effects) {
    effects.make_object = [&objects](const collections::AllianceReference& key) {
        return MakeObject(objects, key);
    };
}

void BindRouteObjects(Objects& objects, collections::TradeRoster& routes, trade::Manager& manager) {
    if (&routes.game != &manager) throw std::invalid_argument("inconsistent trade managers");
    routes.groups.alliance = [](const Object& owner) -> std::optional<collections::AllianceReference> {
        if (auto* value = dynamic_cast<AllianceInterface*>(owner.get())) return value->GetAlliance();
        return {};
    };
    routes.groups.emergency = [](const Object& owner) -> std::optional<congress::EmergencyStore::Key> {
        if (auto* value = dynamic_cast<EmergencyInterface*>(owner.get())) return value->GetEmergency();
        return {};
    };
    routes.groups.alliance_object = [&objects](collections::AllianceReference key) {
        return MakeObject(objects, key);
    };
    routes.active = [&objects, &manager](const trade::Route& route) {
        return objects.pool.Share(std::make_shared<TradeRouteObject>(objects, manager, route));
    };
    routes.by_city = [&objects, &manager](trade::CityID from, trade::CityID to) {
        return objects.pool.Share(std::make_shared<TradeRouteObject>(objects, manager, from, to));
    };
    routes.potential = [&objects, &manager](trade::CityID from, trade::CityID to) {
        return objects.pool.Share(std::make_shared<PotentialTradeRouteObject>(objects, manager, from, to));
    };
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::PlotGoodyHutReference
// XP2 pending 0x23de1d0
GameEffects::PlotGoodyHutReference::PlotGoodyHutReference() {
    /* XP2 assembly
    0x23de1d0: mov    QWORD PTR [rdi],0x0
    0x23de1d7: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x23de1de: ret
    */
    throw "TODO: reconstruct 0x23de1d0";
}
// XP2 pending 0x23de1e0
GameEffects::PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    /* XP2 assembly
    0x23de1e0: mov    QWORD PTR [rdi],rsi
    0x23de1e3: mov    DWORD PTR [rdi+0x8],edx
    0x23de1e6: ret
    */
    throw "TODO: reconstruct 0x23de1e0";
}
// XP2 pending 0x242f410
GameEffects::PlotGoodyHutReference GameEffects::PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility) {
    /* XP2 assembly
    0x242f410: sub    rsp,0x18
    0x242f414: mov    eax,esi
    0x242f416: mov    rcx,rdi
    0x242f419: lea    rdi,[rsp+0x8]
    0x242f41e: mov    rsi,rcx
    0x242f421: mov    edx,eax
    0x242f423: call   1f82070 <GameEffects::PlotGoodyHutReference::PlotGoodyHutReference(GameCore::Map::Plot::Instance const*, GameCore::GoodyHutTypes)@plt>
    0x242f428: mov    rax,QWORD PTR [rsp+0x8]
    0x242f42d: mov    edx,DWORD PTR [rsp+0x10]
    0x242f431: add    rsp,0x18
    0x242f435: ret
    */
    throw "TODO: reconstruct 0x242f410";
}
// XP2 pending 0x23de1f0
bool GameEffects::PlotGoodyHutReference::operator==(const GameEffects::PlotGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de1f0: mov    rax,QWORD PTR [rsi]
    0x23de1f3: cmp    rax,QWORD PTR [rdi]
    0x23de1f6: je     23de1fb
    0x23de1f8: xor    eax,eax
    0x23de1fa: ret
    0x23de1fb: mov    eax,DWORD PTR [rsi+0x8]
    0x23de1fe: cmp    eax,DWORD PTR [rdi+0x8]
    0x23de201: sete   al
    0x23de204: ret
    */
    throw "TODO: reconstruct 0x23de1f0";
}
// XP2 pending 0x23de210
bool GameEffects::PlotGoodyHutReference::operator<(const GameEffects::PlotGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de210: push   r14
    0x23de212: push   rbx
    0x23de213: push   rax
    0x23de214: mov    r14,rsi
    0x23de217: mov    rbx,rdi
    0x23de21a: mov    rdi,QWORD PTR [rbx]
    0x23de21d: mov    rsi,QWORD PTR [r14]
    0x23de220: call   1e4f140 <bool GameEffects::Index_LessThan<GameCore::Map::Plot::Instance>(GameCore::Map::Plot::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x23de225: test   al,al
    0x23de227: je     23de235
    0x23de229: mov    eax,DWORD PTR [rbx+0x8]
    0x23de22c: cmp    eax,DWORD PTR [r14+0x8]
    0x23de230: setl   al
    0x23de233: jmp    23de237
    0x23de235: xor    eax,eax
    0x23de237: add    rsp,0x8
    0x23de23b: pop    rbx
    0x23de23c: pop    r14
    0x23de23e: ret
    */
    throw "TODO: reconstruct 0x23de210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::UnitGoodyHutReference
// XP2 pending 0x23de160
GameEffects::UnitGoodyHutReference::UnitGoodyHutReference() {
    /* XP2 assembly
    0x23de160: mov    QWORD PTR [rdi],0x0
    0x23de167: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x23de16e: ret
    */
    throw "TODO: reconstruct 0x23de160";
}
// XP2 pending 0x23de170
GameEffects::UnitGoodyHutReference::UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody) {
    /* XP2 assembly
    0x23de170: mov    QWORD PTR [rdi],rsi
    0x23de173: mov    DWORD PTR [rdi+0x8],edx
    0x23de176: ret
    */
    throw "TODO: reconstruct 0x23de170";
}
// XP2 pending 0x242f330
GameEffects::UnitGoodyHutReference GameEffects::UnitGoodyHutReference::Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility) {
    /* XP2 assembly
    0x242f330: sub    rsp,0x18
    0x242f334: mov    eax,esi
    0x242f336: mov    rcx,rdi
    0x242f339: lea    rdi,[rsp+0x8]
    0x242f33e: mov    rsi,rcx
    0x242f341: mov    edx,eax
    0x242f343: call   1ebf930 <GameEffects::UnitGoodyHutReference::UnitGoodyHutReference(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)@plt>
    0x242f348: mov    rax,QWORD PTR [rsp+0x8]
    0x242f34d: mov    edx,DWORD PTR [rsp+0x10]
    0x242f351: add    rsp,0x18
    0x242f355: ret
    */
    throw "TODO: reconstruct 0x242f330";
}
// XP2 pending 0x23de180
bool GameEffects::UnitGoodyHutReference::operator==(const GameEffects::UnitGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de180: mov    rax,QWORD PTR [rsi]
    0x23de183: cmp    rax,QWORD PTR [rdi]
    0x23de186: je     23de18b
    0x23de188: xor    eax,eax
    0x23de18a: ret
    0x23de18b: mov    eax,DWORD PTR [rsi+0x8]
    0x23de18e: cmp    eax,DWORD PTR [rdi+0x8]
    0x23de191: sete   al
    0x23de194: ret
    */
    throw "TODO: reconstruct 0x23de180";
}
// XP2 pending 0x23de1a0
bool GameEffects::UnitGoodyHutReference::operator<(const GameEffects::UnitGoodyHutReference & other) const {
    /* XP2 assembly
    0x23de1a0: push   r14
    0x23de1a2: push   rbx
    0x23de1a3: push   rax
    0x23de1a4: mov    r14,rsi
    0x23de1a7: mov    rbx,rdi
    0x23de1aa: mov    rdi,QWORD PTR [rbx]
    0x23de1ad: mov    rsi,QWORD PTR [r14]
    0x23de1b0: call   1f82de0 <bool GameEffects::ComponentID_LessThan<GameCore::Unit::Instance>(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x23de1b5: test   al,al
    0x23de1b7: je     23de1c5
    0x23de1b9: mov    eax,DWORD PTR [rbx+0x8]
    0x23de1bc: cmp    eax,DWORD PTR [r14+0x8]
    0x23de1c0: setl   al
    0x23de1c3: jmp    23de1c7
    0x23de1c5: xor    eax,eax
    0x23de1c7: add    rsp,0x8
    0x23de1cb: pop    rbx
    0x23de1cc: pop    r14
    0x23de1ce: ret
    */
    throw "TODO: reconstruct 0x23de1a0";
}
#endif // XP2 scaffold
