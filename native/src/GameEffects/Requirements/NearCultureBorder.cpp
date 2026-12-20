#include "GameEffects/Requirements/NearCultureBorder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b5ac0
void NearCultureBorder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b5ca0
// Linux XP2 RVA 0x23b5d00
NearCultureBorder::~NearCultureBorder() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b5ab0
const char* NearCultureBorder::GetTypeName() {
    return "REQUIREMENT_NEAR_CULTURE_BORDER";
}

// Linux XP2 RVA 0x23b61d0
void NearCultureBorder::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
