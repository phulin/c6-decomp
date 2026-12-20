#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"

#include "GameCore/Map/Terrain/Builder.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c370
const char* AdjustValidFeaturesWonders::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_WONDERS"; }

// Linux XP2 RVA 0x235c380
void AdjustValidFeaturesWonders::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24cc640
AdjustValidFeaturesWonders::AdjustValidFeaturesWonders(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2433860
AdjustValidFeaturesWonders::~AdjustValidFeaturesWonders() = default;

// Linux XP2 RVA 0x235c390
bool AdjustValidFeaturesWonders::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Feature = GameCore::FeatureTypes(-1);
    std::string type;
    if (args.TryGetValue("FeatureType", type)) {
        for (const auto& row : data_.terrain.world.build.yields.defs.features) {
            if (type != row.GetTypeName()) continue;
            m_Feature = GameCore::FeatureTypes(row.GetCollectionIndex());
            break;
        }
    }
    return true;
}

// Linux XP2 RVA 0x235c400
bool AdjustValidFeaturesWonders::Apply(GameCore::City::Instance& city) {
    city.EditBuildQueue().SetModifierValidFeatureWonders(int(m_Feature), true);
    return true;
}

// Linux XP2 RVA 0x235c420
bool AdjustValidFeaturesWonders::Remove(GameCore::City::Instance& city) {
    city.EditBuildQueue().SetModifierValidFeatureWonders(int(m_Feature), false);
    return true;
}

} // namespace GameEffects::Effects
