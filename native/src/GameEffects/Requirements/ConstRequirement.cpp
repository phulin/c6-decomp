#include "GameEffects/Requirements/ConstRequirement.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x233a5c0
int GameEffects::Requirements::ConstRequirement::GetInstanceId() const {
    return m_Id;
}

// Linux XP2 RVA 0x233a5d0
void GameEffects::Requirements::ConstRequirement::SetInstanceId(int id) {
    this->m_Id = id;
}

// Linux XP2 RVA 0x233a670
void GameEffects::Requirements::ConstRequirement::Activate() {
}

// Linux XP2 RVA 0x233a680
void GameEffects::Requirements::ConstRequirement::Deactivate() {
}

// Linux XP2 RVA 0x233a690
bool GameEffects::Requirements::ConstRequirement::IsActive() const {
    return false;
}

// Linux XP2 RVA 0x233a6a0
bool GameEffects::Requirements::ConstRequirement::IsEphemeral() const {
    return false;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a640
bool ConstRequirement::GetProgress(int & current, int & total) const {
    total = IsMet();
    current = IsMet();
    return true;
}

// Linux XP2 RVA 0x233a9f0
GameEffects::RequirementState ConstRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

} // namespace GameEffects::Requirements
