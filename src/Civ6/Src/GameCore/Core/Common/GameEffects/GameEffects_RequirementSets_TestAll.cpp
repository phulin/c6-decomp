#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAll.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"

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
                const auto& def = member->GetDefinition();
                const auto weight = def->GetProgressWeight();
                if (weight > 0) {
                    std::int32_t c = 0;
                    std::int32_t t = 0;
                    if (member->GetProgress(c, t)) {
                        const double percent = static_cast<double>(c) / static_cast<double>(t) * 100.0;
                        t = 100;
                        c = static_cast<int>(percent);
                        current += weight * c;
                        total += weight * t;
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
    RequirementState state = RequirementState::Met;
    bool has_always = false;
    bool has_never = false;
    for (const auto& member : members) {
        const auto member_state = member->GetState();
        if (member_state == RequirementState::NotMet) {
            state = member_state;
        } else if (member_state == RequirementState::AlwaysMet) {
            has_always = true;
        } else if (member_state == RequirementState::NeverMet) {
            has_never = true;
            break;
        }
    }
    if (has_never) {
        RemoveAllRequirements();
        return RequirementState::NeverMet;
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
        if (members.size() == 0) {
            state = RequirementState::AlwaysMet;
        }
    }
    return state;
}

} // namespace GameEffects::RequirementSets

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAll>> autoregTestAll;
}
