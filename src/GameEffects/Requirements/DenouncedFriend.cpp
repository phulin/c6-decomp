#include "GameEffects/Requirements/DenouncedFriend.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/DenouncedFriend.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379340
void DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379400
// Linux XP2 RVA 0x2379460
DenouncedFriend::~DenouncedFriend() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379330
const char* DenouncedFriend::GetTypeName() {
    return "REQUIREMENT_DENOUNCED_FRIEND";
}

// Linux XP2 RVA 0x2379480
RequirementState DenouncedFriend::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto* owner = context->GetPlayer();
        const auto* player = subject->GetPlayer();
        GameCore::Context::Globals::GetMap();
        owner->GetID();
        auto* game = GameCore::Context::Globals::GetGame();
        const auto& majors = game->GetPlayerManager().GetAliveMajors();
        for (auto it = majors.begin(), end = majors.end(); it != end; ++it) {
            if (owner->GetDiplomacy().HasDeclaredFriendship((*it)->GetID()) &&
                player->GetDiplomacy().HasDenounced((*it)->GetID()))
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23795a0
void DenouncedFriend::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2379350
bool DenouncedFriend::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x23ff670
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/DenouncedFriend.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::DenouncedFriend>> autoregDenouncedFriend;
}
