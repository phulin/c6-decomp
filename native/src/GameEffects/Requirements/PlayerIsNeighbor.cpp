#include "GameEffects/Requirements/PlayerIsNeighbor.hpp"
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

// Linux XP2 RVA 0x2386520
const char * PlayerIsNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_NEIGHBOR"; }

// Linux XP2 RVA 0x23865d0
void PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386530
// Linux XP2 RVA 0x23865b0
PlayerIsNeighbor::~PlayerIsNeighbor() {
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
