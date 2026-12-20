#include "GameEffects/Requirements/PlayerFoundedNoReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23baef0
const char * PlayerFoundedNoReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x23baf00
void PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bafc0
// Linux XP2 RVA 0x23bb020
PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    m_OnReligionFoundedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bb090
void PlayerFoundedNoReligion::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes) {
    Invalidate();
}

} // namespace GameEffects::Requirements
