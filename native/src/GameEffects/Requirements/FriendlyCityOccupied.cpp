#include "GameEffects/Requirements/FriendlyCityOccupied.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379dd0
void FriendlyCityOccupied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379e90
// Linux XP2 RVA 0x2379ef0
FriendlyCityOccupied::~FriendlyCityOccupied() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379dc0
const char* FriendlyCityOccupied::GetTypeName() {
    return "REQUIREMENT_CITY_OCCUPIED_FRIEND";
}

// Linux XP2 RVA 0x2379fa0
void FriendlyCityOccupied::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements
