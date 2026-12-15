#include "GameEffects/Effects/Economic.hpp"
#include "CityProductionFixture.hpp"

#include <stdexcept>

int main() {
    Simulation::Test::CityProductionFixture f;
    GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantRandomResourceProduct> factory;
    auto effect = factory.Create(f.params);
    if (std::string_view(factory.GetTypeName()) != "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT" ||
        !effect || effect->Apply(f.owner, 0) || effect->Apply(f.subject, 0) || effect->SupportsRemove() ||
        effect->Remove(f.subject, 0) || f.gameplay.GetCallCount())
        throw std::runtime_error("one-shot resource product effect defaults");
}
