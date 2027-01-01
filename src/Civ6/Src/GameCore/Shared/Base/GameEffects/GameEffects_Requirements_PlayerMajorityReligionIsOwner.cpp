#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerMajorityReligionIsOwner.h"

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

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23873e0
const char * PlayerMajorityReligionIsOwner::GetTypeName() { return "REQUIREMENT_PLAYER_MAJORITY_RELIGION_IS_OWNER"; }

// Linux XP2 RVA 0x23873f0
void PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387400
bool PlayerMajorityReligionIsOwner::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCityChangesReligionEventHandle = signals.OnCityChangesReligion.Subscribe(
        // Linux XP2 RVA 0x2404880
        [this](GameCore::City::Instance* const& city, GameCore::ReligionTypes const& eBefore, GameCore::ReligionTypes const& eAfter) {
            OnCityChangedReligion(city, eBefore, eAfter);
        });
    return true;
}

// Linux XP2 RVA 0x23874b0
// Linux XP2 RVA 0x2387510
PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    m_OnCityChangesReligionEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2387530
RequirementState PlayerMajorityReligionIsOwner::Test() {
    const auto* context = GetContext()->QueryInterface<ITeamInterface>();
    if (context) {
        const auto* team = context->GetTeamPlayers();
        if (team) {
            const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
            if (subject) {
                const auto* player = subject->GetPlayer();
                if (player) {
                    const auto type = player->GetReligion().GetReligionInMajorityOfCities();
                    if (type == GameCore::ReligionTypes::NO_RELIGION) return RequirementState::NotMet;
                    const auto& instance = GameCore::Game::Religion::Get();
                    const auto*  religion = instance.GetReligion(type);
                    if (!religion || religion->m_eFounder == GameCore::PlayerTypes::NO_PLAYER) return RequirementState::NotMet;
                    for (const auto* member : *team) {
                        if (religion->m_eFounder == member->GetID()) return RequirementState::Met;
                    }
                    return RequirementState::NotMet;
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387620
void PlayerMajorityReligionIsOwner::OnCityChangedReligion(
    const GameCore::City::Instance* city,
    const GameCore::ReligionTypes&,
    const GameCore::ReligionTypes&) {
    if (!city) return;
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject && city->GetOwner() == subject->GetPlayerId()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMajorityReligionIsOwner>> autoregPlayerMajorityReligionIsOwner;

} // namespace
