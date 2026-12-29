#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAny.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/RequirementSets/TestAny.cpp.h"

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
    if (SimpleRequirementSet::IsMet()) {
        current = 1;
        total = 1;
        return true;
    }
    const auto& members = SimpleRequirementSet::GetRequirements();
    const auto count = members.size();
    current = 0;
    total = 1;
    if (count == 0) {
        return true;
    }
    if (count == 1) {
        return members.front()->GetProgress(current, total);
    }
    double best = -1.0;
    for (const auto& member : members) {
        if (member->GetDefinition()->GetProgressWeight() > 0) {
            std::int32_t value = 0, maximum = 0;
            if (member->GetProgress(value, maximum) && maximum > 0) {
                const double ratio = static_cast<double>(value) / maximum;
                if (ratio > best) {
                    current = value;
                    total = maximum;
                    best = ratio;
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2337b60
RequirementState TestAny::Test() {
    const auto& members = SimpleRequirementSet::GetRequirements();
    RequirementState result = RequirementState::NotMet;
    bool has_never = false;
    for (const auto& member : members) {
        const RequirementState state = member->GetState();
        if (state == RequirementState::Met || state == RequirementState::MetOnce) {
            result = RequirementState::Met;
        } else if (state == RequirementState::NeverMet) {
            has_never = true;
        } else if (state == RequirementState::AlwaysMet) {
            RemoveAllRequirements();
            return RequirementState::AlwaysMet;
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
        result = members.size() == 0 ? RequirementState::NeverMet : result;
    }
    return result;
}

} // namespace GameEffects::RequirementSets

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.parts/RequirementSetFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>> autoregTestAny;
}
