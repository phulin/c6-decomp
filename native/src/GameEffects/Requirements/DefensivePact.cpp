#include "GameEffects/Requirements/DefensivePact.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378740
void DefensivePact::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378860
// Linux XP2 RVA 0x23788e0
DefensivePact::~DefensivePact() {
    m_OnEstablishedEventHandle.Unsubscribe();
    m_OnEndedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2378730
const char* DefensivePact::GetTypeName() {
    return "REQUIREMENT_DEFENSIVE_PACT";
}

} // namespace GameEffects::Requirements
