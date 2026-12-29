#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsNotWarmonger.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(onPlayerTurnStarted);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsNotWarmonger>> autoregPlayerIsNotWarmonger;
}
