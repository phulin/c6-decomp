#include "GameEffects/Effects/Economic.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <iterator>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eda0
std::string_view CityGrantRandomResourceProduct::GetTypeName() {
    return "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT";
}

// Linux XP2 RVA 0x20dfe20
Simulation::Monopolies::Int CityGrantRandomResourceProduct::GetDefinitionIndex(const GameEffects::ArgumentProcessor& args,
                                                        std::string_view key, Simulation::Monopolies::Int fallback) const {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    const auto& resources = manager.world->yields.defs.resources;
    for (Simulation::Monopolies::Int i = 0; i < std::ssize(resources); ++i)
        if (resources[i].name == type) return i;
    return fallback;
}

// Linux XP2 RVA 0x235edf0
bool CityGrantRandomResourceProduct::Initialize(const Simulation::Modifiers::Definition& definition) {
    resource = GetDefinitionIndex(GameEffects::ArgumentProcessor(definition, context), "ResourceType", -1);
    return true;
}

bool CityGrantRandomResourceProduct::Apply(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const GameEffects::Objects::City*>(object.get());
    const auto* city = subject ? subject->GetCity() : nullptr;
    return Apply(city ? manager.cities->Find(city->key) : nullptr);
}

// Linux XP2 RVA 0x235ee60
bool CityGrantRandomResourceProduct::Apply(GameCore::City::Instance* city) {
    if (city && resource != -1) manager.GrantRandomProduct(city->GetOwner(), city, resource);
    return false;
}

// Linux XP2 RVA 0x235eea0
bool CityGrantRandomResourceProduct::Remove(const Simulation::Modifiers::Object&) { return false; }

// Linux XP2 RVA 0x235eeb0
bool CityGrantRandomResourceProduct::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235edb0
void CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("ResourceType")
        .Description("The type of Resource the product is made from.")
        .ArgumentType("text")
        .IsRequired();
}

// XP2 pending 0x24d2510
void CityGrantRandomResourceProduct::Construct() {
    /* XP2 assembly
    0x24d2510: push   rbx
    0x24d2511: mov    rbx,rdi
    0x24d2514: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d2519: mov    rax,QWORD PTR [rip+0x1635850]        # 3b07d70 <vtable for GameEffects::Effects::CityGrantRandomResourceProduct+0xc21b8>
    0x24d2520: add    rax,0x10
    0x24d2524: mov    QWORD PTR [rbx],rax
    0x24d2527: pop    rbx
    0x24d2528: ret
    */
    ::xp2::unimplemented(0x24d2510);
}

} // namespace GameEffects::Effects
