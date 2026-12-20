#include "GameEffects/Requirements/Denounced.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2379020
void Denounced::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379160
// Linux XP2 RVA 0x23791e0
Denounced::~Denounced() {
    m_OnPlayerDenouncedHandle.Unsubscribe();
    m_OnPlayerDenounceEndedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379010
const char* Denounced::GetTypeName() {
    return "REQUIREMENT_DENOUNCED";
}

} // namespace GameEffects::Requirements
