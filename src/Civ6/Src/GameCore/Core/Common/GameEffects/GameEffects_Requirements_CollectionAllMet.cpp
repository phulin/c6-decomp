#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionAllMet.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "au/GameEffects/Requirements/CollectionAllMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338d00
const char * CollectionAllMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ALL_MET"; }

// Linux XP2 RVA 0x2338d10
void CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2338d20
bool CollectionAllMet::GetProgress(int& current, int& total) const {
    const auto& items = GetRequirements();
    if (items.size() == 0) {
        current = 1;
        total = 1;
    } else {
        // Nonempty collections accumulate into the incoming total.
        current = 0;
        for (const auto& item : items) {
            auto set = std::get<1>(item);
            if (!set) continue;
            int value = 0, maximum = 0;
            if (set->GetProgress(value, maximum)) {
                current += value;
                total += maximum;
            } else {
                ++total;
                if (set->IsMet()) ++current;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2338ee0
RequirementState CollectionAllMet::Test() {
    std::uint32_t count = 0;
    for (const auto& item : GetRequirements()) {
        if (!std::get<1>(item)) continue;
        const auto state = std::get<1>(item)->GetState();
        if (state == RequirementState::NotMet || state == RequirementState::NeverMet) return RequirementState::NotMet;
        ++count;
    }
    return count >= m_MinimumCount ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2338e50
bool CollectionAllMet::CollectionRequirement_OnInitialize(const RequirementParameters& params) {
    m_MinimumCount = static_cast<unsigned>(ArgumentProcessor(params).GetNumericValue("MinimumCount", 0).AsInt());
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CollectionAllMet>> autoregCollectionAllMet;
}
