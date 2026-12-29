#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsAtPeaceWithAllMajors.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerIsAtPeaceWithAllMajors.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bec40
const char * PlayerIsAtPeaceWithAllMajors::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS"; }

// Linux XP2 RVA 0x23bec50
void PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bee00
// Linux XP2 RVA 0x23beeb0
PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bef60
void PlayerIsAtPeaceWithAllMajors::OnWarDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b,
    GameCore::WarTypes) {
    const auto* subject = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23befb0
void PlayerIsAtPeaceWithAllMajors::OnPeaceDeclared(
    const GameEffects::PlayerReference & a,
    const GameEffects::PlayerReference & b) {
    const auto* subject = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject == a || subject == b) Invalidate();
}

// Linux XP2 RVA 0x23bec60
bool PlayerIsAtPeaceWithAllMajors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
        // Linux XP2 RVA 0x2414be0
        [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b, GameCore::WarTypes warType, bool) {
            OnWarDeclared(a, b, warType);
        });
    // Linux XP2 RVA 0x2414cc0
    const auto changed = [this](GameCore::Player::Instance* const& a, GameCore::Player::Instance* const& b) {
        OnPeaceDeclared(a, b);
    };
    m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(changed);
    m_OnPlayerMetHandle = signals.OnPlayersMet.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23beed0
RequirementState PlayerIsAtPeaceWithAllMajors::Test() {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    for (auto id : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (player->GetID() != id && player->IsAtWarWith(id)) return RequirementState::NotMet;
    }
    return RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>> autoregPlayerIsAtPeaceWithAllMajors;
}
