#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x233aba0
void GameEffects::Requirements::SimpleRequirement::Deactivate() {
    this->m_IsActive = false;
}

// Linux XP2 RVA 0x233abc0
int GameEffects::Requirements::SimpleRequirement::GetInstanceId() const {
    return m_Id;
}

// Linux XP2 RVA 0x233abd0
void GameEffects::Requirements::SimpleRequirement::SetInstanceId(int id) {
    this->m_Id = id;
}

// Linux XP2 RVA 0x233ad20
void GameEffects::Requirements::SimpleRequirement::Activate() {
    this->m_IsActive = true;
}

// Linux XP2 RVA 0x233ade0
bool GameEffects::Requirements::SimpleRequirement::IsActive() const {
    return m_IsActive;
}

// Linux XP2 RVA 0x233adf0
bool GameEffects::Requirements::SimpleRequirement::IsEphemeral() const {
    return false;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233a290
void SimpleRequirement::Invalidate() { SetState(true); }

// Linux XP2 RVA 0x233adc0
bool SimpleRequirement::GetProgress(int & current, int & total) const {
    total = 1;
    current = IsMet();
    return true;
}

// Linux XP2 RVA 0x233b120
GameEffects::RequirementState SimpleRequirement::Inverse(GameEffects::RequirementState state) {
    switch (state) {
    case GameEffects::RequirementState::NotMet: return GameEffects::RequirementState::Met;
    case GameEffects::RequirementState::AlwaysMet: return GameEffects::RequirementState::NeverMet;
    case GameEffects::RequirementState::NeverMet: return GameEffects::RequirementState::AlwaysMet;
    default: return GameEffects::RequirementState::NotMet;
    }
}

} // namespace GameEffects::Requirements
