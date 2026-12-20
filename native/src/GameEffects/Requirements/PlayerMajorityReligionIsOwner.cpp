#include "GameEffects/Requirements/PlayerMajorityReligionIsOwner.hpp"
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

// Linux XP2 RVA 0x23873e0
const char * PlayerMajorityReligionIsOwner::GetTypeName() { return "REQUIREMENT_PLAYER_MAJORITY_RELIGION_IS_OWNER"; }

// Linux XP2 RVA 0x23873f0
void PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23874b0
// Linux XP2 RVA 0x2387510
PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2387400
bool PlayerMajorityReligionIsOwner::OnInitialize(const RequirementParameters& parameters) {
    m_OnCityChangesReligionEventHandle = parameters.GameEffects.GetSignals().OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x2404880
        [this](GameCore::City::Instance* city, GameCore::ReligionTypes eBefore, GameCore::ReligionTypes eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

} // namespace GameEffects::Requirements
