#include "GameEffects/Requirements/PlayerWithShieldOrOnIt.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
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

// Linux XP2 RVA 0x23895d0
void PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389840
GameEffects::RequirementState PlayerWithShieldOrOnIt::Test() { return GameEffects::RequirementState::Met; }

} // namespace GameEffects::Requirements
