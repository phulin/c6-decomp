#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerFoundedOurReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerFoundedOurReligion>> autoregPlayerFoundedOurReligion;
}
