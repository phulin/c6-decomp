#include "GameEffects/Requirements/PlayerHasTechnology.hpp"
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
#include "GameCore/Player/Techs.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385370
const char * PlayerHasTechnology::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_TECHNOLOGY"; }

// Linux XP2 RVA 0x2385380
void PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385850
// Linux XP2 RVA 0x23858b0
PlayerHasTechnology::~PlayerHasTechnology() {
    m_OnTechnologyResearchedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23858d0
RequirementState PlayerHasTechnology::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_Technology != GameCore::TechTypes::NO_TECH &&
                player->GetTechs().HasTech(m_Technology))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2385930
void PlayerHasTechnology::OnTechnologyResearched(const GameCore::Player::Instance* player, GameCore::TechTypes tech) {
    if (m_Technology == tech && m_PlayerId == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
