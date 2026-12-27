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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerFoundedOurReligion.cpp.h"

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

// Linux XP2 RVA 0x237f060
RequirementState PlayerFoundedOurReligion::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context) {
        if (subject) {
            const auto* owner = context->GetPlayer();
            const auto* player = subject->GetPlayer();
            if (owner) {
                if (player) {
                    const auto religion = player->GetReligion().GetReligionTypeCreated();
                    if (religion != GameCore::ReligionTypes::NO_RELIGION &&
                        religion == owner->GetReligion().GetReligionInMajorityOfCities())
                        return RequirementState::Met;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x237f100
void PlayerFoundedOurReligion::OnCityChangesReligion(
    GameCore::City::Instance* pkCity,
    GameCore::ReligionTypes eFromReligion,
    GameCore::ReligionTypes eToReligion) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context) {
        if (subject) {
            const auto* owner = context->GetPlayer();
            const auto* player = subject->GetPlayer();
            if (owner) {
                if (player) {
                    if (pkCity && pkCity->GetOwner() == owner->GetID()) {
                        const auto religion = player->GetReligion().GetReligionTypeCreated();
                        if (religion == eFromReligion || religion == eToReligion)
                            Invalidate();
                    }
                }
            }
        }
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerFoundedOurReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedOurReligion>> autoregPlayerFoundedOurReligion;
}
