#include "GameEffects/Requirements/CollectionCountGreaterThan.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "au/GameEffects/Requirements/CollectionCountGreaterThan.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23393e0
const char * CollectionCountGreaterThan::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_GREATERTHAN"; }

// Linux XP2 RVA 0x23393f0
void CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2339490
RequirementState CollectionCountGreaterThan::Test() {
    int count = 0;
    for (const auto& item : GetRequirements()) {
        auto set = std::get<1>(item);
        if (!set || set->IsMet()) ++count;
    }
    return count > m_Count ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2339400
bool CollectionCountGreaterThan::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_Count = ArgumentProcessor(params).GetNumericValue("Count", 0).AsInt();
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CollectionCountGreaterThan.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountGreaterThan>> autoregCollectionCountGreaterThan;
}
