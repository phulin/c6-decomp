#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAll.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/RequirementSets/TestAll.cpp.h"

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
    if (SimpleRequirementSet::IsMet()) {
        current = 1;
    } else {
        const auto& members = SimpleRequirementSet::GetRequirements();
        const auto member_count = members.size();
        current = 0;
        if (member_count != 0) {
            total = 0;
            if (member_count == 1) {
                return members.front()->GetProgress(current, total);
            }
            for (const auto& member : members) {
                const auto weight = member->GetDefinition()->GetProgressWeight();
                if (weight > 0) {
                    std::int32_t value = 0, maximum = 0;
                    if (member->GetProgress(value, maximum)) {
                        const int percentage = static_cast<int>(static_cast<double>(value) / maximum * 100.0);
                        maximum = 100;
                        value = percentage;
                        current += weight * value;
                        total += weight * maximum;
                    }
                }
            }
            return true;
        }
    }
    total = 1;
    return true;
}

// Linux XP2 RVA 0x2337850
RequirementState TestAll::Test() {
    const auto& members = SimpleRequirementSet::GetRequirements();
    RequirementState result = RequirementState::Met;
    bool has_always = false;
    for (const auto& member : members) {
        const auto state = member->GetState();
        if (state == RequirementState::NotMet) {
            result = state;
        } else if (state == RequirementState::AlwaysMet) {
            has_always = true;
        } else if (state == RequirementState::NeverMet) {
            RemoveAllRequirements();
            return state;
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
        if (members.end() == members.begin()) {
            result = RequirementState::AlwaysMet;
        }
    }
    return result;
}

} // namespace GameEffects::RequirementSets

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.parts/RequirementSetFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>> autoregTestAll;
}
