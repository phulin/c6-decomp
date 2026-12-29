#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDeclaredWar.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameEffects/Requirements/PlayerDeclaredWar.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b9420
const char * PlayerDeclaredWar::GetTypeName() { return "REQUIREMENT_PLAYER_DECLARED_WAR"; }

// Linux XP2 RVA 0x23b9430
void PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b9440
bool PlayerDeclaredWar::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_mustHaveMet = args.GetBooleanValue("WhileMet", false);
    m_excludeJointEmergencies = args.GetBooleanValue("ExcludeEmergencies", false);
    m_neededWarType = GameCore::WarTypes::NO_WAR;
    const auto war = args.GetStringValue("WarType", "");
    if (war == "SURPRISE_WAR") m_neededWarType = GameCore::WarTypes::SURPRISE_WAR;
    else if (war == "JOINT_WAR") m_neededWarType = GameCore::WarTypes::JOINT_WAR;
    m_localPlayerWatch = GameCore::PlayerTypes::NO_PLAYER;

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x24125d0
        [this](GameCore::Player::Instance * const & a,
               GameCore::Player::Instance * const & b,
               GameCore::WarTypes warType,
               bool) {
            OnWarDeclared(a, b, warType);
        });
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
        // Linux XP2 RVA 0x24126b0
        [this](GameCore::Player::Instance * const & a,
               GameCore::Player::Instance * const & b) {
            OnPeaceDeclared(a, b);
        });
    return true;
}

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
    if (!m_mustHaveMet || context->GetDiplomacy().HasMet(player)) {
        for (const auto& other : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            if (other == player) continue;
            if (m_localPlayerWatch != GameCore::PlayerTypes::NO_PLAYER && other != m_localPlayerWatch) continue;
            if (m_neededWarType != GameCore::WarTypes::NO_WAR &&
                relations.GetWarType(player, other) != m_neededWarType) continue;
            if (m_neededWarType == GameCore::WarTypes::JOINT_WAR) {
                if (other != context->GetID() && context->GetDiplomacy().IsFightingAnyJointWarWith(player)) {
                    m_localPlayerWatch = GameCore::PlayerTypes::NO_PLAYER;
                    return RequirementState::Met;
                }
            } else if (relations.StartedWarWith(player, other) &&
                       (m_neededWarType == GameCore::WarTypes::NO_WAR ||
                        relations.GetWarType(player, other) == m_neededWarType)) {
                m_localPlayerWatch = GameCore::PlayerTypes::NO_PLAYER;
                return RequirementState::Met;
            }
        }
    }
    m_localPlayerWatch = GameCore::PlayerTypes::NO_PLAYER;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b9990
void PlayerDeclaredWar::OnWarDeclared(
    const GameEffects::PlayerReference & actor,
    const GameEffects::PlayerReference & target,
    GameCore::WarTypes type) {
    auto * context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->EditPlayer();
    context->GetDiplomacy();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if ((m_neededWarType == GameCore::WarTypes::NO_WAR || m_neededWarType == type) && subject == actor) {
        m_localPlayerWatch = GameCore::PlayerTypes(target->GetID());
        if (m_excludeJointEmergencies) {
            const auto & manager = GameCore::Emergency::Manager::Get();
            const auto * emergency = manager.GetEmergency(target->GetID(), GameCore::EmergencyTypes::NO_EMERGENCY);
            if (emergency && emergency->ContainsPlayerID(actor->GetID()) &&
                emergency->ContainsPlayerID(context->GetID()))
                return;
        }
        Invalidate();
    }
}

// Linux XP2 RVA 0x23b9a80
void PlayerDeclaredWar::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    auto * context = GetContext()->QueryInterface<GameEffects::IPlayerInterface>()->EditPlayer();
    context->GetDiplomacy();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) {
        const auto * other = subject == a ? b : a;
        m_localPlayerWatch = GameCore::PlayerTypes(other->GetID());
        Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDeclaredWar>> autoregPlayerDeclaredWar;
}
