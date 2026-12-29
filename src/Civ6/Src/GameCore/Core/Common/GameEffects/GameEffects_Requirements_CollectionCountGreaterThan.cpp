#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionCountGreaterThan.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountGreaterThan>> autoregCollectionCountGreaterThan;
}
