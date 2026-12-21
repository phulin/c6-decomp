#include "GameEffects/RequirementSets/TestAny.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x23379f0
const char * TestAny::GetTypeName() { return "REQUIREMENTSET_TEST_ANY"; }

// Linux XP2 RVA 0x2337a00
void TestAny::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Test Any");
    info.Description("This requirement set is met if *any* of the inner requirements are met.");
}

// Linux XP2 RVA 0x2337a20
bool TestAny::GetProgress(int & current, int & total) const {
    if (IsMet()) {
        current = total = 1;
        return true;
    }
    const auto& members = GetRequirements();
    current = 0;
    total = 1;
    if (members.size() == 1) {
        return members.front()->GetProgress(current, total);
    }
    double best = -1.0;
    for (const auto& member : members) {
        std::int32_t value = 0, maximum = 0;
        if (member->GetDefinition()->GetProgressWeight() > 0 &&
            member->GetProgress(value, maximum) && maximum > 0) {
            const double ratio = static_cast<double>(value) / maximum;
            if (ratio > best) {
                current = value;
                total = maximum;
                best = ratio;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2337b60
RequirementState TestAny::Test() {
    const auto& members = GetRequirements();
    RequirementState result = RequirementState::NotMet;
    bool has_never = false;
    for (const auto& member : members) {
        switch (member->GetState()) {
        case RequirementState::Met:
        case RequirementState::MetOnce: result = RequirementState::Met; break;
        case RequirementState::NeverMet: has_never = true; break;
        case RequirementState::AlwaysMet:
            RemoveAllRequirements();
            return RequirementState::AlwaysMet;
        default: break;
        }
    }
    if (has_never) {
        RequirementReferenceList removed;
        removed.reserve(members.size());
        for (const auto& member : members) {
            if (member->GetState() == RequirementState::NeverMet) {
                removed.push_back(member);
            }
        }
        for (const auto& member : removed) RemoveRequirement(member);
        removed.clear();
        if (members.empty()) {
            return RequirementState::NeverMet;
        }
    }
    return result;
}

} // namespace GameEffects::RequirementSets

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2430ac0
TestAny::~TestAny() = default;

} // namespace GameEffects::RequirementSets
