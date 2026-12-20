#include "GameEffects/Requirements/PlayerFoundedOurReligion.hpp"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ef10
const char * PlayerFoundedOurReligion::GetTypeName() { return "REQUIREMENT_PLAYER_FOUNDED_OUR_RELIGION"; }

// Linux XP2 RVA 0x237ef20
void PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237efe0
// Linux XP2 RVA 0x237f040
PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    m_OnCityChangesReligionHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237ef30
bool PlayerFoundedOurReligion::OnInitialize(const RequirementParameters& parameters) {
    m_OnCityChangesReligionHandle = parameters.GameEffects.GetSignals().OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x2400cf0
        [this](
            GameCore::City::Instance* pkCity,
            GameCore::ReligionTypes eFromReligion,
            GameCore::ReligionTypes eToReligion) {
            OnCityChangesReligion(pkCity, eFromReligion, eToReligion);
        });
    return true;
}

} // namespace GameEffects::Requirements
