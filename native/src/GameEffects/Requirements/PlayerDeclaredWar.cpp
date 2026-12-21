#include "GameEffects/Requirements/PlayerDeclaredWar.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b9420
const char * PlayerDeclaredWar::GetTypeName() { return "REQUIREMENT_PLAYER_DECLARED_WAR"; }

// Linux XP2 RVA 0x23b9430
void PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b9730
// Linux XP2 RVA 0x23b97b0
PlayerDeclaredWar::~PlayerDeclaredWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b97d0
RequirementState PlayerDeclaredWar::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->EditPlayer();
    const auto player = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetID();
    const auto& relations = GameCore::Game::DiplomaticRelations::Get();
    if (context->GetID() == player) return RequirementState::NeverMet;
    auto result = RequirementState::NotMet;
    if (!m_mustHaveMet || context->GetDiplomacy().HasMet(player)) {
        for (const auto& other : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            if (other == player) continue;
            if (m_localPlayerWatch != GameCore::PlayerTypes::NO_PLAYER && m_localPlayerWatch != other) continue;
            if (m_neededWarType != GameCore::WarTypes::NO_WAR &&
                relations.GetWarType(player, other) != m_neededWarType) continue;
            if (m_neededWarType == GameCore::WarTypes::JOINT_WAR) {
                if (other == context->GetID() || !context->GetDiplomacy().IsFightingAnyJointWarWith(player))
                    continue;
            } else {
                if (!relations.StartedWarWith(player, other)) continue;
                if (m_neededWarType != GameCore::WarTypes::NO_WAR &&
                    relations.GetWarType(player, other) != m_neededWarType) continue;
            }
            result = RequirementState::Met;
            break;
        }
    }
    m_localPlayerWatch = GameCore::PlayerTypes::NO_PLAYER;
    return result;
}

} // namespace GameEffects::Requirements
