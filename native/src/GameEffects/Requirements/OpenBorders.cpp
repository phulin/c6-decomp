#include "GameEffects/Requirements/OpenBorders.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ae70
void OpenBorders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b100
// Linux XP2 RVA 0x237b1b0
OpenBorders::~OpenBorders() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
    m_OnOwnerTurnStarted.Unsubscribe();
}

// Linux XP2 RVA 0x237ae60
const char* OpenBorders::GetTypeName() {
    return "REQUIREMENT_OPEN_BORDERS";
}

// Linux XP2 RVA 0x237b360
void OpenBorders::OnPlayerTurnStarted(const GameEffects::PlayerReference &) {
    Invalidate();
}

} // namespace GameEffects::Requirements
