#include "GameEffects/Requirements/PlayerIsSameReligion.hpp"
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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf740
void PlayerIsSameReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf800
// Linux XP2 RVA 0x23bf860
PlayerIsSameReligion::~PlayerIsSameReligion() {
    m_OnCityConvertedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bf730
const char* PlayerIsSameReligion::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_SAME_RELIGION";
}

} // namespace GameEffects::Requirements
