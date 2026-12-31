#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSets_TestAny.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"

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

    const auto& requirements = SimpleRequirementSet::GetRequirements();
    const auto count = requirements.size();
    if (count == 0) {
        current = 0;
        total = 1;
        return true;
    }

    current = 0;
    total = 1;
    if (count == 1) {
        return requirements.front()->GetProgress(current, total);
    }

    double pct = -1.0;
    for (const auto& requirement : requirements) {
        const auto& def = requirement->GetDefinition();
        const auto weight = def->GetProgressWeight();
        if (weight > 0) {
            std::int32_t c = 0;
            std::int32_t t = 0;
            if (requirement->GetProgress(c, t) && t > 0) {
                const double p = static_cast<double>(c) / static_cast<double>(t);
                if (p > pct) {
                    pct = p;
                    current = c;
                    total = t;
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
    bool has_always = false;
    bool has_never = false;
    for (const auto& member : members) {
        const RequirementState state = member->GetState();
        if (state == RequirementState::Met || state == RequirementState::MetOnce) {
            result = RequirementState::Met;
        } else if (state == RequirementState::AlwaysMet) {
            has_always = true;
            break;
        } else if (state == RequirementState::NeverMet) {
            has_never = true;
        }
    }
    if (has_always) {
        RemoveAllRequirements();
        return RequirementState::AlwaysMet;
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementSetFactory, GameEffects::Factories::RequirementSetFactory<GameEffects::RequirementSets::TestAny>> autoregTestAny;
}
