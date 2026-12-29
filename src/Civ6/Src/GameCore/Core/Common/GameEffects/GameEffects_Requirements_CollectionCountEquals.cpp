#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionCountEquals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "au/GameEffects/Requirements/CollectionCountEquals.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2339270
const char * CollectionCountEquals::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_EQUALS"; }

// Linux XP2 RVA 0x2339280
void CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23393d0
bool CollectionCountEquals::GetProgress(int &, int &) const { return false; }

// Linux XP2 RVA 0x2339320
RequirementState CollectionCountEquals::Test() {
    int count = 0;
    for (const auto& item : GetRequirements()) {
        auto set = std::get<1>(item);
        if (!set || set->IsMet()) ++count;
    }
    return count == m_Count ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2339290
bool CollectionCountEquals::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_Count = ArgumentProcessor(params).GetNumericValue("Count", 0).AsInt();
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionCountEquals>> autoregCollectionCountEquals;
}
