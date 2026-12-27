#include "GameEffects/Requirements/PlayerIsAtPeaceWithAllMajors.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsAtPeaceWithAllMajors.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>> autoregPlayerIsAtPeaceWithAllMajors;
}
