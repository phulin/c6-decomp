#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerCityStateProtector.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsSuzerainOfX.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerCityStateProtector.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237c360
const char * PlayerCityStateProtector::GetTypeName() { return "REQUIREMENT_PLAYER_CITY_STATE_PROTECTOR"; }

// Linux XP2 RVA 0x237c370
void PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237c380
bool PlayerCityStateProtector::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iUpperBound = args.GetNumericValue("UpperBound", FixedPointT<8>(0)).AsInt();
    m_iLowerBound = args.GetNumericValue("LowerBound", FixedPointT<8>(0)).AsInt();
    m_bNoUpperBound = args.GetBooleanValue("NoUpperBound", false);
    m_bNoLowerBound = args.GetBooleanValue("NoLowerBound", false);
    m_OnTurnStartedHandle = parameters.GameEffects.GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2400190
        [this](GameCore::Player::Instance * player) {
            OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x237c560
// Linux XP2 RVA 0x237c5c0
PlayerCityStateProtector::~PlayerCityStateProtector() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237c6a0
void PlayerCityStateProtector::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x237c5e0
RequirementState PlayerCityStateProtector::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() != subject->GetID()) {
        const int count = context->GetStats().GetMetCityStateWarCounts(subject->GetID());
        if (m_bNoLowerBound || count >= m_iLowerBound) {
            if (m_bNoUpperBound || count <= m_iUpperBound)
                return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCityStateProtector>> autoregPlayerCityStateProtector;
}
