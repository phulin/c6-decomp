#include "GameEffects/Requirements/CollectionAllMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Memory/Allocator.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338d00
const char * CollectionAllMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ALL_MET"; }

// Linux XP2 RVA 0x2338d10
void CollectionAllMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2338d20
bool CollectionAllMet::GetProgress(int& current, int& total) const {
    const auto& items = GetRequirements();
    if (items.empty()) {
        current = total = 1;
        return true;
    }
    // Nonempty collections accumulate into the incoming total.
    current = 0;
    for (const auto& item : items) {
        auto set = std::get<1>(item);
        if (!set) continue;
        int value = 0, maximum = 0;
        if (set->GetProgress(value, maximum)) {
            current = static_cast<int>(static_cast<unsigned>(current) + value);
            total = static_cast<int>(static_cast<unsigned>(total) + maximum);
        } else {
            total = static_cast<int>(static_cast<unsigned>(total) + 1);
            if (set->IsMet()) current = static_cast<int>(static_cast<unsigned>(current) + 1);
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
