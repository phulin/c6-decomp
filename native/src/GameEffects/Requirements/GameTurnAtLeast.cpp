#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a3d0
void GameTurnAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a700
GameEffects::RequirementState GameTurnAtLeast::Test() {
    return IsTurnAtLeast() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a710
void GameTurnAtLeast::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237a680
// Linux XP2 RVA 0x237a6e0
GameTurnAtLeast::~GameTurnAtLeast() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237a3c0
const char* GameTurnAtLeast::GetTypeName() {
    return "REQUIREMENT_GAME_TURN_ATLEAST";
}

// Linux XP2 RVA 0x237a4a0
bool GameTurnAtLeast::IsTurnAtLeast() const {
    const auto* view = GetSubject()->QueryInterface<IGameInterface>();
    if (!view) return false;
    const int turn = view->GetGame()->GetCurrentGameTurn();
    return turn - view->GetGame()->GetGameStartTurn() >= m_MinGameTurn;
}

} // namespace GameEffects::Requirements
