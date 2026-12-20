#include "GameEffects/Requirements/FoundedNoReligion.hpp"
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

// Linux XP2 RVA 0x2379c10
const char * FoundedNoReligion::GetTypeName() { return "REQUIREMENT_FOUNDED_NO_RELIGION"; }

// Linux XP2 RVA 0x2379c20
void FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2379ce0
// Linux XP2 RVA 0x2379d40
FoundedNoReligion::~FoundedNoReligion() {
    m_OnReligionFoundedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2379db0
void FoundedNoReligion::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes) {
    Invalidate();
}

} // namespace GameEffects::Requirements
