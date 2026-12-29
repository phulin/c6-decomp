#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerDealEnacted.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlayerDealEnacted.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237d0e0
void PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237d220
GameEffects::RequirementState PlayerDealEnacted::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x237d1a0
// Linux XP2 RVA 0x237d200
PlayerDealEnacted::~PlayerDealEnacted() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237d0d0
const char* PlayerDealEnacted::GetTypeName() {
    return "REQUIREMENT_PLAYER_DEAL_ENACTED";
}

// Linux XP2 RVA 0x237d0f0
bool PlayerDealEnacted::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnDealEnacted.Subscribe(
        // Linux XP2 RVA 0x2400430
        [this](GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance& deal) {
            OnDealEnacted(a, b, deal);
        });
    return true;
}

// Linux XP2 RVA 0x237d230
void PlayerDealEnacted::OnDealEnacted(
    GameCore::PlayerTypes a,
    GameCore::PlayerTypes b,
    const GameCore::Diplomacy::Deal::Instance &) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const int contextId = context ? static_cast<int>(context->GetID()) : -1;
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const int subjectId = subject ? static_cast<int>(subject->GetID()) : -1;
    if (contextId != subjectId
        && (contextId == static_cast<int>(a) || contextId == static_cast<int>(b))
        && (subjectId == static_cast<int>(a) || subjectId == static_cast<int>(b)))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDealEnacted>> autoregPlayerDealEnacted;
}
