#include "GameEffects/Requirements/CollectionAnyMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "au/GameEffects/Requirements/CollectionAnyMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338f50
const char * CollectionAnyMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ANY_MET"; }

// Linux XP2 RVA 0x2338f60
void CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2338f70
bool CollectionAnyMet::GetProgress(int& current, int& total) const {
    const auto& items = GetRequirements();
    if (items.size() == 0) {
        current = 1;
        total = 1;
        return true;
    }
    current = 0;
    total = 0;
    double best = -1.0;
    for (const auto& item : items) {
        auto set = std::get<1>(item);
        int value = 0, maximum = 0;
        if (!set->GetProgress(value, maximum)) {
            maximum = 1;
            if (set->IsMet()) value = 1;
        }
        if (maximum <= 0) continue;
        const double ratio = double(value) / maximum;
        if (ratio > best) {
            current = value;
            total = maximum;
            best = ratio;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23390c0
RequirementState CollectionAnyMet::Test() {
    for (const auto& item : GetRequirements()) {
        const auto& set = std::get<1>(item);
        if (!set || set->IsMet()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CollectionAnyMet.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAnyMet>> autoregCollectionAnyMet;
}
