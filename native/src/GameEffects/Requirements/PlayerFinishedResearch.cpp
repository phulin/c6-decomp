#include "GameEffects/Requirements/PlayerFinishedResearch.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237eaa0
const char * PlayerFinishedResearch::GetTypeName() { return "REQUIREMENT_PLAYER_FINISHED_RESEARCH"; }

// Linux XP2 RVA 0x237eab0
void PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ec80
// Linux XP2 RVA 0x237ed00
PlayerFinishedResearch::~PlayerFinishedResearch() {
    m_OnTechnologyResearchedHandle.Unsubscribe();
    m_OnCivicCulturevatedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237ed20
RequirementState PlayerFinishedResearch::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const unsigned technologies = context->GetTechs().GetNumTechsResearched(false);
    const int a = static_cast<int>(technologies + context->GetCulture().GetNumCivicsCompleted(false));
    const unsigned other = subject->GetTechs().GetNumTechsResearched(false);
    const int b = static_cast<int>(other + subject->GetCulture().GetNumCivicsCompleted(false));
    if (a <= 0 && b <= 0) return RequirementState::NotMet;
    const bool met = m_TechCivicDifferential > 0
        ? b >= static_cast<int>(static_cast<unsigned>(a) + m_TechCivicDifferential)
        : a >= static_cast<int>(static_cast<unsigned>(b) - m_TechCivicDifferential);
    return met ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
