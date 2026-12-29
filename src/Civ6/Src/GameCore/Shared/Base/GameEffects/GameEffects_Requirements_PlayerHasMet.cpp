#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMet.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameEffects/Requirements/PlayerHasMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2383580
const char * PlayerHasMet::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MET"; }

// Linux XP2 RVA 0x2383590
void PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2383650
// Linux XP2 RVA 0x23836b0
PlayerHasMet::~PlayerHasMet() {
    m_OnHasMetEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23835a0
bool PlayerHasMet::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnHasMetEventHandle = signals.OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2403330
        [this](GameCore::Player::Instance* a, GameCore::Player::Instance* b) {
            OnPlayersMet(a, b);
        });
    return true;
}

// Linux XP2 RVA 0x23836d0
RequirementState PlayerHasMet::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        if (owner->GetPlayer()->GetDiplomacy().HasMet(target->GetPlayerId()))
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2383750
void PlayerHasMet::OnPlayersMet(GameEffects::PlayerReference a, GameEffects::PlayerReference b) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((owner == a && subject == b) || (owner == b && subject == a))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMet>> autoregPlayerHasMet;
}
