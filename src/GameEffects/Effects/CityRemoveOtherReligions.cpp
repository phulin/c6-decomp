#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235f2a0
const char* CityRemoveOtherReligions::GetTypeName() { return "EFFECT_CITY_REMOVE_OTHER_RELIGIONS"; }

// Linux XP2 RVA 0x235f2b0
void CityRemoveOtherReligions::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24d33a0
CityRemoveOtherReligions::CityRemoveOtherReligions(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2433c00
CityRemoveOtherReligions::~CityRemoveOtherReligions() = default;

// Linux XP2 RVA 0x235f2c0
bool CityRemoveOtherReligions::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Amount = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235f340
bool CityRemoveOtherReligions::Apply(GameCore::City::Instance& city) {
    auto& game = data_.terrain.world.build.game;
    const auto* owner = game.grants.game.GetPlayer(city.GetOwner());
    const auto* religion = owner ? owner->GetReligion() : nullptr;
    if (!religion) return false;
    const auto keep = religion->GetReligionTypeCreated(game.religions);
    city.EditReligion().RemoveOtherReligions(keep, m_Amount);
    return true;
}

// Linux XP2 RVA 0x235f3b0
bool CityRemoveOtherReligions::Remove(GameCore::City::Instance& city) {
    auto& game = data_.terrain.world.build.game;
    const auto* owner = game.grants.game.GetPlayer(city.GetOwner());
    const auto* religion = owner ? owner->GetReligion() : nullptr;
    if (!religion) return false;
    const auto keep = religion->GetReligionTypeCreated(game.religions);
    city.EditReligion().RemoveOtherReligions(keep, static_cast<int>(0u - std::uint32_t(m_Amount)));
    return true;
}

} // namespace GameEffects::Effects
