#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsAtWar.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerIsAtWar.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf000
const char * PlayerIsAtWar::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_WAR"; }

// Linux XP2 RVA 0x23bf010
void PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf020
bool PlayerIsAtWar::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    m_Player = subject ? subject->GetPlayerId() : GameCore::PlayerTypes(-1);

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2414da0
        [this](GameCore::Player::Instance* const& a,
               GameCore::Player::Instance* const& b,
               GameCore::WarTypes,
               bool) {
            OnWar(a, b);
        });
    // Linux XP2 RVA 0x2414e80
    const auto changed = [this](GameCore::Player::Instance* const& a,
                                GameCore::Player::Instance* const& b) {
        OnWar(a, b);
    };
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23bf1a0
// Linux XP2 RVA 0x23bf220
PlayerIsAtWar::~PlayerIsAtWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf240
RequirementState PlayerIsAtWar::Test() {
    return GameCore::Context::Globals::GetPlayer(m_Player).GetDiplomacy().IsAtWarWithAnyMajorCiv()
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf270
void PlayerIsAtWar::OnWar(const PlayerReference& a, const PlayerReference& b) {
    if (a->GetID() == m_Player || b->GetID() == m_Player) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtWar>> autoregPlayerIsAtWar;
}
