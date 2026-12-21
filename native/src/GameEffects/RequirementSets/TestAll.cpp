#include "GameEffects/RequirementSets/TestAll.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x23376c0
const char * TestAll::GetTypeName() { return "REQUIREMENTSET_TEST_ALL"; }

// Linux XP2 RVA 0x23376d0
void TestAll::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Test All");
    info.Description("This requirement set is met if *all* of the inner requirements are met.");
}

// Linux XP2 RVA 0x2337720
bool TestAll::GetProgress(int & current, int & total) const {
    if (IsMet()) {
        current = total = 1;
        return true;
    }
    const auto& members = GetRequirements();
    current = 0;
    if (members.empty()) {
        total = 1;
        return true;
    }
    total = 0;
    if (members.size() == 1) {
        return members.front()->GetProgress(current, total);
    }
    for (const auto& member : members) {
        const auto weight = member->GetDefinition()->GetProgressWeight();
        std::int32_t value = 0, maximum = 0;
        if (weight > 0 && member->GetProgress(value, maximum)) {
            const auto factor = static_cast<std::uint32_t>(weight);
            const double percent = maximum ? static_cast<double>(value) / maximum * 100.0
                                           : -2147483648.0;
            const int truncated = percent >= -2147483648.0 && percent < 2147483648.0
                ? static_cast<int>(percent) : std::numeric_limits<int>::min();
            current += factor * truncated;
            total += factor * 100;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2337850
RequirementState TestAll::Test() {
    const auto& members = GetRequirements();
    RequirementState result = RequirementState::Met;
    bool has_always = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case RequirementState::NotMet: result = RequirementState::NotMet; break;
        case RequirementState::AlwaysMet: has_always = true; break;
        case RequirementState::NeverMet:
            RemoveAllRequirements();
            return RequirementState::NeverMet;
        default: break;
        }
    }
    if (has_always) {
        RequirementReferenceList removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == RequirementState::AlwaysMet && !member->GetDefinition()->IsPersistent()) {
                removed.push_back(member);
            }
        }
        for (const auto& member : removed) RemoveRequirement(member);
        removed.clear();
        if (members.empty()) {
            return RequirementState::AlwaysMet;
        }
    }
    return result;
}

} // namespace GameEffects::RequirementSets

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2430aa0
TestAll::~TestAll() = default;

} // namespace GameEffects::RequirementSets
