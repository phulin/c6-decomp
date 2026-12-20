#include "GameEffects/Requirements/Ally.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2373fa0
void Ally::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2373f10
// Linux XP2 RVA 0x2373f70
Ally::~Ally() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2373f90
const char* Ally::GetTypeName() {
    return "REQUIREMENT_ALLY";
}

// Linux XP2 RVA 0x23740f0
void Ally::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
