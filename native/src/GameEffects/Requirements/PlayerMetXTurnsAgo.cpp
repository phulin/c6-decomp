#include "GameEffects/Requirements/PlayerMetXTurnsAgo.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387a70
const char * PlayerMetXTurnsAgo::GetTypeName() { return "REQUIREMENT_PLAYER_MET_X_TURNS_AGO"; }

// Linux XP2 RVA 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387c60
// Linux XP2 RVA 0x2387ce0
PlayerMetXTurnsAgo::~PlayerMetXTurnsAgo() {
    m_OnHasMetEventHandle.Unsubscribe();
    m_TurnStartedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
