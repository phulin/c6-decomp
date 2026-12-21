#include "GameEffects/Requirements/PlayerHasCivic.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237fc90
const char * PlayerHasCivic::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVIC"; }

// Linux XP2 RVA 0x237fca0
void PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2380150
// Linux XP2 RVA 0x23801b0
PlayerHasCivic::~PlayerHasCivic() {
    m_OnCivicCompletedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23801d0
RequirementState PlayerHasCivic::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_eCivic != GameCore::CivicTypes::NO_CIVIC &&
                player->GetCulture().HasCivic(m_eCivic))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380230
void PlayerHasCivic::OnCivicCompleted(const GameCore::Player::Instance* player, GameCore::CivicTypes eCivic) {
    if (m_eCivic == eCivic && m_PlayerId == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
