#include "GameEffects/Requirements/PlayerIsNotWarmonger.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerIsNotWarmonger.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386830
void PlayerIsNotWarmonger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386a10
// Linux XP2 RVA 0x2386a70
PlayerIsNotWarmonger::~PlayerIsNotWarmonger() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386820
const char* PlayerIsNotWarmonger::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_NOT_WARMONGER";
}

// Linux XP2 RVA 0x2386840
bool PlayerIsNotWarmonger::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    std::weak_ptr<PlayerIsNotWarmonger> weak =
        std::static_pointer_cast<PlayerIsNotWarmonger>(shared_from_this());
    // Linux XP2 RVA 0x2404680
    const auto onPlayerTurnStarted = [weak](GameCore::Player::Instance* const& player) {
        if (const auto self = weak.lock()) self->OnPlayerTurnStart(player);
    };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(onPlayerTurnStarted);
    return true;
}

// Linux XP2 RVA 0x2386a90
RequirementState PlayerIsNotWarmonger::Test() {
    const auto& observer = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer()->GetDiplomacy();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto& majors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = majors.begin();
    const auto end = majors.end();
    for (; major != end; ++major) {
        if (observer.HasMet((*major)->GetID())) {
            if ((*major)->GetDiplomacy().GetWarmongerModifierWith(subject->GetID()) != 0)
                return RequirementState::NotMet;
        }
    }
    return RequirementState::Met;
}

// Linux XP2 RVA 0x2386b70
void PlayerIsNotWarmonger::OnPlayerTurnStart(const GameEffects::PlayerReference& player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsNotWarmonger.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNotWarmonger>> autoregPlayerIsNotWarmonger;
}
