#include "GameEffects/Requirements/PlayerTurnStarted.hpp"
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

// Linux XP2 RVA 0x23892b0
void PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23893f0
GameEffects::RequirementState PlayerTurnStarted::Test() { return GameEffects::RequirementState::Met; }

} // namespace GameEffects::Requirements
